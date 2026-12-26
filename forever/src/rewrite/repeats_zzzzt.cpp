// More of the same kind: what somebody does next, windows and their classes begun, things drawn in the card's own shapes, paths and shelves ended,
// signs and letters made.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzt;

enum : uint32_t { MAKER_PART = 0x130ac18, LOOKS = 0x13d0e04, CARD = 0x13d0db8, PATHS = 0x130625c, MAP = 0x40a010 };
enum Property : uint32_t { OF_NUMBER = 0xf28d2c, OF_TEXT = 0xf29780, OF_ARRAY = 0xf3eef0, OF_SMALL_NUMBER = 0xf32288 };

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void *card() { return at<void *>(CARD); }
uint8_t *part_or_none(void *object, uint32_t id) { return object ? part_in(object, id) : nullptr; }
uint32_t look_named(const char *name) {
    const Text wanted(made_by(0xbcfb10, name));
    return tell(0xbdf160, at<void *>(LOOKS), &wanted);
}
void ended_with(void *thing, uint32_t ender) {
    if (!thing) return;
    of(ender, thing);
    destroyed(thing);
}
uint8_t *the_paths() {
    if (!at(PATHS)) {
        at<void *>(PATHS) = made_in(0xd0, 0x7232c0, 0u, 0u, 0u);
        made_known(at<void *>(PATHS));
    }
    return at<uint8_t *>(PATHS);
}

// what a class's objects have, told to its maker the first time that one is made
struct Field { const char *name, *kind; uint32_t size, offset; Property is; };
uint32_t *field_made(const Field &its) {
    uint32_t *const made = (uint32_t *)made_in(0x2c, 0x8088c0, its.name, its.kind, its.size, its.offset);
    if (made) made[0] = its.is;
    return made;
}
void field_told(void *to, void *its) { tell(0x8087e0, to, its); }
struct Whose { uint32_t kind_of, part_at; };
template <uint32_t N, class F> void class_told(uint8_t *maker, uint32_t global, const Whose (&parts)[N], F fields) {   // (its class's own maker, kept at `global`, when none was given)
    enum : uint32_t { IS_TOLD = 4, FIELDS = 0x1c };
    uint8_t *const known = maker ? maker : at<uint8_t *>(global);
    if (!known[IS_TOLD]) {
        for (const Whose &one : parts) {
            uint32_t kind[5];
            tell(0xbecc10, known, tell(0xbeca40, kind, one.kind_of, one.part_at));
            tell(0xbec5e0, kind);
        }
        if (uint8_t *const told = part_in(known, MAKER_PART)) fields(told + FIELDS);
    }
    if (!maker) at<uint8_t *>(global)[IS_TOLD] = 1;
}
void window_begun(uint8_t *self, uint8_t *maker, uint32_t global, uint32_t a, uint32_t b) { tell(0x800a80, self, maker ? maker : at<uint8_t *>(global), a, b); }

// ---- 0x5a81b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall next_done(uint8_t *self) {   // by somebody, with what they need for it
    g_repeats_zzzzt++;
    enum : uint32_t { STATE = 0x38c, WHERE = 0x360, WHO = 0x6f4, COUNTED = 0x6c4, ONE_MORE = 0xf2784c, SAYS = 0x24, PLACE = 0x40, IS = 0x94, HOW = 0x18, IS_OPEN = 0x400000, SEATS = 0xe4, FIRST_SEAT = 0xe8 };
    enum State : uint32_t { LEAVES = 9, GOES_BACK = 0xa, IS_LIFTED = 0xd, WAITS = 0xf };
    const auto looks = [] { return made_in(0x120, 0x58cdf0, 0u, 0u, 0u); };
    const auto stands = [] { return made_in(0x110, 0x5b9860, 0u, 0u, 0u); };
    const auto along_with = [self](void *what, uint32_t size, uint32_t maker) {
        void *const its = made_in(size, maker, 0u, 0u, 0u);
        ask(its, 0x30, self, what);
        tell(0x4d3390, what, its);
    };
    const uint32_t state = in(self, STATE);
    if (state == LEAVES) return made_in(0x150, 0x4ea580, 0u, 0u, 0u);
    if (state == IS_LIFTED) {
        void *const lift = made_in(0x1a0, 0x5ec7f0, 0u, 0u, 0u), *const its = made_in(0xa0, 0x5effc0, 0u, 0u, 0u);
        ask(its, 0x1c, lift);
        tell(0x5ecfe0, lift, its);
        return lift;
    }
    if (state == WAITS) {
        void *const what = stands();
        along_with(what, 0xe0, 0x4c60f0);
        return what;
    }
    if (in(of<void *>(0xbb3e70, of<void *>(0xbb4280, in<void *>(self, WHO))), SAYS)) return looks();
    const auto spot = [self] { return of<uint8_t *>(0x5d4fd0, of<void *>(0x59b030, other<RIDE>(self, WHERE))); };
    if (!spot()) return stands();
    uint8_t *const its = ask<uint8_t *>(spot() + PLACE, IS);
    if (!(in(its, HOW) & IS_OPEN) || in<int32_t>(its, SEATS) < 2 || !in(its, FIRST_SEAT)) return stands();
    void *const what = looks();
    if (in(self, STATE) == GOES_BACK) along_with(what, 0x88, 0x4d4b90);
    in<float>(self, COUNTED) += at<float>(ONE_MORE);
    return what;
}

