// More of the same kind: scenery ended with all that it kept, a show of fireworks loaded, a track's piece in hand looked at each time, cars put in
// place, a design read from a file, models drawn, pools of what is drawn with, what a shader is given, the characters that a font is to have.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzb;

struct Listed { Listed *next, *prev; void *its; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
struct Point { uint32_t x, y, z; };
// an array that begins with how many there are, each with an ender of its own
void array_ended(void *all, uint32_t size, uint32_t ender) {
    uint32_t *const start = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *start, ender);
    freed(start);
}
void *array_made(uint32_t many, uint32_t size, uint32_t maker, uint32_t ender) {
    uint32_t *const start = (uint32_t *)room_for_many(many * size + 4);
    if (!start) return nullptr;
    *start = many;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(start + 1, size, many, maker, ender);
    return start + 1;
}
uint8_t *the_ground() {   // made when it is first asked for
    const uint32_t GROUND = 0x1311650, TILE = 90;
    uint8_t *&ground = at<uint8_t *>(GROUND);
    if (!ground) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        made_known(ground);
        tell(0x8d41b0, ground, TILE, TILE);
    }
    uint8_t *const its = ground;
    made_known(its);
    return its;
}
// where a thing is looked up by its kind: the group shown, or any
uint32_t group_shown(void *kinds) { return in(kinds, 0x34); }
bool any_group() { return singleton<uint8_t *>(0x40e0b0)[0x14] != 0; }
bool room_found(void *places, uint32_t x, uint32_t z, uint32_t *y, uint32_t *angle, uint32_t group) {
    return tell<uint8_t>(0x843b20, places, x, z, y, angle, 0u, 0xfu, group, 0u, 0u, 0u, 0u) != 0;
}

// ---- 0x831700 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenery_ended(uint8_t *self) {
    g_repeats_zzzzzb++;
    enum : uint32_t { OWNER = 0x130ab8c, BY_OWNER = 0x174, LISTENERS = 0x1310ef8, CHANGES = 0x13ce668, NOTHING_KEPT = 0xf26ae0 };
    enum : uint32_t { FLAGS = 0x2c, SHARED = 0x6c, TREE = 0x74, IS_GROUND = 0x78, HOW = 0x7c, LIGHT = 0x84, OF = 0x8c, KIND = 0x9c, PARTS = 0x138, PARTS_MANY = 0x13c, SHAPES = 0x140, SHOWN = 0x15c, EFFECTS = 0x194, EFFECTS_MANY = 0x198, SPARE = 0x19c, SOUND = 0x1ac };
    struct Effect { uint8_t its[0x14]; void *playing; uint32_t more[4]; };
    static_assert(sizeof(Effect) == 0x28);
    static const uint32_t TABLES[][2] = {{0, 0xf76db8}, {4, 0xf76db4}, {0x40, 0xf76da8}, {0x64, 0xf76d8c}, {0x68, 0xf76d80}};
    tables_set(self, TABLES);
    const uint32_t ending = 0xf76aac;
    tell(0x8294a0, self, &ending);
    if (other<OWNER>(self, BY_OWNER)) {
        made_known(other<OWNER>(self, BY_OWNER));
        of(0x82e1b0, self + BY_OWNER);
    }
    if (self[FLAGS] & 1) of(0x829b70, self);
    for (int32_t i = 0; i < in<int32_t>(self, EFFECTS_MANY); i++) {
        const auto effect = [self, i]() -> Effect & { return in<Effect *>(self, EFFECTS)[i]; };
        if (!in(in<void *>(effect().its, 4), 0xc)) continue;
        if (effect().playing) of(0x9d5970, effect().playing);
        effect().playing = nullptr;
        ((Reference *)effect().its)->let_go();
    }
    deleted(in<void *>(self, SOUND));
    for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) deleted(in<void *>(in<void *>(in<uint8_t *>(self, PARTS) + i * 0x14, 4), 0xc));
    if (in(self, KIND) && !(in(self, HOW) >> 3 & 1)) {
        of(0x82b350, self);
        tell(0x876740, at<void *>(LISTENERS), self);
        tell(0x840660, singleton(0x841750), self);
    }
    tell(0x83fbc0, singleton(0x841750), self);
    if (void *const light = in<void *>(self, LIGHT)) {
        of(0x86a0d0, light);
        destroyed(light);
    }
    while (Listed *const one = or_none(in<Listed *>(self, SHOWN))) {
        unlink((Node *)one);
        destroyed(one->its);
        destroyed(one);
    }
    if (in(self, KIND)) {
        void *const object = in<void *>(in<void *>(self, OF), 0xc);
        if (object && in(self, FLAGS) >> 1 & 1) {
            uint8_t *const display = part_in(object, DISPLAY);
            if (*(uint32_t *)inside(display, 0xcc) && !(in(self, HOW) >> 7 & 1)) of(0x880f60, display);
        }
    }
    if (self[IS_GROUND]) tell(0x8bc450, in<void *>(the_ground(), 0x54), 0u);
    if (void *const tree = in<void *>(self, TREE)) {
        tell(0xafd9d0, at<void *>(CHANGES), tree);
        destroyed(in<void *>(self, TREE));
        in(self, TREE) = 0;
    }
    if (void *const shapes = in<void *>(self, SHAPES)) array_ended(shapes, 0x44, 0x82a670);
    const auto last_of = [self](uint32_t which, uint32_t size, uint32_t ender) {
        if (void *const all = in<void *>(self, which)) {
            array_ended(all, size, ender);
            in(self, which) = 0;
        }
    };
    if (void *const spare = in<void *>(self, SPARE)) {
        freed(spare);
        in(self, SPARE) = 0;
    }
    last_of(EFFECTS, sizeof(Effect), 0x82e850);
    reference_ended(&in(self, BY_OWNER));
    reference_ended(&in(self, 0x148));
    last_of(PARTS, 0x14, 0x40f730);
    reference_ended(&in(self, 0xb8));
    reference_ended(&in(self, 0x88));
    let_go(in<Block>(self, SHARED));
    of(0x4749e0, self + 0x64);
    of(0x48ca00, self + 0x40);
    of(0x800940, self);
}

