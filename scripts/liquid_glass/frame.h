#pragma once

#include "liquid_glass_core.h"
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