// ---- 0x4d14b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shared { uint32_t table; uint8_t *handle; uint32_t links[2], owner; };   // (a reference given in place, the callee's to let go)
uint8_t *__thiscall number_shown(uint8_t *self, void *maker, uint32_t, uint32_t which, Shared about) {   // of a ride's: by the hour or by the week, as its window has it
    g_repeats_zzzzt++;
    enum : uint32_t { MAKER = 0x12f4e6c, IS_TOLD = 4, NAMES = 0x12f4c04, WHICH = 0x154, ABOUT = 0x158, SHOWS = 0x16c, SHOWS_TOO = 0x150, LAID = 0x1f000, OF_MANY = 0xf33260, OF_MONEY = 0xf33268 };
    enum Laid : uint32_t { NOTHING = 0, LINE = 0x1000, LAST = 0x4000, NUMBER = 0x7000, HEAD = 0x9000 };
    tell(0x6a18b0, self, 0u, 0u, 0x2010u);
    in(self, WHICH) = which;
    in(self, 0) = 0xf33288;
    in(self, 4) = 0xf33270;
    uint32_t *const kept = &in(self, ABOUT);
    kept[0] = 0xf26ae0;
    kept[4] = (uint32_t)(uintptr_t)kept;
    in(about.handle, 8)++;
    kept[1] = (uint32_t)(uintptr_t)about.handle;
    Node *const link = (Node *)(kept + 2), *const head = in<Node *>(about.handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    in(self, SHOWS) = 0;
    if (!maker) at<uint8_t *>(MAKER)[IS_TOLD] = 1;
    {
        const auto named = [](const char *name) {
            uint32_t room[16];
            const uint16_t *const letters = in<const uint16_t *>(tell<void *>(0x4040f0, room, name, (uint32_t)NAMES, 1u), 8);
            TextBlock *const text = wide_or_none(letters);
            of(0xbd1880, room);
            return text;
        };
        const Text by_hour(named("AttractionNumberArea_PerHour")), by_week(named("AttractionNumberArea_PerWeek"));
        const auto laid = [self](Laid how) { tell(0x6a9e50, self, (uint32_t)LAID, (uint32_t)how); };
        const auto shows = [&](uint32_t what, const Text &per) {
            uint32_t *const its = (uint32_t *)memory(8);
            if (its) {
                its[0] = what;
                in<TextBlock *>(its, 4) = per.shared();
            }
            in<void *>(self, SHOWS) = its;
            in<void *>(self, SHOWS_TOO) = its;
            laid(NUMBER);
        };
        switch (which) {
        case 0: case 1: case 2: shows(OF_MANY, by_week); break;
        case 9: case 10: case 11: shows(OF_MANY, by_hour); break;
        case 4: shows(OF_MONEY, by_week); break;
        case 12: shows(OF_MONEY, by_hour); break;
        case 3: case 13: laid(LINE); break;
        case 5: case 15: laid(NOTHING); break;
        case 6: case 7: case 14: laid(LAST); break;
        case 8: laid(HEAD); break;
        }
    }
    of(0x40f730, &about);
    return self;
}

// ---- 0x7562b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall fence_became(uint8_t *self, uint32_t what) {   // of another kind: all five of its models found, or left as it was
    g_repeats_zzzzt++;
    enum : uint32_t { KIND = 0x121, FENCES = 0x1306530, MODELS = 0x13070cc, MODEL = 0x13070dc, INSTEAD = 0xfc58b8, MANY = 5, IS_SHOWN = 0x2c, FLAGS = 0x2ac, FIRST_KIND = 0xe, SHOWN = 0xa4, KEPT = 0x124, KEPT_SIZE = 0x14, HEARD_BY = 0x518 };
    if (what == self[KIND]) return;
    struct Fence { uint32_t unknown0[3]; int32_t many; uint32_t *names; };
    const Fence *const fence = tell<const Fence *>(0x7578c0, at<void *>(FENCES), what);
    const auto models = [] {
        if (!at(MODELS))
            if (void *const room = memory(0x6c)) of(0x7be2f0, room);
        return at<void *>(MODELS);
    };
    void *const from = models(), *found[MANY];
    bool is_whole = true;
    for (int32_t i = 0; i < (int32_t)MANY; i++) {
        const auto named = [fence, from](int32_t n) { return tell<void *>(0x7bbde0, from, n < fence->many ? fence->names[n] : 0u); };
        found[i] = named(i);
        if (!found[i]) found[i] = named(at<int32_t[]>(INSTEAD)[i]);
        if (!found[i]) {
            is_whole = false;
            break;
        }
    }
    if (is_whole) {
        const auto kept = [self](uint32_t i) { return self + KEPT + i * KEPT_SIZE; };
        if (in(self, IS_SHOWN) & 1) {
            const auto bit = [](uint32_t kind) { return 1u << ((kind + FIRST_KIND) & 31); };
            in(self, FLAGS) = (in(self, FLAGS) & ~bit(self[KIND])) | bit(what);
            void *const all = models();
            for (uint32_t i = 0; i < MANY; i++) {
                uint32_t &shown = in<uint32_t[MANY]>(self, SHOWN)[i];
                if (shown) tell(0x7bc060, all, part_of(kept(i) + 4, MODEL));
                uint32_t room[16];
                shown = in(tell<void *>(0x7bd4a0, all, room, found[i]), 8);
                of(0xbd1880, room);
            }
        }
        for (uint32_t i = 0; i < MANY; i++) {
            forget(kept(i));
            refer(kept(i), of<uint8_t *>(0x805700, found[i]));
        }
        self[KIND] = (uint8_t)what;
    }
    each_value(in<Node *>(self, HEARD_BY), [](uint8_t *one) { ask(one, 0); });
}

// ---- 0xab0520 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall step_taken(uint8_t *self, uint32_t which, bool is_far, int32_t *high, int32_t *turns) {   // from a stair's square to one beside it: how high it is there, and how it leans
    g_repeats_zzzzt++;
    enum : uint32_t { HOW = 0x120, RISES = 0x124, WAY = 0x130, HIGH = 0x134, OTHERS = 0x1c4, ITS_WAY = 0x7c, ITS_HIGH = 0x90 };
    enum Side : uint32_t { ACROSS = 1, BACK = 2, OTHER = 3 };
    const auto goes = [&](int32_t up, int32_t leans) {
        *high = in<int32_t>(self, HIGH) + up;
        *turns = leans;
        return true;
    };
    const auto is_beside = [&](Side side) { return ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x8438e0)(in(self, WAY), side) == which; };
    const bool is_ahead = which == in(self, WAY);
    switch (in(self, HOW)) {
    case 0: case 1: case 3: case 4: case 5:
        goes(0, 0);
        for (Node *node = in<Node *>(self, OTHERS); node && node->next; node = node->next) {
            uint8_t *const one = (uint8_t *)node->value;
            if (in(one, ITS_WAY) != which || in<int32_t>(one, ITS_HIGH) <= 0) continue;
            *high += in<int32_t>(one, ITS_HIGH);
            if (in(one, ITS_HIGH) == 2) *turns = 2;
            break;
        }
        return true;
    case 2:
        goes(0, 0);
        if (is_far) *high += in<int32_t>(self, RISES);
        return true;
    case 6: return is_ahead ? goes(0, -1) : is_beside(BACK) && goes(1, 1);
    case 7: return is_ahead ? goes(0, -2) : is_beside(BACK) && goes(2, 2);
    case 8: return is_ahead ? goes(0, -1) : is_beside(ACROSS) && goes(1, 1);
    case 9: return is_ahead ? goes(0, -1) : is_beside(OTHER) && goes(1, 1);
    }
    return false;
}

// ---- 0x5ba2d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall icon_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {   // a small picture of the game's own, its reds in two sizes
    g_repeats_zzzzt++;
    enum : uint32_t { MAKER = 0x12f55c0, PICTURE = 0x40, NUMBERS = 0x4c };
    window_begun(self, maker, MAKER, a, b);
    in(self, 0) = 0xf3ef08;
    in(self, 4) = 0xf3ef04;
    in(self, PICTURE) = 0;
    for (uint32_t i = 0; i < 4; i++) in<uint32_t[4]>(self, NUMBERS)[i] = 0;
    static const Whose PARTS[] = {{0x12f55b0, 0}};
    class_told(maker, MAKER, PARTS, [](uint8_t *fields) {
        field_told(fields, field_made({"Width", "int32", 4, 0x44, OF_NUMBER}));
        field_told(fields, field_made({"Height", "int32", 4, 0x48, OF_NUMBER}));
        const auto array_told = [fields](const char *name, uint32_t offset) {
            uint32_t *const array = field_made({name, "array", 0, offset, OF_ARRAY});
            field_told(fields, array);
            uint32_t *const one = field_made({name, "uint8", 1, 0, OF_SMALL_NUMBER});
            field_told(array ? (uint8_t *)(array + 1) : fields, one);
            ask(array, 0);
        };
        array_told("Red", 0x4c);
        array_told("Compact", 0x54);
    });
    if (void *const room = memory(0x44)) {
        const Text name(made_by(0xbcfb10, "GUIIcon"));
        void *const on = card();
        in(self, PICTURE) = tell(0xbfcf40, room, on, 9u, 9u, 0x20u, tell(0xbdf160, at<void *>(LOOKS), &name), 0x10u);
    } else in(self, PICTURE) = 0;
    return self;
}

