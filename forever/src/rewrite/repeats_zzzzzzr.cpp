// One figure of many drawn with its picture or its shadow, and what is heard and seen of the water on each side of a tile
// (tested by tools/equiv/tests/repeats_zzzzzzr.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzzzr;

constexpr float ANY = 3.40282347e+38f;   // (where nothing is kept)

// ---- 0x85b3c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Drawn {   // one of the ways a figure is drawn
    enum : uint32_t { SHAPE, UNKNOWN1, BY_LIGHT, DRAWER, STANDING };
    uint32_t kind, unknown4;
    void *shape;
    uint32_t light;
    uint8_t unknown10[4];
    void *drawer, *paint;
    uint32_t unknown1c, wide, high, left;
    float right, top, bottom;
};
static_assert(sizeof(Drawn) == 0x38);
struct Square { float along[3], pad0, up[3], pad1, across[3], pad2; };
void __thiscall figure_drawn(uint8_t *self, const float *place, uint8_t *figure, uint32_t which) {
    g_repeats_zzzzzzr++;
    enum : uint32_t { SHAPES_TIME = 0x130c378, DRAWS_TIME = 0x130ca48, LIGHTS_TIME = 0x130c010, STANDING_TIME = 0x130c6e0, WAYS = 0x18, SHOWN_WITH = 0x1c, LOOKS = 0xac };
    void *const device = at<void *>(SCREEN);
    const auto way = [=]() -> const Drawn & { return *in<const Drawn *const *>(figure, WAYS)[which]; };
    switch (way().kind) {
    case Drawn::SHAPE: {
        const Timed all(SHAPES_TIME);
        void *const shape = way().shape;
        void *const drawer = tell<void *>(0xcec560, called<void *>(0xcec500), shape, 0u, 0x10f2fa0u);
        const Timed drawing(DRAWS_TIME);
        tell(0xcf1290, drawer, place, in(self, SHOWN_WITH));
        break;
    }
    case Drawn::DRAWER: {
        const Timed all(SHAPES_TIME);
        void *const drawer = way().drawer;
        const Timed drawing(DRAWS_TIME);
        of(0xccce30, drawer, place);
        break;
    }
    case Drawn::BY_LIGHT: {
        enum : uint32_t { SETTINGS = 0x4c, STANDS_AT = 0x60, TURNED = 0x70, IS_TURNED = 0xa0 };
        alignas(16) uint8_t light[0x140];
        uint32_t picture[7];
        {
            const Timed all(LIGHTS_TIME);
            tell(0xcd8a60, light, 0u, at(0x10ec9e4), way().light, 1u);
            const float stands[3] = {place[12], place[13], place[14]};
            alignas(16) Square turned = {{place[0], place[1], place[2]}, ANY, {place[4], place[5], place[6]}, ANY, {place[8], place[9], place[10]}, ANY};
            tell(0xbedac0, turned.along, turned.across, turned.up);
            for (uint32_t i = 0; i < 3; i++) {
                in<float>(light, STANDS_AT + i * 4) = stands[i];
                in<float>(light, TURNED + i * 4) = turned.along[i];
                in<float>(light, TURNED + 0x10 + i * 4) = turned.up[i];
                in<float>(light, TURNED + 0x20 + i * 4) = turned.across[i];
            }
            in(light, IS_TURNED) = 0;
            uint32_t settings[6];
            of(0xcdb780, settings);
            tell(0xcdb7b0, settings, 1e-5f, 1e-5f);
            tell(0xcd93a0, light + SETTINGS, settings);
            tell(0x403f30, picture, words(0xf779b4), 0x130bb48u, 1u);
            ask(device, LOOKS, picture[2], at(0x13d0e34));
            tell(0xcd8520, light, device, 0u, 0u);
        }
        of(0xbd1880, picture);
        of(0xcd83b0, light);
        break;
    }
    case Drawn::STANDING: {
        enum : uint32_t { TARGETS = 0x13d0e04, DRAWER_OF_SHADOWS = 0x10ff9c4 };
        const Timed all(STANDING_TIME);
        uint32_t colour;
        tell(0x402c40, &colour, 0.0f, 0.0f, 0.0f, 1.0f);
        uint8_t room[0x20], any = 0;
        const auto looks_as = [&](void *paint, uint32_t with) {   // (the first of its pictures)
            const void *const picture = **tell<const void ***>(0x4258f0, paint, 0u);
            const uint32_t stages = 1;
            typedef uint32_t(__thiscall * Pictured)(void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *,
                                                    const void *, const void *, const void *, const void *, const void *, const void *, const void *, const void *);
            const uint8_t *const n = &any;
            const uint32_t made = ((Pictured)0x85b290)(room, &picture, &stages, n, n, n, n, n, n, n, n, n, n, n, n, n, n);
            ask(device, LOOKS, with, made);
        };
        void **own = nullptr;
        if (void *const known = of<void *>(0xcc1a20, way().paint)) {
            void *const paint = of<void *>(0xcc1c60, known);
            looks_as(paint, at(0x130bacc));
        } else {
            uint32_t target;
            {
                const Text name(made_by(0xbcfb10, words(0xf77a0c)));
                target = tell(0xbdf160, at<void *>(TARGETS), &name);
            }
            void *const memory_for = memory(4);
            own = memory_for ? tell<void **>(0xcc1f30, memory_for, way().paint, target, 0u, 0u, 0u, 0u) : nullptr;
            void *const paint = of<void *>(0xcc1c60, *own);
            looks_as(paint, (uint32_t)(uintptr_t)paint);
        }
        const Drawn &its = way();
        const struct { uint32_t left; float top, right, bottom; } edges = {its.left, its.top, its.right, its.bottom};
        const float up[3] = {0, 1, 0}, nowhere[3] = {0, 0, 0};
        tell(0x4093d0, at<void *>(DRAWER_OF_SHADOWS), nowhere, its.wide, its.high, colour, up, &edges);
        if (own) {
            of(0xcc2090, own);
            ((void(__cdecl *)(void *))0xbce000)(own);
        }
        break;
    }
    }
}

