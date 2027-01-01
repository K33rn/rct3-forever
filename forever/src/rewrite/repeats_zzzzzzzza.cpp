// What is laid on a square that the mouse points at, a lesson's window shown, what falls made in four layers, somebody to guard another (tested by
// tools/equiv/tests/repeats_zzzzzzzza.inc).
#include "exact_math.h"
#include "interfaces.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzza;

// ---- 0x714910 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spender {   // what one has, and what is paid from it
    void *its;
    Spender() : its(at(0x1305dd8) ? at<void *>(0x1305dd8) : called<void *>(0x6c1da0)) {}
    bool pays(uint32_t price) const { return tell<uint8_t>(0x6bce00, its, price, 3u, 0u, 0u) != 0; }
};
struct Mention {   // what refers to it for as long as it is laid
    uint32_t words[5];
    explicit Mention(void *to) { tell(0x40f6e0, words, to); }
    ~Mention() { of(0x40f730, words); }
};
void __thiscall piece_laid(uint8_t *self, const float *mouse) {
    g_repeats_zzzzzzzza++;
    enum : uint32_t { ITS_COST = 0x104, COSTS = 0x224, PRICE = 0x10ef718, FACING = 0x1306224, MAP_ACROSS = 0x54, SQUARES = 0x58, CHANGED = 0x1310ef8 };
    struct Square { void *const *other_piece; uint32_t unknown4; uint8_t unknown6[4]; uint16_t unknown0a; void *piece; };
    void *const what = of<void *>(0x713460, self);
    if (!what) return;
    const float high_page = kept(high(at<void *>(PAGE))), wide_page = kept(wide(at<void *>(PAGE)));
    const Exact twice_x = (Exact)mouse[0] + mouse[0], twice_y = (Exact)mouse[1] + mouse[1];
    const float across = kept((twice_x - wide_page) / wide_page), down = kept(kept(twice_y - high_page) / (Exact)high_page);
    struct Padded { Place is; uint32_t unknown0c; } from, way, there;
    tell(0xcd79c0, camera_now(), across, down, &from, &way);
    float distance;
    uint8_t x, z, side;
    if (!tell<uint8_t>(0x8c5360, grid_there(), &from, &way, &distance, &there, &x, &z, &side, 0u)) return;
    uint8_t *const map = (uint8_t *)map_kept();
    if (const uint8_t *const square = in<const uint8_t *const *>(map, SQUARES)[map[MAP_ACROSS] * z + x]) {
        if (square[6] && *in<const uint32_t *>((void *)square, 0)) return;
        if (in((void *)square, 0xc)) return;
    }
    const Spender spender;
    const uint32_t price = at(PRICE);
    const bool is_slope = of<uint32_t>(0x713080, what) != 0;
    const uint32_t to_x = x, to_z = z;
    const auto is_paid = [&] {
        if (!spender.pays(price)) {
            of(0x713900, self);
            return false;
        }
        if (void *const costs = in<void *>(self, COSTS)) tell(0x6c2e80, costs, in(costs, ITS_COST) + price);
        return true;
    };
    if (is_slope) {
        if (tell<uint8_t>(0x721fb0, map, to_x, to_z, (uint32_t)at<uint8_t>(FACING)) && is_paid()) {
            const Mention its(what);
            tell(0x720e10, map, to_x, to_z, its.words, 0u, 0u, (uint32_t)at<uint8_t>(FACING));
        }
    } else if (tell<uint8_t>(0x722190, map, to_x, to_z, 0u, 1u, 3u, 0u) && is_paid()) {
        const Mention its(what);
        tell(0x71e570, map, to_x, to_z, its.words, 3u, 0u, 0u, 4u, 4u, 0u);
    }
    tell(0x874cf0, at<void *>(CHANGED), to_x, to_z, to_x + 1, to_z + 1);
}

