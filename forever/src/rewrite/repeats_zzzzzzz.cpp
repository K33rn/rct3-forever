// What is held over the park where the pointer is and whether it may be put there, the map's tabs, a list of numbers by their groups, a shape
// drawn pass by pass, the paths looked over a few squares at a time (tested by tools/equiv/tests/repeats_zzzzzzz.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzz;

// ---- held over the park ----------------------------------------------------------------------------------------------------------------------------------
struct Ray { float x, y, z; uint32_t none = NO_NUMBER; };
enum Held : uint32_t { FITS = 0, IS_OVER_WATER = 1 };
struct Pointing {   // from the camera through the pointer, as far as the ground or the water before it
    uint8_t *grid;
    Ray from, way;
    Exact away = 0;
    bool is_met = false;
    Pointing(const float *pointer, uint8_t *held) {
        enum : uint32_t { WATERS = 0x133a270 };
        uint8_t *const camera = camera_now();
        grid = grid_there();
        void *const page = at<void *>(PAGE);
        const float tall = kept(high(page)), broad = kept(wide(page));
        const float y = kept((Exact)kept((Exact)pointer[1] + pointer[1] - tall) / tall), x = kept(((Exact)pointer[0] + pointer[0] - broad) / broad);
        tell(0xcd79c0, camera, x, y, &from, &way);
        Ray normal;
        float to_ground, to_water;
        uint8_t column, row, side;
        const bool is_ground = tell<uint8_t>(0x8c5360, grid, &from, &way, &to_ground, &normal, &column, &row, &side, 0u) != 0;
        const bool is_water = tell(0x944250, one_of(WATERS, 0x178, 0x947720), &from, &way, &to_water) != 0;
        held[IS_OVER_WATER] = is_water;
        if (is_ground) {
            is_met = true, away = to_ground;
            held[FITS] = side >= 0x80;   // (none of the walls)
        }
        if (is_water && (!is_ground || away > to_water)) {
            is_met = true, away = to_water;
            held[FITS] = 0;
        }
    }
};
struct Tile {   // the square of the land under a place
    uint8_t column, row;
    Tile(uint8_t *grid, float x, float z) { tell(0x8bcc90, grid, x, z, &column, &row); }
    bool is_free(uint8_t *grid) const {
        enum : uint32_t { SQUARES = 0x24, FLAGS = 0x12, MAY_BE_BUILT = 2 };
        return in<uint8_t *>(grid, SQUARES)[(row * grid[ACROSS] + column) * 0x18 + FLAGS] & MAY_BE_BUILT;
    }
    int32_t path() const {   // (-1 for none, and out of the park)
        uint8_t *const park = called<uint8_t *>(0x491140);
        const int32_t across = in<int32_t>(park, 0x64);
        return column >= across || row >= in<int32_t>(park, 0x68) ? -1 : in<int32_t *>(park, 0x6c)[(across * row + column) * 6];
    }
};
struct Standing {   // what stands on a square between two heights
    uint32_t words[0xf];
    uint8_t is_found, unknown[3];
    Standing(const Tile &tile, float y, float top) { tell(0x7b03e0, this, (uint32_t)tile.column, (uint32_t)tile.row, y, top); }
    Standing(const Standing &) = delete;
    ~Standing() { of(0x4882d0, this); }
};
template <class F> bool is_clear(uint8_t *grid, const Tile &tile, float y, F also) {   // of things, half a step in from the square's sides and one up; and of what else
    const Exact INWARD = 0.5f;
    const auto number = [grid](uint32_t which) { return in<float>(grid, which); };
    const Place least = {kept((Exact)tile.column * number(WIDE) + number(LEFT) + INWARD), y, kept((Exact)tile.row * number(DEEP) + number(FRONT) + INWARD)};
    const Place most = {kept((Exact)(tile.column + 1) * number(WIDE) + number(LEFT) - INWARD), kept((Exact)y + 1.0f), kept((Exact)(tile.row + 1) * number(DEEP) + number(FRONT) - INWARD)};
    Standing things(tile, y, most.y);
    tell(0x48c5d0, looker(), &least, &most, &things);
    return !things.is_found && also(least, most);
}

