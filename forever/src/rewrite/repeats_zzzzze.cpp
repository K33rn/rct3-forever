// More of the same kind: models of all looks drawn together, shaders kept in a file read back, an archive opened, where a stall may open its door,
// which interest of a thing under the pointer is shown, an animation file's start, a thing of many references ended, a piece in hand shown before it is put.
#include "drawn_together.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <string.h>

namespace {

volatile long g_repeats_zzzzze;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
void unmade(void *all, uint32_t size, uint32_t ender) {   // (it begins with how many there are)
    if (!all) return;
    uint32_t *const start = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *start, ender);
    freed(start);
}
void *made_of(uint32_t many, uint32_t size, uint32_t maker, uint32_t ender) {
    if (!many) return nullptr;
    uint32_t *const start = (uint32_t *)room_for_many(many * size + 4);
    if (!start) return nullptr;
    *start = many;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(start + 1, size, many, maker, ender);
    return start + 1;
}

// ---- many models put together and drawn at once ----
// ---- 0x96a940 ----------------------------------------------------------------------------------------------------
void __fastcall all_looks_drawn(uint8_t *self) {   // each look has its own list
    g_repeats_zzzzze++;
    enum : uint32_t { LOOK = 0x18, TEXTURE = 0x28, IS_READY = 0x34, LISTS = 0x38, LISTS_MANY = 0x3c, SCENE = 0x78 };
    struct Placed { uint32_t model, mesh; void *place; };
    struct List { int32_t is_used; uint32_t unknown4, which[2], unknown10[4]; Placed *all; int32_t many; uint32_t corners, indices; uint32_t unknown30[2]; };
    static_assert(sizeof(List) == 0x38);
    const uint32_t texture = of(0xcc1c60, in<void *>(self, TEXTURE));
    const uint32_t look = in(self, LOOK), one = 1, none = 0;
    void *const device = at<void *>(DEVICE);
    uint32_t state[8];
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    const uint32_t begun = tell(0x499160, state, &look, &one, &none, u, u, u, u, u, u, u, u, u, u, u, u, u);
    ask(device, 0xac, texture, begun);
    of(0xcd6480, (void *)STATS);
    for (int32_t i = 0; i < in<int32_t>(self, LISTS_MANY); i++) {
        List &list = in<List *>(self, LISTS)[i];
        if (list.is_used <= 0 || list.many <= 0) continue;
        tell(0x9f8b40, in<void *>(called<void *>(0x425920), SCENE), list.which[0], list.which[1]);
        uint16_t *next = nullptr;
        drawn_together(
            list.corners, list.indices, list.many,
            [&list](int32_t j, uint32_t *to) {
                const Placed &its = list.all[j];
                const ModelOf model(its.model, its.mesh);
                model.ready();
                model.put_at(its.place, to);
                return model.mesh;
            },
            [&](int32_t j, uint16_t *start, uint16_t before) {
                if (!j) next = start;
                const Placed &its = list.all[j];
                const Mesh *const mesh = ModelOf(its.model, its.mesh).mesh;
                in_order(mesh, mesh->triangles, next, before);
                return mesh;
            });
        list.many = 0;
        list.corners = list.indices = 0;
    }
    in(self, IS_READY) = 0;
}
// ---- 0x977370 ----------------------------------------------------------------------------------------------------
void __thiscall sorted_drawn(uint8_t *self, uint8_t *const *all, int32_t many, uint8_t are_placed) {   // of what is seen through, by the side that it is seen from: the other three, last triangle first
    g_repeats_zzzzze++;
    enum : uint32_t { CORNERS = 0x48, INDICES = 0x4c, MODEL = 0x1c, MESH = 0x20, PLACE = 0x3c, SIDE = 0x50 };
    const int32_t SIDES = 3;
    uint16_t *next = nullptr;
    drawn_together(
        in(self, CORNERS), in(self, INDICES), many,
        [&](int32_t i, uint32_t *to) {
            uint8_t *const its = all[i];
            const ModelOf model(in(its, MODEL), in(its, MESH));
            model.ready();
            if (are_placed) model.put_at(in<void *>(its, PLACE), to);
            else model.put(to);
            return model.mesh;
        },
        [&](int32_t i, uint16_t *start, uint16_t before) {
            if (!i) next = start;
            uint8_t *const its = all[i];
            const Mesh *const mesh = ModelOf(in(its, MODEL), in(its, MESH)).mesh;
            const int32_t side = in<int32_t>(its, SIDE);
            const bool is_back = side >= SIDES;
            const uint16_t *const from = mesh->triangles + mesh->indices * (is_back ? side - SIDES : side);
            if (!is_back) in_order(mesh, from, next, before);
            else
                for (int32_t left = mesh->indices / 3, at_end = mesh->indices; left > 0; left--) {
                    at_end -= 3;
                    for (uint32_t k = 0; k < 3; k++) *next++ = from[at_end + k] + before;
                }
            return mesh;
        });
}

