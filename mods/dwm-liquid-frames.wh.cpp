// ==WindhawkMod==
// @id              dwm-liquid-frames
// @name            DWM Liquid Frames
// @description     Liquid Aero glass with refractive borders, colorization and diagonal reflections
// @version         1.0.2
// @author          Molko
// @github          https://github.com/roeseth
// @include         dwm.exe
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ld3d11 -ldxgi -ld3dcompiler -ld2d1 -ldxguid -lole32 -lruntimeobject -lwindowsapp -lwevtapi -luser32 -luxtheme -lwindowscodecs -lcrypt32 -lgdi32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# DWM Liquid Frames

Experimental. Changes Windows-drawn captions and borders, not application-drawn
chrome or client areas. Requires Windhawk's explicit inclusion of dwm.exe. A
compositor crash can interrupt the entire desktop session. Only the exact
Windows 11 compositor binaries checked below are supported, not every 26100
update. HDR, high contrast and unsupported geometry retain the native fill.
On standard title bars, glass replaces Windows' automatic backdrop. Explicit
application requests for Mica, Acrylic or tabbed backdrops are left alone.
Liquid Aero uses a continuous refractive surface with a rounded optical rim.
A single diagonal reflection spans the virtual desktop. It follows one
eighth of the window's horizontal movement and stays fixed vertically.
Separate highlights follow the upper quarter of each side border.
Glass and lighting follow the window between landscape and portrait displays.
Windows controls the corner shape and shadow by default.
Turn on **Custom window shadows** for 6 DIP corners and a faint shadow extending
farther below and to the right. It tightens when the window loses focus.
Windows retains its native square and
small corners, including maximized and snapped windows. `outlineStatus`
reports the shadow setting and rendering status.
Restored windows soften their lighting and tint as they lose focus.
Maximized windows keep the blurred backdrop under a darker tint, with a
quieter reflection and white Liquid Aero titles without glow. The glass
stays flat at the screen edges. Snapped windows keep their refractive rim.
Focus changes ease over 140 ms unless Windows animations are disabled.
Frame strips are composited through the original Direct2D clip, including
when an application underneath the title bar repaints only part of its content.
When a hardware overlay would bypass the glass, the mod asks DWM to compose
that surface normally. This can increase GPU use while glass overlaps video
or other accelerated content. It does not disable overlays system-wide.

When enabled, the mod shows shader startup progress above the primary taskbar.
The first start compiles and saves the shaders in Windhawk storage. Later
starts reuse them only if they match the shader source and the mod's trusted
fingerprint. Missing or invalid data triggers a fresh compile. `shaderCache`
reports whether the shaders were reused, saved or compiled without caching.
Explorer hosts this click-through popover; allow both `explorer.exe` and
`dwm.exe` in Windhawk. The popover shows the current shader and elapsed time,
not an estimated percentage. It closes automatically after success or failure.
Open a new window after **Shaders ready** to test its caption. Rendering works
without the popover. No desktop images are read back to the CPU.
Adjust the glass in Windhawk's **Settings** tab. Saved values take effect
on the next frame repaint without recompiling shaders. Move the window
slightly to preview a change if its title bar hasn't repainted yet.
**Background blur** softens the scenery behind the glass before refraction
and lighting. The radius scales with DPI up to 400%. Use 7 for a Vista-inspired look or
0 for the previous clear glass. Blur is confined to each visible frame strip;
it does not blur the title, controls or application content.
Set **Glass color** to a `#RRGGBB` value, or `auto` for the native light or
dark tint. **Glass tint** adjusts its intensity. Set **Frame bevel**,
**Diagonal reflection** and **Corner and side illumination** to 0 for plain liquid glass.
These effects stay inside the existing frame without changing resize areas.

**Liquid Aero titles** keeps Windows' DirectWrite layout, font, reading
direction and ellipsis. It chooses dark text with a soft white backing or
light text with a dark backing from the native caption and glass tint,
without sampling desktop pixels. The glow has rounded ends and softens
when the window is inactive.
Set **Title glow** to 0 for text alone, or turn **Liquid Aero titles** off
for native titles. `titleStatus` reports title brush creation.

**Liquid Aero buttons** draws a joined strip of glass buttons with light
symbols and cyan or amber hover lighting. No theme pack is needed.
Use 100% width for a joined Vista-style strip. Minimize and Maximize share
the same width, with a wider Close button and a narrow strip of glass at
the edge. The clickable areas follow the dividers. Close still reaches
the edge, and the button group takes no extra space from the title.
Button faces, glow and symbols are drawn at the actual button pixel size.
Windows still handles clipping, animation and input. On a new monitor scale,
native buttons may briefly appear while the new size is prepared. Unrecognized
themes and sizes beyond the atlas budget keep native buttons. Turn the setting
off for Windows buttons with Liquid Aero glass. `chromeStatus` reports progress.
Windhawk local storage `frameStatus` records overall progress. `captionStatus`
and `borderStatus` show the furthest draw attempt for each surface, including
the fallback reason and any failing HRESULT. They reset at shader startup.
`overlayStatus` reports whether DWM encountered an overlay behind a glass
frame since startup. `overlayRecovery` records bitmask flags for overlay composition fallbacks:
scaled frames (1), extra strips on a crowded desktop (2), remembered small
frames (4), and pruned-subtree frames outside the dirty region (8). Neither
diagnostic identifies individual windows.
If GPU initialization or drawing fails, glass stays off until the mod is
reloaded. This prevents repeated GPU setup from stalling the desktop.

Based on the legacy render path and projections documented by OpenGlass (GPL-3.0):
https://github.com/ALTaleX531/OpenGlass/tree/e1072deb16a00a47003cd06b80c4c9d7577e93ff/OpenGlass/Architecture/Legacy
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- liquidTitles: true
  $name: Liquid Aero titles
  $description: Adapt title contrast to the caption and glass tint. Turn off for native Windows titles.
- titleGlow: 100
  $name: Title glow (%)
  $description: Strength of the soft backing behind titles (0–100). Inactive windows use a softer glow.
- titleScale: 100
  $name: Title size (%)
  $description: Relative to the Windows caption font at the current display scale (85–115).
- liquidButtons: true
  $name: Liquid Aero buttons
  $description: Draw glossy caption buttons with Windows hit targets. Turn off to restore native buttons.
- buttonWidth: 100
  $name: Button face width (%)
  $description: Use 100 for a Vista-style strip with one shared divider matching the border. Lower values separate the buttons (60–100).
- buttonHeight: 42
  $name: Button height (%)
  $description: Height including the glow, as a percentage of the shared button width (42–70). Limited by caption height.
- buttonGlow: 80
  $name: Hover illumination (%)
  $description: Cyan or warm light around hovered and pressed buttons (0–100).
- windowShadows: false
  $name: Custom window shadows
  $description: Use faint Liquid Aero shadows and 6 DIP corners on restored windows. Turn off for Windows shadows and corners.
- blurRadius: 7
  $name: Background blur (radius)
  $description: Radius in pixels at 100% scaling (0–12). Use 0 for clear glass or 7 for softer glass with crisp edges.
- refraction: 100
  $name: Refraction strength (%)
  $description: How far the backdrop bends at the edges (0–200). Set to 0 for flat glass.
- thickness: 100
  $name: Glass thickness (%)
  $description: Optical depth relative to the normal frame thickness (0–200). Higher values increase displacement without resizing the frame.
- glassColor: "#409EFE"
  $name: Glass color
  $description: "Use #RRGGBB or auto for the native light or dark tint. Invalid colors use auto."
- tint: 16
  $name: Glass tint (%)
  $description: Color intensity across the whole frame (0–100). Set to 0 for untinted glass.
- rim: 55
  $name: Rim highlights (%)
  $description: Brightness of edge reflections (0–100). Set to 0 to remove highlights.
- aberration: 6
  $name: Chromatic aberration (%)
  $description: Color separation along refracted edges (0–100). Set to 0 to remove color fringing.
- bevel: 65
  $name: Frame bevel (%)
  $description: Strength of the dark outline and bright inner edge on native captions and borders (0–100).
- reflection: 60
  $name: Diagonal reflection (%)
  $description: Strength of the diagonal light bands that pass across the glass as the window moves (0–100).
- corners: 45
  $name: Corner and side illumination (%)
  $description: Strength of the soft upper corner highlights and the narrow highlights along both sides (0–100).
*/
// ==/WindhawkModSettings==

// Generated by scripts/liquid_glass/export.py --host scripts/liquid_glass/dwm-liquid-frames.cpp.in mods/dwm-liquid-frames.wh.cpp

// Generated from windows-11-better-ultrawide-taskbar.wh.cpp by scripts/liquid_glass/export.py.

// Source code is published under The GNU General Public License v3.0.
//
// The liquid-glass optical model (Snell's law refraction across a bezel height
// profile and bilateral specular rim highlight) follows Kube's guide:
// https://kube.io/blog/liquid-glass-css-svg/
//
// The Gaussian box-radius calculation is adapted from FastGaussianBlur:
// Copyright (C) 2017-2022 Basile Fraboni
// Copyright (C) 2014 Ivan Kutskir
// This upstream work is used under the MIT License:
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to
// deal in the Software without restriction, including without limitation the
// rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
// sell copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.

#ifndef NOMINMAX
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
#include <winrt/base.h>

#include <d3d11_3.h>
#include <d3dcompiler.h>
// Windhawk's MinGW import library exports these SDK functions but its header omits them.
#ifdef __MINGW32__
struct D3D_SHADER_DATA {
    LPCVOID pBytecode;
    SIZE_T BytecodeLength;
};
extern "C" HRESULT WINAPI D3DCompressShaders(UINT, D3D_SHADER_DATA*, UINT, ID3DBlob**);
extern "C" HRESULT WINAPI D3DDecompressShaders(LPCVOID, SIZE_T, UINT, UINT, UINT*, UINT, ID3DBlob**, UINT*);
#endif

namespace liquid_glass {

#define UW_BUTTON_LENS_CAP 64
#define UW_STRINGIZE_IMPL(value) #value
#define UW_STRINGIZE(value) UW_STRINGIZE_IMPL(value)
constexpr size_t kMaxButtonLenses = UW_BUTTON_LENS_CAP;
#define UW_DOCK_CORNER_CAP 16
constexpr size_t kMaxDockCorners = UW_DOCK_CORNER_CAP;
#define UW_ELEVATION_LIGHT_TOP 56
#define UW_ELEVATION_LIGHT_BOTTOM 96
#define UW_ELEVATION_DARK_TOP 112
#define UW_ELEVATION_DARK_BOTTOM 52

struct LiquidSettings {
    float surface{1};
    float bezelWidth{16};
    float thickness{20};
    float refractiveIndex{1.5f};
    float refraction{1.0f};
    float aberration{0.25f};
    float blur{};
    float sharpRimBlur{0.25f};
    float bodySaturation{1.30f};
    float bodyBrightness{1.02f};
    float bodyTint{0.06f};
    float bodyTintR{1.0f};
    float bodyTintG{1.0f};
    float bodyTintB{1.0f};
    float bodyTintMode{};
    float lightAngle{-1.04719755f};
    float rimOpacity{0.4f};
    float rimSaturation{4.0f};
    float rimBounce{0.35f};
    float fresnel{0.25f};
    float dpiScale{1.0f};
    float padding0{}, lightDirX{}, lightDirY{}, padding3{};
};
static_assert(sizeof(LiquidSettings) == 25 * sizeof(float));

inline void ScaleLiquidSettings(LiquidSettings& value, float scale) {
    value.bezelWidth *= scale;
    value.thickness *= scale;
    value.dpiScale = scale;
}

inline void ResolveBodyTintTheme(LiquidSettings& value, bool dark) {
    if (value.bodyTintMode < 0.5f) {
        value.bodyTintR = dark ? 24.0f / 255.0f : 1.0f;
        value.bodyTintG = dark ? 26.0f / 255.0f : 1.0f;
        value.bodyTintB = dark ? 32.0f / 255.0f : 1.0f;
    }
}

inline void FastGaussianBoxRadii(float sigma, int (&radii)[3]) {
    float idealWidth = std::sqrt(4 * sigma * sigma + 1);
    int lowerWidth = static_cast<int>(idealWidth);
    if (lowerWidth % 2 == 0) --lowerWidth;
    int upperWidth = lowerWidth + 2;
    float idealLowerCount =
        (12 * sigma * sigma - 3 * lowerWidth * lowerWidth -
         12 * lowerWidth - 9) /
        (-4.0f * lowerWidth - 4);
    int lowerCount = static_cast<int>(idealLowerCount + 0.5f);
    for (int i = 0; i < 3; ++i)
        radii[i] = ((i < lowerCount ? lowerWidth : upperWidth) - 1) / 2;
}

// One pipeline per D3D11 device. The host supplies storage, scheduling, a
// serialized context, backdrop views and output targets. No capture or Present.
struct LiquidGlassCore {
    enum class BodyMode { Taskbar = 0, Composed = 3, Native = 4, Acrylic = 6 };
    struct LensConstants {
        float imageSize[2]{};
        float center[2]{};
        float halfSize[2]{};
        float radius{};
        LiquidSettings optics;
        float lensRects[kMaxButtonLenses][4]{};
        float lensTints[kMaxButtonLenses][4]{};
        float lensRadii[kMaxButtonLenses][4]{};
        float lensNativeRects[kMaxButtonLenses][4]{};
        float lensShapeParams[kMaxButtonLenses][4]{};
        float lensFades[kMaxButtonLenses][4]{};
        uint32_t lensCount{};
        float lensRefraction{};
        float alertTintOpacity{};
        float lensBlend{};
        uint32_t compositorClip{};
        float bodyMode{};
        float clipPadding[2]{};
        float bodyMaterialTint[4]{};
        float border[4]{};
        float borderWidth{};
        float pointerState[3]{};
        float outputOffset[4]{};
        float dockShape[4]{};
        float dockPolygons[4]{};
        float dockCorners[kMaxDockCorners][4]{};
        float dockFillets[kMaxDockCorners][4]{};
        struct DockMapLayout {
            UINT leftGroups{}, rightGroups{}, column{}, repeat{};
            UINT Width(UINT width) const {
                return width - 4 * (leftGroups + rightGroups) - repeat;
            }
        } map;
    };
    static_assert(sizeof(LensConstants) % 16 == 0);
    static_assert(offsetof(LensConstants, lensRects) == 128);
    static_assert(sizeof(LensConstants) ==
                  128 + 6 * 16 * kMaxButtonLenses + 96 + 16 + 16 + 2 * 16 * kMaxDockCorners + 16);

    struct CopyConstants {
        float offset[2]{};
        float scale[2]{};
    };
    static_assert(sizeof(CopyConstants) % 16 == 0);

    struct BlurConstants {
        float step[2]{};
        int radius{};
        float padding{};
    };
    static_assert(sizeof(BlurConstants) % 16 == 0);