// ---- 0xb5a1e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall thing_held_at(uint8_t *self, const float *pointer) {
    g_repeats_zzzzzzz++;
    enum : uint32_t { THING = 0x13ceabc, HOLDER = 0x144, PLACE = 0x130, HELD = 0x154 };
    const float OVER = 2;
    uint8_t *const held = self + HELD;
    held[FITS] = 0;
    if (!part_of(self + HOLDER, THING)) return;
    const Pointing it(pointer, held);
    if (!it.is_met) return;
    Place &place = in<Place>(self, PLACE);
    const Exact z = it.away * it.way.z;
    const float up = kept(it.away * it.way.y), x = kept(it.away * it.way.x);
    const float y = kept((Exact)up + it.from.y);
    place = {kept((Exact)x + it.from.x), y, kept(z + it.from.z)};
    place.y = kept((Exact)place.y + OVER);
    const Tile tile(it.grid, place.x, place.z);
    if (!held[FITS]) return;
    if (held[IS_OVER_WATER]) held[FITS] = 0;
    if (!tile.is_free(it.grid)) held[FITS] = 0;
    if (tile.path() == -1 || !is_clear(it.grid, tile, y, [](const Place &, const Place &) { return true; })) held[FITS] = 0;
}

// ---- 0xb51ad0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_held_at(uint8_t *self, const float *pointer) {   // (by its model, when it has one)
    g_repeats_zzzzzzz++;
    enum : uint32_t { HOLDER = 0x138, PLACE = 0x120, MODEL = 0x130, HELD = 0x148, MODEL_X = 0xf0, MODEL_Z = 0xf8, OWN_X = 0x13d29c0, OWN_Z = 0x13d29c8, BUILT = 0x12f468c, GUESTS = 0x13ceee8 };
    const float NO_HIGHER = 15;
    uint8_t *const held = self + HELD;
    held[FITS] = 0;
    if (!part_of(self + HOLDER, ANIMAL)) return;
    const Pointing it(pointer, held);
    const float off_z = kept(it.away * it.way.z), up = kept(it.away * it.way.y), off_x = kept(it.away * it.way.x);
    const float y = kept((Exact)up + it.from.y);
    in<Place>(self, PLACE) = {kept((Exact)off_x + it.from.x), y, kept((Exact)off_z + it.from.z)};
    if (!held[FITS]) return;
    uint8_t *const model = in<uint8_t *>(self, MODEL);
    const float x = model ? in<float>(model, MODEL_X) : at<float>(OWN_X), z = model ? in<float>(model, MODEL_Z) : at<float>(OWN_Z);
    uint8_t *const grid = it.grid;
    const Tile tile(grid, x, z);
    const int32_t path = tile.path();
    void *const built = at(BUILT) ? at<void *>(BUILT) : called<void *>(0x494470);
    const auto may_be_put = [&] {
        if (!tell<uint8_t>(0x494d40, built, (uint32_t)tile.column, (uint32_t)tile.row, path, NO_HIGHER) || !tile.is_free(grid)) return false;
        const float across = kept(((Exact)x - in<float>(grid, LEFT)) / in<float>(grid, WIDE)), along = kept(((Exact)z - in<float>(grid, FRONT)) / in<float>(grid, DEEP));
        if (across < 0 || (float)grid[ACROSS] <= across || along < 0 || (float)grid[ALONG] <= along) return false;
        void *const its_model = in<void *>(self, MODEL);
        if (!its_model || !of<uint8_t>(0xb49e90, its_model)) return false;
        return is_clear(grid, tile, y, [](const Place &least, const Place &most) {
            struct { uint32_t words[0x42]; uint8_t is_found; uint32_t more[2]; } guests;
            tell(0x93d080, &guests, 1u);
            tell(0xb75880, at<void *>(GUESTS), &least, &most, &guests);
            return !guests.is_found;
        });
    };
    if (!may_be_put()) held[FITS] = 0;
}