// ---- 0x9aa4a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void ground_drawn() {   // a flat square of one colour, a kilometre to each side
    g_repeats_zzzzt++;
    struct Corner { float x, y, z; uint32_t colour; float across, down; };
    static_assert(sizeof(Corner) == 0x18);
    enum : uint32_t { CORNERS = 4, NUMBERS = 6, KIND = 0x1201, HOW = 3, LOCK = 8, DONE = 0xc, SHOWS = 0x1311500, SHOWS_AS = 0x13d0e34, COLOUR = 0xff66337f, SET_LOOK = 0xac, DRAW = 0x44 };
    void *const on = card();
    void *const corners = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(CORNERS, KIND, HOW);
    Corner *const corner = ask<Corner *>(corners, LOCK, 0u, (uint32_t)CORNERS, 0u);
    void *const numbers = ((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(NUMBERS, HOW);
    uint16_t *const number = ask<uint16_t *>(numbers, LOCK, 0u, (uint32_t)NUMBERS, 0u);
    constexpr float FAR_AWAY = 1000, WIDE = 500;
    for (uint32_t i = 0; i < CORNERS; i++) {
        const bool is_right = i & 1, is_near = i & 2;
        corner[i] = {is_right ? FAR_AWAY : -FAR_AWAY, 0, is_near ? FAR_AWAY : -FAR_AWAY, COLOUR, is_right ? WIDE : 0, is_near ? WIDE : 0};
    }
    static const uint16_t TRIANGLES[NUMBERS] = {0, 2, 1, 1, 2, 3};
    for (uint32_t i = 0; i < NUMBERS; i++) number[i] = TRIANGLES[i];
    ask(corners, DONE);
    ask(numbers, DONE);
    void *const shape = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(HOW, corners, numbers, NUMBERS, 0, 0, 0, 0, 0, 0);
    ask(on, SET_LOOK, at(SHOWS), at(SHOWS_AS));
    ask(on, DRAW, shape);
    const auto is_let_go = [](void *it) { return !--in<uint16_t>(it, 4); };
    if (is_let_go(shape)) ask(shape, 4);
    if (is_let_go(corners)) ask(corners, 0, 1u);
    if (is_let_go(numbers)) ask(numbers, 0, 1u);
}

// ---- 0x65eea0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall paint_tool_made(uint8_t *self) {   // its camera, the window that it looks out of, and what is in it
    g_repeats_zzzzt++;
    enum : uint32_t { WINDOWS = 0x12f8084, DESK = 0x2c, CAMERA = 8, WINDOW = 0xc, INSIDE = 0x10, SEEN = 0x124, LAID = 0x1303cfc, PLACE = 0x12fbbec, IS_FREE = 0x134, BEGINS = 0xf8, LAYER = 2, SHOWN = 7 };
    const auto desk = [] {
        if (!at(WINDOWS)) made_in(0x54, 0x659770, 0u);
        return in<void *>(at<void *>(WINDOWS), DESK);
    };
    tell(0x63d060, self, desk());
    in(self, 0) = 0xf4dcf8;
    in<void *>(self, CAMERA) = made_in(0x138, 0x65e9b0);
    {
        void *const room = memory(0x1bc);
        void *window = nullptr;
        if (room) {
            uint8_t *const camera = in<uint8_t *>(self, CAMERA);
            void *const seen = camera ? camera + SEEN : nullptr;
            window = tell<void *>(0x6452f0, room, 0u, 0u, tell<float>(0x63a860, desk(), (uint32_t)LAYER), seen, 0u, 0u);
        }
        in<void *>(self, WINDOW) = window;
    }
    if (void *const room = memory(0xd4)) {
        uint32_t found[16];
        void *const its = tell<void *>(0x41cb90, found, "GUI2_PaintTool_Viewport", (uint32_t)LAID, 1u);
        of(0x431360, &its);
        in(self, INSIDE) = tell(0x69a4d0, room, 0u, 0u, in(its, 8), 1u);
        of(0xbd1880, found);
    } else in(self, INSIDE) = 0;
    void *const on = desk();
    tell(0x63b3d0, on, (uint32_t)LAYER, in(self, WINDOW), (uint32_t)PLACE);
    void *const under = desk();
    tell(0x63a8e0, under, in(self, INSIDE));
    tell(0x644e90, in<void *>(self, WINDOW), (uint32_t)SHOWN);
    ask(in<void *>(self, CAMERA), BEGINS);
    in(in<void *>(self, CAMERA), IS_FREE) = 1;
    return self;
}

// ---- 0xbd7220 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall corners_turned(uint8_t *to, const uint8_t *from, uint32_t as, uint32_t kind, uint32_t many) {   // from one kind's layout to another's: what both have, next to each other copied at once
    g_repeats_zzzzt++;
    enum : uint32_t { KINDS = 0x13d0db0, ALL = 0x10, SIZES = 0xfa51ec, FILE = 0xfa534c, ROW = 0xa42 };
    struct Has { uint8_t size, what, which, unknown3; };
    struct Kind { uint32_t unknown0, size; uint16_t many, unknowna; const Has *has; };
    struct Step { int32_t from, to, size; };
    const auto of_kind = [](uint32_t i) { return in<const Kind **>(at<void *>(KINDS), ALL)[i]; };
    const auto size_of = [](const Has &its) { return (int32_t)at<int8_t[]>(SIZES)[its.size]; };
    const uint32_t most = of_kind(kind)->many < of_kind(as)->many ? of_kind(as)->many : of_kind(kind)->many;
    Step *const steps = ((Step * (__fastcall *)(uint32_t, uint32_t, uint32_t)) 0xbce020)(most * sizeof(Step), FILE, ROW);
    uint32_t steps_many = 0;
    int32_t read = 0;
    for (uint32_t i = 0; i < of_kind(kind)->many; i++) {
        const Has &its = of_kind(kind)->has[i];
        int32_t written = 0;
        for (uint32_t j = 0; j < of_kind(as)->many; j++) {
            const Has &wanted = of_kind(as)->has[j];
            if (its.what == wanted.what && its.which == wanted.which && its.size == wanted.size) {
                Step *const last = steps_many ? &steps[steps_many - 1] : nullptr;
                if (last && last->from + last->size == read && last->to + last->size == written) last->size += size_of(its);
                else steps[steps_many++] = {read, written, size_of(its)};
            }
            written += size_of(wanted);
        }
        read += size_of(its);
    }
    for (; many; many--) {
        for (uint32_t i = 0; i < steps_many; i++) memcpy(to + steps[i].to, from + steps[i].from, (uint32_t)steps[i].size);
        from += of_kind(kind)->size;
        to += of_kind(as)->size;
    }
    of(0xbce060, steps);
}

// ---- 0x9d3ad0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall effect_file_added(uint8_t *self, const char *file) {   // by its name without what it ends with, if there is such a one
    g_repeats_zzzzt++;
    enum : uint32_t { LIBRARY = 0x1c, ALL = 0xa0, MANY = 0xa4, ENDING = 4, WHOSE = 0x18 };
    struct Effect { TextBlock *name; void *its; };
    const uint32_t length = (uint32_t)strlen(file) - ENDING;
    void *const room = memory(0x10);
    const Text name(room ? tell<TextBlock *>(0xbcf770, room, file, length) : nullptr);
    Found found;
    {
        const Bytes in_bytes(name.block);
        tell(0x9868d0, &found, &in_bytes, self + LIBRARY, 1u);
    }
    if (!found.is_there()) return;
    const uint32_t i = in(self, MANY);
    tell(0x9ce3c0, self + ALL, i + 1);
    Effect *const made = (Effect *)memory(sizeof(Effect));
    if (made) made->name = no_wide_text();
    const auto all = [self] { return in<Effect **>(self, ALL); };
    all()[i] = made;
    text_shared(all()[i]->name, name.block);
    all()[i]->its = found.its;
    in<void *>(all()[i]->its, WHOSE) = all()[i];
}