// ---- 0x995810 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall show_loaded(uint8_t *self, const Block *path) {   // a show of fireworks from its file, each of its things put in the park; false when it is larger than the park
    g_repeats_zzzzzb++;
    enum : uint32_t { SHOW = 0x13417fc, WIDTH = 0x7c, DEPTH = 0x80, EMPTIED = 0xfc };
    enum : uint32_t { HELD = 0x188, THINGS = 0x190, THINGS_MANY = 0x194, IS_LOADED = 0x1a4, PRICES = 0x1f0 };
    struct Item { uint32_t unknown0, handle, unknown8[3], turned, height, colours, how, group; Point place; };
    static_assert(offsetof(Item, turned) == 0x14 && sizeof(Item) == 0x34);
    for (int32_t i = 0; i < in<int32_t>(self, THINGS_MANY); i++) deleted(in<void **>(self, THINGS)[i]);
    if (void *const held = in<void *>(self, HELD)) {
        of(0x995700, held);
        destroyed(held);
    }
    uint32_t loaded[5];   // a reference
    ((uint32_t * (__fastcall *)(uint32_t *, const Block *))0x803d30)(loaded, path);
    uint8_t *const show = part_in(in<void *>((void *)(uintptr_t)loaded[1], 0xc), SHOW);
    const uint8_t *const park = in<const uint8_t *>(the_ground(), 0x54);
    const int32_t width = in<int32_t>(show, WIDTH), depth = in<int32_t>(show, DEPTH), park_width = park[4], park_depth = park[5];
    const auto things_gone = [self] {
        if (void *const things = in<void *>(self, THINGS)) {
            freed(things);
            in(self, THINGS) = 0;
        }
    };
    if (width > park_width || width > park_depth || depth > park_width || depth > park_depth) {
        ask(show, 0, 1u);
        in(self, HELD) = 0;
        things_gone();
        in(self, THINGS_MANY) = 0;
        ask(self, EMPTIED);
        box_says(new_box(0), "FireworksTooBig");
        reference_ended(loaded);
        return false;
    }
    void *room = memory(0x44);
    in<void *>(self, HELD) = room ? tell<void *>(0x9d84f0, room, show) : nullptr;
    ask(show, 0, 1u);
    of(0x9d7200, in<void *>(self, HELD));
    const uint32_t many = in(in<void *>(self, HELD), 0x38);
    uint32_t price = 0;
    things_gone();
    if (many) in<void *>(self, THINGS) = room_for_many(many * 4);
    in(self, THINGS_MANY) = many;
    for (int32_t i = 0; i < in<int32_t>(self, THINGS_MANY); i++) {
        in<uint32_t *>(self, THINGS)[i] = 0;
        const Item &item = in<const Item *>(in<void *>(self, HELD), 0x34)[i];
        uint8_t *const kind = part_in(in<void *>((void *)(uintptr_t)item.handle, 0xc), DISPLAY);
        if (!kind) continue;
        uint8_t *const thing = tell<uint8_t *>(0x840d90, singleton(0x841750), kind, 0u, 0u, 0u);
        const Point place = item.place;
        tell(0x82fb30, thing, 0u, &place);
        tell(0x82ed70, thing, item.turned, item.height);
        tell(0x82eeb0, thing, item.colours);
        tell(0x82ef00, thing, item.how);
        tell(0x82ee40, thing, item.group, 0u);
        made_known(thing);
        of(0x82b5c0, thing);
        tell(0x82fc00, thing, 3u);
        in<void **>(self, THINGS)[i] = thing;
        price += in(in<void *>(thing, 0x9c), 0x3c);
    }
    deleted(in<void *>(self, PRICES));
    room = memory(0x120);
    void *const prices = room ? tell<void *>(0x6c3050, room, 0u, 0u, 0u) : nullptr;
    in<void *>(self, PRICES) = prices;
    tell(0x6c2e80, prices, price);
    self[IS_LOADED] = 1;
    reference_ended(loaded);
    return true;
}

// ---- 0xc4ea20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall shader_made(uint8_t *self, void *program, uint32_t effect, const uint8_t *textures, uint32_t what) {   // what a kind of shader is given: the names of its values, in what they are said, and from where
    g_repeats_zzzzzb++;
    enum What : uint32_t { MOVES = 1, LIT = 2, HAS_NORMAL = 4, HAS_COLOUR = 8, FIRST_TEXTURE = 0x10 };
    enum : uint32_t { OF_WORLD = 0x13e6ba8, OF_MOVING = 0x13e6bac, OF_LIGHT = 0x13e6b8c, OF_TEXTURE = 0x13e6b94, OF_ALL = 0x13e6ba4 };
    enum Size : uint32_t { TWO, THREE, FOUR, MATRIX };
    enum Source : uint32_t { WORLD = 0, TEXTURE = 5, CAMERA = 0xa, ENDING = 0xb };
    struct Stage { uint8_t kind, is_projected, more[9]; };
    const uint32_t STAGES = 4;
    struct Set { uint16_t handle, unknown; uint32_t many; void *all; };
    struct Field { uint16_t which, unknown, size, is_there; };
    struct Shader { uint32_t table, effect, unknown8; Set fields, more; uint32_t unknown24, unknown28; uint16_t handle, handle_foggy; };
    static_assert(sizeof(Stage) == 0xb && offsetof(Shader, handle) == 0x2c);
    Shader &to = *(Shader *)self;
    const Stage *const stages = (const Stage *)(textures + 0xd);
    to.effect = effect;
    to.fields = {0xffff, 0, 0, nullptr};
    to.more = {0xffff, 0, 0, nullptr};
    to.unknown8 = 0;
    to.table = 0xfb7160;
    to.unknown24 = to.unknown28 = 0;
    const uint32_t fields_many = (what & HAS_COLOUR ? 1 : 0) + (what & HAS_NORMAL ? 1 : 0);
    Field *const fields = fields_many ? (Field *)room_for_many(fields_many * sizeof(Field)) : nullptr;
    uint32_t n = 0;
    if (what & HAS_NORMAL) fields[n++] = {0, 0, 0, 1};
    if (what & HAS_COLOUR) fields[n++] = {1, 0, 1, 1};
    to.fields.all = fields;
    to.fields.many = fields_many;
    const auto is_used = [&](uint32_t stage) { return stages[stage].kind && what & FIRST_TEXTURE << stage; };
    uint32_t most = (what & LIT ? 1 : 0) + (what & MOVES ? 1 : 0) + 2;
    for (uint32_t i = 0; i < STAGES; i++) most += is_used(i);
    Block *const names = (Block *)array_made(most, sizeof(Block), 0x448170, 0x403de0);
    uint32_t *const sizes = (uint32_t *)room_for_many(most * 4), *const sources = (uint32_t *)room_for_many(most * 4), *const numbers = (uint32_t *)room_for_many(most * 4);
    uint32_t many = 0;
    const auto given = [&](uint32_t name, uint32_t size, Source source, uint32_t number) {
        text_shared(names[many], at<Block>(name));
        sizes[many] = size, sources[many] = source, numbers[many] = number;
        many++;
    };
    given(OF_WORLD, MATRIX, WORLD, 0);
    if (what & MOVES) given(OF_MOVING, MATRIX, CAMERA, 0);
    if (what & LIT) given(OF_LIGHT, FOUR, CAMERA, 1);
    for (uint32_t i = 0; i < STAGES; i++) {
        if (!is_used(i)) continue;
        const uint32_t kind = stages[i].kind, before = sizes[many];   // (of a kind that is not known: what was there)
        given(OF_TEXTURE + i * 4, stages[i].is_projected ? MATRIX : kind == 1 ? TWO : kind == 2 ? THREE : kind <= 4 ? FOUR : before, TEXTURE, i);
    }
    text_shared(names[many], at<Block>(OF_ALL));
    let_go(names[many]);
    names[many] = made_by(0xbcfb10, "Fog");
    sizes[many] = TWO, sources[many] = ENDING, numbers[many] = 0;
    const auto made = [&](uint32_t values) { return (uint16_t)tell(0xc4e120, program, names, sizes, sources, numbers, values); };
    to.handle = made(many);
    to.handle_foggy = made(many + 1);
    array_ended(names, sizeof(Block), 0x403de0);
    freed(sizes);
    freed(sources);
    freed(numbers);
    return self;
}

