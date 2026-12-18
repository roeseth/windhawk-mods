#pragma once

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