// ---- shaders made before, from their file ----
struct Filled { uint32_t many, room, unknown; void **all; };
bool read(void *from, void *to, uint32_t bytes) { return tell(0xbe5020, from, to, bytes) == bytes; }
void to_next_word(void *file) { tell(0xbe4090, file, (of(0xbe40b0, file) + 3) & ~3u); }
struct SharedFile {
    uint32_t words[4];
    explicit SharedFile(uint32_t name) { tell(0xbe5b20, this, name, 0u); }
    ~SharedFile() { of(0xbe4f30, this); }
};
// ---- 0xc4f280 ----------------------------------------------------------------------------------------------------
uint8_t __fastcall shaders_read(uint8_t *self) {   // four kinds, the first of each being none
    g_repeats_zzzzze++;
    enum : uint32_t { NAME = 0xfb716c, MARK = 0x434353, VERSION = 0x10000, KINDS = 4, LISTS = 0xc };
    static const struct { uint32_t emptied, room, read; } HOW[KINDS] = {{0xc479c0, 0xc48bd0, 0xc48e30}, {0xc47a50, 0xc48c30, 0xc4a180}, {0, 0xc48c90, 0xc4d000}, {0, 0xc48cf0, 0xc4d380}};
    of(0xc4ef00, self);
    SharedFile file(NAME);
    const auto all_read = [&] {
        struct { uint32_t mark, version, many[KINDS]; } header;
        if (!of<uint8_t>(0xbe40d0, &file) || !read(&file, &header, sizeof(header)) || header.mark != MARK || header.version != VERSION) return false;
        for (uint32_t kind = 0; kind < KINDS; kind++) {
            Filled &list = in<Filled>(self, LISTS + kind * sizeof(Filled));
            const uint32_t many = header.many[kind];
            const auto added_to = [&list, kind](void *one) {
                tell(HOW[kind].room, &list, list.many + 1);
                list.all[list.many] = one;
                list.many++;
            };
            if (HOW[kind].emptied) tell(HOW[kind].emptied, &list, many);
            else {
                freed(list.all);
                list.many = 0;
                list.room = many;
                list.all = many ? (void **)room_for_many(many * 4) : nullptr;
            }
            added_to(nullptr);
            for (uint32_t i = 1; i < many; i++) {
                added_to(of<void *>(HOW[kind].read, &file));
                if (!list.all[list.many - 1]) return false;
            }
        }
        return true;
    };
    if (all_read()) return true;
    of(0xc4ef00, self);
    of(0xc48240, self);
    return false;
}
struct Constants { uint16_t *values, *textures; Block *values_named, *textures_named; uint32_t values_many, textures_many, size; };
// ---- 0xc4d000 ----------------------------------------------------------------------------------------------------
Constants *__fastcall constants_read(void *file) {   // what a shader is given: the names, then what each is
    g_repeats_zzzzze++;
    const uint32_t MARK = 0x4c434443;
    Constants *const made = (Constants *)memory(sizeof(Constants));
    if (made) memset(made, 0, sizeof(*made));
    const auto shapes = [](uint32_t many) -> uint16_t * {
        uint16_t *const all = many ? (uint16_t *)room_for_many(many * 2) : nullptr;
        if (all) ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0x402b90)(all, 2, many, 0x413d70);
        return all;
    };
    const auto names = [](uint32_t many) { return (Block *)made_of(many, sizeof(Block), 0x448170, 0x403de0); };
    const auto all_read = [&] {
        uint32_t mark;
        if (!read(file, &mark, 4) || mark != MARK || !read(file, &made->values_many, 4) || !read(file, &made->textures_many, 4) || !read(file, &made->size, 4)) return false;
        made->values_named = names(made->values_many);
        made->textures_named = names(made->textures_many);
        made->values = shapes(made->values_many);
        made->textures = shapes(made->textures_many);
        for (uint32_t i = 0; i < made->values_many; i++) {   // (it is given both in registers of its own)
            uint8_t is_read;
            __asm__ volatile("call *%[fn]" : "=a"(is_read) : "b"(&made->values_named[i]), "D"(file), [fn] "r"(0xc43f90u) : "ecx", "edx", "memory", "cc");
            if (!is_read) return false;
        }
        for (uint32_t i = 0; i < made->textures_many; i++) {
            Block &name = made->textures_named[i];
            uint32_t letters;
            if (!read(file, &letters, 4)) return false;
            tell(0xbd0350, &name, letters);
            if (name->holders > 1) {
                name->holders--;
                void *const room = memory(sizeof(TextBlock));
                name = room ? tell<Block>(0xbcfa40, room, (const char *)name->bytes, name->length) : nullptr;
            }
            if (!name->length) {
                tell(0xbd02b0, &name, 1u);
                name->length = 1;
            }
            if (!read(file, name->bytes, letters)) return false;
            to_next_word(file);
        }
        if (!read(file, made->values, made->values_many * 2) || !read(file, made->textures, made->textures_many * 2)) return false;
        to_next_word(file);
        return true;
    };
    if (all_read()) return made;
    if (made) {
        of(0xc4a6a0, made);
        destroyed(made);
    }
    return nullptr;
}