// ---- 0x5e9d60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_changed(uint8_t *self, uint32_t is_end, uint32_t kind, uint32_t kind_wanted, void *about, uint32_t may_change) {   // the piece at an end of the track made another kind, where it can be joined
    g_repeats_zzzzzb++;
    enum : uint32_t { PLACES = 0x40, KIND = 0x94, HEIGHT = 0x24, PLACE = 0x64, OF_RIDE = 0x50, STYLE = 0xa8, HAS_PLACE_FROM = 0x24, HEIGHT_FROM = 0x1c };
    struct Joined { uint32_t words[4]; };
    struct Tried {   // the ways to join it, as they are found
        uint32_t words[4];
        explicit Tried(uint32_t one) { tell(0x5d06c0, this, one); }
        Tried(uint32_t kind, uint32_t is_start, uint32_t one) { tell(0x5d0780, this, kind, is_start, one); }
        ~Tried() { of(0x5d0700, this); }
        uint8_t *best() { return tell<uint8_t *>(0x5cfb20, this, 1u); }
    };
    if (!kind || !kind_wanted || of<uint8_t>(0x5d9720, self)) return;
    const auto at_end = [self, is_end] { return of<uint8_t *>((uint8_t)is_end ? 0x5d5030 : 0x5d4fd0, self); };
    uint8_t *const piece = at_end();
    if (!piece) return;
    uint8_t *const places = piece + PLACES;
    const auto style_of = [](void *ride) { return ask(of<void *>(0x59acc0, ride), STYLE, 0u); };
    if (ask(places, KIND) == kind_wanted && (uint8_t)may_change) tell(0x8499a0, places, 1u, style_of(of<void *>(0x5d4870, self)));
    if (ask(places, KIND) != kind) {
        if ((uint8_t)may_change) return;
        tell(0x8499a0, places, 0u, tell(0x846a90, places, 0u));
        return;
    }
    Joined joined_to;
    of(0x4ed550, &joined_to);
    tell(0x5d3810, &joined_to, piece);
    const Point place = in<Point>(piece, PLACE);
    const uint32_t height = ask(places, HEIGHT);
    tell(0x5e5a90, self, piece, 0u);
    ask(piece, 0, 1u);
    uint8_t is_moved;
    const auto tried = [&](Tried &all, uint32_t any, uint32_t which, uint32_t one, uint32_t other_one) {
        return tell<uint8_t>(0x5e8480, self, &all, is_end, &is_moved, any, 0u, 0u, 2u, 0u, 0u, which, one, other_one, 0u) != 0;
    };
    uint8_t *found;
    if (of(0x5d4f10, self)) {
        Tried all(1);
        if (!tried(all, 1, kind_wanted, 1, 0)) return;
        found = all.best();
        if (!found) {
            if (!tried(all, 1, kind, 1, 0)) return;
            found = all.best();
            if (!found) return;
            may_change = may_change & ~0xffu;
        }
    } else {
        Tried all(kind_wanted, !(uint8_t)is_end, 1);
        if (!tried(all, 0, kind_wanted, 1, 1)) return;
        found = all.best();
    }
    if (!found) return;
    if (is_moved) {
        in<Point>(found, HAS_PLACE_FROM) = place;
        in(found, HEIGHT_FROM) = height;
    }
    struct Made {
        uint32_t words[0xb];
        explicit Made(uint8_t *from) { tell(0x5d1040, this, from); }
        ~Made() { of(0x5d0c80, this); }
    } made(found);
    const uint32_t style = style_of(other<RIDE>(self, OF_RIDE));
    tell(0x5e9220, self, is_end, &made, style, &joined_to, 1u, 1u, 1u, 0u, may_change, 0u, 0u, 1u);
    if (about) ask(about, 0, piece, at_end());
}

// ---- 0x5d8610 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall car_put(uint8_t *self, void *squares, void *more_squares, uint8_t *shape, int32_t kind, uint32_t is_back, int32_t how, int32_t how_more, void *to, uint8_t *near_piece) {   // tried in its place by two grids that have to agree; false only when the one told does not take it
    g_repeats_zzzzzb++;
    enum : uint32_t { ITS_MESH = 8, IS_TURNED = 0x30, PLACES = 0x40, PLACE = 0x64, ANGLE = 0x24 };
    enum : int32_t { GIVES = 0, GIVES_OWN = 1, TAKES_OWN = 3 };
    struct Square { int32_t x, z, y; };
    alignas(16) float at_first[16], at_last[16];
    of(0xbc51e0, at_first);
    of(0xbc51e0, at_last);
    tell(0xbc9430, in<void *>(shape, 8), kind, (uint32_t) !(uint8_t)is_back, is_back, at_first, 0u);
    tell(0xbc9430, in<void *>(shape, 8), kind, is_back, is_back, at_last, 0u);
    const auto is_square = [self](void *grid, const float *place, Square &found, int32_t way) {
        const uint32_t steps = way == GIVES_OWN || way == TAKES_OWN ? of(0x5d6ee0, self) : 4;
        return tell<uint8_t>(way == GIVES || way == GIVES_OWN ? 0xbc6f00 : 0xbc5900, grid, place, &found.x, &found.z, &found.y, steps) != 0;
    };
    Square first, last;
    if (!is_square(squares, at_first, first, how) || !is_square(more_squares, at_last, last, how_more)) return true;
    if (last.x != first.x || last.z != first.z || last.y != first.y) return true;
    void *const room = memory(0xe0);
    uint8_t *made = nullptr;
    if (room) made = tell<uint8_t *>(0x5d08a0, room, 1u, shape, ((uint32_t(__fastcall *)(int32_t))0x59a290)(kind), first.x, first.z, first.y, is_back, 0u, 0u, 0u, 0u);
    if (near_piece) {   // what stands there already?
        struct alignas(16) Places {
            uint8_t unknown0[0x24];
            uint32_t x, z, y, angle;
            uint8_t more[0xb8];
            Places() { of(0x84ae30, this); }
            ~Places() { of(0x84c320, this); }
        } places;
        const Point place = in<Point>(near_piece, PLACE);
        const uint32_t mesh = *in<uint32_t *>(in<void *>(made, ITS_MESH), 4);
        const uint32_t turned = ask(near_piece + PLACES, ANGLE);
        tell(0x84afe0, &places, mesh, place, turned, 0u, 1u);
        void *const its = in<void *>(made, ITS_MESH);
        const uint32_t is_turned = made[IS_TURNED];
        tell(0x846af0, &places, of(0x5d4950, self), its, is_turned);
        struct { uint32_t table; void *piece; } except = {0xf3f724, near_piece};
        tell(0x846a50, &places, &except);
        uint32_t angle = places.angle, y = places.y;
        const uint32_t group = any_group() ? ~0u : group_shown(of<void *>(0xbb3e70, of<void *>(0xbb4280, of<void *>(0x5d4950, self))));
        if (!room_found(&places, places.x, places.z, &y, &angle, group)) {
            of(0xbd1880, made);
            destroyed(made);
            return true;
        }
    }
    const uint32_t takes = in(*(void **)to, 0);
    return !((uint32_t(__thiscall *)(void *, uint32_t, void *))takes)(to, of(0x5d48d0, self), made);
}