    static constexpr char kShader[] = R"(
Texture2D<float4> backdrop : register(t0);
Texture2D<float4> blurredBackdrop : register(t1);
Texture2DArray<uint4> dockMap : register(t2);
SamplerState linearClamp : register(s0);
cbuffer Lens : register(b0) {
    float2 imageSize;
    float2 center;
    float2 halfSize;
    float radius;
    float surfaceProfile;
    float bezelWidth;
    float glassThickness;
    float refractiveIndex;
    float refraction;
    float aberration;
    float blurAmount;
    float sharpRimBlur;
    float bodySaturation;
    float bodyBrightness;
    float bodyTint;
    float bodyTintR;
    float bodyTintG;
    float bodyTintB;
    float bodyTintMode;
    float lightAngle;
    float rimOpacity;
    float rimSaturation;
    float rimBounce;
    float fresnel;
    float dpiScale;
    float opticsPadding0;
float lightDirX;
float lightDirY;
    float opticsPadding3;
    float4 lensRects[BUTTON_LENS_CAP];
    float4 lensTints[BUTTON_LENS_CAP];
    float4 lensRadii[BUTTON_LENS_CAP];
    float4 lensNativeRects[BUTTON_LENS_CAP];
    float4 lensShapeParams[BUTTON_LENS_CAP];
    float4 lensFades[BUTTON_LENS_CAP];
    uint lensCount;
    float lensRefraction;
    float alertTintOpacity;
    float lensBlend;
    uint compositorClip;
    float bodyMode;
    float2 clipPadding;
    float4 bodyMaterialTint;
    float4 border;
    float borderWidth;
    float3 pointerState;
    float4 outputOffset;
    float4 dockShape;
    float4 dockPolygons;
    float4 dockCorners[)" UW_STRINGIZE(UW_DOCK_CORNER_CAP) R"(];
    float4 dockFillets[)" UW_STRINGIZE(UW_DOCK_CORNER_CAP) R"(];
    uint leftGroups, rightGroups, profileColumn, profileRepeat;
};
cbuffer Copy : register(b1) {
    float2 copyOffset;
    float2 copyScale;
};
cbuffer Blur : register(b2) {
    float2 blurStep;
    int blurRadius;
    float blurPadding;
};
struct VertexOutput { float4 position : SV_Position; float2 uv : TEXCOORD0; };
VertexOutput vs(uint id : SV_VertexID) {
    VertexOutput output;
    output.uv = float2((id << 1) & 2, id & 2);
    output.position = float4(output.uv * float2(2, -2) + float2(-1, 1), 0, 1);
    return output;
}
float4 copyPs(VertexOutput input) : SV_Target {
    return backdrop.SampleLevel(linearClamp,
        copyOffset + input.uv * copyScale, 0);
}
float4 boxBlurPs(VertexOutput input) : SV_Target {
    float4 color = backdrop.SampleLevel(linearClamp, input.uv, 0);
    int i = 1;
    [loop] for (; i + 1 <= blurRadius; i += 2) {
        float2 offset = blurStep * (i + 0.5);
        color += 2.0 * backdrop.SampleLevel(linearClamp, input.uv + offset, 0);
        color += 2.0 * backdrop.SampleLevel(linearClamp, input.uv - offset, 0);
    }
    if (i <= blurRadius) {
        float2 offset = blurStep * i;
        color += backdrop.SampleLevel(linearClamp, input.uv + offset, 0);
        color += backdrop.SampleLevel(linearClamp, input.uv - offset, 0);
    }
    return color / (2 * blurRadius + 1);
}
float roundedDistanceFor(float2 p, float2 size, float cornerRadius) {
    float2 q = abs(p) - size + cornerRadius;
    return length(max(q, 0)) + min(max(q.x, q.y), 0) - cornerRadius;
}
float continuousDistanceFor(float2 p, float2 size, float cornerRadius) {
    float r = min(cornerRadius, min(size.x, size.y));
    float2 q = abs(p) - size + r;
    float2 v = max(q, 0);
    float norm = sqrt(sqrt(dot(v * v, v * v)));
    float2 n = v / max(norm, 0.0001);
    return (norm + min(max(q.x, q.y), 0) - r) /
            max(length(n * n * n), 0.59460356);
}
float continuousCoverage(float2 p, float2 size, float r) {
    float distance = continuousDistanceFor(p, size, r);
    if (distance <= -1) return 1;
    if (distance >= 1) return 0;
    float coverage = 0;
    [unroll] for (uint aaY = 0; aaY < 4; ++aaY)
        [unroll] for (uint aaX = 0; aaX < 4; ++aaX)
            coverage += continuousDistanceFor(
                p + (float2(aaX, aaY) + .5) / 4 - .5, size, r) <= 0 ? 1 : 0;
    return coverage / 16;
}
float softAbs(float value, float softness) {
    float magnitude = abs(value);
    if (magnitude >= softness) return magnitude;
    return magnitude * magnitude / (2 * softness) + softness * 0.5;
}
float softMax(float a, float b, float softness) {
    float blend = saturate(0.5 + 0.5 * (a - b) / softness);
    return lerp(b, a, blend) + softness * blend * (1 - blend);
}
float opticalDistanceFor(float2 p, float2 size, float cornerRadius) {
    float softness = max(2, min(cornerRadius * 0.5,
                                min(size.x, size.y) * 0.25));
    float2 q = float2(softAbs(p.x, softness), softAbs(p.y, softness)) -
               size + cornerRadius;
    return length(max(q, 0)) + min(softMax(q.x, q.y, softness), 0) -
           cornerRadius;
}
float roundedDistance(float2 p) {
    if (bodyMode != 0) return continuousDistanceFor(p, halfSize, radius);
    return roundedDistanceFor(p, halfSize, radius);
}
float arcDistance(float2 q, float r, float2 a, float2 b) {
    float turn = a.x * b.y - a.y * b.x;
    bool within = (a.x * q.y - a.y * q.x) * turn >= 0 && (q.x * b.y - q.y * b.x) * turn >= 0;
    return within ? abs(length(q) - r) : min(length(q - a * r), length(q - b * r));
}
float softMin(float a, float b, float softness) { return -softMax(-a, -b, softness); }
bool crossesRight(float2 e0, float2 e1, float2 q) {
    return (e0.y > q.y) != (e1.y > q.y) && q.x < e0.x + (q.y - e0.y) * (e1.x - e0.x) / (e1.y - e0.y);
}
float dockOutlineDistance(float2 pixel, bool optical) {
    float2 hullX = float2(center.x - halfSize.x, center.x + halfSize.x);
    float2 q = float2(pixel.x, dockShape.z * (pixel.y - center.y) + halfSize.y);
    float distance = 1e10;
    uint first = 0;
    for (uint polygon = 0; polygon < uint(dockShape.y); ++polygon) {
        uint end = first + uint(dockPolygons[polygon]);
        float shallow = 1e10, deep = -1e10, softness = 2;
        if (optical) {
            for (uint k = first; k < end; ++k) { shallow = min(shallow, dockCorners[k].y); deep = max(deep, dockCorners[k].y); }
            softness = max(2, min(radius * 0.5, (deep - shallow) * 0.125));
        }
        float4 last = dockCorners[end - 1];
        float2 previous = float2(lerp(hullX.x, hullX.y, last.z) + last.x, last.y), runStart = previous + dockFillets[end - 1].zw;
        float nearest = 1e10, across = 1e10, along = 1e10, exact = 1e10;
        bool inside = false;
        for (uint i = first; i < end; ++i) {
            float4 corner = dockCorners[i], fillet = dockFillets[i];
            float2 v = float2(lerp(hullX.x, hullX.y, corner.z) + corner.x, corner.y), a = v + fillet.xy, b = v + fillet.zw;
            float2 run = a - runStart, w = q - runStart;
            float wall = length(w - run * saturate(dot(w, run) / max(dot(run, run), 1e-12)));
            nearest = min(nearest, wall);
            if (optical) {
                bool side = abs(a.y - shallow) < 0.01 || abs(a.y - deep) < 0.01;
                if (abs(run.x) < abs(run.y) && max(v.y, previous.y) > 2 * halfSize.y - 0.01) across = softMin(across, wall, 2 * softness);
                else if (side && abs(run.y) < 0.01) along = softMin(along, wall, 2 * softness);
                else exact = min(exact, wall);
            }
            if (crossesRight(previous, v, q)) inside = !inside;
            float r = corner.w;
            if (r > 0) {
                float2 c = v + (fillet.xy + fillet.zw) / 2 * (1 + r * r / dot(fillet.xy, fillet.xy));
                float arc = arcDistance(q - c, r, (a - c) / r, (b - c) / r);
                nearest = min(nearest, arc);
                if (optical) exact = min(exact, arc);
                bool inTriangle = crossesRight(v, a, q) != crossesRight(a, b, q);
                if (crossesRight(b, v, q)) inTriangle = !inTriangle;
                if (inTriangle && length(q - c) > r) inside = !inside;
            }
            previous = v;
            runStart = b;
        }
        float depth = optical && nearest > radius ? max(min(softMin(along, across, softness), exact), radius) : nearest;
        distance = min(distance, inside ? -depth : nearest);
        first = end;
    }
    return distance;
}
bool dockFlare(float4 corner, float4 fillet) {
    return corner.w > 0 && corner.y > 2 * halfSize.y - 0.01 && fillet.x * fillet.w > fillet.y * fillet.z;
}
// Separate Body SDF for Edge arc flares: replaces each screen-edge concave flare with its end wall
// extended straight past the edge so refraction stays along the bar without folding at capture bounds,
// while leaving dockOutlineDistance bit-identical for all non-flare shapes and specular rims.
float dockBodyDistance(float2 pixel, int owner, out bool differs, out int hit) {
    float2 hullX = float2(center.x - halfSize.x, center.x + halfSize.x);
    float2 q = float2(pixel.x, dockShape.z * (pixel.y - center.y) + halfSize.y);
    float distance = 1e10, outline = 1e10, screenEdge = 2 * halfSize.y - 0.01;
    hit = 0;
    uint first = 0;
    for (uint polygon = 0; polygon < uint(dockShape.y); ++polygon) {
        uint end = first + uint(dockPolygons[polygon]);
        if (owner < 0 || int(polygon) == owner) {
            float shallow = 1e10, deep = -1e10;
            for (uint k = first; k < end; ++k) { shallow = min(shallow, dockCorners[k].y); deep = max(deep, dockCorners[k].y); }
            float softness = max(2, min(radius * 0.5, (deep - shallow) * 0.125));
            float4 last = dockCorners[end - 1], lastFillet = dockFillets[end - 1];
            float2 previous = float2(lerp(hullX.x, hullX.y, last.z) + last.x, last.y), runStart = previous + lastFillet.zw;
            bool previousFlare = dockFlare(last, lastFillet);
            float nearest = 1e10, across = 1e10, along = 1e10, exact = 1e10, dropped = 1e10, ray = 1e10, deepRun = 1e10;
            bool inside = false, toggled = false, beyondWall = false;
            for (uint i = first; i < end; ++i) {
                float4 corner = dockCorners[i], fillet = dockFillets[i];
                float2 v = float2(lerp(hullX.x, hullX.y, corner.z) + corner.x, corner.y), a = v + fillet.xy, b = v + fillet.zw;
                float2 run = a - runStart, w = q - runStart;
                float wall = length(w - run * saturate(dot(w, run) / max(dot(run, run), 1e-12)));
                bool side = abs(a.y - shallow) < 0.01 || abs(a.y - deep) < 0.01, flare = dockFlare(corner, fillet);
                bool pastEdge = min(v.y, previous.y) > screenEdge, outward = pastEdge && !(side && abs(run.y) < 0.01);
                if (outward) dropped = min(dropped, wall);
                else if (pastEdge) deepRun = min(deepRun, wall);
                else nearest = min(nearest, wall);
                if (abs(run.x) < abs(run.y) && max(v.y, previous.y) > 2 * halfSize.y - 0.01) across = softMin(across, wall, 2 * softness);
                else if (side && abs(run.y) < 0.01) along = softMin(along, wall, 2 * softness);
                else if (!outward) exact = min(exact, wall);
                if (crossesRight(previous, v, q)) {
                    if (outward) toggled = !toggled;
                    else inside = !inside;
                }
                if (flare && previous.y <= screenEdge || previousFlare && v.y <= screenEdge) {
                    float2 direction = v - previous, from = q - (flare ? a : runStart);
                    float t = dot(from, direction) / max(dot(direction, direction), 1e-12);
                    ray = min(ray, length(from - direction * (flare ? max(t, 0) : min(t, 0))));
                    beyondWall = beyondWall || direction.x * from.y < direction.y * from.x;
                    if (flare ? crossesRight(v, 2 * v - previous, q) : crossesRight(2 * previous - v, previous, q)) {
                        inside = !inside;
                        toggled = !toggled;
                    }
                }
                float r = corner.w;
                if (r > 0) {
                    float2 c = v + (fillet.xy + fillet.zw) / 2 * (1 + r * r / dot(fillet.xy, fillet.xy));
                    float arc = arcDistance(q - c, r, (a - c) / r, (b - c) / r);
                    if (flare) dropped = min(dropped, arc);
                    else {
                        nearest = min(nearest, arc);
                        exact = min(exact, arc);
                    }
                    bool inTriangle = crossesRight(v, a, q) != crossesRight(a, b, q);
                    if (crossesRight(b, v, q)) inTriangle = !inTriangle;
                    if (inTriangle && length(q - c) > r) {
                        if (flare) toggled = !toggled;
                        else inside = !inside;
                    }
                }
                previous = v;
                runStart = b;
                previousFlare = flare;
            }
            float soft = softMin(along, across, softness), outlineNearest = min(min(nearest, deepRun), dropped);
            float bodyNearest = min(beyondWall ? nearest : min(nearest, deepRun), ray);
            float outlineDepth = outlineNearest > radius ? max(min(soft, min(exact, dropped)), radius) : outlineNearest;
            float bodyDepth = bodyNearest > radius ? max(min(soft, min(exact, ray)), radius) : bodyNearest;
            float polyOutline = inside != toggled ? -outlineDepth : outlineNearest;
            float polyBody = inside ? -bodyDepth : bodyNearest;
            if (polyOutline < outline) {
                outline = polyOutline;
                distance = polyBody;
                hit = int(polygon);
            }
        }
        first = end;
    }
    differs = distance != outline;
    return distance;
}
bool nearFlare(float2 pixel, float depth, float margin) {
    float2 hullX = float2(center.x - halfSize.x, center.x + halfSize.x);
    float2 q = float2(pixel.x, dockShape.z * (pixel.y - center.y) + halfSize.y);
    uint count = 0;
    for (uint polygon = 0; polygon < uint(dockShape.y); ++polygon) count += uint(dockPolygons[polygon]);
    bool near = false;
    for (uint i = 0; i < count; ++i) {
        float4 corner = dockCorners[i], fillet = dockFillets[i];
        float2 v = float2(lerp(hullX.x, hullX.y, corner.z) + corner.x, corner.y);
        if (dockFlare(corner, fillet) && length(q - v) < length(float2(depth, length(fillet.xy))) + margin) {
            near = true;
            break;
        }
    }
    return near;
}
float dockDistance(float2 pixel) {
    if (bodyMode != 0 || dockShape.x == 0) return roundedDistance(pixel - center);
    return dockOutlineDistance(pixel, false);
}
float cornerValue(float2 p, float4 values) {
    return p.x < 0
        ? (p.y < 0 ? values.x : values.w)
        : (p.y < 0 ? values.y : values.z);
}
float roundedDistanceForCorners(float2 p, float2 size, float4 radii) {
    float cornerRadius = cornerValue(p, radii);
    return roundedDistanceFor(
        p, size, min(cornerRadius, min(size.x, size.y)));
}
float opticalDistanceForCorners(float2 p, float2 size, float4 radii) {
    float cornerRadius = cornerValue(p, radii);
    return opticalDistanceFor(
        p, size, min(cornerRadius, min(size.x, size.y)));
}
float ellipticalDistanceForCorners(float2 p, float2 size, float4 radiiX,
                                   float4 radiiY) {
    float2 cornerRadius = min(float2(cornerValue(p, radiiX),
                                    cornerValue(p, radiiY)), size);
    float2 outer = abs(p) - size;
    float2 corner = outer + cornerRadius;
    if (cornerRadius.x > 0 && cornerRadius.y > 0 &&
        corner.x > 0 && corner.y > 0) {
        float normalized = length(corner / cornerRadius);
        return (normalized - 1) * length(corner) / max(normalized, 0.0001);
    }
    return length(max(outer, 0)) + min(max(outer.x, outer.y), 0);
}
float2 fluidWarp(float2 p, float2 halfExt, float2 vel) {
    float rawSpeed = length(vel);
    float speed = min(rawSpeed, 1.0);
    if (speed <= 0.001) return p;
    float2 dir = vel / max(rawSpeed, 1e-4);
    float2 perp = float2(-dir.y, dir.x);
    float along = dot(p, dir);
    float across = dot(p, perp);
    float halfAlong = abs(dir.x) * halfExt.x + abs(dir.y) * halfExt.y;
    float u = clamp(along / max(halfAlong, 1.0), -1.0, 1.0);
    float alongScale = 1.0 + 0.14 * speed;
    float acrossScale = 1.0 - speed * (0.10 - 0.07 * u);
    return dir * (along / alongScale) + perp * (across / acrossScale);
}
float intersectedDistance(float2 pixel, float4 nativeRect,
                          float4 nativeRadiiX, float nativeYOverX,
                          float4 clipRect, float2 clipRadius, bool continuous,
                          float2 fluidVel) {
    float distance;
    if (nativeYOverX < 0) {
        if (clipRect.z <= 0 || clipRect.w <= 0) distance = 1e6;
        else {
            float4 hoverRadiiX = clipRadius.x;
            float4 hoverRadiiY = clipRadius.y;
            float d = ellipticalDistanceForCorners(pixel - clipRect.xy, clipRect.zw, hoverRadiiX, hoverRadiiY);
            if (nativeRect.z <= 0) distance = d;
            else {
                float blob = length(pixel - nativeRect.xy) - nativeRect.z;
                float k = max(nativeRect.w, 0.5);
                float h = saturate(0.5 + 0.5 * (blob - d) / k);
                distance = lerp(blob, d, h) - k * h * (1 - h);
            }
        }
    } else {
        float2 localNative = pixel - nativeRect.xy;
        bool hasFluid = dot(fluidVel, fluidVel) > 1e-6;
        if (hasFluid) localNative = fluidWarp(localNative, nativeRect.zw, fluidVel);
        float nativeDistance = continuous ? continuousDistanceFor(
            localNative, nativeRect.zw, cornerValue(localNative, nativeRadiiX)) :
            ellipticalDistanceForCorners(
            localNative, nativeRect.zw, nativeRadiiX,
            nativeRadiiX * nativeYOverX);
        if (hasFluid && all(abs(clipRect - nativeRect) < 0.5)) {
            distance = nativeDistance;
        } else {
            float4 clipRadiiX = clipRadius.x;
            float4 clipRadiiY = clipRadius.y;
            float clipDistance = ellipticalDistanceForCorners(
                pixel - clipRect.xy, clipRect.zw, clipRadiiX, clipRadiiY);
            distance = max(nativeDistance, clipDistance);
        }
    }
    return distance;
}
void surfaceProfileAt(float x, float profile, out float height, out float slope) {
    if (x >= 1) {
        height = profile >= 2.5 ? 1.1 : 1.0;
        slope = 0;
        return;
    }
    x = max(x, 0);
    float u = 1 - x;
    if (profile < 0.5) {
        height = sqrt(saturate(1 - u * u));
        slope = u / max(height, 0.01);
        return;
    }
    if (profile < 1.5) {
        float u2 = u * u;
        height = sqrt(sqrt(saturate(1 - u2 * u2)));
        slope = (u * u2) / max(height * height * height, 0.01);
        return;
    }
    if (profile < 2.5) {
        float c = sqrt(saturate(1 - u * u));
        height = 1 - c;
        slope = -u / max(c, 0.01);
        return;
    }
    float v = 1 - 2 * x;
    float v2 = v * v;
    float convex = sqrt(sqrt(saturate(1 - v2 * v2)));
    float dConvex = (2 * v * v2) / max(convex * convex * convex, 0.01);
    float c = sqrt(saturate(1 - u * u));
    float concave = 1 - c + 0.1;
    float dConcave = -u / max(c, 0.01);
    float blend = x * x * x * (x * (x * 6 - 15) + 10);
    float dBlend = 30 * x * x * u * u;
    height = lerp(convex, concave, blend);
    slope = lerp(dConvex, dConcave, blend) + (concave - convex) * dBlend;
}
float surfaceSlope(float x, float profile) {
    float height, slope;
    surfaceProfileAt(x, profile, height, slope);
    return slope;
}
struct Glass {
    float distance;
    float inside;
    float2 outNormal;
    float2 shift;
    float fresnel;
    float bezelEdge;
};
float fresnelTerm(float nz) {
    float t = saturate(1 - abs(nz));
    float t2 = t * t;
    return t2 * t2;
}
float2 snellShift(float2 gradOptical, float opticalInside, float bezel, float amount, float profile, out float normalZ) {
    float x = saturate(opticalInside / max(bezel, 0.5));
    float h, slope;
    surfaceProfileAt(x, profile, h, slope);
    float height = h * bezel;
    float3 normal = normalize(float3(gradOptical * slope, 1));
    normalZ = normal.z;
    float3 ray = refract(float3(0, 0, -1), normal, 1 / max(refractiveIndex, 1));
    return ray.xy * ((glassThickness + height) / max(-ray.z, 0.05)) * amount;
}
float2 safeNormalize(float2 v) {
    float len = length(v);
    return len > 1e-5 ? v / len : float2(0, 0);
}
// Single return avoids FXC warning X4000.
float glassField(float2 p, float2 halfExtent, float4 radii, bool optical) {
    float field;
    if (bodyMode == 0 && dockShape.x != 0) field = dockOutlineDistance(p + center, optical);
    else field = optical ? opticalDistanceForCorners(p, halfExtent, radii) :
                           roundedDistanceForCorners(p, halfExtent, radii);
    return field;
}
float2 glassFieldGrad(float2 p, float2 halfExtent, float4 radii, bool optical, float step) {
    return float2(
        glassField(p + float2(step, 0), halfExtent, radii, optical) -
        glassField(p - float2(step, 0), halfExtent, radii, optical),
        glassField(p + float2(0, step), halfExtent, radii, optical) -
        glassField(p - float2(0, step), halfExtent, radii, optical)) / (2 * step);
}
float bezelEdgeAt(float inside, float bezel) {
    return smoothstep(max(bezel, 0.5), 0, max(inside, 0));
}
Glass glassAt(float2 p, float2 halfExtent, float4 radii, float refractionAmount, float knownDistance) {
    Glass g = (Glass)0;
    g.distance = knownDistance;
    g.inside = -g.distance;
    float bezel = min(bezelWidth, min(halfExtent.x, halfExtent.y));
    float activeBezel = max(bezel, 0.5);
    g.bezelEdge = bezelEdgeAt(g.inside, bezel);
    float rimSpan = 2.0 * max(dpiScale, 1.0);
    bool needRim = g.inside > 0 && g.inside < rimSpan;
    float2 exactGrad = 0;
    if (needRim) {
        exactGrad = glassFieldGrad(p, halfExtent, radii, false, 0.5);
        g.outNormal = safeNormalize(exactGrad);
    }
    if (refractionAmount > 1e-4) {
        bool polygonDock = bodyMode == 0 && dockShape.x != 0;
        bool exactMatchesOptical = polygonDock && g.inside < radius - 1.5;
        float opticalInside = exactMatchesOptical ? g.inside : -glassField(p, halfExtent, radii, true);
        if (opticalInside < activeBezel) {
            float2 opticalGrad = (needRim && exactMatchesOptical)
                ? exactGrad
                : glassFieldGrad(p, halfExtent, radii, true, 1.0);
            if (polygonDock) {
                if (nearFlare(p + center, activeBezel + 2 + 0.75 * max(2, radius * 0.5), 2)) {
                    int owner = 0;
                    bool differs = false;
                    if (dockShape.y > 1.5) dockBodyDistance(p + center, -1, differs, owner);
                    float2 bodySlope = 0;
                    [loop] for (uint tap = 0; tap < 4; ++tap) {
                        float2 axis = tap < 2 ? float2(tap == 0 ? 1 : -1, 0) : float2(0, tap == 2 ? 1 : -1);
                        bool parts;
                        int hit;
                        bodySlope += axis * dockBodyDistance(p + center + axis, owner, parts, hit);
                        differs = differs || parts;
                    }
                    if (differs && any(bodySlope != 0))
                        opticalGrad = safeNormalize(bodySlope) * length(opticalGrad);
                }
            }
            float nz;
            g.shift = snellShift(opticalGrad, opticalInside, bezel, refractionAmount, surfaceProfile, nz);
            g.fresnel = fresnelTerm(nz);
        }
    } else if (fresnel > 1e-4 && g.inside > 0 && g.inside < activeBezel) {
        float slope = surfaceSlope(saturate(g.inside / activeBezel), surfaceProfile);
        g.fresnel = fresnelTerm(rsqrt(1 + slope * slope));
    }
    return g;
}
Glass glassAt(float2 p, float2 halfExtent, float4 radii, float refractionAmount) {
    Glass g = glassAt(p, halfExtent, radii, refractionAmount, glassField(p, halfExtent, radii, false));
    if (g.inside <= 0 || g.inside >= 2.0 * max(dpiScale, 1.0))
        g.outNormal = safeNormalize(glassFieldGrad(p, halfExtent, radii, false, 0.5));
    return g;
}
Glass glassAtIntersection(float2 pixel, float4 nativeRect,
                          float4 nativeRadiiX, float nativeYOverX,
                          float4 clipRect, float2 clipRadius,
                          float refractionAmount, bool continuous,
                          float profile, float bezelCap,
                          float knownDistance, float2 fluidVel) {
    Glass g = (Glass)0;
    g.distance = knownDistance;
    g.inside = -g.distance;
    float bezel = min(bezelWidth, min(clipRect.z, clipRect.w) * bezelCap);
    float activeBezel = max(bezel, 0.5);
    g.bezelEdge = bezelEdgeAt(g.inside, bezel);
    float rimSpan = 2.0 * max(dpiScale, 1.0);
    bool needRim = g.inside > 0 && g.inside < rimSpan;
    bool needRefract = refractionAmount > 1e-4 && g.inside < activeBezel;
    if (needRim || needRefract) {
        float e = 0.5;
        float2 grad = float2(
            intersectedDistance(pixel + float2(e, 0), nativeRect, nativeRadiiX,
                nativeYOverX, clipRect, clipRadius, continuous, fluidVel) -
            intersectedDistance(pixel - float2(e, 0), nativeRect, nativeRadiiX,
                nativeYOverX, clipRect, clipRadius, continuous, fluidVel),
            intersectedDistance(pixel + float2(0, e), nativeRect, nativeRadiiX,
                nativeYOverX, clipRect, clipRadius, continuous, fluidVel) -
            intersectedDistance(pixel - float2(0, e), nativeRect, nativeRadiiX,
                nativeYOverX, clipRect, clipRadius, continuous, fluidVel)) / (2 * e);
        if (needRim) g.outNormal = safeNormalize(grad);
        if (needRefract) {
            float nz;
            g.shift = snellShift(grad, g.inside, bezel, refractionAmount, profile, nz);
            g.fresnel = fresnelTerm(nz);
        }
    }
    if (!needRefract && fresnel > 1e-4 && g.inside > 0 && g.inside < activeBezel) {
        float slope = surfaceSlope(saturate(g.inside / activeBezel), profile);
        g.fresnel = fresnelTerm(rsqrt(1 + slope * slope));
    }
    return g;
}
float2 boundedSample(float2 original, float2 candidate) {
    float fade = max(2 * dpiScale, 0.5);
    float2 shift = candidate - original;
    float2 edge = clamp(candidate, 0, imageSize);
    float2 width = min(abs(edge - original), fade + abs(shift.yx));
    return lerp(edge, original, smoothstep(0, max(width, 0.5), abs(candidate - edge)));
}
float boundaryHome(float2 original, float2 candidate) {
    float fade = max(2 * dpiScale, 0.5);
    float2 shift = candidate - original;
    float2 outside = max(0.5 - candidate, candidate - (imageSize - 0.5));
    float2 room = max(shift > 0 ? imageSize - original : original, 0.5);
    float2 axes = (1 - smoothstep(0.5, 1, (fade + abs(shift.yx)) / room)) *
                  smoothstep(0, fade, outside);
    return max(axes.x, axes.y);
}
float2 backdropUV(float2 pixel) {
#ifdef FRAME_SNAPSHOT
    // A pooled frame snapshot may be larger than the live strip. Clamp
    // bilinear taps to the last valid texel, not the allocation boundary.
    return clamp(pixel, 0.5, imageSize - 0.5) * lensRects[3].xy;
#else
    return pixel / imageSize;
#endif
}
float3 sampleTexture(Texture2D<float4> source, float2 original, float2 candidate) {
    float4 value = source.SampleLevel(linearClamp, backdropUV(candidate), 0);
    return value.a < 0.1 ? source.SampleLevel(linearClamp, backdropUV(original), 0).rgb : value.rgb;
}
// Single returns avoid FXC warning X4000.
float3 sampleBackdrop(float2 original, float2 candidate, float blurMix) {
    float3 result;
    if (blurAmount <= 0.001 || blurMix <= 0.001) result = sampleTexture(backdrop, original, candidate);
    else if (blurMix >= 0.999) result = sampleTexture(blurredBackdrop, original, candidate);
    else result = lerp(sampleTexture(backdrop, original, candidate),
                       sampleTexture(blurredBackdrop, original, candidate), blurMix);
    return result;
}
float4 controlTrackColor(float2 pt, uint index) {
    float4 result = 0;
    if (index < min(lensCount, BUTTON_LENS_CAP) && lensShapeParams[index].w > 5.5) {
        float4 rect = lensNativeRects[index];
        float r = min(lensRadii[index].x, min(rect.z, rect.w));
        float d = roundedDistanceFor(pt - rect.xy, rect.zw, r);
        float mask = 1 - smoothstep(-0.75, 0.75, d);
        if (mask > 0) {
            float4 tint = lensTints[index];
            if (lensShapeParams[index].w < 6.5) {
                result = float4(tint.rgb, tint.a * mask);
            } else {
                float3 baseRgb = float3(137, 137, 143) / 255.0;
                float baseA = 0.4;
                float frac = saturate(lensFades[index].y);
                bool rtl = lensFades[index].z > 0.5;
                float fillX = rtl ? lerp(rect.x + rect.z, rect.x - rect.z, frac)
                                  : lerp(rect.x - rect.z, rect.x + rect.z, frac);
                float filled = rtl ? smoothstep(fillX - 0.75, fillX + 0.75, pt.x)
                                   : 1 - smoothstep(fillX - 0.75, fillX + 0.75, pt.x);
                float fillA = tint.a * filled;
                float outA = fillA + baseA * (1 - fillA);
                float3 outRgb = outA > 1e-4 ? (tint.rgb * fillA + baseRgb * baseA * (1 - fillA)) / outA : baseRgb;
                result = float4(outRgb, outA * mask);
            }
        }
    }
    return result;
}
float3 sampleRefracted(float2 pixel, float2 shift, float blurMix, uint trackIndex) {
    float2 candidate = pixel + shift;
    float2 samplePixel = boundedSample(pixel, candidate);
    float3 color = sampleBackdrop(pixel, samplePixel, blurMix);
    float home = boundaryHome(pixel, candidate);
    if (home > 0) {
        float3 own = sampleBackdrop(pixel, pixel, blurMix);
        color = lerp(color, own, home);
    }
    if (trackIndex < BUTTON_LENS_CAP) {
        float4 track = controlTrackColor(samplePixel, trackIndex);
        if (track.a > 0) color = lerp(color, track.rgb, track.a);
    }
    return color;
}
// Single return avoids FXC warning X4000.
float3 refractedBackdrop(float2 pixel, Glass g, float blurMix, uint trackIndex) {
    float effectiveBlur = blurMix * (1 - g.bezelEdge * sharpRimBlur);
    float spread = aberration * 0.30;
    float3 color;
    if (spread <= 0.001 || dot(g.shift, g.shift) <= 1e-4) {
        color = sampleRefracted(pixel, g.shift, effectiveBlur, trackIndex);
    } else {
        float3 r = sampleRefracted(pixel, g.shift * (1 - spread), effectiveBlur, trackIndex);
        float3 gc = sampleRefracted(pixel, g.shift, effectiveBlur, trackIndex);
        float3 b = sampleRefracted(pixel, g.shift * (1 + spread), effectiveBlur, trackIndex);
        color = float3(r.r, gc.g, b.b);
    }
    return color;
}
float3 applyBodyGrade(float3 color, float saturation, float brightness, float tint, float3 tintColor) {
    if (abs(saturation - 1.0) > 0.001) {
        float luma = dot(color, float3(0.2126, 0.7152, 0.0722));
        color = saturate(lerp(luma, color, saturation));
    }
    if (abs(brightness - 1.0) > 0.001)
        color = saturate(color * brightness);
    if (tint > 0.001) {
        float tintLuma = dot(tintColor, float3(0.2126, 0.7152, 0.0722));
        float tintChroma = max(tintColor.r, max(tintColor.g, tintColor.b)) -
                           min(tintColor.r, min(tintColor.g, tintColor.b));
        float dyeWeight = saturate(max(1.0 - tintLuma, tintChroma)) * 0.80;
        color = lerp(color, lerp(tintColor, color * tintColor, dyeWeight), tint);
    }
    return color;
}
float rimStrength(Glass g) {
    float t = g.inside / max(dpiScale, 1.0);
    float rim = sqrt(saturate(1 - (1 - t) * (1 - t)));
    if (rim <= 0) return 0;
    float2 lightDir = (lightDirX != 0 || lightDirY != 0)
        ? float2(lightDirX, lightDirY)
        : float2(cos(lightAngle), sin(lightAngle));
    float d = -dot(float2(g.outNormal.x, -g.outNormal.y), lightDir);
    float alignment = max(0, d) + max(0, -d) * rimBounce;
    return alignment * rim;
}
float3 applySpecular(float3 color, float grazing, float s, float opacity, float saturation, float fresnelStrength) {
    if (fresnelStrength > 0.001 && grazing > 0.001)
        color = lerp(color, 1.0, saturate(grazing * fresnelStrength * 0.35));
    if (s <= 0) return color;
    float specAlpha = s * s;
    float luma = dot(color, float3(0.2126, 0.7152, 0.0722));
    float3 saturated = saturate(lerp(luma, color, saturation));
    color = lerp(color, saturated, specAlpha);
    color = lerp(color, float3(s, s, s), saturate(specAlpha * opacity));
    return color;
}
float buttonPairMergeK(float4 clip0, float4 native0, float4 clipJ, float op0, float opJ, float maxK) {
    float scale = max(dpiScale, 1.0);
    float diff = max(length(clip0.xy - clipJ.xy),
                     max(abs(clip0.z - clipJ.z), abs(clip0.w - clipJ.w)));
    float align = smoothstep(0.5 * scale, 10.0 * scale, diff);
    float2 rectGapXY = abs(clip0.xy - clipJ.xy) - (clip0.zw + clipJ.zw);
    float effGap = max(rectGapXY.x, rectGapXY.y);
    if (native0.z > 0) {
        float2 blobOut = max(abs(native0.xy - clipJ.xy) - clipJ.zw, 0.0);
        effGap = min(effGap, length(blobOut) - native0.z);
    }
    float proximity = 1.0 - smoothstep(1.0 * scale, 3.8 * scale, effGap);
    return min(max(clip0.w, clipJ.w) * 0.65, maxK) * min(op0, opJ) * align * proximity;
}
bool buttonPairNested(float4 clip0, float4 clipJ) {
    float pad = 2.0 * max(dpiScale, 1.0);
    return (clip0.x - clip0.z > clipJ.x - clipJ.z + pad) &&
           (clip0.x + clip0.z < clipJ.x + clipJ.z - pad);
}
float buttonPairDistance(float2 pixel, float dA, float dB, float envTop, float envBot, float kJ) {
    float dMin = min(dA, dB);
    float result = dMin;
    if (kJ > 0.001) {
        float h = saturate(0.5 + 0.5 * (dB - dA) / kJ);
        float dSmooth = lerp(dB, dA, h) - kJ * h * (1.0 - h);
        float dVert = abs(pixel.y - 0.5 * (envTop + envBot)) - 0.5 * (envBot - envTop);
        result = min(dMin, max(dSmooth, dVert));
    }
    return result;
}
float mergedButtonDistance(float2 pixel, uint nearMask, float op0, float maxK) {
    float4 clip0 = lensRects[0];
    float4 native0 = lensNativeRects[0];
    float4 shape0 = lensShapeParams[0];
    float dAcc = intersectedDistance(pixel, native0, lensRadii[0], shape0.x,
                                     clip0, shape0.yz, false, 0);
    float envTop = clip0.y - clip0.w;
    float envBot = clip0.y + clip0.w;
    uint count = min(lensCount, BUTTON_LENS_CAP);
    [loop] for (uint j = 1; j < count; ++j) {
        if ((nearMask & (1u << j)) == 0) continue;
        float opJ = 1 - saturate(lensFades[j].x);
        float4 clipJ = lensRects[j];
        float4 shapeJ = lensShapeParams[j];
        float dJ = intersectedDistance(pixel, lensNativeRects[j], lensRadii[j], shapeJ.x,
                                       clipJ, shapeJ.yz, false, 0);
        float kJ = buttonPairMergeK(clip0, native0, clipJ, op0, opJ, maxK);
        envTop = min(envTop, clipJ.y - clipJ.w);
        envBot = max(envBot, clipJ.y + clipJ.w);
        dAcc = buttonPairDistance(pixel, dAcc, dJ, envTop, envBot, kJ);
    }
    return dAcc;
}
float4 shadePixel(float2 pixel, float distance, bool baked, uint4 opticalSample) {
    float2 p = pixel - center;
    bool lensesOnly = outputOffset.z > 0.5;
    // Runtime already has the compositor's animated rounded clip. Sampled
    // shader bounds can reach the layout target before native motion starts;
    // a second mask would cut away the still-visible part of the dock.
    if (!compositorClip && bodyMode == 0 && distance > 0) return 0;
    if (bodyMode == 3 && distance > 1 && !lensesOnly) return 0;
    float4 original = backdrop.SampleLevel(linearClamp, backdropUV(pixel), 0);
    if (original.a <= 0.001 && !lensesOnly) return 0;

    float coverage = 0;
    float3 buttonColor = 0;
    float panelBorder = 0;
    float shadowAlpha = 0;
    bool trackHit = false;
    bool mergedHandled = false;
    uint count = min(lensCount, BUTTON_LENS_CAP);
    if (bodyMode == 0 && count > 1 && lensShapeParams[0].w < 0.5 && lensShapeParams[0].x < 0) {
        float op0 = 1 - saturate(lensFades[0].x);
        if (op0 > 0.001) {
            float scale = max(dpiScale, 1.0);
            float maxK = 14.0 * scale;
            float4 clip0 = lensRects[0];
            float4 native0 = lensNativeRects[0];
            float blobPad = native0.z > 0 ? 0.25 * max(native0.w, 0.5) : 0.0;
            float mergePad = maxK + blobPad + 3.0;
            float2 cd0 = abs(pixel - clip0.xy) - clip0.zw;
            bool inHover = cd0.x <= mergePad && cd0.y <= mergePad;
            if (!inHover && native0.z > 0) {
                float2 bd0 = abs(pixel - native0.xy) - (native0.z + mergePad);
                inHover = bd0.x <= 0 && bd0.y <= 0;
            }
            if (inHover) {
                uint nearMask = 0;
                [loop] for (uint j = 1; j < count; ++j) {
                    if (lensShapeParams[j].w >= 0.5 || lensShapeParams[j].x < 0) continue;
                    if (1 - saturate(lensFades[j].x) <= 0.001) continue;
                    float4 clipJ = lensRects[j];
                    if (buttonPairNested(clip0, clipJ)) continue;
                    float2 cdJ = abs(pixel - clipJ.xy) - clipJ.zw;
                    if (cdJ.x <= maxK + 3.0 && cdJ.y <= maxK + 3.0) nearMask |= (1u << j);
                }
                if (nearMask != 0) {
                    float4 shape0 = lensShapeParams[0];
                    float dAcc = intersectedDistance(pixel, native0, lensRadii[0], shape0.x,
                                                     clip0, shape0.yz, false, 0);
                    float4 tint0 = lensTints[0];
                    float accOp = op0;
                    float accAlpha = saturate(alertTintOpacity * tint0.a);
                    float3 accTintPremul = tint0.rgb * accAlpha;
                    float3 accTintRgb = tint0.rgb;
                    float accHalf = min(clip0.z, clip0.w);
                    float accRimScale = lensFades[0].w;
                    float accDark = lensFades[0].z;
                    float insideMax = (1.0 - smoothstep(0.5, 2.5, dAcc)) * op0;
                    float envTop = clip0.y - clip0.w;
                    float envBot = clip0.y + clip0.w;
                    [loop] for (uint j = 1; j < count; ++j) {
                        if ((nearMask & (1u << j)) == 0) continue;
                        float opJ = 1 - saturate(lensFades[j].x);
                        float4 clipJ = lensRects[j];
                        float4 shapeJ = lensShapeParams[j];
                        float dJ = intersectedDistance(pixel, lensNativeRects[j], lensRadii[j], shapeJ.x,
                                                       clipJ, shapeJ.yz, false, 0);
                        float kJ = buttonPairMergeK(clip0, native0, clipJ, op0, opJ, maxK);
                        envTop = min(envTop, clipJ.y - clipJ.w);
                        envBot = max(envBot, clipJ.y + clipJ.w);
                        float dNext = buttonPairDistance(pixel, dAcc, dJ, envTop, envBot, kJ);
                        float blendK = kJ > 0.001 ? kJ : 1.5 * scale;
                        float h = saturate(0.5 + 0.5 * (dJ - dAcc) / blendK);
                        float wA = h * accOp;
                        float wB = (1.0 - h) * opJ;
                        float tintBlend = wA / max(wA + wB, 1e-6);
                        float4 tintJ = lensTints[j];
                        float aJ = saturate(alertTintOpacity * tintJ.a);
                        accAlpha = lerp(aJ, accAlpha, tintBlend);
                        accTintPremul = lerp(tintJ.rgb * aJ, accTintPremul, tintBlend);
                        accTintRgb = lerp(tintJ.rgb, accTintRgb, tintBlend);
                        accHalf = lerp(min(clipJ.z, clipJ.w), accHalf, tintBlend);
                        accRimScale = lerp(lensFades[j].w, accRimScale, tintBlend);
                        accDark = lerp(lensFades[j].z, accDark, tintBlend);
                        accOp = lerp(opJ, accOp, h);
                        insideMax = max(insideMax, (1.0 - smoothstep(0.5, 2.5, dJ)) * opJ);
                        dAcc = dNext;
                    }
                    if (dAcc <= 0.5) {
                        Glass item = (Glass)0;
                        item.distance = dAcc;
                        item.inside = -dAcc;
                        float bezel = min(bezelWidth, accHalf);
                        float activeBezel = max(bezel, 0.5);
                        item.bezelEdge = bezelEdgeAt(item.inside, bezel);
                        float rimSpan = 2.0 * scale;
                        bool needRim = item.inside > 0 && item.inside < rimSpan;
                        bool needRefract = lensRefraction > 1e-4 && item.inside < activeBezel;
                        if (needRim || needRefract) {
                            float e = 0.5;
                            float2 grad = float2(
                                mergedButtonDistance(pixel + float2(e, 0), nearMask, op0, maxK) -
                                mergedButtonDistance(pixel - float2(e, 0), nearMask, op0, maxK),
                                mergedButtonDistance(pixel + float2(0, e), nearMask, op0, maxK) -
                                mergedButtonDistance(pixel - float2(0, e), nearMask, op0, maxK)) / (2 * e);
                            if (needRim) item.outNormal = safeNormalize(grad);
                            if (needRefract) {
                                float nz;
                                item.shift = snellShift(grad, item.inside, bezel, lensRefraction, surfaceProfile, nz);
                                item.fresnel = fresnelTerm(nz);
                            }
                        }
                        if (!needRefract && fresnel > 1e-4 && item.inside > 0 && item.inside < activeBezel) {
                            float slope = surfaceSlope(saturate(item.inside / activeBezel), surfaceProfile);
                            item.fresnel = fresnelTerm(rsqrt(1 + slope * slope));
                        }
                        float itemMask = 1 - smoothstep(-1.5, 0.5, item.distance);
                        if (itemMask > 0) {
                            float3 itemColor = refractedBackdrop(pixel, item, 1.0, BUTTON_LENS_CAP);
                            itemColor = applyBodyGrade(itemColor, bodySaturation, bodyBrightness,
                                bodyTint, float3(bodyTintR, bodyTintG, bodyTintB));
                            itemColor = applySpecular(itemColor, item.fresnel, rimStrength(item),
                                rimOpacity, rimSaturation, fresnel);
                            float3 mergedTintRgb = accAlpha > 1e-4 ? accTintPremul / accAlpha : accTintRgb;
                            float itemOpacity = lensBlend;
                            itemColor = lerp(itemColor, mergedTintRgb, accAlpha);
                            if (accRimScale > 0.001) {
                                float rw = max(accRimScale * 0.5, 0.75);
                                float band = smoothstep(-rw - 0.75, -rw, item.distance);
                                float t = saturate((pixel.y - envTop) / max(envBot - envTop, 1.0));
                                bool dark = accDark > 0.5;
                                float rimA = band * lerp(dark ? ELEVATION_DARK_TOP : ELEVATION_LIGHT_TOP,
                                                         dark ? ELEVATION_DARK_BOTTOM : ELEVATION_LIGHT_BOTTOM, t) / 255.0;
                                float tintChroma = max(mergedTintRgb.r, max(mergedTintRgb.g, mergedTintRgb.b)) -
                                                   min(mergedTintRgb.r, min(mergedTintRgb.g, mergedTintRgb.b));
                                float3 rimColor = lerp(dark ? 1.0 : 0.0, saturate(mergedTintRgb * 1.25),
                                                       saturate(tintChroma * accAlpha * 2.0));
                                float outOpacity = lerp(itemOpacity, 1.0, rimA);
                                itemColor = (itemColor * itemOpacity * (1.0 - rimA) + rimColor * rimA) / max(outOpacity, 1e-6);
                                itemOpacity = outOpacity;
                            }
                            float effectiveOp = max(accOp, insideMax);
                            buttonColor = itemColor;
                            coverage = itemMask * effectiveOp * itemOpacity;
                            mergedHandled = true;
                        }
                    }
                }
            }
        }
    }
    float hoverW = 0;
    float hoverOpacity = 0;
    float3 hoverColor = 0;
    [loop] for (uint i = 0; !mergedHandled && i < count; ++i) {
        float nativeOpacity = 1 - saturate(lensFades[i].x);
        if (nativeOpacity <= 0) continue;
        float4 clipRect = lensRects[i];
        float4 nativeRect = lensNativeRects[i];
        float4 shapeParams = lensShapeParams[i];
        float kind = shapeParams.w;
        if (kind > 5.5) {
            float2 td = abs(pixel - nativeRect.xy) - nativeRect.zw;
            if (td.x > 1.0 || td.y > 1.0) continue;
            float4 track = controlTrackColor(pixel, i);
            if (track.a <= 0) continue;
            buttonColor = track.rgb;
            coverage = track.a * nativeOpacity;
            trackHit = true;
            break;
        }
        float2 fluidVel = (kind > 1.5 && kind < 3.5) ? lensFades[i].zw : 0;
        bool hasFluid = dot(fluidVel, fluidVel) > 1e-6;
        if (kind >= 2.5) {
            float pad = 12.0 * dpiScale + 1.5;
            float2 bd = abs(pixel - nativeRect.xy) - nativeRect.zw;
            if (bd.x > pad || bd.y > pad) continue;
        } else if (shapeParams.x >= 0) {
            float pad = hasFluid ? max(nativeRect.z, nativeRect.w) * 0.18 + 2.0 : 1.5;
            float2 cd = abs(pixel - clipRect.xy) - clipRect.zw;
            if (cd.x > pad || cd.y > pad) continue;
        } else {
            float kPad = nativeRect.z > 0 ? 0.25 * max(nativeRect.w, 0.5) + 1.5 : 1.5;
            float2 cd = abs(pixel - clipRect.xy) - clipRect.zw;
            if (nativeRect.z <= 0) {
                if (cd.x > kPad || cd.y > kPad) continue;
            } else {
                float2 bd = abs(pixel - nativeRect.xy) - (nativeRect.z + kPad);
                if ((cd.x > kPad || cd.y > kPad) && (bd.x > 0 || bd.y > 0)) continue;
            }
        }
        float itemDistance = intersectedDistance(
            pixel, nativeRect, lensRadii[i], shapeParams.x,
            clipRect, shapeParams.yz, kind == 1, fluidVel);
        if (kind >= 2.5 && kind <= 5.5 && itemDistance < 10 * dpiScale) {
            float2 sp = pixel - nativeRect.xy - float2(0, dpiScale);
            if (hasFluid) sp = fluidWarp(sp, nativeRect.zw, fluidVel);
            float sr = min(lensRadii[i].x, min(nativeRect.z, nativeRect.w));
            float sd = roundedDistanceFor(sp, nativeRect.zw, sr);
            float sa = (1 - smoothstep(-1, 2 * dpiScale, sd)) * (kind > 4.5 ? 0.08 : 0.10) * nativeOpacity;
            shadowAlpha = max(shadowAlpha, sa);
        }
        if (itemDistance > (kind == 1 ? 1 : 0.5)) continue;
        float press = saturate(lensFades[i].y);
        float ctrlBezelCap = kind == 4 ? 0.85 : 1.0;
        float ctrlRefraction = (kind == 3 || kind == 4) ? lensRefraction * lerp(0.4, 0.9, press)
                             : kind == 5 ? lensRefraction * 0.7
                             : lensRefraction;
        float ctrlBlur = kind == 4 ? 0.0 : kind == 3 ? 0.12 : 1.0;
        float ctrlRimOpacity = kind == 3 ? min(rimOpacity * 1.25, 1.0)
                             : kind == 5 ? rimOpacity * 0.5
                             : rimOpacity;
        float ctrlRimSat = kind == 3 ? rimSaturation * 1.5
                         : kind == 4 ? rimSaturation * 1.75
                         : rimSaturation;
        Glass item = glassAtIntersection(
            pixel, nativeRect, lensRadii[i], shapeParams.x,
            clipRect, shapeParams.yz, ctrlRefraction, kind == 1, surfaceProfile, ctrlBezelCap, itemDistance, fluidVel);
        float itemMask = 1 - smoothstep(-1.5, 0.5, item.distance);
        if (kind == 1) {
            float2 panelPoint = pixel - nativeRect.xy;
            itemMask = continuousCoverage(panelPoint, nativeRect.zw, cornerValue(panelPoint, lensRadii[i]));
            float2 clipCoverage = saturate(clipRect.zw - abs(pixel - clipRect.xy) + .5);
            itemMask *= clipCoverage.x * clipCoverage.y;
            if (borderWidth > 0)
                panelBorder = itemMask * border.a * smoothstep(-borderWidth - 0.5, -borderWidth + 0.5,
                    continuousDistanceFor(panelPoint, nativeRect.zw, cornerValue(panelPoint, lensRadii[i])));
        }
        if (itemMask <= 0) continue;
        uint trackIndex = (kind == 3 || kind == 4) ? (i + 1) : BUTTON_LENS_CAP;
        float3 itemColor = refractedBackdrop(pixel, item, ctrlBlur, trackIndex);
        itemColor = applyBodyGrade(itemColor, bodySaturation, bodyBrightness,
            bodyTint, float3(bodyTintR, bodyTintG, bodyTintB));
        float ctrlFresnel = kind == 5 ? fresnel * 0.5 : fresnel;
        itemColor = applySpecular(itemColor, item.fresnel, rimStrength(item), ctrlRimOpacity, ctrlRimSat, ctrlFresnel);
        if ((kind == 3 || kind == 4) && press > 0) {
            float rimBand = 1 - smoothstep(0, max(nativeRect.w * 0.7, 1), item.inside);
            float vy = (pixel.y - nativeRect.y) / max(nativeRect.w, 1);
            itemColor = lerp(itemColor, 0, saturate(-vy) * rimBand * 0.09 * press);
            itemColor = lerp(itemColor, 1, saturate(vy) * rimBand * 0.09 * press);
        }
        if (pointerState.z > 0.001 && kind >= 1.5 && kind <= 5.5) {
            float2 ptrOut = max(abs(pointerState.xy - nativeRect.xy) - nativeRect.zw, 0.0);
            float nearPad = max(dpiScale * 14.0, min(nativeRect.z, nativeRect.w) * 0.65);
            float proximity = 1.0 - smoothstep(0.0, nearPad, length(ptrOut));
            if (proximity > 0.001) {
                float shimmerRadius = max(max(nativeRect.z, nativeRect.w) * 1.15, 36.0 * dpiScale);
                float dist = length(pixel - pointerState.xy) / shimmerRadius;
                float glow = exp(-dist * dist * 2.4);
                float rimCatch = 1.0 + item.bezelEdge * 0.85;
                float baseAmt = kind > 4.5 ? 0.09 : (kind > 2.5 ? 0.10 : 0.12);
                float pressAmt = kind > 4.5 ? 0.15 : (kind > 2.5 ? 0.20 : 0.24);
                float shimmer = saturate(glow * rimCatch * lerp(baseAmt, pressAmt, press) * proximity * pointerState.z);
                itemColor = lerp(itemColor, 1.0, shimmer);
            }
        }
        float stateAlpha = saturate(alertTintOpacity * lensTints[i].a);
        float itemOpacity = lensBlend;
        if (kind >= 2) {
            // Composite state over glass over track. Only the glass fades with
            // Panel opacity. The knob, selection and focus remain legible at zero.
            float4 track = 0;
            if (trackIndex < BUTTON_LENS_CAP && itemOpacity < 1)
                track = controlTrackColor(pixel, trackIndex);
            float trackAlpha = track.a * (1 - itemOpacity);
            float3 premul = itemColor * itemOpacity + track.rgb * trackAlpha;
            itemOpacity = lerp(itemOpacity + trackAlpha, 1, stateAlpha);
            itemColor = lerp(premul, lensTints[i].rgb, stateAlpha) / max(itemOpacity, 1e-6);
        } else {
            itemColor = lerp(itemColor, lensTints[i].rgb, stateAlpha);
        }
        if (kind == 1 && shadowAlpha > 0) itemColor *= 1 - shadowAlpha;
        if (shapeParams.x < 0 || (kind < 0.5 && lensFades[i].w > 0.001)) {
            float w = max(lensFades[i].w * 0.5, 0.75);
            float band = smoothstep(-w - 0.75, -w, item.distance);
            float t = saturate((pixel.y - (clipRect.y - clipRect.w)) / max(2 * clipRect.w, 1));
            bool dark = lensFades[i].z > 0.5;
            float rimA = band * lerp(dark ? ELEVATION_DARK_TOP : ELEVATION_LIGHT_TOP,
                                     dark ? ELEVATION_DARK_BOTTOM : ELEVATION_LIGHT_BOTTOM, t) / 255.0;
            float tintChroma = max(lensTints[i].r, max(lensTints[i].g, lensTints[i].b)) -
                               min(lensTints[i].r, min(lensTints[i].g, lensTints[i].b));
            float3 rimColor = lerp(dark ? 1.0 : 0.0, saturate(lensTints[i].rgb * 1.25),
                                   saturate(tintChroma * stateAlpha * 2.0));
            float outOpacity = lerp(itemOpacity, 1.0, rimA);
            itemColor = (itemColor * itemOpacity * (1.0 - rimA) + rimColor * rimA) / max(outOpacity, 1e-6);
            itemOpacity = outOpacity;
        }
        float w = itemMask * nativeOpacity;
        if (i == 0 && kind < 0.5 && w < 0.999 && lensCount > 1) {
            hoverW = w;
            hoverOpacity = itemOpacity;
            hoverColor = itemColor;
            buttonColor = itemColor;
            coverage = w * itemOpacity;
            continue;
        }
        if (hoverW > 0) {
            float outW = max(hoverW, w);
            float blend = hoverW / max(outW, 1e-6);
            buttonColor = lerp(itemColor, hoverColor, blend);
            coverage = lerp(itemOpacity, hoverOpacity, blend) * outW;
        } else {
            buttonColor = itemColor;
            coverage = w * itemOpacity;
        }
        break;
    }
    if (lensesOnly) {
        if (trackHit) {
            float outA = shadowAlpha + coverage * (1 - shadowAlpha);
            return float4(buttonColor * coverage * (1 - shadowAlpha), outA);
        }
        float outA = coverage + shadowAlpha * (1 - coverage);
        return float4(buttonColor * coverage, outA);
    }

    float3 color = buttonColor;
    if (coverage < 0.999) {
        float3 dockColor = original.rgb;
        if (bodyMode < 2.5) {
            Glass dock = (Glass)0;
            float shine;
            if (baked) {
                dock.shift = asfloat(opticalSample.xy);
                dock.bezelEdge = bezelEdgeAt(-distance, min(bezelWidth, min(halfSize.x, halfSize.y)));
                dock.fresnel = f16tof32(opticalSample.w & 0xffff);
                shine = f16tof32(opticalSample.w >> 16);
            } else {
                float4 dockRadii = float4(radius, radius, radius, radius);
                float dockDist = bodyMode == 0 ? distance : glassField(p, halfSize, dockRadii, false);
                dock = glassAt(p, halfSize, dockRadii, refraction, dockDist);
                shine = rimStrength(dock);
            }
            dockColor = refractedBackdrop(pixel, dock, 1.0, BUTTON_LENS_CAP);
            dockColor = applyBodyGrade(dockColor, bodySaturation, bodyBrightness, bodyTint,
                                       float3(bodyTintR, bodyTintG, bodyTintB));
            dockColor = applySpecular(dockColor, dock.fresnel, shine, rimOpacity, rimSaturation, fresnel);
        }
        color = lerp(dockColor, buttonColor, coverage);
    }
    color = lerp(color, border.rgb, panelBorder);

    float mask = bodyMode == 3 ? continuousCoverage(p, halfSize, radius) :
        !compositorClip && bodyMode == 0 ? 1 - smoothstep(-1.5, 0.5, distance) : 1;
    float alpha = mask * original.a;
    float4 result = float4(color * alpha, alpha);
    if (borderWidth > 0 && (bodyMode == 0 || bodyMode == 3)) {
        float band = border.a * smoothstep(-borderWidth - 0.5, -borderWidth + 0.5, distance);
        result = lerp(result, float4(border.rgb, 1) * mask, band);
    }
    return result;
}
float4 shadePixel(float2 pixel) { return shadePixel(pixel, dockDistance(pixel), false, 0); }
float4 dither8(float4 color, float2 pos) {
    if (color.a <= 0.0001) return color;
    float d = (frac(52.9829189 * frac(dot(floor(pos), float2(0.06711056, 0.00583715)))) - 0.5) * (0.99 / 255.0);
    if (max(color.r, max(color.g, color.b)) <= 0.0001 && color.a < 0.999)
        color.a = saturate(color.a + d);
    else
        color.rgb = clamp(color.rgb + d * color.a, 0.0, color.a);
    return color;
}
// Cache geometry for each tap. A backdrop lookup is nonlinear, so the live
// and cached passes must both filter colors after refraction and lighting.
uint dockSampleCount(float distance) {
    return bodyMode == 0 && distance >= -8 && distance <= 1 ? (distance < -6 ? 5 : 4) : 1;
}
float2 rimOffset(uint tap) {
    return float2(tap & 1, tap >> 1) * .5 - .25;
}
struct BakeOutput {
    uint4 centerSample : SV_Target0;
    uint4 rimSamples[4] : SV_Target1;
};
uint4 bakeSample(float2 pixel, float distance) {
    if (!compositorClip && distance > 0) return uint4(0, 0, asuint(distance), 0);
    Glass g = glassAt(pixel - center, halfSize, radius.xxxx, refraction, distance);
    // Retain full precision for sample positions and edge coverage. Only
    // the two normalized lighting terms use half precision.
    uint lighting = f32tof16(g.fresnel) | (f32tof16(rimStrength(g)) << 16);
    return uint4(asuint(g.shift), asuint(distance), lighting);
}
BakeOutput bakeDockPs(VertexOutput input) {
    // Straight runs share one vertical optical profile. Outside the outline
    // there are no rim taps, so each array texel holds five adjacent centers.
    uint u = uint(input.position.x);
    uint right = uint(imageSize.x) - 5 * rightGroups;
    uint rightStart = right - 4 * leftGroups - profileRepeat;
    bool exterior = u < leftGroups || u >= rightStart;
    uint x = u + 4 * leftGroups;
    if (u < leftGroups) x = 5 * u;
    else if (u >= rightStart) x = right + 5 * (u - rightStart);
    else if (x > profileColumn) x += profileRepeat;
    float2 pixel = float2(x + .5, input.position.y);
    float distance = dockDistance(pixel);
    uint samples = exterior ? 5 : dockSampleCount(distance);
    BakeOutput output = (BakeOutput)0;
    // The center distance selects the filter even for a four-tap pixel.
    output.centerSample.z = asuint(distance);
    [loop] for (uint i = 0; i < samples; ++i) {
        bool middle = exterior ? i == 0 : samples == 1 || i == 4;
        float2 p = middle ? pixel : pixel + (exterior ? float2(i, 0) : rimOffset(i));
        uint4 tap = bakeSample(p, middle ? distance : dockDistance(p));
        uint slot = exterior ? i : i + 1;
        // FXC requires literal indices for render target outputs.
        if (middle) output.centerSample = tap;
        else if (slot == 1) output.rimSamples[0] = tap;
        else if (slot == 2) output.rimSamples[1] = tap;
        else if (slot == 3) output.rimSamples[2] = tap;
        else output.rimSamples[3] = tap;
    }
    return output;
}
float4 resolveGlass(VertexOutput input, bool baked) {
    float2 pixel = input.position.xy + outputOffset.xy;
    int2 coord = int2(input.position.xy);
    uint4 centerSample = 0;
    if (baked) {
        uint x = uint(coord.x);
        uint right = uint(imageSize.x) - 5 * rightGroups;
        uint slice = 0;
        if (x < 5 * leftGroups) {
            coord.x = x / 5;
            slice = x % 5;
        } else if (x >= right) {
            coord.x = right - 4 * leftGroups - profileRepeat + (x - right) / 5;
            slice = (x - right) % 5;
        } else {
            coord.x = x - 4 * leftGroups - min(max(x, profileColumn) - profileColumn, profileRepeat);
        }
        centerSample = dockMap.Load(int4(coord, slice, 0));
    }
    float distance = baked ? asfloat(centerSample.z) : dockDistance(pixel);
    float weight = smoothstep(-8, -6, distance);
    uint samples = dockSampleCount(distance);
    float4 color = 0;
    [loop] for (uint i = 0; i < samples; ++i) {
        bool middle = samples == 1 || i == 4;
        float2 p = middle ? pixel : pixel + rimOffset(i);
        float contribution = samples == 1 ? 1 : middle ? 1 - weight : weight * .25;
        uint4 tap = centerSample;
        float sd = distance;
        if (!middle) {
            if (baked) {
                tap = dockMap.Load(int4(coord, i + 1, 0));
                sd = asfloat(tap.z);
            } else {
                sd = dockDistance(p);
            }
        }
        color += saturate(shadePixel(p, sd, baked, tap)) * contribution;
    }
    return abs(bodyMode - 4.0) < 0.5 ? color : dither8(color, input.position.xy);
}
float4 ps(VertexOutput input) : SV_Target { return resolveGlass(input, false); }
float4 bakedDockPs(VertexOutput input) : SV_Target { return resolveGlass(input, true); }
)";

