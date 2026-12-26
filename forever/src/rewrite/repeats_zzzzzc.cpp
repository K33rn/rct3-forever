// More of the same kind: a sound's steps from state to state, effects made ready, a pool's next model placed, what holds references ended, sprites
// drawn of each texture, a shader's names and sizes, who may ride together, a film opened, a piece built into its place, a picture drawn as layers,
// a mesh made from another, a challenge's end told.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzc;

struct Listed { Listed *next, *prev; void *its; };
template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
const uint32_t ONE = 0x3f800000, DEVICE = 0x13d0db8, NO_EFFECTS = 0x13d0e34;   // (one as a float)
struct Matrix {
    uint32_t cells[16];
    explicit Matrix(uint32_t scale = ONE) : cells() { scaled(scale), cells[15] = ONE; }
    void scaled(uint32_t by) { cells[0] = cells[5] = cells[10] = by; }
};
void *array_made(uint32_t many, uint32_t size, uint32_t maker, uint32_t ender) {   // (it begins with how many there are)
    uint32_t *const start = (uint32_t *)room_for_many(many * size + 4);
    if (!start) return nullptr;
    *start = many;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(start + 1, size, many, maker, ender);
    return start + 1;
}
void refers_to(uint8_t *reference, void *thing) {   // (through one of its own, let go at once)
    uint32_t between[5];
    in_place::reference_to(between, thing);
    refers_as(reference, (uint8_t *)between);
    reference_ended(between);
}
// buffers of what is drawn, counted
void released(void *buffer) {
    if (!--in<uint16_t>(buffer, 4)) ask(buffer, 0, 1u);
}

// ---- 0xc52570 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sound_goes_on(uint32_t which) {   // one of those that play, or the one apart, from state to state until there is nothing left to do
    g_repeats_zzzzzc++;
    enum : uint32_t { BUSY = 0x13e6c38, CALLS = 0x13e6c58, IS_OVER = 0x13e6ca8, APART = 0x13e6c98, ALL = 0x13e6bb8, IS_HURRIED = 0x13e6c60, LAST_TIME = 0x13e6c5c, CLOCK = 0x13d2ebc, WATCHED = 0x13e6c50 };
    enum : uint32_t { NOTHING_SAID = 0x10f3204, SAID_TO = 0x10f32d4, SAID_BY = 0x10f32d8, SAID_NEXT = 0x10f32dc, SAID_MOST = 0x10f32d0 };
    enum : uint32_t { FLAGS = 0x10, STATE = 0x14, LISTENERS = 0x2c, OWNER = 0x34, NOW = 0x4c, ID = 0x88, IS_WAITED_FOR = 0xb4, BY = 0xc0, MORE = 0xe4 };
    enum Flag : uint32_t {
        STOPS = 1 << 1, IS_SURE = 1 << 2, DONE = 1 << 4, HELD = 1 << 5, STOPPED = 1 << 6, FRESH = 1 << 9, SAYS = 1 << 10, TO_START = 1 << 14, TO_REST = 1 << 15, TO_GO_ON = 1 << 16, TO_END = 1 << 17, TO_LOAD = 1 << 18, TO_SEEK = 1 << 19,
        IS_SLOW = 1 << 20, AGAIN = 1 << 30
    };
    enum State : uint32_t { NONE, STARTING = 2, RESTING = 3, GOING_ON = 4, WAITING = 5, LOADING = 6, SEEKING = 7, ENDED = 10 };
    which &= 0xff;
    const uint32_t mine = 1u << (which & 31);
    at<uint32_t>(CALLS)++;
    if (at<uint32_t>(BUSY) & mine) return;
    at<uint32_t>(BUSY) |= mine;
    if (at<uint8_t>(IS_OVER)) return;
    uint8_t *const sound = which == 0xff ? at<uint8_t *>(APART) : at<uint8_t *>(ALL + which * 4);
    uint32_t &flags = in(sound, FLAGS), &state = in(sound, STATE);
    const auto turned_to = [&](uint32_t flag, uint32_t next) {
        flags &= ~flag;
        if (!(flags & STOPS)) state = next;
    };
    const auto waits = [&] { if (!(flags & STOPS)) state = WAITING; };
    for (;;) {
        if (flags & TO_END && (flags & STOPS || state == ENDED)) break;
        const bool is_starting = state == STARTING;
        if (!at<uint32_t>(IS_HURRIED) && state == WAITING && !(flags & HELD) && flags & IS_SLOW && in(at<void *>(CLOCK), 0x2c) - at<uint32_t>(LAST_TIME) < 8) return;
        if (state) do {
            flags |= DONE;
            if (at<uint32_t>(WATCHED) && in(sound, ID) == at<uint32_t>(WATCHED)) __debugbreak();
            ask(sound, 0, state);
        } while (!(flags & (DONE | HELD)));
        flags &= ~FRESH;
        if (flags & SAYS) {   // (to whoever goes through what was said)
            at<uint32_t *>(SAID_TO)[at<int32_t>(SAID_NEXT)] = at<uint32_t>(NOTHING_SAID);
            at<uint32_t *>(SAID_BY)[at<int32_t>(SAID_NEXT)] = in(sound, BY);
            at<int32_t>(SAID_NEXT) = (at<int32_t>(SAID_NEXT) + 1) % at<int32_t>(SAID_MOST);
            flags &= ~SAYS;
        }
        if (flags & HELD) return;
        if (is_starting && flags & IS_SURE) __debugbreak();
        state = NONE;
        if (flags & STOPS) return;
        if (flags & TO_LOAD) turned_to(TO_LOAD, LOADING);
        else if (flags & TO_SEEK) turned_to(TO_SEEK, SEEKING);
        else {
            while (in(sound, MORE)) {
                of(0xc51b10, sound);
                if (in(sound, IS_WAITED_FOR)) {
                    waits();
                    break;
                }
                if (flags & AGAIN) {   // (its times over, from here on)
                    in(sound, 0x64) = in(sound, 0x60);
                    in(sound, 0x5c) = 0;
                    sound[NOW] = 0;
                    if (!++in(sound, 0x68)) in(sound, 0x68) = 1;
                    flags &= 0xbfffe7ff;
                }
                uint8_t *const part = sound + 0x6c;
                tell(0xc51e00, sound + NOW, part);
                if (in(part, 0x18) - in(part, 0x14) != in(part, 0xc)) {
                    waits();
                    break;
                }
                of(0xc51c80, sound);
            }
            if (state) continue;
            if (flags & TO_REST) turned_to(TO_REST, RESTING);
            else if (flags & TO_GO_ON) turned_to(TO_GO_ON, GOING_ON);
            else if (flags & TO_START) {
                if (flags & IS_SURE) turned_to(TO_START, STARTING);
                else tell(0xc50a80, sound, 0x1006u);
            } else if (flags & TO_END) {
                if (flags & IS_SURE) __debugbreak();
                break;
            }
        }
        if (!state) return;
    }
    flags |= STOPPED;
    of(0xc51760, sound + LISTENERS);
    if (void *const owner = in<void *>(sound, OWNER)) ask(owner, 4, 1u);
}