// ---- 0xa1f060 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Area {   // one of the screen's, by name
    Block name;
    uint8_t is_shown, is_used;
    uint32_t x, y;
    Area *owner;
    Area(const char *called, bool used) : name(wide_text(called)), is_shown(0), is_used(used), x(0), y(0), owner(this) {}
    Area(const Area &) = delete;
    ~Area() { of(0xa1b2a0, this); }
};
void __thiscall lesson_shown(uint8_t *self, bool is_another, int32_t steps) {   // in the middle of the page, whose own windows are held back meanwhile
    g_repeats_zzzzzzzza++;
    enum : uint32_t { STEP = 0x84, IS_SHOWN = 0xa4, IS_ANOTHER = 0xa5, WINDOW = 0xa8, PAGE_FLAGS = 0x94, ARE_HELD = 0x800000, LAST_HINT = 0x10eeaac };
    enum Game : uint32_t { TOOL = 0x74, SPEED = 0x7c, BUILDS = 0x14, BUILDS_TOO = 0x15, LOOKS_ON = 0x16 };
    self[IS_ANOTHER] = is_another, self[IS_SHOWN] = 1, in(self, STEP) = 0;
    void *const game = called<void *>(0x440fd0);
    const uint32_t tool = in(game, TOOL);
    in(game, SPEED) = 4;
    if (tool == BUILDS || tool == BUILDS_TOO) tell(0x440bf0, game, (uint32_t)LOOKS_ON, 0u);
    of(0x985050, called<void *>(0x4366e0));
    if (!in(self, WINDOW)) in<void *>(self, WINDOW) = made_new(0x168, 0xa26da0, 0u, 0u, self);
    of(0xa1cda0, self);
    tell(0xa1edc0, self, in(self, WINDOW), 1u, 1u);
    {
        const Area dragged("WindowArea:Dragger", false);
        tell(0xa1e8b0, self, &dragged);
    }
    {
        const Area hints("WindowArea:ToolTipDialog", true);
        tell(0xa1e8b0, self, &hints);
    }
    while (steps-- > 0) tell(0xa1e060, self, 1u);
    tell(0xa1cf10, self, at(PAGE), 1u);
    tell(0x6b1330, in<void *>(self, WINDOW), 4u, at(PAGE));
    void *const window = in<void *>(self, WINDOW), *const page = at<void *>(PAGE);
    const float page_high = kept(high(page));
    const Exact aside = (Exact)kept(wide(page) - wide(window)) * 0.5f;
    const float down = kept(((Exact)page_high - high(window)) * 0.5f);
    const Rect middle = {kept(aside), down, kept(wide(window) + aside), kept(high(window) + down)};
    tell(0x6afaf0, window, &middle);
    in(page, PAGE_FLAGS) |= ARE_HELD;
    at(LAST_HINT) = ~0u;
    for (const uint32_t hint : (const uint32_t[]){0x3f, 0x41}) ((void(__fastcall *)(uint32_t, uint32_t))0x4797b0)(hint, 1);
}

// ---- 0x8fc9d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Layer {   // drops or flakes, each somewhere in a space that repeats
    struct Drop { float x, y, from; };
    float wide, high;
    uint8_t unknown08, is_double;
    uint16_t unused;
    float unknown0c, unknown10, unknown14, unknown18, unknown1c;
    Drop *drops;
    int32_t many;

    void becomes(const Layer &its) {
        void *const room = ((void *(__cdecl *)(uint32_t))0xbcdfd0)(its.many * sizeof(Drop));
        const uint16_t was = unused;   // (stays as it is)
        *this = its;
        unused = was;
        drops = (Drop *)room;
        for (int32_t i = 0; i < many; i++) {
            drops[i].x = kept(luck() * wide);
            drops[i].y = kept(luck() * high);
            drops[i].from = kept(luck());
        }
    }
};
static_assert(sizeof(Layer) == 0x28 && offsetof(Layer, unknown0c) == 0xc && offsetof(Layer, drops) == 0x20);
struct Falls {
    uint32_t unknown00;
    float unknown04;
    Layer *layers;
    int32_t many, corners, numbers;
};
void __fastcall layers_made(Falls *self) {
    g_repeats_zzzzzzzza++;
    enum : uint32_t { MANY = 4, LAYER_MADE = 0x8fc8d0, LAYER_ENDED = 0x8fc8f0 };
    if (self->layers) {
        int32_t *const before = (int32_t *)self->layers - 1;   // (how many, before the first)
        ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0xddcf39)(self->layers, sizeof(Layer), *before, LAYER_ENDED);
        freed(before);
    }
    self->unknown04 = 1.5f, self->unknown00 = 0, self->many = MANY;
    int32_t *const room = ((int32_t * (__cdecl *)(uint32_t))0xbcdfd0)(sizeof(int32_t) + MANY * sizeof(Layer));
    Layer *layers = nullptr;
    if (room) {
        *room = MANY;
        layers = (Layer *)(room + 1);
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(layers, sizeof(Layer), MANY, LAYER_MADE, LAYER_ENDED);
    }
    self->layers = layers;
    self->corners = self->numbers = 0;
    static const Layer LAYERS[MANY] = {
        {50, 50, 0, 0, 0, 24, 0.4f, 0.1f, 0.1f, 0.5f, nullptr, 400},
        {5, 5, 1, 0, 0, 12, 0.2f, 0.1f, 0.1f, 0.5f, nullptr, 100},
        {4, 4, 1, 0, 0, 4, 0.4f, 0.3f, 0.2f, 1, nullptr, 100},
        {1.5f, 1.5f, 1, 1, 0, 5, 0.4f, 0.3f, 0.4f, 1, nullptr, 40},
    };
    for (uint32_t i = 0; i < MANY; i++) self->layers[i].becomes(LAYERS[i]);
    for (int32_t i = 0; i < self->many; i++) {
        const Layer &its = self->layers[i];
        self->corners += its.many * (its.is_double ? 10 : 6);
        self->numbers += its.many * (its.is_double ? 18 : 12);
    }
}