// ---- 0xc41060 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall archive_opened(uint8_t *self, void *asked, void *heard) {   // with all of its parts, each a file; what was only for the opening is let go
    g_repeats_zzzzze++;
    enum : uint32_t { FILE = 0x28, PARTS = 0x2c, HAS_FILES = 0x30, FIXED = 0x38, COUNTS = 0x40, RELOCATED = 0x48, PARTS_MANY = 0x60, STARTS = 0x78, NAMES = 0x7c, IS_WHOLE = 0xa0, HEARD = 0xb4, LOCK = 0x98 };
    struct Moved { uint32_t unknown[3]; void *from, *to; };
    struct AllMoved { uint32_t many; Moved *all; } &moved = in<AllMoved>(self, RELOCATED);
    const auto heard_now = [self] { return in<void *>(self, HEARD); };
    in<void *>(self, HEARD) = heard;
    if (!tell<uint8_t>(0xc3e840, self, ~0u)) return false;
    void *const lock = in<void *>(called<void *>(0xc374c0), LOCK);
    ask(lock, 8);
    of(0xc3f330, self);
    tell(0xc40730, self, heard_now());
    if (in<int32_t>(self, PARTS_MANY) > 1) tell(0xc40480, self, heard_now());
    else {
        const uint32_t start = of(0xc3b860, self);
        *in<uint32_t *>(self, STARTS) = start;
        tell(0xc3c850, self, heard_now(), ~0u);
        for (int32_t i = 0; i < in<int32_t>(self, PARTS); i++) tell(0xc3d090, self, i);
        of(0xc3d1d0, self);
    }
    struct Reading {
        uint32_t words[8];
        Reading(void *file, void *lock) { tell(0xc30290, this, file, lock, 0u); }
        ~Reading() { of(0xc30c80, this); }
    } reading(in<void *>(self, FILE), lock);
    const auto closed = [self] {
        if (void *const file = in<void *>(self, FILE)) {
            of(0xc51040, file);
            destroyed(file);
        }
        in(self, FILE) = 0;
    };
    const auto let_go_of = [self](uint32_t where) {
        void *&its = in<void *>(self, where);
        if (its) freed(its);
        its = nullptr;
    };
    tell(0xc3d890, self, &reading, asked, ~0u, lock);
    if (!self[IS_WHOLE] && in<int32_t>(self, PARTS_MANY) > 1) {
        for (int32_t i = 0; i < in<int32_t>(self, PARTS); i++) {
            if (self[HAS_FILES]) {
                closed();
                tell(0xc3e840, self, i);
            }
            tell(0xc3ff60, self, asked, heard_now(), lock, i);
            of(0xc569b0, in<void *>(self, FILE));
            tell(0xc40280, self, heard_now(), lock, i);
        }
        if (moved.all) {
            for (uint32_t i = 0; i < moved.many; i++) {
                if (void *const from = moved.all[i].from) freed(from);
                if (void *const to = moved.all[i].to) freed(to);
            }
            freed(moved.all);
            moved.all = nullptr;
        }
        if (void *const fixed = in<void *>(self, FIXED)) {
            unmade(fixed, 4, 0x403de0);
            in(self, FIXED) = 0;
        }
        let_go_of(COUNTS);
        if (in(self, NAMES))
            for (uint32_t i = 0; i < in(self, PARTS); i++)
                if (void *const name = in<void **>(self, NAMES)[i]) freed(name);
        let_go_of(NAMES);
        let_go_of(STARTS);
    }
    closed();
    ask(lock, 0xc);
    return true;
}