    struct ShaderBytecode {
        winrt::com_ptr<ID3DBlob> vertex;
        winrt::com_ptr<ID3DBlob> pixel;
        winrt::com_ptr<ID3DBlob> copy;
        winrt::com_ptr<ID3DBlob> blur;
        winrt::com_ptr<ID3DBlob> bakeDock;
        winrt::com_ptr<ID3DBlob> bakedDock;
    };

    // A checksum over the compile inputs and compressed DXBC, followed by
    // the DXBC. A torn or stale write is a miss.
    static constexpr size_t kShaderCacheLimit = 256 * 1024;
    static uint64_t ShaderHash(uint64_t hash, const void* data, size_t size) {
        for (BYTE byte : std::span(static_cast<const BYTE*>(data), size))
            hash = (hash ^ byte) * 1099511628211ULL;
        return hash;
    }

    static constexpr UINT kCompileFlags = D3DCOMPILE_ENABLE_STRICTNESS | D3DCOMPILE_OPTIMIZATION_LEVEL3;
    static constexpr D3D_SHADER_MACRO kMacros[]{
        {"BUTTON_LENS_CAP", UW_STRINGIZE(UW_BUTTON_LENS_CAP)},
        {"ELEVATION_LIGHT_TOP", UW_STRINGIZE(UW_ELEVATION_LIGHT_TOP)},
        {"ELEVATION_LIGHT_BOTTOM", UW_STRINGIZE(UW_ELEVATION_LIGHT_BOTTOM)},
        {"ELEVATION_DARK_TOP", UW_STRINGIZE(UW_ELEVATION_DARK_TOP)},
        {"ELEVATION_DARK_BOTTOM", UW_STRINGIZE(UW_ELEVATION_DARK_BOTTOM)},
        {nullptr, nullptr}};

    static void CompileShader(const char* entry, const char* target, winrt::com_ptr<ID3DBlob>& blob) {
        winrt::check_hresult(D3DCompile(
            kShader, sizeof(kShader) - 1, "liquid-glass", kMacros, nullptr,
            entry, target, kCompileFlags, 0, blob.put(), nullptr));
    }

    template<class Host>
    static ShaderBytecode LoadShaders(Host& host) {
        ShaderBytecode code;
        struct Shader {
            const char* entry;
            const char* target;
            winrt::com_ptr<ID3DBlob>& blob;
        } shaders[]{
            {"vs", "vs_5_0", code.vertex},
            {"ps", "ps_5_0", code.pixel},
            {"copyPs", "ps_5_0", code.copy},
            {"boxBlurPs", "ps_5_0", code.blur},
            {"bakeDockPs", "ps_5_0", code.bakeDock},
            {"bakedDockPs", "ps_5_0", code.bakedDock},
        };

        uint64_t key = ShaderHash(14695981039346656037ULL, kShader, sizeof(kShader));
        auto hash = [&key](const char* text) {
            key = ShaderHash(key, text, strlen(text) + 1);
        };
        for (auto const& macro : kMacros) {
            if (!macro.Name) break;
            hash(macro.Name);
            hash(macro.Definition);
        }
        for (auto const& shader : shaders) {
            hash(shader.entry);
            hash(shader.target);
        }
        key = ShaderHash(key, &kCompileFlags, sizeof(kCompileFlags));

        auto storage = std::unique_ptr<BYTE[]>(new (std::nothrow) BYTE[kShaderCacheLimit]);
        size_t size = storage ? host.Read(storage.get(), kShaderCacheLimit) : 0;
        uint64_t checksum{};
        if (size > sizeof(checksum) && size <= kShaderCacheLimit) {
            memcpy(&checksum, storage.get(), sizeof(checksum));
            auto data = storage.get() + sizeof(checksum);
            size -= sizeof(checksum);
            if (checksum == ShaderHash(key, data, size)) {
                ID3DBlob* blobs[ARRAYSIZE(shaders)]{};
                UINT count{};
                HRESULT hr = D3DDecompressShaders(data, size, ARRAYSIZE(blobs), 0, nullptr, 0, blobs, &count);
                bool ready = SUCCEEDED(hr) && count == ARRAYSIZE(blobs);
                for (UINT i = 0; i < ARRAYSIZE(blobs); ++i) {
                    shaders[i].blob.attach(blobs[i]);
                    if (!blobs[i]) ready = false;
                }
                if (ready) return code;
                code = {};
            }
        }

        host.Progress(0, ARRAYSIZE(shaders));
        D3D_SHADER_DATA inputs[ARRAYSIZE(shaders)]{};
        for (UINT i = 0; i < ARRAYSIZE(shaders); ++i) {
            if (host.Cancelled()) winrt::throw_hresult(E_ABORT);
            auto& shader = shaders[i];
            CompileShader(shader.entry, shader.target, shader.blob);
            inputs[i] = {shader.blob->GetBufferPointer(), shader.blob->GetBufferSize()};
            host.Progress(i + 1, ARRAYSIZE(shaders));
        }

        // Persistence is optional. Keep the compiled programs even on a read-only install.
        winrt::com_ptr<ID3DBlob> packed;
        if (storage && !host.Cancelled() &&
            SUCCEEDED(D3DCompressShaders(ARRAYSIZE(inputs), inputs, 0, packed.put())) &&
            packed->GetBufferSize() <= kShaderCacheLimit - sizeof(checksum)) {
            size = packed->GetBufferSize();
            checksum = ShaderHash(key, packed->GetBufferPointer(), size);
            memcpy(storage.get(), &checksum, sizeof(checksum));
            memcpy(storage.get() + sizeof(checksum), packed->GetBufferPointer(), size);
            host.Write(storage.get(), sizeof(checksum) + size);
        }
        return code;
    }

    winrt::com_ptr<ID3D11VertexShader> vertexShader;
    winrt::com_ptr<ID3D11PixelShader> pixelShader, boxBlurPixelShader, bakedDockPixelShader;
    winrt::com_ptr<ID3D11Buffer> constants, blurConstants;
    winrt::com_ptr<ID3D11SamplerState> sampler;
    winrt::com_ptr<ID3D11BlendState> copyBlend;

    void InitializeGlass(ID3D11Device* device, ShaderBytecode const& code) {
        winrt::check_hresult(device->CreateVertexShader(
            code.vertex->GetBufferPointer(), code.vertex->GetBufferSize(), nullptr, vertexShader.put()));
        winrt::check_hresult(device->CreatePixelShader(
            code.pixel->GetBufferPointer(), code.pixel->GetBufferSize(), nullptr, pixelShader.put()));
        winrt::check_hresult(device->CreatePixelShader(
            code.blur->GetBufferPointer(), code.blur->GetBufferSize(), nullptr, boxBlurPixelShader.put()));
        D3D11_BUFFER_DESC buffer{};
        buffer.ByteWidth = sizeof(LensConstants);
        buffer.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        winrt::check_hresult(device->CreateBuffer(&buffer, nullptr, constants.put()));
        buffer.ByteWidth = sizeof(BlurConstants);
        winrt::check_hresult(device->CreateBuffer(&buffer, nullptr, blurConstants.put()));
        D3D11_SAMPLER_DESC desc{};
        desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        desc.AddressU = desc.AddressV = desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        desc.MaxLOD = D3D11_FLOAT32_MAX;
        winrt::check_hresult(device->CreateSamplerState(&desc, sampler.put()));
        D3D11_BLEND_DESC blendDescription{};
        auto& blend = blendDescription.RenderTarget[0];
        blend.BlendEnable = TRUE;
        blend.SrcBlend = blend.SrcBlendAlpha = D3D11_BLEND_ONE;
        blend.DestBlend = blend.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
        blend.BlendOp = blend.BlendOpAlpha = D3D11_BLEND_OP_ADD;
        blend.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        winrt::check_hresult(device->CreateBlendState(&blendDescription, copyBlend.put()));
    }

    void BeginGlass(ID3D11DeviceContext* ctx) const {
        auto sample = sampler.get();
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->VSSetShader(vertexShader.get(), nullptr, 0);
        ctx->PSSetSamplers(0, 1, &sample);
    }

    void BindGlass(ID3D11DeviceContext* ctx, LensConstants& parameters,
                   UINT width, UINT height, bool compositorClip) const {
        parameters.imageSize[0] = float(width);
        parameters.imageSize[1] = float(height);
        parameters.compositorClip = compositorClip;
        parameters.optics.lightDirX = std::cos(parameters.optics.lightAngle);
        parameters.optics.lightDirY = std::sin(parameters.optics.lightAngle);
        ctx->UpdateSubresource(constants.get(), 0, nullptr, &parameters, 0, 0);
        auto buffer = constants.get();
        ctx->PSSetConstantBuffers(0, 1, &buffer);
    }

    void DrawBoundGlass(ID3D11DeviceContext* ctx, ID3D11RenderTargetView* target,
                        ID3D11ShaderResourceView* sharp, ID3D11ShaderResourceView* blurred,
                        D3D11_VIEWPORT const& viewport, ID3D11ShaderResourceView* map = nullptr) const {
        ID3D11ShaderResourceView* inputs[]{sharp, blurred, map};
        ctx->OMSetRenderTargets(1, &target, nullptr);
        ctx->RSSetViewports(1, &viewport);
        ctx->PSSetShader(map ? bakedDockPixelShader.get() : pixelShader.get(), nullptr, 0);
        ctx->PSSetShaderResources(0, ARRAYSIZE(inputs), inputs);
        ctx->Draw(3, 0);
        ID3D11ShaderResourceView* empty[ARRAYSIZE(inputs)]{};
        ctx->PSSetShaderResources(0, ARRAYSIZE(empty), empty);
        ctx->OMSetRenderTargets(0, nullptr, nullptr);
    }

    struct BlurChain {
        UINT width{}, height{};
        winrt::com_ptr<ID3D11RenderTargetView> targets[2];
        winrt::com_ptr<ID3D11ShaderResourceView> views[2];

        HRESULT Resize(ID3D11Device* device, UINT w, UINT h, DXGI_FORMAT format) {
            D3D11_TEXTURE2D_DESC desc{};
            desc.Width = std::max(1u, w / 2);
            desc.Height = std::max(1u, h / 2);
            desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
            desc.Format = format;
            desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
            BlurChain next;
            next.width = desc.Width;
            next.height = desc.Height;
            for (int i = 0; i < 2; ++i) {
                winrt::com_ptr<ID3D11Texture2D> texture;
                HRESULT hr = device->CreateTexture2D(&desc, nullptr, texture.put());
                if (FAILED(hr)) return hr;
                hr = device->CreateRenderTargetView(texture.get(), nullptr, next.targets[i].put());
                if (FAILED(hr)) return hr;
                hr = device->CreateShaderResourceView(texture.get(), nullptr, next.views[i].put());
                if (FAILED(hr)) return hr;
            }
            *this = std::move(next);
            return S_OK;
        }
    };

    int BlurBackdrop(ID3D11DeviceContext* ctx, BlurChain const& chain,
                     ID3D11ShaderResourceView* input, float strength) const {
        if (strength <= 0.001f) return -1;
        int radii[3];
        FastGaussianBoxRadii(strength * 12, radii);
        if (radii[0] <= 0 && radii[1] <= 0 && radii[2] <= 0) return -1;
        ctx->PSSetShader(boxBlurPixelShader.get(), nullptr, 0);
        auto buffer = blurConstants.get();
        ctx->PSSetConstantBuffers(2, 1, &buffer);
        D3D11_VIEWPORT viewport{0, 0, float(chain.width), float(chain.height), 0, 1};
        ctx->RSSetViewports(1, &viewport);
        ID3D11ShaderResourceView* current = input;
        ID3D11ShaderResourceView* empty{};
        int resultSlot = -1;
        int nextSlot = 0;
        for (int pass = 0; pass < 6; ++pass) {
            int radius = radii[pass % 3];
            if (radius <= 0) continue;
            auto target = chain.targets[nextSlot].get();
            BlurConstants blur{};
            blur.step[pass < 3 ? 0 : 1] = 1.0f / (pass < 3 ? chain.width : chain.height);
            blur.radius = radius;
            ctx->UpdateSubresource(blurConstants.get(), 0, nullptr, &blur, 0, 0);
            ctx->OMSetRenderTargets(1, &target, nullptr);
            ctx->PSSetShaderResources(0, 1, &current);
            ctx->Draw(3, 0);
            ctx->PSSetShaderResources(0, 1, &empty);
            resultSlot = nextSlot;
            current = chain.views[nextSlot].get();
            nextSlot = 1 - nextSlot;
        }
        return resultSlot;
    }
};

}  // namespace liquid_glass

#include <array>
#include <d2d1_1.h>
#include <d3d11_1.h>

namespace liquid_glass {

// A restore animation scales the two local axes independently before the
// display's quarter turn. Texture samples and native damage stay in pixels.
struct FrameRotation {
    LONG c{1}, s{};

    bool Set(float xx, float xy, float yx, float yy, D2D_SIZE_F& scale) {
        if (xy == 0 && yx == 0) {
            c = (xx > 0) - (xx < 0);
            s = 0;
            scale = {xx * c, yy * c};
        } else if (xx == 0 && yy == 0) {
            c = 0;
            s = (xy > 0) - (xy < 0);
            scale = {xy * s, -yx * s};
        } else {
            return false;
        }
        return scale.width > 0 && scale.height > 0 &&
               std::isfinite(scale.width) && std::isfinite(scale.height);
    }

    FrameRotation Inverse() const { return {c, -s}; }

    template<class Rect>
    Rect Map(Rect r) const {
        if (s == 1) return {-r.bottom, r.left, -r.top, r.right};
        if (s == -1) return {r.top, -r.right, r.bottom, -r.left};
        if (c == -1) return {-r.right, -r.bottom, -r.left, -r.top};
        return r;
    }
};

struct FrameMaterial {
    LiquidSettings optics;
    float bevel{}, reflection{}, corners{}, sides{};
    float inactive{};
    bool nativeClip{}, maximized{}, lightCaption{};
    FrameRotation rotation{};
    RECT reflectionViewport{};
    LONG sideTop{}, sideHeight{};
};

// One per device, serialized by the render thread. The host supplies a snapshot
// of the backdrop (not the output subresource) and the destination frame geometry.
class FrameRenderer : private LiquidGlassCore {
    winrt::com_ptr<ID3D11Device> device;
    winrt::com_ptr<ID3DDeviceContextState> glassState;
    // Adjacent Gaussian taps share a bilinear fetch. Compute their weights
    // once per physical radius, not per pixel. At 400%, 12 DIP takes 24 pairs.
    static constexpr UINT maxRadius = 48;
    struct Pair { float offset, weight, center, padding; };
    winrt::com_ptr<ID3D11Buffer> kernel;
    UINT kernelRadius{};

    HRESULT PrepareKernel(ID3D11DeviceContext* ctx, UINT radius) {
        if (radius == kernelRadius) return S_OK;
        Pair taps[maxRadius/2]{};
        const float sigma = radius / 2.5f;
        auto weight = [sigma](UINT i) { return std::exp(-float(i*i)/(2*sigma*sigma)); };
        float sum = 1;
        for (UINT i=1; i<=radius; i+=2) {
            float a = weight(i), b = i < radius ? weight(i+1) : 0;
            taps[i/2] = {i + b/(a+b), a+b, 0, 0};
            sum += 2*(a+b);
        }
        taps[0].center = 1/sum;
        for (UINT i=0; i<(radius+1)/2; ++i) taps[i].weight /= sum;
        if (!kernel) {
            D3D11_BUFFER_DESC desc{};
            desc.ByteWidth = sizeof(taps);
            desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
            HRESULT hr = device->CreateBuffer(&desc, nullptr, kernel.put());
            if (FAILED(hr)) return hr;
        }
        ctx->UpdateSubresource(kernel.get(), 0, nullptr, taps, 0, 0);
        kernelRadius = radius;
        return S_OK;
    }

public:
    // Lifetime follows the host snapshot, not the last strip drawn. Alternating
    // a caption and two thin rails must not recreate textures on every draw.
    struct BlurSurface {
        winrt::com_ptr<ID3D11ShaderResourceView> intermediate, view;
        winrt::com_ptr<ID3D11RenderTargetView> target;

        HRESULT Ensure(ID3D11Device* device, ID3D11RenderTargetView* output, UINT w, UINT h) {
            if (target) return S_OK;
            winrt::com_ptr<ID3D11Resource> result;
            output->GetResource(result.put());
            BlurSurface next;
            if (w > 1 && h > 1) {
                HRESULT hr = device->CreateShaderResourceView(result.get(), nullptr, next.intermediate.put());
                if (FAILED(hr)) return hr;
            }
            D3D11_TEXTURE2D_DESC desc{};
            desc.Width = w;
            desc.Height = h;
            desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
            desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
            winrt::com_ptr<ID3D11Texture2D> texture;
            HRESULT hr = device->CreateTexture2D(&desc, nullptr, texture.put());
            if (FAILED(hr)) return hr;
            hr = device->CreateShaderResourceView(texture.get(), nullptr, next.view.put());
            if (FAILED(hr)) return hr;
            hr = device->CreateRenderTargetView(texture.get(), nullptr, next.target.put());
            if (FAILED(hr)) return hr;
            *this = std::move(next);
            return S_OK;
        }
    };

