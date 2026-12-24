// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the ground cut where a path
// is laid, how a station's platform is laid out, what a camera sees in each of a ride's shots and pictures laid over the screen.
#include "exact_math.h"
#include "golf_paths.h"
#include "in_place_call.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zg;

// ---- the ground cut for a path ----------------------------------------------------------------------------------------------------------------
void activated(uint8_t *object) {
    if (!(object[0x2c] & 1)) of(0x800860, object);
}
uint8_t *all_paths() {
    uint8_t *&its = at<uint8_t *>(0x130625c);
    if (!its) {
        void *const room = memory(0xd0);
        its = room ? tell<uint8_t *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
        activated(its);
    }
    return its;
}
void raised(uint32_t x, int32_t height, uint32_t z) {   // (the game hands z over in ebx)
    uint32_t function = 0x716160, a, c, d;
    __asm__ volatile("pushl %[height]\n\tpushl %[x]\n\tcall *%%eax" : "=a"(a), "=c"(c), "=d"(d) : "0"(function), "b"(z), [height] "S"(height), [x] "D"(x) : "memory", "cc");
}
struct CutGround {
    enum Side : uint32_t { LEFT, RIGHT, BACK, FRONT };   // (x less, x more, z less, z more; a square's corners are 0 to 3 too)
    enum Slope : uint32_t { FLAT, UP_TWO, DOWN_TWO, NONE, UP_ONE, DOWN_ONE };
    struct Place {   // of a path: made by the game from the path itself
        uint32_t unknown;
        uint8_t x, unknown_x[3], z, unknown_z[3];
        uint32_t state, owner[5], slope;
        uint32_t side;
        int32_t height;
        explicit Place(void *path) {
            in_place::reference_null(owner);
            tell(0x7141a0, this, path);
        }
        ~Place() { tell(0x40f730, (uint32_t *)owner); }
    };
    uint8_t *const self;
    const Place &place;

    bool corner(float height, int32_t x, int32_t z, uint32_t which) const { return tell<uint8_t>(0x715f20, nullptr, height, (uint32_t)(uint8_t)x, (uint32_t)(uint8_t)z, which) != 0; }
    bool edge(float height, int32_t x, int32_t z, uint32_t first, uint32_t second, bool is_sloped) const {
        return tell<uint8_t>(0x715cc0, nullptr, height, (uint32_t)(uint8_t)x, (uint32_t)(uint8_t)z, first, second, (uint32_t)is_sloped) != 0;
    }

    // The squares beside a path are cut to its height at that side, then those at the corners, and from each corner on to the next side.
    struct Beside {
        int32_t x, z;
        uint32_t first, second;   // (the corners of its edge)
        struct Corner { int32_t x, z; uint32_t which; int32_t on_x, on_z; uint32_t on_which; } corners[2];
    };
    static bool is_away(uint32_t side, int32_t x, int32_t z) { return side == LEFT ? x < 0 : side == RIGHT ? x > 0 : side == BACK ? z < 0 : z > 0; }
    void laid(uint32_t slope) const {
        static constexpr Beside BESIDE[] = {
            {-1, 0, 1, 3, {{-1, -1, 3, 0, -1, 2}, {-1, 1, 1, 0, 1, 0}}},
            {1, 0, 0, 2, {{1, -1, 2, 0, -1, 3}, {1, 1, 0, 0, 1, 1}}},
            {0, -1, 2, 3, {{-1, -1, 3, -1, 0, 1}, {1, -1, 2, 1, 0, 0}}},
            {0, 1, 0, 1, {{-1, 1, 1, -1, 0, 3}, {1, 1, 0, 1, 0, 2}}},
        };
        static constexpr int32_t RISES[] = {0, 2, -2, 0, 1, -1};
        const uint32_t side = place.side, x = place.x, z = place.z;
        const float low = (float)place.height, high = (float)(place.height + RISES[slope]);
        // the end that a flat path goes on from is left alone, and of a slope the lower one
        const uint32_t end = slope == DOWN_TWO || slope == DOWN_ONE ? side ^ 1 : side;
        for (uint32_t i = 0; i < 4; i++) {
            if (slope != FLAT && i / 2 != side / 2) continue;
            const Beside &its = BESIDE[i];
            const float height = slope != FLAT && i == side ? high : low;
            if (!edge(height, x + its.x, z + its.z, its.first, its.second, slope != FLAT || i != side)) continue;
            if (i == RIGHT && end == BACK) continue;   // (the game asks for its second corner only where it has the first)
            for (const Beside::Corner &at : its.corners) {
                if (is_away(end, at.x, at.z) || !corner(height, x + at.x, z + at.z, at.which)) continue;
                if (at.on_x ? side / 2 == 1 : side / 2 == 0) corner(height, x + at.on_x, z + at.on_z, at.on_which);
            }
        }
    }
    void own_corners() const {   // (of a path with corners of its own)
        struct Two { struct { uint32_t which, height; } its[2]; };
        static constexpr Two CORNERS[] = {{{{3, 0x1a0}, {1, 0x198}}}, {{{2, 0x1a4}, {0, 0x19c}}}, {{{2, 0x198}, {3, 0x19c}}}, {{{0, 0x1a0}, {1, 0x1a4}}}};
        if (field(self, 0x150) != 2 || place.side > FRONT) return;
        for (const auto &one : CORNERS[place.side].its) tell(0x715f20, nullptr, field(self, one.height), (uint32_t)place.x, (uint32_t)place.z, one.which);
    }
};