// ---- 0xb9f120 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall door_found(uint8_t *self, void *thing, int32_t *to_x, int32_t *to_z, uint32_t *to_way) {   // of the building that a thing stands in: a square of it near there, on level ground, with a side that is open
    g_repeats_zzzzze++;
    enum : uint32_t { WIDE = 0x64, HIGH = 0x68, SQUARES = 0x6c, BUILDINGS = 0x74, IS_THERE = 0x20, HAS_DOORS = 0x4c, CLOSE_BY = 6, GROUND = 0x54, IS_LOADED = 0x2c, WALKS = 0x12f468c };
    enum Way : uint32_t { WEST = 1, NORTH = 2, EAST = 4, SOUTH = 8 };
    enum Known : uint16_t { WALKED = 0x40, CAN_WALK = 0x80, HAS_HEIGHT = 0x100, IS_BUILT = 0x200, BUILT_KNOWN = 0x400 };
    struct Square { int32_t building; uint32_t kind, unknown[4]; };
    struct Building { uint8_t bytes[0xb8]; };
    struct Walks { uint32_t unknown[2]; int32_t wide; uint32_t unknown_c; uint16_t *known; uint32_t unknown14[7]; float *heights; };
    const float *const place = (const float *)(of<uint8_t *>(0xb448b0, thing) + 0x30);
    const float x_there = place[0], z_there = place[2];
    uint8_t *const world = called<uint8_t *>(0x40a090);
    if (!(world[IS_LOADED] & 1)) of(0x800860, world);
    uint8_t x_of, z_of;
    tell(0x8bcc90, in<void *>(world, GROUND), x_there, z_there, &x_of, &z_of);
    const int32_t &wide = in<int32_t>(self, WIDE), &high = in<int32_t>(self, HIGH);
    const auto building_at = [&](int32_t x, int32_t z) { return in<Square *>(self, SQUARES)[wide * z + x].building; };
    const auto is_in = [&](int32_t x, int32_t z) { return x >= 0 && z >= 0 && x < wide && z < high; };
    if (!is_in(x_of, z_of)) return false;
    const int32_t building = building_at(x_of, z_of);
    if (building < 0) return false;
    uint8_t *const its = in<Building *>(self, BUILDINGS)[building].bytes;
    if (!its[IS_THERE] || in<int32_t>(its, HAS_DOORS) < 1) return false;
    for (int32_t x = x_of - (int32_t)CLOSE_BY; x <= x_of + (int32_t)CLOSE_BY; x++)
        for (int32_t z = z_of - (int32_t)CLOSE_BY; z <= z_of + (int32_t)CLOSE_BY; z++) {
            if ((is_in(x, z) ? building_at(x, z) : -1) != building) continue;
            Walks *walks = at<Walks *>(WALKS);
            if (!walks) walks = called<Walks *>(0x494470);
            // what is known of a square is asked for once
            uint16_t &known = walks->known[walks->wide * z + x];
            if (!(known & BUILT_KNOWN)) known |= tell<uint8_t>(0x494920, walks, x, z) ? IS_BUILT | BUILT_KNOWN : BUILT_KNOWN;
            if (!(known & IS_BUILT) || tell<int32_t>(0x4948d0, walks, x, z) != building) continue;
            if (!(known & HAS_HEIGHT)) {
                known |= HAS_HEIGHT;
                float &height = walks->heights[walks->wide * z + x];
                height = tell<float>(0x492ed0, walks, x, z);
            }
            if (walks->heights[walks->wide * z + x] > 0) continue;
            if (!(known & WALKED)) known |= tell<uint8_t>(0x492730, walks, x, z) ? WALKED | CAN_WALK : WALKED;
            if (!(known & CAN_WALK) || in<Square *>(self, SQUARES)[wide * z + x].kind != 2) continue;
            const auto is_open = [&](int32_t to_x, int32_t to_z) { return !is_in(to_x, to_z) || building_at(to_x, to_z) == -1; };
            const uint32_t way = is_open(x - 1, z) ? WEST : is_open(x + 1, z) ? EAST : is_open(x, z - 1) ? SOUTH : is_open(x, z + 1) ? NORTH : 0;
            if (!way || !tell<uint8_t>(0xb9ac20, self, x, z, way)) continue;
            *to_x = x, *to_z = z, *to_way = way;
            return true;
        }
    return false;
}