    // Extend the shared shader without changing the taskbar or drawing
    // directly into the compositor surface.
    static const auto& FrameShaderSource() {
        static constexpr char finish[] = R"(
cbuffer FrameKernel : register(b3) {
    float4 taps[24]; // offset, combined weight, center weight in taps[0].z
};
float4 frameBlurPs(VertexOutput input) : SV_Target {
    float2 pixel = input.position.xy;
    float4 color = backdrop.Load(int3(pixel, 0)) * taps[0].z;
    [loop] for (int i=0; i<blurRadius; ++i) {
        float2 delta = blurStep * taps[i].x;
        color += (backdrop.SampleLevel(linearClamp, backdropUV(pixel-delta), 0) +
                  backdrop.SampleLevel(linearClamp, backdropUV(pixel+delta), 0)) * taps[i].y;
    }
    // Accumulate premultiplied color through both axes. Normalize only
    // the final sample so empty pixels don't produce a dark fringe.
    // resolveGlass still takes coverage from the original, sharp surface.
    if (blurPadding > 0) color.rgb /= max(color.a, 1.0/255);
    return color;
}
// Procedural fit to the white gradients in SP2 part 40. The narrow
// highlight moves 333 source pixels over the 602 rows. Project in atlas
// space so its angle follows the desktop aspect ratio, not the monitor DPI.
float environmentAlpha(float2 uv) {
    if (any(uv < 0) || any(uv >= 1)) return 0;
    float x = dot(uv, float2(800, -333));
    float a = 11 * (1 - smoothstep(-311, -218, x))
            + 22 * saturate((x + 194) / 194)
            - 13 * smoothstep(0, 54, x)
            + 34 * smoothstep(54, 106, x)
            - 43 * smoothstep(106, 113, x)
            + 20 * smoothstep(121, 198, x)
            - 14 * smoothstep(198, 286, x)
            + 39 * smoothstep(306, 397, x)
            - 26 * smoothstep(396, 435, x)
            - 19 * smoothstep(545, 618, x)
            + 11 * smoothstep(617, 658, x)
            - 11 * smoothstep(658, 772, x);
    return a / 255;
}

// Part 44 stretches the gradient but keeps its final two rows as a cap.
float sideAlpha(float y, float height, float inactive) {
    float cap = min(2 * dpiScale, height);
    float body = height - cap;
    float row = y < body ? 114 * y / max(body, 0.001) : 114 + 2 * (y-body) / cap;
    float ramp = smoothstep(14, 115, row);
    float active = ramp * (0.18 + 0.82 * ramp);
    return lerp(active, smoothstep(6, 114, row), inactive) * (1 - smoothstep(112, 116, row));
}
float4 framePs(VertexOutput input) : SV_Target {
    float4 glass;
    float flat = lensRects[1].w;
    [branch] if (flat != 0) {
        // No lens at a screen boundary. The blur pass returns straight RGB;
        // preserve the sharp coverage even beside a transparent overlay hole.
        int3 pixel = int3(input.position.xy, 0);
        glass = backdrop.Load(pixel);
        if (glass.a == 0) return glass;
        float3 rgb = blurAmount > 0 ? blurredBackdrop.Load(pixel).rgb : glass.rgb / glass.a;
        rgb = lerp(rgb, bodyMaterialTint.rgb, bodyMaterialTint.a);
        // Compress highlights without crushing dark colors or shifting hue.
        // Reserve headroom for the reflection under white titles. A native
        // dark title on a light caption needs the opposite contrast.
        float peak = max(rgb.r, max(rgb.g, rgb.b));
        rgb = flat > 0 ? rgb / (1 + 1.7 * peak) : lerp(rgb, 1.0, .5);
        glass.rgb = rgb * glass.a;
    } else {
        glass = resolveGlass(input, false);
        if (glass.a == 0) return glass;
        // Subpixel optical samples at the rim can straddle a transparent
        // hole. Keep their color, but never extend coverage into that hole.
        if (blurAmount > 0 && glass.a < 1) {
            float coverage = backdrop.Load(int3(input.position.xy, 0)).a;
            glass *= coverage / glass.a;
        }
        glass.rgb = lerp(glass.rgb, bodyMaterialTint.rgb * glass.a, bodyMaterialTint.a);
    }
    float reflection = border.x, corners = border.y, sides = border.z, bevel = border.a;
    if (reflection + corners + sides + bevel == 0) return glass;

    // The optical envelope is window-relative, independent of damage and
    // strip ordering. Native geometry, not this distance field, owns coverage.
    // Keep the backdrop and distance field in texture space. Project only
    // the directional lighting back to upright window and desktop axes.
    float2 axis = lensRects[2].xy;
    float2 p = input.position.xy - center;
    float2 upright = float2(dot(p, axis), dot(p, float2(-axis.y, axis.x)));
    float2 extent = lensRects[2].zw;
    float2 pos = upright + extent;
    float2 inset = (extent - abs(upright)) / dpiScale;

    if (reflection > 0) {
        float4 viewport = lensRects[0];
        float2 uv = (pos + viewport.xy) * viewport.zw;
        glass.rgb = lerp(glass.rgb, glass.aaa, reflection * environmentAlpha(uv));
    }
    if (corners > 0) {
        // Mirrored 226 x 173 falloff. Use the nearer side so the two lobes
        // don't add up to a white patch on small dialogs.
        float2 q = float2(inset.x, pos.y / dpiScale) / float2(226, 173);
        float halo = 1 - smoothstep(0, 1.06, length(q) + 0.28 * min(q.x, q.y));
        glass.rgb = lerp(glass.rgb, glass.aaa, 0.32 * corners * halo);
    }
    float y = pos.y + lensRects[1].x;
    if (sides > 0 && inset.x < 6 && y >= 0 && y < lensRects[1].y) {
        float rail = 1 - smoothstep(4, 6, inset.x);
        float light = sides * rail * sideAlpha(y, lensRects[1].y, lensRects[1].z);
        glass.rgb = lerp(glass.rgb, glass.aaa, light);
    }
    if (bevel > 0) {
        // SP2 has a dark outside keyline, a bright second texel and a clear
        // body. Soften both bands and tint the lower/right glint, not the rim.
        float edge = -roundedDistance(p) / dpiScale;
        float outline = 1 - smoothstep(0.45, 1.45, edge);
        float lip = (1 - outline) * (1 - smoothstep(1.55, 2.85, edge));
        float trailing = smoothstep(-1, 1, max(upright.x - extent.x, upright.y - extent.y) + 2 * dpiScale);
        float3 highlight = lerp(1.0, bodyMaterialTint.rgb, 0.45 * trailing * bodyMaterialTint.a);
        glass.rgb = lerp(glass.rgb, float3(0.04, 0.08, 0.13) * glass.a, bevel * outline * 0.68);
        glass.rgb = lerp(glass.rgb, highlight * glass.a, bevel * lip * 0.78);
    }
    return glass;
}
)";
        static constexpr auto source = [] {
            constexpr char prefix[] = "#define FRAME_SNAPSHOT 1\n";
            std::array<char, sizeof(prefix) + sizeof(kShader) + sizeof(finish) - 3> text{};
            auto core = std::copy_n(prefix, sizeof(prefix) - 1, text.begin());
            auto tail = std::copy_n(kShader, sizeof(kShader) - 1, core);
            std::copy_n(finish, sizeof(finish) - 1, tail);
            return text;
        }();
        return source;
    }

    static void CompileFrameShader(const char* entry, const char* target, winrt::com_ptr<ID3DBlob>& blob) {
        const auto& source = FrameShaderSource();
        winrt::check_hresult(D3DCompile(source.data(), source.size(), "liquid-frame", kMacros,
            nullptr, entry, target, kCompileFlags, 0, blob.put(), nullptr));
    }

    FrameRenderer(ID3D11Device1* source, ShaderBytecode const& code) {
        // D3D11_CREATE_DEVICE_SINGLETHREADED disallows deferred contexts.
        // Create a private state with the same threading contract as the host.
        auto level = source->GetFeatureLevel();
        UINT flags = (source->GetCreationFlags() & D3D11_CREATE_DEVICE_SINGLETHREADED)
                         ? D3D11_1_CREATE_DEVICE_CONTEXT_STATE_SINGLETHREADED : 0;
        winrt::check_hresult(source->CreateDeviceContextState(
            flags, &level, 1, D3D11_SDK_VERSION, __uuidof(ID3D11Device), nullptr, glassState.put()));
        device.copy_from(source);
        InitializeGlass(source, code);
    }

    // Rectangles use compositor coordinates. Only the top-left sample-sized
    // part of each capacity-sized texture is valid for the current strip.
    HRESULT Draw(ID3D11DeviceContext1* ctx, ID3D11RenderTargetView* target,
                 ID3D11ShaderResourceView* sharp, D2D_SIZE_U capacity, RECT sample, RECT outer, RECT client,
                 float radius, FrameMaterial const& material, BlurSurface& blur) noexcept {
        if (IsRectEmpty(&sample) || IsRectEmpty(&outer) || client.left > client.right ||
            client.top > client.bottom || client.left < outer.left || client.top < outer.top ||
            client.right > outer.right || client.bottom > outer.bottom) return E_INVALIDARG;
        RECT visible{};
        if (EqualRect(&outer, &client) || !IntersectRect(&visible, &outer, &sample)) return S_FALSE;
        if (visible.left >= client.left && visible.right <= client.right &&
            visible.top >= client.top && visible.bottom <= client.bottom) return S_FALSE;

        UINT width = sample.right - sample.left, height = sample.bottom - sample.top;
        auto const& optics = material.optics;
        const UINT pixels = std::min(maxRadius, UINT(optics.blur));
        const bool needsBlur = pixels && (width > 1 || height > 1);
        if (needsBlur) {
            HRESULT hr = blur.Ensure(device.get(), target, capacity.width, capacity.height);
            if (FAILED(hr)) return hr;
            hr = PrepareKernel(ctx, pixels);
            if (FAILED(hr)) return hr;
        }

        // All work stays on the compositor's calling thread. Restore its
        // pipeline before Direct2D resumes, including on early returns.
        struct RestoreState {
            ID3D11DeviceContext1* context;
            winrt::com_ptr<ID3DDeviceContextState> previous;
            ~RestoreState() { context->SwapDeviceContextState(previous.get(), nullptr); }
        } restore{ctx, {}};
        ctx->SwapDeviceContextState(glassState.get(), restore.previous.put());
        BeginGlass(ctx);
        ctx->OMSetBlendState(nullptr, nullptr, UINT_MAX);
        auto blurred = sharp;
        auto applyBlur = [&] {
            D3D11_VIEWPORT viewport{0,0,float(width),float(height),0,1};
            ctx->RSSetViewports(1, &viewport);
            ctx->PSSetShader(boxBlurPixelShader.get(), nullptr, 0);
            ID3D11Buffer* buffers[]{blurConstants.get(), kernel.get()};
            ctx->PSSetConstantBuffers(2, ARRAYSIZE(buffers), buffers);
            auto pass = [&](bool vertical, bool last) {
                BlurConstants args{};
                args.step[vertical] = 1.f;
                args.radius = int((pixels+1)/2);
                args.padding = last ? 1.f : 0.f;
                ctx->UpdateSubresource(blurConstants.get(), 0, nullptr, &args, 0, 0);
                auto out = last ? blur.target.get() : target;
                ctx->OMSetRenderTargets(1, &out, nullptr);
                ctx->PSSetShaderResources(0, 1, &blurred);
                ctx->Draw(3, 0);
                ID3D11ShaderResourceView* empty{};
                ctx->PSSetShaderResources(0, 1, &empty);
                blurred = last ? blur.view.get() : blur.intermediate.get();
            };
            if (width > 1) pass(false, height == 1);
            if (height > 1) pass(true, true);
        };
        LensConstants lens{};
        lens.halfSize[0] = (outer.right - outer.left) * 0.5f;
        lens.halfSize[1] = (outer.bottom - outer.top) * 0.5f;
        lens.center[0] = outer.left - sample.left + lens.halfSize[0];
        lens.center[1] = outer.top - sample.top + lens.halfSize[1];
        lens.radius = std::clamp(radius, 0.0f, std::min(lens.halfSize[0], lens.halfSize[1]));
        // Frames have no taskbar button lenses (lensCount stays zero).
        // The blur and glass shaders share the logical size and UV scale.
        lens.lensRects[3][0] = 1.f / capacity.width;
        lens.lensRects[3][1] = 1.f / capacity.height;
        if (material.maximized) lens.lensRects[1][3] = material.lightCaption ? -1.f : 1.f;
        const auto inverse = material.rotation.Inverse();
        const RECT frame = inverse.Map(outer);
        lens.lensRects[2][0] = float(material.rotation.c);
        lens.lensRects[2][1] = float(material.rotation.s);
        lens.lensRects[2][2] = (frame.right - frame.left) * .5f;
        lens.lensRects[2][3] = (frame.bottom - frame.top) * .5f;
        const RECT& viewport = material.reflectionViewport;
        if (material.reflection > 0 && !IsRectEmpty(&viewport)) {
            lens.border[0] = material.reflection;
            lens.lensRects[0][0] = float(frame.left - viewport.left);
            lens.lensRects[0][1] = float(frame.top - viewport.top);
            lens.lensRects[0][2] = 1.f / (viewport.right - viewport.left);
            lens.lensRects[0][3] = 1.f / (viewport.bottom - viewport.top);
        }
        const RECT stripBounds = inverse.Map(sample);
        if (material.sides > 0 && material.sideHeight > 0 &&
            stripBounds.top < material.sideTop + material.sideHeight && stripBounds.bottom > material.sideTop) {
            lens.border[2] = material.sides;
            lens.lensRects[1][0] = float(frame.top - material.sideTop);
            lens.lensRects[1][1] = float(material.sideHeight);
            lens.lensRects[1][2] = material.inactive;
        }
        lens.optics = optics;
        if (!needsBlur) lens.optics.blur = 0;
        // Use a straight colorization mix instead of the dock's multiplicative
        // dye. Keep borderWidth zero: framePs applies lighting after the tint.
        lens.optics.bodyTint = 0;
        lens.bodyMaterialTint[0] = optics.bodyTintR;
        lens.bodyMaterialTint[1] = optics.bodyTintG;
        lens.bodyMaterialTint[2] = optics.bodyTintB;
        lens.bodyMaterialTint[3] = optics.bodyTint;
        lens.border[1] = material.corners;
        lens.border[3] = material.bevel;
        BindGlass(ctx, lens, width, height, material.nativeClip || lens.radius == 0);
        if (needsBlur) applyBlur();
        auto strip = [&](RECT box) {
            RECT r{};
            if (!IntersectRect(&r, &box, &visible)) return;
            DrawBoundGlass(ctx, target, sharp, blurred,
                           {float(r.left - sample.left), float(r.top - sample.top),
                            float(r.right - r.left), float(r.bottom - r.top), 0, 1});
        };
        strip({outer.left, outer.top, outer.right, client.top});
        strip({outer.left, client.top, client.left, client.bottom});
        strip({client.right, client.top, outer.right, client.bottom});
        strip({outer.left, client.bottom, outer.right, outer.bottom});

        return S_OK;
    }
};

}  // namespace liquid_glass

#include <atomic>
#include <bit>
#include <chrono>
#include <cwchar>
#include <d3d10.h>
#include <dwrite.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.UI.Composition.h>
#include <dwmapi.h>
#include <dxgi1_2.h>
#include <winevt.h>
#include <windhawk_utils.h>
#include <array>
#include <new>
#include <bcrypt.h>
#include <uxtheme.h>
#include <vssym32.h>
#include <wincodec.h>
#include <wincrypt.h>

namespace {
using winrt::com_ptr;
using winrt::check_hresult;
using liquid_glass::LiquidGlassCore;
using liquid_glass::FrameMaterial;
using liquid_glass::FrameRotation;
using liquid_glass::FrameRenderer;


namespace progress {
// Windhawk loads this same mod into two processes. DWM only publishes a
// fixed-size value; no window, message pump or user-supplied data in DWM.
enum class Phase : DWORD { Starting, Vertex, Blur, Glass, Ready, Failed, Unsupported, Suspended, InitFailed };
struct Snapshot {
    ULONGLONG started, changed;
    Phase phase;
    DWORD reserved{};
};
WCHAR key[64];
bool explorer{};
ULONGLONG started{};

void Publish(Phase phase) {
    const auto now = GetTickCount64();
    if (phase == Phase::Starting || phase == Phase::Vertex) started = now;
    const Snapshot update{started, now, phase};
    Wh_SetBinaryValue(key, &update, sizeof(update));
}

// Explorer owns the window on a short-lived UI thread. Only this thread
// reads the snapshot, paints the popover or touches its HWND.
HANDLE cancel{}, worker{};
constexpr WCHAR windowClass[] = L"Windhawk.DwmLiquidFrames.ShaderProgress";
constexpr PCWSTR labels[]{
    L"Preparing the compositor…", L"Compiling vertex shader  ·  1 of 3",
    L"Compiling blur shader  ·  2 of 3", L"Compiling glass shader  ·  3 of 3",
    L"Shaders ready", L"Shader compilation failed. Re-enable to retry.",
    L"Unsupported Windows build", L"Paused after compositor restarts",
    L"Couldn’t initialize the compositor hooks"
};
static_assert(ARRAYSIZE(labels) == size_t(Phase::InitFailed) + 1);

struct Toast {
    Phase phase{};
    UINT seconds{};
    int dpi{96};

    int Px(int dip) const { return MulDiv(dip, dpi, 96); }

    void Paint(HDC dc, RECT rect) const {
        HIGHCONTRASTW hc{};
        hc.cbSize = sizeof(hc);
        const bool contrast = SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(hc), &hc, 0) &&
                              (hc.dwFlags & HCF_HIGHCONTRASTON);
        DWORD light{}, size = sizeof(light);
        RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                     L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
        auto color = [&](int system, COLORREF dark, COLORREF bright) {
            return contrast ? GetSysColor(system) : light ? bright : dark;
        };
        const COLORREF bg = color(COLOR_WINDOW, RGB(30,30,34), RGB(248,248,250));
        const COLORREF fg = color(COLOR_WINDOWTEXT, RGB(245,245,247), RGB(26,26,30));
        const COLORREF muted = color(COLOR_WINDOWTEXT, RGB(193,195,204), RGB(83,85,95));
        const COLORREF track = color(COLOR_BTNSHADOW, RGB(65,66,74), RGB(218,221,228));
        const COLORREF accent = phase > Phase::Ready
            ? color(COLOR_WINDOWTEXT, RGB(255,155,146), RGB(173,32,32))
            : color(COLOR_HIGHLIGHT, RGB(96,205,255), RGB(0,109,193));
        const int saved = SaveDC(dc);
        if (!saved) return;
        SelectObject(dc, GetStockObject(NULL_PEN));
        SelectObject(dc, GetStockObject(DC_BRUSH));
        SetDCBrushColor(dc, bg);
        Rectangle(dc, 0, 0, rect.right+1, rect.bottom+1);
        SetBkMode(dc, TRANSPARENT);
        LOGFONTW lf{};
        lf.lfHeight = -Px(13);
        lf.lfWeight = FW_SEMIBOLD;
        lf.lfQuality = CLEARTYPE_QUALITY;
        wcscpy_s(lf.lfFaceName, L"Segoe UI");
        HFONT heading = CreateFontIndirectW(&lf);
        lf.lfWeight = FW_NORMAL;
        HFONT detail = CreateFontIndirectW(&lf);
        const int pad = Px(15), right = rect.right - pad;
        RECT row{pad, Px(9), right, Px(29)};
        constexpr UINT flags = DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX;
        if (heading) SelectObject(dc, heading);
        SetTextColor(dc, fg);
        DrawTextW(dc, L"DWM Liquid Frames", -1, &row, flags);
        if (detail) SelectObject(dc, detail);
        SetTextColor(dc, muted);
        if (phase < Phase::Ready) {
            WCHAR elapsed[32];
            swprintf_s(elapsed, L"%u:%02u", seconds / 60, seconds % 60);
            DrawTextW(dc, elapsed, -1, &row, flags | DT_RIGHT);
        }
        OffsetRect(&row, 0, Px(21));
        DrawTextW(dc, labels[size_t(phase)], -1, &row, flags | DT_END_ELLIPSIS);
        // FXC exposes completed shaders, not a percentage within a shader.
        // Show the current stage in a softer accent and fill it on completion.
        const int gap = Px(4), width = right - pad + gap, h = Px(4);
        for (int i = 0; i < 3; ++i) {
            const bool done = int(phase) > i + 1;
            const bool active = int(phase) == i + 1;
            SetDCBrushColor(dc, done ? accent : active ? color(COLOR_HIGHLIGHT, RGB(62,128,158), RGB(113,172,217)) : track);
            RoundRect(dc, pad + width*i/3, Px(59), pad + width*(i+1)/3 - gap, Px(59)+h, h, h);
        }
        RestoreDC(dc, saved);
        if (heading) DeleteObject(heading);
        if (detail) DeleteObject(detail);
    }
};

thread_local Toast toast;
LRESULT CALLBACK Proc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) {
    switch (message) {
    case WM_NCHITTEST: return HTTRANSPARENT;
    case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(hwnd, &ps);
        RECT rect{};
        GetClientRect(hwnd, &rect);
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = mem ? CreateCompatibleBitmap(dc, rect.right, rect.bottom) : nullptr;
        HGDIOBJ old = bmp ? SelectObject(mem, bmp) : nullptr;
        toast.Paint(old ? mem : dc, rect);
        if (old) {
            BitBlt(dc, 0, 0, rect.right, rect.bottom, mem, 0, 0, SRCCOPY);
            SelectObject(mem, old);
        }
        if (bmp) DeleteObject(bmp);
        if (mem) DeleteDC(mem);
        EndPaint(hwnd, &ps);
        return 0;
    }
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

HWND Create(HINSTANCE module, HWND taskbar) {
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTOPRIMARY), &mi)) return nullptr;
    toast.dpi = GetDpiForWindow(taskbar);
    const RECT& area = mi.rcWork;
    const int width = toast.Px(340), height = toast.Px(76);
    const int x = area.left + (area.right - area.left - width) / 2;
    const int y = area.bottom - height - toast.Px(16);
    HWND hwnd = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT |
                                WS_EX_TOPMOST | WS_EX_LAYERED, windowClass, L"", WS_POPUP,
                                x, y, width, height, nullptr, nullptr, module, nullptr);
    if (!hwnd) return nullptr;
    SetLayeredWindowAttributes(hwnd, 0, 250, LWA_ALPHA);
    int diameter = toast.Px(20);
    HRGN region = CreateRoundRectRgn(0, 0, width+1, height+1, diameter, diameter);
    if (region && !SetWindowRgn(hwnd, region, FALSE)) DeleteObject(region);
    return hwnd;
}

DWORD CALLBACK Run(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HINSTANCE module{};
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<PCWSTR>(&Proc), &module)) return 0;
    WNDCLASSW wc{};
    wc.hInstance = module;
    wc.lpfnWndProc = Proc;
    wc.lpszClassName = windowClass;
    if (!RegisterClassW(&wc)) return 0;
    HWND hwnd{};
    const auto launched = GetTickCount64();
    // Injection order is unspecified. Wait for both the shell and a fresh
    // publisher, but leave no polling thread behind once startup finishes.
    for (;;) {
        if (WaitForSingleObject(cancel, 0) != WAIT_TIMEOUT) break;
        HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        DWORD pid{};
        if (taskbar) GetWindowThreadProcessId(taskbar, &pid);
        if (pid && pid != GetCurrentProcessId()) break;
        Snapshot update{};
        const auto bytes = Wh_GetBinaryValue(key, &update, sizeof(update));
        const auto now = GetTickCount64();
        const ULONGLONG lifetime = update.phase < Phase::Ready ? 300000 :
                                   update.phase == Phase::Ready ? 1800 : 6000;
        if (pid && bytes == sizeof(update) && update.phase <= Phase::InitFailed &&
            update.started <= update.changed && update.changed <= now && now - update.changed < lifetime) {
            UINT seconds = UINT((now - update.started) / 1000);
            if (!hwnd || toast.phase != update.phase || (update.phase < Phase::Ready && toast.seconds != seconds)) {
                toast.phase = update.phase;
                toast.seconds = seconds;
                if (!hwnd) hwnd = Create(module, taskbar);
                if (!hwnd) break;
                WCHAR title[128];
                swprintf_s(title, L"DWM Liquid Frames: %s", labels[size_t(update.phase)]);
                SetWindowTextW(hwnd, title);
                if (!IsWindowVisible(hwnd)) ShowWindow(hwnd, SW_SHOWNOACTIVATE);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
        } else if (hwnd || now - launched >= 60000) {
            break;
        }
        DWORD wait = MsgWaitForMultipleObjectsEx(1, &cancel, 200, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) break;
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                SetEvent(cancel);
                break;
            }
            DispatchMessageW(&msg);
        }
        if (hwnd && !IsWindow(hwnd)) break;
    }
    if (hwnd) DestroyWindow(hwnd);
    UnregisterClassW(windowClass, module);
    return 0;
}

void Start() {
    cancel = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (cancel) worker = CreateThread(nullptr, 0, Run, nullptr, 0, nullptr);
}

void Stop() {
    if (worker) {
        SetEvent(cancel);
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
    }
    if (cancel) CloseHandle(cancel);
}
}  // namespace progress


// Layouts below are private. Check both CodeView identities, not the OS build
// number (which can differ from either component's servicing version).
constexpr GUID kCorePdb{0xdcf0c9c9, 0xbaef, 0xe1cc, {0x9a, 0xc4, 0x14, 0x0d, 0x68, 0x3d, 0xe8, 0xca}};
constexpr GUID kUiPdb{0xe551c393, 0x6fa1, 0xb684, {0x38, 0xe3, 0xf4, 0x51, 0x84, 0x9d, 0x82, 0x64}};

bool MatchesImage(HMODULE module, GUID const& expected) {
    if (!module) return false;
    auto base = reinterpret_cast<const BYTE*>(module);
    auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    auto nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    auto& debug = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
    auto entries = reinterpret_cast<const IMAGE_DEBUG_DIRECTORY*>(base + debug.VirtualAddress);
    struct CodeView { DWORD signature; GUID guid; DWORD age; };
    for (DWORD i = 0; i < debug.Size / sizeof(*entries); ++i) {
        auto& e = entries[i];
        if (e.Type != IMAGE_DEBUG_TYPE_CODEVIEW || !e.AddressOfRawData || e.SizeOfData < sizeof(CodeView)) continue;
        CodeView record;
        memcpy(&record, base + e.AddressOfRawData, sizeof(record));
        if (record.signature == 0x53445352 && record.age == 1 && record.guid == expected) return true;
    }
    return false;
}

// Follow the crash-loop guard used by custom-corner-radius. Never participate
// in repeated compositor restarts, even when the original fault is elsewhere.
bool RecentRestarts() {
    EVT_HANDLE query = EvtQuery(nullptr, L"Application",
        L"*[System[Provider[@Name='Dwminit'] and Level=3 and TimeCreated[timediff(@SystemTime) <= 60000]]]",
        EvtQueryChannelPath | EvtQueryReverseDirection);
    if (!query) return true;
    EVT_HANDLE events[2]{};
    DWORD count{};
    BOOL ok = EvtNext(query, ARRAYSIZE(events), events, 1000, 0, &count);
    bool unsafe = count >= 2 || (!ok && GetLastError() != ERROR_NO_MORE_ITEMS);
    for (DWORD i = 0; i < count; ++i) EvtClose(events[i]);
    EvtClose(query);
    return unsafe;
}

std::atomic<bool> ready{}, stopping{};
PTP_WORK compiler{};
LiquidGlassCore::ShaderBytecode shaders;

// Record each startup milestone at most once. Never write to Windhawk storage
// on a compositor thread, and don't let concurrent callbacks regress the status.
enum class Stage { Ready, Marked, Identified, Drawing, Visible, Target, BorderDrawn, CaptionDrawn, Suspended };
std::atomic<Stage> stage{Stage::Ready};
enum class OverlayStep { Waiting, Scanning, Marked, Tracking, Composed };
std::atomic<OverlayStep> overlayStep{OverlayStep::Waiting};
std::atomic<UINT> overlayRecovery{};
std::atomic<bool> autoBackdropReplaced{};
PTP_WORK reporter{};
bool (*highContrast)();
template<class T>
T Field(const void* object, ptrdiff_t offset) {
    T value;
    memcpy(&value, static_cast<const BYTE*>(object) + offset, sizeof(value));
    return value;
}


namespace chrome {
// DWMWindow stream 1718 on kUiPdb. These are layout coordinates, not artwork.
// Both the worker's source and DWM's active stream must match this fingerprint.
constexpr BYTE stockHash[]{
    0xcd,0x02,0xdb,0x31,0x58,0x5f,0x21,0x0a,0xd6,0xf9,0x18,0xa1,0xf5,0xb8,0x48,0x2c,
    0xef,0x97,0xa2,0x68,0x26,0xc8,0x7a,0x1f,0x5c,0xe2,0x56,0x9a,0x92,0x79,0xca,0x8f};
struct Options {
    bool enabled;
    uint8_t width, height, glow;
    bool operator==(const Options&) const = default;
};
static_assert(std::atomic<Options>::is_always_lock_free);
std::atomic<Options> requested{};
std::atomic<bool> applied{};
PTP_WORK painter{};
SRWLOCK atlasLock = SRWLOCK_INIT;
bool paintQueued{};
com_ptr<IWICBitmap> buttons;
HTHEME (*getTheme)(int);
HRESULT (*createTheme)(HINSTANCE, HTHEME, int, void**);
HRESULT (*createBitmap)(IWICBitmap*, const MARGINS*, void**);
HRESULT (*positionButtons)(void*);
void (*setSize)(void*, int, int);
void (*setRightInset)(void*, int);
HRESULT (*appendButton)(void*, void*);
HRESULT (*appendRect)(void*, void*, const D2D_RECT_F&, const D2D_RECT_F&, bool);

enum class Status { Native, Waiting, PaintFailed, DifferentStyle, CreationFailed, Applied, Drawing, RefreshFailed };
std::atomic<Status> status{};

void StatusChanged(Status next) {
    if (status.exchange(next) != next) SubmitThreadpoolWork(reporter);
}

void ReportStatus() {
    static constexpr PCWSTR names[]{L"Windows buttons", L"Waiting for DWMWindow atlas",
        L"Button generation failed; native buttons", L"Different Windows atlas; native buttons",
        L"Atlas creation failed; native buttons", L"HiDPI atlas created", L"Drawing pixel-matched buttons",
        L"Theme refresh unavailable"};
    static size_t last = ARRAYSIZE(names);
    size_t next = static_cast<size_t>(status.load());
    if (last != next) Wh_SetStringValue(L"chromeStatus", names[next]);
    last = next;
}

// Local notification only. Never send synchronously while holding a lock.
void Refresh(bool restore) {
    HWND hwnd = FindWindowW(L"DWM", nullptr);
    DWORD pid{};
    if (hwnd && GetWindowThreadProcessId(hwnd, &pid) && pid == GetCurrentProcessId()) {
        if (restore && SendMessageTimeoutW(hwnd, WM_THEMECHANGED, 0, 0,
                SMTO_ABORTIFHUNG | SMTO_BLOCK, 2000, nullptr)) return;
        if (PostMessageW(hwnd, WM_THEMECHANGED, 0, 0)) return;
    }
    StatusChanged(Status::RefreshFailed);
}

// Each cell is the drawable area after splitting the four native states and
// removing their gutters. Glyph order: Close, Help, Maximize, Minimize,
// Restore, tool-window Close. The second set is for dark captions.
struct Cell { int x, y, w, h; };
constexpr Cell faces[]{
    {150,617,49,20},{99,690,49,20},{201,1,49,20},{150,1,49,20},
    {150,441,49,20},{150,177,49,20},{150,353,49,20},{150,265,49,20},
    {15,57,13,13},{15,177,13,13},
    {201,89,49,20},{150,705,49,20},{150,529,49,20},{150,89,49,20}};
constexpr Cell glyphs[2][6][4]{
    {{{1,577,12,12},{15,589,15,15},{53,481,19,18},{99,353,23,20}},
     {{1,249,8,12},{32,205,15,16},{53,241,19,18},{99,441,23,20}},
     {{15,297,14,12},{15,657,15,15},{32,661,19,18},{99,265,23,20}},
     {{15,1,12,12},{32,69,15,15},{32,349,18,18},{99,89,23,20}},
     {{1,521,12,12},{32,1,15,15},{53,401,19,18},{74,661,23,20}},
     {{1,121,7,7},{1,373,9,9},{1,469,11,11},{15,117,13,13}}},
    {{{1,745,12,12},{15,725,15,15},{53,1,19,18},{74,573,23,20}},
     {{1,193,8,12},{32,277,15,16},{53,161,19,18},{74,397,23,20}},
     {{15,353,14,12},{15,453,15,15},{53,81,19,18},{99,177,23,20}},
     {{1,633,12,12},{15,521,15,15},{32,429,18,18},{99,1,23,20}},
     {{1,689,12,12},{32,137,15,15},{53,321,19,18},{74,485,23,20}},
     {{1,157,7,7},{1,329,9,9},{1,417,11,11},{15,237,13,13}}}};

// The stock cells are identifiers only. The upper-left 590 x 800 region is
// left intact for all native draws. Each requested size gets a band below it:
// four state rows, ten faces and three glyphs per row (normal and disabled).
// Alternate face slots reuse identical artwork, as do the two glyph palettes.
struct Band {
    int width, caption, closeWidth;
    int top, inset, height, icon, reveal;
    int Pitch() const {
        return width == closeWidth ? width : (2*width + closeWidth + 1)/3;
    }
    int Slot(int index) const {
        return index == 4 || index == 5 ? closeWidth : width;
    }
    // Only Close yields space to the outer glass rail. Count any existing
    // face margin toward the reveal; tool buttons don't use that margin.
    int FaceSpan(int index) const {
        if (index < 4 || index >= 10) return width;
        return Slot(index) - (index >= 8 ? reveal : std::max(0,reveal-inset));
    }
    int FaceHeight(int index) const {
        return (height * (index == 8 || index == 9 ? 92 : 90) + 50) / 100;
    }
    Cell Background(int index, int state) const {
        if (index >= 10) index -= 10;
        // Slots 4 and 5 are the active/inactive grouped Close pair.
        int extra = std::clamp(index-4,0,2)*(closeWidth-width);
        return {1 + index*(width+2) + extra, top + 1 + state*(height+2), Slot(index), height};
    }
    Cell Mark(int symbol, bool disabled) const {
        int row = symbol/3 + (disabled ? 2 : 0);
        return {10*(width+2) + 2*(closeWidth-width) + 1 + (symbol%3)*(icon+2),
                top + 1 + row*(height+2), icon, icon};
    }
};

// The native budget applies before redistributing the strip. At 400%,
// a 184 px native slot yields a 266 px Close including the glass rail.
constexpr int maxNativeWidth = 256;

struct Layout {
    Options options{};
    Band bands[48]{};
    UINT count{};
    int width{590}, height{800};

