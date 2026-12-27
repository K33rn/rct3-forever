// More of the kind before: many shapes of a pool drawn at once, a word split off a text, sliders pressed, which way two shapes may meet, messages told with a
// sound, things handed out by size, a park read a block at a time, a heap put in order, textures put in pages, models laid out in one room, what is under a ray.
#include "drawn_together.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "park_sounds.h"
#include "referred.h"
#include "saved.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzo;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
int32_t lesser(int32_t a, int32_t b) { return a < b ? a : b; }
int32_t larger(int32_t a, int32_t b) { return a > b ? a : b; }
uint8_t *ready(uint8_t *world) {
    made_known(world);
    return world;
}
uint32_t shape_of(uint32_t kind, void *corners, void *triangles, uint32_t many, uint32_t least = 0, uint32_t most = 0) {
    return ((uint32_t(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(kind, corners, triangles, many, least, most, 0, 0, 0, 0);
}
void shown_once(uint32_t shape, uint32_t stats, uint32_t how) {   // drawn, counted and let go
    enum : uint32_t { DRAWN = 0x44, LET_GO = 4 };
    void *const its = (void *)(uintptr_t)shape;
    ask(at<void *>(DEVICE), DRAWN, its);
    tell(0xcd63a0, (void *)(uintptr_t)stats, its, how);
    if (!--in<uint16_t>(its, 4)) ask(its, LET_GO);
}
const uint32_t LISTS = 3, ITS_STATS = 0x1408b88;
// a mesh's triangles as seen from one of three sides, or the same three from behind, when they are gone through from the last to the first
template <class I> void triangles_seen(const I *from, int32_t many, int32_t view, uint16_t before, uint16_t *&to) {
    const bool is_behind = view >= 3;
    from += many * (is_behind ? view - 3 : view);
    if (!is_behind) {
        for (int32_t i = 0; i < many; i++) *to++ = (uint16_t)from[i] + before;
        return;
    }
    for (int32_t i = many / 3; i > 0; i--)
        for (int32_t k = 0; k < 3; k++) *to++ = (uint16_t)from[(i - 1) * 3 + many % 3 + k] + before;
}

// ---- 0x834260 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall first_word_taken(Block *self, Block &to) {   // the text up to its first space, which goes with what is after it staying; whether there was nothing left
    g_repeats_zzzzzo++;
    const auto emptied = [](Block &text) {
        let_go(text);
        text = wide_text("");
    };
    if (of(0x834190, self)) {
        emptied(to);
        return 1;
    }
    const int32_t at = tell<int32_t>(0xbced70, self, (uint32_t)' ', 0u);
    if (at < 0) {
        text_shared(to, *self);
        emptied(*self);
        return 0;
    }
    {
        Text word;
        text_shared(to, *part_of_text(*self, &word.block, 0, at));
    }
    Text rest;
    text_shared(*self, *part_of_text(*self, &rest.block, at, -1));
    return 0;
}

// ---- 0xce8330 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct PooledMesh { uint8_t unknown[0x1c]; int32_t indices; uint32_t unknown20; const uint32_t *triangles; };
struct PooledPart { const PooledMesh *mesh; uint32_t unknown[2]; int32_t place; };
struct PoolPage { uint32_t unknown[2], corners, unknownc[2]; struct Place { uint32_t unknown[2], first, many; } *places; };
static_assert(offsetof(PooledMesh, triangles) == 0x24 && sizeof(PooledPart) == 0x10 && offsetof(PoolPage, places) == 0x14);
const PooledPart &part_pooled(int32_t thing, int32_t part) {
    enum : uint32_t { THINGS = 8, THING_SIZE = 0x70, PARTS = 0x60 };
    return in<const PooledPart *>(in<uint8_t *>(called<void *>(0xce7cc0), THINGS) + thing * THING_SIZE, PARTS)[part];
}
template <class F> void pooled_drawn(uint8_t *self, const int32_t *things, const int32_t *parts, int32_t many, int32_t page, F put) {   // all in one, their corners being in the pool
    enum : uint32_t { PAGES = 0x20, PAGES_MANY = 0x28, IS_CHANGED = 0x34, PAGE_SIZE = 0x100000 };
    const auto pages = [self] { return in<PoolPage **>(self, PAGES); };
    if (self[IS_CHANGED]) {
        for (int32_t i = 0; i < in<int32_t>(self, PAGES_MANY); i++) of(0xce7df0, pages()[i]);
        self[IS_CHANGED] = 0;
    }
    uint32_t all = 0;
    for (int32_t i = 0; i < many; i++) all += part_pooled(things[i], parts[i]).mesh->indices;
    Buffer triangles = {((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(all, LISTS), all};
    uint32_t least = ~0u, most = 0;
    const bool are_there = triangles.filled<uint16_t>([&](uint16_t *to) {
        for (int32_t i = 0; i < many; i++) {
            const PooledPart &part = part_pooled(things[i], parts[i]);
            const PoolPage::Place &place = pages()[page]->places[part.place];
            const uint32_t end = place.first + place.many;
            if (place.first < least) least = place.first;
            if (end >= most) most = end;
            put(i, part.mesh, (uint16_t)place.first, to);
        }
    });
    if (are_there) {
        const uint32_t corners = pages()[page]->corners;
        shown_once(shape_of(LISTS, in<void *>(tell<void *>(0xcef8d0, called<void *>(0xcefbb0), corners), 4), triangles.its, all, least, most), ITS_STATS, 0);
    }
    triangles.released();
}
void __thiscall pooled_drawn_as_is(uint8_t *self, const int32_t *things, const int32_t *parts, int32_t many, int32_t page) {
    g_repeats_zzzzzo++;
    pooled_drawn(self, things, parts, many, page, [](int32_t, const PooledMesh *mesh, uint16_t before, uint16_t *&to) { triangles_seen(mesh->triangles, mesh->indices, 0, before, to); });
}

// ---- 0xce8760 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pooled_drawn_seen(uint8_t *self, const int32_t *things, const int32_t *parts, const int32_t *views, int32_t many, int32_t page) {   // each as it is seen from its side
    g_repeats_zzzzzo++;
    pooled_drawn(self, things, parts, many, page, [views](int32_t i, const PooledMesh *mesh, uint16_t before, uint16_t *&to) { triangles_seen(mesh->triangles, mesh->indices, views[i], before, to); });
}

// ---- 0x857090 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall parts_drawn_seen(uint8_t *self, int32_t many) {   // the same of models, their corners put together too
    g_repeats_zzzzzo++;
    enum : uint32_t { PARTS = 0x140 };
    struct Part { uint32_t model, mesh; const Mesh *its; uint8_t unknown[0x44]; int32_t view; };
    static_assert(offsetof(Part, view) == 0x50);
    const Part *const *const parts = in<const Part *const *>(self, PARTS);
    uint32_t corners = 0, indices = 0;
    for (int32_t i = 0; i < many; i++) corners += parts[i]->its->corners, indices += parts[i]->its->indices;
    uint16_t *next = nullptr;
    drawn_together(
        corners, indices, many,
        [parts](int32_t i, uint32_t *to) {
            const ModelOf model(parts[i]->model, parts[i]->mesh);
            model.ready();
            model.put(to);
            return model.mesh;
        },
        [&](int32_t i, uint16_t *start, uint16_t before) {
            if (!i) next = start;
            const Mesh *const mesh = ModelOf(parts[i]->model, parts[i]->mesh).mesh;
            triangles_seen(mesh->triangles, mesh->indices, parts[i]->view, before, next);
            return mesh;
        });
}

// ---- 0x96a630 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall all_looks_drawn_still(uint8_t *self) {   // each look has its own list; nothing in it has a place of its own
    g_repeats_zzzzzo++;
    enum : uint32_t { LOOK = 0x18, TEXTURE = 0x28, IS_READY = 0x30, LISTS_AT = 0x38, LISTS_MANY = 0x3c, SCENE = 0x78, DRAWS_WITH = 0xac };
    struct Placed { uint32_t model, mesh; };
    struct List { int32_t is_used; uint32_t unknown4, which[2]; Placed *all; int32_t many; uint32_t corners, indices, unknown20[6]; };
    static_assert(sizeof(List) == 0x38);
    const uint32_t texture = of(0xcc1c60, in<void *>(self, TEXTURE));
    const uint32_t look = in(self, LOOK);
    void *const device = at<void *>(DEVICE);
    uint32_t state[8];
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    const uint32_t begun = tell(0x8534a0, state, &look, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u);
    ask(device, DRAWS_WITH, texture, begun);
    of(0xcd6480, (void *)STATS);
    for (int32_t i = 0; i < in<int32_t>(self, LISTS_MANY); i++) {
        List &list = in<List *>(self, LISTS_AT)[i];
        if (list.is_used <= 0 || list.many <= 0) continue;
        tell(0x9f8b40, in<void *>(called<void *>(0x425920), SCENE), list.which[0], list.which[1]);
        uint16_t *next = nullptr;
        drawn_together(
            list.corners, list.indices, list.many,
            [&list](int32_t j, uint32_t *to) {
                const ModelOf model(list.all[j].model, list.all[j].mesh);
                model.ready();
                model.put(to);
                return model.mesh;
            },
            [&](int32_t j, uint16_t *start, uint16_t before) {
                if (!j) next = start;
                const Mesh *const mesh = ModelOf(list.all[j].model, list.all[j].mesh).mesh;
                in_order(mesh, mesh->triangles, next, before);
                return mesh;
            });
        list.many = 0;
        list.corners = list.indices = 0;
    }
    in(self, IS_READY) = 0;
}

// ---- 0xcecc40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall copies_drawn(uint8_t *self) {   // of one mesh, as many at a time as there is room for
    g_repeats_zzzzzo++;
    enum : uint32_t { MESH_OF = 0xc, TEXTURE = 0x10, SHAPES = 0x1c, AT_ONCE = 0x20, MANY = 0x58, WHICH = 0x60, SHOWN = 0x64, DRAWS_WITH = 0xac, FLOATS = 9, CORNERS_KIND = 0x1205 };
    struct Look { uint32_t unknown[5], colour; int32_t corners, indices; };
    struct Thing { uint8_t unknown[0x10], place[0x44]; uint32_t colour; uint8_t is_shown, unknown59[3]; uint32_t more[2]; uint8_t unknown64[0xc]; };
    static_assert(sizeof(Thing) == 0x70 && offsetof(Thing, is_shown) == 0x58);
    struct Shapes { uint8_t *all; uint32_t many; };
    if (in<int32_t>(self, SHOWN) <= 0) return;
    const auto mesh = [self]() -> const Look & { return *in<const Look *>(self, MESH_OF); };
    void *const device = at<void *>(DEVICE);
    const uint32_t texture = of(0xcc1c60, *in<void **>(self, TEXTURE));
    const uint32_t look = mesh().colour, one = 1, none = 0;
    uint32_t state[8];
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    const uint32_t begun = tell(0x499160, state, &look, &one, &none, u, u, u, u, u, u, u, u, u, u, u, u, u);
    ask(device, DRAWS_WITH, texture, begun);
    of(0xcd6480, (void *)(uintptr_t)ITS_STATS);
    const int32_t size = mesh().corners * FLOATS;
    int32_t next = 0;
    const auto each_shown = [&](int32_t most, auto put) {   // (one more is passed by at the end of a full lot: the last one put)
        for (int32_t i = 0; next < in<int32_t>(self, MANY); next++) {
            const uint32_t which = in<const uint32_t *>(self, WHICH)[next];
            const Thing &its = (*called<const Thing **>(0xcec500))[which];
            if (!its.is_shown) continue;
            put(its);
            if (++i >= most) break;
        }
        next++;
    };
    for (int32_t left = in<int32_t>(self, SHOWN); left > 0;) {
        const int32_t many = lesser(left, in<int32_t>(self, AT_ONCE));
        const uint32_t indices = mesh().indices * many, corners = mesh().corners * many;
        Buffer all = {((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(corners, CORNERS_KIND, 3), corners};
        const Shapes &shapes = *in<const Shapes *>(self, SHAPES);
        const uint32_t shape = of(0xce9630, (const uint8_t *)(uintptr_t)((uint32_t)(uintptr_t)shapes.all + shapes.many * 0x10 - 0x10));
        void *const triangles = in<void *>(tell<void *>(0xcef8f0, called<void *>(0xcefbb0), shape), 4);
        const bool are_there = all.filled<uint32_t>([&](uint32_t *to) {
            each_shown(many, [&](const Thing &its) {
                tell(0xce9b30, self, to, its.place, its.colour, its.more[0], its.more[1]);
                to += size;
            });
        });
        if (are_there) shown_once(shape_of(LISTS, all.its, triangles, indices), ITS_STATS, 1);
        else each_shown(many, [](const Thing &) {});
        all.released();
        left -= many;
    }
}

// ---- 0x45c520 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall slider_pressed(uint8_t *self, uint32_t button, uint32_t) {   // one step up or down, no further than the ends: what is past them is put right
    g_repeats_zzzzzo++;
    enum : uint32_t { SLIDERS = 0xe4, VALUE = 0xfc, SHOWN_AGAIN = 0xe4, FIRST_BUTTON = 0x4089a00 };
    enum : int32_t { LEAST = 0x20, MOST = 0xfe };
    static const uint32_t MOVES[2][2][2] = {{{0x8d85c0, 0x8d6fc0}, {0x8d8b40, 0x8d7580}}, {{0x8d9060, 0x8d7ac0}, {0x8d9600, 0x8d8080}}};   // of each slider, two that go up and down
    int32_t values[2];
    for (uint32_t i = 0; i < 2; i++) values[i] = ask<int32_t>(in<void *>(self, SLIDERS + i * 4), VALUE);
    const uint32_t which = button - FIRST_BUTTON;
    if (which >= 8) return false;
    const int32_t value = values[which / 4];
    const bool is_down = which % 2;
    const int32_t step = is_down ? value - 1 < LEAST ? value - LEAST : 1 : value + 1 > MOST ? MOST - value : 1;
    tell(MOVES[which / 4][which / 2 % 2][is_down], called<void *>(0x40a090), step);
    ask(self, SHOWN_AGAIN);
    return true;
}

// ---- 0x71e6c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall shapes_meet(uint8_t *self, void *one, void *other, uint32_t how) {   // whether two do, by what kind each is; the one of the lesser kind is asked about first
    g_repeats_zzzzzo++;
    enum : uint32_t { KIND = 0x30, WHICH = 0xa4, KINDS = 6, NEVER_MEETS = 3, SOLID = 4 };
    static const uint32_t MEET[KINDS][KINDS] = {
        {0, 0x71d0a0, 0x71d0f0, 0, 0x71d140, 0x71d190}, {0, 0x71d1e0, 0x71d250, 0, 0x71d520, 0x71d590}, {0, 0, 0x71d2c0, 0, 0x71d670, 0x71d600}, {}, {0, 0, 0, 0, 0x71d330, 0x71d3d0}, {0, 0, 0, 0, 0, 0x71d480},
    };
    const uint32_t its = ask(one, KIND);
    if (its >= KINDS || its == NEVER_MEETS) return false;
    const uint32_t others = ask(other, KIND);
    if (others >= KINDS || others == NEVER_MEETS) return false;
    if (!its && !others) return in(one, WHICH) == in(other, WHICH);
    const bool is_turned = its > others;
    const uint32_t meet = is_turned ? MEET[others][its] : MEET[its][others];
    if (is_turned) {
        void *const first = one;
        one = other, other = first;
        how = (uint8_t)how ^ 1;
    }
    if (its >= SOLID && others >= SOLID) return tell<uint8_t>(meet, self, one, other, how, 0u);
    return tell<uint8_t>(meet, self, one, other, how);
}

