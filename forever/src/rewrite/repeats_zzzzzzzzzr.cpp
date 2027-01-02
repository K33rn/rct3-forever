// Larger ones on their own: a few of the drawing parts made, a sky drawn, corners read from a model's text, an animal going on over like ground,
// how far a model's movements are (tested by tools/equiv/tests/repeats_zzzzzzzzzr.inc).
#include "exact_math.h"
#include "ground_kinds.h"
#include "made_and_ended.h"
#include "repeats.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzzr;

// ---- 0xcd8a60 ----
// Something in the scene that is drawn by a model, and what may be told to it by name.
struct Named { uint32_t room[5]; };
void told_by_name(void *names, uint32_t name, uint32_t where) {
    enum : uint32_t { MADE = 0xbeca40, ADDED = 0xbecc10, ENDED = 0xbec5e0 };
    Named its;
    void *const made = tell<void *>(MADE, &its, (const void *)name, where);
    tell(ADDED, names, made);
    of(ENDED, &its);
}
uint8_t *__thiscall model_shown_made(uint8_t *self, uint8_t *names, const void *other, uint8_t *model, uint8_t has_values) {
    g_repeats_zzzzzzzzzr++;
    enum At : uint32_t { HAS = 8, PARTS = 0x30, TURNS = 0x34, MOVES = 0x3c, SHOWS = 0x44, OTHER = 0x4c, LAST_PART = 0x58, POSE = 0x60, DRAWS = 0xb0, KEPT = 0xe0, KEPT_TOO = 0xe4, IS_SHOWN = 0xe8, MODEL = 0xec, IS_MOVED = 0xf0,
                         SIZE = 0xf4, HAS_VALUES = 0xf8, FREE = 0xfc, VALUES = 0x10c, VALUES_MANY = 0x110, IS_SEE_THROUGH = 0x114, LAST = 0x118 };
    enum : uint32_t { BASE = 0xc2c730, UPRIGHT = 0xbedac0, FAR_OFF = 0x7f7fffff, THE_NAMES = 0x1400340, ITS_SHAPES = 0x10, SHAPES_MANY = 0x30, SHAPES = 0x34, LETTERS = 8, FINDS = 0xbd0960 };
    of(BASE, self);
    {
        uint32_t rows[3][4] = {{ONE, 0, 0, FAR_OFF}, {0, ONE, 0, FAR_OFF}, {0, 0, ONE, FAR_OFF}};
        tell(UPRIGHT, rows[0], rows[2], rows[1]);
        uint32_t *const pose = &in(self, POSE);
        for (uint32_t i = 0; i < 3; i++) pose[i] = 0;
        for (uint32_t r = 0; r < 3; r++) {
            for (uint32_t i = 0; i < 3; i++) pose[4 + r * 4 + i] = rows[r][i];
            pose[7 + r * 4] = FAR_OFF;
        }
        pose[16] = 0;
    }
    tell(0xcd2b30, self + OTHER, other);
    in(self, 0) = 0xfc3584, in(self, PARTS) = 0xfc357c, in(self, TURNS) = 0xfc3578, in(self, MOVES) = 0xfc3574, in(self, SHOWS) = 0xfc3570, in(self, OTHER) = 0xfc3568, in(self, LAST_PART) = 0xfc3564;
    of(0xc2b840, self + DRAWS);
    in(self, KEPT) = in(self, KEPT_TOO) = 0;
    in<void *>(self, MODEL) = model;
    self[IS_SHOWN] = 1, self[IS_MOVED] = 0, in(self, SIZE) = ONE, self[HAS_VALUES] = has_values;
    for (uint32_t i = 0; i < 6; i++) (&in(self, FREE))[i] = 0;
    self[IS_SEE_THROUGH] = 0;
    of(0xbf6330, self + LAST);

    const bool is_for_all = !names;
    if (is_for_all) names = at<uint8_t *>(THE_NAMES);
    if (!names[4]) {
        told_by_name(names, 0x13e48f8, POSE - PARTS);
        told_by_name(names, 0x13e490c, MOVES - PARTS);
        told_by_name(names, 0x141dcb8, SHOWS - PARTS);
        told_by_name(names, 0x13e492c, TURNS - PARTS);
        told_by_name(names, 0x1400128, OTHER - PARTS);
        told_by_name(names, 0x141dcc8, LAST_PART - PARTS);
    }
    if (is_for_all) at<uint8_t *>(THE_NAMES)[4] = 1;

    const auto its_model = [self] { return in<uint8_t *>(in<uint8_t *>(self, MODEL), ITS_SHAPES); };
    for (uint32_t i = 0; i < 3; i++) (&in(self, FREE))[i] = 0;
    if (!in(self, MODEL)) return self;
    if (!in(self, HAS)) {
        tell(0xc2e9c0, self, in(self, MODEL));
        tell(0xc2bac0, self + DRAWS, self);
    }
    if (self[HAS_VALUES]) {
        const uint32_t many = in(its_model(), SHAPES_MANY);
        in(self, VALUES_MANY) = many;
        in<void *>(self, VALUES) = room_for_many(many * 4);
        for (int32_t i = 0; i < in<int32_t>(self, VALUES_MANY); i++) in<uint32_t *>(self, VALUES)[i] = 0;
    }
    uint8_t *const shapes = its_model();
    for (int32_t i = 0; i < in<int32_t>(shapes, SHAPES_MANY); i++) {   // (some kinds of look are seen through)
        Text looks;
        tell(0xbcfef0, &looks, in<uint8_t **>(shapes, SHAPES)[i * 2] + LETTERS);
        const auto has = [&looks](uint32_t what) { return tell<int32_t>(FINDS, &looks, words(what), 0u) != -1; };
        if (!has(0xfc32c4) && (has(0xf2cef4) || has(0xfc32bc))) self[IS_SEE_THROUGH] = 1;
    }
    return self;
}

