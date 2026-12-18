"""Export the taskbar's shared D3D11 renderer, optionally inlining it in a single-file host."""

import argparse
from pathlib import Path


SOURCE = Path(__file__).resolve().parents[2] / 'mods/windows-11-better-ultrawide-taskbar.wh.cpp'
SECTIONS = ('license', 'sdk', 'limits', 'material', 'gaussian', 'pipeline')
INCLUDE = '#include "liquid_glass_core.h"'
FRAME = Path(__file__).with_name('frame.h')
FRAME_INCLUDE = '#include "frame.h"'
HOST = FRAME.with_name('dwm-liquid-frames.cpp.in')
CHROME = FRAME.with_name('chrome.h')
TITLE = FRAME.with_name('title.h')
OUTLINE = FRAME.with_name('outline.h')
PROGRESS = FRAME.with_name('progress.h')
ACTIVATION = FRAME.with_name('activation.h')
HOST_HEADERS = (CHROME, TITLE, OUTLINE, PROGRESS, ACTIVATION)


def core() -> str:
    source = SOURCE.read_text(encoding='utf-8')
    parts = {}
    position = 0
    for name in SECTIONS:
        start = f'// ==LiquidGlassCore:{name}==\n'
        end = f'// ==/LiquidGlassCore:{name}==\n'
        if source.count(start) != 1 or source.count(end) != 1:
            raise ValueError(f'Expected one pair of {name} markers in {SOURCE}')
        first = source.index(start, position) + len(start)
        last = source.index(end, first)
        parts[name] = source[first:last].rstrip()
        position = last + len(end)

    return '\n\n'.join((
        f'// Generated from {SOURCE.name} by scripts/liquid_glass/export.py.',
        parts['license'],
        '''#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <span>
#include <utility>
#include <winrt/base.h>''',
        parts['sdk'],
        'namespace liquid_glass {',
        *(parts[name] for name in SECTIONS[2:]),
        '}  // namespace liquid_glass\n',
    ))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('output', type=Path)
    parser.add_argument('--host', type=Path, help=f'Template with one {INCLUDE} or {FRAME_INCLUDE} line')
    parser.add_argument('--check', action='store_true', help='Fail on missing or stale output without writing')
    args = parser.parse_args()
    if args.output.resolve() in (SOURCE, FRAME, HOST, *HOST_HEADERS) or (args.host and args.output.resolve() == args.host.resolve()):
        parser.error('Output must not overwrite the source or host template')
    text = core()
    if args.host:
        host = args.host.read_text(encoding='utf-8')
        lines = host.splitlines(keepends=True)
        slots = [i for i, line in enumerate(lines) if line.strip() in (INCLUDE, FRAME_INCLUDE)]
        if len(slots) != 1:
            parser.error(f'Expected one core or frame include in {args.host}')
        if lines[slots[0]].strip() == FRAME_INCLUDE:
            adapter = FRAME.read_text(encoding='utf-8').removeprefix('#pragma once\n')
            if adapter.count(INCLUDE) != 1:
                parser.error(f'Expected one {INCLUDE} in {FRAME}')
            lines[slots[0]] = adapter.replace(INCLUDE, text)
        else:
            lines[slots[0]] = text
        text = ''.join(lines)
        if args.host.resolve() == HOST:
            for header in HOST_HEADERS:
                include = f'#include "{header.name}"'
                if text.count(include) != 1:
                    parser.error(f'Expected one {header.name} include in the frame host')
                text = text.replace(include, header.read_text(encoding='utf-8').removeprefix('#pragma once\n'))
    else:
        text = '#pragma once\n' + text
    if args.output.is_file() and args.output.read_text(encoding='utf-8') == text:
        return
    if args.check:
        parser.error(f'Missing or out of date: {args.output}')
    args.output.write_text(text, encoding='utf-8', newline='\n')


if __name__ == '__main__':
    main()
