// ==WindhawkMod==
// @id              windows-11-better-ultrawide-taskbar
// @name            Windows 11 Better Ultrawide Taskbar
// @description     Centers taskbar buttons and the system tray in a rounded dock while preserving native button animations
// @version         0.5.2
// @author          Molko
// @github          https://github.com/roeseth
// @include         explorer.exe
// @include         ShellHost.exe
// @include         ShellExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -ldwmapi -lwindowsapp -ld3d11 -ldxgi -ld3dcompiler -lgdi32 -luser32 -lkernel32 -lshell32 -luuid -lCoreMessaging -lwindowscodecs -lshcore -ldxguid -lwinhttp -ld2d1
// ==/WindhawkMod==

// ==LiquidGlassCore:license==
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
// ==/LiquidGlassCore:license==
//
// For bug reports and feature requests, please open an issue here:
// https://github.com/ramensoftware/windhawk-mods/issues

// ==WindhawkModReadme==
/*
# Windows 11 Better Ultrawide Taskbar

Centers the taskbar buttons, a 12-DIP gap, and the system tray as one rounded
dock on each monitor. The mod uses Windows' native sizing and animation paths;
it follows the existing compositor motion instead of polling or copying its
easing.

The mod supports native Windows labels and the Taskbar Labels mod in fixed and
adaptive width modes. Quick Settings, notifications, and the calendar follow
the moved tray. Windows taskbar alignment must be set to Center.

Choose **Dock theme** in the taskbar settings editor: Windows, Glass, Frosted glass, or
Liquid glass. Liquid glass captures the desktop and up to seven app windows below
the taskbar and refracts them with a GPU shader. The taskbar remains visible in
screenshots and screen sharing. All themes follow the same animated dock
outline. Liquid keeps the native fill transparent while capture or GPU setup
is unavailable. After a GPU failure it retries automatically after 1, 2, 4,
8, 16 and 32 seconds. If all six attempts fail, resizing or moving the
taskbar or re-enabling the mod starts a fresh attempt. High
contrast retains the Windows material. **Save & apply** updates the taskbar.

On first use or after a shader update, Liquid glass compiles its shaders in
the background. A progress bar shows how many shaders have finished. You can
keep using the taskbar. Glass appears automatically, and subsequent starts
reuse the cached shaders.

**Dock border line** draws a solid outline just inside the dock edge. Choose
Black, Grey, White, or a custom `#RRGGBB` color. Thickness runs from 0.5 to 10
DIP in half-DIP steps, and **Border opacity** fades the line. It is off by
default and applies to every dock theme. High contrast keeps the Windows
material without it.

**Layout**, **Shape** and **Alignment** are under **Dock layout**. **Unified**, the
default, is one dock around the buttons and the tray. **Separate** splits it into a
button bar and a tray bar **Bar distance** apart (12 DIP by default, 0 to 100),
measured where the two bars come nearest, so the bars move apart as their facing
ends curve toward each other. In both layouts the dock reaches its new width as
a button appears, before Windows slides the other buttons into place, and shrinks
with that slide when a button closes. **Island**, the default shape,
floats the dock **Distance from screen edge** away from the screen edge with every
corner rounded. **Edge** puts the dock on the screen edge: its corners there are
square and its far corners keep the dock corner radius. Edge ignores the edge
distance, so the taskbar is that much shorter and the dock keeps its height.
**Edge arc** also sits on the screen edge, with a concave arc where each side
meets it, so the dock flares out along it like a tab, the facing sides of
Separate's two bars included. Each flare and the far corner above it are one
smooth S, not the dock corner radius: a convex arc and a concave arc of the
same radius, tangent where they meet. Every curve of the dock shares one
radius, the shorter bar's: it comes from the tray band's height, the whole
dock's without Smaller tray, and the Curve angle, so the dock's height is the
only size to set. The tray side's S fills its band with no straight run between
its arcs; a taller end, the button side's with Smaller tray, runs straight at
the Curve angle between them. Every curve keeps clear of the buttons and
the tray. Every end sits 24 DIP from its nearest icon: the Start end from the
Start icon, the tray's outer end from the last tray icon, and Separate's facing
ends from the last button's icon and the first tray icon. Unified's step sits
at least 24 DIP from the last button's icon.
Where the dock is too wide for its monitor, the tray's outer end first meets
the screen's side square instead of curving off it, then Separate's bars close
in down to their facing curves touching, and then the buttons move left.
**Curve angle** (90 degrees by default, 30 to 90) is how steep the middle of
each curve is, from the screen edge: higher is steeper and narrower, and 90
stands the ends upright. Below 90 the dock's ends lean out toward the screen
edge, Separate's facing ends too.
**Smaller tray** lowers the tray's side of the dock by **Tray height reduction**
(8 DIP by default) on the side away from the screen edge. The limit is the
dock's height less 24 DIP, so the tray band stays at least 24 DIP tall: 16 DIP
on a standard 48-DIP taskbar, more on a taller one. A shorter taskbar applies
as much of a saved reduction as it can. In Unified one S curve joins the two
heights before the tray, at the ends' radius: a reduction shorter than the tray
band leans less steeply than the Curve angle, and a deeper one runs straight at
it between its two arcs. In Separate the tray bar is simply shorter. The tray
icons and their highlights center in the shorter band. The dock's corners round
at most half the tray band, so the dock corner radius slider ends there.
**Whole group**, the default, centers the buttons, the gap, and the tray
together. **Button area** centers Start through the last app button on the
monitor, and the tray follows to their right. Every theme and the border line
follow the layout and shape. They are saved as `layout`
(`unified` or `separate`), `shape` (`island`, `edge` or `edgeArc`), `alignment`
(`group` or `buttons`), `smallerTray` (`true` or `false`), `trayReduction`,
`slantAngle` and `barDistance` in `[settings]`.

**Text color** can retain Windows' color, force light or dark text, or
adapt each text element from its local composed background. Adaptive color uses
a rolling, time-weighted brightness average to reduce switching on animated
wallpapers. **Adaptive averaging (seconds)** defaults to 2 seconds; increase it
for steadier colors, or use 0 for immediate sampling. It is saved as
`windowSeconds` in `[settings.adaptive]` and also applies to adaptive tray artwork.
Color changes fade between colors. High contrast always retains Windows' colors.

**App tray icons** lists current app icons, including overflow icons.
**Enable custom tray icons** controls grayscale and all icon replacements.
Turning it off restores original icons without deleting your saved choices.
The toggle is saved as `enabled` in `[settings.tray]` and defaults to on.
**Use grayscale** removes their color while preserving transparency and live
icon updates. **Choose icon** then **Choose a local image…** assigns a local PNG, ICO,
JPEG, BMP, GIF, or TIFF to an icon; **Use original** removes that assignment.
Grayscale also applies
to custom images. System glyphs are excluded. Assignments use Windows' icon
identifiers and are saved in `[settings.tray.icons]`. **Choose icon → Search Dashboard
Icons…** searches the [Dashboard Icons](https://dashboardicons.com/icons) catalog,
including selfh.st, LobeHub, and Simple Icons. The image grid labels each source;
available wordmarks appear as separate choices. Icons marked **Auto** follow text
color automatically, using the same background sampling as adaptive text and
switching between cached light/dark variants without network access.
Other icons use their original artwork. Fixed images are saved as a path;
adaptive images are saved as `[lightArtworkPath, darkArtworkPath]`.
Catalogs and PNG assets are cached beside `settings.toml`. Source attribution
and licenses are available through the Dashboard Icons link.

When **Separate System Tray Icons** is installed, the Control Center button's
right-click menu includes **Ultrawide taskbar settings...**. It opens a native
XAML editor with Taskbar, Liquid glass, Tray icons, and Settings UI pages,
and Windows theme colors. A centered, pinned preview updates as you edit, using a sample
desktop and the same liquid-glass shader as the taskbar. It measures the taskbar
on the editor's monitor and shows frame height and rendered app-icon box size
in pixels and DIPs. **Refresh** remeasures after external changes. Unsupported
icon trees use a clearly marked estimate. The samples use real Windows app
icon resources; transparent padding within an icon and Windows materials can
vary. The preview stays centered regardless of taskbar position or screen-edge
distance; with the Edge shape it sits on its bottom edge. **Save & apply** (Ctrl+S) saves to:
`%LOCALAPPDATA%\Windhawk\windows-11-better-ultrawide-taskbar\settings.toml`.
The window body is Acrylic over the desktop, using the native Acrylic brush. The
floating panels and the controls on them are liquid glass, drawn by the same
shader as the taskbar. The glass controls are the buttons, the toggles, the
slider knobs, the choice lists and number fields, the segmented switches, and the
sidebar pages. Each
is a single glass plate that shows its own hover and press. An open choice list
is a rounded frosted card. A pressed control grows,
and toggle and slider knobs turn from solid to clear glass and grow past their
track while held.
Toggle knobs slide to their new side, a segmented switch's knob slides to the
selected segment, and the page card slides to the selected
page, following Windows animation settings. The settings on the
**Settings UI** page tune that glass. These values live in
`[settings.ui]`. Saving only UI appearance does not rebuild the taskbar.
Settings UI changes apply when you save, like the taskbar.
The full-height sidebar contains the app header. The renderer applies the continuous
window mask to the material so its corners remain smooth.
Floating panels sample the rendered body layer underneath them, with no panel
shadows. The body is isolated from the panels and controls to prevent feedback.
**Body border line** outlines the window body, and the floating panels share it.
It is on by default in Grey at 1 DIP and offers the same color, thickness, and
opacity choices. Other decorative outlines
are removed, and keyboard focus remains visible. Hover and press feedback stays
inside each control's rounded shape. In high contrast, or when the glass
renderer cannot start, the controls keep solid Windows fills. The window and
glass panels use continuous superellipse corners (44 DIP for the window, 32 DIP
for panels), with antialiased coverage. The XAML host blends edge coverage
against the raw desktop backdrop, and the opaque body stays custom-rendered.
Maximized windows keep square corners.
Settings UI glass mirrors the same optical model as Liquid glass — surface profile,
bezel width, glass thickness, refractive index, refraction scale, chromatic aberration,
blur, glass body vibrancy/brightness/tint, and directional specular highlight — plus
**Panel opacity**, which fades the glass on the floating panels and controls.
Control state indicators and tracks stay visible even at zero opacity.
This is the mod's only settings file; Windhawk has no separate customization
values. The first click creates a missing file from built-in defaults.
The `[settings]`, `[settings.button]`, `[settings.liquid]`, `[settings.tray]`,
`[settings.adaptive]`, and `[settings.ui]` tables hold the
settings; a missing or invalid field uses its built-in default, and a file the
reader cannot parse runs every default until it is repaired. The settings reader
supports
single-line strings, booleans, decimal numbers, named tables, `#` comments,
and double-quoted light/dark path pairs for tray assignments.
The editor applies saved changes immediately. **Reread file** rereads the file
and asks before it discards unsaved edits; **Open TOML** opens it in Notepad.
Externally edited files are not overwritten by an older editor snapshot. Turn
the mod off and on in Windhawk after editing the file outside the GUI, or use
**Reread file** then **Save & apply**.
To reset all settings, remove the file and turn the mod off and on in Windhawk.
Opening the editor never overwrites an existing file.

The highlight's motion values are grouped behind a disclosure control. **Preview Liquid glass**
changes only the draft theme; Save & apply still controls when the taskbar changes.
Invalid numbers and colors show an inline explanation while the preview keeps
the last valid value. The window adapts to Windows text size, using a shorter
preview above wider controls when space or larger text requires it.

**Elevated highlights**, on by default, draws app-button and tray plates the way
Tray Agenda does: a flat fill under a 1-DIP border that fades from top to
bottom, in dark and light colors, on every dock theme. The fill replaces
Windows' hover and active fills and steps up while hovered and pressed; the
app-button outline is hidden. Attention fills, click targets and Windows'
animations stay native. With it off, highlights keep Windows' native colors,
brush transparency and animations.

**Liquid highlight**, on by default, replaces the hovered button's or tray
item's own highlight with one that travels between them. Under Liquid glass it
is a glass lens inside the dock, carrying the dock's refraction and lighting
with the elevation border as its rim, and a small blob follows the pointer and
merges into the lens like liquid; both fade when the pointer leaves the dock.
Under Glass and Frosted glass the same plate travels as a flat fill with the
1-DIP border, without the blob. The hovered item's hit target and attention
animation stay native. **Highlight motion** holds the expert values: Blob size,
Spring stiffness, Spring damping and Jump distance; past that many button
widths the highlight fades out and reappears instead of travelling. Windows
animation settings apply: with animation effects off the highlight appears in
place. The Windows theme and high contrast keep the elevation highlight where
it is.

**Button corner radius** and **Button vertical padding** shape every app-button
plate, including grouped-window backgrounds. **Tray icons → Tray highlights** has
a separate shared padding and radius for all tray icons. These geometry controls
preserve icon layout and native button hit targets. High contrast keeps every
native plate and turns Elevated highlights off.

Liquid glass uses a single optical model evaluated directly in HLSL, following
[Kube's liquid-glass refraction and specular highlight formulation](https://kube.io/blog/liquid-glass-css-svg/):

- **Surface profile** chooses the cross-section of the curved bezel: **Convex circle**,
  **Convex squircle** (default), **Concave**, or **Raised lip**.
- **Bezel width**, **Glass thickness**, and **Refractive index** define the glass slab
  and single air-to-glass Snell's law refraction toward the background plane. An index
  of 1.00 is neutral; ordinary glass is approximately 1.50.
- **Refraction & blur** controls **Refraction** (100% is physical; 0% turns refraction
  off), a **Chromatic aberration** switch with **Aberration strength** (RGB dispersion
  along the curved bevel, blue refracting more strongly than red), **Blur** (Gaussian
  backdrop blur applied before refraction), and a **Crisp blurred rim** switch (shown
  when blur is above 0%) that keeps the curved bevel sharper than the frosted interior.
  Refracted samples that leave the captured taskbar strip mirror back smoothly at the
  capture edge.
- **Glass body** provides a **Glass body adjustments** switch gating interior **Vibrancy**
  (color saturation), **Brightness**, translucent **Body tint**, and **Body tint color**
  (**Adaptive** tints white in light mode and smoked dark in dark mode, or pick **White**,
  **Dark**, or a **Custom** `#RRGGBB` color).
- **Specular highlight** adds a 2-DIP directional rim highlight controlled by **Light
  angle**, **Specular opacity**, and **Specular saturation**, plus an **Asymmetric rim**
  switch gating **Opposite rim** (off lights both edges equally) and a **Grazing Fresnel**
  switch gating **Fresnel strength** (subtle all-around grazing sheen along the bevel).
  Turning any enhancement switch off collapses its sliders while keeping their values saved.

All of these controls are mirrored independently under **Settings UI** for the
editor's floating panels and glass controls, where interactive glass buttons, switches,
sliders, and inputs also show a subtle localized pointer shimmer while hovered or pressed.

The **Taskbar height and icon size** mod is detected automatically. When using
it, set that mod's taskbar height to:
`normal height + edge distance - 4`, or `normal height - 4` with the Edge shape.
Task and tray hover plates fit the dock without changing button layout.

If native controls do not fit, the visual tree is unsupported, taskbar
ownership changes, or more than 64 task buttons are realized, that taskbar stays
in its native XAML layout. Layout and capacity fallbacks recover on a later
layout pass; a taskbar whose translation, clip or tree ownership was taken over,
or whose layout pass failed ten times in a row, stays native until the mod is
re-enabled. The configured frame height remains
active until the mod is disabled because Windows exposes it as a process-wide
setting.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>
#include <atomic>
#include <cmath>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <memory>
#include <mutex>
#include <string_view>
#include <utility>
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <set>
#include <map>
#include <array>
#include <span>
#include <optional>
#include <future>
#include <cerrno>
#include <dispatcherqueue.h>
#include <windows.ui.xaml.hosting.desktopwindowxamlsource.h>
#include <shlobj.h>
#include <shellapi.h>
#include <roapi.h>
#include <robuffer.h>
#include <wincodec.h>
#include <shcore.h>
#include <shobjidl.h>
#include <d2d1effects.h>
#include <d2d1_3.h>
#include <d2d1svg.h>
#include <winhttp.h>
#include <tlhelp32.h>
#include <wtsapi32.h>
// ==LiquidGlassCore:sdk==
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
// ==/LiquidGlassCore:sdk==
#include <dxgi1_2.h>
#include <dxgi1_3.h>
#include <dwmapi.h>
#include <inspectable.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Devices.Input.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.ViewManagement.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.System.h>

using namespace winrt::Windows::UI::Xaml;
using winrt::Windows::Foundation::Size;
using winrt::Windows::Foundation::Numerics::float2;
using winrt::Windows::Foundation::Numerics::float3;
using winrt::Windows::Foundation::Numerics::float4;
using namespace winrt::Windows::UI::Composition;
namespace capture = winrt::Windows::Graphics::Capture;
namespace directx = winrt::Windows::Graphics::DirectX;
namespace direct3d11 = winrt::Windows::Graphics::DirectX::Direct3D11;
namespace animation = winrt::Windows::UI::Xaml::Media::Animation;

static constexpr GUID kIID_IGraphicsCaptureItemInterop{
    0x3628E81B, 0x3CAC, 0x4C60,
    {0xB7, 0xF4, 0x23, 0xCE, 0x0E, 0x0C, 0x33, 0x56}};
static constexpr GUID kIID_IGraphicsCaptureItem{
    0x79C3F95B, 0x31F7, 0x4EC2,
    {0xA4, 0x64, 0x63, 0x2E, 0xF5, 0xD3, 0x07, 0x60}};
static constexpr GUID kIID_IDirect3DDxgiInterfaceAccess{
    0xA9B3D012, 0x3DF2, 0x4EE3,
    {0xB8, 0xD1, 0x86, 0x95, 0xF4, 0x57, 0xD3, 0xC1}};
static constexpr GUID kIID_ICompositorInterop{
    0x25297D5C, 0x3AD4, 0x4C9C,
    {0xB5, 0xCF, 0xE3, 0x6A, 0x38, 0x51, 0x23, 0x30}};

struct IGraphicsCaptureItemInterop : ::IUnknown {
    virtual HRESULT __stdcall CreateForWindow(HWND, REFIID, void**) = 0;
};
struct IDirect3DDxgiInterfaceAccess : ::IUnknown {
    virtual HRESULT __stdcall GetInterface(REFIID, void**) = 0;
};
struct ICompositorInterop : ::IUnknown {
    virtual HRESULT __stdcall CreateCompositionSurfaceForHandle(HANDLE, IUnknown**) = 0;
    virtual HRESULT __stdcall CreateCompositionSurfaceForSwapChain(IUnknown*, IUnknown**) = 0;
};
extern "C" HRESULT __stdcall CreateDirect3D11DeviceFromDXGIDevice(
    IDXGIDevice*, IInspectable**);

constexpr double kGap = 12;
constexpr double kBarGap = 12;
constexpr double kDockPadding = 8;
constexpr double kDockInnerMargin = 4;
constexpr float kEditorWindowRadius = 44;
constexpr UINT kRestoreMessage = WM_APP + 43;
constexpr UINT kQueryTrayMessage = WM_APP + 44;
constexpr UINT kPrepareLiquidMessage = WM_APP + 45;
constexpr UINT kRefreshItemStatesMessage = WM_APP + 46;
constexpr UINT kApplySettingsMessage = WM_APP + 47;
constexpr UINT kSettingsAppliedMessage = WM_APP + 48;
constexpr UINT kActivateSettingsMessage = WM_APP + 49;
constexpr UINT kQueryPreviewMetricsMessage = WM_APP + 50;
constexpr UINT kPreviewMetricsMessage = WM_APP + 51;
constexpr UINT kQueryTrayCatalogMessage = WM_APP + 52;
constexpr UINT kTrayCatalogMessage = WM_APP + 53;
constexpr UINT kCatalogIconsMessage = WM_APP + 55;
constexpr UINT_PTR kCatalogSearchTimerId = 56;
constexpr UINT kEditorThemeMessage = WM_APP + 57;
constexpr UINT kEditorBackdropSourcesMessage = WM_APP + 58;
constexpr UINT kRefreshPlateFillsMessage = WM_APP + 60;
constexpr UINT kShaderProgressMessage = WM_APP + 61;
constexpr UINT_PTR kEditorBackdropTimerId = 58;
constexpr UINT_PTR kDiscoveryTimerId = 59;
constexpr UINT_PTR kApplySettingsTimerId = 60;
constexpr UINT_PTR kShaderToastTimerId = 61;
constexpr UINT_PTR kShaderToastDismissTimerId = 62;
constexpr UINT_PTR kLiquidTimerId = 45;
constexpr unsigned kRefreshRetryLimit = 10;
// ==LiquidGlassCore:limits==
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
// ==/LiquidGlassCore:limits==
constexpr wchar_t kWindowClass[] = L"Windhawk.BetterUltrawideTaskbar.2";
constexpr wchar_t kShaderToastClass[] = L"Windhawk.BetterUltrawideTaskbar.Toast.1";
enum class ShaderCompilePhase : int { Idle, Compiling, Ready, Failed };
struct ShaderCompileProgress {
    ShaderCompilePhase phase{ShaderCompilePhase::Idle};
    uint16_t completed{};
    uint16_t total{};
};
// Publish one consistent snapshot to the taskbar and settings UI threads.
std::atomic<ShaderCompileProgress> g_shaderProgress{};
void ReportShaderCompileProgress(ShaderCompileProgress progress) noexcept;
std::atomic<bool> g_stopping{};
std::atomic<unsigned> g_active{};
std::atomic<unsigned> g_retiring{};
std::atomic<DWORD> g_ownerThread{};
std::atomic<HWND> g_dispatch{};
std::atomic<bool> g_dockingDisabled{};
std::atomic<bool> g_taskbarViewHookStarted{};
std::atomic<bool> g_taskbarViewReady{};
ATOM g_windowClass{};
bool g_busy{};
bool g_explorer{};
bool g_preparingLiquid{};
bool g_liquidPreparePending{};
bool g_itemStateRefreshPending{};
bool g_liquidTimerArmed{};
UINT g_discoverMessage{};
std::set<HWND> g_pendingDiscovery;
enum class DockTheme { Native, Glass, Frosted, Liquid };
enum class FontColorMode { Default, Light, Dark, Adaptive };
DockTheme g_theme{};
struct DockBorder { winrt::Windows::UI::Color color{}; float width{}; };
DockBorder g_dockBorder{};
FontColorMode g_fontColorMode{};
ULONGLONG g_adaptiveWindowMs{2000};
double g_dockCornerRadius{12};
double g_buttonCornerRadius{12};
double g_buttonVerticalPadding{4};
double g_trayHighlightPadding{8},g_trayHighlightRadius{12};
double g_dockEdgeDistance{4};
bool g_buttonElevation{true};
bool g_buttonHighlight{true};
enum class ModOverrideMode { Off, Standard, Aggressive };
ModOverrideMode g_modOverrideMode{ModOverrideMode::Standard};
struct HighlightTuning { float stiffness{150}, damping{20}, jumpWidths{2}, blobSize{0.25f}; } g_highlightTuning;
bool g_grayscaleTrayIcons{};
struct TrayIconFiles {
    std::wstring light, dark;
    bool Adaptive() const { return light != dark; }
    bool empty() const { return light.empty() || dark.empty(); }
    bool operator==(TrayIconFiles const&) const = default;
};
using TrayOverrides = std::map<std::wstring, TrayIconFiles>;
TrayOverrides g_customTrayIcons;

struct ActiveScope {
    ActiveScope() { ++g_active; }
    ~ActiveScope() { --g_active; }
};
struct RetiringScope {
    RetiringScope() { ++g_retiring; }
    ~RetiringScope() { --g_retiring; }
};

namespace settingsjson = winrt::Windows::Data::Json;
std::wstring g_settingsPath;
std::string g_appliedSettingsDocument;

std::wstring LocalSettingsPath() {
    PWSTR folder{};
    winrt::check_hresult(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &folder));
    std::wstring result(folder);
    CoTaskMemFree(folder);
    return result + L"\\Windhawk\\windows-11-better-ultrawide-taskbar\\settings.toml";
}

settingsjson::JsonObject ParseSettingsToml(std::string_view text) {
    // ponytail: settings scalars and JSON-compatible path pairs only. Use a full
    // TOML library if settings need general arrays, dates, or multiline strings.
    auto trim = [](std::string_view value) {
        auto begin = value.find_first_not_of(" \t\r");
        if (begin == value.npos) return std::string_view{};
        return value.substr(begin, value.find_last_not_of(" \t\r") - begin + 1);
    };
    auto scalar = [&](std::string_view raw) -> settingsjson::IJsonValue {
        raw = trim(raw);
        if (raw.size() >= 2 && raw.front() == '\'' && raw.back() == '\'')
            return settingsjson::JsonValue::CreateStringValue(winrt::to_hstring(raw.substr(1, raw.size() - 2)));
        std::string value(raw);
        if (!value.empty() && value.front() != '"' && value.front() != '[') {
            for (size_t i = 0; i < value.size(); ++i) {
                if (value[i] == '_' && (i == 0 || i + 1 == value.size() ||
                    value[i - 1] < '0' || value[i - 1] > '9' ||
                    value[i + 1] < '0' || value[i + 1] > '9'))
                    throw std::runtime_error("Invalid number separator");
            }
            std::erase(value, '_');
            if (value.starts_with('+')) value.erase(0, 1);
        }
        settingsjson::JsonValue parsed{nullptr};
        if (!settingsjson::JsonValue::TryParse(winrt::to_hstring(value), parsed))
            throw std::runtime_error("Invalid TOML scalar");
        auto type = parsed.ValueType();
        if (type != settingsjson::JsonValueType::String &&
            type != settingsjson::JsonValueType::Number &&
            type != settingsjson::JsonValueType::Boolean &&
            type != settingsjson::JsonValueType::Array)
            throw std::runtime_error("Unsupported TOML value");
        return parsed;
    };
    settingsjson::JsonObject values;
    std::set<std::string> tables;
    std::string section;
    bool version = false;
    size_t position = 0;
    while (position < text.size()) {
        auto end = text.find('\n', position);
        if (end == text.npos) end = text.size();
        auto line = trim(text.substr(position, end - position));
        position = end + 1;
        char quote = 0;
        bool escape = false;
        size_t equals = line.npos;
        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            if (escape) { escape = false; continue; }
            if (quote == '"' && c == '\\') { escape = true; continue; }
            if (quote) { if (c == quote) quote = 0; continue; }
            if (c == '"' || c == '\'') quote = c;
            else if (c == '#') { line = trim(line.substr(0, i)); break; }
            else if (c == '=' && equals == line.npos) equals = i;
        }
        if (quote) throw std::runtime_error("Unterminated TOML string");
        if (line.empty()) continue;
        if (line.front() == '[' && line.back() == ']') {
            section = std::string(trim(line.substr(1, line.size() - 2)));
            if ((section != "settings" && !section.starts_with("settings.")) ||
                section.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-") != section.npos ||
                section.ends_with('.') || section.find("..") != section.npos ||
                !tables.insert(section).second)
                throw std::runtime_error("Invalid or duplicate TOML table");
            continue;
        }
        if (equals == line.npos) throw std::runtime_error("Missing TOML assignment");
        auto rawKey = trim(line.substr(0, equals));
        std::string key;
        if (!rawKey.empty() && (rawKey.front() == '"' || rawKey.front() == '\'')) {
            auto parsed = scalar(rawKey);
            if (parsed.ValueType() != settingsjson::JsonValueType::String)
                throw std::runtime_error("Invalid quoted TOML key");
            key = winrt::to_string(parsed.GetString());
        } else {
            key = std::string(rawKey);
            if (key.empty() || key.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-") != key.npos ||
                key.starts_with('.') || key.ends_with('.') || key.find("..") != key.npos)
                throw std::runtime_error("Invalid TOML key");
        }
        auto value = scalar(line.substr(equals + 1));
        std::string full = section.empty() ? key : section + "." + key;
        if (value.ValueType() == settingsjson::JsonValueType::Array) {
            auto paths = value.GetArray();
            if (!full.starts_with("settings.tray.icons.") || paths.Size() != 2 ||
                paths.GetAt(0).ValueType() != settingsjson::JsonValueType::String ||
                paths.GetAt(1).ValueType() != settingsjson::JsonValueType::String)
                throw std::runtime_error("Expected a light/dark icon path pair");
        }
        if (full == "schemaVersion") {
            if (version || value.ValueType() != settingsjson::JsonValueType::Number || value.GetNumber() != 1)
                throw std::runtime_error("Unsupported TOML schema version");
            version = true;
        } else if (full.starts_with("settings.")) {
            auto name = winrt::to_hstring(full.substr(9));
            if (values.HasKey(name)) throw std::runtime_error("Duplicate setting");
            values.Insert(name, value);
        } else {
            throw std::runtime_error("Unknown TOML root setting");
        }
    }
    if (!version) throw std::runtime_error("Missing TOML schema version");
    // Up to 0.4.10 a Slanted ends toggle sat beside the Curve angle, which only applied while it was on. 0.4.11's angle
    // is the only control and 90 stands the ends upright, so the toggle becomes an angle here, the one place settings
    // enter, and its key is dropped. A file this version writes holds no toggle, so the conversion converges.
    if (values.HasKey(L"slantedEnds")) {
        auto toggle = values.GetNamedValue(L"slantedEnds");
        bool on = toggle.ValueType() == settingsjson::JsonValueType::Boolean && toggle.GetBoolean();
        values.Remove(L"slantedEnds");
        if (!on)
            values.Insert(L"slantAngle", settingsjson::JsonValue::CreateNumberValue(90));
        else if (!values.HasKey(L"slantAngle"))
            values.Insert(L"slantAngle", settingsjson::JsonValue::CreateNumberValue(70)); // 0.4.10's default.
    }
    return values;
}

std::optional<std::string> ReadLocalFile(std::wstring const& path, uint64_t limit = 65536) {
    std::error_code error;
    auto size = std::filesystem::file_size(path, error);
    if (error == std::errc::no_such_file_or_directory) return std::nullopt;
    if (error) throw std::system_error(error);
    if (size > limit) throw std::runtime_error("File exceeds size limit");
    std::ifstream file(std::filesystem::path(path), std::ios::binary);
    file.exceptions(std::ios::badbit | std::ios::failbit);
    std::string text(static_cast<size_t>(size), '\0');
    if (size) file.read(text.data(), text.size());
    return text;
}

settingsjson::JsonObject ReadLocalSettings(std::wstring const& path) {
    try {
        auto content = ReadLocalFile(path);
        if (!content) return nullptr;
        auto text = *content;
        if (text.starts_with("\xEF\xBB\xBF")) text.erase(0, 3);
        return ParseSettingsToml(text);
    } catch (...) {
        Wh_Log(L"[UWSET] invalid/unreadable settings; using built-in defaults and preserving %s",
               path.c_str());
        return nullptr;
    }
}

enum class SettingKind { Choice, Number, Toggle, Color, Segmented };
struct SettingChoice { PCWSTR value; PCWSTR label; };
constexpr SettingChoice kThemeChoices[]{
    {L"native", L"Windows"}, {L"glass", L"Glass"},
    {L"frosted", L"Frosted glass"}, {L"liquid", L"Liquid glass"}};
constexpr SettingChoice kBorderColorChoices[]{{L"black", L"Black"}, {L"grey", L"Grey"}, {L"white", L"White"}, {L"custom", L"Custom"}};
constexpr SettingChoice kBodyTintColorChoices[]{{L"auto", L"Adaptive"}, {L"white", L"White"}, {L"dark", L"Dark"}, {L"custom", L"Custom"}};
constexpr SettingChoice kFontChoices[]{
    {L"default", L"Windows"}, {L"light", L"Light"},
    {L"dark", L"Dark"}, {L"adaptive", L"Adaptive"}};
constexpr SettingChoice kSurfaceChoices[]{
    {L"circle", L"Convex circle"}, {L"squircle", L"Convex squircle"},
    {L"concave", L"Concave"}, {L"lip", L"Raised lip"}};
constexpr SettingChoice kShapeChoices[]{{L"island", L"Island"}, {L"edge", L"Edge"}, {L"edgeArc", L"Edge arc"}};
constexpr SettingChoice kAlignmentChoices[]{{L"group", L"Whole group"}, {L"buttons", L"Button area"}};
constexpr SettingChoice kLayoutChoices[]{{L"unified", L"Unified"}, {L"separate", L"Separate"}};
constexpr SettingChoice kModOverrideChoices[]{
    {L"off", L"Off"}, {L"standard", L"Standard"}, {L"aggressive", L"Aggressive"}};
struct SettingNeed { PCWSTR key = nullptr; PCWSTR values[3]{}; };
struct SettingField {
    PCWSTR key;
    PCWSTR label;
    SettingKind kind;
    int page;
    int defaultValue = 0;
    int minimum = 0;
    int maximum = 0;
    std::span<const SettingChoice> choices{};
    double displayDivisor = 1;
    PCWSTR section = nullptr;
    PCWSTR help = nullptr;
    PCWSTR mirrorOf = nullptr;
    SettingNeed needs[3]{};
    constexpr SettingField Needs(PCWSTR key, PCWSTR a = nullptr, PCWSTR b = nullptr, PCWSTR c = nullptr) const {
        if (needs[2].key) throw std::logic_error("A row holds three needs");
        auto row = *this;
        row.needs[!needs[0].key ? 0 : !needs[1].key ? 1 : 2] = {key, {a, b, c}};
        return row;
    }
    constexpr SettingField Mirrors(PCWSTR key) const { auto row = *this; row.mirrorOf = key; return row; }
    constexpr SettingField Opens(PCWSTR title) const { auto row = *this; row.section = title; return row; }
    constexpr SettingField Help(PCWSTR text) const { auto row = *this; row.help = text; return row; }
};
constexpr SettingField kSettingFields[]{
    SettingField{L"theme", L"Dock theme", SettingKind::Choice, 0, 0, 0, 0, kThemeChoices}.Opens(L"Style & color"),
    {L"fontColor", L"Text color", SettingKind::Choice, 0, 0, 0, 0, kFontChoices},
    SettingField{L"adaptive.windowSeconds", L"Adaptive averaging (seconds)", SettingKind::Number, 0, 200, 0, 1000, {}, 100}
        .Needs(L"fontColor", L"adaptive")
        .Help(L"Average background brightness over this many seconds. Longer windows reduce color changes on animated wallpapers. 0 reacts to each sample."),
    {L"dockBorder", L"Dock border line", SettingKind::Toggle, 0, 0},
    SettingField{L"dockBorderColor", L"Border color", SettingKind::Choice, 0, 1, 0, 0, kBorderColorChoices}
        .Needs(L"dockBorder"),
    SettingField{L"dockBorderCustomColor", L"Custom border color (#RRGGBB)", SettingKind::Color, 0, 0, 0, 0}
        .Needs(L"dockBorder").Needs(L"dockBorderColor", L"custom"),
    SettingField{L"dockBorderWidth", L"Border thickness (DIP)", SettingKind::Number, 0, 2, 1, 20, {}, 2}.Needs(L"dockBorder"),
    SettingField{L"dockBorderOpacity", L"Border opacity (%)", SettingKind::Number, 0, 100, 0, 100}.Needs(L"dockBorder"),
    SettingField{L"layout", L"Layout", SettingKind::Segmented, 0, 0, 0, 0, kLayoutChoices}.Opens(L"Dock layout")
        .Help(L"Unified is one dock around the buttons and the tray. Separate splits it into a button bar and a tray bar, Bar distance apart."),
    SettingField{L"barDistance", L"Bar distance (DIP)", SettingKind::Number, 0, static_cast<int>(kBarGap), 0, 100}
        .Needs(L"layout", L"separate")
        .Help(L"How far apart Separate’s two bars are at their nearest points. On a narrow monitor the bars close in before the buttons move left."),
    SettingField{L"shape", L"Shape", SettingKind::Segmented, 0, 0, 0, 0, kShapeChoices}
        .Help(L"Island floats off the screen edge with every corner rounded. Edge sits on the screen edge, square where it meets it. Edge arc also curves out along the screen edge at each side, like a tab."),
    SettingField{L"alignment", L"Alignment", SettingKind::Segmented, 0, 0, 0, 0, kAlignmentChoices}
        .Help(L"Whole group centers the buttons and the tray together. Button area centers Start through the last app; the tray follows on the right."),
    SettingField{L"slantAngle", L"Curve angle (degrees)", SettingKind::Number, 0, 90, 30, 90}
        .Help(L"How steep each curve is, from the screen edge. 90 stands the dock’s ends upright; lower angles lean them out toward the screen edge."),
    SettingField{L"smallerTray", L"Smaller tray", SettingKind::Toggle, 0, 0}
        .Help(L"Lowers the tray’s side of the dock on the side away from the screen edge. Unified joins the two heights with an S curve before the tray; Separate shortens the tray bar."),
    SettingField{L"trayReduction", L"Tray height reduction (DIP)", SettingKind::Number, 0, 8, 1, 100}.Needs(L"smallerTray")
        .Help(L"How much lower the tray side is. The limit is the dock’s height less 24 DIP, so the tray band keeps at least 24 DIP."),
    SettingField{L"cornerRadius", L"Dock corner radius (DIP)", SettingKind::Number, 0, 12, 0, 100}.Opens(L"Geometry")
        .Help(L"Limited to half the dock’s height, or half the tray’s with Smaller tray. Edge arc’s curves size themselves from the Curve angle instead."),
    SettingField{L"buttonCornerRadius", L"Button corner radius (DIP)", SettingKind::Number, 0, 12, 0, 100}
        .Help(L"Rounded corners are limited to half the visible shape’s width or height."),
    SettingField{L"buttonVerticalPadding", L"Button vertical padding (DIP)", SettingKind::Number, 0, 4, 0, 100}
        .Help(L"Space above and below each button background. Icons and click targets keep their native size."),
    SettingField{L"edgeDistance", L"Distance from screen edge (DIP)", SettingKind::Number, 0, 4, 0, 100}
        .Needs(L"shape", L"island"),
    SettingField{L"button.elevation", L"Elevated highlights", SettingKind::Toggle, 0, 1}.Opens(L"Buttons")
        .Help(L"App buttons and tray items get a flat fill under a 1-DIP border that fades from top to bottom while hovered, "
              L"pressed or in the foreground, in place of Windows’ plates. Works with every dock theme; off in high contrast."),
    SettingField{L"button.highlight", L"Liquid highlight", SettingKind::Toggle, 0, 1}
        .Help(L"One highlight travels between the button and the tray item under the pointer. Under Liquid glass it is "
              L"a glass lens with a small blob at the pointer; under Glass and Frosted glass a plain plate. Off under the "
              L"Windows theme and in high contrast. Windows animation settings apply."),
    SettingField{L"button.modOverride", L"Override other mods", SettingKind::Segmented, 0, 1, 0, 0, kModOverrideChoices}
        .Needs(L"button.highlight")
        .Help(L"Apply glass highlights to third-party taskbar mods. Off leaves them native; Standard converts known "
              L"widgets and injected buttons; Aggressive also converts non-button cards and deeper nested controls."),
    SettingField{L"highlight.blobSize", L"Blob size (% of button height)", SettingKind::Number, 0, 25, 5, 100}
        .Opens(L"Highlight motion").Needs(L"button.highlight").Needs(L"theme", L"liquid")
        .Help(L"Diameter of the pointer blob under Liquid glass, as a share of the button’s height."),
    SettingField{L"highlight.stiffness", L"Spring stiffness", SettingKind::Number, 0, 150, 10, 1000}.Needs(L"button.highlight")
        .Help(L"How hard the highlight is pulled toward the hovered button. Higher arrives faster."),
    SettingField{L"highlight.damping", L"Spring damping", SettingKind::Number, 0, 20, 1, 200}.Needs(L"button.highlight")
        .Help(L"How quickly the motion settles. Lower overshoots; higher glides to a stop."),
    SettingField{L"highlight.jumpWidths", L"Jump distance (button widths)", SettingKind::Number, 0, 2, 1, 10}.Needs(L"button.highlight")
        .Help(L"Past this many button widths the highlight fades out and reappears at the new button instead of travelling."),
    SettingField{L"tray.highlightPadding", L"Highlight vertical padding (DIP)", SettingKind::Number, 2, 8, 0, 100}
        .Opens(L"Tray highlights"),
    {L"tray.highlightRadius", L"Highlight corner radius (DIP)", SettingKind::Number, 2, 12, 0, 100},
    SettingField{L"tray.enabled", L"Enable custom tray icons", SettingKind::Toggle, 2, 1}
        .Help(L"Turning custom tray icons off keeps your choices saved."),
    SettingField{L"tray.grayscale", L"Use grayscale", SettingKind::Toggle, 2}.Needs(L"tray.enabled"),
    SettingField{L"liquid.surface", L"Surface profile", SettingKind::Choice, 1, 1, 0, 0, kSurfaceChoices}.Opens(L"Surface")
        .Help(L"Cross-section of the curved bezel. Squircle transitions smoothly into the flat center; concave bends outward; raised lip blends both."),
    SettingField{L"liquid.bezelWidth", L"Bezel width (DIP)", SettingKind::Number, 1, 16, 1, 100}
        .Help(L"Width of the curved edge, clamped to half the glass’s thickness."),
    SettingField{L"liquid.thickness", L"Glass thickness (DIP)", SettingKind::Number, 1, 20, 1, 200}
        .Help(L"Base thickness of the glass behind the curved bezel."),
    SettingField{L"liquid.refractiveIndex", L"Refractive index", SettingKind::Number, 1, 150, 100, 250, {}, 100}
        .Help(L"1.00 does not bend light; ordinary glass is approximately 1.50."),
    SettingField{L"liquid.refraction", L"Refraction (%)", SettingKind::Number, 1, 100, 0, 200}.Opens(L"Refraction & blur")
        .Help(L"Scale of Snell’s law displacement. 100% is physical; 0% turns refraction off."),
    SettingField{L"liquid.aberrationEnabled", L"Chromatic aberration", SettingKind::Toggle, 1, 1}.Needs(L"liquid.refraction")
        .Help(L"Separate RGB channels along the curved bezel (blue bends more than red). Turning this off keeps the strength saved."),
    SettingField{L"liquid.aberration", L"Aberration strength (%)", SettingKind::Number, 1, 25, 0, 100}
        .Needs(L"liquid.refraction").Needs(L"liquid.aberrationEnabled")
        .Help(L"Amount of RGB separation along the curved bezel. 0% turns dispersion off."),
    SettingField{L"liquid.blur", L"Blur (%)", SettingKind::Number, 1, 0, 0, 100}
        .Help(L"Backdrop blur applied before refraction."),
    SettingField{L"liquid.sharpRimBlur", L"Crisp blurred rim", SettingKind::Toggle, 1, 1}.Needs(L"liquid.blur")
        .Help(L"Keep the curved bezel sharper than the frosted interior when blur is above 0%."),
    SettingField{L"liquid.bodyEnabled", L"Glass body adjustments", SettingKind::Toggle, 1, 1}.Opens(L"Glass body")
        .Help(L"Adjust interior color vibrancy, brightness, and translucent sheen. Turning this off keeps your slider values saved."),
    SettingField{L"liquid.bodySaturation", L"Vibrancy (%)", SettingKind::Number, 1, 130, 0, 300}.Needs(L"liquid.bodyEnabled")
        .Help(L"Color saturation across the glass body. 100% leaves interior colors unchanged."),
    SettingField{L"liquid.bodyBrightness", L"Brightness (%)", SettingKind::Number, 1, 102, 50, 150}.Needs(L"liquid.bodyEnabled")
        .Help(L"Luminosity multiplier across the glass body. 100% is neutral."),
    SettingField{L"liquid.bodyTint", L"Body tint (%)", SettingKind::Number, 1, 6, 0, 100}.Needs(L"liquid.bodyEnabled")
        .Help(L"Translucent tint blended across the glass body."),
    SettingField{L"liquid.bodyTintColor", L"Body tint color", SettingKind::Choice, 1, 0, 0, 0, kBodyTintColorChoices}
        .Needs(L"liquid.bodyEnabled").Needs(L"liquid.bodyTint")
        .Help(L"Adaptive tints white in light mode and smoked dark in dark mode."),
    SettingField{L"liquid.bodyTintCustomColor", L"Custom body tint (#RRGGBB)", SettingKind::Color, 1, 0, 0, 0}
        .Needs(L"liquid.bodyEnabled").Needs(L"liquid.bodyTint").Needs(L"liquid.bodyTintColor", L"custom"),
    SettingField{L"liquid.lightAngle", L"Light angle (degrees)", SettingKind::Number, 1, -60, -180, 180}.Opens(L"Specular highlight")
        .Help(L"Direction the rim light shines toward. -60° lights the top-left edge from above."),
    SettingField{L"liquid.rimOpacity", L"Specular opacity (%)", SettingKind::Number, 1, 40, 0, 100}
        .Help(L"Strength of the white highlight along the glass rim."),
    SettingField{L"liquid.rimSaturation", L"Specular saturation (%)", SettingKind::Number, 1, 400, 0, 1000}
        .Help(L"Color saturation boost along the glass rim. 100% leaves rim colors unchanged."),
    SettingField{L"liquid.asymmetricRim", L"Asymmetric rim", SettingKind::Toggle, 1, 1}
        .Help(L"Light the facing edge more strongly than the opposite edge. Off lights both sides equally while keeping your slider saved."),
    SettingField{L"liquid.rimBounce", L"Opposite rim (%)", SettingKind::Number, 1, 35, 0, 100}.Needs(L"liquid.asymmetricRim")
        .Help(L"Highlight strength on the edge opposite the light. 100% lights both sides equally; 0% lights only the facing edge."),
    SettingField{L"liquid.fresnelEnabled", L"Grazing Fresnel", SettingKind::Toggle, 1, 1}
        .Help(L"Omnidirectional grazing reflection along the curved bevel so all edges stay subtly defined. Turning this off keeps the strength saved."),
    SettingField{L"liquid.fresnel", L"Fresnel strength (%)", SettingKind::Number, 1, 25, 0, 100}.Needs(L"liquid.fresnelEnabled")
        .Help(L"Strength of the grazing reflection along the curved bevel. 0% turns it off."),
    SettingField{L"ui.bodyBorder", L"Body border line", SettingKind::Toggle, 3, 1}.Opens(L"Window appearance"),
    SettingField{L"ui.bodyBorderColor", L"Border color", SettingKind::Choice, 3, 1, 0, 0, kBorderColorChoices}
        .Needs(L"ui.bodyBorder"),
    SettingField{L"ui.bodyBorderCustomColor", L"Custom border color (#RRGGBB)", SettingKind::Color, 3, 0, 0, 0}
        .Needs(L"ui.bodyBorder").Needs(L"ui.bodyBorderColor", L"custom"),
    SettingField{L"ui.bodyBorderWidth", L"Border thickness (DIP)", SettingKind::Number, 3, 2, 1, 20, {}, 2}
        .Needs(L"ui.bodyBorder"),
    SettingField{L"ui.bodyBorderOpacity", L"Border opacity (%)", SettingKind::Number, 3, 100, 0, 100}.Needs(L"ui.bodyBorder"),
    SettingField{L"ui.panelOpacity", L"Panel opacity (%)", SettingKind::Number, 3, 100, 0, 100}
        .Help(L"Opacity of the glass on panels and controls. The window body stays opaque and control states stay visible."),
    SettingField{L"ui.glassSurface", L"Surface profile", SettingKind::Choice, 3, 1, 0, 0, kSurfaceChoices}
        .Mirrors(L"liquid.surface").Opens(L"Glass surface"),
    SettingField{L"ui.glassBezelWidth", L"Bezel width (DIP)", SettingKind::Number, 3, 16, 1, 100}
        .Mirrors(L"liquid.bezelWidth"),
    SettingField{L"ui.glassThickness", L"Glass thickness (DIP)", SettingKind::Number, 3, 20, 1, 200}
        .Mirrors(L"liquid.thickness"),
    SettingField{L"ui.glassRefractiveIndex", L"Refractive index", SettingKind::Number, 3, 150, 100, 250, {}, 100}
        .Mirrors(L"liquid.refractiveIndex"),
    SettingField{L"ui.panelRefraction", L"Refraction (%)", SettingKind::Number, 3, 100, 0, 200}
        .Mirrors(L"liquid.refraction").Opens(L"Refraction & blur"),
    SettingField{L"ui.glassAberrationEnabled", L"Chromatic aberration", SettingKind::Toggle, 3, 1}
        .Mirrors(L"liquid.aberrationEnabled"),
    SettingField{L"ui.glassAberration", L"Aberration strength (%)", SettingKind::Number, 3, 25, 0, 100}
        .Mirrors(L"liquid.aberration"),
    SettingField{L"ui.panelBlur", L"Blur (%)", SettingKind::Number, 3, 25, 0, 100}
        .Mirrors(L"liquid.blur"),
    SettingField{L"ui.glassSharpRimBlur", L"Crisp blurred rim", SettingKind::Toggle, 3, 1}
        .Mirrors(L"liquid.sharpRimBlur"),
    SettingField{L"ui.glassBodyEnabled", L"Glass body adjustments", SettingKind::Toggle, 3, 1}
        .Mirrors(L"liquid.bodyEnabled").Opens(L"Glass body"),
    SettingField{L"ui.glassBodySaturation", L"Vibrancy (%)", SettingKind::Number, 3, 130, 0, 300}
        .Mirrors(L"liquid.bodySaturation"),
    SettingField{L"ui.glassBodyBrightness", L"Brightness (%)", SettingKind::Number, 3, 102, 50, 150}
        .Mirrors(L"liquid.bodyBrightness"),
    SettingField{L"ui.glassBodyTint", L"Body tint (%)", SettingKind::Number, 3, 6, 0, 100}
        .Mirrors(L"liquid.bodyTint"),
    SettingField{L"ui.glassBodyTintColor", L"Body tint color", SettingKind::Choice, 3, 0, 0, 0, kBodyTintColorChoices}
        .Mirrors(L"liquid.bodyTintColor"),
    SettingField{L"ui.glassBodyTintCustomColor", L"Custom body tint (#RRGGBB)", SettingKind::Color, 3, 0, 0, 0}
        .Mirrors(L"liquid.bodyTintCustomColor"),
    SettingField{L"ui.glassLightAngle", L"Light angle (degrees)", SettingKind::Number, 3, -60, -180, 180}
        .Mirrors(L"liquid.lightAngle").Opens(L"Specular highlight"),
    SettingField{L"ui.glassRimOpacity", L"Specular opacity (%)", SettingKind::Number, 3, 40, 0, 100}
        .Mirrors(L"liquid.rimOpacity"),
    SettingField{L"ui.glassRimSaturation", L"Specular saturation (%)", SettingKind::Number, 3, 400, 0, 1000}
        .Mirrors(L"liquid.rimSaturation"),
    SettingField{L"ui.glassAsymmetricRim", L"Asymmetric rim", SettingKind::Toggle, 3, 1}
        .Mirrors(L"liquid.asymmetricRim"),
    SettingField{L"ui.glassRimBounce", L"Opposite rim (%)", SettingKind::Number, 3, 35, 0, 100}
        .Mirrors(L"liquid.rimBounce"),
    SettingField{L"ui.glassFresnelEnabled", L"Grazing Fresnel", SettingKind::Toggle, 3, 1}
        .Mirrors(L"liquid.fresnelEnabled"),
    SettingField{L"ui.glassFresnel", L"Fresnel strength (%)", SettingKind::Number, 3, 25, 0, 100}
        .Mirrors(L"liquid.fresnel"),
};
constexpr SettingNeed kLiquidPageNeeds[]{{L"theme", {L"liquid"}}};
SettingField const& SettingDefinition(PCWSTR key) {
    for (auto const& field : kSettingFields)
        if (std::wstring_view(field.key) == key) return field;
    throw std::logic_error("Unknown setting");
}
consteval size_t FieldIndex(std::wstring_view key) {
    for (size_t i = 0; i < std::size(kSettingFields); ++i)
        if (key == kSettingFields[i].key) return i;
    throw std::logic_error("Unknown setting");
}
consteval std::array<size_t, std::size(kSettingFields)> UiMirrors() {
    std::array<size_t, std::size(kSettingFields)> mirrors{};
    mirrors.fill(mirrors.size());
    for (size_t i = 0; i < mirrors.size(); ++i) {
        auto const& field = kSettingFields[i];
        if (!field.mirrorOf) continue;
        size_t mirrored = FieldIndex(field.mirrorOf);
        auto const& liquid = kSettingFields[mirrored];
        if (mirrors[mirrored] != mirrors.size() || liquid.mirrorOf || liquid.kind != field.kind ||
            liquid.displayDivisor != field.displayDivisor || liquid.choices.data() != field.choices.data())
            throw std::logic_error("Bad mirror");
        mirrors[mirrored] = i;
    }
    return mirrors;
}
constexpr auto kUiMirror = UiMirrors();
struct RowNeed { size_t row = 0; unsigned states = 0; };
struct RowRule { RowNeed all[4]; };
consteval RowNeed ResolveNeed(SettingNeed const& need, bool ui) {
    size_t row = FieldIndex(need.key);
    if (ui && (row = kUiMirror[row]) == std::size(kSettingFields)) throw std::logic_error("Need has no UI mirror");
    auto const& field = kSettingFields[row];
    bool choice = field.kind == SettingKind::Choice || field.kind == SettingKind::Segmented;
    if (choice ? !need.values[0] : need.values[0] || field.kind == SettingKind::Color ||
            (field.kind == SettingKind::Number && field.minimum != 0))
        throw std::logic_error("Need does not fit its row's kind");
    unsigned states = choice ? 0 : 2;
    for (PCWSTR value : need.values) {
        if (!value) continue;
        size_t index = 0;
        while (index < field.choices.size() && std::wstring_view(field.choices[index].value) != value) ++index;
        if (index == field.choices.size()) throw std::logic_error("Unknown choice");
        states |= 1u << index;
    }
    return {row, states};
}
consteval std::array<RowRule, std::size(kSettingFields)> RowRules() {
    std::array<RowRule, std::size(kSettingFields)> rules{};
    for (size_t i = 0; i < rules.size(); ++i) {
        auto const& field = kSettingFields[i];
        bool ui = field.mirrorOf != nullptr;
        if (ui && field.needs[0].key) throw std::logic_error("A mirror takes its Liquid row's needs");
        auto const& source = ui ? kSettingFields[FieldIndex(field.mirrorOf)] : field;
        size_t count = 0;
        auto add = [&](SettingNeed const& need, bool mirrored) {
            if (!need.key) return;
            auto resolved = ResolveNeed(need, mirrored);
            if (resolved.row != i) rules[i].all[count++] = resolved;
        };
        if (field.page == 1)
            for (auto const& need : kLiquidPageNeeds) add(need, false);
        for (auto const& need : source.needs) add(need, ui);
    }
    return rules;
}
constexpr auto kRowRules = RowRules();

int LocalInt(settingsjson::JsonObject const& settings, PCWSTR key) {
    if (settings) {
        auto value = settings.GetNamedValue(key, nullptr);
        if (value && value.ValueType() == settingsjson::JsonValueType::Number) {
            auto divisor = SettingDefinition(key).displayDivisor;
            double number = value.GetNumber() * divisor;
            bool integral = divisor == 1 ? std::trunc(number) == number :
                            std::abs(number - std::round(number)) <= 0.000001;
            if (std::isfinite(number) && integral &&
                number >= std::numeric_limits<int>::min() &&
                number <= std::numeric_limits<int>::max())
                return static_cast<int>(std::round(number));
        }
    }
    return SettingDefinition(key).defaultValue;
}
int LocalClamped(settingsjson::JsonObject const& settings, PCWSTR key) {
    auto const& field = SettingDefinition(key);
    return std::clamp(LocalInt(settings, key), field.minimum, field.maximum);
}

bool LocalBool(settingsjson::JsonObject const& settings, PCWSTR key) {
    if (settings) {
        auto value = settings.GetNamedValue(key, nullptr);
        if (value && value.ValueType() == settingsjson::JsonValueType::Boolean)
            return value.GetBoolean();
    }
    return SettingDefinition(key).defaultValue != 0;
}

bool ValidGlassColor(std::wstring_view text) {
    return text.size() == 7 && text[0] == L'#' &&
        text.substr(1).find_first_not_of(L"0123456789abcdefABCDEF") == text.npos;
}

std::wstring LocalString(settingsjson::JsonObject const& settings, PCWSTR key) {
    auto const& field = SettingDefinition(key);
    if (settings) {
        auto value = settings.GetNamedValue(key, nullptr);
        if (value && value.ValueType() == settingsjson::JsonValueType::String) {
            auto text = value.GetString();
            if (field.kind == SettingKind::Color && ValidGlassColor(text))
                return std::wstring(text);
            for (auto const& choice : field.choices)
                if (text == choice.value) return std::wstring(text);
        }
    }
    return field.kind == SettingKind::Color ? L"#FFFFFF" : field.choices[field.defaultValue].value;
}

int LocalChoice(settingsjson::JsonObject const& settings, PCWSTR key) {
    auto const& field = SettingDefinition(key);
    auto value = LocalString(settings, key);
    for (size_t i = 0; i < field.choices.size(); ++i)
        if (value == field.choices[i].value) return static_cast<int>(i);
    return field.defaultValue;
}

enum class DockShape { Island, Edge, EdgeArc };
enum class DockAlignment { Group, Buttons };
enum class DockLayout { Unified, Separate };
struct DockStyle {
    DockShape shape{};
    DockAlignment alignment{};
    DockLayout layout{};
    double trayReduction{};
    double slant{};
    double barGap{kBarGap};
};
DockStyle ReadDockStyle(settingsjson::JsonObject const& values) {
    return {DockShape(LocalChoice(values, L"shape")),
            DockAlignment(LocalChoice(values, L"alignment")),
            DockLayout(LocalChoice(values, L"layout")),
            LocalBool(values, L"smallerTray") ? LocalClamped(values, L"trayReduction") : 0.0,
            90.0 - LocalClamped(values, L"slantAngle"),
            double(LocalClamped(values, L"barDistance"))};
}
DockStyle g_dockStyle;

std::wstring CanonicalTrayId(std::wstring const& text) {
    if (text.empty() || text.size() > 20 ||
        text.find_first_not_of(L"0123456789") != text.npos) return {};
    errno = 0;
    auto value = wcstoull(text.c_str(), nullptr, 10);
    if (errno == ERANGE || !value) return {};
    return std::to_wstring(value);
}

TrayOverrides ReadTrayOverrides(settingsjson::JsonObject const& settings) {
    TrayOverrides result;
    if (!settings) return result;
    for (auto const& pair : settings) {
        auto keyName = pair.Key();
        std::wstring_view name(keyName);
        constexpr std::wstring_view prefix = L"tray.icons.";
        if (!name.starts_with(prefix)) continue;
        auto key = CanonicalTrayId(std::wstring(name.substr(prefix.size())));
        if (key.empty()) continue;
        TrayIconFiles paths;
        auto value = pair.Value();
        if (value.ValueType() == settingsjson::JsonValueType::String) {
            paths.light = paths.dark = value.GetString();
        } else if (value.ValueType() == settingsjson::JsonValueType::Array) {
            auto array = value.GetArray();
            if (array.Size() != 2 || array.GetAt(0).ValueType() != settingsjson::JsonValueType::String ||
                array.GetAt(1).ValueType() != settingsjson::JsonValueType::String) continue;
            paths.light = array.GetStringAt(0);
            paths.dark = array.GetStringAt(1);
        }
        if (!paths.empty()) result[key] = std::move(paths);
    }
    return result;
}

void AddTrayOverrides(settingsjson::JsonObject const& values, TrayOverrides const& overrides) {
    for (auto const& [key, paths] : overrides) {
        if (!paths.Adaptive()) {
            values.Insert(L"tray.icons." + key, settingsjson::JsonValue::CreateStringValue(paths.light));
        } else {
            settingsjson::JsonArray array;
            array.Append(settingsjson::JsonValue::CreateStringValue(paths.light));
            array.Append(settingsjson::JsonValue::CreateStringValue(paths.dark));
            values.Insert(L"tray.icons." + key, array);
        }
    }
}

std::string SettingsDocument(settingsjson::JsonObject const& settings, bool includeUi = true) {
    settingsjson::JsonObject values;
    for (auto const& field : kSettingFields) {
        if (!includeUi && field.page == 3) continue;
        if (field.kind == SettingKind::Number)
            values.Insert(field.key, settingsjson::JsonValue::CreateNumberValue(
                LocalInt(settings, field.key) / field.displayDivisor));
        else if (field.kind == SettingKind::Toggle)
            values.Insert(field.key, settingsjson::JsonValue::CreateBooleanValue(LocalBool(settings, field.key)));
        else
            values.Insert(field.key, settingsjson::JsonValue::CreateStringValue(LocalString(settings, field.key)));
    }
    std::string document =
        "# Settings for Windows 11 Better Ultrawide Taskbar.\n"
        "# The settings editor saves and applies changes. Missing values use built-in defaults.\n"
        "schemaVersion = 1\n";
    for (auto group : {"", "button", "highlight", "liquid", "tray", "adaptive", "ui"}) {
        if (!includeUi && std::string_view(group) == "ui") continue;
        std::string prefix = *group ? std::string(group) + "." : "";
        document += "\n[settings" + (*group ? std::string(".") + group : "") + "]\n";
        for (auto const& pair : values) {
            auto key = winrt::to_string(pair.Key());
            if (prefix.empty() ? key.find('.') != key.npos : !key.starts_with(prefix)) continue;
            document += key.substr(prefix.size()) + " = " +
                        winrt::to_string(pair.Value().Stringify()) + "\n";
        }
    }
    auto overrides = ReadTrayOverrides(settings);
    if (!overrides.empty()) {
        document += "\n[settings.tray.icons]\n";
        settingsjson::JsonObject paths;
        AddTrayOverrides(paths, overrides);
        for (auto const& [key, files] : overrides)
            document += winrt::to_string(settingsjson::JsonValue::CreateStringValue(key).Stringify()) +
                " = " + winrt::to_string(paths.GetNamedValue(L"tray.icons." + key).Stringify()) + "\n";
    }
    return document;
}

bool WriteLocalFile(std::wstring const& path, std::string const& seed, bool replace, size_t limit = 65536) {
    if (path.empty() || seed.empty() || seed.size() > limit) return false;
    auto target = std::filesystem::path(path);
    std::error_code error;
    if (std::filesystem::exists(target, error)) {
        if (!std::filesystem::is_regular_file(target, error)) return false;
        if (!replace) return true;
    }
    if (error) return false;
    std::filesystem::create_directories(target.parent_path(), error);
    if (error) return false;
    auto temporary = path + L"." + std::to_wstring(GetCurrentProcessId()) + L"." +
                     std::to_wstring(GetTickCount64()) + L".tmp";
    HANDLE file = CreateFileW(temporary.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    DWORD written{};
    bool saved = WriteFile(file, seed.data(), static_cast<DWORD>(seed.size()), &written, nullptr) &&
                 written == seed.size() && FlushFileBuffers(file);
    CloseHandle(file);
    DWORD flags = MOVEFILE_WRITE_THROUGH | (replace ? MOVEFILE_REPLACE_EXISTING : 0);
    if (saved) saved = MoveFileExW(temporary.c_str(), path.c_str(), flags);
    DeleteFileW(temporary.c_str());
    return saved || (!replace && GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES);
}

bool EnsureSettingsFile(std::wstring const& path, std::string const& seed) {
    return WriteLocalFile(path, seed, false);
}

bool OpenSettingsFile() {
    std::wstring arguments = L"\"" + g_settingsPath + L"\"";
    wchar_t systemDirectory[MAX_PATH]{};
    UINT length = GetSystemDirectoryW(systemDirectory, ARRAYSIZE(systemDirectory));
    if (!length || length >= ARRAYSIZE(systemDirectory)) return false;
    std::wstring editor = std::wstring(systemDirectory) + L"\\notepad.exe";
    auto result = ShellExecuteW(nullptr, L"open", editor.c_str(), arguments.c_str(),
                               nullptr, SW_SHOWNORMAL);
    return reinterpret_cast<INT_PTR>(result) > 32;
}

struct IconPixels {
    UINT width{}, height{};
    std::vector<uint32_t> pixels;
};

IconPixels ReadIconPixels(IWICImagingFactory* factory, IWICBitmapSource* source) {
    UINT width{}, height{};
    winrt::check_hresult(source->GetSize(&width, &height));
    if (!width || !height || width > 8192 || height > 8192 ||
        uint64_t(width) * height > 16 * 1024 * 1024)
        throw winrt::hresult_invalid_argument(L"Choose an image no larger than 16 megapixels.");
    double scale = std::min(1.0, 128.0 / std::max(width, height));
    IconPixels result;
    result.width = std::max(1u, static_cast<UINT>(std::lround(width * scale)));
    result.height = std::max(1u, static_cast<UINT>(std::lround(height * scale)));
    winrt::com_ptr<IWICBitmapScaler> scaled;
    winrt::check_hresult(factory->CreateBitmapScaler(scaled.put()));
    winrt::check_hresult(scaled->Initialize(source, result.width, result.height, WICBitmapInterpolationModeFant));
    winrt::com_ptr<IWICFormatConverter> converted;
    winrt::check_hresult(factory->CreateFormatConverter(converted.put()));
    winrt::check_hresult(converted->Initialize(scaled.get(), GUID_WICPixelFormat32bppPBGRA,
        WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom));
    result.pixels.resize(size_t(result.width) * result.height);
    winrt::check_hresult(converted->CopyPixels(nullptr, result.width * 4,
        static_cast<UINT>(result.pixels.size() * 4), reinterpret_cast<BYTE*>(result.pixels.data())));
    return result;
}

IconPixels LoadTrayImage(std::wstring const& path) {
    auto file = std::filesystem::path(path);
    if (!file.is_absolute() || file.root_name().native().size() != 2)
        throw winrt::hresult_invalid_argument(L"Choose a local image file.");
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::check_hresult(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        __uuidof(IWICImagingFactory), factory.put_void()));
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::check_hresult(factory->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ,
        WICDecodeMetadataCacheOnDemand, decoder.put()));
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    winrt::check_hresult(decoder->GetFrame(0, frame.put()));
    return ReadIconPixels(factory.get(), frame.get());
}

uint32_t GrayscalePixel(uint32_t pixel) {
    UINT gray = (54 * ((pixel >> 16) & 255) + 183 * ((pixel >> 8) & 255) + 19 * (pixel & 255) + 128) >> 8;
    return (pixel & 0xFF000000u) | gray * 0x010101u;
}

Media::Imaging::WriteableBitmap IconBitmap(IconPixels const& image, bool grayscale = false) {
    if (image.pixels.empty()) return nullptr;
    Media::Imaging::WriteableBitmap bitmap(image.width, image.height);
    BYTE* bytes{};
    winrt::check_hresult(bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>()->Buffer(&bytes));
    if (grayscale) {
        auto target = reinterpret_cast<uint32_t*>(bytes);
        std::transform(image.pixels.begin(), image.pixels.end(), target, GrayscalePixel);
    } else {
        memcpy(bytes, image.pixels.data(), image.pixels.size() * 4);
    }
    bitmap.Invalidate();
    return bitmap;
}

struct TrayImageAsset {
    Media::LoadedImageSurface surface{nullptr};
    ULONGLONG started = GetTickCount64();
    bool failed{};
    ~TrayImageAsset() { if (surface) surface.Close(); }
    bool Ready() {
        if (surface.DecodedPhysicalSize().Width > 0) return true;
        if (GetTickCount64() - started > 5000) failed = true;
        return false;
    }
};

winrt::com_ptr<IStream> EncodeIconPng(IconPixels const& image) {
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::check_hresult(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        __uuidof(IWICImagingFactory), factory.put_void()));
    winrt::com_ptr<IWICBitmap> bitmap;
    winrt::check_hresult(factory->CreateBitmapFromMemory(image.width, image.height,
        GUID_WICPixelFormat32bppPBGRA, image.width * 4, static_cast<UINT>(image.pixels.size() * 4),
        reinterpret_cast<BYTE*>(const_cast<uint32_t*>(image.pixels.data())), bitmap.put()));
    winrt::com_ptr<IStream> stream;
    winrt::check_hresult(CreateStreamOnHGlobal(nullptr, TRUE, stream.put()));
    winrt::com_ptr<IWICBitmapEncoder> encoder;
    winrt::check_hresult(factory->CreateEncoder(GUID_ContainerFormatPng, nullptr, encoder.put()));
    winrt::check_hresult(encoder->Initialize(stream.get(), WICBitmapEncoderNoCache));
    winrt::com_ptr<IWICBitmapFrameEncode> frame;
    winrt::check_hresult(encoder->CreateNewFrame(frame.put(), nullptr));
    winrt::check_hresult(frame->Initialize(nullptr));
    winrt::check_hresult(frame->SetSize(image.width, image.height));
    auto format = GUID_WICPixelFormat32bppBGRA;
    winrt::check_hresult(frame->SetPixelFormat(&format));
    winrt::check_hresult(frame->WriteSource(bitmap.get(), nullptr));
    winrt::check_hresult(frame->Commit());
    winrt::check_hresult(encoder->Commit());
    winrt::check_hresult(stream->Seek({}, STREAM_SEEK_SET, nullptr));
    return stream;
}

std::shared_ptr<TrayImageAsset> LoadTraySurface(IconPixels const& image) {
    auto stream = EncodeIconPng(image);
    winrt::Windows::Storage::Streams::IRandomAccessStream random{nullptr};
    winrt::check_hresult(CreateRandomAccessStreamOverStream(stream.get(), BSOS_DEFAULT,
        winrt::guid_of<decltype(random)>(), winrt::put_abi(random)));
    auto asset = std::make_shared<TrayImageAsset>();
    asset->surface = Media::LoadedImageSurface::StartLoadFromStream(random);
    return asset;
}

constexpr size_t kCatalogLimit = 8 * 1024 * 1024;
constexpr size_t kIconDownloadLimit = 4 * 1024 * 1024;
constexpr size_t kSimpleIconsLimit = 256 * 1024;
struct CatalogIconEntry {
    std::wstring title, slug, search, source;
    std::array<std::wstring, 3> urls;
    std::string brandColor;
    bool FollowsTextColor() const {
        return source == L"simpleicons" ||
            (urls[1].empty() ? urls[0] : urls[1]) !=
            (urls[2].empty() ? urls[0] : urls[2]);
    }
};

bool CatalogIconSlug(std::wstring_view slug) {
    return !slug.empty() && slug.size() <= 100 &&
        slug.find_first_not_of(L"abcdefghijklmnopqrstuvwxyz0123456789_-") == slug.npos &&
        slug.front() != '-' && slug.front() != '_';
}

std::wstring CatalogSearchText(std::wstring value) {
    if (!value.empty()) CharLowerBuffW(value.data(), static_cast<DWORD>(value.size()));
    return value;
}

PCWSTR CatalogSourceName(std::wstring_view source) {
    if (source == L"native") return L"Dashboard Icons";
    if (source == L"selfhst") return L"selfh.st";
    if (source == L"lobehub") return L"LobeHub";
    if (source == L"simpleicons") return L"Simple Icons";
    return L"";
}

bool AllowedCatalogUrl(std::wstring_view url) {
    if (url == L"https://dashboardicons.com/api/icons/search" ||
        url == L"https://raw.githubusercontent.com/homarr-labs/dashboard-icons/main/metadata.json") return true;
    constexpr std::wstring_view prefixes[]{
        L"https://raw.githubusercontent.com/homarr-labs/dashboard-icons/main/png/",
        L"https://cdn.jsdelivr.net/gh/selfhst/icons/png/",
        L"https://cdn.jsdelivr.net/npm/@lobehub/icons-static-png@latest/light/",
        L"https://cdn.jsdelivr.net/npm/@lobehub/icons-static-png@latest/dark/",
        L"https://raw.githubusercontent.com/simple-icons/simple-icons/develop/icons/"};
    for (auto prefix : prefixes) {
        if (!url.starts_with(prefix)) continue;
        auto file = url.substr(prefix.size());
        auto extension = prefix.ends_with(L"/icons/") ? L".svg" : L".png";
        return file.ends_with(extension) && CatalogIconSlug(file.substr(0, file.size() - 4));
    }
    return false;
}

std::vector<CatalogIconEntry> ParseDashboardCatalog(std::string_view text, std::string_view metadata) {
    if (text.size() > kCatalogLimit || metadata.size() > kCatalogLimit)
        throw std::runtime_error("Icon catalog is too large");
    auto catalog = settingsjson::JsonArray::Parse(winrt::to_hstring(text));
    auto native = settingsjson::JsonObject::Parse(winrt::to_hstring(metadata));
    if (catalog.Size() > 20000) throw std::runtime_error("Icon catalog is too large");
    std::vector<CatalogIconEntry> entries;
    std::set<std::wstring> ids;
    auto png = [](std::wstring const& slug) {
        return CatalogIconSlug(slug)
            ? L"https://raw.githubusercontent.com/homarr-labs/dashboard-icons/main/png/" + slug + L".png"
            : std::wstring{};
    };
    auto append = [&](CatalogIconEntry entry) {
        if (!AllowedCatalogUrl(entry.urls[0]) || !ids.insert(entry.source + L"/" + entry.slug).second) return;
        for (size_t i = 1; i < 3; ++i)
            if (!AllowedCatalogUrl(entry.urls[i])) entry.urls[i].clear();
        entries.push_back(std::move(entry));
    };
    for (auto const& value : catalog) {
        try {
            auto item = value.GetObject();
            CatalogIconEntry entry;
            entry.title = item.GetNamedString(L"name");
            entry.slug = item.GetNamedString(L"slug");
            entry.source = item.GetNamedString(L"source");
            if (!CatalogIconSlug(entry.slug) || entry.title.empty() || entry.title.size() > 200 ||
                !*CatalogSourceName(entry.source)) continue;
            entry.search = entry.title + L" " + entry.slug + L" " + CatalogSourceName(entry.source);
            for (auto const& alias : item.GetNamedObject(L"data").GetNamedArray(L"aliases", settingsjson::JsonArray()))
                if (alias.ValueType() == settingsjson::JsonValueType::String && alias.GetString().size() < 200)
                    entry.search += L" " + std::wstring(alias.GetString());
            entry.search = CatalogSearchText(entry.search);
            if (entry.source == L"native") {
                entry.urls[0] = png(entry.slug);
                auto info = native.GetNamedObject(entry.slug, settingsjson::JsonObject());
                auto colors = info.GetNamedObject(L"colors", settingsjson::JsonObject());
                entry.urls[1] = png(std::wstring(colors.GetNamedString(L"light", L"")));
                entry.urls[2] = png(std::wstring(colors.GetNamedString(L"dark", L"")));
                append(entry);
                auto wordmark = info.GetNamedObject(L"wordmark", settingsjson::JsonObject());
                if (wordmark.Size()) {
                    entry.title += L" · Wordmark";
                    entry.slug += L"-wordmark";
                    entry.search += L" wordmark";
                    entry.urls[1] = png(std::wstring(wordmark.GetNamedString(L"light", L"")));
                    entry.urls[2] = png(std::wstring(wordmark.GetNamedString(L"dark", L"")));
                    entry.urls[0] = entry.urls[1].empty() ? entry.urls[2] : entry.urls[1];
                    append(std::move(entry));
                }
            } else if (entry.source == L"simpleicons") {
                auto hex = winrt::to_string(item.GetNamedObject(L"external").GetNamedString(L"brand_color", L"000000"));
                entry.brandColor = hex.size() == 6 && hex.find_first_not_of("0123456789ABCDEFabcdef") == hex.npos ? hex : "000000";
                entry.urls.fill(L"https://raw.githubusercontent.com/simple-icons/simple-icons/develop/icons/" + entry.slug + L".svg");
                append(std::move(entry));
            } else {
                auto templates = item.GetNamedObject(L"external").GetNamedObject(L"url_templates");
                for (size_t i = 0; i < 3; ++i) {
                    PCWSTR key = i == 0 ? L"png" :
                        ((i == 1) == (entry.source == L"selfhst") ? L"png_light" : L"png_dark");
                    std::wstring url(templates.GetNamedString(key, L""));
                    size_t at{};
                    while ((at = url.find(L"{slug}")) != url.npos) url.replace(at, 6, entry.slug);
                    entry.urls[i] = std::move(url);
                }
                append(std::move(entry));
            }
        } catch (winrt::hresult_error const&) {}
    }
    if (entries.empty()) throw std::runtime_error("Invalid Dashboard Icons catalog");
    std::stable_sort(entries.begin(), entries.end(), [](auto const& a, auto const& b) {
        return CatalogSearchText(a.title) < CatalogSearchText(b.title);
    });
    return entries;
}

std::string SimpleSvgPath(std::string_view svg) {
    if (svg.size() > kSimpleIconsLimit || svg.find("viewBox=\"0 0 24 24\"") == svg.npos)
        throw std::runtime_error("Unsupported Simple Icons SVG");
    auto path = svg.find("<path ");
    if (path == svg.npos || svg.find("<path ", path + 1) != svg.npos)
        throw std::runtime_error("Expected one icon path");
    auto endTag = svg.find('>', path);
    auto begin = svg.find(" d=\"", path);
    if (begin == svg.npos || endTag == svg.npos || begin > endTag)
        throw std::runtime_error("Missing icon path data");
    begin += 4;
    auto end = svg.find('"', begin);
    if (end == svg.npos || end > endTag) throw std::runtime_error("Invalid icon path data");
    auto data = svg.substr(begin, end - begin);
    if (data.empty() || data.find_first_not_of("MmZzLlHhVvCcSsQqTtAaEe0123456789+-. ,\t\r\n") != data.npos)
        throw std::runtime_error("Invalid icon path commands");
    return std::string(data);
}

IconPixels RenderSimpleIcon(std::string_view path, std::string_view hex) {
    if (hex.size() != 6 || hex.find_first_not_of("0123456789ABCDEFabcdef") != hex.npos)
        throw std::runtime_error("Invalid icon color");
    std::string svg = "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 24 24\">"
        "<path fill=\"#" + std::string(hex) + "\" d=\"" + std::string(path) + "\"/></svg>";
    winrt::com_ptr<ID3D11Device> device;
    HRESULT created = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, device.put(), nullptr, nullptr);
    if (FAILED(created))
        winrt::check_hresult(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_WARP, nullptr,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0, D3D11_SDK_VERSION, device.put(), nullptr, nullptr));
    winrt::com_ptr<ID2D1Factory1> factory;
    winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,
        __uuidof(ID2D1Factory1), nullptr, factory.put_void()));
    winrt::com_ptr<ID2D1Device> drawingDevice;
    winrt::check_hresult(factory->CreateDevice(device.as<IDXGIDevice>().get(), drawingDevice.put()));
    winrt::com_ptr<ID2D1DeviceContext> base;
    winrt::check_hresult(drawingDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, base.put()));
    auto context = base.as<ID2D1DeviceContext5>();
    D2D1_BITMAP_PROPERTIES1 properties{};
    properties.pixelFormat = {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED};
    properties.dpiX = properties.dpiY = 96;
    properties.bitmapOptions = D2D1_BITMAP_OPTIONS_TARGET;
    winrt::com_ptr<ID2D1Bitmap1> target;
    winrt::check_hresult(context->CreateBitmap({128, 128}, nullptr, 0, &properties, target.put()));
    winrt::com_ptr<IStream> stream;
    winrt::check_hresult(CreateStreamOnHGlobal(nullptr, TRUE, stream.put()));
    ULONG written{};
    winrt::check_hresult(stream->Write(svg.data(), static_cast<ULONG>(svg.size()), &written));
    if (written != svg.size()) throw winrt::hresult_error(E_FAIL);
    winrt::check_hresult(stream->Seek({}, STREAM_SEEK_SET, nullptr));
    winrt::com_ptr<ID2D1SvgDocument> document;
    winrt::check_hresult(context->CreateSvgDocument(stream.get(), {24, 24}, document.put()));
    context->SetTarget(target.get());
    D2D1_MATRIX_3X2_F transform{};
    transform._11 = transform._22 = 128.0f / 24;
    context->SetTransform(transform);
    context->BeginDraw();
    context->Clear({0, 0, 0, 0});
    context->DrawSvgDocument(document.get());
    winrt::check_hresult(context->EndDraw());
    context->SetTarget(nullptr);
    properties.bitmapOptions = D2D1_BITMAP_OPTIONS_CPU_READ | D2D1_BITMAP_OPTIONS_CANNOT_DRAW;
    winrt::com_ptr<ID2D1Bitmap1> staging;
    winrt::check_hresult(context->CreateBitmap({128, 128}, nullptr, 0, &properties, staging.put()));
    winrt::check_hresult(staging->CopyFromBitmap(nullptr, target.get(), nullptr));
    D2D1_MAPPED_RECT mapped{};
    winrt::check_hresult(staging->Map(D2D1_MAP_OPTIONS_READ, &mapped));
    IconPixels result{128, 128, std::vector<uint32_t>(128 * 128)};
    for (UINT y = 0; y < 128; ++y)
        memcpy(result.pixels.data() + y * 128, mapped.bits + y * mapped.pitch, 128 * 4);
    winrt::check_hresult(staging->Unmap());
    return result;
}

struct CatalogIconJob {
    HWND window{};
    UINT_PTR generation{};
    std::wstring directory;
    CatalogIconEntry entry;
    bool previewLight = true;
    HANDLE thread{};
    std::atomic<HINTERNET> request{};
    std::atomic<bool> cancel{}, done{};
    std::vector<CatalogIconEntry> entries;
    IconPixels pixels;
    TrayIconFiles files;
    std::wstring error;
    size_t tileIndex = SIZE_MAX;
};

std::string DownloadCatalogFile(CatalogIconJob& job, std::wstring const& url, size_t limit) {
    if (!AllowedCatalogUrl(url)) throw std::runtime_error("Unsupported icon URL");
    struct InternetHandle {
        HINTERNET value{};
        ~InternetHandle() { if (value) WinHttpCloseHandle(value); }
    };
    InternetHandle session{WinHttpOpen(L"Windhawk-Ultrawide-Settings", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                                      WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0)};
    if (!session.value) winrt::throw_last_error();
    WinHttpSetTimeouts(session.value, 3000, 5000, 5000, 5000);
    auto slash = url.find(L'/', 8);
    auto host = url.substr(8, slash - 8);
    InternetHandle connection{WinHttpConnect(session.value, host.c_str(), INTERNET_DEFAULT_HTTPS_PORT, 0)};
    if (!connection.value) winrt::throw_last_error();
    auto path = url.substr(slash);
    HINTERNET request = WinHttpOpenRequest(connection.value, L"GET", path.c_str(), nullptr,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (!request) winrt::throw_last_error();
    job.request = request;
    struct CloseRequest {
        CatalogIconJob& job;
        ~CloseRequest() { if (auto request = job.request.exchange(nullptr)) WinHttpCloseHandle(request); }
    } close{job};
    if (job.cancel) throw std::runtime_error("Cancelled");
    DWORD redirects = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    DWORD credentials = WINHTTP_AUTOLOGON_SECURITY_LEVEL_HIGH;
    if (!WinHttpSetOption(request, WINHTTP_OPTION_REDIRECT_POLICY, &redirects, sizeof(redirects)) ||
        !WinHttpSetOption(request, WINHTTP_OPTION_AUTOLOGON_POLICY, &credentials, sizeof(credentials)) ||
        !WinHttpSendRequest(request, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) ||
        !WinHttpReceiveResponse(request, nullptr))
        winrt::throw_last_error();
    DWORD status{}, size = sizeof(status);
    if (!WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX) || status != 200)
        throw std::runtime_error("Dashboard Icons download failed");
    std::string result;
    char chunk[8192];
    DWORD read{};
    do {
        if (job.cancel) throw std::runtime_error("Cancelled");
        if (!WinHttpReadData(request, chunk, sizeof(chunk), &read)) winrt::throw_last_error();
        if (result.size() + read > limit) throw std::runtime_error("Icon response too large");
        result.append(chunk, read);
    } while (read);
    return result;
}

IconPixels DecodeCatalogPng(std::string const& data) {
    if (!data.starts_with("\x89PNG\r\n\x1a\n") || data.size() > kIconDownloadLimit)
        throw std::runtime_error("Expected an icon PNG");
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::check_hresult(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        __uuidof(IWICImagingFactory), factory.put_void()));
    winrt::com_ptr<IWICStream> stream;
    winrt::check_hresult(factory->CreateStream(stream.put()));
    winrt::check_hresult(stream->InitializeFromMemory(
        reinterpret_cast<BYTE*>(const_cast<char*>(data.data())), static_cast<DWORD>(data.size())));
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::check_hresult(factory->CreateDecoderFromStream(stream.get(), nullptr, WICDecodeMetadataCacheOnDemand, decoder.put()));
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    winrt::check_hresult(decoder->GetFrame(0, frame.put()));
    return ReadIconPixels(factory.get(), frame.get());
}

std::wstring LoadCatalogVariant(CatalogIconJob& job, size_t variant, IconPixels& pixels) {
    auto const& entry = job.entry;
    if (entry.urls[variant].empty()) variant = 0;
    auto file = (std::filesystem::path(job.directory) /
        (entry.source + L"-" + entry.slug + L"-" + std::to_wstring(variant) + L".png")).wstring();
    try { pixels = LoadTrayImage(file); } catch (...) {}
    if (!pixels.pixels.empty()) return file;
    auto data = DownloadCatalogFile(job, entry.urls[variant],
        entry.source == L"simpleicons" ? kSimpleIconsLimit : kIconDownloadLimit);
    if (entry.source == L"simpleicons") {
        pixels = RenderSimpleIcon(SimpleSvgPath(data), variant == 1 ? "FFFFFF" :
            variant == 2 ? "000000" : entry.brandColor);
        auto stream = EncodeIconPng(pixels);
        STATSTG info{};
        winrt::check_hresult(stream->Stat(&info, STATFLAG_NONAME));
        if (info.cbSize.QuadPart > kIconDownloadLimit) throw std::runtime_error("Icon PNG too large");
        data.resize(static_cast<size_t>(info.cbSize.QuadPart));
        ULONG read{};
        winrt::check_hresult(stream->Read(data.data(), static_cast<ULONG>(data.size()), &read));
        if (read != data.size()) throw std::runtime_error("Incomplete icon PNG");
    } else {
        pixels = DecodeCatalogPng(data);
    }
    if (job.cancel) throw std::runtime_error("Cancelled");
    if (!WriteLocalFile(file, data, true, kIconDownloadLimit))
        throw std::runtime_error("Cannot cache icon image");
    return file;
}

DWORD WINAPI CatalogIconWorker(void* raw) {
    auto& job = *static_cast<CatalogIconJob*>(raw);
    HRESULT apartment = RoInitialize(RO_INIT_MULTITHREADED);
    try {
        winrt::check_hresult(apartment);
        auto directory = std::filesystem::path(job.directory);
        if (job.entry.slug.empty()) {
            auto path = (directory / L"catalog.json").wstring();
            auto metadataPath = (directory / L"metadata.json").wstring();
            try {
                auto text = ReadLocalFile(path, kCatalogLimit);
                auto metadata = ReadLocalFile(metadataPath, kCatalogLimit);
                if (text && metadata) job.entries = ParseDashboardCatalog(*text, *metadata);
            }
            catch (...) {}
            if (job.entries.empty()) {
                auto text = DownloadCatalogFile(job, L"https://dashboardicons.com/api/icons/search", kCatalogLimit);
                auto metadata = DownloadCatalogFile(job,
                    L"https://raw.githubusercontent.com/homarr-labs/dashboard-icons/main/metadata.json", kCatalogLimit);
                job.entries = ParseDashboardCatalog(text, metadata);
                if (!WriteLocalFile(path, text, true, kCatalogLimit) ||
                    !WriteLocalFile(metadataPath, metadata, true, kCatalogLimit))
                    throw std::runtime_error("Cannot cache the Dashboard Icons catalog");
            }
        } else {
            if (!CatalogIconSlug(job.entry.slug) || !*CatalogSourceName(job.entry.source))
                throw std::runtime_error("Invalid icon selection");
            if (job.entry.FollowsTextColor()) {
                IconPixels light, dark;
                job.files.light = LoadCatalogVariant(job, 1, light);
                job.files.dark = LoadCatalogVariant(job, 2, dark);
                job.pixels = job.previewLight ? std::move(light) : std::move(dark);
            } else {
                auto path = LoadCatalogVariant(job, 0, job.pixels);
                job.files = {path, path};
            }
        }
    } catch (winrt::hresult_error const& error) {
        job.error = L"Could not load Dashboard Icons. " + std::wstring(error.message());
    } catch (std::exception const& error) {
        job.error = L"Could not load Dashboard Icons. " + std::wstring(winrt::to_hstring(error.what()));
    } catch (...) {
        job.error = L"Could not load Dashboard Icons.";
    }
    if (SUCCEEDED(apartment)) RoUninitialize();
    job.done = true;
    PostMessageW(job.window, kCatalogIconsMessage, job.generation, 0);
    return 0;
}

double PixelLuminance(uint32_t pixel);
winrt::Windows::UI::Color ForegroundColor(bool light);
struct CatalogIconTile {
    Controls::Image image{nullptr};
    Controls::Border background{nullptr}, badge{nullptr};
    Controls::TextBlock loading{nullptr}, source{nullptr};
    TrayIconFiles files;
    bool started{}, failed{};
};

struct CatalogIconPicker {
    Controls::Grid panel{nullptr};
    Controls::TextBox search{nullptr};
    Controls::GridView results{nullptr};
    Controls::Image preview{nullptr};
    Controls::Border previewBackground{nullptr};
    Controls::TextBlock status{nullptr}, selectedName{nullptr};
    Controls::Button retry{nullptr}, use{nullptr}, cancel{nullptr};
    Controls::TextBox::TextChanged_revoker searchChanged;
    Controls::GridView::SelectionChanged_revoker selectionChanged;
    Controls::Button::Click_revoker retryClick;
    Controls::Button::Click_revoker useClick, cancelClick;
    FrameworkElement::Loaded_revoker loaded;
    std::shared_ptr<CatalogIconJob> job;
    std::vector<std::shared_ptr<CatalogIconJob>> thumbnailJobs;
    std::vector<CatalogIconTile> tiles;
    std::vector<CatalogIconEntry> entries;
    std::vector<size_t> filtered;
    std::wstring trayKey, selectedSlug;
    TrayIconFiles selectedFiles;
    UINT_PTR generation{};
    size_t matchCount{};
    bool open{}, filtering{}, searchPending{};
};

void CancelCatalogJob(CatalogIconJob& job) {
    job.cancel = true;
    if (auto request = job.request.exchange(nullptr)) WinHttpCloseHandle(request);
}

void JoinCatalogJob(CatalogIconJob& job) {
    if (job.thread) {
        WaitForSingleObject(job.thread, INFINITE);
        CloseHandle(job.thread);
        job.thread = nullptr;
    }
}

void StopCatalogJob(CatalogIconPicker& picker) {
    if (!picker.job) return;
    auto job = std::move(picker.job);
    CancelCatalogJob(*job);
    JoinCatalogJob(*job);
}

void StopCatalogThumbnails(CatalogIconPicker& picker) {
    for (auto const& job : picker.thumbnailJobs) CancelCatalogJob(*job);
    for (auto const& job : picker.thumbnailJobs) JoinCatalogJob(*job);
    picker.thumbnailJobs.clear();
}

void RetireCatalogThumbnails(CatalogIconPicker& picker) {
    std::erase_if(picker.thumbnailJobs, [](auto const& job) {
        if (job->cancel) return false;
        CancelCatalogJob(*job);
        if (!job->done) return false;
        JoinCatalogJob(*job);
        return true;
    });
}

MIDL_INTERFACE("2FC57384-A068-44D7-A331-30982FCF7177")
TrayEffectInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR, UINT*, DWORD*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT*) = 0;
};
__CRT_UUID_DECL(TrayEffectInterop, 0x2FC57384, 0xA068, 0x44D7, 0xA3,0x31,0x30,0x98,0x2F,0xCF,0x71,0x77)
struct TrayGrayscaleEffect : winrt::implements<TrayGrayscaleEffect,
    winrt::Windows::Graphics::Effects::IGraphicsEffect,
    winrt::Windows::Graphics::Effects::IGraphicsEffectSource, TrayEffectInterop> {
    winrt::hstring name;
    CompositionEffectSourceParameter input{L"Icon"};
    winrt::hstring Name() { return name; }
    void Name(winrt::hstring value) { name = value; }
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        if (!id) return E_POINTER;
        *id = CLSID_D2D1Saturation; return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR, UINT*, DWORD*) noexcept override { return E_INVALIDARG; }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1; return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (index) return E_BOUNDS;
        try { winrt::copy_to_abi(winrt::Windows::Foundation::PropertyValue::CreateSingle(0)
                    .as<winrt::Windows::Foundation::IPropertyValue>(), *value); return S_OK; }
        catch (...) { return winrt::to_hresult(); }
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** value) noexcept override {
        if (!value) return E_POINTER;
        *value = nullptr;
        if (index) return E_BOUNDS;
        winrt::copy_to_abi(input.as<winrt::Windows::Graphics::Effects::IGraphicsEffectSource>(), *value); return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        if (!count) return E_POINTER;
        *count = 1; return S_OK;
    }
};

CompositionBrush TrayBrush(Compositor const& compositor, CompositionBrush const& source, bool grayscale) {
    if (!grayscale) return source;
    auto effect = winrt::make<TrayGrayscaleEffect>();
    auto brush = compositor.CreateEffectFactory(effect).CreateBrush();
    brush.SetSourceParameter(L"Icon", source);
    return brush;
}

struct TrayCatalogItem {
    std::wstring key, label;
    IconPixels original;
    bool overflow{};
};
std::mutex g_trayCatalogMutex;
std::vector<TrayCatalogItem> g_trayCatalog;
bool g_trayCatalogAvailable{};

struct TrayEditorRow {
    Controls::Button choose{nullptr}, reset{nullptr};
    Controls::MenuFlyoutItem local{nullptr}, simple{nullptr};
    Controls::MenuFlyoutItem::Click_revoker localClick, simpleClick;
    Controls::Button::Click_revoker resetClick;
};

constexpr int kEditorSave = 7101, kEditorReload = 7102, kEditorOpenFile = 7103,
              kEditorRefreshPreview = 7104;
constexpr PCWSTR kEditorClass = L"Windhawk.UltrawideSettings." WH_MOD_ID;
constexpr PCWSTR kEditorFrameProperty = L"Windhawk.UltrawideSettings.Frame";
constexpr int kEditorCaptionHeight = 48, kEditorCaptionButtonWidth = 46;
constexpr winrt::Windows::UI::Color kBodyFill[2]{{255, 243, 243, 243}, {255, 32, 32, 32}},
                                    kBodyText[2]{{255, 20, 20, 20}, {255, 245, 245, 245}};
std::mutex g_editorMutex;
HANDLE g_editorThread{};
std::atomic<HWND> g_editorWindow{};
std::atomic<bool> g_editorCancel{};

struct GlassMotion {
    float from{}, target{}, progress = 1;
    bool Step(float milliseconds, float duration) {
        if (progress >= 1) return false;
        progress = std::min(1.0f, progress + milliseconds / duration);
        return true;
    }
    void Retarget(float value) { if (value == target) return; from = Eased(); target = value; progress = 0; }
    float Eased() const { float rest = 1 - progress; return std::lerp(from, target, 1 - rest * rest * rest); }
    float Velocity() const {
        if (progress <= 0 || progress >= 1) return 0;
        float rest = 1 - progress;
        return (target - from) * 6.75f * progress * rest * rest;
    }
};
constexpr float kPressInMs = 100, kPressOutMs = 200, kFocusInMs = 120, kFocusOutMs = 200,
                kKnobSlideMs = 200, kNavSlideMs = 280;
struct GlassTargetMotion {
    FrameworkElement element{nullptr};
    GlassMotion motion;
};
struct EditorControl {
    Controls::Control input{nullptr};
    Controls::Slider slider{nullptr};
    Controls::Grid row{nullptr};
    Controls::Border card{nullptr};
    Controls::TextBlock error{nullptr};
    Controls::TextBlock sectionTitle{nullptr};
    Controls::Primitives::ToggleButton disclosure{nullptr};
    Controls::StackPanel disclosureBody{nullptr};
    FrameworkElement lensPart{nullptr}, offPill{nullptr}, knobPart{nullptr},
                     trackPart{nullptr}, fillPart{nullptr};
    Controls::Primitives::Popup dropDown{nullptr};
    GlassMotion knob;
    winrt::Windows::Foundation::Rect segmentFrom{}, segmentCard{};
    std::wstring help, lastValidColor;
    Controls::TextBlock helpLine{nullptr};
    Media::Brush helpBrush{nullptr};
    Controls::Border swatch{nullptr};
    Controls::Primitives::Selector::SelectionChanged_revoker selection;
    Controls::ToggleSwitch::Toggled_revoker toggled;
    Controls::TextBox::TextChanging_revoker textChanged;
    Controls::Slider::ValueChanged_revoker valueChanged;
};
struct EditorSection {
    int page{};
    Controls::Primitives::ToggleButton header{nullptr};
    Controls::StackPanel body{nullptr};
    std::wstring title;
    Controls::Primitives::ToggleButton::Checked_revoker checked;
    Controls::Primitives::ToggleButton::Unchecked_revoker unchecked;
};
struct LiquidRenderer;
struct GlassPointerBinding {
    UIElement source{nullptr};
    winrt::Windows::Foundation::IInspectable handler{nullptr}, exited{nullptr}, cancelled{nullptr};
    GlassPointerBinding(UIElement const& source, FrameworkElement const& reference,
                        std::shared_ptr<LiquidRenderer> const& renderer);
    ~GlassPointerBinding() {
        if (source && handler) {
            try {
                source.RemoveHandler(UIElement::PointerMovedEvent(), handler);
                source.RemoveHandler(UIElement::PointerExitedEvent(), exited);
                source.RemoveHandler(UIElement::PointerCanceledEvent(), cancelled);
            } catch (...) {}
        }
    }
};
struct DockPointerBinding {
    UIElement source{nullptr};
    winrt::Windows::Foundation::IInspectable moved{nullptr}, exited{nullptr};
    DockPointerBinding(UIElement const& source, HWND taskbar);
    ~DockPointerBinding() {
        if (source && moved) {
            try {
                source.RemoveHandler(UIElement::PointerMovedEvent(), moved);
                source.RemoveHandler(UIElement::PointerEnteredEvent(), moved);
                source.RemoveHandler(UIElement::PointerExitedEvent(), exited);
                source.RemoveHandler(UIElement::PointerCanceledEvent(), exited);
            } catch (...) {}
        }
    }
};
struct TaskbarPreviewMetrics {
    double frameHeight = 48, dockHeight = 40;
    double iconWidth = 24, iconHeight = 24, iconMin = 24, iconMax = 24;
    UINT dpi = 96;
    bool frameMeasured{}, iconMeasured{};
};
std::mutex g_previewMetricsMutex;
TaskbarPreviewMetrics g_previewMetrics;
struct AdaptiveTone {
    struct Sample { ULONGLONG at; double luminance; };
    std::vector<Sample> samples;
    double average{};
    bool light{}, ready{};

    bool Feed(double luminance, ULONGLONG now, ULONGLONG windowMs) {
        constexpr double pivot = 0.179;
        constexpr double hysteresis = 0.02;
        double mean = Add(luminance, now, windowMs);
        bool next = !ready ? mean < pivot
                    : light ? mean < pivot + hysteresis : mean < pivot - hysteresis;
        if (ready && next == light) return false;
        light = next;
        ready = true;
        return true;
    }

    double Add(double luminance, ULONGLONG now, ULONGLONG windowMs) {
        if (!samples.empty() && now <= samples.back().at) return average;
        if (!windowMs || samples.empty() || now - samples.back().at >= windowMs) {
            samples.assign(1, {now, luminance});
            return average = luminance;
        }
        ULONGLONG start = now > windowMs ? now - windowMs : 0;
        while (samples.size() > 1 && samples[1].at <= start)
            samples.erase(samples.begin());
        samples.push_back({now, luminance});
        start = std::max(start, samples.front().at);
        double total{};
        for (size_t i = 1; i < samples.size(); ++i) {
            auto const& previous = samples[i - 1];
            total += previous.luminance *
                (samples[i].at - std::max(start, previous.at));
        }
        return average = total / (now - start);
    }
};
struct DrawnOutline {
    enum class Kind { Hull, Bleed, Path };
    Kind kind{};
    CompositionGeometry geometry{nullptr};
};

struct EditorPreview {
    int width = 640, height = 420;
    double margin = 48;
    double gap = kGap;
    TaskbarPreviewMetrics metrics;
    Controls::Canvas canvas{nullptr};
    Controls::Image backdrop{nullptr};
    Controls::Border material{nullptr};
    Controls::Border trayHighlight{nullptr};
    Controls::Grid liquidHost{nullptr};
    Controls::TextBlock caption{nullptr}, clock{nullptr};
    Controls::TextBlock measurement{nullptr};
    Controls::HyperlinkButton refresh{nullptr};
    Controls::HyperlinkButton::Click_revoker refreshClick;
    Shapes::Path startIcon{nullptr};
    std::vector<Controls::Border> buttons;
    std::vector<Controls::FontIcon> icons;
    std::vector<Controls::Image> appIcons;
    std::vector<uint32_t> pixels;
    std::shared_ptr<LiquidRenderer> renderer;
    std::unique_ptr<GlassPointerBinding> glassPointer;
    DrawnOutline outline;
    bool unavailable{};
    std::array<AdaptiveTone,3> foregroundTones;
    std::future<std::array<double,3>> foregroundSample;
    uint64_t foregroundRevision{},foregroundSampleRevision{};
    bool foregroundDirty{};
};
struct SettingsEditor {
    HWND window{}, child{};
    WNDPROC childProc{};
    int captionPressed{}, captionHovered{};
    std::array<int, 3> captionStates{};
    int captionAppearance = -100;
    std::array<std::optional<int64_t>, 3> captionPressedTokens;
    DWORD captionClickTime{};
    POINT captionClickPoint{};
    std::optional<std::pair<double, double>> dragGrip;
    std::optional<std::pair<int, RECT>> sizeGrip;
    std::optional<std::pair<WPARAM, LPARAM>> laidOutSize;
    bool framePointerOver{};
    UINT dpi{96};
    bool syncing{}, valid{}, dirty{}, navigatingFocus{}, compactLayout{}, rtl{};
    double layoutScale{};
    Hosting::DesktopWindowXamlSource island{nullptr};
    Controls::Grid root{nullptr};
    Controls::UserControl content{nullptr};
    Controls::ListBox navigation{nullptr};
    Controls::ScrollViewer scroll{nullptr};
    Controls::Grid contentLayer{nullptr};
    Controls::Border searchHost{nullptr};
    Controls::TextBox search{nullptr};
    Controls::Button searchClear{nullptr};
    Controls::TextBlock searchEmpty{nullptr};
    Controls::StackPanel trayAppsSection{nullptr};
    Controls::TextBox::TextChanged_revoker searchChanged;
    Controls::Button::Click_revoker searchClearClick;
    UIElement::KeyDown_revoker searchKeyDown;
    UIElement::GotFocus_revoker focusIn;
    UIElement::LostFocus_revoker focusOut;
    std::array<Controls::StackPanel, 4> pages{nullptr, nullptr, nullptr, nullptr};
    Controls::TextBlock status{nullptr};
    Controls::Border shaderStatusBar{nullptr};
    Controls::ProgressRing shaderProgressRing{nullptr};
    Controls::ProgressBar shaderProgressBar{nullptr};
    Controls::TextBlock shaderStatusText{nullptr};
    Controls::Button save{nullptr}, reload{nullptr}, openFile{nullptr};
    Controls::Grid confirmPanel{nullptr};
    UINT confirmMessage{}; WPARAM confirmParam{};
    Controls::Button::Click_revoker confirmDiscard, confirmKeep;
    FrameworkElement::Loaded_revoker confirmLoaded;
    Controls::Button enableLiquid{nullptr};
    Controls::StackPanel liquidFields{nullptr};
    Controls::TextBlock liquidHint{nullptr};
    Controls::TextBlock uiHint{nullptr};
    Controls::Button::Click_revoker enableLiquidClick;
    std::vector<EditorSection> sections;
    Controls::ListBox::SelectionChanged_revoker navigationChanged;
    Controls::ScrollViewer::ViewChanged_revoker surfaceScrolled;
    FrameworkElement::LayoutUpdated_revoker layoutUpdated;
    Controls::Button::Click_revoker saveClick, reloadClick, openFileClick;
    Hosting::DesktopWindowXamlSource::TakeFocusRequested_revoker takeFocus;
    std::array<EditorControl, std::size(kSettingFields)> controls{};
    EditorPreview preview;
    Controls::Grid surface{nullptr}, liquidBackground{nullptr};
    Controls::Grid bodySource{nullptr};
    Controls::Border bodyMaterial{nullptr};
    SpriteVisual bodyBackdrop{nullptr}, bodySample{nullptr};
    CompositionVisualSurface bodySurface{nullptr};
    FrameworkElement header{nullptr};
    RECT headerBounds{};
    Controls::Border sidebar{nullptr}, inspector{nullptr}, footer{nullptr};
    std::array<Controls::Button, 3> captionButtons{nullptr, nullptr, nullptr};
    std::array<Controls::Button::Click_revoker, 3> captionClicks;
    Controls::FontIcon maximizeGlyph{nullptr};
    Media::Brush cardMaterial{nullptr};
    std::shared_ptr<LiquidRenderer> backgroundRenderer;
    std::shared_ptr<LiquidRenderer> desktopRenderer;
    std::array<HWINEVENTHOOK, 2> backdropHooks{};
    std::vector<std::pair<HWND, RECT>> backdropCandidates;
    RECT editorDesktopRect{};
    bool backdropRefreshPending{};
    std::unique_ptr<GlassPointerBinding> glassPointer;
    CompositionRoundedRectangleGeometry backgroundGeometry{nullptr};
    SIZE windowShapeSize{};
    float windowShapeRadius = -1;
    int surfaceAppearance = -1;
    bool updatingSurface{}, glassFailed{};
    std::vector<GlassTargetMotion> presses, focuses;
    FrameworkElement hovered{nullptr};
    std::vector<std::pair<RoutedEvent, winrt::Windows::Foundation::IInspectable>> pressEvents;
    GlassMotion navSlide{1, 1};
    winrt::Windows::Foundation::Rect navFrom{}, navCard{};
    winrt::event_token motionToken{};
    bool motionSubscribed{};
    int surfaceDueFrames{};
    winrt::Windows::Foundation::Point layerOrigin{};
    std::chrono::steady_clock::time_point motionAt{};
    winrt::Windows::UI::ViewManagement::UISettings systemColors;
    winrt::Windows::UI::ViewManagement::UISettings::ColorValuesChanged_revoker colorsChanged;
    winrt::Windows::UI::ViewManagement::UISettings::TextScaleFactorChanged_revoker textScaleChanged;
    winrt::Windows::UI::ViewManagement::UISettings::AdvancedEffectsEnabledChanged_revoker effectsChanged;
    TrayOverrides trayOverrides;
    std::vector<TrayCatalogItem> catalog;
    std::vector<TrayEditorRow> trayRows;
    Controls::StackPanel trayList{nullptr};
    Controls::ToggleSwitch trayEnabled{nullptr};
    Controls::TextBlock trayStatus{nullptr};
    winrt::com_ptr<IFileOpenDialog> filePicker;
    CatalogIconPicker iconPicker;
    std::optional<std::string> originalText;
    std::string originalDocument;
    settingsjson::JsonObject savedValues{nullptr};
};
void CreateEditorPreview(SettingsEditor& editor);
void UpdateEditorPreview(SettingsEditor& editor) noexcept;
void UpdateEditorShaderProgress(SettingsEditor& editor) noexcept;
void UpdateEditorSurface(SettingsEditor& editor, bool updateCards = true) noexcept;
void UpdateEditorPosition(SettingsEditor& editor) noexcept;
void RefreshEditorBackdropSources(SettingsEditor& editor) noexcept;
void EditorSamplerTick(SettingsEditor& editor) noexcept;
void CloseEditorSurface(SettingsEditor& editor);
void CloseEditorPreview(SettingsEditor& editor);
void LayoutEditor(SettingsEditor& editor);
void UpdatePreviewForeground(SettingsEditor& editor);
void ApplyPreviewMetrics(SettingsEditor& editor, TaskbarPreviewMetrics const& metrics);
void UpdateSliderMaxima(SettingsEditor& editor, settingsjson::JsonObject const& saved,
                        settingsjson::JsonObject const& page);
settingsjson::JsonObject EditorPageValues(SettingsEditor const& editor, int page);
void ChooseTrayImage(SettingsEditor& editor, std::wstring const& key);
void OpenCatalogPicker(SettingsEditor& editor, std::wstring const& key);
bool CatalogPreviewLight(SettingsEditor const& editor);
FrameworkElement Child(FrameworkElement parent, const wchar_t* name, bool byClass);

void StopEditorMotion(SettingsEditor& editor) noexcept {
    if (!std::exchange(editor.motionSubscribed, false)) return;
    try { Media::CompositionTarget::Rendering(editor.motionToken); } catch (...) {}
}

void StartEditorMotion(SettingsEditor& editor) noexcept {
    if (editor.motionSubscribed) return;
    try {
        editor.motionAt = std::chrono::steady_clock::now();
        editor.motionToken = Media::CompositionTarget::Rendering([&editor](auto const&, auto const&) {
            try {
                auto now = std::chrono::steady_clock::now();
                BOOL animate = FALSE;
                SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animate, 0);
                float dt = animate ? std::clamp(std::chrono::duration<float, std::milli>(now - editor.motionAt).count(),
                                                0.0f, 50.0f) : INFINITY;
                editor.motionAt = now;
                bool moving = editor.navSlide.Step(dt, kNavSlideMs);
                for (auto& control : editor.controls) moving |= control.knob.Step(dt, kKnobSlideMs);
                for (auto& press : editor.presses)
                    moving |= press.motion.Step(dt, press.motion.target > press.motion.from ? kPressInMs : kPressOutMs);
                for (auto& focus : editor.focuses)
                    moving |= focus.motion.Step(dt, focus.motion.target > focus.motion.from ? kFocusInMs : kFocusOutMs);
                auto hasActive = [](std::vector<GlassTargetMotion> const& list, FrameworkElement const& element) {
                    return std::any_of(list.begin(), list.end(), [&](auto const& entry) {
                        return entry.element == element && (entry.motion.target > 0 || entry.motion.progress < 1);
                    });
                };
                auto prune = [&](std::vector<GlassTargetMotion>& list, std::vector<GlassTargetMotion> const& other) {
                    std::erase_if(list, [&](auto const& entry) {
                        if (entry.motion.target || entry.motion.progress < 1) return false;
                        if (!hasActive(other, entry.element)) {
                            entry.element.ClearValue(UIElement::RenderTransformProperty());
                            entry.element.ClearValue(UIElement::RenderTransformOriginProperty());
                        }
                        return true;
                    });
                };
                prune(editor.presses, editor.focuses);
                prune(editor.focuses, editor.presses);
                bool scrolled = false;
                if (editor.surfaceDueFrames > 0 && !editor.backgroundRenderer) editor.surfaceDueFrames = 0;
                if (editor.surfaceDueFrames > 0) {
                    --editor.surfaceDueFrames;
                    scrolled = editor.contentLayer.TransformToVisual(editor.content).TransformPoint({0, 0}) != editor.layerOrigin;
                }
                if (moving || scrolled) UpdateEditorSurface(editor, false);
                if (!moving && editor.surfaceDueFrames <= 0) StopEditorMotion(editor);
            } catch (...) {
                Wh_Log(L"[UWSET] glass motion failed hr=%08X", winrt::to_hresult().value);
                StopEditorMotion(editor);
            }
        });
        editor.motionSubscribed = true;
    } catch (...) {
        Wh_Log(L"[UWSET] glass motion unavailable hr=%08X", winrt::to_hresult().value);
    }
}

void SetEditorMotionTarget(SettingsEditor& editor, std::vector<GlassTargetMotion>& list,
                           FrameworkElement const& element, bool active) {
    auto entry = std::find_if(list.begin(), list.end(),
                              [&](auto const& item) { return item.element == element; });
    if (entry == list.end()) {
        if (!active) return;
        entry = list.insert(entry, GlassTargetMotion{element, {}});
    }
    entry->motion.Retarget(active);
    StartEditorMotion(editor);
}

void SetEditorPress(SettingsEditor& editor, FrameworkElement const& element, bool pressed) {
    SetEditorMotionTarget(editor, editor.presses, element, pressed);
}

void SetEditorFocus(SettingsEditor& editor, FrameworkElement const& element, bool focused) {
    SetEditorMotionTarget(editor, editor.focuses, element, focused);
}

struct EditorSyncGuard {
    bool& syncing;
    bool previous;
    explicit EditorSyncGuard(SettingsEditor& editor)
        : syncing(editor.syncing), previous(std::exchange(editor.syncing, true)) {}
    ~EditorSyncGuard() { syncing = previous; }
};

template<class Action>
void GuardEditorEvent(PCWSTR tag, Action&& action) noexcept {
    try {
        action();
    } catch (...) {
        Wh_Log(L"[UWSET] %ls failed hr=%08X", tag, winrt::to_hresult().value);
    }
}

void RequestPreviewMetrics(SettingsEditor& editor) {
    auto dispatcher = g_dispatch.load();
    if (dispatcher && PostMessageW(dispatcher, kQueryPreviewMetricsMessage,
            reinterpret_cast<WPARAM>(editor.window),
            reinterpret_cast<LPARAM>(MonitorFromWindow(editor.window, MONITOR_DEFAULTTONEAREST)))) {
        editor.preview.measurement.Text(L"Measuring taskbar…");
    } else {
        ApplyPreviewMetrics(editor, {});
    }
}

int EditorScale(SettingsEditor const& editor, int value) {
    return MulDiv(value, editor.dpi, 96);
}

void EditorStatus(SettingsEditor& editor, PCWSTR message) {
    if (editor.status) editor.status.Text(message);
}

bool EditorNumber(Controls::TextBox const& input, SettingField const& field, int& result) {
    auto text = input.Text();
    wchar_t* end{};
    errno = 0;
    double value = wcstod(text.c_str(), &end) * field.displayDivisor;
    if (end == text.c_str() || end != text.c_str() + text.size() ||
        errno == ERANGE || !std::isfinite(value) ||
        value < field.minimum || value > field.maximum ||
        std::abs(value - std::round(value)) > 0.000001)
        return false;
    result = static_cast<int>(std::lround(value));
    return true;
}

std::wstring EditorNumberText(int value, SettingField const& field) {
    if (field.displayDivisor == 1) return std::to_wstring(value);
    wchar_t text[32]{};
    swprintf_s(text, L"%.2f", value / field.displayDivisor);
    return text;
}

std::wstring EditorFieldError(EditorControl const& control, SettingField const& field) {
    if (field.kind == SettingKind::Color)
        return ValidGlassColor(control.input.as<Controls::TextBox>().Text())
            ? L"" : L"Enter a color as #RRGGBB, for example #88AAFF.";
    int value{};
    if (field.kind != SettingKind::Number || EditorNumber(control.input.as<Controls::TextBox>(),field,value))
        return {};
    return (field.displayDivisor == 1 ? std::wstring(L"Enter a whole number from ") :
            L"Enter a value in steps of " + EditorNumberText(1, field) + L" from ") +
        EditorNumberText(field.minimum,field) + L" to " + EditorNumberText(field.maximum,field) + L".";
}

bool UpdateEditorValidation(SettingsEditor& editor) {
    bool valid=true;
    for(size_t i=0;i<editor.controls.size();++i) {
        auto& control=editor.controls[i];
        if(!control.error) continue;
        auto message=EditorFieldError(control,kSettingFields[i]);
        if(message.empty() && kSettingFields[i].kind==SettingKind::Color) {
            control.lastValidColor=control.input.as<Controls::TextBox>().Text();
            if(control.swatch) {
                unsigned rgb=wcstoul(control.lastValidColor.c_str()+1,nullptr,16);
                control.swatch.Background(Media::SolidColorBrush({255,BYTE(rgb>>16),BYTE(rgb>>8),BYTE(rgb)}));
            }
        }
        if(!control.input.IsEnabled()) message.clear();
        valid &= message.empty();
        auto displayed=message.empty()?message:message+L" Preview keeps the last valid value.";
        if(control.error.Text()!=displayed) control.error.Text(displayed);
        control.error.Visibility(message.empty()?Visibility::Collapsed:Visibility::Visible);
        winrt::hstring aid=control.helpLine?control.helpLine.Text():winrt::hstring(control.help);
        Automation::AutomationProperties::SetHelpText(control.input,
            message.empty()?aid:winrt::hstring(displayed));
        Automation::AutomationProperties::SetIsDataValidForForm(control.input,message.empty());
    }
    return valid;
}

void UpdateEditorSection(EditorSection& section) {
    auto checked = section.header.IsChecked();
    bool open = checked && checked.Value();
    section.header.Visibility(Visibility::Visible);
    section.body.Visibility(open ? Visibility::Visible : Visibility::Collapsed);
    auto label = (open ? L"\x25BE " : L"\x25B8 ") + section.title;
    if (winrt::unbox_value_or<winrt::hstring>(section.header.Content(), {}) != label)
        section.header.Content(winrt::box_value(label));
}

void ApplyEditorSearch(SettingsEditor& editor) {
    if (!editor.search) return;
    auto lower = [](std::wstring text) {
        if (!text.empty()) CharLowerBuffW(text.data(), static_cast<DWORD>(text.size()));
        return text;
    };
    std::wstring raw(editor.search.Text());
    size_t start = raw.find_first_not_of(L" \t\r\n");
    size_t finish = raw.find_last_not_of(L" \t\r\n");
    std::wstring trimmed = start == std::wstring::npos ? std::wstring{} : raw.substr(start, finish - start + 1);
    if (editor.searchClear)
        editor.searchClear.Visibility(trimmed.empty() ? Visibility::Collapsed : Visibility::Visible);
    if (trimmed.empty()) {
        int page = editor.navigation ? editor.navigation.SelectedIndex() : 0;
        for (int p = 0; p < static_cast<int>(editor.pages.size()); ++p)
            if (editor.pages[p]) editor.pages[p].Visibility(p == page ? Visibility::Visible : Visibility::Collapsed);
        for (auto const& control : editor.controls)
            if (control.sectionTitle) control.sectionTitle.Visibility(Visibility::Visible);
        if (editor.trayAppsSection) editor.trayAppsSection.Visibility(Visibility::Visible);
        if (editor.searchEmpty) editor.searchEmpty.Visibility(Visibility::Collapsed);
        return;
    }
    std::vector<std::wstring> tokens;
    std::wstring folded = lower(trimmed);
    for (size_t pos = 0; pos < folded.size();) {
        while (pos < folded.size() && folded[pos] <= L' ') ++pos;
        size_t end = pos;
        while (end < folded.size() && folded[end] > L' ') ++end;
        if (end > pos) tokens.push_back(folded.substr(pos, end - pos));
        pos = end;
    }
    auto matchesAll = [&](std::wstring const& haystack) {
        for (auto const& token : tokens)
            if (haystack.find(token) == std::wstring::npos) return false;
        return true;
    };
    constexpr PCWSTR kPageNames[]{L"Taskbar appearance", L"Liquid glass", L"Tray icons", L"Settings UI"};
    for (auto const& control : editor.controls)
        if (control.sectionTitle) control.sectionTitle.Visibility(Visibility::Collapsed);
    for (auto const& section : editor.sections) {
        section.header.Visibility(Visibility::Collapsed);
        section.body.Visibility(Visibility::Collapsed);
    }
    std::array<PCWSTR, 4> currentSection{};
    std::array<bool, 4> pageMatch{};
    bool liquidMatch{};
    for (size_t i = 0; i < std::size(kSettingFields); ++i) {
        auto const& field = kSettingFields[i];
        auto& control = editor.controls[i];
        if (field.section) currentSection[field.page] = field.section;
        std::wstring hay = kPageNames[field.page];
        if (currentSection[field.page]) { hay += L' '; hay += currentSection[field.page]; }
        hay += L' '; hay += field.label;
        hay += L' '; hay += field.key;
        if (!control.help.empty()) { hay += L' '; hay += control.help; }
        for (auto const& choice : field.choices) { hay += L' '; hay += choice.label; }
        bool visibleBefore = control.card.Visibility() == Visibility::Visible || field.page == 1 || field.page == 3;
        bool hit = visibleBefore && matchesAll(lower(std::move(hay)));
        control.card.Visibility(hit ? Visibility::Visible : Visibility::Collapsed);
        if (!hit) continue;
        pageMatch[field.page] = true;
        if (field.page == 1) liquidMatch = true;
        if (control.sectionTitle) control.sectionTitle.Visibility(Visibility::Visible);
        if (control.disclosure) {
            for (auto const& section : editor.sections) {
                if (section.header != control.disclosure) continue;
                section.header.Visibility(Visibility::Visible);
                section.body.Visibility(Visibility::Visible);
                auto label = L"\x25BE " + section.title;
                if (winrt::unbox_value_or<winrt::hstring>(section.header.Content(), {}) != label)
                    section.header.Content(winrt::box_value(label));
                break;
            }
        }
    }
    bool trayAppsMatch = matchesAll(lower(L"Tray icons App tray icons custom artwork"));
    if (!trayAppsMatch)
        for (auto const& item : editor.catalog)
            if (matchesAll(lower(L"Tray icons " + item.label))) { trayAppsMatch = true; break; }
    if (editor.trayAppsSection)
        editor.trayAppsSection.Visibility(trayAppsMatch ? Visibility::Visible : Visibility::Collapsed);
    if (trayAppsMatch) pageMatch[2] = true;
    if (liquidMatch && editor.liquidFields) editor.liquidFields.Visibility(Visibility::Visible);
    bool anyMatch = false;
    for (int p = 0; p < static_cast<int>(editor.pages.size()); ++p) {
        if (editor.pages[p]) editor.pages[p].Visibility(pageMatch[p] ? Visibility::Visible : Visibility::Collapsed);
        anyMatch |= pageMatch[p];
    }
    if (editor.searchEmpty) {
        if (!anyMatch) editor.searchEmpty.Text(L"No settings match \u201c" + trimmed + L"\u201d.");
        editor.searchEmpty.Visibility(anyMatch ? Visibility::Collapsed : Visibility::Visible);
    }
}

void UpdateEditorEnabled(SettingsEditor& editor) {
    bool liquid = editor.controls[FieldIndex(L"theme")].input.as<Controls::ComboBox>().SelectedIndex() == int(DockTheme::Liquid);
    std::array<unsigned, std::size(kSettingFields)> states{};
    for (size_t i = 0; i < states.size(); ++i) {
        auto const& control = editor.controls[i];
        auto kind = kSettingFields[i].kind;
        int state = kind == SettingKind::Toggle ? control.input.as<Controls::ToggleSwitch>().IsOn() :
            kind == SettingKind::Number ? control.slider.Value() > 0 :
            kind == SettingKind::Color ? 0 : control.input.as<Controls::Primitives::Selector>().SelectedIndex();
        if (state >= 0) states[i] = 1u << state;
    }
    auto reason = [&](auto const& rule) -> std::wstring {
        for (auto const& need : rule.all) {
            if (!need.states || (states[need.row] & need.states)) continue;
            auto const& ruler = kSettingFields[need.row];
            std::wstring text = L"Available when " + std::wstring(ruler.label);
            if (ruler.kind == SettingKind::Toggle) return text + L" is on.";
            if (ruler.kind == SettingKind::Number) return text + L" is above 0.";
            std::wstring names;
            for (size_t c = 0; c < ruler.choices.size(); ++c)
                if (need.states & (1u << c)) names += (names.empty() ? L"" : L" or ") + std::wstring(ruler.choices[c].label);
            return text + L" is " + names + L".";
        }
        return {};
    };
    size_t uiHidden{};
    for (size_t i = 0; i < editor.controls.size(); ++i) {
        auto const& rule = kRowRules[i];
        bool enabled = true;
        for (auto const& need : rule.all) enabled &= !need.states || (states[need.row] & need.states) != 0;
        bool collapses = kSettingFields[i].page == 1 || kSettingFields[i].page == 3;
        editor.controls[i].card.Visibility(!collapses || enabled ? Visibility::Visible : Visibility::Collapsed);
        editor.controls[i].input.IsEnabled(editor.valid && enabled);
        if (editor.controls[i].slider) editor.controls[i].slider.IsEnabled(editor.valid && enabled);
        editor.controls[i].row.Opacity(editor.valid && enabled ? 1 : 0.5);
        if (kSettingFields[i].page == 3 && !enabled) ++uiHidden;
        if (auto& line = editor.controls[i].helpLine) {
            auto text = editor.controls[i].help;
            if (!collapses && !enabled) if (auto why = reason(rule); !why.empty()) text += (text.empty() ? L"" : L" ") + why;
            if (line.Text() != text) line.Text(text);
            line.Visibility(text.empty() ? Visibility::Collapsed : Visibility::Visible);
            if (auto label = editor.controls[i].card.FindName(L"Label").try_as<Controls::TextBlock>())
                line.Foreground(enabled ? editor.controls[i].helpBrush : label.Foreground());
            Automation::AutomationProperties::SetHelpText(editor.controls[i].input, text);
        }
    }
    for (auto& section : editor.sections) UpdateEditorSection(section);
    if (editor.liquidFields) editor.liquidFields.Visibility(liquid ? Visibility::Visible : Visibility::Collapsed);
    editor.enableLiquid.Visibility(liquid ? Visibility::Collapsed : Visibility::Visible);
    editor.enableLiquid.Content(winrt::box_value(L"Preview Liquid glass"));
    editor.enableLiquid.IsEnabled(editor.valid);
    auto hiddenSentence = [](size_t n) -> std::wstring {
        if (!n) return {};
        return n == 1 ? std::wstring(L"1 setting that does not apply to these choices is hidden.")
                      : std::to_wstring(n) + L" settings that do not apply to these choices are hidden.";
    };
    editor.liquidHint.Text(!liquid ? winrt::hstring(L"Preview the Liquid glass theme before applying it.")
                                   : winrt::hstring(L"Changes stay in the preview until you save."));
    if (editor.uiHint) {
        auto more = hiddenSentence(uiHidden);
        if (editor.uiHint.Text() != more) editor.uiHint.Text(more);
        editor.uiHint.Visibility(more.empty() ? Visibility::Collapsed : Visibility::Visible);
    }
    editor.save.IsEnabled(editor.valid);
    ApplyEditorSearch(editor);
}

void EditorChanged(SettingsEditor& editor) {
    if (editor.syncing) return;
    editor.dirty = true;
    UpdateSliderMaxima(editor, editor.savedValues, EditorPageValues(editor, 0));
    UpdateEditorEnabled(editor);
    EditorStatus(editor, UpdateEditorValidation(editor)?L"Unsaved changes. Save to apply.":
        L"Check the highlighted values. The preview keeps their last valid settings.");
    UpdateEditorSurface(editor);
    UpdateEditorPreview(editor);
}

void RequestTrayCatalog(SettingsEditor& editor) {
    if (!editor.trayStatus) return;
    if (auto dispatcher = g_dispatch.load(); dispatcher &&
        PostMessageW(dispatcher, kQueryTrayCatalogMessage, reinterpret_cast<WPARAM>(editor.window), 0))
        editor.trayStatus.Text(L"Reading current tray icons…");
    else
        editor.trayStatus.Text(L"Open settings from the taskbar to read its tray icons.");
}

// focusKey is taken by value: row.resetClick passes its captured key while trayRows.clear() destroys that lambda.
void RebuildTrayRows(SettingsEditor& editor, std::wstring focusKey = {}) {
    if (!editor.trayList) return;
    for (auto const& row : editor.trayRows) {
        auto matches = [&](auto const& entry) { return entry.element == row.choose || entry.element == row.reset; };
        std::erase_if(editor.presses, matches);
        std::erase_if(editor.focuses, matches);
        if (editor.hovered == row.choose || editor.hovered == row.reset) editor.hovered = nullptr;
    }
    editor.trayRows.clear();
    editor.trayList.Children().Clear();
    bool enabled = editor.trayEnabled.IsOn();
    bool grayscale = enabled && editor.controls[FieldIndex(L"tray.grayscale")].input.as<Controls::ToggleSwitch>().IsOn();
    for (auto const& item : editor.catalog) {
        auto card = Markup::XamlReader::Load(LR"XAML(
<Border xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
        xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
        Background="{ThemeResource SystemControlBackgroundChromeMediumLowBrush}"
        CornerRadius="10" Padding="12" Margin="0,0,0,8">
  <Grid>
    <Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
    <Grid.ColumnDefinitions><ColumnDefinition Width="52"/><ColumnDefinition/></Grid.ColumnDefinitions>
    <Border Width="40" Height="40" VerticalAlignment="Center">
      <Grid>
        <TextBlock x:Name="Placeholder" Text="App" FontSize="11" Foreground="{ThemeResource SystemControlForegroundBaseMediumBrush}" HorizontalAlignment="Center" VerticalAlignment="Center"/>
        <Image x:Name="Icon" Stretch="Uniform"/>
      </Grid>
    </Border>
    <StackPanel Grid.Column="1" VerticalAlignment="Center" Margin="4,0,12,0" Spacing="4">
      <TextBlock x:Name="Label" FontWeight="SemiBold" TextTrimming="CharacterEllipsis"/>
      <TextBlock x:Name="Path" FontSize="12" Foreground="{ThemeResource SystemControlForegroundBaseMediumBrush}" TextWrapping="Wrap"/>
    </StackPanel>
    <StackPanel Grid.Row="1" Grid.ColumnSpan="2" Orientation="Horizontal" Margin="0,10,0,0" Spacing="6">
      <Button x:Name="Choose" Content="Choose icon"/>
      <Button x:Name="Reset" Content="Use original"/>
    </StackPanel>
  </Grid>
</Border>)XAML").as<Controls::Border>();
        auto label = card.FindName(L"Label").as<Controls::TextBlock>();
        label.Text(item.label);
        Controls::ToolTipService::SetToolTip(label, winrt::box_value(item.label));
        auto detail = card.FindName(L"Path").as<Controls::TextBlock>();
        auto icon = card.FindName(L"Icon").as<Controls::Image>();
        auto override = editor.trayOverrides.find(item.key);
        bool custom = override != editor.trayOverrides.end();
        IconPixels pixels = item.original;
        detail.Text(item.overflow ? L"Original icon · Overflow" : L"Original icon");
        if (custom && !enabled) {
            detail.Text(L"Custom icon saved · Disabled");
        } else if (custom) {
            auto const& paths = override->second;
            bool light = CatalogPreviewLight(editor);
            auto const& path = light ? paths.light : paths.dark;
            detail.Text(paths.Adaptive() ? L"Follows text color · " + path : path);
            try { pixels = LoadTrayImage(path); }
            catch (...) { detail.Text(L"File unavailable: " + path); }
        }
        if (!pixels.pixels.empty()) {
            icon.Source(IconBitmap(pixels, grayscale));
            card.FindName(L"Placeholder").as<Controls::TextBlock>().Visibility(Visibility::Collapsed);
        }
        TrayEditorRow row;
        row.choose = card.FindName(L"Choose").as<Controls::Button>();
        row.reset = card.FindName(L"Reset").as<Controls::Button>();
        row.choose.IsEnabled(editor.valid && enabled);
        row.reset.IsEnabled(editor.valid && enabled && custom);
        Automation::AutomationProperties::SetName(row.choose, L"Choose icon for " + item.label);
        Automation::AutomationProperties::SetName(row.reset, L"Use original icon for " + item.label);
        Controls::MenuFlyout menu;
        row.local = Controls::MenuFlyoutItem();
        row.local.Text(L"Choose a local image…");
        row.simple = Controls::MenuFlyoutItem();
        row.simple.Text(L"Search Dashboard Icons…");
        menu.Items().Append(row.local); menu.Items().Append(row.simple);
        row.choose.Flyout(menu);
        row.localClick = row.local.Click(winrt::auto_revoke,
            [&editor, key = item.key](auto const&, auto const&) {
                GuardEditorEvent(L"tray choose", [&] { ChooseTrayImage(editor, key); });
            });
        row.simpleClick = row.simple.Click(winrt::auto_revoke,
            [&editor, key = item.key](auto const&, auto const&) {
                GuardEditorEvent(L"tray catalog", [&] { OpenCatalogPicker(editor, key); });
            });
        row.resetClick = row.reset.Click(winrt::auto_revoke,
            [&editor, key = item.key](auto const&, auto const&) {
                GuardEditorEvent(L"tray reset", [&] {
                    std::wstring owned = key;
                    editor.trayOverrides.erase(owned);
                    EditorChanged(editor);
                    RebuildTrayRows(editor, owned);
                });
            });
        editor.trayRows.push_back(std::move(row));
        editor.trayList.Children().Append(card);
    }
    if (!focusKey.empty())
        for (size_t i = 0; i < editor.catalog.size() && i < editor.trayRows.size(); ++i)
            if (editor.catalog[i].key == focusKey) {
                auto& row = editor.trayRows[i];
                (row.reset.IsEnabled() ? row.reset : row.choose).Focus(FocusState::Programmatic);
                break;
            }
    UpdateEditorSurface(editor);
}

void ChooseTrayImage(SettingsEditor& editor, std::wstring const& key) {
    try {
        winrt::com_ptr<IFileOpenDialog> dialog;
        winrt::check_hresult(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
            IID_IFileOpenDialog, dialog.put_void()));
        DWORD options{};
        winrt::check_hresult(dialog->GetOptions(&options));
        winrt::check_hresult(dialog->SetOptions(options | FOS_FORCEFILESYSTEM | FOS_FILEMUSTEXIST |
            FOS_PATHMUSTEXIST | FOS_NOCHANGEDIR | FOS_DONTADDTORECENT));
        COMDLG_FILTERSPEC filters[]{
            {L"Image files", L"*.png;*.ico;*.jpg;*.jpeg;*.bmp;*.gif;*.tif;*.tiff"}};
        winrt::check_hresult(dialog->SetFileTypes(ARRAYSIZE(filters), filters));
        dialog->SetTitle(L"Choose a tray icon image");
        editor.filePicker = dialog;
        HRESULT selected = dialog->Show(editor.window);
        editor.filePicker = nullptr;
        if (selected == HRESULT_FROM_WIN32(ERROR_CANCELLED) || !IsWindow(editor.window)) return;
        winrt::check_hresult(selected);
        winrt::com_ptr<IShellItem> file;
        winrt::check_hresult(dialog->GetResult(file.put()));
        PWSTR raw{};
        winrt::check_hresult(file->GetDisplayName(SIGDN_FILESYSPATH, &raw));
        std::wstring path(raw);
        CoTaskMemFree(raw);
        LoadTrayImage(path);
        editor.trayOverrides[key] = {path, path};
        EditorChanged(editor);
        RebuildTrayRows(editor, key);
    } catch (winrt::hresult_error const& error) {
        EditorStatus(editor, (L"Cannot use that image. " + std::wstring(error.message())).c_str());
    } catch (...) {
        EditorStatus(editor, L"Cannot read that image. Choose a supported local image file.");
    }
}

bool CatalogPreviewLight(SettingsEditor const& editor) {
    int color = editor.controls[FieldIndex(L"fontColor")].input.as<Controls::ComboBox>().SelectedIndex();
    return color == int(FontColorMode::Light) ||
        (color != int(FontColorMode::Dark) && editor.content.RequestedTheme() == ElementTheme::Dark);
}

std::shared_ptr<CatalogIconJob> StartCatalogDownload(SettingsEditor& editor, size_t tile = SIZE_MAX) {
    auto& picker = editor.iconPicker;
    auto job = std::make_shared<CatalogIconJob>();
    job->window = editor.window;
    job->generation = ++picker.generation;
    job->directory = (std::filesystem::path(g_settingsPath).parent_path() /
                      L"dashboard-icons" / L"v1").wstring();
    if (tile < picker.filtered.size()) job->entry = picker.entries[picker.filtered[tile]];
    job->tileIndex = tile;
    job->previewLight = CatalogPreviewLight(editor);
    job->thread = CreateThread(nullptr, 0, CatalogIconWorker, job.get(), 0, nullptr);
    if (!job->thread) winrt::throw_last_error();
    return job;
}

void StartCatalogJob(SettingsEditor& editor) {
    auto& picker = editor.iconPicker;
    StopCatalogJob(picker);
    picker.selectedFiles = {};
    picker.use.IsEnabled(false);
    picker.preview.Source(nullptr);
    picker.retry.Visibility(Visibility::Collapsed);
    picker.status.Text(L"Loading Dashboard Icons and its sources…");
    try { picker.job = StartCatalogDownload(editor); }
    catch (...) {
        picker.status.Text(L"Could not start the download.");
        picker.retry.Visibility(Visibility::Visible);
    }
}

void UpdateCatalogSelection(SettingsEditor& editor) {
    auto& picker = editor.iconPicker;
    if (picker.searchPending) {
        picker.selectedFiles = {};
        picker.use.IsEnabled(false);
        return;
    }
    int index = picker.results.SelectedIndex();
    if (index < 0 || static_cast<size_t>(index) >= picker.tiles.size()) {
        picker.selectedSlug.clear();
        picker.selectedFiles = {};
        picker.selectedName.Text(L"Select an icon to preview it");
        picker.preview.Source(nullptr);
        picker.use.IsEnabled(false);
        return;
    }
    auto const& entry = picker.entries[picker.filtered[index]];
    auto const& tile = picker.tiles[index];
    picker.selectedSlug = entry.slug;
    auto label = entry.title + L" · " + CatalogSourceName(entry.source);
    label += entry.FollowsTextColor() ? L" · Follows text color" : L" · Original artwork";
    picker.selectedName.Text(label);
    if (picker.selectedFiles != tile.files) {
        picker.selectedFiles = tile.files;
        picker.preview.Source(tile.files.empty() ? nullptr : tile.image.Source());
    }
    picker.use.IsEnabled(!tile.files.empty());
}

void UpdateCatalogGridStatus(CatalogIconPicker& picker) {
    if (picker.entries.empty()) return;
    if (!picker.matchCount) {
        picker.status.Text(L"No matching icons. Try another name.");
        return;
    }
    size_t loaded{}, failed{};
    for (auto const& tile : picker.tiles) {
        loaded += !tile.files.empty();
        failed += tile.failed;
    }
    auto count = [](size_t n) { return std::to_wstring(n); };
    auto text = picker.matchCount == picker.tiles.size()
        ? (picker.matchCount == 1 ? std::wstring(L"1 icon.") : count(picker.matchCount) + L" icons.")
        : count(picker.tiles.size()) + L" of " + count(picker.matchCount) + L" icons.";
    if (loaded + failed < picker.tiles.size())
        text += L" Loading " + count(loaded) + L"/" + count(picker.tiles.size()) + L"…";
    else if (failed)
        text += L" Some icons could not load. Retry or choose another icon.";
    else if (picker.matchCount > picker.tiles.size())
        text += L" Type to narrow the grid.";
    picker.status.Text(text);
    picker.retry.Visibility(failed ? Visibility::Visible : Visibility::Collapsed);
}

void LoadCatalogThumbnails(SettingsEditor& editor) {
    auto& picker = editor.iconPicker;
    if (picker.searchPending) return;
    while (picker.open && picker.thumbnailJobs.size() < 4) {
        size_t index = picker.tiles.size();
        int selected = picker.results.SelectedIndex();
        if (selected >= 0 && static_cast<size_t>(selected) < picker.tiles.size() &&
            !picker.tiles[selected].started) index = selected;
        if (index == picker.tiles.size())
            for (size_t i = 0; i < picker.tiles.size(); ++i)
                if (!picker.tiles[i].started) { index = i; break; }
        if (index == picker.tiles.size()) break;
        auto& tile = picker.tiles[index];
        tile.started = true;
        try {
            picker.thumbnailJobs.push_back(StartCatalogDownload(editor, index));
        } catch (...) {
            tile.failed = true;
            tile.loading.Text(L"!");
        }
    }
    UpdateCatalogGridStatus(picker);
}

void ReloadCatalogThumbnails(SettingsEditor& editor) {
    auto& picker = editor.iconPicker;
    RetireCatalogThumbnails(picker);
    bool light = CatalogPreviewLight(editor);
    auto background = Media::SolidColorBrush(light
        ? winrt::Windows::UI::Color{255,32,38,50} : winrt::Windows::UI::Color{255,243,245,248});
    picker.previewBackground.Background(background);
    auto accent = editor.systemColors.GetColorValue(winrt::Windows::UI::ViewManagement::UIColorType::Accent);
    auto badgeFill = Media::SolidColorBrush(accent);
    auto badgeText = Media::SolidColorBrush(ForegroundColor(
        PixelLuminance(uint32_t(accent.R) << 16 | uint32_t(accent.G) << 8 | accent.B) < 0.179));
    for (auto& tile : picker.tiles) {
        tile.badge.Background(badgeFill);
        tile.badge.Child().as<Controls::TextBlock>().Foreground(badgeText);
        tile.started = tile.failed = false;
        tile.files = {};
        tile.image.Source(nullptr);
        tile.background.Background(background);
        tile.loading.Text(L"…");
        tile.loading.Visibility(Visibility::Visible);
        tile.loading.Foreground(Media::SolidColorBrush(light
            ? winrt::Windows::UI::Color{255,255,255,255} : winrt::Windows::UI::Color{255,20,22,28}));
        tile.source.Foreground(tile.loading.Foreground());
    }
    UpdateCatalogSelection(editor);
    LoadCatalogThumbnails(editor);
}

void FilterCatalogIcons(SettingsEditor& editor) {
    auto& picker = editor.iconPicker;
    KillTimer(editor.window, kCatalogSearchTimerId);
    picker.searchPending = false;
    RetireCatalogThumbnails(picker);
    picker.filtering = true;
    picker.results.Items().Clear();
    picker.filtered.clear();
    picker.tiles.clear();
    picker.selectedSlug.clear();
    picker.selectedFiles = {};
    picker.preview.Source(nullptr);
    picker.selectedName.Text(L"Select an icon to preview it");
    picker.use.IsEnabled(false);
    auto query = CatalogSearchText(std::wstring(picker.search.Text()));
    size_t count{};
    for (size_t i = 0; i < picker.entries.size(); ++i) {
        auto const& entry = picker.entries[i];
        if (!query.empty() && entry.search.find(query) == entry.search.npos) continue;
        ++count;
        if (picker.filtered.size() >= 80) continue;
        picker.filtered.push_back(i);
        auto item = Markup::XamlReader::Load(LR"XAML(
<GridViewItem xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
              xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
              Width="72" MinHeight="104" Padding="4" HorizontalContentAlignment="Stretch"
              VerticalContentAlignment="Stretch">
  <Border x:Name="TileBackground" CornerRadius="8" Padding="2,6">
    <Grid>
      <Grid.RowDefinitions><RowDefinition/><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
      <TextBlock x:Name="Loading" Text="…" HorizontalAlignment="Center" VerticalAlignment="Center"/>
      <Image x:Name="Thumbnail" Stretch="Uniform" AutomationProperties.AccessibilityView="Raw"/>
      <TextBlock x:Name="Source" Grid.Row="1" FontSize="12" Margin="0,5,0,0"
                 HorizontalAlignment="Center" TextTrimming="CharacterEllipsis"/>
      <Border x:Name="AdaptiveBadge" Grid.Row="2" CornerRadius="4" Padding="5,0"
              Margin="0,3,0,0" HorizontalAlignment="Center" Visibility="Collapsed">
        <TextBlock Text="Auto" FontSize="12"/>
      </Border>
    </Grid>
  </Border>
</GridViewItem>)XAML").as<Controls::GridViewItem>();
        auto label = entry.title + L" · " + CatalogSourceName(entry.source);
        label += entry.FollowsTextColor() ? L" · Follows text color" : L" · Original artwork";
        Automation::AutomationProperties::SetName(item, label);
        Controls::ToolTipService::SetToolTip(item, winrt::box_value(label));
        item.FindName(L"AdaptiveBadge").as<Controls::Border>().Visibility(
            entry.FollowsTextColor() ? Visibility::Visible : Visibility::Collapsed);
        auto sourceLabel = item.FindName(L"Source").as<Controls::TextBlock>();
        sourceLabel.Text(entry.source == L"native" ? L"Dashboard" :
            entry.source == L"simpleicons" ? L"Simple" : CatalogSourceName(entry.source));
        CatalogIconTile tile;
        tile.source = sourceLabel;
        tile.image = item.FindName(L"Thumbnail").as<Controls::Image>();
        tile.background = item.FindName(L"TileBackground").as<Controls::Border>();
        tile.loading = item.FindName(L"Loading").as<Controls::TextBlock>();
        tile.badge = item.FindName(L"AdaptiveBadge").as<Controls::Border>();
        picker.tiles.push_back(std::move(tile));
        picker.results.Items().Append(item);
    }
    picker.filtering = false;
    picker.matchCount = count;
    ReloadCatalogThumbnails(editor);
}

void CloseCatalogPicker(SettingsEditor& editor) {
    auto& picker = editor.iconPicker;
    bool wasOpen = std::exchange(picker.open, false);
    KillTimer(editor.window, kCatalogSearchTimerId);
    picker.searchPending = false;
    ++picker.generation;
    StopCatalogJob(picker);
    StopCatalogThumbnails(picker);
    picker.searchChanged.revoke();
    picker.selectionChanged.revoke();
    picker.retryClick.revoke();
    picker.useClick.revoke();
    picker.cancelClick.revoke();
    picker.loaded.revoke();
    if (picker.panel && editor.root) {
        uint32_t index{};
        if (editor.root.Children().IndexOf(picker.panel, index))
            editor.root.Children().RemoveAt(index);
    }
    if (wasOpen) {
        editor.content.IsEnabled(true);
        auto found = std::find_if(editor.catalog.begin(), editor.catalog.end(),
            [&](auto const& item) { return item.key == picker.trayKey; });
        auto index = static_cast<size_t>(found - editor.catalog.begin());
        if (index < editor.trayRows.size()) editor.trayRows[index].choose.Focus(FocusState::Programmatic);
    }
    picker.panel = nullptr;
}

void OpenCatalogPicker(SettingsEditor& editor, std::wstring const& key) {
    if (!editor.valid) return;
    try {
        CloseCatalogPicker(editor);
        auto& picker = editor.iconPicker;
        picker.trayKey = key;
        picker.panel = Markup::XamlReader::Load(LR"XAML(
<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
      xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
      Background="#66000000" TabFocusNavigation="Cycle" AutomationProperties.Name="Dashboard Icons"
      AutomationProperties.LandmarkType="Custom" AutomationProperties.LocalizedLandmarkType="Dashboard Icons dialog">
 <Border x:Name="Card" MaxWidth="520" Margin="24" Padding="24" CornerRadius="8"
         VerticalAlignment="Center" Background="{ThemeResource ApplicationPageBackgroundThemeBrush}"
         BorderThickness="0">
  <Grid>
   <Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
   <TextBlock Text="Dashboard Icons" FontSize="20" FontWeight="SemiBold" Margin="0,0,0,16"/>
   <ScrollViewer Grid.Row="1" VerticalScrollBarVisibility="Auto" HorizontalScrollBarVisibility="Disabled">
    <StackPanel Spacing="12">
    <TextBox x:Name="Search" PlaceholderText="Search brands, e.g. Steam or Discord"
             AutomationProperties.Name="Search Dashboard Icons"/>
    <GridView x:Name="Results" Height="228" SelectionMode="Single"
              ScrollViewer.HorizontalScrollMode="Disabled" ScrollViewer.HorizontalScrollBarVisibility="Disabled"
              ScrollViewer.VerticalScrollMode="Auto" ScrollViewer.VerticalScrollBarVisibility="Auto"
              AutomationProperties.Name="Matching icons">
      <GridView.ItemsPanel>
        <ItemsPanelTemplate><ItemsWrapGrid Orientation="Horizontal" MaximumRowsOrColumns="6"/></ItemsPanelTemplate>
      </GridView.ItemsPanel>
    </GridView>
    <Grid>
      <Grid.ColumnDefinitions><ColumnDefinition Width="80"/><ColumnDefinition/></Grid.ColumnDefinitions>
      <Border x:Name="PreviewBackground" Width="64" Height="64" CornerRadius="8" Background="#202632">
        <Image x:Name="IconPreview" Width="44" Height="44" Stretch="Uniform" AutomationProperties.AccessibilityView="Raw"/>
      </Border>
      <TextBlock x:Name="SelectedName" Grid.Column="1" VerticalAlignment="Center" AutomationProperties.LiveSetting="Polite"
                 Text="Select an icon to preview it" TextWrapping="Wrap"/>
    </Grid>
    <TextBlock x:Name="Status" FontSize="12" Foreground="{ThemeResource SystemControlForegroundBaseMediumBrush}" TextWrapping="Wrap"
               Typography.NumeralAlignment="Tabular" AutomationProperties.LiveSetting="Polite"/>
    <Button x:Name="Retry" Content="Retry" Visibility="Collapsed"/>
    <TextBlock Text="Auto icons follow text color. Other icons use their original artwork." FontSize="12" Foreground="{ThemeResource SystemControlForegroundBaseMediumBrush}" TextWrapping="Wrap"/>
    <HyperlinkButton Content="Dashboard Icons · Sources and attribution" NavigateUri="https://dashboardicons.com/icons"
                     Padding="0" HorizontalAlignment="Left"/>
    </StackPanel>
   </ScrollViewer>
   <Grid Grid.Row="2" Margin="0,20,0,0">
    <Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width="8"/><ColumnDefinition/></Grid.ColumnDefinitions>
    <Button x:Name="Use" Content="Use icon" IsEnabled="False" HorizontalAlignment="Stretch" MinHeight="40"/>
    <Button x:Name="Cancel" Grid.Column="2" Content="Cancel" HorizontalAlignment="Stretch" MinHeight="40"/>
   </Grid>
  </Grid>
 </Border>
</Grid>)XAML").as<Controls::Grid>();
        picker.panel.RequestedTheme(editor.content.RequestedTheme());
        auto find = [&](PCWSTR name) { return picker.panel.FindName(name); };
        picker.search = find(L"Search").as<Controls::TextBox>();
        picker.results = find(L"Results").as<Controls::GridView>();
        picker.preview = find(L"IconPreview").as<Controls::Image>();
        picker.previewBackground = find(L"PreviewBackground").as<Controls::Border>();
        picker.selectedName = find(L"SelectedName").as<Controls::TextBlock>();
        picker.status = find(L"Status").as<Controls::TextBlock>();
        picker.retry = find(L"Retry").as<Controls::Button>();
        picker.use = find(L"Use").as<Controls::Button>();
        picker.cancel = find(L"Cancel").as<Controls::Button>();
        picker.searchChanged = picker.search.TextChanged(winrt::auto_revoke,
            [&editor](auto const&, auto const&) {
                GuardEditorEvent(L"catalog search", [&] {
                    auto& picker = editor.iconPicker;
                    if (!picker.open) return;
                    picker.searchPending = true;
                    picker.selectedFiles = {};
                    picker.use.IsEnabled(false);
                    // Never change the grid or wait for I/O while TextBox is
                    // processing a keystroke or an IME composition update.
                    SetTimer(editor.window, kCatalogSearchTimerId, 150, nullptr);
                });
            });
        picker.selectionChanged = picker.results.SelectionChanged(winrt::auto_revoke,
            [&editor](auto const&, auto const&) {
                GuardEditorEvent(L"catalog selection", [&] {
                    auto& picker = editor.iconPicker;
                    if (picker.filtering) return;
                    UpdateCatalogSelection(editor);
                    LoadCatalogThumbnails(editor);
                });
            });
        picker.retryClick = picker.retry.Click(winrt::auto_revoke,
            [&editor](auto const&, auto const&) {
                GuardEditorEvent(L"catalog retry", [&] {
                    if (editor.iconPicker.entries.empty()) StartCatalogJob(editor);
                    else ReloadCatalogThumbnails(editor);
                });
            });
        picker.useClick = picker.use.Click(winrt::auto_revoke,
            [&editor](auto const&, auto const&) {
                GuardEditorEvent(L"catalog use", [&] {
                    auto& picker = editor.iconPicker;
                    if (picker.selectedFiles.empty()) return;
                    editor.trayOverrides[picker.trayKey] = picker.selectedFiles;
                    EditorChanged(editor);
                    RebuildTrayRows(editor);
                    CloseCatalogPicker(editor);
                });
            });
        picker.cancelClick = picker.cancel.Click(winrt::auto_revoke,
            [&editor](auto const&, auto const&) {
                GuardEditorEvent(L"catalog cancel", [&] { CloseCatalogPicker(editor); });
            });
        picker.loaded = picker.panel.Loaded(winrt::auto_revoke,
            [&editor](auto const&, auto const&) {
                GuardEditorEvent(L"catalog loaded", [&] { editor.iconPicker.search.Focus(FocusState::Keyboard); });
            });
        picker.open = true;
        // A ContentDialog's popup can receive keys without inserting text in
        // a desktop XAML island. Keep the picker in the main input site.
        editor.root.Children().Append(picker.panel);
        editor.content.IsEnabled(false);
        auto panelVisual = Hosting::ElementCompositionPreview::GetElementVisual(picker.panel);
        auto compositor = panelVisual.Compositor();
        auto easeOut = compositor.CreateCubicBezierEasingFunction({0.33f, 1.f}, {0.68f, 1.f});
        auto fade = compositor.CreateScalarKeyFrameAnimation();
        fade.InsertKeyFrame(0, 0); fade.InsertKeyFrame(1, 1, easeOut);
        fade.Duration(std::chrono::milliseconds(150));
        panelVisual.StartAnimation(L"Opacity", fade);
        BOOL animate = FALSE; SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animate, 0);
        if (animate) {
            auto card = Hosting::ElementCompositionPreview::GetElementVisual(find(L"Card").as<UIElement>());
            card.StartAnimation(L"CenterPoint", compositor.CreateExpressionAnimation(L"Vector3(this.Target.Size.X / 2, this.Target.Size.Y / 2, 0)"));
            auto scale = compositor.CreateVector3KeyFrameAnimation();
            scale.InsertKeyFrame(0, {0.97f, 0.97f, 1.f}); scale.InsertKeyFrame(1, {1.f, 1.f, 1.f}, easeOut);
            scale.Duration(std::chrono::milliseconds(150));
            card.StartAnimation(L"Scale", scale);
        }
        if (picker.entries.empty()) StartCatalogJob(editor);
        else FilterCatalogIcons(editor);
    } catch (...) {
        CloseCatalogPicker(editor);
        EditorStatus(editor, L"Could not open the Dashboard Icons picker. Try again, or choose a local image.");
    }
}

void CatalogIconResult(SettingsEditor& editor, UINT_PTR generation) {
    auto& picker = editor.iconPicker;
    if (!picker.open) return;
    auto thumbnail = std::find_if(picker.thumbnailJobs.begin(), picker.thumbnailJobs.end(),
        [generation](auto const& job) { return job->generation == generation; });
    if (thumbnail != picker.thumbnailJobs.end()) {
        auto job = *thumbnail;
        if (!job->done) return;
        JoinCatalogJob(*job);
        picker.thumbnailJobs.erase(thumbnail);
        if (job->cancel) {
            LoadCatalogThumbnails(editor);
            return;
        }
        if (job->tileIndex < picker.tiles.size()) {
            auto& tile = picker.tiles[job->tileIndex];
            tile.failed = !job->error.empty();
            if (!tile.failed) {
                tile.files = job->files;
                tile.image.Source(IconBitmap(job->pixels));
                tile.loading.Visibility(Visibility::Collapsed);
            } else {
                tile.loading.Text(L"!");
            }
        }
        UpdateCatalogSelection(editor);
        LoadCatalogThumbnails(editor);
        return;
    }
    if (!picker.job || picker.job->generation != generation || !picker.job->done) return;
    auto job = picker.job;
    StopCatalogJob(picker);
    if (!job->error.empty()) {
        picker.status.Text(job->error);
        picker.retry.Visibility(Visibility::Visible);
        return;
    }
    picker.entries = std::move(job->entries);
    FilterCatalogIcons(editor);
}

void ReloadEditor(SettingsEditor& editor) {
    {
        EditorSyncGuard guard(editor);
        try {
            auto text = ReadLocalFile(g_settingsPath);
            settingsjson::JsonObject local{nullptr};
            if (text) {
                std::string_view input(*text);
                if (input.starts_with("\xEF\xBB\xBF")) input.remove_prefix(3);
                local = ParseSettingsToml(input);
            }
            auto values = ParseSettingsToml(SettingsDocument(local));
            editor.trayOverrides = ReadTrayOverrides(local);
            UpdateSliderMaxima(editor, values, values);
            for (size_t i = 0; i < std::size(kSettingFields); ++i) {
                auto const& field = kSettingFields[i];
                auto const& control = editor.controls[i];
                if (field.kind == SettingKind::Toggle) {
                    control.input.as<Controls::ToggleSwitch>().IsOn(values.GetNamedBoolean(field.key));
                } else if (field.kind == SettingKind::Choice || field.kind == SettingKind::Segmented) {
                    control.input.as<Controls::Primitives::Selector>().SelectedIndex(LocalChoice(values, field.key));
                } else if (field.kind == SettingKind::Color) {
                    control.input.as<Controls::TextBox>().Text(LocalString(values, field.key));
                } else {
                    int value = LocalClamped(values, field.key);
                    control.input.as<Controls::TextBox>().Text(EditorNumberText(value, field));
                    control.slider.Value(value / field.displayDivisor);
                }
            }
            editor.originalText = std::move(text);
            editor.originalDocument = SettingsDocument(values);
            editor.savedValues = values;
            editor.valid = true;
            editor.dirty = false;
            EditorStatus(editor, L"Changes apply when you save.");
        } catch (...) {
            editor.valid = false;
            EditorStatus(editor, L"Cannot read settings. Open TOML to repair the file, then Reread file.");
        }
    }
    UpdateEditorEnabled(editor);
    UpdateEditorValidation(editor);
    UpdateEditorSurface(editor);
    UpdateEditorPreview(editor);
    RebuildTrayRows(editor);
}

settingsjson::JsonObject EditorPageValues(SettingsEditor const& editor, int page) {
    settingsjson::JsonObject values;
    for (size_t i = 0; i < std::size(kSettingFields); ++i) {
        auto const& field = kSettingFields[i];
        if (field.page != page) continue;
        auto const& control = editor.controls[i];
        if (field.kind == SettingKind::Number) {
            double value = std::round(control.slider.Value() * field.displayDivisor) /
                           field.displayDivisor;
            values.Insert(field.key, settingsjson::JsonValue::CreateNumberValue(value));
        } else if (field.kind == SettingKind::Choice || field.kind == SettingKind::Segmented) {
            auto index = control.input.as<Controls::Primitives::Selector>().SelectedIndex();
            if (index >= 0 && static_cast<size_t>(index) < field.choices.size())
                values.Insert(field.key, settingsjson::JsonValue::CreateStringValue(field.choices[index].value));
        } else if (field.kind == SettingKind::Color) {
            values.Insert(field.key, settingsjson::JsonValue::CreateStringValue(
                control.lastValidColor));
        } else {
            values.Insert(field.key, settingsjson::JsonValue::CreateBooleanValue(
                control.input.as<Controls::ToggleSwitch>().IsOn()));
        }
    }
    return values;
}

bool SaveEditor(SettingsEditor& editor) {
    if (!editor.valid) return false;
    UpdateEditorValidation(editor);
    auto revealInvalid = [&](size_t index) {
        if (editor.search && !editor.search.Text().empty()) {
            EditorSyncGuard guard(editor);
            editor.search.Text(L"");
        }
        editor.navigation.SelectedIndex(kSettingFields[index].page);
        UpdateEditorEnabled(editor);
        if (editor.controls[index].disclosure) editor.controls[index].disclosure.IsChecked(true);
        editor.controls[index].input.Focus(FocusState::Programmatic);
        editor.controls[index].input.StartBringIntoView();
    };
    settingsjson::JsonObject values;
    for (size_t i = 0; i < std::size(kSettingFields); ++i) {
        auto const& field = kSettingFields[i];
        auto input = editor.controls[i].input;
        if (field.kind == SettingKind::Toggle) {
            values.Insert(field.key, settingsjson::JsonValue::CreateBooleanValue(
                input.as<Controls::ToggleSwitch>().IsOn()));
        } else if (field.kind == SettingKind::Choice || field.kind == SettingKind::Segmented) {
            auto index = input.as<Controls::Primitives::Selector>().SelectedIndex();
            if (index < 0 || static_cast<size_t>(index) >= field.choices.size()) return false;
            values.Insert(field.key, settingsjson::JsonValue::CreateStringValue(field.choices[index].value));
        } else if (field.kind == SettingKind::Color) {
            auto color = input.as<Controls::TextBox>().Text();
            if(!input.IsEnabled() && !ValidGlassColor(color)) color=editor.controls[i].lastValidColor;
            if (!ValidGlassColor(color)) {
                EditorStatus(editor, (std::wstring(field.label) + L": Enter a color as #RRGGBB, for example #88AAFF.").c_str());
                revealInvalid(i);
                return false;
            }
            values.Insert(field.key, settingsjson::JsonValue::CreateStringValue(color));
        } else {
            int value{};
            if (!EditorNumber(input.as<Controls::TextBox>(), field, value)) {
                if(!input.IsEnabled()) {
                    value=static_cast<int>(std::lround(editor.controls[i].slider.Value()*field.displayDivisor));
                } else {
                    auto message=std::wstring(field.label)+L": "+EditorFieldError(editor.controls[i],field);
                    EditorStatus(editor,message.c_str());
                    revealInvalid(i);
                    return false;
                }
            }
            values.Insert(field.key, settingsjson::JsonValue::CreateNumberValue(value / field.displayDivisor));
        }
    }
    AddTrayOverrides(values, editor.trayOverrides);
    auto document = SettingsDocument(values);
    if (ReadLocalFile(g_settingsPath) != editor.originalText) {
        EditorStatus(editor, L"The file changed outside this window. Reread file before saving.");
        return false;
    }
    if (!editor.originalText || document != editor.originalDocument) {
        if (!WriteLocalFile(g_settingsPath, document, true)) {
            EditorStatus(editor, L"Could not save settings. Your previous file was kept. "
                                 L"Check that settings.toml is not read-only or open in another program, then save again.");
            return false;
        }
        editor.originalText = document;
        editor.originalDocument = document;
    }
    editor.savedValues = values;
    UpdateSliderMaxima(editor, values, EditorPageValues(editor, 0));
    UpdateEditorSurface(editor);
    editor.dirty = false;
    UpdateEditorEnabled(editor);
    if (auto dispatcher = g_dispatch.load(); dispatcher &&
        PostMessageW(dispatcher, kApplySettingsMessage, reinterpret_cast<WPARAM>(editor.window), 0)) {
        EditorStatus(editor, L"Saved. Applying settings…");
    } else {
        EditorStatus(editor, L"Saved. To apply, turn the mod off and on in Windhawk.");
    }
    return true;
}

void UpdateEditorTheme(SettingsEditor& editor) {
    using namespace winrt::Windows::UI::ViewManagement;
    DWORD light{}, size = sizeof(light);
    BOOL dark = RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size) == ERROR_SUCCESS
        ? !light : [&] {
            auto c = editor.systemColors.GetColorValue(UIColorType::Background);
            return PixelLuminance(uint32_t(c.R) << 16 | uint32_t(c.G) << 8 | c.B) < 0.179;
        }();
    auto theme = dark ? ElementTheme::Dark : ElementTheme::Light;
    bool changed = editor.content.RequestedTheme() != theme;
    if (editor.root) editor.root.RequestedTheme(theme);
    editor.content.RequestedTheme(theme);
    DwmSetWindowAttribute(editor.window, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
    if (editor.iconPicker.open) {
        editor.iconPicker.panel.RequestedTheme(theme);
        if (changed) ReloadCatalogThumbnails(editor);
    }
    if (editor.confirmPanel) editor.confirmPanel.RequestedTheme(theme);
    UpdateEditorShaderProgress(editor);
    LayoutEditor(editor);
    if (changed) RebuildTrayRows(editor);
}

bool EditorCaptionButton(int hit) {
    return hit == HTMINBUTTON || hit == HTMAXBUTTON || hit == HTCLOSE;
}

HCURSOR EditorSizingCursor(int hit) {
    static LPCWSTR const cursors[]{IDC_SIZEWE, IDC_SIZEWE, IDC_SIZENS, IDC_SIZENWSE,
                                   IDC_SIZENESW, IDC_SIZENS, IDC_SIZENESW, IDC_SIZENWSE};
    return hit >= HTLEFT && hit <= HTBOTTOMRIGHT ? LoadCursorW(nullptr, cursors[hit - HTLEFT]) : nullptr;
}

RECT SizedFromCursor(RECT rect, int hit, POINT cursor, RECT inset, SIZE minimum) {
    if (hit == HTLEFT || hit == HTTOPLEFT || hit == HTBOTTOMLEFT)
        rect.left = std::min(cursor.x - inset.left, rect.right - minimum.cx);
    if (hit == HTRIGHT || hit == HTTOPRIGHT || hit == HTBOTTOMRIGHT)
        rect.right = std::max(cursor.x + inset.right, rect.left + minimum.cx);
    if (hit == HTTOP || hit == HTTOPLEFT || hit == HTTOPRIGHT)
        rect.top = std::min(cursor.y - inset.top, rect.bottom - minimum.cy);
    if (hit == HTBOTTOM || hit == HTBOTTOMLEFT || hit == HTBOTTOMRIGHT)
        rect.bottom = std::max(cursor.y + inset.bottom, rect.top + minimum.cy);
    return rect;
}

LRESULT EditorFrameHitTest(SettingsEditor const& editor, POINT point) {
    RECT rect{};
    if (!GetWindowRect(editor.window, &rect)) return HTCLIENT;
    if (point.x < rect.left || point.x >= rect.right ||
        point.y < rect.top || point.y >= rect.bottom) return HTNOWHERE;
    if (!IsZoomed(editor.window)) {
        int border = std::max(1, EditorScale(editor, 6));
        int corner = border + (editor.windowShapeRadius > 0 ? int(std::ceil(editor.windowShapeRadius)) + 2 : 0);
        bool left = point.x < rect.left + border, right = point.x >= rect.right - border;
        bool top = point.y < rect.top + border, bottom = point.y >= rect.bottom - border;
        bool nearLeft = point.x < rect.left + corner, nearRight = point.x >= rect.right - corner;
        bool nearTop = point.y < rect.top + corner, nearBottom = point.y >= rect.bottom - corner;
        if (top) return nearLeft ? HTTOPLEFT : nearRight ? HTTOPRIGHT : HTTOP;
        if (bottom) return nearLeft ? HTBOTTOMLEFT : nearRight ? HTBOTTOMRIGHT : HTBOTTOM;
        if (left) return nearTop ? HTTOPLEFT : nearBottom ? HTBOTTOMLEFT : HTLEFT;
        if (right) return nearTop ? HTTOPRIGHT : nearBottom ? HTBOTTOMRIGHT : HTRIGHT;
    }
    RECT client{};
    POINT origin{};
    if (GetClientRect(editor.window, &client) && ClientToScreen(editor.window, &origin)) {
        rect = {origin.x, origin.y, origin.x + client.right, origin.y + client.bottom};
    }
    if (point.y < rect.top + EditorScale(editor, kEditorCaptionHeight)) {
        int button = EditorScale(editor, kEditorCaptionButtonWidth);
        int fromEdge = editor.rtl ? point.x - rect.left : rect.right - 1 - point.x;
        if (fromEdge < button) return HTCLOSE;
        if (fromEdge < button * 2) return HTMAXBUTTON;
        if (fromEdge < button * 3) return HTMINBUTTON;
        return HTCAPTION;
    }
    POINT local{point.x - rect.left, point.y - rect.top};
    if (PtInRect(&editor.headerBounds, local)) return HTCAPTION;
    return HTCLIENT;
}

winrt::Windows::UI::Color EditorCaptionTint(SettingsEditor const& editor, size_t i) {
    int state = editor.captionStates[i];
    if (!state) return {};
    if (i == 2) return state == 2 ? winrt::Windows::UI::Color{255, 212, 84, 72} : winrt::Windows::UI::Color{255, 196, 43, 28};
    BYTE channel = editor.content.RequestedTheme() == ElementTheme::Dark ? 255 : 0;
    return {BYTE(state == 2 ? 72 : 40), channel, channel, channel};
}

void UpdateEditorCaption(SettingsEditor& editor) {
    if (!editor.maximizeGlyph) return;
    bool maximized = IsZoomed(editor.window);
    constexpr int hits[]{HTMINBUTTON, HTMAXBUTTON, HTCLOSE};
    std::array<int, 3> states{};
    for (size_t i = 0; i < states.size(); ++i)
        states[i] = editor.captionButtons[i].IsPressed() ||
            (editor.captionPressed == hits[i] && editor.captionHovered == hits[i]) ? 2 :
            editor.captionHovered == hits[i] ? 1 : 0;
    bool changed = states != editor.captionStates;
    int appearance = editor.surfaceAppearance * 4 + (maximized ? 2 : 0) +
                     (editor.backgroundRenderer ? 1 : 0);
    if (!changed && appearance == editor.captionAppearance) return;
    editor.captionStates = states;
    editor.captionAppearance = appearance;
    editor.maximizeGlyph.Glyph(maximized ? L"\xE923" : L"\xE922");
    PCWSTR name = maximized ? L"Restore down" : L"Maximize";
    Automation::AutomationProperties::SetName(editor.captionButtons[1], name);
    Controls::ToolTipService::SetToolTip(editor.captionButtons[1], winrt::box_value(name));
    bool contrast = editor.surfaceAppearance >= 10;
    auto systemColor = [](int index) {
        COLORREF color = GetSysColor(index);
        return winrt::Windows::UI::Color{255, GetRValue(color), GetGValue(color), GetBValue(color)};
    };
    for (size_t i = 0; i < editor.captionButtons.size(); ++i) {
        auto button = editor.captionButtons[i];
        auto tint = EditorCaptionTint(editor, i);
        button.CornerRadius(i == 2 && !maximized ? CornerRadius{0,8,0,0} : CornerRadius{});
        if (contrast && states[i])
            button.Foreground(Media::SolidColorBrush(systemColor(COLOR_HIGHLIGHTTEXT)));
        else button.Foreground(i == 2 && states[i] ?
            Media::SolidColorBrush({255,255,255,255}) : editor.content.Foreground());
        if (states[i] && !editor.backgroundRenderer && !contrast) {
            Media::AcrylicBrush glass;
            glass.BackgroundSource(Media::AcrylicBackgroundSource::Backdrop);
            double opacity = tint.A / 255.0;
            glass.TintOpacity(opacity);
            BYTE background = kBodyFill[editor.content.RequestedTheme() == ElementTheme::Dark].R;
            auto blend = [&](BYTE channel) {
                return BYTE(std::lround(channel * opacity + background * (1 - opacity)));
            };
            glass.FallbackColor({255, blend(tint.R), blend(tint.G), blend(tint.B)});
            tint.A = 255;
            glass.TintColor(tint);
            glass.TintLuminosityOpacity(0.08);
            button.Background(glass);
        } else {
            button.Background(Media::SolidColorBrush(contrast && states[i] ?
                systemColor(COLOR_HIGHLIGHT) :
                winrt::Windows::UI::Color{0,0,0,0}));
        }
        VisualStateManager::GoToState(button,
            states[i] == 2 ? L"Pressed" : states[i] ? L"PointerOver" : L"Normal", false);
    }
    if (changed) UpdateEditorSurface(editor, false);
}

LRESULT CALLBACK EditorIslandFrameProc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    auto* editor = reinterpret_cast<SettingsEditor*>(GetPropW(window, kEditorFrameProperty));
    if (!editor || !editor->childProc) return DefWindowProcW(window, message, wp, lp);
    auto original = editor->childProc;
    if (message == WM_NCHITTEST) {
        POINT point{short(LOWORD(lp)), short(HIWORD(lp))};
        auto hit = EditorFrameHitTest(*editor, point);
        if (hit != HTCLIENT && hit != HTNOWHERE) return HTTRANSPARENT;
    }
    if (message == WM_NCDESTROY) {
        RemovePropW(window, kEditorFrameProperty);
        editor->childProc = nullptr;
    }
    return CallWindowProcW(original, window, message, wp, lp);
}

void ApplyEditorLayout(SettingsEditor& editor,double width,double textScale) {
    if(!editor.surface || !editor.preview.canvas) return;
    textScale=std::clamp(textScale,1.0,3.0);
    bool compact=textScale>1.35 || width<924*textScale;
    editor.surface.ColumnDefinitions().GetAt(0).Width({std::min(300.0,184*textScale),GridUnitType::Pixel});
    editor.surface.ColumnDefinitions().GetAt(2).Width({compact?0.0:420*textScale,GridUnitType::Pixel});
    editor.surface.RowDefinitions().GetAt(1).Height(compact
        ?GridLength{std::min(240.0,200+40*(textScale-1)),GridUnitType::Pixel}
        :GridLength{1,GridUnitType::Star});
    editor.surface.RowDefinitions().GetAt(2).Height(compact
        ?GridLength{1,GridUnitType::Star}:GridLength{0,GridUnitType::Pixel});
    Controls::Grid::SetColumn(editor.inspector,compact?1:2);
    Controls::Grid::SetRow(editor.inspector,compact?2:1);
    auto workspace=editor.content.FindName(L"PreviewWorkspace").as<FrameworkElement>();
    workspace.Margin(compact?Thickness{20,8,12,8}:Thickness{24,16,24,12});
    editor.preview.caption.Visibility(compact?Visibility::Collapsed:Visibility::Visible);
    double actionWidth=(compact?width-std::min(300.0,184*textScale):420*textScale)-44;
    bool stacked=actionWidth<320*textScale;
    Controls::Grid::SetRow(editor.reload,0);
    Controls::Grid::SetRow(editor.openFile,0);
    Controls::Grid::SetRow(editor.save,stacked?1:0);
    Controls::Grid::SetColumn(editor.save,stacked?0:2);
    Controls::Grid::SetColumnSpan(editor.save,stacked?3:1);
    editor.save.Margin({0,stacked?8.0:0.0,0,0});
    editor.reload.Margin({0,0,0,0});
    editor.openFile.Margin({8,0,8,0});
    if(editor.layoutScale!=textScale) {
        for(size_t i=0;i<editor.controls.size();++i) {
            auto kind=kSettingFields[i].kind;
            if(kind==SettingKind::Choice) editor.controls[i].input.MinWidth(152*textScale);
            else if(kind==SettingKind::Number) editor.controls[i].input.Width(64*textScale);
            else if(kind==SettingKind::Color) editor.controls[i].input.Width(105*textScale);
        }
        editor.layoutScale=textScale;
    }
    if(editor.compactLayout!=compact) {
        editor.compactLayout=compact;
        ApplyPreviewMetrics(editor,editor.preview.metrics);
    }
}

void LayoutEditor(SettingsEditor& editor) {
    if (!editor.child) return;
    RECT client{};
    GetClientRect(editor.window, &client);
    SetWindowPos(editor.child, nullptr, 0, 0, client.right, client.bottom,
                  SWP_NOZORDER | SWP_NOACTIVATE);
    ApplyEditorLayout(editor,client.right*96.0/editor.dpi,editor.systemColors.TextScaleFactor());
    UpdateEditorCaption(editor);
    UpdateEditorSurface(editor);
    UpdateEditorPreview(editor);
}

void FocusEditor(SettingsEditor& editor, Hosting::XamlSourceFocusNavigationReason reason) {
    // A hidden/not-yet-arranged island can immediately request focus back.
    if (editor.navigatingFocus) return;
    editor.navigatingFocus = true;
    struct Reset { bool& value; ~Reset() { value = false; } } reset{editor.navigatingFocus};
    if (GetFocus() == editor.window && editor.child) SetFocus(editor.child);
    editor.island.NavigateFocus(Hosting::XamlSourceFocusNavigationRequest(reason));
}

void CloseDiscardConfirm(SettingsEditor& editor) {
    if (!editor.confirmPanel) return;
    editor.confirmDiscard.revoke();
    editor.confirmKeep.revoke();
    editor.confirmLoaded.revoke();
    uint32_t index{};
    if (editor.root && editor.root.Children().IndexOf(editor.confirmPanel, index))
        editor.root.Children().RemoveAt(index);
    editor.confirmPanel = nullptr;
    editor.content.IsEnabled(true);
    if (editor.confirmMessage == WM_COMMAND) editor.reload.Focus(FocusState::Programmatic);
    else FocusEditor(editor, Hosting::XamlSourceFocusNavigationReason::First);
}

void ConfirmDiscard(SettingsEditor& editor, UINT message, WPARAM wp) {
    CloseDiscardConfirm(editor);
    editor.confirmMessage = message;
    editor.confirmParam = wp;
    editor.confirmPanel = Markup::XamlReader::Load(LR"XAML(
<Grid xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
      xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
      Background="#66000000" TabFocusNavigation="Cycle" AutomationProperties.Name="Discard unsaved changes?">
 <Border MaxWidth="520" Margin="24" Padding="24" CornerRadius="8"
         VerticalAlignment="Center" Background="{ThemeResource ApplicationPageBackgroundThemeBrush}">
  <StackPanel Spacing="12">
   <TextBlock Text="Discard unsaved changes?" FontSize="20" FontWeight="SemiBold" TextWrapping="Wrap"/>
   <TextBlock Text="Everything changed since the last save is lost." TextWrapping="Wrap"/>
   <Grid Margin="0,8,0,0">
    <Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width="8"/><ColumnDefinition/></Grid.ColumnDefinitions>
    <Button x:Name="Discard" Content="Discard changes" HorizontalAlignment="Stretch" MinHeight="40"/>
    <Button x:Name="Keep" Grid.Column="2" Content="Keep editing" HorizontalAlignment="Stretch" MinHeight="40"/>
   </Grid>
  </StackPanel>
 </Border>
</Grid>)XAML").as<Controls::Grid>();
    editor.confirmPanel.RequestedTheme(editor.content.RequestedTheme());
    auto discard = editor.confirmPanel.FindName(L"Discard").as<Controls::Button>();
    auto keep = editor.confirmPanel.FindName(L"Keep").as<Controls::Button>();
    editor.confirmDiscard = discard.Click(winrt::auto_revoke, [&editor](auto const&, auto const&) {
        GuardEditorEvent(L"confirm discard", [&] {
            CloseDiscardConfirm(editor);
            editor.dirty = false;
            PostMessageW(editor.window, editor.confirmMessage, editor.confirmParam, 0);
        });
    });
    editor.confirmKeep = keep.Click(winrt::auto_revoke, [&editor](auto const&, auto const&) {
        GuardEditorEvent(L"confirm keep", [&] { CloseDiscardConfirm(editor); });
    });
    editor.confirmLoaded = editor.confirmPanel.Loaded(winrt::auto_revoke, [keep](auto const&, auto const&) {
        GuardEditorEvent(L"confirm loaded", [&] { keep.Focus(FocusState::Keyboard); });
    });
    editor.root.Children().Append(editor.confirmPanel);
    editor.content.IsEnabled(false);
}

bool RouteEditorFrameInput(SettingsEditor& editor, MSG const& message) {
    if (message.message == WM_POINTERLEAVE || message.message == WM_MOUSELEAVE) {
        if (editor.framePointerOver) SendMessageW(editor.window, WM_NCMOUSELEAVE, 0, 0);
        return false;
    }
    bool pointer = message.message == WM_POINTERDOWN || message.message == WM_POINTERUP ||
                   message.message == WM_POINTERUPDATE;
    bool mouse = message.message >= WM_MOUSEMOVE && message.message <= WM_MBUTTONDBLCLK;
    if (!pointer && !mouse) return false;
    POINT point{short(LOWORD(message.lParam)), short(HIWORD(message.lParam))};
    if (!pointer) ClientToScreen(message.hwnd, &point);
    LPARAM position = MAKELPARAM(point.x, point.y);
    int hit = int(SendMessageW(editor.window, WM_NCHITTEST, 0, position));
    bool captured = GetCapture() == editor.window;
    // A XAML control holding the pointer has its InputSite capture it. The press that
    // started on it owns every message until the release, wherever that lands; routing
    // its caption-area messages to the frame leaves XAML waiting and eats the next press.
    if (!captured && GetCapture()) return false;
    if (!captured && (hit == HTCLIENT || hit == HTNOWHERE)) {
        if (editor.framePointerOver)
            SendMessageW(editor.window, WM_NCMOUSELEAVE, 0, 0);
        return false;
    }
    if (pointer) {
        // XAML's hidden InputSite receives mouse input as pointer messages.
        // Default processing promotes them to real mouse messages, updating the
        // native button state required by the caption move/snap loop.
        DefWindowProcW(message.hwnd, message.message, message.wParam, message.lParam);
        return true;
    }
    if (captured) {
        ScreenToClient(editor.window, &point);
        SendMessageW(editor.window, message.message, message.wParam, MAKELPARAM(point.x, point.y));
        return true;
    }
    UINT nativeMessage = message.message - WM_MOUSEMOVE + WM_NCMOUSEMOVE;
    if (message.message == WM_LBUTTONDOWN && hit == HTCAPTION) {
        // InputSite doesn't classify caption double-clicks. Use Windows' timing
        // and distance, then let DefWindowProc perform the native caption action.
        bool doubleClick = editor.captionClickTime &&
            message.time - editor.captionClickTime <= GetDoubleClickTime() &&
            std::abs(point.x-editor.captionClickPoint.x) <= GetSystemMetrics(SM_CXDOUBLECLK)/2 &&
            std::abs(point.y-editor.captionClickPoint.y) <= GetSystemMetrics(SM_CYDOUBLECLK)/2;
        editor.captionClickTime = doubleClick ? 0 : message.time;
        editor.captionClickPoint = point;
        if (doubleClick) nativeMessage = WM_NCLBUTTONDBLCLK;
    }
    RECT frame{};
    if (nativeMessage == WM_NCLBUTTONDOWN && hit == HTCAPTION &&
        GetWindowRect(editor.window, &frame) && frame.right > frame.left && frame.bottom > frame.top)
        editor.dragGrip = std::pair{double(point.x - frame.left) / (frame.right - frame.left),
                                    double(point.y - frame.top) / (frame.bottom - frame.top)};
    if (nativeMessage == WM_NCLBUTTONDOWN && hit >= HTLEFT && hit <= HTBOTTOMRIGHT &&
        GetWindowRect(editor.window, &frame))
        editor.sizeGrip = std::pair{hit, RECT{point.x - frame.left, point.y - frame.top,
                                              frame.right - point.x, frame.bottom - point.y}};
    SendMessageW(editor.window, nativeMessage, hit, position);
    editor.dragGrip.reset();
    editor.sizeGrip.reset();
    if (auto cursor = EditorSizingCursor(hit); cursor && nativeMessage == WM_NCMOUSEMOVE) SetCursor(cursor);
    return true;
}

void CreateEditorContent(SettingsEditor& editor) {
    editor.content = Markup::XamlReader::Load(LR"XAML(
<UserControl xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
             xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml" IsTabStop="False" Background="Transparent">
<Grid x:Name="EditorSurface" Background="{ThemeResource ApplicationPageBackgroundThemeBrush}">
  <Grid.Resources>
    <Style x:Key="CaptionButtonStyle" TargetType="Button">
      <Setter Property="MinHeight" Value="0"/>
      <Setter Property="HorizontalContentAlignment" Value="Center"/>
      <Setter Property="VerticalContentAlignment" Value="Center"/>
      <Setter Property="UseSystemFocusVisuals" Value="True"/>
      <Setter Property="Template">
        <Setter.Value>
          <ControlTemplate TargetType="Button">
            <Grid Background="Transparent">
              <VisualStateManager.VisualStateGroups>
                <VisualStateGroup x:Name="CommonStates">
                  <VisualState x:Name="Normal"/>
                  <VisualState x:Name="PointerOver"/>
                  <VisualState x:Name="Pressed"/>
                  <VisualState x:Name="Disabled">
                    <VisualState.Setters><Setter Target="Presenter.Opacity" Value="0.4"/></VisualState.Setters>
                  </VisualState>
                </VisualStateGroup>
              </VisualStateManager.VisualStateGroups>
              <Border Background="{TemplateBinding Background}" CornerRadius="{TemplateBinding CornerRadius}"/>
              <ContentPresenter x:Name="Presenter" Content="{TemplateBinding Content}"
                  ContentTemplate="{TemplateBinding ContentTemplate}" Foreground="{TemplateBinding Foreground}"
                  HorizontalAlignment="{TemplateBinding HorizontalContentAlignment}"
                  VerticalAlignment="{TemplateBinding VerticalContentAlignment}"/>
            </Grid>
          </ControlTemplate>
        </Setter.Value>
      </Setter>
    </Style>
    <Style TargetType="Button">
      <Setter Property="MinHeight" Value="36"/>
      <Setter Property="Padding" Value="12,8"/>
      <Setter Property="CornerRadius" Value="8"/>
      <Setter Property="UseSystemFocusVisuals" Value="True"/>
    </Style>
    <Style TargetType="ComboBox">
      <Setter Property="MinHeight" Value="36"/>
      <Setter Property="CornerRadius" Value="8"/>
    </Style>
    <Style TargetType="TextBox">
      <Setter Property="MinHeight" Value="32"/>
      <Setter Property="CornerRadius" Value="8"/>
    </Style>
  </Grid.Resources>
  <Grid.RowDefinitions>
    <RowDefinition Height="48"/><RowDefinition/><RowDefinition Height="0"/>
  </Grid.RowDefinitions>
  <Grid.ColumnDefinitions>
    <ColumnDefinition Width="184"/><ColumnDefinition/><ColumnDefinition Width="420"/>
  </Grid.ColumnDefinitions>
  <Grid x:Name="EditorBodySource" Grid.RowSpan="3" Grid.ColumnSpan="3" IsHitTestVisible="False"
        Background="{ThemeResource ApplicationPageBackgroundThemeBrush}">
    <Border x:Name="EditorBodyBackdrop"/>
    <Border x:Name="EditorBodyMaterial"/>
  </Grid>
  <Grid x:Name="EditorLiquid" Grid.RowSpan="3" Grid.ColumnSpan="3" IsHitTestVisible="False"/>

  <Border x:Name="EditorSidebar" Grid.RowSpan="3" CornerRadius="32"
          Margin="12,12,0,12" Padding="8,18,8,16"
          Background="{ThemeResource SystemControlBackgroundAltHighBrush}">
    <Grid>
      <Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
      <StackPanel x:Name="EditorHeader" Spacing="6" Margin="10,0,10,20" IsHitTestVisible="False">
        <FontIcon x:Name="EditorMark" Glyph="&#xE7F4;" FontSize="24" HorizontalAlignment="Left"/>
        <TextBlock Text="Ultrawide" FontSize="20" FontWeight="SemiBold" TextWrapping="Wrap" Margin="0,4,0,0"/>
        <TextBlock Text="Taskbar settings" FontSize="12" TextWrapping="Wrap"/>
      </StackPanel>
      <ListBox x:Name="Navigation" Grid.Row="1" Margin="-8,-4,-8,-4" Background="Transparent" BorderThickness="0"
               SelectedIndex="0" AutomationProperties.Name="Settings pages">
        <ListBox.ItemsPanel><ItemsPanelTemplate><StackPanel Margin="8,4,8,4"/></ItemsPanelTemplate></ListBox.ItemsPanel>
        <ListBox.Resources>
          <!-- Glass mode only: the lens draws every state, and the inbox ListBoxItem template
               would fill a square over it. -->
          <Style x:Key="GlassNavItem" TargetType="ListBoxItem">
            <Setter Property="UseSystemFocusVisuals" Value="True"/>
            <Setter Property="HorizontalContentAlignment" Value="Left"/>
            <Setter Property="VerticalContentAlignment" Value="Center"/>
            <Setter Property="Template">
              <Setter.Value>
                <ControlTemplate TargetType="ListBoxItem">
                  <Grid Background="Transparent">
                    <VisualStateManager.VisualStateGroups>
                      <VisualStateGroup x:Name="CommonStates">
                        <VisualState x:Name="Normal"/>
                        <VisualState x:Name="Selected"/>
                        <VisualState x:Name="SelectedUnfocused"/>
                        <VisualState x:Name="PointerOver"/>
                        <VisualState x:Name="SelectedPointerOver"/>
                        <VisualState x:Name="Pressed"/>
                        <VisualState x:Name="SelectedPressed"/>
                        <VisualState x:Name="Disabled">
                          <VisualState.Setters><Setter Target="Presenter.Opacity" Value="0.4"/></VisualState.Setters>
                        </VisualState>
                      </VisualStateGroup>
                    </VisualStateManager.VisualStateGroups>
                    <ContentPresenter x:Name="Presenter" Content="{TemplateBinding Content}"
                        ContentTemplate="{TemplateBinding ContentTemplate}" Foreground="{TemplateBinding Foreground}"
                        Margin="{TemplateBinding Padding}"
                        HorizontalAlignment="{TemplateBinding HorizontalContentAlignment}"
                        VerticalAlignment="{TemplateBinding VerticalContentAlignment}"/>
                  </Grid>
                </ControlTemplate>
              </Setter.Value>
            </Setter>
          </Style>
        </ListBox.Resources>
        <ListBoxItem Padding="10" MinHeight="44" CornerRadius="10" Margin="0,0,0,5" AutomationProperties.Name="Taskbar">
          <Grid>
            <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition/></Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE790;" FontSize="15" Margin="0,0,10,0"/>
            <TextBlock Grid.Column="1" Text="Taskbar" FontSize="13" TextWrapping="Wrap"/>
          </Grid>
        </ListBoxItem>
        <ListBoxItem Padding="10" MinHeight="44" CornerRadius="10" Margin="0,0,0,5" AutomationProperties.Name="Liquid glass">
          <Grid>
            <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition/></Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE81E;" FontSize="15" Margin="0,0,10,0"/>
            <TextBlock Grid.Column="1" Text="Liquid glass" FontSize="13" TextWrapping="Wrap"/>
          </Grid>
        </ListBoxItem>
        <ListBoxItem Padding="10" MinHeight="44" CornerRadius="10" AutomationProperties.Name="Tray icons">
          <Grid>
            <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition/></Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE91B;" FontSize="15" Margin="0,0,10,0"/>
            <TextBlock Grid.Column="1" Text="Tray icons" FontSize="13" TextWrapping="Wrap"/>
          </Grid>
        </ListBoxItem>
        <ListBoxItem Padding="10" MinHeight="44" CornerRadius="10" AutomationProperties.Name="Settings UI">
          <Grid>
            <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition/></Grid.ColumnDefinitions>
            <FontIcon Glyph="&#xE713;" FontSize="15" Margin="0,0,10,0"/>
            <TextBlock Grid.Column="1" Text="Settings UI" FontSize="13" TextWrapping="Wrap"/>
          </Grid>
        </ListBoxItem>
      </ListBox>
    </Grid>
  </Border>

  <Grid x:Name="PreviewWorkspace" Grid.Row="1" Grid.Column="1" Margin="24,16,24,12">
    <Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
    <Grid>
      <Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
      <StackPanel Spacing="6" Margin="0,0,12,0">
        <TextBlock Text="Preview" FontSize="20" FontWeight="SemiBold" TextWrapping="Wrap"/>
        <TextBlock x:Name="PreviewCaption" Text="Windows app samples" FontSize="12"/>
      </StackPanel>
      <HyperlinkButton x:Name="PreviewRefresh" Grid.Column="1" Content="Refresh" Padding="4,0" MinHeight="32"
                       HorizontalAlignment="Right" VerticalAlignment="Top"
                       ToolTipService.ToolTip="Measure the taskbar on this monitor"/>
    </Grid>
    <Viewbox Grid.Row="1" Stretch="Uniform" HorizontalAlignment="Stretch" VerticalAlignment="Center">
      <Canvas x:Name="PreviewCanvas" Width="640" Height="420" IsHitTestVisible="False" FlowDirection="LeftToRight"
              AutomationProperties.Name="Taskbar appearance preview" AutomationProperties.AccessibilityView="Raw">
        <Image x:Name="PreviewBackdrop" Width="640" Height="420" AutomationProperties.AccessibilityView="Raw"/>
        <Border x:Name="PreviewMaterial" Width="544" Height="48" Canvas.Left="48"/>
        <Grid x:Name="PreviewLiquid" Width="640" Height="420"/>
      </Canvas>
    </Viewbox>
    <StackPanel Grid.Row="2" Spacing="6" Margin="0,8,0,0">
      <TextBlock x:Name="PreviewMeasurement" Text="Measuring taskbar…" FontSize="12" TextWrapping="Wrap"
                 IsTextSelectionEnabled="True" Typography.NumeralAlignment="Tabular" AutomationProperties.LiveSetting="Polite"/>
    </StackPanel>
  </Grid>

  <Border x:Name="EditorInspector" Grid.Row="1" Grid.Column="2" Margin="0,8,12,12"
          CornerRadius="32" Background="{ThemeResource SystemControlBackgroundAltHighBrush}">
    <Grid>
    <Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/><RowDefinition/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
    <Border x:Name="EditorSearchHost" Margin="16,14,16,8" CornerRadius="20" MinHeight="40" Padding="14,0,6,0">
      <Grid>
        <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
        <FontIcon x:Name="EditorSearchIcon" Glyph="&#xE721;" FontSize="14" Opacity="0.7"
                  VerticalAlignment="Center" Margin="0,0,8,0" IsHitTestVisible="False"/>
        <TextBox x:Name="EditorSearch" Grid.Column="1" PlaceholderText="Search settings…"
                 BorderThickness="0" VerticalAlignment="Center"
                 Padding="0,6,0,6" MinHeight="32" FontSize="13"
                 AutomationProperties.Name="Search settings"/>
        <Button x:Name="EditorSearchClear" Grid.Column="2" Width="28" Height="28" MinWidth="0" MinHeight="0"
                Padding="0" CornerRadius="14" Background="Transparent" BorderThickness="0"
                VerticalAlignment="Center" Visibility="Collapsed"
                AutomationProperties.Name="Clear search" ToolTipService.ToolTip="Clear search">
          <FontIcon Glyph="&#xE711;" FontSize="11"/>
        </Button>
      </Grid>
    </Border>
    <Border x:Name="ShaderStatusBar" Grid.Row="1" Margin="16,0,16,8" Padding="12,10" CornerRadius="14"
            BorderThickness="1" Visibility="Collapsed">
      <StackPanel Spacing="8">
        <Grid>
          <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition/></Grid.ColumnDefinitions>
          <ProgressRing x:Name="ShaderProgressRing" AutomationProperties.AccessibilityView="Raw" Width="20" Height="20" IsActive="False" Margin="0,0,10,0" VerticalAlignment="Center"/>
          <TextBlock x:Name="ShaderStatusText" Typography.NumeralAlignment="Tabular" Grid.Column="1" FontSize="12" FontWeight="SemiBold" TextWrapping="Wrap"
                     VerticalAlignment="Center" AutomationProperties.LiveSetting="Polite"/>
        </Grid>
        <ProgressBar x:Name="ShaderProgressBar" Height="4" AutomationProperties.Name="Liquid glass shaders compiled"/>
      </StackPanel>
    </Border>
    <ScrollViewer x:Name="SettingsScroll" Grid.Row="2"
                  VerticalScrollBarVisibility="Auto" HorizontalScrollBarVisibility="Disabled"
                  HorizontalContentAlignment="Stretch" IsTabStop="False">
      <Grid>
        <Grid x:Name="SettingsGlass" IsHitTestVisible="False"/>
        <StackPanel x:Name="SettingsPagesHost" Margin="16,12,16,20">
          <StackPanel x:Name="AppearancePage">
            <TextBlock Text="Taskbar appearance" FontSize="20" FontWeight="SemiBold" TextWrapping="Wrap" Margin="0,0,0,8"/>
            <TextBlock Text="Shape your dock and choose how its content looks." FontSize="12" TextWrapping="Wrap"/>
            <StackPanel x:Name="AppearanceFields"/>
          </StackPanel>
          <StackPanel x:Name="LiquidPage" Visibility="Collapsed">
            <TextBlock Text="Liquid glass" FontSize="20" FontWeight="SemiBold" TextWrapping="Wrap" Margin="0,0,0,8"/>
            <TextBlock Text="Tune the light, depth, and finish." FontSize="12" TextWrapping="Wrap"/>
            <TextBlock x:Name="LiquidHint" TextWrapping="Wrap" FontSize="12" Margin="0,12,0,12"/>
            <Button x:Name="EnableLiquid" Content="Preview Liquid glass" HorizontalAlignment="Left"/>
            <StackPanel x:Name="LiquidFields"/>
          </StackPanel>
          <StackPanel x:Name="TrayPage" Visibility="Collapsed">
            <TextBlock Text="Tray icons" FontSize="20" FontWeight="SemiBold" TextWrapping="Wrap" Margin="0,0,0,8"/>
            <TextBlock Text="Unify icon colors or choose your own artwork." FontSize="12" TextWrapping="Wrap" Margin="0,0,0,16"/>
            <StackPanel x:Name="TrayFields"/>
            <StackPanel x:Name="TrayAppsSection">
              <TextBlock Text="App tray icons" FontSize="14" FontWeight="SemiBold" TextWrapping="Wrap" Margin="0,16,0,12"/>
              <TextBlock x:Name="TrayStatus" FontSize="12" TextWrapping="Wrap" Margin="0,0,0,12" AutomationProperties.LiveSetting="Polite"/>
              <StackPanel x:Name="TrayList"/>
            </StackPanel>
          </StackPanel>
          <StackPanel x:Name="UiPage" Visibility="Collapsed">
            <TextBlock Text="Settings UI" FontSize="20" FontWeight="SemiBold" TextWrapping="Wrap" Margin="0,0,0,8"/>
            <TextBlock Text="Customize the window’s glass surfaces."
                       FontSize="12" TextWrapping="Wrap"/>
            <TextBlock x:Name="UiHint" TextWrapping="Wrap" FontSize="12" Margin="0,12,0,0" Visibility="Collapsed"/>
            <StackPanel x:Name="UiFields"/>
          </StackPanel>
          <TextBlock x:Name="SearchEmpty" FontSize="13" TextWrapping="Wrap" Margin="4,16,4,0"
                     Visibility="Collapsed" AutomationProperties.LiveSetting="Polite"/>
        </StackPanel>
      </Grid>
    </ScrollViewer>
  <Border x:Name="EditorFooter" Grid.Row="3" Margin="16,12,16,16">
    <StackPanel Spacing="12">
      <TextBlock x:Name="Status" TextWrapping="Wrap" FontSize="12" VerticalAlignment="Center"
                 AutomationProperties.LiveSetting="Polite"/>
      <Grid x:Name="EditorActions">
        <Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
        <Grid.ColumnDefinitions><ColumnDefinition Width="Auto"/><ColumnDefinition Width="Auto"/><ColumnDefinition/></Grid.ColumnDefinitions>
        <Button x:Name="Reload" Content="Reread file" ToolTipService.ToolTip="Reread settings.toml from disk. Unsaved changes ask before they are discarded."/>
        <Button x:Name="OpenFile" Grid.Column="1" Content="Open TOML" Margin="8,0,8,0"/>
        <Button x:Name="Save" Grid.Column="2" Content="Save &amp; apply" FontWeight="SemiBold" HorizontalAlignment="Right"
                 ToolTipService.ToolTip="Save and apply (Ctrl+S)"/>
      </Grid>
    </StackPanel>
  </Border>
    </Grid>
  </Border>

  <!-- Last in source, so the reading order is sidebar, preview, settings, then the window buttons. -->
  <Grid x:Name="EditorTitlebar" Grid.Column="1" Grid.ColumnSpan="2" Background="Transparent">
    <StackPanel Orientation="Horizontal" HorizontalAlignment="Right" VerticalAlignment="Top">
      <Button x:Name="MinimizeWindow" Style="{StaticResource CaptionButtonStyle}" Width="46" Height="44" MinWidth="0" Padding="0"
              CornerRadius="0" Background="Transparent" BorderThickness="0"
              AutomationProperties.Name="Minimize" ToolTipService.ToolTip="Minimize">
        <FontIcon Glyph="&#xE921;" FontSize="11"/>
      </Button>
      <Button x:Name="MaximizeWindow" Style="{StaticResource CaptionButtonStyle}" Width="46" Height="44" MinWidth="0" Padding="0"
              CornerRadius="0" Background="Transparent" BorderThickness="0"
              AutomationProperties.Name="Maximize" ToolTipService.ToolTip="Maximize">
        <FontIcon x:Name="MaximizeGlyph" Glyph="&#xE922;" FontSize="11"/>
      </Button>
      <Button x:Name="CloseWindow" Style="{StaticResource CaptionButtonStyle}" Width="46" Height="44" MinWidth="0" Padding="0"
              CornerRadius="0" Background="Transparent" BorderThickness="0"
              AutomationProperties.Name="Close" ToolTipService.ToolTip="Close">
        <FontIcon Glyph="&#xE8BB;" FontSize="11"/>
      </Button>
    </StackPanel>
  </Grid>
</Grid>
</UserControl>)XAML").as<Controls::UserControl>();
    auto find = [&](PCWSTR name) { return editor.content.FindName(name); };
    editor.surface = find(L"EditorSurface").as<Controls::Grid>();
    editor.header = find(L"EditorHeader").as<FrameworkElement>();
    editor.liquidBackground = find(L"EditorLiquid").as<Controls::Grid>();
    editor.bodySource = find(L"EditorBodySource").as<Controls::Grid>();
    editor.bodyMaterial = find(L"EditorBodyMaterial").as<Controls::Border>();
    auto sourceVisual = Hosting::ElementCompositionPreview::GetElementVisual(editor.bodySource);
    auto compositor = sourceVisual.Compositor();
    editor.bodySurface = compositor.CreateVisualSurface();
    editor.bodySurface.SourceVisual(sourceVisual);
    editor.bodySample = compositor.CreateSpriteVisual();
    editor.bodySample.Brush(compositor.CreateSurfaceBrush(editor.bodySurface));
    editor.bodyBackdrop = compositor.CreateSpriteVisual();
    Hosting::ElementCompositionPreview::SetElementChildVisual(
        find(L"EditorBodyBackdrop").as<Controls::Border>(), editor.bodyBackdrop);
    sourceVisual.Opacity(0);
    editor.sidebar = find(L"EditorSidebar").as<Controls::Border>();
    editor.inspector = find(L"EditorInspector").as<Controls::Border>();
    editor.footer = find(L"EditorFooter").as<Controls::Border>();
    editor.captionButtons = {find(L"MinimizeWindow").as<Controls::Button>(),
                             find(L"MaximizeWindow").as<Controls::Button>(),
                             find(L"CloseWindow").as<Controls::Button>()};
    editor.maximizeGlyph = find(L"MaximizeGlyph").as<Controls::FontIcon>();
    for (size_t i = 0; i < editor.captionButtons.size(); ++i)
        editor.captionPressedTokens[i] = editor.captionButtons[i].RegisterPropertyChangedCallback(
            Controls::Primitives::ButtonBase::IsPressedProperty(),
            [&editor](auto const&, auto const&) {
                GuardEditorEvent(L"caption state", [&] { UpdateEditorCaption(editor); });
            });
    for (size_t i = 0; i < editor.captionButtons.size(); ++i)
        editor.captionClicks[i] = editor.captionButtons[i].Click(winrt::auto_revoke,
            [&editor, i](auto const&, auto const&) {
                GuardEditorEvent(L"caption click", [&] {
                    UINT command = i == 0 ? SC_MINIMIZE : i == 2 ? SC_CLOSE :
                        IsZoomed(editor.window) ? SC_RESTORE : SC_MAXIMIZE;
                    PostMessageW(editor.window, WM_SYSCOMMAND, command, 0);
                });
            });
    editor.navigation = find(L"Navigation").as<Controls::ListBox>();
    editor.scroll = find(L"SettingsScroll").as<Controls::ScrollViewer>();
    editor.contentLayer = find(L"SettingsGlass").as<Controls::Grid>();
    editor.searchHost = find(L"EditorSearchHost").as<Controls::Border>();
    editor.search = find(L"EditorSearch").as<Controls::TextBox>();
    editor.searchClear = find(L"EditorSearchClear").as<Controls::Button>();
    editor.searchEmpty = find(L"SearchEmpty").as<Controls::TextBlock>();
    editor.trayAppsSection = find(L"TrayAppsSection").as<Controls::StackPanel>();
    Automation::AutomationProperties::SetAcceleratorKey(editor.search, L"Ctrl+F");
    editor.pages = {find(L"AppearancePage").as<Controls::StackPanel>(),
                    find(L"LiquidPage").as<Controls::StackPanel>(),
                    find(L"TrayPage").as<Controls::StackPanel>(),
                    find(L"UiPage").as<Controls::StackPanel>()};
    editor.status = find(L"Status").as<Controls::TextBlock>();
    editor.shaderStatusBar = find(L"ShaderStatusBar").as<Controls::Border>();
    editor.shaderProgressRing = find(L"ShaderProgressRing").as<Controls::ProgressRing>();
    editor.shaderProgressBar = find(L"ShaderProgressBar").as<Controls::ProgressBar>();
    editor.shaderStatusText = find(L"ShaderStatusText").as<Controls::TextBlock>();
    editor.save = find(L"Save").as<Controls::Button>();
    Automation::AutomationProperties::SetAcceleratorKey(editor.save, L"Ctrl+S");
    editor.reload = find(L"Reload").as<Controls::Button>();
    editor.openFile = find(L"OpenFile").as<Controls::Button>();
    editor.enableLiquid = find(L"EnableLiquid").as<Controls::Button>();
    editor.liquidHint = find(L"LiquidHint").as<Controls::TextBlock>();
    editor.uiHint = find(L"UiHint").as<Controls::TextBlock>();
    auto appearance = find(L"AppearanceFields").as<Controls::StackPanel>();
    auto liquid = find(L"LiquidFields").as<Controls::StackPanel>();
    editor.liquidFields = liquid;
    auto tray = find(L"TrayFields").as<Controls::StackPanel>();
    auto ui = find(L"UiFields").as<Controls::StackPanel>();
    editor.trayList = find(L"TrayList").as<Controls::StackPanel>();
    editor.trayStatus = find(L"TrayStatus").as<Controls::TextBlock>();
    std::optional<EditorSyncGuard> initSync(std::in_place, editor);
    std::array<Controls::StackPanel, 4> containers{appearance, liquid, tray, ui};
    auto targets = containers;
    std::array<Controls::Primitives::ToggleButton, 4> disclosures{nullptr, nullptr, nullptr, nullptr};
    std::array<Controls::StackPanel, 4> disclosureBodies{nullptr, nullptr, nullptr, nullptr};
    std::array<Controls::TextBlock, 4> sectionTitles{nullptr, nullptr, nullptr, nullptr};
    for (size_t i = 0; i < std::size(kSettingFields); ++i) {
        auto const& field = kSettingFields[i];
        auto& control = editor.controls[i];
        auto fields = targets[field.page];
        PCWSTR section = field.section;
        if (section) {
            fields = containers[field.page];
            disclosures[field.page] = nullptr;
            disclosureBodies[field.page] = nullptr;
            sectionTitles[field.page] = nullptr;
            if (field.page == 0 && i == FieldIndex(L"highlight.blobSize")) {
                EditorSection group;
                group.page = field.page;
                group.title = section;
                group.header = Controls::Primitives::ToggleButton();
                group.header.IsChecked(false);
                group.header.HorizontalAlignment(HorizontalAlignment::Stretch);
                group.header.HorizontalContentAlignment(HorizontalAlignment::Left);
                group.header.MinHeight(40);
                group.header.Padding({12, 8, 12, 8});
                group.header.Margin({0, 12, 0, 6});
                group.header.CornerRadius({8, 8, 8, 8});
                group.header.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                Automation::AutomationProperties::SetName(group.header, std::wstring(section) + L" settings");
                group.body = Controls::StackPanel();
                size_t index = editor.sections.size();
                group.checked = group.header.Checked(winrt::auto_revoke, [&editor, index](auto const&, auto const&) {
                    GuardEditorEvent(L"section checked", [&] {
                        UpdateEditorSection(editor.sections[index]);
                        UpdateEditorSurface(editor);
                    });
                });
                group.unchecked = group.header.Unchecked(winrt::auto_revoke, [&editor, index](auto const&, auto const&) {
                    GuardEditorEvent(L"section unchecked", [&] {
                        UpdateEditorSection(editor.sections[index]);
                        UpdateEditorSurface(editor);
                    });
                });
                UpdateEditorSection(group);
                fields.Children().Append(group.header);
                fields.Children().Append(group.body);
                fields = group.body;
                disclosures[field.page] = group.header;
                disclosureBodies[field.page] = group.body;
                editor.sections.push_back(std::move(group));
            } else {
                Controls::TextBlock title;
                title.Text(section);
                title.FontSize(14);
                title.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
                title.TextWrapping(TextWrapping::Wrap);
                title.Margin({0, 24, 0, 10});
                fields.Children().Append(title);
                sectionTitles[field.page] = title;
            }
            targets[field.page] = fields;
        }
        control.disclosure = disclosures[field.page];
        control.disclosureBody = disclosureBodies[field.page];
        control.sectionTitle = sectionTitles[field.page];
        auto card = Markup::XamlReader::Load(LR"XAML(
<Border xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
        xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
        CornerRadius="10" Padding="12,10" Margin="0,0,0,6"
        Background="{ThemeResource SystemControlBackgroundChromeMediumLowBrush}">
  <Grid x:Name="Row">
    <Grid.RowDefinitions><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/><RowDefinition Height="Auto"/></Grid.RowDefinitions>
    <Grid.ColumnDefinitions><ColumnDefinition/><ColumnDefinition Width="Auto"/></Grid.ColumnDefinitions>
    <StackPanel VerticalAlignment="Center" Margin="0,0,10,0" Spacing="2">
      <TextBlock x:Name="Label" FontSize="13" TextWrapping="Wrap"/>
      <TextBlock x:Name="Help" FontSize="12" TextWrapping="Wrap" Visibility="Collapsed"
                 Foreground="{ThemeResource SystemControlForegroundBaseMediumBrush}"/>
    </StackPanel>
  </Grid>
</Border>)XAML").as<Controls::Border>();
        control.card = card;
        control.row = card.FindName(L"Row").as<Controls::Grid>();
        auto label = card.FindName(L"Label").as<Controls::TextBlock>();
        label.Text(field.label);
        FrameworkElement cell = nullptr;
        if (field.kind == SettingKind::Choice) {
            Controls::ComboBox choice;
            choice.MinWidth(152); choice.HorizontalAlignment(HorizontalAlignment::Right);
            for (auto const& item : field.choices) choice.Items().Append(winrt::box_value(item.label));
            control.input = choice;
            control.selection = choice.SelectionChanged(winrt::auto_revoke,
                [&editor](auto const&, auto const&) {
                    GuardEditorEvent(L"choice changed", [&] { EditorChanged(editor); });
                });
        } else if (field.kind == SettingKind::Segmented) {
            auto list = Markup::XamlReader::Load(LR"XAML(
<ListBox xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
         Padding="2" CornerRadius="8" BorderThickness="0" FontSize="13"
         ScrollViewer.VerticalScrollMode="Disabled" ScrollViewer.VerticalScrollBarVisibility="Disabled">
  <ListBox.Template>
    <ControlTemplate TargetType="ListBox">
      <Border Background="{TemplateBinding Background}" BorderBrush="{TemplateBinding BorderBrush}"
              BorderThickness="{TemplateBinding BorderThickness}" CornerRadius="{TemplateBinding CornerRadius}"
              Padding="{TemplateBinding Padding}">
        <ItemsPresenter/>
      </Border>
    </ControlTemplate>
  </ListBox.Template>
  <ListBox.ItemsPanel><ItemsPanelTemplate><StackPanel Orientation="Horizontal"/></ItemsPanelTemplate></ListBox.ItemsPanel>
</ListBox>)XAML").as<Controls::ListBox>();
            for (auto const& item : field.choices) {
                Controls::ListBoxItem segment;
                segment.Content(winrt::box_value(item.label));
                segment.Padding({12, 5, 12, 5});
                segment.MinHeight(0);
                segment.CornerRadius({6, 6, 6, 6});
                segment.HorizontalContentAlignment(HorizontalAlignment::Center);
                list.Items().Append(segment);
            }
            control.input = list;
            control.knob = {1, 1};
            control.selection = list.SelectionChanged(winrt::auto_revoke,
                [&editor, i](auto const&, auto const& args) {
                    GuardEditorEvent(L"segment changed", [&] {
                        auto& control = editor.controls[i];
                        auto list = control.input.as<Controls::ListBox>();
                        if (list.SelectedIndex() < 0) {
                            if (args.RemovedItems().Size()) list.SelectedItem(args.RemovedItems().GetAt(0));
                            return;
                        }
                        if (editor.syncing || control.segmentCard.Width <= 0) {
                            control.knob = {1, 1};
                        } else {
                            control.segmentFrom = control.segmentCard;
                            control.knob = {0, 1, 0};
                            StartEditorMotion(editor);
                        }
                        EditorChanged(editor);
                    });
                });
        } else if (field.kind == SettingKind::Toggle) {
            Controls::ToggleSwitch toggle;
            toggle.OnContent(winrt::box_value(L""));
            toggle.OffContent(winrt::box_value(L""));
            toggle.MinWidth(0);
            control.input = toggle;
            control.toggled = toggle.Toggled(winrt::auto_revoke,
                [&editor, i](auto const&, auto const&) {
                    GuardEditorEvent(L"toggle changed", [&] {
                        auto& knob = editor.controls[i].knob;
                        float on = editor.controls[i].input.as<Controls::ToggleSwitch>().IsOn();
                        if (editor.syncing) knob = {on, on};
                        else { knob.Retarget(on); StartEditorMotion(editor); }
                        EditorChanged(editor);
                        if (kSettingFields[i].page == 2 && !editor.syncing) RebuildTrayRows(editor);
                    });
                });
        } else if (field.kind == SettingKind::Color) {
            Controls::TextBox color;
            color.Width(105);
            color.MaxLength(7);
            color.PlaceholderText(L"#RRGGBB");
            control.input = color;
            control.swatch = Controls::Border();
            control.swatch.Width(16); control.swatch.Height(16);
            control.swatch.CornerRadius({4, 4, 4, 4});
            control.swatch.VerticalAlignment(VerticalAlignment::Center);
            Controls::StackPanel pair; pair.Orientation(Controls::Orientation::Horizontal); pair.Spacing(8);
            pair.VerticalAlignment(VerticalAlignment::Center);
            pair.Children().Append(control.swatch); pair.Children().Append(color);
            cell = pair;
            control.textChanged = color.TextChanging(winrt::auto_revoke,
                [&editor](auto const&, auto const&) {
                    GuardEditorEvent(L"color changed", [&] { EditorChanged(editor); });
                });
        } else {
            Controls::TextBox number;
            number.Width(64);
            number.MaxLength(12);
            number.TextAlignment(TextAlignment::Right);
            Input::InputScope scope; Input::InputScopeName name;
            name.NameValue(Input::InputScopeNameValue::Number);
            scope.Names().Append(name); number.InputScope(scope);
            Documents::Typography::SetNumeralAlignment(number, FontNumeralAlignment::Tabular);
            control.input = number;
            control.slider = Controls::Slider();
            control.slider.Minimum(field.minimum / field.displayDivisor);
            control.slider.Maximum(field.maximum / field.displayDivisor);
            control.slider.StepFrequency(1 / field.displayDivisor);
            control.slider.Margin({0, 4, 0, 0});
            Controls::Grid::SetRow(control.slider, 1);
            Controls::Grid::SetColumnSpan(control.slider, 2);
            Automation::AutomationProperties::SetName(control.slider, field.label);
            control.row.Children().Append(control.slider);
            control.textChanged = number.TextChanging(winrt::auto_revoke,
                [&editor, i](auto const&, auto const&) {
                    GuardEditorEvent(L"number changed", [&] {
                        if (editor.syncing) return;
                        auto const& c = editor.controls[i];
                        int value{};
                        {
                            EditorSyncGuard guard(editor);
                            if (EditorNumber(c.input.as<Controls::TextBox>(), kSettingFields[i], value))
                                c.slider.Value(value / kSettingFields[i].displayDivisor);
                        }
                        EditorChanged(editor);
                    });
                });
            control.valueChanged = control.slider.ValueChanged(winrt::auto_revoke,
                [&editor, i](auto const&, auto const&) {
                    GuardEditorEvent(L"slider changed", [&] {
                        if (editor.syncing) return;
                        auto const& c = editor.controls[i];
                        {
                            EditorSyncGuard guard(editor);
                            auto const& definition = kSettingFields[i];
                            c.input.as<Controls::TextBox>().Text(EditorNumberText(
                                static_cast<int>(std::lround(c.slider.Value() * definition.displayDivisor)), definition));
                        }
                        EditorChanged(editor);
                    });
                });
        }
        if (!cell) cell = control.input;
        Controls::Grid::SetColumn(cell, 1);
        if (field.kind == SettingKind::Segmented) {
            Controls::Grid::SetColumn(cell, 0); Controls::Grid::SetColumnSpan(cell, 2); Controls::Grid::SetRow(cell, 1);
            cell.HorizontalAlignment(HorizontalAlignment::Left); cell.Margin({0, 8, 0, 0});
        }
        control.input.VerticalAlignment(VerticalAlignment::Center);
        Automation::AutomationProperties::SetName(control.input, field.label);
        Automation::AutomationProperties::SetAutomationId(control.input, field.key);
        PCWSTR help = field.help ? field.help : field.mirrorOf ? SettingDefinition(field.mirrorOf).help : nullptr;
        control.helpLine = card.FindName(L"Help").as<Controls::TextBlock>();
        control.helpBrush = control.helpLine.Foreground();
        if (help) {
            Automation::AutomationProperties::SetHelpText(control.input, help);
            control.help=help;
        }
        control.row.Children().Append(cell);
        if(field.kind==SettingKind::Number || field.kind==SettingKind::Color) {
            control.error=Controls::TextBlock();
            control.error.FontSize(12);control.error.TextWrapping(TextWrapping::Wrap);
            control.error.Margin({0,6,0,0});control.error.Visibility(Visibility::Collapsed);
            Automation::AutomationProperties::SetLiveSetting(control.error,Automation::Peers::AutomationLiveSetting::Polite);
            Controls::Grid::SetRow(control.error,2);Controls::Grid::SetColumnSpan(control.error,2);
            control.row.Children().Append(control.error);
        }
        if (std::wstring_view(field.key) == L"tray.enabled") {
            editor.trayEnabled = control.input.as<Controls::ToggleSwitch>();
            fields.Children().InsertAt(0, card);
        } else fields.Children().Append(card);
    }
    editor.searchChanged = editor.search.TextChanged(winrt::auto_revoke,
        [&editor](auto const&, auto const&) {
            GuardEditorEvent(L"search changed", [&] {
                if (editor.syncing) return;
                UpdateEditorEnabled(editor);
                editor.scroll.ChangeView(nullptr, 0.0, nullptr, true);
                UpdateEditorSurface(editor);
            });
        });
    editor.searchClearClick = editor.searchClear.Click(winrt::auto_revoke,
        [&editor](auto const&, auto const&) {
            GuardEditorEvent(L"search clear", [&] {
                editor.search.Text(L"");
                editor.search.Focus(FocusState::Programmatic);
            });
        });
    editor.searchKeyDown = editor.search.KeyDown(winrt::auto_revoke,
        [&editor](auto const&, Input::KeyRoutedEventArgs const& args) {
            GuardEditorEvent(L"search key", [&] {
                if (args.Key() == winrt::Windows::System::VirtualKey::Escape && !editor.search.Text().empty()) {
                    editor.search.Text(L"");
                    args.Handled(true);
                }
            });
        });
    editor.navigationChanged = editor.navigation.SelectionChanged(winrt::auto_revoke,
        [&editor](auto const&, auto const&) {
            GuardEditorEvent(L"navigation changed", [&] {
                if (editor.search && !editor.search.Text().empty()) {
                    EditorSyncGuard guard(editor);
                    editor.search.Text(L"");
                }
                if (editor.navCard.Width > 0) {
                    editor.navFrom = editor.navCard;
                    editor.navSlide = {0, 1, 0};
                    StartEditorMotion(editor);
                }
                int page = editor.navigation.SelectedIndex();
                UpdateEditorEnabled(editor);
                if (page >= 0 && page < int(editor.pages.size())) {
                    auto host = editor.pages[page].Parent().try_as<UIElement>();
                    auto incoming = Hosting::ElementCompositionPreview::GetElementVisual(host ? host : editor.pages[page].as<UIElement>());
                    auto fade = incoming.Compositor().CreateScalarKeyFrameAnimation();
                    fade.InsertKeyFrame(0, 0);
                    fade.InsertKeyFrame(1, 1, incoming.Compositor().CreateCubicBezierEasingFunction({0.33f, 1.f}, {0.68f, 1.f}));
                    fade.Duration(std::chrono::milliseconds(120));
                    incoming.StartAnimation(L"Opacity", fade);
                }
                editor.scroll.ChangeView(nullptr, 0.0, nullptr, true);
                if (page == 2) RequestTrayCatalog(editor);
                UpdateEditorSurface(editor);
            });
        });
    editor.surfaceScrolled = editor.scroll.ViewChanged(winrt::auto_revoke,
        [&editor](auto const&, auto const&) {
            GuardEditorEvent(L"scroll changed", [&] { editor.surfaceDueFrames = 12; StartEditorMotion(editor); });
        });
    editor.layoutUpdated = editor.content.LayoutUpdated(winrt::auto_revoke,
        [&editor](auto const&, auto const&) { UpdateEditorSurface(editor, false); });
    auto glassControl = [&editor](Input::PointerRoutedEventArgs const& args) {
        FrameworkElement found{nullptr};
        for (auto node = args.OriginalSource().try_as<DependencyObject>(); node && node != editor.content;
             node = Media::VisualTreeHelper::GetParent(node)) {
            if (node == editor.searchClear) return FrameworkElement{nullptr};
            if (node == editor.search || node == editor.searchHost) return editor.searchHost.as<FrameworkElement>();
            if (node.try_as<Controls::TextBox>()) return node.as<FrameworkElement>();
            if (!found && (node.try_as<Controls::Primitives::ButtonBase>() || node.try_as<Controls::ListBoxItem>() ||
                           node.try_as<Controls::ToggleSwitch>() || node.try_as<Controls::Slider>() ||
                           node.try_as<Controls::ComboBox>()))
                found = node.as<FrameworkElement>();
        }
        return found;
    };
    auto onPointer = [&editor](RoutedEvent const& event, auto handle) {
        auto handler = winrt::box_value(Input::PointerEventHandler(
            [handle](auto const&, Input::PointerRoutedEventArgs const& args) { try { handle(args); } catch (...) {} }));
        editor.content.AddHandler(event, handler, true);
        editor.pressEvents.emplace_back(event, handler);
    };
    auto handleFocus = [&editor](RoutedEventArgs const& args, bool focused) {
        try {
            for (auto node = args.OriginalSource().try_as<DependencyObject>(); node && node != editor.content;
                 node = Media::VisualTreeHelper::GetParent(node)) {
                if (node == editor.search) { SetEditorFocus(editor, editor.searchHost, focused); return; }
                if (auto box = node.try_as<Controls::TextBox>()) { SetEditorFocus(editor, box, focused); return; }
            }
        } catch (...) {}
    };
    editor.focusIn = editor.content.GotFocus(winrt::auto_revoke,
        [handleFocus](auto const&, RoutedEventArgs const& args) { handleFocus(args, true); });
    editor.focusOut = editor.content.LostFocus(winrt::auto_revoke,
        [handleFocus](auto const&, RoutedEventArgs const& args) { handleFocus(args, false); });
    onPointer(UIElement::PointerPressedEvent(), [&editor, glassControl](Input::PointerRoutedEventArgs const& args) {
        if (auto control = glassControl(args)) {
            if (control == editor.searchHost && editor.search) {
                bool insideSearch = false;
                for (auto node = args.OriginalSource().try_as<DependencyObject>(); node && node != editor.searchHost;
                     node = Media::VisualTreeHelper::GetParent(node))
                    if (node == editor.search) { insideSearch = true; break; }
                if (!insideSearch) editor.search.Focus(FocusState::Pointer);
            }
            SetEditorPress(editor, control, true);
        }
    });
    for (auto const& event : {UIElement::PointerReleasedEvent(), UIElement::PointerCanceledEvent(),
                              UIElement::PointerCaptureLostEvent()})
        onPointer(event, [&editor](auto const&) {
            for (auto& press : editor.presses) press.motion.Retarget(0);
            if (!editor.presses.empty()) StartEditorMotion(editor);
        });
    auto hover = [&editor](FrameworkElement const& control) {
        if (editor.hovered != control) { editor.hovered = control; UpdateEditorSurface(editor, false); }
    };
    onPointer(UIElement::PointerMovedEvent(), [hover, glassControl](auto const& args) { hover(glassControl(args)); });
    onPointer(UIElement::PointerExitedEvent(), [hover](auto const&) { hover(nullptr); });
    auto command = [window = editor.window](int id) {
        GuardEditorEvent(L"command", [&] { SendMessageW(window, WM_COMMAND, id, 0); });
    };
    editor.saveClick = editor.save.Click(winrt::auto_revoke,
        [command](auto const&, auto const&) { command(kEditorSave); });
    editor.reloadClick = editor.reload.Click(winrt::auto_revoke,
        [command](auto const&, auto const&) { command(kEditorReload); });
    editor.openFileClick = editor.openFile.Click(winrt::auto_revoke,
        [command](auto const&, auto const&) { command(kEditorOpenFile); });
    editor.enableLiquidClick = editor.enableLiquid.Click(winrt::auto_revoke,
        [&editor](auto const&, auto const&) {
            GuardEditorEvent(L"enable liquid", [&] {
                {
                    EditorSyncGuard guard(editor);
                    editor.controls[FieldIndex(L"theme")].input.as<Controls::ComboBox>().SelectedIndex(int(DockTheme::Liquid));
                }
                EditorChanged(editor);
            });
        });
    CreateEditorPreview(editor);
    initSync.reset();
    ReloadEditor(editor);
}

void CALLBACK EditorBackdropEvent(HWINEVENTHOOK, DWORD, HWND window, LONG object, LONG child, DWORD, DWORD) {
    HWND editorWindow = g_editorWindow;
    if (g_stopping || !window || object != OBJID_WINDOW || child != CHILDID_SELF || !editorWindow) return;
    auto* editor = reinterpret_cast<SettingsEditor*>(GetWindowLongPtrW(editorWindow, GWLP_USERDATA));
    if (editor && !editor->backdropRefreshPending)
        editor->backdropRefreshPending = PostMessageW(editorWindow, kEditorBackdropSourcesMessage, 0, 0);
}

LRESULT CALLBACK SettingsEditorProc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    auto* editor = reinterpret_cast<SettingsEditor*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    try {
        if (message == WM_NCCREATE) {
            editor = static_cast<SettingsEditor*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
            editor->window = window;
            SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(editor));
        }
        if (!editor) return DefWindowProcW(window, message, wp, lp);
        if (message == WM_NCCALCSIZE && lp) {
            if (IsZoomed(window)) {
                MONITORINFO monitor{};
                monitor.cbSize = sizeof(monitor);
                if (GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor))
                    *reinterpret_cast<RECT*>(lp) = monitor.rcWork;
            }
            return 0;
        }
        if (message == WM_NCHITTEST)
            return EditorFrameHitTest(*editor, {short(LOWORD(lp)), short(HIWORD(lp))});
        if (message == WM_SETCURSOR) {
            POINT cursor{};
            HCURSOR sizing = GetCursorPos(&cursor) ? EditorSizingCursor(EditorFrameHitTest(*editor, cursor)) : nullptr;
            if (sizing) {
                SetCursor(sizing);
                return TRUE;
            }
        }
        if (message == WM_NCMOUSEMOVE) {
            editor->framePointerOver = true;
            editor->captionHovered = EditorCaptionButton(int(wp)) ? int(wp) : 0;
            UpdateEditorCaption(*editor);
            return 0;
        }
        if (message == WM_NCMOUSELEAVE) {
            editor->framePointerOver = false;
            editor->captionHovered = 0;
            UpdateEditorCaption(*editor);
            return 0;
        }
        if (message == WM_ACTIVATE && LOWORD(wp) == WA_INACTIVE) {
            editor->captionClickTime = 0;
            if (editor->framePointerOver) SendMessageW(window, WM_NCMOUSELEAVE, 0, 0);
        }
        if (message == WM_NCLBUTTONDOWN && EditorCaptionButton(int(wp))) {
            editor->captionPressed = int(wp);
            editor->captionHovered = int(wp);
            SetCapture(window);
            UpdateEditorCaption(*editor);
            return 0;
        }
        if ((message == WM_LBUTTONUP || message == WM_NCLBUTTONUP) && editor->captionPressed) {
            POINT point{short(LOWORD(lp)), short(HIWORD(lp))};
            if (message == WM_LBUTTONUP) ClientToScreen(window, &point);
            int pressed = std::exchange(editor->captionPressed, 0);
            bool activate = EditorFrameHitTest(*editor, point) == pressed;
            ReleaseCapture();
            UpdateEditorCaption(*editor);
            if (activate) {
                UINT command = pressed == HTCLOSE ? SC_CLOSE : pressed == HTMINBUTTON ? SC_MINIMIZE :
                    IsZoomed(window) ? SC_RESTORE : SC_MAXIMIZE;
                PostMessageW(window, WM_SYSCOMMAND, command, 0);
            }
            return 0;
        }
        if (message == WM_MOUSEMOVE && editor->captionPressed) {
            POINT point{short(LOWORD(lp)), short(HIWORD(lp))};
            ClientToScreen(window, &point);
            int hit = EditorFrameHitTest(*editor, point);
            editor->captionHovered = EditorCaptionButton(hit) ? hit : 0;
            UpdateEditorCaption(*editor);
            return 0;
        }
        if (message == WM_CAPTURECHANGED) {
            editor->captionPressed = 0;
            UpdateEditorCaption(*editor);
        }
        if (message == WM_SETFOCUS && editor->island && editor->child) {
            FocusEditor(*editor, Hosting::XamlSourceFocusNavigationReason::Restore);
            if (editor->iconPicker.open)
                editor->iconPicker.search.Focus(FocusState::Keyboard);
            return 0;
        }
        if (message == WM_TIMER && wp == kCatalogSearchTimerId) {
            KillTimer(window, kCatalogSearchTimerId);
            if (editor->iconPicker.open) FilterCatalogIcons(*editor);
            return 0;
        }
        if (message == WM_TIMER && wp == kEditorBackdropTimerId) { EditorSamplerTick(*editor); return 0; }
        if (message == kEditorBackdropSourcesMessage) {
            editor->backdropRefreshPending = false;
            RefreshEditorBackdropSources(*editor);
            return 0;
        }
        if (message == kCatalogIconsMessage) { CatalogIconResult(*editor, wp); return 0; }
        if (message == WM_CREATE) {
            editor->dpi = GetDpiForWindow(window);
            editor->backdropHooks = {
                SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_HIDE, nullptr,
                                EditorBackdropEvent, 0, 0, WINEVENT_OUTOFCONTEXT),
                SetWinEventHook(EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
                                EditorBackdropEvent, 0, 0, WINEVENT_OUTOFCONTEXT)};
            if (!editor->backdropHooks[0] || !editor->backdropHooks[1])
                Wh_Log(L"[UWSET] backdrop window hooks failed error=%lu", GetLastError());
            SetTimer(window, kEditorBackdropTimerId, 250, nullptr);
            return 0;
        }
        if (message == WM_SIZE) {
            if (std::exchange(editor->laidOutSize, std::pair{wp, lp}) != std::pair{wp, lp}) LayoutEditor(*editor);
            if (wp == SIZE_MINIMIZED) CloseEditorPreview(*editor);
            else if (!editor->preview.renderer) UpdateEditorPreview(*editor);
            return 0;
        }
        if (message == WM_DPICHANGED) {
            editor->dpi = HIWORD(wp);
            auto rect = reinterpret_cast<RECT*>(lp);
            SetWindowPos(window, nullptr, rect->left, rect->top, rect->right - rect->left,
                         rect->bottom - rect->top, SWP_NOZORDER | SWP_NOACTIVATE);
            LayoutEditor(*editor);
            return 0;
        }
        if (message == WM_GETMINMAXINFO) {
            auto info = reinterpret_cast<MINMAXINFO*>(lp);
            double textScale = std::clamp(double(editor->systemColors.TextScaleFactor()), 1.0, 3.0);
            info->ptMinTrackSize = {EditorScale(*editor, 1000), EditorScale(*editor, int(620 + 180 * (textScale - 1)))};
            MONITORINFO monitor{};
            monitor.cbSize = sizeof(monitor);
            if (GetMonitorInfoW(MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor)) {
                LONG width = monitor.rcWork.right - monitor.rcWork.left;
                LONG height = monitor.rcWork.bottom - monitor.rcWork.top;
                info->ptMinTrackSize.x = std::min(info->ptMinTrackSize.x, width);
                info->ptMinTrackSize.y = std::min(info->ptMinTrackSize.y, height);
                info->ptMaxPosition = {monitor.rcWork.left - monitor.rcMonitor.left,
                                       monitor.rcWork.top - monitor.rcMonitor.top};
                info->ptMaxSize = {width, height};
            }
            return 0;
        }
        if ((message == WM_SETTINGCHANGE || message == WM_THEMECHANGED ||
             message == kEditorThemeMessage) && editor->content && !editor->updatingSurface) {
            editor->surfaceAppearance = -1;
            UpdateEditorTheme(*editor);
        }
        if (message == kShaderProgressMessage && editor->content) {
            UpdateEditorShaderProgress(*editor);
            UpdateEditorPreview(*editor);
            return 0;
        }
        if (message == WM_MOVING && editor->dragGrip) {
            // With a fast mouse this move loop falls behind and replays queued
            // positions one at a time, seconds after the cursor and past the
            // release. Place the window from the cursor instead, and keep it where
            // the button was released while the queue drains. Only the position
            // changes: Windows keeps choosing the size, e.g. on a DPI change.
            auto& proposed = *reinterpret_cast<RECT*>(lp);
            LONG width = proposed.right - proposed.left, height = proposed.bottom - proposed.top;
            RECT current{};
            POINT cursor{};
            if (GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) < 0 &&
                GetCursorPos(&cursor)) {
                OffsetRect(&proposed, cursor.x - LONG(std::lround(editor->dragGrip->first * width)) - proposed.left,
                           cursor.y - LONG(std::lround(editor->dragGrip->second * height)) - proposed.top);
            } else if (GetWindowRect(window, &current)) {
                OffsetRect(&proposed, current.left - proposed.left, current.top - proposed.top);
            }
            return TRUE;
        }
        if (message == WM_SIZING && editor->sizeGrip) {
            // The size loop replays queued positions the same way. Size from the cursor while
            // the button is held, and keep the window as it is once released.
            auto& proposed = *reinterpret_cast<RECT*>(lp);
            auto [hit, inset] = *editor->sizeGrip;
            RECT current{};
            POINT cursor{};
            if (GetAsyncKeyState(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON) < 0 &&
                GetCursorPos(&cursor)) {
                MINMAXINFO limits{};
                SendMessageW(window, WM_GETMINMAXINFO, 0, reinterpret_cast<LPARAM>(&limits));
                proposed = SizedFromCursor(proposed, hit, cursor, inset,
                                           {limits.ptMinTrackSize.x, limits.ptMinTrackSize.y});
            } else if (GetWindowRect(window, &current)) {
                proposed = current;
            }
            SetCursor(EditorSizingCursor(hit));
            return TRUE;
        }
        if (message == WM_MOVE && editor->content) UpdateEditorPosition(*editor);
        if (message == WM_SHOWWINDOW && editor->content) {
            if (!wp) {
                CloseEditorPreview(*editor);
                CloseEditorSurface(*editor);
            }
            else PostMessageW(window, kEditorThemeMessage, 0, 0);
        }
        if (message == WM_ENTERSIZEMOVE) editor->captionClickTime = 0;
        if (message == WM_EXITSIZEMOVE) { RequestPreviewMetrics(*editor); return 0; }
        if (message == kPreviewMetricsMessage) {
            TaskbarPreviewMetrics metrics;
            { std::lock_guard lock(g_previewMetricsMutex); metrics = g_previewMetrics; }
            ApplyPreviewMetrics(*editor, metrics);
            return 0;
        }
        if (message == kTrayCatalogMessage) {
            bool available{};
            {
                std::lock_guard lock(g_trayCatalogMutex);
                editor->catalog = g_trayCatalog;
                available = g_trayCatalogAvailable;
            }
            editor->trayStatus.Text(!available ? L"Tray list unavailable in this host. Open settings from the taskbar."
                : editor->catalog.empty() ? L"No app tray icons are currently registered."
                : editor->catalog.size() == 1 ? std::wstring(L"1 app tray icon. Changes apply when you save.")
                : (std::to_wstring(editor->catalog.size()) + L" app tray icons. Changes apply when you save."));
            RebuildTrayRows(*editor);
            return 0;
        }
        if (message == WM_COMMAND) {
            int id = LOWORD(wp);
            if (id == kEditorSave) { SaveEditor(*editor); return 0; }
            if (id == kEditorReload) {
                if (editor->dirty) { ConfirmDiscard(*editor, WM_COMMAND, kEditorReload); return 0; }
                ReloadEditor(*editor);
                RequestPreviewMetrics(*editor);
                return 0;
            }
            if (id == kEditorRefreshPreview) { RequestPreviewMetrics(*editor); return 0; }
            if (id == kEditorOpenFile) {
                if (!OpenSettingsFile())
                    EditorStatus(*editor, (L"Could not open Notepad. The file is " + g_settingsPath + L".").c_str());
                return 0;
            }
        }
        if (message == kSettingsAppliedMessage) {
            if (!editor->dirty)
                EditorStatus(*editor, wp ? L"Saved, but the taskbar did not update. Turn the mod off and on in Windhawk."
                                         : L"Saved and applied");
            RequestPreviewMetrics(*editor);
            return 0;
        }
        if (message == kActivateSettingsMessage) {
            ShowWindow(window, SW_RESTORE);
            SetForegroundWindow(window);
            return 0;
        }
        if (message == WM_CLOSE) {
            CloseCatalogPicker(*editor);
            if (editor->dirty && !g_editorCancel && !g_stopping) { ConfirmDiscard(*editor, WM_CLOSE, 0); return 0; }
            if (editor->filePicker) editor->filePicker->Close(HRESULT_FROM_WIN32(ERROR_CANCELLED));
            DestroyWindow(window);
            return 0;
        }
        if (message == WM_DESTROY) {
            KillTimer(window, kEditorBackdropTimerId);
            for (auto hook : editor->backdropHooks) if (hook) UnhookWinEvent(hook);
            editor->colorsChanged.revoke();
            editor->textScaleChanged.revoke();
            editor->effectsChanged.revoke();
            StopEditorMotion(*editor);
            CloseEditorPreview(*editor);
            CloseEditorSurface(*editor);
            g_editorWindow = nullptr;
            PostQuitMessage(0);
            return 0;
        }
    } catch (...) {
        Wh_Log(L"[UWSET] editor operation failed hr=%08X", winrt::to_hresult().value);
        if (editor) EditorStatus(*editor, L"Could not complete that action. Close and reopen the editor, then try again.");
        if (message == WM_CREATE) return -1;
        return 0;
    }
    return DefWindowProcW(window, message, wp, lp);
}

DWORD WINAPI SettingsEditorThread(void*) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT apartment = RoInitialize(RO_INIT_SINGLETHREADED);
    winrt::Windows::System::DispatcherQueueController queue{nullptr};
    Hosting::WindowsXamlManager manager{nullptr};
    HINSTANCE instance = GetModuleHandleW(nullptr);
    WNDCLASSW windowClass{};
    windowClass.hInstance = instance;
    windowClass.lpfnWndProc = SettingsEditorProc;
    windowClass.lpszClassName = kEditorClass;
    windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    ATOM registered{};
    try {
        winrt::check_hresult(apartment);
        winrt::check_hresult(CreateDispatcherQueueController(
            {sizeof(DispatcherQueueOptions), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE},
            reinterpret_cast<ABI::Windows::System::IDispatcherQueueController**>(winrt::put_abi(queue))));
        manager = Hosting::WindowsXamlManager::InitializeForCurrentThread();
        if (!(registered = RegisterClassW(&windowClass))) winrt::throw_last_error();
        SettingsEditor editor;
        try {
            POINT cursor{};
            GetCursorPos(&cursor);
            MONITORINFO monitor{};
            monitor.cbSize = sizeof(monitor);
            if (!GetMonitorInfoW(MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST), &monitor))
                winrt::throw_last_error();
            HWND window = CreateWindowExW(WS_EX_APPWINDOW | WS_EX_NOREDIRECTIONBITMAP, kEditorClass,
                L"Ultrawide taskbar settings", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
                monitor.rcWork.left, monitor.rcWork.top, 960, 760, nullptr, nullptr, instance, &editor);
            if (!window) winrt::throw_last_error();
            editor.island = Hosting::DesktopWindowXamlSource();
            auto native = editor.island.as<IDesktopWindowXamlSourceNative2>();
            winrt::check_hresult(native->AttachToWindow(window));
            winrt::check_hresult(native->get_WindowHandle(&editor.child));
            if (!SetPropW(editor.child, kEditorFrameProperty, &editor)) winrt::throw_last_error();
            editor.childProc = reinterpret_cast<WNDPROC>(SetWindowLongPtrW(
                editor.child, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(EditorIslandFrameProc)));
            if (!editor.childProc) {
                RemovePropW(editor.child, kEditorFrameProperty);
                winrt::throw_last_error();
            }
            wchar_t uiLanguage[LOCALE_NAME_MAX_LENGTH]{};
            LCIDToLocaleName(GetUserDefaultUILanguage(), uiLanguage, LOCALE_NAME_MAX_LENGTH, 0);
            DWORD layout{};
            GetLocaleInfoEx(uiLanguage, LOCALE_IREADINGLAYOUT | LOCALE_RETURN_NUMBER,
                            reinterpret_cast<LPWSTR>(&layout), sizeof(layout) / sizeof(wchar_t));
            editor.rtl = layout == 1;
            CreateEditorContent(editor);
            editor.root = Controls::Grid();
            editor.root.FlowDirection(editor.rtl ? FlowDirection::RightToLeft : FlowDirection::LeftToRight);
            editor.root.Children().Append(editor.content);
            editor.island.Content(editor.root);
            UpdateEditorTheme(editor);
            editor.takeFocus = editor.island.TakeFocusRequested(winrt::auto_revoke,
                [&editor](auto const&, Hosting::DesktopWindowXamlSourceTakeFocusRequestedEventArgs const& args) {
                    GuardEditorEvent(L"take focus", [&] {
                        auto reason = args.Request().Reason();
                        if (reason == Hosting::XamlSourceFocusNavigationReason::First ||
                            reason == Hosting::XamlSourceFocusNavigationReason::Last)
                            FocusEditor(editor, reason);
                    });
                });
            int width = std::min(EditorScale(editor, 1280), static_cast<int>(monitor.rcWork.right - monitor.rcWork.left));
            int height = std::min(EditorScale(editor, 840), static_cast<int>(monitor.rcWork.bottom - monitor.rcWork.top));
            int x = monitor.rcWork.left + (monitor.rcWork.right - monitor.rcWork.left - width) / 2;
            int y = monitor.rcWork.top + (monitor.rcWork.bottom - monitor.rcWork.top - height) / 2;
            SetWindowPos(window, nullptr, x, y, width, height, SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
            DWM_WINDOW_CORNER_PREFERENCE corners = DWMWCP_DONOTROUND;
            DwmSetWindowAttribute(window, DWMWA_WINDOW_CORNER_PREFERENCE, &corners, sizeof(corners));
            COLORREF border = DWMWA_COLOR_NONE;
            DwmSetWindowAttribute(window, DWMWA_BORDER_COLOR, &border, sizeof(border));
            LayoutEditor(editor);
            ShowWindow(editor.child, SW_SHOW);
            g_editorWindow = window;
            auto refreshAppearance=[window](auto const&, auto const&) {
                ActiveScope active;
                if (!g_stopping && g_editorWindow.load() == window)
                    PostMessageW(window, kEditorThemeMessage, 0, 0);
            };
            editor.colorsChanged=editor.systemColors.ColorValuesChanged(winrt::auto_revoke,refreshAppearance);
            editor.textScaleChanged=editor.systemColors.TextScaleFactorChanged(winrt::auto_revoke,refreshAppearance);
            editor.effectsChanged=editor.systemColors.AdvancedEffectsEnabledChanged(winrt::auto_revoke,refreshAppearance);
            RequestPreviewMetrics(editor);
            RequestTrayCatalog(editor);
            if (g_stopping || g_editorCancel) {
                DestroyWindow(window);
            } else {
                ShowWindow(window, SW_SHOW);
                SetForegroundWindow(window);
                FocusEditor(editor, Hosting::XamlSourceFocusNavigationReason::First);
                editor.navigation.Focus(FocusState::Programmatic);
            }
            MSG message{};
            while (GetMessageW(&message, nullptr, 0, 0) > 0) {
                if (RouteEditorFrameInput(editor, message)) continue;
                if (message.message == WM_KEYDOWN && message.wParam == 'S' && GetKeyState(VK_CONTROL) < 0) {
                    if (!editor.iconPicker.open && !editor.confirmPanel) SendMessageW(window, WM_COMMAND, kEditorSave, 0);
                    continue;
                }
                if (message.message == WM_KEYDOWN && message.wParam == 'F' && GetKeyState(VK_CONTROL) < 0) {
                    if (!editor.iconPicker.open && !editor.confirmPanel && editor.search) {
                        editor.search.Focus(FocusState::Keyboard);
                        editor.search.SelectAll();
                    }
                    continue;
                }
                BOOL handled{};
                winrt::check_hresult(native->PreTranslateMessage(&message, &handled));
                if (handled) continue;
                if (message.message == WM_KEYDOWN && message.wParam == VK_ESCAPE) {
                    if (editor.iconPicker.open) { CloseCatalogPicker(editor); continue; }
                    if (editor.confirmPanel) { CloseDiscardConfirm(editor); continue; }
                }
                if (message.message == WM_KEYDOWN && message.wParam == VK_TAB && !editor.island.HasFocus()) {
                    FocusEditor(editor,
                        GetKeyState(VK_SHIFT) < 0 ? Hosting::XamlSourceFocusNavigationReason::Last :
                                                   Hosting::XamlSourceFocusNavigationReason::First);
                    continue;
                }
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
        } catch (winrt::hresult_error const& error) {
            Wh_Log(L"[UWSET] XAML editor failed hr=%08X %s", error.code().value, error.message().c_str());
        } catch (...) {
            Wh_Log(L"[UWSET] XAML editor failed hr=%08X", winrt::to_hresult().value);
        }
        editor.takeFocus.revoke();
        editor.colorsChanged.revoke();
        editor.textScaleChanged.revoke();
        editor.effectsChanged.revoke();
        editor.navigationChanged.revoke();
        editor.searchChanged.revoke();
        editor.searchClearClick.revoke();
        editor.searchKeyDown.revoke();
        editor.focusIn.revoke();
        editor.focusOut.revoke();
        editor.surfaceScrolled.revoke();
        editor.layoutUpdated.revoke();
        StopEditorMotion(editor);
        for (auto const& [event, handler] : editor.pressEvents) editor.content.RemoveHandler(event, handler);
        editor.pressEvents.clear();
        editor.presses.clear();
        editor.focuses.clear();
        editor.hovered = nullptr;
        editor.saveClick.revoke();
        editor.reloadClick.revoke();
        editor.openFileClick.revoke();
        for (auto& click : editor.captionClicks) click.revoke();
        for (size_t i = 0; i < editor.captionButtons.size(); ++i)
            if (editor.captionPressedTokens[i])
                editor.captionButtons[i].UnregisterPropertyChangedCallback(
                    Controls::Primitives::ButtonBase::IsPressedProperty(), *editor.captionPressedTokens[i]);
        editor.enableLiquidClick.revoke();
        editor.sections.clear();
        editor.trayRows.clear();
        CloseCatalogPicker(editor);
        editor.preview.refreshClick.revoke();
        editor.valid = false;
        CloseEditorPreview(editor);
        CloseEditorSurface(editor);
        editor.controls = {};
        if (editor.childProc && IsWindow(editor.child) &&
            reinterpret_cast<WNDPROC>(GetWindowLongPtrW(editor.child, GWLP_WNDPROC)) == EditorIslandFrameProc) {
            SetWindowLongPtrW(editor.child, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(editor.childProc));
            RemovePropW(editor.child, kEditorFrameProperty);
            editor.childProc = nullptr;
        }
        if (editor.island) { editor.island.Content(nullptr); editor.island.Close(); }
        if (IsWindow(editor.window)) DestroyWindow(editor.window);
        // All UI callbacks and references leave scope before XAML/queue shutdown.
    } catch (...) {
        Wh_Log(L"[UWSET] could not start XAML editor hr=%08X", winrt::to_hresult().value);
    }
    g_editorWindow = nullptr;
    if (registered) UnregisterClassW(kEditorClass, instance);
    if (manager) manager.Close();
    if (queue) {
        auto shutdown = queue.ShutdownQueueAsync();
        while (shutdown.Status() == winrt::Windows::Foundation::AsyncStatus::Started) {
            MSG message{};
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
            MsgWaitForMultipleObjectsEx(0, nullptr, 10, QS_ALLINPUT, MWMO_INPUTAVAILABLE);
        }
    }
    manager = nullptr;
    queue = nullptr;
    if (SUCCEEDED(apartment)) RoUninitialize();
    return 0;
}

void OpenLocalSettings() {
    if (g_stopping) return;
    if (!EnsureSettingsFile(g_settingsPath, SettingsDocument(nullptr))) {
        MessageBoxW(nullptr, L"Could not create the local settings file.",
                    L"Ultrawide taskbar settings", MB_OK | MB_ICONERROR);
        return;
    }
    std::lock_guard lock(g_editorMutex);
    if (auto window = g_editorWindow.load()) {
        PostMessageW(window, kActivateSettingsMessage, 0, 0);
        return;
    }
    if (g_editorThread) {
        if (WaitForSingleObject(g_editorThread, 0) != WAIT_OBJECT_0) return;
        CloseHandle(g_editorThread);
        g_editorThread = nullptr;
    }
    if (g_stopping) return;
    g_editorCancel = false;
    g_editorThread = CreateThread(nullptr, 0, SettingsEditorThread, nullptr, 0, nullptr);
    if (!g_editorThread) Wh_Log(L"[UWSET] could not start settings window");
}

void CloseSettingsEditor() {
    HANDLE thread{};
    {
        std::lock_guard lock(g_editorMutex);
        g_editorCancel = true;
        thread = g_editorThread;
        if (auto window = g_editorWindow.load()) PostMessageW(window, WM_CLOSE, 0, 0);
    }
    if (thread) {
        WaitForSingleObject(thread, INFINITE);
        std::lock_guard lock(g_editorMutex);
        CloseHandle(thread);
        g_editorThread = nullptr;
    }
}

struct SettingsMenuEntry {
    winrt::weak_ref<Controls::MenuFlyout> menu;
    winrt::weak_ref<Controls::MenuFlyoutItem> item;
    winrt::weak_ref<Controls::MenuFlyoutSeparator> separator;
    winrt::event_token click{};
};
[[clang::no_destroy]] std::vector<SettingsMenuEntry> g_settingsMenus;
constexpr PCWSTR kSettingsMenuName = L"WindhawkUltrawideLocalSettings";

void RemoveSettingsMenuEntry(SettingsMenuEntry const& entry) {
    auto menu = entry.menu.get();
    auto item = entry.item.get();
    auto separator = entry.separator.get();
    if (item) item.Click(entry.click);
    if (!menu) return;
    auto items = menu.Items();
    uint32_t index{};
    if (item && items.IndexOf(item, index)) items.RemoveAt(index);
    if (separator && items.IndexOf(separator, index)) items.RemoveAt(index);
}

void RestoreSettingsMenus() {
    for (auto const& entry : g_settingsMenus) {
        try { RemoveSettingsMenuEntry(entry); } catch (...) {}
    }
    g_settingsMenus.clear();
}

void AddSettingsMenuEntry(Controls::MenuFlyout const& menu, FrameworkElement const& target) {
    if (!menu || !target || target.Name() != L"SeparateQuickSettingsXamlControlCenter") return;
    auto items = menu.Items();
    for (auto const& item : items)
        if (item.Name() == kSettingsMenuName) return;
    std::erase_if(g_settingsMenus, [](auto const& entry) {
        if (entry.menu.get()) return false;
        RemoveSettingsMenuEntry(entry);
        return true;
    });
    Controls::MenuFlyoutItem item;
    item.Name(kSettingsMenuName);
    item.Text(L"Ultrawide taskbar settings…");
    Controls::FontIcon icon;
    icon.FontFamily(Media::FontFamily(L"Segoe Fluent Icons"));
    icon.Glyph(L"\xE713");
    icon.FontSize(16);
    icon.Width(16);
    icon.Height(16);
    item.Icon(icon);
    auto token = item.Click([](auto const&, auto const&) {
        ActiveScope active;
        if (!g_stopping) OpenLocalSettings();
    });
    Controls::MenuFlyoutSeparator separator;
    SettingsMenuEntry entry{winrt::make_weak(menu), winrt::make_weak(item),
                            winrt::make_weak(separator), token};
    g_settingsMenus.push_back(entry);
    try {
        items.Append(separator);
        items.Append(item);
    } catch (...) {
        RemoveSettingsMenuEntry(entry);
        g_settingsMenus.pop_back();
        throw;
    }
}

using FlyoutShowAt_t = HRESULT(WINAPI*)(void*, void*);
using FlyoutShowAtOptions_t = HRESULT(WINAPI*)(void*, void*, void*);
FlyoutShowAt_t FlyoutShowAt_Original{};
FlyoutShowAtOptions_t FlyoutShowAtOptions_Original{};
bool g_settingsMenuHooksAttempted{};

void PrepareSettingsMenu(void* self, void* target) {
    if (g_stopping || GetCurrentThreadId() != g_ownerThread) return;
    try {
        winrt::Windows::Foundation::IInspectable object{nullptr}, owner{nullptr};
        winrt::copy_from_abi(object, self);
        winrt::copy_from_abi(owner, target);
        AddSettingsMenuEntry(object.try_as<Controls::MenuFlyout>(), owner.try_as<FrameworkElement>());
    } catch (...) {
        Wh_Log(L"[UWSET] context-menu entry unavailable");
    }
}

HRESULT WINAPI FlyoutShowAt_Hook(void* self, void* target) {
    ActiveScope active;
    PrepareSettingsMenu(self, target);
    return FlyoutShowAt_Original(self, target);
}

HRESULT WINAPI FlyoutShowAtOptions_Hook(void* self, void* target, void* options) {
    ActiveScope active;
    PrepareSettingsMenu(self, target);
    return FlyoutShowAtOptions_Original(self, target, options);
}

void InstallSettingsMenuHooks() {
    if (g_settingsMenuHooksAttempted) return;
    g_settingsMenuHooksAttempted = true;
    try {
        Controls::MenuFlyout menu;
        auto base = menu.as<Controls::Primitives::IFlyoutBase>();
        auto options = menu.as<Controls::Primitives::IFlyoutBase5>();
        // Published WinRT ABI: six IInspectable entries, then ShowAt at
        // IFlyoutBase method 8 / IFlyoutBase5 method 6.
        auto baseTable = *reinterpret_cast<void***>(winrt::get_abi(base));
        auto optionsTable = *reinterpret_cast<void***>(winrt::get_abi(options));
        bool first = WindhawkUtils::SetFunctionHook(
            reinterpret_cast<FlyoutShowAt_t>(baseTable[14]), FlyoutShowAt_Hook, &FlyoutShowAt_Original);
        bool second = WindhawkUtils::SetFunctionHook(
            reinterpret_cast<FlyoutShowAtOptions_t>(optionsTable[12]), FlyoutShowAtOptions_Hook, &FlyoutShowAtOptions_Original);
        if (first || second) Wh_ApplyHookOperations();
        Wh_Log(L"[UWSET] menu hooks: ShowAt=%d ShowAtOptions=%d", first, second);
    } catch (...) {
        Wh_Log(L"[UWSET] menu hooks unavailable");
    }
}

struct DockInsets {
    double top{};
    double bottom{};
};

bool TaskbarAtTop(RECT const& taskbar, RECT const& monitor) {
    auto topDistance = std::abs(int64_t{taskbar.top} - monitor.top);
    auto bottomDistance = std::abs(int64_t{monitor.bottom} - taskbar.bottom);
    return topDistance < bottomDistance;
}

bool TaskbarAtTop(HWND taskbar) {
    RECT taskbarRect{};
    MONITORINFO monitor{};
    monitor.cbSize = sizeof(monitor);
    return taskbar && GetWindowRect(taskbar, &taskbarRect) &&
           GetMonitorInfo(MonitorFromWindow(
                              taskbar, MONITOR_DEFAULTTONEAREST),
                          &monitor) &&
           TaskbarAtTop(taskbarRect, monitor.rcMonitor);
}

DockInsets PlanDockInsets(bool taskbarAtTop, double height,
                          double edgeDistance) {
    double outer = std::clamp(
        edgeDistance, 0.0,
        std::max(0.0, height - kDockInnerMargin - 1));
    return taskbarAtTop ? DockInsets{outer, kDockInnerMargin}
                        : DockInsets{kDockInnerMargin, outer};
}

double DockFrameAdjustment(double edgeDistance) {
    return edgeDistance - kDockInnerMargin;
}

winrt::Windows::Foundation::Rect PlanVerticalClip(
    double width, double height, double top, double bottom) {
    if (!std::isfinite(width) || !std::isfinite(height) ||
        !std::isfinite(top) || !std::isfinite(bottom) ||
        width <= 0 || height <= 0 || bottom <= top)
        return {};
    top = std::clamp(top, 0.0, height);
    bottom = std::clamp(bottom, top, height);
    return {0, static_cast<float>(top), static_cast<float>(width),
            static_cast<float>(bottom - top)};
}

bool IsModModuleName(std::wstring_view name, std::wstring_view id) {
    if (auto separator = name.find_last_of(L"\\/");
        separator != std::wstring_view::npos)
        name.remove_prefix(separator + 1);
    if (name.starts_with(L"local@")) name.remove_prefix(6);
    return name.starts_with(id) && name.substr(id.size()).starts_with(L'_') &&
           name.ends_with(L".dll");
}

bool ModLoaded(std::span<const std::wstring_view> ids) {
    // TH32CS_SNAPMODULE fails with ERROR_BAD_LENGTH while another module loads; retry a few times.
    HANDLE snapshot = INVALID_HANDLE_VALUE;
    for (int attempt = 0; attempt < 5 && snapshot == INVALID_HANDLE_VALUE; ++attempt) {
        snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, GetCurrentProcessId());
        if (snapshot == INVALID_HANDLE_VALUE && GetLastError() != ERROR_BAD_LENGTH) break;
    }
    if (snapshot == INVALID_HANDLE_VALUE) return false;
    MODULEENTRY32W module{};
    module.dwSize = sizeof(module);
    bool found = Module32FirstW(snapshot, &module);
    while (found && std::none_of(ids.begin(), ids.end(), [&](auto id) {
               return IsModModuleName(module.szModule, id);
           }))
        found = Module32NextW(snapshot, &module);
    CloseHandle(snapshot);
    return found;
}

bool TaskbarIconSizeLoaded() {
    constexpr std::wstring_view id = L"taskbar-icon-size";
    return ModLoaded({&id, 1});
}

DockInsets GetDockInsets(HWND taskbar, double height) {
    return PlanDockInsets(TaskbarAtTop(taskbar), height, g_dockEdgeDistance);
}

DockInsets GetButtonInsets(DockInsets insets, double height,
                           double buttonPadding=g_buttonVerticalPadding) {
    double padding = std::clamp(
        buttonPadding, 0.0,
        std::max(0.0, (height - insets.top - insets.bottom - 1) / 2));
    return {insets.top + padding, insets.bottom + padding};
}

DockInsets TrayInsets(DockInsets insets, bool taskbarAtTop, double drop) {
    return taskbarAtTop ? DockInsets{insets.top, insets.bottom + drop} : DockInsets{insets.top + drop, insets.bottom};
}

constexpr winrt::Windows::UI::Color kButtonAttentionTint{255,232,72,68};

constexpr uint8_t kElevationFillAlpha[2][3]{{0x99,0xA2,0xAC},{0x0F,0x18,0x22}};
constexpr winrt::Windows::UI::Color kElevationBorder[2][2]{
    {{UW_ELEVATION_LIGHT_TOP,0,0,0},{UW_ELEVATION_LIGHT_BOTTOM,0,0,0}},
    {{UW_ELEVATION_DARK_TOP,255,255,255},{UW_ELEVATION_DARK_BOTTOM,255,255,255}}};
constexpr std::chrono::milliseconds kElevationFade{83};

struct ButtonStates { bool hovered{}, pressed{}, active{}, attention{}; };

winrt::Windows::UI::Color ElevationFill(bool dark, ButtonStates const& states) {
    return {states.attention ? uint8_t(0) : kElevationFillAlpha[dark][states.pressed ? 2 : states.hovered ? 1 : 0],255,255,255};
}

bool ElevationShown(ButtonStates const& states) { return states.hovered || states.active || states.attention; }

bool ButtonLensFits(double width,double height) { return width>2 && height>2; }

double ButtonClipRadius(double width,double height,double radius) {
    return std::min({radius,width/2,height/2});
}

std::array<winrt::Windows::UI::Color,2> ButtonRimColors(bool dark) {
    using Color=winrt::Windows::UI::Color;
    return {dark?Color{0x58,255,255,255}:Color{0x28,0,0,0},
            dark?Color{0x2C,255,255,255}:Color{0x48,0,0,0}};
}

double DockInsetSum(double height) {
    auto insets = PlanDockInsets(false, height, g_dockEdgeDistance);
    return insets.top + insets.bottom;
}

double EffectiveDockRadius(double width, double height) {
    return std::min(g_dockCornerRadius,
                    std::max(0.0, std::min(width, height) / 2));
}

double DockBleed(DockShape shape, double radius) {
    return shape != DockShape::Island ? std::max(radius, 11.0) : 0;
}

enum class HullEdge { Left, Right };
struct Anchor {
    HullEdge edge{};
    float offset{};
    bool operator==(Anchor const&) const = default;
};
struct DockCorner {
    Anchor x;
    float depth{}, radius{};
    bool operator==(DockCorner const&) const = default;
};
using DockPolygon = std::vector<DockCorner>;
struct DockOutline {
    std::vector<DockPolygon> polygons{};
    float radius{};
    bool atTop{};
    double gap{kGap};
    double reach{};
    bool operator==(DockOutline const&) const = default;
};
bool HullOnly(DockOutline const& outline) { return outline.polygons.empty(); }
bool BleedBox(DockOutline const& outline) {
    if (outline.polygons.size() != 1 || outline.polygons[0].size() != 4) return false;
    auto const& box = outline.polygons[0];
    return box[0].x == box[3].x && box[1].x == box[2].x && box[0].depth == 0 && box[1].depth == 0 &&
           box[2].depth == box[3].depth &&
           std::ranges::all_of(box, [&](DockCorner const& corner) { return corner.radius == outline.radius; });
}
bool NeedsPath(DockOutline const& outline) { return !HullOnly(outline) && !BleedBox(outline); }
float OutlineDepth(DockOutline const& outline, float band) {
    float depth = band;
    for (auto const& polygon : outline.polygons)
        for (auto const& corner : polygon) depth = std::max(depth, corner.depth);
    return depth;
}
double OutlineReach(DockOutline const& outline, double band) {
    double reach = 0;
    auto outward = [](DockCorner const& corner, double x) { return corner.x.edge == HullEdge::Left ? -x : x; };
    for (auto const& polygon : outline.polygons)
        for (size_t i = 0, n = polygon.size(); i < n; ++i) {
            auto const& a = polygon[i];
            auto const& b = polygon[(i + 1) % n];
            if (a.depth <= band) reach = std::max(reach, outward(a, a.x.offset));
            if (a.x.edge == b.x.edge && (a.depth - band) * (b.depth - band) < 0)
                reach = std::max(reach, outward(a, a.x.offset + (b.x.offset - a.x.offset) * (band - a.depth) / (b.depth - a.depth)));
        }
    return reach;
}

constexpr double kMinTrayBand = 24;
double TrayDrop(DockStyle const& style, double band) {
    return std::clamp(style.trayReduction, 0.0, std::max(0.0, band - kMinTrayBand));
}

struct DockFillet { double inX{}, inDepth{}, outX{}, outDepth{}, centreX{}, centreDepth{}, sweep{}; };
// From the polygon alone, never from a traced hull: the morph's second keyframe hull is inverted, which would turn
// every run between the two hull edges around.
std::vector<DockFillet> Fillets(DockPolygon const& polygon) {
    auto direction = [](DockCorner const& from, DockCorner const& to) -> std::array<double, 2> {
        if (from.x.edge != to.x.edge) return {to.x.edge == HullEdge::Right ? 1.0 : -1.0, 0.0};
        double dx = to.x.offset - from.x.offset, dy = to.depth - from.depth, length = std::hypot(dx, dy);
        return {dx / length, dy / length};
    };
    std::vector<DockFillet> fillets;
    for (size_t i = 0, n = polygon.size(); i < n; ++i) {
        auto const& corner = polygon[i];
        auto in = direction(polygon[(i + n - 1) % n], corner), out = direction(corner, polygon[(i + 1) % n]);
        double turn = std::atan2(in[0] * out[1] - in[1] * out[0], in[0] * out[0] + in[1] * out[1]);
        double rho = corner.radius, t = rho * std::tan(std::abs(turn) / 2), side = turn > 0 ? rho : -rho;
        if (rho <= 0) fillets.push_back({});
        else fillets.push_back({-in[0] * t, -in[1] * t, out[0] * t, out[1] * t,
                                -in[0] * t - side * in[1], -in[1] * t + side * in[0], turn});
    }
    return fillets;
}

constexpr double kSlantClearance = 6;
constexpr double kIconGap = 24;
struct IconBox { double inset{}, top{}, bottom{}; };
struct DockContent {
    double buttonPadding{}, buttonRadius{}, trayPadding{}, trayRadius{};
    std::optional<IconBox> buttonIcon{}, trayIcon{}, lastButtonIcon{}, firstTrayIcon{};
};

DockOutline MakeOutline(DockStyle const& style, double trayWidth, double radius, double band, bool atTop,
                        DockContent const& content, double square = NAN) {
    double k = std::tan(style.slant * 3.14159265358979323846 / 180), h = std::sqrt(1 + k * k), tau = h - k;
    double bleed = DockBleed(style.shape, radius), drop = TrayDrop(style, band);
    bool arc = style.shape == DockShape::EdgeArc;
    DockOutline outline{.radius = static_cast<float>(radius), .atTop = atTop};
    double sRadius = (band - drop) * h / (2 * tau);
    double rounding = radius;
    for (double run : {band, band - drop}) {
        rounding = std::min(rounding, run * h / (style.shape == DockShape::Island ? tau + 1 / tau : tau));
        if (run < band) rounding = std::min(rounding, run / 2);
    }
    struct Plate { double inset, top, bottom, radius; bool beside{}; };
    auto plate = [&](double inset, DockInsets insets, double corner) {
        double bottom = band - insets.bottom;
        return Plate{inset, insets.top, bottom, std::min(corner, (bottom - insets.top) / 2)};
    };
    auto buttonInsets = GetButtonInsets({0, 0}, band, content.buttonPadding);
    auto trayInsets = GetButtonInsets(TrayInsets({0, 0}, false, drop), band, content.trayPadding);
    Plate buttons = plate(kDockPadding, buttonInsets, content.buttonRadius);
    Plate tray = plate(kDockPadding, trayInsets, content.trayRadius);
    Plate lastButton = plate(kDockPadding + trayWidth + kGap, buttonInsets, content.buttonRadius);
    auto icon = [](IconBox const& box) { return Plate{box.inset, box.top, box.bottom, 0, true}; };
    auto iconFrom = [&](std::optional<IconBox> box, double edge) {
        std::optional<Plate> result;
        if (box) box->inset += edge, result = icon(*box);
        return result;
    };
    enum class Role { Start, TrayEnd, Facing, Square };
    struct Wall { HullEdge edge; double x, outward, drop; bool flared; Role role; Plate plate{}; std::optional<Plate> icon{}; };
    auto corners = [&](Wall const& wall) {
        auto at = [&](double x, double depth, double cornerRadius) {
            return DockCorner{{wall.edge, static_cast<float>(x)}, static_cast<float>(depth), static_cast<float>(cornerRadius)};
        };
        double run = band - wall.drop, foot = wall.x + wall.outward * run * k;
        if (wall.role == Role::Square) return DockPolygon{at(wall.x, wall.drop, 0), at(wall.x, band + bleed, 0)};
        double curve = wall.flared ? sRadius : rounding;
        DockPolygon list{at(wall.x, wall.drop, curve)};
        if (wall.flared) {
            double tip = foot + wall.outward * curve * tau;
            list.insert(list.end(), {at(foot, band, curve), at(tip, band, 0), at(tip, band + bleed, 0)});
        } else if (style.shape == DockShape::Island) {
            list.push_back(at(foot, band, rounding));
        } else {
            list.push_back(at(foot + wall.outward * bleed * k, band + bleed, k > 0 ? 0 : rounding));
        }
        return list;
    };
    auto walk = [&](DockPolygon const& polygon, size_t first, size_t count, auto const& visit) {
        auto fillets = Fillets(polygon);
        auto steps = [](double length) { return std::max(1, static_cast<int>(std::ceil(length / 0.1))); };
        for (size_t j = 0; j < count; ++j) {
            size_t i = (first + j) % polygon.size();
            auto const& corner = polygon[i];
            auto const& fillet = fillets[i];
            double x = corner.x.offset, depth = corner.depth, rho = corner.radius;
            double a = std::atan2(fillet.inDepth - fillet.centreDepth, fillet.inX - fillet.centreX);
            for (int s = 0, n = steps(rho * std::abs(fillet.sweep)); s <= n; ++s)
                visit(x + fillet.centreX + rho * std::cos(a + fillet.sweep * s / n),
                      depth + fillet.centreDepth + rho * std::sin(a + fillet.sweep * s / n));
            if (j + 1 == count) break;
            size_t next = (i + 1) % polygon.size();
            double x0 = x + fillet.outX, d0 = depth + fillet.outDepth;
            double x1 = polygon[next].x.offset + fillets[next].inX, d1 = polygon[next].depth + fillets[next].inDepth;
            for (int s = 0, n = steps(std::hypot(x1 - x0, d1 - d0)); s <= n; ++s)
                visit(x0 + (x1 - x0) * s / n, d0 + (d1 - d0) * s / n);
        }
    };
    auto over = [](Plate const& plate, double depth) {
        return std::max({0.0, plate.top + plate.radius - depth, depth - (plate.bottom - plate.radius)});
    };
    auto beside = [&](DockPolygon const& polygon, size_t first, size_t count, Plate const& plate, auto const& visit) {
        double previousX = NAN, previousDepth = NAN;
        walk(polygon, first, count, [&](double x, double depth) {
            for (double row : {plate.top, plate.bottom})
                if ((previousDepth - row) * (depth - row) < 0)
                    visit(previousX + (x - previousX) * (row - previousDepth) / (depth - previousDepth), row);
            if (depth >= plate.top && depth <= plate.bottom) visit(x, depth);
            previousX = x, previousDepth = depth;
        });
    };
    auto room = [&](DockPolygon const& polygon, size_t first, size_t count, double outward, Plate const& plate, double clearance,
                    bool outwardToo = false) {
        double grown = plate.radius + clearance, least = INFINITY;
        auto visit = [&](double x, double depth) {
            if (double o = over(plate, depth); o <= grown)
                least = std::min(least, outward * x + plate.inset + plate.radius - std::sqrt(grown * grown - o * o));
        };
        if (plate.beside) beside(polygon, first, count, plate, visit);
        else walk(polygon, first, count, visit);
        return outwardToo ? least : std::max(0.0, least);
    };
    auto build = [&](Wall const& left, Wall const& right, DockPolygon const& ramp) {
        auto leftCorners = corners(left), rightCorners = corners(right);
        DockPolygon polygon{leftCorners.front()};
        polygon.insert(polygon.end(), ramp.begin(), ramp.end());
        polygon.insert(polygon.end(), rightCorners.begin(), rightCorners.end());
        polygon.insert(polygon.end(), leftCorners.rbegin(), leftCorners.rend() - 1);
        return polygon;
    };
    struct Bar { Wall left, right; DockPolygon ramp; double leftReach, rightReach; };
    auto place = [&](Wall left, Wall right, DockPolygon ramp) {
        auto polygon = build(left, right, ramp);
        size_t leftCount = corners(left).size(), rightCount = corners(right).size(), leftFirst = polygon.size() + 1 - leftCount;
        if (!ramp.empty()) {
            double end = ramp.back().x.offset + Fillets(polygon)[ramp.size()].outX + lastButton.inset;
            double shift = std::min(room(polygon, 1, ramp.size(), 1, lastButton, kSlantClearance), end);
            if (auto box = iconFrom(content.lastButtonIcon, lastButton.inset - kDockPadding))
                shift = std::min(shift, room(polygon, 1, ramp.size(), 1, *box, kIconGap));
            for (auto& corner : ramp) corner.x.offset -= static_cast<float>(shift);
        }
        auto moveIn = [&](Wall& wall, size_t first, size_t count) {
            if (wall.role == Role::Square) return;
            if (k == 0 && !wall.flared) return;
            double in = wall.icon ? room(polygon, first, count, wall.outward, *wall.icon, kIconGap, true) : INFINITY;
            if (!std::isfinite(in)) in = room(polygon, first, count, wall.outward, wall.plate, kSlantClearance);
            wall.x -= wall.outward * in;
        };
        moveIn(left, leftFirst, leftCount);
        moveIn(right, 1 + ramp.size(), rightCount);
        auto placed = build(left, right, ramp);
        auto reach = [&](Wall const& wall, size_t first, size_t count) {
            double most = 0;
            walk(placed, first, count, [&](double x, double depth) {
                if (depth <= band) most = std::max(most, wall.outward * (x - wall.x));
            });
            return most;
        };
        return Bar{left, right, ramp, reach(left, leftFirst, leftCount), reach(right, 1 + ramp.size(), rightCount)};
    };
    Wall start{HullEdge::Left, 0, -1, 0, arc, Role::Start, buttons,
               content.buttonIcon ? std::optional<Plate>(icon(*content.buttonIcon)) : std::nullopt};
    Wall trayEnd = std::isfinite(square)
        ? Wall{HullEdge::Right, square, 1, drop, false, Role::Square}
        : Wall{HullEdge::Right, 0, 1, drop, arc, Role::TrayEnd, tray,
               content.trayIcon ? std::optional<Plate>(icon(*content.trayIcon)) : std::nullopt};
    if (style.layout == DockLayout::Separate) {
        double trayBar = trayWidth + 2 * kDockPadding, provisional = -(trayBar + style.barGap);
        Plate lastButtonPlate = plate(kDockPadding - provisional, buttonInsets, content.buttonRadius),
              firstTrayPlate = plate(kDockPadding - trayBar, trayInsets, content.trayRadius);
        auto buttonBar = place(start, {HullEdge::Right, provisional, 1, 0, arc, Role::Facing, lastButtonPlate,
                                       iconFrom(content.lastButtonIcon, -provisional)}, {});
        auto trayBarPlaced = place({HullEdge::Right, -trayBar, -1, drop, arc, Role::Facing, firstTrayPlate,
                                    iconFrom(content.firstTrayIcon, -trayBar)},
                                   trayEnd, {});
        double movedIn = provisional - buttonBar.right.x;
        double buttonSpan = kDockPadding - movedIn + buttonBar.rightReach;
        double traySpan = kDockPadding - (trayBarPlaced.left.x + trayBar) + trayBarPlaced.leftReach;
        outline.gap = style.barGap + buttonSpan + traySpan;
        outline.reach = trayBarPlaced.right.x + trayBarPlaced.rightReach;
        buttonBar.right.x = -(trayWidth + outline.gap) - movedIn;
        outline.polygons.push_back(build(buttonBar.left, buttonBar.right, {}));
        outline.polygons.push_back(build(trayBarPlaced.left, trayBarPlaced.right, {}));
    } else {
        DockPolygon ramp;
        if (drop > 0) {
            double stepK = k, stepTau = tau;
            if (drop < band - drop) {
                double phi = std::acos(1 - drop / (2 * sRadius));
                stepK = 1 / std::tan(phi), stepTau = std::tan(phi / 2);
            }
            double upper = -(kDockPadding + trayWidth) + sRadius * stepTau;
            ramp = {{{HullEdge::Right, static_cast<float>(upper)}, 0, static_cast<float>(sRadius)},
                    {{HullEdge::Right, static_cast<float>(upper + drop * stepK)}, static_cast<float>(drop),
                     static_cast<float>(sRadius)}};
        }
        auto dock = place(start, trayEnd, ramp);
        outline.reach = dock.right.x + dock.rightReach;
        if (drop > 0 || k > 0 || style.shape != DockShape::Island || std::isfinite(square))
            outline.polygons.push_back(build(dock.left, dock.right, dock.ramp));
    }
    return outline;
}

struct DockHull { float left{}, top{}, right{}, bottom{}; };

void TraceOutline(ID2D1GeometrySink* sink, DockOutline const& outline, DockHull const& hull) {
    double farSide = outline.atTop ? hull.bottom : hull.top, inward = outline.atTop ? -1 : 1;
    for (auto const& polygon : outline.polygons) {
        auto fillets = Fillets(polygon);
        for (size_t i = 0; i < polygon.size(); ++i) {
            auto const& corner = polygon[i];
            auto const& fillet = fillets[i];
            double x = (corner.x.edge == HullEdge::Left ? hull.left : hull.right) + corner.x.offset;
            auto at = [&](double dx, double depth) {
                return D2D1_POINT_2F{float(x + dx), float(farSide + inward * (corner.depth + depth))};
            };
            if (i) sink->AddLine(at(fillet.inX, fillet.inDepth));
            else sink->BeginFigure(at(fillet.inX, fillet.inDepth), D2D1_FIGURE_BEGIN_FILLED);
            int arcs = static_cast<int>(std::ceil(std::abs(fillet.sweep) / (3.14159265358979323846 / 2) - 1e-9));
            double rho = corner.radius, step = arcs ? fillet.sweep / arcs : 0, k = 4.0 / 3 * std::tan(step / 4) * rho;
            double a = std::atan2(fillet.inDepth - fillet.centreDepth, fillet.inX - fillet.centreX);
            auto on = [&](double angle, double along) {
                return at(fillet.centreX + rho * std::cos(angle) - along * std::sin(angle),
                          fillet.centreDepth + rho * std::sin(angle) + along * std::cos(angle));
            };
            for (int j = 0; j < arcs; ++j, a += step) sink->AddBezier({on(a, k), on(a + step, -k), on(a + step, 0)});
        }
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    }
}

ID2D1Factory* OutlineFactory() {
    static winrt::com_ptr<ID2D1Factory> factory = [] {
        winrt::com_ptr<ID2D1Factory> created;
        winrt::check_hresult(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED,
            __uuidof(ID2D1Factory), nullptr, created.put_void()));
        return created;
    }();
    return factory.get();
}
winrt::com_ptr<ID2D1PathGeometry> OutlineGeometry(DockOutline const& outline, DockHull const& hull) {
    winrt::com_ptr<ID2D1PathGeometry> geometry;
    winrt::check_hresult(OutlineFactory()->CreatePathGeometry(geometry.put()));
    winrt::com_ptr<ID2D1GeometrySink> sink;
    winrt::check_hresult(geometry->Open(sink.put()));
    sink->SetFillMode(D2D1_FILL_MODE_WINDING);
    TraceOutline(sink.get(), outline, hull);
    winrt::check_hresult(sink->Close());
    return geometry;
}

// The mingw SDK lacks windows.graphics.interop.h; IID from the Windows SDK 10.0.26100 header.
MIDL_INTERFACE("0657AF73-53FD-47CF-84FF-C8492D2A80A3")
IGeometrySource2DInterop : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry**) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryGetGeometryUsingFactory(ID2D1Factory*, ID2D1Geometry**) = 0;
};
__CRT_UUID_DECL(IGeometrySource2DInterop, 0x0657AF73, 0x53FD, 0x47CF, 0x84, 0xFF, 0xC8, 0x49, 0x2D, 0x2A, 0x80, 0xA3)
struct GeometrySource : winrt::implements<GeometrySource, winrt::Windows::Graphics::IGeometrySource2D,
                                          IGeometrySource2DInterop> {
    winrt::com_ptr<ID2D1Geometry> geometry;
    HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry** value) noexcept override {
        geometry.copy_to(value);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE TryGetGeometryUsingFactory(ID2D1Factory*, ID2D1Geometry** value) noexcept override {
        *value = nullptr;
        return E_NOTIMPL;
    }
};
CompositionPath OutlinePath(DockOutline const& outline, DockHull const& hull) {
    auto source = winrt::make_self<GeometrySource>();
    source->geometry = OutlineGeometry(outline, hull);
    return CompositionPath(source.as<winrt::Windows::Graphics::IGeometrySource2D>());
}

DrawnOutline::Kind OutlineKind(DockOutline const& outline) {
    using Kind = DrawnOutline::Kind;
    return NeedsPath(outline) ? Kind::Path : HullOnly(outline) ? Kind::Hull : Kind::Bleed;
}
DrawnOutline HullOutline(CompositionRoundedRectangleGeometry const& hull, DockOutline const& outline) {
    auto kind = OutlineKind(outline);
    if (kind == DrawnOutline::Kind::Hull) return {kind, hull};
    auto compositor = hull.Compositor();
    if (kind == DrawnOutline::Kind::Path) return {kind, compositor.CreatePathGeometry()};
    auto extended = compositor.CreateRoundedRectangleGeometry();
    extended.CornerRadius(hull.CornerRadius());
    extended.Offset(hull.Offset());
    extended.Size(hull.Size());
    return {kind, extended};
}
void RoundBleed(DrawnOutline const& outline, float radius) {
    if (outline.kind == DrawnOutline::Kind::Bleed)
        outline.geometry.as<CompositionRoundedRectangleGeometry>().CornerRadius({radius, radius});
}
void BindBleed(DrawnOutline const& outline, CompositionRoundedRectangleGeometry const& hull,
               CompositionPropertySet const& metrics) {
    if (outline.kind != DrawnOutline::Kind::Bleed) return;
    auto outlineOffset = metrics.Compositor().CreateExpressionAnimation(
        L"Vector2(dock.Offset.X, dock.Offset.Y - geometry.bleedTop)");
    auto outlineSize = metrics.Compositor().CreateExpressionAnimation(
        L"Vector2(dock.Size.X, dock.Size.Y + geometry.bleed)");
    for (auto const& expression : {outlineOffset, outlineSize}) {
        expression.SetReferenceParameter(L"dock", hull);
        expression.SetReferenceParameter(L"geometry", metrics);
    }
    outline.geometry.StartAnimation(L"Offset", outlineOffset);
    outline.geometry.StartAnimation(L"Size", outlineSize);
}
void StopOutline(DrawnOutline const& outline) {
    if (outline.kind == DrawnOutline::Kind::Path) {
        auto path = outline.geometry.as<CompositionPathGeometry>();
        if (auto controller = path.TryGetAnimationController(L"Path")) controller.StopAnimation(L"Progress");
        path.StopAnimation(L"Path");
    } else {
        outline.geometry.StopAnimation(L"Offset");
        outline.geometry.StopAnimation(L"Size");
    }
}
bool SetOutline(DrawnOutline& drawn, Compositor const& compositor, DockOutline const& outline, DockHull const& hull) {
    auto kind = OutlineKind(outline);
    bool path = kind == DrawnOutline::Kind::Path;
    bool created = !drawn.geometry || path != (drawn.kind == DrawnOutline::Kind::Path);
    if (created)
        drawn.geometry = path ? CompositionGeometry(compositor.CreatePathGeometry())
                              : compositor.CreateRoundedRectangleGeometry();
    drawn.kind = kind;
    if (path) {
        drawn.geometry.as<CompositionPathGeometry>().Path(OutlinePath(outline, hull));
    } else {
        float depth = OutlineDepth(outline, hull.bottom - hull.top);
        auto rect = drawn.geometry.as<CompositionRoundedRectangleGeometry>();
        rect.Offset({hull.left, outline.atTop ? hull.bottom - depth : hull.top});
        rect.Size({hull.right - hull.left, depth});
        rect.CornerRadius({outline.radius, outline.radius});
    }
    return created;
}

// ==LiquidGlassCore:material==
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

// ==/LiquidGlassCore:material==
LiquidSettings g_liquidSettings;

LiquidSettings ReadLiquidSettings(settingsjson::JsonObject const& settings) {
    auto percent = [&settings](PCWSTR key) { return LocalClamped(settings, key) / 100.0f; };
    LiquidSettings result;
    result.surface = static_cast<float>(LocalChoice(settings, L"liquid.surface"));
    result.bezelWidth = float(LocalClamped(settings, L"liquid.bezelWidth"));
    result.thickness = float(LocalClamped(settings, L"liquid.thickness"));
    result.refractiveIndex = percent(L"liquid.refractiveIndex");
    result.refraction = percent(L"liquid.refraction");
    result.aberration = LocalBool(settings, L"liquid.aberrationEnabled") ? percent(L"liquid.aberration") : 0.0f;
    result.blur = percent(L"liquid.blur");
    result.sharpRimBlur = LocalBool(settings, L"liquid.sharpRimBlur") ? 0.25f : 0.0f;
    bool bodyEnabled = LocalBool(settings, L"liquid.bodyEnabled");
    result.bodySaturation = bodyEnabled ? percent(L"liquid.bodySaturation") : 1.0f;
    result.bodyBrightness = bodyEnabled ? percent(L"liquid.bodyBrightness") : 1.0f;
    result.bodyTint = bodyEnabled ? percent(L"liquid.bodyTint") : 0.0f;
    auto tintChoice = LocalString(settings, L"liquid.bodyTintColor");
    if (tintChoice == L"white") {
        result.bodyTintMode = 1.0f;
        result.bodyTintR = result.bodyTintG = result.bodyTintB = 1.0f;
    } else if (tintChoice == L"dark") {
        result.bodyTintMode = 1.0f;
        result.bodyTintR = 24.0f / 255.0f;
        result.bodyTintG = 26.0f / 255.0f;
        result.bodyTintB = 32.0f / 255.0f;
    } else if (tintChoice == L"custom") {
        result.bodyTintMode = 1.0f;
        unsigned rgb = wcstoul(LocalString(settings, L"liquid.bodyTintCustomColor").c_str() + 1, nullptr, 16);
        result.bodyTintR = ((rgb >> 16) & 255) / 255.0f;
        result.bodyTintG = ((rgb >> 8) & 255) / 255.0f;
        result.bodyTintB = (rgb & 255) / 255.0f;
    } else {
        result.bodyTintMode = 0.0f;
        result.bodyTintR = result.bodyTintG = result.bodyTintB = 1.0f;
    }
    result.lightAngle = LocalClamped(settings, L"liquid.lightAngle") * (3.14159265f / 180);
    result.rimOpacity = percent(L"liquid.rimOpacity");
    result.rimSaturation = percent(L"liquid.rimSaturation");
    result.rimBounce = LocalBool(settings, L"liquid.asymmetricRim") ? percent(L"liquid.rimBounce") : 1.0f;
    result.fresnel = LocalBool(settings, L"liquid.fresnelEnabled") ? percent(L"liquid.fresnel") : 0.0f;
    return result;
}

DockBorder ReadBorder(settingsjson::JsonObject const& settings, PCWSTR prefix) {
    if (!LocalBool(settings, prefix)) return {};
    std::wstring key(prefix);
    auto choice = LocalString(settings, (key + L"Color").c_str());
    auto alpha = uint8_t(std::lround(LocalClamped(settings, (key + L"Opacity").c_str()) * 255 / 100.0));
    winrt::Windows::UI::Color color{alpha, 128, 128, 128};
    if (choice == L"black") color = {alpha, 0, 0, 0};
    else if (choice == L"white") color = {alpha, 255, 255, 255};
    else if (choice == L"custom") {
        unsigned rgb = wcstoul(LocalString(settings, (key + L"CustomColor").c_str()).c_str() + 1, nullptr, 16);
        color = {alpha, uint8_t(rgb >> 16), uint8_t(rgb >> 8), uint8_t(rgb)};
    }
    return {color, LocalClamped(settings, (key + L"Width").c_str()) / 2.0f};
}

LiquidSettings ReadUiLiquidSettings(settingsjson::JsonObject const& ui, float scale) {
    settingsjson::JsonObject optics;
    for (auto const& field : kSettingFields) {
        if (!field.mirrorOf) continue;
        optics.Insert(field.mirrorOf,
            field.kind == SettingKind::Toggle ?
                settingsjson::JsonValue::CreateBooleanValue(LocalBool(ui, field.key)) :
            field.kind == SettingKind::Choice || field.kind == SettingKind::Color ?
                settingsjson::JsonValue::CreateStringValue(LocalString(ui, field.key)) :
                settingsjson::JsonValue::CreateNumberValue(LocalInt(ui, field.key) / field.displayDivisor));
    }
    auto result = ReadLiquidSettings(optics);
    ScaleLiquidSettings(result, scale);
    return result;
}

Media::AcrylicBrush GlassMaterial(bool frosted, bool dark) {
    Media::AcrylicBrush acrylic;
    acrylic.BackgroundSource(Media::AcrylicBackgroundSource::Backdrop);
    acrylic.TintColor(dark ? winrt::Windows::UI::Color{255, 24, 26, 32}
                           : winrt::Windows::UI::Color{255, 250, 252, 255});
    acrylic.TintOpacity(frosted ? 0.45 : 0.08);
    acrylic.TintLuminosityOpacity(frosted ? 0.65 : 0.12);
    acrylic.FallbackColor(kBodyFill[dark]);
    return acrylic;
}

// ==LiquidGlassCore:gaussian==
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
// ==/LiquidGlassCore:gaussian==

DockTheme ParseTheme(std::wstring_view name) {
    if (name == L"glass") return DockTheme::Glass;
    if (name == L"frosted") return DockTheme::Frosted;
    if (name == L"liquid") return DockTheme::Liquid;
    return DockTheme::Native;
}

FontColorMode ParseFontColor(std::wstring_view name) {
    if (name == L"light") return FontColorMode::Light;
    if (name == L"dark") return FontColorMode::Dark;
    if (name == L"adaptive") return FontColorMode::Adaptive;
    return FontColorMode::Default;
}

using TaskbarConfiguration_GetFrameSize_t = double(WINAPI*)(int);
TaskbarConfiguration_GetFrameSize_t TaskbarConfiguration_GetFrameSize_Original;
double WINAPI TaskbarConfiguration_GetFrameSize_Hook(int taskbarSize) {
    double height = TaskbarConfiguration_GetFrameSize_Original(taskbarSize);
    double adjustment = DockFrameAdjustment(g_dockEdgeDistance);
    if (adjustment != 0 && !g_dockingDisabled &&
        (taskbarSize == 1 || taskbarSize == 2) &&
        std::isfinite(height) && height > 0 && height + adjustment > 0 &&
        !TaskbarIconSizeLoaded())
        height += adjustment;
    return height;
}

void* g_taskBandVtable{};
void* g_secondaryTaskBandVtable{};
using GetTaskbarHost_t = void*(WINAPI*)(void*, void**);
GetTaskbarHost_t GetTaskbarHost_Original;
GetTaskbarHost_t GetSecondaryTaskbarHost_Original;
using Decref_t = void(WINAPI*)(void*);
Decref_t Decref_Original;
void* g_frameHeight{};
size_t g_hostElementOffset{};
bool ClassIs(HWND window, const wchar_t* expected);

template<typename T>
bool ReadLocal(const void* address, T& value) {
    SIZE_T bytes{};
    return address && ReadProcessMemory(GetCurrentProcess(), address, &value, sizeof(value), &bytes) &&
           bytes == sizeof(value);
}

void* g_trayPreferenceVtable{};
size_t g_trayPreferenceOffset{};
std::set<uint64_t> g_verifiedTrayIds;

size_t TrayPreferenceOffset(std::span<const BYTE> code) {
    // NotificationAreaIcon2 saves the constructor's (id, registry-key) pair.
    // Recognize this compiler shape rather than assuming an object offset.
    constexpr BYTE savePair[]{0x4D, 0x8B, 0xF0}; // mov r14,r8
    constexpr BYTE saveThis[]{0x48, 0x8B, 0xF9}; // mov rdi,rcx
    constexpr BYTE storeId[]{0x49,0x8B,0x06,0x48,0x89,0x87}; // mov rax,[r14]; mov [rdi+offset],rax
    auto prefix = code.first(std::min<size_t>(64, code.size()));
    if (std::search(prefix.begin(), prefix.end(), std::begin(savePair), std::end(savePair)) == prefix.end() ||
        std::search(prefix.begin(), prefix.end(), std::begin(saveThis), std::end(saveThis)) == prefix.end())
        return 0;
    auto match = std::search(code.begin(), code.end(), std::begin(storeId), std::end(storeId));
    if (match == code.end() || code.end() - match < 10) return 0;
    uint32_t offset{};
    memcpy(&offset, &*(match + 6), sizeof(offset));
    if (offset < 64 || offset > 1024 || offset % sizeof(void*)) return 0;
    if (std::search(match + 10, code.end(), std::begin(storeId), std::end(storeId)) != code.end()) return 0;
    return offset;
}

void ResolveTrayPreferenceSymbols() {
    HMODULE module = GetModuleHandleW(L"taskbar.dll");
    WH_FIND_SYMBOL_OPTIONS options{sizeof(options), nullptr, TRUE};
    WH_FIND_SYMBOL symbol{};
    HANDLE search = Wh_FindFirstSymbol(module, &options, &symbol);
    if (!search) return;
    void* constructor{};
    do {
        auto text = symbol.symbolDecorated ? symbol.symbolDecorated : symbol.symbol;
        if (!text) continue;
        std::wstring_view name(text);
        if (name.starts_with(L"??0NotificationAreaIcon2@implementation@Shell@UI@WindowsUdk@winrt@@") &&
            name.find(L"NotificationAreaIconIdentity") != name.npos)
            constructor = symbol.address;
        if (name.starts_with(L"??_7?$heap_implements@UNotificationAreaIcon2@implementation@Shell@UI@WindowsUdk@winrt@@"))
            g_trayPreferenceVtable = symbol.address;
        if (constructor && g_trayPreferenceVtable) break;
    } while (Wh_FindNextSymbol(search, &symbol));
    Wh_FindCloseSymbol(search);
    std::array<BYTE, 0x300> code{};
    if (constructor && g_trayPreferenceVtable && ReadLocal(constructor, code))
        g_trayPreferenceOffset = TrayPreferenceOffset(code);
    Wh_Log(L"[UWTRAY] persistent identity support=%d", bool(g_trayPreferenceOffset));
}

uint64_t TrayPreferenceIdFromAbi(void* pointer) {
    if (!pointer || !g_trayPreferenceVtable || !g_trayPreferenceOffset) return 0;
    auto address = reinterpret_cast<uintptr_t>(pointer);
    for (size_t back = 0; back <= 64 && address >= back; back += sizeof(void*)) {
        void* vtable{};
        if (!ReadLocal(reinterpret_cast<void*>(address - back), vtable)) continue;
        if (vtable != g_trayPreferenceVtable) continue;
        uint64_t id{};
        if (ReadLocal(reinterpret_cast<void*>(address - back + g_trayPreferenceOffset), id)) return id;
    }
    return 0;
}

bool HostElementOffset(const BYTE (&code)[8], size_t& offset) {
    // x64: sub rsp,imm8; add rcx,imm8. No guessed offset on a changed build.
    if (code[0] != 0x48 || code[1] != 0x83 || code[2] != 0xEC ||
        code[4] != 0x48 || code[5] != 0x83 || code[6] != 0xC1 ||
        code[7] < sizeof(void*) || code[7] > 0x7F || code[7] % sizeof(void*)) return false;
    offset = code[7];
    return true;
}

void* TaskBandInterface(void* object, void* expectedVtable) {
    if (!object) return nullptr;
    for (size_t i = 0; i < 20; ++i) {
        auto address = reinterpret_cast<uintptr_t>(object) + i * sizeof(void*);
        void* vtable{};
        if (!ReadLocal(reinterpret_cast<void*>(address), vtable)) return nullptr;
        if (vtable == expectedVtable) return reinterpret_cast<void*>(address);
    }
    return nullptr;
}

XamlRoot RootFromHost(void* (&host)[2]) {
    struct Release {
        void** host;
        ~Release() { if (host[1]) Decref_Original(host[1]); }
    } release{host};
    if (!host[0] || !host[1]) return nullptr;
    IUnknown* element{};
    if (!ReadLocal(reinterpret_cast<BYTE*>(host[0]) + g_hostElementOffset, element) || !element)
        return nullptr;
    FrameworkElement frame{nullptr};
    if (FAILED(element->QueryInterface(winrt::guid_of<FrameworkElement>(), winrt::put_abi(frame))))
        return nullptr;
    return frame ? frame.XamlRoot() : nullptr;
}

XamlRoot ExistingRoot(HWND taskbar) {
    DWORD pid{};
    DWORD thread = GetWindowThreadProcessId(taskbar, &pid);
    bool secondary = ClassIs(taskbar, L"Shell_SecondaryTrayWnd");
    if (pid != GetCurrentProcessId() || thread != GetCurrentThreadId() ||
        (!secondary && !ClassIs(taskbar, L"Shell_TrayWnd"))) return nullptr;
    HWND bandWindow = secondary ? FindWindowEx(taskbar, nullptr, L"WorkerW", nullptr)
                                : static_cast<HWND>(GetProp(taskbar, L"TaskbandHWND"));
    DWORD bandPid{};
    if (!bandWindow || GetWindowThreadProcessId(bandWindow, &bandPid) != thread || bandPid != pid)
        return nullptr;
    void* site = TaskBandInterface(reinterpret_cast<void*>(GetWindowLongPtr(bandWindow, 0)),
                                  secondary ? g_secondaryTaskBandVtable : g_taskBandVtable);
    if (!site) return nullptr;
    void* host[2]{};
    (secondary ? GetSecondaryTaskbarHost_Original : GetTaskbarHost_Original)(site, host);
    return RootFromHost(host);
}

constexpr wchar_t kTrayShift[] = L"Windhawk.UWPOS05.TrayShift";
constexpr wchar_t kTrayDispatcher[] = L"Windhawk.UWPOS08.Dispatcher";
constexpr wchar_t kPanelPosition[] = L"Windhawk.UWPOS05.PanelPosition";
constexpr wchar_t kPanelTaskbar[] = L"Windhawk.UWPOS05.PanelTaskbar";
#ifndef UWPANEL_PENDING_PROPERTY
#define UWPANEL_PENDING_PROPERTY L"Windhawk.UWPOS09.PanelPending"
#endif
constexpr wchar_t kPanelPending[] = UWPANEL_PENDING_PROPERTY;
decltype(&SetWindowPos) SetWindowPos_Original;
decltype(&DwmSetWindowAttribute) DwmSetWindowAttribute_Original;
decltype(&DestroyWindow) DestroyWindow_Original;
thread_local bool g_panelBusy{};
HWINEVENTHOOK g_panelLocationHook{};

HANDLE EncodeShift(int shift) {
    return reinterpret_cast<HANDLE>(uint64_t{static_cast<uint32_t>(shift)} + 1);
}
int DecodeShift(HANDLE value) {
    return static_cast<int32_t>(reinterpret_cast<uintptr_t>(value) - 1);
}
HANDLE EncodePosition(int nativeX, int appliedX) {
    return reinterpret_cast<HANDLE>((uint64_t{static_cast<uint32_t>(nativeX)} << 32) |
                                    static_cast<uint32_t>(appliedX));
}
void DecodePosition(HANDLE value, int& nativeX, int& appliedX) {
    auto bits = reinterpret_cast<uintptr_t>(value);
    nativeX = static_cast<int32_t>(bits >> 32);
    appliedX = static_cast<int32_t>(bits);
}

bool ClassIs(HWND window, const wchar_t* expected) {
    wchar_t name[64];
    return GetClassName(window, name, ARRAYSIZE(name)) && !wcscmp(name, expected);
}

bool IsPanel(HWND window) {
    bool controls = ClassIs(window, L"ControlCenterWindow");
    if (!controls && !ClassIs(window, L"Windows.UI.Core.CoreWindow")) return false;
    DWORD pid{};
    DWORD tid = GetWindowThreadProcessId(window, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;
    wchar_t path[MAX_PATH];
    DWORD length = ARRAYSIZE(path);
    bool read = QueryFullProcessImageName(process, 0, path, &length);
    CloseHandle(process);
    auto name = read ? wcsrchr(path, L'\\') : nullptr;
    if (!name || _wcsicmp(name + 1, controls ? L"ShellHost.exe" : L"ShellExperienceHost.exe")) return false;
    if (controls) return true;
    HANDLE thread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, tid);
    if (!thread) return false;
    PWSTR description{};
    bool actionCenter = SUCCEEDED(GetThreadDescription(thread, &description)) &&
                        description && !wcscmp(description, L"ActionCenter");
    LocalFree(description);
    CloseHandle(thread);
    return actionCenter;
}

bool PlanPanel(RECT work, RECT requested, int shift, HANDLE previous, int& nativeX, int& targetX) {
    int64_t width = int64_t{requested.right} - requested.left;
    int64_t workWidth = int64_t{work.right} - work.left;
    if (width <= 0 || width >= workWidth || requested.top != work.top ||
        requested.bottom != work.bottom || std::abs(int64_t{shift}) > workWidth) return false;
    nativeX = requested.left;
    int oldNative{}, oldApplied{};
    if (previous) {
        DecodePosition(previous, oldNative, oldApplied);
        if (requested.right != work.right && nativeX == oldApplied &&
            oldNative >= work.left && oldNative < work.right)
            nativeX = static_cast<int>(work.right - width);
    }
    if (int64_t{nativeX} + width != work.right) return false;
    targetX = static_cast<int>(std::clamp(int64_t{nativeX} + shift,
                                        int64_t{work.left}, int64_t{work.right} - width));
    return true;
}

HWND PublishedTaskbar(HMONITOR monitor) {
    HWND found{};
    // FindWindowEx includes the Shell windows omitted by EnumWindows here.
    HWND window{};
    for (int i = 0; i < 4096 && (window = FindWindowEx(nullptr, window, nullptr, nullptr)); ++i) {
        if (MonitorFromWindow(window, MONITOR_DEFAULTTONULL) != monitor ||
            !GetProp(window, kTrayShift) ||
            (!ClassIs(window, L"Shell_TrayWnd") && !ClassIs(window, L"Shell_SecondaryTrayWnd"))) continue;
        if (found) return nullptr;
        found = window;
    }
    return found;
}

HANDLE QueryTrayShift(HWND taskbar) {
    if (!taskbar) return nullptr;
    HWND dispatcher = static_cast<HWND>(GetProp(taskbar, kTrayDispatcher));
    if (!dispatcher) return GetProp(taskbar, kTrayShift);
    DWORD barPid{}, dispatcherPid{};
    GetWindowThreadProcessId(taskbar, &barPid);
    GetWindowThreadProcessId(dispatcher, &dispatcherPid);
    if (!barPid || dispatcherPid != barPid || !ClassIs(dispatcher, kWindowClass)) return nullptr;
    DWORD_PTR result{};
    if (!SendMessageTimeout(dispatcher, kQueryTrayMessage, reinterpret_cast<WPARAM>(taskbar), 0,
                            SMTO_ABORTIFHUNG | SMTO_BLOCK, 50, &result)) return nullptr;
    return reinterpret_cast<HANDLE>(result);
}

void RestorePanel(HWND window) {
    auto dpiContext = SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    struct RestoreDpi {
        DPI_AWARENESS_CONTEXT value;
        ~RestoreDpi() { if (value) SetThreadDpiAwarenessContext(value); }
    } restoreDpi{dpiContext};
    HANDLE record = GetProp(window, kPanelPosition);
    if (!record) return;
    int nativeX{}, appliedX{};
    DecodePosition(record, nativeX, appliedX);
    RECT rect{};
    bool owned = IsPanel(window) && GetWindowRect(window, &rect) && rect.left == appliedX;
    RemoveProp(window, kPanelPosition);
    RemoveProp(window, kPanelTaskbar);
    if (owned) {
        bool busy = g_panelBusy;
        g_panelBusy = true;
        BOOL moved = SetWindowPos_Original(window, nullptr, nativeX, rect.top, 0, 0,
                                          SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        g_panelBusy = busy;
        RECT after{};
        Wh_Log(L"[UWPANEL] restore hwnd=%p nativeX=%d ok=%d verified=%d", window, nativeX,
               moved, moved && GetWindowRect(window, &after) && after.left == nativeX);
    }
}

void RestorePanels(HWND taskbar = nullptr, bool ownProcessOnly = false) {
    HWND window{};
    for (int i = 0; i < 4096 && (window = FindWindowEx(nullptr, window, nullptr, nullptr)); ++i) {
        RemoveProp(window, kPanelPending);
        if (!GetProp(window, kPanelPosition) ||
            (taskbar && GetProp(window, kPanelTaskbar) != taskbar)) continue;
        DWORD pid{};
        GetWindowThreadProcessId(window, &pid);
        if (!ownProcessOnly || pid == GetCurrentProcessId()) RestorePanel(window);
    }
}

BOOL WINAPI PanelSetWindowPos(HWND window, HWND after, int x, int y, int cx, int cy, UINT flags) {
    ActiveScope active;
    auto original = [&] { return SetWindowPos_Original(window, after, x, y, cx, cy, flags); };
    if (g_stopping || g_panelBusy || (flags & (SWP_HIDEWINDOW | SWP_ASYNCWINDOWPOS)) ||
        !IsPanel(window))
        return original();
    if (GetAwarenessFromDpiAwarenessContext(GetThreadDpiAwarenessContext()) != DPI_AWARENESS_PER_MONITOR_AWARE)
        return original();
    RECT current{};
    if (!GetWindowRect(window, &current)) return original();
    int left = flags & SWP_NOMOVE ? current.left : x;
    int top = flags & SWP_NOMOVE ? current.top : y;
    int width = flags & SWP_NOSIZE ? current.right - current.left : cx;
    int height = flags & SWP_NOSIZE ? current.bottom - current.top : cy;
    if (width <= 0 || height <= 0 || int64_t{left} + width > INT_MAX ||
        int64_t{top} + height > INT_MAX) return original();
    RECT requested{left, top, left + width, top + height};
    HMONITOR monitor = MonitorFromRect(&requested, MONITOR_DEFAULTTONULL);
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    HWND taskbar = PublishedTaskbar(monitor);
    HANDLE publication = QueryTrayShift(taskbar);
    if (!publication || !GetMonitorInfo(monitor, &info)) return original();
    HANDLE previous = GetProp(window, kPanelPosition);
    HANDLE previousTaskbar = GetProp(window, kPanelTaskbar);
    int nativeX{}, targetX{};
    if (!PlanPanel(info.rcWork, requested, DecodeShift(publication), previous, nativeX, targetX)) {
        Wh_Log(L"[UWPANEL] native fallback hwnd=%p rect=%ld,%ld,%ld,%ld flags=%x", window,
               requested.left, requested.top, requested.right, requested.bottom, flags);
        return original();
    }
    HANDLE record = EncodePosition(nativeX, targetX);
    if (nativeX == targetX) {
        if (previous) {
            x = targetX;
            y = top;
            flags &= ~SWP_NOMOVE;
        }
        BOOL result = original();
        RECT actual{};
        if (result && GetWindowRect(window, &actual) && actual.left == nativeX) {
            RemoveProp(window, kPanelPosition);
            RemoveProp(window, kPanelTaskbar);
        }
        return result;
    }
    if (!SetProp(window, kPanelTaskbar, taskbar)) return original();
    if (!SetProp(window, kPanelPosition, record)) {
        if (previousTaskbar) SetProp(window, kPanelTaskbar, previousTaskbar);
        else RemoveProp(window, kPanelTaskbar);
        return original();
    }
    x = targetX;
    y = top;
    flags &= ~SWP_NOMOVE;
    g_panelBusy = true;
    BOOL result = original();
    g_panelBusy = false;
    RECT readback{};
    bool verified = result && GetWindowRect(window, &readback) && readback.left == targetX;
    Wh_Log(L"[UWPANEL] position hwnd=%p taskbar=%p nativeX=%d targetX=%d shift=%d flags=%x ok=%d verified=%d",
           window, taskbar, nativeX, targetX, DecodeShift(publication), flags, result, verified);
    if (!verified) {
        int oldNative{}, oldApplied{};
        DecodePosition(previous, oldNative, oldApplied);
        if (previous && GetWindowRect(window, &readback) && readback.left == oldApplied) {
            SetProp(window, kPanelPosition, previous);
            if (previousTaskbar) SetProp(window, kPanelTaskbar, previousTaskbar);
        } else {
            RemoveProp(window, kPanelPosition);
            RemoveProp(window, kPanelTaskbar);
        }
    } else {
        RemoveProp(window, kPanelPending);
    }
    if (verified && (!GetProp(taskbar, kTrayShift) || g_stopping)) {
        if (!GetProp(window, kPanelPosition)) {
            SetProp(window, kPanelTaskbar, taskbar);
            SetProp(window, kPanelPosition, record);
        }
        RestorePanel(window);
    }
    return result;
}

HRESULT WINAPI PanelDwmAttribute(HWND window, DWORD attribute, LPCVOID value, DWORD size) {
    ActiveScope active;
    if (!g_stopping && attribute == DWMWA_CLOAK && value && size == sizeof(BOOL) &&
        !*static_cast<const BOOL*>(value) && IsPanel(window)) {
        // Existing taskbar-vertical precedent: position BEFORE native uncloaking.
        Wh_Log(L"[UWPANEL] before-uncloak hwnd=%p", window);
        RECT rect{};
        if (GetWindowRect(window, &rect) &&
            (rect.right - rect.left <= 1 || rect.bottom - rect.top <= 1)) {
            SetProp(window, kPanelPending, reinterpret_cast<HANDLE>(1));
            Wh_Log(L"[UWPANEL] transient-uncloak hwnd=%p rect=%ld,%ld,%ld,%ld",
                   window, rect.left, rect.top, rect.right, rect.bottom);
        }
        PanelSetWindowPos(window, nullptr, 0, 0, 0, 0,
                          SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    return DwmSetWindowAttribute_Original(window, attribute, value, size);
}

void CALLBACK PanelLocationEvent(HWINEVENTHOOK, DWORD event, HWND window,
                                 LONG object, LONG child, DWORD, DWORD) {
    if (g_stopping || event != EVENT_OBJECT_LOCATIONCHANGE || object != OBJID_WINDOW ||
        child != CHILDID_SELF || !window || !GetProp(window, kPanelPending)) return;
    RECT rect{};
    if (!IsPanel(window) || !GetWindowRect(window, &rect)) {
        RemoveProp(window, kPanelPending);
        return;
    }
    if (rect.right - rect.left <= 1 || rect.bottom - rect.top <= 1) return;
    Wh_Log(L"[UWPANEL] final-location hwnd=%p rect=%ld,%ld,%ld,%ld", window,
           rect.left, rect.top, rect.right, rect.bottom);
    PanelSetWindowPos(window, nullptr, 0, 0, 0, 0,
                      SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

BOOL WINAPI PanelDestroyWindow(HWND window) {
    ActiveScope active;
    RemoveProp(window, kPanelPosition);
    RemoveProp(window, kPanelTaskbar);
    RemoveProp(window, kPanelPending);
    RemoveProp(window, kTrayDispatcher);
    if (RemoveProp(window, kTrayShift)) RestorePanels(window);
    return DestroyWindow_Original(window);
}

struct Placement { double buttonsX; double trayX; };

struct Measurements {
    double host{};
    double origin{};
    double startLeft{};
    double trayLeft{};
    double trayWidth{};
    double buttonsWidth{};
    double shift{};
    double center{};
    double backgroundOrigin{};
    double dockHeight{};
    DockInsets insets{};
    DockInsets trayInsets{};
    bool atTop{};
    DockOutline outline{};

    double dockOrigin() const { return origin - backgroundOrigin; }
    double visibleDockHeight() const {
        return dockHeight - insets.top - insets.bottom;
    }
    DockInsets plateInsets() const { return GetButtonInsets(insets, dockHeight); }
    DockInsets trayPlateInsets() const { return GetButtonInsets(trayInsets, dockHeight, g_trayHighlightPadding); }
};

std::wstring Correction() { return L"Max(0, (geometry.threshold - anchor.Offset.X) / 2)"; }
std::wstring StripOrigin() { return L"geometry.dockOrigin + geometry.shift + " + Correction(); }

double ButtonsCenter(double host, double tray, DockStyle const& style, double gap = kGap) {
    return style.alignment == DockAlignment::Buttons ? host / 2 : (host - tray - gap) / 2;
}

constexpr double kSquareSlack = 64;
struct DockFit { double buttonsCenter{}, gap{kGap}, barGap{kBarGap}, square = NAN; };
DockFit FitDock(double host, double buttons, double tray, DockStyle const& style, double radius, double band,
                DockContent const& content) {
    auto normal = MakeOutline(style, tray, radius, band, false, content);
    DockStyle touching = style;
    touching.barGap = 0;
    double touchingGap = style.layout == DockLayout::Separate
        ? MakeOutline(touching, tray, radius, band, false, content).gap : normal.gap;
    bool group = style.alignment == DockAlignment::Group;
    auto right = [&](double gap) { return ButtonsCenter(host, tray, style, gap) + buttons / 2 + gap + tray; };
    DockFit fit{ButtonsCenter(host, tray, style, normal.gap), normal.gap, style.barGap};
    if (right(fit.gap) + kDockPadding + normal.reach <= host) return fit;
    double narrow = std::clamp((right(fit.gap) - host) * (group ? 2 : 1), 0.0, normal.gap - touchingGap);
    fit.gap -= narrow;
    fit.barGap -= narrow;
    fit.buttonsCenter = ButtonsCenter(host, tray, style, fit.gap) - std::max(0.0, right(fit.gap) - host);
    fit.square = host - (fit.buttonsCenter + buttons / 2 + fit.gap + tray + kDockPadding) + kSquareSlack;
    return fit;
}

DockOutline PlacedOutline(DockFit const& fit, DockStyle style, double tray, double radius, double band, bool atTop,
                          DockContent const& content) {
    style.barGap = fit.barGap;
    return MakeOutline(style, tray, radius, band, atTop, content, fit.square);
}

bool Plan(double host, double buttons, double tray, double nativeCenter,
          double nativeTrayLeft, double nativeStartDelta, Placement& result, DockFit const& fit) {
    double buttonsCenter = fit.buttonsCenter, gap = fit.gap;
    if (!std::isfinite(host) || !std::isfinite(buttons) ||
        !std::isfinite(tray) || !std::isfinite(nativeCenter) ||
        !std::isfinite(nativeTrayLeft) || !std::isfinite(nativeStartDelta) ||
        host <= 0 || buttons <= 0 || tray <= 0 ||
        buttonsCenter - buttons / 2 < 0 || buttonsCenter + buttons / 2 + gap + tray > host ||
        std::abs(nativeCenter - host / 2) > 1 || nativeStartDelta > 1 ||
        nativeCenter + nativeStartDelta - buttons / 2 < -1 ||
        nativeCenter + nativeStartDelta + buttons / 2 > host + 1) {
        return false;
    }
    // buttonsX is the pure specification of the button shift; production routes
    // it through BoundaryThreshold's animated correction instead, but the check
    // harness asserts the gap and centering from the pair. Keep both.
    result = {buttonsCenter - nativeCenter - nativeStartDelta,
              buttonsCenter + buttons / 2 + gap - nativeTrayLeft};
    return true;
}

struct OwnedTranslation {
    FrameworkElement element{nullptr};
    float3 original{};
    float3 applied{};
    bool installed{};
};
struct OwnedDock {
    FrameworkElement background{nullptr};
    Visual visual{nullptr};
    CompositionClip originalClip{nullptr};
    CompositionGeometricClip clip{nullptr};
    bool fadeIn{};
    CompositionRoundedRectangleGeometry geometry{nullptr};
    DrawnOutline outline;
    struct MorphKey {
        DockOutline outline;
        float top{}, bottom{}, center{}, host{};
        bool operator==(MorphKey const&) const = default;
    } morph{};
    Shapes::Rectangle fill{nullptr};
    Shapes::Rectangle stroke{nullptr};
    winrt::Windows::Foundation::IInspectable originalFill{nullptr};
    winrt::Windows::Foundation::IInspectable originalStroke{nullptr};
    Media::Brush material{nullptr};
    Media::SolidColorBrush transparentStroke{nullptr};
    ShapeVisual highlights{nullptr};
    ContainerVisual glassLayer{nullptr};
    Visual attachedVisual{nullptr};
    struct HoverPlate {
        ShapeVisual visual{nullptr};
        CompositionRoundedRectangleGeometry geometry{nullptr};
        CompositionPropertySet edges{nullptr};
        CompositionColorBrush fill{nullptr};
        ElementTheme theme{};
        float target[4]{};
        bool placed{}, shown{};
    } hoverPlate;
    std::shared_ptr<LiquidRenderer> liquid;
    ElementTheme materialTheme{};
    bool materialBlocked{};
    ULONGLONG liquidRetryAt{};
    unsigned liquidFailures{};
    RECT lastLiquidRect{};
};
struct NativePlateFill;
struct PlateTemplateValues;
struct ButtonStateObserver;

struct RootLayoutSnapshot {
    struct Values {
        winrt::hstring name;
        int children{};
        winrt::Windows::Foundation::Rect slot{};
        winrt::Windows::Foundation::Size size{},desired{};
        float3 offset{};
        Thickness margin{};
        CornerRadius corners{};
        Visibility visibility{};
        ElementTheme theme{};
        bool operator==(Values const&) const = default;
    };
    struct Node {
        DependencyObject element{nullptr};
        Values values;
    };
    std::vector<Node> nodes;
    std::vector<std::pair<size_t,Values>> changes;
    RECT window{};
    double scale{};
    DockInsets insets{};
    bool highContrast{},ready{};

    bool Visit(DependencyObject const& element, size_t& index, bool capture, unsigned depth=32) {
        if (!element || !depth) return false;
        Values values;
        values.children=Media::VisualTreeHelper::GetChildrenCount(element);
        if (auto frame=element.try_as<FrameworkElement>()) {
            values.name=frame.Name();
            values.slot=Controls::Primitives::LayoutInformation::GetLayoutSlot(frame);
            values.size={float(frame.ActualWidth()),float(frame.ActualHeight())};
            values.desired=frame.DesiredSize();
            values.offset=frame.ActualOffset();
            values.margin=frame.Margin();
            values.visibility=frame.Visibility();
            values.theme=frame.ActualTheme();
            if (auto border=frame.try_as<Controls::Border>()) values.corners=border.CornerRadius();
        }
        if (capture) nodes.push_back({element,values});
        else {
            if (index>=nodes.size() || nodes[index].element!=element ||
                nodes[index].values.children!=values.children) return false;
            if (nodes[index].values!=values) changes.emplace_back(index,values);
        }
        ++index;
        for (int i=0;i<values.children;++i)
            if (!Visit(Media::VisualTreeHelper::GetChild(element,i),index,capture,depth-1)) return false;
        return true;
    }
    void Clear() { ready=false; nodes.clear(); changes.clear(); }
};

struct WidgetSurfaceGuard;
struct Root {
    struct StatePlate {
        Controls::Border element{nullptr};
        winrt::Windows::Foundation::IInspectable originalCorners{nullptr};
        Data::Binding originalCornerBinding{nullptr};
        CornerRadius appliedCorners{};
        bool cornersOwned{};
        std::array<winrt::Windows::Foundation::IInspectable,3> originalLayout{nullptr,nullptr,nullptr};
        std::array<Data::Binding,3> layoutBindings{nullptr,nullptr,nullptr};
        Thickness appliedMargin{};
        double appliedHeight{};
        bool layoutOwned{};
        ShapeVisual rim{nullptr};
        CompositionRoundedRectangleGeometry rimGeometry{nullptr};
        CompositionColorBrush rimFill{nullptr};
        ElementTheme rimTheme{};
        bool rimThemeReady{};
        Visual visual{nullptr};
        CompositionGeometricClip clip{nullptr};
        CompositionRoundedRectangleGeometry clipGeometry{nullptr};
        CompositionPropertySet clipBounds{nullptr};
        bool fillHidden{};
        std::shared_ptr<NativePlateFill> fill{};
        std::shared_ptr<PlateTemplateValues> templateValues{};
        bool templateChecked{};
        uintptr_t buttonOwner{};
        bool trayHighlight{},systemButton{},stateRefreshPending{};
        std::shared_ptr<ButtonStateObserver> trayStates{};
        bool blocked{};
    };
    FrameworkElement frame{nullptr};
    winrt::event_token layoutToken{};
    bool subscribed{};
    OwnedTranslation buttonsTranslation;
    OwnedTranslation trayTranslation;
    OwnedDock dock;
    std::unique_ptr<GlassPointerBinding> glassPointer;
    struct Hover {
        Controls::Border plate{nullptr};
        FrameworkElement widget{nullptr};
        uintptr_t owner{};
        bool tray{}, attention{}, active{}, pressed{}, live{};
    } hover;
    bool pointerOver{};
    bool pointerOverCommitted{};
    std::unique_ptr<DockPointerBinding> hoverPointer;
    bool blocked{};
    unsigned refreshFailures{};
    bool fallbackReported{};
    std::wstring layoutReject;
    struct { ULONGLONG second{}; unsigned count{}; } refreshStorm;
    HWND taskbar{};
    HANDLE publishedShift{};
    bool mappingReported{};
    struct Source {
        uintptr_t identity{};
        winrt::weak_ref<FrameworkElement> element;
        Visual visual{nullptr};
        enum class Life { Active, Hiding, Retired } life{};
        bool requestingAttention{};
        bool stateRefreshPending{};
        bool included{};
        Controls::Border plate{nullptr};
        std::shared_ptr<ButtonStateObserver> states{};
    };
    struct ForegroundState {
        Controls::TextBlock element{nullptr};
        uintptr_t identity{};
        winrt::Windows::Foundation::IInspectable original{nullptr};
        Media::SolidColorBrush brush{nullptr};
        animation::Storyboard transition{nullptr};
        bool owned{};
        AdaptiveTone tone;
    };
    struct TrayIconState {
        winrt::weak_ref<FrameworkElement> element;
        winrt::weak_ref<Controls::Image> image;
        HWND taskbar{};
        std::wstring key;
        TrayIconFiles files;
        Visual originalVisual{nullptr};
        float originalOpacity{};
        bool opacityOwned{};
        AdaptiveTone tone;
        int appliedVariant = -1;
        CompositionVisualSurface surface{nullptr};
        SpriteVisual overlay{nullptr};
        CompositionBrush nativeBrush{nullptr};
        std::array<std::shared_ptr<TrayImageAsset>, 2> custom;
    };
    struct WidgetPlate {
        enum class Kind { TrayAgenda, MediaCard, MediaButton, Generic, GenericCard };
        uintptr_t identity{};
        Kind kind{Kind::Generic};
        FrameworkElement hitElement{nullptr};
        FrameworkElement surfaceElement{nullptr};
        FrameworkElement companionBg{nullptr};
        bool inTray{};
        bool stateRefreshPending{};
        std::shared_ptr<ButtonStateObserver> states{};
        std::shared_ptr<WidgetSurfaceGuard> guard{};
    };
    std::vector<Source> sources;
    std::vector<StatePlate> statePlates;
    std::vector<WidgetPlate> widgetPlates;
    std::vector<ForegroundState> foregrounds;
    ULONGLONG foregroundSampleAt{};
    bool foregroundSamplePending{};
    ExpressionAnimation follower{nullptr};
    ExpressionAnimation buttonsFollower{nullptr};
    winrt::weak_ref<FrameworkElement> anchor;
    CompositionPropertySet metrics{nullptr};
    double nativeRightOverhang{NAN};
    double lead{NAN};
    double hostWidth{};
    Measurements measurements{};
    bool measurementsReady{};
    bool sourceLifecyclePending{};
    RootLayoutSnapshot layout;
    bool retired{};
};
template <class T> void ReleaseVector(std::vector<T>& vector) { std::vector<T>().swap(vector); }
// Globals marked no_destroy skip the CRT destructor, which at process exit
// would release XAML and composition state after XAML has shut down.
[[clang::no_destroy]] std::vector<Root> g_roots;

void PostItemStateRefresh() {
    if (g_stopping || g_busy || g_itemStateRefreshPending || !g_dispatch) return;
    for (auto const& root : g_roots) {
        if (root.retired || root.blocked || !root.measurementsReady) continue;
        if (std::any_of(root.sources.begin(), root.sources.end(),
                        [](auto const& source) { return source.stateRefreshPending; }) ||
            std::any_of(root.statePlates.begin(),root.statePlates.end(),
                        [](auto const& plate) { return (plate.trayHighlight || plate.systemButton) && plate.stateRefreshPending; }) ||
            std::any_of(root.widgetPlates.begin(), root.widgetPlates.end(),
                        [](auto const& widget) { return widget.stateRefreshPending; })) {
            if (PostMessageW(g_dispatch, kRefreshItemStatesMessage, 0, 0))
                g_itemStateRefreshPending = true;
            return;
        }
    }
}

struct BusyScope {
    bool previous = std::exchange(g_busy, true);
    ~BusyScope() { g_busy = previous; PostItemStateRefresh(); }
};

void RequestItemStateRefresh(uintptr_t owner) {
    ActiveScope active;
    if (!owner || g_stopping || GetCurrentThreadId() != g_ownerThread) return;
    for (auto& root : g_roots) {
        if (root.retired) continue;
        for (auto& source : root.sources) {
            if (source.identity != owner) continue;
            source.stateRefreshPending = true;
            PostItemStateRefresh();
            return;
        }
        bool found=false;
        for(auto& plate:root.statePlates)
            if((plate.trayHighlight || plate.systemButton) && plate.buttonOwner==owner) {
                plate.stateRefreshPending=true;
                found=true;
            }
        for (auto& widget : root.widgetPlates)
            if (widget.identity == owner) {
                widget.stateRefreshPending = true;
                found = true;
            }
        if(found) {PostItemStateRefresh();return;}
    }
}

[[clang::no_destroy]] std::vector<Root::TrayIconState> g_trayIcons;
struct LoadedTrayView {
    winrt::weak_ref<FrameworkElement> element;
    winrt::event_token sizeChanged{};
};
[[clang::no_destroy]] std::vector<LoadedTrayView> g_loadedTrayViews;

// WGC sessions can outlive DWM without reporting a D3D device removal. Track
// compositor identity separately so cached frames never survive that boundary.
DWORD QueryCompositorProcessId() noexcept {
    DWORD current{};
    // DWM is protected: ProcessIdToSessionId/OpenProcess can fail even for a
    // read-only query. WTS exposes process identity for our session directly.
    HMODULE module = LoadLibraryExW(L"wtsapi32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return current;
    auto enumerate = reinterpret_cast<decltype(&WTSEnumerateProcessesW)>(
        GetProcAddress(module, "WTSEnumerateProcessesW"));
    auto release = reinterpret_cast<decltype(&WTSFreeMemory)>(
        GetProcAddress(module, "WTSFreeMemory"));
    WTS_PROCESS_INFOW* processes{};
    DWORD session{}, count{};
    if (enumerate && release && ProcessIdToSessionId(GetCurrentProcessId(), &session) &&
        enumerate(WTS_CURRENT_SERVER_HANDLE, 0, 1, &processes, &count)) {
        for (DWORD i = 0; i < count; ++i) {
            if (processes[i].SessionId == session && processes[i].pProcessName &&
                _wcsicmp(processes[i].pProcessName, L"dwm.exe") == 0) {
                current = processes[i].ProcessId;
                break;
            }
        }
        release(processes);
    }
    FreeLibrary(module);
    return current;
}

struct CompositorProcessCache {
    std::mutex mutex;
    DWORD current{};
    ULONGLONG nextProbe{};
    PTP_WORK work{};
    bool pending{},stopping{};
    DWORD Get() {
        std::lock_guard lock(mutex);
        auto now=GetTickCount64();
        if(g_stopping || stopping || pending || now<nextProbe) return current;
        if(!work) work=CreateThreadpoolWork([](PTP_CALLBACK_INSTANCE,void* context,PTP_WORK) {
            ActiveScope active;
            auto& cache=*static_cast<CompositorProcessCache*>(context);
            DWORD process=g_stopping?0:QueryCompositorProcessId();
            std::lock_guard lock(cache.mutex);
            if(process) cache.current=process;
            cache.pending=false;
        },this,nullptr);
        nextProbe=now+1000;
        if(work) {
            pending=true;
            SubmitThreadpoolWork(work);
        }
        return current;
    }
    void Stop() {
        PTP_WORK old{};
        {std::lock_guard lock(mutex);stopping=true;old=std::exchange(work,nullptr);}
        if(old) {
            WaitForThreadpoolWorkCallbacks(old,TRUE);
            CloseThreadpoolWork(old);
        }
        std::lock_guard lock(mutex);
        pending=false;
    }
} g_compositorProcessCache;

DWORD CompositorProcessId() {
    return g_compositorProcessCache.Get();
}

// ==LiquidGlassCore:pipeline==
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
// ==/LiquidGlassCore:pipeline==

struct LiquidRenderer : LiquidGlassCore, std::enable_shared_from_this<LiquidRenderer> {
    struct Source {
        HWND window{};
        bool visualBackdrop{};
        RECT rect{};
        capture::GraphicsCaptureItem item{nullptr};
        capture::Direct3D11CaptureFramePool pool{nullptr};
        capture::GraphicsCaptureSession session{nullptr};
        winrt::event_token frameToken{};
        winrt::event_token closedToken{};
        winrt::com_ptr<ID3D11Texture2D> latest;
        winrt::com_ptr<ID3D11ShaderResourceView> latestView;
        decltype(item.Size()) poolSize{};
        decltype(item.Size()) contentSize{};
        decltype(item.Size()) textureSize{};
        RECT latestTexels{};
        std::chrono::steady_clock::time_point lastFrame{};
        std::atomic<bool> active{};
        std::atomic<bool> closed{};
        std::mutex callbackMutex;
        std::mutex lifecycleMutex;
        winrt::handle readbackReady;
    };

    static constexpr size_t kMaxAppSources = 7;
    static constexpr int32_t kPoolBuffers = 2;
    std::timed_mutex mutex;
    std::mutex renderMutex;
    std::atomic<bool> originDeferred{};
    std::atomic<uint64_t> deferredOrigin{};
    DWORD compositorProcess{};
    ContainerVisual geometryVisual{nullptr};
    std::array<CompositionColorBrush, 4> dockSamples{nullptr, nullptr, nullptr, nullptr};
    std::shared_ptr<Source> geometrySource;
    winrt::com_ptr<ID3D11Texture2D> geometryReadback;
    float compositorBounds[4]{};
    static std::wstring EncodeDip24(std::wstring const& dip) {
        std::wstring value = L"Floor((" + dip + L" + 32768) * 16)";
        return L"ColorRGB(255, Floor(" + value + L" / 65536), Floor(" + value + L" / 256) - Floor(" + value +
               L" / 65536) * 256, " + value + L" - Floor(" + value + L" / 256) * 256)";
    }
    static float DecodeDip24(uint32_t pixel) { return float(pixel & 0xffffffu) / 16 - 32768; }
    struct LensProbe {
        Visual button{nullptr}, anchor{nullptr};
        FrameworkElement plate{nullptr};
        CompositionPropertySet metrics{nullptr};
        ContainerVisual row{nullptr};
        CompositionPropertySet values{nullptr};
        uint32_t tag{};
        float nativeCenter{}, clipCenter{};
    };
    std::array<LensProbe, kMaxButtonLenses> lensProbes;
    float sampledLensX[kMaxButtonLenses][2]{};
    float sampledLensOpacity[kMaxButtonLenses]{};
    uint32_t sampledLensTags[kMaxButtonLenses]{};
    uint32_t nextLensTag{};
    float geometryScale{1};
    bool haveCompositorBounds{};
    bool running{};

    static constexpr PCWSTR kShaderCacheName = L"liquidShaders.v1";
    struct ShaderHost {
        size_t Read(BYTE* data, size_t limit) const {
            return Wh_GetBinaryValue(kShaderCacheName, data, limit);
        }
        void Write(const BYTE* data, size_t size) const {
            if (!Wh_SetBinaryValue(kShaderCacheName, data, size))
                Wh_Log(L"[UWLIQUID] shader cache write failed; using in-memory shaders");
        }
        void Progress(uint16_t completed, uint16_t total) const {
            if (!completed) Wh_Log(L"[UWLIQUID] shader cache miss; compiling liquid glass");
            ReportShaderCompileProgress({ShaderCompilePhase::Compiling, completed, total});
        }
        bool Cancelled() const { return g_stopping; }
    };

    static ShaderBytecode const& GetShaderBytecode() {
        static const ShaderBytecode cache = [] {
            ShaderHost host;
            auto code = LoadShaders(host);
            if (g_shaderProgress.load().phase == ShaderCompilePhase::Idle)
                Wh_Log(L"[UWLIQUID] loaded cached shaders");
            return code;
        }();
        if (g_shaderProgress.load().phase != ShaderCompilePhase::Ready)
            ReportShaderCompileProgress({ShaderCompilePhase::Ready});
        return cache;
    }

    bool geometryReady{};
    HWND taskbar{};
    RECT taskbarRect{};
    UINT width{};
    UINT height{};
    BlurChain blurChain;
    bool pendingPresent{};
    bool presentWorkPending{};
    LensConstants lens{};
    LensConstants motionBase{};
    LensConstants motionObserved{};
    LensConstants motionVelocity{};
    std::chrono::steady_clock::time_point motionSampleAt{};
    std::chrono::steady_clock::time_point motionObservationAt{};
    float motionSampleSeconds{1.0f / 60};
    bool motionActive{};
    bool effectsAnimating{}, pointerActive{};
    struct {
        float edge[4]{}, speed[4]{};
        float blobX{}, blobY{}, blobVx{}, blobVy{}, opacity{}, fadeMs{200};
        int lead{-1};
        bool placed{}, blobSeated{};
    } hover;
    HighlightTuning tuning{};
    float effectDt{16};
    BOOL effectsAllowed{TRUE};
    float pointerX{}, pointerY{};
    std::chrono::steady_clock::time_point effectAt{}, preferenceAt{};
    bool motionObservationPending{};
    std::atomic<HRESULT> failure{S_OK};
    std::atomic<bool> presentedOnce{};
    std::chrono::steady_clock::time_point lastPresent{};
    HMONITOR presentMonitor{};
    HWND presentationWindow{};
    std::chrono::steady_clock::time_point nextDisplayProbe{};
    std::chrono::nanoseconds presentInterval{};
    bool limitToDisplay{true};
    PTP_WORK presentWork{};
    winrt::handle frameLatencyWaitable;
    winrt::handle presentTimer;
    struct PresentWorkContext {
        LiquidRenderer* renderer{};
    };
    std::unique_ptr<PresentWorkContext> presentWorkContext;
    bool compositeDirty{true};
    RECT cachedCompositeRect{};
    float cachedCompositeBodyMode{-1.0f};
    float cachedCompositeTint[3]{};
    bool bodyDirty{true};
    // The editor body samples the composite before any controls are drawn.
    // Their positions, state colors and velocities must not invalidate its blur.
    struct BodyKey {
        float mode, center[2], halfSize[2], radius, border[4], borderWidth, offset[3];
        bool operator==(BodyKey const&) const = default;
    };
    static BodyKey MakeBodyKey(LensConstants const& l) {
        return {l.bodyMode, {l.center[0], l.center[1]}, {l.halfSize[0], l.halfSize[1]}, l.radius,
                {l.border[0], l.border[1], l.border[2], l.border[3]}, l.borderWidth,
                {l.outputOffset[0], l.outputOffset[1], l.outputOffset[2]}};
    }
    BodyKey cachedBodyKey{};
    bool blurDirty{true};
    float cachedBlurStrength{-1.0f};
    int blurOutputSlot{-1};
    struct DockMapKey {
        UINT width{}, height{};
        float center[2]{};
        float halfSize[2]{};
        float radius{};
        float surface{}, bezelWidth{}, thickness{}, refractiveIndex{}, refraction{};
        float lightAngle{}, rimBounce{}, fresnel{}, dpiScale{};
        uint32_t compositorClip{};
        float dockShape[4]{};
        float dockPolygons[4]{};
        float dockCorners[kMaxDockCorners][4]{};
        float dockFillets[kMaxDockCorners][4]{};
    };
    static DockMapKey MakeDockMapKey(LensConstants const& l, UINT w, UINT h, bool clip) {
        DockMapKey key{};
        key.width = w;
        key.height = h;
        std::copy_n(l.center, 2, key.center);
        std::copy_n(l.halfSize, 2, key.halfSize);
        key.radius = l.radius;
        key.surface = l.optics.surface;
        key.bezelWidth = l.optics.bezelWidth;
        key.thickness = l.optics.thickness;
        key.refractiveIndex = l.optics.refractiveIndex;
        key.refraction = l.optics.refraction;
        key.lightAngle = l.optics.lightAngle;
        key.rimBounce = l.optics.rimBounce;
        key.fresnel = l.optics.fresnel;
        key.dpiScale = l.optics.dpiScale;
        key.compositorClip = clip ? 1u : 0u;
        std::copy_n(l.dockShape, 4, key.dockShape);
        std::copy_n(l.dockPolygons, 4, key.dockPolygons);
        memcpy(key.dockCorners, l.dockCorners, sizeof(key.dockCorners));
        memcpy(key.dockFillets, l.dockFillets, sizeof(key.dockFillets));
        return key;
    }
    static bool SameDockMapKey(DockMapKey const& a, DockMapKey const& b) {
        return memcmp(&a, &b, sizeof(a)) == 0;
    }
    bool dockMapValid{};
    bool dockMapCandidateValid{};
    UINT dockMapWidth{};
    bool dockMapAllocationFailed{};
    LensConstants::DockMapLayout cachedLayout{};
    DockMapKey cachedDockMapKey{};
    DockMapKey candidateDockMapKey{};
    uint64_t dockMapBakes{};
    uint64_t dockMapHits{};
    std::vector<std::shared_ptr<Source>> sources;
    std::vector<std::shared_ptr<Source>> parked;
    PTP_WORK sourceWork{};
    bool sourceWorkPending{},sourceUpdatePending{};
    uint64_t sourceRevision{};
    std::vector<std::pair<HWND,RECT>> requestedSources;
    Visual bodyVisual{nullptr};

    winrt::com_ptr<ID3D11Device> device;
    winrt::com_ptr<ID3D11DeviceContext> context;
    direct3d11::IDirect3DDevice graphicsDevice{nullptr};
    winrt::com_ptr<IDXGISwapChain1> swapChain;
    winrt::com_ptr<ID3D11Texture2D> composite;
    winrt::com_ptr<ID3D11RenderTargetView> compositeTarget;
    winrt::com_ptr<ID3D11Texture2D> backBuffer;
    winrt::com_ptr<ID3D11RenderTargetView> backTarget;
    winrt::com_ptr<ID3D11ShaderResourceView> compositeView;
    winrt::com_ptr<ID3D11Texture2D> renderedBody;
    winrt::com_ptr<ID3D11RenderTargetView> renderedBodyTarget;
    winrt::com_ptr<ID3D11ShaderResourceView> renderedBodyView;
    static constexpr UINT kDockSamples = 5;  // Center and four rim taps, matching BakeOutput.
    std::array<winrt::com_ptr<ID3D11RenderTargetView>, kDockSamples> dockMapTargets;
    winrt::com_ptr<ID3D11ShaderResourceView> dockMapView;
    winrt::com_ptr<ID3D11PixelShader> copyPixelShader;
    winrt::com_ptr<ID3D11PixelShader> bakeDockPixelShader;
    winrt::com_ptr<ID3D11Buffer> copyConstants;
    ContainerVisual visualRoot{nullptr};
    SpriteVisual pixels{nullptr};
    winrt::com_ptr<IDXGISwapChain1> layerChain;
    winrt::com_ptr<ID3D11RenderTargetView> layerTarget;
    LensConstants layerLens{};
    UINT layerWidth{}, layerHeight{};
    float layerRows[2]{};
    SpriteVisual layerPixels{nullptr};

    ~LiquidRenderer() { TakeUnderLock().Drain(); }

    CompositionSurfaceBrush CreateChain(Compositor const& compositor, UINT pixelWidth, UINT pixelHeight,
                                        UINT flags, winrt::com_ptr<IDXGISwapChain1>& chain) {
        winrt::com_ptr<IDXGIAdapter> adapter;
        winrt::check_hresult(device.as<IDXGIDevice>()->GetAdapter(adapter.put()));
        winrt::com_ptr<IDXGIFactory2> factory;
        winrt::check_hresult(adapter->GetParent(
            __uuidof(IDXGIFactory2), factory.put_void()));
        DXGI_SWAP_CHAIN_DESC1 swapDescription{};
        swapDescription.Width = pixelWidth;
        swapDescription.Height = pixelHeight;
        swapDescription.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        swapDescription.SampleDesc.Count = 1;
        swapDescription.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        swapDescription.BufferCount = 2;
        swapDescription.Scaling = DXGI_SCALING_STRETCH;
        swapDescription.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        swapDescription.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
        swapDescription.Flags = flags;
        winrt::check_hresult(factory->CreateSwapChainForComposition(
            device.get(), &swapDescription, nullptr, chain.put()));
        winrt::com_ptr<ICompositorInterop> compositorInterop;
        winrt::check_hresult(
            reinterpret_cast<IUnknown*>(winrt::get_abi(compositor))
                ->QueryInterface(kIID_ICompositorInterop,
                                 compositorInterop.put_void()));
        winrt::com_ptr<IUnknown> abiSurface;
        winrt::check_hresult(
            compositorInterop->CreateCompositionSurfaceForSwapChain(
                chain.get(), abiSurface.put()));
        ICompositionSurface surface{
            abiSurface.detach(), winrt::take_ownership_from_abi};
        return compositor.CreateSurfaceBrush(surface);
    }

    bool Initialize(Compositor const& compositor, HWND taskbarWindow,
                    UINT pixelWidth, UINT pixelHeight, HWND displayWindow=nullptr,
                    bool capToDisplay=true) {
        try {
            if (!pixelWidth || !pixelHeight ||
                (taskbarWindow && !capture::GraphicsCaptureSession::IsSupported())) return false;
            taskbar = taskbarWindow;
            presentationWindow = displayWindow;
            limitToDisplay = capToDisplay;
            UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
            D3D_FEATURE_LEVEL levels[]{D3D_FEATURE_LEVEL_11_1,
                                      D3D_FEATURE_LEVEL_11_0,
                                      D3D_FEATURE_LEVEL_10_1,
                                      D3D_FEATURE_LEVEL_10_0};
            D3D_FEATURE_LEVEL selected{};
            HRESULT hr = D3D11CreateDevice(
                nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, levels,
                ARRAYSIZE(levels), D3D11_SDK_VERSION, device.put(), &selected,
                context.put());
            if (FAILED(hr)) return false;
            auto dxgiDevice = device.as<IDXGIDevice>();
            winrt::com_ptr<IInspectable> inspectable;
            winrt::check_hresult(CreateDirect3D11DeviceFromDXGIDevice(
                dxgiDevice.get(), inspectable.put()));
            graphicsDevice = inspectable.as<direct3d11::IDirect3DDevice>();

            auto const& code = GetShaderBytecode();
            InitializeGlass(device.get(), code);
            winrt::check_hresult(device->CreatePixelShader(
                code.copy->GetBufferPointer(), code.copy->GetBufferSize(),
                nullptr, copyPixelShader.put()));
            winrt::check_hresult(device->CreatePixelShader(
                code.bakeDock->GetBufferPointer(), code.bakeDock->GetBufferSize(),
                nullptr, bakeDockPixelShader.put()));
            winrt::check_hresult(device->CreatePixelShader(
                code.bakedDock->GetBufferPointer(), code.bakedDock->GetBufferSize(),
                nullptr, bakedDockPixelShader.put()));
            D3D11_BUFFER_DESC constantDescription{};
            constantDescription.ByteWidth = sizeof(CopyConstants);
            constantDescription.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
            winrt::check_hresult(device->CreateBuffer(
                &constantDescription, nullptr, copyConstants.put()));

            auto surfaceBrush = CreateChain(compositor, pixelWidth, pixelHeight,
                DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT, swapChain);
            auto pacedSwapChain = swapChain.as<IDXGISwapChain2>();
            winrt::check_hresult(pacedSwapChain->SetMaximumFrameLatency(1));
            frameLatencyWaitable.attach(
                pacedSwapChain->GetFrameLatencyWaitableObject());
            if (!frameLatencyWaitable)
                throw winrt::hresult_error(E_FAIL);
            surfaceBrush.Stretch(CompositionStretch::Fill);
            pixels = compositor.CreateSpriteVisual();
            pixels.RelativeSizeAdjustment({1, 1});
            pixels.Brush(surfaceBrush);
            visualRoot = compositor.CreateContainerVisual();
            visualRoot.RelativeSizeAdjustment({1, 1});
            visualRoot.Children().InsertAtBottom(pixels);
            if (!ResizeLocked(pixelWidth, pixelHeight)) {
                TakeLocked().Drain();
                return false;
            }
            presentTimer.attach(CreateWaitableTimerExW(nullptr, nullptr,
                CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_MODIFY_STATE | SYNCHRONIZE));
            if (!presentTimer) winrt::throw_last_error();
            presentWorkContext = std::make_unique<PresentWorkContext>(PresentWorkContext{this});
            presentWork = CreateThreadpoolWork(
                [](PTP_CALLBACK_INSTANCE, void* raw, PTP_WORK) {
                    ActiveScope active;
                    auto renderer =
                        static_cast<PresentWorkContext*>(raw)->renderer;
                    HANDLE waitable{};
                    {
                        std::lock_guard lock(renderer->mutex);
                        if (renderer->running && !FAILED(renderer->failure) &&
                            renderer->geometryReady &&
                            renderer->pendingPresent)
                            waitable = renderer->frameLatencyWaitable.get();
                    }
                    DWORD waited = waitable ? WaitForSingleObject(waitable, 100) : WAIT_FAILED;
                    DWORD error = waitable && waited == WAIT_FAILED ? GetLastError() : 0;
                    if (waited == WAIT_OBJECT_0) {
                        std::chrono::steady_clock::time_point deadline;
                        HANDLE timer{};
                        {
                            std::lock_guard lock(renderer->mutex);
                            deadline = renderer->lastPresent + renderer->presentInterval;
                            timer = renderer->presentTimer.get();
                        }
                        auto remaining = deadline - std::chrono::steady_clock::now();
                        if (timer && remaining > std::chrono::steady_clock::duration::zero()) {
                            using Tick = std::chrono::duration<LONGLONG, std::ratio<1,10000000>>;
                            LARGE_INTEGER due{};
                            due.QuadPart = -std::chrono::ceil<Tick>(remaining).count();
                            waited = SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE) ?
                                WaitForSingleObject(timer, 100) : WAIT_FAILED;
                            if (waited == WAIT_FAILED) error = GetLastError();
                        }
                    }
                    std::unique_lock renderLock(renderer->renderMutex);
                    std::unique_lock stateLock(renderer->mutex);
                    if (!renderer->running || g_stopping) {
                        renderer->presentWorkPending = false;
                        return;
                    }
                    if (waitable && waited == WAIT_FAILED) {
                        renderer->failure =
                            error ? HRESULT_FROM_WIN32(error) : E_FAIL;
                    } else if (waited == WAIT_OBJECT_0 && renderer->running &&
                               !FAILED(renderer->failure) &&
                               renderer->geometryReady &&
                               renderer->pendingPresent) {
                        renderer->lastPresent =
                            std::chrono::steady_clock::now();
                        renderer->RenderCore(&stateLock);
                    }
                    renderer->TakeDeferredOriginLocked();
                    renderer->presentWorkPending = false;
                    if (renderer->running && !g_stopping &&
                        (renderer->motionActive || renderer->effectsAnimating || renderer->pendingPresent))
                        renderer->SchedulePresentLocked();
                }, presentWorkContext.get(), nullptr);
            if (!presentWork) {
                presentWorkContext.reset();
                winrt::throw_last_error();
            }
            running = true;
            Wh_Log(L"[UWLIQUID] renderer initialized taskbar=%p size=%ux%u feature=%x",
                   taskbar, width, height, unsigned(selected));
            return true;
        } catch (...) {
            TakeLocked().Drain();
            Wh_Log(L"[UWLIQUID] renderer init failed hr=%08X",
                   winrt::to_hresult().value);
            return false;
        }
    }

    void FollowDock(CompositionRoundedRectangleGeometry const& geometry, bool observe = true) {
        if (!observe) return;
        auto compositor = pixels.Compositor();
        if (!geometryVisual) {
            auto visual = compositor.CreateContainerVisual();
            visual.Size({8,float(2*(kMaxButtonLenses+1))});
            for (int i=0; i<4; ++i) {
                auto sample = compositor.CreateSpriteVisual();
                sample.Size({2,2}); sample.Offset({float(i*2),0,0});
                dockSamples[i] = compositor.CreateColorBrush();
                sample.Brush(dockSamples[i]);
                visual.Children().InsertAtTop(sample);
            }
            geometryVisual = visual;
        }
        PCWSTR properties[]{L"Offset.X",L"Offset.Y",L"Size.X",L"Size.Y"};
        for (int i=0; i<4; ++i) {
            auto expression = compositor.CreateExpressionAnimation(EncodeDip24(L"dock." + std::wstring(properties[i])));
            expression.SetReferenceParameter(L"dock",geometry);
            dockSamples[i].StartAnimation(L"Color",expression);
        }
        EnsureGeometryCapture();
    }

    void TrackLens(size_t index, Visual const& button, Visual const& anchor,
                    FrameworkElement const& plate,
                    CompositionPropertySet const& metrics,
                    float nativeCenter, float clipCenter) {
        if (!geometryVisual || index >= kMaxButtonLenses) return;
        std::lock_guard lock(mutex);
        auto& probe = lensProbes[index];
        if (probe.button == button && probe.anchor == anchor && probe.plate == plate && probe.metrics == metrics &&
            probe.nativeCenter == nativeCenter && probe.clipCenter == clipCenter) return;
        if (probe.row) geometryVisual.Children().Remove(probe.row);
        auto compositor = geometryVisual.Compositor();
        probe = {};
        probe.button = button; probe.anchor = anchor;
        probe.plate = plate; probe.metrics = metrics;
        probe.nativeCenter = nativeCenter; probe.clipCenter = clipCenter;
        probe.tag = (++nextLensTag & 0xffffffu);
        if (!probe.tag) probe.tag = (++nextLensTag & 0xffffffu);
        probe.values = compositor.CreatePropertySet();
        probe.values.InsertScalar(L"nativeCenter",nativeCenter);
        probe.values.InsertScalar(L"clipCenter",clipCenter);
        probe.row = compositor.CreateContainerVisual();
        probe.row.Size({8,2});
        probe.row.Offset({0,float(2*(index+1)),0});
        for (int component=0;component<2;++component) {
            auto visual = compositor.CreateSpriteVisual();
            visual.Size({2,2}); visual.Offset({float(component*2),0,0});
            auto brush = compositor.CreateColorBrush();
            auto expression = compositor.CreateExpressionAnimation(EncodeDip24(
                StripOrigin() + L" + button.Offset.X + local." + (component ? L"clipCenter" : L"nativeCenter")));
            expression.SetReferenceParameter(L"geometry",metrics);
            expression.SetReferenceParameter(L"button",button);
            expression.SetReferenceParameter(L"anchor",anchor);
            expression.SetReferenceParameter(L"local",probe.values);
            brush.StartAnimation(L"Color",expression);
            visual.Brush(brush);
            probe.row.Children().InsertAtTop(visual);
        }
        auto tag = compositor.CreateSpriteVisual();
        tag.Size({2,2}); tag.Offset({4,0,0});
        tag.Brush(compositor.CreateColorBrush({255,BYTE(probe.tag>>16),BYTE(probe.tag>>8),BYTE(probe.tag)}));
        probe.row.Children().InsertAtTop(tag);
        auto opacity = compositor.CreateSpriteVisual();
        opacity.Size({2,2}); opacity.Offset({6,0,0});
        auto opacityBrush = compositor.CreateColorBrush();
        auto opacityExpression = compositor.CreateExpressionAnimation(
            L"ColorRGB(255, Floor(Clamp(plate.Opacity * button.Opacity, 0, 1) * 255 + 0.5), 0, 0)");
        opacityExpression.SetExpressionReferenceParameter(L"plate",plate.as<IAnimationObject>());
        opacityExpression.SetReferenceParameter(L"button",button);
        opacityBrush.StartAnimation(L"Color",opacityExpression);
        opacity.Brush(opacityBrush);
        probe.row.Children().InsertAtTop(opacity);
        geometryVisual.Children().InsertAtTop(probe.row);
        sampledLensTags[index] = 0;
    }

    void ClearLensProbe(size_t index) {
        if (!geometryVisual || index >= kMaxButtonLenses) return;
        std::lock_guard lock(mutex);
        if (lensProbes[index].row) geometryVisual.Children().Remove(lensProbes[index].row);
        lensProbes[index] = {};
        sampledLensTags[index] = 0;
    }

    void TrimLensProbes(size_t count) {
        if (!geometryVisual) return;
        std::lock_guard lock(mutex);
        for (size_t i=count;i<kMaxButtonLenses;++i) {
            if (lensProbes[i].row) geometryVisual.Children().Remove(lensProbes[i].row);
            lensProbes[i] = {};
            sampledLensTags[i] = 0;
        }
    }

    void EnsureGeometryCapture(bool restart = false) {
        if (!geometryVisual) return;
        std::shared_ptr<Source> old;
        {
            std::lock_guard lock(mutex);
            if (!running || (geometrySource && !geometrySource->closed && !restart)) return;
            old = std::exchange(geometrySource, nullptr);
            haveCompositorBounds = false;
            geometryReadback = nullptr;
        }
        RetireSources({std::move(old)});
        try {
            auto item = capture::GraphicsCaptureItem::CreateFromVisual(geometryVisual);
            auto source = CreateCaptureSource(item, nullptr, {});
            if (!source) return;
            bool accepted{};
            {
                std::lock_guard lock(mutex);
                if (running && !(geometrySource && !geometrySource->closed)) {
                    geometrySource = source;
                    source->active = true;
                    accepted = true;
                }
            }
            if (!accepted) { RetireSources({source}); return; }
            if (!StartSource(source)) source->closed = true;
        } catch (...) {
            Wh_Log(L"[UWLIQUID] compositor sampling unavailable hr=%08X", winrt::to_hresult().value);
        }
    }

    bool ResizeLocked(UINT pixelWidth, UINT pixelHeight) {
        if (!pixelWidth || !pixelHeight) return false;
        if (width == pixelWidth && height == pixelHeight && composite) return true;
        ID3D11RenderTargetView* noTarget{};
        context->OMSetRenderTargets(1, &noTarget, nullptr);
        backTarget = nullptr;
        backBuffer = nullptr;
        compositeView = nullptr;
        compositeTarget = nullptr;
        composite = nullptr;
        renderedBodyView = nullptr;
        renderedBodyTarget = nullptr;
        renderedBody = nullptr;
        blurChain = {};
        dockMapTargets = {};
        dockMapView = nullptr;
        dockMapWidth = 0;
        dockMapAllocationFailed = false;
        dockMapValid = false;
        dockMapCandidateValid = false;
        if (width && height) {
            context->Flush();
            HRESULT hr = swapChain->ResizeBuffers(
                2, pixelWidth, pixelHeight, DXGI_FORMAT_B8G8R8A8_UNORM,
                DXGI_SWAP_CHAIN_FLAG_FRAME_LATENCY_WAITABLE_OBJECT);
            if (FAILED(hr)) {
                HRESULT removed = device->GetDeviceRemovedReason();
                failure = FAILED(removed) ? removed : hr;
                return false;
            }
        }
        D3D11_TEXTURE2D_DESC description{};
        description.Width = pixelWidth;
        description.Height = pixelHeight;
        description.MipLevels = 1;
        description.ArraySize = 1;
        description.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        description.SampleDesc.Count = 1;
        description.Usage = D3D11_USAGE_DEFAULT;
        description.BindFlags = D3D11_BIND_RENDER_TARGET |
                                D3D11_BIND_SHADER_RESOURCE;
        winrt::com_ptr<ID3D11Texture2D> newComposite;
        winrt::com_ptr<ID3D11RenderTargetView> newCompositeTarget;
        winrt::com_ptr<ID3D11ShaderResourceView> newCompositeView;
        auto recordFail = [&](HRESULT hr) {
            HRESULT removed = device->GetDeviceRemovedReason();
            failure = FAILED(removed) ? removed : hr;
            return false;
        };
        HRESULT hr = device->CreateTexture2D(&description, nullptr, newComposite.put());
        if (FAILED(hr)) return recordFail(hr);
        hr = device->CreateRenderTargetView(newComposite.get(), nullptr, newCompositeTarget.put());
        if (FAILED(hr)) return recordFail(hr);
        hr = device->CreateShaderResourceView(newComposite.get(), nullptr, newCompositeView.put());
        if (FAILED(hr)) return recordFail(hr);
        hr = blurChain.Resize(device.get(), pixelWidth, pixelHeight, description.Format);
        if (FAILED(hr)) return recordFail(hr);
        composite = std::move(newComposite);
        compositeTarget = std::move(newCompositeTarget);
        compositeView = std::move(newCompositeView);
        width = pixelWidth;
        height = pixelHeight;
        compositeDirty = true;
        bodyDirty = true;
        blurDirty = true;
        blurOutputSlot = -1;
        cachedBlurStrength = -1.0f;
        cachedCompositeBodyMode = -1.0f;
        return true;
    }

    void SetPreviewBackdrop(std::span<const uint32_t> pixels) {
        std::lock_guard renderLock(renderMutex);
        std::lock_guard lock(mutex);
        if (taskbar || pixels.size() != size_t(width) * height)
            throw winrt::hresult_invalid_argument();
        ++sourceRevision;
        sourceUpdatePending=false;
        requestedSources.clear();
        auto source = std::make_shared<Source>();
        source->rect = {0, 0, static_cast<LONG>(width), static_cast<LONG>(height)};
        source->latestTexels = source->rect;
        source->contentSize = source->textureSize = {
            static_cast<int32_t>(width), static_cast<int32_t>(height)};
        D3D11_TEXTURE2D_DESC description{};
        description.Width = width;
        description.Height = height;
        description.MipLevels = description.ArraySize = description.SampleDesc.Count = 1;
        description.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        description.Usage = D3D11_USAGE_IMMUTABLE;
        description.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA data{pixels.data(), width * 4, 0};
        winrt::check_hresult(device->CreateTexture2D(&description, &data, source->latest.put()));
        winrt::check_hresult(device->CreateShaderResourceView(
            source->latest.get(), nullptr, source->latestView.put()));
        sources = {source};
        compositeDirty = true;
    }

    static bool SameLensInput(LensConstants const& a, LensConstants const& b) {
        return memcmp(&a, &b, sizeof(a)) == 0;
    }

    static bool SameMotionGeometry(LensConstants const& a,
                                   LensConstants const& b) {
        if (a.lensCount != b.lensCount || a.radius != b.radius)
            return false;
        for (int axis = 0; axis < 2; ++axis)
            if (a.center[axis] != b.center[axis] ||
                a.halfSize[axis] != b.halfSize[axis])
                return false;
        for (uint32_t i = HoverLens(a) ? 1 : 0; i < a.lensCount; ++i) {
            for (int component = 0; component < 4; ++component)
                if (a.lensRects[i][component] != b.lensRects[i][component] ||
                    a.lensRadii[i][component] != b.lensRadii[i][component] ||
                    a.lensNativeRects[i][component] !=
                        b.lensNativeRects[i][component])
                    return false;
            for (int component = 0; component < 3; ++component)
                if (a.lensShapeParams[i][component] !=
                    b.lensShapeParams[i][component])
                    return false;
        }
        return true;
    }

    static void PredictMotionGeometry(LensConstants& output,
                                      LensConstants const& base,
                                      LensConstants const& velocity,
                                      float seconds) {
        auto predict = [seconds](float value, float speed) {
            return value + speed * seconds;
        };
        output.radius = std::max(0.0f, predict(base.radius, velocity.radius));
        for (int axis = 0; axis < 2; ++axis) {
            output.center[axis] =
                predict(base.center[axis], velocity.center[axis]);
            output.halfSize[axis] = std::max(
                1.0f, predict(base.halfSize[axis], velocity.halfSize[axis]));
        }
        for (uint32_t i = HoverLens(output) ? 1 : 0; i < output.lensCount; ++i) {
            for (int component = 0; component < 4; ++component) {
                output.lensRects[i][component] = predict(
                    base.lensRects[i][component],
                    velocity.lensRects[i][component]);
                output.lensRadii[i][component] = std::max(
                    0.0f, predict(base.lensRadii[i][component],
                                  velocity.lensRadii[i][component]));
                output.lensNativeRects[i][component] = predict(
                    base.lensNativeRects[i][component],
                    velocity.lensNativeRects[i][component]);
            }
            output.lensRects[i][2] = std::max(1.0f, output.lensRects[i][2]);
            output.lensRects[i][3] = std::max(1.0f, output.lensRects[i][3]);
            output.lensNativeRects[i][2] =
                std::max(1.0f, output.lensNativeRects[i][2]);
            output.lensNativeRects[i][3] =
                std::max(1.0f, output.lensNativeRects[i][3]);
            for (int component = 0; component < 3; ++component)
                output.lensShapeParams[i][component] = predict(
                    base.lensShapeParams[i][component],
                    velocity.lensShapeParams[i][component]);
            output.lensShapeParams[i][0] =
                std::max(0.01f, output.lensShapeParams[i][0]);
        }
    }

    LensConstants PredictedLensLocked(
        std::chrono::steady_clock::time_point now) const {
        LensConstants result = lens;
        if (!motionActive || motionBase.lensCount != lens.lensCount ||
            motionSampleAt.time_since_epoch().count() == 0)
            return result;
        float horizon = std::clamp(
            motionSampleSeconds * 1.25f, 1.0f / 120, 0.025f);
        float seconds = std::clamp(
            std::chrono::duration<float>(now - motionSampleAt).count(),
            0.0f, horizon);
        PredictMotionGeometry(result, motionBase, motionVelocity, seconds);
        return result;
    }

    void ObserveMotionLocked(
        LensConstants const& newLens,
        std::chrono::steady_clock::time_point now) {
        float elapsed =
            std::chrono::duration<float>(now - motionSampleAt).count();
        if (motionBase.lensCount != newLens.lensCount || elapsed <= 0.001f ||
            elapsed > 0.1f) {
            motionBase = newLens;
            motionVelocity = {};
        } else {
            auto current = PredictedLensLocked(now);
            float sampleSeconds =
                std::clamp(elapsed, 1.0f / 240, 1.0f / 30);
            float correctionSeconds =
                std::clamp(elapsed, 1.0f / 240, 0.02f);
            auto previousVelocity = motionVelocity;
            auto velocity = [sampleSeconds, correctionSeconds](
                                float previous, float next, float displayed,
                                float previousSpeed) {
                float observed = (next - previous) / sampleSeconds;
                float correction = (next - displayed) / correctionSeconds;
                float correctionLimit =
                    std::max(std::abs(observed), std::abs(previousSpeed) * 0.5f);
                correction =
                    std::clamp(correction, -correctionLimit, correctionLimit);
                float result = observed + correction;
                if (observed > 0) return std::max(0.0f, result);
                if (observed < 0) return std::min(0.0f, result);
                return result;
            };
            motionVelocity = {};
            motionVelocity.lensCount = newLens.lensCount;
            motionVelocity.radius =
                velocity(motionObserved.radius, newLens.radius, current.radius,
                         previousVelocity.radius);
            for (int axis = 0; axis < 2; ++axis) {
                motionVelocity.center[axis] =
                    velocity(motionObserved.center[axis], newLens.center[axis],
                             current.center[axis],
                             previousVelocity.center[axis]);
                motionVelocity.halfSize[axis] =
                    velocity(motionObserved.halfSize[axis],
                             newLens.halfSize[axis],
                             current.halfSize[axis],
                             previousVelocity.halfSize[axis]);
            }
            for (uint32_t i = HoverLens(newLens) ? 1 : 0; i < newLens.lensCount; ++i) {
                for (int component = 0; component < 4; ++component) {
                    motionVelocity.lensRects[i][component] = velocity(
                        motionObserved.lensRects[i][component],
                        newLens.lensRects[i][component],
                        current.lensRects[i][component],
                        previousVelocity.lensRects[i][component]);
                    motionVelocity.lensRadii[i][component] = velocity(
                        motionObserved.lensRadii[i][component],
                        newLens.lensRadii[i][component],
                        current.lensRadii[i][component],
                        previousVelocity.lensRadii[i][component]);
                    motionVelocity.lensNativeRects[i][component] = velocity(
                        motionObserved.lensNativeRects[i][component],
                        newLens.lensNativeRects[i][component],
                        current.lensNativeRects[i][component],
                        previousVelocity.lensNativeRects[i][component]);
                }
                for (int component = 0; component < 3; ++component)
                    motionVelocity.lensShapeParams[i][component] = velocity(
                        motionObserved.lensShapeParams[i][component],
                        newLens.lensShapeParams[i][component],
                        current.lensShapeParams[i][component],
                        previousVelocity.lensShapeParams[i][component]);
            }
            motionBase = current;
            motionBase.lensCount = newLens.lensCount;
            motionSampleSeconds = sampleSeconds;
        }
        motionSampleAt = now;
    }

    void CommitMotionObservationLocked(
        std::chrono::steady_clock::time_point now) {
        if (!motionObservationPending ||
            now - motionObservationAt < std::chrono::milliseconds(1))
            return;
        ObserveMotionLocked(lens, motionObservationAt);
        motionObserved = lens;
        motionObservationPending = false;
    }

    void UpdateDisplayCadenceLocked() {
        if (!limitToDisplay) { presentInterval={}; return; }
        auto window=presentationWindow ? presentationWindow : taskbar;
        if (!window) return;
        auto now = std::chrono::steady_clock::now();
        auto monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
        if (monitor == presentMonitor && now < nextDisplayProbe) return;
        nextDisplayProbe = now + std::chrono::seconds(1);
        MONITORINFOEXW info{}; info.cbSize = sizeof(info);
        DEVMODEW mode{}; mode.dmSize = sizeof(mode);
        if (GetMonitorInfoW(monitor, reinterpret_cast<MONITORINFO*>(&info)) &&
            EnumDisplaySettingsW(info.szDevice, ENUM_CURRENT_SETTINGS, &mode) &&
            mode.dmDisplayFrequency > 1) {
            auto hz = static_cast<LONGLONG>(mode.dmDisplayFrequency);
            presentInterval = std::chrono::nanoseconds((1000000000LL + hz - 1) / hz);
            presentMonitor = monitor;
        }
    }

    bool UpdateGeometry(RECT const& taskbarBounds, UINT pixelWidth,
                        UINT pixelHeight, LensConstants const& newLens,
                        float dipScale = 1) {
        std::unique_lock lock(mutex);
        if (!running || FAILED(failure)) return false;
        bool needsResize = width != pixelWidth || height != pixelHeight || !composite;
        std::unique_lock<std::mutex> renderLock;
        if (needsResize) {
            lock.unlock();
            renderLock = std::unique_lock(renderMutex);
            lock.lock();
            if (!running || FAILED(failure) || !ResizeLocked(pixelWidth, pixelHeight))
                return false;
        }
        UpdateDisplayCadenceLocked();
        auto now = std::chrono::steady_clock::now();
        BOOL allowEffects = FALSE;
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &allowEffects, 0);
        bool preferenceChanged = allowEffects != effectsAllowed;
        effectsAllowed = allowEffects;
        preferenceAt = now;
        bool rectChanged = !EqualRect(&taskbarRect, &taskbarBounds);
        bool changed = !geometryReady ||
                       preferenceChanged ||
                       rectChanged ||
                       !SameLensInput(lens, newLens);
        if (rectChanged || lens.bodyMode != newLens.bodyMode ||
            memcmp(lens.bodyMaterialTint, newLens.bodyMaterialTint, sizeof(float) * 3) != 0)
            compositeDirty = true;
        bool motionChanged =
            !geometryReady || !SameMotionGeometry(lens, newLens);
        if (motionActive && motionChanged) {
            if (geometryReady) {
                motionObservationAt = now;
                motionObservationPending = true;
            } else {
                motionBase = newLens;
                motionObserved = newLens;
                motionVelocity = {};
                motionSampleAt = now;
            }
        }
        taskbarRect = taskbarBounds;
        originDeferred.store(false, std::memory_order_relaxed);
        for (auto const& source : sources)
            if (source->visualBackdrop) source->rect = taskbarBounds;
        geometryScale = dipScale;
        lens = newLens;
        geometryReady = true;
        if (changed || pendingPresent) SchedulePresentLocked();
        return true;
    }

    SpriteVisual UpdateLayer(UINT pixelWidth, UINT pixelHeight, float top, float bottom, LensConstants const& lenses) {
        pixelWidth = std::clamp<UINT>(pixelWidth, 1, D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION);
        pixelHeight = std::clamp<UINT>(pixelHeight, 1, D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION);
        std::unique_lock lock(mutex);
        if (!running || FAILED(failure)) return nullptr;
        bool needCreateOrResize = !layerChain || pixelWidth != layerWidth || pixelHeight != layerHeight;
        std::unique_lock<std::mutex> renderLock;
        if (needCreateOrResize) {
            lock.unlock();
            renderLock = std::unique_lock(renderMutex);
            lock.lock();
            if (!running || FAILED(failure)) return nullptr;
        }
        bool resized = pixelWidth != layerWidth || pixelHeight != layerHeight;
        if (!layerChain) {
            auto compositor = pixels.Compositor();
            auto brush = CreateChain(compositor, pixelWidth, pixelHeight, 0, layerChain);
            brush.Stretch(CompositionStretch::None);
            brush.HorizontalAlignmentRatio(0);
            brush.VerticalAlignmentRatio(0);
            layerPixels = compositor.CreateSpriteVisual();
            layerPixels.Brush(brush);
        } else if (resized) {
            layerTarget = nullptr;
            ID3D11RenderTargetView* noTarget{};
            context->OMSetRenderTargets(1, &noTarget, nullptr);
            context->Flush();
            HRESULT hr = layerChain->ResizeBuffers(2, pixelWidth, pixelHeight, DXGI_FORMAT_B8G8R8A8_UNORM, 0);
            if (FAILED(hr)) {
                HRESULT removed = device->GetDeviceRemovedReason();
                failure = FAILED(removed) ? removed : hr;
                return nullptr;
            }
        }
        if (resized) layerPixels.Size({float(pixelWidth), float(pixelHeight)});
        bool changed = resized || top != layerRows[0] || bottom != layerRows[1] || !SameLensInput(layerLens, lenses);
        layerWidth = pixelWidth;
        layerHeight = pixelHeight;
        layerRows[0] = top;
        layerRows[1] = bottom;
        layerLens = lenses;
        if (changed) SchedulePresentLocked();
        return layerPixels;
    }

    bool UpdatePosition(POINT origin) {
        std::unique_lock lock(mutex, std::try_to_lock);
        if (!lock) {
            deferredOrigin.store(uint64_t(uint32_t(origin.x)) << 32 | uint32_t(origin.y), std::memory_order_relaxed);
            originDeferred.store(true, std::memory_order_release);
            // Dekker re-check: if the render thread released mutex between try_to_lock and
            // publishing originDeferred, drain it now so the final drag position is never dropped.
            if (std::unique_lock retry(mutex, std::try_to_lock); retry) TakeDeferredOriginLocked();
            return true;
        }
        originDeferred.store(false, std::memory_order_relaxed);
        return MoveToLocked(origin);
    }

    bool MoveToLocked(POINT origin) {
        if(!running || FAILED(failure) || !geometryReady) return false;
        if(taskbarRect.left==origin.x && taskbarRect.top==origin.y) return true;
        OffsetRect(&taskbarRect,origin.x-taskbarRect.left,origin.y-taskbarRect.top);
        for(auto const& source:sources) if(source->visualBackdrop) source->rect=taskbarRect;
        compositeDirty = true;
        SchedulePresentLocked();
        return true;
    }

    void TakeDeferredOriginLocked() {
        if (!originDeferred.exchange(false, std::memory_order_acq_rel)) return;
        uint64_t packed = deferredOrigin.load(std::memory_order_relaxed);
        MoveToLocked({LONG(int32_t(packed >> 32)), LONG(int32_t(packed))});
    }

    static bool PointerNearInteractive(LensConstants const& l, float px, float py, float ox, float oy) {
        uint32_t count = std::min<uint32_t>(l.lensCount, kMaxButtonLenses);
        float padBase = std::max(l.optics.dpiScale, 1.0f) * 16.0f;
        for (uint32_t i = 0; i < count; ++i) {
            float kind = l.lensShapeParams[i][3];
            if (kind < 1.5f || kind > 5.5f || l.lensFades[i][0] >= 0.9999f) continue;
            float cx = l.lensNativeRects[i][0] + ox;
            float cy = l.lensNativeRects[i][1] + oy;
            float hw = l.lensNativeRects[i][2];
            float hh = l.lensNativeRects[i][3];
            float pad = std::max(padBase, std::min(hw, hh) * 0.75f);
            if (std::abs(px - cx) <= hw + pad && std::abs(py - cy) <= hh + pad) return true;
        }
        return false;
    }

    void SetPointer(float x, float y, bool active) noexcept {
        std::lock_guard lock(mutex);
        bool uiShimmer = lens.bodyMode == float(BodyMode::Acrylic);
        if (!running || (!HoverLens(lens) && !uiShimmer)) return;
        if (!std::isfinite(x) || !std::isfinite(y)) { x = y = 0; active = false; }
        auto now = std::chrono::steady_clock::now();
        if (!effectsAllowed && now - preferenceAt < std::chrono::seconds(1)) return;
        float nextX = x * width, nextY = y * height;
        if (uiShimmer) {
            bool wasNear = pointerActive && (PointerNearInteractive(lens, pointerX, pointerY, 0, 0) ||
                PointerNearInteractive(layerLens, pointerX, pointerY, layerLens.outputOffset[0], layerLens.outputOffset[1]));
            bool nowNear = active && (PointerNearInteractive(lens, nextX, nextY, 0, 0) ||
                PointerNearInteractive(layerLens, nextX, nextY, layerLens.outputOffset[0], layerLens.outputOffset[1]));
            pointerX = nextX; pointerY = nextY; pointerActive = active;
            if (!wasNear && !nowNear) return;
        } else {
            pointerX = nextX; pointerY = nextY; pointerActive = active;
        }
        SchedulePresentLocked();
    }

    void PollHoverTimingLocked() {
        auto now = std::chrono::steady_clock::now();
        if (now - preferenceAt > std::chrono::seconds(1)) {
            effectsAllowed = FALSE;
            SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &effectsAllowed, 0);
            preferenceAt = now;
        }
        effectDt = effectAt.time_since_epoch().count() ?
            std::min(50.0f, std::chrono::duration<float, std::milli>(now - effectAt).count()) : 16;
        effectAt = now;
        effectsAnimating = false;
    }

    static bool HoverLens(LensConstants const& l) { return l.lensCount && l.lensShapeParams[0][0] < 0; }

    void SetHighlightTuning(HighlightTuning value) noexcept {
        std::lock_guard lock(mutex);
        tuning = value;
    }

    void StepHoverLocked(LensConstants& out) {
        if (!HoverLens(out)) { hover = {}; return; }
        auto& rect = out.lensRects[0];
        bool blobOnly = rect[2] <= 0;
        float halfHeight = rect[3];
        float target[4]{rect[0] - rect[2], rect[0] + rect[2], rect[1] - rect[3], rect[1] + rect[3]};
        bool hovered = !blobOnly && out.lensFades[0][1] > 0.5f;
        bool over = pointerActive && std::abs(pointerX - out.center[0]) <= out.halfSize[0] &&
                    std::abs(pointerY - out.center[1]) <= out.halfSize[1];
        if (!hover.blobSeated) {
            hover.blobX = pointerActive ? pointerX : rect[0];
            hover.blobY = pointerActive ? pointerY : rect[1];
            hover.blobSeated = true;
        }
        float width = std::max(1.f, target[1] - target[0]);
        float currentCenter = (hover.edge[0] + hover.edge[1]) / 2;
        bool jump = !blobOnly && hover.placed && std::abs(rect[0] - currentCenter) > tuning.jumpWidths * width;
        bool snap = blobOnly || !hover.placed || !effectsAllowed || jump;
        if (jump || (snap && !blobOnly && !hover.placed))
            Wh_Log(L"[UWLENS] %ls to %.1f,%.1f %.1fx%.1f from %.1f effects=%d probe=%d/%d pointer=%.1f,%.1f active=%d",
                   jump ? L"jump" : L"snap", rect[0], rect[1], rect[2], rect[3], currentCenter, effectsAllowed,
                   lensProbes[0].tag, sampledLensTags[0], pointerX, pointerY, pointerActive);
        if (snap) {
            std::copy_n(target, 4, hover.edge);
            std::fill_n(hover.speed, 4, 0.f);
            hover.lead = -1;
            if (jump) { hover.opacity = 0; hover.fadeMs = 150; }
        } else if (std::abs(rect[0] - currentCenter) > 0.5f) {
            hover.lead = rect[0] > currentCenter ? 1 : 0;
        }
        hover.placed = !blobOnly;
        for (float left = effectDt; left > 0; left -= 4) {
            float h = std::min(left, 4.f) * .001f;
            if (!snap) for (int e = 0; e < 4; ++e) {
                float k = tuning.stiffness, c = tuning.damping;
                if (e == hover.lead) { k *= 2; c *= 1.41421f; }
                hover.speed[e] += (k * (target[e] - hover.edge[e]) - c * hover.speed[e]) * h;
                hover.edge[e] += hover.speed[e] * h;
            }
            if (pointerActive) {
                hover.blobVx += (500 * (pointerX - hover.blobX) - 30 * hover.blobVx) / .5f * h;
                hover.blobVy += (500 * (pointerY - hover.blobY) - 30 * hover.blobVy) / .5f * h;
                hover.blobX += hover.blobVx * h;
                hover.blobY += hover.blobVy * h;
            }
        }
        float radius = effectsAllowed ? tuning.blobSize * halfHeight : 0;
        bool shown = blobOnly ? over && radius > 0 : hovered || over;
        float step = effectDt / std::max(hover.fadeMs, 1.f);
        hover.opacity = std::clamp(hover.opacity + (shown ? step : -step), 0.f, 1.f);
        if (hover.opacity >= 1 || !shown) hover.fadeMs = 200;
        out.lensNativeRects[0][0] = hover.blobX;
        out.lensNativeRects[0][1] = hover.blobY;
        if (blobOnly) {
            rect[0] = hover.blobX; rect[1] = hover.blobY; rect[2] = rect[3] = radius;
            out.lensShapeParams[0][1] = out.lensShapeParams[0][2] = radius;
            out.lensNativeRects[0][2] = out.lensNativeRects[0][3] = 0;
        } else {
            rect[0] = (hover.edge[0] + hover.edge[1]) / 2;
            rect[1] = (hover.edge[2] + hover.edge[3]) / 2;
            rect[2] = std::max(0.f, (hover.edge[1] - hover.edge[0]) / 2);
            rect[3] = std::max(0.f, (hover.edge[3] - hover.edge[2]) / 2);
            out.lensNativeRects[0][2] = radius;
            out.lensNativeRects[0][3] = radius;
        }
        out.lensFades[0][0] = 1 - hover.opacity * (1 - std::clamp(out.lensFades[0][0], 0.f, 1.f));
        bool moving = false;
        if (!blobOnly) for (int e = 0; e < 4; ++e)
            moving |= std::abs(hover.speed[e]) > 1 || std::abs(hover.edge[e] - target[e]) > .05f;
        moving |= pointerActive && (std::abs(hover.blobVx) > 1 || std::abs(hover.blobVy) > 1);
        effectsAnimating |= moving || (shown ? hover.opacity < 1 : hover.opacity > 0);
    }

    void SetMotionActive(bool active) noexcept {
        std::lock_guard lock(mutex);
        if (motionActive == active) return;
        motionActive = active;
        motionVelocity = {};
        motionSampleSeconds = 1.0f / 60;
        motionSampleAt = active ? std::chrono::steady_clock::now()
                                : std::chrono::steady_clock::time_point{};
        motionObservationPending = false;
        if (geometryReady) {
            motionBase = lens;
            motionObserved = lens;
            SchedulePresentLocked();
        }
    }

    void SchedulePresentLocked() {
        pendingPresent = true;
        if (!running || FAILED(failure) || !geometryReady ||
            !presentWork || presentWorkPending)
            return;
        presentWorkPending = true;
        SubmitThreadpoolWork(presentWork);
    }

    HRESULT Failure() const noexcept {
        return failure.load(std::memory_order_acquire);
    }

    bool HasPresented() const noexcept {
        return presentedOnce.load(std::memory_order_acquire);
    }

    std::vector<std::pair<HWND, RECT>> CandidateWindows() {
        RECT dockStrip{};
        {
            std::lock_guard lock(mutex);
            dockStrip = taskbarRect;
        }
        std::vector<std::pair<HWND, RECT>> result;
        bool belowTaskbar = false;
        HWND window = GetTopWindow(nullptr);
        for (int scanned = 0; window && scanned < 4096;
             window = GetWindow(window, GW_HWNDNEXT), ++scanned) {
            if (window == taskbar) {
                belowTaskbar = true;
                continue;
            }
            RECT rect{}, visible{}, intersection{};
            if (!belowTaskbar || !IsWindowVisible(window) || IsIconic(window) ||
                !GetWindowRect(window, &rect) || !IntersectRect(&intersection, &rect, &dockStrip))
                continue;
            wchar_t className[64]{};
            int classLen = GetClassNameW(window, className, ARRAYSIZE(className));
            std::wstring_view cls(className, classLen > 0 ? size_t(classLen) : 0);
            if (cls == L"Shell_TrayWnd" || cls == L"Shell_SecondaryTrayWnd" ||
                cls == L"Progman" || cls == L"WorkerW")
                continue;
            DWORD cloaked{};
            if (SUCCEEDED(DwmGetWindowAttribute(
                    window, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked)
                continue;
            // The window rect includes the invisible resize border, so a
            // maximized or snapped window next to the taskbar would qualify
            // and paint its edge rows into the strip. Qualify by the visible
            // frame; the texture is still placed on the window rect.
            if (FAILED(DwmGetWindowAttribute(window, DWMWA_EXTENDED_FRAME_BOUNDS,
                                             &visible, sizeof(visible))))
                visible = rect;
            if (!IntersectRect(&intersection, &visible, &dockStrip)) continue;
            result.push_back({window, rect});
            if (result.size() == kMaxAppSources) break;
        }
        HWND desktop = GetShellWindow();
        RECT desktopRect{};
        if (desktop && GetWindowRect(desktop, &desktopRect))
            result.push_back({desktop, desktopRect});
        return result;
    }

    std::shared_ptr<Source> CreateSource(HWND window, RECT const& rect) {
        try {
            auto activationFactory =
                winrt::get_activation_factory<capture::GraphicsCaptureItem>();
            winrt::com_ptr<IGraphicsCaptureItemInterop> interop;
            winrt::check_hresult(
                reinterpret_cast<IUnknown*>(winrt::get_abi(activationFactory))
                    ->QueryInterface(kIID_IGraphicsCaptureItemInterop,
                                     interop.put_void()));
            void* rawItem{};
            winrt::check_hresult(interop->CreateForWindow(
                window, kIID_IGraphicsCaptureItem, &rawItem));
            return CreateCaptureSource(capture::GraphicsCaptureItem{
                rawItem, winrt::take_ownership_from_abi}, window, rect);
        } catch (...) {
            Wh_Log(L"[UWLIQUID] capture item failed hwnd=%p hr=%08X", window, winrt::to_hresult().value);
            return nullptr;
        }
    }

    std::shared_ptr<Source> CreateCaptureSource(capture::GraphicsCaptureItem const& item,
                                               HWND window, RECT const& rect, bool visualBackdrop = false) {
        std::shared_ptr<Source> source;
        try {
            source = std::make_shared<Source>();
            source->window = window;
            source->visualBackdrop = visualBackdrop;
            source->rect = rect;
            source->item = item;
            source->poolSize = source->item.Size();
            if (source->poolSize.Width <= 0 || source->poolSize.Height <= 0)
                return nullptr;
            source->pool =
                capture::Direct3D11CaptureFramePool::CreateFreeThreaded(
                    graphicsDevice,
                    directx::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                    kPoolBuffers, source->poolSize);
            source->session = source->pool.CreateCaptureSession(source->item);
            std::weak_ptr<LiquidRenderer> weakRenderer = shared_from_this();
            std::weak_ptr<Source> weakSource = source;
            source->frameToken = source->pool.FrameArrived(
                [weakRenderer, weakSource](
                    capture::Direct3D11CaptureFramePool const& sender,
                    winrt::Windows::Foundation::IInspectable const&) {
                    ActiveScope active;
                    if (g_stopping) return;
                    auto source = weakSource.lock();
                    auto renderer = weakRenderer.lock();
                    if (!source || !renderer) return;
                    {
                        std::lock_guard callbackLock(source->callbackMutex);
                        if (!source->active.load(std::memory_order_acquire)) return;
                        if (source->window || source->visualBackdrop) renderer->OnFrame(source, sender);
                        else renderer->OnGeometryFrame(source, sender);
                    }
                });
            source->closedToken = source->item.Closed(
                [weakRenderer, weakSource](auto const&, auto const&) {
                    ActiveScope active;
                    auto source = weakSource.lock();
                    auto renderer = weakRenderer.lock();
                    if (!source || !renderer) return;
                    source->closed = true;
                    source->active = false;
                    std::lock_guard lock(renderer->mutex);
                    if (renderer->running) {
                        renderer->compositeDirty = true;
                        renderer->SchedulePresentLocked();
                    }
                });
            try { source->session.DirtyRegionMode(capture::GraphicsCaptureDirtyRegionMode::ReportOnly); } catch (...) {}
            try { source->session.IsBorderRequired(false); } catch (...) {}
            try { source->session.IsCursorCaptureEnabled(false); } catch (...) {}
            // WGC delivers at most one frame per 16 ms by default, which held the
            // uncapped editor body to about 55 Hz through its two capture stages.
            // The desktop keeps that default: it is the whole virtual desktop, and
            // an animated wallpaper would have dwm capture it every composition.
            if (!limitToDisplay && (!window || window != GetShellWindow()))
                try { source->session.MinUpdateInterval(std::chrono::milliseconds(1)); } catch (...) {}
            return source;
        } catch (...) {
            if (source) CloseSource(source);
            Wh_Log(L"[UWLIQUID] capture prepare failed hwnd=%p hr=%08X", window,
                   winrt::to_hresult().value);
            return nullptr;
        }
    }

    static void CloseSource(std::shared_ptr<Source> const& source) {
        std::lock_guard lifecycleLock(source->lifecycleMutex);
        source->active.store(false, std::memory_order_release);
        // Drain an in-flight copy, but do not hold this lock while WinRT closes
        // the pool: a queued callback must be able to enter and observe inactive.
        { std::lock_guard callbackLock(source->callbackMutex); }
        // A source may be closed twice (explicit teardown, then scene
        // removal); WinRT closing an already-closed pool is not safe to repeat.
        auto session = std::exchange(source->session, nullptr);
        auto pool = std::exchange(source->pool, nullptr);
        try { if (source->item) source->item.Closed(source->closedToken); } catch (...) {}
        try {
            if (pool) pool.FrameArrived(source->frameToken);
        } catch (...) {}
        try { if (session) session.Close(); } catch (...) {}
        try { if (pool) pool.Close(); } catch (...) {}
    }

    bool StartSource(std::shared_ptr<Source> const& source) {
        std::lock_guard lifecycleLock(source->lifecycleMutex);
        if (!source->session || !source->active.load(std::memory_order_acquire)) return false;
        try {
            source->session.StartCapture();
            Wh_Log(L"[UWLIQUID] capture started hwnd=%p size=%dx%d",
                   source->window, source->poolSize.Width,
                   source->poolSize.Height);
            return true;
        } catch (...) {
            Wh_Log(L"[UWLIQUID] capture start failed hwnd=%p hr=%08X",
                   source->window, winrt::to_hresult().value);
            return false;
        }
    }

    // A parked pool is full, which is what stopped delivery; reading it restarts
    // delivery. Every queued frame is stored, because a fresh frame can land in
    // the first freed buffer, and a window that then stays static sends no other.
    void ResumeSource(std::shared_ptr<Source> const& source) {
        std::lock_guard lifecycleLock(source->lifecycleMutex);
        std::lock_guard callbackLock(source->callbackMutex);
        if (!source->pool || !source->active.load(std::memory_order_acquire)) return;
        for (int32_t i = 0; i < kPoolBuffers; ++i) OnFrame(source, source->pool);
    }

    void SetBodyVisual(Visual const& visual) {
        DWORD compositor = CompositorProcessId();
        std::vector<std::shared_ptr<Source>> old;
        {
            std::lock_guard lock(mutex);
            bool restart = compositor && compositorProcess && compositor != compositorProcess;
            if (bodyVisual == visual && !restart &&
                (!visual || (sources.size()==1 && sources[0]->active && !sources[0]->closed))) {
                if(compositor) compositorProcess=compositor;
                return;
            }
            ++sourceRevision;
            sourceUpdatePending=false;
            requestedSources.clear();
            bodyVisual = visual;
            old = std::move(sources);
            old.insert(old.end(), parked.begin(), parked.end());
            parked.clear();
            compositeDirty = true;
            if (compositor) compositorProcess = compositor;
        }
        RetireSources(std::move(old));
        if (!visual) return;
        auto item = capture::GraphicsCaptureItem::CreateFromVisual(visual);
        auto source = CreateCaptureSource(item,nullptr,{},true);
        if (!source) throw winrt::hresult_error(E_FAIL,L"Native body capture unavailable");
        bool accepted{};
        {
            std::lock_guard lock(mutex);
            if (running) {
                source->rect = taskbarRect;
                sources = {source};
                source->active = true;
                compositeDirty = true;
                accepted = true;
            }
        }
        if (!accepted) { RetireSources({source}); return; }
        if (!StartSource(source)) source->closed = true;
    }

    void UpdateSources() {
        if (bodyVisual) { SetBodyVisual(bodyVisual); return; }
        bool editorBody{};
        { std::lock_guard lock(mutex); editorBody = lens.bodyMode != float(BodyMode::Taskbar); }
        if (editorBody) { UpdateSources({}); return; }
        UpdateSources(CandidateWindows());
    }

    void UpdateSources(
        std::vector<std::pair<HWND, RECT>> const& candidates) {
        DWORD compositor = CompositorProcessId();
        std::lock_guard lock(mutex);
        if (!running || FAILED(failure)) return;
        auto sameWindows = [](auto const& a, auto const& b) {
            return a.size() == b.size() &&
                   std::equal(a.begin(), a.end(), b.begin(),
                              [](auto const& x, auto const& y) { return x.first == y.first; });
        };
        auto sameRects = [](auto const& a, auto const& b) {
            return std::equal(a.begin(), a.end(), b.begin(),
                              [](auto const& x, auto const& y) { return EqualRect(&x.second, &y.second); });
        };
        if (sameWindows(requestedSources, candidates)) {
            bool rectsMatch = sameRects(requestedSources, candidates);
            if (sourceWorkPending) {
                if (!rectsMatch) {
                    requestedSources = candidates;
                    sourceUpdatePending = true;
                }
                return;
            }
            bool compositorOk = !compositor || !compositorProcess || compositor == compositorProcess;
            bool geometryOk = !geometryVisual || (geometrySource && !geometrySource->closed);
            if (rectsMatch && compositorOk && geometryOk && sources.size() == candidates.size()) {
                auto now = std::chrono::steady_clock::now();
                bool liveMatch = true;
                for (size_t i = 0; i < sources.size(); ++i) {
                    auto const& src = *sources[i];
                    if (src.window != candidates[i].first || !EqualRect(&src.rect, &candidates[i].second) ||
                        src.closed || StaleLocked(src, now)) {
                        liveMatch = false;
                        break;
                    }
                }
                if (liveMatch) return;
            }
        }
        requestedSources=candidates;
        ++sourceRevision;
        sourceUpdatePending=true;
        if (!sourceWork) {
            sourceWork=CreateThreadpoolWork([](PTP_CALLBACK_INSTANCE,void* raw,PTP_WORK) {
                ActiveScope active;
                auto renderer=static_cast<LiquidRenderer*>(raw);
                try {
                    winrt::init_apartment(winrt::apartment_type::multi_threaded);
                    struct Uninit { ~Uninit() { winrt::uninit_apartment(); } } uninit;
                    for (;;) {
                        std::vector<std::pair<HWND,RECT>> candidates;
                        uint64_t revision{};
                        {
                            std::lock_guard lock(renderer->mutex);
                            if (!renderer->running || FAILED(renderer->failure) || !renderer->sourceUpdatePending) {
                                renderer->sourceWorkPending=false;
                                return;
                            }
                            candidates=renderer->requestedSources;
                            revision=renderer->sourceRevision;
                            renderer->sourceUpdatePending=false;
                        }
                        try { renderer->ReconcileSources(candidates,revision); }
                        catch (...) {
                            auto error=winrt::to_hresult().value;
                            std::lock_guard lock(renderer->mutex);
                            if (renderer->running && revision==renderer->sourceRevision)
                                renderer->failure=error;
                        }
                    }
                } catch (...) {
                    auto error=winrt::to_hresult().value;
                    std::lock_guard lock(renderer->mutex);
                    if (renderer->running) renderer->failure=error;
                    renderer->sourceWorkPending=false;
                }
            },this,nullptr);
            if (!sourceWork) {
                DWORD error=GetLastError();
                failure=error?HRESULT_FROM_WIN32(error):E_FAIL;
                sourceUpdatePending=false;
                return;
            }
        }
        if (!sourceWorkPending) {
            sourceWorkPending=true;
            SubmitThreadpoolWork(sourceWork);
        }
    }

    void ReconcileSources(
        std::vector<std::pair<HWND,RECT>> const& candidates,uint64_t revision) {
        DWORD compositor = CompositorProcessId();
        bool restarted{};
        std::vector<std::shared_ptr<Source>> current, idle, stale;
        {
            std::lock_guard lock(mutex);
            if (!running || revision!=sourceRevision) return;
            UpdateDisplayCadenceLocked();
            current = sources;
            idle = parked;
            restarted = compositor && compositorProcess && compositor != compositorProcess;
            if (restarted)
                Wh_Log(L"[UWLIQUID] compositor changed %lu -> %lu; replacing %zu capture sessions",
                       compositorProcess, compositor, sources.size());
            if (compositor) compositorProcess = compositor;
            auto now = std::chrono::steady_clock::now();
            for (auto const& source : sources)
                if (restarted || source->closed || StaleLocked(*source, now))
                    stale.push_back(source);
        }
        EnsureGeometryCapture(restarted);
        std::vector<std::shared_ptr<Source>> next;
        std::vector<std::shared_ptr<Source>> added, resumed;
        std::vector<RECT> nextRects;
        for (auto const& [window, rect] : candidates) {
            auto byWindow = [&](auto const& source) { return source->window == window; };
            auto found = std::find_if(current.begin(), current.end(), byWindow);
            auto kept = std::find_if(idle.begin(), idle.end(), byWindow);
            if (found != current.end() &&
                std::find(stale.begin(), stale.end(), *found) == stale.end()) {
                next.push_back(*found);
                nextRects.push_back(rect);
            } else if (!restarted && kept != idle.end() && !(*kept)->closed) {
                next.push_back(*kept);
                nextRects.push_back(rect);
                resumed.push_back(*kept);
            } else if (auto source = CreateSource(window, rect)) {
                next.push_back(source);
                nextRects.push_back(rect);
                added.push_back(std::move(source));
            }
        }

        std::vector<std::shared_ptr<Source>> removed;
        bool committed{};
        {
            std::lock_guard lock(mutex);
            if (running && revision==sourceRevision && sources == current && parked == idle) {
                bool changed = sources.size() != next.size();
                for (size_t i = 0; i < next.size(); ++i) {
                    if (i >= sources.size() || sources[i] != next[i] ||
                        !EqualRect(&next[i]->rect, &nextRects[i]))
                        changed = true;
                    next[i]->rect = nextRects[i];
                }
                for (auto const& source : resumed) {
                    std::erase(parked, source);
                    source->active.store(true, std::memory_order_release);
                }
                // A closed capture session leaves one frame of its size in the
                // capture runtime until Explorer exits, so a window that only
                // left the strip keeps its session parked.
                for (auto const& source : sources) {
                    if (std::find(next.begin(), next.end(), source) != next.end()) continue;
                    if (std::find(stale.begin(), stale.end(), source) == stale.end() &&
                        !source->closed && source->window && IsWindow(source->window)) {
                        source->active.store(false, std::memory_order_release);
                        parked.push_back(source);
                    } else removed.push_back(source);
                }
                sources = std::move(next);
                for (auto const& source : added)
                    source->active.store(true, std::memory_order_release);
                std::erase_if(parked, [&](auto const& source) {
                    bool evict = restarted || source->closed || !IsWindow(source->window);
                    if (evict) removed.push_back(source);
                    return evict;
                });
                while (parked.size() > kMaxAppSources) {
                    removed.push_back(parked.front());
                    parked.erase(parked.begin());
                }
                if (changed) {
                    compositeDirty = true;
                    SchedulePresentLocked();
                }
                committed = true;
            }
        }
        if (!committed) {
            for (auto const& source : added) CloseSource(source);
            return;
        }
        // A removed source's window may already be destroyed, and the capture
        // server can leave that StopCapture unanswered (issue 16).
        RetireSources(std::move(removed));
        for (auto const& source : resumed) ResumeSource(source);
        for (auto const& source : added) {
            if (StartSource(source)) continue;
            source->active.store(false, std::memory_order_release);
            {
                std::lock_guard lock(mutex);
                auto found = std::find(sources.begin(), sources.end(), source);
                if (found != sources.end()) {
                    sources.erase(found);
                    compositeDirty = true;
                    SchedulePresentLocked();
                }
            }
            CloseSource(source);
        }
    }

    void OnGeometryFrame(std::shared_ptr<Source> const& source,
                         capture::Direct3D11CaptureFramePool const& sender) noexcept {
        capture::Direct3D11CaptureFrame frame{nullptr};
        try {
            frame = sender.TryGetNextFrame();
            if (!frame) return;
            auto surface = frame.Surface();
            winrt::com_ptr<IDirect3DDxgiInterfaceAccess> access;
            winrt::check_hresult(reinterpret_cast<IUnknown*>(winrt::get_abi(surface))->QueryInterface(
                kIID_IDirect3DDxgiInterfaceAccess, access.put_void()));
            winrt::com_ptr<ID3D11Texture2D> texture;
            winrt::check_hresult(access->GetInterface(__uuidof(ID3D11Texture2D), texture.put_void()));
            D3D11_TEXTURE2D_DESC desc{}; texture->GetDesc(&desc);
            if (desc.Width < 8 || desc.Height < 2) { frame.Close(); return; }
            std::unique_lock renderLock(renderMutex);
            std::unique_lock lock(mutex);
            if (!running || geometrySource != source || !source->active) { frame.Close(); return; }
            if (!geometryReadback) {
                desc.Usage = D3D11_USAGE_STAGING;
                desc.BindFlags = desc.MiscFlags = 0;
                desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
                winrt::check_hresult(device->CreateTexture2D(&desc, nullptr, geometryReadback.put()));
            }
            if (!source->readbackReady) {
                source->readbackReady.attach(CreateEventW(nullptr, FALSE, FALSE, nullptr));
                if (!source->readbackReady) winrt::throw_last_error();
            }
            context->CopyResource(geometryReadback.get(), texture.get());
            D3D11_MAPPED_SUBRESOURCE map{};
            auto completion = context.as<ID3D11DeviceContext3>();
            for (;;) {
                completion->Flush1(D3D11_CONTEXT_TYPE_ALL, source->readbackReady.get());
                lock.unlock();
                renderLock.unlock();
                DWORD waited = WaitForSingleObject(source->readbackReady.get(), 1000);
                if (waited == WAIT_FAILED) winrt::throw_last_error();
                if (waited != WAIT_OBJECT_0) winrt::throw_hresult(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
                renderLock.lock();
                lock.lock();
                if (!running || geometrySource != source || !source->active) { frame.Close(); return; }
                HRESULT mapped = context->Map(
                    geometryReadback.get(), 0, D3D11_MAP_READ, D3D11_MAP_FLAG_DO_NOT_WAIT, &map);
                // Some drivers defer staging work until the first Map. Submit
                // that work and wait outside the lock again if it is not ready.
                if (mapped == DXGI_ERROR_WAS_STILL_DRAWING) continue;
                winrt::check_hresult(mapped);
                break;
            }
            auto colors = static_cast<uint32_t*>(map.pData);
            float bounds[4]{};
            for (int i=0; i<4; ++i) bounds[i] = DecodeDip24(colors[i*2]);
            bool changed = !haveCompositorBounds || !std::equal(bounds, bounds+4, compositorBounds);
            for (size_t i=0;i<kMaxButtonLenses && 2*(i+1)<desc.Height;++i) {
                auto row = reinterpret_cast<uint32_t*>(
                    static_cast<BYTE*>(map.pData) + map.RowPitch*2*(i+1));
                float nativeX = DecodeDip24(row[0]);
                float clipX = DecodeDip24(row[2]);
                uint32_t tag = row[4]&0xffffffu;
                float opacity = float((row[6]>>16)&255)/255;
                if (i < lens.lensCount && lensProbes[i].tag &&
                    (tag == lensProbes[i].tag || sampledLensTags[i] == lensProbes[i].tag))
                    changed |= nativeX != sampledLensX[i][0] || clipX != sampledLensX[i][1] ||
                        tag != sampledLensTags[i] || opacity != sampledLensOpacity[i];
                sampledLensX[i][0] = nativeX;
                sampledLensX[i][1] = clipX;
                sampledLensTags[i] = tag;
                sampledLensOpacity[i] = opacity;
            }
            context->Unmap(geometryReadback.get(), 0);
            if (bounds[2] > 0 && bounds[3] > 0) {
                std::copy_n(bounds, 4, compositorBounds);
                haveCompositorBounds = true;
                if (changed) SchedulePresentLocked();
            }
        } catch (...) {
            source->closed = true;
            Wh_Log(L"[UWLIQUID] compositor frame failed hr=%08X", winrt::to_hresult().value);
        }
        try { if (frame) frame.Close(); } catch (...) {}
    }

    bool StripSourceLocked(Source const& source) const {
        return lens.bodyMode == float(BodyMode::Taskbar) && source.window && source.window == GetShellWindow();
    }

    RECT NeededTexelsLocked(Source const& source) const {
        RECT shown{}, texels{};
        if (!IntersectRect(&shown, &source.rect, &taskbarRect)) return texels;
        LONGLONG sourceWidth = source.rect.right - source.rect.left;
        LONGLONG sourceHeight = source.rect.bottom - source.rect.top;
        auto floorDiv = [](LONGLONG n, LONGLONG d) { return LONG(n / d); };
        auto ceilDiv = [](LONGLONG n, LONGLONG d) { return LONG((n + d - 1) / d); };
        constexpr LONG bilinearGuard = 1;
        RECT needed{
            floorDiv(LONGLONG(shown.left - source.rect.left) * source.contentSize.Width, sourceWidth) - bilinearGuard,
            floorDiv(LONGLONG(shown.top - source.rect.top) * source.contentSize.Height, sourceHeight) - bilinearGuard,
            ceilDiv(LONGLONG(shown.right - source.rect.left) * source.contentSize.Width, sourceWidth) + bilinearGuard,
            ceilDiv(LONGLONG(shown.bottom - source.rect.top) * source.contentSize.Height, sourceHeight) + bilinearGuard};
        RECT valid{0, 0, source.textureSize.Width, source.textureSize.Height};
        IntersectRect(&texels, &needed, &valid);
        return texels;
    }

    // A frame can report a grown ContentSize on a surface still sized for the
    // old pool; Recreate only helps if another frame follows. A static window
    // sends none, so recycle the session instead.
    bool StaleLocked(Source const& source, std::chrono::steady_clock::time_point now) const {
        if (!source.latest || now - source.lastFrame <= std::chrono::milliseconds(100)) return false;
        return source.textureSize.Width != source.contentSize.Width ||
               source.textureSize.Height != source.contentSize.Height ||
               StripMissesTaskbarLocked(source);
    }

    bool StripMissesTaskbarLocked(Source const& source) const {
        RECT needed = NeededTexelsLocked(source), covered{};
        return !IsRectEmpty(&needed) &&
               !(IntersectRect(&covered, &needed, &source.latestTexels) && EqualRect(&covered, &needed));
    }

    bool StoreFrameLocked(std::shared_ptr<Source> const& source, ID3D11Texture2D* texture,
                          decltype(Source::contentSize) contentSize, RECT const* currentRect) {
        D3D11_TEXTURE2D_DESC captured{};
        texture->GetDesc(&captured);
        UINT validWidth = std::min<UINT>(contentSize.Width, captured.Width);
        UINT validHeight = std::min<UINT>(contentSize.Height, captured.Height);
        if (!validWidth || !validHeight) return false;
        source->contentSize = contentSize;
        source->textureSize = {static_cast<int32_t>(validWidth),
                               static_cast<int32_t>(validHeight)};
        if (currentRect) source->rect = *currentRect;
        RECT copied{0, 0, LONG(validWidth), LONG(validHeight)};
        if (StripSourceLocked(*source)) {
            RECT strip = NeededTexelsLocked(*source);
            if (!IsRectEmpty(&strip)) copied = strip;
        }
        UINT copyWidth = copied.right - copied.left;
        UINT copyHeight = copied.bottom - copied.top;
        D3D11_TEXTURE2D_DESC latest{};
        if (source->latest) source->latest->GetDesc(&latest);
        if (!source->latest || !source->latestView ||
            latest.Width != copyWidth || latest.Height != copyHeight ||
            latest.Format != captured.Format) {
            D3D11_TEXTURE2D_DESC owned = captured;
            owned.Width = copyWidth;
            owned.Height = copyHeight;
            owned.Usage = D3D11_USAGE_DEFAULT;
            owned.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            owned.CPUAccessFlags = 0;
            owned.MiscFlags = 0;
            owned.MipLevels = 1;
            owned.ArraySize = 1;
            winrt::com_ptr<ID3D11Texture2D> newTexture;
            winrt::com_ptr<ID3D11ShaderResourceView> newView;
            winrt::check_hresult(device->CreateTexture2D(
                &owned, nullptr, newTexture.put()));
            winrt::check_hresult(device->CreateShaderResourceView(
                newTexture.get(), nullptr, newView.put()));
            source->latest = std::move(newTexture);
            source->latestView = std::move(newView);
        }
        // WGC can drop frames. DirtyRegions describes only the current
        // update, so applying deltas leaves permanent stale pixels when an
        // earlier update was missed. ReportOnly surfaces contain the full
        // image; replace our snapshot on every delivered frame.
        D3D11_BOX box{UINT(copied.left), UINT(copied.top), 0,
                      UINT(copied.right), UINT(copied.bottom), 1};
        context->CopySubresourceRegion(
            source->latest.get(), 0, 0, 0, 0, texture, 0, &box);
        source->latestTexels = copied;
        source->lastFrame = std::chrono::steady_clock::now();
        compositeDirty = true;
        return true;
    }

    void OnFrame(std::shared_ptr<Source> const& source,
                 capture::Direct3D11CaptureFramePool const& sender) {
        capture::Direct3D11CaptureFrame frame{nullptr};
        decltype(source->poolSize) recreateSize{};
        bool recreatePool{};
        struct FrameCloser {
            capture::Direct3D11CaptureFrame& frame;
            ~FrameCloser() { try { if (frame) frame.Close(); } catch (...) {} }
        } frameCloser{frame};
        try {
            frame = sender.TryGetNextFrame();
            if (!frame) return;
            auto contentSize = frame.ContentSize();
            if (contentSize.Width <= 0 || contentSize.Height <= 0) return;
            auto frameSurface = frame.Surface();
            winrt::com_ptr<IDirect3DDxgiInterfaceAccess> access;
            winrt::check_hresult(
                reinterpret_cast<IUnknown*>(winrt::get_abi(frameSurface))
                    ->QueryInterface(kIID_IDirect3DDxgiInterfaceAccess,
                                     access.put_void()));
            winrt::com_ptr<ID3D11Texture2D> texture;
            winrt::check_hresult(access->GetInterface(
                __uuidof(ID3D11Texture2D), texture.put_void()));
            RECT currentRect{};
            // Free-threaded WGC callbacks inherit the process DPI default, not
            // the UI thread's context. Textures and compositor bounds are in
            // physical pixels; never overwrite them with virtualized rectangles.
            auto previousDpi = SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
            bool haveRect = source->window && previousDpi && GetWindowRect(source->window, &currentRect);
            if (previousDpi) SetThreadDpiAwarenessContext(previousDpi);
            // A captured visual that grows keeps sending frames at the old pool
            // size; only its item reports the new size, e.g. after maximizing.
            auto targetSize = contentSize;
            if (source->visualBackdrop) {
                auto itemSize = source->item.Size();
                if (itemSize.Width > 0 && itemSize.Height > 0) targetSize = itemSize;
            }
            std::lock_guard renderLock(renderMutex);
            std::lock_guard lock(mutex);
            if (!running ||
                !source->active.load(std::memory_order_acquire) ||
                std::find(sources.begin(), sources.end(), source) == sources.end())
                return;
            if (!StoreFrameLocked(source, texture.get(), contentSize,
                                  haveRect ? &currentRect : nullptr))
                return;
            if (source->poolSize.Width != targetSize.Width ||
                source->poolSize.Height != targetSize.Height) {
                recreateSize = targetSize;
                recreatePool = true;
            }
            SchedulePresentLocked();
        } catch (...) {
            HRESULT error = winrt::to_hresult().value;
            HRESULT removed = device->GetDeviceRemovedReason();
            {
                std::lock_guard lock(mutex);
                if (FAILED(removed)) failure = removed;
            }
            Wh_Log(L"[UWLIQUID] frame failed hwnd=%p hr=%08X removed=%08X",
                   source->window, error, removed);
        }
        try {
            if (frame) {
                frame.Close();
                frame = nullptr;
            }
        } catch (...) {}
        if (recreatePool && source->active.load(std::memory_order_acquire)) {
            try {
                source->pool.Recreate(
                    graphicsDevice,
                    directx::DirectXPixelFormat::B8G8R8A8UIntNormalized,
                    kPoolBuffers, recreateSize);
                std::lock_guard lock(mutex);
                if (source->active.load(std::memory_order_acquire))
                    source->poolSize = recreateSize;
            } catch (...) {
                Wh_Log(L"[UWLIQUID] capture resize failed hwnd=%p hr=%08X",
                       source->window, winrt::to_hresult().value);
            }
        }
    }

    static LensConstants::DockMapLayout MapLayout(DockMapKey const& l) {
        float left = l.center[0] - l.halfSize[0], right = l.center[0] + l.halfSize[0];
        float start = left, end = right;
        // Keep both ends, including the optical soft minimum, gradient stencil
        // and subpixel taps. In between, distance and normals depend only on y.
        float guard = l.halfSize[1] + std::max(2.f, l.halfSize[1] * .25f) + 2;
        if (l.dockShape[0] != 0) {
            // MakeOutline joins opposite hull edges with horizontal runs.
            // Every other wall, ramp and fillet stays on its own hull edge.
            // Bound each arc by the triangle of its vertex and tangent points.
            // Leave room for the full band, bleed and softened wall distances.
            guard = 2.f * l.height + 4;
            UINT count = 0;
            for (float n : l.dockPolygons) count += UINT(n);
            for (UINT i = 0; i < count && i < kMaxDockCorners; ++i) {
                auto& v = l.dockCorners[i];
                auto& f = l.dockFillets[i];
                float x = l.center[0] + (v[2] ? l.halfSize[0] : -l.halfSize[0]) + v[0];
                float lo = x + std::min({0.f, f[0], f[2]});
                float hi = x + std::max({0.f, f[0], f[2]});
                left = std::min(left, lo);
                right = std::max(right, hi);
                if (v[2]) end = std::min(end, lo);
                else start = std::max(start, hi);
            }
        }
        auto columns = [&l](float n) { return UINT(std::clamp(n, 0.f, float(l.width))); };
        LensConstants::DockMapLayout layout{};
        // dockSampleCount uses a single center beyond one pixel outside.
        layout.leftGroups = columns(left - 2) / 5;
        layout.rightGroups = columns(l.width - right - 2) / 5;
        // Polygon projection can round to either side of zero at a rim tap.
        // Preserve per-column coverage when the shader itself clips the edge.
        if (l.dockShape[0] != 0 && !l.compositorClip) return layout;
        layout.column = columns(std::ceil(start + guard));
        UINT limit = columns(end - guard);
        if (limit > layout.column) layout.repeat = limit - layout.column - 1;
        return layout;
    }

    bool EnsureDockMap(UINT pixelWidth, UINT pixelHeight) {
        if (dockMapView && dockMapWidth == pixelWidth) return true;
        // The map is optional. If it doesn't fit, draw live until the next
        // resize or device recreation instead of allocating on every frame.
        if (dockMapAllocationFailed) return false;
        dockMapTargets = {};
        dockMapView = nullptr;
        dockMapAllocationFailed = true;
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = pixelWidth;
        desc.Height = pixelHeight;
        desc.MipLevels = 1;
        desc.ArraySize = kDockSamples;
        desc.Format = DXGI_FORMAT_R32G32B32A32_UINT;
        desc.SampleDesc.Count = 1;
        desc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        winrt::com_ptr<ID3D11Texture2D> texture;
        if (FAILED(device->CreateTexture2D(&desc, nullptr, texture.put()))) return false;

        // Publish the views together. On allocation failure the live shader
        // still has everything it needs to draw the same frame.
        decltype(dockMapTargets) targets;
        for (UINT i = 0; i < kDockSamples; ++i) {
            D3D11_RENDER_TARGET_VIEW_DESC view{};
            view.Format = desc.Format;
            view.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
            view.Texture2DArray = {0, i, 1};
            if (FAILED(device->CreateRenderTargetView(texture.get(), &view, targets[i].put()))) return false;
        }
        if (FAILED(device->CreateShaderResourceView(texture.get(), nullptr, dockMapView.put()))) return false;
        dockMapTargets = std::move(targets);
        dockMapWidth = pixelWidth;
        dockMapAllocationFailed = false;
        return true;
    }

    void RenderLocked() { RenderCore(nullptr); }

    void RenderCore(std::unique_lock<std::timed_mutex>* stateLock) {
        if (!running || !composite || !swapChain || width == 0 || height == 0)
            return;
        TakeDeferredOriginLocked();
        pendingPresent = false;
        auto now = std::chrono::steady_clock::now();
        CommitMotionObservationLocked(now);
        RECT snapRect = taskbarRect;
        int taskbarWidth = snapRect.right - snapRect.left;
        int taskbarHeight = snapRect.bottom - snapRect.top;
        if (taskbarWidth <= 0 || taskbarHeight <= 0) return;

        UINT snapWidth = width, snapHeight = height;
        LensConstants snapLens = lens;
        bool needComposite = compositeDirty ||
                             !EqualRect(&cachedCompositeRect, &snapRect) ||
                             cachedCompositeBodyMode != snapLens.bodyMode ||
                             (snapLens.bodyMode != float(BodyMode::Taskbar) &&
                              memcmp(cachedCompositeTint, snapLens.bodyMaterialTint, sizeof(float) * 3) != 0);
        struct CompositeSlice {
            winrt::com_ptr<ID3D11ShaderResourceView> view;
            RECT rect, copied;
            int32_t contentW, contentH;
        };
        std::vector<CompositeSlice> slices;
        if (needComposite) {
            compositeDirty = false;
            slices.reserve(sources.size());
            for (auto iterator = sources.rbegin(); iterator != sources.rend(); ++iterator) {
                auto const& source = **iterator;
                if (source.closed || !source.latestView || source.contentSize.Width <= 0 ||
                    source.contentSize.Height <= 0) continue;
                slices.push_back({source.latestView, source.rect, source.latestTexels,
                                  source.contentSize.Width, source.contentSize.Height});
            }
        }
        PollHoverTimingLocked();
        auto presentLens = PredictedLensLocked(now);
        if (presentLens.bodyMode != float(BodyMode::Taskbar))
            presentLens.bodyMode = float(BodyMode::Composed);
        if (haveCompositorBounds) {
            for (int axis = 0; axis < 2; ++axis) {
                presentLens.halfSize[axis] = compositorBounds[axis + 2] * geometryScale / 2;
                presentLens.center[axis] = compositorBounds[axis] * geometryScale + presentLens.halfSize[axis];
            }
            presentLens.radius = std::min({presentLens.radius, presentLens.halfSize[0], presentLens.halfSize[1]});
            for (size_t i = 0; i < presentLens.lensCount; ++i)
                if (lensProbes[i].tag && lensProbes[i].tag == sampledLensTags[i]) {
                    presentLens.lensNativeRects[i][0] = sampledLensX[i][0] * geometryScale;
                    presentLens.lensRects[i][0] = sampledLensX[i][1] * geometryScale;
                    presentLens.lensFades[i][0] = 1 - sampledLensOpacity[i];
                }
        }
        StepHoverLocked(presentLens);
        bool snapPointerShimmer = snapLens.bodyMode == float(BodyMode::Acrylic) && pointerActive && effectsAllowed;
        float snapPointerX = pointerX, snapPointerY = pointerY;
        if (snapPointerShimmer) {
            presentLens.pointerState[0] = snapPointerX;
            presentLens.pointerState[1] = snapPointerY;
            presentLens.pointerState[2] = 1.0f;
        }
        bool snapMotionActive = motionActive;
        bool snapEffectsAnimating = effectsAnimating;
        bool hasLayer = bool(layerChain);
        LensConstants layer{};
        UINT snapLayerWidth{}, snapLayerHeight{};
        float snapLayerRows[2]{};
        if (hasLayer) {
            layer = layerLens;
            layer.bodyMode = presentLens.bodyMode;
            layer.outputOffset[2] = 1;
            if (snapPointerShimmer) {
                layer.pointerState[0] = snapPointerX;
                layer.pointerState[1] = snapPointerY;
                layer.pointerState[2] = 1.0f;
            }
            for (size_t i = 0; i < layer.lensCount; ++i)
                for (int axis = 0; axis < 2; ++axis) {
                    layer.lensRects[i][axis] += layer.outputOffset[axis];
                    layer.lensNativeRects[i][axis] += layer.outputOffset[axis];
                }
            snapLayerWidth = layerWidth;
            snapLayerHeight = layerHeight;
            snapLayerRows[0] = layerRows[0];
            snapLayerRows[1] = layerRows[1];
        }

        // Release state mutex across GPU submission and Present() so UI threads never stall on D3D11.
        struct Relock {
            std::unique_lock<std::timed_mutex>* lock;
            ~Relock() { if (lock && !lock->owns_lock()) lock->lock(); }
        } relock{stateLock};
        if (stateLock) stateLock->unlock();

        float clear[]{0, 0, 0, 0};
        ID3D11ShaderResourceView* noSource{};
        float blendFactor[4]{};
        BeginGlass(context.get());

        if (needComposite) {
            float native[]{snapLens.bodyMaterialTint[0], snapLens.bodyMaterialTint[1], snapLens.bodyMaterialTint[2], 1};
            context->ClearRenderTargetView(compositeTarget.get(),
                                           snapLens.bodyMode != float(BodyMode::Taskbar) ? native : clear);
            auto compositeRenderTarget = compositeTarget.get();
            auto copyConstantBuffer = copyConstants.get();
            context->OMSetRenderTargets(1, &compositeRenderTarget, nullptr);
            context->OMSetBlendState(copyBlend.get(), blendFactor, UINT_MAX);
            context->PSSetShader(copyPixelShader.get(), nullptr, 0);
            context->PSSetConstantBuffers(1, 1, &copyConstantBuffer);
            for (auto const& slice : slices) {
                int sourceWidth = slice.rect.right - slice.rect.left;
                int sourceHeight = slice.rect.bottom - slice.rect.top;
                if (sourceWidth <= 0 || sourceHeight <= 0) continue;
                RECT const& copied = slice.copied;
                RECT validRect{
                    slice.rect.left + MulDiv(copied.left, sourceWidth, slice.contentW),
                    slice.rect.top + MulDiv(copied.top, sourceHeight, slice.contentH),
                    slice.rect.left + MulDiv(copied.right, sourceWidth, slice.contentW),
                    slice.rect.top + MulDiv(copied.bottom, sourceHeight, slice.contentH)};
                RECT intersection{};
                if (!IntersectRect(&intersection, &validRect, &snapRect)) continue;
                // A growing item can exceed its old pool for one frame. Clip the
                // unavailable area instead of stretching the valid subrectangle.
                int copiedWidth = copied.right - copied.left;
                int copiedHeight = copied.bottom - copied.top;
                float inverseWidth = float(slice.contentW) / (sourceWidth * float(copiedWidth));
                float inverseHeight = float(slice.contentH) / (sourceHeight * float(copiedHeight));
                CopyConstants copy{};
                copy.offset[0] = (intersection.left - slice.rect.left) * inverseWidth - float(copied.left) / copiedWidth;
                copy.offset[1] = (intersection.top - slice.rect.top) * inverseHeight - float(copied.top) / copiedHeight;
                copy.scale[0] = (intersection.right - intersection.left) * inverseWidth;
                copy.scale[1] = (intersection.bottom - intersection.top) * inverseHeight;
                context->UpdateSubresource(copyConstants.get(), 0, nullptr, &copy, 0, 0);
                D3D11_VIEWPORT sourceViewport{
                    float(intersection.left - snapRect.left) * snapWidth / taskbarWidth,
                    float(intersection.top - snapRect.top) * snapHeight / taskbarHeight,
                    float(intersection.right - intersection.left) * snapWidth / taskbarWidth,
                    float(intersection.bottom - intersection.top) * snapHeight / taskbarHeight,
                    0, 1};
                context->RSSetViewports(1, &sourceViewport);
                auto sourceView = slice.view.get();
                context->PSSetShaderResources(0, 1, &sourceView);
                context->Draw(3, 0);
            }
            context->PSSetShaderResources(0, 1, &noSource);
            context->OMSetBlendState(nullptr, blendFactor, UINT_MAX);
            cachedCompositeRect = snapRect;
            cachedCompositeBodyMode = snapLens.bodyMode;
            std::copy_n(snapLens.bodyMaterialTint, 3, cachedCompositeTint);
            bodyDirty = true;
            blurDirty = true;
        }

        D3D11_VIEWPORT full{0, 0, float(snapWidth), float(snapHeight), 0, 1};

        ID3D11ShaderResourceView* panelInput = compositeView.get();
        if (snapLens.bodyMode != float(BodyMode::Taskbar)) {
            auto bodyKey = MakeBodyKey(snapLens);
            bool needBody = bodyDirty || !renderedBodyView || bodyKey != cachedBodyKey;
            if (needBody) {
                if (!renderedBody || !renderedBodyTarget || !renderedBodyView) {
                    D3D11_TEXTURE2D_DESC bodyDescription{};
                    composite->GetDesc(&bodyDescription);
                    HRESULT bodyHr = device->CreateTexture2D(&bodyDescription, nullptr, renderedBody.put());
                    if (SUCCEEDED(bodyHr))
                        bodyHr = device->CreateRenderTargetView(renderedBody.get(), nullptr, renderedBodyTarget.put());
                    if (SUCCEEDED(bodyHr))
                        bodyHr = device->CreateShaderResourceView(renderedBody.get(), nullptr, renderedBodyView.put());
                    if (FAILED(bodyHr)) {
                        HRESULT removed = device->GetDeviceRemovedReason();
                        failure = FAILED(removed) ? removed : bodyHr;
                        return;
                    }
                }
                LensConstants bodyDraw = snapLens;
                bodyDraw.lensCount = 0;
                BindGlass(context.get(), bodyDraw, snapWidth, snapHeight, taskbar != nullptr);
                DrawBoundGlass(context.get(), renderedBodyTarget.get(), compositeView.get(), compositeView.get(), full);
                cachedBodyKey = bodyKey;
                bodyDirty = false;
                blurDirty = true;
            }
            panelInput = renderedBodyView.get();
        }
        if (blurDirty || std::abs(cachedBlurStrength - snapLens.optics.blur) > 1e-5f) {
            blurOutputSlot = BlurBackdrop(context.get(), blurChain, panelInput, snapLens.optics.blur);
            cachedBlurStrength = snapLens.optics.blur;
            blurDirty = false;
        }
        ID3D11ShaderResourceView* blurredView = blurOutputSlot < 0 ? panelInput : blurChain.views[blurOutputSlot].get();

        HRESULT hr = S_OK;
        if (!backBuffer || !backTarget) {
            winrt::com_ptr<ID3D11Texture2D> newBackBuffer;
            winrt::com_ptr<ID3D11RenderTargetView> newBackTarget;
            hr = swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), newBackBuffer.put_void());
            if (SUCCEEDED(hr))
                hr = device->CreateRenderTargetView(newBackBuffer.get(), nullptr, newBackTarget.put());
            if (FAILED(hr)) {
                failure = hr;
                return;
            }
            backBuffer = std::move(newBackBuffer);
            backTarget = std::move(newBackTarget);
        }
        bool canBakeDock = presentLens.bodyMode == float(BodyMode::Taskbar) &&
                           !snapMotionActive && !snapEffectsAnimating &&
                           presentLens.outputOffset[0] == 0 && presentLens.outputOffset[1] == 0 &&
                           presentLens.outputOffset[2] == 0;
        bool bake = false;
        ID3D11ShaderResourceView* map = nullptr;
        if (canBakeDock && !dockMapAllocationFailed) {
            auto key = MakeDockMapKey(presentLens, snapWidth, snapHeight, taskbar != nullptr);
            if (!dockMapValid || !SameDockMapKey(cachedDockMapKey, key)) {
                dockMapValid = false;
                if (dockMapCandidateValid && SameDockMapKey(candidateDockMapKey, key)) {
                    cachedLayout = MapLayout(key);
                    if (EnsureDockMap(cachedLayout.Width(snapWidth), snapHeight)) {
                        cachedDockMapKey = key;
                        dockMapValid = true;
                        bake = true;
                    }
                } else {
                    candidateDockMapKey = key;
                    dockMapCandidateValid = true;
                }
            }
            if (dockMapValid) {
                presentLens.map = cachedLayout;
                map = dockMapView.get();
                ++dockMapHits;
            }
        }
        // A bake and its resolve use the very same lens constants.
        BindGlass(context.get(), presentLens, snapWidth, snapHeight, taskbar != nullptr);
        if (bake) {
            ID3D11RenderTargetView* targets[kDockSamples];
            for (UINT i = 0; i < kDockSamples; ++i) targets[i] = dockMapTargets[i].get();
            auto viewport = full;
            viewport.Width = float(dockMapWidth);
            context->OMSetBlendState(nullptr, blendFactor, UINT_MAX);
            context->OMSetRenderTargets(kDockSamples, targets, nullptr);
            context->RSSetViewports(1, &viewport);
            context->PSSetShader(bakeDockPixelShader.get(), nullptr, 0);
            context->Draw(3, 0);
            context->OMSetRenderTargets(0, nullptr, nullptr);
            ++dockMapBakes;
        }
        DrawBoundGlass(context.get(), backTarget.get(), panelInput, blurredView, full, map);
        hr = swapChain->Present(0, DXGI_PRESENT_DO_NOT_WAIT);
        bool stillDrawing = hr == DXGI_ERROR_WAS_STILL_DRAWING;
        HRESULT failedHr = (!stillDrawing && FAILED(hr)) ? hr : S_OK;
        if (SUCCEEDED(hr)) presentedOnce.store(true, std::memory_order_release);

        if (hasLayer && SUCCEEDED(failedHr)) {
            if (!layerTarget) {
                winrt::com_ptr<ID3D11Texture2D> buffer;
                hr = layerChain->GetBuffer(0, __uuidof(ID3D11Texture2D), buffer.put_void());
                if (SUCCEEDED(hr)) hr = device->CreateRenderTargetView(buffer.get(), nullptr, layerTarget.put());
                if (FAILED(hr)) failedHr = hr;
            }
            if (SUCCEEDED(failedHr)) {
                context->ClearRenderTargetView(layerTarget.get(), clear);
                float top = std::clamp(snapLayerRows[0], 0.0f, float(snapLayerHeight));
                float bottom = std::clamp(snapLayerRows[1], top, float(snapLayerHeight));
                if (bottom > top && layer.lensCount > 0) {
                    BindGlass(context.get(), layer, snapWidth, snapHeight, taskbar != nullptr);
                    DrawBoundGlass(context.get(), layerTarget.get(), panelInput, blurredView,
                                   {0, top, float(snapLayerWidth), bottom - top, 0, 1});
                }
                hr = layerChain->Present(0, DXGI_PRESENT_DO_NOT_WAIT);
                if (hr == DXGI_ERROR_WAS_STILL_DRAWING) stillDrawing = true;
                else if (FAILED(hr)) failedHr = hr;
            }
        }
        if (stateLock) stateLock->lock();
        if (stillDrawing) pendingPresent = true;
        if (FAILED(failedHr)) failure = failedHr;
    }

    struct Teardown {
        struct DrainWork {
            void operator()(PTP_WORK work) const noexcept {
                WaitForThreadpoolWorkCallbacks(work, TRUE);
                CloseThreadpoolWork(work);
            }
        };
        std::unique_ptr<TP_WORK, DrainWork> sourceWork, presentWork;
        std::unique_ptr<PresentWorkContext> presentContext;
        winrt::handle waitable, timer;
        std::vector<std::shared_ptr<Source>> sources;

        bool empty() const noexcept {
            return !sourceWork && !presentWork && !waitable && !timer && sources.empty();
        }
        void Drain() noexcept {
            sourceWork.reset();
            presentWork.reset();
            presentContext.reset();
            waitable.close();
            timer.close();
            for (auto const& source : sources) CloseSource(source);
            sources.clear();
        }
        Teardown() = default;
        Teardown(Teardown&&) noexcept = default;
        Teardown& operator=(Teardown&&) = delete;
        ~Teardown() { Drain(); }
    };

    // The threadpool tears down because every release here can wait on the capture
    // server or the D3D device, and the owner thread is the taskbar's (issue 15).
    struct Retirement {
        RetiringScope retiring;
        std::shared_ptr<LiquidRenderer> renderer;
        std::optional<Teardown> taken;

        static void CALLBACK Run(PTP_CALLBACK_INSTANCE, void* raw) noexcept {
            std::unique_ptr<Retirement> job(static_cast<Retirement*>(raw));
            bool apartment = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
            auto started = GetTickCount64();
            {
                Teardown teardown = job->taken ? std::move(*job->taken) : job->renderer->TakeUnderLock();
                teardown.Drain();
            }
            if (auto ms = GetTickCount64() - started; ms >= 1000)
                Wh_Log(L"[UWLIQUID] capture teardown took %llu ms", ms);
            job->renderer.reset();
            if (apartment) CoUninitialize();
        }
    };

    Teardown TakeLocked() {
        running = false;
        ++sourceRevision;
        sourceUpdatePending=false;
        sourceWorkPending=false;
        requestedSources.clear();
        pendingPresent = false;
        presentWorkPending = false;
        motionActive = false;
        effectsAnimating = false;
        motionObservationPending = false;
        bodyVisual = nullptr;
        haveCompositorBounds = false;
        lensProbes = {};
        std::fill_n(sampledLensTags,kMaxButtonLenses,0);
        Teardown taken;
        taken.sources = std::exchange(sources, {});
        taken.sources.insert(taken.sources.end(), parked.begin(), parked.end());
        parked.clear();
        if (geometrySource) taken.sources.push_back(std::exchange(geometrySource, nullptr));
        for (auto const& source : taken.sources) source->active.store(false, std::memory_order_release);
        taken.sourceWork.reset(std::exchange(sourceWork, nullptr));
        taken.presentWork.reset(std::exchange(presentWork, nullptr));
        taken.presentContext = std::move(presentWorkContext);
        taken.waitable = std::move(frameLatencyWaitable);
        taken.timer = std::move(presentTimer);
        return taken;
    }

    Teardown TakeUnderLock() {
        std::lock_guard lock(mutex);
        return TakeLocked();
    }

    void Retire(std::optional<Teardown> taken) {
        auto job = new Retirement{{}, shared_from_this(), std::move(taken)};
        if (!TrySubmitThreadpoolCallback(Retirement::Run, job, nullptr)) {
            Wh_Log(L"[UWLIQUID] threadpool refused the capture teardown; draining inline");
            Retirement::Run(nullptr, job);
        }
    }

    void RetireSources(std::vector<std::shared_ptr<Source>> old) {
        std::erase(old, nullptr);
        if (old.empty()) return;
        for (auto const& source : old) source->active.store(false, std::memory_order_release);
        Teardown taken;
        taken.sources = std::move(old);
        Retire(std::move(taken));
    }

    static constexpr std::chrono::milliseconds kStopLockBudget{20};

    void Stop() {
        std::optional<Teardown> taken;
        if (std::unique_lock lock(mutex, kStopLockBudget); lock) {
            taken.emplace(TakeLocked());
            if (taken->empty()) return;
        } else {
            Wh_Log(L"[UWLIQUID] stop deferred: renderer lock busy over %lld ms",
                   static_cast<long long>(kStopLockBudget.count()));
        }
        Retire(std::move(taken));
    }

    bool Adopt() {
        std::unique_lock lock(mutex, kStopLockBudget);
        if (!lock || !running || FAILED(failure)) return false;
        pointerActive = false;
        return true;
    }
};

void ReportShaderCompileProgress(ShaderCompileProgress progress) noexcept {
    auto previous = g_shaderProgress.exchange(progress);
    if (g_stopping || (progress.phase == ShaderCompilePhase::Ready &&
                       previous.phase == ShaderCompilePhase::Idle)) return;
    if (HWND window = g_dispatch) PostMessageW(window, kShaderProgressMessage, 0, 0);
    if (HWND editor = g_editorWindow) PostMessageW(editor, kShaderProgressMessage, 0, 0);
}

// Neither UI thread may enter the blocking initializer before the worker publishes it.
struct LiquidShaderPreparation {
    std::mutex mutex;
    PTP_WORK work{};

    bool Ready() {
        auto phase = g_shaderProgress.load().phase;
        if (phase != ShaderCompilePhase::Idle) return phase == ShaderCompilePhase::Ready;
        std::lock_guard lock(mutex);
        if (g_stopping) return false;
        if (!work) {
            work = CreateThreadpoolWork([](PTP_CALLBACK_INSTANCE instance, void*, PTP_WORK) {
                if (g_stopping) return;
                CallbackMayRunLong(instance);
                try {
                    LiquidRenderer::GetShaderBytecode();
                } catch (...) {
                    if (!g_stopping) {
                        Wh_Log(L"[UWLIQUID] shader preparation failed hr=%08X", winrt::to_hresult().value);
                        ReportShaderCompileProgress({ShaderCompilePhase::Failed});
                    }
                    return;
                }
                if (g_stopping) return;
                if (HWND window = g_dispatch) PostMessageW(window, kPrepareLiquidMessage, 0, 0);
                if (HWND editor = g_editorWindow) PostMessageW(editor, kEditorThemeMessage, 0, 0);
            }, nullptr, nullptr);
            if (work) {
                SubmitThreadpoolWork(work);
            } else {
                Wh_Log(L"[UWLIQUID] could not queue shader preparation error=%lu", GetLastError());
                ReportShaderCompileProgress({ShaderCompilePhase::Failed});
            }
        }
        return g_shaderProgress.load().phase == ShaderCompilePhase::Ready;
    }

    void Stop() {
        PTP_WORK old{};
        {
            std::lock_guard lock(mutex);
            old = std::exchange(work, nullptr);
        }
        if (old) {
            WaitForThreadpoolWorkCallbacks(old, TRUE);
            CloseThreadpoolWork(old);
        }
    }
} g_liquidShaders;

void ApplyBorder(LiquidRenderer::LensConstants& lens, DockBorder border, float scale) {
    lens.border[0] = border.color.R / 255.0f;
    lens.border[1] = border.color.G / 255.0f;
    lens.border[2] = border.color.B / 255.0f;
    lens.border[3] = border.color.A / 255.0f;
    lens.borderWidth = border.width * scale;
}

void ApplyDockShape(LiquidRenderer::LensConstants& lens, DockOutline const& outline, float scale) {
    if (HullOnly(outline)) return;
    lens.dockShape[0] = 1;
    lens.dockShape[1] = static_cast<float>(outline.polygons.size());
    lens.dockShape[2] = outline.atTop ? -1 : 1;
    size_t first = 0;
    for (size_t p = 0; p < outline.polygons.size() && p < std::size(lens.dockPolygons); ++p) {
        auto const& polygon = outline.polygons[p];
        auto fillets = Fillets(polygon);
        lens.dockPolygons[p] = static_cast<float>(polygon.size());
        for (size_t i = 0; i < polygon.size() && first < kMaxDockCorners; ++i, ++first) {
            auto const& corner = polygon[i];
            auto const& fillet = fillets[i];
            float packed[]{corner.x.offset * scale, corner.depth * scale, float(corner.x.edge == HullEdge::Right),
                           corner.radius * scale};
            float ends[]{float(fillet.inX * scale), float(fillet.inDepth * scale), float(fillet.outX * scale),
                         float(fillet.outDepth * scale)};
            std::copy_n(packed, 4, lens.dockCorners[first]);
            std::copy_n(ends, 4, lens.dockFillets[first]);
        }
    }
}

LiquidRenderer::LensConstants DockLens(double left, double top, double width, double height, double radius,
                                       DockOutline const& outline, DockBorder border, LiquidSettings optics,
                                       double scale) {
    LiquidRenderer::LensConstants lens{};
    lens.center[0] = static_cast<float>((left + width / 2) * scale);
    lens.center[1] = static_cast<float>((top + height / 2) * scale);
    lens.halfSize[0] = static_cast<float>(width * scale / 2);
    lens.halfSize[1] = static_cast<float>(height * scale / 2);
    lens.radius = static_cast<float>(radius * scale);
    lens.optics = optics;
    ScaleLiquidSettings(lens.optics, float(scale));
    ApplyBorder(lens, border, float(scale));
    ApplyDockShape(lens, outline, float(scale));
    lens.lensRefraction = lens.optics.refraction * .78f;
    lens.alertTintOpacity = .22f;
    lens.lensBlend = .72f;
    return lens;
}

uint32_t StoreLens(LiquidRenderer::LensConstants& lens, float4 nativeRect, float4 clipRect, float4 radii, float4 shape,
                   float4 tint, float fade) {
    auto index = lens.lensCount++;
    auto store = [](float (&target)[4], float4 value) {
        target[0] = value.x; target[1] = value.y; target[2] = value.z; target[3] = value.w;
    };
    store(lens.lensNativeRects[index], nativeRect);
    store(lens.lensRects[index], clipRect);
    store(lens.lensRadii[index], radii);
    store(lens.lensShapeParams[index], shape);
    store(lens.lensTints[index], tint);
    lens.lensFades[index][0] = fade;
    return index;
}

uint32_t AppendButtonLens(LiquidRenderer::LensConstants& lens,
                          float4 nativeRect,float4 clipRect,float4 radii,float3 shape,
                          bool attention,double opacity) {
    auto index=StoreLens(lens,nativeRect,clipRect,radii,{shape.x,shape.y,shape.z,0},
        {kButtonAttentionTint.R/255.0f,kButtonAttentionTint.G/255.0f,kButtonAttentionTint.B/255.0f,attention?1.0f:0.0f},
        1-static_cast<float>(std::clamp(opacity,0.0,1.0)));
    return index;
}

GlassPointerBinding::GlassPointerBinding(UIElement const& element, FrameworkElement const& reference,
                                        std::shared_ptr<LiquidRenderer> const& renderer)
    : source(element) {
    auto weakElement = winrt::make_weak(reference);
    auto track = [weakElement, weak = std::weak_ptr<LiquidRenderer>(renderer)](bool exit) {
        return winrt::box_value(Input::PointerEventHandler([weakElement, weak, exit]
            (auto const&, Input::PointerRoutedEventArgs const& args) {
            try {
                auto target = weak.lock(); auto relative = weakElement.get();
                if (!target || !relative || relative.ActualWidth() <= 0 || relative.ActualHeight() <= 0) return;
                auto point = args.GetCurrentPoint(relative);
                auto p = point.Position();
                float x = float(p.X / relative.ActualWidth()), y = float(p.Y / relative.ActualHeight());
                bool active = !exit && x >= 0 && x <= 1 && y >= 0 && y <= 1 &&
                    (point.PointerDevice().PointerDeviceType() == winrt::Windows::Devices::Input::PointerDeviceType::Mouse ||
                     point.IsInContact());
                target->SetPointer(x, y, active);
            } catch (...) {}
        }));
    };
    handler = track(false);
    exited = track(true);
    cancelled = winrt::box_value(Input::PointerEventHandler(
        [weak = std::weak_ptr<LiquidRenderer>(renderer)](auto const&, auto const&) {
            if (auto target = weak.lock()) target->SetPointer(0, 0, false);
        }));
    source.AddHandler(UIElement::PointerMovedEvent(), handler, true);
    source.AddHandler(UIElement::PointerExitedEvent(), exited, true);
    source.AddHandler(UIElement::PointerCanceledEvent(), cancelled, true);
}

DockPointerBinding::DockPointerBinding(UIElement const& element, HWND taskbar) : source(element) {
    auto find = [taskbar]() -> Root* {
        auto root = std::find_if(g_roots.begin(), g_roots.end(),
                                 [&](auto const& r) { return !r.retired && r.taskbar == taskbar; });
        return root == g_roots.end() ? nullptr : &*root;
    };
    auto set = [find](bool over) {
        try {
            auto root = find();
            if (!root || root->pointerOver == over) return;
            root->pointerOver = over;
            if (root->hover.plate || root->hover.widget) RequestItemStateRefresh(root->hover.owner);
        } catch (...) {}
    };
    moved = winrt::box_value(Input::PointerEventHandler([set](auto const&, auto const&) { set(true); }));
    exited = winrt::box_value(Input::PointerEventHandler([set](auto const&, auto const&) { set(false); }));
    source.AddHandler(UIElement::PointerMovedEvent(), moved, true);
    source.AddHandler(UIElement::PointerEnteredEvent(), moved, true);
    source.AddHandler(UIElement::PointerExitedEvent(), exited, true);
    source.AddHandler(UIElement::PointerCanceledEvent(), exited, true);
}

double PixelLuminance(uint32_t pixel);
winrt::Windows::UI::Color ForegroundColor(bool light);
bool HighContrastActive();

void BuildPreviewBackdrop(EditorPreview& preview) {
    preview.pixels.resize(preview.width * preview.height);
    for (int y = 0; y < preview.height; ++y) {
        for (int x = 0; x < preview.width; ++x) {
            double t = double(x) / preview.width;
            double sceneY = y * 180.0 / preview.height;
            double wave = std::sin(x * 0.014 + sceneY * 0.018);
            bool warm = sceneY > 70 + 36 * std::sin(x * 0.009);
            int r = static_cast<int>(warm ? 130 + 70 * t : 30 + 25 * wave);
            int g = static_cast<int>(warm ? 65 + 50 * t : 90 + 60 * t);
            int b = static_cast<int>(warm ? 115 + 30 * wave : 160 + 40 * t);
            if ((x + y / 3) % 64 < 2 || y % 40 == 0) {
                r += 35; g += 35; b += 35;
            }
            preview.pixels[y * preview.width + x] = 0xFF000000u |
                (std::clamp(r, 0, 255) << 16) | (std::clamp(g, 0, 255) << 8) |
                std::clamp(b, 0, 255);
        }
    }
    Media::Imaging::WriteableBitmap bitmap(preview.width, preview.height);
    auto access = bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>();
    byte* bytes{};
    winrt::check_hresult(access->Buffer(&bytes));
    memcpy(bytes, preview.pixels.data(), preview.pixels.size() * sizeof(uint32_t));
    bitmap.Invalidate();
    preview.backdrop.Source(bitmap);
    for (FrameworkElement element : {preview.canvas.as<FrameworkElement>(),
                                     preview.backdrop.as<FrameworkElement>(),
                                     preview.liquidHost.as<FrameworkElement>()}) {
        element.Width(preview.width);
        element.Height(preview.height);
    }
    auto visual = Hosting::ElementCompositionPreview::GetElementVisual(preview.canvas);
    auto geometry = visual.Compositor().CreateRoundedRectangleGeometry();
    geometry.Size({float(preview.width), float(preview.height)});
    geometry.CornerRadius({14,14});
    visual.Clip(visual.Compositor().CreateGeometricClip(geometry));
}

Media::Imaging::WriteableBitmap PreviewAppIcon(IWICImagingFactory* factory, PCWSTR path) {
    struct Icon {
        HICON value{};
        ~Icon() { if (value) DestroyIcon(value); }
    } icon;
    HRESULT extracted = SHDefExtractIconW(path, 0, 0, &icon.value, nullptr, 128);
    if (FAILED(extracted) || !icon.value) {
        SHSTOCKICONINFO stock{};
        stock.cbSize = sizeof(stock);
        winrt::check_hresult(SHGetStockIconInfo(SIID_APPLICATION, SHGSI_ICON | SHGSI_LARGEICON, &stock));
        icon.value = stock.hIcon;
    }
    winrt::com_ptr<IWICBitmap> source;
    winrt::check_hresult(factory->CreateBitmapFromHICON(icon.value, source.put()));
    winrt::com_ptr<IWICFormatConverter> converted;
    winrt::check_hresult(factory->CreateFormatConverter(converted.put()));
    winrt::check_hresult(converted->Initialize(source.get(), GUID_WICPixelFormat32bppPBGRA,
        WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom));
    UINT width{}, height{};
    winrt::check_hresult(converted->GetSize(&width, &height));
    Media::Imaging::WriteableBitmap bitmap(width, height);
    byte* bytes{};
    winrt::check_hresult(bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>()->Buffer(&bytes));
    winrt::check_hresult(converted->CopyPixels(nullptr, width * 4, width * height * 4, bytes));
    bitmap.Invalidate();
    return bitmap;
}

void UpdateEditorWindowShape(SettingsEditor& editor, UINT width, UINT height, float radius) {
    radius = std::min(radius, std::min(width, height) / 2.0f);
    if (editor.windowShapeSize.cx == LONG(width) && editor.windowShapeSize.cy == LONG(height) &&
        editor.windowShapeRadius == radius) return;
    HRGN region{};
    if (radius > 0) {
        std::vector<POINT> points;
        for (int corner = 0; corner < 4; ++corner) {
            double cx = corner < 2 ? width - radius : radius;
            double cy = corner == 0 || corner == 3 ? radius : height - radius;
            for (int step = 0; step <= 96; ++step) {
                double angle = (corner - 1 + step / 96.0) * 1.5707963267948966;
                auto axis = [radius](double value) {
                    return (radius + 2) * std::copysign(std::sqrt(std::abs(value)), value);
                };
                points.push_back({std::clamp(LONG(std::lround(cx + axis(std::cos(angle)))),0L,LONG(width)),
                                  std::clamp(LONG(std::lround(cy + axis(std::sin(angle)))),0L,LONG(height))});
            }
        }
        region = CreatePolygonRgn(points.data(), int(points.size()), WINDING);
        if (!region) winrt::throw_last_error();
    }
    if (!SetWindowRgn(editor.window, region, TRUE)) {
        if (region) DeleteObject(region);
        winrt::throw_last_error();
    }
    editor.windowShapeSize = {LONG(width), LONG(height)};
    editor.windowShapeRadius = radius;
}

void CloseEditorSurface(SettingsEditor& editor) {
    editor.glassPointer.reset();
    if (editor.backgroundRenderer) {
        try {
            if (Hosting::ElementCompositionPreview::GetElementChildVisual(editor.liquidBackground) ==
                editor.backgroundRenderer->visualRoot)
                Hosting::ElementCompositionPreview::SetElementChildVisual(editor.liquidBackground, nullptr);
        } catch (...) {}
        try { Hosting::ElementCompositionPreview::SetElementChildVisual(editor.contentLayer, nullptr); } catch (...) {}
        editor.backgroundRenderer->Stop();
        editor.backgroundRenderer.reset();
    }
    if (editor.desktopRenderer) {
        editor.bodyBackdrop.Brush(nullptr);
        editor.desktopRenderer->Stop();
        editor.desktopRenderer.reset();
    }
    editor.backgroundGeometry = nullptr;
    if (editor.liquidBackground) editor.liquidBackground.Visibility(Visibility::Collapsed);
    UpdateEditorCaption(editor);
}

void UpdateEditorPosition(SettingsEditor& editor) noexcept {
    if(!editor.backgroundRenderer) {
        UpdateEditorSurface(editor,false);
        return;
    }
    try {
        POINT origin{};
        if(!ClientToScreen(editor.window,&origin)) return;
        bool ready=editor.backgroundRenderer->UpdatePosition(origin);
        if(editor.desktopRenderer) ready=editor.desktopRenderer->UpdatePosition(origin) && ready;
        if(!ready) UpdateEditorSurface(editor,false);
    } catch (...) {
        Wh_Log(L"[UWSET] background position update failed hr=%08X",winrt::to_hresult().value);
    }
}

void RefreshEditorBackdropSources(SettingsEditor& editor) noexcept {
    if (!editor.desktopRenderer) return;
    try {
        auto candidates = editor.desktopRenderer->CandidateWindows();
        if (std::equal(candidates.begin(), candidates.end(), editor.backdropCandidates.begin(),
                       editor.backdropCandidates.end(), [](auto const& a, auto const& b) {
                           return a.first == b.first && EqualRect(&a.second, &b.second);
                       }))
            return;
        editor.desktopRenderer->UpdateSources(candidates);
        editor.backdropCandidates = std::move(candidates);
    } catch (...) {
        Wh_Log(L"[UWSET] backdrop source refresh failed hr=%08X", winrt::to_hresult().value);
    }
}

void EditorSamplerTick(SettingsEditor& editor) noexcept {
    try {
        if (editor.desktopRenderer) {
            auto candidates = editor.desktopRenderer->CandidateWindows();
            editor.desktopRenderer->UpdateSources(candidates);
            editor.backdropCandidates = std::move(candidates);
        }
        if (editor.backgroundRenderer) editor.backgroundRenderer->UpdateSources();
        if ((editor.desktopRenderer && FAILED(editor.desktopRenderer->Failure())) ||
            (editor.backgroundRenderer && FAILED(editor.backgroundRenderer->Failure())))
            UpdateEditorSurface(editor, false);
    } catch (...) {
        Wh_Log(L"[UWSET] backdrop tick failed hr=%08X", winrt::to_hresult().value);
    }
    UpdatePreviewForeground(editor);
}

void UpdateEditorShaderProgress(SettingsEditor& editor) noexcept {
    if (!editor.shaderStatusBar || !editor.shaderStatusText ||
        !editor.shaderProgressRing || !editor.shaderProgressBar)
        return;
    try {
        auto progress = g_shaderProgress.load();
        bool visible = progress.phase == ShaderCompilePhase::Compiling ||
                       progress.phase == ShaderCompilePhase::Failed;
        if (!visible) {
            if (editor.shaderProgressRing.IsActive()) editor.shaderProgressRing.IsActive(false);
            if (editor.shaderStatusBar.Visibility() != Visibility::Collapsed)
                editor.shaderStatusBar.Visibility(Visibility::Collapsed);
            return;
        }
        bool contrast = HighContrastActive();
        bool dark = editor.content && editor.content.RequestedTheme() == ElementTheme::Dark;
        winrt::Windows::UI::Color bgColor, borderColor;
        if (contrast) {
            COLORREF bg = GetSysColor(COLOR_WINDOW);
            COLORREF fg = GetSysColor(COLOR_WINDOWTEXT);
            bgColor = {255, GetRValue(bg), GetGValue(bg), GetBValue(bg)};
            borderColor = {255, GetRValue(fg), GetGValue(fg), GetBValue(fg)};
        } else {
            bgColor = dark ? winrt::Windows::UI::Color{28, 255, 255, 255} : winrt::Windows::UI::Color{14, 0, 0, 0};
            borderColor = dark ? winrt::Windows::UI::Color{44, 255, 255, 255} : winrt::Windows::UI::Color{28, 0, 0, 0};
        }
        auto existingBg = editor.shaderStatusBar.Background().try_as<Media::SolidColorBrush>();
        if (!existingBg || existingBg.Color() != bgColor)
            editor.shaderStatusBar.Background(Media::SolidColorBrush(bgColor));
        auto existingBorder = editor.shaderStatusBar.BorderBrush().try_as<Media::SolidColorBrush>();
        if (!existingBorder || existingBorder.Color() != borderColor)
            editor.shaderStatusBar.BorderBrush(Media::SolidColorBrush(borderColor));
        if (progress.phase == ShaderCompilePhase::Compiling) {
            std::wstring label = progress.completed == progress.total
                ? L"Finishing Liquid glass setup…"
                : L"Compiling Liquid glass shader " + std::to_wstring(progress.completed + 1) +
                  L" of " + std::to_wstring(progress.total) + L"…";
            if (editor.shaderStatusText.Text() != label) editor.shaderStatusText.Text(label);
            if (editor.shaderProgressRing.Visibility() != Visibility::Visible)
                editor.shaderProgressRing.Visibility(Visibility::Visible);
            if (!editor.shaderProgressRing.IsActive()) editor.shaderProgressRing.IsActive(true);
            if (editor.shaderProgressBar.Visibility() != Visibility::Visible)
                editor.shaderProgressBar.Visibility(Visibility::Visible);
            editor.shaderProgressBar.Maximum(progress.total);
            editor.shaderProgressBar.Value(progress.completed);
        } else {
            constexpr PCWSTR failedText = L"Couldn’t compile Liquid glass shaders. Re-enable the mod to try again.";
            if (editor.shaderStatusText.Text() != failedText) editor.shaderStatusText.Text(failedText);
            if (editor.shaderProgressRing.IsActive()) editor.shaderProgressRing.IsActive(false);
            if (editor.shaderProgressRing.Visibility() != Visibility::Collapsed)
                editor.shaderProgressRing.Visibility(Visibility::Collapsed);
            if (editor.shaderProgressBar.Visibility() != Visibility::Collapsed)
                editor.shaderProgressBar.Visibility(Visibility::Collapsed);
        }
        if (editor.shaderStatusBar.Visibility() != Visibility::Visible)
            editor.shaderStatusBar.Visibility(Visibility::Visible);
    } catch (...) {
        Wh_Log(L"[UWSET] shader status update failed hr=%08X", winrt::to_hresult().value);
    }
}

void UpdateEditorSurface(SettingsEditor& editor, bool updateCards) noexcept {
    if (!editor.surface || editor.syncing || editor.updatingSurface) return;
    editor.updatingSurface = true;
    struct Reset { bool& value; ~Reset() { value = false; } } reset{editor.updatingSurface};
    editor.navCard = {};
    for (auto& control : editor.controls) control.segmentCard = {};
    PCWSTR stage = L"init";
    try {
        using Color = winrt::Windows::UI::Color;
        using namespace winrt::Windows::UI::ViewManagement;
        bool contrast = HighContrastActive();
        bool dark = editor.content.RequestedTheme() == ElementTheme::Dark;
        bool glass = !contrast && editor.systemColors.AdvancedEffectsEnabled() && g_liquidShaders.Ready();
        bool glassControls = glass && !editor.glassFailed;
        int appearance = (glassControls ? 0 : 1) + (dark ? 5 : 0) + (contrast ? 10 : 0);
        bool restyle = appearance != editor.surfaceAppearance;
        auto foreground = contrast ? editor.systemColors.GetColorValue(UIColorType::Foreground) : kBodyText[dark];
        auto solid = [](Color color) { return Media::SolidColorBrush(color); };
        auto insertColor = [&](ResourceDictionary const& resources, std::wstring const& name, Color color) {
            auto key = winrt::box_value(name);
            auto brush = resources.HasKey(key) ? resources.Lookup(key).try_as<Media::SolidColorBrush>() : nullptr;
            if (!brush || brush.Color() != color) resources.Insert(key, solid(color));
        };
        auto resourceColor = [&](ResourceDictionary const& resources, std::wstring const& name, Color color) {
            auto key = winrt::box_value(name);
            if (resources.HasKey(key))
                if (auto brush = resources.Lookup(key).try_as<Media::SolidColorBrush>()) {
                    if (brush.Color() == color) return;
                    // Shared shell theme brushes in explorer.exe are read-only (E_ACCESSDENIED); insert a local brush instead.
                    try { brush.Color(color); return; } catch (...) {}
                }
            resources.Insert(key, solid(color));
        };
        if (restyle) {
            stage = L"restyle";
            updateCards = true;
            editor.surfaceAppearance = appearance;
            auto background = contrast ? editor.systemColors.GetColorValue(UIColorType::Background) : kBodyFill[dark];
            editor.surface.Background(solid(glass ? Color{0,0,0,0} : background));
            editor.content.Foreground(solid(foreground));
            if (editor.preview.refresh) editor.preview.refresh.Foreground(solid(foreground));
            editor.content.FindName(L"EditorMark").as<Controls::FontIcon>().Foreground(solid(foreground));
            for (auto const& section : {editor.sidebar, editor.inspector}) {
                section.RequestedTheme(ElementTheme::Default);
                section.Background(solid(glass ? Color{0,0,0,0} : background));
                section.BorderThickness({0,0,0,0});
                section.BorderBrush(nullptr);
                section.Translation({0,0,contrast ? 0.0f : 16.0f});
                section.Shadow(nullptr);
            }
            editor.footer.Background(solid(glass ? Color{0,0,0,0} : background));
            editor.cardMaterial = solid(glass ? Color{0,0,0,0} : background);
            // XAML islands otherwise composite partial-alpha pixels over white.
            // Supply only the raw desktop at the edge; the opaque GPU body
            // covers it everywhere else. No DWM material fill is enabled.
            BOOL hostBackdrop = glass;
            DwmSetWindowAttribute(editor.window, DWMWA_USE_HOSTBACKDROPBRUSH,
                                  &hostBackdrop, sizeof(hostBackdrop));
            DWM_SYSTEMBACKDROP_TYPE backdrop = DWMSBT_NONE;
            DwmSetWindowAttribute(editor.window, DWMWA_SYSTEMBACKDROP_TYPE, &backdrop, sizeof(backdrop));
            MARGINS margins{};
            DwmExtendFrameIntoClientArea(editor.window, &margins);
            if (auto target = editor.island.try_as<ICompositionSupportsSystemBackdrop>()) {
                auto compositor = Hosting::ElementCompositionPreview::GetElementVisual(editor.content).Compositor();
                target.SystemBackdrop(glass ? compositor.CreateHostBackdropBrush() : nullptr);
            }
            auto acrylic = GlassMaterial(true, dark);
            acrylic.BackgroundSource(Media::AcrylicBackgroundSource::Backdrop);
            editor.bodyBackdrop.Brush(editor.bodyBackdrop.Compositor().CreateHostBackdropBrush());
            editor.bodyMaterial.Background(acrylic);
        }
        auto localColor = [&](Controls::Control const& target, DependencyProperty const& property, Color color) {
            if (auto brush = target.ReadLocalValue(property).try_as<Media::SolidColorBrush>()) {
                if (brush.Color() == color) return;
                try { brush.Color(color); return; } catch (...) {}
            }
            target.SetValue(property, solid(color));
        };
        auto accent=editor.systemColors.GetColorValue(UIColorType::Accent);
        auto tinted=[&](BYTE alpha) { auto color=accent; color.A=alpha; return color; };
        BYTE neutral=dark?255:0;
        Color neutralTint{40,neutral,neutral,neutral}, navTint=tinted(110), accentTint=tinted(140);
        Color hover{BYTE(dark?31:15),neutral,neutral,neutral}, pressed{BYTE(dark?51:26),neutral,neutral,neutral};
        auto lensText=[&](Color tint) {
            auto mix=[&](BYTE channel) {
                return uint32_t(std::lround((channel*tint.A+kBodyFill[dark].R*(255-tint.A))/255.0));
            };
            return ForegroundColor(PixelLuminance(mix(tint.R)<<16|mix(tint.G)<<8|mix(tint.B))<0.179);
        };
        auto showNative = [](EditorControl const& control, bool native) {
            if (control.offPill) {
                for (auto const& pill : {control.lensPart, control.offPill, control.knobPart})
                    if (pill && bool(pill.Clip()) == native) pill.Clip(native ? nullptr : Media::RectangleGeometry());
            } else {
                for (auto const& part : {control.lensPart, control.trackPart, control.fillPart})
                    if (part && part.Opacity() != (native ? 1.0 : 0.0)) part.Opacity(native ? 1.0 : 0.0);
            }
        };
        auto scope = [&](ResourceDictionary const& resources, std::wstring const& key, Color color) {
            auto box = winrt::box_value(key);
            if (!glassControls) {
                if (resources.HasKey(box)) try { resources.Remove(box); } catch (...) {}
                return;
            }
            insertColor(resources, key, color);
        };
        auto dropDownOf=[](EditorControl const& control) -> Controls::Border {
            auto child=control.dropDown?control.dropDown.Child().try_as<FrameworkElement>():nullptr;
            return child?Child(child,L"PopupBorder",false).try_as<Controls::Border>():nullptr;
        };
        if (updateCards) {
            stage = L"cards";
            auto buttonPalette=[&](Controls::Control const& button,bool primary=false) {
                if(!button) return;
                auto resources=button.Resources();
                Color text=primary?lensText(accentTint):foreground;
                bool toggle=bool(button.try_as<Controls::Primitives::ToggleButton>());
                constexpr PCWSTR states[]{L"",L"PointerOver",L"Pressed",L"Checked",L"CheckedPointerOver",L"CheckedPressed"};
                for(size_t i=0;i<(toggle?6:3);++i) {
                    auto prefix=std::wstring(toggle?L"ToggleButton":L"Button");
                    scope(resources,prefix+L"Background"+states[i],Color{});
                    scope(resources,prefix+L"BorderBrush"+states[i],Color{});
                    scope(resources,prefix+L"Foreground"+states[i],text);
                }
                if(glassControls) {
                    localColor(button,Controls::Control::BackgroundProperty(),Color{});
                    localColor(button,Controls::Control::ForegroundProperty(),text);
                    return;
                }
                std::array<Color,3> backgrounds{},foregrounds{};
                for(size_t state=0;state<3;++state) {
                    if(contrast) {
                        bool lit=state>0 || primary;
                        auto sys=[](int index){ COLORREF c=GetSysColor(index); return Color{255,GetRValue(c),GetGValue(c),GetBValue(c)}; };
                        backgrounds[state]=lit?sys(COLOR_HIGHLIGHT):editor.systemColors.GetColorValue(UIColorType::Background);
                        foregrounds[state]=lit?sys(COLOR_HIGHLIGHTTEXT):editor.systemColors.GetColorValue(UIColorType::Foreground);
                        continue;
                    }
                    BYTE shade=dark?(state==2?40:state==1?76:56):(state==2?206:state==1?218:234);
                    auto bg=Color{255,shade,shade,shade};
                    if(primary) {
                        bg=editor.systemColors.GetColorValue(UIColorType::Accent);
                        double strength=state==2?.8:state==1?.9:1;
                        bg.R=BYTE(bg.R*strength);bg.G=BYTE(bg.G*strength);bg.B=BYTE(bg.B*strength);
                    }
                    uint32_t rgb=(uint32_t(bg.R)<<16)|(uint32_t(bg.G)<<8)|bg.B;
                    backgrounds[state]=bg;
                    foregrounds[state]=ForegroundColor(PixelLuminance(rgb)<0.179);
                }
                localColor(button,Controls::Control::BackgroundProperty(),backgrounds[0]);
                localColor(button,Controls::Control::ForegroundProperty(),foregrounds[0]);
                resourceColor(resources,L"SystemControlBackgroundBaseLowBrush",backgrounds[0]);
                resourceColor(resources,L"SystemControlHighlightBaseLowBrush",backgrounds[1]);
                resourceColor(resources,L"SystemControlHighlightBaseMediumLowBrush",backgrounds[2]);
                resourceColor(resources,L"SystemControlHighlightAccentBrush",backgrounds[1]);
                resourceColor(resources,L"SystemControlForegroundBaseHighBrush",foregrounds[0]);
                resourceColor(resources,L"SystemControlHighlightBaseHighBrush",foregrounds[1]);
                resourceColor(resources,L"SystemControlHighlightAltBaseHighBrush",foregrounds[1]);
                resourceColor(resources,L"SystemControlHighlightAltChromeWhiteBrush",foregrounds[1]);
            };
            buttonPalette(editor.save,true);
            for(auto const& button:{editor.reload,editor.openFile,editor.enableLiquid})
                buttonPalette(button);
            for(auto const& section:editor.sections) buttonPalette(section.header);
            for(auto const& row:editor.trayRows) {buttonPalette(row.choose);buttonPalette(row.reset);}
            if(!glassControls) for(auto const& control:editor.controls) showNative(control,true);
            constexpr PCWSTR kTextFills[]{
                L"TextControlBackgroundPointerOver", L"TextControlBackgroundFocused",
                L"TextControlBorderBrushPointerOver", L"TextControlButtonBackgroundPointerOver",
                L"TextControlButtonBackgroundPressed", L"TextControlButtonBorderBrushPointerOver",
                L"TextControlButtonBorderBrushPressed"};
            constexpr PCWSTR kTextInks[]{
                L"TextControlForegroundFocused", L"TextControlButtonForeground",
                L"TextControlButtonForegroundPointerOver", L"TextControlButtonForegroundPressed"};
            auto inputPalette = [&](EditorControl const& control) {
                if (auto list = control.input.try_as<Controls::ListBox>()) {
                    if (glassControls) localColor(list, Controls::Control::BackgroundProperty(), Color{});
                    else list.ClearValue(Controls::Control::BackgroundProperty());
                    return;
                }
                auto combo = control.input.try_as<Controls::ComboBox>();
                if (!combo && !control.input.try_as<Controls::TextBox>()) return;
                auto resources = control.input.Resources();
                constexpr PCWSTR kComboFills[]{L"ComboBoxBackgroundPointerOver", L"ComboBoxBackgroundPressed",
                                               L"ComboBoxBorderBrushPointerOver", L"ComboBoxBorderBrushPressed"};
                if (combo) {
                    for (auto key : kComboFills) scope(resources, key, Color{});
                } else {
                    for (auto key : kTextFills) scope(resources, key, Color{});
                    for (auto key : kTextInks) scope(resources, key, foreground);
                }
                if (glassControls) {
                    localColor(control.input, Controls::Control::BackgroundProperty(), Color{});
                    localColor(control.input, Controls::Control::BorderBrushProperty(), Color{});
                    return;
                }
                for (auto const& property : {Controls::Control::BackgroundProperty(), Controls::Control::BorderBrushProperty()})
                    control.input.ClearValue(property);
                if (auto border = dropDownOf(control))
                    for (auto const& property : {Controls::Border::BackgroundProperty(), Controls::Border::BorderBrushProperty(),
                                                 Controls::Border::CornerRadiusProperty(), FrameworkElement::RequestedThemeProperty()})
                        border.ClearValue(property);
            };
            auto styleSearchBox = [&]() {
                if (!editor.search || !editor.searchHost) return;
                auto resources = editor.search.Resources();
                constexpr PCWSTR kSearchExtraFills[]{L"TextControlBackground", L"TextControlBorderBrush",
                                                     L"TextControlBorderBrushFocused"};
                constexpr PCWSTR kSearchExtraInks[]{L"TextControlForeground", L"TextControlForegroundPointerOver"};
                for (auto key : kTextFills) insertColor(resources, key, Color{});
                for (auto key : kSearchExtraFills) insertColor(resources, key, Color{});
                for (auto key : kTextInks) insertColor(resources, key, foreground);
                for (auto key : kSearchExtraInks) insertColor(resources, key, foreground);
                localColor(editor.search, Controls::Control::BackgroundProperty(), Color{});
                localColor(editor.search, Controls::Control::BorderBrushProperty(), Color{});
                localColor(editor.search, Controls::Control::ForegroundProperty(), foreground);
                if (editor.searchClear) localColor(editor.searchClear, Controls::Control::ForegroundProperty(), foreground);
                if (glassControls) {
                    editor.searchHost.Background(solid(Color{}));
                    editor.searchHost.BorderThickness({0, 0, 0, 0});
                    editor.searchHost.BorderBrush(nullptr);
                } else {
                    auto bg = contrast ? editor.systemColors.GetColorValue(UIColorType::Background)
                                       : Color{255, BYTE(dark ? 48 : 236), BYTE(dark ? 48 : 236), BYTE(dark ? 48 : 236)};
                    auto border = contrast ? foreground : Color{BYTE(dark ? 50 : 40), neutral, neutral, neutral};
                    editor.searchHost.Background(solid(bg));
                    editor.searchHost.BorderThickness({1, 1, 1, 1});
                    editor.searchHost.BorderBrush(solid(border));
                }
            };
            if (restyle) {
                styleSearchBox();
                for (auto const& control : editor.controls) inputPalette(control);
            }
            for (auto const& control : editor.controls)
                if (control.card) {
                    control.card.Background(editor.cardMaterial);
                    control.card.BorderThickness({0,0,0,0});
                }
            if (editor.trayList)
                for (auto const& item : editor.trayList.Children())
                    if (auto border = item.try_as<Controls::Border>()) border.Background(editor.cardMaterial);
        }
        stage = L"chrome";
        Style navStyle = glassControls ?
            editor.navigation.Resources().Lookup(winrt::box_value(L"GlassNavItem")).as<Style>() : nullptr;
        auto styleItem = [&](Controls::ListBoxItem const& item, bool selected, bool glassy) {
            if (Style style = glassy ? navStyle : nullptr; item.Style() != style) item.Style(style);
            if (glassy && selected)
                localColor(item, Controls::Control::ForegroundProperty(), lensText(navTint));
            else if (item.ReadLocalValue(Controls::Control::ForegroundProperty()) != DependencyProperty::UnsetValue())
                item.ClearValue(Controls::Control::ForegroundProperty());
        };
        for (uint32_t i = 0; i < editor.navigation.Items().Size(); ++i) {
            auto item = editor.navigation.Items().GetAt(i).as<Controls::ListBoxItem>();
            bool selected = int(i) == editor.navigation.SelectedIndex();
            auto weight = selected ? winrt::Windows::UI::Text::FontWeights::SemiBold() :
                                     winrt::Windows::UI::Text::FontWeights::Normal();
            if (item.FontWeight().Weight != weight.Weight) {
                item.FontWeight(weight);
                item.Content().as<Controls::Panel>().Children().GetAt(1)
                    .as<Controls::TextBlock>().FontWeight(weight);
            }
            styleItem(item, selected, glassControls);
        }
        for (size_t i = 0; i < editor.controls.size(); ++i) {
            if (kSettingFields[i].kind != SettingKind::Segmented) continue;
            auto list = editor.controls[i].input.as<Controls::ListBox>();
            for (uint32_t j = 0; j < list.Items().Size(); ++j)
                styleItem(list.Items().GetAt(j).as<Controls::ListBoxItem>(), int(j) == list.SelectedIndex(),
                          glassControls && list.IsEnabled());
        }
        auto pageShown = [&](int p) {
            return p >= 0 && p < int(editor.pages.size()) && editor.pages[p] &&
                   editor.pages[p].Visibility() == Visibility::Visible;
        };
        for (size_t i = 0; i < editor.controls.size(); ++i) {
            auto& control = editor.controls[i];
            if (kSettingFields[i].kind != SettingKind::Choice || !pageShown(kSettingFields[i].page)) continue;
            if (!control.dropDown)
                control.dropDown = Child(Child(control.input, L"LayoutRoot", false), L"Popup", false)
                    .try_as<Controls::Primitives::Popup>();
            if (control.dropDown && !control.dropDown.ShouldConstrainToRootBounds() && !control.dropDown.IsOpen())
                try { control.dropDown.ShouldConstrainToRootBounds(true); } catch (...) {}
        }
        RECT shapeBounds{};
        if (GetClientRect(editor.window, &shapeBounds) && shapeBounds.right > 0 && shapeBounds.bottom > 0)
            UpdateEditorWindowShape(editor, shapeBounds.right, shapeBounds.bottom,
                IsZoomed(editor.window) || contrast ? 0 : kEditorWindowRadius * editor.dpi / 96.0f);
        if (editor.header && editor.header.ActualWidth() > 0) {
            float scale = editor.dpi / 96.0f;
            auto header = editor.header.TransformToVisual(editor.content).TransformPoint({0,0});
            editor.headerBounds = {LONG(header.X*scale), LONG(header.Y*scale),
                LONG((header.X + editor.header.ActualWidth())*scale),
                LONG((header.Y + editor.header.ActualHeight())*scale)};
        }
        if (!glass || !editor.root ||
            !IsWindowVisible(editor.window) || IsIconic(editor.window)) {
            CloseEditorSurface(editor);
            return;
        }
        // WinRT capture activation cannot run inside a cross-thread SendMessage.
        // The posted theme refresh runs after that synchronous caller returns.
        if (!editor.backgroundRenderer && InSendMessage()) {
            PostMessageW(editor.window, kEditorThemeMessage, 0, 0);
            return;
        }
        RECT rect = shapeBounds;
        if (rect.right <= 0 || rect.bottom <= 0) return;
        UINT width = rect.right, height = rect.bottom;
        POINT origin{};
        if (!ClientToScreen(editor.window, &origin)) winrt::throw_last_error();
        OffsetRect(&rect, origin.x, origin.y);
        float scale = GetDpiForWindow(editor.window) / 96.0f;
        float dipWidth = width / scale, dipHeight = height / scale;
        editor.bodySurface.SourceSize({dipWidth,dipHeight});
        editor.bodySample.Size({float(width),float(height)});
        editor.bodyBackdrop.Size({dipWidth,dipHeight});
        // A host-backdrop brush becomes a stale snapshot through a captured
        // VisualSurface. Feed live window pixels underneath native Acrylic
        // instead; its material and the glass panels retain their own pass.
        stage = L"desktop";
        bool desktopCreated = !editor.desktopRenderer;
        if (desktopCreated) {
            auto renderer = std::make_shared<LiquidRenderer>();
            if (!renderer->Initialize(editor.bodyBackdrop.Compositor(), editor.window,
                                      width, height, nullptr, false))
                throw winrt::hresult_error(E_FAIL, L"Settings backdrop unavailable");
            editor.desktopRenderer = std::move(renderer);
        }
        LiquidRenderer::LensConstants desktop{};
        desktop.bodyMode = float(LiquidRenderer::BodyMode::Native);
        desktop.center[0] = desktop.halfSize[0] = width / 2.0f;
        desktop.center[1] = desktop.halfSize[1] = height / 2.0f;
        if (!editor.desktopRenderer->UpdateGeometry(rect, width, height, desktop))
            throw winrt::hresult_error(E_FAIL, L"Settings backdrop device unavailable");
        editor.bodyBackdrop.Brush(editor.desktopRenderer->pixels.Brush());
        if (!InSendMessage() && (desktopCreated || !EqualRect(&editor.editorDesktopRect, &rect))) {
            editor.editorDesktopRect = rect;
            RefreshEditorBackdropSources(editor);
        }
        stage = L"glass";
        if (!editor.backgroundRenderer) {
            auto visual = Hosting::ElementCompositionPreview::GetElementVisual(editor.liquidBackground);
            auto compositor = visual.Compositor();
            auto renderer = std::make_shared<LiquidRenderer>();
            if (!renderer->Initialize(compositor, editor.window, width, height,nullptr,false))
                throw winrt::hresult_error(E_FAIL, L"Settings glass unavailable");
            auto geometry = compositor.CreateRoundedRectangleGeometry();
            geometry.CornerRadius({0,0});
            visual.Clip(compositor.CreateGeometricClip(geometry));
            renderer->FollowDock(geometry, false);
            editor.backgroundGeometry = geometry;
            editor.backgroundRenderer = renderer;
            editor.glassPointer = std::make_unique<GlassPointerBinding>(editor.content, editor.content, renderer);
            Hosting::ElementCompositionPreview::SetElementChildVisual(editor.liquidBackground, renderer->visualRoot);
        }
        editor.backgroundGeometry.Size({dipWidth, dipHeight});
        float windowRadius = IsZoomed(editor.window) ? 0.0f : kEditorWindowRadius;
        LiquidRenderer::LensConstants lens{};
        lens.center[0] = lens.halfSize[0] = width / 2.0f;
        lens.center[1] = lens.halfSize[1] = height / 2.0f;
        lens.radius = windowRadius * scale;
        auto const& ui = editor.savedValues;
        lens.bodyMode = float(LiquidRenderer::BodyMode::Acrylic);
        lens.optics = ReadUiLiquidSettings(ui, scale);
        ResolveBodyTintTheme(lens.optics, dark);
        ApplyBorder(lens, ReadBorder(ui, L"ui.bodyBorder"), scale);
        std::fill_n(lens.bodyMaterialTint, 3, kBodyFill[dark].R / 255.0f);
        lens.lensRefraction = lens.optics.refraction;
        lens.lensBlend = LocalClamped(ui, L"ui.panelOpacity") / 100.0f;
        lens.alertTintOpacity = 1;
        using Rect = winrt::Windows::Foundation::Rect;
        size_t lensCap = kMaxButtonLenses - 2;
        auto boundsOf = [&](FrameworkElement const& element) {
            return element.TransformToVisual(editor.content).TransformBounds(
                {0, 0, float(element.ActualWidth()), float(element.ActualHeight())});
        };
        auto padding = editor.scroll.Padding();
        auto viewport = boundsOf(editor.scroll);
        viewport = {viewport.X + float(padding.Left), viewport.Y + float(padding.Top),
                    viewport.Width - float(padding.Left + padding.Right),
                    viewport.Height - float(padding.Top + padding.Bottom)};
        auto content = boundsOf(editor.contentLayer);
        editor.layerOrigin = {content.X, content.Y};
        float rowsTop = viewport.Y - content.Y - viewport.Height / 2, rowsBottom = rowsTop + 2 * viewport.Height;
        auto layer = lens;
        layer.outputOffset[0] = content.X * scale;
        layer.outputOffset[1] = content.Y * scale;
        auto addRect = [&](Rect bounds, CornerRadius radius, float kind, Color tint = Color{}, bool scrolled = false,
                           float fadeY = 0, float fadeZ = 0, float fadeW = 0) -> bool {
            auto& target = scrolled ? layer : lens;
            Rect clip{0, 0, dipWidth, dipHeight};
            if (scrolled) {
                bounds = {bounds.X - content.X, bounds.Y - content.Y, bounds.Width, bounds.Height};
                clip = {0, 0, content.Width, content.Height};
                if (bounds.Y > rowsBottom || bounds.Y + bounds.Height < rowsTop) return false;
            }
            if (bounds.Width <= 0 || bounds.Height <= 0 || target.lensCount >= (scrolled ? kMaxButtonLenses : lensCap))
                return false;
            float left = std::max(bounds.X, clip.X);
            float top = std::max(bounds.Y, clip.Y);
            float right = std::min(bounds.X + bounds.Width, clip.X + clip.Width);
            float bottom = std::min(bounds.Y + bounds.Height, clip.Y + clip.Height);
            if (right <= left || bottom <= top) return false;
            auto index = StoreLens(target,
                                   {(bounds.X + bounds.Width / 2) * scale, (bounds.Y + bounds.Height / 2) * scale,
                                    bounds.Width * scale / 2, bounds.Height * scale / 2},
                                   {(left + right) * scale / 2, (top + bottom) * scale / 2, (right - left) * scale / 2,
                                    (bottom - top) * scale / 2},
                                   {float(radius.TopLeft) * scale, float(radius.TopRight) * scale,
                                    float(radius.BottomRight) * scale, float(radius.BottomLeft) * scale},
                                   {1, 0, 0, kind},
                                   {tint.R / 255.0f, tint.G / 255.0f, tint.B / 255.0f, tint.A / 255.0f}, 0);
            target.lensFades[index][1] = fadeY;
            target.lensFades[index][2] = fadeZ;
            target.lensFades[index][3] = fadeW;
            return true;
        };
        auto addLayer = [&](FrameworkElement const& element, CornerRadius radius, float kind,
                            Color tint = Color{}, bool scrolled = false) {
            if (element) addRect(boundsOf(element), radius, kind, tint, scrolled);
        };
        auto motionOf = [](std::vector<GlassTargetMotion> const& list, FrameworkElement const& element) {
            for (auto const& entry : list)
                if (entry.element == element) return entry.motion.Eased();
            return 0.0f;
        };
        auto pressOf = [&](FrameworkElement const& element) { return motionOf(editor.presses, element); };
        auto focusOf = [&](FrameworkElement const& element) { return motionOf(editor.focuses, element); };
        auto blend = [](Color from, Color to, float t) {
            auto mix = [t](BYTE a, BYTE b) { return BYTE(std::lround(std::lerp(float(a), float(b), t))); };
            return Color{mix(from.A, to.A), mix(from.R, to.R), mix(from.G, to.G), mix(from.B, to.B)};
        };
        BOOL animate = TRUE;
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animate, 0);
        auto setScale = [&](FrameworkElement const& element, float factor) {
            auto transform = element.ReadLocalValue(UIElement::RenderTransformProperty()).try_as<Media::ScaleTransform>();
            if (std::abs(factor - 1.0f) > 1e-4f) {
                if (!transform) {
                    transform = Media::ScaleTransform();
                    element.RenderTransformOrigin({.5, .5});
                    element.RenderTransform(transform);
                }
                transform.ScaleX(factor);
                transform.ScaleY(factor);
            } else if (transform) {
                transform.ScaleX(1.0);
                transform.ScaleY(1.0);
            }
        };
        auto grow = [&](FrameworkElement const& element, float growth) {
            float press = pressOf(element), shape = animate ? press : 0;
            setScale(element, 1 + growth * shape);
            return press;
        };
        auto overlay = [&](FrameworkElement const& element, float press) {
            return std::lerp(element == editor.hovered ? float(hover.A) : 0.0f, float(pressed.A), press);
        };
        auto stateTint = [&](FrameworkElement const& element, Color tint, float press) {
            return blend(tint, {255, neutral, neutral, neutral}, overlay(element, press) / 255);
        };
        for (size_t i = 0; glassControls && i < editor.controls.size(); ++i)
            if (kSettingFields[i].kind == SettingKind::Choice && pageShown(kSettingFields[i].page) &&
                editor.controls[i].input.as<Controls::ComboBox>().IsDropDownOpen())
                if (auto card = dropDownOf(editor.controls[i])) {
                    try {
                        if (card.Background() != editor.bodyMaterial.Background()) {
                            card.Background(editor.bodyMaterial.Background());
                            card.BorderBrush(solid(Color{}));
                            card.CornerRadius({8, 8, 8, 8});
                            card.RequestedTheme(editor.content.RequestedTheme());
                        }
                        addLayer(card, card.CornerRadius(), 2, neutralTint);
                        addLayer(card, card.CornerRadius(), 2, neutralTint, true);
                    } catch (...) {}
                }
        for (size_t i = 0; i < editor.captionButtons.size(); ++i)
            if (editor.captionStates[i])
                addLayer(editor.captionButtons[i], editor.captionButtons[i].CornerRadius(), 2, EditorCaptionTint(editor, i));
        auto findPart = [](auto&& self, DependencyObject const& parent, PCWSTR name) -> FrameworkElement {
            int count = Media::VisualTreeHelper::GetChildrenCount(parent);
            for (int i = 0; i < count; ++i) {
                auto child = Media::VisualTreeHelper::GetChild(parent, i);
                if (auto element = child.try_as<FrameworkElement>(); element && element.Name() == name) return element;
                if (auto found = self(self, child, name)) return found;
            }
            return nullptr;
        };
        auto addButton = [&](Controls::Control const& button, Color tint, bool scrolled = false, float growth = .15f) {
            if (glassControls && button && button.Visibility() == Visibility::Visible && button.IsEnabled()) {
                float capped = std::min(growth, 20.0f / std::max(float(button.ActualWidth()), 1.0f));
                float press = grow(button, capped);
                addRect(boundsOf(button), button.CornerRadius(), 2, stateTint(button, tint, press), scrolled, press);
            }
        };
        auto addInputGlass = [&](FrameworkElement const& host, CornerRadius corner, bool scrolled, float focusLift) {
            if (!glassControls || !host || host.Visibility() != Visibility::Visible) return;
            float press = pressOf(host), focus = focusOf(host);
            float s = animate ? (1.0f + focusLift * focus) * (1.0f - 0.015f * press) : 1.0f;
            setScale(host, s);
            float baseAlpha = host == editor.hovered ? 0.10f : 0.05f;
            float bgAlpha = std::max(std::lerp(baseAlpha, 0.20f, focus), std::lerp(baseAlpha, 0.30f, press));
            addRect(boundsOf(host), corner, 5, Color{BYTE(std::lround(bgAlpha * 255)), 255, 255, 255}, scrolled, press);
        };
        auto addSelector = [&](Controls::ListBox const& list, Rect const& from, Rect& card,
                               GlassMotion const& slide, bool scrolled) {
            int index = list.SelectedIndex();
            if (index < 0) return;
            auto items = list.Items();
            auto origin = boundsOf(list);
            auto selected = items.GetAt(index).as<Controls::ListBoxItem>();
            auto itemGrowth = [](FrameworkElement const& item) {
                return std::min(.08f, 14.0f / std::max(float(item.ActualWidth()), 1.0f));
            };
            float press = grow(selected, itemGrowth(selected));
            auto to = boundsOf(selected);
            float t = slide.Eased();
            card = {std::lerp(from.X, to.X - origin.X, t), std::lerp(from.Y, to.Y - origin.Y, t),
                    std::lerp(from.Width, to.Width, t), std::lerp(from.Height, to.Height, t)};
            float dx = (to.X - origin.X + to.Width / 2) - (from.X + from.Width / 2);
            float dy = (to.Y - origin.Y + to.Height / 2) - (from.Y + from.Height / 2);
            float travel = std::hypot(dx, dy);
            float v = (animate && travel > 1.0f) ? slide.Velocity() : 0.0f;
            float mag = std::min(1.0f, travel / std::max(std::min(card.Width, card.Height) * 2.0f, 32.0f));
            float vx = travel > 1.0f ? (dx / travel) * v * mag : 0.0f;
            float vy = travel > 1.0f ? (dy / travel) * v * mag : 0.0f;
            addRect({origin.X + card.X, origin.Y + card.Y, card.Width, card.Height}, selected.CornerRadius(), 2,
                    stateTint(selected, navTint, press), scrolled, press, vx, vy);
            for (uint32_t i = 0; i < items.Size(); ++i)
                if (auto item = items.GetAt(i).as<Controls::ListBoxItem>(); int(i) != index) {
                    float itemPress = grow(item, itemGrowth(item));
                    if (float alpha = overlay(item, itemPress); alpha > 0)
                        addRect(boundsOf(item), item.CornerRadius(), 2,
                                Color{BYTE(std::lround(alpha)), neutral, neutral, neutral}, scrolled, itemPress);
                }
        };
        stage = L"lenses";
        if (glassControls) {
            addSelector(editor.navigation, editor.navFrom, editor.navCard, editor.navSlide, false);
            if (editor.searchHost) addInputGlass(editor.searchHost, editor.searchHost.CornerRadius(), false, .015f);
        }
        addButton(editor.save, accentTint);
        addButton(editor.reload, neutralTint);
        addButton(editor.openFile, neutralTint);
        if (pageShown(1)) addButton(editor.enableLiquid, neutralTint, true);
        for (auto const& section : editor.sections)
            if (pageShown(section.page) && section.header.Visibility() == Visibility::Visible)
                addButton(section.header, neutralTint, true);
        if (pageShown(2) && (!editor.trayAppsSection || editor.trayAppsSection.Visibility() == Visibility::Visible))
            for (auto const& row : editor.trayRows)
                for (auto const& button : {row.choose, row.reset}) addButton(button, neutralTint, true);
        auto shown = [&](size_t i) {
            auto const& control = editor.controls[i];
            if (!pageShown(kSettingFields[i].page) || control.card.Visibility() != Visibility::Visible) return false;
            if (!control.disclosure) return true;
            if (control.disclosure.Visibility() != Visibility::Visible) return false;
            return control.disclosureBody && control.disclosureBody.Visibility() == Visibility::Visible;
        };
        for (size_t i = 0; i < editor.controls.size(); ++i) {
            auto kind = kSettingFields[i].kind;
            if (kind == SettingKind::Toggle || kind == SettingKind::Segmented || !shown(i)) continue;
            if (kind == SettingKind::Number || kind == SettingKind::Color) {
                if (editor.controls[i].input.IsEnabled())
                    addInputGlass(editor.controls[i].input, editor.controls[i].input.CornerRadius(), true, .02f);
            } else {
                addButton(editor.controls[i].input, neutralTint, true, .08f);
            }
        }
        for (size_t i = 0; glassControls && i < editor.controls.size(); ++i) {
            auto& control = editor.controls[i];
            if (kSettingFields[i].kind != SettingKind::Segmented || !shown(i) || !control.input.IsEnabled()) continue;
            auto list = control.input.as<Controls::ListBox>();
            addSelector(list, control.segmentFrom, control.segmentCard, control.knob, true);
            addLayer(list, list.CornerRadius(), 2, neutralTint, true);
        }
        for (size_t i = 0; i < editor.controls.size(); ++i) {
            auto& control = editor.controls[i];
            auto toggle = control.input.try_as<Controls::ToggleSwitch>();
            Controls::Control target = toggle ? Controls::Control(toggle) : control.slider;
            if (!target) continue;
            bool glassy = glassControls && shown(i) && target.IsEnabled();
            if (glassy && !control.lensPart) {
                control.lensPart = findPart(findPart, target, toggle ? L"SwitchKnobBounds" : L"HorizontalThumb");
                if (toggle) {
                    control.offPill = findPart(findPart, target, L"OuterBorder");
                    control.knobPart = findPart(findPart, target, L"SwitchKnob");
                } else {
                    control.trackPart = findPart(findPart, target, L"HorizontalTrackRect");
                    control.fillPart = findPart(findPart, target, L"HorizontalDecreaseRect");
                }
            }
            glassy &= control.lensPart && (!toggle || (control.offPill && control.knobPart)) &&
                      layer.lensCount + 2 <= kMaxButtonLenses;
            Rect part{};
            if (glassy) {
                part = boundsOf(control.lensPart);
                glassy &= part.Width > 0 && part.Height > 0;
            }
            if (!glassy) {
                showNative(control, true);
                continue;
            }
            float radius = part.Height / 2, press = pressOf(target), shape = animate ? press : 0;
            BYTE knobAlpha = BYTE(std::lround(std::lerp(255.0f, 25.0f, press)));
            bool drawn = false;
            if (!toggle) {
                auto trackBounds = control.trackPart ? boundsOf(control.trackPart) : boundsOf(target);
                float restH = part.Height * 0.85f;
                float h = std::lerp(1.0f, 1.667f, shape) * restH, w = 1.5f * h;
                float cx = part.X + part.Width / 2, cy = part.Y + part.Height / 2;
                float trackH = std::max(trackBounds.Height, 6.0f);
                Rect trackRect{trackBounds.X, cy - trackH / 2, trackBounds.Width, trackH};
                float fill = trackRect.Width > 0 ? std::clamp((cx - trackRect.X) / trackRect.Width, 0.0f, 1.0f) : 0.0f;
                if (editor.rtl) fill = 1.0f - fill;
                if (addRect({cx - w / 2, cy - h / 2, w, h}, {h / 2, h / 2, h / 2, h / 2}, 4,
                            {knobAlpha, 255, 255, 255}, true, press)) {
                    addRect(trackRect, {trackH / 2, trackH / 2, trackH / 2, trackH / 2}, 7,
                            tinted(235), true, fill, editor.rtl ? 1.0f : 0.0f);
                    drawn = true;
                }
            } else {
                float on = control.knob.Eased();
                float restH = part.Height * 0.76f, restW = restH * 1.45f, inset = (part.Height - restH) / 2;
                float h = std::lerp(1.0f, 1.55f, shape) * restH, w = h * 1.45f;
                float travel = std::max(0.0f, part.Width - 2 * inset - restW);
                float cx = editor.rtl ? (part.X + part.Width - inset - restW / 2 - on * travel)
                                      : (part.X + inset + restW / 2 + on * travel);
                float cy = part.Y + part.Height / 2;
                Color offTrack{119, 148, 148, 159};
                float vx = animate ? (editor.rtl ? -control.knob.Velocity() : control.knob.Velocity()) * 0.85f : 0.0f;
                if (addRect({cx - w / 2, cy - h / 2, w, h}, {h / 2, h / 2, h / 2, h / 2}, 3,
                            {knobAlpha, 255, 255, 255}, true, press, vx, 0.0f)) {
                    addRect(part, {radius, radius, radius, radius}, 6, blend(offTrack, tinted(238), on), true);
                    drawn = true;
                }
            }
            showNative(control, !drawn);
        }
        lensCap = kMaxButtonLenses;
        addLayer(editor.sidebar, editor.sidebar.CornerRadius(), 1);
        addLayer(editor.inspector, editor.inspector.CornerRadius(), 1);
        stage = L"layer";
        if (glassControls) {
            UINT layerW = std::clamp<UINT>(UINT(std::ceil(content.Width * scale)), 1, D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION);
            UINT layerH = std::clamp<UINT>(UINT(std::ceil(content.Height * scale)), 1, D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION);
            float layerTop = std::clamp(rowsTop * scale, 0.0f, float(layerH));
            float layerBottom = std::clamp(rowsBottom * scale, layerTop, float(layerH));
            auto plates = editor.backgroundRenderer->UpdateLayer(layerW, layerH, layerTop, layerBottom, layer);
            if (!plates) throw winrt::hresult_error(E_FAIL, L"Settings glass device unavailable");
            plates.Scale({1 / scale, 1 / scale, 1});
            if (Hosting::ElementCompositionPreview::GetElementChildVisual(editor.contentLayer) != plates)
                Hosting::ElementCompositionPreview::SetElementChildVisual(editor.contentLayer, plates);
        }
        stage = L"geometry";
        if (!editor.backgroundRenderer->UpdateGeometry(rect, width, height, lens))
            throw winrt::hresult_error(E_FAIL, L"Settings glass device unavailable");
        if (!InSendMessage())
            editor.backgroundRenderer->SetBodyVisual(editor.bodySample);
        editor.liquidBackground.Visibility(Visibility::Visible);
        UpdateEditorCaption(editor);
    } catch (...) {
        Wh_Log(L"[UWSET] window material failed stage=%ls hr=%08X", stage, winrt::to_hresult().value);
        editor.surfaceAppearance = -1;
        try { CloseEditorSurface(editor); } catch (...) {}
        // ponytail: stays set for this window, so a transient device loss keeps solid
        // controls until the editor reopens. Clearing it on success could oscillate.
        if (!editor.glassFailed) {
            editor.glassFailed = true;
            PostMessageW(editor.window, kEditorThemeMessage, 0, 0);
        }
    }
}

void CreateEditorPreview(SettingsEditor& editor) {
    auto& preview = editor.preview;
    auto find = [&](PCWSTR name) { return editor.content.FindName(name); };
    preview.canvas = find(L"PreviewCanvas").as<Controls::Canvas>();
    preview.backdrop = find(L"PreviewBackdrop").as<Controls::Image>();
    preview.material = find(L"PreviewMaterial").as<Controls::Border>();
    preview.liquidHost = find(L"PreviewLiquid").as<Controls::Grid>();
    preview.caption = find(L"PreviewCaption").as<Controls::TextBlock>();
    preview.measurement = find(L"PreviewMeasurement").as<Controls::TextBlock>();
    preview.refresh = find(L"PreviewRefresh").as<Controls::HyperlinkButton>();
    preview.refreshClick = preview.refresh.Click(winrt::auto_revoke,
        [window = editor.window](auto const&, auto const&) {
            SendMessageW(window, WM_COMMAND, kEditorRefreshPreview, 0);
        });
    BuildPreviewBackdrop(preview);
    for (int i = 0; i < 5; ++i) {
        Controls::Border button;
        button.Width(44);
        Controls::Canvas::SetLeft(button, 64 + i * 52);
        preview.canvas.Children().Append(button);
        preview.buttons.push_back(button);
    }
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::check_hresult(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        __uuidof(IWICImagingFactory), factory.put_void()));
    wchar_t system[MAX_PATH]{}, windows[MAX_PATH]{};
    if (!GetSystemDirectoryW(system, ARRAYSIZE(system)) || !GetWindowsDirectoryW(windows, ARRAYSIZE(windows)))
        winrt::throw_last_error();
    std::wstring paths[]{std::wstring(windows) + L"\\explorer.exe", std::wstring(system) + L"\\notepad.exe",
                         std::wstring(system) + L"\\Taskmgr.exe", std::wstring(system) + L"\\control.exe"};
    constexpr PCWSTR names[]{L"File Explorer", L"Notepad", L"Task Manager", L"Control Panel"};
    for (size_t i = 0; i < std::size(paths); ++i) {
        Controls::Image image;
        image.Source(PreviewAppIcon(factory.get(), paths[i].c_str()));
        image.Stretch(Media::Stretch::Uniform);
        Automation::AutomationProperties::SetName(image, names[i]);
        Automation::AutomationProperties::SetAccessibilityView(image, Automation::Peers::AccessibilityView::Raw);
        preview.canvas.Children().Append(image);
        preview.appIcons.push_back(image);
    }
    constexpr PCWSTR glyphs[]{L"\xE753", L"\xE767", L"\xE701"};
    constexpr winrt::Windows::UI::Color colors[]{
        {255, 60, 200, 250},
        {255, 255, 255, 255}, {255, 255, 255, 255}};
    preview.trayHighlight=Controls::Border();
    preview.canvas.Children().Append(preview.trayHighlight);
    for (size_t i = 0; i < std::size(glyphs); ++i) {
        Controls::FontIcon icon;
        icon.Glyph(glyphs[i]);
        icon.FontSize(15);
        icon.IsTextScaleFactorEnabled(false);
        icon.Width(28);
        icon.Height(40);
        icon.Foreground(Media::SolidColorBrush(colors[i]));
        preview.canvas.Children().Append(icon);
        preview.icons.push_back(icon);
    }
    preview.startIcon = Markup::XamlReader::Load(LR"XAML(
<Path xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
      Width="22" Height="22" Fill="#3AB7FF" Stretch="Fill"
      Data="M0,0 H10 V10 H0 Z M12,0 H22 V10 H12 Z M0,12 H10 V22 H0 Z M12,12 H22 V22 H12 Z"/>
)XAML").as<Shapes::Path>();
    Controls::Canvas::SetLeft(preview.startIcon, 75);
    preview.canvas.Children().Append(preview.startIcon);
    preview.clock = Controls::TextBlock();
    preview.clock.Text(L"10:24 AM\nSat, 26 Sep");
    preview.clock.FontSize(11);
    preview.clock.IsTextScaleFactorEnabled(false);
    preview.clock.TextAlignment(TextAlignment::Right);
    preview.clock.Width(126);
    Controls::Canvas::SetLeft(preview.clock, 446);
    preview.canvas.Children().Append(preview.clock);
}

constexpr double kPreviewSpacing = 8, kPreviewTray = 240;

void FitPreviewCanvas(SettingsEditor& editor, double reach, double gap) {
    auto& preview = editor.preview;
    preview.margin = std::max(48.0, std::ceil(reach));
    preview.gap = gap;
    double step = std::max(44.0, preview.metrics.iconWidth + 16) + kPreviewSpacing;
    int width = static_cast<int>(std::ceil(5 * step + 2 * kDockPadding + gap + kPreviewTray + 2 * preview.margin));
    int height = static_cast<int>(std::ceil(std::max(editor.compactLayout?140.0:420.0, preview.metrics.dockHeight + 48)));
    if (preview.width != width || preview.height != height) {
        CloseEditorPreview(editor);
        preview.width = width;
        preview.height = height;
        preview.unavailable = false;
        BuildPreviewBackdrop(preview);
    }
}

void ApplyPreviewMetrics(SettingsEditor& editor, TaskbarPreviewMetrics const& metrics) {
    auto& preview = editor.preview;
    preview.metrics = metrics;
    FitPreviewCanvas(editor, preview.margin, preview.gap);
    auto number = [](double value) {
        wchar_t text[32]{};
        swprintf(text, ARRAYSIZE(text), std::abs(value - std::round(value)) < 0.05 ? L"%.0f" : L"%.1f", value);
        return std::wstring(text);
    };
    double scale = metrics.dpi / 96.0;
    std::wstring label = L"Taskbar: " + (metrics.frameMeasured
        ? number(metrics.frameHeight * scale) + L" px (" + number(metrics.frameHeight) + L" DIP)"
        : L"48 DIP (estimate)");
    label += L"  ·  Icon boxes: ";
    if (!metrics.iconMeasured) {
        label += L"24 DIP (estimate)";
    } else if (metrics.iconMax - metrics.iconMin > 0.1) {
        label += number(metrics.iconMin * scale) + L"–" + number(metrics.iconMax * scale) +
                 L" px (" + number(metrics.iconMin) + L"–" + number(metrics.iconMax) + L" DIP)";
    } else if (std::abs(metrics.iconWidth - metrics.iconHeight) > 0.1) {
        label += number(metrics.iconWidth * scale) + L"×" + number(metrics.iconHeight * scale) +
                 L" px (" + number(metrics.iconWidth) + L"×" + number(metrics.iconHeight) + L" DIP)";
    } else {
        label += number(metrics.iconHeight * scale) + L" px (" + number(metrics.iconHeight) + L" DIP)";
    }
    if (metrics.frameMeasured) label += L"  ·  " + number(scale * 100) + L"%";
    preview.measurement.Text(label);
    UpdateSliderMaxima(editor, editor.savedValues, EditorPageValues(editor, 0));
    UpdateEditorPreview(editor);
}

void UpdateSliderMaxima(SettingsEditor& editor, settingsjson::JsonObject const& saved,
                        settingsjson::JsonObject const& page) {
    double band = editor.preview.metrics.dockHeight;
    std::pair<size_t, double> const rows[]{
        {FieldIndex(L"trayReduction"), std::floor(band - kMinTrayBand)},
        {FieldIndex(L"cornerRadius"), std::floor((band - TrayDrop(ReadDockStyle(page), band)) / 2)}};
    EditorSyncGuard guard(editor);
    for (auto [row, fit] : rows) {
        auto const& field = kSettingFields[row];
        editor.controls[row].slider.Maximum(std::clamp(std::max<double>(LocalInt(saved, field.key), fit),
                                                       double(field.minimum), double(field.maximum)));
    }
}

winrt::Windows::UI::Color PreviewHighlightColor(bool dark,bool highContrast) {
    if(highContrast) {
        auto color=GetSysColor(COLOR_HIGHLIGHT);
        return {255,GetRValue(color),GetGValue(color),GetBValue(color)};
    }
    return dark?winrt::Windows::UI::Color{32,255,255,255}:winrt::Windows::UI::Color{24,0,0,0};
}

Media::LinearGradientBrush PreviewRimBrush(std::array<winrt::Windows::UI::Color,2> const& colors) {
    Media::LinearGradientBrush rim;rim.StartPoint({0,0});rim.EndPoint({0,1});
    for(size_t stop=0;stop<2;++stop) {
        Media::GradientStop value;value.Offset(double(stop));value.Color(colors[stop]);
        rim.GradientStops().Append(value);
    }
    return rim;
}

void ApplyPreviewButtonAppearance(SettingsEditor& editor) {
    if(!editor.valid) return;
    auto& preview=editor.preview;
    bool contrast=HighContrastActive();
    bool dark=editor.content.RequestedTheme()==ElementTheme::Dark;
    bool elevated=!contrast && editor.controls[FieldIndex(L"button.elevation")].input.as<Controls::ToggleSwitch>().IsOn();
    auto theme=contrast?DockTheme::Native:
        static_cast<DockTheme>(editor.controls[FieldIndex(L"theme")].input.as<Controls::ComboBox>().SelectedIndex());
    bool lensed=theme==DockTheme::Liquid && preview.renderer && !preview.unavailable &&
        editor.controls[FieldIndex(L"button.highlight")].input.as<Controls::ToggleSwitch>().IsOn();
    auto colors=elevated?std::array{kElevationBorder[dark][0],kElevationBorder[dark][1]}:ButtonRimColors(dark);
    if(contrast) {
        auto color=GetSysColor(COLOR_HIGHLIGHTTEXT);
        colors.fill({255,GetRValue(color),GetGValue(color),GetBValue(color)});
    }
    for(size_t i=0;i<preview.buttons.size();++i) {
        auto button=preview.buttons[i];
        bool attention=i==3,visible=i==1 || attention,covered=lensed && i==1;
        if(button.Opacity()!=(visible?1.0:0.0)) button.Opacity(visible?1:0);
        auto color=covered?winrt::Windows::UI::Color{0,255,255,255}:attention && !contrast?kButtonAttentionTint:
            elevated?ElevationFill(dark,{.hovered=true}):PreviewHighlightColor(dark,contrast);
        auto brush=button.Background().try_as<Media::SolidColorBrush>();
        if(!brush || brush.Color()!=color) button.Background(Media::SolidColorBrush(color));
        Thickness thickness=covered?Thickness{}:Thickness{1,1,1,1};
        if(button.BorderThickness()!=thickness) button.BorderThickness(thickness);
        auto rim=button.BorderBrush().try_as<Media::LinearGradientBrush>();
        if(!rim || rim.GradientStops().Size()!=2 ||
           rim.GradientStops().GetAt(0).Color()!=colors[0] ||
           rim.GradientStops().GetAt(1).Color()!=colors[1])
            button.BorderBrush(PreviewRimBrush(colors));
    }
}

ShapeVisual GlassHighlights(CompositionGeometry const& outline, DockTheme theme, bool dark, DockBorder border);

void UpdateEditorPreview(SettingsEditor& editor) noexcept {
    auto& preview = editor.preview;
    if (!preview.canvas) return;
    try {
        if (!IsWindowVisible(editor.window) || IsIconic(editor.window)) {
            CloseEditorPreview(editor);
            return;
        }
        bool highContrast = HighContrastActive();
        if (!editor.valid) {
            if (highContrast) CloseEditorPreview(editor);
            return;
        }
        auto number = [&](size_t index) { return editor.controls[index].slider.Value(); };
        auto toggle = [&](size_t index) {
            return editor.controls[index].input.as<Controls::ToggleSwitch>().IsOn();
        };
        auto choice = [&](size_t index) {
            return editor.controls[index].input.as<Controls::Primitives::Selector>().SelectedIndex();
        };
        bool dark = editor.content.RequestedTheme() == ElementTheme::Dark;
        auto selectedTheme = highContrast ? DockTheme::Native : static_cast<DockTheme>(choice(FieldIndex(L"theme")));
        auto theme = selectedTheme;
        bool shadersReady = theme != DockTheme::Liquid || g_liquidShaders.Ready();
        if (theme == DockTheme::Liquid && !shadersReady) theme = DockTheme::Native;
        bool liquid = theme == DockTheme::Liquid;
        if (!liquid || preview.unavailable) CloseEditorPreview(editor);
        double dockHeight = preview.metrics.dockHeight;
        double buttonWidth = std::max(44.0, preview.metrics.iconWidth + 16);
        double step = buttonWidth + kPreviewSpacing, firstButton = kDockPadding + kPreviewSpacing;
        double trayWidth = kPreviewTray;
        auto pageValues = EditorPageValues(editor, 0);
        auto style = ReadDockStyle(pageValues);
        bool edge = style.shape != DockShape::Island;
        double radius = std::min(number(FieldIndex(L"cornerRadius")), dockHeight / 2);
        double buttonPadding = number(FieldIndex(L"buttonVerticalPadding"));
        double buttonCorner = number(FieldIndex(L"buttonCornerRadius"));
        double highlightPadding = number(FieldIndex(L"tray.highlightPadding"));
        double highlightRadius = number(FieldIndex(L"tray.highlightRadius"));
        double drop = TrayDrop(style, dockHeight);
        IconBox buttonIcon{0, (dockHeight - preview.metrics.iconHeight) / 2, (dockHeight + preview.metrics.iconHeight) / 2};
        double iconInset = (buttonWidth - preview.metrics.iconWidth) / 2;
        DockContent content{buttonPadding, std::min(buttonCorner, buttonWidth / 2), highlightPadding, highlightRadius,
                            IconBox{firstButton + iconInset, buttonIcon.top, buttonIcon.bottom},
                            IconBox{kDockPadding + trayWidth - (102 + preview.clock.Width()),
                                    (dockHeight + drop - 34) / 2, (dockHeight + drop + 34) / 2},
                            IconBox{kDockPadding + iconInset, buttonIcon.top, buttonIcon.bottom},
                            IconBox{kDockPadding, (dockHeight + drop - 16) / 2, (dockHeight + drop + 16) / 2}};
        double buttons = 5 * step;
        auto fit = FitDock(INFINITY, buttons, trayWidth, style, radius, dockHeight, content);
        auto outline = PlacedOutline(fit, style, trayWidth, radius, dockHeight, false, content);
        double dockWidth = kDockPadding + buttons + fit.gap + trayWidth + kDockPadding;
        bool clipped = OutlineKind(outline) != DrawnOutline::Kind::Hull;
        float flare = static_cast<float>(OutlineReach(outline, dockHeight));
        FitPreviewCanvas(editor, flare, fit.gap);
        double left = preview.margin, trayLeft = left + kDockPadding + buttons + fit.gap;
        double y = edge ? preview.height - dockHeight : (preview.height - dockHeight) / 2;
        auto buttonInsets=GetButtonInsets({0,0},dockHeight,buttonPadding);
        double padding=buttonInsets.top;
        double buttonHeight=float(dockHeight-buttonInsets.top-buttonInsets.bottom);
        Controls::Canvas::SetLeft(preview.material, left - flare);
        Controls::Canvas::SetTop(preview.material, y);
        preview.material.Height(dockHeight);
        preview.material.Width(dockWidth + 2 * flare);
        preview.material.CornerRadius(clipped ? CornerRadius{} : CornerRadius{radius, radius, radius, radius});
        for (size_t i = 0; i < preview.buttons.size(); ++i) {
            auto button = preview.buttons[i];
            button.Width(buttonWidth);
            Controls::Canvas::SetLeft(button, left + firstButton + i * step);
            button.Height(buttonHeight);
            button.CornerRadius({buttonCorner,buttonCorner,buttonCorner,buttonCorner});
            Controls::Canvas::SetTop(button, y + padding);
        }
        for (size_t i = 0; i < preview.appIcons.size(); ++i) {
            auto image = preview.appIcons[i];
            image.Width(preview.metrics.iconWidth);
            image.Height(preview.metrics.iconHeight);
            Controls::Canvas::SetLeft(image, left + firstButton + (i + 1) * step + (buttonWidth - preview.metrics.iconWidth) / 2);
            Controls::Canvas::SetTop(image, y + (dockHeight - preview.metrics.iconHeight) / 2);
        }
        constexpr double trayOffsets[]{0, 38, 66};
        auto trayInsets=GetButtonInsets(TrayInsets({0,0},false,drop),dockHeight,highlightPadding);
        preview.trayHighlight.Width(28);
        preview.trayHighlight.Height(dockHeight-trayInsets.top-trayInsets.bottom);
        preview.trayHighlight.CornerRadius({highlightRadius,highlightRadius,highlightRadius,highlightRadius});
        bool elevated=!highContrast && toggle(FieldIndex(L"button.elevation"));
        preview.trayHighlight.Background(Media::SolidColorBrush(
            elevated?ElevationFill(dark,{.hovered=true}):PreviewHighlightColor(dark,highContrast)));
        preview.trayHighlight.BorderThickness(elevated?Thickness{1,1,1,1}:Thickness{});
        if(elevated) preview.trayHighlight.BorderBrush(PreviewRimBrush({kElevationBorder[dark][0],kElevationBorder[dark][1]}));
        else preview.trayHighlight.BorderBrush(nullptr);
        Controls::Canvas::SetLeft(preview.trayHighlight,trayLeft+trayOffsets[1]);
        Controls::Canvas::SetTop(preview.trayHighlight,y+trayInsets.top);
        for (size_t i = 0; i < preview.icons.size(); ++i) {
            preview.icons[i].Height(dockHeight - drop);
            Controls::Canvas::SetLeft(preview.icons[i], trayLeft + trayOffsets[i]);
            Controls::Canvas::SetTop(preview.icons[i], y + drop);
        }
        preview.startIcon.Width(preview.metrics.iconWidth);
        preview.startIcon.Height(preview.metrics.iconHeight);
        Controls::Canvas::SetLeft(preview.startIcon, left + firstButton + (buttonWidth - preview.metrics.iconWidth) / 2);
        Controls::Canvas::SetTop(preview.startIcon, y + (dockHeight - preview.metrics.iconHeight) / 2);
        Controls::Canvas::SetLeft(preview.clock, trayLeft + 102);
        Controls::Canvas::SetTop(preview.clock, y + (dockHeight + drop - 34) / 2);
        auto border = highContrast ? DockBorder{} : ReadBorder(pageValues, L"dockBorder");

        if (liquid && !preview.unavailable) {
            if (!preview.renderer) {
                auto renderer = std::make_shared<LiquidRenderer>();
                auto compositor = Hosting::ElementCompositionPreview::GetElementVisual(
                    preview.liquidHost).Compositor();
                if (!renderer->Initialize(compositor, nullptr, preview.width, preview.height,editor.window))
                    throw winrt::hresult_error(E_FAIL);
                renderer->SetPreviewBackdrop(preview.pixels);
                Hosting::ElementCompositionPreview::SetElementChildVisual(
                    preview.liquidHost, renderer->visualRoot);
                preview.renderer = std::move(renderer);
                preview.glassPointer = std::make_unique<GlassPointerBinding>(preview.canvas, preview.canvas, preview.renderer);
            }
            auto previewOptics = ReadLiquidSettings(EditorPageValues(editor, 1));
            ResolveBodyTintTheme(previewOptics, dark);
            auto lens = DockLens(left, y, dockWidth, dockHeight, radius, outline, border, previewOptics, 1);
            if (toggle(FieldIndex(L"button.highlight"))) {
                auto sample = preview.buttons[1];
                float cx = float(Controls::Canvas::GetLeft(sample) + buttonWidth / 2), cy = float(y + padding + buttonHeight / 2);
                float corner = float(ButtonClipRadius(buttonWidth, buttonHeight, buttonCorner));
                auto index = StoreLens(lens, {-1e4f, -1e4f, 0, 0}, {cx, cy, float(buttonWidth / 2), float(buttonHeight / 2)},
                                       {corner, corner, corner, corner}, {-1.f, corner, corner, 0},
                                       {kButtonAttentionTint.R / 255.0f, kButtonAttentionTint.G / 255.0f,
                                        kButtonAttentionTint.B / 255.0f, 0}, 0.f);
                lens.lensFades[index][1] = 1;
                lens.lensFades[index][2] = dark ? 1.f : 0.f;
                lens.lensFades[index][3] = 1;
            }
            preview.renderer->SetHighlightTuning({float(number(FieldIndex(L"highlight.stiffness"))),
                                                  float(number(FieldIndex(L"highlight.damping"))),
                                                  float(number(FieldIndex(L"highlight.jumpWidths"))), 0});
            if (!preview.renderer->UpdateGeometry(
                    {0, 0, preview.width, preview.height}, preview.width, preview.height, lens))
                throw winrt::hresult_error(E_FAIL);
        }
        preview.liquidHost.Visibility(liquid && !preview.unavailable ? Visibility::Visible : Visibility::Collapsed);
        if (liquid)
            preview.material.Background(nullptr);
        else if (theme == DockTheme::Native)
            preview.material.Background(Media::SolidColorBrush([dark] { auto fill = kBodyFill[dark]; fill.A = 240; return fill; }()));
        else
            preview.material.Background(GlassMaterial(theme != DockTheme::Glass, dark));
        float borderWidth = (liquid && !preview.unavailable) || clipped ? 0 : border.width;
        preview.material.BorderBrush(Media::SolidColorBrush(border.color));
        preview.material.BorderThickness({borderWidth, borderWidth, borderWidth, borderWidth});
        auto materialVisual = Hosting::ElementCompositionPreview::GetElementVisual(preview.material);
        ShapeVisual materialLine{nullptr};
        if (clipped) {
            auto compositor = materialVisual.Compositor();
            bool replaced = SetOutline(preview.outline, compositor, outline,
                                       {flare, 0, flare + float(dockWidth), float(dockHeight)});
            if (replaced || !materialVisual.Clip())
                materialVisual.Clip(compositor.CreateGeometricClip(preview.outline.geometry));
            if (!liquid && border.width > 0)
                materialLine = GlassHighlights(preview.outline.geometry, DockTheme::Native, dark, border);
        } else {
            materialVisual.Clip(nullptr);
        }
        Hosting::ElementCompositionPreview::SetElementChildVisual(preview.material, materialLine);
        ApplyPreviewButtonAppearance(editor);

        auto mode = highContrast ? FontColorMode::Default : static_cast<FontColorMode>(choice(FieldIndex(L"fontColor")));
        auto foreground = [&](size_t index) {
            bool light = mode == FontColorMode::Light || (mode == FontColorMode::Default && dark);
            if (mode == FontColorMode::Adaptive) {
                light=preview.foregroundTones[index].ready?preview.foregroundTones[index].light:dark;
            } else {
                preview.foregroundTones[index].ready=false;
            }
            auto color=ForegroundColor(light);
            if(highContrast) {
                auto native=GetSysColor(COLOR_WINDOWTEXT);
                color={255,GetRValue(native),GetGValue(native),GetBValue(native)};
            }
            return Media::SolidColorBrush(color);
        };
        preview.clock.Foreground(foreground(0));
        auto appColor = editor.trayEnabled.IsOn() && toggle(FieldIndex(L"tray.grayscale")) ? GrayscalePixel(0xFF3CC8FAu)
                                                                                           : 0xFF3CC8FAu;
        preview.icons[0].Foreground(Media::SolidColorBrush(winrt::Windows::UI::Color{
            255, static_cast<BYTE>(appColor >> 16), static_cast<BYTE>(appColor >> 8), static_cast<BYTE>(appColor)}));
        preview.icons[1].Foreground(foreground(1));
        preview.icons[2].Foreground(foreground(2));
        ++preview.foregroundRevision;
        preview.foregroundDirty=mode==FontColorMode::Adaptive;
        auto shaderPhase = g_shaderProgress.load().phase;
        preview.caption.Text(
            selectedTheme == DockTheme::Liquid && !shadersReady && shaderPhase == ShaderCompilePhase::Compiling
                ? L"Compiling Liquid glass shaders\u2026"
                : (selectedTheme == DockTheme::Liquid && !shadersReady && shaderPhase == ShaderCompilePhase::Failed) ||
                  (liquid && preview.unavailable)
                    ? L"Liquid preview unavailable"
                    : L"Windows app samples");
    } catch (...) {
        Wh_Log(L"[UWSET] preview failed hr=%08X", winrt::to_hresult().value);
        preview.unavailable = true;
        CloseEditorPreview(editor);
        preview.caption.Text(L"Liquid preview unavailable");
    }
}

void CloseEditorPreview(SettingsEditor& editor) {
    auto& preview=editor.preview;
    ++preview.foregroundRevision;
    preview.foregroundDirty=false;
    if(preview.foregroundSample.valid()) {
        try { preview.foregroundSample.get(); } catch (...) {}
    }
    preview.glassPointer.reset();
    if (preview.renderer) {
        try {
            if (preview.liquidHost &&
                Hosting::ElementCompositionPreview::GetElementChildVisual(preview.liquidHost)==preview.renderer->visualRoot)
                Hosting::ElementCompositionPreview::SetElementChildVisual(preview.liquidHost,nullptr);
        } catch (...) {}
        preview.renderer->Stop();
        preview.renderer.reset();
    }
    if (preview.liquidHost) preview.liquidHost.Visibility(Visibility::Collapsed);
    ApplyPreviewButtonAppearance(editor);
    if(editor.valid && preview.material &&
       editor.controls[FieldIndex(L"theme")].input.as<Controls::ComboBox>().SelectedIndex()==int(DockTheme::Liquid))
        preview.material.Background(nullptr);
}

void PrepareLiquid(Root& root, Measurements const& measurements);

struct LiquidMotionBatch {
    CompositionScopedBatch batch{nullptr};
    winrt::event_token completed{};
};
[[clang::no_destroy]] std::vector<LiquidMotionBatch> g_liquidMotionBatches;
winrt::event_token g_liquidRenderingToken{};
bool g_liquidRenderingSubscribed{};
unsigned g_liquidFinalFrames{};

void SetLiquidMotionActive(bool active) noexcept {
    for (auto& root : g_roots)
        if (!root.retired && root.dock.liquid)
            root.dock.liquid->SetMotionActive(active);
}

void StopLiquidRendering() noexcept {
    if (!g_liquidRenderingSubscribed) return;
    try {
        Media::CompositionTarget::Rendering(g_liquidRenderingToken);
    } catch (...) {
        Wh_Log(L"[UWLIQUID] rendering unsubscribe failed hr=%08X",
               winrt::to_hresult().value);
    }
    g_liquidRenderingSubscribed = false;
}

void StopLiquidMotionTracking() noexcept {
    StopLiquidRendering();
    for (auto& motion : g_liquidMotionBatches) {
        try { motion.batch.Completed(motion.completed); }
        catch (...) {}
    }
    ReleaseVector(g_liquidMotionBatches);
    g_liquidFinalFrames = 0;
    SetLiquidMotionActive(false);
}

void OnLiquidRendering() noexcept {
    ActiveScope active;
    if (g_stopping || GetCurrentThreadId() != g_ownerThread || g_busy) return;
    BusyScope busy;
    bool needed = false;
    try {
        for (auto& root : g_roots) {
            if (root.retired || !root.measurementsReady || !root.dock.liquid)
                continue;
            needed = true;
            PrepareLiquid(root, root.measurements);
        }
        if (g_liquidMotionBatches.empty()) {
            if (g_liquidFinalFrames) --g_liquidFinalFrames;
            else needed = false;
        }
        if (!needed) StopLiquidRendering();
    } catch (...) {
        Wh_Log(L"[UWLIQUID] motion sample failed hr=%08X",
               winrt::to_hresult().value);
        StopLiquidMotionTracking();
    }
}

CompositionScopedBatch BeginLiquidMotionBatch(const void* projectedAnimation) noexcept {
    if (g_stopping || g_theme != DockTheme::Liquid ||
        GetCurrentThreadId() != g_ownerThread ||
        std::none_of(g_roots.begin(), g_roots.end(), [](auto const& root) {
            return !root.retired && root.measurementsReady;
        }))
        return nullptr;
    CompositionScopedBatch batch{nullptr};
    winrt::event_token token{};
    try {
        void* abi{};
        if (!ReadLocal(projectedAnimation, abi) || !abi) return nullptr;
        winrt::Windows::Foundation::IInspectable animation{nullptr};
        winrt::copy_from_abi(animation, abi);
        auto finite = [](CompositionAnimation const& value) {
            auto keyframes = value.try_as<KeyFrameAnimation>();
            return keyframes &&
                   keyframes.IterationBehavior() == AnimationIterationBehavior::Count;
        };
        Compositor compositor{nullptr};
        if (auto group = animation.try_as<CompositionAnimationGroup>()) {
            bool any = false;
            for (auto const& member : group) {
                if (!finite(member)) return nullptr;
                any = true;
            }
            if (!any) return nullptr;
            compositor = group.Compositor();
        } else if (auto single = animation.try_as<CompositionAnimation>();
                   single && finite(single)) {
            compositor = single.Compositor();
        } else {
            return nullptr;
        }
        batch = compositor.CreateScopedBatch(CompositionBatchTypes::Animation);
        token = batch.Completed([](auto const& sender, auto const&) noexcept {
            ActiveScope active;
            if (g_stopping || GetCurrentThreadId() != g_ownerThread) return;
            try {
                auto completed = sender.template as<CompositionScopedBatch>();
                auto found = std::find_if(
                    g_liquidMotionBatches.begin(), g_liquidMotionBatches.end(),
                    [&](auto const& motion) { return motion.batch == completed; });
                if (found != g_liquidMotionBatches.end()) {
                    found->batch.Completed(found->completed);
                    g_liquidMotionBatches.erase(found);
                }
                if (g_liquidMotionBatches.empty()) {
                    SetLiquidMotionActive(false);
                    g_liquidFinalFrames = 2;
                }
            } catch (...) {
                Wh_Log(L"[UWLIQUID] motion completion failed hr=%08X",
                       winrt::to_hresult().value);
            }
        });
        g_liquidMotionBatches.push_back({batch, token});
        SetLiquidMotionActive(true);
        if (!g_liquidRenderingSubscribed) {
            g_liquidRenderingToken = Media::CompositionTarget::Rendering(
                [](auto const&, auto const&) { OnLiquidRendering(); });
            g_liquidRenderingSubscribed = true;
        }
        return batch;
    } catch (...) {
        if (batch) {
            try { batch.Completed(token); } catch (...) {}
            std::erase_if(g_liquidMotionBatches,
                          [&](auto const& motion) { return motion.batch == batch; });
            try { batch.End(); } catch (...) {}
        }
        Wh_Log(L"[UWLIQUID] motion observation unavailable hr=%08X",
               winrt::to_hresult().value);
        return nullptr;
    }
}

void EndLiquidMotionBatch(CompositionScopedBatch const& batch) noexcept {
    if (!batch) return;
    try { batch.End(); }
    catch (...) {
        StopLiquidMotionTracking();
        Wh_Log(L"[UWLIQUID] motion batch end failed hr=%08X",
               winrt::to_hresult().value);
    }
}

#undef UW_STRINGIZE
#undef UW_STRINGIZE_IMPL
#undef UW_BUTTON_LENS_CAP
#undef UW_DOCK_CORNER_CAP
#undef UW_ELEVATION_LIGHT_TOP
#undef UW_ELEVATION_LIGHT_BOTTOM
#undef UW_ELEVATION_DARK_TOP
#undef UW_ELEVATION_DARK_BOTTOM

winrt::weak_ref<FrameworkElement> MotionEvent(
    void* abi, Root::Source::Life life, bool cancelled = false,
    bool refresh = true) noexcept;
void OnLayout(winrt::weak_ref<FrameworkElement> const& weak, bool notification=false);
void Refresh(Root& root);
void RefreshTaskbarHeight();

using HideAnimation_t = int(WINAPI*)(void*, void*, unsigned);
using ProjectedAnimation_t = void(WINAPI*)(void*, const void*);
HideAnimation_t HideAnimation_Original;
ProjectedAnimation_t StartAnimation_Original;
ProjectedAnimation_t HideCompleted_Original;

uintptr_t CanonicalIdentity(FrameworkElement const& element) {
    winrt::com_ptr<::IUnknown> identity;
    winrt::check_hresult(static_cast<::IUnknown*>(winrt::get_abi(element))->QueryInterface(
        __uuidof(::IUnknown), identity.put_void()));
    return reinterpret_cast<uintptr_t>(identity.get());
}

int WINAPI HideAnimation_Hook(void* self, void* element, unsigned context) {
    ActiveScope active;
    MotionEvent(element, Root::Source::Life::Hiding);
    int result = HideAnimation_Original(self, element, context);
    if (FAILED(result)) MotionEvent(element, Root::Source::Life::Active, true);
    return result;
}

void WINAPI StartAnimation_Hook(void* projectedElement, const void* animation) {
    ActiveScope active;
    void* abi{};
    if (!g_stopping && GetCurrentThreadId() == g_ownerThread && ReadLocal(projectedElement, abi))
    {
        MotionEvent(abi, Root::Source::Life::Active);
    }
    auto batch = BeginLiquidMotionBatch(animation);
    struct EndBatch {
        CompositionScopedBatch const& batch;
        ~EndBatch() { EndLiquidMotionBatch(batch); }
    } endBatch{batch};
    StartAnimation_Original(projectedElement, animation);
}

void WINAPI HideCompleted_Hook(void* projectedAnimator, const void* projectedElement) {
    ActiveScope active;
    void* abi{};
    if (!g_stopping && GetCurrentThreadId() == g_ownerThread && ReadLocal(projectedElement, abi))
    {
        auto frame =
            MotionEvent(abi, Root::Source::Life::Retired, false, false);
        bool previousBusy = g_busy;
        {
            BusyScope busy;
            HideCompleted_Original(projectedAnimator, projectedElement);
        }
        if (!previousBusy && frame) OnLayout(frame);
        return;
    }
    HideCompleted_Original(projectedAnimator, projectedElement);
}

FrameworkElement Child(FrameworkElement parent, const wchar_t* name, bool byClass = false);
void RetireRoot(Root& root);
void StopLiquid(Root& root);

void WithdrawTray(Root& root) {
    if (root.taskbar && GetProp(root.taskbar, kTrayDispatcher) == g_dispatch)
        RemoveProp(root.taskbar, kTrayDispatcher);
    if (root.taskbar && root.publishedShift &&
        GetProp(root.taskbar, kTrayShift) == root.publishedShift) {
        RemoveProp(root.taskbar, kTrayShift);
        RestorePanels(root.taskbar);
    }
    root.publishedShift = nullptr;
}

void RestoreTrayIcons(Root& root);
void DropTaskbar(Root& root) {
    StopLiquid(root);
    WithdrawTray(root);
    try { RestoreTrayIcons(root); }
    catch (...) { Wh_Log(L"[UWTRAY] restoration-error"); }
    root.taskbar = nullptr;
}

bool ResolveTaskbar(Root& root, double host) {
    double scale = root.frame.XamlRoot().RasterizationScale();
    HWND match{}, window{};
    for (int i = 0; i < 4096 &&
                    (window = FindWindowEx(nullptr, window, nullptr, nullptr));
         ++i) {
        if ((!ClassIs(window, L"Shell_TrayWnd") &&
             !ClassIs(window, L"Shell_SecondaryTrayWnd")) ||
            GetWindowThreadProcessId(window, nullptr) != g_ownerThread)
            continue;
        RECT rect{};
        if (!GetWindowRect(window, &rect) ||
            std::abs(GetDpiForWindow(window) / 96.0 - scale) > 0.01 ||
            std::abs(rect.right - rect.left - host * scale) > 2)
            continue;
        if (match) {
            match = nullptr;
            break;
        }
        match = window;
    }
    for (auto& other : g_roots) {
        if (&other == &root || other.retired || !other.taskbar ||
            other.taskbar != match)
            continue;
        bool attached = false;
        bool sameXamlRoot = false;
        try {
            attached = other.frame &&
                       Media::VisualTreeHelper::GetParent(other.frame) != nullptr;
            sameXamlRoot = other.frame &&
                           other.frame.XamlRoot() == root.frame.XamlRoot();
        } catch (...) {
        }
        if (!attached || sameXamlRoot)
            RetireRoot(other);
        else
            match = nullptr;
        break;
    }
    if (match != root.taskbar) DropTaskbar(root);
    if (!match) {
        if (!root.mappingReported)
            Wh_Log(L"[UWPANEL] no unambiguous taskbar mapping frame=%p host=%.3f scale=%.3f",
                   winrt::get_abi(root.frame), host, scale);
        root.mappingReported = true;
        return false;
    }
    root.mappingReported = false;
    root.taskbar = match;
    return true;
}

bool PublishTray(Root& root, double shift) {
    if (!root.taskbar) return false;
    double scale = root.frame.XamlRoot().RasterizationScale();
    if (!std::isfinite(scale * shift) || std::abs(scale * shift) > INT_MAX) {
        DropTaskbar(root);
        return false;
    }
    HANDLE value = EncodeShift(static_cast<int>(std::lround(scale * shift)));
    if (value == root.publishedShift &&
        GetProp(root.taskbar, kTrayShift) == value &&
        (!root.follower ||
         GetProp(root.taskbar, kTrayDispatcher) == g_dispatch))
        return true;
    if (SetProp(root.taskbar, kTrayShift, value)) {
        if (root.follower &&
            !SetProp(root.taskbar, kTrayDispatcher, g_dispatch)) {
            root.publishedShift = value;
            DropTaskbar(root);
            return false;
        }
        root.publishedShift = value;
        return true;
    }
    HWND failed = root.taskbar;
    DWORD error = GetLastError();
    DropTaskbar(root);
    Wh_Log(L"[UWPANEL] publication failed taskbar=%p error=%lu", failed, error);
    return false;
}

FrameworkElement Child(FrameworkElement parent, const wchar_t* name,
                       bool byClass) {
    if (parent) {
        int count = Media::VisualTreeHelper::GetChildrenCount(parent);
        for (int i = 0; i < count; i++) {
            auto child = Media::VisualTreeHelper::GetChild(parent, i)
                             .try_as<FrameworkElement>();
            if (child && (byClass ? winrt::get_class_name(child) == name
                                  : child.Name() == name)) {
                return child;
            }
        }
    }
    return nullptr;
}

void CollectStatePlates(FrameworkElement const& parent,
                        std::vector<Controls::Border>& result,
                        unsigned depth = 16) {
    if (!parent || !depth) return;
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i)
                         .try_as<FrameworkElement>();
        if (!child) continue;
        if (auto border = child.try_as<Controls::Border>()) {
            auto name = border.Name();
            if (name == L"BackgroundElement" ||
                name == L"BackgroundBorder" || name == L"MultiWindowElement")
                result.push_back(border);
        }
        CollectStatePlates(child, result, depth - 1);
    }
}

void CollectTextBlocks(FrameworkElement const& parent,
                       std::vector<Controls::TextBlock>& result,
                       unsigned depth = 32) {
    if (!parent || !depth) return;
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i)
                         .try_as<FrameworkElement>();
        if (!child) continue;
        if (auto text = child.try_as<Controls::TextBlock>())
            result.push_back(text);
        CollectTextBlocks(child, result, depth - 1);
    }
}

Controls::Image FindImage(FrameworkElement const& parent,
                          unsigned depth = 8) {
    if (!parent || !depth) return nullptr;
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i)
                         .try_as<FrameworkElement>();
        if (!child) continue;
        if (auto image = child.try_as<Controls::Image>()) return image;
        if (auto image = FindImage(child, depth - 1)) return image;
    }
    return nullptr;
}

Size LargestAppIconBox(FrameworkElement const& button, FrameworkElement const& root) {
    Size result{};
    unsigned remaining = 256;
    auto visit = [&](auto&& self, FrameworkElement const& element, unsigned depth) -> void {
        if (!element || !depth || !remaining) return;
        --remaining;
        if (element.Visibility() != Visibility::Visible || element.Opacity() == 0) return;
        if (auto image = element.try_as<Controls::Image>(); image && image.Source() &&
            image.ActualWidth() > 0 && image.ActualHeight() > 0) {
            auto box = image.TransformToVisual(root).TransformBounds(
                {0, 0, static_cast<float>(image.ActualWidth()), static_cast<float>(image.ActualHeight())});
            if (std::isfinite(box.Width) && std::isfinite(box.Height) &&
                box.Width >= 8 && box.Height >= 8 && box.Width <= 256 && box.Height <= 256 &&
                box.Width * box.Height > result.Width * result.Height)
                result = {box.Width, box.Height};
        }
        int count = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count && remaining; ++i)
            self(self, Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>(), depth - 1);
    };
    visit(visit, button, 16);
    return result;
}

TaskbarPreviewMetrics MeasureTaskbarPreview(HMONITOR monitor) {
    TaskbarPreviewMetrics result;
    HWND taskbar{};
    for (auto name : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND window{};
        for (int i = 0; i < 16 && (window = FindWindowExW(nullptr, window, name, nullptr)); ++i)
            if (MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST) == monitor) {
                taskbar = window;
                break;
            }
        if (taskbar) break;
    }
    if (!taskbar) return result;
    auto context = SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    struct RestoreDpi {
        DPI_AWARENESS_CONTEXT value;
        ~RestoreDpi() { if (value) SetThreadDpiAwarenessContext(value); }
    } restore{context};
    RECT bounds{};
    UINT dpi = GetDpiForWindow(taskbar);
    if (!dpi || !GetWindowRect(taskbar, &bounds) || bounds.bottom <= bounds.top ||
        bounds.bottom - bounds.top >= bounds.right - bounds.left) return result;
    result.dpi = dpi;
    result.frameHeight = (bounds.bottom - bounds.top) * 96.0 / dpi;
    result.frameMeasured = true;
    result.dockHeight = std::max(1.0, result.frameHeight - 2 * kDockInnerMargin);
    if (g_busy) return result;
    for (auto const& root : g_roots) {
        if (root.retired || root.taskbar != taskbar || !root.frame) continue;
        try {
            double scale = root.frame.XamlRoot().RasterizationScale();
            if (std::isfinite(scale) && scale > 0) {
                result.dpi = static_cast<UINT>(std::lround(scale * 96));
                result.frameHeight = (bounds.bottom - bounds.top) / scale;
            }
            if (root.measurementsReady && root.dock.background) {
                auto const& m = root.measurements;
                auto dock = root.dock.background.TransformToVisual(root.frame).TransformBounds({
                    0, static_cast<float>(m.insets.top), 1, static_cast<float>(m.visibleDockHeight())});
                if (std::isfinite(dock.Height) && dock.Height > 0) result.dockHeight = dock.Height;
            }
            std::vector<Size> icons;
            for (auto const& source : root.sources) {
                auto button = source.element.get();
                if (source.life != Root::Source::Life::Active || !source.included || !button) continue;
                auto size = LargestAppIconBox(button, root.frame);
                if (size.Width > 0 && size.Height > 0) icons.push_back(size);
            }
            if (!icons.empty()) {
                std::sort(icons.begin(), icons.end(), [](auto a, auto b) { return a.Height < b.Height; });
                auto size = icons[icons.size() / 2];
                result.iconWidth = size.Width;
                result.iconHeight = size.Height;
                result.iconMin = icons.front().Height;
                result.iconMax = icons.back().Height;
                result.iconMeasured = true;
            }
        } catch (...) {
            Wh_Log(L"[UWSET] taskbar metrics unavailable hr=%08X", winrt::to_hresult().value);
        }
        break;
    }
    return result;
}

void CollectTrayIconImages(
    FrameworkElement const& parent,
    std::vector<std::pair<FrameworkElement, Controls::Image>>& result,
    unsigned depth = 16) {
    if (!parent || !depth) return;
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i)
                         .try_as<FrameworkElement>();
        if (!child) continue;
        if (child.Name() == L"NotifyItemIcon") {
            if (auto image = FindImage(child)) result.emplace_back(child, image);
            continue;
        }
        CollectTrayIconImages(child, result, depth - 1);
    }
}

std::optional<winrt::Windows::Foundation::Rect> ContentBox(
    FrameworkElement const& item, UIElement const& root, bool useLayout = false) {
    std::optional<winrt::Windows::Foundation::Rect> result;
    unsigned remaining = 256;
    auto visit = [&](auto&& self, FrameworkElement const& element, unsigned depth, float x, float y) -> void {
        if (!element || !depth || !remaining) return;
        --remaining;
        if (element.Visibility() != Visibility::Visible || element.Opacity() == 0) return;
        // Start's press scales its artwork. Keep the outline tied to layout
        // in its direct parent, the repeater, throughout the press.
        if (useLayout) {
            auto offset = element.ActualOffset();
            x += offset.x;
            y += offset.y;
        }
        auto image = element.try_as<Controls::Image>();
        auto text = element.try_as<Controls::TextBlock>();
        if (element.Name() == L"Icon" || (image && image.Source()) || (text && !text.Text().empty())) {
            if (element.ActualWidth() <= 0 || element.ActualHeight() <= 0) return;
            winrt::Windows::Foundation::Rect box{x, y, static_cast<float>(element.ActualWidth()),
                                                 static_cast<float>(element.ActualHeight())};
            if (!useLayout) box = element.TransformToVisual(root).TransformBounds(box);
            if (result) {
                float left = std::min(result->X, box.X), top = std::min(result->Y, box.Y);
                box = {left, top, std::max(result->X + result->Width, box.X + box.Width) - left,
                       std::max(result->Y + result->Height, box.Y + box.Height) - top};
            }
            result = box;
            return;
        }
        int count = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count && remaining; ++i)
            self(self, Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>(), depth - 1, x, y);
    };
    visit(visit, item, 16, 0, 0);
    return result;
}

std::optional<winrt::Windows::Foundation::Rect> TrayItemBox(FrameworkElement const& tray, UIElement const& root, bool last) {
    std::optional<winrt::Windows::Foundation::Rect> found;
    auto visit = [&](auto&& self, FrameworkElement const& element, unsigned depth) -> void {
        if (!element || !depth || element.Visibility() != Visibility::Visible || element.Opacity() == 0) return;
        auto name = element.Name();
        auto type = winrt::get_class_name(element);
        if (name == L"ShowDesktopStack" || type == L"SystemTray.ShowDesktopButton") return;
        if (name == L"NotifyItemIcon" || name == L"SystemTrayIcon" || type == L"SystemTray.ChevronIconView") {
            if (element.ActualWidth() > 0) {
                auto box = ContentBox(element, root);
                if (!box) box = element.TransformToVisual(root).TransformBounds(
                    {0, 0, static_cast<float>(element.ActualWidth()), static_cast<float>(element.ActualHeight())});
                if (!found || (last ? box->X > found->X : box->X < found->X)) found = box;
            }
            return;
        }
        int count = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count; ++i)
            self(self, Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>(), depth - 1);
    };
    visit(visit, tray, 16);
    return found;
}

// Versioned WinRT contracts, checked against SystemTray.dll's matching symbols.
// QueryInterface gates every call. Persistent IDs additionally use the symbol-
// checked registration field above, not the temporary configuration GUID.
constexpr GUID kTrayFrameIid{0x0a62af9e,0x208e,0x5bd8,{0x83,0xad,0x65,0x6b,0xca,0x42,0x3c,0x7b}};
constexpr GUID kTrayViewIid{0xcbdd88d7,0x22a3,0x58d8,{0x8b,0xf3,0x1c,0xd6,0x14,0x09,0xed,0x9a}};
constexpr GUID kTrayViewModelIid{0x87e53d34,0xbc57,0x586d,{0xb4,0x33,0xc0,0xfd,0x65,0xb6,0x61,0x85}};
constexpr GUID kTrayConfigurationIid{0xe1ebd49a,0x19bb,0x5174,{0xaf,0x4e,0xff,0x26,0x62,0x85,0x5f,0xf3}};
constexpr GUID kTrayDataModelIid{0xddda4275,0xd8be,0x5efd,{0x9a,0x2c,0xea,0x0f,0xf6,0xd8,0x6a,0x03}};
constexpr GUID kTrayDataIid{0x7be2b075,0xd63d,0x5faa,{0xa0,0x7c,0x10,0x32,0xbd,0xa6,0x9c,0xea}};
constexpr GUID kNotifyDataModelIid{0x9ad44317,0xfbb6,0x5376,{0xa1,0x4e,0x2b,0xb4,0xfa,0x66,0xc7,0x65}};
constexpr GUID kNativeTrayIconIid{0x6130d2bf,0x470d,0x5859,{0xa5,0xaf,0x95,0x17,0xeb,0x7d,0x37,0xe7}};
constexpr GUID kNativeTrayNameIid{0xd76cad80,0x3103,0x54f4,{0x9a,0xbe,0x5f,0x04,0x7c,0xbf,0xe8,0x5c}};
using TrayInspectable = winrt::Windows::Foundation::IInspectable;

winrt::com_ptr<::IInspectable> TrayInterface(TrayInspectable const& object, GUID const& iid) {
    winrt::com_ptr<::IInspectable> result;
    if (!object) throw winrt::hresult_no_interface();
    winrt::check_hresult(reinterpret_cast<::IUnknown*>(winrt::get_abi(object))->QueryInterface(iid, result.put_void()));
    return result;
}

TrayInspectable TrayObject(TrayInspectable const& object, GUID const& iid, size_t slot) {
    auto queried = TrayInterface(object, iid);
    auto table = *reinterpret_cast<void***>(queried.get());
    TrayInspectable result{nullptr};
    winrt::check_hresult(reinterpret_cast<HRESULT(WINAPI*)(void*, void**)>(table[slot])(
        queried.get(), winrt::put_abi(result)));
    return result;
}

std::wstring TrayText(TrayInspectable const& data, size_t slot, GUID const& iid = kTrayDataIid) {
    auto queried = TrayInterface(data, iid);
    auto table = *reinterpret_cast<void***>(queried.get());
    winrt::hstring result;
    winrt::check_hresult(reinterpret_cast<HRESULT(WINAPI*)(void*, void**)>(table[slot])(
        queried.get(), winrt::put_abi(result)));
    return std::wstring(result);
}

std::wstring TrayConfigurationId(TrayInspectable const& configuration) {
    auto dataModel = TrayObject(configuration, kTrayConfigurationIid, 6);
    auto native = TrayObject(dataModel, kNotifyDataModelIid, 6); // UDKObject
    auto queried = TrayInterface(native, kNativeTrayIconIid);
    auto id = TrayPreferenceIdFromAbi(queried.get());
    if (!id) return {};
    auto key = std::to_wstring(id);
    if (!g_verifiedTrayIds.contains(id)) {
        HKEY registration{};
        auto path = L"Control Panel\\NotifyIconSettings\\" + key;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, path.c_str(), 0, KEY_QUERY_VALUE, &registration) != ERROR_SUCCESS)
            return {};
        RegCloseKey(registration);
        g_verifiedTrayIds.insert(id);
    }
    return key;
}

std::wstring TrayElementId(FrameworkElement const& element) {
    try {
        auto model = TrayObject(element, kTrayViewIid, 10); // ViewModel
        return TrayConfigurationId(TrayObject(model, kTrayViewModelIid, 6)); // Configuration
    } catch (...) { return {}; }
}

IconPixels SnapshotTrayBitmap(TrayInspectable const& image) {
    IconPixels result;
    if (!image) return result;
    if (auto bitmap = image.try_as<Media::Imaging::WriteableBitmap>(); bitmap &&
        bitmap.PixelWidth() > 0 && bitmap.PixelHeight() > 0 &&
        bitmap.PixelWidth() <= 512 && bitmap.PixelHeight() <= 512) {
        UINT count = bitmap.PixelWidth() * bitmap.PixelHeight();
        if (bitmap.PixelBuffer().Capacity() < count * 4) return result;
        BYTE* bytes{};
        winrt::check_hresult(bitmap.PixelBuffer().as<::Windows::Storage::Streams::IBufferByteAccess>()->Buffer(&bytes));
        result.width = bitmap.PixelWidth(); result.height = bitmap.PixelHeight();
        result.pixels.resize(count);
        memcpy(result.pixels.data(), bytes, count * 4);
    }
    return result;
}

IconPixels RegisteredTrayBitmap(std::wstring const& key) {
    auto path = L"Control Panel\\NotifyIconSettings\\" + key;
    DWORD size{};
    if (RegGetValueW(HKEY_CURRENT_USER, path.c_str(), L"IconSnapshot", RRF_RT_REG_BINARY, nullptr, nullptr, &size) != ERROR_SUCCESS ||
        !size || size > 1024 * 1024) return {};
    std::vector<BYTE> bytes(size);
    if (RegGetValueW(HKEY_CURRENT_USER, path.c_str(), L"IconSnapshot", RRF_RT_REG_BINARY,
                    nullptr, bytes.data(), &size) != ERROR_SUCCESS) return {};
    winrt::com_ptr<IWICImagingFactory> factory;
    winrt::check_hresult(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
        __uuidof(IWICImagingFactory), factory.put_void()));
    winrt::com_ptr<IWICStream> stream;
    winrt::check_hresult(factory->CreateStream(stream.put()));
    winrt::check_hresult(stream->InitializeFromMemory(bytes.data(), size));
    winrt::com_ptr<IWICBitmapDecoder> decoder;
    winrt::check_hresult(factory->CreateDecoderFromStream(stream.get(), nullptr, WICDecodeMetadataCacheOnLoad, decoder.put()));
    winrt::com_ptr<IWICBitmapFrameDecode> frame;
    winrt::check_hresult(decoder->GetFrame(0, frame.put()));
    return ReadIconPixels(factory.get(), frame.get());
}

void QueryTrayCatalog(HWND editor) {
    ActiveScope active;
    if (g_stopping || editor != g_editorWindow || GetCurrentThreadId() != g_ownerThread) return;
    std::vector<TrayCatalogItem> items;
    std::set<std::wstring> seen;
    bool available = false;
    bool missingIdentity = false;
    for (auto const& root : g_roots) {
        if (root.retired || !root.frame) continue;
        try {
            auto parent = Media::VisualTreeHelper::GetParent(root.frame).try_as<FrameworkElement>();
            auto tray = Child(parent, L"SystemTray.SystemTrayFrame", true);
            if (!tray) continue;
            for (auto slot : {13u, 14u}) { // NotificationAreaIcons / NotificationAreaOverflowIcons
                auto collection = TrayObject(tray, kTrayFrameIid, slot);
                if (!collection) continue;
                auto models = collection.as<winrt::Windows::Foundation::Collections::IVector<TrayInspectable>>();
                available = true;
                for (auto const& model : models) {
                    try {
                        auto configuration = winrt::get_class_name(model) == L"SystemTray.IconConfiguration"
                            ? model : TrayObject(model, kTrayViewModelIid, 6);
                        auto key = TrayConfigurationId(configuration);
                        if (key.empty()) { missingIdentity = true; continue; }
                        if (seen.contains(key)) continue;
                        auto dataModel = TrayObject(configuration, kTrayConfigurationIid, 6);
                        auto data = TrayObject(dataModel, kTrayDataModelIid, 14); // CurrentData
                        auto image = data ? TrayObject(data, kTrayDataIid, 10) : nullptr; // IconImageSource
                        auto label = data ? TrayText(data, 7) : std::wstring{}; // AltText
                        if (label.empty() && data) label = TrayText(data, 8); // ToolTipText
                        if (label.empty()) {
                            auto native = TrayObject(dataModel, kNotifyDataModelIid, 6);
                            label = TrayText(native, 6, kNativeTrayNameIid);
                        }
                        if (auto end = label.find_first_of(L"\r\n"); end != label.npos) label.resize(end);
                        if (label.empty()) label = L"Tray icon " + key;
                        auto pixels = SnapshotTrayBitmap(image);
                        if (pixels.pixels.empty()) {
                            try { pixels = RegisteredTrayBitmap(key); } catch (...) {}
                        }
                        items.push_back({key, label, std::move(pixels), slot == 14});
                        seen.insert(key);
                    } catch (...) {
                        Wh_Log(L"[UWTRAY] unavailable tray item hr=%08X", winrt::to_hresult().value);
                    }
                }
            }
        } catch (...) {
            Wh_Log(L"[UWTRAY] tray catalog unavailable hr=%08X", winrt::to_hresult().value);
        }
    }
    {
        std::lock_guard lock(g_trayCatalogMutex);
        g_trayCatalog = std::move(items);
        g_trayCatalogAvailable = available && !missingIdentity;
    }
    if (editor == g_editorWindow) PostMessageW(editor, kTrayCatalogMessage, 0, 0);
}

bool IsAttentionStateName(std::wstring_view name) {
    return name.find(L"RequestingAttention") != std::wstring_view::npos;
}

// The search box's panel reports one visual state group, but reading it
// dereferences null and crashes Explorer (windows-11-taskbar-styler skips the
// same elements: the "Icon and label" search box and the 2025 pill layout).
bool HasBrokenVisualStateGroups(FrameworkElement const& element) {
    constexpr std::pair<std::wstring_view, std::wstring_view> kBroken[]{
        {L"Taskbar.TaskListButtonPanel", L"Taskbar.SearchBoxLaunchListButton"},
        {L"SearchUx.SearchUI.SearchButtonRootGrid", L"SearchUx.SearchUI.SearchPillButton"}};
    auto name = winrt::get_class_name(element);
    for (auto [child, parent] : kBroken) {
        if (std::wstring_view(name) != child) continue;
        auto owner = Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
        return owner && std::wstring_view(winrt::get_class_name(owner)) == parent;
    }
    return false;
}

struct ButtonStateObserver {
    winrt::weak_ref<FrameworkElement> templateRoot;
    struct Group {
        VisualStateGroup element;
        VisualStateGroup::CurrentStateChanging_revoker changing;
        VisualStateGroup::CurrentStateChanged_revoker changed;
    };
    std::vector<Group> groups;

    void Attach(FrameworkElement const& element, uintptr_t owner, unsigned depth=4) {
        if (!element || !depth) return;
        if (!HasBrokenVisualStateGroups(element))
            for (auto const& group : VisualStateManager::GetVisualStateGroups(element)) {
                if (std::wstring_view(group.Name()).starts_with(L"UWPlate_")) continue;
                auto notify=[owner](auto const&, auto const&) { RequestItemStateRefresh(owner); };
                groups.push_back({group,group.CurrentStateChanging(winrt::auto_revoke,notify),
                    group.CurrentStateChanged(winrt::auto_revoke,notify)});
            }
        int count=Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i=0;i<count;++i)
            Attach(Media::VisualTreeHelper::GetChild(element,i).try_as<FrameworkElement>(),owner,depth-1);
    }

    ButtonStates Read() const {
        ButtonStates result;
        for (auto const& group : groups) {
            auto state=group.element.CurrentState();
            if (!state) continue;
            auto name=state.Name();
            std::wstring_view view=name;
            result.pressed|=view.find(L"Pressed")!=view.npos;
            result.hovered|=result.pressed || view.find(L"PointerOver")!=view.npos;
            bool isActive=(view.find(L"Active")!=view.npos && view.find(L"Inactive")==view.npos &&
                           view.find(L"InActive")==view.npos && view.find(L"NoActive")==view.npos &&
                           view.find(L"NotActive")==view.npos) ||
                          (view.find(L"Checked")!=view.npos && view.find(L"Unchecked")==view.npos &&
                           view.find(L"UnChecked")==view.npos);
            result.active|=isActive;
            result.attention|=IsAttentionStateName(view);
        }
        return result;
    }
};

void ObserveButtonStates(Root::Source& source, FrameworkElement const& element) {
    auto templateRoot=Media::VisualTreeHelper::GetChildrenCount(element)
        ? Media::VisualTreeHelper::GetChild(element,0).try_as<FrameworkElement>() : nullptr;
    if (!source.states || source.states->templateRoot.get()!=templateRoot) {
        auto states=std::make_shared<ButtonStateObserver>();
        if(templateRoot) states->templateRoot=winrt::make_weak(templateRoot);
        states->Attach(element,source.identity);
        source.states=std::move(states);
    }
    source.requestingAttention=g_theme==DockTheme::Liquid && source.states->Read().attention;
    source.stateRefreshPending=false;
}

winrt::Windows::Foundation::IInspectable ReadPlateLocalValue(
    FrameworkElement const& element, DependencyProperty const& property,
    Data::Binding& binding) {
    binding=nullptr;
    auto value=element.ReadLocalValue(property);
    if(auto expression=value.try_as<Data::BindingExpression>())
        binding=expression.ParentBinding();
    else if(value && winrt::get_class_name(value)==L"Windows.UI.Xaml.Data.BindingExpressionBase") {
        value=element.GetAnimationBaseValue(property);
    }
    return value;
}

enum class PlateProperty : size_t {
    CornerRadius, Margin, Height, VerticalAlignment, Background, BorderBrush, MaxHeight, MinHeight
};
constexpr size_t kPlateProperties = size_t(PlateProperty::MinHeight) + 1;

struct PlateTemplateValues {
    Controls::Border element{nullptr};
    Controls::Control control{nullptr};
    FrameworkElement root{nullptr};
    VisualStateGroup group{nullptr};
    VisualState active{nullptr};
    std::wstring activeName, releasedName;
    std::array<Setter,kPlateProperties> setters{nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr};
    std::array<winrt::Windows::Foundation::IInspectable,kPlateProperties> locals{};
    std::array<bool,kPlateProperties> managed{};
    bool updating{};

    static DependencyProperty Property(PlateProperty property) {
        switch(property) {
        case PlateProperty::CornerRadius: return Controls::Border::CornerRadiusProperty();
        case PlateProperty::Margin: return FrameworkElement::MarginProperty();
        case PlateProperty::Height: return FrameworkElement::HeightProperty();
        case PlateProperty::VerticalAlignment: return FrameworkElement::VerticalAlignmentProperty();
        case PlateProperty::Background: return Controls::Border::BackgroundProperty();
        case PlateProperty::BorderBrush: return Controls::Border::BorderBrushProperty();
        case PlateProperty::MaxHeight: return FrameworkElement::MaxHeightProperty();
        default: return FrameworkElement::MinHeightProperty();
        }
    }
    bool Managed(PlateProperty property) const { return managed[size_t(property)]; }
    bool Applied(PlateProperty property) const { return bool(setters[size_t(property)]); }
    static std::shared_ptr<PlateTemplateValues> Create(Controls::Border const& element) {
        std::array<bool,kPlateProperties> managed{};
        managed.fill(true);
        auto parent=Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
        Controls::Control control{nullptr};
        for(unsigned depth=0;parent && depth<16;++depth) {
            if((control=parent.try_as<Controls::Control>())) break;
            parent=Media::VisualTreeHelper::GetParent(parent).try_as<FrameworkElement>();
        }
        if(!control || !Media::VisualTreeHelper::GetChildrenCount(control)) return {};
        auto root=Media::VisualTreeHelper::GetChild(control,0).as<FrameworkElement>();
        auto templateOwner=control.try_as<Controls::IControlProtected>();
        auto elementName=element.Name();
        if(!templateOwner || elementName.empty() || templateOwner.GetTemplateChild(elementName)!=element ||
           HasBrokenVisualStateGroups(root)) return {};
        auto result=std::make_shared<PlateTemplateValues>();
        result->managed=managed;
        result->element=element; result->control=control;
        result->root=root;
        auto name=L"UWPlate_"+std::to_wstring(CanonicalIdentity(element));
        result->activeName=name+L"Active"; result->releasedName=name+L"Released";
        result->group=Markup::XamlReader::Load(
            L"<VisualStateGroup xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/presentation\" "
            L"xmlns:x=\"http://schemas.microsoft.com/winfx/2006/xaml\" x:Name=\""+name+
            L"\"><VisualState x:Name=\""+result->activeName+L"\"/><VisualState x:Name=\""+
            result->releasedName+L"\"/></VisualStateGroup>").as<VisualStateGroup>();
        result->active=result->group.States().GetAt(0);
        VisualStateManager::GetVisualStateGroups(result->root).Append(result->group);
        return result;
    }
    void Apply(PlateProperty property, winrt::Windows::Foundation::IInspectable const& value) {
        bool wasUpdating = std::exchange(updating, true);
        struct Reset { bool& flag; bool prev; ~Reset() { flag = prev; } } reset{updating, wasUpdating};
        auto i=size_t(property);
        // Re-enter to take precedence after a native group changes the same
        // property. GoToState(active) alone leaves an unchanged setter behind.
        if(active.Setters().Size() && !VisualStateManager::GoToState(control,releasedName,false))
            winrt::throw_hresult(E_FAIL);
        if(!setters[i]) {
            locals[i]=element.ReadLocalValue(Property(property));
            static constexpr PCWSTR names[]{L"CornerRadius",L"Margin",L"Height",
                L"VerticalAlignment",L"Background",L"BorderBrush",L"MaxHeight",L"MinHeight"};
            Setter setter; TargetPropertyPath target;
            target.Target(element); target.Path(PropertyPath(names[i]));
            setter.Target(target); setters[i]=setter;
            active.Setters().Append(setter);
        }
        setters[i].Value(value);
        if(!VisualStateManager::GoToState(control,activeName,false)) winrt::throw_hresult(E_FAIL);
    }
    void Remove(PlateProperty property) {
        bool wasUpdating = std::exchange(updating, true);
        struct Reset { bool& flag; bool prev; ~Reset() { flag = prev; } } reset{updating, wasUpdating};
        auto i=size_t(property);
        if(!setters[i]) return;
        // A same-state update does not release removed setters. Leave first,
        // then reapply the remaining overrides in this UI-thread operation.
        if(!VisualStateManager::GoToState(control,releasedName,false)) winrt::throw_hresult(E_FAIL);
        uint32_t index{};
        if(active.Setters().IndexOf(setters[i],index)) active.Setters().RemoveAt(index);
        setters[i]=nullptr; locals[i]=nullptr;
        if(active.Setters().Size() && !VisualStateManager::GoToState(control,activeName,false))
            winrt::throw_hresult(E_FAIL);
    }
    void Release(PlateProperty property) {
        Remove(property);
        managed[size_t(property)]=false;
    }
    bool LocalUnchanged(PlateProperty property) const {
        auto i=size_t(property);
        if(!setters[i]) return true;
        auto current=element.ReadLocalValue(Property(property));
        if(current==locals[i]) return true;
        auto templateBinding=[](auto const& value) {
            return !value || (winrt::get_class_name(value)==L"Windows.UI.Xaml.Data.BindingExpressionBase" &&
                              !value.template try_as<Data::BindingExpression>());
        };
        if(templateBinding(current) && templateBinding(locals[i])) return true;
        if(!current || !locals[i]) return false;
        try {
            switch(property) {
            case PlateProperty::CornerRadius:
                return winrt::unbox_value<CornerRadius>(current)==winrt::unbox_value<CornerRadius>(locals[i]);
            case PlateProperty::Margin:
                return winrt::unbox_value<Thickness>(current)==winrt::unbox_value<Thickness>(locals[i]);
            case PlateProperty::Height: {
                auto a=winrt::unbox_value<double>(current),b=winrt::unbox_value<double>(locals[i]);
                return a==b || (std::isnan(a) && std::isnan(b));
            }
            case PlateProperty::MaxHeight: case PlateProperty::MinHeight:
                return winrt::unbox_value<double>(current)==winrt::unbox_value<double>(locals[i]);
            case PlateProperty::VerticalAlignment:
                return winrt::unbox_value<VerticalAlignment>(current)==winrt::unbox_value<VerticalAlignment>(locals[i]);
            default: return false;
            }
        } catch (...) { return false; }
    }
    ~PlateTemplateValues() {
        if(!group) return;
        try {
            VisualStateManager::GoToState(control,releasedName,false);
            uint32_t index{};
            auto groups=VisualStateManager::GetVisualStateGroups(root);
            if(groups.IndexOf(group,index)) groups.RemoveAt(index);
        } catch (...) {
            Wh_Log(L"[UWITEM] template overrides release failed hr=%08X",winrt::to_hresult().value);
        }
    }
};

void EnsurePlateTemplate(Root::StatePlate& state) {
    if(state.templateChecked) return;
    state.templateValues=PlateTemplateValues::Create(state.element);
    state.templateChecked=true;
}

// VSM opacity animations can replace the handout visual's opacity too. Keep the
// multiplier on private brushes instead. Their properties stay bound to the
// native brush: VSM can change a named brush without replacing Border.Background.
// Owner-thread data only: queued messages contain no DLL-owned delegates.
std::vector<std::weak_ptr<NativePlateFill>> g_pendingPlateFills;
bool g_plateFillMessagePending{};

struct NativePlateFill : std::enable_shared_from_this<NativePlateFill> {
    Controls::Border element{nullptr};
    std::shared_ptr<PlateTemplateValues> templateValues;
    std::array<Media::Brush,2> source{nullptr,nullptr}, paint{nullptr,nullptr};
    std::array<Media::Brush,2> animatedPaint{nullptr,nullptr};
    std::array<VisualStateGroup,2> brushStateOwner{nullptr,nullptr};
    std::array<winrt::Windows::Foundation::IInspectable,2> original{nullptr,nullptr};
    std::array<Data::Binding,2> binding{nullptr,nullptr};
    std::array<int64_t,2> tokens{-1,-1};
    std::array<int64_t,2> opacityTokens{-1,-1};
    std::vector<std::pair<VisualStateGroup,VisualStateGroup::CurrentStateChanging_revoker>> stateChanging;
    std::vector<std::pair<VisualStateGroup,VisualStateGroup::CurrentStateChanged_revoker>> stateChanged;
    BrushTransition originalTransition{nullptr};
    bool transitionOwned{};
    float factor{1};
    bool borders{true};
    bool updating{};
    bool refreshPending{};
    bool refreshSucceeded{};
    static PlateProperty Slot(size_t i) { return i ? PlateProperty::BorderBrush : PlateProperty::Background; }
    static DependencyProperty Property(size_t i) { return PlateTemplateValues::Property(Slot(i)); }
    static Media::Brush Copy(Media::Brush const& brush) {
        if (!brush) return nullptr;
        auto follow=[](DependencyObject const& target, DependencyObject const& from,
                       DependencyProperty const& property, PCWSTR path) {
            Data::Binding binding;
            binding.Source(from); binding.Path(PropertyPath(path));
            binding.Mode(Data::BindingMode::OneWay);
            Data::BindingOperations::SetBinding(target,property,binding);
        };
        Media::Brush result{nullptr};
        if (auto solid=brush.try_as<Media::SolidColorBrush>()) {
            result=Media::SolidColorBrush();
            follow(result,solid,Media::SolidColorBrush::ColorProperty(),L"Color");
        } else if (auto gradient=brush.try_as<Media::LinearGradientBrush>()) {
            Media::LinearGradientBrush copy;
            follow(copy,gradient,Media::LinearGradientBrush::StartPointProperty(),L"StartPoint");
            follow(copy,gradient,Media::LinearGradientBrush::EndPointProperty(),L"EndPoint");
            follow(copy,gradient,Media::GradientBrush::MappingModeProperty(),L"MappingMode");
            follow(copy,gradient,Media::GradientBrush::SpreadMethodProperty(),L"SpreadMethod");
            follow(copy,gradient,Media::GradientBrush::ColorInterpolationModeProperty(),L"ColorInterpolationMode");
            for (auto const& stop:gradient.GradientStops()) {
                Media::GradientStop value;
                follow(value,stop,Media::GradientStop::ColorProperty(),L"Color");
                follow(value,stop,Media::GradientStop::OffsetProperty(),L"Offset");
                copy.GradientStops().Append(value);
            }
            result=copy;
        } else {
            result=Media::SolidColorBrush({0,0,0,0});
        }
        follow(result,brush,Media::Brush::TransformProperty(),L"Transform");
        follow(result,brush,Media::Brush::RelativeTransformProperty(),L"RelativeTransform");
        return result;
    }
    void UnwatchOpacity(size_t i) {
        if (source[i] && opacityTokens[i]>=0)
            source[i].UnregisterPropertyChangedCallback(Media::Brush::OpacityProperty(),opacityTokens[i]);
        opacityTokens[i]=-1;
    }
    void RestoreProperty(size_t i) {
        UnwatchOpacity(i);
        auto local=element.ReadLocalValue(Property(i));
        auto current=element.GetValue(Property(i));
        if(templateValues && templateValues->Managed(Slot(i))) {
            templateValues->Remove(Slot(i));
        } else if (paint[i] && (local==paint[i] || current==paint[i] ||
                        (animatedPaint[i] && (local==animatedPaint[i] || current==animatedPaint[i])))) {
            if (binding[i]) element.SetBinding(Property(i),binding[i]);
            else if (original[i]==DependencyProperty::UnsetValue()) element.ClearValue(Property(i));
            else element.SetValue(Property(i),original[i]);
        }
        animatedPaint[i]=nullptr; paint[i]=nullptr; source[i]=nullptr; original[i]=nullptr; binding[i]=nullptr;
    }
    void Refresh() {
        if (updating || !element) return;
        refreshSucceeded=false;
        updating=true;
        struct Reset { bool& value; ~Reset(){value=false;} } reset{updating};
        if (factor == 0) {
            if (!transitionOwned) {
                originalTransition = element.BackgroundTransition();
                transitionOwned = true;
                if (originalTransition) element.BackgroundTransition(nullptr);
            }
        } else if (transitionOwned) {
            element.BackgroundTransition(originalTransition);
            originalTransition = nullptr;
            transitionOwned = false;
        }
        for (size_t i=0;i<2;++i) {
            auto property=Property(i);
            bool templateProperty=templateValues && templateValues->Managed(Slot(i));
            bool outline=i==1 || element.Name()==L"BackgroundBorder";
            double multiplier=factor==0 ? 0 : outline ? (borders ? 1 : 0) : factor;
            if (multiplier==1) {
                RestoreProperty(i);
                continue;
            }
            auto current=element.GetValue(property).try_as<Media::Brush>();
            bool animated=paint[i] && std::any_of(stateChanging.begin(),stateChanging.end(),
                [&](auto const& watch){return TouchesBrush(watch.first.CurrentState(),i,false);});
            if(templateProperty && !animated && current==paint[i] && !brushStateOwner[i]) {
                auto base=element.GetAnimationBaseValue(property).try_as<Media::Brush>();
                if(base!=source[i]) current=base;
            }
            if(animatedPaint[i] && !animated) {
                if(current==animatedPaint[i]) {
                    if(templateProperty) templateValues->Apply(Slot(i),paint[i]);
                    else element.SetValue(property,paint[i]);
                    current=paint[i];
                }
                animatedPaint[i]=nullptr;
            }
            auto local=element.ReadLocalValue(property);
            if (animated && current && current!=paint[i]) {
                // XAML animates a copy of the local brush. Replacing that copy
                // detaches its animation and compounds our opacity multiplier.
                animatedPaint[i]=current;
                if(source[i]) {
                    double opacity=source[i].Opacity()*multiplier;
                    if(std::abs(current.Opacity()-opacity)>.001) current.Opacity(opacity);
                }
            } else if (current!=paint[i]) {
                UnwatchOpacity(i);
                if(source[i] && current!=source[i]) brushStateOwner[i]=nullptr;
                if(local!=paint[i]) {
                    original[i]=ReadPlateLocalValue(element,property,binding[i]);
                }
                source[i]=current;
                if(templateProperty && !brushStateOwner[i])
                    for(auto const& watch:stateChanging)
                        if(TouchesBrush(watch.first.CurrentState(),i,true,watch.first)) {
                            brushStateOwner[i]=watch.first;
                            break;
                        }
                paint[i]=Copy(current);
                if (paint[i]) {
                    opacityTokens[i]=source[i].RegisterPropertyChangedCallback(Media::Brush::OpacityProperty(),
                        [weak=weak_from_this()](auto const&,auto const&) {
                            if(auto self=weak.lock()) {
                                try { self->Refresh(); }
                                catch (...) { Wh_Log(L"[UWITEM] fill opacity refresh failed hr=%08X",winrt::to_hresult().value); }
                            }
                        });
                    paint[i].Opacity(source[i].Opacity()*multiplier);
                    if(templateProperty) templateValues->Apply(Slot(i),paint[i]);
                    else element.SetValue(property,paint[i]);
                } else if(templateProperty) {
                    templateValues->Remove(Slot(i));
                }
            }
            if (paint[i] && source[i]) {
                double opacity=source[i].Opacity()*multiplier;
                if (std::abs(paint[i].Opacity()-opacity)>.001) paint[i].Opacity(opacity);
            }
        }
        refreshSucceeded=true;
    }
    void ScheduleRefresh() {
        if(updating || refreshPending || !element || g_stopping ||
           !g_dispatch || GetCurrentThreadId()!=g_ownerThread) return;
        try {
            if(!g_plateFillMessagePending) {
                if(!PostMessageW(g_dispatch,kRefreshPlateFillsMessage,0,0))
                    winrt::throw_last_error();
                g_plateFillMessagePending=true;
            }
            g_pendingPlateFills.emplace_back(weak_from_this());
            refreshPending=true;
        } catch (...) {
            refreshSucceeded=false;
            Wh_Log(L"[UWITEM] fill refresh failed hr=%08X",winrt::to_hresult().value);
        }
    }
    bool TouchesBrush(VisualState const& state, size_t i, bool whole,
                      VisualStateGroup const& group=nullptr) const {
        if(!state) return false;
        auto matches=[i,whole](std::wstring_view path) {
            if(!whole)
                return i ? path.starts_with(L"BorderBrush.") || path.starts_with(L"(Border.BorderBrush).")
                         : path.starts_with(L"Background.") || path.starts_with(L"(Border.Background).");
            return i ? path==L"BorderBrush" || path.ends_with(L".BorderBrush)")
                     : path==L"Background" || path.ends_with(L".Background)");
        };
        auto name=element.Name();
        for(auto const& value:state.Setters()) {
            auto setter=value.try_as<Setter>();
            if(!setter) continue;
            auto target=setter.Target();
            if(!target || !target.Path()) continue;
            if(!matches(target.Path().Path().c_str())) continue;
            // Named XAML setter targets don't expose Target through this API.
            // Match the actual brush value and remember which group supplied it.
            auto brush=setter.Value().try_as<Media::Brush>();
            if(brush && (brush==element.GetValue(Property(i)) ||
                         ((!brushStateOwner[i] || group==brushStateOwner[i]) && brush==source[i]))) return true;
        }
        auto animationTargets=[&](auto&& self, animation::Timeline const& timeline)->bool {
            if(!timeline) return false;
            if(auto storyboard=timeline.try_as<animation::Storyboard>())
                for(auto const& child:storyboard.Children())
                    if(self(self,child)) return true;
            return animation::Storyboard::GetTargetName(timeline)==name &&
                   matches(animation::Storyboard::GetTargetProperty(timeline).c_str());
        };
        return animationTargets(animationTargets,state.Storyboard());
    }
    void Attach(Controls::Border const& plate) {
        element=plate;
        auto parent=Media::VisualTreeHelper::GetParent(plate).try_as<FrameworkElement>();
        for(unsigned depth=0;parent && depth<16;++depth) {
            if(!HasBrokenVisualStateGroups(parent))
                for(auto const& group:VisualStateManager::GetVisualStateGroups(parent)) {
                    if(std::wstring_view(group.Name()).starts_with(L"UWPlate_")) continue;
                    stateChanging.emplace_back(group,group.CurrentStateChanging(winrt::auto_revoke,
                        [weak=weak_from_this(),groupWeak=winrt::make_weak(group)](auto const&,VisualStateChangedEventArgs const& args) {
                            if(auto self=weak.lock()) {
                                if(self->updating || !self->element) return;
                                self->updating=true;
                                try {
                                    auto group=groupWeak.get();
                                    for(size_t i=0;i<2;++i) {
                                        if(self->templateValues && self->templateValues->Managed(Slot(i)) &&
                                           self->TouchesBrush(args.NewState(),i,false)) {
                                            // XAML promotes the animated brush to a local value,
                                            // detaching TemplateBinding even without the mod.
                                            // Release our setter so it cannot mask that animation.
                                            self->templateValues->Release(Slot(i));
                                            self->original[i]=self->source[i];
                                            self->binding[i]=nullptr;
                                        }
                                        bool entering=self->TouchesBrush(args.NewState(),i,true,group);
                                        bool leaving=self->TouchesBrush(args.OldState(),i,true,group);
                                        if(entering) {
                                            self->brushStateOwner[i]=group;
                                        } else if(leaving) {
                                            self->RestoreProperty(i);
                                            self->brushStateOwner[i]=nullptr;
                                        }
                                    }
                                }
                                catch (...) { Wh_Log(L"[UWITEM] state fill restore failed hr=%08X",winrt::to_hresult().value); }
                                self->updating=false;
                                self->ScheduleRefresh();
                            }
                        }));
                    stateChanged.emplace_back(group,group.CurrentStateChanged(winrt::auto_revoke,
                        [weak=weak_from_this()](auto const&,VisualStateChangedEventArgs const&) {
                            if(auto self=weak.lock()) {
                                if(self->updating || !self->element || g_stopping) return;
                                if(self->factor==0 || !self->borders) {
                                    try { self->Refresh(); return; }
                                    catch (...) { Wh_Log(L"[UWITEM] sync fill refresh failed hr=%08X",winrt::to_hresult().value); }
                                }
                                self->ScheduleRefresh();
                            }
                        }));
                }
            if(parent.try_as<Controls::Control>()) break;
            parent=Media::VisualTreeHelper::GetParent(parent).try_as<FrameworkElement>();
        }
        for (size_t i=0;i<2;++i)
            tokens[i]=element.RegisterPropertyChangedCallback(Property(i),
                [weak=weak_from_this(),i](auto const&,auto const&) {
                    if(auto self=weak.lock()) {
                        if(self->updating || !self->element || g_stopping ||
                           (self->templateValues && self->templateValues->updating)) return;
                        if(self->factor==0 || (!self->borders && (i==1 || self->element.Name()==L"BackgroundBorder"))) {
                            try { self->Refresh(); return; }
                            catch (...) { Wh_Log(L"[UWITEM] sync fill refresh failed hr=%08X",winrt::to_hresult().value); }
                        }
                        self->ScheduleRefresh();
                    }
                });
        Refresh();
    }
    void Restore() noexcept {
        if (!element) return;
        updating=true;
        stateChanging.clear();
        stateChanged.clear();
        if (transitionOwned) {
            try { element.BackgroundTransition(originalTransition); }
            catch (...) { Wh_Log(L"[UWITEM] transition restore failed hr=%08X",winrt::to_hresult().value); }
            originalTransition=nullptr;
            transitionOwned=false;
        }
        for (size_t i=0;i<2;++i) {
            try {
                if (tokens[i]>=0) element.UnregisterPropertyChangedCallback(Property(i),tokens[i]);
                tokens[i]=-1;
                RestoreProperty(i);
            } catch (...) { Wh_Log(L"[UWITEM] fill restore failed hr=%08X",winrt::to_hresult().value); }
        }
        element=nullptr;
    }
    ~NativePlateFill(){Restore();}
};

void RefreshQueuedPlateFills() {
    ActiveScope active;
    g_plateFillMessagePending=false;
    auto pending=std::exchange(g_pendingPlateFills,{});
    for(auto const& weak:pending) if(auto fill=weak.lock()) {
        fill->refreshPending=false;
        if(g_stopping) continue;
        try { fill->Refresh(); }
        catch (...) { Wh_Log(L"[UWITEM] fill refresh failed hr=%08X",winrt::to_hresult().value); }
    }
}

void RestorePlateFill(Root::StatePlate& state) {
    if (state.fill) state.fill->Restore();
    state.fill.reset();
    state.fillHidden=false;
}

void ApplyPlateFill(Root::StatePlate& state, float factor, bool borders) {
    if (!state.fill) {
        EnsurePlateTemplate(state);
        state.fill=std::make_shared<NativePlateFill>();
        state.fill->templateValues=state.templateValues;
        state.fill->factor=factor;
        state.fill->borders=borders;
        state.fill->Attach(state.element);
    } else if (!state.fill->refreshSucceeded || state.fill->factor!=factor ||
               state.fill->borders!=borders) {
        state.fill->factor=factor;
        state.fill->borders=borders;
        state.fill->Refresh();
    }
}

ButtonStateObserver const* PlateObserver(Root const& root, Root::StatePlate const& state) {
    if (state.trayHighlight || state.systemButton) return state.trayStates.get();
    auto source=std::find_if(root.sources.begin(),root.sources.end(),
        [&](auto const& value) { return value.identity==state.buttonOwner; });
    return source!=root.sources.end() ? source->states.get() : nullptr;
}

bool LiquidButtonsActive(Root const& root) {
    return g_theme == DockTheme::Liquid && g_buttonHighlight && !HighContrastActive() && bool(root.dock.liquid);
}

bool TravellingHighlightActive(Root const& root) {
    if (!g_buttonHighlight || HighContrastActive()) return false;
    return g_theme == DockTheme::Liquid
               ? bool(root.dock.liquid)
               : (g_theme == DockTheme::Glass || g_theme == DockTheme::Frosted) && bool(root.dock.glassLayer);
}

void ApplyPlateAppearance(Root const& root, Root::StatePlate& state, bool glass, bool highContrast, bool elevation) {
    auto observer=elevation && !highContrast ? PlateObserver(root,state) : nullptr;
    auto anyObserver=!highContrast ? PlateObserver(root,state) : nullptr;
    auto states=anyObserver ? anyObserver->Read() : ButtonStates{};
    bool liquidOwned=LiquidButtonsActive(root);
    bool hoverOwned=TravellingHighlightActive(root);
    bool ours=observer && state.rim && !states.attention;
    bool liquidState=liquidOwned && anyObserver && (states.hovered || states.active || states.attention);
    if(state.rim) {
        bool showRim=!glass && !liquidOwned &&
            (hoverOwned ? (states.active || states.attention) : ElevationShown(states));
        state.rim.Opacity(showRim ? 1.f : 0.f);
    }
    if(highContrast || !(glass || ours || liquidState || (observer && !state.trayHighlight))) { RestorePlateFill(state); return; }
    ApplyPlateFill(state, glass || ours || liquidState ? 0.f : 1.f, false);
    state.fillHidden=glass;
}

constexpr PlateProperty kPlateLayoutSlots[]{PlateProperty::Margin,PlateProperty::Height,PlateProperty::VerticalAlignment};

void ApplyPlateProperty(Root::StatePlate& state, PlateProperty property,
                        winrt::Windows::Foundation::IInspectable const& value, bool differs) {
    auto const& values=state.templateValues;
    if(!differs && (!values || values->Applied(property))) return;
    if(values && values->Managed(property)) values->Apply(property,value);
    else state.element.SetValue(PlateTemplateValues::Property(property),value);
}

void RestoreStatePlate(Root::StatePlate& state) {
    if (!state.element) return;
    state.trayStates.reset();
    state.stateRefreshPending=false;
    RestorePlateFill(state);
    if(state.templateValues) for(auto property:{PlateProperty::MaxHeight,PlateProperty::MinHeight}) {
        try {state.templateValues->Remove(property);}
        catch (...) {Wh_Log(L"[UWITEM] tray height limit restore failed hr=%08X",winrt::to_hresult().value);}
    }
    try {
        if(state.templateValues && state.templateValues->Managed(PlateProperty::CornerRadius)) {
            state.templateValues->Remove(PlateProperty::CornerRadius);
        } else if (state.cornersOwned && state.element.CornerRadius() == state.appliedCorners) {
            if (state.originalCornerBinding)
                state.element.SetBinding(Controls::Border::CornerRadiusProperty(), state.originalCornerBinding);
            else if (state.originalCorners == DependencyProperty::UnsetValue())
                state.element.ClearValue(Controls::Border::CornerRadiusProperty());
            else
                state.element.SetValue(Controls::Border::CornerRadiusProperty(), state.originalCorners);
        }
    } catch (...) {
        Wh_Log(L"[UWITEM] state plate corners restore failed hr=%08X",
               winrt::to_hresult().value);
    }
    if (state.layoutOwned) {
        for(size_t i=0;i<std::size(kPlateLayoutSlots);++i) {
            auto slot=kPlateLayoutSlots[i];
            try {
                if(state.templateValues && state.templateValues->Managed(slot)) {
                    state.templateValues->Remove(slot);
                    continue;
                }
                bool matches=slot==PlateProperty::Margin ? state.element.Margin()==state.appliedMargin :
                             slot==PlateProperty::Height ? state.element.Height()==state.appliedHeight :
                                                           state.element.VerticalAlignment()==VerticalAlignment::Top;
                if(!matches) continue;
                auto property=PlateTemplateValues::Property(slot);
                if(state.layoutBindings[i]) state.element.SetBinding(property,state.layoutBindings[i]);
                else if(state.originalLayout[i]==DependencyProperty::UnsetValue()) state.element.ClearValue(property);
                else state.element.SetValue(property,state.originalLayout[i]);
            } catch (...) {
                Wh_Log(L"[UWITEM] state plate layout[%zu] restore failed hr=%08X",
                       i,winrt::to_hresult().value);
            }
        }
    }
    try {
        if (state.clip) {
            if (state.visual && state.visual.Clip() == state.clip)
                state.visual.Clip(nullptr);
            else
                Wh_Log(L"[UWITEM] state plate clip ownership lost");
        }
    } catch (...) {
        Wh_Log(L"[UWITEM] state plate clip restore failed hr=%08X",
               winrt::to_hresult().value);
    }
    try {
        if (state.rim) {
            if (Hosting::ElementCompositionPreview::GetElementChildVisual(
                    state.element) == state.rim)
                Hosting::ElementCompositionPreview::SetElementChildVisual(
                    state.element, nullptr);
            else
                Wh_Log(L"[UWITEM] state plate rim ownership lost");
        }
    } catch (...) {
        Wh_Log(L"[UWITEM] state plate rim restore failed hr=%08X",
               winrt::to_hresult().value);
    }
    state.cornersOwned = false;
    state.originalCorners = nullptr;
    state.originalCornerBinding = nullptr;
    state.layoutOwned=false;
    state.originalLayout={nullptr,nullptr,nullptr};
    state.layoutBindings={nullptr,nullptr,nullptr};
    state.rim = nullptr;
    state.rimGeometry = nullptr;
    state.rimFill = nullptr;
    state.rimThemeReady = false;
    state.visual = nullptr;
    state.clip = nullptr;
    state.clipGeometry = nullptr;
    state.clipBounds = nullptr;
    state.buttonOwner = 0;
    state.templateValues.reset();
    state.templateChecked=false;
    state.element = nullptr;
}

void BlockStatePlate(Root::StatePlate& state) {
    auto element = state.element;
    RestoreStatePlate(state);
    state.element = element;
    state.blocked = true;
}

CompositionLinearGradientBrush ElevationBorderBrush(Compositor const& compositor, bool dark) {
    auto gradient = compositor.CreateLinearGradientBrush();
    gradient.StartPoint({0, 0});
    gradient.EndPoint({0, 1});
    gradient.ColorStops().Append(compositor.CreateColorGradientStop(0, kElevationBorder[dark][0]));
    gradient.ColorStops().Append(compositor.CreateColorGradientStop(1, kElevationBorder[dark][1]));
    return gradient;
}

ImplicitAnimationCollection ElevationFadeOf(Compositor const& compositor, KeyFrameAnimation const& animation, PCWSTR property) {
    animation.InsertExpressionKeyFrame(1, L"this.FinalValue");
    animation.Duration(kElevationFade);
    animation.Target(property);
    auto implicit = compositor.CreateImplicitAnimationCollection();
    implicit.Insert(property, animation);
    return implicit;
}

ShapeVisual ElevationPlate(Visual const& plateVisual, CompositionRoundedRectangleGeometry& geometry,
                           CompositionColorBrush& fill, bool dark, ButtonStates const& states) {
    auto compositor = plateVisual.Compositor();
    geometry = compositor.CreateRoundedRectangleGeometry();
    geometry.Offset({0.25f, 0.25f});
    auto size = compositor.CreateExpressionAnimation(L"Vector2(Max(0, plate.Size.X - 0.5), Max(0, plate.Size.Y - 0.5))");
    size.SetReferenceParameter(L"plate", plateVisual);
    geometry.StartAnimation(L"Size", size);
    fill = compositor.CreateColorBrush(ElevationFill(dark, states));
    fill.ImplicitAnimations(ElevationFadeOf(compositor, compositor.CreateColorKeyFrameAnimation(), L"Color"));
    auto shape = compositor.CreateSpriteShape(geometry);
    shape.FillBrush(fill);
    shape.StrokeBrush(ElevationBorderBrush(compositor, dark));
    shape.StrokeThickness(0.5f);
    auto visual = compositor.CreateShapeVisual();
    visual.RelativeSizeAdjustment({1, 1});
    visual.Shapes().Append(shape);
    visual.Opacity(ElevationShown(states) ? 1.f : 0.f);
    visual.ImplicitAnimations(ElevationFadeOf(compositor, compositor.CreateScalarKeyFrameAnimation(), L"Opacity"));
    return visual;
}

struct PlateLook {
    DockInsets band{};
    double corner{};
    bool glass{};
    bool elevation{};
    bool highContrast{};
};

PlateLook ButtonPlateLook(DockInsets band, bool glassLayer) {
    bool highContrast=HighContrastActive();
    return {band,g_buttonCornerRadius,glassLayer && !highContrast,g_buttonElevation && !highContrast,highContrast};
}

PlateLook TrayPlateLook(DockInsets band) {
    bool highContrast=HighContrastActive();
    return {band,g_trayHighlightRadius,false,g_buttonElevation && !highContrast,highContrast};
}

void PrepareStatePlate(Root& root, Root::StatePlate& state, PlateLook const& look) {
    if (state.blocked || !state.element) return;
    auto plate = state.element;
    try {
        auto parent = Media::VisualTreeHelper::GetParent(plate)
                          .try_as<FrameworkElement>();
        if (!parent) return;
        EnsurePlateTemplate(state);
        if(state.trayHighlight && !state.templateValues) return;
        auto geometryChanged=[&](PlateProperty property,bool changed) {
            if(state.trayHighlight) return false;
            return state.templateValues ? !state.templateValues->LocalUnchanged(property) : changed;
        };
        if ((state.cornersOwned &&
                geometryChanged(PlateProperty::CornerRadius,plate.CornerRadius()!=state.appliedCorners)) ||
            (state.layoutOwned && (geometryChanged(PlateProperty::Margin,plate.Margin()!=state.appliedMargin) ||
                geometryChanged(PlateProperty::Height,plate.Height()!=state.appliedHeight) ||
                geometryChanged(PlateProperty::VerticalAlignment,plate.VerticalAlignment()!=VerticalAlignment::Top)))) {
            BlockStatePlate(state);
            Wh_Log(L"[UWITEM] external state plate geometry retained");
            return;
        }
        if (!look.glass && state.clip) {
            auto owner=state.buttonOwner;
            RestoreStatePlate(state);
            state.element=plate;
            state.buttonOwner=owner;
            EnsurePlateTemplate(state);
        }
        if (!state.cornersOwned) {
            state.originalCorners = ReadPlateLocalValue(
                plate,Controls::Border::CornerRadiusProperty(),state.originalCornerBinding);
            state.cornersOwned = true;
        }
        state.appliedCorners = {look.corner,look.corner,look.corner,look.corner};
        ApplyPlateProperty(state,PlateProperty::CornerRadius,winrt::box_value(state.appliedCorners),
                           plate.CornerRadius()!=state.appliedCorners);
        auto observer=look.elevation ? PlateObserver(root,state) : nullptr;
        bool carrier=observer && (state.trayHighlight || plate.Name()==L"BackgroundElement");
        if(state.rim && !carrier) {
            if(Hosting::ElementCompositionPreview::GetElementChildVisual(plate)==state.rim)
                Hosting::ElementCompositionPreview::SetElementChildVisual(plate,nullptr);
            state.rim=nullptr; state.rimGeometry=nullptr; state.rimFill=nullptr; state.rimThemeReady=false;
        }
        if(carrier) {
            ElementTheme theme=plate.ActualTheme();
            auto states=observer->Read();
            if(state.rim && state.rimThemeReady && state.rimTheme!=theme) {
                bool held=Hosting::ElementCompositionPreview::GetElementChildVisual(plate)==state.rim;
                if(held) Hosting::ElementCompositionPreview::SetElementChildVisual(plate,nullptr);
                state.rim=nullptr; state.rimGeometry=nullptr; state.rimFill=nullptr; state.rimThemeReady=false;
                if(!held) { BlockStatePlate(state); return; }
            }
            if(!state.rim && !Hosting::ElementCompositionPreview::GetElementChildVisual(plate)) {
                state.rim=ElevationPlate(Hosting::ElementCompositionPreview::GetElementVisual(plate),
                                         state.rimGeometry,state.rimFill,theme==ElementTheme::Dark,states);
                if (LiquidButtonsActive(root) ||
                    (TravellingHighlightActive(root) && !(states.active || states.attention)))
                    state.rim.Opacity(0.f);
                state.rimTheme=theme; state.rimThemeReady=true;
                Hosting::ElementCompositionPreview::SetElementChildVisual(plate,state.rim);
            }
            if(state.rim) {
                float r=float(std::max(0.0,ButtonClipRadius(plate.ActualWidth()-0.5,plate.ActualHeight()-0.5,look.corner)-0.25));
                state.rimGeometry.CornerRadius({r,r});
                state.rimFill.Color(ElevationFill(theme==ElementTheme::Dark,states));
            }
        }
        ApplyPlateAppearance(root,state,state.fillHidden,look.highContrast,look.elevation);
        auto transform=root.dock.background.TransformToVisual(parent);
        auto slot=Controls::Primitives::LayoutInformation::GetLayoutSlot(plate);
        if(slot.Height<=0) return;
        double top=transform.TransformPoint({0,float(look.band.top)}).Y-slot.Y;
        double bottom=transform.TransformPoint(
            {0,float(root.dock.background.ActualHeight()-look.band.bottom)}).Y-slot.Y;
        if(state.trayHighlight) {
            ApplyPlateProperty(state,PlateProperty::MaxHeight,winrt::box_value(double(INFINITY)),plate.MaxHeight()!=INFINITY);
            ApplyPlateProperty(state,PlateProperty::MinHeight,winrt::box_value(0.0),plate.MinHeight()!=0);
        } else {
            top=std::clamp(top,0.0,double(slot.Height));
            bottom=std::clamp(bottom,top,double(slot.Height));
        }
        if(bottom-top<1) return;
        if(!state.layoutOwned) {
            for(size_t i=0;i<std::size(kPlateLayoutSlots);++i)
                state.originalLayout[i]=ReadPlateLocalValue(plate,PlateTemplateValues::Property(kPlateLayoutSlots[i]),
                                                            state.layoutBindings[i]);
            state.layoutOwned=true;
        }
        auto margin=plate.Margin();
        // Keep the whole native slot occupied. Dropping the bottom remainder
        // shrinks auto-sized parents, feeding their changed position back into
        // the next inset calculation and repeatedly invalidating XAML layout.
        // XAML stores these dimensions as floats although WinRT exposes doubles.
        // Cache that same precision: a double subtraction can otherwise differ
        // from every readback and restart layout indefinitely.
        state.appliedMargin={margin.Left,float(top),margin.Right,float(double(slot.Height)-bottom)};
        state.appliedHeight=float(bottom-top);
        ApplyPlateProperty(state,PlateProperty::Margin,winrt::box_value(state.appliedMargin),plate.Margin()!=state.appliedMargin);
        ApplyPlateProperty(state,PlateProperty::Height,winrt::box_value(state.appliedHeight),plate.Height()!=state.appliedHeight);
        ApplyPlateProperty(state,PlateProperty::VerticalAlignment,winrt::box_value(VerticalAlignment::Top),
                           plate.VerticalAlignment()!=VerticalAlignment::Top);
        if (!look.glass) return;
        if (!state.clip && plate.Clip()) return;
        if (state.clip) {
            auto currentClip =
                state.visual ? state.visual.Clip() : nullptr;
            if (state.visual && !currentClip) {
                state.visual.Clip(state.clip);
            } else if (currentClip != state.clip) {
                BlockStatePlate(state);
                return;
            }
        }
        auto rect = PlanVerticalClip(
            plate.ActualWidth(), plate.ActualHeight(), 0, plate.ActualHeight());
        if (rect.Width <= 0 || rect.Height <= 0) return;
        if (!state.clip) {
            state.visual =
                Hosting::ElementCompositionPreview::GetElementVisual(plate);
            if (state.visual.Clip()) {
                return;
            }
            state.clipGeometry =
                state.visual.Compositor().CreateRoundedRectangleGeometry();
            state.clip = state.visual.Compositor().CreateGeometricClip(
                state.clipGeometry);
            state.visual.Clip(state.clip);
            state.clipBounds = state.visual.Compositor().CreatePropertySet();
            state.clipBounds.InsertScalar(L"height",rect.Height);
            auto size = state.visual.Compositor().CreateExpressionAnimation(
                L"Vector2(Max(0, plate.Size.X), bounds.height)");
            size.SetReferenceParameter(L"plate",state.visual);
            size.SetReferenceParameter(L"bounds",state.clipBounds);
            state.clipGeometry.StartAnimation(L"Size",size);
        }
        float radius = static_cast<float>(ButtonClipRadius(rect.Width,rect.Height,look.corner));
        state.clipGeometry.Offset({rect.X, rect.Y});
        if (state.clipBounds) state.clipBounds.InsertScalar(L"height",rect.Height);
        state.clipGeometry.Size({rect.Width, rect.Height});
        state.clipGeometry.CornerRadius({radius,radius});
    } catch (...) {
        BlockStatePlate(state);
        Wh_Log(L"[UWITEM] state plate unavailable hr=%08X",
               winrt::to_hresult().value);
    }
}

void PrepareStatePlates(Root& root, FrameworkElement const& buttons,
                        FrameworkElement const& tray, Measurements const& m) {
    auto buttonInsets=m.plateInsets();
    auto trayInsets=m.trayPlateInsets();
    std::vector<Controls::Border> plates;
    CollectStatePlates(buttons, plates);
    std::vector<Controls::Border> trayPlates;
    CollectStatePlates(tray,trayPlates);
    plates.insert(plates.end(),trayPlates.begin(),trayPlates.end());
    std::erase_if(root.statePlates, [&](auto& state) {
        if (std::find(plates.begin(), plates.end(), state.element) !=
            plates.end())
            return false;
        RestoreStatePlate(state);
        return true;
    });
    for (auto const& plate : plates) {
        auto state = std::find_if(
            root.statePlates.begin(), root.statePlates.end(),
            [&](auto const& value) { return value.element == plate; });
        if (state == root.statePlates.end()) {
            root.statePlates.push_back({plate});
            state = root.statePlates.end() - 1;
        }
        state->trayHighlight=std::find(trayPlates.begin(),trayPlates.end(),plate)!=trayPlates.end();
        if(state->trayHighlight) {
            state->systemButton=false;
            EnsurePlateTemplate(*state);
            if(!state->templateValues) continue;
            state->buttonOwner=CanonicalIdentity(state->templateValues->control);
            if(!state->trayStates) {
                state->trayStates=std::make_shared<ButtonStateObserver>();
                state->trayStates->Attach(state->templateValues->control,state->buttonOwner);
            }
            PrepareStatePlate(root,*state,TrayPlateLook(trayInsets));
            continue;
        }
        FrameworkElement owner{nullptr};
        Controls::Control fallbackControl{nullptr};
        bool skipSystemButton=false;
        auto node=plate.as<FrameworkElement>();
        for (unsigned depth=0; node && depth<16; ++depth) {
            auto cls=winrt::get_class_name(node);
            if (cls==L"Taskbar.TaskListButton") { owner=node; break; }
            if (cls==L"Taskbar.SearchBoxLaunchListButton" || cls==L"SearchUx.SearchUI.SearchPillButton")
                skipSystemButton=true;
            if (!fallbackControl && node!=plate) fallbackControl=node.try_as<Controls::Control>();
            node=Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>();
        }
        if (owner) {
            state->systemButton=false;
            state->trayStates.reset();
            state->buttonOwner=CanonicalIdentity(owner);
            auto source=std::find_if(root.sources.begin(),root.sources.end(),
                [&](auto const& value) { return value.identity==state->buttonOwner; });
            if(source!=root.sources.end() && source->included && !source->plate &&
               plate.Name()==L"BackgroundElement")
                source->plate=plate;
        } else {
            state->systemButton=false;
            state->buttonOwner=0;
            if (!skipSystemButton) {
                EnsurePlateTemplate(*state);
                auto control=(state->templateValues && state->templateValues->control)
                    ? state->templateValues->control : fallbackControl;
                if (control) {
                    auto cls=winrt::get_class_name(control);
                    bool broken=Media::VisualTreeHelper::GetChildrenCount(control)>0 &&
                        HasBrokenVisualStateGroups(
                            Media::VisualTreeHelper::GetChild(control,0).try_as<FrameworkElement>());
                    if (!broken && cls!=L"Taskbar.SearchBoxLaunchListButton" &&
                        cls!=L"SearchUx.SearchUI.SearchPillButton") {
                        state->systemButton=true;
                        state->buttonOwner=CanonicalIdentity(control);
                        if (!state->trayStates) {
                            auto sibling=std::find_if(root.statePlates.begin(),root.statePlates.end(),
                                [&](auto const& other) {
                                    return &other!=&*state && other.systemButton &&
                                           other.buttonOwner==state->buttonOwner && other.trayStates;
                                });
                            if (sibling!=root.statePlates.end()) {
                                state->trayStates=sibling->trayStates;
                            } else {
                                state->trayStates=std::make_shared<ButtonStateObserver>();
                                state->trayStates->Attach(control,state->buttonOwner);
                            }
                        }
                    }
                }
            }
            if (!state->systemButton) state->trayStates.reset();
        }
        PrepareStatePlate(root, *state, ButtonPlateLook(buttonInsets, false));
    }
}

bool BrushHasAlpha(Media::Brush const& brush) {
    if (!brush || brush.Opacity() <= 0.01) return false;
    if (auto solid = brush.try_as<Media::SolidColorBrush>()) return solid.Color().A > 0;
    if (auto gradient = brush.try_as<Media::LinearGradientBrush>()) {
        for (auto const& stop : gradient.GradientStops())
            if (stop.Color().A > 0) return true;
        return false;
    }
    return true;
}

bool WidgetSurfaceBrushProps(FrameworkElement const& element, DependencyProperty& bgProp, DependencyProperty& borderProp) {
    bgProp = nullptr;
    borderProp = nullptr;
    if (!element) return false;
    if (element.try_as<Controls::Border>()) {
        bgProp = Controls::Border::BackgroundProperty();
        borderProp = Controls::Border::BorderBrushProperty();
        return true;
    }
    if (element.try_as<Controls::ContentPresenter>()) {
        bgProp = Controls::ContentPresenter::BackgroundProperty();
        borderProp = Controls::ContentPresenter::BorderBrushProperty();
        return true;
    }
    if (element.try_as<Controls::Panel>()) {
        bgProp = Controls::Panel::BackgroundProperty();
        return true;
    }
    return false;
}

bool WidgetInsideDock(Root const& root, FrameworkElement const& element) {
    if (!element || !root.dock.background || element.Visibility() != Visibility::Visible) return false;
    double w = element.ActualWidth(), h = element.ActualHeight();
    if (w <= 2 || h <= 2) return false;
    try {
        auto transform = element.TransformToVisual(root.dock.background);
        auto tl = transform.TransformPoint({0, 0});
        auto br = transform.TransformPoint({float(w), float(h)});
        if (!std::isfinite(tl.X) || !std::isfinite(tl.Y) || !std::isfinite(br.X) || !std::isfinite(br.Y)) return false;
        double cx = (tl.X + br.X) * 0.5, cy = (tl.Y + br.Y) * 0.5;
        double left = 0, top = 0, right = root.dock.background.ActualWidth(), bottom = root.dock.background.ActualHeight();
        if (root.dock.geometry) {
            auto off = root.dock.geometry.Offset();
            auto sz = root.dock.geometry.Size();
            if (sz.x > 0 && sz.y > 0) {
                left = off.x; top = off.y; right = off.x + sz.x; bottom = off.y + sz.y;
            }
        }
        return cx >= left - 2 && cx <= right + 2 && cy >= top - 2 && cy <= bottom + 2;
    } catch (...) {
        return false;
    }
}

struct WidgetSurfaceGuard : std::enable_shared_from_this<WidgetSurfaceGuard> {
    uintptr_t owner{};
    Root::WidgetPlate::Kind kind{Root::WidgetPlate::Kind::Generic};
    FrameworkElement hitElement{nullptr};
    FrameworkElement surfaceElement{nullptr};
    FrameworkElement companionBg{nullptr};
    DependencyProperty bgProp{nullptr};
    DependencyProperty borderProp{nullptr};
    bool hovered{}, pressed{}, wantsSurface{}, companionVisible{};
    bool suppressed{}, updating{};
    bool opacityOwned{}, companionOpacityOwned{}, brushOwned{}, transitionOwned{}, ptrAttached{};
    double originalOpacity{1.0}, originalCompanionOpacity{1.0};
    winrt::Windows::Foundation::IInspectable originalBg{nullptr}, originalBorder{nullptr};
    Data::Binding originalBgBinding{nullptr}, originalBorderBinding{nullptr};
    BrushTransition originalTransition{nullptr};
    Media::SolidColorBrush transparentBrush{nullptr};
    std::shared_ptr<PlateTemplateValues> templateValues;
    winrt::Windows::Foundation::IInspectable ptrEntered{nullptr}, ptrExited{nullptr},
        ptrPressed{nullptr}, ptrReleased{nullptr}, ptrCanceled{nullptr};
    int64_t bgToken{-1}, borderToken{-1}, opacityToken{-1}, compVisToken{-1}, compOpToken{-1}, compBgToken{-1};
    std::vector<std::pair<VisualStateGroup, VisualStateGroup::CurrentStateChanged_revoker>> vsmChanged;

    bool IsOpacityMode() const { return kind == Root::WidgetPlate::Kind::MediaCard; }

    bool HasCardOutline() const {
        if (kind != Root::WidgetPlate::Kind::GenericCard || !borderProp || !surfaceElement) return false;
        auto border = surfaceElement.try_as<Controls::Border>();
        if (!border) return false;
        auto t = border.BorderThickness();
        return (t.Left > 0 || t.Top > 0 || t.Right > 0 || t.Bottom > 0) &&
               BrushHasAlpha(surfaceElement.GetValue(borderProp).try_as<Media::Brush>());
    }

    void ApplyBrushSuppression() {
        if (!surfaceElement || !bgProp) return;
        if (!transparentBrush) transparentBrush = Media::SolidColorBrush({0, 0, 0, 0});
        updating = true;
        struct Reset { bool& flag; ~Reset() { flag = false; } } reset{updating};
        try {
            if (!brushOwned) {
                auto currentBg = surfaceElement.GetValue(bgProp).try_as<Media::Brush>();
                if (currentBg != transparentBrush) wantsSurface = BrushHasAlpha(currentBg) || HasCardOutline();
                originalBg = ReadPlateLocalValue(surfaceElement, bgProp, originalBgBinding);
                if (borderProp) originalBorder = ReadPlateLocalValue(surfaceElement, borderProp, originalBorderBinding);
                brushOwned = true;
            }
            if (auto border = surfaceElement.try_as<Controls::Border>(); border && !transitionOwned) {
                originalTransition = border.BackgroundTransition();
                transitionOwned = true;
                if (originalTransition) border.BackgroundTransition(nullptr);
            }
            if (templateValues && templateValues->Managed(PlateProperty::Background)) {
                if (surfaceElement.GetValue(bgProp).try_as<Media::Brush>() != transparentBrush ||
                    !templateValues->Applied(PlateProperty::Background))
                    templateValues->Apply(PlateProperty::Background, transparentBrush);
                if (borderProp && templateValues->Managed(PlateProperty::BorderBrush) &&
                    (surfaceElement.GetValue(borderProp).try_as<Media::Brush>() != transparentBrush ||
                     !templateValues->Applied(PlateProperty::BorderBrush)))
                    templateValues->Apply(PlateProperty::BorderBrush, transparentBrush);
            } else {
                if (surfaceElement.GetValue(bgProp).try_as<Media::Brush>() != transparentBrush)
                    surfaceElement.SetValue(bgProp, transparentBrush);
                if (borderProp && surfaceElement.GetValue(borderProp).try_as<Media::Brush>() != transparentBrush)
                    surfaceElement.SetValue(borderProp, transparentBrush);
            }
        } catch (...) {
            Wh_Log(L"[UWWIDGET] brush suppress failed hr=%08X", winrt::to_hresult().value);
        }
    }

    void RestoreBrushSuppression() {
        if (!surfaceElement) return;
        updating = true;
        struct Reset { bool& flag; ~Reset() { flag = false; } } reset{updating};
        try {
            if (transitionOwned) {
                if (auto border = surfaceElement.try_as<Controls::Border>())
                    border.BackgroundTransition(originalTransition);
                originalTransition = nullptr;
                transitionOwned = false;
            }
            if (templateValues) {
                templateValues->Remove(PlateProperty::Background);
                templateValues->Remove(PlateProperty::BorderBrush);
            }
            if (brushOwned && bgProp) {
                if (!templateValues || !templateValues->Managed(PlateProperty::Background)) {
                    auto restoreProp = [&](DependencyProperty const& prop,
                                           winrt::Windows::Foundation::IInspectable const& orig,
                                           Data::Binding const& binding) {
                        if (!prop) return;
                        auto cur = surfaceElement.GetValue(prop);
                        auto loc = surfaceElement.ReadLocalValue(prop);
                        if (cur != transparentBrush && loc != transparentBrush) return;
                        if (binding) surfaceElement.SetBinding(prop, binding);
                        else if (!orig || orig == DependencyProperty::UnsetValue()) surfaceElement.ClearValue(prop);
                        else surfaceElement.SetValue(prop, orig);
                    };
                    restoreProp(bgProp, originalBg, originalBgBinding);
                    restoreProp(borderProp, originalBorder, originalBorderBinding);
                }
                originalBg = nullptr; originalBorder = nullptr;
                originalBgBinding = nullptr; originalBorderBinding = nullptr;
                brushOwned = false;
            }
        } catch (...) {
            Wh_Log(L"[UWWIDGET] brush restore failed hr=%08X", winrt::to_hresult().value);
        }
    }

    void ApplyOpacitySuppression() {
        updating = true;
        struct Reset { bool& flag; ~Reset() { flag = false; } } reset{updating};
        try {
            if (surfaceElement) {
                if (!opacityOwned) {
                    originalOpacity = surfaceElement.Opacity();
                    opacityOwned = true;
                }
                if (surfaceElement.Opacity() != 0.0) surfaceElement.Opacity(0.0);
            }
            if (companionBg) {
                companionVisible = companionBg.Visibility() == Visibility::Visible;
                if (!companionOpacityOwned) {
                    originalCompanionOpacity = companionBg.Opacity();
                    companionOpacityOwned = true;
                }
                if (companionBg.Opacity() != 0.0) companionBg.Opacity(0.0);
            }
        } catch (...) {
            Wh_Log(L"[UWWIDGET] opacity suppress failed hr=%08X", winrt::to_hresult().value);
        }
    }

    void RestoreOpacitySuppression() {
        updating = true;
        struct Reset { bool& flag; ~Reset() { flag = false; } } reset{updating};
        try {
            if (opacityOwned && surfaceElement) {
                if (surfaceElement.Opacity() == 0.0) surfaceElement.Opacity(originalOpacity);
                opacityOwned = false;
            }
            if (companionOpacityOwned && companionBg) {
                if (companionBg.Opacity() == 0.0) companionBg.Opacity(originalCompanionOpacity);
                companionOpacityOwned = false;
            }
        } catch (...) {
            Wh_Log(L"[UWWIDGET] opacity restore failed hr=%08X", winrt::to_hresult().value);
        }
    }

    void SetSuppressed(bool enable) {
        if (suppressed == enable) {
            if (enable) {
                if (IsOpacityMode()) ApplyOpacitySuppression();
                else ApplyBrushSuppression();
            }
            return;
        }
        suppressed = enable;
        if (enable) {
            if (IsOpacityMode()) ApplyOpacitySuppression();
            else ApplyBrushSuppression();
        } else {
            if (IsOpacityMode()) RestoreOpacitySuppression();
            else RestoreBrushSuppression();
        }
    }

    void AttachVsm(FrameworkElement const& node, unsigned depth = 4) {
        if (!node || !depth) return;
        if (!HasBrokenVisualStateGroups(node))
            for (auto const& group : VisualStateManager::GetVisualStateGroups(node)) {
                if (std::wstring_view(group.Name()).starts_with(L"UWPlate_")) continue;
                vsmChanged.emplace_back(group, group.CurrentStateChanged(winrt::auto_revoke,
                    [weak = weak_from_this()](auto const&, VisualStateChangedEventArgs const&) {
                        if (auto self = weak.lock()) {
                            if (self->updating || g_stopping) return;
                            if (self->suppressed && !self->IsOpacityMode()) self->ApplyBrushSuppression();
                        }
                    }));
            }
        int count = Media::VisualTreeHelper::GetChildrenCount(node);
        for (int i = 0; i < count; ++i)
            AttachVsm(Media::VisualTreeHelper::GetChild(node, i).try_as<FrameworkElement>(), depth - 1);
    }

    void Attach(uintptr_t id, Root::WidgetPlate::Kind widgetKind, FrameworkElement const& hit,
                FrameworkElement const& surface, FrameworkElement const& companion) {
        owner = id;
        kind = widgetKind;
        hitElement = hit;
        surfaceElement = surface;
        companionBg = companion;
        if (IsOpacityMode()) {
            if (surfaceElement) {
                opacityToken = surfaceElement.RegisterPropertyChangedCallback(UIElement::OpacityProperty(),
                    [weak = weak_from_this()](auto const&, auto const&) {
                        if (auto self = weak.lock()) {
                            if (self->updating || !self->suppressed || g_stopping) return;
                            try {
                                double cur = self->surfaceElement.Opacity();
                                if (cur > 0.001) self->originalOpacity = cur;
                                self->ApplyOpacitySuppression();
                            } catch (...) {}
                        }
                    });
            }
            if (companionBg) {
                companionVisible = companionBg.Visibility() == Visibility::Visible;
                compVisToken = companionBg.RegisterPropertyChangedCallback(UIElement::VisibilityProperty(),
                    [weak = weak_from_this()](auto const&, auto const&) {
                        if (auto self = weak.lock()) {
                            if (g_stopping) return;
                            try {
                                bool vis = self->companionBg.Visibility() == Visibility::Visible;
                                if (vis != self->companionVisible) {
                                    self->companionVisible = vis;
                                    RequestItemStateRefresh(self->owner);
                                }
                            } catch (...) {}
                        }
                    });
                compOpToken = companionBg.RegisterPropertyChangedCallback(UIElement::OpacityProperty(),
                    [weak = weak_from_this()](auto const&, auto const&) {
                        if (auto self = weak.lock()) {
                            if (self->updating || !self->suppressed || g_stopping) return;
                            try {
                                double cur = self->companionBg.Opacity();
                                if (cur > 0.001) self->originalCompanionOpacity = cur;
                                self->ApplyOpacitySuppression();
                            } catch (...) {}
                        }
                    });
                if (companionBg.try_as<Controls::Border>()) {
                    compBgToken = companionBg.RegisterPropertyChangedCallback(Controls::Border::BackgroundProperty(),
                        [weak = weak_from_this()](auto const&, auto const&) {
                            if (auto self = weak.lock(); self && !g_stopping) RequestItemStateRefresh(self->owner);
                        });
                }
            }
            return;
        }
        if (WidgetSurfaceBrushProps(surfaceElement, bgProp, borderProp)) {
            try {
                wantsSurface = BrushHasAlpha(surfaceElement.GetValue(bgProp).try_as<Media::Brush>()) || HasCardOutline();
            } catch (...) {}
            bgToken = surfaceElement.RegisterPropertyChangedCallback(bgProp,
                [weak = weak_from_this()](auto const&, auto const&) {
                    if (auto self = weak.lock()) {
                        if (self->updating || !self->surfaceElement || g_stopping ||
                            (self->templateValues && self->templateValues->updating)) return;
                        try {
                            auto cur = self->surfaceElement.GetValue(self->bgProp).try_as<Media::Brush>();
                            if (cur == self->transparentBrush) return;
                            if (self->brushOwned)
                                self->originalBg = ReadPlateLocalValue(self->surfaceElement, self->bgProp, self->originalBgBinding);
                            bool nextWants = BrushHasAlpha(cur);
                            if (self->suppressed) self->ApplyBrushSuppression();
                            if (nextWants != self->wantsSurface) {
                                self->wantsSurface = nextWants;
                                RequestItemStateRefresh(self->owner);
                            }
                        } catch (...) {}
                    }
                });
            if (borderProp) {
                borderToken = surfaceElement.RegisterPropertyChangedCallback(borderProp,
                    [weak = weak_from_this()](auto const&, auto const&) {
                        if (auto self = weak.lock()) {
                            if (self->updating || !self->surfaceElement || g_stopping) return;
                            try {
                                auto cur = self->surfaceElement.GetValue(self->borderProp).try_as<Media::Brush>();
                                if (cur == self->transparentBrush) return;
                                if (self->brushOwned)
                                    self->originalBorder = ReadPlateLocalValue(self->surfaceElement, self->borderProp, self->originalBorderBinding);
                                if (self->suppressed) self->ApplyBrushSuppression();
                            } catch (...) {}
                        }
                    });
            }
        }
        if (kind == Root::WidgetPlate::Kind::MediaButton || kind == Root::WidgetPlate::Kind::Generic) {
            if (auto border = surfaceElement.try_as<Controls::Border>())
                templateValues = PlateTemplateValues::Create(border);
            AttachVsm(hitElement);
        }
        if (hitElement && (kind == Root::WidgetPlate::Kind::TrayAgenda ||
                           kind == Root::WidgetPlate::Kind::Generic ||
                           kind == Root::WidgetPlate::Kind::GenericCard)) {
            auto setPtr = [weak = weak_from_this()](bool isHover, bool isPress, bool updateHover, bool updatePress) {
                return winrt::box_value(Input::PointerEventHandler(
                    [weak, isHover, isPress, updateHover, updatePress](auto const&, auto const&) {
                        if (auto self = weak.lock(); self && !g_stopping) {
                            bool changed = false;
                            if (updateHover && self->hovered != isHover) { self->hovered = isHover; changed = true; }
                            if (updatePress && self->pressed != isPress) { self->pressed = isPress; changed = true; }
                            if (changed) RequestItemStateRefresh(self->owner);
                        }
                    }));
            };
            ptrEntered = setPtr(true, false, true, false);
            ptrExited = setPtr(false, false, true, true);
            ptrPressed = setPtr(true, true, true, true);
            ptrReleased = setPtr(true, false, false, true);
            ptrCanceled = setPtr(false, false, true, true);
            try {
                hitElement.AddHandler(UIElement::PointerEnteredEvent(), ptrEntered, true);
                hitElement.AddHandler(UIElement::PointerExitedEvent(), ptrExited, true);
                hitElement.AddHandler(UIElement::PointerPressedEvent(), ptrPressed, true);
                hitElement.AddHandler(UIElement::PointerReleasedEvent(), ptrReleased, true);
                hitElement.AddHandler(UIElement::PointerCanceledEvent(), ptrCanceled, true);
                ptrAttached = true;
            } catch (...) {
                Wh_Log(L"[UWWIDGET] pointer attach failed hr=%08X", winrt::to_hresult().value);
            }
        }
    }

    void Restore() noexcept {
        suppressed = false;
        vsmChanged.clear();
        if (ptrAttached && hitElement) {
            try {
                hitElement.RemoveHandler(UIElement::PointerEnteredEvent(), ptrEntered);
                hitElement.RemoveHandler(UIElement::PointerExitedEvent(), ptrExited);
                hitElement.RemoveHandler(UIElement::PointerPressedEvent(), ptrPressed);
                hitElement.RemoveHandler(UIElement::PointerReleasedEvent(), ptrReleased);
                hitElement.RemoveHandler(UIElement::PointerCanceledEvent(), ptrCanceled);
            } catch (...) {}
            ptrAttached = false;
        }
        if (surfaceElement) {
            try {
                if (bgToken >= 0 && bgProp) surfaceElement.UnregisterPropertyChangedCallback(bgProp, bgToken);
                if (borderToken >= 0 && borderProp) surfaceElement.UnregisterPropertyChangedCallback(borderProp, borderToken);
                if (opacityToken >= 0) surfaceElement.UnregisterPropertyChangedCallback(UIElement::OpacityProperty(), opacityToken);
            } catch (...) {}
        }
        if (companionBg) {
            try {
                if (compVisToken >= 0) companionBg.UnregisterPropertyChangedCallback(UIElement::VisibilityProperty(), compVisToken);
                if (compOpToken >= 0) companionBg.UnregisterPropertyChangedCallback(UIElement::OpacityProperty(), compOpToken);
                if (compBgToken >= 0) companionBg.UnregisterPropertyChangedCallback(Controls::Border::BackgroundProperty(), compBgToken);
            } catch (...) {}
        }
        bgToken = borderToken = opacityToken = compVisToken = compOpToken = compBgToken = -1;
        if (IsOpacityMode()) RestoreOpacitySuppression();
        else RestoreBrushSuppression();
        templateValues.reset();
        hitElement = nullptr;
        surfaceElement = nullptr;
        companionBg = nullptr;
    }

    ~WidgetSurfaceGuard() { Restore(); }
};

void RestoreWidgetPlate(Root::WidgetPlate& widget) {
    widget.states.reset();
    if (widget.guard) widget.guard->Restore();
    widget.guard.reset();
    widget.hitElement = nullptr;
    widget.surfaceElement = nullptr;
    widget.companionBg = nullptr;
    widget.stateRefreshPending = false;
}

void RestoreWidgetPlates(Root& root) {
    for (auto& widget : root.widgetPlates) RestoreWidgetPlate(widget);
    root.widgetPlates.clear();
}

void SyncWidgetSuppression(Root& root) {
    bool liquidOwned = LiquidButtonsActive(root);
    bool hoverOwned = TravellingHighlightActive(root);
    for (auto& widget : root.widgetPlates) {
        if (!widget.guard) continue;
        bool inside = WidgetInsideDock(root, widget.surfaceElement);
        bool hoveredHere = hoverOwned && root.hover.widget && root.hover.widget == widget.surfaceElement &&
                           (root.hover.live || root.pointerOver);
        widget.guard->SetSuppressed(inside && (liquidOwned || hoveredHere));
    }
}

FrameworkElement FindNamedDescendant(FrameworkElement const& parent, std::wstring_view target, unsigned depth = 12) {
    if (!parent || !depth) return nullptr;
    if (std::wstring_view(parent.Name()) == target) return parent;
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (auto found = FindNamedDescendant(child, target, depth - 1)) return found;
    }
    return nullptr;
}

bool HasStatePlateDescendant(FrameworkElement const& parent, unsigned depth = 6) {
    if (!parent || !depth) return false;
    if (auto b = parent.try_as<Controls::Border>(); b && b.Name() == L"BackgroundElement") return true;
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (child && HasStatePlateDescendant(child, depth - 1)) return true;
    }
    return false;
}

bool IsNativeTaskbarClass(std::wstring_view cls) {
    return cls.starts_with(L"Taskbar.") || cls.starts_with(L"SystemTray.") || cls.starts_with(L"SearchUx.");
}

bool HasNativeTaskbarDescendant(FrameworkElement const& parent, unsigned depth = 4) {
    if (!parent || !depth) return false;
    int count = Media::VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(parent, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (IsNativeTaskbarClass(std::wstring_view(winrt::get_class_name(child)))) return true;
        if (HasNativeTaskbarDescendant(child, depth - 1)) return true;
    }
    return false;
}

bool HasVisibleCardSurface(FrameworkElement const& element, std::vector<Root::WidgetPlate> const& existing) {
    for (auto const& item : existing)
        if (item.surfaceElement == element && item.guard && (item.guard->wantsSurface || item.guard->brushOwned))
            return true;
    DependencyProperty bgProp{nullptr}, borderProp{nullptr};
    if (!WidgetSurfaceBrushProps(element, bgProp, borderProp)) return false;
    try {
        if (bgProp && BrushHasAlpha(element.GetValue(bgProp).try_as<Media::Brush>())) return true;
        if (auto border = element.try_as<Controls::Border>(); border && borderProp) {
            auto t = border.BorderThickness();
            if ((t.Left > 0 || t.Top > 0 || t.Right > 0 || t.Bottom > 0) &&
                BrushHasAlpha(element.GetValue(borderProp).try_as<Media::Brush>()))
                return true;
        }
    } catch (...) {}
    return false;
}

struct DiscoveredWidget {
    Root::WidgetPlate::Kind kind{Root::WidgetPlate::Kind::Generic};
    FrameworkElement hitElement{nullptr};
    FrameworkElement surfaceElement{nullptr};
    FrameworkElement companionBg{nullptr};
    bool inTray{};
};

void CollectWidgetCandidates(FrameworkElement const& container, bool inTray, ModOverrideMode mode,
                             double maxCardWidth, std::vector<Root::WidgetPlate> const& existing,
                             std::vector<DiscoveredWidget>& out, unsigned depth = 6, bool rootLevel = true,
                             bool insideCard = false) {
    if (!container || !depth || mode == ModOverrideMode::Off) return;
    bool aggressive = mode == ModOverrideMode::Aggressive;
    int count = Media::VisualTreeHelper::GetChildrenCount(container);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(container, i).try_as<FrameworkElement>();
        if (!child) continue;
        auto name = child.Name();
        std::wstring_view nameView = name;
        if (nameView == L"TrayAgenda_Widget") {
            if (auto btn = child.try_as<Controls::Button>()) {
                if (auto border = btn.Content().try_as<Controls::Border>())
                    out.push_back({Root::WidgetPlate::Kind::TrayAgenda, btn, border, nullptr, inTray});
            }
            continue;
        }
        if (nameView == L"FluentMediaBar") {
            auto outer = FindNamedDescendant(child, L"FluentMedia_OuterBorder", 4);
            auto bg = FindNamedDescendant(child, L"FluentMedia_Background", 4);
            if (outer) out.push_back({Root::WidgetPlate::Kind::MediaCard, outer, outer, bg, inTray});
            if (auto panel = FindNamedDescendant(child, L"FluentMedia_PanelGrid", 4)) {
                auto collectMediaButtons = [&](auto&& self, FrameworkElement const& node, unsigned d) -> void {
                    if (!node || !d) return;
                    if (auto btn = node.try_as<Controls::Button>()) {
                        std::wstring_view bn = btn.Name();
                        if (bn.starts_with(L"FluentMedia_") && bn != L"FluentMedia_OuterBorder") {
                            if (Media::VisualTreeHelper::GetChildrenCount(btn) > 0) {
                                if (auto tmplRoot = Media::VisualTreeHelper::GetChild(btn, 0).try_as<Controls::Border>())
                                    out.push_back({Root::WidgetPlate::Kind::MediaButton, btn, tmplRoot, nullptr, inTray});
                            }
                            return;
                        }
                    }
                    int n = Media::VisualTreeHelper::GetChildrenCount(node);
                    for (int k = 0; k < n; ++k)
                        self(self, Media::VisualTreeHelper::GetChild(node, k).try_as<FrameworkElement>(), d - 1);
                };
                collectMediaButtons(collectMediaButtons, panel, 6);
            }
            continue;
        }
        if (nameView == L"TaskbarFrameRepeater" || nameView == L"ShowDesktopStack" ||
            nameView == L"NotificationAreaIcons" || nameView == L"ControlCenterButton" ||
            nameView == L"NotificationCenterButton" || nameView == L"TaskbarBackground")
            continue;
        auto cls = winrt::get_class_name(child);
        if (IsNativeTaskbarClass(std::wstring_view(cls))) continue;
        if (auto btn = child.try_as<Controls::Primitives::ButtonBase>()) {
            if (!HasStatePlateDescendant(btn)) {
                FrameworkElement surface{nullptr};
                if (auto contentBorder = btn.Content().try_as<Controls::Border>()) {
                    surface = contentBorder;
                } else if (Media::VisualTreeHelper::GetChildrenCount(btn) > 0) {
                    auto tmpl = Media::VisualTreeHelper::GetChild(btn, 0).try_as<FrameworkElement>();
                    DependencyProperty bgP{nullptr}, bdP{nullptr};
                    if (WidgetSurfaceBrushProps(tmpl, bgP, bdP)) surface = tmpl;
                }
                if (surface)
                    out.push_back({Root::WidgetPlate::Kind::Generic, btn, surface, nullptr, inTray});
            }
            continue;
        }
        bool isContainer = bool(child.try_as<Controls::Panel>()) || bool(child.try_as<Controls::Border>()) ||
                           bool(child.try_as<Controls::ContentPresenter>());
        bool childIsCard = false;
        if (aggressive && !insideCard && isContainer && nameView != L"RootGrid" && nameView != L"SystemTrayFrameGrid") {
            double w = child.ActualWidth(), h = child.ActualHeight();
            if (child.Visibility() == Visibility::Visible && w >= 16 && h >= 16 &&
                (maxCardWidth <= 0 || w < maxCardWidth) &&
                HasVisibleCardSurface(child, existing) &&
                !HasStatePlateDescendant(child) && !HasNativeTaskbarDescendant(child)) {
                out.push_back({Root::WidgetPlate::Kind::GenericCard, child, child, nullptr, inTray});
                childIsCard = true;
            }
        }
        if ((aggressive || rootLevel) && (isContainer || (aggressive && child.try_as<Controls::UserControl>())))
            CollectWidgetCandidates(child, inTray, mode, maxCardWidth, existing, out, depth - 1, false,
                                    insideCard || childIsCard);
    }
}

void PrepareWidgetPlates(Root& root, FrameworkElement const& grid, FrameworkElement const& tray) {
    if (g_modOverrideMode == ModOverrideMode::Off) {
        if (root.hover.widget) root.hover = {};
        RestoreWidgetPlates(root);
        return;
    }
    std::vector<DiscoveredWidget> found;
    double maxCardWidth = root.dock.background ? root.dock.background.ActualWidth() * 0.65 : 0.0;
    unsigned maxDepth = g_modOverrideMode == ModOverrideMode::Aggressive ? 6u : 4u;
    try {
        if (tray) {
            auto trayGrid = FindNamedDescendant(tray, L"SystemTrayFrameGrid", 6);
            CollectWidgetCandidates(trayGrid ? trayGrid : tray, true, g_modOverrideMode,
                                    maxCardWidth, root.widgetPlates, found, maxDepth);
        }
        if (grid)
            CollectWidgetCandidates(grid, false, g_modOverrideMode,
                                    maxCardWidth, root.widgetPlates, found, maxDepth);
    } catch (...) {
        Wh_Log(L"[UWWIDGET] discovery failed hr=%08X", winrt::to_hresult().value);
    }
    std::erase_if(root.widgetPlates, [&](auto& existing) {
        bool keep = std::any_of(found.begin(), found.end(), [&](auto const& item) {
            return item.hitElement == existing.hitElement && item.surfaceElement == existing.surfaceElement &&
                   item.companionBg == existing.companionBg && item.kind == existing.kind;
        });
        if (!keep) RestoreWidgetPlate(existing);
        return !keep;
    });
    for (auto const& item : found) {
        auto it = std::find_if(root.widgetPlates.begin(), root.widgetPlates.end(), [&](auto const& existing) {
            return existing.hitElement == item.hitElement && existing.surfaceElement == item.surfaceElement;
        });
        if (it == root.widgetPlates.end()) {
            Root::WidgetPlate next;
            next.identity = CanonicalIdentity(item.hitElement);
            next.kind = item.kind;
            next.hitElement = item.hitElement;
            next.surfaceElement = item.surfaceElement;
            next.companionBg = item.companionBg;
            next.inTray = item.inTray;
            if (item.kind != Root::WidgetPlate::Kind::TrayAgenda &&
                item.kind != Root::WidgetPlate::Kind::GenericCard) {
                next.states = std::make_shared<ButtonStateObserver>();
                next.states->Attach(item.hitElement, next.identity);
            }
            next.guard = std::make_shared<WidgetSurfaceGuard>();
            next.guard->Attach(next.identity, item.kind, item.hitElement, item.surfaceElement, item.companionBg);
            root.widgetPlates.push_back(std::move(next));
        } else {
            it->inTray = it->inTray || item.inTray;
            if (it->states && it->states->groups.empty() &&
                item.kind != Root::WidgetPlate::Kind::TrayAgenda &&
                item.kind != Root::WidgetPlate::Kind::GenericCard)
                it->states->Attach(item.hitElement, it->identity);
            if (it->guard && it->guard->IsOpacityMode() && it->companionBg)
                it->guard->companionVisible = it->companionBg.Visibility() == Visibility::Visible;
        }
    }
    SyncWidgetSuppression(root);
}

void RestoreStatePlates(Root& root) {
    for (auto& state : root.statePlates) RestoreStatePlate(state);
    root.statePlates.clear();
    RestoreWidgetPlates(root);
    root.hover = {};
}

using ButtonGlassSources = std::vector<std::pair<Controls::Border,uintptr_t>>;

bool CommitButtonGlass(Root& root, ButtonGlassSources const& accepted={}) {
    bool complete=true;
    bool highContrast=HighContrastActive();
    bool elevation=g_buttonElevation && !highContrast;
    bool liquidOwned=LiquidButtonsActive(root);
    bool hoverOwned=TravellingHighlightActive(root);
    for(auto& state:root.statePlates) {
        if(!state.element || state.blocked) continue;
        try {
            bool glass=g_theme!=DockTheme::Native && !highContrast &&
                std::any_of(accepted.begin(),accepted.end(),[&](auto const& source) {
                    return source.first==state.element ||
                        (source.second && source.second==state.buttonOwner);
                });
            if(!glass && state.clip) {
                PrepareStatePlate(root,state,ButtonPlateLook(root.measurements.plateInsets(),false));
            } else if(glass!=state.fillHidden) {
                ApplyPlateAppearance(root,state,glass,highContrast,elevation);
                Wh_Log(L"[UWHOVER] cover owner=%p tray=%d glass=%d",reinterpret_cast<void*>(state.buttonOwner),state.trayHighlight,glass);
            } else if(state.rim) {
                auto observer=elevation ? PlateObserver(root,state) : nullptr;
                auto states=observer ? observer->Read() : ButtonStates{};
                float targetOpacity=(!glass && !liquidOwned &&
                    (hoverOwned ? (states.active || states.attention) : ElevationShown(states))) ? 1.f : 0.f;
                if(state.rim.Opacity()!=targetOpacity) state.rim.Opacity(targetOpacity);
            }
        } catch (...) {
            complete=false;
            Wh_Log(L"[UWITEM] button appearance commit failed hr=%08X",winrt::to_hresult().value);
        }
    }
    SyncWidgetSuppression(root);
    return complete;
}

bool StillOwned(OwnedTranslation const& owned) {
    // ponytail: value comparison detects changed writes, not equal-value writes
    // or hidden animation ownership. Broader compatibility needs an ownership trace.
    return owned.element.Translation() == owned.applied;
}

void Restore(OwnedTranslation& owned) {
    if (!owned.installed) return;
    if (StillOwned(owned)) {
        owned.element.Translation(owned.original);
        auto restored = owned.element.Translation();
        Wh_Log(L"[UWPOS] restored translation element=%p value=%.3f,%.3f,%.3f verified=%d",
               winrt::get_abi(owned.element), restored.x, restored.y, restored.z,
               restored == owned.original);
    } else {
        Wh_Log(L"[UWPOS] ownership lost element=%p; external value retained",
               winrt::get_abi(owned.element));
    }
    owned.installed = false;
}

bool Prepare(FrameworkElement element, OwnedTranslation& owned) {
    if (owned.installed) {
        return owned.element == element && StillOwned(owned);
    }
    auto original = element.Translation();
    if (original != float3{}) {
        Wh_Log(L"[UWPOS] existing translation element=%p value=%.3f,%.3f,%.3f",
               winrt::get_abi(element), original.x, original.y, original.z);
        return false;
    }
    owned.element = element;
    owned.original = original;
    owned.applied = original;
    return true;
}

bool EligibleSlot(double x, double width, double host) {
    return std::isfinite(x) && std::isfinite(width) && std::isfinite(host) &&
           width > 0 && host > 0 && x >= -1 && x + width <= host + 1;
}

Root::Source::Life NextLife(Root::Source::Life current, Root::Source::Life event, bool cancelled) {
    if (event == Root::Source::Life::Active && current == Root::Source::Life::Hiding && !cancelled)
        return current;
    return event;
}

void RestoreGlass(Root& root) {
    auto& dock=root.dock;
    StopLiquid(root);
    if (!dock.material && !dock.attachedVisual) return;
    if (dock.material) for (bool stroke : {false, true}) {
        try {
            auto rectangle = stroke ? dock.stroke : dock.fill;
            Media::Brush applied = stroke ? dock.transparentStroke.as<Media::Brush>()
                                          : dock.material;
            auto original = stroke ? dock.originalStroke : dock.originalFill;
            if (rectangle.Fill() == applied) {
                if (original == DependencyProperty::UnsetValue())
                    rectangle.ClearValue(Shapes::Shape::FillProperty());
                else rectangle.SetValue(Shapes::Shape::FillProperty(), original);
                Wh_Log(L"[UWGLASS] restored %s", stroke ? L"stroke" : L"fill");
            } else Wh_Log(L"[UWGLASS] external %s retained", stroke ? L"stroke" : L"fill");
        } catch (...) { Wh_Log(L"[UWGLASS] brush restore failed hr=%08X", winrt::to_hresult().value); }
    }
    try {
        if (Hosting::ElementCompositionPreview::GetElementChildVisual(dock.background) == dock.attachedVisual)
            Hosting::ElementCompositionPreview::SetElementChildVisual(dock.background, nullptr);
    } catch (...) { Wh_Log(L"[UWGLASS] highlight detach failed hr=%08X", winrt::to_hresult().value); }
    dock.highlights = nullptr;
    dock.glassLayer = nullptr;
    dock.hoverPlate = {};
    root.hoverPointer.reset();
    root.pointerOver = false;
    dock.attachedVisual = nullptr;
    dock.material = nullptr;
    dock.transparentStroke = nullptr;
    dock.fill = nullptr;
    dock.stroke = nullptr;
    dock.originalFill = nullptr;
    dock.originalStroke = nullptr;
}

ShapeVisual GlassHighlights(CompositionGeometry const& outline,
                            DockTheme theme, bool dark, DockBorder border) {
    auto compositor = outline.Compositor();
    auto visual = compositor.CreateShapeVisual();
    visual.RelativeSizeAdjustment({1, 1});
    if (theme == DockTheme::Glass || theme == DockTheme::Frosted) {
        auto sheen = compositor.CreateLinearGradientBrush();
        sheen.StartPoint({0, 0});
        sheen.EndPoint({0, 1});
        using Color = winrt::Windows::UI::Color;
        sheen.ColorStops().Append(compositor.CreateColorGradientStop(0, Color{BYTE(dark ? 30 : 60), 255, 255, 255}));
        sheen.ColorStops().Append(compositor.CreateColorGradientStop(0.45f, Color{0, 255, 255, 255}));
        sheen.ColorStops().Append(compositor.CreateColorGradientStop(1, Color{BYTE(dark ? 24 : 14), 0, 0, 0}));
        auto rim = compositor.CreateLinearGradientBrush();
        rim.StartPoint({0, 0});
        rim.EndPoint({0.3f, 1});
        rim.ColorStops().Append(compositor.CreateColorGradientStop(0, Color{190, 255, 255, 255}));
        rim.ColorStops().Append(compositor.CreateColorGradientStop(
            0.4f, Color{45, 255, 255, 255}));
        rim.ColorStops().Append(compositor.CreateColorGradientStop(
            0.75f, Color{25, 255, 255, 255}));
        rim.ColorStops().Append(compositor.CreateColorGradientStop(1, Color{100, 255, 255, 255}));
        auto shape = compositor.CreateSpriteShape(outline);
        shape.FillBrush(sheen);
        shape.StrokeBrush(rim);
        shape.StrokeThickness(2);
        visual.Shapes().Append(shape);
    }
    if (border.width > 0) {
        auto line = compositor.CreateSpriteShape(outline);
        line.StrokeBrush(compositor.CreateColorBrush(border.color));
        line.StrokeThickness(border.width * 2);
        visual.Shapes().Append(line);
    }
    return visual;
}

bool HighContrastActive() {
    HIGHCONTRAST contrast{};
    contrast.cbSize = sizeof(contrast);
    return !SystemParametersInfo(
               SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) ||
           (contrast.dwFlags & HCF_HIGHCONTRASTON);
}

void PrepareGlass(Root& root) {
    auto& dock=root.dock;
    bool native = g_theme == DockTheme::Native;
    if ((native && g_dockBorder.width <= 0) || dock.materialBlocked || HighContrastActive() ||
        (g_theme == DockTheme::Liquid && !g_liquidShaders.Ready())) {
        RestoreGlass(root);
        return;
    }
    try {
        auto theme = dock.background.ActualTheme();
        if (dock.attachedVisual) {
            if ((dock.material && (dock.fill.Fill() != dock.material || dock.stroke.Fill() != dock.transparentStroke)) ||
                Hosting::ElementCompositionPreview::GetElementChildVisual(dock.background) != dock.attachedVisual) {
                RestoreGlass(root);
                dock.materialBlocked = true;
                Wh_Log(L"[UWGLASS] appearance ownership changed; native/external material retained");
                return;
            }
            if (dock.materialTheme == theme) return;
            RestoreGlass(root);
        }
        auto grid = Child(dock.background, L"Windows.UI.Xaml.Controls.Grid", true);
        auto fill = Child(grid, L"BackgroundFill").try_as<Shapes::Rectangle>();
        auto stroke = Child(grid, L"BackgroundStroke").try_as<Shapes::Rectangle>();
        if (!fill || !stroke || Hosting::ElementCompositionPreview::GetElementChildVisual(dock.background))
            throw winrt::hresult_error(E_NOTIMPL, L"Background tree or child visual unavailable");
        auto originalFill = fill.ReadLocalValue(Shapes::Shape::FillProperty());
        auto originalStroke = stroke.ReadLocalValue(Shapes::Shape::FillProperty());
        for (auto const& value : {originalFill, originalStroke})
            if (value && value != DependencyProperty::UnsetValue() && !value.try_as<Media::Brush>())
                throw winrt::hresult_error(E_NOTIMPL, L"Background brush binding retained");
        bool dark = theme == ElementTheme::Dark;
        bool frosted = g_theme == DockTheme::Frosted;
        Media::SolidColorBrush transparent(
            winrt::Windows::UI::Color{0, 0, 0, 0});
        Media::Brush material = transparent;
        if (g_theme == DockTheme::Glass || frosted) {
            material = GlassMaterial(frosted, dark);
        }
        auto highlights = GlassHighlights(dock.outline.geometry, g_theme, dark, g_dockBorder);
        auto layer = highlights.Compositor().CreateContainerVisual();
        layer.RelativeSizeAdjustment({1, 1});
        layer.Children().InsertAtTop(highlights);
        if (!native) {
            dock.fill = fill;
            dock.stroke = stroke;
            dock.originalFill = originalFill;
            dock.originalStroke = originalStroke;
            dock.material = material;
            dock.transparentStroke = transparent;
            fill.Fill(material);
            stroke.Fill(transparent);
        }
        dock.highlights = highlights;
        dock.glassLayer = layer;
        dock.attachedVisual = layer;
        dock.materialTheme = theme;
        Hosting::ElementCompositionPreview::SetElementChildVisual(dock.background, dock.attachedVisual);
        root.hoverPointer.reset();
        root.pointerOver = false;
        if (!native && g_buttonHighlight && root.frame) {
            auto pointerSource = Media::VisualTreeHelper::GetParent(root.frame).try_as<UIElement>();
            root.hoverPointer = std::make_unique<DockPointerBinding>(
                pointerSource ? pointerSource : root.frame.as<UIElement>(), root.taskbar);
        }
        Wh_Log(L"[UWGLASS] installed theme=%d dark=%d background=%p", static_cast<int>(g_theme), dark,
               winrt::get_abi(dock.background));
    } catch (...) {
        auto error = winrt::to_hresult();
        RestoreGlass(root);
        dock.materialBlocked = true;
        Wh_Log(L"[UWGLASS] native material fallback hr=%08X", error.value);
    }
}

ButtonGlassSources HoverPlateAccepted(Root const& root) {
    auto const& hover = root.hover;
    if (!root.dock.hoverPlate.visual || !hover.plate || hover.attention || !(hover.live || root.pointerOver)) return {};
    return {{hover.plate, hover.owner}};
}

void StopLiquid(Root& root) {
    auto& dock=root.dock;
    root.glassPointer.reset();
    if(dock.liquid) {
        try {
            if (Hosting::ElementCompositionPreview::GetElementChildVisual(
                    dock.background) == dock.attachedVisual) {
                Visual layer = dock.glassLayer ? dock.glassLayer : dock.highlights;
                Hosting::ElementCompositionPreview::SetElementChildVisual(dock.background, layer);
                dock.attachedVisual = layer;
            }
        } catch (...) {
            Wh_Log(L"[UWLIQUID] visual fallback failed hr=%08X",
                   winrt::to_hresult().value);
        }
        dock.liquid->Stop();
        dock.liquid.reset();
    }
    CommitButtonGlass(root, HoverPlateAccepted(root));
}

DWORD LiquidRetryDelay(unsigned failures) {
    return 1000u << std::min(failures, 5u);
}

void ArmLiquidTimer() {
    if (g_liquidTimerArmed || !g_dispatch) return;
    if (SetTimer(g_dispatch, kLiquidTimerId, 250, nullptr))
        g_liquidTimerArmed = true;
}

constexpr unsigned kMaxLiquidRetries = 6;

// Count failed attempts, including the initial one. Each scheduled retry
// gets to run, even the last one. A successful present resets the count.
bool LiquidRetriesExhausted(OwnedDock const& dock) {
    return dock.liquidFailures > kMaxLiquidRetries;
}

void ScheduleLiquidRetry(OwnedDock& dock, HRESULT error) {
    ++dock.liquidFailures;
    if (LiquidRetriesExhausted(dock)) {
        dock.liquidRetryAt = 0;
        Wh_Log(L"[UWLIQUID] transparent fallback hr=%08X; pausing retries after %u failures",
               error, dock.liquidFailures);
        return;
    }
    DWORD delay = LiquidRetryDelay(dock.liquidFailures - 1);
    dock.liquidRetryAt = GetTickCount64() + delay;
    ArmLiquidTimer();
    Wh_Log(L"[UWLIQUID] transparent fallback hr=%08X; retry in %lu ms",
           error, delay);
}

struct LiquidHandoff {
    // ponytail: a fixed wait. A rebuild that keeps failing past the retry back-off (1 s, 2 s, 4 s)
    // misses it and pays the old cost; release when that taskbar's rebuilt Root gives up instead.
    static constexpr ULONGLONG kWaitMs = 5000;
    std::vector<std::shared_ptr<LiquidRenderer>> held;
    ULONGLONG until{};

    void Hold(std::shared_ptr<LiquidRenderer> renderer) {
        if (!renderer) return;
        held.push_back(std::move(renderer));
        until = GetTickCount64() + kWaitMs;
        ArmLiquidTimer();
    }
    std::shared_ptr<LiquidRenderer> Take(HWND taskbar, Compositor const& compositor) {
        std::shared_ptr<LiquidRenderer> taken;
        bool found{};
        std::erase_if(held, [&](auto const& renderer) {
            if (renderer->taskbar != taskbar) return false;
            found = true;
            if (!taken && renderer->visualRoot.Compositor() == compositor && renderer->Adopt()) taken = renderer;
            else renderer->Stop();
            return true;
        });
        if (found)
            Wh_Log(L"[UWLIQUID] renderer %s taskbar=%p", taken ? L"handed over" : L"not reusable", taskbar);
        return taken;
    }
    bool Expire(ULONGLONG now) {
        if (!held.empty() && now >= until) {
            Wh_Log(L"[UWLIQUID] handoff expired; stopping %zu renderers", held.size());
            Release();
        }
        return !held.empty();
    }
    void Release() {
        for (auto const& renderer : held) renderer->Stop();
        ReleaseVector(held);
    }
};
[[clang::no_destroy]] LiquidHandoff g_liquidHandoff;

double LinearColor(BYTE channel) {
    double value = channel / 255.0;
    return value <= 0.04045 ? value / 12.92
                            : std::pow((value + 0.055) / 1.055, 2.4);
}

double PixelLuminance(uint32_t pixel) {
    return 0.2126 * LinearColor((pixel >> 16) & 255) +
           0.7152 * LinearColor((pixel >> 8) & 255) +
           0.0722 * LinearColor(pixel & 255);
}

winrt::Windows::UI::Color ForegroundColor(bool light) {
    BYTE channel = light ? 255 : 0;
    return {255, channel, channel, channel};
}

bool UpdateTrayIconGeometry(Root::TrayIconState& state) {
    try {
        auto element = state.element.get();
        auto image = state.image.get();
        if (!element || !image || !state.surface || !state.overlay ||
            image.ActualWidth() <= 0 || image.ActualHeight() <= 0) return false;
        float width = static_cast<float>(image.ActualWidth());
        float height = static_cast<float>(image.ActualHeight());
        auto transform = image.TransformToVisual(element);
        auto origin = transform.TransformPoint({0, 0});
        auto right = transform.TransformPoint({width, 0});
        auto bottom = transform.TransformPoint({0, height});
        state.surface.SourceSize({width, height});
        state.overlay.Size({width, height});
        state.overlay.Offset({origin.X, origin.Y, 0});
        state.overlay.TransformMatrix({
            (right.X - origin.X) / width, (right.Y - origin.Y) / width, 0, 0,
            (bottom.X - origin.X) / height, (bottom.Y - origin.Y) / height, 0, 0,
            0, 0, 1, 0, 0, 0, 0, 1});
        int variant = state.tone.light ? 0 : 1;
        auto const& asset = state.custom[variant];
        if (asset && state.appliedVariant != variant && !asset->failed && asset->Ready()) {
            auto compositor = state.overlay.Compositor();
            auto replacement = compositor.CreateSurfaceBrush(asset->surface);
            replacement.Stretch(CompositionStretch::Uniform);
            state.overlay.Brush(TrayBrush(compositor, replacement, g_grayscaleTrayIcons));
            state.appliedVariant = variant;
        }
        return true;
    } catch (...) {
        Wh_Log(L"[UWTRAY] icon update failed hr=%08X", winrt::to_hresult().value);
        return false;
    }
}

void RestoreTrayIconState(Root::TrayIconState& state) {
    try {
        if (auto element = state.element.get(); element && state.overlay &&
            Hosting::ElementCompositionPreview::GetElementChildVisual(element) == state.overlay)
            Hosting::ElementCompositionPreview::SetElementChildVisual(element, nullptr);
    } catch (...) {}
    try {
        if (state.opacityOwned && state.originalVisual && state.originalVisual.Opacity() == 0)
            state.originalVisual.Opacity(state.originalOpacity);
    } catch (...) {}
    state.opacityOwned = false;
    state.surface = nullptr;
    state.overlay = nullptr;
    state.nativeBrush = nullptr;
    state.custom = {};
}

void RestoreTrayIcons(Root& root) {
    std::erase_if(g_trayIcons, [&](auto& state) {
        if (state.taskbar != root.taskbar) return false;
        RestoreTrayIconState(state);
        return true;
    });
}

void PrepareTrayIcon(FrameworkElement const& element, Controls::Image const& image, HWND taskbar) {
    auto key = TrayElementId(element);
    auto replacement = g_customTrayIcons.find(key);
    TrayIconFiles files = replacement == g_customTrayIcons.end() ? TrayIconFiles{} : replacement->second;
    auto state = std::find_if(g_trayIcons.begin(), g_trayIcons.end(),
        [&](auto const& candidate) { return candidate.image.get() == image; });
    if (state != g_trayIcons.end()) {
        if (state->key == key && state->files == files &&
            state->originalVisual.Opacity() == 0 &&
            Hosting::ElementCompositionPreview::GetElementChildVisual(element) == state->overlay) {
            if (g_fontColorMode != FontColorMode::Adaptive)
                state->tone.light = g_fontColorMode == FontColorMode::Light ||
                    (g_fontColorMode == FontColorMode::Default && element.ActualTheme() == ElementTheme::Dark);
            state->taskbar = taskbar;
            UpdateTrayIconGeometry(*state);
            return;
        }
        RestoreTrayIconState(*state);
        g_trayIcons.erase(state);
    }
    if ((!g_grayscaleTrayIcons && files.empty()) ||
        Hosting::ElementCompositionPreview::GetElementChildVisual(element)) return;
    Root::TrayIconState next;
    next.element = winrt::make_weak(element);
    next.image = winrt::make_weak(image);
    next.taskbar = taskbar;
    next.key = std::move(key);
    next.files = files;
    next.tone.light = g_fontColorMode == FontColorMode::Light ||
        (g_fontColorMode != FontColorMode::Dark && element.ActualTheme() == ElementTheme::Dark);
    try {
        next.originalVisual = Hosting::ElementCompositionPreview::GetElementVisual(image);
        next.originalOpacity = next.originalVisual.Opacity();
        if (next.originalOpacity <= 0) return;
        auto compositor = next.originalVisual.Compositor();
        next.surface = compositor.CreateVisualSurface();
        next.surface.SourceVisual(next.originalVisual);
        next.nativeBrush = TrayBrush(compositor, compositor.CreateSurfaceBrush(next.surface), g_grayscaleTrayIcons);
        next.overlay = compositor.CreateSpriteVisual();
        next.overlay.Brush(next.nativeBrush);
        next.overlay.Opacity(next.originalOpacity);
        if (!files.empty()) {
            for (size_t i = 0; i < 2; ++i) {
                if (i == 1 && !files.Adaptive()) { next.custom[1] = next.custom[0]; break; }
                try { next.custom[i] = LoadTraySurface(LoadTrayImage(i == 0 ? files.light : files.dark)); }
                catch (...) { Wh_Log(L"[UWTRAY] custom image unavailable; original retained hr=%08X", winrt::to_hresult().value); }
            }
        }
        if (!UpdateTrayIconGeometry(next)) return;
        Hosting::ElementCompositionPreview::SetElementChildVisual(element, next.overlay);
        next.originalVisual.Opacity(0);
        next.opacityOwned = true;
        if (next.custom[0] || next.custom[1]) ArmLiquidTimer();
        g_trayIcons.push_back(std::move(next));
    } catch (...) {
        RestoreTrayIconState(next);
        Wh_Log(L"[UWTRAY] icon customization unavailable hr=%08X", winrt::to_hresult().value);
    }
}

constexpr UINT kRefreshTrayImagesMessage = WM_APP + 54;

void TrackTrayView(FrameworkElement const& element) {
    if (!element || element.Name() != L"NotifyItemIcon") return;
    std::erase_if(g_loadedTrayViews, [](auto const& view) { return !view.element.get(); });
    for (auto const& view : g_loadedTrayViews) if (view.element.get() == element) return;
    auto token = element.SizeChanged([](auto const&, auto const&) {
        ActiveScope active;
        if (!g_stopping && g_dispatch) PostMessageW(g_dispatch, kRefreshTrayImagesMessage, 0, 0);
    });
    g_loadedTrayViews.push_back({winrt::make_weak(element), token});
}

void RefreshLoadedTrayIcons() {
    if (g_stopping || g_busy || GetCurrentThreadId() != g_ownerThread) return;
    std::erase_if(g_trayIcons, [](auto& state) {
        auto element = state.element.get();
        if (element && element.IsLoaded() && state.image.get()) return false;
        RestoreTrayIconState(state);
        return true;
    });
    if ((!g_grayscaleTrayIcons && g_customTrayIcons.empty()) || HighContrastActive()) return;
    HWND taskbar{};
    for (auto const& root : g_roots) {
        if (root.retired || !root.taskbar) continue;
        taskbar = root.taskbar;
        if (ClassIs(taskbar, L"Shell_TrayWnd")) break;
    }
    if (!taskbar) return;
    for (auto const& view : g_loadedTrayViews) {
        try {
            auto element = view.element.get();
            if (!element || !element.IsLoaded()) continue;
            if (auto image = FindImage(element)) PrepareTrayIcon(element, image, taskbar);
        } catch (...) {}
    }
}

void PrepareTrayIcons(Root& root, FrameworkElement const& tray) {
    if ((!g_grayscaleTrayIcons && g_customTrayIcons.empty()) || HighContrastActive()) {
        RestoreTrayIcons(root);
        return;
    }
    try {
        std::vector<std::pair<FrameworkElement, Controls::Image>> images;
        CollectTrayIconImages(tray, images);
        for (auto const& [element, image] : images) {
            TrackTrayView(element);
            PrepareTrayIcon(element, image, root.taskbar);
        }
    } catch (...) {
        Wh_Log(L"[UWTRAY] discovery unavailable hr=%08X", winrt::to_hresult().value);
    }
}

bool RefreshTrayImageLoads() {
    bool pending = false;
    for (auto& state : g_trayIcons) {
        for (auto const& asset : state.custom)
            if (asset && !asset->failed) pending |= !asset->Ready();
        UpdateTrayIconGeometry(state);
    }
    return pending;
}

void ClearLoadedTrayViews() {
    for (auto const& view : g_loadedTrayViews) {
        try { if (auto element = view.element.get()) element.SizeChanged(view.sizeChanged); }
        catch (...) {}
    }
    g_loadedTrayViews.clear();
    for (auto& state : g_trayIcons) RestoreTrayIconState(state);
    ReleaseVector(g_trayIcons);
}

using NotifyIconLoaded_t = void(WINAPI*)(void*, TrayInspectable const&, RoutedEventArgs const&);
NotifyIconLoaded_t NotifyIconLoaded_Original;
std::atomic<bool> g_trayLoadedHookStarted{};

void WINAPI NotifyIconLoaded_Hook(void* self, TrayInspectable const& sender, RoutedEventArgs const& args) {
    ActiveScope active;
    NotifyIconLoaded_Original(self, sender, args);
    if (g_stopping || GetCurrentThreadId() != g_ownerThread) return;
    try {
        auto element = sender.try_as<FrameworkElement>();
        TrackTrayView(element);
        if (g_dispatch) PostMessageW(g_dispatch, kRefreshTrayImagesMessage, 0, 0);
    } catch (...) {}
}

void HookTrayLoaded(HMODULE module, bool apply) {
    if (!module || g_trayLoadedHookStarted.exchange(true)) return;
    WindhawkUtils::SYMBOL_HOOK hooks[]{{
        {LR"(private: void __cdecl winrt::SystemTray::implementation::NotifyIconView::OnLoaded(struct winrt::Windows::Foundation::IInspectable const &,struct winrt::Windows::UI::Xaml::RoutedEventArgs const &))"},
        &NotifyIconLoaded_Original, NotifyIconLoaded_Hook,
    }};
    if (WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks)) && apply)
        Wh_ApplyHookOperations();
}

struct ForegroundSampleRequest {
    struct Item {
        uintptr_t identity{};
        RECT region{};
    };
    HWND taskbar{};
    uintptr_t rootIdentity{};
    uint64_t configurationGeneration{};
    RECT bounds{};
    std::vector<Item> items;
};

struct ForegroundSampleResult {
    struct Item {
        uintptr_t identity{};
        double luminance{};
    };
    HWND taskbar{};
    uintptr_t rootIdentity{};
    uint64_t configurationGeneration{};
    ULONGLONG capturedAt{};
    std::vector<Item> items;
};
std::mutex g_foregroundResultsMutex;
std::vector<std::unique_ptr<ForegroundSampleResult>> g_foregroundResults;
uint64_t g_configurationGeneration{};
unsigned g_fadeDockRoots{};

bool SampleRegionLuminance(uint32_t const* pixels, int width, int height,
                           RECT const& region, double& luminance) {
    RECT clipped{};
    RECT bounds{0, 0, width, height};
    if (!pixels || !IntersectRect(&clipped, &region, &bounds)) return false;
    int regionWidth = clipped.right - clipped.left;
    int regionHeight = clipped.bottom - clipped.top;
    if (regionWidth <= 1 || regionHeight <= 1) return false;
    constexpr int points[][2]{
        {0, 0}, {6, 0}, {0, 6}, {6, 6}, {0, 3},
    };
    std::vector<double> samples;
    samples.reserve(ARRAYSIZE(points));
    for (auto const& point : points) {
        int x = clipped.left + point[0] * (regionWidth - 1) / 6;
        int y = clipped.top + point[1] * (regionHeight - 1) / 6;
        samples.push_back(PixelLuminance(pixels[y * width + x]));
    }
    auto middle = samples.begin() + samples.size() / 2;
    std::nth_element(samples.begin(), middle, samples.end());
    luminance = *middle;
    return true;
}

bool ElementSampleRegion(UIElement const& frame, FrameworkElement const& element,
                         RECT const& taskbar, UINT dpi, RECT& region) {
    try {
        if (!frame || element.ActualWidth() <= 0 ||
            element.ActualHeight() <= 0)
            return false;
        auto bounds = element.TransformToVisual(frame).TransformBounds(
            {0, 0, static_cast<float>(element.ActualWidth()),
             static_cast<float>(element.ActualHeight())});
        double scale = dpi / 96.0;
        constexpr double padding = 4;
        RECT padded{
            taskbar.left + static_cast<int>(
                               std::lround((bounds.X - padding) * scale)),
            taskbar.top + static_cast<int>(
                              std::lround((bounds.Y - padding) * scale)),
            taskbar.left + static_cast<int>(std::lround(
                               (bounds.X + bounds.Width + padding) * scale)),
            taskbar.top + static_cast<int>(std::lround(
                              (bounds.Y + bounds.Height + padding) * scale)),
        };
        return IntersectRect(&region, &padded, &taskbar) &&
               region.right - region.left > 1 &&
               region.bottom - region.top > 1;
    } catch (...) {
        return false;
    }
}

bool CaptureForegroundSamples(ForegroundSampleRequest const& request,
                              ForegroundSampleResult& result) {
    result.taskbar = request.taskbar;
    result.rootIdentity = request.rootIdentity;
    result.configurationGeneration = request.configurationGeneration;
    int width = request.bounds.right - request.bounds.left;
    int height = request.bounds.bottom - request.bounds.top;
    if (width <= 1 || height <= 1) return false;
    HDC screen = GetDC(nullptr);
    if (!screen) return false;
    HDC memory = CreateCompatibleDC(screen);
    void* bits{};
    HBITMAP bitmap{};
    HGDIOBJ previous{};
    bool captured{};
    if (memory) {
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = width;
        info.bmiHeader.biHeight = -height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        bitmap = CreateDIBSection(screen, &info, DIB_RGB_COLORS, &bits,
                                  nullptr, 0);
        if (bitmap) {
            previous = SelectObject(memory, bitmap);
            captured = previous && previous != HGDI_ERROR &&
                       BitBlt(memory, 0, 0, width, height, screen,
                              request.bounds.left, request.bounds.top,
                              SRCCOPY | CAPTUREBLT);
        }
    }
    result.items.clear();
    if (captured) {
        GdiFlush();
        result.capturedAt = GetTickCount64();
        auto pixels = static_cast<uint32_t const*>(bits);
        result.items.reserve(request.items.size());
        for (auto const& item : request.items) {
            double luminance{};
            if (SampleRegionLuminance(pixels, width, height, item.region,
                                      luminance))
                result.items.push_back({item.identity, luminance});
        }
    }
    if (previous && previous != HGDI_ERROR) SelectObject(memory, previous);
    if (bitmap) DeleteObject(bitmap);
    if (memory) DeleteDC(memory);
    ReleaseDC(nullptr, screen);
    return captured;
}

void UpdatePreviewForeground(SettingsEditor& editor) {
    auto& preview=editor.preview;
    if(!editor.valid || !preview.canvas || !IsWindowVisible(editor.window) ||
       IsIconic(editor.window) || HighContrastActive() ||
       editor.controls[FieldIndex(L"fontColor")].input.as<Controls::ComboBox>().SelectedIndex()!=int(FontColorMode::Adaptive))
        return;
    try {
        std::array<FrameworkElement,3> elements{preview.clock,preview.icons[1],preview.icons[2]};
        if(preview.foregroundSample.valid()) {
            if(preview.foregroundSample.wait_for(std::chrono::seconds(0))!=std::future_status::ready) return;
            auto samples=preview.foregroundSample.get();
            if(preview.foregroundSampleRevision==preview.foregroundRevision)
                for(size_t i=0;i<samples.size();++i) {
                    if(!std::isfinite(samples[i])) continue;
                    preview.foregroundTones[i].Feed(samples[i],preview.foregroundSampleRevision,0);
                    auto color=ForegroundColor(preview.foregroundTones[i].light);
                    if(i==0) preview.clock.Foreground(Media::SolidColorBrush(color));
                    else preview.icons[i].Foreground(Media::SolidColorBrush(color));
                }
        }
        if(!preview.foregroundDirty) return;
        ForegroundSampleRequest request;
        request.taskbar=editor.window;
        if(!GetClientRect(editor.window,&request.bounds)) return;
        POINT origin{};if(!ClientToScreen(editor.window,&origin)) return;
        OffsetRect(&request.bounds,origin.x,origin.y);
        for(size_t i=0;i<elements.size();++i) {
            RECT region{};
            if(!ElementSampleRegion(editor.content,elements[i],request.bounds,editor.dpi,region)) return;
            POINT middle{region.left+(region.right-region.left)/2,region.top+(region.bottom-region.top)/2};
            auto visible=WindowFromPoint(middle);
            if(!visible || GetAncestor(visible,GA_ROOT)!=editor.window) return;
            OffsetRect(&region,-request.bounds.left,-request.bounds.top);
            request.items.push_back({i,region});
        }
        preview.foregroundSampleRevision=preview.foregroundRevision;
        preview.foregroundDirty=false;
        preview.foregroundSample=std::async(std::launch::async,[request=std::move(request)] {
            std::array<double,3> samples{NAN,NAN,NAN};
            ForegroundSampleResult result;
            if(CaptureForegroundSamples(request,result))
                for(auto const& item:result.items)
                    if(item.identity<samples.size()) samples[item.identity]=item.luminance;
            return samples;
        });
    } catch(...) {
        preview.foregroundDirty=false;
        Wh_Log(L"[UWSET] preview foreground sample failed hr=%08X",winrt::to_hresult().value);
    }
}

DWORD WINAPI ForegroundSampleWorker(void* raw) {
    struct Complete {
        ~Complete() { --g_active; }
    } complete;
    std::unique_ptr<ForegroundSampleRequest> request(
        static_cast<ForegroundSampleRequest*>(raw));
    try {
        auto result = std::make_unique<ForegroundSampleResult>();
        CaptureForegroundSamples(*request, *result);
        std::lock_guard lock(g_foregroundResultsMutex);
        if (!g_stopping) g_foregroundResults.push_back(std::move(result));
    } catch (...) {
    }
    return 0;
}

constexpr std::chrono::milliseconds kForegroundFadeMs{180};
void SetForegroundColor(Root::ForegroundState& state, bool fade) {
    auto target = ForegroundColor(state.tone.light);
    try {
        auto from = state.brush.Color();
        if (state.transition) {
            state.transition.Stop();
            state.transition = nullptr;
        }
        if (fade) {
            state.brush.Color(target);
            animation::ColorAnimation color;
            color.From(from);
            color.To(target);
            Duration duration;
            duration.Type = DurationType::TimeSpan;
            duration.TimeSpan = winrt::Windows::Foundation::TimeSpan(kForegroundFadeMs);
            color.Duration(duration);
            animation::CubicEase ease;
            ease.EasingMode(animation::EasingMode::EaseOut);
            color.EasingFunction(ease);
            animation::Storyboard storyboard;
            storyboard.Children().Append(color);
            animation::Storyboard::SetTarget(color, state.brush);
            animation::Storyboard::SetTargetProperty(color, L"Color");
            state.transition = storyboard;
            storyboard.Begin();
        } else {
            state.brush.Color(target);
        }
    } catch (...) {
        try {
            state.brush.Color(target);
            state.transition = nullptr;
        } catch (...) {}
    }
}

void RestoreForegroundState(Root::ForegroundState& state) {
    auto text = state.element;
    if (!text || !state.owned) return;
    try {
        if (state.transition) state.transition.Stop();
        auto local =
            text.ReadLocalValue(Controls::TextBlock::ForegroundProperty())
                .try_as<Media::Brush>();
        if (local == state.brush) {
            if (state.original == DependencyProperty::UnsetValue())
                text.ClearValue(Controls::TextBlock::ForegroundProperty());
            else
                text.SetValue(Controls::TextBlock::ForegroundProperty(),
                              state.original);
        } else {
            Wh_Log(L"[UWFONT] foreground ownership lost");
        }
    } catch (...) {
        Wh_Log(L"[UWFONT] foreground restore failed hr=%08X",
               winrt::to_hresult().value);
    }
    state.owned = false;
    state.original = nullptr;
    state.brush = nullptr;
    state.transition = nullptr;
}

void RestoreForeground(Root& root) {
    for (auto& state : root.foregrounds)
        RestoreForegroundState(state);
    root.foregrounds.clear();
    root.foregroundSampleAt = 0;
}

void ApplyAdaptiveForeground(ForegroundSampleResult const& result) {
    if (result.configurationGeneration != g_configurationGeneration) return;
    auto root = std::find_if(g_roots.begin(), g_roots.end(), [&](auto const& r) {
        return !r.retired && r.taskbar == result.taskbar && r.frame &&
               reinterpret_cast<uintptr_t>(winrt::get_abi(r.frame)) ==
                   result.rootIdentity;
    });
    if (root == g_roots.end()) return;
    root->foregroundSamplePending = false;
    if (g_fontColorMode != FontColorMode::Adaptive) return;
    for (auto const& sample : result.items) {
        auto state = std::find_if(
            root->foregrounds.begin(), root->foregrounds.end(),
            [&](auto const& candidate) {
                return candidate.identity == sample.identity;
            });
        if (state != root->foregrounds.end() && state->owned) {
            bool fade = state->tone.ready;
            if (state->tone.Feed(sample.luminance, result.capturedAt, g_adaptiveWindowMs))
                SetForegroundColor(*state, fade);
            continue;
        }
        for (auto& icon : g_trayIcons) {
            auto element = icon.element.get();
            if (icon.taskbar != result.taskbar || !icon.files.Adaptive() || !element ||
                reinterpret_cast<uintptr_t>(winrt::get_abi(element)) != sample.identity) continue;
            icon.tone.Feed(sample.luminance, result.capturedAt, g_adaptiveWindowMs);
            UpdateTrayIconGeometry(icon);
            break;
        }
    }
}

void ApplyPendingForegroundSamples() {
    std::vector<std::unique_ptr<ForegroundSampleResult>> results;
    {
        std::lock_guard lock(g_foregroundResultsMutex);
        results.swap(g_foregroundResults);
    }
    if (g_stopping) return;
    for (auto const& result : results) {
        try {
            ApplyAdaptiveForeground(*result);
        } catch (...) {
            Wh_Log(L"[UWFONT] sample apply failed hr=%08X",
                   winrt::to_hresult().value);
        }
    }
}

void UpdateAdaptiveForeground(Root& root) {
    if (g_fontColorMode != FontColorMode::Adaptive ||
        root.foregroundSamplePending)
        return;
    ULONGLONG now = GetTickCount64();
    if (now < root.foregroundSampleAt) return;
    try {
        RECT taskbar{};
        UINT dpi = GetDpiForWindow(root.taskbar);
        if (!root.taskbar || !dpi ||
            !GetWindowRect(root.taskbar, &taskbar))
            return;
        auto request = std::make_unique<ForegroundSampleRequest>();
        request->taskbar = root.taskbar;
        request->rootIdentity =
            reinterpret_cast<uintptr_t>(winrt::get_abi(root.frame));
        request->configurationGeneration = g_configurationGeneration;
        request->bounds = taskbar;
        request->items.reserve(root.foregrounds.size());
        for (auto& state : root.foregrounds) {
            auto text = state.element;
            if (!text || !state.owned) continue;
            RECT region{};
            if (!ElementSampleRegion(root.frame, text, taskbar, dpi, region))
                continue;
            OffsetRect(&region, -taskbar.left, -taskbar.top);
            request->items.push_back({state.identity, region});
        }
        for (auto const& icon : g_trayIcons) {
            auto element = icon.element.get();
            if (icon.taskbar != root.taskbar || !icon.files.Adaptive() || !element) continue;
            RECT region{};
            if (!ElementSampleRegion(root.frame, element, taskbar, dpi, region)) continue;
            OffsetRect(&region, -taskbar.left, -taskbar.top);
            request->items.push_back({reinterpret_cast<uintptr_t>(winrt::get_abi(element)), region});
        }
        if (request->items.empty()) return;
        root.foregroundSamplePending = true;
        root.foregroundSampleAt = now + 500;
        ++g_active;
        auto rawRequest = request.release();
        if (!QueueUserWorkItem(ForegroundSampleWorker, rawRequest,
                               WT_EXECUTEDEFAULT)) {
            delete rawRequest;
            --g_active;
            root.foregroundSamplePending = false;
            root.foregroundSampleAt = 0;
            return;
        }
    } catch (...) {
        Wh_Log(L"[UWFONT] sample queue failed hr=%08X",
               winrt::to_hresult().value);
    }
}

void PrepareForeground(Root& root, FrameworkElement const& buttons,
                       FrameworkElement const& tray) {
    if (g_fontColorMode == FontColorMode::Default ||
        HighContrastActive()) {
        RestoreForeground(root);
        return;
    }
    try {
        std::vector<Controls::TextBlock> texts;
        CollectTextBlocks(buttons, texts);
        CollectTextBlocks(tray, texts);
        std::erase_if(root.foregrounds, [&](auto& state) {
            auto text = state.element;
            if (!text) return true;
            if (std::find(texts.begin(), texts.end(), text) != texts.end())
                return false;
            RestoreForegroundState(state);
            return true;
        });
        for (auto const& text : texts) {
            auto state = std::find_if(
                root.foregrounds.begin(), root.foregrounds.end(),
                [&](auto const& candidate) {
                    return candidate.element == text;
                });
            if (state != root.foregrounds.end()) {
                if (state->owned &&
                    text.ReadLocalValue(
                            Controls::TextBlock::ForegroundProperty())
                            .try_as<Media::Brush>() != state->brush) {
                    if (state->transition) state->transition.Stop();
                    state->owned = false;
                    state->original = nullptr;
                    state->brush = nullptr;
                    state->transition = nullptr;
                    Wh_Log(L"[UWFONT] external foreground retained");
                } else if (state->owned &&
                           g_fontColorMode != FontColorMode::Adaptive) {
                    bool light = g_fontColorMode == FontColorMode::Light;
                    if (!state->tone.ready || state->tone.light != light) {
                        state->tone.light = light;
                        state->tone.ready = true;
                        SetForegroundColor(*state, false);
                    }
                }
                continue;
            }
            Root::ForegroundState next;
            next.element = text;
            auto local =
                text.ReadLocalValue(
                    Controls::TextBlock::ForegroundProperty());
            root.foregrounds.push_back(std::move(next));
            auto& saved = root.foregrounds.back();
            if (local == DependencyProperty::UnsetValue() ||
                local.try_as<Media::Brush>()) {
                saved.identity = CanonicalIdentity(text);
                saved.original = local;
                saved.tone.light =
                    g_fontColorMode == FontColorMode::Light ||
                    (g_fontColorMode == FontColorMode::Adaptive &&
                     root.frame.ActualTheme() != ElementTheme::Light);
                saved.tone.ready = g_fontColorMode != FontColorMode::Adaptive;
                saved.brush =
                    Media::SolidColorBrush(ForegroundColor(saved.tone.light));
                text.Foreground(saved.brush);
                saved.owned = true;
            }
        }
        if (g_fontColorMode == FontColorMode::Adaptive) {
            UpdateAdaptiveForeground(root);
            ArmLiquidTimer();
        }
    } catch (...) {
        Wh_Log(L"[UWFONT] foreground unavailable hr=%08X",
               winrt::to_hresult().value);
    }
}

struct PlateRects { float4 native, clip, radii; float3 shape; };
std::optional<PlateRects> DockSpaceRects(Root const& root, Controls::Border const& plate,
                                         CompositionRoundedRectangleGeometry const& clipGeometry, double scale) {
    auto transform = plate.TransformToVisual(root.dock.background);
    auto nativeTopLeft = transform.TransformPoint({0, 0});
    auto nativeBottomRight = transform.TransformPoint(
        {static_cast<float>(plate.ActualWidth()),
         static_cast<float>(plate.ActualHeight())});
    auto offset = clipGeometry ? clipGeometry.Offset() : float2{0, 0};
    auto extent = clipGeometry ? clipGeometry.Size()
                               : float2{float(plate.ActualWidth()), float(plate.ActualHeight())};
    auto clipTopLeft = transform.TransformPoint({offset.x, offset.y});
    auto clipBottomRight = transform.TransformPoint(
        {offset.x + extent.x, offset.y + extent.y});
    double nativeWidth = nativeBottomRight.X - nativeTopLeft.X;
    double nativeHeight = nativeBottomRight.Y - nativeTopLeft.Y;
    double clipWidth = clipBottomRight.X - clipTopLeft.X;
    double clipHeight = clipBottomRight.Y - clipTopLeft.Y;
    double xScale = nativeWidth / plate.ActualWidth();
    double yScale = nativeHeight / plate.ActualHeight();
    if (!std::isfinite(nativeTopLeft.X) ||
        !std::isfinite(nativeTopLeft.Y) ||
        !std::isfinite(clipTopLeft.X) ||
        !std::isfinite(clipTopLeft.Y) ||
        !std::isfinite(xScale) || !std::isfinite(yScale) ||
        nativeWidth <= 2 || nativeHeight <= 2 ||
        clipWidth <= 2 || clipHeight <= 2 || xScale <= 0 || yScale <= 0)
        return std::nullopt;
    auto corners=plate.CornerRadius();
    float rounding = float(ButtonClipRadius(extent.x, extent.y, corners.TopLeft));
    auto clipRadius = clipGeometry ? clipGeometry.CornerRadius() : float2{rounding, rounding};
    auto rect=[&](auto topLeft,double width,double height) {
        return float4{float((topLeft.X+width/2)*scale),float((topLeft.Y+height/2)*scale),
                      float(width*scale/2),float(height*scale/2)};
    };
    return PlateRects{rect(nativeTopLeft,nativeWidth,nativeHeight),rect(clipTopLeft,clipWidth,clipHeight),
        {float(corners.TopLeft*xScale*scale),float(corners.TopRight*xScale*scale),
         float(corners.BottomRight*xScale*scale),float(corners.BottomLeft*xScale*scale)},
        {float(yScale/xScale),float(clipRadius.x*xScale*scale),float(clipRadius.y*yScale*scale)}};
}

void TrackPlateLens(Root const& root, uint32_t index, FrameworkElement const& button, Visual const& buttonVisual,
                    Controls::Border const& plate, CompositionRoundedRectangleGeometry const& clipGeometry,
                    Visual const& anchorVisual) {
    if (!root.dock.liquid || !anchorVisual || !button || !buttonVisual) return;
    auto offset = clipGeometry ? clipGeometry.Offset() : float2{0, 0};
    auto extent = clipGeometry ? clipGeometry.Size() : float2{float(plate.ActualWidth()), float(plate.ActualHeight())};
    auto local = plate.TransformToVisual(button);
    auto nativeLeft = local.TransformPoint({0,0});
    auto nativeRight = local.TransformPoint({float(plate.ActualWidth()),float(plate.ActualHeight())});
    auto clipLeft = local.TransformPoint({offset.x,offset.y});
    auto clipRight = local.TransformPoint({offset.x+extent.x,offset.y+extent.y});
    root.dock.liquid->TrackLens(index,buttonVisual,anchorVisual,plate,root.metrics,
        (nativeLeft.X+nativeRight.X)/2,(clipLeft.X+clipRight.X)/2);
}

void TrackPlateLens(Root const& root, uint32_t index, Root::Source const& source, Controls::Border const& plate,
                    CompositionRoundedRectangleGeometry const& clipGeometry, Visual const& anchorVisual) {
    TrackPlateLens(root, index, source.element.get(), source.visual, plate, clipGeometry, anchorVisual);
}

bool TrackSystemButtonLens(Root const& root, uint32_t index, Root::StatePlate const& state,
                           Visual const& anchorVisual) {
    if (!state.systemButton || !state.templateValues || !state.templateValues->control ||
        !root.dock.liquid || !anchorVisual || !root.buttonsTranslation.element)
        return false;
    auto control = state.templateValues->control;
    if (Media::VisualTreeHelper::GetParent(control) != root.buttonsTranslation.element ||
        winrt::get_class_name(control) != L"Taskbar.ExperienceToggleButton")
        return false;
    TrackPlateLens(root, index, control, Hosting::ElementCompositionPreview::GetElementVisual(control),
                   state.element, state.clipGeometry, anchorVisual);
    return true;
}

// One button's clipped plate as a lens, tracked under its button. The mod packs no such lens since 0.4.13; the
// dock-check harness keeps exercising the glass plate path through it.
bool AppendPlateLens(Root const& root, LiquidRenderer::LensConstants& lens, double scale,
                     Root::Source const& source, Visual const& anchorVisual) {
    auto plate = source.plate;
    if (!plate || lens.lensCount == kMaxButtonLenses) return false;
    auto owned = std::find_if(
        root.statePlates.begin(), root.statePlates.end(),
        [&](auto const& candidate) { return candidate.element == plate; });
    if (owned == root.statePlates.end() || !owned->clipGeometry) return false;
    if(owned->layoutOwned && !ButtonLensFits(plate.ActualWidth(),owned->appliedHeight)) return false;
    auto rects = DockSpaceRects(root, plate, owned->clipGeometry, scale);
    if (!rects) return false;
    auto index=AppendButtonLens(lens,rects->native,rects->clip,rects->radii,rects->shape,
        source.requestingAttention,plate.Opacity()*source.visual.Opacity());
    TrackPlateLens(root, index, source, plate, owned->clipGeometry, anchorVisual);
    return true;
}

float4 ButtonLensTint(bool dark, bool attention, bool active) {
    if (attention)
        return {kButtonAttentionTint.R / 255.0f, kButtonAttentionTint.G / 255.0f,
                kButtonAttentionTint.B / 255.0f, 2.05f};
    if (active)
        return {1.0f, 1.0f, 1.0f, dark ? 0.80f : 1.15f};
    return {kButtonAttentionTint.R / 255.0f, kButtonAttentionTint.G / 255.0f,
            kButtonAttentionTint.B / 255.0f, 0.0f};
}

std::optional<PlateRects> WidgetDockRects(Root const& root, Root::WidgetPlate const& widget, double scale) {
    auto element = widget.surfaceElement;
    if (!element || !root.dock.background || element.Visibility() != Visibility::Visible) return std::nullopt;
    double rawWidth = element.ActualWidth(), rawHeight = element.ActualHeight();
    if (rawWidth <= 2 || rawHeight <= 2) return std::nullopt;
    auto transform = element.TransformToVisual(root.dock.background);
    auto topLeft = transform.TransformPoint({0, 0});
    auto bottomRight = transform.TransformPoint({float(rawWidth), float(rawHeight)});
    if (widget.kind == Root::WidgetPlate::Kind::TrayAgenda && widget.inTray && root.measurementsReady) {
        auto band = root.measurements.trayPlateInsets();
        double bandTop = band.top;
        double bandBottom = root.measurements.dockHeight - band.bottom;
        if (bandBottom - bandTop >= 26.0) {
            topLeft.Y = std::max(topLeft.Y, float(bandTop));
            bottomRight.Y = std::min(bottomRight.Y, float(bandBottom));
        }
    }
    double width = bottomRight.X - topLeft.X;
    double height = bottomRight.Y - topLeft.Y;
    if (!std::isfinite(topLeft.X) || !std::isfinite(topLeft.Y) || width <= 2 || height <= 2) return std::nullopt;
    CornerRadius corners{4, 4, 4, 4};
    if (auto border = element.try_as<Controls::Border>()) corners = border.CornerRadius();
    else if (auto control = widget.hitElement.try_as<Controls::Control>()) corners = control.CornerRadius();
    if (widget.kind == Root::WidgetPlate::Kind::MediaButton ||
        (widget.kind == Root::WidgetPlate::Kind::Generic && height < 32.0)) {
        double maxR = std::max({corners.TopLeft, corners.TopRight, corners.BottomRight, corners.BottomLeft});
        if (maxR <= 4.0) {
            double r = std::min(6.0, std::min(width, height) * 0.5);
            corners = {r, r, r, r};
        }
    } else {
        double dockCorner = widget.inTray ? g_trayHighlightRadius : g_buttonCornerRadius;
        double maxR = std::max({corners.TopLeft, corners.TopRight, corners.BottomRight, corners.BottomLeft});
        if (maxR < dockCorner) corners = {dockCorner, dockCorner, dockCorner, dockCorner};
    }
    double clipR = ButtonClipRadius(width, height, corners.TopLeft);
    auto clampCorner = [&](double r) { return float(ButtonClipRadius(width, height, r) * scale); };
    float4 rect{float((topLeft.X + width * 0.5) * scale), float((topLeft.Y + height * 0.5) * scale),
                float(width * scale * 0.5), float(height * scale * 0.5)};
    return PlateRects{rect, rect,
                      {clampCorner(corners.TopLeft), clampCorner(corners.TopRight),
                       clampCorner(corners.BottomRight), clampCorner(corners.BottomLeft)},
                      {1.0f, float(clipR * scale), float(clipR * scale)}};
}

ButtonGlassSources AppendHoverLens(Root const& root, LiquidRenderer::LensConstants& lens, double scale,
                                   Visual const& anchorVisual) {
    auto const& hover = root.hover;
    if (!g_buttonHighlight || HighContrastActive() || lens.lensCount == kMaxButtonLenses) return {};
    bool dark = root.dock.background.ActualTheme() == ElementTheme::Dark;
    float4 tint = ButtonLensTint(dark, hover.attention, hover.active);
    if (!hover.plate && !hover.widget) {
        auto insets = root.measurements.plateInsets();
        float half = float((root.measurements.dockHeight - insets.top - insets.bottom) / 2 * scale);
        if (half <= 0) return {};
        auto index = StoreLens(lens, {-1e4f, -1e4f, 0, 0}, {-1e4f, -1e4f, 0, half}, {0, 0, 0, 0}, {-1.f, 0, 0, 0}, tint, 0.f);
        lens.lensFades[index][2] = dark ? 1.f : 0.f;
        lens.lensFades[index][3] = float(scale);
        if (root.dock.liquid) root.dock.liquid->ClearLensProbe(index);
        return {};
    }
    if (hover.widget) {
        auto it = std::find_if(root.widgetPlates.begin(), root.widgetPlates.end(),
                               [&](auto const& candidate) { return candidate.surfaceElement == hover.widget; });
        if (it == root.widgetPlates.end() || !WidgetInsideDock(root, it->surfaceElement)) return {};
        auto rects = WidgetDockRects(root, *it, scale);
        if (!rects) return {};
        auto index = StoreLens(lens, {-1e4f, -1e4f, 0, 0}, rects->clip, rects->radii,
                               {-1.f, rects->shape.y, rects->shape.z, 0}, tint, 0.f);
        lens.lensFades[index][1] = hover.live ? 1.f : 0.f;
        lens.lensFades[index][2] = dark ? 1.f : 0.f;
        lens.lensFades[index][3] = float(scale);
        if (root.dock.liquid) root.dock.liquid->ClearLensProbe(index);
        return {};
    }
    auto owned = std::find_if(root.statePlates.begin(), root.statePlates.end(),
                              [&](auto const& candidate) { return candidate.element == hover.plate; });
    if (owned == root.statePlates.end() || owned->blocked) return {};
    auto rects = DockSpaceRects(root, hover.plate, owned->clipGeometry, scale);
    if (!rects) return {};
    auto index = StoreLens(lens, {-1e4f, -1e4f, 0, 0}, rects->clip, rects->radii,
                           {-1.f, rects->shape.y, rects->shape.z, 0}, tint, 0.f);
    lens.lensFades[index][1] = hover.live ? 1.f : 0.f;
    lens.lensFades[index][2] = dark ? 1.f : 0.f;
    lens.lensFades[index][3] = float(scale);
    bool tracked = false;
    if (!hover.tray) {
        auto source = std::find_if(root.sources.begin(), root.sources.end(),
                                   [&](auto const& value) { return value.identity == hover.owner; });
        if (source != root.sources.end() && root.dock.liquid && anchorVisual && source->element.get()) {
            TrackPlateLens(root, index, *source, hover.plate, owned->clipGeometry, anchorVisual);
            tracked = true;
        } else {
            tracked = TrackSystemButtonLens(root, index, *owned, anchorVisual);
        }
    }
    if (!tracked && root.dock.liquid) root.dock.liquid->ClearLensProbe(index);
    return hover.live || root.pointerOver ? ButtonGlassSources{{hover.plate, hover.owner}} : ButtonGlassSources{};
}

void AppendStateLenses(Root const& root, LiquidRenderer::LensConstants& lens, double scale,
                       Visual const& anchorVisual, ButtonGlassSources& accepted) {
    if (!g_buttonHighlight || HighContrastActive()) return;
    bool dark = root.dock.background.ActualTheme() == ElementTheme::Dark;
    for (auto const& source : root.sources) {
        if (lens.lensCount >= kMaxButtonLenses) break;
        if (!source.included || source.life == Root::Source::Life::Retired || !source.plate) continue;
        auto states = source.states ? source.states->Read() : ButtonStates{};
        bool attention = states.attention || source.requestingAttention;
        bool active = states.active;
        if (!attention && !active) continue;
        auto owned = std::find_if(root.statePlates.begin(), root.statePlates.end(),
                                  [&](auto const& candidate) { return candidate.element == source.plate; });
        if (owned == root.statePlates.end() || owned->blocked) continue;
        if (owned->layoutOwned && !ButtonLensFits(source.plate.ActualWidth(), owned->appliedHeight)) continue;
        auto rects = DockSpaceRects(root, source.plate, owned->clipGeometry, scale);
        if (!rects) continue;
        double opacity = std::clamp(source.plate.Opacity() * double(source.visual ? source.visual.Opacity() : 1.f), 0.0, 1.0);
        auto index = StoreLens(lens, rects->native, rects->clip, rects->radii,
                               {rects->shape.x, rects->shape.y, rects->shape.z, 0},
                               ButtonLensTint(dark, attention, active), float(1.0 - opacity));
        lens.lensFades[index][2] = dark ? 1.f : 0.f;
        lens.lensFades[index][3] = float(scale);
        if (root.dock.liquid && anchorVisual && source.element.get())
            TrackPlateLens(root, index, source, source.plate, owned->clipGeometry, anchorVisual);
        else if (root.dock.liquid)
            root.dock.liquid->ClearLensProbe(index);
        accepted.emplace_back(source.plate, source.identity);
    }
    for (auto const& plate : root.statePlates) {
        if (lens.lensCount >= kMaxButtonLenses) break;
        bool isSystem = plate.systemButton && plate.element && plate.element.Name() == L"BackgroundElement";
        if ((!plate.trayHighlight && !isSystem) || !plate.element || plate.blocked || !plate.trayStates) continue;
        if (plate.element.Visibility() != Visibility::Visible) continue;
        auto states = plate.trayStates->Read();
        if (!states.active && !states.attention) continue;
        if (isSystem && plate.layoutOwned && !ButtonLensFits(plate.element.ActualWidth(), plate.appliedHeight)) continue;
        auto rects = DockSpaceRects(root, plate.element, plate.clipGeometry, scale);
        if (!rects) continue;
        double opacity = std::clamp(plate.element.Opacity(), 0.0, 1.0);
        auto index = StoreLens(lens, rects->native, rects->clip, rects->radii,
                               {rects->shape.x, rects->shape.y, rects->shape.z, 0},
                               ButtonLensTint(dark, states.attention, states.active), float(1.0 - opacity));
        lens.lensFades[index][2] = dark ? 1.f : 0.f;
        lens.lensFades[index][3] = float(scale);
        if (!TrackSystemButtonLens(root, index, plate, anchorVisual) && root.dock.liquid)
            root.dock.liquid->ClearLensProbe(index);
        accepted.emplace_back(plate.element, plate.buttonOwner);
    }
    for (auto const& widget : root.widgetPlates) {
        if (lens.lensCount >= kMaxButtonLenses) break;
        if (!widget.guard || !WidgetInsideDock(root, widget.surfaceElement)) continue;
        bool staticLens = false;
        if (widget.kind == Root::WidgetPlate::Kind::MediaCard) {
            bool cardHovered = widget.states && widget.states->Read().hovered;
            staticLens = widget.guard->companionVisible || (cardHovered && !root.pointerOver);
        } else if (widget.kind == Root::WidgetPlate::Kind::TrayAgenda ||
                   widget.kind == Root::WidgetPlate::Kind::Generic ||
                   widget.kind == Root::WidgetPlate::Kind::GenericCard) {
            bool vsmActive = widget.states && widget.states->Read().active;
            staticLens = widget.guard->wantsSurface || vsmActive;
        }
        if (!staticLens) continue;
        auto rects = WidgetDockRects(root, widget, scale);
        if (!rects) continue;
        auto index = StoreLens(lens, rects->native, rects->clip, rects->radii,
                               {rects->shape.x, rects->shape.y, rects->shape.z, 0},
                               ButtonLensTint(dark, false, true), 0.f);
        lens.lensFades[index][2] = dark ? 1.f : 0.f;
        lens.lensFades[index][3] = float(scale);
        if (root.dock.liquid) root.dock.liquid->ClearLensProbe(index);
    }
}

bool UpdateHover(Root& root) {
    Root::Hover next = root.hover;
    next.live = false;
    bool found = false;
    std::optional<Root::Hover> sameAsCurrent;
    auto consider = [&](Root::Hover const& candidate) -> bool {
        bool same = candidate.plate == root.hover.plate && candidate.widget == root.hover.widget &&
                    candidate.owner == root.hover.owner;
        if (!same) {
            next = candidate;
            found = true;
            return true;
        }
        if (!sameAsCurrent) sameAsCurrent = candidate;
        return false;
    };
    bool pointerPresent = root.pointerOver || !root.hoverPointer;
    if (pointerPresent) {
        for (auto const& source : root.sources) {
            if (!source.included || source.life == Root::Source::Life::Retired || !source.plate || !source.states) continue;
            auto states = source.states->Read();
            if (!states.hovered) continue;
            if (consider({source.plate, nullptr, source.identity, false, states.attention, states.active, states.pressed, true}))
                break;
        }
        if (!found) for (auto const& plate : root.statePlates) {
            bool isSystem = plate.systemButton && plate.element && plate.element.Name() == L"BackgroundElement";
            if ((!plate.trayHighlight && !isSystem) || !plate.element || plate.blocked || !plate.trayStates) continue;
            if (plate.element.Visibility() != Visibility::Visible) continue;
            auto states = plate.trayStates->Read();
            if (!states.hovered) continue;
            if (consider({plate.element, nullptr, plate.buttonOwner, plate.trayHighlight, states.attention, states.active, states.pressed, true}))
                break;
        }
        auto scanWidgets = [&](bool buttonsOnly) {
            for (auto const& widget : root.widgetPlates) {
                bool isButton = widget.kind == Root::WidgetPlate::Kind::MediaButton ||
                                widget.kind == Root::WidgetPlate::Kind::Generic;
                if (isButton != buttonsOnly) continue;
                if (!widget.guard || !WidgetInsideDock(root, widget.surfaceElement)) continue;
                ButtonStates vsm = widget.states ? widget.states->Read() : ButtonStates{};
                bool hovered = vsm.hovered || widget.guard->hovered;
                bool pressed = vsm.pressed || widget.guard->pressed;
                if (!hovered) continue;
                bool active = vsm.active || widget.guard->wantsSurface || widget.guard->companionVisible;
                if (consider({nullptr, widget.surfaceElement, widget.identity, widget.inTray, false, active, pressed, true}))
                    return true;
            }
            return false;
        };
        if (!found) scanWidgets(true);
        if (!found) scanWidgets(false);
        if (!found && sameAsCurrent) {
            next = *sameAsCurrent;
            found = true;
        }
    }
    if (!found && next.plate) {
        auto plate = std::find_if(root.statePlates.begin(), root.statePlates.end(),
                                  [&](auto const& candidate) { return candidate.element == next.plate && !candidate.blocked; });
        if (plate == root.statePlates.end()) next = {};
        else {
            auto observer = PlateObserver(root, *plate);
            auto states = observer ? observer->Read() : ButtonStates{};
            next.pressed = false;
            next.attention = states.attention;
            next.active = states.active;
        }
    } else if (!found && next.widget) {
        auto widget = std::find_if(root.widgetPlates.begin(), root.widgetPlates.end(),
                                   [&](auto const& candidate) { return candidate.surfaceElement == next.widget; });
        if (widget == root.widgetPlates.end() || !WidgetInsideDock(root, widget->surfaceElement)) next = {};
        else {
            next.pressed = false;
            next.attention = false;
            next.active = (widget->states && widget->states->Read().active) ||
                          (widget->guard && (widget->guard->wantsSurface || widget->guard->companionVisible));
        }
    }
    bool changed = next.plate != root.hover.plate || next.widget != root.hover.widget ||
                   next.live != root.hover.live || next.pressed != root.hover.pressed ||
                   next.attention != root.hover.attention || next.active != root.hover.active;
    root.hover = next;
    if (changed) {
        std::wstring states;
        auto plate = std::find_if(root.statePlates.begin(), root.statePlates.end(),
                                  [&](auto const& candidate) { return candidate.element == next.plate; });
        if (auto observer = plate != root.statePlates.end() ? PlateObserver(root, *plate) : nullptr)
            for (auto const& group : observer->groups) {
                auto state = group.element.CurrentState();
                states += std::wstring(group.element.Name()) + L"=" + std::wstring(state ? state.Name() : L"-") + L" ";
            }
        Wh_Log(L"[UWHOVER] owner=%p tray=%d widget=%d live=%d pressed=%d pointer=%d states: %ls",
               reinterpret_cast<void*>(next.owner), next.tray, bool(next.widget), next.live, next.pressed,
               root.pointerOver, states.c_str());
    }
    return changed;
}

void UpdateHoverPlate(Root& root) {
    auto& dock = root.dock;
    auto& plate = dock.hoverPlate;
    auto const& hover = root.hover;
    root.pointerOverCommitted = root.pointerOver;
    auto drop = [&] {
        if (plate.visual && dock.glassLayer) dock.glassLayer.Children().Remove(plate.visual);
        plate = {};
        CommitButtonGlass(root);
    };
    bool travelling = (g_theme == DockTheme::Glass || g_theme == DockTheme::Frosted) && g_buttonHighlight &&
                      dock.glassLayer && !HighContrastActive();
    if (!travelling || (!hover.plate && !hover.widget)) { drop(); return; }
    try {
        std::optional<PlateRects> rects;
        double cornerRadius = 4.0;
        if (hover.widget) {
            auto widget = std::find_if(root.widgetPlates.begin(), root.widgetPlates.end(),
                                       [&](auto const& candidate) { return candidate.surfaceElement == hover.widget; });
            if (widget != root.widgetPlates.end() && WidgetInsideDock(root, widget->surfaceElement)) {
                rects = WidgetDockRects(root, *widget, 1);
                if (rects) cornerRadius = rects->radii.x;
            }
        } else {
            auto owned = std::find_if(root.statePlates.begin(), root.statePlates.end(),
                                      [&](auto const& candidate) { return candidate.element == hover.plate; });
            rects = owned == root.statePlates.end() || owned->blocked
                        ? std::nullopt : DockSpaceRects(root, hover.plate, owned->clipGeometry, 1);
            if (rects) cornerRadius = hover.plate.CornerRadius().TopLeft;
        }
        if (!rects) { drop(); return; }
        auto theme = dock.background.ActualTheme();
        bool dark = theme == ElementTheme::Dark;
        auto compositor = dock.glassLayer.Compositor();
        if (plate.visual && plate.theme != theme) {
            dock.glassLayer.Children().Remove(plate.visual);
            plate = {};
        }
        if (!plate.visual) {
            plate.theme = theme;
            plate.edges = compositor.CreatePropertySet();
            for (auto name : {L"left", L"right", L"top", L"bottom"}) plate.edges.InsertScalar(name, 0);
            plate.geometry = compositor.CreateRoundedRectangleGeometry();
            auto offset = compositor.CreateExpressionAnimation(L"Vector2(edges.left + 0.25, edges.top + 0.25)");
            offset.SetReferenceParameter(L"edges", plate.edges);
            plate.geometry.StartAnimation(L"Offset", offset);
            auto size = compositor.CreateExpressionAnimation(
                L"Vector2(Max(0, edges.right - edges.left - 0.5), Max(0, edges.bottom - edges.top - 0.5))");
            size.SetReferenceParameter(L"edges", plate.edges);
            plate.geometry.StartAnimation(L"Size", size);
            plate.fill = compositor.CreateColorBrush(ElevationFill(dark, {.hovered = true}));
            plate.fill.ImplicitAnimations(ElevationFadeOf(compositor, compositor.CreateColorKeyFrameAnimation(), L"Color"));
            auto shape = compositor.CreateSpriteShape(plate.geometry);
            shape.FillBrush(plate.fill);
            shape.StrokeBrush(ElevationBorderBrush(compositor, dark));
            shape.StrokeThickness(0.5f);
            plate.visual = compositor.CreateShapeVisual();
            plate.visual.RelativeSizeAdjustment({1, 1});
            plate.visual.Shapes().Append(shape);
            plate.visual.Opacity(0);
            dock.glassLayer.Children().InsertAtTop(plate.visual);
        }
        auto const& clip = rects->clip;
        float target[4]{clip.x - clip.z, clip.x + clip.z, clip.y - clip.w, clip.y + clip.w};
        float r = float(std::max(0.0, ButtonClipRadius(2 * clip.z - 0.5, 2 * clip.w - 0.5, cornerRadius) - 0.25));
        plate.geometry.CornerRadius({r, r});
        plate.fill.Color(ElevationFill(dark, {.hovered = true, .pressed = hover.pressed, .attention = hover.attention}));
        BOOL animate = FALSE;  // Natural-motion animations ignore the system preference.
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animate, 0);
        bool shown = hover.live || root.pointerOver;
        float width = std::max(1.f, target[1] - target[0]);
        float currentCenter = (plate.target[0] + plate.target[1]) / 2;
        bool jump = plate.placed && std::abs(clip.x - currentCenter) > g_highlightTuning.jumpWidths * width;
        static constexpr PCWSTR kEdges[]{L"left", L"right", L"top", L"bottom"};
        if (!plate.placed || !std::equal(target, target + 4, plate.target)) {
            if (!plate.placed || !animate || jump || !plate.shown) {
                for (int e = 0; e < 4; ++e) {
                    plate.edges.StopAnimation(kEdges[e]);
                    plate.edges.InsertScalar(kEdges[e], target[e]);
                }
                if (jump && plate.shown) {
                    plate.visual.StopAnimation(L"Opacity");
                    plate.visual.Opacity(0);
                    plate.shown = false;
                }
            } else {
                int lead = clip.x > currentCenter ? 1 : 0;
                for (int e = 0; e < 4; ++e) {
                    float k = g_highlightTuning.stiffness, c = g_highlightTuning.damping;
                    if (e == lead) { k *= 2; c *= 1.41421f; }
                    auto spring = compositor.CreateSpringScalarAnimation();
                    spring.Period(std::chrono::duration_cast<winrt::Windows::Foundation::TimeSpan>(
                        std::chrono::duration<double>(2 * 3.14159265 / std::sqrt(double(k)))));
                    spring.DampingRatio(c / (2 * std::sqrt(k)));
                    spring.FinalValue(target[e]);
                    plate.edges.StartAnimation(kEdges[e], spring);
                }
            }
            std::copy_n(target, 4, plate.target);
            plate.placed = true;
        }
        if (shown != plate.shown) {
            auto fade = compositor.CreateScalarKeyFrameAnimation();
            fade.InsertKeyFrame(1, shown ? 1.f : 0.f);
            fade.Duration(std::chrono::milliseconds(shown && jump ? 150 : 200));
            plate.visual.StartAnimation(L"Opacity", fade);
            plate.shown = shown;
        }
        CommitButtonGlass(root, HoverPlateAccepted(root));
    } catch (...) {
        Wh_Log(L"[UWHOVER] travelling plate failed hr=%08X", winrt::to_hresult().value);
        drop();
    }
}

void PrepareLiquid(Root& root, Measurements const& m) {
    auto& dock = root.dock;
    if (g_theme != DockTheme::Liquid || !dock.highlights || !root.taskbar || !root.publishedShift) {
        StopLiquid(root);
        dock.liquidRetryAt = 0;
        dock.liquidFailures = 0;
        return;
    }
    if (dock.liquidRetryAt && GetTickCount64() < dock.liquidRetryAt) {
        StopLiquid(root);
        return;
    }
    if (!dock.liquid && LiquidRetriesExhausted(dock)) {
        RECT currentRect{};
        if (!GetWindowRect(root.taskbar, &currentRect) || EqualRect(&currentRect, &dock.lastLiquidRect)) {
            StopLiquid(root);
            return;
        }
        dock.liquidFailures = 0;
        dock.liquidRetryAt = 0;
    }
    // Startup discovery arrives through SendMessage/WH_CALLWNDPROC. WinRT
    // rejects compositor setup from that input-synchronous call (8001010D).
    if (!dock.liquid && !g_preparingLiquid) {
        if (!g_liquidPreparePending && g_dispatch &&
            PostMessage(g_dispatch, kPrepareLiquidMessage, 0, 0))
            g_liquidPreparePending = true;
        StopLiquid(root);
        return;
    }
    try {
        RECT taskbarRect{};
        if (!GetWindowRect(root.taskbar, &taskbarRect))
            throw winrt::hresult_error(HRESULT_FROM_WIN32(GetLastError()));
        // The breaker must also remember the bounds of a failed first initialization.
        dock.lastLiquidRect = taskbarRect;
        double scale = root.frame.XamlRoot().RasterizationScale();
        UINT pixelWidth = static_cast<UINT>(std::lround(
            dock.background.ActualWidth() * scale));
        UINT pixelHeight = static_cast<UINT>(std::lround(
            dock.background.ActualHeight() * scale));
        auto anchorElement = root.anchor.get();
        if (!anchorElement)
            throw winrt::hresult_error(E_PENDING, L"Optical anchor unavailable");
        double dockLeft = anchorElement.TransformToVisual(dock.background)
                              .TransformPoint({0, 0}).X - kDockPadding;
        double dockWidth = 2 * (m.center - dockLeft);
        if (!std::isfinite(dockLeft) || !std::isfinite(dockWidth) ||
            dockWidth <= 0)
            throw winrt::hresult_error(E_PENDING, L"Optical bounds unavailable");
        bool attached = false;
        if (!dock.liquid) {
            auto renderer = g_liquidHandoff.Take(root.taskbar, dock.visual.Compositor());
            if (!renderer) {
                renderer = std::make_shared<LiquidRenderer>();
                if (!renderer->Initialize(dock.visual.Compositor(), root.taskbar,
                                          pixelWidth, pixelHeight))
                    throw winrt::hresult_error(E_FAIL);
            }
            renderer->FollowDock(dock.geometry);
            dock.liquid = std::move(renderer);
            auto pointerSource = Media::VisualTreeHelper::GetParent(root.frame).try_as<UIElement>();
            root.glassPointer = std::make_unique<GlassPointerBinding>(
                pointerSource ? pointerSource : root.frame.as<UIElement>(), dock.background, dock.liquid);
            dock.liquid->SetMotionActive(!g_liquidMotionBatches.empty());
            dock.attachedVisual = dock.liquid->visualRoot;
            Hosting::ElementCompositionPreview::SetElementChildVisual(
                dock.background, dock.attachedVisual);
            attached = true;
        }
        double dockHeight = m.visibleDockHeight();
        auto dockOptics = g_liquidSettings;
        ResolveBodyTintTheme(dockOptics, root.dock.background.ActualTheme() == ElementTheme::Dark);
        auto lens = DockLens(dockLeft, m.insets.top, dockWidth, dockHeight, EffectiveDockRadius(dockWidth, dockHeight),
                             m.outline, g_dockBorder, dockOptics, scale);
        auto anchorVisual = Hosting::ElementCompositionPreview::GetElementVisual(anchorElement);
        auto accepted = AppendHoverLens(root, lens, scale, anchorVisual);
        AppendStateLenses(root, lens, scale, anchorVisual, accepted);
        root.pointerOverCommitted = root.pointerOver;
        dock.liquid->TrimLensProbes(lens.lensCount);
        dock.liquid->SetHighlightTuning(g_highlightTuning);
        if (!dock.liquid->UpdateGeometry(
                taskbarRect, pixelWidth, pixelHeight, lens, float(scale)))
            throw winrt::hresult_error(E_FAIL, L"Liquid renderer unavailable");
        if (attached) dock.liquid->UpdateSources();
        if(!CommitButtonGlass(root, accepted))
            throw winrt::hresult_error(E_FAIL, L"Button appearance unavailable");
        dock.liquidRetryAt = 0;
        if (dock.liquid->HasPresented()) dock.liquidFailures = 0;
        ArmLiquidTimer();
    } catch (...) {
        HRESULT error = winrt::to_hresult().value;
        StopLiquid(root);
        ScheduleLiquidRetry(dock, error);
    }
}

void RestoreDock(Root& root) {
    auto& dock=root.dock;
    dock.liquidRetryAt = 0;
    dock.liquidFailures = 0;
    RestoreGlass(root);
    if (!dock.clip) return;
    if (dock.visual.Clip() == dock.clip) {
        dock.visual.Clip(dock.originalClip);
        auto restored = dock.visual.Clip();
        Wh_Log(L"[UWDOCK] restored clip visual=%p original=%p current=%p verified=%d",
               winrt::get_abi(dock.visual), winrt::get_abi(dock.originalClip),
               winrt::get_abi(restored), restored == dock.originalClip);
    }
    else Wh_Log(L"[UWDOCK] clip ownership lost; external clip retained");
    dock.geometry.StopAnimation(L"Offset");
    dock.geometry.StopAnimation(L"Size");
    StopOutline(dock.outline);
    dock.morph = {};
    dock.geometry = nullptr;
    dock.outline = {};
    dock.clip = nullptr;
    dock.visual = nullptr;
    dock.originalClip = nullptr;
}

constexpr std::chrono::milliseconds kDockFadeDuration{150};
bool PrepareDock(OwnedDock& dock, FrameworkElement background,
                 DockInsets insets, DockOutline const& silhouette) {
    if (dock.clip) {
        return dock.background == background && dock.visual.Clip() == dock.clip &&
               dock.clip.Geometry() == dock.outline.geometry;
    }
    auto visual = Hosting::ElementCompositionPreview::GetElementVisual(background);
    auto compositor = visual.Compositor();
    auto geometry = compositor.CreateRoundedRectangleGeometry();
    double height = background.ActualHeight() - insets.top - insets.bottom;
    float radius = static_cast<float>(
        EffectiveDockRadius(background.ActualWidth(), height));
    geometry.CornerRadius({radius, radius});
    geometry.Offset({0, static_cast<float>(insets.top)});
    geometry.Size({static_cast<float>(background.ActualWidth()),
                   static_cast<float>(height)});
    auto outline = HullOutline(geometry, silhouette);
    auto clip = compositor.CreateGeometricClip(outline.geometry);
    dock.background = background;
    dock.visual = visual;
    dock.originalClip = visual.Clip();
    dock.clip = clip;
    dock.geometry = geometry;
    dock.outline = outline;
    visual.Clip(clip);
    if (dock.fadeIn) {
        dock.fadeIn = false;
        auto fade = compositor.CreateScalarKeyFrameAnimation();
        fade.InsertKeyFrame(0, 0);
        fade.InsertKeyFrame(1, 1, compositor.CreateCubicBezierEasingFunction({0.33f, 1.f}, {0.68f, 1.f}));
        fade.Duration(kDockFadeDuration);
        visual.StartAnimation(L"Opacity", fade);
    }
    return true;
}

// A shaped outline is a path morphed between its traces at two hull positions, u0 = -host and
// u1 = 2 * host, which bracket every reachable hull left edge. Every traced point is affine in that
// edge, so the linear morph is exact, and the controller's Progress is bound to the hull's Offset.X,
// so both bars move in the hull's compositor frame. The compositor samples Progress on a 1 ms time
// grid, so a wall is off by up to span * 1 ms / Duration: 15 DIP at 1 s on a 5120 DIP host, under
// 0.01 DIP at an hour. Returns whether it re-keyed: only when what the traces encode changed.
bool FollowOutline(OwnedDock& dock, CompositionPropertySet const& metrics, Measurements const& m) {
    if (dock.outline.kind != DrawnOutline::Kind::Path) return false;
    auto path = dock.outline.geometry.as<CompositionPathGeometry>();
    OwnedDock::MorphKey key{m.outline, static_cast<float>(m.insets.top),
                            static_cast<float>(m.insets.top + m.visibleDockHeight()),
                            static_cast<float>(m.center), static_cast<float>(m.host)};
    if (key == dock.morph) return false;
    float from = -key.host, span = 3 * key.host;
    auto hullAt = [&](float left) { return DockHull{left, key.top, 2 * key.center - left, key.bottom}; };
    auto compositor = path.Compositor();
    auto morph = compositor.CreatePathKeyFrameAnimation();
    auto linear = compositor.CreateLinearEasingFunction();
    morph.InsertKeyFrame(0, OutlinePath(key.outline, hullAt(from)), linear);
    morph.InsertKeyFrame(1, OutlinePath(key.outline, hullAt(from + span)), linear);
    morph.Duration(std::chrono::hours(1));
    // A clock tick can change the tray width. Starting a fresh timeline before
    // binding Progress exposes the full-width first keyframe for one frame.
    // Keep the controller tracking the hull as the path keyframes change.
    auto controller = path.TryGetAnimationController(L"Path");
    if (!controller || key.host != dock.morph.host) {
        metrics.InsertScalar(L"morphFrom", from);
        metrics.InsertScalar(L"morphSpan", span);
    }
    if (!controller) {
        controller = compositor.CreateAnimationController();
        controller.Pause();
        float left{};
        if (metrics.TryGetScalar(L"lead", left) != CompositionGetValueStatus::Succeeded)
            left = dock.geometry.Offset().x;
        controller.Progress(std::clamp((left - from) / span, 0.f, 1.f));
        auto progress = compositor.CreateExpressionAnimation(
            L"(dock.Offset.X - geometry.morphFrom) / geometry.morphSpan");
        progress.SetReferenceParameter(L"dock", dock.geometry);
        progress.SetReferenceParameter(L"geometry", metrics);
        controller.StartAnimation(L"Progress", progress);
    }
    path.StartAnimation(L"Path", morph, controller);
    dock.morph = std::move(key);
    return true;
}

bool IncludeSource(bool eligible, Root::Source::Life life) {
    return life != Root::Source::Life::Retired && (eligible || life == Root::Source::Life::Hiding);
}

double BoundaryThreshold(double& overhang, double start, double buttons,
                         double width, double localTrayLeft) {
    if (start - (width - buttons) / 2 < -1)
        overhang = start + buttons - localTrayLeft;
    else if (std::isfinite(overhang) && width - localTrayLeft - overhang > start + 1)
        overhang = NAN;
    return std::isfinite(overhang) ? width - localTrayLeft - overhang : -width;
}

std::wstring EdgeExpression(bool buttons = false) {
    if (buttons)
        return L"Vector3(geometry.shift + " + Correction() +
               L", geometry.vertical, 0)";
    return L"Vector3(Clamp(dock.Offset.X + dock.Size.X + geometry.trayDockBase"
           L", geometry.minX, geometry.maxX), geometry.trayVertical, 0)";
}

std::wstring HullLeft() {
    return L"Min(" + StripOrigin() + L" + anchor.Offset.X - geometry.padding, geometry.lead)";
}

void BindHull(CompositionRoundedRectangleGeometry const& hull, CompositionPropertySet const& metrics,
              Visual const& anchor) {
    auto compositor = hull.Compositor();
    auto offset = compositor.CreateExpressionAnimation(L"Vector2(" + HullLeft() + L", geometry.margin)");
    auto size = compositor.CreateExpressionAnimation(
        L"Vector2(2 * Max(0, geometry.center - (" + HullLeft() + L")), geometry.height)");
    for (auto const& expression : {offset, size}) {
        expression.SetReferenceParameter(L"geometry", metrics);
        expression.SetReferenceParameter(L"anchor", anchor);
    }
    hull.StartAnimation(L"Offset", offset);
    hull.StartAnimation(L"Size", size);
}

constexpr std::chrono::milliseconds kLeadDuration{333};

void LeadHull(Root& root, double target) {
    if (std::isnan(root.lead)) {
        root.metrics.InsertScalar(L"lead", static_cast<float>(target));
        root.lead = target;
        return;
    }
    if (std::abs(target - root.lead) < 0.01) return;
    root.lead = target;
    BOOL animate = FALSE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animate, 0);
    if (!animate) {
        root.metrics.StopAnimation(L"lead");
        root.metrics.InsertScalar(L"lead", static_cast<float>(target));
        return;
    }
    auto compositor = root.metrics.Compositor();
    auto ease = compositor.CreateScalarKeyFrameAnimation();
    ease.InsertKeyFrame(1, static_cast<float>(target),
                        compositor.CreateCubicBezierEasingFunction({0.33f, 1.f}, {0.68f, 1.f}));
    ease.Duration(kLeadDuration);
    root.metrics.StartAnimation(L"lead", ease);
}

void StopFollower(Root& root) {
    if (root.follower) {
        root.trayTranslation.element.StopAnimation(root.follower);
        root.buttonsTranslation.element.StopAnimation(root.buttonsFollower);
        root.trayTranslation.applied = root.trayTranslation.element.Translation();
        root.buttonsTranslation.applied = root.buttonsTranslation.element.Translation();
    }
    root.follower = nullptr;
    root.buttonsFollower = nullptr;
    root.anchor = {};
    root.nativeRightOverhang = NAN;
    root.lead = NAN;
    root.metrics = nullptr;
    RestoreStatePlates(root);
    root.sources.clear();
}

// Task buttons laid out in the strip. The repeater keeps recycled buttons as
// children parked at (-10000,-10000) with an empty slot after their windows
// close, so the child count stays high long after the buttons are gone.
int RealizedButtons(FrameworkElement const& repeater) {
    int realized = 0;
    int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
        if (!child || child.Visibility() != Visibility::Visible ||
            winrt::get_class_name(child) != L"Taskbar.TaskListButton")
            continue;
        auto slot = Controls::Primitives::LayoutInformation::GetLayoutSlot(child);
        if (EligibleSlot(slot.X, slot.Width, repeater.ActualWidth())) ++realized;
    }
    return realized;
}

void UpdateFollower(Root& root, FrameworkElement const& repeater,
                    Measurements const& m) {
    root.sourceLifecyclePending=false;
    int count = Media::VisualTreeHelper::GetChildrenCount(repeater);
    std::erase_if(root.sources, [](auto& source) {
        if (!source.element.get()) return true;
        source.included = false;
        source.plate = nullptr;
        return false;
    });
    if (RealizedButtons(repeater) > 64) throw winrt::hresult_error(E_BOUNDS);
    std::vector<uintptr_t> seen;
    for (int i = 0; i < count; ++i) {
        auto child = Media::VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
        if (!child || winrt::get_class_name(child) != L"Taskbar.TaskListButton") continue;
        auto slot = Controls::Primitives::LayoutInformation::GetLayoutSlot(child);
        bool eligible = child.Visibility() == Visibility::Visible &&
                        EligibleSlot(slot.X, slot.Width, repeater.ActualWidth());
        auto identity = CanonicalIdentity(child);
        seen.push_back(identity);
        auto source = std::find_if(root.sources.begin(), root.sources.end(),
            [&](auto const& value) { return value.identity == identity; });
        if (source == root.sources.end()) {
            if (!eligible) continue;
            // Windows uses handout Visuals for these outer buttons. Obtain that
            // same Visual for startup too; never request
            // a handout for the tray, repeater, icon or label facade targets.
            auto visual = Hosting::ElementCompositionPreview::GetElementVisual(child);
            root.sources.push_back({identity, winrt::make_weak(child), visual,
                                    Root::Source::Life::Active});
            source = root.sources.end() - 1;
        }
        ObserveButtonStates(*source,child);
        source->included = IncludeSource(eligible, source->life);
        if (!eligible && source->life != Root::Source::Life::Hiding) seen.pop_back();
    }
    std::erase_if(root.sources, [&](auto& source) {
        return std::find(seen.begin(), seen.end(), source.identity) == seen.end();
    });
    // ExperienceToggleButton already owns an Offset implicit animation on this
    // handout Visual. Start follows native centering but never participates in
    // app reordering; an app anchor would move the dock or force native fallback.
    auto start = Child(repeater, L"LaunchListButton");
    if (!start || start.Visibility() != Visibility::Visible ||
        start.ActualWidth() <= 0)
        throw winrt::hresult_error(E_PENDING, L"Start reference unavailable");
    bool anchorChanged = root.anchor.get() != start;
    if (!root.metrics)
        root.metrics = root.dock.visual.Compositor().CreatePropertySet();
    bool knownBoundary = std::isfinite(root.nativeRightOverhang);
    double threshold = BoundaryThreshold(
        root.nativeRightOverhang, m.startLeft, m.buttonsWidth,
        repeater.ActualWidth(), m.trayLeft - m.origin);
    if (!knownBoundary && std::isfinite(root.nativeRightOverhang))
        Wh_Log(L"[UWFOLLOW] boundary root=%p threshold=%.3f overhang=%.3f tick=%llu",
               winrt::get_abi(root.frame), threshold, root.nativeRightOverhang, GetTickCount64());
    root.metrics.InsertScalar(L"threshold", static_cast<float>(threshold));
    root.metrics.InsertScalar(L"shift", static_cast<float>(m.shift));
    root.metrics.InsertScalar(L"minX", static_cast<float>(-m.trayLeft));
    root.metrics.InsertScalar(L"maxX", static_cast<float>(m.host - m.trayWidth - m.trayLeft));
    root.metrics.InsertScalar(
        L"trayDockBase",
        static_cast<float>(m.origin - m.dockOrigin() - kDockPadding -
                           m.trayWidth - m.trayLeft));
    root.metrics.InsertScalar(L"dockOrigin", static_cast<float>(m.dockOrigin()));
    root.metrics.InsertScalar(L"center", static_cast<float>(m.center));
    root.metrics.InsertScalar(L"padding", static_cast<float>(kDockPadding));
    root.metrics.InsertScalar(L"margin", static_cast<float>(m.insets.top));
    root.metrics.InsertScalar(L"height",
                              static_cast<float>(m.visibleDockHeight()));
    root.metrics.InsertScalar(
        L"vertical",
        static_cast<float>((m.insets.top - m.insets.bottom) / 2));
    root.metrics.InsertScalar(L"trayVertical",
                              static_cast<float>((m.trayInsets.top - m.trayInsets.bottom) / 2));
    float radius = static_cast<float>(
        EffectiveDockRadius(m.host, m.visibleDockHeight()));
    auto band = static_cast<float>(m.visibleDockHeight());
    float bleed = OutlineDepth(m.outline, band) - band;
    root.metrics.InsertScalar(L"bleed", bleed);
    root.metrics.InsertScalar(L"bleedTop", m.atTop ? bleed : 0);
    root.dock.geometry.CornerRadius({radius, radius});
    RoundBleed(root.dock.outline, radius);
    double startRest = start.ActualOffset().x;
    LeadHull(root, m.dockOrigin() + m.shift + std::max(0.0, (threshold - startRest) / 2) + startRest - kDockPadding);
    FollowOutline(root.dock, root.metrics, m);
    if (root.follower && !anchorChanged) return;
    auto anchorVisual = Hosting::ElementCompositionPreview::GetElementVisual(start);
    auto animation =
        root.metrics.Compositor().CreateExpressionAnimation(EdgeExpression());
    auto buttonsAnimation =
        root.metrics.Compositor().CreateExpressionAnimation(EdgeExpression(true));
    animation.Target(L"Translation");
    buttonsAnimation.Target(L"Translation");
    for (auto const& expression : {animation, buttonsAnimation}) {
        expression.SetReferenceParameter(L"geometry", root.metrics);
        expression.SetReferenceParameter(L"anchor", anchorVisual);
    }
    animation.SetReferenceParameter(L"dock", root.dock.geometry);
    root.follower = animation;
    root.buttonsFollower = buttonsAnimation;
    root.anchor = winrt::make_weak(start);
    root.trayTranslation.installed = true;
    root.buttonsTranslation.installed = true;
    root.buttonsTranslation.element.StartAnimation(buttonsAnimation);
    root.trayTranslation.element.StartAnimation(animation);
    BindHull(root.dock.geometry, root.metrics, anchorVisual);
    BindBleed(root.dock.outline, root.dock.geometry, root.metrics);
}

void RestoreRoot(Root& root) {
    root.layout.Clear();
    WithdrawTray(root);
    try { RestoreTrayIcons(root); }
    catch (...) { Wh_Log(L"[UWTRAY] restoration-error"); }
    try { RestoreForeground(root); }
    catch (...) { Wh_Log(L"[UWFONT] restoration-error"); }
    try { StopFollower(root); }
    catch (...) { Wh_Log(L"[UWFOLLOW] stop failed hr=%08X", winrt::to_hresult().value); }
    for (auto* owned : {&root.buttonsTranslation, &root.trayTranslation}) {
        try { Restore(*owned); }
        catch (...) { Wh_Log(L"[UWPOS] restoration-error element=%p", winrt::get_abi(owned->element)); }
    }
    try { RestoreDock(root); }
    catch (...) { Wh_Log(L"[UWDOCK] restoration-error"); }
    root.measurementsReady = false;
}

void RetireRoot(Root& root) {
    if (root.retired) return;
    root.retired = true;
    root.glassPointer.reset();
    if (root.subscribed && root.frame) {
        try {
            root.frame.LayoutUpdated(root.layoutToken);
        } catch (...) {
            Wh_Log(L"[UWPOS] unsubscribe-error frame=%p",
                   winrt::get_abi(root.frame));
        }
        root.subscribed = false;
    }
    RestoreRoot(root);
    root.taskbar = nullptr;
    root.frame = nullptr;
}

void ReapRetiredRoots() {
    std::erase_if(g_roots, [](Root const& root) { return root.retired; });
}

IconBox PlaceIcon(Measurements const& m, DockInsets band, double inset, double top, double height) {
    double farSide = m.atTop ? m.dockHeight - m.insets.bottom : m.insets.top;
    top += (band.top - band.bottom) / 2;
    double bottom = top + height;
    return m.atTop ? IconBox{inset, farSide - bottom, farSide - top} : IconBox{inset, top - farSide, bottom - farSide};
}

std::wstring MeasureDockIcons(DockContent& content, FrameworkElement const& start, FrameworkElement const& repeater,
                              FrameworkElement const& tray, FrameworkElement const& background, Measurements const& m) {
    auto laidOut = [&](FrameworkElement const& carrier) {
        auto parent = Media::VisualTreeHelper::GetParent(carrier).as<UIElement>();
        if (!parent) throw winrt::hresult_error(E_PENDING);
        return parent.TransformToVisual(background).TransformPoint({0, 0}).Y + carrier.ActualOffset().y;
    };
    std::array<double, 3> buttonAt{}, trayAt{}, lastButtonAt{}, firstTrayAt{};
    try {
        FrameworkElement lastButton = start;
        double lastSlot = -INFINITY;
        for (int i = 0, count = Media::VisualTreeHelper::GetChildrenCount(repeater); i < count; ++i) {
            auto child = Media::VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
            if (!child || child.Visibility() != Visibility::Visible || winrt::get_class_name(child) != L"Taskbar.TaskListButton")
                continue;
            auto slot = Controls::Primitives::LayoutInformation::GetLayoutSlot(child);
            if (EligibleSlot(slot.X, slot.Width, repeater.ActualWidth()) && slot.X > lastSlot) lastButton = child, lastSlot = slot.X;
        }
        const auto startBox = ContentBox(start, repeater, /*useLayout=*/true);
        const double startX = start.ActualOffset().x;
        if (auto box = startBox) {
            buttonAt = {laidOut(repeater) + box->Y, box->Height, box->Width};
            content.buttonIcon = PlaceIcon(m, m.insets, kDockPadding + box->X - startX, buttonAt[0], buttonAt[1]);
        }
        if (auto box = lastButton == start ? startBox : ContentBox(lastButton, repeater)) {
            lastButtonAt = {laidOut(repeater) + box->Y, box->Height, box->Width};
            double left = lastButton == start ? startX : lastButton.TransformToVisual(repeater).TransformPoint({0, 0}).X;
            double right = left + lastButton.ActualWidth();
            content.lastButtonIcon = PlaceIcon(m, m.insets, kDockPadding + right - box->X - box->Width, lastButtonAt[0],
                                               lastButtonAt[1]);
        }
        if (auto box = TrayItemBox(tray, tray, true)) {
            trayAt = {laidOut(tray) + box->Y, box->Height, box->Width};
            content.trayIcon = PlaceIcon(m, m.trayInsets, kDockPadding + m.trayWidth - box->X - box->Width, trayAt[0], trayAt[1]);
        }
        if (auto box = TrayItemBox(tray, tray, false)) {
            firstTrayAt = {laidOut(tray) + box->Y, box->Height, box->Width};
            content.firstTrayIcon = PlaceIcon(m, m.trayInsets, kDockPadding + box->X, firstTrayAt[0], firstTrayAt[1]);
        }
    } catch (...) {
        content.buttonIcon = content.trayIcon = content.lastButtonIcon = content.firstTrayIcon = std::nullopt;
    }
    auto describe = [](std::optional<IconBox> const& box, std::array<double, 3> at) {
        wchar_t text[128];
        if (!box) return std::wstring(L"none");
        swprintf(text, ARRAYSIZE(text), L"%.1f in, laid out at %.1f+%.1f, %.1f wide, depth %.1f..%.1f", box->inset, at[0],
                 at[1], at[2], box->top, box->bottom);
        return std::wstring(text);
    };
    return L"start icon " + describe(content.buttonIcon, buttonAt) + L"; last tray icon " + describe(content.trayIcon, trayAt) +
           L"; last button icon " + describe(content.lastButtonIcon, lastButtonAt) + L"; first tray icon " +
           describe(content.firstTrayIcon, firstTrayAt);
}

void Refresh(Root& root) {
    if (root.retired) return;
    if (g_dockingDisabled || root.blocked) {
        RestoreRoot(root);
        return;
    }
    auto frame = root.frame;
    auto parent = Media::VisualTreeHelper::GetParent(frame).try_as<FrameworkElement>();
    auto grid = Child(frame, L"RootGrid");
    auto repeater = Child(grid, L"TaskbarFrameRepeater");
    auto start = Child(repeater, L"LaunchListButton");
    auto tray = Child(parent, L"SystemTray.SystemTrayFrame", true);
    auto background = Child(grid, L"Taskbar.TaskbarBackground", true);
    int realizedCount = repeater ? RealizedButtons(repeater) : 0;
    if (!parent || !repeater || !start || !tray || !background) {
        if (!root.fallbackReported)
            Wh_Log(L"[UWPOS] native fallback: required tree element missing");
        root.fallbackReported = true;
        RestoreRoot(root);
        return;
    }
    if (realizedCount > 64) {
        if (!root.fallbackReported)
            Wh_Log(L"[UWPOS] native fallback: realized button capacity=%d",
                   realizedCount);
        root.fallbackReported = true;
        RestoreRoot(root);
        return;
    }
    if ((root.buttonsTranslation.installed && root.buttonsTranslation.element != repeater) ||
        (root.trayTranslation.installed && root.trayTranslation.element != tray) ||
        (root.buttonsTranslation.installed && !root.follower && !StillOwned(root.buttonsTranslation)) ||
        (root.trayTranslation.installed && !root.follower && !StillOwned(root.trayTranslation))) {
        root.blocked = true;
        Wh_Log(L"[UWPOS] root blocked after ownership/tree change; re-enable to retry");
        RestoreRoot(root);
        return;
    }
    double host = parent.ActualWidth();
    double buttons = repeater.DesiredSize().Width;
    double trayWidth = tray.ActualWidth();
    auto overflow = Child(repeater, L"OverflowButton");
    bool overflowing = overflow &&
        Controls::Primitives::LayoutInformation::GetLayoutSlot(overflow).Width > 0;
    double origin = frame.ActualOffset().x + grid.ActualOffset().x + repeater.ActualOffset().x;
    if (!root.follower && std::abs(origin - frame.ActualOffset().x -
        repeater.TransformToVisual(frame).TransformPoint({0, 0}).X) > 1)
        throw winrt::hresult_error(E_NOTIMPL);
    double repeaterWidth = repeater.ActualWidth();
    double nativeCenter = origin + repeaterWidth / 2;
    double startTarget = Controls::Primitives::LayoutInformation::GetLayoutSlot(start).X;
    double expectedStart = (repeaterWidth - buttons) / 2;
    double trayLeft = tray.ActualOffset().x;
    Placement target{};
    DockContent content{g_buttonVerticalPadding, std::min(g_buttonCornerRadius, start.ActualWidth() / 2),
                        g_trayHighlightPadding, g_trayHighlightRadius};
    double band = background.ActualHeight() - DockInsetSum(background.ActualHeight());
    double radius = EffectiveDockRadius(host, band);
    std::wstring icons;
    bool curved = g_dockStyle.slant > 0 || g_dockStyle.shape == DockShape::EdgeArc ||
                  (g_dockStyle.layout == DockLayout::Unified && TrayDrop(g_dockStyle, band) > 0);
    if (curved && root.taskbar && band > 0) {
        Measurements early{.host = host, .trayWidth = trayWidth, .dockHeight = background.ActualHeight(),
                           .insets = GetDockInsets(root.taskbar, background.ActualHeight()), .atTop = TaskbarAtTop(root.taskbar)};
        early.trayInsets = TrayInsets(early.insets, early.atTop, TrayDrop(g_dockStyle, band));
        icons = MeasureDockIcons(content, start, repeater, tray, background, early);
    }
    DockFit fit = band > 0 ? FitDock(host, buttons, trayWidth, g_dockStyle, radius, band, content) : DockFit{};
    bool supported = !overflowing && background.ActualWidth() > 0 && band > 0 &&
        std::abs(frame.ActualWidth() - host) <= 1 &&
        Plan(host, buttons, trayWidth, nativeCenter, trayLeft, startTarget - expectedStart, target, fit);
    if (!supported) {
        if (!root.fallbackReported) Wh_Log(L"[UWPOS] native fallback host=%.3f frame=%.3f buttons=%.3f tray=%.3f center=%.3f start=%.3f overflow=%d root=%p repeaterWidth=%.3f expectedStart=%.3f trayLeft=%.3f",
            host, frame.ActualWidth(), buttons, trayWidth, nativeCenter, startTarget, overflowing,
            winrt::get_abi(frame), repeaterWidth, expectedStart, trayLeft);
        root.fallbackReported = true;
        RestoreRoot(root);
        return;
    }
    if (!root.follower && (!Prepare(repeater, root.buttonsTranslation) ||
                                   !Prepare(tray, root.trayTranslation))) {
        if (!root.fallbackReported)
            Wh_Log(L"[UWPOS] translation unavailable; native layout retained");
        root.fallbackReported = true;
        RestoreRoot(root);
        return;
    }
    root.fallbackReported = false;
    root.hostWidth = host;
    if (!ResolveTaskbar(root, host) || !PublishTray(root, target.trayX)) {
        RestoreRoot(root);
        return;
    }
    double buttonsCenter = fit.buttonsCenter, gap = fit.gap;
    double backgroundOrigin = background.TransformToVisual(parent).TransformPoint({0, 0}).X;
    Measurements m{
        .host = host,
        .origin = origin,
        .startLeft = startTarget,
        .trayLeft = trayLeft,
        .trayWidth = trayWidth,
        .buttonsWidth = buttons,
        .shift = buttonsCenter - nativeCenter,
        .center = buttonsCenter + (gap + trayWidth) / 2 - backgroundOrigin,
        .backgroundOrigin = backgroundOrigin,
        .dockHeight = background.ActualHeight(),
        .insets = GetDockInsets(root.taskbar, background.ActualHeight()),
        .atTop = TaskbarAtTop(root.taskbar),
    };
    m.trayInsets = TrayInsets(m.insets, m.atTop, TrayDrop(g_dockStyle, band));
    static std::map<void*, std::wstring> logged;
    std::wstring change;
    for (auto const& box : {content.buttonIcon, content.trayIcon, content.lastButtonIcon, content.firstTrayIcon}) {
        wchar_t text[48] = L"-;";
        if (box) swprintf(text, ARRAYSIZE(text), L"%.1f/%.1f/%.1f;", box->inset, box->top, box->bottom);
        change += text;
    }
    if (auto& last = logged[winrt::get_abi(tray)]; !icons.empty() && last != change) {
        last = change;
        Wh_Log(L"[UWSLANT] mirror host %.1f, tray %.1f wide, centre %.1f; %ls", m.host, m.trayWidth, m.center, icons.c_str());
    }
    m.outline = PlacedOutline(fit, g_dockStyle, trayWidth, radius, band, m.atTop, content);
    root.measurements = m;
    root.measurementsReady = true;
    if (!PrepareDock(root.dock, background, m.insets, m.outline)) {
        root.blocked = true;
        Wh_Log(L"[UWDOCK] clip ownership/tree change; root left native");
        RestoreRoot(root);
        return;
    }
    PrepareGlass(root);
    UpdateFollower(root, repeater, m);
    PrepareStatePlates(root, repeater, tray, m);
    PrepareWidgetPlates(root, grid, tray);
    UpdateHover(root);
    if (g_theme != DockTheme::Liquid) UpdateHoverPlate(root);
    PrepareTrayIcons(root, tray);
    if (!PublishTray(root, target.trayX)) {
        RestoreRoot(root);
        return;
    }
    PrepareLiquid(root, m);
    PrepareForeground(root, repeater, tray);
}

Root::Source* AttentionOwner(Root& root, DependencyObject const& node) {
    auto ancestor=Media::VisualTreeHelper::GetParent(node);
    for (unsigned depth=0; ancestor && ancestor!=root.frame && depth<32; ++depth) {
        for (auto& source:root.sources)
            if (source.life==Root::Source::Life::Active && source.element.get()==ancestor)
                return source.states && source.states->Read().attention ? &source : nullptr;
        ancestor=Media::VisualTreeHelper::GetParent(ancestor);
    }
    return nullptr;
}

void NoteAttentionAbsorbed(uintptr_t owner, RootLayoutSnapshot::Node const& node) {
    static std::map<uintptr_t,ULONGLONG> lastAt;
    auto now=GetTickCount64();
    auto& at=lastAt[owner];
    if (!at || now-at>5000)
        Wh_Log(L"[UWPOS] attention animation absorbed: node=%ls (%ls) owner=%p", node.values.name.c_str(),
               winrt::get_class_name(node.element).c_str(), reinterpret_cast<void*>(owner));
    at=now;
}

bool RootLayoutUnchanged(Root& root) {
    auto reject=[&](std::wstring why) { root.layoutReject=std::move(why); return false; };
    auto& saved=root.layout;
    if (!saved.ready || !root.measurementsReady || root.sourceLifecyclePending || root.retired || root.blocked ||
        g_dockingDisabled) return reject(L"no snapshot");
    RECT window{};
    auto insets=GetDockInsets(root.taskbar,root.dock.background.ActualHeight());
    if (!GetWindowRect(root.taskbar,&window) || !EqualRect(&window,&saved.window) ||
        root.frame.XamlRoot().RasterizationScale()!=saved.scale ||
        insets.top!=saved.insets.top || insets.bottom!=saved.insets.bottom ||
        HighContrastActive()!=saved.highContrast) return reject(L"window, scale, insets or contrast");
    for (auto const* owned : {&root.buttonsTranslation,&root.trayTranslation})
        if (owned->installed && !root.follower && !StillOwned(*owned)) return reject(L"translation ownership");
    auto& dock=root.dock;
    if (dock.clip && (dock.visual.Clip()!=dock.clip || dock.clip.Geometry()!=dock.outline.geometry))
        return reject(L"dock clip");
    if ((dock.material && (dock.fill.Fill()!=dock.material || dock.stroke.Fill()!=dock.transparentStroke)) ||
        (dock.attachedVisual && Hosting::ElementCompositionPreview::GetElementChildVisual(dock.background)!=dock.attachedVisual))
        return reject(L"dock material or visual");
    auto plateName=[](Root::StatePlate const& plate) { return std::wstring(std::wstring_view(plate.element.Name())); };
    for (auto const& plate:root.statePlates) {
        if (plate.blocked || !plate.element) continue;
        if (plate.fill && !plate.fill->refreshSucceeded) return reject(L"plate fill "+plateName(plate));
        if (plate.templateValues && !plate.trayHighlight)
            for (auto property:{PlateProperty::CornerRadius,PlateProperty::Margin,
                                PlateProperty::Height,PlateProperty::VerticalAlignment})
                if (!plate.templateValues->LocalUnchanged(property)) return reject(L"plate template "+plateName(plate));
        if (plate.clip && plate.visual.Clip()!=plate.clip) return reject(L"plate clip "+plateName(plate));
    }
    for (auto const& state:root.foregrounds)
        if (state.owned)
            if (auto text=state.element; !text ||
                text.ReadLocalValue(Controls::TextBlock::ForegroundProperty()).try_as<Media::Brush>()!=state.brush)
                return reject(L"foreground brush");
    size_t index{};
    auto parent=Media::VisualTreeHelper::GetParent(root.frame);
    saved.changes.clear();
    if (!saved.Visit(parent,index,false) || index!=saved.nodes.size()) return reject(L"tree changed");
    auto describe=[](RootLayoutSnapshot::Node const& previous, RootLayoutSnapshot::Values const& values) {
        auto const& was=previous.values;
        std::wstring text=L"node=";
        text+=std::wstring_view(was.name);
        text+=L" (";
        text+=std::wstring_view(winrt::get_class_name(previous.element));
        text+=L")";
        std::pair<bool,PCWSTR> fields[]{{was.slot!=values.slot,L" slot"},{was.size!=values.size,L" size"},
            {was.desired!=values.desired,L" desired"},{was.offset!=values.offset,L" offset"},
            {was.margin!=values.margin,L" margin"},{was.corners!=values.corners,L" corners"},
            {was.visibility!=values.visibility,L" visibility"},{was.theme!=values.theme,L" theme"}};
        for (auto [changed,field]:fields) if (changed) text+=field;
        return text;
    };
    std::vector<uintptr_t> owners;
    for (auto const& [node,values]:saved.changes) {
        auto const& previous=saved.nodes[node];
        auto measured=values;
        measured.desired=previous.values.desired;
        bool onlyDesired=measured==previous.values;
        auto plate=std::find_if(root.statePlates.begin(),root.statePlates.end(),
            [&](auto const& state) {
                if (state.element==previous.element) return true;
                return onlyDesired && state.templateValues &&
                       state.templateValues->root==previous.element;
            });
        if (plate==root.statePlates.end()) {
            if (auto* owner=AttentionOwner(root,previous.element)) { NoteAttentionAbsorbed(owner->identity,previous); continue; }
            return reject(describe(previous,values));
        }
        if (plate->blocked || !plate->templateValues || !plate->buttonOwner)
            return reject(L"untracked plate "+describe(previous,values));
        if(plate->trayHighlight || plate->systemButton) {owners.push_back(plate->buttonOwner);continue;}
        auto source=std::find_if(root.sources.begin(),root.sources.end(),
            [&](auto const& value) { return value.identity==plate->buttonOwner; });
        if (source==root.sources.end() || source->life==Root::Source::Life::Retired) return reject(L"plate owner retired");
        owners.push_back(plate->buttonOwner);
    }
    for (auto& [node,values]:saved.changes) saved.nodes[node].values=std::move(values);
    saved.changes.clear();
    for (auto owner:owners) RequestItemStateRefresh(owner);
    return true;
}

void RememberRootLayout(Root& root) {
    RootLayoutSnapshot saved;
    if (!root.measurementsReady || root.sourceLifecyclePending || !root.taskbar ||
        !GetWindowRect(root.taskbar,&saved.window)) {
        root.layout.Clear();
        return;
    }
    saved.scale=root.frame.XamlRoot().RasterizationScale();
    saved.insets=GetDockInsets(root.taskbar,root.dock.background.ActualHeight());
    saved.highContrast=HighContrastActive();
    size_t index{};
    saved.ready=saved.Visit(Media::VisualTreeHelper::GetParent(root.frame),index,true);
    if (!saved.ready) saved.Clear();
    root.layout=std::move(saved);
}

void NoteFullRefresh(Root& root) {
    ULONGLONG second = GetTickCount64() / 1000;
    if (root.refreshStorm.second != second) root.refreshStorm = {second, 0};
    if (++root.refreshStorm.count == 30)
        Wh_Log(L"[UWPOS] layout storm: 30 full refreshes within a second; last reject: %ls", root.layoutReject.c_str());
}

void OnLayout(winrt::weak_ref<FrameworkElement> const& weak, bool notification) {
    ActiveScope active;
    if (g_stopping || GetCurrentThreadId() != g_ownerThread || g_busy) return;
    auto frame = weak.get();
    if (!frame) return;
    BusyScope busy;
    for (auto& root : g_roots) {
        if (root.frame != frame) continue;
        try {
            if (!notification || !RootLayoutUnchanged(root)) {
                if (notification) NoteFullRefresh(root);
                Refresh(root);
                RememberRootLayout(root);
            }
            root.refreshFailures = 0;
        } catch (...) {
            auto error = winrt::to_hresult();
            bool expected = error.value == E_BOUNDS ||
                            error.value == E_PENDING ||
                            error.value == E_NOTIMPL;
            bool latch = !expected &&
                         ++root.refreshFailures >= kRefreshRetryLimit;
            if (expected) root.refreshFailures = 0;
            if (latch) root.blocked = true;
            if (expected || root.refreshFailures == 1 || latch)
                Wh_Log(L"[UWPOS] refresh-error hr=%08X attempt=%u%s",
                       error.value, root.refreshFailures,
                       expected ? L"; retryable native state" :
                       latch ? L"; root blocked, re-enable to retry" :
                               L"; retrying");
            RestoreRoot(root);
        }
        break;
    }
}

winrt::weak_ref<FrameworkElement> MotionEvent(
    void* abi, Root::Source::Life life, bool cancelled, bool refresh) noexcept {
    if (g_stopping || GetCurrentThreadId() != g_ownerThread || !abi) return {};
    try {
        winrt::Windows::Foundation::IUnknown borrowed{nullptr};
        winrt::copy_from_abi(borrowed, abi);
        auto node = borrowed.try_as<FrameworkElement>();
        for (unsigned depth = 0; node && depth < 32; ++depth) {
            if (winrt::get_class_name(node) == L"Taskbar.TaskListButton") break;
            node = Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>();
        }
        if (!node || winrt::get_class_name(node) != L"Taskbar.TaskListButton")
            return {};
        auto identity = CanonicalIdentity(node);
        for (auto& root : g_roots) {
            auto source = std::find_if(root.sources.begin(), root.sources.end(),
                [&](auto const& value) { return value.identity == identity && value.element.get() == node; });
            if (source == root.sources.end()) continue;
            auto next = NextLife(source->life, life, cancelled);
            if (next == source->life) return {};
            auto frame = winrt::make_weak(root.frame);
            source->life = next;
            root.sourceLifecyclePending=true;
            if (refresh) OnLayout(frame);
            return frame;
        }
    } catch (...) { Wh_Log(L"[UWFOLLOW] lifecycle failed hr=%08X", winrt::to_hresult().value); }
    return {};
}

LRESULT QueryCurrentTray(HWND taskbar) {
    if (g_stopping || g_busy || GetCurrentThreadId() != g_ownerThread) return 0;
    ActiveScope active;
    for (auto& root : g_roots) {
        if (root.taskbar != taskbar || !root.follower || !GetProp(taskbar, kTrayShift)) continue;
        try {
            auto tray = root.trayTranslation.element;
            auto parent = Media::VisualTreeHelper::GetParent(tray).try_as<FrameworkElement>();
            if (!parent) return 0;
            double shift = tray.TransformToVisual(parent).TransformPoint({0, 0}).X - tray.ActualOffset().x;
            double scale = root.frame.XamlRoot().RasterizationScale();
            if (!std::isfinite(shift * scale) || std::abs(shift) > root.hostWidth ||
                std::abs(shift * scale) > INT_MAX) return 0;
            return reinterpret_cast<LRESULT>(EncodeShift(static_cast<int>(std::lround(shift * scale))));
        } catch (...) { Wh_Log(L"[UWFOLLOW] popup sample failed hr=%08X", winrt::to_hresult().value); }
    }
    return 0;
}

std::optional<float> ButtonShift(HMONITOR monitor) {
    if (!monitor || g_busy) return {};
    Root* match{};
    for (auto& root : g_roots) {
        if (root.retired || MonitorFromWindow(root.taskbar, MONITOR_DEFAULTTONULL) != monitor) continue;
        if (match) return {};
        match = &root;
    }
    if (!match || !match->buttonsFollower) return {};
    auto repeater = match->buttonsTranslation.element;
    auto parent = Media::VisualTreeHelper::GetParent(repeater).try_as<FrameworkElement>();
    if (!parent) return {};
    double shift = repeater.TransformToVisual(parent).TransformPoint({0, 0}).X - repeater.ActualOffset().x;
    double scale = match->frame.XamlRoot().RasterizationScale();
    if (!std::isfinite(shift * scale) || std::abs(shift) > match->hostWidth) return {};
    return static_cast<float>(shift * scale);
}

// Each of these also rewrites the jump list's X, so adding our shift would move
// it twice.
constexpr std::wstring_view kJumpListAnchorMods[] = {
    L"taskbar-margin", L"taskbar-split", L"taskbar-multirow",
    L"taskbar-vertical", L"taskbar-jump-list-on-cursor-pos"};

using ComputeJumpViewPosition_t = HRESULT(WINAPI*)(
    void*, void*, int, winrt::Windows::Foundation::Point*, HorizontalAlignment*, VerticalAlignment*);
ComputeJumpViewPosition_t ComputeJumpViewPosition_Original;
HRESULT WINAPI ComputeJumpViewPosition_Hook(
    void* self, void* group, int index, winrt::Windows::Foundation::Point* point,
    HorizontalAlignment* horizontal, VerticalAlignment* vertical) {
    ActiveScope active;
    HRESULT hr = ComputeJumpViewPosition_Original(self, group, index, point, horizontal, vertical);
    if (FAILED(hr) || g_stopping) return hr;
    if (GetCurrentThreadId() != g_ownerThread) {
        static std::atomic<bool> reported;
        if (g_ownerThread && !reported.exchange(true))
            Wh_Log(L"[UWJUMP] called off the taskbar UI thread tid=%lu owner=%lu; native position kept",
                   GetCurrentThreadId(), g_ownerThread.load());
        return hr;
    }
    if (ModLoaded(kJumpListAnchorMods)) return hr;
    try {
        auto monitor = MonitorFromPoint({std::lround(point->X), std::lround(point->Y)},
                                        MONITOR_DEFAULTTONULL);
        if (auto shift = ButtonShift(monitor)) point->X += *shift;
    } catch (...) { Wh_Log(L"[UWJUMP] shift sample failed hr=%08X", winrt::to_hresult().value); }
    return hr;
}

void DiscoverExisting(HWND taskbar);
void ApplySavedSettings(HWND editor);
HWND g_pendingApplyEditor{};

void RefreshWatchedFrames() {
    std::vector<winrt::weak_ref<FrameworkElement>> frames;
    frames.reserve(g_roots.size());
    for (auto const& root : g_roots)
        if (!root.retired && root.frame) frames.push_back(winrt::make_weak(root.frame));
    for (auto const& frame : frames) OnLayout(frame);
}

void RefreshItemStates() {
    ActiveScope active;
    g_itemStateRefreshPending=false;
    if (g_stopping || g_busy || GetCurrentThreadId()!=g_ownerThread) return;
    BusyScope busy;
    for (auto& root : g_roots) {
        if (root.retired || root.blocked || !root.measurementsReady) continue;
        if (std::none_of(root.sources.begin(),root.sources.end(),
                        [](auto const& source) { return source.stateRefreshPending; }) &&
            std::none_of(root.statePlates.begin(),root.statePlates.end(),
                        [](auto const& plate) { return (plate.trayHighlight || plate.systemButton) && plate.stateRefreshPending; }) &&
            std::none_of(root.widgetPlates.begin(), root.widgetPlates.end(),
                        [](auto const& widget) { return widget.stateRefreshPending; })) continue;
        bool changed=false;
        try {
            std::vector<uintptr_t> dirtySources;
            for (auto& source : root.sources) {
                if (!std::exchange(source.stateRefreshPending,false)) continue;
                if (source.life==Root::Source::Life::Retired) continue;
                auto element=source.element.get();
                if (!element) continue;
                changed=true;
                ObserveButtonStates(source,element);
                dirtySources.push_back(source.identity);
            }
            std::vector<size_t> dirtyPlates;
            for(size_t i=0;i<root.statePlates.size();++i)
                if((root.statePlates[i].trayHighlight || root.statePlates[i].systemButton) &&
                   std::exchange(root.statePlates[i].stateRefreshPending,false)) {
                    dirtyPlates.push_back(i);
                    changed=true;
                }
            for (auto& widget : root.widgetPlates)
                if (std::exchange(widget.stateRefreshPending, false)) changed = true;
            bool hoverChanged=UpdateHover(root) || root.pointerOver!=root.pointerOverCommitted;
            auto insets=root.measurements.plateInsets();
            for (auto identity : dirtySources)
                for (auto& plate : root.statePlates)
                    if (plate.buttonOwner==identity)
                        PrepareStatePlate(root,plate,ButtonPlateLook(insets,false));
            auto trayInsets=root.measurements.trayPlateInsets();
            for (auto i : dirtyPlates) {
                auto& plate=root.statePlates[i];
                PrepareStatePlate(root,plate,plate.trayHighlight ? TrayPlateLook(trayInsets) : ButtonPlateLook(insets,false));
            }
            if (changed || hoverChanged) {
                if (g_theme==DockTheme::Liquid) PrepareLiquid(root,root.measurements);
                else UpdateHoverPlate(root);
            }
        } catch (...) {
            Wh_Log(L"[UWITEM] button state refresh failed hr=%08X",winrt::to_hresult().value);
            RestoreRoot(root);
        }
    }
}

struct ShaderProgressToast {
    HWND window{};
    ATOM windowClass{};
    ULONGLONG started{};
    ShaderCompilePhase lastPhase{ShaderCompilePhase::Idle};
    UINT dpi{96};

    static bool SystemDarkTheme() noexcept {
        DWORD light{}, size = sizeof(light);
        if (RegGetValueW(HKEY_CURRENT_USER,
                L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size) == ERROR_SUCCESS)
            return !light;
        return true;
    }

    void Paint(HWND hwnd) noexcept {
        auto progress = g_shaderProgress.load();
        bool compiling = progress.phase == ShaderCompilePhase::Compiling;
        if (!compiling && progress.phase != ShaderCompilePhase::Failed) {
            ValidateRect(hwnd, nullptr);
            return;
        }
        PAINTSTRUCT ps{};
        HDC dc = BeginPaint(hwnd, &ps);
        if (!dc) return;
        RECT rc{};
        GetClientRect(hwnd, &rc);
        int w = rc.right - rc.left, h = rc.bottom - rc.top;
        if (w <= 0 || h <= 0) { EndPaint(hwnd, &ps); return; }
        HDC mem = CreateCompatibleDC(dc);
        HBITMAP bmp = mem ? CreateCompatibleBitmap(dc, w, h) : nullptr;
        HGDIOBJ oldBmp = bmp ? SelectObject(mem, bmp) : nullptr;
        HDC target = oldBmp ? mem : dc;

        bool contrast = HighContrastActive();
        bool dark = !contrast && SystemDarkTheme();
        COLORREF bg = contrast ? GetSysColor(COLOR_WINDOW) : (dark ? RGB(30, 30, 34) : RGB(248, 248, 250));
        COLORREF fg = contrast ? GetSysColor(COLOR_WINDOWTEXT) : (dark ? RGB(245, 245, 247) : RGB(26, 26, 30));
        COLORREF sub = contrast ? GetSysColor(COLOR_WINDOWTEXT) : (dark ? RGB(168, 168, 176) : RGB(98, 98, 108));
        COLORREF track = contrast ? GetSysColor(COLOR_BTNSHADOW) : (dark ? RGB(58, 58, 66) : RGB(220, 222, 228));
        COLORREF accent = contrast ? GetSysColor(COLOR_HIGHLIGHT) : (dark ? RGB(96, 205, 255) : RGB(0, 120, 212));

        HBRUSH bgBrush = CreateSolidBrush(bg);
        FillRect(target, &rc, bgBrush);
        DeleteObject(bgBrush);

        auto px = [&](int dip) { return MulDiv(dip, int(dpi), 96); };
        PCWSTR label = !compiling ? L"Couldn’t compile Liquid glass shaders"
            : progress.completed == progress.total ? L"Finishing Liquid glass setup…"
            : L"Compiling Liquid glass shaders…";

        LOGFONTW lf{};
        lf.lfHeight = -px(12);
        lf.lfWeight = FW_SEMIBOLD;
        lf.lfQuality = CLEARTYPE_QUALITY;
        wcscpy_s(lf.lfFaceName, L"Segoe UI");
        HFONT font = CreateFontIndirectW(&lf);
        lf.lfWeight = FW_NORMAL;
        HFONT stepFont = CreateFontIndirectW(&lf);

        SetBkMode(target, TRANSPARENT);
        int padX = px(12), topY = px(compiling ? 3 : 10);
        int stepW = compiling ? px(82) : 0;
        RECT labelRect{padX, topY, w - padX - stepW, topY + px(20)};
        HGDIOBJ oldFont = font ? SelectObject(target, font) : nullptr;
        SetTextColor(target, fg);
        DrawTextW(target, label, -1, &labelRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        if (stepFont) SelectObject(target, stepFont);
        SetTextColor(target, sub);
        if (compiling) {
            // FXC provides no progress within a shader. Show elapsed time instead of guessing.
            auto seconds = (GetTickCount64() - started) / 1000;
            wchar_t text[32];
            swprintf_s(text, L"%d/%d   %llu:%02llu",
                       std::min(progress.completed + 1, int(progress.total)), int(progress.total),
                       seconds / 60, seconds % 60);
            RECT stepRect{labelRect.right, topY, w - padX, labelRect.bottom};
            DrawTextW(target, text, -1, &stepRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        } else {
            OffsetRect(&labelRect, 0, px(19));
            DrawTextW(target, L"Re-enable the mod to try again.", -1, &labelRect,
                      DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
        }
        if (oldFont) SelectObject(target, oldFont);
        if (font) DeleteObject(font);
        if (stepFont) DeleteObject(stepFont);

        if (compiling) {
            int barH = px(4);
            int barY = h - px(7) - barH;
            int barL = padX, barR = w - padX;
            int barW = std::max(barR - barL, 1);
            int rad = barH;
            HGDIOBJ oldPen = SelectObject(target, GetStockObject(NULL_PEN));
            HBRUSH trackBrush = CreateSolidBrush(track);
            HGDIOBJ oldBrush = SelectObject(target, trackBrush);
            RoundRect(target, barL, barY, barR + 1, barY + barH + 1, rad, rad);

            if (progress.completed) {
                int fillW = MulDiv(barW, progress.completed, progress.total);
                SelectObject(target, GetStockObject(DC_BRUSH));
                SetDCBrushColor(target, accent);
                RoundRect(target, barL, barY, barL + fillW + 1, barY + barH + 1, rad, rad);
            }
            SelectObject(target, oldBrush);
            SelectObject(target, oldPen);
            DeleteObject(trackBrush);
        }

        if (oldBmp) {
            BitBlt(dc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
            SelectObject(mem, oldBmp);
        }
        if (bmp) DeleteObject(bmp);
        if (mem) DeleteDC(mem);
        EndPaint(hwnd, &ps);
    }

    void Destroy() noexcept {
        if (!window) return;
        KillTimer(window, kShaderToastTimerId);
        KillTimer(window, kShaderToastDismissTimerId);
        DestroyWindow(window);
        window = nullptr;
        started = 0;
        lastPhase = ShaderCompilePhase::Idle;
    }

    void Update() noexcept {
        auto progress = g_shaderProgress.load();
        if (!g_explorer || g_stopping ||
            progress.phase == ShaderCompilePhase::Idle ||
            progress.phase == ShaderCompilePhase::Ready) {
            Destroy();
            return;
        }
        // Root discovery order is unrelated to which taskbar is primary.
        HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
        RECT tb{};
        MONITORINFO mi{};
        mi.cbSize = sizeof(mi);
        if (!taskbar || !GetWindowRect(taskbar, &tb) ||
            !GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST), &mi)) return;
        dpi = GetDpiForWindow(taskbar);
        auto px = [&](int dip) { return MulDiv(dip, int(dpi), 96); };
        int w = px(300);
        int h = px(progress.phase == ShaderCompilePhase::Compiling ? 36 : 58);
        int gap = px(10);
        int x = tb.left + (tb.right - tb.left - w) / 2;
        int y = TaskbarAtTop(tb, mi.rcMonitor) ? tb.bottom + gap : tb.top - h - gap;
        // Use only measured empty space. Keep the edge popup on crowded or auto-hidden bars.
        if (tb.bottom - tb.top >= h && tb.top >= mi.rcMonitor.top && tb.bottom <= mi.rcMonitor.bottom) {
            for (auto const& root : g_roots) {
                if (root.retired || root.taskbar != taskbar || !root.measurementsReady) continue;
                auto const& m = root.measurements;
                double scale = (tb.right - tb.left) / m.host;
                double center = m.center + m.backgroundOrigin;
                double half = (m.buttonsWidth + m.outline.gap + m.trayWidth) / 2 + kDockPadding + m.outline.reach;
                int right = tb.left + int(std::ceil((center + half) * scale)) + gap;
                int left = tb.left + int(std::floor((center - half) * scale)) - gap - w;
                if (right + w <= tb.right - gap) x = right;
                else if (left >= tb.left + gap) x = left;
                else break;
                y = tb.top + (tb.bottom - tb.top - h) / 2;
                break;
            }
        }
        x = std::clamp(x, int(mi.rcMonitor.left), std::max(int(mi.rcMonitor.left), int(mi.rcMonitor.right) - w));
        y = std::clamp(y, int(mi.rcMonitor.top), std::max(int(mi.rcMonitor.top), int(mi.rcMonitor.bottom) - h));

        if (!window) {
            HINSTANCE instance = GetModuleHandleW(nullptr);
            if (!windowClass) {
                WNDCLASSW wc{};
                wc.lpfnWndProc = Proc;
                wc.hInstance = instance;
                wc.lpszClassName = kShaderToastClass;
                windowClass = RegisterClassW(&wc);
            }
            if (!windowClass) return;
            window = CreateWindowExW(
                WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_LAYERED,
                kShaderToastClass, L"", WS_POPUP | WS_CLIPCHILDREN,
                x, y, w, h, taskbar, nullptr, instance, nullptr);
            if (!window) return;
            SetLayeredWindowAttributes(window, 0, 244, LWA_ALPHA);
            DWM_WINDOW_CORNER_PREFERENCE corners = DWMWCP_ROUND;
            DwmSetWindowAttribute(window, DWMWA_WINDOW_CORNER_PREFERENCE, &corners, sizeof(corners));
            BOOL dark = !HighContrastActive() && SystemDarkTheme();
            DwmSetWindowAttribute(window, DWMWA_USE_IMMERSIVE_DARK_MODE, &dark, sizeof(dark));
            COLORREF border = HighContrastActive() ? GetSysColor(COLOR_WINDOWTEXT)
                                                   : (dark ? RGB(66, 66, 72) : RGB(210, 210, 218));
            DwmSetWindowAttribute(window, DWMWA_BORDER_COLOR, &border, sizeof(border));
        } else {
            RECT current{};
            RECT desired{x, y, x + w, y + h};
            if (!GetWindowRect(window, &current) || !EqualRect(&current, &desired))
                SetWindowPos(window, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE);
        }

        if (progress.phase == ShaderCompilePhase::Compiling) {
            KillTimer(window, kShaderToastDismissTimerId);
            if (lastPhase != ShaderCompilePhase::Compiling) {
                started = GetTickCount64();
                SetTimer(window, kShaderToastTimerId, 1000, nullptr);
            }
            wchar_t title[96];
            swprintf_s(title, L"Compiling Liquid glass shader %d of %d",
                       std::min(progress.completed + 1, int(progress.total)), int(progress.total));
            SetWindowTextW(window, title);
        } else if (progress.phase == ShaderCompilePhase::Failed) {
            SetWindowTextW(window, L"Couldn’t compile Liquid glass shaders. Re-enable the mod to try again.");
            KillTimer(window, kShaderToastTimerId);
            if (lastPhase != ShaderCompilePhase::Failed)
                SetTimer(window, kShaderToastDismissTimerId, 3500, nullptr);
        }
        lastPhase = progress.phase;
        if (!IsWindowVisible(window)) ShowWindow(window, SW_SHOWNOACTIVATE);
        InvalidateRect(window, nullptr, FALSE);
    }

    static LRESULT CALLBACK Proc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) noexcept;
} g_shaderToast;

LRESULT CALLBACK ShaderProgressToast::Proc(HWND hwnd, UINT message, WPARAM wp, LPARAM lp) noexcept {
    if (message == WM_NCHITTEST) return HTTRANSPARENT;
    if (message == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    if (message == WM_ERASEBKGND) return 1;
    if (message == WM_PAINT) {
        g_shaderToast.Paint(hwnd);
        return 0;
    }
    if (message == WM_NCDESTROY && hwnd == g_shaderToast.window) {
        // The shell can destroy the owner while shaders are still compiling.
        g_shaderToast.window = nullptr;
        g_shaderToast.lastPhase = ShaderCompilePhase::Idle;
    }
    if (message == WM_TIMER && wp == kShaderToastTimerId) {
        g_shaderToast.Update();
        return 0;
    }
    if (message == WM_TIMER && wp == kShaderToastDismissTimerId) {
        g_shaderToast.Destroy();
        return 0;
    }
    return DefWindowProcW(hwnd, message, wp, lp);
}

LRESULT CALLBACK DispatchProc(HWND window, UINT message, WPARAM wp, LPARAM lp) {
    if (message == kShaderProgressMessage) {
        g_shaderToast.Update();
        return 0;
    }
    if(message==kRefreshPlateFillsMessage) {
        RefreshQueuedPlateFills();
        return 0;
    }
    if (message == WM_TIMER && wp == kApplySettingsTimerId) {
        KillTimer(window, kApplySettingsTimerId);
        ApplySavedSettings(std::exchange(g_pendingApplyEditor, nullptr));
        return 0;
    }
    if (message == WM_TIMER && wp == kDiscoveryTimerId) {
        ActiveScope active;
        if (g_busy && !g_stopping) return 0;
        KillTimer(window, kDiscoveryTimerId);
        auto pending = std::move(g_pendingDiscovery);
        g_pendingDiscovery.clear();
        if (g_stopping) return 0;
        for (HWND taskbar : pending) {
            DWORD pid{};
            if (GetWindowThreadProcessId(taskbar, &pid) == GetCurrentThreadId() &&
                pid == GetCurrentProcessId() &&
                (ClassIs(taskbar, L"Shell_TrayWnd") || ClassIs(taskbar, L"Shell_SecondaryTrayWnd")))
                DiscoverExisting(taskbar);
        }
        if (g_pendingDiscovery.empty()) g_fadeDockRoots = 0;
        return 0;
    }
    if (message == kQueryTrayCatalogMessage) {
        QueryTrayCatalog(reinterpret_cast<HWND>(wp));
        return 0;
    }
    if (message == kRefreshTrayImagesMessage) {
        ActiveScope active;
        RefreshLoadedTrayIcons();
        return 0;
    }
    if (message == kQueryPreviewMetricsMessage) {
        ActiveScope active;
        auto editor = reinterpret_cast<HWND>(wp);
        if (g_stopping || editor != g_editorWindow || GetCurrentThreadId() != g_ownerThread) return 0;
        auto metrics = MeasureTaskbarPreview(reinterpret_cast<HMONITOR>(lp));
        { std::lock_guard lock(g_previewMetricsMutex); g_previewMetrics = metrics; }
        if (editor == g_editorWindow) PostMessageW(editor, kPreviewMetricsMessage, 0, 0);
        return 0;
    }
    if (message == kApplySettingsMessage) {
        ApplySavedSettings(reinterpret_cast<HWND>(wp));
        return 0;
    }
    if (message == kQueryTrayMessage) return QueryCurrentTray(reinterpret_cast<HWND>(wp));
    if (message == kPrepareLiquidMessage) {
        g_liquidPreparePending = false;
        ActiveScope active;
        if (g_stopping) return 0;
        g_preparingLiquid = true;
        struct Unprepare { ~Unprepare() { g_preparingLiquid = false; } } unprepare;
        RefreshWatchedFrames();
        return 0;
    }
    if (message == kRefreshItemStatesMessage) {
        RefreshItemStates();
        return 0;
    }
    if (message == WM_TIMER && wp == kLiquidTimerId) {
        ApplyPendingForegroundSamples();
        bool active = RefreshTrayImageLoads();
        std::vector<winrt::weak_ref<FrameworkElement>> retries;
        ULONGLONG now = GetTickCount64();
        for (auto& root : g_roots) {
            auto& dock = root.dock;
            if (g_fontColorMode == FontColorMode::Adaptive &&
                (!root.foregrounds.empty() || !g_customTrayIcons.empty()) &&
                root.measurementsReady) {
                active = true;
                UpdateAdaptiveForeground(root);
            }
            if (dock.liquid) {
                active = true;
                HRESULT failure = dock.liquid->Failure();
                if (FAILED(failure)) {
                    Wh_Log(L"[UWLIQUID] renderer lost hr=%08X", failure);
                    StopLiquid(root);
                    ScheduleLiquidRetry(dock, failure);
                } else {
                    if (dock.liquid->HasPresented()) dock.liquidFailures = 0;
                    dock.liquid->UpdateSources();
                }
            } else if (dock.liquidRetryAt) {
                active = true;
                if (now >= dock.liquidRetryAt)
                    retries.push_back(winrt::make_weak(root.frame));
            }
        }
        if (g_liquidHandoff.Expire(now)) active = true;
        for (auto const& frame : retries) OnLayout(frame);
        if (!active) {
            KillTimer(window, kLiquidTimerId);
            g_liquidTimerArmed = false;
        }
        return 0;
    }
    if (message == kRestoreMessage) {
        g_shaderToast.Destroy();
        g_pendingPlateFills.clear();
        g_plateFillMessagePending=false;
        KillTimer(window, kDiscoveryTimerId);
        g_pendingDiscovery.clear();
        RestoreSettingsMenus();
        g_liquidPreparePending = false;
        g_itemStateRefreshPending = false;
        KillTimer(window, kLiquidTimerId);
        g_liquidTimerArmed = false;
        ApplyPendingForegroundSamples();
        StopLiquidMotionTracking();
        if (g_panelLocationHook) {
            UnhookWinEvent(g_panelLocationHook);
            g_panelLocationHook = nullptr;
        }
        for (auto& root : g_roots) RetireRoot(root);
        g_liquidHandoff.Release();
        ReleaseVector(g_roots);
        ClearLoadedTrayViews();
        DestroyWindow(window);
        g_dispatch = nullptr;
        return 0;
    }
    return DefWindowProc(window, message, wp, lp);
}

bool EnsureDispatcher() {
    DWORD current = GetCurrentThreadId(), empty = 0;
    g_ownerThread.compare_exchange_strong(empty, current);
    // ponytail: one taskbar UI thread, as observed on this machine. Additional
    // threads need separate dispatchers before extending the runtime matrix.
    if (g_ownerThread != current) return false;
    if (!g_dispatch) {
        g_dispatch = CreateWindowEx(0, kWindowClass, L"", 0, 0, 0, 0, 0,
                                    HWND_MESSAGE, nullptr,
                                    GetModuleHandle(nullptr), nullptr);
        if (g_dispatch && g_shaderProgress.load().phase == ShaderCompilePhase::Compiling)
            PostMessageW(g_dispatch, kShaderProgressMessage, 0, 0);
    }
    if (g_dispatch && !g_panelLocationHook) {
        g_panelLocationHook = SetWinEventHook(
            EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
            PanelLocationEvent, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
        if (!g_panelLocationHook)
            Wh_Log(L"[UWPANEL] location hook failed error=%lu", GetLastError());
    }
    if (g_dispatch) InstallSettingsMenuHooks();
    return g_dispatch != nullptr;
}

bool QueueTaskbarDiscovery(HWND taskbar) {
    if (g_stopping || !EnsureDispatcher()) return false;
    g_pendingDiscovery.insert(taskbar);
    // A timer avoids a repost loop if a nested COM message pump runs while the
    // layout is busy. Discovery never executes inside the synchronous hook.
    return SetTimer(g_dispatch, kDiscoveryTimerId, 50, nullptr) != 0;
}

void WatchFrame(FrameworkElement frame) {
    if (!frame || !EnsureDispatcher()) return;
    for (auto& root : g_roots)
        if (!root.retired && root.frame == frame) return;
    BusyScope busy;
    for (auto& root : g_roots) {
        if (root.retired || !root.frame) continue;
        try {
            if (!Media::VisualTreeHelper::GetParent(root.frame))
                RetireRoot(root);
        } catch (...) {
            RetireRoot(root);
        }
    }
    ReapRetiredRoots();
    Root root;
    root.frame = frame;
    auto weak = winrt::make_weak(frame);
    root.layoutToken =
        frame.LayoutUpdated([weak](auto&&, auto&&) { OnLayout(weak,true); });
    root.subscribed = true;
    if (g_fadeDockRoots) {
        root.dock.fadeIn = true;
        --g_fadeDockRoots;
    }
    try {
        g_roots.push_back(std::move(root));
    } catch (...) {
        frame.LayoutUpdated(root.layoutToken);
        throw;
    }
    Wh_Log(L"[UWPOS] watching frame=%p thread=%lu", winrt::get_abi(frame),
           GetCurrentThreadId());
}

void DiscoverExisting(HWND taskbar) {
    ActiveScope active;
    if (g_stopping) return;
    if (g_ownerThread && g_ownerThread != GetCurrentThreadId()) {
        Wh_Log(L"[UWPOS] startup unsupported UI thread taskbar=%p thread=%lu", taskbar, GetCurrentThreadId());
        return;
    }
    if (g_busy) {
        QueueTaskbarDiscovery(taskbar);
        return;
    }
    try {
        auto xamlRoot = ExistingRoot(taskbar);
        auto frame = xamlRoot ? Child(xamlRoot.Content().try_as<FrameworkElement>(),
                                      L"Taskbar.TaskbarFrame", true) : nullptr;
        if (!frame) {
            Wh_Log(L"[UWPOS] startup root unavailable taskbar=%p; native layout retained", taskbar);
            return;
        }
        for (auto& root : g_roots) {
            if (!root.retired && root.taskbar == taskbar && root.frame != frame)
                RetireRoot(root);
        }
        WatchFrame(frame);
        OnLayout(winrt::make_weak(frame));
        Wh_Log(L"[UWPOS] startup discovered taskbar=%p frame=%p published=%d", taskbar,
               winrt::get_abi(frame), GetProp(taskbar, kTrayShift) != nullptr);
    } catch (...) {
        Wh_Log(L"[UWPOS] startup discovery failed taskbar=%p hr=%08X", taskbar, winrt::to_hresult().value);
    }
}

LRESULT CALLBACK DiscoverHook(int code, WPARAM wp, LPARAM lp) {
    if (code == HC_ACTION && lp) {
        const auto& message = *reinterpret_cast<CWPSTRUCT*>(lp);
        if (g_discoverMessage && message.message == g_discoverMessage &&
            message.wParam == reinterpret_cast<WPARAM>(&g_discoverMessage)) QueueTaskbarDiscovery(message.hwnd);
    }
    return CallNextHookEx(nullptr, code, wp, lp);
}

bool RequestDiscovery(HWND taskbar) {
    DWORD pid{};
    DWORD thread = GetWindowThreadProcessId(taskbar, &pid);
    if (!g_discoverMessage || g_stopping || !thread || pid != GetCurrentProcessId() ||
        (!ClassIs(taskbar, L"Shell_TrayWnd") && !ClassIs(taskbar, L"Shell_SecondaryTrayWnd"))) return false;
    if (thread == GetCurrentThreadId()) {
        return QueueTaskbarDiscovery(taskbar);
    }
    HHOOK hook = SetWindowsHookEx(WH_CALLWNDPROC, DiscoverHook, nullptr, thread);
    if (!hook) return false;
    SendMessage(taskbar, g_discoverMessage, reinterpret_cast<WPARAM>(&g_discoverMessage), 0);
    BOOL removed = UnhookWindowsHookEx(hook);
    if (!removed) Wh_Log(L"[UWPOS] startup dispatch unhook failed error=%lu", GetLastError());
    return removed;
}

using Arrange_t = int(WINAPI*)(void*, Size, Size*);
Arrange_t Arrange_Original;
int WINAPI Arrange_Hook(void* self, Size size, Size* result) {
    ActiveScope active;
    int hr = Arrange_Original(self, size, result);
    if (g_stopping || FAILED(hr) || g_busy) return hr;
    try {
        if (!EnsureDispatcher()) return hr;
        FrameworkElement frame{nullptr};
        winrt::check_hresult(static_cast<IUnknown*>(self)->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(frame)));
        WatchFrame(frame);
    } catch (...) { Wh_Log(L"[UWPOS] discovery-error; no positioning for this pass"); }
    return hr;
}

bool ResolveStartupSymbols() {
    HMODULE module = LoadLibraryEx(
        L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"[UWPOS] failed to load taskbar.dll error=%lu", GetLastError());
        return false;
    }
    WindhawkUtils::SYMBOL_HOOK symbols[] = {
        {{LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_taskBandVtable},
        {{LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"}, &g_secondaryTaskBandVtable},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
         &GetTaskbarHost_Original},
        {{LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
         &GetSecondaryTaskbarHost_Original},
        {{LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"}, &g_frameHeight},
        {{LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"}, &Decref_Original},
        {{LR"(protected: long __cdecl CTaskListWnd::_ComputeJumpViewPosition(struct ITaskBtnGroup *,int,struct Windows::Foundation::Point &,enum Windows::UI::Xaml::HorizontalAlignment &,enum Windows::UI::Xaml::VerticalAlignment &)const )"},
         &ComputeJumpViewPosition_Original, ComputeJumpViewPosition_Hook,
         true},
    };
    if (!WindhawkUtils::HookSymbols(module, symbols, ARRAYSIZE(symbols))) return false;
    Wh_Log(L"[UWJUMP] jump-list anchor hook %s",
           ComputeJumpViewPosition_Original ? L"resolved" : L"unavailable; jump lists stay native");
    BYTE code[8]{};
    if (!ReadLocal(g_frameHeight, code) || !HostElementOffset(code, g_hostElementOffset)) {
        Wh_Log(L"[UWPOS] unsupported TaskbarHost::FrameHeight; startup lookup refused");
        return false;
    }
    g_discoverMessage = RegisterWindowMessage(L"Windhawk.UWPOS06.DiscoverExisting");
    Wh_Log(L"[UWPOS] startup symbols resolved hostElementOffset=%zu", g_hostElementOffset);
    return g_discoverMessage != 0;
}

bool HookTaskbarViewSymbols(HMODULE module) {
    WindhawkUtils::SYMBOL_HOOK hooks[] = {{
        {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
        &TaskbarConfiguration_GetFrameSize_Original,
        TaskbarConfiguration_GetFrameSize_Hook,
    }, {
        {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::ArrangeOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
        &Arrange_Original, Arrange_Hook,
    }, {
        {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarElementAnimator,struct winrt::Microsoft::UI::Xaml::Controls::IElementAnimatorOverrides>::StartHideAnimation(void *,unsigned int))"},
        &HideAnimation_Original, HideAnimation_Hook,
    }, {
        // MSVC COMDAT folding merges identical IUIElement9<T>::StartAnimation
        // consumers; Taskbar.View.dll 2609.12001.100.0 dropped the Controls::Image
        // alias while keeping UIElement and Controls::TextBlock.
        {
            LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IUIElement9<struct winrt::Windows::UI::Xaml::UIElement>::StartAnimation(struct winrt::Windows::UI::Composition::ICompositionAnimationBase const &)const )",
            LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IUIElement9<struct winrt::Windows::UI::Xaml::Controls::Image>::StartAnimation(struct winrt::Windows::UI::Composition::ICompositionAnimationBase const &)const )",
            LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IUIElement9<struct winrt::Windows::UI::Xaml::Controls::TextBlock>::StartAnimation(struct winrt::Windows::UI::Composition::ICompositionAnimationBase const &)const )",
        },
        &StartAnimation_Original, StartAnimation_Hook,
    }, {
        {LR"(public: __cdecl winrt::impl::consume_Microsoft_UI_Xaml_Controls_IElementAnimatorProtected<struct winrt::Taskbar::implementation::TaskbarElementAnimator>::OnHideAnimationCompleted(struct winrt::Windows::UI::Xaml::UIElement const &)const )"},
        &HideCompleted_Original, HideCompleted_Hook,
    }};
    if (!WindhawkUtils::HookSymbols(module, hooks, ARRAYSIZE(hooks)))
        return false;
    Wh_Log(L"[UWPOS] initialized v" WH_MOD_VERSION
           L"; screenshot-safe liquid glass, native animation follower, gap=12 theme=%d fontColor=%d trayGrayscale=%d heightMethod=automatic",
           static_cast<int>(g_theme), static_cast<int>(g_fontColorMode),
           g_grayscaleTrayIcons);
    return true;
}

bool TryHookTaskbarView(HMODULE module, bool apply) {
    bool expected = false;
    if (!module ||
        !g_taskbarViewHookStarted.compare_exchange_strong(expected, true))
        return false;
    if (!HookTaskbarViewSymbols(module)) {
        Wh_Log(L"[UWPOS] Taskbar.View.dll symbol hook failed");
        return false;
    }
    if (apply) Wh_ApplyHookOperations();
    g_taskbarViewReady = true;
    return true;
}

void Wh_ModAfterInit();

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR path, HANDLE file, DWORD flags) {
    HMODULE module = LoadLibraryExW_Original(path, file, flags);
    if (module && GetModuleHandleW(L"SystemTray.dll") == module) HookTrayLoaded(module, true);
    if (module && GetModuleHandle(L"Taskbar.View.dll") == module &&
        TryHookTaskbarView(module, true))
        Wh_ModAfterInit();
    return module;
}

void SetModConfiguration(settingsjson::JsonObject const& local) {
    g_dockCornerRadius = LocalClamped(local, L"cornerRadius");
    g_buttonCornerRadius = LocalClamped(local, L"buttonCornerRadius");
    g_buttonVerticalPadding = LocalClamped(local, L"buttonVerticalPadding");
    g_trayHighlightPadding = LocalClamped(local, L"tray.highlightPadding");
    g_trayHighlightRadius = LocalClamped(local, L"tray.highlightRadius");
    g_dockStyle = ReadDockStyle(local);
    g_dockEdgeDistance = g_dockStyle.shape != DockShape::Island ? 0 : LocalClamped(local, L"edgeDistance");
    g_buttonElevation = LocalBool(local, L"button.elevation");
    g_buttonHighlight = LocalBool(local, L"button.highlight");
    g_modOverrideMode = ModOverrideMode(LocalChoice(local, L"button.modOverride"));
    g_highlightTuning = {float(LocalClamped(local, L"highlight.stiffness")), float(LocalClamped(local, L"highlight.damping")),
                         float(LocalClamped(local, L"highlight.jumpWidths")), LocalClamped(local, L"highlight.blobSize") / 100.f};
    bool trayEnabled = LocalBool(local, L"tray.enabled");
    g_grayscaleTrayIcons = trayEnabled && LocalBool(local, L"tray.grayscale");
    g_customTrayIcons = trayEnabled ? ReadTrayOverrides(local) : TrayOverrides{};
    g_theme = ParseTheme(LocalString(local, L"theme"));
    g_dockBorder = ReadBorder(local, L"dockBorder");
    g_fontColorMode = ParseFontColor(LocalString(local, L"fontColor"));
    g_adaptiveWindowMs = LocalClamped(local, L"adaptive.windowSeconds") * 10;
    if (g_theme == DockTheme::Liquid) g_liquidSettings = ReadLiquidSettings(local);
    try {
        g_appliedSettingsDocument = SettingsDocument(local);
    } catch (...) {
        Wh_Log(L"[UWSET] settings document unavailable");
    }
}

void LoadModConfiguration() {
    struct Apartment {
        HRESULT initialized = RoInitialize(RO_INIT_MULTITHREADED);
        ~Apartment() { if (SUCCEEDED(initialized)) RoUninitialize(); }
    } apartment;
    settingsjson::JsonObject local{nullptr};
    try {
        g_settingsPath = LocalSettingsPath();
        local = ReadLocalSettings(g_settingsPath);
    } catch (...) {
        Wh_Log(L"[UWSET] local settings path unavailable; using built-in defaults");
    }
    SetModConfiguration(local);
}

void ApplySavedSettings(HWND editor) {
    ActiveScope active;
    if (g_stopping) return;
    if (g_busy) {
        // A timer, as discovery uses: a nested COM message pump inside the busy
        // scope would dispatch a repost at once and spin until the scope exits.
        g_pendingApplyEditor = editor;
        SetTimer(g_dispatch, kApplySettingsTimerId, 50, nullptr);
        return;
    }
    bool applied = false;
    try {
        auto settings = ReadLocalSettings(g_settingsPath);
        auto document = settings ? SettingsDocument(settings) : std::string{};
        bool unchanged = settings && document == g_appliedSettingsDocument;
        bool uiOnly = settings && !unchanged && !g_appliedSettingsDocument.empty() &&
            SettingsDocument(settings, false) ==
                SettingsDocument(ParseSettingsToml(g_appliedSettingsDocument), false);
        if (settings && (uiOnly || (unchanged && g_customTrayIcons.empty()))) {
            g_appliedSettingsDocument = std::move(document);
            applied = true;
        } else if (settings) {
            {
                BusyScope busy;
                ++g_configurationGeneration;
                g_fadeDockRoots = std::max(g_fadeDockRoots,
                    unsigned(std::count_if(g_roots.begin(), g_roots.end(), [](Root const& r) { return !r.retired; })));
                for (auto& root : g_roots) {
                    g_liquidHandoff.Hold(std::move(root.dock.liquid));
                    RetireRoot(root);
                }
                g_roots.clear();
                {
                    std::lock_guard lock(g_foregroundResultsMutex);
                    g_foregroundResults.clear();
                }
                SetModConfiguration(settings);
                if (g_theme != DockTheme::Liquid) g_liquidHandoff.Release();
            }
            Wh_ModAfterInit();
            RefreshLoadedTrayIcons();
            applied = !g_stopping;
        }
    } catch (...) {
        Wh_Log(L"[UWSET] could not apply saved settings");
    }
    if (editor && editor == g_editorWindow)
        PostMessageW(editor, kSettingsAppliedMessage, applied ? 0 : 1, 0);
}

BOOL Wh_ModInit() {
    LoadModConfiguration();
    wchar_t path[MAX_PATH];
    if (!GetModuleFileName(nullptr, path, ARRAYSIZE(path))) return FALSE;
    auto name = wcsrchr(path, L'\\');
    g_explorer = name && !_wcsicmp(name + 1, L"explorer.exe");
    if (!WindhawkUtils::SetFunctionHook(SetWindowPos, PanelSetWindowPos, &SetWindowPos_Original) ||
        !WindhawkUtils::SetFunctionHook(DestroyWindow, PanelDestroyWindow, &DestroyWindow_Original)) return FALSE;
    if (!g_explorer) {
        Wh_Log(L"[UWPANEL] initialized v" WH_MOD_VERSION
               L" Shell positioning hooks");
        return TRUE;
    }
    if (!WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, PanelDwmAttribute,
                                        &DwmSetWindowAttribute_Original)) return FALSE;
    DWORD alignment = 0, bytes = sizeof(alignment);
    LSTATUS alignmentRead = RegGetValue(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
                    L"TaskbarAl", RRF_RT_REG_DWORD, nullptr, &alignment, &bytes);
    if (alignmentRead == ERROR_FILE_NOT_FOUND) {
        Wh_Log(L"[UWPOS] TaskbarAl not set; using the Windows default, Center");
    } else if (alignmentRead != ERROR_SUCCESS || alignment != 1) {
        Wh_Log(L"[UWPOS] centered native alignment required");
        return FALSE;
    }
    if (!ResolveStartupSymbols()) return FALSE;
    ResolveTrayPreferenceSymbols();
    WNDCLASS wc{};
    wc.lpfnWndProc = DispatchProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.lpszClassName = kWindowClass;
    g_windowClass = RegisterClass(&wc);
    if (!g_windowClass) return FALSE;
    auto taskbarView = GetModuleHandleW(L"Taskbar.View.dll");
    auto systemTray = GetModuleHandleW(L"SystemTray.dll");
    if (taskbarView) {
        if (!TryHookTaskbarView(taskbarView, false)) {
            UnregisterClass(kWindowClass, wc.hInstance);
            g_windowClass = 0;
            return FALSE;
        }
    }
    if (systemTray) HookTrayLoaded(systemTray, false);
    if (!taskbarView || !systemTray) {
        HMODULE kernelBase = GetModuleHandle(L"kernelbase.dll");
        auto loadLibraryExW = kernelBase
            ? reinterpret_cast<LoadLibraryExW_t>(
                  GetProcAddress(kernelBase, "LoadLibraryExW"))
            : nullptr;
        if (!loadLibraryExW ||
            !WindhawkUtils::SetFunctionHook(
                loadLibraryExW, LoadLibraryExW_Hook,
                &LoadLibraryExW_Original)) {
            UnregisterClass(kWindowClass, wc.hInstance);
            g_windowClass = 0;
            return FALSE;
        }
        Wh_Log(L"[UWPOS] waiting for taskbar XAML modules");
    }
    return TRUE;
}

void RefreshTaskbarHeight() {
    HWND taskbar = FindWindow(L"Shell_TrayWnd", nullptr);
    DWORD pid{};
    if (!taskbar || !GetWindowThreadProcessId(taskbar, &pid) ||
        pid != GetCurrentProcessId())
        return;
    SendMessage(taskbar, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE, 0);
}

void Wh_ModAfterInit() {
    if (!g_explorer || g_stopping) return;
    if (!g_taskbarViewReady) {
        HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) TryHookTaskbarView(module, true);
    }
    if (!g_taskbarViewReady) return;
    std::vector<HWND> taskbars;
    for (auto name : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND window{};
        for (int i = 0; i < 16 && (window = FindWindowEx(nullptr, window, name, nullptr)); ++i) {
            DWORD pid{};
            GetWindowThreadProcessId(window, &pid);
            if (pid != GetCurrentProcessId()) continue;
            taskbars.push_back(window);
        }
    }
    for (HWND window : taskbars)
        if (!RequestDiscovery(window)) Wh_Log(L"[UWPOS] startup dispatch failed taskbar=%p", window);
    RefreshTaskbarHeight();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"[UWLIQUID] unload thread=%lu owner=%lu", GetCurrentThreadId(), g_ownerThread.load());
    g_stopping = true;
    g_dockingDisabled = true;
    g_compositorProcessCache.Stop();
    CloseSettingsEditor();
    while (g_active) Sleep(1);
    if (HWND window = g_dispatch) SendMessage(window, kRestoreMessage, 0, 0);
    if (g_explorer) RefreshTaskbarHeight();
    // Unbounded on purpose: Windhawk unmaps the DLL after Wh_ModUninit, and a retirement
    // still inside a capture call would return into unmapped code.
    auto started = GetTickCount64();
    bool logged = false;
    while (g_active || g_retiring) {
        if (!logged && GetTickCount64() - started >= 2000) {
            logged = true;
            Wh_Log(L"[UWLIQUID] unload waiting for capture teardown");
        }
        Sleep(1);
    }
    RestorePanels(nullptr, !g_explorer);
    // An in-flight D3DCompile must return before Windhawk unmaps this DLL.
    g_liquidShaders.Stop();
}

void Wh_ModUninit() {
    if (g_shaderToast.windowClass) {
        UnregisterClassW(kShaderToastClass, GetModuleHandleW(nullptr));
        g_shaderToast.windowClass = 0;
    }
    if (g_windowClass) UnregisterClass(kWindowClass, GetModuleHandle(nullptr));
}