// ---- 0xc96960 ----
// The drawing of everything by a card with shaders: made with all it keeps.
void *room_cleared(uint32_t bytes) {
    void *const room = room_for_many(bytes);
    memset(room, 0, bytes);
    return room;
}
uint8_t *__thiscall shader_drawing_made(uint8_t *self, void *how, void *device, void *third, void *fourth) {
    g_repeats_zzzzzzzzzr++;
    enum At : uint32_t { TABLE_TWO = 0x210, SLOTS = 0x318, VERSION = 0x31c, LOOKS = 0x448, SHADERS = 0x44c, FOG = 0x478, BONES = 0x498, BONES_LEAST = 0x49c, LIGHTS = 0x4ec, FIRST_STATE = 0x6f8, NAMES = 0x1810, AT_ONCE = 0x1cd8,
                         WHICH = 0x1ce2, THEIRS = 0x1ce6, THEIRS_AT = 0x1ce8, NAMED = 0x1cf2, WHICH_TOO = 0x1cf6, TOO_MANY = 0x1cfa, TOO_AT = 0x1cfc, VALUES = 0x1d00, VALUES_TOO = 0x1f00, KEPT = 0x218c, KEPT_TOO = 0x2190,
                         CORNERS_MANY = 0x2194, CORNERS = 0x2198, DOTS_MANY = 0x219c, DOTS = 0x21a0, MAKER = 0x21a4, OWN_LIGHTS = 0x21a8 };
    enum Version : uint32_t { SECOND = 0x200, THIRD = 0x300 };
    tell(0xc07350, self, how, device, third, fourth);
    in(self, 0) = 0xfbf138, in(self, TABLE_TWO) = 0xfbf12c;
    of(0xc96450, self + NAMES);
    in(self, KEPT) = in(self, KEPT_TOO) = 0;
    tell(0xc09090, in<void *>(self, FOG), 10.0f, 10.0f, 0.1f, 0.1f);
    static const uint32_t FIRST[] = {0xff000000, 0, ONE, 3, ONE, 0, 0xf, 1, 0, 1, 1, 1, 8, 0, ~0u, ~0u, 0, 0, 0, 1};   // (the card's states to begin with)
    for (uint32_t i = 0; i < sizeof FIRST / 4; i++)
        if (i != 1 && i != 17 && i != 18) in(self, FIRST_STATE + i * 4) = FIRST[i];
    const uint32_t version = in<uint16_t>(self, VERSION);
    in(self, DOTS_MANY) = version < SECOND ? 8 : version < THIRD ? 0x20 : 0xe0;
    in(self, CORNERS_MANY) = in(self, SLOTS);
    in<void *>(self, DOTS) = room_for_many(in(self, DOTS_MANY) * 16);
    in<void *>(self, CORNERS) = room_for_many(in(self, CORNERS_MANY) * 16);
    memset(in<void *>(self, DOTS), 0, in(self, DOTS_MANY) * 16);
    memset(in<void *>(self, CORNERS), 0, in(self, CORNERS_MANY) * 16);
    in<void *>(self, MAKER) = made_new(0x38, 0xcb2ba0, device);
    in<void *>(self, SHADERS) = made_new(0xcc, 0xc4f590);
    in<void *>(self, LOOKS) = made_new(0x58, 0xbe2030, self);
    const auto shaders = [self] { return in<void *>(self, SHADERS); };
    const auto told = [device](uint32_t asks) { return ((void *(__stdcall *)(void *))asks)(device); };
    const uint32_t dots = of<uint32_t>(0xc47160, told(0xcf6a04));
    in(shaders(), 0xc4) = dots;
    const uint32_t corners = of<uint32_t>(0xc47120, told(0xcf6954));
    in(shaders(), 0xc8) = corners;
    tell(0xc4f0c0, shaders(), in(self, MAKER));
    of(0xc061d0, self);

    in<uint16_t>(self, TOO_MANY) = 4;
    in<void *>(self, TOO_AT) = self + VALUES_TOO;
    in<uint16_t>(self, WHICH_TOO) = tell<uint16_t>(0xc907d0, self + VALUES_TOO, shaders());
    {
        const char *const name = words(0xf34b20);
        const uint32_t kind = 3, parts = 10, none = 0;
        in<uint16_t>(self, NAMED) = tell<uint16_t>(0xc4e040, shaders(), &name, &kind, &parts, &none, 1u);
    }
    in<uint16_t>(self, THEIRS) = 0x14;
    in<void *>(self, THEIRS_AT) = self + VALUES;
    in<uint16_t>(self, WHICH) = tell<uint16_t>(0xc90590, shaders(), shaders());
    in<uint16_t>(self, AT_ONCE) = 0;
    in(self, BONES_LEAST) = 8;
    const int32_t sets = in(self, CORNERS_MANY) / 6;
    in(self, BONES) = sets < 0x40 ? sets : 0x40;
    {
        const Text plain(made_by(0xbcfb10, words(0xfa6120)));
        const uint32_t as = at(0x13d0e34);
        void *const look = tell<void *>(0xbdf180, at<void *>(0x13d0e04), &plain);
        tell(0xc05080, self, look, as);
    }
    const auto lights = [self] { return in<uint32_t *>(self, LIGHTS); };
    uint32_t *const own = (uint32_t *)room_for_many(*lights() + 0x10);
    in<void *>(self, OWN_LIGHTS) = own;
    const uint32_t *const from = lights();
    memcpy(own, from, *from + 0x10);
    own[2] = (uint32_t)(uintptr_t)(own + 4);
    uint32_t *const its = in<uint32_t *>(self, OWN_LIGHTS);
    tell(0xbdce30, **(void ***)(uintptr_t)its[3], self, its);
    tell(0xc93570, self, 0u);
    return self;
}

