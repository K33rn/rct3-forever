// More of the same kind: a grid of squares widened, layers of what is drawn gone through in passes, a shader's program put together, models of one
// look drawn as one, the ground shown beneath a piece, the start of an old archive read, what archives refer to looked up again, whether two
// things may share a square, whether two ends of track fit.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzd;

struct Listed { Listed *next, *prev; void *its; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
const uint32_t DEVICE = 0x13d0db8;
void released(void *buffer) {   // (counted)
    if (!--in<uint16_t>(buffer, 4)) ask(buffer, 0, 1u);
}

// ---- 0xba2ac0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Square {
    int32_t building;
    uint32_t words[2];
    struct Own { uint32_t *all; int32_t many; } own;
    uint8_t flags[4];
};
static_assert(sizeof(Square) == 0x18);
void __thiscall grid_widened(uint8_t *self, int32_t left, int32_t top, int32_t right, int32_t bottom) {   // by so many squares on each side (fewer: what stood there is to go)
    g_repeats_zzzzzd++;
    enum : uint32_t { WIDE = 0x64, HIGH = 0x68, SQUARES = 0x6c, BUILDINGS = 0x74, BUILDING = 0xb8, IS_TO_GO = 0x79, CHANGED = 0x7c, LOOKED_AT = 0xa4, ENDER = 0xb99660 };
    struct { Square *all; uint32_t many; } made = {};
    const int32_t wide = in<int32_t>(self, WIDE) + left + right, high = in<int32_t>(self, HIGH) + top + bottom;
    int32_t &wide_was = in<int32_t>(self, WIDE), &high_was = in<int32_t>(self, HIGH);
    in(self, LOOKED_AT) = in(self, LOOKED_AT + 4) = ~0u;
    tell(0xba0340, &made, high * wide);
    for (int32_t y = 0; y < high_was; y++)
        for (int32_t x = 0; x < wide_was; x++) {
            const auto before = [&]() -> Square & { return in<Square *>(self, SQUARES)[wide_was * y + x]; };
            tell(0xb9be60, self, &before());
            const int32_t to_x = left + x, to_y = top + y;
            if (to_x >= 0 && to_x < wide && to_y >= 0 && to_y < high) {
                Square &from = before(), &to = made.all[to_y * wide + to_x];
                to.building = from.building;
                to.words[0] = from.words[0], to.words[1] = from.words[1];
                tell(0xb99500, &to.own, &from.own);
                to.flags[0] = from.flags[0], to.flags[1] = from.flags[1];
            } else if (before().building >= 0) in<uint8_t *>(self, BUILDINGS)[before().building * BUILDING + IS_TO_GO] = 1;
        }
    wide_was = wide, high_was = high;
    tell(0xba0340, self + SQUARES, high * wide);
    for (int32_t y = 0; y < high_was; y++)
        for (int32_t x = 0; x < wide_was; x++) {
            const uint32_t i = wide_was * y + x;
            Square &to = in<Square *>(self, SQUARES)[i];
            const Square &from = made.all[i];
            to.building = from.building;
            to.words[0] = from.words[0], to.words[1] = from.words[1];
            freed(to.own.all);
            to.own.many = from.own.many;
            to.own.all = (uint32_t *)room_for_many(from.own.many * 4);
            for (int32_t j = 0; j < to.own.many; j++) to.own.all[j] = from.own.all[j];
            to.flags[0] = from.flags[0], to.flags[1] = from.flags[1];
        }
    if (made.all) {
        uint32_t *const start = (uint32_t *)made.all - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(made.all, sizeof(Square), *start, ENDER);
        freed(start);
    }
    in(self, CHANGED) = in(self, CHANGED + 4) = 0;   // (all of it, from the first to the last)
    in(self, CHANGED + 8) = wide_was - 1, in(self, CHANGED + 0xc) = high_was - 1;
}