// 0x7162e0
void __thiscall ground_cut(uint8_t *self, uint8_t *path) {
    g_repeats_zg++;
    const CutGround::Place place(path);
    if (place.state == 1 && path) {
        const struct { uint32_t unknown[3]; void *object; } holder = {{}, path};   // (looked up as through a handle)
        uint8_t *const part = (uint8_t *)find_interface((uint8_t *)&holder, &at<const int32_t>(0x130638c));
        if (part && part[0xbc]) return;
    }
    uint8_t *const all = all_paths();
    const CutGround its{self, place};
    if (place.slope <= CutGround::DOWN_ONE && place.slope != CutGround::NONE) its.laid(place.slope);
    else its.own_corners();
    float box[4];
    tell(0x71da80, all, (float *)box, (uint32_t)place.z, (uint32_t)place.x, place.side);
    constexpr float A_SQUARE = 2;   // (at least, each way)
    if (__builtin_fabsl((Exact)box[0] - box[2]) < A_SQUARE || __builtin_fabsl((Exact)box[1] - box[3]) < A_SQUARE || place.slope == CutGround::NONE) return;
    raised(place.x, place.height, place.z);
}

// ---- how a station's platform is laid out -----------------------------------------------------------------------------------------------------
// From the file of the platform's overlay, which its track says or else its ride; one without says it itself.
struct Platform {
    enum : uint32_t { OVERLAY = 0x6b8, RIDE = 0x6f4, TRACK = 0x700, HEIGHT = 0x848, OFFSET = 0x84c, IS_WALKED_ALONG = 0x850, STEP_OFFSET = 0x854, STEP_BASE = 0x858, INSIDE_OFFSET = 0x85c, IS_CHANGED = 0x860 };
    static constexpr float QUARTER = 0.25f;
    uint8_t *const self;