// ---- 0x9e6d60 ----
// The sky drawn round who looks: as light as the hour is, its clouds moved on, and at night the stars and the moon.
struct Value { uint8_t which, part; };
void value_told(uint32_t where, const void *to) {
    enum : uint32_t { SHADERS = 0x1103c58, TOLD = 0x4377e0, LIGHT = 0x1c };
    tell(TOLD, in<void *>(at<void *>(SHADERS), where), (uint32_t)LIGHT, to);
}
void coloured_all(float light) {
    const float colour[] = {light, light, light, 1};
    tell(0x9fbb70, called<void *>(0x425920), colour);
}
template <class... As> void *look_picked(uint32_t pick, void *room, As... as) { return tell<void *>(pick, room, as...); }
void __thiscall sky_drawn(uint8_t *self, void *scene, float dark, float much, uint8_t *hour) {
    g_repeats_zzzzzzzzzr++;
    enum At : uint32_t { DOME = 0x98, STARS = 0xb4, MOON = 0xd0, LOOK = 0xec, SHOWN = 0x100, STARS_SHOWN = 0x10c, MOON_SHOWN = 0x128, POSE = 0x3a0, IS_UNDER = 0x408, DARK_ENOUGH = 0x434, DARK_TIMES = 0x438, DARK_PLUS = 0x43c };
    enum : uint32_t { IS_DRAWN = 0x10edb40, IS_STILL = 0x10edb30, ALWAYS_MOVES = 0x10edb38, SCREEN = 0x13d0db8, KEYS = 0x440fd0, IS_DOWN = 0x43ffb0, UP = 0x2f, DOWN = 0x30, ALL_OF = 0x10f2fa0, CARD = 0x12f018c, HAS_SHADERS = 0x1106dc1,
                      HOUR_LIGHT = 0x74, STATE = 0xa4, LOOKS = 0xb0, DEPTH = 9, NO_DEPTH = 7, ALL_DEPTH = 0xf, TURNED = 0xc208c0, POSED = 0xceff50, DRAWN = 0xcf0c00 };
    if (!at(IS_DRAWN)) return;
    void *const screen = at<void *>(SCREEN);
    const float light = kept((Exact)in<float>(hour, HOUR_LIGHT) - 0.5f);
    float part = kept((Exact)much * 0.5f);
    Matrix moved = UNMOVED;
    float &along = moved[8];
    const auto is_down = [](uint32_t key) { return tell<uint8_t>(IS_DOWN, called<void *>(KEYS), key); };
    if (self[IS_UNDER]) {
        along = -0.5f;
        part = kept((Exact)part * 0.5f);
    } else along = at(IS_STILL) || is_down(UP) || is_down(DOWN) ? light : 0.1f;
    value_told(0x328, &moved);
    coloured_all(part);
    ask(screen, STATE, (uint32_t)DEPTH, (uint32_t)NO_DEPTH);
    const auto posed = [self](uint32_t which, uint32_t first) { return tell<void *>(0xcec560, called<void *>(0xcec500), in(self, which), first, (uint32_t)ALL_OF); };
    void *const dome = posed(DOME, 0);
    Matrix turned = in<Matrix>(self, POSE);
    tell(TURNED, &turned, 1.57079637f);
    {
        const bool is_moving = at<uint8_t>(HAS_SHADERS) && (!in<uint8_t>(in<void *>(at<void *>(CARD), 0x24), 0xc) || at(ALWAYS_MOVES));
        void *const look = in<void *>(self, LOOK);
        const uint32_t *const *const pictures = in<uint16_t>(look, 0x30) ? *in<const uint32_t *const *const *>(look, 0x34) : nullptr;
        const uint32_t picture = **pictures;
        const uint32_t yes = 1, no = 0;
        uint32_t room[16];
        const uint8_t none = 0, *const n = &none;
        void *const picked = is_moving ? look_picked(0x85b290, room, &picture, &yes, n, n, n, n, n, n, n, n, n, n, n, n, n, n) : look_picked(0x9e6500, room, &picture, &yes, &no, n, n, n, n, n, n, n, n, n, n, n, n, n);
        ask(screen, LOOKS, in(self, SHOWN), picked);
    }
    tell(POSED, dome, &turned, 0u);
    if (dark < in<float>(self, DARK_ENOUGH)) {
        coloured_all(kept(((Exact)dark * in<float>(self, DARK_TIMES) + in<float>(self, DARK_PLUS)) * 0.3f));
        value_told(0x310, (const void *)ALL_OF);
        tell(DRAWN, posed(STARS, 1), scene, 0u, in(self, STARS_SHOWN), 0u, 1.0f);
        tell(DRAWN, posed(MOON, 0), scene, 0u, in(self, MOON_SHOWN), 0u, 1.0f);
    }
    ask(screen, STATE, (uint32_t)DEPTH, (uint32_t)ALL_DEPTH);
}