// ---- 0x936a90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall flows_drawn(uint8_t *self) {   // each water flow's shapes, those it has brought up to date first
    g_repeats_zzzzt++;
    enum : uint32_t { FLOWS = 0x5c, SHAPES = 0x24, SHAPES_MANY = 7, FLAGS = 0x19c, IS_LIFTED = 1, MODE = 0x1a8, IS_SAID = 0x1b1, PLACED = 0xb8, DRAW = 0x44, SET = 0xa4 };
    enum : uint32_t { VIEW = 0x1400160, VIEW_PLACE = 0x1400240, VIEW_FAR = 0x14002fc, VIEW_FLAGS = 0x1400304, FAR_END = 0x10f0c40, LIFT = 0xf264dc };
    enum Mode : uint32_t { NORMAL, NOT_SPLIT, LINES };
    void *const on = card();
    const float unmoved[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    ask(on, PLACED, 0u, unmoved);
    const auto view_far = [](float far_end) {
        void *const its = card();
        at<uint8_t>(VIEW_FLAGS) |= 1;
        at<float>(VIEW_FAR) = far_end;
        of(0xcd75c0, &at(VIEW));
        ask(its, PLACED, 2u, &at(VIEW_PLACE));
    };
    if (self[FLAGS] & IS_LIFTED) view_far(at<float>(FAR_END) - at<float>(LIFT));
    each_value(in<Node *>(self, FLOWS), [self, on](uint8_t *flow) {
        if (!flow) return;
        of(0x935910, flow);
        for (uint32_t i = 0; i < SHAPES_MANY; i++) {
            const uint32_t &shape = in<uint32_t[SHAPES_MANY]>(flow, SHAPES)[i];
            if (!shape) continue;
            tell(0x932ac0, self, flow, i);
            ask(on, DRAW, shape);
        }
        tell(0x92fcb0, self, flow);
    });
    if (in(self, MODE) == LINES) ask(on, SET, 5u, 3u);
    if (self[FLAGS] & IS_LIFTED) view_far(0);
    if (!self[IS_SAID]) return;
    enum : uint32_t { ROW = 0xa, COLUMN = 5 };
    const auto said = [](uint32_t row, const char *what) { ((void(__cdecl *)(uint32_t, uint32_t, const char *))0x496c60)(row, ROW, what); };
    said(2, "WaterFlowManager");
    switch (in(self, MODE)) {
    case NORMAL: said(3, "RenderMode_Normal"); break;
    case NOT_SPLIT: said(3, "RenderMode_DisableTessellation"); break;
    case LINES: said(3, "RenderMode_WireFrame"); break;
    default: said(3, "<Unknown render mode>");
    }
    uint32_t across = COLUMN, down = ROW;
    tell(0x92fc60, self, &across, &down);
}

// ---- 0x464690 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall meeting_made(uint8_t *self) {   // of players: what game it is and where they meet
    g_repeats_zzzzt++;
    enum : uint32_t { LISTENS_FOR = 0x10ec9e8, IS_FOR_SALE = 0x10edd38, IS_WAITING = 0x10edd30, GAME = 8, ZONE = 0xc, LIST = 0x14, LIST_MANY = 0x18, TALKS = 0x1c, ABOUT = 0x24, NAME = 0x40, PLACE = 0x440, TRIES = 0x840, PLAYERS = 0x84c, STATE = 0x87c, IS_BEGUN = 0x884 };
    tell(0xcd2b30, self, at(LISTENS_FOR));
    in(self, 0) = 0xf2a90c;
    in<TextBlock *>(self, GAME) = no_wide_text();
    in<TextBlock *>(self, ZONE) = no_wide_text();
    in(self, 0x10) = in(self, LIST) = in(self, LIST_MANY) = 0;
    in<void *>(self, TALKS) = made_in(0x68, 0x4613f0);
    in(self, 0x20) = 0;
    uint32_t *const about = &in(self, ABOUT);
    in_place::reference_to(about, nullptr);
    about[0] = 0xf2a7cc;
    about[5] = 0;
    *(uint8_t *)(about + 6) = 1;
    in(self, TRIES) = in(self, TRIES + 4) = 0;
    in<float>(self, TRIES + 8) = -1;
    of(0x463880, self + PLAYERS);
    in(self, STATE) = 0;
    in(self, STATE + 4) = 1;
    self[IS_BEGUN] = self[IS_BEGUN + 1] = self[IS_BEGUN + 2] = 0;
    in(self, 0x888) = 0;
    const bool is_for_sale = at(IS_FOR_SALE) != 0;
    const auto becomes = [self](uint32_t which, const char *name) {
        TextBlock *&text = in<TextBlock *>(self, which);
        let_go(text);
        text = wide_text(name);
    };
    becomes(GAME, is_for_sale ? "roller_coaster_tycoon_pc_na" : "Sample Game");
    becomes(ZONE, is_for_sale ? "RCT3_GameZone" : "Sample Zone");
    of(0x45df00, self);
    if (void *const list = in<void *>(self, LIST)) {
        freed(list);
        in(self, LIST) = 0;
    }
    in(self, LIST_MANY) = 0;
    self[NAME] = self[PLACE] = 0;
    if (!at(IS_WAITING)) {
        self[IS_BEGUN] = 1;
        of(0x45e0e0, self);
    }
    tell(0x45ec70, self, self + GAME);
    return self;
}

// ---- 0x448d40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_camera_opened(uint8_t *self, uint32_t) {   // a window that looks out from what the ride has cameras on, or from its train
    g_repeats_zzzzt++;
    enum : uint32_t { SEEN = 0xdc, WITH_CAMERAS = 0x12f4b54, CAMERAS = 0x380, CAMERAS_TOO = 0x388, KEPT = 0x12f4f48, ITS_PLACE = 0xc, WINDOWS = 0x1106cf4 };
    void *const seen = in<void *>(self, SEEN);
    if (!seen) return;
    uint8_t *const ride = part_in(seen, WITH_CAMERAS);
    uint8_t *const train = part_or_none(in<void *>(self, SEEN), TRAIN);
    const bool has_cameras = ride && in<int32_t>(ride, CAMERAS_TOO) + in<int32_t>(ride, CAMERAS) > 0;
    if (!has_cameras && !train) return;
    void *const room = memory(0x2c8);
    if (!room) return;
    const uint32_t kept = has_cameras ? at(KEPT) : 0;
    const Text name(wide_text("RideCamWindowArea"));
    Text title;
    void *const its = tell<void *>(0x6a39d0, &title, &name, self, at(WINDOWS));
    if (has_cameras) tell(0x503f60, room, 0u, its, ride, kept ? kept + ITS_PLACE : 0u);
    else tell(0x503f60, room, 0u, its, train, of(0x5a20d0, train));
}

// ---- 0xb92dc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall overlay_symbol_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {   // the name of something in a file, to be looked for when it is wanted
    g_repeats_zzzzt++;
    enum : uint32_t { MAKER = 0x13d0204, FILE = 0x44, SYMBOL = 0x48, FOUND = 0x4c, IS_FOUND = 0x68, IS_WANTED = 0x6c, LINK = 0x70, ALL = 0x10f2978 };
    window_begun(self, maker, MAKER, a, b);
    in(self, 0x40) = 0xf306c4;
    static const uint32_t TABLES[][2] = {{0, 0xf9c7a8}, {4, 0xf9c7a4}, {0x40, 0xf9c784}};
    tables_set(self, TABLES);
    {
        const Text symbol(wide_text("")), file(wide_text(""));
        in<TextBlock *>(self, FILE) = file.shared();
        in<TextBlock *>(self, SYMBOL) = symbol.shared();
    }
    {
        Source none;
        void *const its = of<void *>(0xbd9ad0, &none);
        tell(0xb929f0, self + FOUND, "", its, 1u);
    }
    in(self, IS_FOUND) = 0;
    self[IS_WANTED] = 0;
    Node *const link = (Node *)(self + LINK);
    in<void *>(link, 8) = self;
    static const Whose PARTS[] = {{0x13d020c, 0}, {0x12f0014, 0x40}};
    class_told(maker, MAKER, PARTS, [](uint8_t *fields) {
        field_told(fields, field_made({"OVERLAYFILENAME", "string", 0, FILE, OF_TEXT}));
        field_told(fields, field_made({"SYMBOLNAME", "string", 0, SYMBOL, OF_TEXT}));
    });
    Node *const head = at<Node *>(ALL);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    return self;
}