// ---- 0x61ffe0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall message_added(uint8_t *self, void *message) {   // the oldest of them gone, with a sound
    g_repeats_zzzzzo++;
    enum : uint32_t { MESSAGES = 0x40, ROOM = 0x44, NEXT = 0x48, SHOWN_IN = 0x50, WAITING = 0x54, MESSAGE_SIZE = 0x14, MOST_WAITING = 0x30, ALERT = 0x12f88dc };
    const float LOUDNESS = 0.5f;
    if (++in<int32_t>(self, WAITING) > (int32_t)MOST_WAITING) in(self, WAITING) = MOST_WAITING;
    const auto next = [self] { return in<uint8_t *>(self, MESSAGES) + in<int32_t>(self, NEXT) * MESSAGE_SIZE; };
    deleted(in<void *>(in<void *>(next(), 4), 0xc));
    uint8_t *kept = next();
    forget(kept);
    refer(kept, called<uint8_t *>(0x805750));   // (to nothing, for now)
    kept = next();
    forget(kept);
    refer(kept, of<uint8_t *>(0x805700, message));
    if (++in(self, NEXT) == in(self, ROOM)) in(self, NEXT) = 0;
    tell(0x61ef90, in<void *>(self, SHOWN_IN), 1u);
    void *const room = memory(0x64);
    Sound *const sound = room ? tell<Sound *>(0x47cee0, room, 0u, 2u, at(ALERT), 0u) : nullptr;
    sound_named(sound, "Message alert");
    sound->is_kept = sound->is_begun = 1;
    if (!sound->kind) sound->is_single = 1;
    else if (!sound->is_marked) {
        tell(0xce4770, sound->settings, sound->settings + 0x50);
        sound->is_marked = 1;
        sound->from_start = 0;
    }
    sound->loudness = LOUDNESS;
    field<float>(sound->settings, 0x58) = loudness_of(sound->kind, LOUDNESS);
    of(0x61f3f0, in<void *>(self, SHOWN_IN));
}