    const Band* FindGroup(int w, int h, int close) const {
        for (UINT i = 0; i < count; ++i)
            if (bands[i].width == w && bands[i].caption == h && bands[i].closeWidth == close)
                return &bands[i];
        return nullptr;
    }

    const Band* Find(int w, int h, int face = 0) const {
        if (face >= 6 && face <= 9) return FindGroup(w, h, w);
        const Band* fallback = nullptr;
        for (UINT i = 0; i < count; ++i) {
            if (bands[i].Slot(face) != w || bands[i].caption != h) continue;
            if (bands[i].width != bands[i].closeWidth) return &bands[i];
            if (!fallback) fallback = &bands[i];
        }
        return fallback;
    }

    bool HasInFlightGroup(int w, int h, const Layout& activeLayout, bool hasActive) const {
        for (UINT i = 0; i < count; ++i) {
            const auto& b = bands[i];
            if (b.caption != h || b.width == b.closeWidth) continue;
            if (std::abs(b.Pitch() - w) <= 3 &&
                (!hasActive || !activeLayout.FindGroup(b.width, h, b.closeWidth)))
                return true;
        }
        return false;
    }

    // DWM rounds adjacent boundaries separately (e.g. 71, 70, 71).
    // Keep the exact horizontal spans, but share one vertical grid and
    // symbol size. Sort on a cache miss so discovery order doesn't matter.
    bool Add(int w, int h, int close = 0) {
        if (!close) close = w;
        if (w < 12 || w > maxNativeWidth || close < w || close > 2*w ||
            h < 10 || count == ARRAYSIZE(bands) ||
            FindGroup(w,h,close)) return false;
        Layout next = *this;
        next.bands[next.count++] = {w,h,close,0,0,0,0,0};
        std::sort(next.bands,next.bands+next.count,[](const Band& a,const Band& b) {
            if (a.caption != b.caption) return a.caption < b.caption;
            const bool ag = a.width != a.closeWidth, bg = b.width != b.closeWidth;
            if (ag != bg) return ag > bg;
            if (a.Pitch() != b.Pitch()) return a.Pitch() > b.Pitch();
            return a.width != b.width ? a.width > b.width : a.closeWidth > b.closeWidth;
        });
        next.height = 800;
        int caption = 0, nominal = 0;
        bool grouped = false;
        for (UINT i=0; i<next.count; ++i) {
            auto& b = next.bands[i];
            const bool g = b.width != b.closeWidth;
            const int rawPitch = b.Pitch();
            if (b.caption != caption || g != grouped || nominal-rawPitch > 2) {
                caption = b.caption;
                grouped = g;
                nominal = rawPitch;
            }
            // Scale the whole strip from its original pitch, not the new
            // width of any one button. Keep glyphs and horizons aligned.
            int pitch = nominal;
            b.top = next.height;
            b.inset = MulDiv(pitch,100-options.width,200);
            b.reveal = (pitch+4)/8;
            b.height = std::min(b.caption,std::max(18,MulDiv(pitch,options.height,100)));
            b.icon = std::min(std::max(7,(pitch+2)/4),b.height*3/4);
            next.width = std::max(next.width,b.Mark(2,false).x+b.icon+1);
            next.height += 4*(b.height+2);
        }
        // Don't evict a visible scale and start a theme refresh loop.
        if (next.height > 8192) return false;
        *this = next;
        return true;
    }
};

// Under atlasLock: requested sizes, completed worker bitmap, and the layout
// belonging to the actual CBitmapSourceProxy in the current theme.
Layout pending, published, active;
void* activeProxy{};
uint64_t revision{};

// Under atlasLock. A burst of new scales needs one worker, not one blocked
// threadpool callback per size. The worker consumes the latest revision.
void QueuePaintLocked() {
    if (!paintQueued) {
        paintQueued = true;
        SubmitThreadpoolWork(painter);
    }
}

enum State { Normal, Hot, Pressed, Disabled };
enum Symbol { Close, Help, Maximize, Minimize, Restore, SmallClose };
struct Color { float r, g, b; };
constexpr Color white{1,1,1}, ink{.045f,.065f,.10f};
float Unit(float x) { return std::clamp(x, 0.f, 1.f); }
Color Mix(Color a, Color b, float t) {
    return {a.r+(b.r-a.r)*t, a.g+(b.g-a.g)*t, a.b+(b.b-a.b)*t};
}

// Premultiplied source-over throughout, including the halo outside the face.
struct Pixel {
    float r{}, g{}, b{}, a{};
    void Over(Color c, float alpha) {
        r += (c.r-r)*alpha; g += (c.g-g)*alpha; b += (c.b-b)*alpha;
        a += (1-a)*alpha;
    }
    DWORD Bgra() const {
        auto byte = [](float v) { return DWORD(Unit(v)*255.f+.5f); };
        return byte(b) | (byte(g)<<8) | (byte(r)<<16) | (byte(a)<<24);
    }
};

// Active/inactive pairs in faces[]: middle, left cap, grouped Close,
// standalone Close, tool Close, then the alternate middle and left cap.
// A group has one continuous lower rim, not three rounded rectangles.
enum class Shape { Middle, Left, Right, Single };
constexpr Shape shapes[]{Shape::Middle, Shape::Left, Shape::Right, Shape::Single,
                         Shape::Single, Shape::Middle, Shape::Left};
static_assert(ARRAYSIZE(shapes) * 2 == ARRAYSIZE(faces));

Pixel Face(const Band& band, int index, State state, int glow, float x, float y) {
    const Shape shape = shapes[index / 2];
    const bool close = shape == Shape::Right || shape == Shape::Single;
    const bool inactive = index % 2 != 0;
    const bool pressed = state == Pressed, lit = state == Hot || pressed;
    const bool resting = inactive && !lit;
    const bool small = index == 8 || index == 9;
    const float mid = band.FaceSpan(index) * .5f;
    const float half = mid - (small ? 0 : band.inset);
    const float h = float(band.FaceHeight(index));
    const float scale = std::max(1.f, band.height / (small ? 13.f : 20.f));
    x -= mid;
    const float side = half - std::abs(x);
    const bool exterior = shape == Shape::Single || (x < 0 ? shape == Shape::Left : shape == Shape::Right);
    float edge = h - y;
    if (exterior) {
        const float radius = h * .24f;
        float dx = std::max(0.f, radius - side), dy = std::max(0.f, radius - edge);
        edge = dx > 0 && dy > 0 ? radius - std::sqrt(dx*dx + dy*dy) : std::min(edge,side);
    }
    const float depth = std::min(side,edge);
    const float u = x / half, v = y / h;
    const float center = Unit(1 - u*u);
    Pixel p;
    if (lit && glow) {
        // Keep light even behind the rim. Concentrate the halo towards
        // the center only as it spills outside the pane.
        float spill = Unit(1 + std::min(depth,0.f) / (band.height-h+.5f));
        float focus = Unit(.5f-edge/scale);
        float intensity = .68f + focus*(.65f*center-.33f);
        Color color = close ? Color{1,.37f,.04f} : Color{.025f,.79f,1};
        p.Over(color, glow*.01f * (pressed ? .48f : .82f) * spill*spill * intensity);
    }
    if (depth <= -.5f) return p;
    // In SP2 the outer lip, keyline and inner glint are each one texel
    // wide. Snap the start, not the thickness: the rim and divider must
    // cover the same fraction of the last pixel at non-integral scales.
    const float lipWidth = std::floor(scale+.5f);
    const float rimStart = edge-lipWidth;
    const float pane = Unit(rimStart-scale+.5f);

    // SP2's glass has a straight horizon at 8/18, a pale upper pane and
    // a much more transparent waist. Light pools at the bottom on hover.
    if (!resting) {
        float top = Unit(v * 2.25f);
        float lower = Unit((v - .445f) / .41f);
        float bloom = lower*lower * center;
        Color sky, body;
        float alpha;
        if (close) {
            sky = Mix(Color{1,.69f,.62f}, Color{.92f,.45f,.36f}, top*top);
            body = Mix(Color{.63f,.09f,.035f}, Color{.83f,.13f,.01f}, center);
            body = Mix(body, lit ? Color{1,.61f,.14f} : Color{.91f,.50f,.39f},
                       lower*lower * (.48f + .52f*center));
            alpha = lit ? 1.f : state == Disabled ? .46f : .81f;
        } else if (lit) {
            sky = Mix(Color{.75f,.88f,.97f}, Color{.57f,.77f,.89f}, top*top);
            body = Mix(Color{.015f,.27f,.52f}, Color{.12f,.51f,.74f}, center);
            body = Mix(body, Color{.06f,.90f,.96f}, Unit((.3f*lower+.85f*bloom)*center));
            alpha = .96f;
        } else {
            sky = Mix(Color{.98f,.98f,.99f}, Color{.82f,.84f,.88f}, top*top);
            body = Mix(Color{.005f,.01f,.03f}, Color{.60f,.63f,.73f}, lower*lower);
            alpha = v < .445f ? .59f - .14f*top*top : .18f + .13f*lower*lower;
        }
        float horizon = Unit((v-.445f)*h+.5f);
        Color color = Mix(sky,body,horizon);
        if (pressed) color = Mix(color,ink,.22f + .23f*(1-center)*horizon);
        p.Over(color,alpha);
    }

    // Vista's silver rim is neutral, but the red and illuminated rims
    // transmit the pane color, including the change across the horizon.
    Pixel rim = close || lit ? p : Pixel{};
    if (!resting) p.Over(white, Unit(scale+.5f-y) * (pressed ? .76f : .96f));
    constexpr Color black{0,0,0};
    // In the joined strip the left pane supplies the trailing glint.
    // The right pane owns the entire divider and its leading glint.
    // Vista 5/3/7 use a lighter divider than the rim, not a thinner one.
    if (!exterior && side < 2*scale+.5f) {
        const float first = Unit(scale+.5f-side);
        if (x < 0 || band.inset) {
            float glint = Unit(2*scale+.5f-side) - first;
            p.Over(white, (resting ? .39f : .52f) * glint);
            p.Over(black, (resting ? .30f : lit ? .55f : .40f) * first);
        } else {
            p.Over(white, (resting ? .24f : .33f) * first);
        }
    }
    if (rimStart < 2*scale+.5f) {
        const Color flare = close ? Color{1,.91f,.43f} : Color{.04f,1,1};
        float pool = lit ? Unit(center*center * (v-.65f)*6) : 0;
        float highlight = Unit(2*scale+.5f-rimStart);
        p.Over(Mix(white,flare,pool), ((resting ? .30f : .40f) + .44f*pool) * highlight);

        // Partition the pixel at the junction. The divider stops exactly
        // at the rim, with neither a second dark layer nor a gap below it.
        float inner = Unit(rimStart+.5f);
        float line = inner-pane;
        float lip = (Unit(edge+.5f)-inner) * (resting ? .50f : .66f);
        rim.Over(black, resting ? .45f : pressed ? .72f : lit || close ? .66f : .60f);
        p = {p.r*pane + rim.r*line + lip, p.g*pane + rim.g*line + lip,
             p.b*pane + rim.b*line + lip, p.a*pane + rim.a*line + lip};
    }
    return p;
}

// Vector silhouettes in a 12-unit design square, sampled at destination size.
float GlyphDistance(Symbol symbol, float x, float y) {
    auto box = [](float u, float v, float w, float h) { return std::max(std::abs(u)-w,std::abs(v)-h); };
    switch (symbol) {
    case Close: case SmallClose:
        return std::max((std::abs(std::abs(x)-std::abs(y))*.7071f)-1.12f, box(x,y,5.f,4.f));
    case Minimize: return box(x,y-2.5f,5.f,1.5f);
    case Maximize:
        return std::max(box(x,y,5.f,4.f), -box(x,y,3.f,2.f));
    case Restore: {
        float front = box(x+1,y-1,4,4);
        float back = box(x-1,y+1,4,4);
        float a = std::max(front,-box(x+1,y-1,2,2));
        float b = std::max({back,-box(x-1,y+1,2,2),1-front});
        return std::min(a,b);
    }
    case Help: {
        float arc = std::abs(std::sqrt(x*x+(y+2.25f)*(y+2.25f))-2.24f)-.83f;
        return std::min({std::max(arc,std::min(-x,y+2)), box(x,y-.82f,.84f,1.12f), box(x,y-4.2f,.92f,.92f)});
    }
    }
    return 0;
}

Pixel Glyph(Cell cell, Symbol symbol, State state, float x, float y) {
    float scale = cell.h / 12.f;
    x = (x-cell.w*.5f)/scale;
    y = (y-cell.h*.5f)/scale;
    float d = GlyphDistance(symbol,x,y);
    float alpha = state == Disabled ? .46f : 1.f;
    // Light enamel with a slate outline stays legible over bright and dark
    // glass without flipping polarity as Windows crossfades the hover state.
    Color enamel = Mix(white,Color{.82f,.83f,.86f},Unit((y+2)/6));
    Pixel p;
    p.Over({.31f,.33f,.40f}, alpha*Unit(.5f+(1.f-d)*scale));
    p.Over(enamel, alpha*Unit(.5f-d*scale));
    return p;
}

void Rasterize(IWICBitmap* bitmap, IWICBitmapSource* stock, const Layout& layout) {
    com_ptr<IWICBitmapLock> lock;
    check_hresult(bitmap->Lock(nullptr, WICBitmapLockWrite, lock.put()));
    UINT size, stride;
    BYTE* data;
    check_hresult(lock->GetStride(&stride));
    check_hresult(lock->GetDataPointer(&size, &data));
    if (stride < UINT(layout.width)*4 || UINT64(stride)*(layout.height-1)+layout.width*4 > size)
        throw winrt::hresult_error(E_INVALIDARG);
    check_hresult(stock->CopyPixels(nullptr,stride,size,data));
    auto paint = [&](Cell cell, auto sample) {
        for (int y=0; y<cell.h; ++y) {
            auto row = reinterpret_cast<DWORD*>(data + (cell.y+y)*stride) + cell.x;
            for (int x=0; x<cell.w; ++x) row[x] = sample(x+.5f,y+.5f).Bgra();
            // Extrude one texel for transformed/animated draws. Never let
            // bilinear filtering pick up a neighboring state or clear gutter.
            row[-1] = row[0];
            row[cell.w] = row[cell.w-1];
        }
        BYTE* start = data + cell.y*stride + (cell.x-1)*4;
        BYTE* end = start + cell.h*stride;
        memcpy(start-stride,start,(cell.w+2)*4);
        memcpy(end,end-stride,(cell.w+2)*4);
    };
    for (UINT n=0; n<layout.count; ++n) {
        const auto& band = layout.bands[n];
        for (int i=0; i<10; ++i) for (int s=0; s<4; ++s) {
            auto cell = band.Background(i,s);
            paint(cell,[&](float x,float y) { return Face(band,i,State(s),layout.options.glow,x,y); });
        }
        for (int i=0; i<6; ++i) for (bool disabled : {false,true}) {
            auto cell = band.Mark(i,disabled);
            paint(cell,[&](float x,float y) { return Glyph(cell,Symbol(i),disabled ? Disabled : Normal,x,y); });
        }
    }
}

bool MatchesStock(const BYTE* data, DWORD size) {
    BYTE hash[sizeof(stockHash)];
    DWORD bytes = sizeof(hash);
    return data && size && CryptHashCertificate2(BCRYPT_SHA256_ALGORITHM, 0, nullptr, data, size, hash, &bytes)
        && bytes == sizeof(hash) && memcmp(hash, stockHash, bytes) == 0;
}

// Read only the pinned system resource, as data. Never load a user-supplied
// theme or pass DWM a lazy decoder referencing the mod or the mapped file.
com_ptr<IWICBitmap> MakeAtlas(const Layout& layout) {
    WCHAR path[MAX_PATH];
    UINT n = GetSystemWindowsDirectoryW(path, ARRAYSIZE(path));
    constexpr WCHAR suffix[] = L"\\Resources\\Themes\\Aero\\Aero.msstyles";
    if (!n || n > ARRAYSIZE(path)-ARRAYSIZE(suffix)) return {};
    memcpy(path+n, suffix, sizeof(suffix));
    struct Resource {
        HMODULE handle;
        ~Resource() { if (handle) FreeLibrary(handle); }
    } file{LoadLibraryExW(path,nullptr,LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE)};
    if (!file.handle) return {};
    HRSRC resource = FindResourceW(file.handle,MAKEINTRESOURCEW(1718),L"STREAM");
    if (!resource) return {};
    HGLOBAL bytes = LoadResource(file.handle,resource);
    if (!bytes) return {};
    auto data = static_cast<BYTE*>(LockResource(bytes));
    DWORD size = SizeofResource(file.handle,resource);
    if (!MatchesStock(data,size)) return {};
    com_ptr<IWICImagingFactory> factory;
    check_hresult(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(factory.put())));
    com_ptr<IWICStream> stream;
    check_hresult(factory->CreateStream(stream.put()));
    check_hresult(stream->InitializeFromMemory(data,size));
    com_ptr<IWICBitmapDecoder> decoder;
    check_hresult(factory->CreateDecoderFromStream(stream.get(),nullptr,WICDecodeMetadataCacheOnLoad,decoder.put()));
    com_ptr<IWICBitmapFrameDecode> source;
    check_hresult(decoder->GetFrame(0,source.put()));
    com_ptr<IWICBitmapSource> pixels;
    check_hresult(WICConvertBitmapSource(GUID_WICPixelFormat32bppPBGRA,source.get(),pixels.put()));
    com_ptr<IWICBitmap> bitmap;
    check_hresult(factory->CreateBitmap(layout.width,layout.height,GUID_WICPixelFormat32bppPBGRA,
                                        WICBitmapCacheOnLoad,bitmap.put()));
    Rasterize(bitmap.get(),pixels.get(),layout);
    return bitmap;
}

void CALLBACK PaintButtons(PTP_CALLBACK_INSTANCE, void*, PTP_WORK) noexcept {
    while (!stopping) {
        AcquireSRWLockShared(&atlasLock);
        const auto version = revision;
        const auto layout = pending;
        ReleaseSRWLockShared(&atlasLock);
        com_ptr<IWICBitmap> next;
        Status result = layout.options.enabled ? Status::Waiting : Status::Native;
        if (layout.count) {
            HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
            try {
                next = MakeAtlas(layout);
                if (!next) result = Status::DifferentStyle;
            } catch (...) {
                result = Status::PaintFailed;
            }
            if (SUCCEEDED(hr)) CoUninitialize();
        }
        AcquireSRWLockExclusive(&atlasLock);
        if (version != revision || stopping) {
            ReleaseSRWLockExclusive(&atlasLock);
            continue;
        }
        std::swap(buttons,next);
        published = layout;
        paintQueued = false;
        StatusChanged(result);
        ReleaseSRWLockExclusive(&atlasLock);
        Refresh(false);
        return;
    }
}

void Select(Options options) {
    if (!options.enabled) options = {};
    AcquireSRWLockExclusive(&atlasLock);
    if (!stopping && !(options == pending.options)) {
        if (!options.enabled || options.height != pending.options.height ||
            options.width != pending.options.width) pending = {};
        pending.options = options;
        requested = options;
        ++revision;
        if (ready) QueuePaintLocked();
    }
    ReleaseSRWLockExclusive(&atlasLock);
}

void Shutdown() {
    // Pair with submissions before closing the work object.
    AcquireSRWLockExclusive(&atlasLock);
    requested = Options{};
    ReleaseSRWLockExclusive(&atlasLock);
    WaitForThreadpoolWorkCallbacks(painter, TRUE);
    CloseThreadpoolWork(painter);
}

HRESULT CreateTheme(HINSTANCE instance, HTHEME theme, int part, void** result) {
    if (ready && !stopping && theme && theme == getTheme(0)) {
        AcquireSRWLockExclusive(&atlasLock);
        activeProxy = nullptr;
        applied = false;
        auto bitmap = buttons;
        auto layout = published;
        ReleaseSRWLockExclusive(&atlasLock);
        if (bitmap && requested.load().enabled) {
            void* data{};
            DWORD size{};
            if (highContrast()) {
                StatusChanged(Status::Native);
            } else if (FAILED(GetThemeStream(theme,0,0,TMT_DISKSTREAM,&data,&size,instance)) ||
                       !MatchesStock(static_cast<BYTE*>(data),size)) {
                StatusChanged(Status::DifferentStyle);
            } else {
                void* replacement{};
                HRESULT hr = createBitmap(bitmap.get(),nullptr,&replacement);
                if (SUCCEEDED(hr) && replacement) {
                    *result = replacement;
                    AcquireSRWLockExclusive(&atlasLock);
                    active = layout;
                    activeProxy = Field<void*>(replacement,0x10);
                    applied = true;
                    ReleaseSRWLockExclusive(&atlasLock);
                    StatusChanged(Status::Applied);
                    return hr;
                }
                StatusChanged(Status::CreationFailed);
            }
        }
    }
    return createTheme(instance,theme,part,result);
}

// A native crop retains the parent's proxy (+0x10) and its inset rectangle
// (+0x50) on kUiPdb. Recognize the state before replacing either layer.
int StateOf(Cell cell, RECT crop) {
    if (crop.left != cell.x || crop.right != cell.x + cell.w) return -1;
    for (int s=0; s<4; ++s) {
        int y = cell.y + s*(cell.h+2);
        if (crop.top == y && crop.bottom == y+cell.h) return s;
    }
    return -1;
}

// Reserve both slot widths in one generation. Do not move a hit boundary
// until the corresponding artwork is available in the active theme.
bool GroupReady(int standard, int close, int height, Options options) {
    AcquireSRWLockShared(&atlasLock);
    bool available = activeProxy && active.options == options &&
                     active.FindGroup(standard,height,close) != nullptr;
    bool missing = !available && !pending.FindGroup(standard,height,close);
    ReleaseSRWLockShared(&atlasLock);
    if (missing) {
        AcquireSRWLockExclusive(&atlasLock);
        if (!stopping && options == pending.options && pending.Add(standard,height,close)) {
            ++revision;
            QueuePaintLocked();
        }
        ReleaseSRWLockExclusive(&atlasLock);
    }
    return available;
}

// On kUiPdb, EnsureNonClientAreaButton stores Help/Min/Max/Close in
// slots 0..3. DoHitTest and UpdateAtlasPositionAndSize both use the
// CVisual size. Adjust those visuals together, never just the sprite.
HRESULT PositionButtons(void* window) {
    HRESULT hr = positionButtons(window);
    auto options = requested.load();
    if (FAILED(hr) || !ready || stopping || !options.enabled || highContrast() ||
        Field<void*>(window,0x1e8)) return hr;

    void* minimize = Field<void*>(window,0x1f0);
    void* maximize = Field<void*>(window,0x1f8);
    void* close = Field<void*>(window,0x200);
    if (!minimize || !maximize || !close ||
        Field<int>(minimize,0x80) != HTMINBUTTON || Field<int>(maximize,0x80) != HTMAXBUTTON ||
        Field<int>(close,0x80) != HTCLOSE) return hr;

    const auto a = Field<SIZE>(minimize,0x48);
    const auto b = Field<SIZE>(maximize,0x48);
    const auto c = Field<SIZE>(close,0x48);
    int right = Field<int>(close,0x54);
    if (a.cy != b.cy || b.cy != c.cy || a.cy < 10 ||
        a.cx < 24 || a.cx > maxNativeWidth || b.cx < a.cx-2 || b.cx > a.cx+2 ||
        c.cx < a.cx-2 || c.cx > a.cx+2 ||
        Field<int>(maximize,0x54) != int64_t(right)+c.cx ||
        Field<int>(minimize,0x54) != int64_t(right)+c.cx+b.cx) return hr;

    // SP2 grouped faces: 26:26:44, after reserving the outer glass rail.
    // Give the rounding remainder to Close so both endpoints stay fixed.
    int total = a.cx+b.cx+c.cx;
    int rail = ((total+1)/3+4)/8;
    int standard = MulDiv(total-rail,26,96);
    int last = total-2*standard;
    if (!GroupReady(standard,last,a.cy,options)) return hr;

    setSize(close,last,a.cy);
    setRightInset(maximize,right+last);
    setSize(maximize,standard,a.cy);
    setRightInset(minimize,right+last+standard);
    setSize(minimize,standard,a.cy);
    return hr;
}

bool Lookup(void* proxy, int w, int h, int face, Options options, Band& band) {
    const bool single = face >= 6 && face <= 9;
    AcquireSRWLockShared(&atlasLock);
    const bool readyProxy = proxy == activeProxy && active.options == options;
    const Band* found = readyProxy ? active.Find(w,h,face) : nullptr;
    if (found) {
        band = *found;
        ReleaseSRWLockShared(&atlasLock);
        return true;
    }
    const bool missing = !pending.Find(w,h,face) &&
                         (single || !pending.HasInFlightGroup(w,h,active,readyProxy));
    ReleaseSRWLockShared(&atlasLock);
    if (missing) {
        AcquireSRWLockExclusive(&atlasLock);
        const bool readyNow = proxy == activeProxy && active.options == options;
        if (!stopping && options == pending.options &&
            (single || !pending.HasInFlightGroup(w,h,active,readyNow)) &&
            pending.Add(w,h)) {
            ++revision;
            QueuePaintLocked();
        }
        ReleaseSRWLockExclusive(&atlasLock);
    }
    return false;
}

// CAtlasButton::AppendAtlas runs after layout on both native crossfade
// layers. Submit unit-scale pairs through DWM's own clip/RTL helper. Do not
// resize CButton, mutate its bitmap pointers or alter its input rectangle.
HRESULT AppendButton(void* image, void* rects) {
    const auto options = requested.load();
    auto native = [&] { return appendButton(image,rects); };
    if (!ready || stopping || !options.enabled || highContrast()) return native();
    const auto size = Field<SIZE>(image,0x18);
    if (size.cx < 12 || size.cx > 2*maxNativeWidth || size.cy < 10) return native();
    const auto background = Field<const void*>(image,0x48);
    if (!background) return native();
    void* proxy = Field<void*>(background,0x10);
    if (!proxy) return native();
    const RECT crop = Field<RECT>(background,0x50);
    int face=0, state=-1;
    for (; face<int(ARRAYSIZE(faces)); ++face) {
        state = StateOf(faces[face],crop);
        if (state >= 0) break;
    }
    if (state < 0) return native();
    int symbol=-1, glyphState=-1;
    if (auto glyph = Field<const void*>(image,0x80)) {
        if (Field<void*>(glyph,0x10) != proxy) return native();
        auto mark = Field<RECT>(glyph,0x50);
        for (const auto& set : glyphs) {
            for (int i=0; i<int(ARRAYSIZE(set)); ++i) {
                for (auto cell : set[i]) {
                    glyphState = StateOf(cell,mark);
                    if (glyphState >= 0) break;
                }
                if (glyphState >= 0) { symbol=i; break; }
            }
            if (symbol >= 0) break;
        }
        if (symbol < 0) return native();
    }
    Band band;
    if (!Lookup(proxy,size.cx,size.cy,face,options,band)) return native();

    const auto pos = Field<POINT>(image,0x10);
    auto submit = [&](Cell cell, int dx, int dy, bool reverse) {
        D2D_RECT_F src{float(cell.x),float(cell.y),float(cell.x+cell.w),float(cell.y+cell.h)};
        float left = float(pos.x) + dx, top = float(pos.y) + dy;
        D2D_RECT_F dst{left,top,left+cell.w,top+cell.h};
        return appendRect(image,rects,src,dst,reverse);
    };
    HRESULT hr = submit(band.Background(face,state),0,0,false);
    if (SUCCEEDED(hr) && symbol >= 0) {
        int dx = (band.FaceSpan(face)-band.icon+1)/2;
        int dy = (band.FaceHeight(face)-band.icon+1)/2;
        hr = submit(band.Mark(symbol,glyphState == Disabled),dx,dy,Field<BYTE>(image,0x90) != 0);
    }
    if (SUCCEEDED(hr) && status.load() == Status::Applied) StatusChanged(Status::Drawing);
    return hr;
}
}  // namespace chrome


namespace title {
struct alignas(4) Options {
    bool enabled;
    uint8_t glow, scale;
    bool operator==(const Options&) const = default;
};
static_assert(std::atomic<Options>::is_always_lock_free);
std::atomic<Options> requested{};
enum class Status { Waiting, Failed, Drawn };
std::atomic<Status> status{};
}  // namespace title

// Ordered by pipeline position. A later clipped or offscreen frame shouldn't
// erase evidence that an earlier attempt made it past the same check.
enum class Step : UINT {
    Waiting, DeviceTarget, ApplyState, LocalShape, LocalRects, LocalCount, LocalRead,
    Sheet, Owner, Transform, Bounds, BoundsRange, Occlusion, WorldShape, WorldRects,
    WorldCount, WorldRead, Coverage, Clipped, Visible, Device, FlushList, Context, Flush,
    Surface, DeviceSetup, Paint, Drawn
};
struct DrawResult {
    Step step{Step::Waiting};
    HRESULT hr{S_OK};
};
std::atomic<DrawResult> captionResult{}, borderResult{};

void WriteResult(PCWSTR key, DrawResult result) {
    static constexpr PCWSTR reasons[]{
        L"Waiting for native draw", L"No device target", L"ApplyRenderStateInternal failed",
        L"No local shape", L"Local shape is not rectangular", L"Local rectangle count outside 1-64",
        L"Could not read local rectangles", L"Extended sheet, not a frame", L"Unknown D2D context owner",
        L"Unsupported frame transform", L"GetTightBounds failed", L"Empty or out-of-range bounds",
        L"GetUnOccludedWorldShape failed", L"No visible world shape", L"World shape is not rectangular",
        L"World rectangle count outside 1-64", L"Could not read world rectangles",
        L"Cannot safely subtract foreground coverage",
        L"No whole pixels inside clip", L"Visible geometry collected", L"No D3D device",
        L"FlushDrawList failed", L"No D2D context", L"D2D flush failed",
        L"Unsupported or inaccessible render target", L"GPU initialization failed", L"No draw submitted",
        L"Draw submitted through D2D clip"
    };
    static_assert(ARRAYSIZE(reasons) == static_cast<UINT>(Step::Drawn) + 1);
    auto reason = reasons[static_cast<UINT>(result.step)];
    if (FAILED(result.hr)) {
        wchar_t text[128];
        swprintf_s(text, ARRAYSIZE(text), L"%ls (0x%08lX)", reason, static_cast<ULONG>(result.hr));
        Wh_SetStringValue(key, text);
    } else {
        Wh_SetStringValue(key, reason);
    }
}

template<class T>
void Advance(std::atomic<T>& progress, T next);