// ---- 0x446b80 ----
// Keys and what they do, read from a text: each in a part of its own, in a fixed order, words apart.
struct KeyRead {
    uint16_t from, until, step, with;
    uint32_t place[4];
    int32_t does, how_much;
};
static_assert(sizeof(KeyRead) == 0x20);
struct KeysRead {
    KeyRead *all;
    int32_t room, many;
};
struct WordsRead {
    void *from;
    uint32_t rest[0x403];
    WordsRead(const char *path) { tell(0x446530, this, path); }
    ~WordsRead() {
        of(0xbe5360, from);
        if (void *const its = from) {
            of(0xbe4f30, its);
            destroyed(its);
        }
    }
};
int32_t letters_read(const char *from, uint32_t as, void *one) { return ((int32_t(__cdecl *)(const char *, const char *, void *))0xddd661)(from, words(as), one); }
int32_t letters_read(const char *from, uint32_t as, void *one, void *two) { return ((int32_t(__cdecl *)(const char *, const char *, void *, void *))0xddd661)(from, words(as), one, two); }
KeysRead *__thiscall keys_read(KeysRead *self, const char *path, int32_t many_names, const char *const *names) {
    g_repeats_zzzzzzzzzr++;
    enum State { NEXT, FROM, UNTIL, STEP, PLACE, PLACE_TOO, DOES, HOW_MUCH };
    enum : uint32_t { HAS_FILE = 0x438a70, READ = 0x4467d0, LONGER = 0x446710, MOST = 0x3ff, MORE = 0x20, IS_SAME = 0xcd4880, FOUR = 0xf28fc0, TWO_EIGHTS = 0xf28fb8, NUMBER = 0xf28e5c, WITH = 0xf28fe4 };
    self->all = nullptr, self->room = 0, self->many = 0;
    if (!of<uint8_t>(HAS_FILE, path)) return self;
    WordsRead read(path);
    char word[MOST + 1];
    uint32_t unknown, comparer;
    int32_t state = NEXT;
    KeyRead its;
    memset(&its, 0xff, sizeof its);
    uint32_t number = 0, high = 0, low = 0;
    const auto next = [&] { return tell<int32_t>(READ, &read, word, (uint32_t)MOST, &unknown); };
    const auto is_word = [&](const char *as) { return tell<int32_t>(IS_SAME, &comparer, word, as) == 0; };
    const auto is_named = [](const char *one, uint32_t as) { return ((int32_t(__cdecl *)(const char *, const char *))0xde22df)(one, words(as)) == 0; };
    const auto cut = [](char *from) { return ((char *(__cdecl *)(char *, int32_t))0xddd6b0)(from, ':'); };
    const auto begun = [&](uint32_t kept_parts, State then) {   // (nothing but its first parts as they were)
        if (state != NEXT) return;
        const KeyRead was = its;
        memset(&its, 0xff, sizeof its);
        if (kept_parts >= 1) its.from = was.from;
        if (kept_parts >= 3) its.until = was.until, its.step = was.step;
        state = then;
    };
    const auto four = [&](int32_t length, uint16_t &to) {
        if (length != 4) return;
        letters_read(word, FOUR, &number);
        to = (uint16_t)number;
    };
    const auto eights = [&](int32_t length, uint32_t *to) {
        if (length != 0x10) return;
        letters_read(word, TWO_EIGHTS, &high, &low);
        to[0] = low, to[1] = high;
    };
    for (int32_t length = next(); length; length = next()) {
        word[length] = 0;
        if (is_word(words(0xf29000))) begun(0, FROM);
        else if (is_word(words(0xf28ff4))) begun(1, UNTIL);
        else if (is_word(words(0xf28fe8))) begun(3, PLACE);
        else if (!((int32_t(__cdecl *)(const char *, const char *, uint32_t))0xdf49cd)(word, words(WITH), 3)) {
            if (state != NEXT) continue;
            if (char *part = cut(word)) {
                its.with = 0;
                *part = 0;
                while (part) {
                    part++;
                    char *const after = cut(part);
                    if (after) *after = 0;
                    its.with |= is_named(part, 0xf28fdc) ? 1 : is_named(part, 0xf28fd4) ? 2 : is_named(part, 0xf28fcc) ? 8 : is_named(part, 0xf28fc4) ? 0x10 : 0;
                    part = after;
                }
            } else its.with = 0xffff;
            its.does = its.how_much = -1;
            state = DOES;
        } else switch (state) {
        case FROM: four(length, its.from), state = NEXT; break;
        case UNTIL: four(length, its.until), state = STEP; break;
        case STEP: four(length, its.step), state = NEXT; break;
        case PLACE: eights(length, its.place), state = PLACE_TOO; break;
        case PLACE_TOO: eights(length, its.place + 2), state = NEXT; break;
        case DOES:
            for (int32_t i = 0; i < many_names; i++)
                if (is_word(names[i])) {
                    its.does = i;
                    break;
                }
            state = HOW_MUCH;
            break;
        case HOW_MUCH:
            letters_read(word, NUMBER, &its.how_much);
            if (self->many >= self->room) tell(LONGER, self, self->many + MORE);
            self->all[self->many++] = its;
            state = NEXT;
            break;
        }
    }
    return self;
}