// ---- 0x854330 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct SizePools {   // for so many things in a row: each number has blocks of its own, and a list of the rows that are free
    struct Pool {
        int32_t in_block;
        uint8_t **blocks;
        int32_t blocks_many;
        uint8_t **unused;
        int32_t unused_many;
    } *all;
    int32_t many;
};
template <uint32_t SIZE, uint32_t GROWN, uint32_t MADE, uint32_t ENDED> uint8_t *row_taken(SizePools *self, int32_t row) {
    const uint32_t BLOCK = 0x1000;
    const int32_t before = self->many;
    if (row >= before) {
        tell(GROWN, self, row + 1);
        if (!before) self->all[0] = {};
        for (int32_t i = larger(before, 1); i <= row; i++) self->all[i] = {larger(BLOCK / (row * SIZE), 1), nullptr, 0, nullptr, 0};   // (by the largest of the new ones, not by its own)
    }
    if (row <= 0) return nullptr;
    SizePools::Pool &pool = self->all[row];
    if (pool.unused_many <= 0) {
        const int32_t blocks_many = pool.blocks_many + 1;
        uint8_t **const old = pool.blocks;
        pool.blocks = (uint8_t **)room_for_many(blocks_many * 4);
        for (int32_t i = 0; i < pool.blocks_many; i++) pool.blocks[i] = old[i];
        freed(old);
        freed(pool.unused);
        pool.unused = (uint8_t **)room_for_many(pool.in_block * blocks_many * 4);
        for (int32_t k = blocks_many - 1; k >= pool.blocks_many; k--) {
            const uint32_t things = pool.in_block * row;
            uint32_t *const room = (uint32_t *)room_for_many(things * SIZE + 4);
            if (room) {
                *room = things;
                ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, SIZE, things, MADE, ENDED);
            }
            pool.blocks[k] = room ? (uint8_t *)(room + 1) : nullptr;
            for (int32_t i = pool.in_block - 1; i >= 0; i--) pool.unused[pool.unused_many++] = (uint8_t *)inside(pool.blocks[k], i * row * SIZE);
        }
        pool.blocks_many = blocks_many;
    }
    return pool.unused[--pool.unused_many];
}
uint8_t *__thiscall lines_taken(SizePools *self, int32_t row) {
    g_repeats_zzzzzo++;
    return row_taken<0x30, 0x84e420, 0x8542f0, 0x8535c0>(self, row);
}