// ---- 0x54e360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall effects_ready(uint8_t *self) {   // those that it shows, made that are not yet
    g_repeats_zzzzzc++;
    enum : uint32_t { FLAGS = 0x40, IS_SHOWN = 1, IS_READY = 8, ITEMS = 0x58, ITEMS_MANY = 0x5c, ITEM = 0x14, LAST = 0x70, MANAGER = 0x12f523c };
    if (!(self[FLAGS] & IS_SHOWN)) return;
    if (!at<void *>(MANAGER))
        if (void *const room = memory(0xf0)) tell(0x54bc30, room, 0u, 0u, 0u);
    const auto made = [](uint8_t *reference, uint32_t kind, uint32_t is_looped) {
        if (in(in<void *>(reference, 4), 0xc)) return;
        void *const effect = tell<void *>(0x9c5d50, called<void *>(0x9c5560), kind);
        tell(0x9d4e40, effect, is_looped);
        refers_to(reference, effect);
    };
    for (int32_t i = 0; i < in<int32_t>(self, ITEMS_MANY); i++) made(in<uint8_t *>(self, ITEMS) + i * ITEM, 0x12f526c, 1);
    made(self + LAST, 0x12f52d0, 0);
    in(self, FLAGS) |= IS_READY;
}

// ---- 0x40d540 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall model_placed(uint8_t *self, const uint32_t *place, void *kind, uint32_t shown_by, uint32_t lit_by) {   // the pool's next free, as a model of a kind
    g_repeats_zzzzzc++;
    enum : uint32_t { FREE = 4, USED = 8, ROOM = 0xc, ORDER = 0x10, SCALES = 0x14 };
    struct Item { uint8_t is_used, unknown1[3]; void *kind; float scale; uint32_t unknownC, place[16]; uint8_t is_shown, unknown51[3]; uint8_t *model; void *listed; uint32_t steps; uint8_t is_new, unknown61[0xf]; };
    static_assert(sizeof(Item) == 0x70);
    struct Users { Listed first; Listed last; };
    const int32_t room_was = in<int32_t>(self, ROOM);
    if (in<int32_t>(self, USED) >= room_was) tell(0x40c6a0, self, room_was > 0 ? room_was * 2 : 200);
    const uint32_t which = in<uint32_t *>(self, FREE)[in(self, ROOM) - in(self, USED) - 1];
    in<Item *>(self, 0)[which].is_used = 1;
    in(self, USED)++;
    if (in<int32_t>(self, ROOM) > room_was) {   // (the order grows as the pool did)
        uint32_t *const before = in<uint32_t *>(self, ORDER);
        in<void *>(self, ORDER) = room_for_many(in(self, ROOM) * 4);
        int32_t i = 0;
        for (; i < room_was; i++) in<uint32_t *>(self, ORDER)[i] = before[i];
        for (; i < in<int32_t>(self, ROOM); i++) in<int32_t *>(self, ORDER)[i] = i;
        freed(before);
    }
    Item &item = in<Item *>(self, 0)[which];
    for (uint32_t i = 0; i < 16; i++) item.place[i] = place[i];
    item.kind = kind;
    item.is_shown = 1;
    void *const room = memory(0x140);
    item.model = room ? tell<uint8_t *>(0xcd8a60, room, 0u, at<uint32_t>(0x10ec9e4), in(item.kind, 0xc), 1u) : nullptr;
    for (uint32_t one = 0x60; one <= 0x68; one += 4) in(item.model, one) = 0;
    static const uint32_t AS_IT_IS[][2] = {{0x70, ONE}, {0x74, 0}, {0x78, 0}, {0x80, 0}, {0x84, ONE}, {0x88, 0}, {0x90, 0}, {0x94, 0}, {0x98, ONE}, {0xa0, 0}};
    tables_set(item.model, AS_IT_IS);
    tell(0xcd88e0, item.model, shown_by);
    tell(0xcd8160, item.model, lit_by);
    tell(0xcd8150, item.model, 0u);
    const uint32_t scale = tell(0x40b550, self + SCALES, in(item.kind, 0xc));
    const auto scales = [self] { return in<float **>(self, SCALES); };
    if (!scales()[scale]) {
        float *const own = (float *)memory(4);
        if (own) *own = 1;
        scales()[scale] = own;
    }
    item.scale = *scales()[scale];
    item.steps = 0;
    item.is_new = 1;
    uint32_t *const users = (uint32_t *)memory(0x18);
    if (users) {
        void *const last = users + 3;
        users[2] = users[5] = users[1] = 0;
        users[0] = (uint32_t)(uintptr_t)last;
        users[4] = (uint32_t)(uintptr_t)users;
        users[3] = 0;
    }
    item.listed = users;
    tell(0x40bc00, self, which, item.place);
    tell(0xcd90e0, item.model, 0u, 0u);
    return which;
}