// ---- 0x821e90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { TILE = 0x130b540, HEARD = 0x130b3d8, WATER_KIND = 0x130b530, SIDE_CLASS = 0xf75b08, SIDE_KEPT = 0x8156c0, BESIDE = 0x6c };
enum : int32_t { SIDES = 4 };
struct Side {   // what is beside a tile, and on which of its sides
    Reference tile;
    int32_t which;
    Side() { of(0x815ef0, this); }
    Side(const Side &) = delete;
    void is(const void *other_one) { tell(SIDE_KEPT, this, other_one); }
    void is(const Side &other_one, int32_t on) { is(&other_one), which = on; }
    void is_tile(void *what, int32_t on) {
        uint32_t its[7];
        tell(0x815910, its, what);
        is(its);
        of(0x40f730, its);
        which = on;
    }
    uint8_t *beside(int32_t side) { return other<TILE>(tile.its<TILE>(), BESIDE + side * 0x1c); }
};
static_assert(sizeof(Side) == 0x20);
struct OwnSide : Side { ~OwnSide() { of(0x40f730, this); } };
struct FoundSide : Side {
    ~FoundSide() {
        tile.kind = 0xf26ae0;
        forget((uint8_t *)this);
    }
};
struct Corners {   // what is around the end of a side
    alignas(4) uint8_t room[SIDES][0x20];
    Corners() { ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room, 0x20, SIDES, 0x815ef0, 0x815ee0); }
    ~Corners() { ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(room, 0x20, SIDES, 0x815ee0); }
    Side &operator[](int32_t i) { return *(Side *)room[i]; }
};
void side_lent(uint8_t *to, const Side &from) {   // for a function that lets it go
    uint32_t *const its = (uint32_t *)to;
    uint8_t *const handle = from.tile.handle;
    in(handle, 8)++;
    uint32_t *const head = in<uint32_t *>(handle, 0x20);
    its[1] = (uint32_t)(uintptr_t)handle;
    its[2] = head[0];
    ((uint32_t *)(uintptr_t)head[0])[1] = (uint32_t)(uintptr_t)&its[2];
    its[3] = (uint32_t)(uintptr_t)head;
    head[0] = (uint32_t)(uintptr_t)&its[2];
    its[4] = (uint32_t)(uintptr_t)to;
    its[0] = SIDE_CLASS;
    in<uint8_t *>(to, 0x14) = from.tile.part;
    to[0x18] = from.tile.is_known;
    in<int32_t>(to, 0x1c) = from.which;
}
struct WaterHeard {   // on one side, at one height
    enum : uint32_t { NOTHING, WAITS, BEGINS, STAYS };
    int32_t sound;
    float time;
    Reference what;   // (the handle's object is what it falls on)
    uint32_t state;