// ---- 0x8ff790 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall drops_taken(SizePools *self, int32_t row) {
    g_repeats_zzzzzo++;
    return row_taken<0x5c, 0x8fe030, 0x9060b0, 0x90a150>(self, row);
}

// ---- 0x809210 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall read_on(uint8_t *self, uint8_t *to, int32_t size) {   // from where it is; whole blocks straight to where they go, the last part of one from the block kept here
    g_repeats_zzzzzo++;
    enum : int32_t { BLOCK = 0x8000 };
    struct Reader { void *file; int32_t at, first, end, size; uint8_t held[BLOCK]; } &its = *(Reader *)self;
    const auto ended = [&its] {
        its.at = its.size;
        return false;
    };
    const auto gone_to = [&its](int32_t place) { tell(0xbe4090, its.file, place); };
    const auto gone_there = [&] {
        void *const file = its.file;
        const int32_t place = its.at;
        if (place != of<int32_t>(0xbe40b0, file)) gone_to(place);
    };
    const auto reads = [&its](uint8_t *into, int32_t many) { return tell<int32_t>(0xbe5020, its.file, into, many); };
    const auto passed = [&](int32_t many) { to += many, size -= many, its.at += many; };
    const auto from_held = [&](int32_t many) { memcpy(to, its.held + (its.at - its.first), many); };
    if (its.at <= its.end && its.at >= its.first) {
        const int32_t many = its.end - its.at;
        from_held(many);
        passed(many);
    } else {
        const int32_t to_next = BLOCK - its.at % BLOCK;
        if (to_next <= size) {
            gone_to(its.at);
            if (!reads(to, to_next)) return ended();
            passed(to_next);
        } else if (to_next < BLOCK) {   // (all of it is in one block, but not at its start)
            its.first = its.at + to_next - BLOCK;
            gone_to(its.first);
            if (!reads(its.held, BLOCK)) return ended();
            its.end = its.first + BLOCK;
            from_held(size);
            its.at += size;
            return true;
        }
    }
    if (size >= BLOCK) {
        gone_there();
        const int32_t many = size / BLOCK * BLOCK;
        if (!reads(to, many)) return ended();
        passed(many);
    }
    if (size <= 0) return true;
    gone_there();
    const int32_t many = lesser(BLOCK, its.size - its.at);
    if (!reads(its.held, many) || many < size) return ended();
    its.first = its.at;
    its.end = its.at + many;
    from_held(size);
    its.at += size;
    return true;
}

// ---- 0x723c20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall map_begun(uint8_t *self, uint8_t *of_what) {   // cut into parts of sixteen squares by sixteen, each of which refers to the same
    g_repeats_zzzzzo++;
    enum : uint32_t { LAST_X = 0x5c, LAST_Z = 0x5d, WIDE = 0x60, HIGH = 0x64, MAPS = 0x68, STEP = 16 };
    struct Part { uint8_t what[0x14], x, z, to_x, to_z; uint8_t unknown[0x34]; };
    struct Map { uint8_t what[0x14]; Part *parts; uint32_t unknown; float far_; };
    static_assert(sizeof(Part) == 0x4c && sizeof(Map) == 0x20);
    struct Maps { Map *all; int32_t room, many; } &maps = in<Maps>(self, MAPS);
    if (maps.many == maps.room) tell(0x7231b0, &maps, maps.many + 0x10);
    Map &map = maps.all[maps.many++];
    refers_as(map.what, of_what);
    const uint32_t many = in(self, WIDE) * in(self, HIGH);
    uint32_t *const room = (uint32_t *)room_for_many(many * sizeof(Part) + 4);
    if (room) {
        *room = many;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, sizeof(Part), many, 0x7259c0, 0x725a20);
    }
    map.parts = room ? (Part *)(room + 1) : nullptr;
    map.unknown = 0;
    map.far_ = 20;
    uint32_t which = 0;
    const auto until = [](uint8_t from, uint8_t last) {
        const uint8_t to = from + STEP - 1;
        return to < last ? to : last;
    };
    for (int32_t z = 0; z < in<int32_t>(self, HIGH); z++)
        for (int32_t x = 0; x < in<int32_t>(self, WIDE); x++) {
            Part &part = map.parts[which++];
            part.x = x * STEP, part.z = z * STEP;
            part.to_x = until(x * STEP, self[LAST_X]);
            part.to_z = until(z * STEP, self[LAST_Z]);
            refers_as(part.what, of_what);
        }
}

// ---- 0x801fe0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall park_looked_at(Saved *file, uint8_t is_made_to_do, uint32_t *extras, int32_t *version, uint8_t *is_bad) {   // from its start: whether it can be opened here
    g_repeats_zzzzzo++;
    enum Found : uint32_t { NOTHING, OLD, BAD, HAS_EXTRAS, NEEDS_EXTRAS };
    enum : uint32_t { OURS = 0x130ac28, ARE_OURS_KNOWN = 0x130ac24, IS_LET_OFF = 0x1103ba0 };
    enum : int32_t { EXTRAS = 0x60, FIRST_EXTRAS = 2, MOST_THINGS = 0x4000 };
    struct Start { uint32_t unknown[4]; int32_t kind, unknown14, many, unknown1c[3]; uint32_t has[3], needs[3]; int32_t made_with, made_for, more[2]; };
    static_assert(offsetof(Start, kind) == 0x10 && offsetof(Start, many) == 0x18 && offsetof(Start, has) == 0x28 && offsetof(Start, needs) == 0x34 && offsetof(Start, made_with) == 0x40);
    const auto ours = [] {
        if (!at<uint8_t>(ARE_OURS_KNOWN)) of(0x80a7f0, (void *)OURS);   // (found out once)
        return at(OURS);
    };
    if (extras) *extras = 0;
    if (version) *version = 0;
    if (is_bad) *is_bad = false;
    Start *const start = of<Start *>(0x801e30, file);
    const auto is_in = [](const uint32_t (&bits)[3], int32_t i) { return i < EXTRAS && bits[i / 32] >> i % 32 & 1; };
    const auto is_either = [&](int32_t i) { return is_in(start->has, i) || is_in(start->needs, i); };
    uint32_t found = NOTHING;
    if (!start || start->kind == -1) {
        found = BAD;
        if (is_bad) *is_bad = true;
    } else {
        if (!start->kind) found = OLD;
        else if (start->kind > 0) {
            ours();
            const int32_t many = larger(FIRST_EXTRAS, start->many);
            if (start->made_with >= FIRST_EXTRAS) found = HAS_EXTRAS;
            if (extras)
                for (int32_t i = 0; i < many; i++)
                    if (is_either(i)) *extras |= 1u << i % 32;
            if (version) *version = lesser(start->made_with, start->made_for);
            for (int32_t i = 0; i < many; i++) {
                if (i < FIRST_EXTRAS && at(OURS) >> i & 1) continue;
                if (is_in(start->needs, i)) {
                    found = NEEDS_EXTRAS;
                    break;
                }
                if (is_in(start->has, i)) found = HAS_EXTRAS;
            }
            if (start->made_for >= FIRST_EXTRAS) found = NEEDS_EXTRAS;
        }
        const int32_t place = file->at;
        const int32_t things = file->next<int32_t>();
        file->at = place;
        if (things >= MOST_THINGS) {
            found = BAD;
            if (is_bad) *is_bad = true;
        }
    }
    if (is_made_to_do && (found == HAS_EXTRAS || found == NEEDS_EXTRAS)) {
        uint32_t all = 0;
        for (int32_t i = 0; i < start->many; i++)
            if (is_either(i)) all |= 1u << i % 32;
        if (((uint8_t(__fastcall *)(int32_t, uint32_t, int32_t))0x7fb420)(start->kind, all, larger(start->made_with, start->made_for))) {
            const int32_t place = file->at;
            if (!of<uint8_t>(0x8001b0, file)) {
                found = NOTHING;
                if (extras) *extras &= ours();
                if (version) *version &= ours();
            }
            file->at = place;
        }
    }
    destroyed(start);
    return at<uint8_t>(IS_LET_OFF) ? (uint32_t)NOTHING : found;
}