// ---- 0xb60f50 ----
// Something that walks goes on ahead, as far as the ground there is of the kind it stands on; whether it took any steps.
uint32_t __thiscall walked_on(uint8_t *self, float time, uint8_t *its) {
    g_repeats_zzzzzzzzzr++;
    enum At : uint32_t { SINCE = 0x40, SINCE_TOO = 0x44, DOES = 0x60 };
    enum Its : uint32_t { STEPS = 0x40, POSE = 0x50, AHEAD = 0x70, WHERE = 0x80, KIND = 0xe4 };
    enum : uint32_t { STEPS_TAKEN = 0xb84800, STEPPED = 0xb83aa0, IS_INSIDE = 0x493930, MOVES = 4, SPEEDS = 0x14, GOES_BACK = 0x10 };
    in<float>(self, SINCE_TOO) = kept((Exact)time + in<float>(self, SINCE_TOO));
    in<float>(self, SINCE) = kept((Exact)time + in<float>(self, SINCE));
    const int32_t steps = tell<int32_t>(STEPS_TAKEN, its + STEPS, in(self, DOES), time);
    const auto of_kind = [self, its](uint32_t which) { return in<const uint32_t *>(in<void *>(in<void *>(its, KIND), MOVES), which)[in(self, DOES)]; };
    const Place was = in<Place>(its, WHERE);
    uint8_t *const grid = grid_known();
    const auto is_inside = [grid](const Place &there) {
        const float flat[] = {there.x, there.z};
        return tell<uint8_t>(IS_INSIDE, grid, flat);
    };
    if (is_inside(was)) {
        const int32_t kind = ground_kind(square_at(grid, was.x, was.z));
        const uint32_t as = of_kind(SPEEDS);
        float speed;
        memcpy(&speed, &as, sizeof speed);
        const Place &way = in<Place>(its, AHEAD);
        const float across = kept((Exact)way.x * speed), along = kept((Exact)way.z * speed), moved = kept((Exact)across * time);
        const Place now = {kept((Exact)moved + was.x), kept((Exact)way.y * speed * time + was.y), kept((Exact)along * time + was.z)};
        if (is_inside(now) && ground_kind(square_at(grid, now.x, now.z)) == kind) {
            Matrix &pose = in<Matrix>(its, POSE);
            pose[3] = pose[7] = pose[11] = 0, pose[15] = 1;
            in<Place>(its, WHERE) = now;
        }
    }
    if (steps <= 0) return 0;
    tell(STEPPED, its + STEPS, in(self, DOES), of_kind(GOES_BACK));
    return 1;
}