namespace outline {
constexpr float nativeRadius = 8.f, radius = 6.f;
float (*cornerRadius)(void*);
bool (*maximizedOrSnapped)(const void*);
bool (*sheetOfGlass)(const void*);
HRESULT (*createSurface)(float, int, const D2D1_COLOR_F&, int, int, void**);
// The uDWM-local inline helper on kUiPdb takes only the context and effect.
// Its optional parameters are constant-folded at all three call sites.
void (*drawImage)(ID2D1DeviceContext*, ID2D1Effect*);
const BYTE* imageBase;

enum class Status { Waiting, Rounded, NativeShadow, Painted };
std::atomic<Status> status{};
std::atomic<bool> shadowsEnabled{false};

void ReportStatus() {
    static constexpr PCWSTR names[]{L"Waiting for a restored frame", L"Rounded frame selected",
        L"Shadow brush unavailable; using Windows shadow", L"Liquid Aero shadow drawn",
        L"Windows default shadows"};
    static int last = -1;
    int index = shadowsEnabled ? int(status.load()) : 4;
    if (last != index) Wh_SetStringValue(L"outlineStatus", names[index]);
    last = index;
}

float CornerRadius(void* window) {
    const float native = cornerRadius(window);
    // The radius selects the cached border/shadow surface as well as the
    // animated clip. Never reuse a custom surface in Windows shadow mode.
    if (!shadowsEnabled || native != nativeRadius || !ready || stopping || highContrast() ||
        maximizedOrSnapped(window))
        return native;
    // Match UpdateNCAreaBackground's legacy frame eligibility on kUiPdb.
    const auto data = Field<const void*>(window, 0x2c8);
    const auto type = Field<UINT>(window, 0x320);
    const auto margins = Field<MARGINS>(window, 0x25c);
    if (!data || !(Field<BYTE>(data, 0x2e0) & 8) || type == 2 || type == 3 ||
        Field<UINT>(data, 0xcc) > DWMSBT_NONE || sheetOfGlass(window) ||
        !(margins.cxLeftWidth || margins.cxRightWidth || margins.cyTopHeight || margins.cyBottomHeight))
        return native;
    Advance(status, Status::Rounded);
    return radius;
}

// Equal-opacity contours fitted to the four outside edges of Vista SP2
// parts 35/58/43/2. Distances are in DIPs, ordered from the penumbra inward.
struct Contour { float alpha, left, top, right, bottom; };
constexpr Contour active[]{
    {  2, 13.5f, 13.5f, 17.5f, 17.5f}, {  5, 12.0f, 11.8f, 16.0f, 15.8f},
    { 10, 10.9f, 10.4f, 15.0f, 14.6f}, { 16,  9.8f,  9.3f, 13.9f, 13.3f},
    { 24,  8.7f,  8.2f, 12.7f, 12.2f}, { 34,  7.4f,  6.9f, 11.4f, 10.9f},
    { 46,  6.2f,  5.6f, 10.2f,  9.6f}, { 59,  5.1f,  4.4f,  9.1f,  8.4f},
    { 73,  3.9f,  3.3f,  7.8f,  7.3f}, { 88,  2.8f,  2.4f,  6.7f,  6.1f},
    {104,  2.1f,  1.7f,  5.6f,  4.9f}, {121,  1.4f,  1.2f,  4.3f,  3.6f},
    {138,  0.9f,  0.7f,  2.8f,  2.2f}, {151,  0.0f,  0.0f,  1.8f,  1.4f},
    {164,  0.0f,  0.0f,  1.1f,  0.9f}, {173,  0.0f,  0.0f,  0.6f,  0.0f},
};
constexpr Contour inactive[]{
    {  3,  7.0f,  7.0f,  9.0f,  9.0f}, {  9,  6.1f,  5.9f,  8.1f,  7.9f},
    { 18,  5.1f,  4.9f,  7.1f,  6.9f}, { 31,  4.0f,  3.9f,  6.0f,  5.9f},
    { 47,  3.0f,  2.9f,  5.0f,  4.9f}, { 65,  2.2f,  2.2f,  4.0f,  3.9f},
    { 85,  1.6f,  1.6f,  3.1f,  3.0f}, {105,  1.2f,  1.1f,  2.3f,  2.2f},
    {123,  0.7f,  0.7f,  1.6f,  1.5f}, {140,  0.0f,  0.0f,  1.1f,  1.0f},
    {153,  0.0f,  0.0f,  0.6f,  0.6f},
};

bool Paint(ID2D1DeviceContext* dc, int dpi, bool dim) {
    // CreateBorderSurface has already pushed the rounded interior exclusion
    // layer and the backing surface offset. Do not change either or paint a
    // second border. Native styles 2–5 use a 64 DIP cell at (64, 32).
    if (dc->GetPrimitiveBlend() != D2D1_PRIMITIVE_BLEND_SOURCE_OVER) return false;
    com_ptr<ID2D1SolidColorBrush> brush;
    if (FAILED(dc->CreateSolidColorBrush(D2D1::ColorF(0), brush.put()))) return false;
    const float scale = dpi / 96.f;
    const std::span<const Contour> profile = dim ? std::span<const Contour>(inactive)
                                                 : std::span<const Contour>(active);
    // At high DPI a single contour can span several pixels. Spread its
    // opacity across that interval, keeping the measured midpoint fixed.
    const int samples = std::clamp(int(std::ceil(scale)), 1, 6);
    // Soften Vista's cumulative opacity, not each overlapping draw.
    constexpr float shadowStrength = .12f;
    float previous = 0;
    for (size_t i = 0; i < profile.size(); ++i) {
        const auto& c = profile[i];
        const float start = i ? profile[i - 1].alpha * shadowStrength : 0.f;
        const float target = c.alpha * shadowStrength;
        for (int j = 0; j < samples; ++j) {
            // Round the cumulative alpha, not each faint HiDPI increment.
            // Otherwise an 8-bit surface can lose the entire shadow.
            const float alpha = std::round(start + (target - start) * (j + 1) / samples);
            if (alpha == previous) continue;
            const float t = (j + .5f) / samples - .5f;
            const auto& neighbor = t < 0 ? profile[i ? i - 1 : i] : profile[std::min(i + 1, profile.size() - 1)];
            auto edge = [t](float a, float b) { return a + (b - a) * std::abs(t); };
            const float l = edge(c.left, neighbor.left), r = edge(c.right, neighbor.right);
            const float top = edge(c.top, neighbor.top), bottom = edge(c.bottom, neighbor.bottom);
            const D2D1_ROUNDED_RECT shape{
                {(64 - l) * scale, (32 - top) * scale, (128 + r) * scale, (96 + bottom) * scale},
                (radius + (l + r) * .5f) * scale, (radius + (top + bottom) * .5f) * scale};
            // Source-over adds only the opacity not already underneath.
            brush->SetOpacity((alpha - previous) / (255.f - previous));
            previous = alpha;
            dc->FillRoundedRectangle(shape, brush.get());
        }
    }
    return true;
}

// The border is cached by radius, DPI, color and style. Replace the pair of
// shadow effects only while uDWM builds a matching nine-grid cache entry.
struct Pass {
    int dpi;
    bool dim;
    ID2D1DeviceContext* handled{};
};
thread_local Pass* current{};

HRESULT CreateSurface(float rounding, int dpi, const D2D1_COLOR_F& color,
                      int border, int shadow, void** surface) {
    // GetShadowStyle selects 0 for maximized, 1 for small windows,
    // 2/3 for active and 4/5 for inactive standard windows.
    const bool eligible = rounding == radius && dpi > 0 && shadow >= 2 && shadow <= 5 &&
                          shadowsEnabled && ready && !stopping && !highContrast();
    Pass pass{dpi, shadow >= 4};
    struct Restore {
        Pass* previous;
        ~Restore() { current = previous; }
    } restore{std::exchange(current, eligible ? &pass : nullptr)};
    HRESULT hr = createSurface(rounding, dpi, color, border, shadow, surface);
    if (eligible && SUCCEEDED(hr))
        Advance(status, pass.handled ? Status::Painted : Status::NativeShadow);
    return hr;
}

void DrawImage(ID2D1DeviceContext* dc, ID2D1Effect* effect) {
    // kUiPdb: only these two calls are inside the exclusion layer. Never
    // suppress the other effect if the first had to use native rendering.
    if (current) {
        const auto caller = __builtin_return_address(0);
        if (caller == imageBase + 0x17ecd && Paint(dc, current->dpi, current->dim)) {
            current->handled = dc;
            return;
        }
        if (caller == imageBase + 0x17f33 && current->handled == dc) return;
    }
    drawImage(dc, effect);
}
}  // namespace outline


void CALLBACK Report(PTP_CALLBACK_INSTANCE, void*, PTP_WORK) noexcept {
    static constexpr PCWSTR names[]{
        L"Shaders ready", L"Native color marked", L"Marked brush identified",
        L"Drawing context matched", L"Visible frame geometry collected",
        L"Render target opened", L"Border draw submitted", L"Caption draw submitted",
        L"Glass suspended after GPU failure"
    };
    static SRWLOCK lock = SRWLOCK_INIT;
    static size_t lastStage = ARRAYSIZE(names);
    static Step lastCaption{}, lastBorder{};
    static bool reportedAuto{};
    static OverlayStep lastOverlay{};
    static UINT lastRecovery{};
    AcquireSRWLockExclusive(&lock);
    chrome::ReportStatus();
    outline::ReportStatus();
    static int lastTitle = -1;
    int titleIndex = title::requested.load().enabled ? int(title::status.load()) : 3;
    if (titleIndex != lastTitle) {
        static constexpr PCWSTR names[]{L"Waiting for native title", L"Title brush failed; using Windows text",
                                        L"Liquid Aero title drawn", L"Windows titles"};
        Wh_SetStringValue(L"titleStatus", names[titleIndex]);
        lastTitle = titleIndex;
    }
    auto current = static_cast<size_t>(stage.load());
    auto caption = captionResult.load();
    auto border = borderResult.load();
    auto overlay = overlayStep.load();
    if (overlay != lastOverlay) {
        static constexpr PCWSTR overlayNames[]{
            L"Waiting for glass in occlusion pass", L"Occlusion pass started",
            L"Glass brush found; waiting for trackable geometry",
            L"Tracking glass in occlusion pass", L"Requested composition behind glass"
        };
        Wh_SetStringValue(L"overlayStatus", overlayNames[static_cast<size_t>(overlay)]);
        lastOverlay = overlay;
    }
    const UINT recovery = overlayRecovery.load();
    if (recovery != lastRecovery) {
        Wh_SetIntValue(L"overlayRecovery", recovery);
        lastRecovery = recovery;
    }
    if (current != lastStage) Wh_SetStringValue(L"frameStatus", names[current]);
    if (caption.step != lastCaption) WriteResult(L"captionStatus", caption);
    if (border.step != lastBorder) WriteResult(L"borderStatus", border);
    if (!reportedAuto && autoBackdropReplaced.load()) {
        Wh_SetIntValue(L"autoBackdropReplaced", 1);
        reportedAuto = true;
    }
    lastStage = current;
    lastCaption = caption.step;
    lastBorder = border.step;
    ReleaseSRWLockExclusive(&lock);
}

template<class T>
void Advance(std::atomic<T>& progress, T next) {
    auto previous = progress.load(std::memory_order_relaxed);
    while (previous < next) {
        if (progress.compare_exchange_weak(previous, next)) {
            SubmitThreadpoolWork(reporter);
            break;
        }
    }
}

void Reached(Stage next) { Advance(stage, next); }

namespace shaderCache {
using Code = LiquidGlassCore::ShaderBytecode;
struct Program {
    const char* entry;
    const char* target;
    progress::Phase phase;
    com_ptr<ID3DBlob> Code::*blob;
};
constexpr Program programs[]{
    {"vs", "vs_5_0", progress::Phase::Vertex, &Code::vertex},
    {"frameBlurPs", "ps_5_0", progress::Phase::Blur, &Code::blur},
    {"framePs", "ps_5_0", progress::Phase::Glass, &Code::pixel},
};
constexpr PCWSTR key = L"frameShaders";

// Detect source edits independently of the mod version. This is only a
// freshness check; it never authenticates bytes from Windhawk storage.
uint64_t InputKey() {
    const auto& source = FrameRenderer::FrameShaderSource();
    uint64_t hash = LiquidGlassCore::ShaderHash(14695981039346656037ULL, source.data(), source.size());
    auto add = [&](const char* s) { hash = LiquidGlassCore::ShaderHash(hash, s, strlen(s) + 1); };
    for (auto& macro : LiquidGlassCore::kMacros) {
        if (!macro.Name) break;
        add(macro.Name);
        add(macro.Definition);
    }
    for (auto& program : programs) {
        add(program.entry);
        add(program.target);
    }
    const auto flags = LiquidGlassCore::kCompileFlags;
    return LiquidGlassCore::ShaderHash(hash, &flags, sizeof(flags));
}

// Release pins: InputKey() and the SHA-256 of D3DCompressShaders in program
// order. Only the exact reference bundle may reach the DXBC parser in DWM.
// A different compiler or edited source can still run, without persistence.
constexpr uint64_t inputs = 0x8fa0c2981eabc941ULL;
constexpr size_t packedSize = 31351;
bool Trusted(const void* data, size_t size) {
    static constexpr BYTE expected[]{
        0xbd,0xa5,0x5d,0x95,0x8d,0x53,0xc9,0xbf,0xd5,0xfc,0x78,0x80,0x8c,0xad,0x03,0xfb,
        0x12,0xd8,0x7f,0xa8,0x1f,0x0f,0xa0,0x60,0x95,0x20,0x88,0x90,0x8e,0x39,0x36,0x37};
    BYTE hash[sizeof(expected)];
    DWORD length = sizeof(hash);
    return size == packedSize && CryptHashCertificate2(BCRYPT_SHA256_ALGORITHM, 0, nullptr,
        static_cast<const BYTE*>(data), DWORD(size), hash, &length) &&
        length == sizeof(expected) && !memcmp(hash, expected, length);
}

bool Read(Code& code) {
    std::unique_ptr<BYTE[]> data(new (std::nothrow) BYTE[packedSize]);
    if (!data || !Trusted(data.get(), Wh_GetBinaryValue(key, data.get(), packedSize))) return false;
    ID3DBlob* blobs[ARRAYSIZE(programs)]{};
    UINT count{};
    HRESULT hr = D3DDecompressShaders(data.get(), packedSize, ARRAYSIZE(blobs), 0, nullptr, 0, blobs, &count);
    Code loaded;
    bool valid = SUCCEEDED(hr) && count == ARRAYSIZE(blobs);
    for (UINT i = 0; i < ARRAYSIZE(blobs); ++i) {
        (loaded.*programs[i].blob).attach(blobs[i]);
        if (!blobs[i]) valid = false;
    }
    if (valid) code = std::move(loaded);
    return valid;
}

bool PrepareCode(Code& code) {
    const bool cacheable = InputKey() == inputs;
    if (cacheable && Read(code)) {
        Wh_SetStringValue(L"shaderCache", L"Reused verified shaders");
        return true;
    }
    Wh_SetStringValue(L"frameStatus", L"Compiling shaders");
    D3D_SHADER_DATA parts[ARRAYSIZE(programs)]{};
    for (UINT i = 0; i < ARRAYSIZE(programs); ++i) {
        if (stopping) return false;
        const auto& program = programs[i];
        progress::Publish(program.phase);
        auto& blob = code.*program.blob;
        FrameRenderer::CompileFrameShader(program.entry, program.target, blob);
        parts[i] = {blob->GetBufferPointer(), blob->GetBufferSize()};
    }
    if (stopping) return false;
    com_ptr<ID3DBlob> packed;
    const bool saved = cacheable &&
        SUCCEEDED(D3DCompressShaders(ARRAYSIZE(parts), parts, 0, packed.put())) &&
        Trusted(packed->GetBufferPointer(), packed->GetBufferSize()) &&
        Wh_SetBinaryValue(key, packed->GetBufferPointer(), packedSize);
    Wh_SetStringValue(L"shaderCache", saved ? L"Saved verified shaders" : L"Compiled without caching");
    return true;
}
}  // namespace shaderCache

void CALLBACK Prepare(PTP_CALLBACK_INSTANCE instance, void*, PTP_WORK) noexcept {
    CallbackMayRunLong(instance);
    try {
        Wh_SetStringValue(L"frameStatus", L"Preparing shaders");
        Wh_SetIntValue(L"autoBackdropReplaced", 0);
        Wh_SetStringValue(L"overlayStatus", L"Waiting for glass in occlusion pass");
        Wh_SetIntValue(L"overlayRecovery", 0);
        WriteResult(L"captionStatus", {});
        WriteResult(L"borderStatus", {});
        LiquidGlassCore::ShaderBytecode code;
        if (!shaderCache::PrepareCode(code) || stopping) return;
        shaders = std::move(code);
        SubmitThreadpoolWork(reporter);
        AcquireSRWLockExclusive(&chrome::atlasLock);
        ready = true;
        const bool buttons = chrome::requested.load().enabled;
        if (buttons && !stopping) chrome::QueuePaintLocked();
        ReleaseSRWLockExclusive(&chrome::atlasLock);
        progress::Publish(progress::Phase::Ready);
        if (!buttons && !stopping) chrome::Refresh(false);
        Wh_Log(L"Liquid frame shaders ready");
    } catch (...) {
        Wh_Log(L"Frame shaders unavailable: %08X", winrt::to_hresult().value);
        Wh_SetStringValue(L"frameStatus", L"Shader compilation failed");
        progress::Publish(progress::Phase::Failed);
    }
}


struct FrameCommand {
    void* geometry{};
    bool caption{}, dark{};
    float inactive{};
    bool maximized{};
};

// The legacy solid brush crosses from uDWM into dwmcore. Keep the exact
// same marker test in both the occlusion and render walks. Six fade bits
// and two style bits occupy the middle of an otherwise fixed float tag.
constexpr UINT frameSignature = 0x3f7c1005;
float FrameTag(bool caption, bool maximized, float inactive) {
    const UINT step = UINT(inactive * 63.f + .5f);
    return std::bit_cast<float>(frameSignature | (step << 4) |
                                (caption ? 0x400u : 0) | (maximized ? 0x800u : 0));
}

bool ClassifyFrame(float tag, FrameCommand& frame) {
    const UINT bits = std::bit_cast<UINT>(tag);
    if ((bits & ~0xff0u) != frameSignature) return false;
    frame.caption = (bits & 0x400) != 0;
    frame.maximized = (bits & 0x800) != 0;
    frame.inactive = ((bits >> 4) & 63) / 63.f;
    return true;
}

bool MaximizedMaterial(const void* window) {
    // GetCurrentStyle on kUiPdb tests WS_MAXIMIZE, whereas the corner
    // helper also accepts the snap flag in the next style word. Preserve
    // the app's explicit text color and backdrop instead of forcing black.
    auto data = Field<const void*>(window, 0x2c8);
    return data && (Field<DWORD>(data, 0x74) & WS_MAXIMIZE) &&
           !Field<COLORREF>(data, 0xc4) && Field<UINT>(data, 0xcc) <= DWMSBT_NONE &&
           !outline::sheetOfGlass(window);
}

namespace activation {
bool (*animationsEnabled)();
bool (*visible)(const void*);
bool (*willCloak)(const void*);
bool (*checkAnimations)(void*);
HRESULT (*fireTimeEvents)(void*, bool*);
void* (*findWindowData)(void*, HWND);
void (*setDirty)(void*, DWORD);

// Both UpdateNCAreaBackground and FireTimeEvents run under the uDWM scene
// lock. The event thread's scheduler only reads the atomic pending flag.
// Keep weak identities, never a reference to a visual or a window callback.
using Clock = std::chrono::steady_clock;
constexpr auto duration = std::chrono::milliseconds(140);
// Time events can arrive in bursts. Bound extra NC invalidations to
// eight intermediate samples, without delaying the final scene update.
constexpr auto tickInterval = std::chrono::milliseconds(16);
struct Fade {
    HWND hwnd;
    uintptr_t identity;
    Clock::time_point start;
    float from, to;
    bool maximized;
    bool finishing{};
    Clock::time_point nextTick = start + tickInterval;

    float Sample(Clock::time_point now) const {
        const float t = std::clamp(std::chrono::duration<float, std::milli>(now - start).count() /
                                   duration.count(), 0.f, 1.f);
        return std::lerp(from, to, t * (2.f - t));
    }
};
Fade fades[16];
UINT count{};
std::atomic<bool> pending{};

void Remove(UINT i) {
    fades[i] = fades[--count];
    if (!count) pending = false;
}

// On kUiPdb, CWindowList::DestroySprite sets bit 2 (fDestroying) at +0x2e0
// without clearing bit 0 (fVisible), which IsWindowVisibleAndUncloaked checks.
bool Destroying(const void* data) { return (Field<BYTE>(data, 0x2e0) & 4) != 0; }

float Update(const void* data, uintptr_t identity, const FrameCommand& previous, bool maximized,
             float target, Clock::time_point now) {
    const auto hwnd = Field<HWND>(data, 0x28);
    for (UINT i = 0; i < count; ++i) {
        auto& fade = fades[i];
        if (fade.hwnd != hwnd) continue;
        if (fade.identity != identity || fade.maximized != maximized || !animationsEnabled() ||
            !visible(data) || willCloak(data) || Destroying(data)) {
            Remove(i);
            return target;
        }
        const float current = fade.Sample(now);
        if (fade.to != target)
            fade = {hwnd, identity, now, current, target, maximized};
        else if (fade.finishing || now - fade.start >= duration) {
            Remove(i);
            return target;
        }
        return current;
    }
    // A partial tag without a running fade is the last tick: settle it.
    // Do not animate newly created frames, zoom changes or excess windows.
    if (!hwnd || !previous.caption || previous.maximized != maximized ||
        previous.inactive != 1.f - target || count == ARRAYSIZE(fades) || !animationsEnabled() ||
        !visible(data) || willCloak(data) || Destroying(data))
        return target;
    fades[count++] = {hwnd, identity, now, previous.inactive, target, maximized};
    pending = true;
    return previous.inactive;
}

bool CheckAnimations(void* manager) {
    // Always let Windows update its own idle state. No timer or polling.
    return checkAnimations(manager) || (pending && ready && !stopping);
}

HRESULT FireTimeEvents(void* manager, bool* updateScene) {
    const HRESULT hr = fireTimeEvents(manager, updateScene);
    if (FAILED(hr) || !count) return hr;
    if (!ready || stopping) {
        count = 0;
        pending = false;
        return hr;
    }
    // As in CAnimationComponent::RecordWindowRect, look up the live window
    // under the scene lock on every tick. HWND reuse must not redirect a fade.
    auto list = Field<void*>(manager, 0x1a8);
    const auto now = Clock::now();
    const bool finish = highContrast() || !animationsEnabled();
    for (UINT i = count; i-- > 0;) {
        auto& fade = fades[i];
        // The scene update normally consumes the final sample. Retire it
        // here if the visual was hidden or detached before validation.
        if (fade.finishing) {
            Remove(i);
            continue;
        }
        auto data = list ? findWindowData(list, fade.hwnd) : nullptr;
        auto window = data ? Field<void*>(data, 0x1b8) : nullptr;
        // A closing window can still be in the HWND list throughout the
        // native exit animation. Do not invalidate its NC surface every tick.
        if (!window || reinterpret_cast<uintptr_t>(window) != fade.identity ||
            !visible(data) || willCloak(data) || Destroying(data)) {
            Remove(i);
            continue;
        }
        const auto elapsed = now - fade.start;
        const bool final = finish || elapsed >= duration;
        if (!final && now < fade.nextTick) continue;
        // ValidateVisual clears this bit immediately after updating the NC
        // background. Request one final scene update even when time jumps.
        setDirty(window, 0x100000);
        *updateScene = true;
        fade.finishing = final;
        fade.nextTick = fade.start + (elapsed / tickInterval + 1) * tickInterval;
    }
    return hr;
}
}  // namespace activation


HRESULT (*updateBackground)(void*);
bool (*treatAsActive)(const void*);
// Scope the same sample to both brush updates, including nested updates.
thread_local FrameCommand backgroundState{};

HRESULT UpdateBackground(void* window) {
    if (!ready || stopping || highContrast()) return updateBackground(window);
    FrameCommand next;
    next.maximized = MaximizedMaterial(window);
    const float target = treatAsActive(window) ? 0.f : 1.f;
    next.inactive = target;
    auto background = Field<const void*>(window, 0x110);
    auto data = Field<const void*>(window, 0x2c8);
    if (background && data) {
        // SetCaptionColor caches its last RGBA at +0x118 on kUiPdb.
        FrameCommand old;
        if (ClassifyFrame(Field<float>(background, 0x124), old) && old.caption) {
            if (old.maximized != next.maximized && title::requested.load().enabled) {
                // CDWriteText::ValidateVisual tests bit 1 before creating
                // its brush. Windows' own text color may not have changed.
                if (auto text = Field<void*>(window, 0x208))
                    activation::setDirty(text, 2);
            }
            next.inactive = activation::Update(data,
                reinterpret_cast<uintptr_t>(window), old, next.maximized, target, activation::Clock::now());
        }
    }
    const auto previous = std::exchange(backgroundState, next);
    HRESULT hr = updateBackground(window);
    backgroundState = previous;
    return hr;
}

using SetColor = HRESULT (*)(void*, const D2D1_COLOR_F&);
SetColor setCaption, setBorder;
HRESULT Color(SetColor original, void* background, D2D1_COLOR_F color, bool caption) {
    if (ready && !stopping && color.a == 1 && !highContrast()) {
        // Non-opaque tags keep the backdrop in the occlusion walk.
        color.a = FrameTag(caption, backgroundState.maximized, backgroundState.inactive);
        Reached(Stage::Marked);
    }
    return original(background, color);
}
HRESULT Caption(void* background, const D2D1_COLOR_F& color) { return Color(setCaption, background, color, true); }
HRESULT Border(void* background, const D2D1_COLOR_F& color) { return Color(setBorder, background, color, false); }

// Legacy DWM geometry command and gsl::span ABI for kCorePdb only.
struct GeometryCommand { UINT type, brush, geometry; };
struct CommandSpan { size_t size; GeometryCommand const* data; };
struct Resources { void** data; void** initial; UINT allocated, capacity, count; };
constexpr UINT kDrawGeometry = 0x1b3;
void* solidTable;
void* drawingTable;
void* ownerTable;
// On kUiPdb the automatic Win32 title-bar material resolves to MAINWINDOW.
// It hides the desktop behind the glass. Override the effective choice only;
// never write the application's requested attribute or change explicit Mica.
DWM_SYSTEMBACKDROP_TYPE (*effectiveBackdrop)(const void*);
DWM_SYSTEMBACKDROP_TYPE EffectiveBackdrop(const void* window) {
    auto effective = effectiveBackdrop(window);
    if (effective != DWMSBT_MAINWINDOW || !ready || stopping || highContrast()) return effective;
    auto data = Field<const void*>(window, 0x2c8);
    if (!data || Field<UINT>(data, 0xcc) != DWMSBT_AUTO) return effective;
    if (!autoBackdropReplaced.load(std::memory_order_relaxed) && !autoBackdropReplaced.exchange(true))
        SubmitThreadpoolWork(reporter);
    return DWMSBT_NONE;
}

FrameCommand Identify(void* renderData, UINT type, CommandSpan const& span) {
    if (type != kDrawGeometry || span.size != sizeof(GeometryCommand) || !ready || stopping) return {};
    auto const& command = *span.data;
    auto resources = Field<Resources>(renderData, 0x88);
    if (command.type != type || command.brush >= resources.count || command.geometry >= resources.count) return {};
    auto brush = resources.data[command.brush];
    if (!brush || Field<void*>(brush, 0) != solidTable) return {};
    auto color = Field<D2D1_COLOR_F>(brush, 0x68);
    FrameCommand frame;
    if (!ClassifyFrame(color.a, frame)) return {};
    Reached(Stage::Identified);
    frame.geometry = resources.data[command.geometry];
    frame.dark = .2126f * color.r + .7152f * color.g + .0722f * color.b < .5f;
    return frame;
}

HRESULT (*tryList)(void*, void*, void*, void*, UINT, const CommandSpan&, bool*);
HRESULT TryList(void* data, void* drawing, void* cache, void* builder, UINT type,
                const CommandSpan& span, bool* succeeded) {
    // A cached solid fill would never sample the changing backdrop.
    if (Identify(data, type, span).geometry) {
        *succeeded = false;
        return S_OK;
    }
    return tryList(data, drawing, cache, builder, type, span, succeeded);
}

struct Shape;
void (*releaseShape)(Shape*);
struct Shape {
    void* value{};
    bool owns{true};
    ~Shape() { releaseShape(this); }
    Shape() = default;
    Shape(const Shape&) = delete;
    Shape& operator=(const Shape&) = delete;
};
HRESULT (*getShape)(void*, const D2D_SIZE_F*, Shape*);
HRESULT (*tightBounds)(const Shape*, D2D_RECT_F*, const void*);
HRESULT (*unoccluded)(void*, const void*, int, void**);
int (*currentZ)(const void*);
void (*transform)(const void*, D2D_MATRIX_3X2_F*);
void (*clipBounds)(const void*, D2D_RECT_F*, bool);
HRESULT (*applyState)(void*, bool);
HRESULT (*flushList)(void*);
void (*beginDraw)(void*);
HRESULT (*legacy)(void*, void*, UINT, UINT, const CommandSpan&);

D2D_RECT_F ScaleStrip(D2D_RECT_F r, D2D_SIZE_F scale) {
    return {r.left * scale.width, r.top * scale.height, r.right * scale.width, r.bottom * scale.height};
}

D2D_RECT_F MapStrip(FrameRotation rotation, D2D_RECT_F r, float x, float y) {
    r = rotation.Map(r);
    r.left += x; r.right += x;
    r.top += y; r.bottom += y;
    return r;
}

// The pinned CDrawingContext declines the fast shape query for some passes,
// including those with no occlusion context or zero depth. Only this HRESULT
// permits replay of the original rectangles through the native D2D clip.
constexpr HRESULT kNoWorldShape = static_cast<HRESULT>(0x8898008B);
struct Regions {
    RECT outer{};
    std::array<RECT, 64> pieces{};
    UINT count{};
    std::array<D2D_RECT_F, 8> mapped{};
    UINT mappedCount{};
    LONG localTop{};
    LONG sideTop{}, sideHeight{};
    FrameRotation rotation{};

    // Use the original thin vertical rectangles, never the damage or
    // occlusion fragments. A caption by itself has no side illumination.
    void MeasureSides(const D2D_RECT_F* rects, UINT size, D2D_RECT_F bounds, float offsetY) {
        float top = bounds.bottom, bottom = bounds.top;
        for (UINT i = 0; i < size; ++i) {
            const auto& r = rects[i];
            if ((r.left == bounds.left || r.right == bounds.right) &&
                r.right - r.left < (bounds.right - bounds.left) * .5f) {
                top = std::min(top, r.top);
                bottom = std::max(bottom, r.bottom);
            }
        }
        if (bottom <= top) return;
        sideTop = LONG(std::floor(top + offsetY));
        // Vista pins the bottom at bottomMargin + trunc(0.75 * innerHeight).
        sideHeight = (LONG(std::ceil(bottom + offsetY)) - sideTop + 3) / 4;
    }

    // Remove every pixel touched by an opaque foreground rectangle, rounding
    // outward (the opposite of rounding the frame inward). Work backwards so
    // replacing a piece with its fragments doesn't revisit them for this cut.
    bool Subtract(D2D_RECT_F cover) {
        if (!std::isfinite(cover.left) || !std::isfinite(cover.top) ||
            !std::isfinite(cover.right) || !std::isfinite(cover.bottom)) return false;
        if (cover.right <= cover.left || cover.bottom <= cover.top) return true;
        for (UINT i = count; i-- > 0;) {
            RECT r = pieces[i];
            float l = std::max(float(r.left), cover.left), t = std::max(float(r.top), cover.top);
            float right = std::min(float(r.right), cover.right), bottom = std::min(float(r.bottom), cover.bottom);
            if (l >= right || t >= bottom) continue;
            RECT cut{LONG(std::floor(l)), LONG(std::floor(t)), LONG(std::ceil(right)), LONG(std::ceil(bottom))};
            pieces[i] = pieces[--count];
            RECT remaining[]{
                {r.left, r.top, r.right, cut.top}, {r.left, cut.bottom, r.right, r.bottom},
                {r.left, cut.top, cut.left, cut.bottom}, {cut.right, cut.top, r.right, cut.bottom}
            };
            for (auto& part : remaining) {
                if (IsRectEmpty(&part)) continue;
                if (count == pieces.size()) return false;
                pieces[count++] = part;
            }
        }
        return true;
    }