// ---- 0xa2c000 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall style_ended(uint8_t *self) {   // its libraries emptied, what it referred to let go of
    g_repeats_zzzzzc++;
    enum : uint32_t { LIBRARY = 0x24, LIBRARY_PLACES = 4, OTHER_LIBRARY = 0x5c, OTHER_PLACES = 0x94 };
    static const uint32_t TABLES[][2] = {{0, 0xf89308}, {8, 0xf89304}}, REFERENCES[] = {0xe8, 0xd4, 0xc0, 0xac, 0x98};
    const auto emptied = [](void *library, uint32_t place) {
        Source nothing;
        looks_in(library, place, of<void *>(0xbd9ad0, &nothing));
    };
    tables_set(self, TABLES);
    {
        const FilesHeld held;
        for (int32_t i = 0; i < in<int32_t>(self, OTHER_PLACES); i++) emptied(self + OTHER_LIBRARY, i);
        for (uint32_t i = 0; i < LIBRARY_PLACES; i++) emptied(self + LIBRARY, i);
    }
    for (const uint32_t one : REFERENCES) reference_ended(&in(self, one));
    of(0xbd99e0, self + OTHER_LIBRARY);
    of(0xbd99e0, self + LIBRARY);
    of(0x440ed0, self + 8);
    in(self, 0) = 0xf306b8;
}