// ---- 0x6b42a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall map_tab_chosen(uint8_t *self, void *tab) {   // the tabs moved apart to make room for the chosen one's map, and that map begun again
    g_repeats_zzzzzzz++;
    enum : uint32_t { FRAME = 0x15c, PEOPLE_MAP = 0x160, RIDES_MAP = 0x164, SCENERY_MAP = 0x168, PEOPLE_TAB = 0x16c, RIDES_TAB = 0x170, SCENERY_TAB = 0x174, TITLE = 0x178, LIST = 0x17c, ITS_TEXT = 0x114, CHOSEN = 0x40180, SIZE = 0xf4 };
    const float TAB_LEFT = 5, MAP_HIGH = 105, TAB_APART = 40;
    const auto framed = [self](uint32_t map) {   // as large as the map
        float room[2];
        const float *const size = ask<const float *>(child(self, map), SIZE, room);
        void *const frame = child(self, FRAME);
        const float left = in<float>(frame, X0), top = in<float>(frame, Y0);
        put(frame, left, top, (Exact)size[0] + left, (Exact)size[1] + top);
    };
    const auto moved = [self](uint32_t part, float left, float top) {
        void *const window = child(self, part);
        put(window, left, top, wide(window) + left, high(window) + top);
    };
    const auto tabs_from = [&](float top) {
        moved(PEOPLE_TAB, TAB_LEFT, top);
        moved(RIDES_TAB, TAB_LEFT, top + TAB_APART);
        moved(SCENERY_TAB, TAB_LEFT, top + 2 * TAB_APART);
    };
    if (tab == child(self, PEOPLE_TAB)) {
        framed(PEOPLE_MAP);
        moved(PEOPLE_MAP, 0, -MAP_HIGH);
        tabs_from(0);
    } else if (tab == child(self, RIDES_TAB) || tab == child(self, SCENERY_TAB)) {
        framed(RIDES_MAP);
        tabs_from(MAP_HIGH);
    }
    const uint8_t *const grid = grid_there();
    const int32_t last_column = grid[ACROSS] - 1, last_row = grid[ALONG] - 1;
    static const struct { uint32_t tab, map; const char *title; } KINDS[] = {
        {PEOPLE_TAB, PEOPLE_MAP, "MapDialog_PeopleTabTitle"}, {RIDES_TAB, RIDES_MAP, "MapDialog_RidesTabTitle"}, {SCENERY_TAB, SCENERY_MAP, "MapDialog_SceneryTabTitle"}};
    for (const auto &kind : KINDS) {
        if (tab != child(self, kind.tab)) continue;
        {
            const GameTextRef found(kind.title);
            const Text title(words_of(found));
            text_shared(in<Block>(child(self, TITLE), ITS_TEXT), title.block);
        }
        tell(0x6b8860, child(self, kind.map), 0u, 0u, last_column, last_row);
        if (kind.map == SCENERY_MAP) of(0x6b8580, child(self, kind.map));
    }
    of(0x6b5770, self + LIST);
    in(self, CHOSEN) = 0, in(self, CHOSEN + 4) = 0;
    of(0x642740, self);
}