// ---- 0xa3dc00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall design_read(const char *path, Reference *to) {   // a coaster of the older games from its file, made into one of this game's: what is wrong, as a number
    g_repeats_zzzzzb++;
    enum Wrong : int32_t { NOTHING = 0, CANNOT_BE_READ = 1, NOT_KNOWN = 2, CANNOT_BE_MADE = 3 };
    enum : uint32_t { TABLES_KEPT = 0x13428d4, IS_GOOD = 0xc, STYLE = 0x6f4, ITS_STYLE = 0xb0 };
    to->let_go();
    void *tables = nullptr;
    if (!at<void *>(TABLES_KEPT)) {
        void *const room = memory(4);
        at<void *>(TABLES_KEPT) = tables = room ? of<void *>(0xa3ebd0, room) : nullptr;
    }
    Text name(no_wide_text()), ending(no_wide_text());
    const int32_t length = strlen(path);
    int32_t dot = length - 1;
    while (dot >= 0 && path[dot] != '.') dot--;
    if (dot >= 0) {
        tell(0xbd0080, &ending.block, length - dot - 1);
        for (int32_t i = dot + 1; i < length; i++) {
            uint16_t &letter = own_letter(ending.block, i - dot - 1);
            letter = (uint16_t)((int(__cdecl *)(int))0xdde005)(path[i]);
        }
    }
    int32_t start = dot - 1;   // (a path without a folder is read from the byte before it on)
    while (start >= 0 && path[start] != '/' && path[start] != '\\') start--;
    if (start >= 0) start++;
    tell(0xbd0080, &name.block, dot - start);
    for (int32_t i = start; i < dot; i++) own_letter(name.block, i - start) = (uint16_t)(int16_t)(int8_t)path[i];
    const bool is_fourth = is_same(ending, Text(wide_text("td4"))), is_sixth = !is_fourth && is_same(ending, Text(wide_text("td6")));
    const auto read = [&]() -> int32_t {
        struct Bytes {
            void *its;
            uint32_t unknown4, many;
            explicit Bytes(const char *from) { tell(0xa3d4c0, this, from); }
            ~Bytes() { if (its) freed(its); }
        } file(path);
        if (!file.many) return CANNOT_BE_READ;
        void *const room = memory(is_fourth ? 0x2c : 0x28);
        uint8_t *const design = room ? tell<uint8_t *>(is_fourth ? 0xa3e2f0 : 0xa3e580, room, file.many, file.its) : nullptr;
        if (!design) return NOTHING;
        if (!design[IS_GOOD]) {
            ask(design, 0, 1u);
            return NOT_KNOWN;
        }
        void *const object = ask<void *>(design, 4);
        forget((uint8_t *)to);
        refer((uint8_t *)to, of<uint8_t *>(0x805700, object));
        int32_t wrong = CANNOT_BE_MADE;
        if (uint8_t *const train = part_in(in<void *>(to->handle, 0xc), TRAIN)) {
            tell(0x4c2100, train, &name.block);
            if (void *const track = ask<void *>(design, 8, in(in<void *>(train, STYLE), ITS_STYLE))) {
                wrong = ((int32_t(__fastcall *)(void *, void *))0xa3d9d0)(train, track);
                destroyed(track);
            }
        }
        ask(design, 0, 1u);
        return wrong;
    };
    const int32_t wrong = is_fourth || is_sixth ? read() : NOT_KNOWN;
    if (tables) {
        if (at<void *>(TABLES_KEPT) == tables) at<void *>(TABLES_KEPT) = nullptr;
        of(0xa3e830, tables);
        destroyed(tables);
    }
    if (void *const object = in<void *>(to->handle, 0xc); object && wrong) {
        ask(object, 0, 1u);
        to->let_go();
    }
    let_go(ending.handed_over());
    return wrong;
}

// ---- 0xbf3ba0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall characters_packed(void *font, uint32_t all_many, const uint16_t *text, uint32_t many, uint32_t what, uint32_t is_layered, uint16_t *to) {   // those that a text has (or all of them), as runs of the same number of layers; how many bytes, written when there is where
    g_repeats_zzzzzb++;
    enum What : uint32_t { FORM = 0x1c0, FORM_FIRST = 0x40, FORM_SECOND = 0xc0, FORM_THIRD = 0x100, HAS_OUTLINE = 0x30, HAS_MORE = 0x200, NEEDED = 5 };
    const uint32_t LONGEST = 0x3fff, WORDS = 0x800;
    const uint32_t form = what & FORM;
    if ((form != FORM_FIRST && form != FORM_SECOND && form != FORM_THIRD) || (what & NEEDED) != NEEDED) return 0;
    const uint32_t version = (what & HAS_OUTLINE ? 2 : 0) + (form == FORM_THIRD ? 1 : 0) + (what & HAS_MORE ? 4 : 0);
    uint32_t is_in[WORDS], end = 0;
    if (text) {
        memset(is_in, 0, sizeof(is_in));
        for (uint32_t i = 0; i < many; i++) {
            const uint32_t c = text[i];
            if (c + 1 > end) end = c + 1;
            is_in[c >> 5] |= 1u << (c & 0x1f);
        }
    } else {
        memset(is_in, 0xff, sizeof(is_in));
        end = all_many;
    }
    struct Layers { uint32_t stride; const uint8_t *is_known; int32_t many; uint32_t unknown[2]; const uint8_t *used; uint32_t more[0x1a]; } layers;
    tell(0xc31770, &layers, font, what);
    int32_t written = 4;
    const auto put = [&](uint32_t value) {
        if (to) *to++ = (uint16_t)value;
        written++;
    };
    if (to) {
        *to++ = (uint16_t)version;
        const auto part = [&what](uint32_t of_it) { return ((uint16_t(__fastcall *)(uint32_t))0xbd4060)(what & of_it); };
        const uint32_t PARTS[] = {~0u, ~(uint32_t)FORM, ~0x1f7u};
        for (uint32_t one : PARTS) *to++ = part(one);
    }
    if (!end) {
        if (to) to[0] = to[1] = 0;
        return 6 * sizeof(uint16_t);
    }
    const int32_t most = (uint8_t)is_layered ? 4 : 1;
    const auto layers_of = [&](uint32_t c) {   // up to the last that has anything
        int32_t last = 0;
        if (layers.is_known) {
            last = 1;
            for (int32_t i = 1; i < layers.many; i++)
                if (layers.used[c * layers.stride + i]) last = i + 1;
        }
        return last < most ? last : most;
    };
    const auto has = [&is_in](uint32_t c) { return is_in[(int32_t)c >> 5] >> (c & 0x1f) & 1; };
    uint32_t c = 0;
    do {
        int32_t now = c < end ? layers_of(c) : 1;
        uint32_t run = 0;
        const auto run_put = [&] { put(run * 4 | (uint32_t)(now - 1)); };
        for (; c < end && has(c); c++, run++) {
            const int32_t its = layers_of(c);
            if (run == LONGEST || its != now) {
                run_put();
                now = its;
                run = 0;
            }
        }
        if (run) run_put();
        put(0);
        uint32_t gap = 0;
        while (c < end && !has(c)) {
            const uint32_t step = is_in[(int32_t)c >> 5] ? 1 : 0x20;   // (a word of them at once)
            c += step;
            gap += step;
        }
        put(c < end ? gap : 0);
    } while (c < end);
    return written * sizeof(uint16_t);
}