    bool RemoveForeground(void* drawing, int z) {
        // Mirror CDrawingContext::IsOccluded on kCorePdb: zero depth or no
        // coverage set means normal painter order. D2D still owns the clip.
        auto context = Field<const BYTE*>(drawing, 0x1f18);
        if (z < 0) return false;
        if (!context || !z) return true;
        auto entries = Field<const BYTE*>(context, 0x240);
        UINT size = Field<UINT>(context, 0x258);
        if (size > 4096 || (size && !entries)) return false;
        for (UINT i = 0; i < size && count; ++i) {
            auto entry = entries + i * 0x30;
            if (Field<int>(entry, 0x10) >= z) break;
            if (!Subtract(Field<D2D_RECT_F>(entry, 0))) return false;
        }
        return true;
    }

    static Step RectanglesOf(const Shape& shape, D2D_RECT_F (&rects)[64], UINT& size, bool world) {
        auto table = Field<void**>(shape.value, 0);
        using Count = bool (*)(const void*, UINT*);
        using Rectangles = bool (*)(const void*, D2D_RECT_F*, UINT);
        size = 0;
        if (!reinterpret_cast<Count>(table[8])(shape.value, &size))
            return world ? Step::WorldRects : Step::LocalRects;
        if (!size || size > ARRAYSIZE(rects)) return world ? Step::WorldCount : Step::LocalCount;
        if (!reinterpret_cast<Rectangles>(table[10])(shape.value, rects, size))
            return world ? Step::WorldRead : Step::LocalRead;
        return Step::Visible;
    }

    DrawResult Collect(void* drawing, FrameCommand command) {
        Shape local, world;
        HRESULT hr = getShape(command.geometry, nullptr, &local);
        if (FAILED(hr) || !local.value) return {Step::LocalShape, hr};
        // Test the original shape, not the clipped draw. An extended glass
        // sheet can look like a frame strip when another window covers it.
        D2D_RECT_F rects[64];
        UINT size;
        auto step = RectanglesOf(local, rects, size, false);
        if (step != Step::Visible) return {step};
        for (UINT i = 0; i < size; ++i) {
            auto& r = rects[i];
            if (std::min(r.right - r.left, r.bottom - r.top) > 256) return {Step::Sheet};
        }
        D2D_RECT_F bounds{}, clip{};
        D2D_MATRIX_3X2_F m{};
        // These two virtual methods take the ID2DContextOwner subobject.
        // The other CDrawingContext methods below take the complete object.
        auto owner = static_cast<BYTE*>(drawing) + 0x18;
        if (Field<void*>(owner, 0) != ownerTable) return {Step::Owner};
        transform(owner, &m);
        D2D_SIZE_F scale;
        if (!rotation.Set(m._11, m._12, m._21, m._22, scale)) return {Step::Transform};
        hr = tightBounds(&local, &bounds, nullptr);
        if (FAILED(hr)) return {Step::Bounds, hr};
        const float localY = bounds.top;
        if (scale.width != 1 || scale.height != 1) {
            bounds = ScaleStrip(bounds, scale);
            for (UINT i = 0; i < size; ++i) rects[i] = ScaleStrip(rects[i], scale);
        }
        const auto localBounds = bounds;
        bounds = MapStrip(rotation, bounds, m._31, m._32);
        if (!(bounds.left >= -32768 && bounds.top >= -32768 && bounds.right <= 32768 &&
              bounds.bottom <= 32768 && bounds.left < bounds.right && bounds.top < bounds.bottom))
            return {Step::BoundsRange};
        outer = {LONG(std::floor(bounds.left)), LONG(std::floor(bounds.top)),
                 LONG(std::ceil(bounds.right)), LONG(std::ceil(bounds.bottom))};
        if (command.caption) {
            mapped[0] = bounds;
            mappedCount = 1;
        } else if (size <= mapped.size()) {
            for (UINT i = 0; i < size; ++i)
                mapped[i] = MapStrip(rotation, rects[i], m._31, m._32);
            mappedCount = size;
        }
        // A lower border shape may start below the caption in window space.
        // Retain the common origin before visibility and damage subtraction.
        if (!command.caption) {
            const float offsetY = rotation.c * m._32 - rotation.s * m._31;
            if (localY > 0 && localY <= 256)
                localTop = rotation.Inverse().Map(outer).top - LONG(std::floor(offsetY));
            MeasureSides(rects, size, localBounds, offsetY);
        }
        int z = currentZ(owner);
        hr = unoccluded(drawing, local.value, z, &world.value);
        const bool needsCoverage = hr == kNoWorldShape;
        if (needsCoverage) {
            // rects still contains the individual local strips, not their
            // bounding box. Never fill a hole between them (e.g. the client).
            for (UINT i = 0; i < size; ++i)
                rects[i] = MapStrip(rotation, rects[i], m._31, m._32);
        } else {
            if (FAILED(hr)) return {Step::Occlusion, hr};
            if (!world.value) return {Step::WorldShape};
            step = RectanglesOf(world, rects, size, true);
            if (step != Step::Visible) return {step};
        }
        clipBounds(drawing, &clip, false);
        for (UINT i = 0; i < size; ++i) {
            auto& r = rects[i];
            float l = std::max({r.left, clip.left, bounds.left, 0.f});
            float t = std::max({r.top, clip.top, bounds.top, 0.f});
            float right = std::min({r.right, clip.right, bounds.right});
            float bottom = std::min({r.bottom, clip.bottom, bounds.bottom});
            if (!(l < right && t < bottom)) continue;
            RECT piece{LONG(std::ceil(l)), LONG(std::ceil(t)), LONG(std::floor(right)), LONG(std::floor(bottom))};
            if (!IsRectEmpty(&piece)) pieces[count++] = piece;
        }
        if (needsCoverage && count && !RemoveForeground(drawing, z)) return {Step::Coverage};
        return {count ? Step::Visible : Step::Clipped};
    }
};

// A promoted hardware plane leaves a transparent hole in the render target.
// As in OpenGlass GlassIntegrity, decline promotion during DWM's front-to-back
// occlusion walk, before the renderer takes its snapshot.
const void* (*currentVisual)(const void*);
HRESULT (*computeOcclusion)(void*, const void*, const void*, float, const void*);
HRESULT (*occlusionGeometry)(void*, void*, void*);
HRESULT (*postSubgraph)(void*, const void*, bool*);
const D2D_MATRIX_4X4_F* (*matrixTop)(const void*);
HRESULT (*recordOverlay)(void*, void*, const D2D_RECT_F&, void*, void*, const D2D_RECT_F&,
                         const D2D_RECT_F&, const D2D_RECT_F&, const void*, const void*,
                         DXGI_MODE_ROTATION, UINT, bool);

// PreSubgraph skips collecting small visuals (< 75,000 px² on kCorePdb) and
// prunes subtrees outside the current dirty region (e.g., when a partially
// overlapped overlay repaints only its exposed area). Remember each glass
// frame's caption/border strips and visual ancestor chain for this output.
// Stored pointers are weak identities only; live pointers are read only while
// DWM visits them, never dereferenced from the table.
struct FrameKey {
    const void* context{};
    const void* content{};
};
struct DrawnFrame {
    const void* visual{};
    std::array<const void*, 16> ancestors{};
    UINT ancestorCount{};
    D2D_RECT_F caption{};
    bool hasCaption{};
    std::array<D2D_RECT_F, 8> borders{};
    UINT borderCount{};
    bool seen{};
};
thread_local FrameKey drawnKeys[128];
thread_local DrawnFrame drawnFrames[128];
thread_local UINT drawnFrameCount{};

int FindFrame(const void* context, const void* content) {
    for (UINT i = 0; i < drawnFrameCount; ++i)
        if (drawnKeys[i].context == context && drawnKeys[i].content == content)
            return static_cast<int>(i);
    return -1;
}

void RemoveFrame(UINT i) {
    --drawnFrameCount;
    drawnKeys[i] = drawnKeys[drawnFrameCount];
    drawnFrames[i] = drawnFrames[drawnFrameCount];
    drawnKeys[drawnFrameCount] = {};
    drawnFrames[drawnFrameCount] = {};
}

DrawnFrame* UpsertFrame(const void* context, const void* content) {
    int index = FindFrame(context, content);
    if (index >= 0) return &drawnFrames[index];
    if (drawnFrameCount < ARRAYSIZE(drawnFrames)) {
        UINT slot = drawnFrameCount++;
        drawnKeys[slot] = {context, content};
        drawnFrames[slot] = {};
        return &drawnFrames[slot];
    }
    // Overwrite the oldest entry only if more than 128 glass frames are active.
    drawnKeys[0] = {context, content};
    drawnFrames[0] = {};
    return &drawnFrames[0];
}

void CaptureAncestors(DrawnFrame& slot, const void* visual, const void* tree) {
    slot.visual = visual;
    slot.ancestorCount = 0;
    if (!visual) return;
    // kCorePdb: CVisualTree::m_pRoot at +0x48, CVisual::m_pParent at +0x58.
    const auto root = tree ? Field<const void*>(tree, 0x48) : nullptr;
    auto current = Field<const void*>(visual, 0x58);
    while (current && current != root && slot.ancestorCount < slot.ancestors.size()) {
        for (UINT i = 0; i < slot.ancestorCount; ++i)
            if (slot.ancestors[i] == current) return;
        slot.ancestors[slot.ancestorCount++] = current;
        current = Field<const void*>(current, 0x58);
    }
}

bool DeviceToPage(const void* context, const D2D_RECT_F* in, D2D_RECT_F* out, UINT count) {
    // CDrawingContext::DrawVisualTree installs the page-to-device matrix
    // on this occlusion context. Overlay candidates use page coordinates.
    if (!Field<BYTE>(context, 0x5f4)) {
        for (UINT i = 0; i < count; ++i) out[i] = in[i];
        return true;
    }
    const auto m = Field<D2D_MATRIX_4X4_F>(context, 0x5fc);
    FrameRotation rotation;
    D2D_SIZE_F scale;
    if (m._14 || m._24 || m._44 != 1 || !rotation.Set(m._11, m._12, m._21, m._22, scale))
        return false;
    const auto inv = rotation.Inverse();
    const D2D_SIZE_F invScale{1 / scale.width, 1 / scale.height};
    for (UINT i = 0; i < count; ++i) {
        auto r = in[i];
        r.left -= m._41; r.right -= m._41;
        r.top -= m._42; r.bottom -= m._42;
        out[i] = ScaleStrip(inv.Map(r), invScale);
    }
    return true;
}

void StoreFrameStrips(DrawnFrame& slot, const D2D_RECT_F* page, UINT count, bool caption, bool maximized) {
    if (caption) {
        if (count == 1) {
            slot.caption = page[0];
            slot.hasCaption = true;
            if (maximized) slot.borderCount = 0;
        }
    } else if (count <= slot.borders.size()) {
        for (UINT i = 0; i < count; ++i) slot.borders[i] = page[i];
        slot.borderCount = count;
    }
}

void RememberFrame(const void* drawing, const void* content, const D2D_RECT_F* deviceStrips,
                   UINT count, bool caption, bool maximized) {
    auto context = Field<const void*>(drawing, 0x1f18);
    if (!context || !content || !count || count > 8) return;
    D2D_RECT_F page[8];
    if (!DeviceToPage(context, deviceStrips, page, count)) {
        int index = FindFrame(context, content);
        if (index >= 0) RemoveFrame(static_cast<UINT>(index));
        return;
    }
    auto slot = UpsertFrame(context, content);
    StoreFrameStrips(*slot, page, count, caption, maximized);
    // kCorePdb: CDrawingContext::DrawVisualTree stores CVisualTree* at +0x1f08.
    const auto visual = currentVisual(drawing);
    if (visual && Field<const void*>(visual, 0x100) == content)
        CaptureAncestors(*slot, visual, Field<const void*>(drawing, 0x1f08));
}

void RememberTracked(const void* context, const D2D_RECT_F* page, UINT count, bool caption, bool maximized) {
    if (!context || !count || count > 8) return;
    const auto visual = Field<const void*>(context, 0x40);
    const auto content = visual ? Field<const void*>(visual, 0x100) : nullptr;
    if (!content) return;
    auto slot = UpsertFrame(context, content);
    StoreFrameStrips(*slot, page, count, caption, maximized);
    // kCorePdb: COcclusionContext::Compute stores CVisualTree* at +0x8.
    CaptureAncestors(*slot, visual, Field<const void*>(context, 0x8));
    slot->seen = true;
}

struct OverlayPass {
    struct Strip { D2D_RECT_F rect; UINT depth, flags; };
    struct Block {
        Block* previous{};
        UINT count{};
        Strip strips[128];
    };
    void* context;
    bool walked{};
    bool truncated{};
    Block first;
    Block* tail = &first;

    explicit OverlayPass(void* drawing) : context(drawing) {}
    OverlayPass(const OverlayPass&) = delete;
    OverlayPass& operator=(const OverlayPass&) = delete;
    ~OverlayPass() {
        while (tail != &first) delete std::exchange(tail, tail->previous);
    }

    // kCorePdb: COcclusionContext::PostSubgraph advances Z by two per visual.
    UINT Depth() const { return Field<UINT>(context, 0x684); }

    void EmitFrame(const DrawnFrame& slot, UINT depth, UINT flags) {
        if (slot.hasCaption) Add(&slot.caption, 1, depth, flags);
        if (slot.borderCount) Add(slot.borders.data(), slot.borderCount, depth, flags);
    }

    void Track(void* geometry, FrameCommand frame) {
        // The occlusion walk has its own matrix stack. Use it directly:
        // some passes have already folded in the display rotation.
        auto m = matrixTop(static_cast<BYTE*>(context) + 0x20);
        FrameRotation rotation;
        if (!m || m->_14 != 0 || m->_24 != 0 || m->_44 != 1) return;
        D2D_SIZE_F scale;
        if (!rotation.Set(m->_11, m->_12, m->_21, m->_22, scale)) return;
        const bool scaled = scale.width != 1 || scale.height != 1;
        Shape shape;
        if (FAILED(getShape(geometry, nullptr, &shape)) || !shape.value) return;
        D2D_RECT_F rects[64];
        UINT size;
        if (Regions::RectanglesOf(shape, rects, size, false) != Step::Visible) return;
        for (UINT i = 0; i < size; ++i) {
            auto& r = rects[i];
            if (std::min(r.right - r.left, r.bottom - r.top) > 256) return;
            if (scaled) r = ScaleStrip(r, scale);
            r = MapStrip(rotation, r, m->_41, m->_42);
            if (!(r.left >= -32768 && r.top >= -32768 && r.right <= 32768 &&
                  r.bottom <= 32768 && r.left < r.right && r.top < r.bottom)) return;
        }
        Add(rects, size, Depth(), scaled ? 1u : 0u);
        RememberTracked(context, rects, size, frame.caption, frame.maximized);
    }

    void Add(const D2D_RECT_F* rects, UINT size, UINT z, UINT flags) {
        // Keep normal passes allocation-free. Never merge disjoint strips
        // into a bounding box: that would suppress client-only overlays.
        if (size > ARRAYSIZE(tail->strips) - tail->count) {
            auto extra = new (std::nothrow) Block;
            if (!extra) return;
            extra->previous = tail;
            tail = extra;
        }
        for (UINT i = 0; i < size; ++i) tail->strips[tail->count++] = {rects[i], z, flags};
        Advance(overlayStep, OverlayStep::Tracking);
    }

    bool Overlaps(const D2D_RECT_F& candidate) const {
        if (!first.count || !(candidate.left < candidate.right && candidate.top < candidate.bottom))
            return false;
        const UINT z = Depth();
        for (auto block = tail; block; block = block->previous) {
            for (UINT i = 0; i < block->count; ++i) {
                const auto& [r, depth, recovery] = block->strips[i];
                if (depth >= z || candidate.left >= r.right || candidate.right <= r.left ||
                    candidate.top >= r.bottom || candidate.bottom <= r.top) continue;
                const UINT flags = recovery | (block != &first ? 2u : 0u);
                if (flags && (overlayRecovery.load(std::memory_order_relaxed) & flags) != flags &&
                    (overlayRecovery.fetch_or(flags) & flags) != flags)
                    SubmitThreadpoolWork(reporter);
                return true;
            }
        }
        return false;
    }
};

thread_local OverlayPass* activePass{};

HRESULT ComputeOcclusion(void* context, const void* tree, const void* rects, float scale, const void* overlays) {
    OverlayPass pass(context);
    struct Restore {
        OverlayPass* previous;
        ~Restore() { activePass = previous; }
    } restore{std::exchange(activePass, ready && !stopping && !highContrast() ? &pass : nullptr)};
    if (activePass) Advance(overlayStep, OverlayStep::Scanning);
    HRESULT hr = computeOcclusion(context, tree, rects, scale, overlays);
    if (!activePass || FAILED(hr)) {
        for (UINT i = drawnFrameCount; i-- > 0;)
            if (drawnKeys[i].context == context) RemoveFrame(i);
    } else if (pass.walked) {
        // Only evict unseen frames after a complete tree walk. Early-return
        // cache hits (S_FALSE), empty dirty regions (!walked), and mid-walk
        // full-occlusion stops (truncated) do not visit the full tree.
        // Even a partial walk can mark a frame seen. Do not let that mark
        // suppress ancestor recovery during the next dirty-region walk.
        const bool complete = hr != S_FALSE && !pass.truncated;
        for (UINT i = drawnFrameCount; i-- > 0;) {
            if (drawnKeys[i].context != context) continue;
            if (complete && !drawnFrames[i].seen) RemoveFrame(i);
            else drawnFrames[i].seen = false;
        }
    }
    return hr;
}

HRESULT PostSubgraph(void* context, const void* tree, bool* visit) {
    auto pass = activePass;
    if (!pass || pass->context != context) return postSubgraph(context, tree, visit);
    pass->walked = true;
    if (!drawnFrameCount) {
        const HRESULT hr = postSubgraph(context, tree, visit);
        if (SUCCEEDED(hr) && visit && !*visit) pass->truncated = true;
        return hr;
    }
    // kCorePdb: PostSubgraph takes the current CVisual from +0x40;
    // CollectOcclusion reads its content at +0x100; PreSubgraph increments
    // skip depth at +0x688 and pushes non-empty clipped world bounds onto
    // the stack whose count lives at +0x6a0 (popped by PostSubgraph).
    const auto visual = Field<const void*>(context, 0x40);
    const auto content = visual ? Field<const void*>(visual, 0x100) : nullptr;
    const UINT depth = pass->Depth();
    const UINT skipDepth = Field<UINT>(context, 0x688);
    const UINT boundsBefore = Field<UINT>(context, 0x6a0);
    const HRESULT hr = postSubgraph(context, tree, visit);
    if (SUCCEEDED(hr)) {
        if (visit && !*visit) pass->truncated = true;
        const int directIndex = content ? FindFrame(context, content) : -1;
        if (directIndex >= 0) {
            auto& slot = drawnFrames[directIndex];
            // RememberTracked already captured this path for current geometry.
            if (!slot.seen || slot.visual != visual) CaptureAncestors(slot, visual, tree);
            slot.seen = true;
            // Current geometry always wins, especially while moving/resizing.
            const auto tail = pass->tail;
            if (!tail->count || tail->strips[tail->count - 1].depth != depth)
                pass->EmitFrame(slot, depth, 4u);
        }
        // A visible, opaque, unclipped ancestor pruned by PreSubgraph (e.g.
        // outside the current dirty region) pops its bounds entry at +0x6a0
        // and enters PostSubgraph with skipDepth == 1. Emit any remembered
        // glass descendants at this ancestor's front-to-back depth.
        if (visual && skipDepth == 1 && Field<UINT>(context, 0x6a0) < boundsBefore) {
            for (UINT i = 0; i < drawnFrameCount; ++i) {
                if (drawnKeys[i].context != context || drawnFrames[i].seen) continue;
                auto& slot = drawnFrames[i];
                bool descendant = slot.visual == visual;
                for (UINT a = 0; !descendant && a < slot.ancestorCount; ++a)
                    descendant = slot.ancestors[a] == visual;
                if (!descendant) continue;
                slot.seen = true;
                pass->EmitFrame(slot, depth, 8u);
            }
        }
    }
    return hr;
}

HRESULT OcclusionGeometry(void* context, void* brush, void* geometry) {
    HRESULT hr = occlusionGeometry(context, brush, geometry);
    if (SUCCEEDED(hr) && activePass && activePass->context == context && brush && geometry &&
        Field<void*>(brush, 0) == solidTable) {
        float tag = Field<D2D1_COLOR_F>(brush, 0x68).a;
        FrameCommand frame;
        if (ClassifyFrame(tag, frame)) {
            Advance(overlayStep, OverlayStep::Marked);
            activePass->Track(geometry, frame);
        }
    }
    return hr;
}

HRESULT RecordOverlay(void* context, void* visual, const D2D_RECT_F& bounds, void* surface,
                      void* realization, const D2D_RECT_F& source, const D2D_RECT_F& dest,
                      const D2D_RECT_F& clip, const void* corners, const void* matrix,
                      DXGI_MODE_ROTATION rotation, UINT flags, bool option) {
    if (activePass && ready && !stopping && activePass->Overlaps(bounds)) {
        Advance(overlayStep, OverlayStep::Composed);
        return S_OK;
    }
    return recordOverlay(context, visual, bounds, surface, realization, source, dest, clip,
                         corners, matrix, rotation, flags, option);
}

// kCorePdb: GetCurrentTargetTreeBounds returns a TMilRect through the
// second x64 argument. Its origin locates this monitor in desktop space.
D2D_RECT_F* (*targetTreeBounds)(const void*, D2D_RECT_F*);

struct Surface {
    com_ptr<ID3D11Texture2D> texture;
    com_ptr<ID3D11Device> device;
    UINT index{};
    DXGI_FORMAT format{};
    RECT bounds{};

    // Use the same upright axes as the lens. A portrait output can have
    // a landscape texture, and the inverse rotation can put its origin
    // on a negative axis even on the primary display.
    RECT Desktop(const void* drawing, FrameRotation rotation) const {
        RECT output = rotation.Inverse().Map(bounds);
        LONG w = output.right - output.left, h = output.bottom - output.top;
        LONG width = GetSystemMetrics(SM_CXVIRTUALSCREEN);
        LONG height = GetSystemMetrics(SM_CYVIRTUALSCREEN);
        if (width == w && height == h) return output;
        D2D_RECT_F tree{};
        targetTreeBounds(drawing, &tree);
        LONG x = GetSystemMetrics(SM_XVIRTUALSCREEN), y = GetSystemMetrics(SM_YVIRTUALSCREEN);
        // If the target is magnified, offscreen or being reconfigured,
        // omit only the reflection rather than painting the wrong monitor.
        if (!(tree.left >= x && tree.top >= y && tree.right <= x + width &&
              tree.bottom <= y + height && tree.right - tree.left == w &&
              tree.bottom - tree.top == h)) return {};
        RECT desktop{x, y, x + width, y + height};
        OffsetRect(&desktop, output.left - LONG(tree.left), output.top - LONG(tree.top));
        return desktop;
    }

    bool Open(ID2D1DeviceContext* context) {
        com_ptr<ID2D1Image> image;
        context->GetTarget(image.put());
        if (!image) return false;
        auto bitmap = image.try_as<ID2D1Bitmap1>();
        if (!bitmap) return false;
        format = bitmap->GetPixelFormat().format;
        if (format != DXGI_FORMAT_B8G8R8A8_UNORM && format != DXGI_FORMAT_R8G8B8A8_UNORM) return false;
        com_ptr<IDXGISurface> surface;
        if (FAILED(bitmap->GetSurface(surface.put()))) return false;
        auto subresource = surface.try_as<IDXGISurface2>();
        if (!subresource || FAILED(subresource->GetResource(__uuidof(ID3D11Texture2D), texture.put_void(), &index))) return false;
        D3D11_TEXTURE2D_DESC desc{};
        texture->GetDesc(&desc);
        if (desc.SampleDesc.Count != 1 || !(desc.BindFlags & D3D11_BIND_RENDER_TARGET) ||
            (desc.MiscFlags & (D3D11_RESOURCE_MISC_HW_PROTECTED | D3D11_RESOURCE_MISC_RESTRICTED_CONTENT))) return false;
        texture->GetDevice(device.put());
        UINT mip = index % desc.MipLevels;
        bounds = {0, 0, LONG(std::max(1u, desc.Width >> mip)), LONG(std::max(1u, desc.Height >> mip))};
        return true;
    }
};

// Load each group once per draw. Color and intensity always change together.
struct alignas(8) GlassSettings {
    uint8_t refraction, thickness, rim, aberration, bevel, reflection, corners, blurRadius;
};
struct alignas(8) Colorization {
    DWORD rgb;
    uint8_t intensity;
};
static_assert(std::atomic<GlassSettings>::is_always_lock_free && std::atomic<Colorization>::is_always_lock_free);
std::atomic<GlassSettings> glassSettings{};
std::atomic<Colorization> colorization{};


namespace title {
namespace composition = winrt::Windows::UI::Composition;
namespace directx = winrt::Windows::Graphics::DirectX;

// Windhawk's MinGW SDK omits this public interface from the interop header.
constexpr GUID drawingSurfaceIID{0xfd04e6e3,0xfe0c,0x4c3c,{0xab,0x19,0xa0,0x76,0x01,0xa5,0x76,0xee}};
struct DrawingSurfaceInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE BeginDraw(const RECT*, REFIID, void**, POINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE EndDraw() = 0;
};

void* windowTable;
void** desktopManager;
HRESULT (*createBrush)(void*, void**);
HRESULT (*createLayout)(void*);
HRESULT (*ensureGraphics)(void*);
COLORREF (*captionColor)(const void*);

// CVisual::SetParent, CTopLevelWindow::Initialize and UpdateText on kUiPdb.
// Ignore cloned text and unrelated sprites. Never retain a visual or HWND.
const void* Owner(const void* text) {
    auto parent = Field<const void*>(text, 0x18);
    for (int i=0; parent && i<10; ++i) {
        if (Field<void*>(parent, 0) == windowTable)
            return Field<const void*>(parent, 0x208) == text ? parent : nullptr;
        parent = Field<const void*>(parent, 0x18);
    }
    return nullptr;
}

struct Style {
    D2D1_COLOR_F ink;
    bool lightText;
    float opacity;
};

Style Resolve(COLORREF caption, Colorization tint, bool inactive, UINT glow) {
    // Use the native caption as a contrast estimate, not a desktop readback.
    // Colorization is stored as RRGGBB, whereas uDWM returns a COLORREF.
    float r = GetRValue(caption), g = GetGValue(caption), b = GetBValue(caption);
    if (tint.rgb != CLR_INVALID) {
        float amount = tint.intensity * (inactive ? .0055f : .01f);
        r += (((tint.rgb >> 16) & 255) - r) * amount;
        g += (((tint.rgb >> 8) & 255) - g) * amount;
        b += ((tint.rgb & 255) - b) * amount;
    }
    auto linear = [](float c) {
        c /= 255;
        return c <= .04045f ? c/12.92f : std::pow((c+.055f)/1.055f,2.4f);
    };
    const bool dark = .2126f*linear(r) + .7152f*linear(g) + .0722f*linear(b) < .179f;
    const UINT ink = dark ? (inactive ? 0xd9e2ec : 0xffffff) : (inactive ? 0x434e54 : 0);
    // The glass can be much darker than the native caption. Limit the
    // active white backing to 48% peak; keep the dark shadow and inactive
    // contrast unchanged. The mask itself peaks at 80%.
    const float strength = inactive ? .45f : (dark ? .80f : .60f);
    return {D2D1::ColorF(ink), dark, (glow / 100.f) * strength};
}

// A soft capsule with SP2's 80% peak and slightly shorter lower falloff.
// Use one radial profile at both ends: independent horizontal and vertical
// fades leave boxy corners. Stretch only the constant central columns.
constexpr auto GlowMask(bool dark) {
    std::array<DWORD, 50*38> pixels{};
    for (int y=0; y<38; ++y) {
        float dy = (y-18.f) / (y < 18 ? 18.f : 16.f);
        for (int x=0; x<50; ++x) {
            float dx = std::max(0, 23-std::min(x,49-x)) / 23.f;
            float r2 = dx*dx + dy*dy;
            float fade = std::clamp((1.f-r2)/.96f,0.f,1.f);
            DWORD a = DWORD(204*fade*fade+.5f);
            pixels[y*50+x] = dark ? a<<24 : a*0x01010101u;
        }
    }
    return pixels;
}

struct Placement {
    D2D1_POINT_2F origin;
    float width, height;
};

bool Measure(IDWriteTextLayout* layout, SIZE available, float scale, UINT percent,
             Placement& box) {
    // Update only this fresh layout, not the shared system text format.
    if (percent != 100) {
        float em = static_cast<IDWriteTextFormat*>(layout)->GetFontSize();
        if (FAILED(layout->SetFontSize(em*percent/100.f, {0,UINT32_MAX}))) return false;
    }
    DWRITE_TEXT_METRICS m{};
    DWRITE_OVERHANG_METRICS o{};
    if (FAILED(layout->GetMetrics(&m)) || FAILED(layout->GetOverhangMetrics(&o)) ||
        m.lineCount != 1 || m.width <= 0 || m.height > available.cy) return false;
    // Match the overhang rounding and vertical centering in CreateTextBrush.
    float left = std::floor(-o.left)-1;
    float width = std::ceil(m.layoutWidth+o.right)+1-left;
    if (!(width > 0 && width <= available.cx+2*scale)) return false;
    float room = std::max(0.f, available.cx-width);
    // Keep the original inset at the anchored edge (left for LTR, right
    // for RTL). Match it at the free edge so the glow centers on the ink.
    float pad = std::min(std::round(6*scale), std::floor(room*.5f));
    box = {{pad-left, std::floor((available.cy-m.height)*.5f)},
           width+2*pad, float(available.cy)};
    return true;
}

HRESULT Paint(ID2D1DeviceContext* dc, POINT offset, IDWriteTextLayout* layout,
              const Placement& box, const Style& style, float scale) {
    com_ptr<ID2D1SolidColorBrush> brush;
    HRESULT hr = dc->CreateSolidColorBrush(style.ink,brush.put());
    if (FAILED(hr)) return hr;
    // BeginDraw can return a subrectangle of a shared surface. Neither
    // clearing it nor a tall glow may reach another visual's pixels.
    D2D1_RECT_F bounds{float(offset.x),float(offset.y),offset.x+box.width,offset.y+box.height};
    dc->PushAxisAlignedClip(bounds,D2D1_ANTIALIAS_MODE_ALIASED);
    struct PopClip {
        ID2D1DeviceContext* dc;
        ~PopClip() { dc->PopAxisAlignedClip(); }
    } clip{dc};
    dc->Clear(D2D1::ColorF(0,0.f));
    if (style.opacity > 0) {
        static constexpr auto white = GlowMask(false), black = GlowMask(true);
        auto props = D2D1::BitmapProperties(D2D1::PixelFormat(
            DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED));
        com_ptr<ID2D1Bitmap> mask;
        auto target = static_cast<ID2D1RenderTarget*>(dc);
        hr = target->CreateBitmap({50,38},(style.lightText ? black : white).data(),
                                  50*sizeof(DWORD),&props,mask.put());
        if (FAILED(hr)) return hr;
        float height = std::min(box.height,38*scale);
        float top = offset.y + (box.height-height)*.5f;
        // Equal, pixel-aligned ends; leave the center pixel on odd widths.
        float cap = std::min(std::round(height*.4f),std::floor(box.width*.5f));
        float left = offset.x + cap;
        float right = offset.x + box.width - cap;
        auto slice = [&](float x0,float x1,float s0,float s1) {
            if (x0 >= x1) return;
            D2D1_RECT_F dest{x0,top,x1,top+height}, src{s0,0,s1,38};
            target->DrawBitmap(mask.get(),&dest,style.opacity,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR,&src);
        };
        slice(float(offset.x),left,0,24);
        slice(left,right,24,26);
        slice(right,offset.x+box.width,26,50);
    }
    dc->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    dc->DrawTextLayout({offset.x+box.origin.x,offset.y+box.origin.y},layout,brush.get());
    return S_OK;
}

// Use uDWM's composition device. Only the resulting system brush escapes
// this call; no custom COM objects or callbacks survive mod unload.
HRESULT Build(void* text, const void* owner, const Options& options, void** result) {
    auto data = Field<const void*>(owner,0x2c8);
    // UpdateText uses the application's foreground at +0xc4 in preference
    // to the theme. Respect that override and explicit backdrop materials.
    if (!data || Field<COLORREF>(data,0xc4) || Field<UINT>(data,0xcc) > DWMSBT_NONE) return S_FALSE;
    const auto size = Field<SIZE>(text,0x48);
    if (size.cx <= 0 || size.cy <= 0 || size.cy > 256) return S_FALSE;
    const bool mirrored = (Field<BYTE>(text,0x24)&1) != 0;
    const bool inactive = !treatAsActive(owner);
    const auto style = MaximizedMaterial(owner)
        ? Style{D2D1::ColorF(0xffffff), true, 0.f}
        : Resolve(captionColor(owner), colorization.load(), inactive, options.glow);
    check_hresult(createLayout(text));
    auto layout = Field<IDWriteTextLayout*>(text,0xb8);
    if (!layout) return S_FALSE;
    // The layout already incorporates DPI and the accessibility text scale.
    float scale = std::clamp(static_cast<IDWriteTextFormat*>(layout)->GetFontSize()/12.f,.75f,5.f);
    Placement box;
    if (!Measure(layout,size,scale,options.scale,box) || box.width > 16384) return S_FALSE;

    if (!*desktopManager) return S_FALSE;
    auto manager = Field<void*>(*desktopManager,0x38);
    if (!manager) return S_FALSE;
    check_hresult(ensureGraphics(manager));
    auto device = Field<void*>(manager,0x30);
    auto d2d = Field<ID2D1Multithread*>(manager,0x18);
    auto d3d = Field<ID3D10Multithread*>(manager,0x40);
    if (!device || !d2d || !d3d) return S_FALSE;
    composition::CompositionGraphicsDevice graphics{nullptr};
    winrt::copy_from_abi(graphics,device);
    auto surface = graphics.CreateDrawingSurface({box.width,box.height},
        directx::DirectXPixelFormat::B8G8R8A8UIntNormalized,directx::DirectXAlphaMode::Premultiplied);
    com_ptr<DrawingSurfaceInterop> interop;
    check_hresult(winrt::get_unknown(surface)->QueryInterface(drawingSurfaceIID,interop.put_void()));
    com_ptr<ID2D1DeviceContext> dc;
    POINT offset{};
    check_hresult(interop->BeginDraw(nullptr,__uuidof(ID2D1DeviceContext),dc.put_void(),&offset));
    // Mirror CDWriteText's device lock order and balance every BeginDraw,
    // including a failed brush allocation. No throwing calls while locked.
    d2d->Enter();
    d3d->Enter();
    HRESULT paint = Paint(dc.get(),offset,layout,box,style,scale);
    d3d->Leave();
    d2d->Leave();
    check_hresult(interop->EndDraw());
    check_hresult(paint);
    auto brush = surface.Compositor().CreateSurfaceBrush(surface);
    brush.HorizontalAlignmentRatio(mirrored ? 1.f : 0.f);
    brush.VerticalAlignmentRatio(0);
    brush.Stretch(composition::CompositionStretch::None);
    auto value = brush.as<composition::ICompositionBrush>();
    *result = winrt::detach_abi(value);
    return S_OK;
}

HRESULT CreateBrush(void* text, void** result) {
    auto options = requested.load();
    if (ready && !stopping && options.enabled && !highContrast()) {
        if (auto owner = Owner(text)) {
            try {
                if (Build(text,owner,options,result) == S_OK) {
                    Advance(status,Status::Drawn);
                    return S_OK;
                }
            } catch (const winrt::hresult_error&) {
                Advance(status,Status::Failed);
            } catch (const std::bad_alloc&) {
                Advance(status,Status::Failed);
            }
        }
    }
    return createBrush(text,result);
}
}  // namespace title