// ---- 0x431810 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sprites_drawn(uint8_t *self, void *all, uint32_t given) {   // those of one texture at a time, until none are left
    g_repeats_zzzzzc++;
    struct Sprites { uint8_t *texture; uint8_t **all; uint32_t unknown8; int32_t many; };
    enum : uint32_t { VERTICES = 0x1201, TRIANGLES = 3, CORNERS = 4, INDICES = 6, FILLED = 8, FILLED_DONE = 0xc, STATE = 0x60 };
    static const uint8_t ORDER[INDICES] = {0, 2, 1, 1, 2, 3};
    while (of<int32_t>(0xbe86e0, all) > 0) {
        Sprites *const its = of<Sprites *>(0xbe8400, all);
        tell(0xbe8230, all, its->texture, 0u);
        bool is_filled = true;
        void *const vertices = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(its->many * CORNERS, VERTICES, 3);
        if (void *to = (void *)(uintptr_t)ask(vertices, FILLED, 0u, its->many * CORNERS, 0u)) {
            for (int32_t i = 0; i < its->many; i++) {
                uint8_t *const one = its->all[i];
                to = tell<void *>(0x42f320, self, to, one + 0x40, one + 0x50, one + 0x60, one + 0x2c, given);
            }
        } else is_filled = false;
        ask(vertices, FILLED_DONE);
        void *const indices = ((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(its->many * INDICES, TRIANGLES);
        if (uint16_t *to = (uint16_t *)(uintptr_t)ask(indices, FILLED, 0u, its->many * INDICES, 0u)) {
            for (int32_t i = 0; i < its->many; i++)
                for (const uint8_t corner : ORDER) *to++ = (uint16_t)(i * CORNERS + corner);
        } else is_filled = false;
        ask(indices, FILLED_DONE);
        if (is_filled) {
            void *const device = at<void *>(DEVICE);
            void *const drawn = (void *)(uintptr_t)((uint32_t(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(TRIANGLES, vertices, indices, 0x40000000, 0, 0, 0, 0, 0, 0);
            uint8_t *const texture = its->texture;
            uint32_t *const *const layers = in<uint16_t>(texture, 0x30) ? *in<uint32_t *const **>(texture, 0x34) : nullptr;
            uint32_t layer = **layers;
            void *const states = at<void *>(DEVICE);
            uint32_t state[8];
            uint8_t u;   // (what it is not asked for)
            const uint32_t begun = tell(0x431070, state, &layer, &u, &u, &u, &u, &u, &u, &u, &u, &u, &u, &u, &u, &u, &u, &u);
            ask(states, 0xb0, in(self, STATE), begun);
            ask(device, 0xac, its->texture, at<uint32_t>(NO_EFFECTS));
            const Matrix as_it_is;
            ask(device, 0xb8, 0u, as_it_is.cells);
            ask(device, 0x44, drawn);
            if (!--in<uint16_t>(drawn, 4)) ask(drawn, 4);
        }
        released(vertices);
        released(indices);
        of(0x42ff30, its);
        destroyed(its);
    }
}

// ---- 0xc4a380 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shape { uint8_t what, many; };   // (of a shader's value: what it is, how many)
struct Values { Shape *values, *textures; Block *values_named, *textures_named; uint32_t values_many, textures_many, size; };
Values *__thiscall values_named(Values *self, const Shape *values, const char *const *names, uint32_t many, const Shape *textures, const char *const *textures_names, uint32_t textures_many) {
    g_repeats_zzzzzc++;
    enum What : uint8_t { NUMBER = 2, MATRIX = 0x1d, PAIR = 0x25 };
    const auto names_made = [](uint32_t how_many) { return (Block *)array_made(how_many, sizeof(Block), 0x448170, 0x403de0); };
    const auto named = [](Block &its, const char *name) {
        let_go(its);
        its = name ? made_by(0xbcfb10, name) : ((Block(__fastcall *)(uint32_t))0xbd0520)(1);
    };
    self->values_many = many;
    self->textures_many = textures_many;
    self->size = 0;
    if (textures_many) {
        self->textures = (Shape *)room_for_many(textures_many * sizeof(Shape));
        if (self->textures) ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0x402b90)(self->textures, sizeof(Shape), textures_many, 0x413d70);
        self->textures_named = names_made(self->textures_many);
        for (uint32_t i = 0; i < self->textures_many; i++) {
            if (textures[i].many == 1) self->size += 8;
            self->textures[i] = textures[i];
            named(self->textures_named[i], textures_names[i]);
        }
    } else {
        self->textures = nullptr;
        self->textures_named = nullptr;
    }
    if (self->values_many) {
        self->values = (Shape *)room_for_many(self->values_many * sizeof(Shape));
        self->values_named = names_made(self->values_many);
        for (uint32_t i = 0; i < self->values_many; i++) {
            self->values[i] = values[i];
            named(self->values_named[i], names[i]);
            const Shape its = self->values[i];
            const uint32_t size = its.what == NUMBER ? 1 : its.what == MATRIX ? 0x20 : its.what == PAIR ? 8 : 0;
            uint32_t how_many = its.many == 0;
            if (its.many > 0x7f) {   // (as many as are given when it is drawn)
                how_many = its.many - 0x7f;
                self->size = ((self->size + 7) & ~7u) + 8;
            }
            self->size = ((self->size + size - 1) & ~(size - 1)) + how_many * size;
        }
    } else {
        self->values = nullptr;
        self->values_named = nullptr;
    }
    self->size = (self->size + 0x1f) >> 3 & 0x1ffffffc;
    return self;
}

// ---- 0x77d630 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall riders_think(uint8_t *self, void *thing) {   // of a thing by all who sit there; one at a time by chance
    g_repeats_zzzzzc++;
    enum : uint32_t { GUEST = 0x130654c, MANY = 0x48, FIRST = 0x50, ALL = 0x60, SIZE = 0x14, KIND = 0x7c, HOW = 0x190, HOW_MORE = 0x194, IS_NEW = 0x544, THOUGHT = 0x4b8, LOOKED_AT = 0x1bc, OFTEN = 0xf283d8 };
    enum : uint32_t { SITTING = 4, WATCHING = 0x10 };
    const auto guest_at = [self](int32_t i) { return part_of(in<uint8_t *>(self, ALL) + i * SIZE + 4, GUEST); };
    const auto is_often = [] { return called<float>(0x475180) < at<const float>(OFTEN); };
    bool are_ready = true;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const guest = guest_at(i);
        const uint32_t how = in(guest, HOW);
        if (how != SITTING && !(in(self, KIND) == WATCHING && how == WATCHING && in(guest, HOW_MORE) == 2)) are_ready = false;
    }
    if (are_ready) {
        uint8_t *const first = in(self, MANY) ? part_of(self + FIRST, GUEST) : nullptr;
        uint8_t is_new = 0;
        void *const thought = tell<void *>(0x8b2170, thing, first);
        const auto is_settled = [thought] { return thought && of<uint8_t>(0x8b0380, thought); };
        if (first[IS_NEW] ? !is_settled() : is_often()) {
            if (first[IS_NEW]) {
                is_new = 1;
                if (thought) of(0x8b03b0, thought);
                else tell(0x8b3db0, thing, first);
            }
            if (tell<uint8_t>(0x77cc80, self, thing, (uint32_t)is_new)) return;
        }
        if (is_settled()) return;
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        if (!is_often()) continue;
        uint8_t *const guest = guest_at(i);
        if (!tell<uint8_t>(0x8b2210, thing, guest)) continue;
        tell(0x7cd220, guest, 0x11u, 0u);
        kept_anew<true>(guest + THOUGHT, 0xf6c74c, nullptr, 0x75ae10);
        forget(guest + LOOKED_AT);
        refer(guest + LOOKED_AT, tell<uint8_t *>(0x805700, thing));
    }
}

// ---- 0x9ff7c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall marker_drawn(uint8_t *self, const uint32_t *place, uint32_t outer, uint32_t inner, uint32_t colour) {   // first where it hides the rest, then its rings and what is in them
    g_repeats_zzzzzc++;
    enum : uint32_t { SET = 0xa4, TEXTURED = 0xac, RING = 0x1c, SHADE = 0x20, SOLID = 0x24, MESH = 0x28 };
    enum State : uint32_t { WRITES = 9, TESTS = 0xb, WHEN = 0xc, FAILED = 0xd, HIDDEN = 0xe, PASSED = 0xf, BY = 0x10, MASK = 0x11, MASK_WRITTEN = 0x12 };
    void *const device = at<void *>(DEVICE);
    const auto set = [device](uint32_t state, uint32_t value) { ask(device, SET, state, value); };
    Matrix where(inner);
    const auto drawn_with = [&](uint32_t texture) {
        ask(device, TEXTURED, in(self, texture), at<uint32_t>(NO_EFFECTS));
        tell(0xceff50, in<void *>(self, MESH), where.cells, 0u);
    };
    set(WRITES, 0);
    for (uint32_t i = 0; i < 3; i++) where.cells[12 + i] = place[i];
    static const uint32_t FIRST[][2] = {{TESTS, 1}, {WHEN, 3}, {FAILED, 3}, {HIDDEN, 3}, {PASSED, 8}, {BY, 1}, {MASK, 7}, {MASK_WRITTEN, 7}};
    for (const auto &one : FIRST) set(one[0], one[1]);
    drawn_with(SOLID);
    set(WHEN, 1), set(FAILED, 1), set(HIDDEN, 4);
    drawn_with(SHADE);
    const auto ring_drawn = [&](uint32_t size, uint32_t failed) {
        where.scaled(size);
        set(FAILED, failed), set(HIDDEN, 1);
        drawn_with(RING);
        set(FAILED, 1);
    };
    ring_drawn(outer, 4);
    set(HIDDEN, 8);
    drawn_with(SHADE);
    ring_drawn(inner, 8);
    set(WRITES, 0xf), set(PASSED, 6);
    tell(0x9fba50, called<void *>(0x425920), colour);
    tell(0xceff50, in<void *>(self, MESH), where.cells, 0u);
    set(TESTS, 0);
}