// ---- 0xbf5f20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall passes_drawn(uint8_t *self, uint32_t time, void *copied_to, uint32_t is_second) {   // what is over goes first; then six passes, with what was drawn copied where one needs it
    g_repeats_zzzzzd++;
    enum : uint32_t { CAN_COPY = 0x13d288c, ALL = 4, PASSES = 6, FIRST_COPIED = 0x48, FIRST_DRAWN = 0x54 };
    enum : uint32_t { KIND = 0x10, PASS = 0xc, FROM = 0x44, FROM_SECOND = 0x4c, TO = 0x50, THINGS = 0x94, NOW = 0x9c, IS_MANAGED = 0x114, WAS_SHOWN = 0xec, IS_OVER = 0xed, SHOWN = 0xf4, MAY_REST = 0xf5, NEXT_SHOWN = 0xf6 };
    enum : uint32_t { IS_DRAWN = 1, COPIES = 2 };
    struct Drawn {
        uint8_t bytes[0x118];
        uint32_t &pass(uint32_t what, uint32_t which) { return *(uint32_t *)(bytes + what + which * PASS); }
        void each(uint32_t function, uint32_t from, uint32_t to) {
            uint8_t *const all = in<uint8_t *>(bytes, THINGS);
            const int32_t end = (int32_t)to;
            for (int32_t i = (int32_t)from; i < end; i++) ask(((void **)all)[i], function);
        }
    };
    const auto each = [self](auto what) {
        for (Listed *one = or_none(in<Listed *>(self, ALL)); one; one = or_none(one->next)) {
            Drawn &its = *(Drawn *)one->its;
            if (!its.bytes[IS_OVER]) what(its);
        }
    };
    bool is_copied = false;
    const auto copied = [&](uint32_t before) {   // (what of the pass before is drawn with it)
        of(0xc26ef0, copied_to);
        if (!is_copied) return;
        each([before](Drawn &its) {
            if (its.pass(FIRST_COPIED, before) & IS_DRAWN) its.each(0x10, before != 1 ? its.pass(FROM, before - 1) : 0, its.pass(TO, before - 1));
        });
        is_copied = false;
    };
    for (Listed *one = or_none(in<Listed *>(self, ALL)); one;) {
        Drawn &its = *(Drawn *)one->its;
        if (!its.bytes[IS_OVER] && tell<float>(0xbf5d00, &its, time) == 0) {
            Listed here = {one, one->prev, nullptr};   // (it takes itself out: a mark keeps the place)
            here.prev->next = &here;
            one->prev = &here;
            ask(&its, 0, 1u);
            one = here.prev;
            if (one && here.next && here.next->prev == &here && one->next == &here) {
                here.next->prev = one;
                here.prev->next = here.next;
            }
        }
        one = or_none(one->next);
    }
    for (uint32_t pass = 0; pass < PASSES; pass++) {
        if (at<uint8_t>(CAN_COPY)) {
            bool is_needed = is_copied;
            if (pass & 1) each([&](Drawn &its) { if (its.pass(FIRST_DRAWN, pass) & IS_DRAWN) is_needed = true; });
            if (is_needed) copied(pass);
        }
        each([&](Drawn &its) {
            const uint32_t how = its.pass(FIRST_DRAWN, pass);
            if (!(how & IS_DRAWN)) return;
            if (how & COPIES) is_copied = true;
            in(its.bytes, NOW) = in<uint8_t *>(its.bytes, KIND)[3] + pass;
            if (in(its.bytes, IS_MANAGED)) return;
            its.each(8, is_second ? its.pass(FROM_SECOND, pass) : pass ? its.pass(FROM, pass) : 0, its.pass(TO, pass));
        });
    }
    if (is_copied) copied(PASSES);
    each([](Drawn &its) {
        its.bytes[SHOWN] = its.bytes[NEXT_SHOWN];
        if (its.bytes[NEXT_SHOWN] && its.bytes[MAY_REST]) its.bytes[WAS_SHOWN] = 0;
    });
}