// ---- 0x854a20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pooled { void *pool; int32_t least; uint32_t place; int32_t level, many; uint32_t unknown; };   // room for things to draw with, twice as much each time that it is full
uint32_t __thiscall drawn_with(uint8_t *self, uint32_t mesh, uint32_t look, uint32_t what) {   // the room for a mesh with its look, shared by all who draw it
    g_repeats_zzzzzb++;
    enum : uint32_t { ITS_WIDTH = 0x50, PARTS_FROM = 0x130bc38, FIRST_MANY = 0x20 };
    enum What : uint32_t { SPLIT = 0, PLAIN = 1, COLOURED = 2, LIT = 3, SMOOTH = 4 };
    struct Part { Pooled places, order; };
    struct Slot {
        int32_t users;
        uint32_t unknown4, mesh, look;
        Part *parts;
        int32_t split_many;
        uint32_t unknown18;
        Pooled plain;
        Pooled split, plain_more;
        uint32_t kept[0x33];
    };
    static_assert(sizeof(Pooled) == 0x18 && sizeof(Part) == 0x30 && sizeof(Slot) == 0x130 && offsetof(Slot, plain) == 0x1c && offsetof(Slot, split) == 0x34 && offsetof(Slot, plain_more) == 0x4c);
    struct Slots { Slot *all; int32_t many; int32_t *unused; int32_t unused_many; };
    Slots &slots = in<Slots>(self, 0x28);
    const int32_t &parts_many = in<int32_t>(self, ITS_WIDTH);
    // where each kind of room is in a slot, what adds to it, and what gives back and takes from its pool
    struct Way { uint32_t at, adds, gives_back, takes; };
    static const Way WAYS[][2] = {{{0x34, 0x852080, 0x8505e0, 0x850450}, {}},
                                  {{0x1c, 0x851e80, 0x8503d0, 0x850240}, {0x54, 0x852280, 0x8507f0, 0x850660}},
                                  {{0x6c, 0x852480, 0x850a00, 0x850870}, {0x8c, 0x852650, 0x850c10, 0x850a80}},
                                  {{0xac, 0x852860, 0x850e20, 0x850c90}, {0xcc, 0x852a60, 0x851030, 0x850ea0}},
                                  {{0xec, 0x852c60, 0, 0}, {0x10c, 0x852e90, 0, 0}}};
    static const Way OF_PLACES = {0, 0x851c90, 0x8501c0, 0x850030}, OF_ORDER = {0x14, 0x851c90, 0x8501c0, 0x850030};
    const auto one_more = [](void *of_it, const Way &way) { tell(way.adds, (uint8_t *)of_it + way.at, 1u); };
    const auto first_one = [&one_more](void *of_it, const Way &way) {   // the same for a room just begun
        if (!way.takes) return one_more(of_it, way);
        Pooled &room = in<Pooled>(of_it, way.at);
        if (room.many >= (room.level < 0 ? 0 : 1 << (room.level & 0x1f))) {
            if (room.level >= 0) tell(way.gives_back, room.pool, room.level, room.place);
            room.level++;
            if (room.level < room.least) room.level = room.least;
            room.place = tell(way.takes, room.pool, room.level);
        }
        room.many++;
    };
    const auto each_room = [&](Slot &slot, const auto &adds) {
        if (what > SMOOTH) return;
        if (what == SPLIT) {
            for (int32_t i = 0; i < parts_many; i++) {
                adds((uint8_t *)slot.parts + i * sizeof(Part), OF_PLACES);
                adds((uint8_t *)slot.parts + i * sizeof(Part), OF_ORDER);
            }
            slot.split_many++;
        }
        for (const Way &way : WAYS[what])
            if (way.adds) adds(&slot, way);
    };
    for (int32_t i = 0; i < slots.many; i++) {
        Slot &slot = slots.all[i];
        if (slot.users <= 0 || slot.mesh != mesh || slot.look != look) continue;
        slot.users++;
        each_room(slot, one_more);
        return i;
    }
    if (slots.unused_many <= 0) {
        const int32_t many = slots.many > 0 ? slots.many * 2 : (int32_t)FIRST_MANY;
        Slot *const before = slots.all;
        int32_t *const unused_before = slots.unused;
        slots.all = (Slot *)array_made(many, sizeof(Slot), 0x854000, 0x8541a0);
        slots.unused = (int32_t *)room_for_many(many * 4);
        for (int32_t i = 0; i < slots.many; i++) tell(0x84f2f0, &slots.all[i], &before[i]);
        for (int32_t i = many - 1; i >= slots.many; i--) {
            slots.all[i].users = 0;
            slots.unused[slots.unused_many++] = i;
        }
        if (before) array_ended(before, sizeof(Slot), 0x8541a0);
        freed(unused_before);
        slots.many = many;
    }
    Slot &slot = slots.all[slots.unused[--slots.unused_many]];
    slot.mesh = mesh;
    slot.look = look;
    if (parts_many > 0) {
        slot.parts = (Part *)tell<void *>(0x854330, &at(PARTS_FROM), parts_many);
        for (int32_t i = 0; i < parts_many; i++) in((uint8_t *)slot.parts + i * sizeof(Part), 0x28) = in((uint8_t *)slot.parts + i * sizeof(Part), 0x2c) = 0;
    }
    static const uint16_t EMPTY[] = {0x18, 0x30, 0x48, 0x4c, 0x50, 0x68, 0x80, 0x84, 0x88, 0xa0, 0xa4, 0xa8, 0xc0, 0xc4, 0xc8, 0xe0, 0xe4, 0xe8, 0x100, 0x104, 0x108, 0x120, 0x124, 0x128};
    for (uint32_t i = 0; i < sizeof(EMPTY) / sizeof(*EMPTY); i++) in(&slot, EMPTY[i]) = 0;
    each_room(slot, first_one);
    slot.users = 1;
    return slots.unused[slots.unused_many];
}