// ---- 0x5d2170 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall seat_taken(uint8_t *self, uint8_t *ride, void *piece) {   // by a piece that suits the ride better than what is there, if it does
    g_repeats_zzzzzc++;
    enum : uint32_t { ITS = 0x18, BY_KIND = 0xc, BY_GROUP = 0x14, HAS = 0x18, MANY = 0x20, IS_KEPT = 0x50, FROM_OLD = 0xb4, KIND = 8, IS_SPECIAL = 0x30, GROUP = 0x10, NO_GROUP = 0, SPECIAL_GROUP = 0x1d, NEVER_GROUP = 0x43 };
    struct Uses {
        uint32_t words[10];
        Uses() { of(0x5d10b0, this); }
    };
    const auto ended = [](void *one) { of(0x5d0c80, one), destroyed(one); };
    const auto refused = [&] { return ended(piece), 0u; };
    uint8_t *const whole = self - 4;
    if (!tell<uint8_t>(0x5cfb10, whole + in(in<void *>(whole, 0), 4), in(piece, ITS))) return refused();
    uint8_t *const design = of<uint8_t *>(0x59ad20, ride), *const its = in<uint8_t *>(piece, ITS);
    if (!its) return 0;
    uint8_t *const kind = in<uint8_t *>(its, KIND);
    const uint32_t group = in(kind, GROUP);
    if (kind[0x18] & 2 && its[IS_SPECIAL] && !in(kind, 0x48) && !in(kind, 0x64)) return refused();
    if ((kind[0x1c] & 0x20 && group != SPECIAL_GROUP) || group == NEVER_GROUP) return refused();
    Uses uses;
    tell(0x5d04a0, its, &uses);
    if (group == NO_GROUP) {
        if (!of<uint8_t>(0x5d1370, &uses)) return 0;
        const uint32_t which = of(0x5d1670, &uses);
        const auto there = [&]() -> void *& { return in<void **>(self, BY_KIND)[which]; };
        if (there() && !self[IS_KEPT] && tell<uint8_t>(0xbc92e0, in<void *>(in<void *>(there(), ITS), KIND), kind)) {
            if (there()) ended(there());
            there() = nullptr;
        }
        if (there()) return refused();
        there() = piece;
    } else {
        const uint32_t which = tell(0x5d1bd0, &uses, group, of(0x5d0640, piece));
        void *const before = in<void **>(self, BY_GROUP)[which];
        if (before) {
            uint8_t *const its_was = in<uint8_t *>(before, ITS), *const kind_was = in<uint8_t *>(its_was, KIND);
            const auto ends_of = [](void *one) { return (in(one, 0x3c) != 0) + (in(one, 0x34) != 0); };
            const int many_was = ends_of(its_was), many = ends_of(its);
            if (many < many_was) return refused();
            if (many == many_was) {   // (what the design names goes before the rest)
                const auto named = [&](uint32_t of_new, uint32_t of_old) {
                    enum : uint32_t { THIRD = 2 };
                    const bool is_third = ride[FROM_OLD] && of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, design))[1] >= THIRD;
                    return in<uint8_t *>(design, is_third ? of_new : of_old);
                };
                if (!(kind_was == named(0x140, 0xe0) && kind == named(0x13c, 0xdc)) && !(kind_was == named(0x138, 0xd8) && kind == named(0x134, 0xd4))) return refused();
            }
            ended(before);
        }
        in<void **>(self, BY_GROUP)[which] = piece;
    }
    for (uint32_t i = 0; i < 5; i++)
        if (uses.words[3 + i] == 1) self[HAS + i] = 1;
    if (uses.words[9] != 2) self[HAS + 5] = 1;
    if (!uses.words[8]) self[HAS + 5] = 1;
    in(self, MANY)++;
    return 0;
}