// ---- 0xbe2450 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Program { uint32_t table; uint16_t *values, *textures; uint16_t handle, unknown; };
Program *__thiscall program_made(Program *self, uint8_t *from, Listed *all) {   // from the values given to it: numbers, then pairs, then matrices; textures by themselves
    g_repeats_zzzzzd++;
    enum : uint32_t { SHADER = 4, OWNER = 8, HEAP = 0x40, VALUE = 0x10, WHAT = 0x14, IS_KNOWN = 0x18 };
    enum What : uint8_t { NUMBER = 2, MATRIX = 0x1d, PAIR = 0x25 };
    enum Sort : uint32_t { NUMBERS, PAIRS, MATRICES, TEXTURES, SORTS };
    self->table = 0xfa55dc;
    self->values = self->textures = nullptr;
    self->handle = 0;
    void *const shader = in<void *>(from, SHADER);
    if (!shader) return self;
    const auto sort_of = [](uint8_t *its) {
        const uint8_t what = in<uint8_t *>(its, WHAT)[2];
        if (!its[IS_KNOWN]) return TEXTURES;
        return what == NUMBER ? NUMBERS : what == PAIR ? PAIRS : what == MATRIX ? MATRICES : TEXTURES;
    };
    uint32_t many[SORTS] = {};
    for (Listed *one = all; one; one = or_none(one->next)) many[sort_of((uint8_t *)one->its)]++;
    const uint32_t values = many[NUMBERS] + many[PAIRS] + many[MATRICES], textures = many[TEXTURES];
    const auto heap = [from] { return in<void *>(in<void *>(from, OWNER), HEAP); };
    const auto room = [&heap](uint32_t bytes) { return bytes ? tell<void *>(0xc09bb0, heap(), bytes) : nullptr; };
    self->values = values ? (uint16_t *)room_for_many(values * 2) : nullptr;
    self->textures = textures ? (uint16_t *)room_for_many(textures * 2) : nullptr;
    uint16_t *const values_what = (uint16_t *)room(values * 2), *const textures_what = (uint16_t *)room(textures * 2);
    uint32_t *const values_its = (uint32_t *)room(values * 4), *const textures_its = (uint32_t *)room(textures * 4);
    uint32_t next[SORTS] = {0, many[NUMBERS], many[NUMBERS] + many[PAIRS], 0};
    for (Listed *one = all; one; one = or_none(one->next)) {
        uint8_t *const its = (uint8_t *)one->its;
        const Sort sort = sort_of(its);
        const uint32_t i = next[sort]++;
        const bool is_texture = sort == TEXTURES;
        void *const what = in<void *>(its, WHAT);
        (is_texture ? textures_its : values_its)[i] = in(its, VALUE);
        (is_texture ? textures_what : values_what)[i] = in<uint16_t>(what, 2);
        const uint16_t kept = (uint16_t)tell(0xbe2250, from, what);
        (is_texture ? self->textures : self->values)[i] = kept;
    }
    self->handle = (uint16_t)tell(0xc4de80, shader, values_what, values_its, values, textures_what, textures_its, textures);
    void *const rooms[] = {values_what, textures_what, values_its, textures_its};
    for (void *const one : rooms) tell(0xc09bd0, heap(), one);
    return self;
}