// ---- 0x89e620 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_drawn(uint8_t *self, uint8_t *what) {   // each of a thing's shapes, its meshes one by one in the way that their looks need
    g_repeats_zzzzzb++;
    enum : uint32_t { DRAWS = 0x130bbf8, OWN_LOOK = 0x1310e60, IS_SOLID = 0x10, SKIN_FROM = 0x3d0, SKIN = 0x6c };
    enum : uint32_t { OF = 8, SHAPES = 0xc, PLACE = 0x10, TINT = 0x1c, THINGS = 0x80, THINGS_PLACE = 0x90, SKINS = 0xa0, SKINS_PLACE = 0xb0, LOOKS = 0xc0, LOOKS_PLACE = 0xd0, SPRITE = 0xf4, MARK = 0x130, SOUND = 0x140 };
    enum LookFlags : uint32_t { SPECIAL = 0x9000, SEEN_THROUGH = 4, UNTINTED = 8 };
    enum Shape : int32_t { RIGID = 0, SKINNED = 3, FLAT = 4 };
    enum Pass : uint32_t { SECOND_PASS = 2, WHOLE = 3, WHOLE_MOVED = 4 };
    const uint32_t LAST_KIND = 2;
    struct Mesh { uint32_t unknown0; uint8_t *look; uint32_t place, kind, flags; };
    void *const draws = at<void *>(DRAWS);
    const auto drawn = [draws](void *thing) { tell(0x8536c0, draws, thing); };
    const auto moved_to = [self, what](uint8_t *look, uint32_t flags, uint32_t from) {   // only along the ways that the look lets it be
        Point place = in<Point>(what, PLACE);
        if (!(flags & 1)) place.x = 0;
        if (!(flags & 2)) place.y = 0;
        if (!(flags & 4)) place.z = 0;
        tell(0x89c9d0, self, look, from, &place, in(what, TINT));
    };
    const auto mesh_moved = [&moved_to](const Mesh &mesh) {
        uint8_t *const look = mesh.look ? mesh.look : at<uint8_t *>(OWN_LOOK);
        moved_to(look, in(look, IS_SOLID), mesh.place);
    };
    const auto row = [self](uint32_t from) { return self + 0x10 + from * 0x1c; };
    for (int32_t k = 0; k < in<int32_t>(in<void *>(what, SHAPES), 0x14); k++) {
        void *const shape = in<void **>(in<void *>(what, SHAPES), 0x18)[k];
        const auto one_of_its = [what, k](uint32_t which, int32_t i) { return in<uint32_t *[4]>(what, which)[k][i]; };
        const auto thing = [&one_of_its](int32_t i) { return (uint8_t *)(uintptr_t)one_of_its(THINGS, i); };
        const auto shown = [&](int32_t i, uint32_t pass) { tell(0x855a20, thing(i), one_of_its(LOOKS, i), pass); };
        const auto hidden = [&](int32_t i) { of(0x853ae0, thing(i)); };
        const auto rows_ended = [&](int32_t things, int32_t skins) {
            tell(0x88f830, row(things), in<uint32_t[4]>(what, LOOKS_PLACE)[k]);
            tell(0x88f830, row(skins), in<uint32_t[4]>(what, SKINS_PLACE)[k]);
            tell(0x88f830, row(things), in<uint32_t[4]>(what, THINGS_PLACE)[k]);
        };
        const int32_t kind = in<int32_t>(shape, 0);
        if (kind == RIGID) {
            void *const its = in<void *>(shape, 8);
            const int32_t many = in<int32_t>(its, 0x24);
            for (int32_t i = 0; i < many; i++) {
                const Mesh &mesh = *in<const Mesh **>(in<void *>(shape, 8), 0x28)[i];
                if (mesh.flags & SPECIAL) shown(i, WHOLE);
                else if (mesh.flags & SEEN_THROUGH) {
                    if (!(mesh.flags & UNTINTED)) mesh_moved(mesh);
                    if (mesh.kind == LAST_KIND) hidden(i);
                    else shown(i, WHOLE);
                } else if (mesh.kind == LAST_KIND) {
                    if (in(what, 0) >> 3 & 1) {
                        void *const model = in<void *>(in<void *>(what, OF), 0xc);
                        if ((int32_t)(in(model, 0) & 0xff000000) >= 0x1000000 && in(model, 0x34) && one_of_its(SKINS, i)) {
                            tell(0x87b480, in<void *>(self, SKIN_FROM), one_of_its(SKINS, i));
                            of(0x853ae0, in<void *>(thing(i), SKIN));
                        }
                    }
                    hidden(i);
                } else shown(i, one_of_its(SKINS, i) == ~0u);
                drawn(thing(i));
                if (!(mesh.flags & (SPECIAL | SEEN_THROUGH))) mesh_moved(mesh);
            }
            rows_ended(many, many);
        } else if (kind == SKINNED) {
            void *const its = in<void *>(shape, 0x14);
            const int32_t skins = in<int32_t>(its, 0x44), more = in<int32_t>(its, 0x38);
            int32_t i = 0;
            const auto meshes_drawn = [&](uint32_t meshes, int32_t many, uint32_t whole, bool is_skin) {
                for (int32_t j = 0; j < many; j++, i++) {
                    const Mesh &mesh = *in<const Mesh **>(in<void *>(shape, 0x14), meshes)[j];
                    if (mesh.flags & SPECIAL) shown(i, whole);
                    else if (mesh.flags & SEEN_THROUGH) {
                        if (!(mesh.flags & UNTINTED)) mesh_moved(mesh);
                        shown(i, whole);
                    } else if (mesh.kind == LAST_KIND) hidden(i);
                    else shown(i, is_skin ? one_of_its(SKINS, i) == ~0u : SECOND_PASS);
                    drawn(thing(i));
                    if (!(mesh.flags & (SPECIAL | SEEN_THROUGH))) mesh_moved(mesh);
                }
            };
            meshes_drawn(0x48, skins, WHOLE, true);
            meshes_drawn(0x3c, more, WHOLE_MOVED, false);
            rows_ended(skins + more, skins);
        } else if (kind == FLAT) {
            uint8_t *const look = in<uint8_t *>(shape, 0x18);
            moved_to(look, in(look, IS_SOLID), in(shape, 0x1c));
            of(0x853ac0, in<void *>(what, SPRITE));
            drawn(in<void *>(what, SPRITE));
        }
    }
    if (in<int32_t>(what, SOUND) != -1) {
        const uint32_t sound = in(what, SOUND);
        tell(0x8131f0, singleton(0x436030), sound);
    }
    if (in(what, 0) >> 4 & 1) tell(0x90d380, in<void *>(what, MARK), in(what, OF));
}