DWORD ParseGlassColor(PCWSTR text) {
    if (*text != L'#') return CLR_INVALID;
    DWORD rgb = 0;
    for (int i = 1; i <= 6; ++i) {
        wchar_t c = text[i];
        if (c >= L'0' && c <= L'9') rgb = (rgb << 4) | (c - L'0');
        else if (c >= L'a' && c <= L'f') rgb = (rgb << 4) | (c - L'a' + 10);
        else if (c >= L'A' && c <= L'F') rgb = (rgb << 4) | (c - L'A' + 10);
        else return CLR_INVALID;
    }
    return text[7] ? CLR_INVALID : rgb;
}

void LoadSettings() {
    auto percent = [](PCWSTR key, int maximum = 100, int minimum = 0) {
        return static_cast<uint8_t>(std::clamp(Wh_GetIntSetting(key), minimum, maximum));
    };
    chrome::Select({Wh_GetIntSetting(L"liquidButtons") != 0, percent(L"buttonWidth", 100, 60),
                    percent(L"buttonHeight", 70, 42), percent(L"buttonGlow")});
    PCWSTR color = Wh_GetStringSetting(L"glassColor");
    Colorization tint{ParseGlassColor(color), percent(L"tint")};
    auto previous = colorization.exchange(tint);
    Wh_FreeStringSetting(color);
    title::Options titles{Wh_GetIntSetting(L"liquidTitles") != 0,
                          percent(L"titleGlow"), percent(L"titleScale",115,85)};
    auto old = title::requested.exchange(titles);
    const bool titlesChanged = (old.enabled || titles.enabled) &&
        (old != titles || previous.rgb != tint.rgb || previous.intensity != tint.intensity);
    const bool shadows = Wh_GetIntSetting(L"windowShadows") != 0;
    const bool shadowsChanged = outline::shadowsEnabled.exchange(shadows) != shadows;
    // Both title brushes and border surfaces are cached by uDWM.
    if (ready && !stopping && (titlesChanged || shadowsChanged)) {
        if (titlesChanged) title::status = title::Status::Waiting;
        if (shadowsChanged) outline::status = outline::Status::Waiting;
        SubmitThreadpoolWork(reporter);
        chrome::Refresh(false);
    }
    glassSettings.store({percent(L"refraction", 200), percent(L"thickness", 200),
                         percent(L"rim"), percent(L"aberration"), percent(L"bevel"),
                         percent(L"reflection"), percent(L"corners"), percent(L"blurRadius", 12)},
                        std::memory_order_relaxed);
}

FrameMaterial FrameOptics(FrameCommand command, float scale) {
    const auto settings = glassSettings.load(std::memory_order_relaxed);
    const auto tint = colorization.load(std::memory_order_relaxed);
    FrameMaterial material;
    material.nativeClip = true;
    const float dim = command.inactive;
    material.inactive = dim;
    material.maximized = command.maximized;
    material.lightCaption = command.maximized && !command.dark && !title::requested.load().enabled;
    material.reflection = settings.reflection / 100.f * (material.maximized
        ? std::lerp(.50f, .20f, dim) : std::lerp(.90f, .40f, dim));
    auto& optics = material.optics;
    if (tint.rgb == CLR_INVALID) {
        liquid_glass::ResolveBodyTintTheme(optics, command.dark);
    } else {
        optics.bodyTintR = ((tint.rgb >> 16) & 255) / 255.f;
        optics.bodyTintG = ((tint.rgb >> 8) & 255) / 255.f;
        optics.bodyTintB = (tint.rgb & 255) / 255.f;
    }
    optics.dpiScale = scale;
    optics.blur = std::round(settings.blurRadius * scale);
    if (material.maximized) {
        // Keep SP2's 75% colorization weight, but dye the real backdrop.
        optics.bodyTint = tint.intensity * .0075f;
        optics.bezelWidth = 0;
        optics.refraction = 0;
        return material;
    }
    material.bevel = settings.bevel / 100.f * std::lerp(1.f, .75f, dim);
    material.corners = settings.corners / 100.f * std::lerp(1.f, .65f, dim);
    // Part 44 has separate alpha profiles AND 100% / 50% theme opacity.
    material.sides = settings.corners / 100.f * std::lerp(192.f, 25.f, dim) / 255.f;
    optics.refraction = settings.refraction / 100.f;
    optics.bodyTint = tint.intensity / 100.f * std::lerp(1.f, .55f, dim);
    // Refract the filtered backdrop all the way to the rim. Mixing the
    // sharp premultiplied input back in would darken transparent edges.
    // Lighting stays sharp; compensate for the loss of local contrast.
    optics.sharpRimBlur = 0;
    optics.bodySaturation = 1.12f + .01f * settings.blurRadius;
    // The shader applies rim saturation and Fresnel independently of opacity.
    float highlight = settings.rim / 55.f;
    optics.rimSaturation = 1.f + .5f * highlight;
    optics.fresnel *= highlight;
    optics.rimOpacity = settings.rim / 100.f;
    optics.aberration = settings.aberration / 100.f;
    // One optical profile for the entire perimeter, including single-pixel rails.
    optics.bezelWidth = 18.f * scale;
    optics.thickness = 14.f * scale * settings.thickness / 100.f;
    return material;
}

struct DeviceResources {
    struct Snapshot {
        UINT width{}, height{};
        DXGI_FORMAT format{};
        com_ptr<ID3D11Texture2D> texture;
        com_ptr<ID3D11ShaderResourceView> view;
        com_ptr<ID3D11RenderTargetView> output;
        com_ptr<ID2D1Bitmap1> bitmap;
        com_ptr<ID2D1Device> domain;
        FrameRenderer::BlurSurface blur;

        void EnsureOutput(ID3D11Device* device, ID2D1DeviceContext* context) {
            com_ptr<ID2D1Device> current;
            context->GetDevice(current.put());
            if (bitmap && current == domain) return;
            D3D11_TEXTURE2D_DESC desc{};
            texture->GetDesc(&desc);
            desc.BindFlags |= D3D11_BIND_RENDER_TARGET;
            com_ptr<ID3D11Texture2D> result;
            check_hresult(device->CreateTexture2D(&desc, nullptr, result.put()));
            com_ptr<ID3D11RenderTargetView> target;
            check_hresult(device->CreateRenderTargetView(result.get(), nullptr, target.put()));
            auto surface = result.as<IDXGISurface>();
            auto props = D2D1::BitmapProperties1(D2D1_BITMAP_OPTIONS_NONE,
                D2D1::PixelFormat(format, D2D1_ALPHA_MODE_PREMULTIPLIED), 96, 96);
            com_ptr<ID2D1Bitmap1> image;
            check_hresult(context->CreateBitmapFromDxgiSurface(surface.get(), &props, image.put()));
            blur = {};
            output = std::move(target);
            bitmap = std::move(image);
            domain = std::move(current);
        }
    } slots[6];
    UINT next{};
    ID3D11Device* device;
    com_ptr<ID3D11DeviceContext1> immediate;
    FrameRenderer renderer;

    DeviceResources(ID3D11Device* source, ID3D11Device1* d) : device(source), renderer(d, shaders) {
        d->GetImmediateContext1(immediate.put());
    }

    Snapshot& Acquire(UINT width, UINT height, DXGI_FORMAT format) {
        // Zoom changes both dimensions every frame. Reuse capacity, not
        // contents: copy, shader sampling and D2D all use the live rectangle.
        for (auto& s : slots)
            if (s.width >= width && s.height >= height && s.format == format) return s;
        auto capacity = [](UINT extent) {
            if (extent <= 8) return extent;
            const UINT mask = extent <= 256 ? 15 : 255;
            return (extent + mask) & ~mask;
        };
        width = capacity(width);
        height = capacity(height);
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = width; desc.Height = height;
        desc.MipLevels = desc.ArraySize = desc.SampleDesc.Count = 1;
        desc.Format = format;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        Snapshot s{};
        s.width = width;
        s.height = height;
        s.format = format;
        check_hresult(device->CreateTexture2D(&desc, nullptr, s.texture.put()));
        check_hresult(device->CreateShaderResourceView(s.texture.get(), nullptr, s.view.put()));
        auto& slot = slots[next++ % ARRAYSIZE(slots)];
        slot = std::move(s);
        return slot;
    }

    HRESULT PaintClipped(ID2D1DeviceContext* context, Snapshot& s, RECT r, RECT outer,
                         FrameMaterial const& material) {
        s.EnsureOutput(device, context);
        // An unoccluded shape is not the current damage region. Only D2D
        // knows the active clip stack; an RTV write can re-shade clean tiles.
        RECT empty{outer.left, outer.top, outer.left, outer.top};
        HRESULT hr = renderer.Draw(immediate.get(), s.output.get(), s.view.get(),
            {s.width, s.height}, r, outer, empty,
            (outline::shadowsEnabled ? outline::radius : outline::nativeRadius) * material.optics.dpiScale,
            material, s.blur);
        if (hr != S_OK) return hr;
        D2D1_MATRIX_3X2_F saved{};
        context->GetTransform(&saved);
        auto units = context->GetUnitMode();
        // DWM can leave COPY active. Preserve the backdrop under translucent glass.
        const auto blend = context->GetPrimitiveBlend();
        if (blend != D2D1_PRIMITIVE_BLEND_SOURCE_OVER)
            context->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
        context->SetUnitMode(D2D1_UNIT_MODE_PIXELS);
        context->SetTransform(D2D1::Matrix3x2F::Identity());
        D2D1_RECT_F dest{float(r.left), float(r.top), float(r.right), float(r.bottom)};
        D2D1_RECT_F source{0, 0, float(r.right - r.left), float(r.bottom - r.top)};
        context->DrawBitmap(s.bitmap.get(), &dest, 1.f, D2D1_INTERPOLATION_MODE_NEAREST_NEIGHBOR, &source, nullptr);
        context->SetTransform(saved);
        context->SetUnitMode(units);
        if (blend != D2D1_PRIMITIVE_BLEND_SOURCE_OVER)
            context->SetPrimitiveBlend(blend);
        // The next strip can reuse this texture immediately.
        return context->Flush();
    }

    HRESULT Paint(const Surface& surface, const Regions& shape, FrameCommand command,
                  ID2D1DeviceContext* context, const void* drawing) {
        // Bound work by frame area, not window or desktop area. Each copy is
        // confined to the current visible strip, never the client or its holes.
        float dpiX, dpiY;
        context->GetDpi(&dpiX, &dpiY);
        auto material = FrameOptics(command, std::clamp(dpiY / 96.f, 1.f, 4.f));
        material.rotation = shape.rotation;
        RECT lens = shape.rotation.Inverse().Map(shape.outer);
        if (material.reflection > 0) {
            // Vista UpdateEnvironmentMapViewPort: halve the widths before
            // subtracting, then truncate the signed offset toward zero.
            RECT& view = material.reflectionViewport;
            view = surface.Desktop(drawing, shape.rotation);
            LONG center = lens.left + (lens.right - lens.left) / 2;
            LONG mid = view.left + (view.right - view.left) / 2;
            OffsetRect(&view, (center - mid) / 8, 0);
        }
        material.sideTop = shape.sideTop;
        material.sideHeight = shape.sideHeight;
        // Join separately submitted caption/rail geometry without pairing
        // commands or reading outside the visible pieces. The caption's bottom
        // is an internal join, not a second refracting edge.
        if (command.caption)
            lens.bottom += LONG(std::ceil(2 * material.optics.bezelWidth));
        else
            lens.top -= shape.localTop;
        // Only the lens was adjusted. Damage, snapshots and D2D clips have
        // remained in output texture coordinates throughout.
        lens = shape.rotation.Map(lens);
        bool drawn = false;
        for (UINT i = 0; i < shape.count; ++i) {
            RECT r{};
            if (!IntersectRect(&r, &shape.pieces[i], &surface.bounds)) continue;
            UINT w = r.right - r.left, h = r.bottom - r.top;
            auto& s = Acquire(w, h, surface.format);
            D3D11_BOX source{UINT(r.left), UINT(r.top), 0, UINT(r.right), UINT(r.bottom), 1};
            immediate->CopySubresourceRegion(s.texture.get(), 0, 0, 0, 0,
                                             surface.texture.get(), surface.index, &source);
            HRESULT hr = PaintClipped(context, s, r, lens, material);
            if (hr != S_OK) return hr;
            drawn = true;
        }
        return drawn ? S_OK : S_FALSE;
    }
};

SRWLOCK deviceLock = SRWLOCK_INIT;
std::unique_ptr<DeviceResources> resources;

DrawResult Render(void* drawing, const void* content, FrameCommand command) {
    Reached(Stage::Drawing);
    if (!Field<void*>(drawing, 0x20)) return {Step::DeviceTarget};
    HRESULT hr = applyState(drawing, false);
    if (FAILED(hr)) return {Step::ApplyState, hr};
    Regions regions;
    auto geometry = regions.Collect(drawing, command);
    if (geometry.step != Step::Visible) return geometry;
    Reached(Stage::Visible);
    auto device = Field<BYTE*>(drawing, 0x28);
    if (!device) return {Step::Device};
    auto d2d = device + 0x10;
    hr = flushList(d2d);
    if (FAILED(hr)) return {Step::FlushList, hr};
    beginDraw(d2d);
    auto context = Field<ID2D1DeviceContext*>(d2d, 0xc8);
    if (!context) return {Step::Context};
    hr = context->Flush();
    if (FAILED(hr)) return {Step::Flush, hr};
    Surface surface;
    if (!surface.Open(context)) return {Step::Surface};
    Reached(Stage::Target);
    if (!resources || resources->device != surface.device.get()) {
        try {
            auto device = surface.device.as<ID3D11Device1>();
            resources = std::make_unique<DeviceResources>(surface.device.get(), device.get());
        } catch (...) {
            return {Step::DeviceSetup, winrt::to_hresult().value};
        }
    }
    hr = resources->Paint(surface, regions, command, context, drawing);
    if (hr == S_OK && regions.mappedCount)
        RememberFrame(drawing, content, regions.mapped.data(), regions.mappedCount,
                      command.caption, command.maximized);
    return {hr == S_OK ? Step::Drawn : Step::Paint, hr};
}

HRESULT Legacy(void* data, void* drawingInterface, UINT pass, UINT type, const CommandSpan& span) {
    auto command = Identify(data, type, span);
    if (command.geometry && Field<void*>(drawingInterface, 0) == drawingTable && !highContrast() &&
        TryAcquireSRWLockExclusive(&deviceLock)) {
        struct Unlock { ~Unlock() { ReleaseSRWLockExclusive(&deviceLock); } } unlock;
        // A different draw can suspend glass between Identify and taking the lock.
        if (ready && !stopping) {
            DrawResult result;
            try {
                result = Render(static_cast<BYTE*>(drawingInterface) - 0x10, data, command);
            } catch (...) {
                result = {Step::Paint, winrt::to_hresult().value};
            }
            auto& best = command.caption ? captionResult : borderResult;
            if (FAILED(result.hr) && result.step >= Step::FlushList) {
                // Stop tagging colors and bypassing native draw lists. Retrying
                // shader/device setup on every repaint can stall all of DWM.
                ready = false;
                resources.reset();
                best.store(result);
                Reached(Stage::Suspended);
                Wh_Log(L"Glass suspended after GPU failure: %08X", result.hr);
            } else if (result.step > best.load(std::memory_order_relaxed).step) {
                best.store(result);
                SubmitThreadpoolWork(reporter);
            }
            if (result.step == Step::Drawn) {
                Reached(command.caption ? Stage::CaptionDrawn : Stage::BorderDrawn);
                return S_OK;
            }
        }
    }
    return legacy(data, drawingInterface, pass, type, span);
}

bool Install(HMODULE core, HMODULE ui) {
    const WH_HOOK_SYMBOLS_OPTIONS options{sizeof(options), nullptr, TRUE, L""};
    WindhawkUtils::SYMBOL_HOOK drawing[]{
        {{L"?GetTopByReference@CMatrixStack@@QEBAPEBVCMILMatrix@@XZ"}, &matrixTop},
        {{L"?GetCurrentVisual@CDrawingContext@@QEBAPEAVCVisual@@XZ"}, &currentVisual},
        {{L"?Compute@COcclusionContext@@IEAAJPEBVCVisualTree@@AEBV?$span@$$CBV?$TMilRect_@MUD2D_RECT_F@@UD3D_RECT_F@@UD2D_POINTANDSIZE_F@@UNotNeeded@RectUniqueness@@@@$0?0@gsl@@MAEBV?$span@PEAVCOverlayContext@@$0?0@4@@Z"}, &computeOcclusion, ComputeOcclusion},
        {{L"?DrawGeometry@COcclusionContext@@UEAAJPEAVCLegacyMilBrush@@PEAVCGeometry@@@Z"}, &occlusionGeometry, OcclusionGeometry},
        {{L"?PostSubgraph@COcclusionContext@@QEAAJPEBVCVisualTree@@PEA_N@Z"}, &postSubgraph, PostSubgraph},
        {{L"?CheckAndRecordOverlayCandidate@COverlayContext@@QEAAJPEAVCVisual@@AEBV?$TMilRect_@MUD2D_RECT_F@@UD3D_RECT_F@@UD2D_POINTANDSIZE_F@@UNotNeeded@RectUniqueness@@@@PEAVCCompositionSurfaceInfo@@PEAVISwapChainRealization@@111AEBVCCornerRects@@AEBVCMILMatrix@@W4DXGI_MODE_ROTATION@@I_N@Z"}, &recordOverlay, RecordOverlay},
        {{L"??_7CGlobalDrawingContext@@6BIDrawingContext@@@"}, &drawingTable},
        {{L"??_7CGlobalDrawingContext@@6BID2DContextOwner@@@"}, &ownerTable},
        {{L"??_7CSolidColorLegacyMilBrush@@6B@"}, &solidTable},
        {{L"?GetShapeData@CGeometry@@QEAAJPEBUD2D_SIZE_F@@PEAVCShapePtr@@@Z"}, &getShape},
        {{L"??1CShapePtr@@QEAA@XZ"}, &releaseShape},
        {{L"?GetTightBounds@CShapePtr@@QEBAJPEAV?$TMilRect_@MUD2D_RECT_F@@UD3D_RECT_F@@UD2D_POINTANDSIZE_F@@UNotNeeded@RectUniqueness@@@@PEBVCMILMatrix@@@Z"}, &tightBounds},
        {{L"?GetUnOccludedWorldShape@CDrawingContext@@AEAAJAEBVCShape@@HPEAPEAV2@@Z"}, &unoccluded},
        {{L"?GetCurrentZ@CDrawingContext@@UEBAHXZ"}, &currentZ},
        {{L"?GetWorldTransform3x2@CDrawingContext@@UEBAXPEAUD2D_MATRIX_3X2_F@@@Z"}, &transform},
        {{L"?GetCurrentTargetTreeBounds@CDrawingContext@@QEBA?BV?$TMilRect_@MUD2D_RECT_F@@UD3D_RECT_F@@UD2D_POINTANDSIZE_F@@UNotNeeded@RectUniqueness@@@@XZ"}, &targetTreeBounds},
        {{L"?GetClipBoundsWorld@CDrawingContext@@QEBAXPEAV?$TMilRect_@MUD2D_RECT_F@@UD3D_RECT_F@@UD2D_POINTANDSIZE_F@@UNotNeeded@RectUniqueness@@@@_N@Z"}, &clipBounds},
        {{L"?ApplyRenderStateInternal@CDrawingContext@@AEAAJ_N@Z"}, &applyState},
        {{L"?FlushDrawList@CD2DContext@@QEAAJXZ"}, &flushList},
        {{L"?EnsureBeginDraw@CD2DContext@@AEAAXXZ"}, &beginDraw},
        {{L"?TryDrawCommandAsDrawList@CRenderData@@AEAAJPEAVCDrawingContext@@PEAVCDrawListCache@@PEAVCDrawListEntryBuilder@@IV?$span@$$CBE$0?0@gsl@@PEA_N@Z"}, &tryList, TryList},
        {{L"?DrawCommandAsLegacy@CRenderData@@AEAAJPEAUIDrawingContext@@W4DrawPass@1@IV?$span@$$CBE$0?0@gsl@@@Z"}, &legacy, Legacy},
    };
    outline::imageBase = reinterpret_cast<const BYTE*>(ui);
    WindhawkUtils::SYMBOL_HOOK uiHooks[]{
        {{L"?IsMaximizedOrSnapped@CTopLevelWindow@@QEBA_NXZ"}, &outline::maximizedOrSnapped},
        {{L"?IsSheetOfGlass@CTopLevelWindow@@AEBA_NXZ"}, &outline::sheetOfGlass},
        {{L"?GetRadiusFromCornerStyle@CTopLevelWindow@@AEAAMXZ"}, &outline::cornerRadius, outline::CornerRadius},
        {{L"?CreateBorderSurface@CCachedBorderBrush@CWindowBorder@@SAJMHAEBU_D3DCOLORVALUE@@W4BorderStyle@2@W4ShadowStyle@2@PEAPEAUICompositionSurface@Composition@UI@Windows@@@Z"}, &outline::createSurface, outline::CreateSurface},
        {{L"?DrawImage@ID2D1DeviceContext@@QEAAXPEAUID2D1Effect@@PEBUD2D_POINT_2F@@PEBUD2D_RECT_F@@W4D2D1_INTERPOLATION_MODE@@W4D2D1_COMPOSITE_MODE@@@Z"}, &outline::drawImage, outline::DrawImage},
        {{L"??_7CTopLevelWindow@@6B@"}, &title::windowTable},
        {{L"?s_pDesktopManagerInstance@CDesktopManager@@0PEAV1@EA"}, &title::desktopManager},
        {{L"?GetCaptionColor@CTopLevelWindow@@AEBAKXZ"}, &title::captionColor},
        {{L"?EnsureGraphicsDeviceCreated@CGraphicsDeviceManager@@IEAAJXZ"}, &title::ensureGraphics},
        {{L"?CreateTextLayout@CDWriteText@@AEAAJXZ"}, &title::createLayout},
        {{L"?CreateTextBrush@CDWriteText@@IEAAJPEAPEAUICompositionBrush@Composition@UI@Windows@@@Z"}, &title::createBrush, title::CreateBrush},
        {{L"?UpdateNCAreaPositionsAndSizes@CTopLevelWindow@@AEAAJXZ"}, &chrome::positionButtons, chrome::PositionButtons},
        {{L"?SetSize@CVisual@@QEAAXHH@Z"}, &chrome::setSize},
        {{L"?SetInsetFromParentRight@CVisual@@QEAAXH@Z"}, &chrome::setRightInset},
        {{L"?AppendAtlas@CAtlasButton@@MEAAJAEAUAtlasedRects@@@Z"}, &chrome::appendButton, chrome::AppendButton},
        {{L"?AppendAtlasRect@CAtlasedImage@@IEAAJAEAUAtlasedRects@@AEBV?$TMilRect_@MUD2D_RECT_F@@UD2D_POINTANDSIZE_F@@UNotNeeded@RectUniqueness@@@@1_N@Z"}, &chrome::appendRect},
        {{L"?GetTheme@CDesktopManager@@SAPEAXW4ThemeClassName@1@@Z"}, &chrome::getTheme},
        {{L"?Create@CBitmapSource@@SAJPEAUIWICBitmap@@PEBU_MARGINS@@PEAPEAV1@@Z"}, &chrome::createBitmap},
        {{L"?Create@CBitmapSource@@SAJPEAUHINSTANCE__@@PEAXHPEAPEAV1@@Z"}, &chrome::createTheme, chrome::CreateTheme},
        {{L"?IsWindowAnimationEnabled@CDesktopManager@@SA_NXZ"}, &activation::animationsEnabled},
        {{L"?IsWindowVisibleAndUncloaked@CWindowData@@QEBA_NXZ"}, &activation::visible},
        {{L"?WillEndAnimationCloaked@CWindowData@@QEBA_NXZ"}, &activation::willCloak},
        {{L"?FindWindowDataByHwnd@CWindowList@@QEAAPEAVCWindowData@@PEAUHWND__@@@Z"}, &activation::findWindowData},
        {{L"?SetDirtyFlags@CVisual@@UEAAXK@Z"}, &activation::setDirty},
        {{L"?CheckForActiveAnimations@CDesktopManager@@AEAA_NXZ"}, &activation::checkAnimations, activation::CheckAnimations},
        {{L"?FireTimeEvents@CDesktopManager@@AEAAJPEA_N@Z"}, &activation::fireTimeEvents, activation::FireTimeEvents},
        {{L"?TreatAsActiveWindow@CTopLevelWindow@@AEBA_NXZ"}, &treatAsActive},
        {{L"?UpdateNCAreaBackground@CTopLevelWindow@@AEAAJXZ"}, &updateBackground, UpdateBackground},
        {{L"?IsHighContrastMode@CDesktopManager@@SA_NXZ"}, &highContrast},
        {{L"?GetEffectiveSystemBackdropType@CTopLevelWindow@@AEBA?AW4SYSTEMBACKDROP_TYPE@@XZ"}, &effectiveBackdrop, EffectiveBackdrop},
        {{L"?SetCaptionColor@CLegacyNonClientBackground@@QEAAJAEBU_D3DCOLORVALUE@@@Z"}, &setCaption, Caption},
        {{L"?SetBorderColor@CLegacyNonClientBackground@@QEAAJAEBU_D3DCOLORVALUE@@@Z"}, &setBorder, Border},
    };
    return WindhawkUtils::HookSymbols(core, drawing, ARRAYSIZE(drawing), &options) &&
           WindhawkUtils::HookSymbols(ui, uiHooks, ARRAYSIZE(uiHooks), &options);
}
}  // namespace

BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!length || length >= ARRAYSIZE(path)) return FALSE;
    auto name = wcsrchr(path, L'\\');
    if (!name) return FALSE;
    DWORD session{};
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &session)) return FALSE;
    swprintf_s(progress::key, L"shaderProgress.%lu", session);
    progress::explorer = !_wcsicmp(name + 1, L"explorer.exe");
    if (progress::explorer) return TRUE;
    if (_wcsicmp(name + 1, L"dwm.exe")) return FALSE;

    auto core = GetModuleHandleW(L"dwmcore.dll"), ui = GetModuleHandleW(L"udwm.dll");
    if (!MatchesImage(core, kCorePdb) || !MatchesImage(ui, kUiPdb)) {
        Wh_Log(L"Unsupported compositor revision; keeping native frames");
        progress::Publish(progress::Phase::Unsupported);
        return FALSE;
    }
    if (RecentRestarts()) {
        Wh_Log(L"DWM restart guard: keeping native frames");
        progress::Publish(progress::Phase::Suspended);
        return FALSE;
    }
    progress::Publish(progress::Phase::Starting);
    LoadSettings();
    compiler = CreateThreadpoolWork(Prepare, nullptr, nullptr);
    reporter = CreateThreadpoolWork(Report, nullptr, nullptr);
    chrome::painter = CreateThreadpoolWork(chrome::PaintButtons, nullptr, nullptr);
    if (!compiler || !reporter || !chrome::painter || !Install(core, ui)) {
        if (compiler) CloseThreadpoolWork(compiler);
        if (reporter) CloseThreadpoolWork(reporter);
        if (chrome::painter) CloseThreadpoolWork(chrome::painter);
        progress::Publish(progress::Phase::InitFailed);
        return FALSE;
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    if (progress::explorer) progress::Start();
    else SubmitThreadpoolWork(compiler);
}

void Wh_ModSettingsChanged() {
    if (!progress::explorer) LoadSettings();
}

void Wh_ModBeforeUninit() {
    if (progress::explorer) {
        progress::Stop();
        return;
    }
    stopping = true;
    WaitForThreadpoolWorkCallbacks(compiler, TRUE);
    CloseThreadpoolWork(compiler);
    Wh_DeleteValue(progress::key);
    chrome::Shutdown();
    if (chrome::applied || title::requested.load().enabled || outline::status != outline::Status::Waiting)
        chrome::Refresh(true);
    AcquireSRWLockExclusive(&deviceLock);
    resources.reset();
    shaders = {};
    ReleaseSRWLockExclusive(&deviceLock);
}

void Wh_ModUninit() {
    if (progress::explorer) return;
    // Hooks can still be running during Wh_ModBeforeUninit.
    chrome::buttons = nullptr;
    WaitForThreadpoolWorkCallbacks(reporter, FALSE);
    CloseThreadpoolWork(reporter);
}