// ---- 0x7f0d00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall heap_made(uint8_t *self, const uint32_t *const &ways) {   // the last of all by these ways of comparing at the top, and so down each branch
    g_repeats_zzzzzo++;
    enum : uint32_t { MANY = 8, WAYS_MANY = 12, COMPARES = 0x10f0668 };
    uint8_t **const all = in<uint8_t **>(self, 0);
    const auto is_after = [&ways](uint8_t *one, uint8_t *other) {   // (those alike in every way: by where they are)
        for (uint32_t i = 0; i < WAYS_MANY; i++)
            if (const int32_t way = ((int32_t(__fastcall *)(void *, void *))(uintptr_t)at(COMPARES + ways[i] * 4))(one, other)) return way > 0;
        return (int32_t)((uint32_t)(uintptr_t)one - (uint32_t)(uintptr_t)other) > 0;
    };
    const int32_t many = in<int32_t>(self, MANY);
    for (int32_t i = many - 1; i >= 0; i--) {
        uint8_t *const its = all[i];
        int32_t at_ = i;
        for (int32_t next; (next = at_ * 2 + 1) < many; at_ = next) {
            if (next + 1 < many && !is_after(all[next], all[next + 1])) next++;
            if (!is_after(all[next], its)) break;
            all[at_] = all[next];
        }
        all[at_] = its;
    }
}

// ---- 0xc303c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall textures_ordered(uint8_t *self, uint32_t *order) {   // the largest first, those of one size as they come; those of no size last
    g_repeats_zzzzzo++;
    enum : uint32_t { PAGES = 0x14, PAGES_NOW = 0x14, PAGES_MANY = 0x1c, PAGE_SIZE = 0x18, TEXTURES = 0x13e69b8, MANY = 0x13e69bc };
    struct Texture { uint32_t size; int32_t kind; uint32_t unknown; };
    if (!order) return;
    const auto many = [] { return at<int32_t>(MANY); };
    const auto texture = [](int32_t i) -> const Texture & { return at<const Texture *>(TEXTURES)[i]; };
    const auto pages = [self] { return ask<uint8_t *>(in<void *>(self, PAGES), PAGES_NOW); };
    if (!pages()) {
        for (int32_t i = 0; i < many(); i++) order[i] = i;
        return;
    }
    uint32_t *const sizes = (uint32_t *)room_for_many(many() * 4 + 4);
    int32_t sizes_many = 0;
    for (int32_t i = 0; i < many(); i++) {
        const uint32_t size = texture(i).size;
        if (texture(i).kind == -1) continue;
        int32_t k = 0;
        while (k < sizes_many && sizes[k] != size) k++;
        if (k == sizes_many) sizes[sizes_many++] = size;
    }
    for (int32_t i = 1; i < sizes_many; i++) {
        const uint32_t size = sizes[i];
        int32_t k = i;
        for (; k && sizes[k - 1] < size; k--) sizes[k] = sizes[k - 1];
        sizes[k] = size;
    }
    uint8_t *const now = pages();
    const int32_t pages_many = in<int32_t>(now, PAGES_MANY);
    uint32_t *const filled = (uint32_t *)room_for_many(pages_many * 4);
    memset(filled, 0, pages_many * 4);
    for (int32_t s = 0; s < sizes_many; s++)
        for (int32_t i = 0; i < many(); i++) {
            const uint32_t size = texture(i).size;
            if (texture(i).kind == -1 || size != sizes[s]) continue;
            for (int32_t page = 0; page < pages_many; page++)   // (which page it would fit in is worked out, but nothing comes of it)
                if (filled[page] + size < in(now, PAGE_SIZE)) {
                    filled[page] += size;
                    break;
                }
            *order++ = i;
        }
    freed(filled);
    for (int32_t i = 0; i < many(); i++)
        if (texture(i).kind == -1) *order++ = i;
    freed(sizes);
}

// ---- 0x8d9ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall list_written(uint8_t *self, uint8_t *of_what, uint8_t *file) {   // with a sum of all that is in it
    g_repeats_zzzzzo++;
    enum : uint32_t { LIST_AT = 0x28, SUM = 0x10, KEY = 0x14, ITS_SIZE = 20 };
    struct Item { uint32_t first, second, third, unknown[2]; const uint32_t *place; };
    struct List { uint32_t many, unknown; const Item *const *all; };
    const auto written = [file](const void *what, uint32_t size) {
        tell(0xbe4060, file, what, size);
        for (uint32_t i = 0; i < size; i++) {   // (each byte is a part of the sum, by a key that it changes)
            uint16_t &key = in<uint16_t>(file, KEY);
            const uint8_t hidden = ((const uint8_t *)what)[i] ^ key >> 8;
            in(file, SUM) += hidden;
            key = (uint16_t)(0x58bf - (hidden + key) * 0x3193);
        }
    };
    const List &list = *in<const List *>(of_what, in(self, LIST_AT));
    const uint32_t size = list.many * ITS_SIZE + 4;
    written(&size, 4);
    written(&list.many, 4);
    for (uint32_t i = 0; i < list.many; i++) {
        const Item &its = *list.all[i];
        const uint32_t place[2] = {its.place[0], its.place[1]}, first = its.first, second = its.second, third = its.third;
        written(place, 8);
        written(&first, 4);
        written(&second, 4);
        written(&third, 4);
    }
}