// ---- 0xc3e840 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// a text in bytes: read as C text (its end put there if it has none), more put after it
const char *bytes_ended(Block &text) {
    if (text->room <= text->length || text->bytes[text->length]) {
        tell(0xbd02b0, &text, text->length);
        text->bytes[text->length] = 0;
    }
    return text->bytes;
}
void bytes_added(Block &text, const Block &more) {
    const uint32_t many = more->length;
    tell(0xbd02b0, &text, text->length + many + 1);
    const char *const from = more->bytes;
    char *const to = text->bytes + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += many;
}
void byte_added(Block &text, char letter) {
    const uint32_t length = text->length;
    tell(0xbd02b0, &text, length + 2);
    text->bytes[length] = letter;
    text->bytes[length + 1] = 0;
    text->length = length + 1;
}
Block *bytes_from(const Block &text, Block *to, uint32_t from) { return tell<Block *>(0xbd0e90, (void *)&text, to, from, -1); }
Block *ending_of(Block *to, const char *path) { return ((Block * (__fastcall *)(Block *, const char *))0xc03a90)(to, path); }
uint8_t __thiscall archive_opened(uint8_t *self, int32_t which) {   // one of the game's archives for reading, first by the path that it has for a language; false when there is none
    g_repeats_zzzzzb++;
    enum : uint32_t { NAME = 0x20, FOLDER = 0x24, FILE = 0x28, HAS_OTHERS = 0x30, NAMES = 0xb4, WARNS = 0x10f3058, IS_SHARED = 0x13e6b48, HELD = 8, FLAGS = 0x10 };
    const int32_t ANY = -1;
    Block &name = in<Block>(self, NAME), &folder = in<Block>(self, FOLDER);
    const auto root = [] { return singleton<const Block *>(0xbda0c0); };
    const auto opened = [](const Block &path, uint8_t is_read_only) -> void * {
        void *const room = memory(0xc);
        return room ? tell<void *>(0xc56fb0, room, &path, 0u, 0u, 0u, (uint32_t)is_read_only, 0u) : nullptr;
    };
    if (in(self, FILE) && at<uint8_t>(WARNS)) ((void(__cdecl *)(const char *, const char *))0xc34850)("Resource_OverlayFile: file \"%s\" is already open", bytes_ended(name));
    if (self[HAS_OTHERS] && which != ANY) {
        Text path(*singleton<const Block *>(0xbda0b0));
        path.shared();
        if (path.block->length && own_byte((Text &&)path, path.block->length - 1) != '\\' && own_byte((Text &&)(Text &)folder, (*root())->length) != '\\') byte_added(path.block, '\\');
        if ((*root())->length) {
            Text rest;
            bytes_added(path.block, *bytes_from(folder, &rest.block, (*root())->length));
        }
        Text ending;
        ending_of(&ending.block, bytes_ended(folder));
        if (ending.block->length) {
            Text rest;
            bytes_added(path.block, *bytes_from(name, &rest.block, ending.block->length));
        }
        byte_added(path.block, '.');
        {
            void *const others = in<void *>(self, NAMES);
            Text its;
            bytes_added(path.block, *tell<const Block *>(0xc3c790, others ? others : self, &its.block, which));
        }
        {
            Text whole;
            text_shared(path.block, *ending_of(&whole.block, bytes_ended(path.block)));
        }
        in<void *>(self, FILE) = opened(path.block, at(IS_SHARED) != 0);
        let_go(ending.handed_over());
    } else in<void *>(self, FILE) = opened(name, at(IS_SHARED) || which == ANY);
    if (which == ANY) of(0xc569b0, in<void *>(self, FILE));
    void *const file = in<void *>(self, FILE);
    if (!(in(in<void *>(file, HELD), FLAGS) >> 1 & 1)) return true;
    of(0xc51040, file);
    destroyed(file);
    in(self, FILE) = 0;
    return false;
}