// ---- 0xc1a4f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall film_opened(const char *path) {   // by the system's own player, drawn as a texture; nothing if any of it is not to be had
    g_repeats_zzzzzc++;
    enum : uint32_t { PLAYER = 0x10461e4, PLAYED_BY = 0x1044a94, FILTER_NAME = 0xfafed0, CONTROLS = 0x10451e4, EVENTS = 0x10451d4, SEEKS = 0x10451b4, SOUNDS = 0x10451a4, FILTER = 0xc, RELEASE = 8, ADD_FILTER = 0xc, RENDER_FILE = 0x34 };
    // COM, by the place of a function in an object's table
    const auto com = [](void *thing, uint32_t function, auto... a) { return ((int32_t(__stdcall *)(void *, decltype(a)...))(*(uint8_t *const **)thing)[function / 4])(thing, a...); };
    void *graph = nullptr, *controls = nullptr, *events = nullptr, *seeks = nullptr, *sounds = nullptr;
    uint8_t *texture = nullptr;
    int32_t how;
    const auto released_if = [&](void *one) { if (one) com(one, RELEASE); };
    const auto is_opened = [&] {
        void *const room = memory(0x198);
        texture = room ? tell<uint8_t *>(0xc194c0, room, at<void *>(DEVICE), 0u, &how) : nullptr;
        if (how < 0) return false;
        if ((how = com(graph, ADD_FILTER, texture ? texture + FILTER : nullptr, (uint32_t)FILTER_NAME)) < 0) return false;
        {
            Text name(path ? wide_text(path) : no_wide_text());
            how = com(graph, RENDER_FILE, (const uint16_t *)&own_letter(name.block, 0), (void *)nullptr);
        }
        if (how < 0) return false;
        struct Asked { uint32_t name; void **to; };
        const Asked all[] = {{CONTROLS, &controls}, {EVENTS, &events}, {SEEKS, &seeks}, {SOUNDS, &sounds}};
        for (const Asked &one : all)
            if ((how = com(graph, 0, one.name, one.to)) < 0) return false;
        return true;
    };
    const auto numbers_as_before = [] { ((uint32_t(__cdecl *)(uint32_t, uint32_t))0xdde54d)(at<uint32_t>(0x10f2f6c), 0x30300); };
    at<int32_t(__stdcall *)(void *, uint32_t)>(0xf26440)(nullptr, 2);
    how = at<int32_t(__stdcall *)(uint32_t, void *, uint32_t, uint32_t, void **)>(0xf26438)(PLAYER, nullptr, 3, PLAYED_BY, &graph);
    if (how < 0 || !is_opened()) {
        if (how < 0 && texture) com(texture + FILTER, RELEASE);
        released_if(graph), released_if(controls), released_if(events);   // (the last two are not)
        numbers_as_before();
        return nullptr;
    }
    void *const room = memory(0x24);
    void *const film = room ? tell<void *>(0xc1a310, room, texture, controls, events, seeks, sounds) : nullptr;
    com(texture + FILTER, RELEASE);
    void *const all[] = {graph, controls, events, seeks, sounds};
    for (void *const one : all) com(one, RELEASE);
    numbers_as_before();
    return film;
}