// ---- 0xbc2ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall models_laid_out(uint8_t *self, uint32_t to, uint32_t from, uint32_t until) {   // where in one room each model's parts are to be; the end of it all
    g_repeats_zzzzzo++;
    enum : uint32_t { BONES = 0x34, MODELS = 0x38, BLENDS = 0x3c, LINE = 0x1d5 };
    struct Part { void *corner; uint32_t triangles_many; uint16_t indices, corners; uint32_t unknown[2]; uint32_t corners_at, triangles_at; void *skin; };
    struct Look { uint16_t unknown, first, second, unknown6; uint32_t first_at, second_at; };
    struct Model { uint16_t looks_many, parts_many; uint32_t unknown, looks_at, parts_at, bones_at; };
    struct Blend { uint32_t size; uint32_t unknown; uint16_t many, unknowna; uint32_t unknownc, place; };
    static_assert(sizeof(Part) == 0x20 && sizeof(Look) == 0x10 && sizeof(Model) == 0x14 && offsetof(Blend, place) == 0x10);
    for (uint32_t i = from; i < until; i++) {
        Model &model = in<Model *>(self, MODELS)[i];
        if (model.bones_at) {
            model.bones_at = to;
            to += (*in<const uint32_t *>(self, BONES) + 31) / 32 * 4;
        }
        model.parts_at = to;
        to = (to + model.parts_many * sizeof(Part) + 15) & ~15u;
        for (int32_t k = 0; k < model.parts_many; k++) {
            Part &part = ((Part *)(uintptr_t)model.parts_at)[k];
            if (part.corners) {
                part.corners_at = to;
                to += of(0xbd4060, part.corner) * part.corners;
            }
            if (part.triangles_many) {
                part.triangles_at = to;
                to += part.indices * part.triangles_many * 2;
            }
            to = (to + 3) & ~3u;
            freed(part.skin);
            part.skin = nullptr;
            if (!part.triangles_many) continue;
            const auto skinned = [&part](void *into) {
                return ((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, void *, uint32_t, void *))0xbf3ba0)(part.corners_at, part.corners, part.triangles_at, part.triangles_many, part.corner, 1, into);
            };
            part.skin = ((void *(__fastcall *)(uint32_t, const char *, uint32_t))0xbce020)(skinned(nullptr), words(0xfa0074), LINE);
            skinned(part.skin);
        }
        model.looks_at = to;
        to += model.looks_many * sizeof(Look);
        for (int32_t k = 0; k < model.looks_many; k++) {
            Look &look = ((Look *)(uintptr_t)model.looks_at)[k];
            look.first_at = to;
            to += look.first * 4;
            look.second_at = to;
            to += look.second * 4;
        }
        if (Blend *const blend = in<Blend **>(self, BLENDS)[i]) {
            blend->place = to;
            to += blend->many * blend->size;
        }
    }
    return to;
}

// ---- 0xc3ad70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sections_read(uint8_t *self, void *relocates, int32_t which, uint32_t to, void *rooms) {   // an archive's: all of them into rooms made here, or one part's as they are
    g_repeats_zzzzzo++;
    enum : uint32_t { SECTIONS_MANY = 9, OWN_FIRST = 6, NAME = 0x24, READER = 0x28, MANY = 0x2c, VERSION = 0x60, SECTIONS = 0x6c, ROOM_MADE = 4, HAS_ENDS = 5, NUMBERS = 2, OTHER_WAY_ROUND = 0x13d0df2 };
    struct Room { uint32_t size, unknown; void *its; uint32_t place; };
    struct Section { uint32_t many, shared; const uint32_t *of_each; Room *rooms; uint32_t unknown[2]; };
    static_assert(sizeof(Section) == 0x18);
    const int32_t ALL = -1;
    if (which < ALL || which >= in<int32_t>(self, MANY)) return;
    const auto gone = [](Room &room) {
        if (room.its) of(0xc30fc0, room.its);
        room.its = nullptr;
    };
    for (int32_t s = 0; s < (int32_t)SECTIONS_MANY; s++) {
        const Section &section = in<const Section *>(self, SECTIONS)[s];
        const uint32_t kind = 1u << (which == ALL ? s : larger(OWN_FIRST, s));
        if (!section.many) continue;
        uint32_t first = 0, many = section.shared;
        if (which != ALL) {
            first = section.shared;
            if (in(self, VERSION) == HAS_ENDS) {
                many = section.of_each[which];
                for (int32_t i = 0; i < which; i++) first += section.of_each[i];
            } else many = section.many - first;
        }
        for (uint32_t i = 0; i < many; i++) {
            Room &room = section.rooms[first + i];
            if (!room.size) continue;
            room.place = to;
            gone(room);
            if (which != ALL) tell(0xc311c0, relocates, &room.its, room.size, kind);
            else {
                room.its = ask<void *>(rooms, ROOM_MADE, kind, room.size);
                if (room.its) {
                    void *const reader = in<void *>(in<void *>(self, READER), 8);
                    tell(0xc53340, reader, of(0xc51360, reader), room.its, room.size, 0u, 0u, 0u);
                } else {
                    Block &name = in<Block>(self, NAME);
                    if (name->room <= name->length || name->bytes[name->length]) tell(0xbd02b0, &name, name->length);
                    name->bytes[name->length] = 0;
                    ((void(__cdecl *)(const char *, const char *))0xc34850)(words(0xfb0ce8), name->bytes);
                }
            }
            to += room.size;
        }
    }
    const auto is_turned = [] { return at<uint8_t>(OTHER_WAY_ROUND) != 0; };
    if (!is_turned()) return;
    struct Number { uint32_t unknown[2]; uint16_t kind, many; uint32_t unknownc, value; };
    static_assert(sizeof(Number) == 0x14);
    const Room &numbers = in<const Section *>(self, SECTIONS)[NUMBERS].rooms[1];
    for (uint32_t i = 0; i < numbers.size / sizeof(Number); i++) {
        Number &its = ((Number *)numbers.its)[i];
        its.kind = __builtin_bswap16(its.kind);
        its.many = __builtin_bswap16(its.many);
        its.value = __builtin_bswap32(its.value);
    }
}