// ---- 0xa67160 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lights_ended(uint8_t *self) {   // a scene's, taken out of the world with all that they hold
    g_repeats_zzzzt++;
    enum : uint32_t { SOUND = 0xf4, LISTENER = 0x48, LIGHTS = 0x4c, LIGHTS_MANY = 5, SHOWN = 0xe0, MORE = 0x64, MORE_MANY = 0x68, LIBRARY = 0x90, SKY = 0x13429b8, SKY_OF = 0x1f4, SKY_VIEW = 0xc, THE_LIGHTS = 0x13429b4 };
    static const uint32_t TABLES[][2] = {{0, 0xf8f934}, {4, 0xf8f92c}, {0x10, 0xf8f920}, {0x34, 0xf8f904}, {0x38, 0xf8f900}, {LISTENER, 0xf8f8fc}};
    tables_set(self, TABLES);
    for (uint32_t i = 0; i < 3; i++) deleted(in<void *[3]>(self, 0xf8)[i]);
    if (in<int32_t>(self, SOUND) != -1) {
        const uint32_t sound = in(self, SOUND);
        tell(0x8eb6c0, called<void *>(0x8ea330), sound);
    }
    void *const world = called<void *>(0x477b20);
    tell(0xa6bf80, world, self + LISTENER);
    for (uint32_t i = 0; i < LIGHTS_MANY; i++) {
        void *const &light = in<void *[LIGHTS_MANY]>(self, LIGHTS)[i];
        of(0xa7a100, light);
        ended_with(light, 0xa79ee0);
        ended_with(in<void *[LIGHTS_MANY]>(self, SHOWN)[i], 0x86a0d0);
    }
    for (int32_t i = 0; i < in<int32_t>(self, MORE_MANY); i++) {
        tell(0xa6bed0, world, in<void **>(self, MORE)[i]);
        destroyed(in<void **>(self, MORE)[i]);
    }
    {
        const FilesHeld held;
        for (uint32_t place = 2; place--;) {
            Source none;
            void *const its = of<void *>(0xbd9ad0, &none);
            looks_in(self + LIBRARY, place, its);
        }
    }
    uint8_t *const sky = at<uint8_t *>(SKY);
    if (sky && in<uint8_t *>(sky, SKY_OF) == self) ask(sky + SKY_VIEW, 0x18, 1u);
    at(THE_LIGHTS) = 0;
    of(0xbd99e0, self + LIBRARY);
    if (void *const more = in<void *>(self, MORE)) {
        freed(more);
        in(self, MORE) = 0;
    }
    of(0x440ed0, self + 0x38);
    of(0x4749e0, self + 0x34);
    of(0x48ca00, self + 0x10);
    of(0xcd2b50, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0x7838d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall slot_shown(uint8_t *self, int32_t i) {   // what is held in one of a hand's places, as a still or a moving model
    g_repeats_zzzzt++;
    enum : uint32_t { HELD = 0x5c, HELD_SIZE = 0x14, MANY = 7, SHOWN = 0xe8, IS_AT = 0x10ef8f0, HIDDEN = 0x13c, DESIGN = 0xa0, OBJECT = 0xc };
    enum : uint32_t { STILL = 0x18, MESH = 0x20, FLAGS = 0x28, IS_SPLIT = 0x80, HAS_STILL = 0x70, MOVES = 0x74, MOVES_BY = 0x78, MOVES_AS = 0x7c, COLOURED = 0xc };
    void *&shown = in<void *[MANY]>(self, SHOWN)[i];
    deleted(shown);
    shown = nullptr;
    const int32_t where = at<int32_t[]>(IS_AT)[i];
    if (where < 0 || i < 0 || i >= (int32_t)MANY) return;
    void *const held = in<void *>(in<void *>(self, HELD + i * HELD_SIZE + 4), OBJECT);
    void *const thing = held ? of<void *>(0x46c0a0, held) : nullptr;
    if (!thing) return;
    const auto design = [thing] { return in<void *>(thing, DESIGN); };
    const uint8_t is_split = (in(design(), FLAGS) & IS_SPLIT) != 0;
    uint32_t colours[3] = {};
    tell(0xa28df0, thing, colours);
    if (in(design(), HAS_STILL)) {
        if (in(design(), STILL)) {
            shown = made_in(0xb0, 0x753b10, in(design(), STILL), where, is_split, in(design(), MESH));
            ask(shown, COLOURED, colours);
        }
    } else if (in(design(), MOVES)) {
        if (is_split) shown = made_in(0x100, 0xa283f0, 0u, in(design(), MOVES), where, in(design(), MESH), in(design(), MOVES_BY), in(design(), MOVES_AS), self);
        else shown = made_in(0xa0, 0x754670, in(design(), MOVES), where, 0u, in(design(), MESH), in(design(), MOVES_BY), in(design(), MOVES_AS));
        ask(shown, COLOURED, colours);
    }
    if (shown) tell(0x752780, shown, (uint8_t)((in(self, HIDDEN) & (1u << i)) != 0));
}

// ---- 0x72e420 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall path_turned(uint8_t *self, bool is_first) {   // one of a slope's two ways found from its other and those next to it: whether anything changed
    g_repeats_zzzzt++;
    enum : uint32_t { ON = 0xd8, SLOPE = 0x1306424, FIRST = 0xd0, SECOND = 0xd1, USUAL = 0x8d, X = 0x88, Z = 0x89, SIDES = 4, NO_WAY = 0xff };
    void *const on = in<void *>(in<void *>(self, ON), 0xc);
    void *const slope = part_or_none(on, SLOPE);
    const uint32_t mine = is_first ? FIRST : SECOND, its_other = is_first ? SECOND : FIRST;
    uint8_t &way = self[mine], &from = self[its_other];
    if (from >= SIDES) from = is_first ? self[USUAL] : self[USUAL] ^ 1;
    const uint8_t before = way;
    way = NO_WAY;
    uint8_t *next = nullptr;
    uint8_t best = NO_WAY;
    for (uint8_t i = 1; i < SIDES; i++) {
        const uint8_t side = from ^ i;
        uint8_t *const one = tell<uint8_t *>(0x72b1c0, self, side);
        if (!one || (next && one[its_other] != (side ^ 1))) continue;
        next = one;
        best = side;
    }
    bool is_changed = false;
    if (next) {
        way = best;
        tell(0x72e1e0, next, slope, (uint32_t)is_first, (uint32_t)(best ^ 1));
        is_changed = true;
    }
    if (way >= SIDES) {
        best = NO_WAY;
        for (uint8_t i = 1; i < SIDES; i++) {
            const uint8_t side = from ^ i;
            if (tell(0x7290f0, self, side) && (best >= SIDES || side == before)) best = side;
        }
        if (best < SIDES) way = best;
        if (way >= SIDES) way = from ^ 1;
    }
    if (!is_changed) is_changed = way != before;
    const uint8_t x = self[X], z = self[Z];
    tell(0x71bfe0, called<void *>(MAP), x, z);
    return is_changed;
}

// ---- 0x486a00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Place { uint32_t x, y, z; };
struct Pictures { void *of; void **all; int32_t many, room; };   // (a model's)
void __thiscall pictures_made(uint8_t *self, Pictures *its) {   // anew, for where it is now
    g_repeats_zzzzt++;
    enum : uint32_t { MESHES = 0x18, PLACE = 0x100, NO_PICTURE = 0x1310e60 };
    enum Kind : uint32_t { IS_STILL = 0, HAS_BONES = 3, IS_BILLBOARD = 4 };
    struct Part { uint32_t unknown0; void *picture; uint32_t points; };
    for (int32_t i = 0; i < its->many; i++) {
        ended_with(its->all[i], 0xcc2090);
        its->all[i] = nullptr;
    }
    its->many = 0;
    if (!its->of) return;
    uint8_t *const mesh = *in<uint8_t **>(its->of, MESHES);
    const Place place = in<Place>(self, PLACE);
    const auto room_made = [its](int32_t many) {
        if (many > its->room) {
            freed(its->all);
            its->all = (void **)room_for_many(many * 4);
            its->room = many;
        }
        its->many = many;
    };
    const auto made = [&place](const Part *const *parts, int32_t i) -> void * {
        void *const room = memory(4);
        if (!room) return nullptr;
        const Part *const part = parts[i];
        return tell<void *>(0xcc1f30, room, part->picture ? part->picture : at<void *>(NO_PICTURE), part->points, place, 0u);
    };
    switch (in(mesh, 0)) {
    case IS_STILL: {
        uint8_t *const from = in<uint8_t *>(mesh, 8);
        const int32_t many = in<int32_t>(from, 0x24);
        room_made(many);
        for (int32_t i = 0; i < its->many; i++) {
            void *const it = made(in<const Part *const *>(from, 0x28), i);
            its->all[i] = it;
        }
        break;
    }
    case HAS_BONES: {
        uint8_t *const from = in<uint8_t *>(mesh, 0x14);
        room_made(in<int32_t>(from, 0x38) + in<int32_t>(from, 0x44));
        int32_t to = 0;
        static const uint32_t PARTS[] = {0x44, 0x38};
        for (const uint32_t parts : PARTS)
            for (int32_t i = 0; i < in<int32_t>(from, parts); i++) {
                void *const it = made(in<const Part *const *>(from, parts + 4), i);
                its->all[to++] = it;
            }
        break;
    }
    case IS_BILLBOARD: {
        room_made(1);
        const uint32_t look = look_named("BillboardStandard");
        void *const it = made_in(4, 0xcc1f30, in(mesh, 0x18), look, place, 0u);
        its->all[0] = it;
        break;
    }
    }
}