// ---- 0xbe70d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct ListOf { void **all; uint32_t many, more; };
void set_in(ListOf *list, uint32_t i, void *one) {   // one of a list that counts who holds each
    enum : uint32_t { HOLD = 0x48, LET_GO = 0x4c };
    if (i >= list->many) return;
    if (!list->all) {
        list->all = (void **)room_for_many(list->many * 4);
        memset(list->all, 0, list->many * 4);
    }
    if (list->all[i]) ask(list->all[i], LET_GO);
    list->all[i] = one;
    if (list->all[i]) ask(list->all[i], HOLD);
}
uint8_t *__thiscall scene_copied(uint8_t *self, const uint8_t *from, void *into) {   // its lists over again; what is of the seventh kind is made anew
    g_repeats_zzzzzc++;
    enum : uint32_t { KIND = 0x40, LET_GO = 0x4c, IS_MADE_ANEW = 7, MANY = 0x30, LISTS = 0x34, KEPT = 0x38, NONE = 0xffff };
    tell(0x416110, self, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE);
    in(self, 0x28) = 0;
    in(self, 0x2c) = in((void *)from, 0x2c);
    in(self, 0x3c) = in(self, 0x40) = 0;
    const uint16_t &many = in<uint16_t>(self, MANY);
    in<uint16_t>(self, MANY) = in<uint16_t>((void *)from, MANY);
    ListOf **&lists = in<ListOf **>(self, LISTS);
    lists = (ListOf **)room_for_many(many * 4);
    for (uint32_t i = 0; i < many; i++) tell(0x413e40, self, (uint32_t)IS_MADE_ANEW);
    void **kept = nullptr;
    if (many) *(kept = (void **)room_for_many(in(self, 0x24))) = self;
    in<void *>(self, KEPT) = kept;
    ListOf *const *const its = in<ListOf *const *>((void *)from, LISTS);
    for (uint32_t i = 0; i < many; i++) {
        const uint32_t how_many = its[i]->many;
        ListOf *const list = (ListOf *)memory(sizeof(ListOf));
        if (list) {
            const uint32_t more = its[i]->more;
            list->all = how_many ? (void **)room_for_many(how_many * 4) : nullptr;
            list->many = how_many, list->more = more;
            if (list->all) memset(list->all, 0, how_many * 4);
        }
        lists[i] = list;
        for (uint32_t j = 0; j < how_many; j++) {
            void *one = its[i]->all[j];
            const bool is_anew = ask(one, KIND) == IS_MADE_ANEW;
            if (is_anew) {   // (made again there: both are given in registers of its own)
                void *made;
                __asm__ volatile("call *%[fn]" : "=a"(made) : "a"(into), "D"(one), [fn] "r"(0xbe6480u) : "ecx", "edx", "memory", "cc");
                one = made;
            }
            set_in(lists[i], j, one);
            if (is_anew && one) ask(one, LET_GO);
        }
        struct { uint32_t kind; ListOf **which; } told = {IS_MADE_ANEW, &lists[i]};
        tell(0xbe63b0, in<void *>(self, KEPT), i, &told);
    }
    return self;
}