// ---- 0x875880 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall next_beneath(uint8_t *self, uint32_t from, uint32_t way, int32_t after, uint8_t is_any, uint32_t *height, uint8_t *is_land) {   // the next thing under a square that a ray meets, or else the land
    g_repeats_zzzzzo++;
    enum : uint32_t { X = 0x74, Z = 0x78, THINGS = 0x7c, MANY = 0x80, SHAPE = 0x9c, TURN = 0xac, LAND = 0x54, IS_FLOOR = 1 << 8, HAS_HOLES = 1 << 10, ACROSS_MANY = 3 };
    struct Thing { uint8_t *its; uint32_t unknown; int32_t above; };
    struct Square { uint32_t holes, unknown; uint32_t height, unknownc[2]; };
    struct Shape { uint32_t unknown, flags, unknown8[2]; int32_t wide; uint32_t unknown14; const Square *squares; };
    static_assert(offsetof(Shape, squares) == 0x18);
    const auto thing = [self](int32_t i) -> const Thing & { return in<const Thing *>(self, THINGS)[i]; };
    for (int32_t i = after + 1; i < in<int32_t>(self, MANY); i++) {
        if (thing(i).above >= 0 || !tell<uint8_t>(0x8752e0, self, thing(after).its, thing(i).its)) continue;
        int32_t x, z;
        tell(0x827530, thing(i).its + SHAPE, in(self, X), in(self, Z), &x, &z);
        const auto shape = [&]() -> const Shape & { return *in<const Shape *>(thing(i).its, SHAPE); };
        const auto square = [&]() -> const Square & { return shape().squares[shape().wide * z + x]; };
        if (shape().flags & HAS_HOLES) {
            const Shape &its = shape();
            int32_t hole_x, hole_z;
            tell(0x8750c0, self, from, way, in(thing(i).its, TURN), &hole_x, &hole_z);
            if (!(its.squares[its.wide * z + x].holes >> (hole_x + (hole_z + 1) * ACROSS_MANY & 31) & 1)) continue;
        }
        if (!is_any && !(shape().flags & IS_FLOOR)) return false;   // (what is under it is not looked at)
        const uint32_t more = square().height;
        *height = of(0x827930, thing(i).its) + more;
        *is_land = false;
        return true;
    }
    uint8_t *const world = ready(called<uint8_t *>(0x40a090));
    uint32_t ground, slope;
    tell(0x8bcf80, in<void *>(world, LAND), (uint32_t)self[X], (uint32_t)self[Z], &ground, &slope);
    const uint32_t its_height = ((uint32_t(__stdcall *)(uint32_t))0x85cae0)(ground);
    if (tell<uint8_t>(0x71be20, called<void *>(0x40a010), ground, slope, (uint32_t)self[X], (uint32_t)self[Z])) return false;
    *height = its_height;
    *is_land = true;
    return true;
}

// ---- 0x5f2b20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall layout_ended(uint8_t *self) {
    g_repeats_zzzzzo++;
    enum : uint32_t { ROWS = 0x9c, ROWS_MANY = 0xa0, PLACES = 0xa4, SIZES = 0xb0, REFERS = 0x48, REFERENCE_NEXT = 0x1c, CELLS = 0x40, CELL_SIZE = 0x1c };
    in(self, 0) = 0xf3fdc4, in(self, 4) = 0xf3fdc0;
    const auto emptied = [](void *&room) {
        if (room) freed(room);
        room = nullptr;
    };
    for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++)
        if (void **const row = in<void ***>(self, ROWS)[i]) {
            emptied(*row);
            destroyed(row);
        }
    for (const uint32_t room : (const uint32_t[]){SIZES, PLACES, ROWS}) emptied(in<void *>(self, room));
    for (int32_t i = 2; i >= 0; i--) reference_ended(&in(self, REFERS + i * REFERENCE_NEXT));
    if (uint8_t *const cells = in<uint8_t *>(self, CELLS)) {
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(cells, CELL_SIZE, in(cells - 4, 0), 0x5f1f10);
        freed(cells - 4);
        in(self, CELLS) = 0;
    }
    of(0x800940, self);
}

// ---- 0x826a80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall waiting_ended(uint8_t *self) {   // the first of the attraction's parts that is of the right kind is told
    g_repeats_zzzzzo++;
    enum : uint32_t { ITS = 0x18, OTHER = 0x14, PARTS_MANY = 0x13c, TOLD = 0x130b588 };
    if (uint8_t *const attraction = part_of(self + ITS, ATTRACTION))
        for (int32_t i = 0; i < in<int32_t>(attraction, PARTS_MANY); i++) {
            uint32_t room[5];
            uint8_t *const part = part_of(tell<uint8_t *>(0x664810, attraction, room, i) + 4, TOLD);
            reference_ended(room);
            if (!part) continue;
            of(0x825b60, part);
            break;
        }
    reference_ended(&in(self, OTHER));
    reference_ended(&in(self, 0));
}