// ---- 0x9719c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall look_drawn(uint8_t *self, int32_t from, int32_t to) {   // models of one look, put together and drawn at once
    g_repeats_zzzzzd++;
    enum : uint32_t { ITEMS = 0, ITEM = 0xd0, SEEN = 0xc, ORDER = 0x90, VERTICES_MANY = 0xb8, INDICES_MANY = 0xbc, POOL = 0x10ffa14, WAYS = 0x10f2d70, WAY_SET = 0x13d2888, STATS = 0x1400318 };
    enum : uint32_t { MODEL = 0x58, MESH = 0x5c, TEXTURE = 0xb8, LOOK = 0xc0, MESHES = 0x3c, SKINS = 0x40, CORNERS = 0x18, INDICES = 0x1c, POINTS = 0x20, TRIANGLES = 0x24, FILLED = 8, FILLED_DONE = 0xc };
    const uint32_t FLOATS = 9, LIST = 3;   // (of a corner)
    struct Placed { int32_t item, unknown; };
    const auto item = [self](int32_t i) { return in<uint8_t *>(self, ITEMS) + in<Placed *>(self, ORDER)[i].item * ITEM; };
    const auto model_of = [](uint8_t *its) { return tell<void **>(0x40c380, at<void *>(POOL), in(its, MODEL)); };
    uint8_t *const first = item(from);
    const uint32_t colour = (uint32_t)whole((Exact)in<float>(self, SEEN) * at<const float>(0xf264c0)) << 24 | 0xffffff;
    const uint32_t one = 1, two = 1, look = in(first, LOOK);
    void *const device = at<void *>(DEVICE);
    uint32_t state[8];
    const int32_t *const u = &to;   // (what it is not asked for)
    const uint32_t begun = tell(0x5bab50, state, &look, &one, &two, &colour, u, u, u, u, u, u, u, u, u, u, u, u);
    ask(device, 0xac, in(first, TEXTURE), begun);
    of(0xcd6480, (void *)STATS);
    void *const vertices = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(in(self, VERTICES_MANY), 0x1205, 3);
    uint32_t *corners = (uint32_t *)(uintptr_t)ask(vertices, FILLED, 0u, in(self, VERTICES_MANY), 0u);
    const bool are_corners = corners != nullptr;
    if (are_corners) {
        for (int32_t i = from; i < to; i++) {
            uint8_t *const its = item(i);
            void **const model = model_of(its);
            const uint32_t which = in(its, MESH);
            void *const mesh = in<void **>(*model, MESHES)[which];
            const uint16_t *const skin = in<const uint16_t **>(*model, SKINS)[which];
            of(0xcc66b0, model);
            const uint32_t way = at<uint32_t>(WAYS + (*skin + at<uint32_t>(WAY_SET) * 8) * 4);
            ((void(__fastcall *)(void *, const uint16_t *, uint32_t, uint32_t *))way)(model[1], skin + 1, in(mesh, POINTS), corners);
            corners += in(mesh, CORNERS) * FLOATS;
        }
        ask(vertices, FILLED_DONE);
    }
    void *const indices = ((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(in(self, INDICES_MANY), LIST);
    uint16_t *next = (uint16_t *)(uintptr_t)ask(indices, FILLED, 0u, in(self, INDICES_MANY), 0u);
    if (next) {
        uint32_t before = 0;
        for (int32_t i = from; i < to; i++) {
            uint8_t *const its = item(i);
            void *const mesh = in<void **>(*model_of(its), MESHES)[in(its, MESH)];
            for (int32_t j = 0; j < in<int32_t>(mesh, INDICES); j++) *next++ = (uint16_t)(in<const uint16_t *>(mesh, TRIANGLES)[j] + before);
            before += in(mesh, CORNERS);
        }
        ask(indices, FILLED_DONE);
    }
    if (are_corners && next) {
        void *const drawn = (void *)(uintptr_t)((uint32_t(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(LIST, vertices, indices, in(self, INDICES_MANY), 0, 0, 0, 0, 0, 0);
        ask(at<void *>(DEVICE), 0x44, drawn);
        tell(0xcd63a0, (void *)STATS, drawn, 1u);
        if (!--in<uint16_t>(drawn, 4)) ask(drawn, 4);
    }
    released(vertices);
    released(indices);
}

// ---- 0x847c90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ground_shown(uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f) {   // the squares beneath a piece; of the newest coasters, one of them only where the track goes
    g_repeats_zzzzzd++;
    enum : uint32_t { DESIGN = 0x9c, PIECE = 0x94, PLACE = 0x24, SQUARES_WIDE = 0x10, SQUARES_LONG = 0x14, SQUARES = 0x18, SQUARE = 0x14, GROUND = 0x1313c88 };
    enum : uint8_t { THIRD = 3, HALVED = 0x15 };
    struct Corners { uint8_t at[4]; };
    struct Beneath {
        void *shape;
        uint32_t x, z, y, more[3];
    } beneath;
    of(0x827510, &beneath);
    tell(0x8470f0, self, &beneath, a, b, c, d, e, f);
    void *const shape = beneath.shape;
    if (!shape) return;
    void *const design = (void *)(uintptr_t)ask(self, DESIGN), *const piece = (void *)(uintptr_t)ask(self, PIECE);
    const auto drawn = [](uint32_t x, uint32_t z, uint32_t y, uint32_t corners) { tell(0x8e3690, at<void *>(GROUND), x, z, y, corners); };
    const auto each_square = [&](auto what) {
        for (int32_t z = 0; z < in<int32_t>(shape, SQUARES_LONG); z++)
            for (int32_t x = 0; x < in<int32_t>(shape, SQUARES_WIDE); x++) {
                uint32_t its_x, its_z;
                tell(0x828560, &beneath, x, z, &its_x, &its_z);
                what(x, z, its_x, its_z);
            }
    };
    const auto kind = [design] { return of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, design)); };
    if (design && piece && kind()[1] >= THIRD && kind()[0] == HALVED) {
        struct alignas(16) Track { float cells[16]; } first, last;
        const auto turn = [](Track &one) { return of(0xbc54b0, &one); };
        const uint32_t way = of(0x59a2d0, (void *)(uintptr_t)ask(self, PLACE));
        of(0xbc51e0, &first);
        of(0xbc51e0, &last);
        tell(0xbc9430, piece, way, 1u, 0u, &first, 0u);
        tell(0xbc9430, piece, way, 0u, 0u, &last, 0u);
        if (turn(first) || turn(last)) {
            tell(0xbc53d0, &last, beneath.x, beneath.z, 0u);
            uint32_t x = of(0xbc5420, &last), z = of(0xbc5450, &last);
            // the two corners that the track goes between, by the way that it goes
            enum Way : uint32_t { NORTH = 0, EAST = 2, SOUTH = 4, WEST = 6 };
            uint8_t is_up[4] = {};
            const auto corner = [&last] { return of<uint8_t>(0xbc5480, &last); };
            switch (of(0xbc53b0, &last)) {
            case NORTH: is_up[2] = corner(), is_up[0] = corner(); break;
            case EAST: is_up[1] = corner(), is_up[0] = corner(); break;
            case SOUTH: is_up[3] = corner(), is_up[1] = corner(), x--; break;
            case WEST: is_up[2] = corner(), is_up[3] = corner(), z--; break;
            }
            Corners there = {}, elsewhere = {};
            uint32_t higher = 0;
            const bool is_level = !turn(first), is_level_after = !is_level && !turn(last);
            if (!is_level && !is_level_after) higher = 1;
            for (uint32_t i = 0; i < 4; i++) {
                there.at[i] = is_up[i] ? 3 : is_level_after ? 2 : 0;
                elsewhere.at[i] = is_level || !is_up[i] ? 0 : is_level_after ? 2 : 3;
            }
            const auto packed = [](const Corners &all) { return (uint8_t)(all.at[3] << 6 | all.at[2] << 4 | all.at[1] << 2 | all.at[0]); };
            const uint32_t heights = packed(there), heights_elsewhere = packed(elsewhere);
            each_square([&](int32_t, int32_t, uint32_t its_x, uint32_t its_z) {
                if (its_x == x && its_z == z) drawn(its_x, its_z, beneath.y + higher, heights);
                else drawn(its_x, its_z, beneath.y, heights_elsewhere);
            });
            return;
        }
    }
    each_square([&](int32_t x, int32_t z, uint32_t its_x, uint32_t its_z) {
        const uint16_t height = in<uint16_t>(in<uint8_t *>(shape, SQUARES) + (in(shape, SQUARES_WIDE) * z + x) * SQUARE, 4);
        drawn(its_x, its_z, (uint16_t)(height + beneath.y), 0);
    });
}

// ---- 0xbda5c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall old_start_read(void *stream, uint32_t version, uint32_t is_turned, uint32_t is_long, int32_t skipped, uint32_t has_names, void **names, void *heard) {   // of an archive: how much there is of each kind, its names, and where every address in it is, said to who asks
    g_repeats_zzzzzd++;
    enum : uint32_t { KINDS = 9, NAMES = 0, ADDRESSES = 2, NEWEST = 5 };
    const auto read = [stream](void *to, uint32_t bytes) { tell(0xbe5020, stream, to, bytes); };
    const auto place = [stream] { return of(0xbe40b0, stream); };
    const auto go_to = [stream](uint32_t to) { tell(0xbe4090, stream, to); };
    const auto as_it_is = [&read] {
        uint32_t its;
        read(&its, 4);
        return its;
    };
    const auto turned = [is_turned](uint32_t its) { return (uint8_t)is_turned ? __builtin_bswap32(its) : its; };
    const auto number = [&] { return turned(as_it_is()); };
    uint32_t many[KINDS], sizes[KINDS], names_size = 0;
    int32_t addresses = 0;
    for (uint32_t kind = 0; kind < KINDS; kind++) {
        many[kind] = number();
        as_it_is();
        if (version == NEWEST && skipped) go_to(place() + skipped * 4);
        int32_t left = many[kind];
        uint32_t size = 0;
        if (kind == NAMES && (uint8_t)has_names) size = names_size = number(), left--;
        else if (kind == ADDRESSES && many[ADDRESSES]) size = addresses = number(), left--;
        for (; left > 0; left--) size += as_it_is();
        sizes[kind] = size;
    }
    if (version == NEWEST) {
        const uint32_t here = place();
        go_to(number() + here);
    }
    number();
    if (const uint32_t more = number()) go_to(place() + more * 4);
    const uint32_t start = place();
    if ((uint8_t)has_names) {
        *names = room_for_many(names_size);
        read(*names, names_size);
    }
    go_to(sizes[0] + sizes[1] + start);
    const int32_t step = (uint8_t)is_long ? 0x10 : 0xc;
    for (; addresses > 0; addresses -= step) {
        const uint32_t its = number();
        ask(heard, 8, (uint32_t)(uintptr_t)*names + its);
        go_to(place() + (step - 4));
    }
}