// ---- 0x6fd860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall pointed_at(uint8_t *self, void *thing, uint32_t given) {   // what of a thing is of interest: itself, or what it stands for
    g_repeats_zzzzze++;
    enum : uint32_t { CAR = 0x130b5c8, OF_RIDE = 0x13063d0, GUEST = 0x12f51b4, ANIMAL = 0x13cde74, STAFF = 0x13d0680, CARRIES = 0x130bbec, RIDE = 0x13063bc };
    enum : uint32_t { OWNER = 0xbc, RIDE_OF = 0x38, KIND = 0xa8, HEARD = 0x48, NO_INTEREST = 0x13 };
    enum Shown : uint32_t { A_GUEST = 1, A_RIDE = 2, A_CAR = 7, AN_ANIMAL = 8, A_WORKER = 9 };
    uint8_t *const car = part_in(thing, CAR), *const of_ride = part_in(thing, OF_RIDE);
    uint8_t *guest = part_in(thing, GUEST), *animal = part_in(thing, ANIMAL), *worker = part_in(thing, STAFF);
    void *ride = of_ride ? in<void *>(of_ride, RIDE_OF) : nullptr;
    const auto told = [self] {
        if (void *const heard = in<void *>(self, HEARD)) of(0x6f22f0, heard);
        return true;
    };
    if (car) {
        void *carried = nullptr;
        if (has_object(car + OWNER)) {   // (one that belongs to nothing keeps the ride found before)
            uint8_t *const carries = part_of(car + OWNER, CARRIES);
            if (carries) carried = (void *)(uintptr_t)ask(carries + 0x40, 0x48);
            ride = part_of(car + OWNER, RIDE);
        }
        if (carried) guest = part_in(carried, GUEST), animal = part_in(carried, ANIMAL), worker = part_in(carried, STAFF);
        else if (of(0x829aa0, car)) return told();
    }
    void *what;
    uint32_t kind;
    if (worker) what = worker, kind = A_WORKER;
    else if (guest) {
        if (*in<uint8_t *>(guest, KIND) == NO_INTEREST || (uint8_t)ask(guest, 0x38)) return false;
        what = guest, kind = A_GUEST;
    } else if (animal) what = animal, kind = AN_ANIMAL;
    else if (ride) what = ride, kind = A_RIDE;
    else if (car) what = car, kind = A_CAR;
    else return false;
    tell(0x6fd710, self, what, kind, given);
    return told();
}

