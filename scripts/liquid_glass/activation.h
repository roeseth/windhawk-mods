#pragma once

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