// ---- 0xc3d560 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall referred_again(uint8_t *self, void *symbols) {   // what this archive has of others', each looked up by its name; how many are not as they were
    g_repeats_zzzzzd++;
    enum : uint32_t { NAME = 0x24, IS_LONG = 0x64, FILE = 0x6c, FOUND = 0x98, VERSION = 0x30, HEADER = 0x3c, SECTION = 0x20, WARNS = 0x10f3058, NEWEST = 3 };
    struct Loader { void *of_kind; uint32_t given, unknown[2]; int32_t left; };
    struct Entry { uint32_t *to; const char *name; Loader *loader; uint32_t hash; };
    struct Section { uint32_t size, unknown; uint8_t *all; };
    struct Bits { uint32_t *words; int32_t many; };
    void *const file = in<void *>(self, FILE);
    if (in(file, VERSION) < NEWEST) return 0;
    const bool is_long = self[IS_LONG] != 0;
    Section &section = in<Section>(in<void *>(file, HEADER), SECTION);
    const uint32_t many = section.size / (is_long ? 0x10 : 0xc);
    Bits &found = in<Bits>(self, FOUND);
    if (!found.many && many) {
        tell(0xc3b8e0, &found, many);
        memset(found.words, 0, (uint32_t)((found.many + 0x1f) >> 3) & ~3u);
    }
    int32_t changed = 0;
    for (uint32_t i = 0; i < many; i++) {
        const bool has_hash = self[IS_LONG] != 0;
        Entry &its = *(Entry *)(section.all + i * (has_hash ? 0x10 : 0xc));
        uint32_t hash = has_hash ? its.hash : 0, how = 0;
        const uint32_t *const there = tell<const uint32_t *>(0xbd9a70, symbols, its.name, 0u, 0u, &hash, &how);
        const uint32_t mine = 1u << (i & 0x1f);
        const auto word = [&]() -> uint32_t & { return found.words[(int32_t)i >> 5]; };
        if (!there) {   // (it was, and is no longer)
            if (!(word() & mine)) continue;
            changed++;
            *its.to = 0;
            word() &= ~mine;
            if (its.loader) its.loader->left++;
            continue;
        }
        if (!(word() & mine) || *there != *its.to) changed++;
        *its.to = *there;
        if (word() & mine) continue;
        word() |= mine;
        Loader *const loader = its.loader;
        if (!loader) continue;
        if (!loader->left && at<uint8_t>(WARNS)) {
            Text said(nullptr);
            ((void(__fastcall *)(Block *, uint32_t))0xc3c100)(&said.block, i);
            const char *const letters = letters_of(said.block);
            Block &own = in<Block>(self, NAME);
            if (own->room <= own->length || own->bytes[own->length]) {
                tell(0xbd02b0, &own, own->length);
                own->bytes[own->length] = 0;
            }
            ((void(__cdecl *)(uint32_t, void *, const char *, const char *, const char *))0xc34850)(0xfb0ea0, self, (const char *)own->bytes, letters, its.name);
        }
        if (--loader->left) continue;
        if (Loader *const again = its.loader; again->of_kind) ask(again->of_kind, 0x14, again->given);   // (all that it waited for is there)
    }
    return changed;
}