// ---- 0x864a40 ----
// One of a model's movements goes on: begun again when it goes round, told when it is over, and what it is heard by with it.
struct Movement { int32_t which; float at, lasts; uint8_t goes_round, is_on; };
void __thiscall movement_goes_on(uint8_t *self, Movement *its, float time) {
    g_repeats_zzzzzzzzzr++;
    enum At : uint32_t { KIND = 0xc, PARTS = 0x18, TOLD = 0xfc };
    enum Told : uint32_t { GOES_ROUND = 4, IS_OVER = 8 };
    enum : uint32_t { NAME_OF = 0xbdb590, WRITTEN = 0xddcdb5, WARNS = 0x468450, NEGATIVE_TIME = 0xf310a0, WARNING = 0xf781bc, PARTS_MANY = 0x14, PARTS_KINDS = 0x18, IS_DRAWN = 2, IS_MOVED = 3, MOVED = 0x40d010, MOVING = 0x10ffa14 };
    if (its->which == -1) return;
    const float was = its->at;
    its->at = kept((Exact)time + was);
    const auto told = [&](Told what) {
        if (void *const who = in<void *>(self, TOLD)) ask(who, what, self, its->which);
    };
    if (!its->is_on) {
        if (was < its->lasts && its->at >= its->lasts) told(IS_OVER);
    }
    if (!its->is_on || !its->goes_round || !(its->at >= its->lasts)) return;
    if (its->lasts < 0) {
        char message[0x400];
        {
            Text name;
            ((void(__fastcall *)(Text *, void *))NAME_OF)(&name, in<void *>(self, KIND));
            ((int32_t(__cdecl *)(char *, const char *, ...))WRITTEN)(message, words(NEGATIVE_TIME), letters_of(name.block));
        }
        const Text title(wide_text(words(WARNING))), says(wide_text(message));
        ((void(__fastcall *)(const Text *, const Text *))WARNS)(&says, &title);
    } else if (its->lasts < 1.17549435e-38f) its->at = 0;
    else {
        const float times = kept((Exact)its->at / its->lasts);
        its->at = kept(its->at - (Exact)kept(below(times)) * its->lasts);
    }
    const auto kind = [self] { return in<uint8_t *>(self, KIND); };
    for (int32_t i = 0; i < in<int32_t>(kind(), PARTS_MANY); i++) {
        const int32_t part = in<int32_t>(self, PARTS + i * 4);
        if (part == -1) continue;
        const uint32_t does = *in<uint32_t **>(kind(), PARTS_KINDS)[i];
        if (does == IS_DRAWN) __debugbreak();
        else if (does == IS_MOVED) ((float(__thiscall *)(void *, int32_t, int32_t, float))MOVED)(at<void *>(MOVING), part, its->which, kept((Exact)its->at - time));
    }
    told(GOES_ROUND);
}