// ---- 0x6084f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct TitleText {   // one of the game's texts as a label is given it
    uint32_t room[16];
    const void *found;
    explicit TitleText(const char *name) { found = tell<const void *>(0x4040f0, room, name, (uint32_t)TEXTS, 1u); }
    TitleText(const TitleText &) = delete;
    ~TitleText() { of(0xbd1880, room); }
};
enum : uint32_t { LABEL_LOOKS = 0x210 };
uint8_t *label_of(const char *name) {
    void *const room = memory(0x130);
    if (!room) return nullptr;
    const TitleText text(name);
    return tell<uint8_t *>(0x6ab4e0, room, 0u, 0u, text.found, (uint32_t)LABEL_LOOKS);
}
void __fastcall numbers_listed(uint8_t *self) {   // each group's name, and under it its numbers with theirs
    g_repeats_zzzzzzz++;
    enum : uint32_t { NUMBERS = 0x1305d54, MANY = 0x1305d58, SHOWS_ALL = 0x1103b9c, LIST = 0xe0, ARE_ALL_SHOWN = 0xe4, SIZE = 0x20, CLICKED = 0xe0, EDGES = 0x108, HEADING = 0xff2384bf, NAME_STARTS = 0xb };
    enum : uint32_t { HANGS = 6 };
    const float GROUPS_APART = 10, NUMBERS_APART = 2, NAME_LEFT = 5, NAME_WIDE = 280, NAME_TALLER = 4, NUMBER_LEFT = 295;
    struct Number { uint32_t unknown0; const char *group, *name; uint8_t unknownc[0x31], is_hidden; };
    static_assert(offsetof(Number, is_hidden) == 0x3d);
    struct Group { Group *next, *before; const char *name; } first, last;
    const auto compared = [](const char *one, const char *other) { return ((int32_t(__cdecl *)(const char *, const char *))0xde22df)(one, other); };
    const auto many = [] { return at<int32_t>(MANY); };
    const auto number_at = [](int32_t i) { return at<Number **>(NUMBERS)[i]; };
    const auto is_shown = [](const Number *number) { return !number->is_hidden || at(SHOWS_ALL); };
    const auto list = [self] { return in<uint8_t *>(self, LIST); };
    of(0x6af540, list());
    first = {&last, nullptr, nullptr}, last = {nullptr, &first, nullptr};
    for (int32_t i = 0; i < many(); i++) {
        const char *const name = number_at(i)->group;
        const Group *group = first.next;
        while (group->next && compared(group->name, name)) group = group->next;
        if (group->next || !is_shown(number_at(i))) continue;
        Group *const made = (Group *)memory(sizeof(Group));
        if (made) made->name = name;
        Group *const before = last.before;
        made->next = before->next;
        before->next->before = made;
        made->before = before;
        before->next = made;
    }
    float y = 10;
    const auto hung = [&](uint8_t *window, Exact left, Exact right) {
        const Rect to = {(float)left, y, kept(right), kept(high(window) + y)};
        tell(0x6b1640, window, (uint32_t)HANGS, list(), &to);
    };
    for (const Group *group = first.next; group->next; group = group->next) {
        y = kept((Exact)y - GROUPS_APART);
        uint8_t *const heading = label_of(group->name);
        tell(0x6b0230, heading, 0x13049e4u, 0u);
        tell(0x6ad0b0, heading, (uint32_t)HEADING);
        in<int32_t>(heading, CLICKED) = -1;
        in<float>(heading, EDGES) = in<float>(heading, EDGES + 4) = 5;
        float room[2];
        {
            const float tall = ask<const float *>(heading, SIZE, room)[1], left = in<float>(heading, X0), top = in<float>(heading, Y0);
            put(heading, left, top, wide(list()) + left, (Exact)tall + top);
        }
        y = kept((Exact)y - high(heading));
        hung(heading, 0, wide(heading));
        for (int32_t i = 0; i < many(); i++) {
            const Number *const number = number_at(i);
            if (compared(number->group, group->name) || !is_shown(number)) continue;
            bool is_known;
            {
                const TitleText text(number->name);
                is_known = in((void *)text.found, 8) != 0;
            }
            uint8_t *name;
            if (is_known) name = label_of(number->name);
            else {
                name = (uint8_t *)made_new(0x118, 0x6ab2a0, 0u, 0u, (uint32_t)LABEL_LOOKS);
                tell(0x4d7e70, name, number->name + NAME_STARTS);   // (as it is called in the game's code)
            }
            const float tall = ask<const float *>(name, SIZE, room)[1], left = in<float>(name, X0), top = in<float>(name, Y0);
            put(name, left, top, (Exact)left + NAME_WIDE, (Exact)tall + top + NAME_TALLER);
            y = kept(((Exact)y - NUMBERS_APART) - high(name));
            hung(name, NAME_LEFT, wide(name) + NAME_LEFT);
            const float left_over = kept(wide(self) - NAME_WIDE - 15.0f - 18.0f);
            void *const its = made_new(0x254, 0x607e70, 0u, 0u, number_at(i));
            const Rect to = {NUMBER_LEFT, y, kept((Exact)left_over + NUMBER_LEFT), kept(high(name) + y)};
            tell(0x6b1640, its, (uint32_t)HANGS, list(), &to);
        }
    }
    while (first.next->next) {
        Group *const gone = first.next;
        unlink((Node *)gone);
        destroyed(gone);
    }
    rows_room(list(), kept((Exact)y - 5.0f), 0);
    self[ARE_ALL_SHOWN] = at(SHOWS_ALL) != 0;
}