// ---- 0xca1b10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Letters { uint32_t unknown0; int32_t high, unknown8[2], weight; uint8_t is_slanted, unknown15[3]; uint32_t unknown18[3]; };   // (what is wanted of them)
uint8_t *__thiscall letters_made(uint8_t *self, Text *name, const Letters *wanted) {   // of one of the machine's fonts, with a picture to write them on
    g_repeats_zzzzt++;
    enum : uint32_t { HIGH = 4, SCREEN = 0x24, FONT = 0x28, PICTURE = 0x2c, DOTS = 0x30, WRITES = 0x34, BEFORE = 0x38, FOUND = 0x3c, FONT_SEEN = 0xca14c0, WHITE = 0xffffff, ON_THE_LINE = 0x18, NOT_SMOOTHED = 4, ITS_USUAL = 2, ANY_LETTERS = 1 };
    struct Font { int32_t high, wide, slope, turn, weight; uint8_t is_slanted, is_underlined, is_crossed, letters, exact, clipped, how_well, family; char name[32]; };
    struct Dots { uint32_t size; int32_t wide, high; uint16_t layers, bits; uint32_t packed, bytes, across, down, colours, needed, red, green, blue, clear, space, unknown3c[12]; };
    static_assert(sizeof(Font) == 0x3c && sizeof(Dots) == 0x6c);
    const auto windows = [](uint32_t function) { return at(function); };
    in<Letters>(self, 0) = *wanted;
    in(self, FOUND) = 0;
    void *&screen = in<void *>(self, SCREEN), *&writes = in<void *>(self, WRITES);
    screen = ((void *(__stdcall *)(void *))windows(0xf263c0))(nullptr);
    writes = ((void *(__stdcall *)(void *))windows(0xf26058))(screen);
    Font font;
    font.letters = ANY_LETTERS;
    {   // its name in bytes, in the text's own room after it
        TextBlock *&text = name->block;
        const uint32_t length = text->length;
        if (text->room <= length || text->wide[length]) {
            tell(0xbcffe0, name, length);
            text->wide[text->length] = 0;
        }
        tell(0xbcffe0, name, (text->length + 1) * 3);
        char *const bytes = (char *)(text->wide + text->length + 1);
        uint32_t i = 0;
        for (; i < text->length && text->wide[i]; i++) bytes[i] = (char)text->wide[i];
        bytes[i] = 0;
        strcpy(font.name, (const char *)(text->wide + text->length + 1));
    }
    struct { Font *font; uint32_t *found; } looks_for = {&font, &in(self, FOUND)};
    in(self, FOUND) = ITS_USUAL;
    ((int32_t(__stdcall *)(void *, Font *, uint32_t, void *, uint32_t))windows(0xf26044))(writes, &font, FONT_SEEN, &looks_for, 0);
    font.high = -wanted->high;
    font.wide = font.slope = font.turn = 0;
    font.weight = wanted->weight;
    font.is_slanted = wanted->is_slanted;
    font.is_underlined = font.is_crossed = font.exact = font.clipped = font.family = 0;
    font.how_well = NOT_SMOOTHED;
    in<void *>(self, FONT) = ((void *(__stdcall *)(const Font *))windows(0xf2605c))(&font);
    Dots dots;
    dots.size = sizeof(Dots);
    dots.wide = dots.high = in<int32_t>(self, HIGH) * 4;
    dots.layers = 1;
    dots.bits = 32;
    dots.packed = dots.bytes = dots.colours = dots.needed = dots.red = dots.green = dots.blue = dots.clear = 0;
    dots.across = dots.down = 10000;
    dots.space = 0x57696e20;   // ('Win ': the screen's own)
    in<void *>(self, PICTURE) = ((void *(__stdcall *)(void *, const Dots *, uint32_t, void *, void *, uint32_t))windows(0xf26048))(screen, &dots, 0, self + DOTS, nullptr, 0);
    const auto writes_with = (void *(__stdcall *)(void *, void *))windows(0xf26068);
    writes_with(writes, in<void *>(self, PICTURE));
    in<void *>(self, BEFORE) = writes_with(writes, in<void *>(self, FONT));
    const auto set = [&](uint32_t function, uint32_t to) { ((uint32_t(__stdcall *)(void *, uint32_t))windows(function))(writes, to); };
    set(0xf26084, WHITE);
    set(0xf26054, 1);
    set(0xf26050, ON_THE_LINE);
    return self;
}

// ---- 0xab3b50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pool_sound_begun(uint8_t *self) {   // heard from ten to sixty metres away
    g_repeats_zzzzt++;
    enum : uint32_t { SOUND = 0x12fda94, PLAYED = 0x284, KINDS_OFF = 0x12f0168, KINDS_LOUD = 0x10edd40, SILENCE = 0xf264e0, LOUDEST = 0xf355e4 };
    struct Settings { uint32_t unknown0[0x14], place[2]; float loud; uint32_t fast, unknown60[8]; float near_by, far_away; };
    struct Played { uint32_t unknown0[3]; Settings *settings; uint8_t is_changed, is_told, is_waiting; float weight; uint32_t kind, unknown1c[2]; float part; uint32_t fast, unknown2c, begins, now, unknown38[2], began; TextBlock *whose; };
    static_assert(offsetof(Settings, loud) == 0x58 && offsetof(Settings, near_by) == 0x80 && offsetof(Played, weight) == 0x14 && offsetof(Played, fast) == 0x28 && offsetof(Played, now) == 0x34 && offsetof(Played, whose) == 0x44);
    const uint32_t sound = at(SOUND);
    if (!sound) return;
    const auto played = [self]() -> Played *& { return in<Played *>(self, PLAYED); };
    void *const room = memory(0x64);
    if (room) {
        const uint32_t still[3] = {};
        uint32_t place[4];
        played() = tell<Played *>(0x47d160, room, 0u, 0u, sound, tell(0xaae430, self, place), still, 1u);
    } else played() = nullptr;
    {
        const Text whose(wide_text("PoolSegment"));
        text_shared(played()->whose, whose.block);
    }
    Played *const its = played();
    its->settings->near_by = 10;
    its->settings->far_away = 60;
    its->weight = 0.4f;
    its->settings->loud = at<uint32_t[]>(KINDS_OFF)[its->kind] ? at<float>(SILENCE) : at<float[]>(KINDS_LOUD)[its->kind] * at<float>(LOUDEST);
    its->part = 1;
    its->settings->fast = its->fast;
    its->began = its->now;
    its->begins = 0;
    its->is_changed = 1;
    if (!its->kind) its->is_waiting = 1;
    else if (!its->is_told) {
        tell(0xce4770, its->settings, its->settings->place);
        its->is_told = 1;
        its->begins = 0;
    }
}