// ---- 0x85eee0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Standing { uint8_t *shape; uint32_t unknown4, unknown8; int32_t y; uint32_t way, side; };
uint8_t __fastcall may_share(Standing *one, Standing *other, uint32_t x, uint32_t z) {   // whether two things may stand on the same square: the one that takes less of it is asked about
    g_repeats_zzzzzd++;
    enum : uint32_t { TAKES = 8, WIDE = 0x10, SQUARES = 0x18, IS_WHAT = 0x48, PATH = 0x13 };
    enum Takes : uint32_t { WHOLE = 0, MIDDLE = 1, MIDDLE_TOO = 2, EDGE = 3, QUARTER = 4, HALF = 5, POST = 6, CORNER = 7, MIDDLE_ALSO = 8, SORTS };
    static const uint8_t RANK[SORTS] = {6, 4, 4, 3, 0, 1, 5, 2, 4};
    struct Square { uint32_t unknown; int32_t low, high; const uint32_t *is_filled; uint32_t more; };
    static_assert(sizeof(Square) == 0x14);
    const auto takes = [](const Standing *its) { return (uint32_t)in<uint16_t>(its->shape, TAKES); };
    if (takes(one) < SORTS && takes(other) < SORTS && RANK[takes(other)] < RANK[takes(one)]) return may_share(other, one, x, z);
    const auto square_of = [x, z](Standing *its) -> const Square & {
        uint32_t its_x, its_z;
        tell(0x827530, its, x, z, &its_x, &its_z);
        return in<const Square *>(its->shape, SQUARES)[in(its->shape, WIDE) * its_z + its_x];
    };
    const Square &first = square_of(one), &second = square_of(other);
    const auto low = [](const Standing *its, const Square &square) { return square.low + its->y; };
    const auto high = [](const Standing *its, const Square &square) { return square.high + its->y; };
    if (low(one, first) >= high(other, second) || high(one, first) <= low(other, second)) return false;
    const auto is_filled = [](const Standing *its, const Square &square, int32_t y) {
        const uint32_t i = y - its->y - square.low;
        return square.is_filled[i >> 5] >> (i & 0x1f) & 1;
    };
    int32_t y = low(one, first) > low(other, second) ? low(one, first) : low(other, second);
    const int32_t end = high(one, first) < high(other, second) ? high(one, first) : high(other, second);
    while (y < end && !(is_filled(one, first, y) && is_filled(other, second, y))) y++;
    if (y >= end) return false;
    // both are there at one height
    uint32_t mine = takes(one), its = takes(other);
    const uint32_t way = one->way, its_way = other->way;
    const auto along = [&](uint32_t which) { return ((uint8_t(__fastcall *)(Standing *, Standing *, uint32_t))0x85cfd0)(one, other, which); };
    const auto is_middle = [](uint32_t kind) { return kind == MIDDLE || kind == MIDDLE_TOO || kind == MIDDLE_ALSO; };
    const auto is_across = [&] { return way <= 3 && its_way != (way + 2) % 4; };   // (not the other side)
    const auto is_path = [other] { return in(other->shape, IS_WHAT) == PATH; };
    switch (mine) {
    case WHOLE: return true;
    case QUARTER: {
        static const uint8_t SIDES[4][2] = {{0, 1}, {1, 2}, {0, 3}, {2, 3}};
        if (its == QUARTER) return one->side == other->side;
        if (its == HALF) return one->side <= 3 && (its_way == SIDES[one->side][0] || its_way == SIDES[one->side][1]);
        return its == WHOLE || its == POST;
    }
    case HALF:
        if (its == HALF) return is_across();
        return its == WHOLE || its == POST;
    case CORNER:
        if (its == CORNER) return is_across();
        if (its == EDGE) return way <= 3 && (its_way == way || its_way == (way + 1) % 4);
        if (its != WHOLE) return false;
        if (along(way)) return true;
        return along((int32_t)one->way + 1 <= 3 ? one->way + 1 : 0);
    case EDGE:
        if (its == EDGE) return way == its_way;
        return its == WHOLE ? along(way) : 0;
    case MIDDLE:
    case MIDDLE_TOO:
    case MIDDLE_ALSO:
        if (is_middle(its)) {
            if (mine == MIDDLE_ALSO) mine = MIDDLE_TOO;
            if (its == MIDDLE_ALSO) its = MIDDLE_TOO;
            return mine == its && way == its_way;
        }
        if (its != WHOLE) return false;
        return !is_path() || one->y - other->y < -1 || one->y - other->y > 3;
    case POST: {
        if (its != WHOLE || !is_path()) return true;
        const int32_t higher = one->y - other->y;
        return higher < -1 && higher > -3;
    }
    }
    return false;
}

