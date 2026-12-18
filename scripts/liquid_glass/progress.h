#pragma once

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