// ---- 0xbf68e0 ----
// A movement of something drawn, as it is set going: all it follows made ready, and itself put with the others.
struct Follows {   // (a speed or a weight of it, in the list of all that it keeps)
    uint32_t table;
    uint8_t *owner;
    Follows **next, **before;   // (of the links in the list)
    Follows *its;
    uint8_t is_going, is_set;
    float now;
};
static_assert(sizeof(Follows) == 0x1c);
struct Listed { uint32_t *first, unknown[2], end; Listed *its; uint32_t many; };
void begun_list(Listed &list) { list.first = &list.end, list.unknown[0] = list.unknown[1] = 0, list.end = 0, list.its = &list, list.many = 0; }
uint8_t *__thiscall movement_made(uint8_t *self, void **keeps, uint8_t *mover, uint8_t *its) {
    g_repeats_zzzzzzzzzr++;
    enum At : uint32_t { MOVER = 4, WHOSE = 8, POSED = 0xc, ITS = 0x10, TRACKS_MANY = 0x14, TRACKS = 0x18, LIST = 0x1c, LIST_TOO = 0x34, LIST_ITS = 0x44, GROUPS = 0x4c, MARKS = 0x94, FIRST = 0x98, GROUP = 0x9c, LEAST = 0xa0, WEIGHT = 0xa4,
                         SPEED = 0xc0, TIMES = 0xdc, LASTS = 0xe0, LASTS_TOO = 0xe4, IS_ON = 0xec, IS_ALL = 0xed, SINCE = 0xf0, IS_OVER = 0xf4, SELF = 0x108, SPEED_THEN = 0x10c, LAST = 0x110 };
    enum : uint32_t { POSED_ID = 0x13e4904, IS_WRONG = 0xbec8a0, WRONG_TEXT = 0xfa58ec, WRONG_LINE = 0x1bd, FOLLOWS = 0xfa58e8, TIME_OF = 0xc5a8f0, MANY_MARKS = 0xc, MANY = 0x1c, IS_HELD = 0x18, CHANGED = 0xbf5280 };
    in<void *>(self, MOVER) = mover;
    in(self, 0) = 0xfa5908;
    in<void *>(self, WHOSE) = keeps[1];
    void *posed = nullptr;
    if (keeps[1]) {
        posed = find_interface((uint8_t *)&keeps[1] - 0xc, (const int32_t *)POSED_ID);
        if (!posed) ((void(__fastcall *)(const char *, uint32_t))IS_WRONG)(words(WRONG_TEXT), WRONG_LINE);
    }
    in<void *>(self, POSED) = posed;
    in<void *>(self, ITS) = its;
    const uint32_t many = its[2] * 3 + its[1];
    in(self, TRACKS_MANY) = many;
    in<void *>(self, TRACKS) = many ? room_for_many(many * 4) : nullptr;
    begun_list(in<Listed>(self, LIST));
    begun_list(in<Listed>(self, LIST_TOO));
    for (uint32_t i = 0; i < 18; i++) (&in(self, GROUPS))[i] = 0;
    in<void *>(self, MARKS) = room_for_many(in(its, MANY_MARKS) * 4);
    in(self, GROUP) = its[3];
    in(self, LEAST) = 0x800000;
    const auto follows = [self](uint32_t which) {
        Follows &made = in<Follows>(self, which);
        made.owner = self, made.table = FOLLOWS, made.its = &made, made.is_going = made.is_set = 0, made.now = 1;
        Follows **const link = (Follows **)&made.next, ***const list = in<Follows ***>(self, LIST_ITS);
        *(Follows ***)link = *list;
        ((Follows ***)*list)[1] = link;
        ((Follows ****)link)[1] = list;
        *list = link;
        return &made;
    };
    Follows *const weight = follows(WEIGHT), *const speed = follows(SPEED);
    in(self, TIMES) = ONE;
    in<float>(self, LASTS) = of<float>(TIME_OF, its + 4);
    in<float>(self, LASTS_TOO) = of<float>(TIME_OF, its + 4);
    self[IS_ON] = self[IS_ALL] = 1;
    in(self, SINCE) = 0;
    self[IS_OVER] = self[IS_OVER + 1] = self[IS_OVER + 2] = 0;
    in<void *>(self, SELF) = self;
    in(self, SPEED_THEN) = ONE;
    in(self, LAST) = in(self, LAST + 4) = 0;
    memset(in<void *>(self, TRACKS), 0, in(self, TRACKS_MANY) * 4);
    tell(0xbf64e0, mover, self);
    in(in<void *>(self, MOVER), MANY)++;
    keeps[0] = self;
    uint32_t *const first = ((uint32_t *(__fastcall *)(void **, void *))0x401030)(keeps, in<void *>(self, ITS));
    in<void *>(self, FIRST) = first;
    if (first) *first = 0;
    of(0xbf52f0, self);
    if (in<int32_t>(mover, IS_HELD) <= 0) of(0xbf4b60, self);
    const auto set = [](Follows *which, float to) {
        if (which->now == to) return;
        which->now = to;
        of(CHANGED, which->owner);
    };
    set(weight, in<float>(self, LEAST));
    set(speed, 1);
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xcd8a60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe0, 0x6e, 0xea, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZR::ModelShownMade", 0xcd8a60, first_0xcd8a60, (&model_shown_made), &g_repeats_zzzzzzzzzr);
static const uint8_t first_0xc96960[] = {0x6a, 0xff, 0x68, 0xaa, 0x44, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZR::ShaderDrawingMade", 0xc96960, first_0xc96960, (&shader_drawing_made), &g_repeats_zzzzzzzzzr);
static const uint8_t first_0x9e6d60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0xa1, 0x40};
REWRITE("RepeatsZZZZZZZZZR::SkyDrawn", 0x9e6d60, first_0x9e6d60, (&sky_drawn), &g_repeats_zzzzzzzzzr);
static const uint8_t first_0x446b80[] = {0x6a, 0xff, 0x68, 0xb6, 0x9d, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZR::KeysRead", 0x446b80, first_0x446b80, (&keys_read), &g_repeats_zzzzzzzzzr);
static const uint8_t first_0xb60f50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0xd9, 0x45};
REWRITE("RepeatsZZZZZZZZZR::WalkedOn", 0xb60f50, first_0xb60f50, (&walked_on), &g_repeats_zzzzzzzzzr);
static const uint8_t first_0x864a40[] = {0x6a, 0xff, 0x68, 0x0d, 0x1b, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZR::MovementGoesOn", 0x864a40, first_0x864a40, (&movement_goes_on), &g_repeats_zzzzzzzzzr);
static const uint8_t first_0xbf68e0[] = {0x6a, 0xff, 0x68, 0xbc, 0xe6, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZR::MovementMade", 0xbf68e0, first_0xbf68e0, (&movement_made), &g_repeats_zzzzzzzzzr);