// ---- 0xc8ba70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <class... A> uint32_t device_told(void *device, uint32_t slot, A... a) { return ((uint32_t(__stdcall *)(void *, A...))in(*(void **)device, slot))(device, a...); }
void __thiscall drawn_in_passes(uint8_t *self, uint8_t *shape, uint8_t *how, uint8_t *view, const float *tints) {   // each pass: what the card is told, when it is not so already
    g_repeats_zzzzzzz++;
    enum : uint32_t { ITS_MODEL = 0x40 };
    enum View : uint32_t { POSE = 0x50, FARTHEST = 0xb8, DEPTH = 0xc8 };
    enum How : uint32_t { OPACITY = 4, MASK = 0x14, SHADE = 0x3c, COLOUR = 0x44 };
    enum Own : uint32_t {
        CARD = 0x24c, STATE_BLENDS = 0x404, STATE_MASK = 0x420, STATE_TESTS = 0x424, IS_ANEW = 0x4e8, EFFECT = 0x4ec, MAY_TEST = 0x6a0, MAY_BLEND = 0x1a00, PASS = 0x1a40, PASS_BEFORE = 0x1a44, NUMBERS = 0x1a70,
        FROM = 0x2080, TO = 0x2084, IS_CHANGED = 0x2088, MODEL = 0x208c, SHADERS = 0x248c, SHADER = 0x2494
    };
    enum Pass : uint32_t { STARTS = 0x14, BLENDS = 0x1e, KIND = 0x18, FIRST = 0x58, END = 0x5c, ITS_NUMBERS = 0x60, TINT = 0x70, TINT_TOO = 0x90, ITS_MASK = 0x170, TESTS = 0x174 };
    enum Calls : uint32_t { BEGINS = 0x14, SET_STATE = 0xe4, SET_NUMBERS = 0x178, SET_SHADER = 0x1ac, SET_COLOURS = 0x1b4 };
    enum State : uint32_t { TEST = 0xe, BLEND = 0x1b, FOG = 0x1c, WRITES = 0xa8 };
    enum : uint32_t { NONE_FROM = 0x60, OWN_NUMBERS = 0x1e, LIGHT = 0x32, COUNTS = 0x10f2f00 };
    struct Passes { void **all; uint16_t many; };
    if (!tell<uint8_t>(0xbe90c0, shape, self)) return;
    if (!in(shape, ITS_MODEL)) of(0xbe9040, shape);
    const uint32_t model = in(shape, ITS_MODEL);
    const Passes &passes = *in<const Passes *>(in<void *>(self, EFFECT), 0xc);
    const auto card = [self](uint32_t slot, auto... a) { device_told(in<void *>(self, CARD), slot, a...); };
    const auto pass = [self] { return in<uint8_t *>(self, PASS); };
    const auto state = [&](uint32_t which, uint32_t kept_at, uint32_t to) {
        if (in(self, kept_at) == to) return;
        card(SET_STATE, which, to);
        in(self, kept_at) = to;
    };
    const auto number = [&pass](uint32_t which) { return (Exact)in<float>(pass(), which); };
    for (uint32_t i = 0; i < passes.many; i++) {
        if (self[IS_ANEW] || passes.many > 1) {
            tell(0xbdcf60, passes.all[i], self, in<void *>(self, EFFECT));
            self[IS_ANEW] = 0;
            self[IS_CHANGED] = 1;
            if (in<uint8_t *>(self, PASS_BEFORE) != pass()) {
                device_told(in<void *>(pass(), STARTS), BEGINS);
                in<uint8_t *>(self, PASS_BEFORE) = pass();
            }
            const int32_t first = in<int32_t>(pass(), FIRST), many = in<int32_t>(pass(), END) - first;
            if (many > 0) {
                memcpy(self + (first + 0x1c5) * 0x10, pass() + (first + 6) * 0x10, many * 0x10);
                const uint32_t from = in(pass(), FIRST) + OWN_NUMBERS, to = in(pass(), END) + OWN_NUMBERS;
                if (in(self, FROM) > from) in(self, FROM) = from;
                if (in(self, TO) < to) in(self, TO) = to;
            }
            if (in<float>(how, OPACITY) < 1.0f) {
                card(SET_STATE, (uint32_t)BLEND, 1u);
                in(self, PASS_BEFORE) = 0;
            }
        }
        const bool tests = in(pass(), TESTS) && in(self, MAY_TEST);
        state(FOG, STATE_BLENDS, pass()[BLENDS] && in(self, MAY_BLEND));
        state(TEST, STATE_TESTS, tests);
        state(WRITES, STATE_MASK, in(pass(), ITS_MASK) & in(how, MASK));
        if (self[IS_CHANGED] || model != in(self, MODEL)) {
            if (!tell<uint8_t>(0xc8abc0, self, model, how, view)) {
                self[IS_CHANGED] = 1;
                in(self, MODEL) = 0;
                return;
            }
            self[IS_CHANGED] = 0;
            in(self, MODEL) = model;
        }
        const uint32_t from = in(self, FROM), to = in(self, TO);
        if (from < to) {
            card(SET_NUMBERS, from, self + NUMBERS + from * 0x10, to - from);
            in(self, FROM) = NONE_FROM, in(self, TO) = 0;
        }
        const uint32_t shader = in<uint32_t *>(self, SHADERS)[in(pass(), KIND)];
        if (in(self, SHADER) != shader) {
            card(SET_SHADER, shader);
            in(self, SHADER) = shader;
        }
        const auto tinted = [&](float *to, uint32_t from, const float *by, uint32_t many) {
            for (uint32_t k = 0; k < many; k++) to[k] = kept(number(from + k * 4) * by[k]);
        };
        const float *const first_tint = tints + 6, *const other_tint = tints + 10;
        float colours[8];
        switch (in(pass(), KIND)) {
        case 1:
            tinted(colours, TINT, first_tint, 4), tinted(colours + 4, TINT_TOO, other_tint, 4);
            card(SET_COLOURS, 0u, colours, 2u);
            break;
        case 2:
            tinted(colours, TINT, first_tint, 4);
            card(SET_COLOURS, 0u, colours, 1u);
            break;
        case 3:
        case 4:
            tinted(colours, TINT_TOO, other_tint, 3);
            colours[3] = in<float>(how, OPACITY);
            card(SET_COLOURS, 0u, colours, 1u);
            break;
        case 5: {
            const float shade = in<float>(how, SHADE), dark = 0 >= shade ? 0 : shade;
            for (uint32_t k = 0; k < 4; k++) colours[k] = 1.0f > dark ? dark : 1.0f;
            card(SET_COLOURS, 0u, colours, 1u);
            break;
        }
        case 6: {   // lit along its own way ahead
            tell(0x435a40, colours, in(how, COLOUR));
            card(SET_COLOURS, 0u, colours, 1u);
            const Matrix &pose = in<Matrix>(view, POSE);
            const Exact aside = pose[2], ahead = pose[10];
            const auto level = [&pose](uint32_t axis) { return ((Exact)pose[12 + axis] + pose[4 + axis]) * 0.0f; };
            const float x = kept((level(0) + ahead * pose[8]) + aside * pose[0]), y = kept((level(1) + aside * pose[1]) + ahead * pose[9]);
            const Exact z = (level(2) + aside * pose[2]) + ahead * pose[10];
            float light[4] = {0, 0, 0};
            if (z > 0.001f) {
                const Exact by = 1.0f / z;
                light[0] = kept(by * x), light[1] = kept(by * y), light[2] = kept(z * by);
            }
            light[3] = kept(-1.0f / (Exact)in<float>(view, FARTHEST) * in<float>(view, DEPTH));
            card(SET_NUMBERS, (uint32_t)LIGHT, light, 1u);
            in(self, FROM) = LIGHT, in(self, TO) = LIGHT + 1;
            break;
        }
        }
        if (at(COUNTS)) tell(0xbe8db0, shape, self);
    }
}