// ---- 0xbc6f00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall ends_fit(struct TrackEnd *self, struct TrackEnd *other, uint32_t a, uint32_t b, uint32_t c, uint32_t how);
struct TrackEnd {   // of a piece of track: the first or the last, taken either way round
    uint8_t *piece;
    uint8_t flags;
    enum : uint32_t { VERSION = 0xe4, HAS_MORE = 0x400000, NAMELESS = 0x13d0a94 };
    bool is_first() const { return flags & 1; }
    bool is_turned() const { return flags & 2; }
    bool has(int32_t version) const { return in(piece, 0x18) & HAS_MORE && in<int32_t>(piece, VERSION) >= version; }
    uint32_t side() const {
        const uint32_t its = has(3) ? in(piece, 0x16c) : 0;
        return is_turned() && (its == 1 || its == 2) ? 3 - its : its;
    }
    uint8_t *end() const { return piece + (is_first() ? 0x38 : 0x54); }
    uint32_t bend() const {
        const uint32_t its = in(end(), 0x10);
        return is_turned() ? of(0xbc4b50, (void *)(uintptr_t)its) : its;
    }
    const char *joins() const { return in<const char *>(end(), 0x18); }
    void *more(uint32_t first, uint32_t last) const { return has(2) ? (void *)(piece + (is_first() ? first : last)) : (void *)NAMELESS; }
    void *goes_from() const { return more(0x14c, 0x154); }
    void *goes_to() const { return more(0x15c, 0x164); }
    void *takes() const { return more(0x13c, 0x144); }
    uint32_t group() const { return has(2) ? in(piece, is_first() ? 0x114 : 0x118) : 0; }
};
uint8_t __thiscall ends_fit(TrackEnd *self, TrackEnd *other, uint32_t a, uint32_t b, uint32_t c, uint32_t how) {
    g_repeats_zzzzzd++;
    enum How : uint32_t { STRICTLY, ANY_SLOPE, TURNED_STRICTLY, TURNED, LOOSELY };
    const uint32_t NOTHING = 7;
    const auto bend = [](TrackEnd *end) { return of(0xbc54b0, end); };
    const auto slope = [](TrackEnd *end) { return of(0xbc54e0, end); };
    const auto may_slope = [&] { return of<uint8_t>(0xbc3dc0, (void *)(uintptr_t)bend(self)) != 0; };
    if (self->side() != other->side()) return false;
    if (self->bend() == NOTHING || other->bend() == NOTHING) return false;
    switch (how) {
    case STRICTLY:
    case ANY_SLOPE: {
        const uint32_t mine = self->bend();
        if (mine != other->bend()) return false;
        const uint32_t its = slope(other);
        if (slope(self) != its && (how == STRICTLY || !may_slope())) return false;
        break;
    }
    case TURNED_STRICTLY:
    case TURNED: {
        const uint32_t its = of(0xbc4b50, (void *)(uintptr_t)bend(other));
        if (bend(self) != its) return false;
        const uint32_t its_slope = of(0xbc4c00, (void *)(uintptr_t)slope(other));
        if (slope(self) != its_slope && (how == TURNED_STRICTLY || !may_slope())) return false;
        break;
    }
    }
    if (how != LOOSELY) {
        const char *const mine = self->joins(), *const its = other->joins();
        if (mine != its && (!mine || !its || ((int(__cdecl *)(const char *, const char *))0xde22df)(mine, its))) return false;
        const auto goes = [](TrackEnd *one, TrackEnd *into) { return ((uint8_t(__fastcall *)(void *, void *, void *))0xbc5fd0)(one->goes_from(), one->goes_to(), into->takes()) != 0; };
        if (!goes(self, other) || !goes(other, self) || self->group() != other->group()) return false;
    }
    return tell<uint8_t>(0xbc5580, self, other, a, b, c, how, 1u);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xba2ac0[] = {0x6a, 0xff, 0x68, 0x78, 0xaa, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZD::GridWidened", 0xba2ac0, first_0xba2ac0, (&grid_widened), &g_repeats_zzzzzd);
static const uint8_t first_0xbf5f20[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x8b, 0xe9, 0x56, 0x8b, 0x75, 0x04, 0x83, 0x3e, 0x00};
REWRITE("RepeatsZZZZZD::PassesDrawn", 0xbf5f20, first_0xbf5f20, (&passes_drawn), &g_repeats_zzzzzd);
static const uint8_t first_0xbe2450[] = {0x83, 0xec, 0x34, 0x55, 0x8b, 0xe9, 0x33, 0xd2, 0x57, 0x8b, 0x7c, 0x24, 0x40, 0xc7};
REWRITE("RepeatsZZZZZD::ProgramMade", 0xbe2450, first_0xbe2450, (&program_made), &g_repeats_zzzzzd);
static const uint8_t first_0x9719c0[] = {0x83, 0xec, 0x34, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x90, 0x00, 0x00};
REWRITE("RepeatsZZZZZD::LookDrawn", 0x9719c0, first_0x9719c0, (&look_drawn), &g_repeats_zzzzzd);
static const uint8_t first_0x847c90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZD::GroundShown", 0x847c90, first_0x847c90, (&ground_shown), &g_repeats_zzzzzd);
static const uint8_t first_0xbda5c0[] = {0x81, 0xec, 0x80, 0x00, 0x00, 0x00, 0x53, 0x55, 0x56, 0x33, 0xdb, 0x57, 0x89, 0x54};
REWRITE("RepeatsZZZZZD::OldStartRead", 0xbda5c0, first_0xbda5c0, (&old_start_read), &g_repeats_zzzzzd);
static const uint8_t first_0xc3d560[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x48, 0x13, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZD::ReferredAgain", 0xc3d560, first_0xc3d560, (&referred_again), &g_repeats_zzzzzd);
static const uint8_t first_0x85eee0[] = {0x83, 0xec, 0x20, 0x53, 0x8b, 0xd9, 0x8b, 0x0b, 0x8b, 0x49, 0x08, 0x57, 0x8b, 0xfa};
REWRITE("RepeatsZZZZZD::MayShare", 0x85eee0, first_0x85eee0, (&may_share), &g_repeats_zzzzzd);
static const uint8_t first_0xbc6f00[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0x19, 0x8b, 0x43, 0x18, 0x55, 0x56, 0x57, 0xbf, 0x00};
REWRITE("RepeatsZZZZZD::EndsFit", 0xbc6f00, first_0xbc6f00, (&ends_fit), &g_repeats_zzzzzd);