// ---- 0x40aa60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall guard_made(uint8_t *self) {   // on the path that this one stands on
    g_repeats_zzzzzzzza++;
    enum : uint32_t { SIZE = 0x590, MAKER = 0x40a770, AGE = 6, LOOKS = 5, EACH_LOOK = 0x14, HAS_OWN = 0x1c0, GUARDS_MANY = 0x1306194 };
    enum Person : uint32_t { POSE = 0x50, PLACE = 0x80, LIKES = 0xc0, OFF = 0x100, FACES = 0x110, ITS_AGE = 0x120, LOOK, FIRST_LOOK = 0x124, WAY = 0x198, NAME = 0x1b0, IS_GUARD = 0x444 };
    struct Path { Bits *all; uint32_t unknown; uint16_t now; };
    land_there();
    void *looks[LOOKS];
    if (!((uint8_t(__fastcall *)(uint32_t, uint32_t, void **))0x7c2ff0)(AGE, 0, looks)) return nullptr;
    if (void *const own = in<void *>(in<void *>(self, HAS_OWN), 0xc)) ask(own, 4);
    Place place = in<Place>(self, PLACE);
    void *const square = tell<void *>(0x71b370, map_kept(), &place, 0u);
    if (!square) return nullptr;
    uint8_t *const guard = (uint8_t *)made_new(SIZE, MAKER, 0u, 0u, 0u);
    for (uint32_t i = 0; i < LOOKS; i++) refers_to(guard + FIRST_LOOK + i * EACH_LOOK, looks[i]);
    guard[ITS_AGE] = AGE, guard[LOOK] = 0;
    {
        Block &name = in<Block>(guard, NAME);
        let_go(name);
        const Text its(wide_text("BodyGuard"));
        name = its.shared();
    }
    const Bits &from = *tell<const Bits *>(0x726930, square, &place);
    Path &way = in<Path>(guard, WAY);
    tell(0x7e5110, &way, 1u);
    way.all[0] = from;
    way.now = 0;
    Place &off = in<Place>(guard, OFF);
    const auto aside = [] { return kept(luck() * 2.5f - 1.25f); };
    off.x = aside();
    off.z = aside();
    in<Matrix>(guard, POSE) = UNMOVED;
    const Place &on = *(const Place *)&way.all[(int16_t)way.now];
    in<Place>(guard, PLACE) = {kept((Exact)off.x + on.x), kept((Exact)off.y + on.y), kept((Exact)off.z + on.z)};
    in<float>(guard, FACES) = kept(luck() * 6.28318548f);
    guard[LIKES + 1] = guard[LIKES + 2] = 0;
    guard[LIKES] = any() & 0xf;
    guard[LIKES + 3] = guard[LIKES + 4] = guard[LIKES + 5] = 0;
    uint8_t *const scenario = at(GUARDS_MANY) ? at<uint8_t *>(GUARDS_MANY) : called<uint8_t *>(0x708520);
    float &guards = in<float *>(scenario, 0x60)[in(scenario, 0x64)];
    guards = kept((Exact)guards + 1.0f);
    guard[IS_GUARD] = 1;
    made_known(guard);
    return guard;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x714910[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x36, 0xb7, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZA::PieceLaid", 0x714910, first_0x714910, (&piece_laid), &g_repeats_zzzzzzzza);
static const uint8_t first_0xa1f060[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x61, 0xaa, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZA::LessonShown", 0xa1f060, first_0xa1f060, (&lesson_shown), &g_repeats_zzzzzzzza);
static const uint8_t first_0x8fc9d0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xbb, 0x8c, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZA::LayersMade", 0x8fc9d0, first_0x8fc9d0, (&layers_made), &g_repeats_zzzzzzzza);
static const uint8_t first_0x40aa60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x9c, 0x52, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZA::GuardMade", 0x40aa60, first_0x40aa60, (&guard_made), &g_repeats_zzzzzzzza);