// ---- 0xb9e920 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct PathCount {   // what there is of a path
    uint8_t is_counted, unknown1[3];
    float good, full;
    int32_t squares, guests, others, wet;
    float worth, rises, steep;
    int32_t ones, twos, edges;
};
static_assert(sizeof(PathCount) == 0x34);
struct PathKind { uint32_t kind, many; };
struct PathKinds { PathKind *all; int32_t many; };
struct PathOwn {
    uint8_t is_there, unknown1[3];
    Reference piece;
    PathCount known;
    PathKinds kinds;
    uint8_t unknown5c[0x20];
    PathCount now;
    uint8_t what_now[8];
};
static_assert(offsetof(PathOwn, known) == 0x20 && offsetof(PathOwn, kinds) == 0x54 && offsetof(PathOwn, now) == 0x7c && sizeof(PathOwn) == 0xb8);
void __thiscall paths_looked_over(uint8_t *self, int32_t most_squares, int32_t most_paths) {   // some squares on from where it was; all seen: what each path is worth
    g_repeats_zzzzzzz++;
    enum : uint32_t { TIMES = 0x13d0270, WATERS = 0x133a270, LOOKS = 0x1339fb4, GUESTS = 0x13ceee8, SQUARES_EACH = 0x10f29b8, GUESTS_EACH = 0x10f29bc, WHERE = 0x13d05fc };
    struct PathSquare { int32_t path, kind; uint8_t sides[0x10]; };
    struct Looking { int32_t across, along; PathSquare *squares; uint32_t unknown70; PathOwn *paths; int32_t many; uint32_t unknown7c[10]; int32_t column, row; } &its = *(Looking *)(self + 0x64);
    static_assert(offsetof(Looking, column) == 0xa4 - 0x64);
    enum Of : uint32_t { HEIGHTS = 0x24, LOOK = 0x10 };
    const Timed timed(TIMES);
    uint8_t *const grid = grid_there();
    while (most_paths > 0) {
        if (most_squares <= 0) break;
        most_squares--;
        if (its.row < 0) {
            for (int32_t i = 0; i < its.many; i++) {
                if (!its.paths[i].is_there) continue;
                PathCount &now = its.paths[i].now;
                now.is_counted = 1;
                memset(&now.good, 0, sizeof(PathCount) - offsetof(PathCount, good));
            }
            its.column = its.row = 0;
        }
        PathSquare &square = its.squares[its.row * its.across + its.column];
        if (square.path >= 0 && its.paths[square.path].now.is_counted) {
            PathCount &now = its.paths[square.path].now;
            most_paths--;
            now.squares++;
            struct People {
                uint32_t unknown[0x10c];
                int32_t guests, others;
                People() { of(0xb98cd0, this); }
                People(const People &) = delete;
                ~People() { of(0x4882d0, this); }
            } people;
            tell(0x48c620, looker(), its.column, its.row, &people);
            now.guests += people.guests;
            now.others += people.others;
            uint8_t *const ground = in<uint8_t *>(grid, HEIGHTS);
            const float *const corners = (const float *)(ground + ((uint8_t)its.row * grid[ACROSS] + its.column) * 0x18);
            float lowest = corners[0], highest = corners[0];
            for (uint32_t k = 1; k < 4; k++) {
                if (lowest > corners[k]) lowest = corners[k];
                if (highest < corners[k]) highest = corners[k];
            }
            const Exact rise = (Exact)highest - lowest;
            now.rises = kept(rise + now.rises);
            now.steep = kept(rise * rise + now.steep);
            const uint8_t look = ground[((uint8_t)its.row * grid[ACROSS] + (uint8_t)its.column) * 0x18 + LOOK];
            now.worth = kept((Exact)in<float>(in<void *>(in<uint8_t *>(at<void *>(LOOKS), 0x38), look * 0x1c + 8), 0x38) + now.worth);
            float height;
            uint8_t is_water;
            if (tell(0x93dbf0, one_of(WATERS, 0x178, 0x947720), its.column, its.row, &height, &is_water)) now.wet++;
            bool is_edge = false;
            for (uint32_t k = 0; k < 4 && !is_edge; k++) {
                its.paths[square.path].piece.its<WHERE>();
                is_edge = (square.sides[k] & 0x1c) == 4;
            }
            now.edges += is_edge;
            if (square.kind == 1) now.ones++;
            else if (square.kind == 2) now.twos++;
        }
        if (++its.column < its.across) continue;
        its.column = 0;
        if (++its.row < its.along) continue;
        its.column = its.row = -1;
        struct Counted {
            struct Each { uint32_t *all, many; };
            uint32_t table;
            float *near_to;
            uint32_t unknown8;
            float *full;
            uint32_t unknown10;
            int32_t *guests;
            uint32_t unknown18;
            Each *kinds;
            uint32_t unknown20[6];
            explicit Counted(int32_t paths) { tell(0xb9e690, this, paths); }
            Counted(const Counted &) = delete;
            ~Counted() { of(0xb9e820, this); }
        } counted(its.many);
        static_assert(sizeof(Counted) == 0x38);
        tell(0xb6c2e0, at<void *>(GUESTS), &counted);
        for (int32_t i = 0; i < its.many; i++) {
            PathOwn &path = its.paths[i];
            if (!path.is_there || !path.now.is_counted) continue;
            PathCount &now = path.now;
            const auto at_most = [](float most, float v) { return v > most ? most : v; };
            const float near_to = kept(raised(counted.near_to[i], 0.9f));
            const float enough = at_most(1, kept((Exact)now.squares / ((Exact)counted.guests[i] * at<float>(SQUARES_EACH)))), used = at_most(1, kept((Exact)now.guests / ((Exact)now.squares * at<float>(GUESTS_EACH))));
            now.good = kept(((Exact)used * enough * 0.333f + 1.0f) * near_to);
            now.full = at_most(0.8f, counted.full[i]);
            path.known.is_counted = now.is_counted;
            memcpy(&path.known.good, &now.good, sizeof(PathCount) - offsetof(PathCount, good));
            tell(0xb99440, &path.kinds, path.what_now);
            struct { uint32_t unknown0; uint32_t *all; int32_t many; } kinds;
            of(0x6c3be0, &kinds);
            if (path.kinds.all) {
                freed(path.kinds.all);
                path.kinds.all = nullptr;
            }
            if (kinds.many) path.kinds.all = (PathKind *)room_for_many(kinds.many * sizeof(PathKind));
            path.kinds.many = kinds.many;
            for (int32_t k = 0; k < kinds.many; k++) path.kinds.all[k].kind = kinds.all[k];
            for (int32_t k = 0; k < path.kinds.many; k++) path.kinds.all[k].many = counted.kinds[i].all[k];
            if (kinds.all) freed(kinds.all);
        }
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb5a1e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa2, 0x66, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZ::ThingHeldAt", 0xb5a1e0, first_0xb5a1e0, (&thing_held_at), &g_repeats_zzzzzzz);
static const uint8_t first_0xb51ad0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x35, 0x5f, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZ::AnimalHeldAt", 0xb51ad0, first_0xb51ad0, (&animal_held_at), &g_repeats_zzzzzzz);
static const uint8_t first_0x6b42a0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xcc, 0xeb, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZ::MapTabChosen", 0x6b42a0, first_0x6b42a0, (&map_tab_chosen), &g_repeats_zzzzzzz);
static const uint8_t first_0x6084f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x33, 0x97, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZ::NumbersListed", 0x6084f0, first_0x6084f0, (&numbers_listed), &g_repeats_zzzzzzz);
static const uint8_t first_0xc8ba70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZ::DrawnInPasses", 0xc8ba70, first_0xc8ba70, (&drawn_in_passes), &g_repeats_zzzzzzz);
static const uint8_t first_0xb9e920[] = {0x6a, 0xff, 0x68, 0x86, 0xa8, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZ::PathsLookedOver", 0xb9e920, first_0xb9e920, (&paths_looked_over), &g_repeats_zzzzzzz);