    void sound_ends() {
        if (sound != -1) tell(0x94eeb0, at<void *>(0x133a380), sound, 0u);
    }
};
static_assert(offsetof(WaterHeard, what) == 8 && sizeof(WaterHeard) == 0x28);
void __thiscall water_sides_go_on(uint8_t *self, uint8_t *step) {
    g_repeats_zzzzzzr++;
    enum : uint32_t { WHOLE = 0x58, TIME = 0xc, PLACE = 0x120, LISTENER = 0x13429a8, LOOKS_FROM = 0x48, USUAL_VIEW = 0x200, VIEW_PLACE = 0x160, SOUNDS = 0x133a380, SOUND_SIDES = 0xc, KIND = 0x84, FALLS_ON = 0x50 };
    enum : uint32_t { TURNS = 0x1c, STARTS = 0x20, BEGUN_FOR = 0x130b4e4, STAYS_FOR = 0x130b4d4 };
    uint8_t *const tile = self - WHOLE;
    of(0x833850, tile);
    if (in<float>(step, TIME) == 0) return;
    float distance;
    {
        const float *const place = (const float *)(of<uint8_t *>(0x833850, tile) + PLACE);
        const float x = place[0], y = place[1], z = place[2];
        uint8_t *listener = at<uint8_t *>(LISTENER);
        if (!listener) listener = called<uint8_t *>(0xa63450);
        uint8_t *const own_view = in<uint8_t *>(listener, LOOKS_FROM);
        const float *const from = (const float *)((own_view ? own_view : listener + USUAL_VIEW) + VIEW_PLACE);
        const Exact dx = (Exact)from[0] - x, dy = (Exact)from[1] - y, dz = (Exact)from[2] - z;
        distance = (float)root(dx * dx + dy * dy + dz * dz);
    }
    for (int32_t side = 0; side < SIDES; side++) {
        for (int32_t level = 0; level < 4; level++) {
            struct Levels { uint32_t unknown0; WaterHeard *all; uint32_t unknown8; };
            WaterHeard &heard = in<Levels *>(self, SOUND_SIDES)[side].all[level];
            if (heard.state == WaterHeard::NOTHING) continue;
            if (heard.sound != -1) tell(0x94dcc0, at<void *>(SOUNDS), heard.sound, distance < 200.0f ? 1u : 0u);
            heard.time = (float)((Exact)in<float>(step, TIME) + heard.time);
            uint8_t *const what = heard.what.its<HEARD>();
            uint8_t *const kind = other<WATER_KIND>(self, KIND);
            if (what != other<HEARD>(kind, FALLS_ON)) {   // (something else by now)
                heard.sound_ends();
                heard.state = WaterHeard::NOTHING;
                heard.time = 0;
            }
            if (heard.time >= 0 && heard.state == WaterHeard::WAITS) {
                if (!tell<uint8_t>(0x820ba0, tile, side, level)) continue;
                heard.state = WaterHeard::BEGINS;
                heard.time = 0;
                if (!what) continue;
                OwnSide own;
                {
                    uint32_t its[7];
                    in_place::reference_to(its, tile);
                    its[0] = SIDE_CLASS;
                    its[5] = (uint32_t)(uintptr_t)tile;
                    ((uint8_t *)its)[0x18] = 1;
                    own.is(its);
                    of(0x40f730, its);
                }
                own.which = side;
                struct Told { const Side &own; int32_t level; } told{own, level};
                call_in_place(in<uint32_t>(in<void *>(what, 0), STARTS), what, 0x24, [](uint8_t *area, void *context) {
                    const Told &t = *(const Told *)context;
                    in<int32_t>(area, 0x20) = t.level;
                    side_lent(area, t.own);
                }, &told);
                continue;
            }
            if (heard.state != WaterHeard::BEGINS && heard.state != WaterHeard::STAYS) continue;
            FoundSide found;
            const bool is_there = tell<uint8_t>(0x821020, tile, side, level, &found, 1u) != 0;
            if (heard.state == WaterHeard::BEGINS && (!(heard.time < at<float>(BEGUN_FOR)) || !is_there)) {
                heard.sound_ends();
                heard.sound = -1;
                heard.state = WaterHeard::STAYS;
            }
            if (is_there && (heard.state != WaterHeard::STAYS || heard.time < at<float>(STAYS_FOR))) continue;
            if (is_there && what) {
                Corners corners;
                uint8_t *const next_to = tell<uint8_t *>(0x81fa00, found.tile.its<TILE>(), found.which);
                const int32_t which = found.which, across = (which + 2) % SIDES, next = (which + 1) % SIDES, after = (next + 1) % SIDES, last = (after + 1) % SIDES;
                corners[which].is(found, which);
                uint8_t *const over = found.beside(across);
                if (over) corners[next].is_tile(over, next);
                else corners[next].is(found, found.which);
                if (next_to) corners[after].is_tile(next_to, across);
                else if (over) corners[after].is_tile(over, next);
                else corners[after].is(found, found.which);
                if (uint8_t *const back = found.beside(side)) corners[last].is_tile(back, side);
                else if (next_to) corners[last].is(corners[after], corners[after].which);
                else corners[last].is(found, found.which);
                OwnSide own;
                {
                    uint32_t its[7];
                    tell(0x815910, its, tile);
                    own.is(its);
                    of(0x40f730, its);
                }
                own.which = side;
                struct Told { const Side &own, &found; void *corners; int32_t level; } told{own, found, corners.room, level};
                call_in_place(in<uint32_t>(in<void *>(what, 0), TURNS), what, 0x48, [](uint8_t *area, void *context) {
                    const Told &t = *(const Told *)context;
                    in<int32_t>(area, 0x44) = t.level;
                    tell(0x820b50, area + 0x24, &t.found);
                    in<void *>(area, 0x20) = t.corners;
                    tell(0x820b50, area, &t.own);
                }, &told);
            }
            heard.state = WaterHeard::NOTHING;
        }
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x85b3c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x0d, 0x18, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZR::FigureDrawn", 0x85b3c0, first_0x85b3c0, (&figure_drawn), &g_repeats_zzzzzzr);
static const uint8_t first_0x821e90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xcd, 0xe7, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZR::WaterSidesGoOn", 0x821e90, first_0x821e90, (&water_sides_go_on), &g_repeats_zzzzzzr);