// ---- 0x4f5950 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_put(uint8_t *self, Point place, uint32_t height) {   // the piece in hand, put on the track or in the place of another, if there is the money for it
    g_repeats_zzzzzb++;
    enum : uint32_t { MESSAGE = 0x12f8bec, SOUNDS = 0x1313c88, MONEY = 0x58, PARK_FLAGS = 0x68, IS_FREE = 1 };
    enum : uint32_t { MARK = 0x13c, STATE = 0x144, SHOWN_AT = 0x148, STYLE = 0x1f0, TURN = 0x200, SLOPE = 0x210, OF_KIND = 0x5c4, OF_RIDE = 0x5cc, TRACK = 0x5d0, LAST = 0x5d4, NEXT = 0x5e4, PIECES = 0x60c, IS_PAID = 0x614, HAS_PLACE = 0x658, IN_HAND = 0x65c, OLD = 0x660, IS_BACK = 0x668, COLOURS = 0x7ec, IS_NEW = 0x7f0 };
    enum : uint32_t { KIND = 0x18, FIRST = 0x1c, FINAL = 0x20, PRICE = 0x2c, NAMED = 0x34, WATCHED_BY = 0x2b8 };
    enum : uint32_t { STARTS = 1, CHANGES = 4 };
    const uint32_t ENDING = 4;
    struct Colours {
        uint32_t words[0xd];
        Colours() { of(0x581220, this); }
        ~Colours() { of(0x4ef1b0, this); }
    };
    struct Watched {   // (set to nothing if it ends)
        void **its;
        explicit Watched(void **slot) { tell(0x4ed600, this, slot); }
        ~Watched() { if (*its) in(*its, WATCHED_BY) = 0; }
    };
    const auto pieces = [self] { return in<uint8_t *>(self, PIECES); };
    const auto in_hand = [self] { return in<void *>(self, IN_HAND); };
    const auto old = [self]() -> uint8_t *& { return in<uint8_t *>(self, OLD); };
    const auto can_pay = [](int32_t price) {
        uint8_t *const park = the_park();
        return price <= 0 || in<int32_t>(park, MONEY) >= price || park[PARK_FLAGS] & IS_FREE;
    };
    const auto steepness = [self] { return tell<float>(0x4ee530, self); };
    const auto coloured = [self](void *piece) {
        if (!in(self, COLOURS)) return;
        Colours colours;
        tell(0x581120, in<void *>(self, COLOURS), &colours);
        tell(0x5bf360, piece, &colours);
    };
    const auto price_of_all = [&](uint32_t is_taken) {   // of those from the last to the first
        int32_t price = 0;
        for (uint8_t *piece = in<uint8_t *>(pieces(), FIRST); piece; piece = piece_before(piece)) {
            price += tell<int32_t>(0x4ee570, self, piece, is_taken);
            if (piece == in<uint8_t *>(pieces(), FINAL)) break;
        }
        return price;
    };
    bool is_done = false;
    if (pieces() && in(self, STATE) == CHANGES && old()) {
        bool is_the_same = false;
        if (in(pieces(), FIRST) && in(in_hand(), NAMED)) {
            Text name;
            tell(0x4e63e0, in<void *>(pieces(), FIRST), &name.block);
            {
                Text start;
                text_shared(name.block, *part_of_text(name.block, &start.block, 0, name.block->length - ENDING));
            }
            const char *const its_name = *ask<const char **>(in<void *>(in_hand(), NAMED), 0x94);
            is_the_same = is_same(name, Text(its_name ? wide_text(its_name) : no_wide_text()));
        }
        if (!is_the_same) {
            const int32_t price = in<int32_t>(in_hand(), PRICE);
            if (!can_pay(price - price_of_all(0))) {
                of(0x6bdf10, the_park());
                return;
            }
            price_of_all(1);
            tell(0x844800, in_hand(), 0u);
            {
                const Watched watched(&in<void *>(self, OLD));
                tell(0x59dbb0, in<void *>(self, TRACK), in(self, LAST), pieces(), 0u);
            }
            self[IS_NEW] = 0;
            tell(0x5c95b0, old(), in(self, STYLE), 1u);
            tell(0x5c95e0, old(), in(self, SLOPE), 1u);
            in(old(), 0x198) = in(self, TURN);
            const float its = steepness();
            in<float>(old(), 0x1bc) = its;
            coloured(old());
        }
        tell(0x4edf70, self, self[IS_BACK] ? piece_before(old()) : piece_after(old()), 0u);
        if (!old()) {
            tell(0x4f3cf0, self, 3u);
            is_done = true;
        }
    } else if (pieces()) {
        if (!in(self, IS_PAID) && !can_pay(in<int32_t>(in_hand(), PRICE))) {
            of(0x6bdf10, the_park());
            return;
        }
        struct Next {
            uint32_t unknown0[7], height, unknown20;
            Point place;
            uint32_t more[0x2c];
            explicit Next(uint32_t kind) { tell(0x5d0950, this, kind); }
            ~Next() { of(0xbd1880, this); }
        } next(in(pieces(), KIND));
        static_assert(offsetof(Next, height) == 0x1c && offsetof(Next, place) == 0x24 && sizeof(Next) == 0xe0);
        if (self[HAS_PLACE]) next.place = place, next.height = height;
        struct { uint32_t style, slope, turn; float steepness; } way = {in(self, STYLE), in(self, SLOPE), in(self, TURN), 0};
        way.steepness = steepness();
        if (in(self, STATE) == STARTS && of(0x5d4f10, in<void *>(self, LAST))) in(self, LAST) = tell(0x59dc60, in<void *>(self, TRACK), in(self, LAST));
        uint32_t box[6];
        of(0x843900, box);
        ask(in_hand(), 0x1c, box);
        tell(0x4bbc80, in<void *>(self, SHOWN_AT), box[0], box[1], box[4]);
        const uint32_t turned = ask(in_hand(), 0x24);
        tell(0x4bbce0, in<void *>(self, SHOWN_AT), turned);
        uint32_t y = box[4], angle = ask(in_hand(), 0x24);
        const uint32_t group = any_group() ? ~0u : group_shown(in<void *>(in<void *>(self, OF_RIDE), 0xa8));
        uint8_t *made = nullptr;
        if (room_found(in_hand(), box[0], box[1], &y, &angle, group)) {
            const uint32_t style = ask(in<void *>(self, OF_KIND), 0xa8, 0u);
            made = tell<uint8_t *>(0x59e600, in<void *>(self, TRACK), in(self, LAST), 1u, (uint32_t)self[IS_BACK], &next, style, &way, 1u, 0u, 1u, 0u, 0u, 0u, 0u, 1u);
        }
        if (made) {
            self[IS_NEW] = 0;
            tell(0x844800, in_hand(), 0u);
            void *const sounds = at<void *>(SOUNDS);
            is_done = true;
            if (in(sounds, 0x20)) of(0x8e3f40, sounds);
            coloured(made);
            tell(0x5d04a0, &next, self + NEXT);
        } else {
            void *const room = memory(0x98), *const message = room ? tell<void *>(0x6a5e20, room, 0u, 1u, 1u) : nullptr;
            const Block start = wide_text(""), title = wide_text("");
            box_asks(message, wide_or_none(at<const uint16_t *>(MESSAGE)), title, nullptr, ONE_BUTTON, start);
        }
        tell(0x59da80, in<void *>(self, TRACK), self + MARK);
    }
    tell(0x4f5530, self, 0u, 0u, 0u, 0u);
    if (is_done) of(0x4ee130, self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x831700[] = {0x6a, 0xff, 0x68, 0x4e, 0xf9, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZB::SceneryEnded", 0x831700, first_0x831700, (&scenery_ended), &g_repeats_zzzzzb);
static const uint8_t first_0x995810[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xdd, 0xeb, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZB::ShowLoaded", 0x995810, first_0x995810, (&show_loaded), &g_repeats_zzzzzb);
static const uint8_t first_0xc4ea20[] = {0x6a, 0xff, 0x68, 0x2e, 0x1d, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZB::ShaderMade", 0xc4ea20, first_0xc4ea20, (&shader_made), &g_repeats_zzzzzb);
static const uint8_t first_0x5e9d60[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x48, 0x63, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZB::PieceChanged", 0x5e9d60, first_0x5e9d60, (&piece_changed), &g_repeats_zzzzzb);
static const uint8_t first_0x5d8610[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x39, 0x58, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZB::CarPut", 0x5d8610, first_0x5d8610, (&car_put), &g_repeats_zzzzzb);
static const uint8_t first_0xa3dc00[] = {0x6a, 0xff, 0x68, 0x25, 0xe8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZB::DesignRead", 0xa3dc00, first_0xa3dc00, (&design_read), &g_repeats_zzzzzb);
static const uint8_t first_0xbf3ba0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0xb8, 0xac, 0x20, 0x00, 0x00, 0xe8, 0xc0, 0x9b};
REWRITE("RepeatsZZZZZB::CharactersPacked", 0xbf3ba0, first_0xbf3ba0, (&characters_packed), &g_repeats_zzzzzb);
static const uint8_t first_0x854a20[] = {0x6a, 0xff, 0x68, 0x5b, 0x16, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZB::DrawnWith", 0x854a20, first_0x854a20, (&drawn_with), &g_repeats_zzzzzb);
static const uint8_t first_0x89e620[] = {0x83, 0xec, 0x6c, 0xa1, 0xf8, 0xbb, 0x30, 0x01, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x78};
REWRITE("RepeatsZZZZZB::ModelDrawn", 0x89e620, first_0x89e620, (&model_drawn), &g_repeats_zzzzzb);
static const uint8_t first_0xc3e840[] = {0x6a, 0xff, 0x68, 0x66, 0x14, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZB::ArchiveOpened", 0xc3e840, first_0xc3e840, (&archive_opened), &g_repeats_zzzzzb);
static const uint8_t first_0x4f5950[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf9, 0x75, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZB::PiecePut", 0x4f5950, first_0x4f5950, (&piece_put), &g_repeats_zzzzzb);