// ---- 0xc0fdb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shaders_ended(uint8_t *self) {   // those that nothing else uses
    g_repeats_zzzzt++;
    enum : uint32_t { THE_SHADERS = 0x13e3318, ROOMS = 4, WHOLE = 0x16c, WHOLE_MANY = 0xb, LISTS = 0x60 };
    enum Kind : uint32_t { OF_A_PAIR_KEPT = 0, OF_ONE = 2, OF_A_PAIR = 3, OF_A_PAIR_TOO = 4 };
    struct Shader { uint16_t holders, unknown2; uint32_t kind; void **its; };
    const auto put_back = [](void *room) { tell(0xca1f80, at<uint8_t *>(THE_SHADERS) + ROOMS, room); };
    const auto is_let_go = [](Shader *one) { return one && !--one->holders; };
    in(self, 0) = 0xfafadc;
    of(0xc0c9b0, self);
    for (uint32_t i = 0; i < WHOLE_MANY; i++) {
        Shader *const one = in<Shader *[WHOLE_MANY]>(self, WHOLE)[i];
        if (!is_let_go(one)) continue;
        of(0xc09bf0, one);
        put_back(one);
    }
    static const uint32_t PARTS[][2] = {{0x198, 0x18}, {0x1f8, 0x1d}, {0x26c, 3}};
    for (const auto &part : PARTS)
        for (uint32_t i = 0; i < part[1]; i++) {
            Shader *const one = in<Shader *>(self, part[0] + i * 4);
            if (!is_let_go(one)) continue;
            switch (one->kind) {
            case OF_A_PAIR:
            case OF_A_PAIR_TOO:
                of(0xc0b9a0, one->its[0]);
                of(0xc0b9a0, one->its[1]);
                [[fallthrough]];
            case OF_A_PAIR_KEPT:
                if (one->its) put_back(one->its);
                break;
            case OF_ONE: of(0xc0b9a0, one->its); break;
            }
            put_back(one);
        }
    at(THE_SHADERS) = 0;
    freed(in<void *>(self, LISTS));
    of(0xca1d90, self + 4);
}

// ---- 0x708c80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall nearest_staff_room(void *from, uint8_t is_staff, int32_t most, uint32_t a, uint32_t b) {   // by the way there: one that is reached, or the nearest that can be
    g_repeats_zzzzt++;
    enum : uint32_t { ALL = 0x13061a4, MANY = 0x13061a8, IS_REACHED = 0x13061b8, WAY_LONG = 0x13061be, IS_NEAR = 0x13061c4, WAY_COST = 0x13061c8, X = 0x120, Y = 0x124, Z = 0x128, TOO_FAR = 1000000 };
    struct Goal { void *from, *to; uint8_t is_a, is_staff, how; uint16_t most; };
    void *nearest = nullptr;
    int32_t least = TOO_FAR;
    const auto each_tried = [&](auto way_to) {
        for (int32_t i = 0; i < at<int32_t>(MANY); i++) {
            uint8_t *const place = of<uint8_t *>(0x833850, at<void **>(ALL)[i]);
            const uint32_t where[3] = {in(place, X), in(place, Y), in(place, Z)};
            void *const square = tell<void *>(0x71b370, called<void *>(MAP), where, 0u);
            if (!square) continue;
            const Goal goal = {from, square, 0, is_staff, 0xff, 0xffff};
            const int32_t cost = way_to(&goal);
            if (cost >= least) continue;
            nearest = at<void **>(ALL)[i];
            least = cost;
        }
    };
    const auto finder = [] { return called<void *>(0x4becf0); };
    each_tried([&](const Goal *goal) { return tell<uint8_t>(0x7e8ca0, finder(), goal, (uint32_t)IS_REACHED, 0u, a, b) ? at<int16_t>(WAY_LONG) : (int32_t)TOO_FAR; });
    if (nearest || most < 0) return nearest;
    each_tried([&](const Goal *goal) { return tell<uint8_t>(0x7e8e40, finder(), goal, (uint32_t)IS_NEAR, 0u, most, a, b, 0u) ? at<int32_t>(WAY_COST) : (int32_t)TOO_FAR; });
    return nearest;
}

// ---- 0x72b7b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall path_ended(uint8_t *self) {   // taken out of its square, those beside it told
    g_repeats_zzzzt++;
    enum : uint32_t { PATHS_MANY = 0x130634c, LINES_MANY = 0x1306350, IS_KNOWN = 0x2c, IS_LINE = 0x8c, SIDES = 0x64, SIDES_MANY = 4, X = 0x88, Z = 0x89, GRID = 0x54, IS_CHANGED = 0x91, ON = 0x74, SHOWN = 0x94, LAID = 0x98, LAID_ON = 0x13ce668, LIT = 0x90, LIGHTS = 0x1106cf8 };
    in(self, 0) = 0xf6a640;
    in(self, 4) = 0xf6a63c;
    at(PATHS_MANY)--;
    if (self[IS_KNOWN] & 1) {
        if (self[IS_LINE]) at(LINES_MANY)--;
        uint8_t *const paths = the_paths();
        paths[IS_CHANGED] = 1;
        if (self[IS_LINE]) tell(0x71bce0, paths, self);
        for (uint32_t i = 0; i < SIDES_MANY; i++)
            if (uint8_t *const beside = in<uint8_t *[SIDES_MANY]>(self, SIDES)[i]) in<uint8_t *[SIDES_MANY]>(beside, SIDES)[i ^ 1] = nullptr;
        struct Grid { uint8_t across, unknown1[3]; void **squares; };
        Grid &grid = in<Grid>(paths, GRID);
        const auto x = [self] { return self[X]; };
        const auto z = [self] { return self[Z]; };
        tell(0x72f090, grid.squares[z() * grid.across + x()], self);
        tell(0x72f2b0, &grid, x(), z());
        tell(0x71dc50, paths, x(), z(), 0u);
        tell(0x724770, paths, x(), z());
        if (in(self, SHOWN)) {
            if (has_object(self + ON + 4)) tell(0x71d9d0, the_paths(), self + ON);
            deleted(in<void *>(self, SHOWN));
            in(self, SHOWN) = 0;
        }
        if (in(self, LAID)) {
            tell(0xafd9d0, at<void *>(LAID_ON), in(self, LAID));
            destroyed(in<void *>(self, LAID));
        }
    }
    if (in<int32_t>(self, LIT) != -1)
        if (void *const lights = at<void *>(LIGHTS)) tell(0x44a690, lights, in(self, LIT));
    reference_ended(&in(self, ON));
    of(0x800940, self);
}