// ---- 0xbda190 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall model_file_begun(int32_t *version, uint8_t *is_turned, uint8_t *is_long, int32_t *skipped, void *stream) {   // what sort of file it is, and what others it names passed over
    g_repeats_zzzzze++;
    enum : uint32_t { TURNED_LONG = 2, OLDEST = 1, OLDER = 4, NEWEST = 5 };
    const auto taken = [stream](void *to, uint32_t bytes) { tell(0xbe5020, stream, to, bytes); };
    const auto place = [stream] { return of(0xbe40b0, stream); };
    const auto go_to = [stream](uint32_t to) { tell(0xbe4090, stream, to); };
    char mark[4];
    taken(mark, 4);
    if (memcmp(mark, "FGRK", 4)) return false;
    uint8_t how, unknown[3];
    taken(&how, 1);
    for (uint8_t &one : unknown) taken(&one, 1);
    *is_long = how >> 1 & 1;
    how &= ~TURNED_LONG;
    *is_turned = how != 0;
    const auto as_it_is = [&taken] {
        uint32_t its;
        taken(&its, 4);
        return its;
    };
    const auto number = [&] {
        const uint32_t its = as_it_is();
        return (int32_t)(how ? __builtin_bswap32(its) : its);
    };
    const auto half = [&taken] {
        uint16_t its;
        taken(&its, 2);
        return its;
    };
    const auto names_passed = [&] {
        for (int32_t left = number(); left > 0; left--) {
            const uint16_t its = half(), length = how ? __builtin_bswap16(its) : its;
            go_to(place() + (int16_t)length);
        }
    };
    const int32_t its_version = number();
    if (its_version != OLDEST && its_version != OLDER && its_version != NEWEST) return false;
    *version = its_version;
    if (its_version != OLDEST) go_to(as_it_is());
    *skipped = its_version == OLDER;
    if (its_version == NEWEST) {
        // turned as a whole number is, so that of a turned file's only its sign is left: as the game has it
        const auto small = [&] {
            const uint32_t its = (int32_t)(int16_t)half();
            return (int16_t)(how ? __builtin_bswap32(its) : its);
        };
        const int16_t its = small();
        small();
        if (its) {
            const uint32_t here = place();
            go_to(number() + here);
        }
        *skipped = its;
    }
    names_passed();
    names_passed();
    const int32_t many = number();
    const auto text_passed = [&] { ((void(__fastcall *)(void *, uint8_t))0xbda140)(stream, how != 0); };
    for (int32_t i = 0; i < many; i++) {
        text_passed();
        text_passed();
        as_it_is();
        text_passed();
    }
    if (its_version == NEWEST) go_to(place() + many * 8);
    return true;
}

// ---- 0x56ecf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall station_ended(uint8_t *self) {   // its people are told; then all that it has and refers to is let go
    g_repeats_zzzzze++;
    enum : uint32_t { PARTS = 0xc0, PARTS_MANY = 0xc4, PART = 0x1c, ALL = 0x2e8, ALL_MANY = 0x2f4, FIRST_TEXT = 0xd0, SECOND_TEXT = 0xd4 };
    const auto ended = [self](uint32_t where) { reference_ended((uint32_t *)(self + where)); };
    tables_set(self, {{0, 0xf3b628}, {4, 0xf3b624}, {0x40, 0xf3b620}});
    if (of(0x564420, self)) tell(0x5d9640, of<void *>(0x564420, self), self);
    for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) of(0x564680, in<uint8_t *>(self, PARTS) + i * PART);
    for (int32_t i = 0; i < in<int32_t>(self, ALL_MANY); i++)
        if (void *const one = in<void *>(self, ALL + i * 4)) ask(one, 0, 1u);
    of(0x5604c0, self);
    of(0xbd1880, self + 0x294);
    ended(0x23c);
    ended(0x1e4);
    of(0x7e5100, self + 0x18c);
    ended(0x100);
    ended(0xd8);
    let_go(in<Block>(self, SECOND_TEXT));
    let_go(in<Block>(self, FIRST_TEXT));
    unmade(in<void *>(self, PARTS), PART, 0x506810);
    in(self, PARTS) = 0;
    ended(0x9c);
    ended(0x80);
    ended(0x44);
    of(0x800940, self);
}