// ---- 0xa1f550 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tool_ended(uint8_t *self) {
    g_repeats_zzzzzo++;
    enum : uint32_t { FLAGS = 0x2c, IS_SHOWN = 1, PART = 0x40, TEXTS = 0x48, SHAPES = 0x60, NAMES = 0x78, OWNED = 0xa8, IS_GUESTS = 0xa4, LAST_NAME = 0xb4, SHOWN = 0x1342708, GUESTS = 0x12f83f0, GUESTS_FLAGS = 0x94, ARE_SHOWN = 0x800000 };
    struct NamedText { Block text; uint32_t unknown; Node link; };
    tables_set(self, {{0, 0xf881a8}, {4, 0xf881a4}, {PART, 0xf8819c}});
    if (in(self, FLAGS) & IS_SHOWN) {
        tell(0xa1f840, at<void *>(SHOWN), self);
        if (self[IS_GUESTS] && at<void *>(GUESTS)) in(at<void *>(GUESTS), GUESTS_FLAGS) &= ~ARE_SHOWN;
    }
    of(0xa1cda0, self);
    const auto all_gone = [self](uint32_t list, auto gone) {
        for (Node *one; (one = in<Node *>(self, list)) && one->next;) {
            unlink(one);
            if (one->value) {
                gone(one->value);
                destroyed(one->value);
            }
            destroyed(one);
        }
    };
    all_gone(TEXTS, [](void *its) {
        NamedText *const named = (NamedText *)its;
        unlink(&named->link);
        let_go(named->text);
    });
    all_gone(SHAPES, [](void *its) { of(0xa1eba0, its); });
    for (uint32_t i = 0; i < 2; i++) deleted(in<void *>(self, OWNED + i * 4));
    let_go(in<Block>(self, LAST_NAME));
    for (int32_t i = 1; i >= 0; i--) let_go(in<Block>(self, NAMES + i * 4));
    of(0xcd2b50, self + PART);
    of(0x800940, self);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x834260[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x86, 0xfc, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZZO::FirstWordTaken", 0x834260, first_0x834260, (&first_word_taken), &g_repeats_zzzzzo);
static const uint8_t first_0xce8330[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x34, 0x84, 0xc0, 0x57};
REWRITE("RepeatsZZZZZO::PooledDrawnAsIs", 0xce8330, first_0xce8330, (&pooled_drawn_as_is), &g_repeats_zzzzzo);
static const uint8_t first_0xce8760[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x34, 0x84, 0xc0};
REWRITE("RepeatsZZZZZO::PooledDrawnSeen", 0xce8760, first_0xce8760, (&pooled_drawn_seen), &g_repeats_zzzzzo);
static const uint8_t first_0x857090[] = {0x83, 0xec, 0x18, 0x8b, 0x54, 0x24, 0x1c, 0x53, 0x55, 0x56, 0x33, 0xdb, 0x8b, 0xe9};
REWRITE("RepeatsZZZZZO::PartsDrawnSeen", 0x857090, first_0x857090, (&parts_drawn_seen), &g_repeats_zzzzzo);
static const uint8_t first_0x96a630[] = {0x83, 0xec, 0x38, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x4f, 0x28, 0x89, 0x7c};
REWRITE("RepeatsZZZZZO::AllLooksDrawnStill", 0x96a630, first_0x96a630, (&all_looks_drawn_still), &g_repeats_zzzzzo);
static const uint8_t first_0xcecc40[] = {0x83, 0xec, 0x40, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x64, 0x85, 0xc0, 0x0f, 0x8e, 0x7f};
REWRITE("RepeatsZZZZZO::CopiesDrawn", 0xcecc40, first_0xcecc40, (&copies_drawn), &g_repeats_zzzzzo);
static const uint8_t first_0x45c520[] = {0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xe4, 0x00, 0x00, 0x00, 0x8b, 0x01, 0x57, 0xff, 0x90};
REWRITE("RepeatsZZZZZO::SliderPressed", 0x45c520, first_0x45c520, (&slider_pressed), &g_repeats_zzzzzo);
static const uint8_t first_0x71e6c0[] = {0x53, 0x56, 0x8b, 0x74, 0x24, 0x0c, 0x8b, 0x06, 0x57, 0x8b, 0xf9, 0x8b, 0xce, 0xff};
REWRITE("RepeatsZZZZZO::ShapesMeet", 0x71e6c0, first_0x71e6c0, (&shapes_meet), &g_repeats_zzzzzo);
static const uint8_t first_0x61ffe0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x3e, 0xc6, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZO::MessageAdded", 0x61ffe0, first_0x61ffe0, (&message_added), &g_repeats_zzzzzo);
static const uint8_t first_0x854330[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x3b, 0x16, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZO::LinesTaken", 0x854330, first_0x854330, (&lines_taken), &g_repeats_zzzzzo);
static const uint8_t first_0x8ff790[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x9b, 0x8d, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZO::DropsTaken", 0x8ff790, first_0x8ff790, (&drops_taken), &g_repeats_zzzzzo);
static const uint8_t first_0x809210[] = {0x51, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x04, 0x8b, 0x4b, 0x0c, 0x3b, 0xc1, 0x55, 0x56};
REWRITE("RepeatsZZZZZO::ReadOn", 0x809210, first_0x809210, (&read_on), &g_repeats_zzzzzo);
static const uint8_t first_0x723c20[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x4b, 0xc0, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZZO::MapBegun", 0x723c20, first_0x723c20, (&map_begun), &g_repeats_zzzzzo);
static const uint8_t first_0x801fe0[] = {0x83, 0xec, 0x14, 0x53, 0x8b, 0x5c, 0x24, 0x1c, 0x85, 0xdb, 0x55, 0x56, 0x57, 0x88};
REWRITE("RepeatsZZZZZO::ParkLookedAt", 0x801fe0, first_0x801fe0, (&park_looked_at), &g_repeats_zzzzzo);
static const uint8_t first_0x7f0d00[] = {0x83, 0xec, 0x1c, 0x8b, 0x41, 0x08, 0x48, 0x89, 0x4c, 0x24, 0x08, 0x89, 0x44, 0x24};
REWRITE("RepeatsZZZZZO::HeapMade", 0x7f0d00, first_0x7f0d00, (&heap_made), &g_repeats_zzzzzo);
static const uint8_t first_0xc303c0[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0x74, 0x24, 0x20, 0x85, 0xf6, 0x89, 0x4c, 0x24, 0x14};
REWRITE("RepeatsZZZZZO::TexturesOrdered", 0xc303c0, first_0xc303c0, (&textures_ordered), &g_repeats_zzzzzo);
static const uint8_t first_0x8d9ef0[] = {0x83, 0xec, 0x10, 0x8b, 0x41, 0x28, 0x8b, 0x4c, 0x24, 0x14, 0x53, 0x56, 0x8b, 0x74};
REWRITE("RepeatsZZZZZO::ListWritten", 0x8d9ef0, first_0x8d9ef0, (&list_written), &g_repeats_zzzzzo);
static const uint8_t first_0xbc2ef0[] = {0x51, 0x8b, 0x44, 0x24, 0x10, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x3b, 0xd8, 0x55, 0x8b};
REWRITE("RepeatsZZZZZO::ModelsLaidOut", 0xbc2ef0, first_0xbc2ef0, (&models_laid_out), &g_repeats_zzzzzo);
static const uint8_t first_0xc3ad70[] = {0x83, 0xec, 0x14, 0x57, 0x8b, 0x7c, 0x24, 0x20, 0x83, 0xff, 0xff, 0x8b, 0xd1, 0x89};
REWRITE("RepeatsZZZZZO::SectionsRead", 0xc3ad70, first_0xc3ad70, (&sections_read), &g_repeats_zzzzzo);
static const uint8_t first_0x875880[] = {0x83, 0xec, 0x18, 0x53, 0x55, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x34, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZO::NextBeneath", 0x875880, first_0x875880, (&next_beneath), &g_repeats_zzzzzo);
static const uint8_t first_0x5f2b20[] = {0x6a, 0xff, 0x68, 0x51, 0x6a, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZO::LayoutEnded", 0x5f2b20, first_0x5f2b20, (&layout_ended), &g_repeats_zzzzzo);
static const uint8_t first_0x826a80[] = {0x6a, 0xff, 0x68, 0x0b, 0xf0, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZO::WaitingEnded", 0x826a80, first_0x826a80, (&waiting_ended), &g_repeats_zzzzzo);
static const uint8_t first_0xa1f550[] = {0x6a, 0xff, 0x68, 0xf3, 0xaa, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZO::ToolEnded", 0xa1f550, first_0xa1f550, (&tool_ended), &g_repeats_zzzzzo);