// ---- 0x6c61e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall challenge_looked_at(uint8_t *self) {   // whether all that it asks for is done; that it is, is told
    g_repeats_zzzzzc++;
    enum : uint32_t { STATE = 0x44, GOING = 2, DONE = 3, AIMS = 8, OVER = 0x40, WHAT = 0x58, BY_TRAINS = 0x8c, AIM_OF_RIDE = 0x1305e98, ALL_AIMS = 0x1305e20, TRAINS = 0x12f4e4c, IS_DONE = 0x24 };
    struct Trains { void **all; int32_t many; };
    struct { Trains **all; int32_t many; } wanted = {};
    if (in(self, STATE) != GOING) return;
    uint32_t of_rides = 0, done = 0, not_done = 0;
    for (uint32_t i = 0; i < AIMS; i++) {
        void *const aim = tell<void *>(0x6c8180, at<void *>(ALL_AIMS), in(self, WHAT), i);
        if (!aim) continue;
        void *const by_ride = part_in(aim, AIM_OF_RIDE);
        if (by_ride) of_rides++;
        if (by_ride && in(self, BY_TRAINS)) {
            Trains *const trains = (Trains *)memory(sizeof(Trains));
            if (trains) trains->all = nullptr, trains->many = 0;
            tell(0x6d10d0, by_ride, trains);
            const int32_t last = wanted.many;
            tell(0x6c3b30, &wanted, last + 1);
            wanted.all[last] = trains;
        } else ++(ask<uint8_t>(aim, IS_DONE) ? done : not_done);
    }
    if (in(self, BY_TRAINS) && of_rides) {   // one train that suits every one of them
        const auto is_wanted = [&](const void *train) {
            if (!wanted.many) return false;
            for (int32_t i = 0; i < wanted.many; i++) {
                const Trains *const one = wanted.all[i];
                int32_t j = 0;
                while (j < one->many && one->all[j] != train) j++;
                if (j >= one->many) return false;
            }
            return true;
        };
        const Listed *const first = in<Listed *>(at<void *>(TRAINS), 0x64);
        const auto suits = [&](void *one) {
            const void *const train = part_in(one, TRAIN);
            return train && is_wanted(train);
        };
        void *one = first->next ? first->its : nullptr;
        while (one && !suits(one)) one = of<void *>(0x4bf970, one);
        const bool is_found = one != nullptr;
        ++(is_found ? done : not_done);
        for (int32_t i = 0; i < wanted.many; i++)
            if (Trains *const one = wanted.all[i]) {
                if (one->all) {
                    freed(one->all);
                    one->all = nullptr;
                }
                destroyed(one);
            }
    }
    if (done && !not_done) {
        tell(0x6c3870, self, (uint32_t)DONE);
        void *const box = new_box(0);
        const auto own_words = [self] {
            Block its;
            tell(0x6c6050, self, &its);
            return its;
        };
        const bool has_words = Text(own_words()).block->length > 0;
        const Block start = wide_text("");
        const Block title = wide_text("");
        if (has_words) box_asks(box, own_words(), title, self + OVER, ONE_BUTTON, start);
        else {
            const GameTextRef found("Challenge_DefaultCompletionText");
            box_asks(box, words_of(found), title, self + OVER, ONE_BUTTON, start);
        }
    }
    if (wanted.all) freed(wanted.all);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc52570[] = {0x8a, 0xd1, 0x0f, 0xb6, 0xca, 0x53, 0x8b, 0x1d, 0x58, 0x6c, 0x3e, 0x01, 0xb8, 0x01};
REWRITE("RepeatsZZZZZC::SoundGoesOn", 0xc52570, first_0xc52570, (&sound_goes_on), &g_repeats_zzzzzc);
static const uint8_t first_0x54e360[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x1b, 0xd7, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZC::EffectsReady", 0x54e360, first_0x54e360, (&effects_ready), &g_repeats_zzzzzc);
static const uint8_t first_0x40d540[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xbb, 0x53, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZC::ModelPlaced", 0x40d540, first_0x40d540, (&model_placed), &g_repeats_zzzzzc);
static const uint8_t first_0xa2c000[] = {0x6a, 0xff, 0x68, 0x23, 0xc6, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZC::StyleEnded", 0xa2c000, first_0xa2c000, (&style_ended), &g_repeats_zzzzzc);
static const uint8_t first_0x431810[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x57, 0x8b, 0x7d};
REWRITE("RepeatsZZZZZC::SpritesDrawn", 0x431810, first_0x431810, (&sprites_drawn), &g_repeats_zzzzzc);
static const uint8_t first_0xc4a380[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb7, 0x19, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZC::ValuesNamed", 0xc4a380, first_0xc4a380, (&values_named), &g_repeats_zzzzzc);
static const uint8_t first_0x77d630[] = {0x6a, 0xff, 0x68, 0x88, 0x1a, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZC::RidersThink", 0x77d630, first_0x77d630, (&riders_think), &g_repeats_zzzzzc);
static const uint8_t first_0x9ff7c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x48, 0x56, 0x8b, 0x35, 0xb8, 0x0d};
REWRITE("RepeatsZZZZZC::MarkerDrawn", 0x9ff7c0, first_0x9ff7c0, (&marker_drawn), &g_repeats_zzzzzc);
static const uint8_t first_0x5d2170[] = {0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0x74, 0x24, 0x44, 0x8b, 0x46, 0x18, 0x8b, 0xd9};
REWRITE("RepeatsZZZZZC::SeatTaken", 0x5d2170, first_0x5d2170, (&seat_taken), &g_repeats_zzzzzc);
static const uint8_t first_0xc1a4f0[] = {0x6a, 0xff, 0x68, 0x64, 0xfc, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZC::FilmOpened", 0xc1a4f0, first_0xc1a4f0, (&film_opened), &g_repeats_zzzzzc);
static const uint8_t first_0xbe70d0[] = {0x6a, 0xff, 0x68, 0xdb, 0xe3, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZC::SceneCopied", 0xbe70d0, first_0xbe70d0, (&scene_copied), &g_repeats_zzzzzc);
static const uint8_t first_0x6c61e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x32, 0x0e, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZC::ChallengeLookedAt", 0x6c61e0, first_0x6c61e0, (&challenge_looked_at), &g_repeats_zzzzzc);
