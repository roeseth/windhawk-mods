#pragma once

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