// ---- 0x843d60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_shown(void *self, uint8_t is_put, uint32_t x, uint32_t z, int32_t *y, uint32_t *turned, void *room, uint32_t group, int32_t price, uint32_t a, uint32_t b, uint8_t is_quiet) {   // a piece in hand, where it would go and whether it may; or put there
    g_repeats_zzzzze++;
    enum : uint32_t { SHOWS = 0x10edc38, FLAGS = 0x1313c64, IS_FREE = 0x14, IS_LOADED = 0x2c, GROUND = 0x54, WIDE = 4, LONG = 5 };
    enum : uint32_t { FOLLOWS = 1, IS_ON = 2, MOVED = 4, AGAIN = 0x20 };
    enum : uint32_t { BOX = 0x1c, TURNED = 0x24, IS_FLAT = 0x28, PRICED = 0x54, PUT = 0x58, TURN = 0x5c, SHOWN = 0x60, HAS_GROUND = 0x70, FOLLOWS_GROUND = 0x74 };
    const int32_t LOWEST = -500;
    struct Box { int32_t x, z, x_to, z_to, y, unknown; } box = {};
    static_assert(sizeof(Box) == 0x18);
    const auto shows = [] { return called<void *>(0x436100); };
    const auto is_free = [] { return called<uint8_t *>(0x40e0b0)[IS_FREE] != 0; };
    const auto is_so = [self](uint32_t what) { return (uint8_t)ask(self, what) != 0; };
    const auto limits = [] {
        struct { int32_t wide, long_; } its;
        uint8_t *const world = called<uint8_t *>(0x40a090);
        if (!(world[IS_LOADED] & 1)) of(0x800860, world);
        const uint8_t *const ground = in<uint8_t *>(world, GROUND);
        its.wide = ground[WIDE], its.long_ = ground[LONG];
        return its;
    };
    const auto kept_in = [](int32_t its, int32_t many) {
        const int32_t from = its < 0 ? 0 : its;
        return from > many - 1 ? many - 1 : from;
    };
    if (is_free()) price = -1;
    ask(self, BOX, &box);
    uint32_t may = true;
    bool is_shown = false;
    if (is_so(HAS_GROUND)) {
        shows();
        is_shown = at<uint32_t>(SHOWS) && at<uint32_t>(FLAGS) & IS_ON;
    }
    if (is_so(IS_FLAT)) {
        shows();
        at<uint32_t>(FLAGS) |= MOVED;
        shows();
        at<uint32_t>(FLAGS) |= AGAIN;
        ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(0x31, 0);
    } else if (is_shown && is_so(FOLLOWS_GROUND)) {
        shows();
        if (at<uint32_t>(SHOWS) && at<uint32_t>(FLAGS) & IS_ON && at<uint32_t>(FLAGS) & FOLLOWS) *y = tell<int32_t>(0x8dcee0, shows(), &box);
    }
    uint32_t cost = 0;
    if (room) may = tell<uint8_t>(0x80b6b0, room, x, z, y, ask(self, TURNED), turned, &box, group, &cost, 1u);
    const uint32_t way_was = of(0x59a2d0, (void *)(uintptr_t)ask(self, TURNED));
    int32_t turn = of(0x59a2d0, (void *)(uintptr_t)*turned) - way_was;
    if (turn < 0) turn += 4;
    uint32_t why = 0;
    if ((uint8_t)may && !is_free()) may = *y >= LOWEST;
    if ((uint8_t)may) may = (uint8_t)ask(self, PRICED, x, z, *y, &box, turn, price, a, &why, 0u, cost);
    ask(self, PUT, (uint32_t)is_put, may, x, z, *y, &box, turn, a, b);
    ask(self, TURN, *turned);
    ask(self, BOX, &box);
    if (is_shown) {
        if (!is_put) of(0x8de200, shows());
        else if (!is_so(IS_FLAT)) tell(0x8dee80, shows(), &box, *y, 0u);
        else if (why == 2) {   // (it is raised, unless there is something round it)
            const auto ground = limits();
            const int32_t from_x = box.x - 1 < 0 ? 0 : box.x - 1, from_z = box.z - 1 < 0 ? 0 : box.z - 1;
            const int32_t to_x = box.x_to < ground.wide - 1 ? box.x_to : ground.wide - 1, to_z = box.z_to < ground.long_ - 1 ? box.z_to : ground.long_ - 1;
            bool are_level = true;
            for (int32_t its_z = from_z; its_z <= to_z; its_z++)
                for (int32_t its_x = from_x; its_x <= to_x; its_x++) {
                    uint32_t unknown;
                    uint8_t is_level;
                    if (tell(0x93dbf0, called<void *>(0x436770), its_x, its_z, &unknown, &is_level) && is_level) continue;
                    are_level = false;
                    break;
                }
            if (are_level) {
                const int32_t height = whole((Exact)box.y - at<const float>(0xf27630));
                tell(0x8dee80, shows(), &box, height, 1u);
            }
        }
    }
    if (is_shown) ask(self, SHOWN);
    if (is_put) return;
    if (is_quiet) called(0x85c890);
    const auto ground = limits();
    const int32_t to_z = kept_in(box.z_to + 1, ground.long_), to_x = kept_in(box.x_to + 1, ground.wide), from_z = kept_in(box.z - 1, ground.long_), from_x = kept_in(box.x - 1, ground.wide);
    tell(0x724580, called<void *>(0x40a010), from_x, from_z, to_x, to_z);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x96a940[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x58, 0x53, 0x55, 0x56, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZE::AllLooksDrawn", 0x96a940, first_0x96a940, (&all_looks_drawn), &g_repeats_zzzzze);
static const uint8_t first_0x977370[] = {0x83, 0xec, 0x20, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x8b, 0x4d, 0x48, 0x57, 0x6a, 0x03};
REWRITE("RepeatsZZZZZE::SortedDrawn", 0x977370, first_0x977370, (&sorted_drawn), &g_repeats_zzzzze);
static const uint8_t first_0xc4f280[] = {0x6a, 0xff, 0x68, 0x68, 0x1d, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZE::ShadersRead", 0xc4f280, first_0xc4f280, (&shaders_read), &g_repeats_zzzzze);
static const uint8_t first_0xc4d000[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x47, 0x1b, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZE::ConstantsRead", 0xc4d000, first_0xc4d000, (&constants_read), &g_repeats_zzzzze);
static const uint8_t first_0xc41060[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x08, 0x16, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZE::ArchiveOpened", 0xc41060, first_0xc41060, (&archive_opened), &g_repeats_zzzzze);
static const uint8_t first_0xb9f120[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZE::DoorFound", 0xb9f120, first_0xb9f120, (&door_found), &g_repeats_zzzzze);
static const uint8_t first_0x6fd860[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x20, 0x57, 0x33, 0xff, 0x3b};
REWRITE("RepeatsZZZZZE::PointedAt", 0x6fd860, first_0x6fd860, (&pointed_at), &g_repeats_zzzzze);
static const uint8_t first_0xbda190[] = {0x83, 0xec, 0x0c, 0x53, 0x56, 0x8b, 0x74, 0x24, 0x20, 0x57, 0x6a, 0x04, 0x8d, 0x44};
REWRITE("RepeatsZZZZZE::ModelFileBegun", 0xbda190, first_0xbda190, (&model_file_begun), &g_repeats_zzzzze);
static const uint8_t first_0x56ecf0[] = {0x6a, 0xff, 0x68, 0x6d, 0xf9, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZE::StationEnded", 0x56ecf0, first_0x56ecf0, (&station_ended), &g_repeats_zzzzze);
static const uint8_t first_0x843d60[] = {0x83, 0xec, 0x2c, 0x56, 0x8b, 0xf1, 0xe8, 0x45, 0xa3, 0xbc, 0xff, 0x8a, 0x48, 0x14};
REWRITE("RepeatsZZZZZE::PieceShown", 0x843d60, first_0x843d60, (&piece_shown), &g_repeats_zzzzze);