    template <class T = float> T &its(uint32_t at) const { return field<T>(self, at); }
    static Block no_bytes() { return ((Block(__fastcall *)(uint8_t))0xbd0520)(1); }
    struct Value {   // one of the file's, by name
        uint32_t unknown[2];
        union { float number; uint32_t word; };
        uint32_t rest[4];
        enum Kind : uint32_t { NUMBER = 0x5a36f0, FLAG = 0x5a3510 };
        Value(Kind kind, const char *name, const OpenFile &file) { tell(kind, this, name, &file, 1u); }
        Value(const Value &) = delete;
        ~Value() { tell(0xbd1880, this); }
        bool there() const { return tell<uint8_t>(0xbd1420, (void *)this, 0u) != 0; }
        float or_else(float usual) const { return there() ? number : usual; }
    };
    static void complains(const Text &path, const char *what) {
        const Text message(wide_text(what));
        of(0x468450, &path.block, &message.block);
    }
    void read(const Text &path) const {
        ((void(__cdecl *)())0xbdadc0)();
        const OpenFile file(path.block);
        ((void(__cdecl *)())0xbd9fa0)();
        const Value height(Value::NUMBER, "PlatformHeight", file), offset(Value::NUMBER, "PlatformOffset", file), is_along(Value::FLAG, "WalkAlongPlatform", file), step_offset(Value::NUMBER, "StepXOffset", file),
            step_base(Value::NUMBER, "StepXBase", file), inside(Value::NUMBER, "InsideEntranceExitXOffset", file);
        if (!height.there()) complains(path, "no PlatformHeight defined in overlay");
        if (!offset.there()) complains(path, "no PlatformOffset defined in overlay");
        if (!step_offset.there()) complains(path, "no StepXOffset defined in overlay");
        its<uint32_t>(HEIGHT) = height.word, its<uint32_t>(OFFSET) = offset.word, its<bool>(IS_WALKED_ALONG) = is_along.word != 0, its<uint32_t>(STEP_OFFSET) = step_offset.word;
        its(STEP_BASE) = step_base.or_else(1);
        its(INSIDE_OFFSET) = inside.or_else(0);
    }
    void laid_out(float height, float offset, bool is_along, float step_base) const { its(HEIGHT) = height, its(OFFSET) = offset, its<bool>(IS_WALKED_ALONG) = is_along, its(STEP_OFFSET) = QUARTER, its(STEP_BASE) = step_base, its(INSIDE_OFFSET) = 0; }
    void done() const {
        Text name(no_bytes());
        uint8_t *const track = its<uint8_t *>(TRACK), *const ride = its<uint8_t *>(RIDE);
        const char *own = track ? field<const char *>(track, 0xb8) : nullptr;
        if (!own) own = field<const char *>(ride, 0x38);
        if (own) {
            let_go(name.block);
            name.block = made_by(0xbcfb10, own);
        } else {
            laid_out(0, 0, true, 1);
            its<uint32_t>(HEIGHT) = field(ride, 0x30), its<uint32_t>(OFFSET) = field(ride, 0x34);
        }
        Block &overlay = its<Block>(OVERLAY);
        uint8_t compares = 0;
        const bool is_other = tell<int32_t>(0xcd5260, &compares, &name.block, &overlay) != 0;
        {
            Text wide;
            tell(0xbcfef0, &wide.block, &name.block);
            text_shared(overlay, wide.block);
        }
        if (overlay->length) {
            Text path;
            tell(0x5a4a90, self, &path.block);
            const bool is_there = [&] {
                const Bytes where(path.block);
                return of<uint8_t>(0xbdac20, &where.block) != 0;
            }();
            if (!is_there) {
                complains(path, "no platform for overlay");
                let_go(overlay);
                overlay = wide_text("");
            }
            if (overlay->length) read(path);
        }
        if (tell<uint8_t>(0xbb4190, its<void *>(RIDE), 0xfu)) laid_out(0, 2, false, 2);
        uint8_t *const now = its<uint8_t *>(RIDE);
        const uint8_t kind = of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, now))[1];
        if (kind >= 3 && field(now, 0x1a0)) its<bool>(IS_WALKED_ALONG) = false;
        if (is_other) its<bool>(IS_CHANGED) = true;
    }
};

// 0x5a63b0
void __fastcall platform_laid_out(uint8_t *self) {
    g_repeats_zg++;
    Platform{self}.done();
}

// ---- a shape drawn, by how it is painted ------------------------------------------------------------------------------------------------------
struct Matrix { float m[16]; };
constexpr Matrix SAME = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
struct Device {   // what draws: places are set for it, and pictures
    enum Place : uint32_t { WORLD, VIEW, PICTURE };
    void *const it;
    void placed(Place which, const Matrix *place) const { ask(it, 0xb8, (uint32_t)which, place); }
    void takes(const void *picture, uint32_t stages, uint32_t from) const { ask(it, 0xbc, picture, stages, from); }
};
struct Painter {
    enum : uint32_t { ALL = 0, ORDER = 0x90, PICTURE = 0xa8, SHIFT = 0xb0, IS_PLACED = 0xb4, IS_LIT = 0xb5 };
    enum Kind : uint32_t { PLAIN, PAINTED, OWN_PLACE, OTHER };
    struct Shape { uint32_t kind, unknown[1], picture[2], more[20]; uint8_t is_lit, rest[0x5b]; int32_t shift; uint32_t last[4]; };
    static_assert(__builtin_offsetof(Shape, is_lit) == 0x60 && __builtin_offsetof(Shape, shift) == 0xbc && sizeof(Shape) == 0xd0);
    uint8_t *const self;
    const uint32_t which, with;

