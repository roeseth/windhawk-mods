#pragma once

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