// ---- 0x9951c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall blueprint_moved(uint8_t *self, uint32_t pointed) {   // to the square pointed at, all its tiles laid out from there as it is turned
    g_repeats_zzzzt++;
    enum : uint32_t { IS_ASKED = 0x1e0, ASKS = 0x11c, DESIGN = 0x188, TILES = 0x190, MANY = 0x194, COLUMN = 0x198, ROW = 0x19c, TURNED = 0x1a0, IS_MOVED = 0x1a4, LAND = 0x54, SIDES = 4 };
    struct Part { uint32_t unknown0[5]; int32_t column, row, turned; uint32_t side, high, unknown28[3]; };
    struct Design { uint32_t unknown0[0xd]; const Part *parts; uint32_t unknown38; int32_t wide, deep; };
    struct Kind { uint32_t unknown0[4]; int32_t wide, deep; };
    static_assert(sizeof(Part) == 0x34 && offsetof(Design, wide) == 0x3c);
    enum Colour : uint32_t { NOT_THERE = 2, IS_FREE = 3 };
    const auto design = [self] { return in<const Design *>(self, DESIGN); };
    const auto is_across = [](int32_t turned) { return turned == 1 || turned == 3; };
    if (in(self, IS_ASKED)) ask(self + ASKS, 0);
    uint8_t *const ground = called<uint8_t *>(0x40a090);
    uint32_t hit[4];
    in<float>(hit, 0xc) = 3.402823466e+38f;
    if (tell<uint8_t>(0x8d6e90, ground, pointed, hit, 0u)) {
        made_known(ground);
        uint8_t *const land = in<uint8_t *>(ground, LAND);
        uint8_t over_column, over_row;
        tell(0x8bcc90, land, hit[0], hit[2], &over_column, &over_row);
        const bool is_swapped = is_across(in<int32_t>(self, TURNED));
        const int32_t wide = is_swapped ? design()->deep : design()->wide, deep = is_swapped ? design()->wide : design()->deep;
        const auto middle = [](int32_t over, int32_t size, int32_t most) {
            int32_t first = over - (size >> 1);
            if (first < 0) first = 0;
            return size + first > most ? most - size : first;
        };
        const int32_t column = middle(over_column, wide, land[4]), row = middle(over_row, deep, land[5]);
        if (column != in<int32_t>(self, COLUMN) || row != in<int32_t>(self, ROW)) {
            in<int32_t>(self, COLUMN) = column;
            in<int32_t>(self, ROW) = row;
            self[IS_MOVED] = 1;
        }
    }
    if (!self[IS_MOVED]) return;
    static const uint32_t SIDES_TURNED[SIDES][SIDES] = {{0, 1, 2, 3}, {1, 3, 0, 2}, {3, 2, 1, 0}, {2, 0, 3, 1}};
    const uint32_t *const sides = SIDES_TURNED[in(self, TURNED) & 3];
    const auto tiles = [self] { return in<void **>(self, TILES); };
    const int32_t wide = design()->wide, deep = design()->deep;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        void *const tile = tiles()[i];
        if (!tile) continue;
        const Part &part = design()->parts[i];
        of(0x82bce0, tile);
        int32_t turned = in<int32_t>(self, TURNED) + part.turned;
        if (turned > 3) turned -= 4;
        const Kind *const kind = in<const Kind *>(tile, 0x9c);
        const bool is_swapped = is_across(part.turned);
        const int32_t its_wide = is_swapped ? kind->deep : kind->wide, its_deep = is_swapped ? kind->wide : kind->deep;
        const int32_t column_left = wide - part.column - its_wide, row_left = deep - part.row - its_deep;
        int32_t column = 0, row = 0;
        switch (in(self, TURNED)) {
        case 0: column = part.column, row = part.row; break;
        case 1: column = part.row, row = column_left; break;
        case 2: column = column_left, row = row_left; break;
        case 3: column = row_left, row = part.column; break;
        }
        tell(0x82ed70, tile, in<int32_t>(self, COLUMN) + column, in<int32_t>(self, ROW) + row);
        tell(0x82ee40, tile, part.high, 0u);
        tell(0x82eeb0, tile, turned);
        tell(0x82ef00, tile, sides[part.side]);
        of(0x82b5c0, tile);
    }
    self[IS_MOVED] = 0;
    const Colour colour = of<uint8_t>(0x994ce0, self) ? IS_FREE : NOT_THERE;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++)
        if (void *const tile = tiles()[i]) tell(0x82fc00, tile, (uint32_t)colour);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5a81b0[] = {0x6a, 0xff, 0x68, 0xb3, 0x2f, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::NextDone", 0x5a81b0, first_0x5a81b0, (&next_done), &g_repeats_zzzzt);
static const uint8_t first_0x4d14b0[] = {0x6a, 0xff, 0x68, 0xf4, 0x40, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::NumberShown", 0x4d14b0, first_0x4d14b0, (&number_shown), &g_repeats_zzzzt);
static const uint8_t first_0x7562b0[] = {0x6a, 0xff, 0x68, 0xe6, 0xfe, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::FenceBecame", 0x7562b0, first_0x7562b0, (&fence_became), &g_repeats_zzzzt);
static const uint8_t first_0xab0520[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x20, 0x01, 0x00, 0x00, 0x83, 0xf8, 0x09, 0x57, 0x0f};
REWRITE("RepeatsZZZZT::StepTaken", 0xab0520, first_0xab0520, (&step_taken), &g_repeats_zzzzt);
static const uint8_t first_0x5ba2d0[] = {0x6a, 0xff, 0x68, 0xc7, 0x48, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::IconMade", 0x5ba2d0, first_0x5ba2d0, (&icon_made), &g_repeats_zzzzt);
static const uint8_t first_0x9aa4a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0xa1, 0x34, 0xe6, 0x0f, 0x01};
REWRITE("RepeatsZZZZT::GroundDrawn", 0x9aa4a0, first_0x9aa4a0, (&ground_drawn), &g_repeats_zzzzt);
static const uint8_t first_0x65eea0[] = {0x6a, 0xff, 0x68, 0xfe, 0x5f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::PaintToolMade", 0x65eea0, first_0x65eea0, (&paint_tool_made), &g_repeats_zzzzt);
static const uint8_t first_0xbd7220[] = {0x83, 0xec, 0x20, 0xa1, 0xb0, 0x0d, 0x3d, 0x01, 0x8b, 0x40, 0x10, 0x53, 0x89, 0x4c};
REWRITE("RepeatsZZZZT::CornersTurned", 0xbd7220, first_0xbd7220, (&corners_turned), &g_repeats_zzzzt);
static const uint8_t first_0x9d3ad0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xf9, 0x4b, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZT::EffectFileAdded", 0x9d3ad0, first_0x9d3ad0, (&effect_file_added), &g_repeats_zzzzt);
static const uint8_t first_0x936a90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0x3d};
REWRITE("RepeatsZZZZT::FlowsDrawn", 0x936a90, first_0x936a90, (&flows_drawn), &g_repeats_zzzzt);
static const uint8_t first_0x464690[] = {0x6a, 0xff, 0x68, 0xe9, 0xbf, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::MeetingMade", 0x464690, first_0x464690, (&meeting_made), &g_repeats_zzzzt);
static const uint8_t first_0x448d40[] = {0x6a, 0xff, 0x68, 0x70, 0x9f, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::RideCameraOpened", 0x448d40, first_0x448d40, (&ride_camera_opened), &g_repeats_zzzzt);
static const uint8_t first_0xb92dc0[] = {0x6a, 0xff, 0x68, 0x2a, 0x9b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::OverlaySymbolMade", 0xb92dc0, first_0xb92dc0, (&overlay_symbol_made), &g_repeats_zzzzt);
static const uint8_t first_0xa67160[] = {0x6a, 0xff, 0x68, 0xbd, 0x33, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::LightsEnded", 0xa67160, first_0xa67160, (&lights_ended), &g_repeats_zzzzt);
static const uint8_t first_0x7838d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x51, 0x21, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZT::SlotShown", 0x7838d0, first_0x7838d0, (&slot_shown), &g_repeats_zzzzt);
static const uint8_t first_0x72e420[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xd8, 0x00, 0x00, 0x00};
REWRITE("RepeatsZZZZT::PathTurned", 0x72e420, first_0x72e420, (&path_turned), &g_repeats_zzzzt);
static const uint8_t first_0x486a00[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xef, 0xe5, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZZT::PicturesMade", 0x486a00, first_0x486a00, (&pictures_made), &g_repeats_zzzzt);
static const uint8_t first_0xca1b10[] = {0x81, 0xec, 0xb8, 0x00, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x53, 0x55, 0x56};
REWRITE("RepeatsZZZZT::LettersMade", 0xca1b10, first_0xca1b10, (&letters_made), &g_repeats_zzzzt);
static const uint8_t first_0xab3b50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3e, 0x7f, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZT::PoolSoundBegun", 0xab3b50, first_0xab3b50, (&pool_sound_begun), &g_repeats_zzzzt);
static const uint8_t first_0xc0fdb0[] = {0x6a, 0xff, 0x68, 0x1b, 0xf5, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::ShadersEnded", 0xc0fdb0, first_0xc0fdb0, (&shaders_ended), &g_repeats_zzzzt);
static const uint8_t first_0x708c80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0xa1, 0xa8, 0x61, 0x30, 0x01};
REWRITE("RepeatsZZZZT::NearestStaffRoom", 0x708c80, first_0x708c80, (&nearest_staff_room), &g_repeats_zzzzt);
static const uint8_t first_0x72b7b0[] = {0x6a, 0xff, 0x68, 0xe9, 0xc3, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZT::PathEnded", 0x72b7b0, first_0x72b7b0, (&path_ended), &g_repeats_zzzzt);
static const uint8_t first_0x9951c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZT::BlueprintMoved", 0x9951c0, first_0x9951c0, (&blueprint_moved), &g_repeats_zzzzt);