    template <class T = uint8_t> T &its(uint32_t at) const { return field<T>(self, at); }
    static Device device() { return {at<void *>(0x13d0db8)}; }
    void shifted(int32_t by, float share) const {   // (how far its picture is moved along)
        its<int32_t>(SHIFT) = by;
        at<float>(0x14002fc) = share;
        at<uint16_t>(0x1400304) |= 1;
        const Device to = device();
        of(0xcd75c0, (void *)0x1400160);
        to.placed(Device::PICTURE, &at<Matrix>(0x1400240));
    }
    void shift_as(const Shape &shape) const {
        if (shape.shift != its<int32_t>(SHIFT)) shifted(shape.shift, kept(((Exact)shape.shift * 0.0025f + 1.0f) - 1.0f));
    }
    void picture_of(const Shape &shape) const {
        uint32_t *const now = &its<uint32_t>(PICTURE);
        if (shape.picture[0] == now[0] && shape.picture[1] == now[1]) return;
        now[0] = shape.picture[0], now[1] = shape.picture[1];
        void *const pictures = singleton(0x425920);
        tell(0x9f8b40, field<void *>(pictures, 0x78), now[0], now[1]);
    }
    void placed() const {
        if (its(IS_PLACED)) return;
        its(IS_PLACED) = 1;
        const Matrix same = SAME;
        device().placed(Device::WORLD, &same);
    }
    void unlit() const {
        if (!its(IS_LIT)) return;
        its(IS_LIT) = 0;
        device().takes(nullptr, 0, 0);
    }
    void lit_as(const Shape &shape) const {
        const uint8_t is_lit = shape.is_lit;
        if (is_lit == its(IS_LIT)) return;
        its(IS_LIT) = is_lit;
        uint8_t *const light = at<uint8_t *>(0x12f4b0c);
        if (!is_lit || !light) return device().takes(nullptr, 0, 0);
        device().takes(light + 0x30, 0xf, 0);
        ask(device().it, 0xa4, 3u, 2u);
    }
    void drawn(uint32_t how) const { tell(how, self, which, with); }
    void draws() const {
        struct InOrder { uint32_t shape, unknown; };
        const Shape &shape = its<const Shape *>(ALL)[its<const InOrder *>(ORDER)[which].shape];
        const uint32_t kind = shape.kind;
        if (kind > OTHER) return;
        if (kind == PLAIN) {
            if (its<int32_t>(SHIFT)) shifted(0, 0);
            placed();
            unlit();
            return drawn(0x971060);
        }
        picture_of(shape);
        shift_as(shape);
        if (kind != OWN_PLACE) placed();
        if (kind == PAINTED) lit_as(shape);
        else unlit();
        drawn(kind == PAINTED ? 0x971700 : kind == OWN_PLACE ? 0x9718a0 : 0x9719c0);
        if (kind == OWN_PLACE) its(IS_PLACED) = 0;
    }
};

// 0x971cd0
void __thiscall shape_drawn(uint8_t *self, uint32_t which, uint32_t with) {
    g_repeats_zg++;
    Painter{self, which, with}.draws();
}

// ---- pictures laid over the screen ------------------------------------------------------------------------------------------------------------
// Each of them mixes with what is on the screen under it: that part of the screen is copied to a picture first, which is made anew when
// the screen's kind of picture has changed.
struct Overlays {
    enum : uint32_t { FIRST = 0x10, COUNT = 0x190 };
    struct One { void *picture; uint32_t unknown[3]; float x, y, mode; uint32_t more; float wide, high; uint32_t last[2]; };
    static_assert(sizeof(One) == 0x30);
    struct Area { int32_t x0, y0, x1, y1; };
    static uint8_t *&copy() { return at<uint8_t *>(0x13d301c); }   // (of the screen)
    static int32_t wide(void *picture) { return ask<int32_t>(picture, 4); }
    static int32_t high(void *picture) { return ask<int32_t>(picture, 8); }
    static uint32_t format(void *picture) { return ask(picture, 0xc); }
    static int32_t less(int32_t a, int32_t b) { return a < b ? a : b; }
    static int32_t more(int32_t a, int32_t b) { return a > b ? a : b; }
    static float share(int32_t of_it, int32_t whole_one) {   // (no more than all)
        const float its = kept((Exact)of_it / whole_one);
        return its > 1.0f ? 1.0f : its;
    }
    void *const device;
    void *const screen = ask<void *>(device, 0xcc);
    int32_t screen_wide, screen_high;
    float size[2];

    void placed(uint32_t which, const Matrix *place) const { ask(device, 0xb8, which, place); }
    void copy_ready() const {
        const uint32_t now = format(screen);
        if (copy()) {
            if (format(copy()) == now) return;
            if (uint8_t *const old = copy()) {
                uint32_t &holders = field(old, 4);
                if (holders == 1) ask(old, 0, 1u);
                else holders--;
            }
        }
        uint32_t side = 1;   // (a power of two)
        for (int32_t rest = high(screen); rest > 1; rest >>= 1) side <<= 1;
        copy() = ((uint8_t * (__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfcd30)(format(screen), side, side, 0, 0);
    }
    void laid(const One &one) const {
        const int32_t left = whole(one.x), top = whole(one.y);
        Area area = {left, top, whole(one.wide) + left, whole(one.high) + top};
        const float mode = one.mode;
        area = {more(area.x0, 0), more(area.y0, 0), less(area.x1, screen_wide), less(area.y1, screen_high)};
        const int32_t across = area.x1 - area.x0, down = area.y1 - area.y0;
        if (across <= 0 || down <= 0) return;
        const int32_t copy_wide = wide(copy()), copy_high = high(copy());
        const Area part = {0, 0, less(copy_wide, across), less(copy_high, down)};
        ask(copy(), 0x2c, screen, &area, &part);

        const Exact for_wide = (Exact)1.0f / size[0];
        const float for_high = kept((Exact)1.0f / size[1]);
        Matrix place = {};   // (from the screen's own measures to -1 to 1)
        place.m[0] = kept(across * 2 * for_wide);
        place.m[5] = kept((Exact)(-down * 2) * for_high);
        place.m[10] = mode == 0 ? 1 : 0;
        place.m[12] = kept(area.x0 * 2 * for_wide - 1.0f);
        place.m[13] = kept((Exact)(-area.y0 * 2) * for_high + 1.0f);
        place.m[14] = mode, place.m[15] = 1;
        Matrix was[3];
        for (uint32_t i = 0; i < 3; i++) was[i] = *ask<const Matrix *>(device, 0xb4, i);
        placed(0, &place);
        const Matrix *const same = &at<const Matrix>(0x10f2fa0);
        placed(1, same), placed(2, same);

        Matrix on_picture = {};
        on_picture.m[0] = share(across, copy_wide), on_picture.m[5] = share(down, copy_high);
        void *const picture = one.picture;
        struct { uint32_t room[18]; } effect;
        void *surface = of<void *>(0xbfc470, copy());
        uint8_t none = 0;
        void *const made = tell<void *>(0xc03040, (void *)&effect, &surface, (const Matrix *)&on_picture, &none, &none, &none, &none, &none, &none, &none, &none, &none, &none, &none, &none, &none, &none);
        ask(device, 0xb0, at(0x13d3018), made);
        ask(device, 0x34);
        ask(device, 0x44, picture);
        ask(device, 0x50);
        if (!--field<uint16_t>(picture, 4)) ask(picture, 4);
        for (uint32_t i = 0; i < 3; i++) placed(i, &was[i]);
    }
};

// 0xc03170
uint8_t __thiscall overlays_drawn(uint8_t *self, void *device) {
    g_repeats_zg++;
    int32_t &count = field<int32_t>(self, Overlays::COUNT);
    if (!count) return 0;
    Overlays its{device};
    its.copy_ready();
    its.screen_wide = Overlays::wide(its.screen), its.screen_high = Overlays::high(its.screen);
    ask(its.screen, 0x10, (float *)its.size);
    for (int32_t i = 0; i < count; i++) its.laid(((const Overlays::One *)(self + Overlays::FIRST))[i]);
    ask(Overlays::copy(), 0x38);
    count = 0;
    return 1;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7162e0[] = {0x6a, 0xff, 0x68, 0x13, 0xb8, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZG::GroundCut", 0x7162e0, first_0x7162e0, (&ground_cut), &g_repeats_zg);
static const uint8_t first_0x5a63b0[] = {0x6a, 0xff, 0x68, 0x26, 0x2c, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZG::PlatformLaidOut", 0x5a63b0, first_0x5a63b0, (&platform_laid_out), &g_repeats_zg);
static const uint8_t first_0x971cd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZG::ShapeDrawn", 0x971cd0, first_0x971cd0, (&shape_drawn), &g_repeats_zg);
static const uint8_t first_0xc03170[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZG::OverlaysDrawn", 0xc03170, first_0xc03170, (&overlays_drawn), &g_repeats_zg);
