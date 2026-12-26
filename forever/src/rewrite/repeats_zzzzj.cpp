// More functions that ask what a thing refers to: people, pools and pieces of rides ended, a park's loaded parts read, amounts counted,
// Windows' devices taken hold of, fields to change made.
#include "drawn_alike.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzj;

enum : uint32_t { TEXTS = 0x1303cfc, PICTURES = 0x13d0e04, NO_REFERENCE = 0xf26ae0 };

template <class R = uint32_t, class... A> R by_com(void *object, uint32_t slot, A... a) {   // (one of Windows' own: it is given itself first)
    return ((R(__stdcall *)(void *, A...))in(in<void *>(object, 0), slot))(object, a...);
}
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void freed_at(void *self, uint32_t offset) {
    if (void *const room = in<void *>(self, offset)) {
        freed(room);
        in(self, offset) = 0;
    }
}
void ended_at(void *self, uint32_t offset) {   // a reference of a class with nothing more to end
    reference_ended((uint32_t *)((uint8_t *)self + offset));
}
void sign_gone(void *self, uint32_t offset) {
    const int32_t sign = in<int32_t>(self, offset);
    if (sign < 0) return;
    tell(0x734360, called<void *>(0x47dbd0), sign);
    in(self, offset) = ~0u;
}
template <uint32_t ID> uint8_t *whose(Node *node) { return ((Reference *)node->value)->its<ID>(); }
bool is_last(const Node *node) { return !node->next; }
Block with_letters(const char *letters) { return letters ? wide_text(letters) : no_wide_text(); }

// ---- 0x800460 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall loaded_from(uint8_t *self, Block given) {   // a part of a park by its name: how that went is told, or what was found is taken
    g_repeats_zzzzj++;
    enum : uint32_t { HOW = 4, NAME = 8, SAYS = 0x800340, TAKES = 4 };
    enum Went : uint32_t { CANNOT = 2, IS_WRONG = 3, IS_WRONG_TOO = 4 };
    const Text name(given);
    const uint32_t how = ((uint32_t(__fastcall *)(const Text *, uint32_t, uint32_t, uint32_t))0x802330)(&name, 0, 0, 0);
    in(self, HOW) = how;
    Block &its = in<Block>(self, NAME);
    text_shared(its, name.block);
    switch ((int32_t)in(self, HOW)) {
        case CANNOT: {
            Text says;
            {
                const GameTextRef found("ManagedObject_Unloadable");
                says.block = words_of(found);
            }
            {
                const Text mark(wide_text("%NAME%"));
                ((void(__fastcall *)(Text *, const Text *, const Block *))0xcd23a0)(&says, &mark, &its);
            }
            const Block title = wide_text("");
            tell(SAYS, self, says.shared(), title, 0u, 1u);
            break;
        }
        case IS_WRONG: case IS_WRONG_TOO: {
            const Block title = wide_text("");
            const GameTextRef found("ManagedObject_ContentError");
            tell(SAYS, self, words_of(found), title, 0u, 1u);
            break;
        }
        default: ask(self, TAKES, &its, in(self, HOW), 1u);
    }
}

// ---- 0x7538b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall library_for(uint8_t *self, const Text *path) {   // one that there is, or a new one for that place
    g_repeats_zzzzj++;
    struct One { int32_t holders; uint32_t place; Block path; uint32_t library[0xe]; };
    static_assert(sizeof(One) == 0x44);
    enum : uint32_t { ALL = 0, MANY = 4, GONE = 0x10, FROM = 0x18, TO = 0x1c };
    if (in(self, MANY) != in(self, GONE))
        for (One **one = in<One **>(self, ALL) + in<int32_t>(self, FROM); one < in<One **>(self, ALL) + in<int32_t>(self, TO); one++) {
            if (!*one) continue;
            uint8_t compares = 0;
            if (tell<int32_t>(0xcd5640, &compares, path, &(*one)->path)) continue;
            (*one)->holders++;
            return (*one)->library;
        }
    One *const made = (One *)memory(sizeof(One));
    if (made) {
        made->path = no_wide_text();
        of(0xbdbd90, made->library);
    }
    made->holders = 1;
    made->place = tell(0xcdee80, self, made);
    text_shared(made->path, path->block);
    const FilesHeld held;
    {
        const Bytes in_bytes(path->block);
        Source source;
        looks_in(made->library, 0, source_in(source, in_bytes, made->library));
    }
    looks_in_games_own(made->library, 1);
    return made->library;
}

// ---- 0x61d310 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Given { uint32_t words[5]; };   // (a reference given for good)
uint8_t *__thiscall person_news_made(uint8_t *self, uint8_t *maker, uint32_t what, uint32_t how, Given who) {   // about someone: what they are called and how they are
    g_repeats_zzzzj++;
    enum : uint32_t { OWN_MAKER = 0x12f57a4, KIND = 0xf43c3c, WHO = 0x70, NAME = 0x84, STATE = 0x88, FIELDS = 0x130ac18, FIELD = 0x8088c0, IS_TEXT = 0xf29780, IS_REFERENCE = 0xf31ea0 };
    uint8_t *const its_own = maker ? maker : at<uint8_t *>(OWN_MAKER);
    tell(0x61c7f0, self, its_own, what, how, words(KIND));
    in(self, 0) = 0xf43c18;
    in(self, 4) = 0xf43c14;
    uint8_t *const handle = (uint8_t *)(uintptr_t)who.words[1];
    uint32_t *const to = &in(self, WHO);
    to[0] = NO_REFERENCE;
    to[4] = (uint32_t)(uintptr_t)to;
    in(handle, 8)++;
    to[1] = (uint32_t)(uintptr_t)handle;
    Node *const link = (Node *)(to + 2), *const head = in<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    in<Block>(self, NAME) = no_wide_text();
    in<Block>(self, STATE) = no_wide_text();
    uint8_t *const kind = maker ? maker : at<uint8_t *>(OWN_MAKER);
    if (!kind[4])
        if (uint8_t *const fields = part_in(kind, FIELDS)) {
            static const struct { uint32_t name, type, how, where, table; } EACH[] = {
                {0xf33478, 0xf294f8, 8, WHO, IS_REFERENCE}, {0xf43c08, 0xf29794, 0, NAME, IS_TEXT}, {0xf43bfc, 0xf29794, 0, STATE, IS_TEXT}};
            for (const auto &one : EACH) {
                void *const field = memory(0x2c);
                if (field) {
                    tell(FIELD, field, one.name, one.type, one.how, one.where);
                    in(field, 0) = one.table;
                }
                tell(0x8087e0, fields + 0x1c, field);
            }
        }
    if (!maker) at<uint8_t *>(OWN_MAKER)[4] = 1;
    void *const object = in<void *>(handle, 0xc);
    if (uint8_t *const person = object ? part_in(object, PERSON) : nullptr) {
        {
            Text said;
            text_shared(in<Block>(self, NAME), *tell<Block *>(0x7c8700, person, &said));
        }
        Text said;
        text_shared(in<Block>(self, STATE), *tell<Block *>(0x7c9c60, person, &said));
    }
    of(0x40f730, &who);
    return self;
}

// ---- 0x55af30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_ended(uint8_t *self) {   // those who sit in it get off first
    g_repeats_zzzzj++;
    enum : uint32_t { RIDERS = 0x38, MODEL = 0x54, LIGHTS = 0x12f4e4c, ROOM = 0x94 };
    static const uint32_t SOUNDS[] = {0x70, 0x74, 0x78, 0x7c}, SHOWN[] = {0x88, 0x8c}, SIGNS[] = {0x80, 0x84};
    while (Node *const node = in<Node *>(self, RIDERS)) {
        if (is_last(node)) break;
        if (of<uint8_t>(0x7ce720, whose<PERSON>(node))) continue;   // (who gets off leaves the list)
        unlink(node);
        if (uint32_t *const rider = (uint32_t *)node->value) {
            reference_ended(rider);
            destroyed(rider);
        }
        destroyed(node);
    }
    deleted(in<void *>(in<void *>(self, MODEL), 0xc));
    for (const uint32_t one : SOUNDS) of(0x42e8b0, in<void *>(self, one));
    for (const uint32_t one : SHOWN)
        if (in<int32_t>(self, one) >= 0) {
            tell(0x4cde30, at<void *>(LIGHTS), in(self, one));
            in(self, one) = ~0u;
        }
    for (const uint32_t one : SIGNS) sign_gone(self, one);
    of(0x4ad740, self);
    of(0x4ad740, self + 0x1c);
    reference_gone(self, 0xb8);
    reference_gone(self, 0x9c);
    freed_at(self, ROOM);
    reference_gone(self, 0x50);
    reference_gone(self, 0x1c);
    reference_gone(self, 0);
}

// ---- 0x70ea00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall radius_tool_made(uint8_t *self, uint8_t *maker, uint32_t what) {   // shown in the corner of the screen
    g_repeats_zzzzj++;
    enum : uint32_t { CORNERS = 0x12f8084, OWN_MAKER = 0x1306200, WHAT = 0xc, SHOWN = 0x10, LEFT = 0x2c };
    const auto corner = [] {
        if (!at<void *>(CORNERS)) made_in(0x54, 0x659770, 0u);
        return in<void *>(at<void *>(CORNERS), LEFT);
    };
    in(self, 0) = 0xf2694c;
    tell(0x63d060, self + 4, corner());
    in(self, 0) = 0xf69530;
    in(self, 4) = 0xf6952c;
    in(self, WHAT) = what;
    {
        void *made = memory(0x100);
        Text name, whole;
        if (made) {
            name.block = wide_text("Radius");
            made = tell<void *>(0x8cd720, made, 0u, tell<void *>(0x4b7940, &whole, &name, at(OWN_MAKER)));
        }
        in<void *>(self, SHOWN) = made;
    }
    if (!maker) at<uint8_t *>(OWN_MAKER)[4] = 1;
    void *const left_one = corner();
    tell(0x63a8e0, left_one, in<void *>(self, SHOWN));
    return self;
}

// ---- 0x595ff0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall staff_given(uint8_t *self, uint8_t *to) {   // a shop's own to another, with what they sell: only when all of them are there
    g_repeats_zzzzj++;
    enum : uint32_t { SELLERS = 0x208, KEEPERS = 0x220, SELLER = 0x134288c, KEEPER = 0x13427cc, SELLS = 0x9c, PRICE = 0x60, KEEPS = 0x58, HOW = 0x54, KINDS = 2 };
    const auto first = [](uint8_t *of_whom, uint32_t list) { return in<Node *>(of_whom, list); };
    for (Node *one = first(self, SELLERS); !is_last(one); one = one->next) {
        uint8_t *const its = whose<SELLER>(one);
        if (!its || !in(its, SELLS)) return;
    }
    for (Node *one = first(self, KEEPERS); !is_last(one); one = one->next) {
        uint8_t *const its = whose<KEEPER>(one);
        if (!its || !in(its, KEEPS)) return;
    }
    static const struct { uint32_t list, ends; } THEIRS[] = {{SELLERS, 0x5937e0}, {KEEPERS, 0x593900}};
    for (const auto &all : THEIRS)
        while (Node *const node = first(to, all.list)) {
            if (is_last(node)) break;
            unlink(node);
            if (uint32_t *const one = (uint32_t *)node->value) {
                of(all.ends, one);
                reference_ended(one);
                destroyed(one);
            }
            destroyed(node);
        }
    for (Node *one = first(self, SELLERS); !is_last(one); one = one->next) {
        uint8_t *const its = whose<SELLER>(one);
        const uint32_t sells = in(its, SELLS);
        uint8_t *const made = tell<uint8_t *>(0x595dd0, to, sells, of(0xa301b0, its), -1);
        in(made, PRICE) = in(its, PRICE);
        uint32_t looks;
        tell(0x591170, its, &looks);
        tell(0x591190, made, looks);
        const auto many = [its] { return of<int32_t>(0xa301e0, its); };
        if (many() > 0)
            for (int32_t kind = 0; kind < KINDS; kind++)
                for (int32_t i = 0; i < many(); i++) tell(0xa30510, made, kind, i, tell(0xa304d0, its, kind, i));
    }
    for (Node *one = first(self, KEEPERS); !is_last(one); one = one->next) {
        uint8_t *const its = whose<KEEPER>(one);
        const auto many = [&] {
            int32_t count = 0;
            for (const Node *theirs = first(to, KEEPERS); theirs && theirs->next; theirs = theirs->next) count++;
            return count;
        };
        for (int32_t i = 0; i < many(); i++) {
            uint8_t *const made = tell<uint8_t *>(0x591f40, to, i);
            if (in(made, KEEPS) != in(its, KEEPS)) continue;
            in(made, HOW) = in(its, HOW);
            break;
        }
    }
}

// ---- 0xa82700 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall save_shown(uint8_t *self) {   // the pool and the ride that are in the file which is chosen
    g_repeats_zzzzj++;
    enum : uint32_t { FILES = 0x154, POOL_SHOWN = 0x158, RIDE_SHOWN = 0xe4, POOL_HEADER = 0x13cdf64, RIDE_PREVIEW = 0x12f55bc, IS_SHOWN = 0x40 };
    Text file;
    tell(0xa820e0, in<void *>(self, FILES), &file);
    const auto read = [&file](const char *called_so, uint32_t id) -> uint8_t * {
        if (!file.block->length) return nullptr;
        void *object;
        {
            const Text name(made_by(0xbcfb10, called_so));
            object = ((void *(__fastcall *)(const Text *, const Text *))0x803040)(&file, &name);
        }
        if (!object) return nullptr;
        uint8_t *const its = part_in(object, id);
        if (!its) deleted(object);
        return its;
    };
    uint8_t *const pool = read("PoolComplexSaveHeader", POOL_HEADER);
    tell(0xa82220, in<void *>(self, POOL_SHOWN), pool);
    if (pool) {
        pool[IS_SHOWN] = 1;
        deleted(pool);
    }
    uint8_t *const ride = read("TrackedRidePreview", RIDE_PREVIEW);
    tell(0x6787b0, in<void *>(in<void *>(self, FILES), RIDE_SHOWN), ride);
    deleted(ride);
}

// ---- 0x4f6200 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall completion_ended(uint8_t *self, uint8_t is_wanted) {   // of a ride's track, tried out by the game: the pieces are kept when they are paid for
    g_repeats_zzzzj++;
    enum : uint32_t { MONEY = 0x65c, WAY = 0x1f0, SLOPE = 0x200, TILT = 0x210, TRIED = 0x614, PIECES = 0x5c4, RIDE_NAME = 0x5c8, TRACK = 0x5d0, WORLD = 0x1313c88, SHOWS = 0x133a1d8 };
    struct Tried { void *piece; uint8_t is_first, unknown5[3]; void *line; uint8_t how; };
    struct End { uint32_t way, tilt, slope; float height; } end = {~0u, 8, 2, -1};
    bool is_kept = false;
    const auto tried = [self] { return in<Tried *>(self, TRIED); };
    if (is_wanted) {
        is_kept = tell<uint8_t>(0x844800, in<void *>(self, MONEY), 1u) != 0;
        if (is_kept) {
            end.tilt = in(self, TILT);
            end.way = in(self, WAY);
            end.slope = in(self, SLOPE);
            end.height = of<float>(0x4ee530, self);
            if (void *const world = at<void *>(WORLD); in(world, 0x20)) of(0x8e3f40, world);
            const Tried *const its = tried();
            void *const line = its->line;
            const uint32_t design = ask(in<void *>(self, PIECES), 0xa8, 0u), how = its->how;
            void *const piece = its->piece;
            tell(0x59e490, of<void *>(0x5d4870, line), line, 1u, how, piece, design, &end, 1u, 1u, 1u, 0u, 0u, 0u, 0u, 1u);
        } else {
            Text says;
            {
                const GameTextRef found("RideAutoCompleteNotEnoughCash");
                says.block = words_of(found);
            }
            {
                const Text mark(wide_text("%NAME%"));
                ((void(__fastcall *)(Text *, const Text *, const void *))0xcd23a0)(&says, &mark, of<const void *>(0x4c0850, in<void *>(self, RIDE_NAME)));
            }
            void *const box = made_in(0x98, 0x6a5e20, 0u, 1u, 1u);
            const Block start = wide_text(""), title = wide_text("");
            box_asks(box, says.shared(), title, nullptr, ONE_BUTTON, start);
        }
    }
    if (void *const piece = tried()->piece) {
        of(0x5d0c80, piece);
        destroyed(piece);
    }
    tried()->piece = nullptr;
    if (is_kept) {
        if (tried()->is_first) of(0x5da330, tried()->line);
        tell(0x59c270, in<void *>(self, TRACK), 1u, 0u);
    }
    if (in(self, TRACK)) tell(0x4f3cf0, self, 3u);
    destroyed(tried());
    in(self, TRIED) = 0;
    if (is_kept) {
        tell(0x4f5530, self, 0u, 0u, 0u, 0u);
        if (in(self, TRACK)) tell(0x936ee0, one_of(SHOWS, 0x1b8, 0x92f800), in(self, TRACK));
    }
    if (in(self, TRACK)) tell(0x4f41c0, self, 1u);
    if (is_kept) of(0x4ee130, self);
}

// ---- 0xa70180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall snow_made(uint8_t *self, uint8_t *maker) {   // with nothing in it, over all of the park
    g_repeats_zzzzj++;
    enum : uint32_t { HEARS = 0x10ec9fc, HOW_FAST = 0x1c, LOWEST = 0x20, HIGHEST = 0x30, COUNTS = 0x40, TURNS = 0x94, MORE = 0xac, LISTS = 0x30b0, MANY_LISTS = 0x400, LAST_LIST = 0x50b0, AFTER = 0x50b4, OWN_MAKER = 0x13c2a00, KIND = 0x1400128, THE_ONE = 0x13429e4, IN_A_LIST = 0x20 };
    struct Flake { uint32_t unknown[3]; float farthest; uint32_t unknown10[4]; };
    static const float NOWHERE = 3.4028235e38f, VERY_FAR = 1e9f, AT_THE_EDGE = 1000;
    const auto bounds = [self](float to) {
        for (uint32_t i = 0; i < 3; i++) in<float>(self, LOWEST + i * 4) = -to, in<float>(self, HIGHEST + i * 4) = to;
    };
    const auto list = [] {
        Flake *const all = (Flake *)room_for_many(IN_A_LIST * sizeof(Flake));
        for (uint32_t i = 0; all && i < IN_A_LIST; i++) all[i].farthest = NOWHERE;
        return all;
    };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + 4, at(HEARS));
    of(0x441030, self + 0xc);
    in(self, 0) = 0xf8f998;
    in(self, 4) = 0xf8f990;
    in(self, 0xc) = 0xf8f98c;
    in(self, HOW_FAST) = 0x411cf5c3;   // (9.81)
    bounds(VERY_FAR);
    for (uint32_t i = COUNTS; i <= 0x90; i += 4) in(self, i) = 0;
    void *const turns = made_in(0x14, 0x413650, 5u);
    if (turns) in(turns, 0) = 0xf8f970;
    in<void *>(self, TURNS) = turns;
    in(self, MORE) = 0;
    for (uint32_t i = 0; i < 10; i++) in(self, AFTER + i * 4) = 0;
    ::made_known(maker, OWN_MAKER, KIND, 4);
    at<void *>(THE_ONE) = self;
    for (uint32_t i = 0; i < MANY_LISTS; i++) in<Flake *>(self, LISTS + i * 4) = list();
    in<Flake *>(self, LAST_LIST) = list();
    bounds(AT_THE_EDGE);
    return self;
}

// ---- 0xafd600 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall holes_made(uint8_t *self) {   // those of the ground, none yet
    g_repeats_zzzzj++;
    enum : uint32_t { ROOM = 8, ROOM_MANY = 0xc, ALL = 0x14, MANY = 0x1c, WIDE = 0x2c, DEEP = 0x30, IS_NEW = 0x34, IS_FIRST = 0x1078, IS_SECOND = 0x1079, LISTS = 0x107c, SHADE = 0x1094, MORE = 0x64, MORE_MANY = 0x68, SPARE = 1000 };
    static const struct { uint32_t from, to; } NOTHING[] = {{8, 0x10}, {0x14, 0x18}, {0x20, 0x28}, {0x38, 0x58}, {0x64, 0x6c}, {0x107c, 0x1090}};
    of(0x8fb150, self);
    in(self, 0) = 0xf969bc;
    for (const auto &all : NOTHING)
        for (uint32_t i = all.from; i <= all.to; i += 4) in(self, i) = 0;
    in(self, WIDE) = in(self, DEEP) = 0x100;
    self[IS_NEW] = 1;
    self[IS_FIRST] = self[IS_SECOND] = 0;
    {
        Text name;
        void *shade = memory(0x44);
        if (shade) {
            name.block = made_by(0xbcfb10, "TerrainHoleStencil");
            shade = tell<void *>(0xbe6a60, shade, tell(0xbdf160, at<void *>(PICTURES), &name));
        }
        in<void *>(self, SHADE) = shade;
    }
    in(self, MANY) = in(self, DEEP) * in(self, WIDE);
    tell(0xaf9d40, self + ALL, in(self, MANY) + SPARE);
    freed_at(self, ROOM);
    in<void *>(self, ROOM) = room_for_many(0x400);
    in(self, ROOM_MANY) = 0x100;
    tell(0xafd320, self + LISTS, 2u);
    freed_at(self, MORE);
    in<void *>(self, MORE) = room_for_many(0x80);
    in(self, MORE_MANY) = 0x20;
    called(0xaf8d30);
    return self;
}

// ---- 0x784be0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall kinds_said(uint8_t *self, Block *to) {   // each on a line of its own
    g_repeats_zzzzj++;
    enum : uint32_t { ALL = 0x44, KIND = 0x1342768 };
    Text says(wide_text(""));
    each_value(*in<Node *const *>(self, ALL) ? in<Node *>(self, ALL) : nullptr, [&says](uint8_t *reference) {
        void *const object = in<void *>(in<void *>(reference, 4), 0xc);
        Text name, line;
        added(says.block, *joined(*tell<Block *>(0xa29b60, object ? part_in(object, KIND) : nullptr, &name), &line.block, "\n"));
    });
    *to = says.shared();
    return to;
}

// ---- 0x4ffe20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall neighbour_counted(uint8_t *self, uint8_t *thing, int32_t low, int32_t high) {   // of a piece of track: what is over it, under it or beside it
    g_repeats_zzzzj++;
    enum : uint32_t { PLACE = 0x40, TRACK_AT = 0xb8, OWN_RIDE = 0x360, OWN = 0xc4, LOW = 0xd4, HIGH = 0xd8, LOOKS_FOR = 0x100, MANY = 4 };
    enum Counted : uint32_t { AT_LEVEL = 0x130, CROSSES = 0x134, OTHERS = 0x138, OTHER_AT_LEVEL = 0x13c, OTHER_CROSSES = 0x140, SCENERY_AT_LEVEL = 0x14c, SCENERY_CROSSES = 0x150, UNDER = 0x154, WATER_UNDER = 0x15c, WATER = 0x160, BESIDE_OTHER = 0x168, BESIDE = 0x16c };
    enum Looks : uint32_t { AROUND, BESIDE_IT, UNDER_IT };
    const auto counted = [self](Counted which) { in(self, which)++; };
    uint8_t *const place = thing + PLACE;
    uint8_t *const design = ask<uint8_t *>(place, 0x94);
    if (!design) return;
    const uint32_t kind = in(design, 0x10);
    const bool is_water = kind >= 9 && kind <= 0xd, is_scenery = (kind == 3 || design[0x18] & 0x40) && in(design, 0x64) != 7;
    uint8_t *const track = in<uint8_t *>(self, TRACK_AT);
    const bool is_own = track && [&] {
        uint8_t *const ride = other<RIDE>(track, OWN_RIDE);
        return of<uint8_t *>(0x849cc0, place) == ride;
    }();
    const uint32_t which = (uint32_t)(uintptr_t)thing;
    const auto is_near = [&] { return tell<uint8_t>(0x5c1a40, thing, in(self, OWN)) != 0; };
    const int32_t own_low = in<int32_t>(self, LOW), own_high = in<int32_t>(self, HIGH);
    const auto level = [&](bool crosses) {
        if (!is_own) {
            counted(crosses ? OTHER_CROSSES : OTHER_AT_LEVEL);
            return;
        }
        counted(crosses ? CROSSES : AT_LEVEL);
        if (is_scenery) counted(crosses ? SCENERY_CROSSES : SCENERY_AT_LEVEL);
    };
    switch (in(self, LOOKS_FOR)) {
        case AROUND:
            if (which == in(self, OWN)) return;
            if (is_water && is_near() && own_high >= low && own_low <= high) counted(WATER);
            if (!is_own) counted(OTHERS);
            if (own_high == high) level(false);
            else if (own_high == high + 1) level(true);
            if (own_low == low) level(false);
            if (own_low + 1 <= low && low <= own_low + 5) level(true);
            return;
        case BESIDE_IT: {
            if (which == in(self, OWN) || low > own_low) return;
            counted(BESIDE);
            const int32_t apart = low - own_high;
            if ((apart < 0 ? -apart : apart) <= 1 && !is_own) counted(BESIDE_OTHER);
            return;
        }
        case UNDER_IT: {
            if (which == in(self, OWN) || !is_near()) return;
            const int32_t above = low - own_high;
            if (above < 0 || above > 2) return;
            counted(UNDER);
            if (is_water) counted(WATER_UNDER);
            return;
        }
    }
}

// ---- 0x463a00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall picture_known(uint8_t *self, int32_t which) {   // by its name without the size that it starts with: each size of it in its place
    g_repeats_zzzzj++;
    enum : uint32_t { PICTURES_KNOWN = 0x1106e38, SHOWN_LIST = 0x12f8194 };
    struct Picture { Block name; uint32_t length; uint32_t unknown8[8]; int32_t wide, high; uint32_t kind; uint8_t unknown34, is_any_size, unknown36[0x16]; uint8_t is_known; };
    static_assert(offsetof(Picture, wide) == 0x28 && offsetof(Picture, is_known) == 0x4c);
    enum Kind : uint32_t { SIZED, SINGLE };
    struct Row { Block name; int32_t sizes[7]; };
    static_assert(sizeof(Row) == 0x20);
    struct All { uint32_t unknown[5]; Picture **each; int32_t many; Picture *none; };
    struct Known { uint32_t unknown; Row *rows; int32_t many; int32_t *single; int32_t singles; };
    const All &all = *at<const All *>(PICTURES_KNOWN);
    Known &known = *(Known *)self;
    Picture &picture = which >= 0 && which < all.many ? *all.each[which] : *all.none;
    if (picture.kind == SIZED) {
        if (!picture.is_any_size && (int32_t)picture.length < 6) return;
        const uint32_t size = ((uint32_t(__stdcall *)(int32_t, int32_t))0x45e430)(picture.wide, picture.high);
        const int32_t many = known.many;
        Text name(no_wide_text());
        {
            Text rest, start, whole;
            const uint32_t end = tell(0xbd0ab0, &picture.name, words(0xf26540), -1);
            const Block *const its_rest = part_of_text(picture.name, &rest.block, end, -1);
            const Block *const its_start = part_of_text(picture.name, &start.block, 4, 4);
            text_shared(name.block, *joined(*its_start, &whole.block, *its_rest));
        }
        int32_t row = 0;
        while (row < many && tell<int32_t>(0xbce970, &known.rows[row], &name)) row++;
        if (row >= known.many) {
            tell(0x463060, &known.rows, row + 1);
            text_shared(known.rows[row].name, name.block);
        }
        ((int32_t *)known.rows)[size + row * 8 + 1] = which;
        if (void *const shown = at<void *>(SHOWN_LIST)) tell(0x677f30, shown, row);
    } else if (picture.kind == SINGLE) {
        int32_t i = 0;
        while (i < known.singles && known.single[i] != which) i++;
        if (i >= known.singles) {
            tell(0x417c20, &known.single, known.singles + 1);
            known.single[known.singles - 1] = which;
        }
    }
    picture.is_known = 1;
}

// ---- 0xcab640 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct NoTitle : Text {
    NoTitle() { tell(0xbd05b0, this, 0u); }
};
struct Changes { uint32_t table; int32_t holders; void *what; };
struct ChangesHeld {   // (what is told of a change, kept by all who tell it)
    Changes *its = nullptr;
    ~ChangesHeld() {
        if (its && !--its->holders) ask(its, 0, 1u);
    }
};
enum : uint32_t { DARK = 0xff202020, BLACK = 0xff000000, FIELD_COLOUR = 0x10f3434 };
uint8_t *__thiscall struct_field_made(uint8_t *self, const char *name, uint32_t what) {   // its name opens and closes what is in it
    g_repeats_zzzzj++;
    enum : uint32_t { HEAD = 0xe0, INSIDE = 0xe4, WHAT = 0xec, IS_OPEN = 0xf0, IS_SHOWN = 0x70 };
    {
        const Text title(wide_text("StructCompositor"));
        tell(0xc69eb0, self, &title, 0u, 1.0f, 0u);
    }
    in(self, 0) = 0xfbf658;
    in(self, WHAT) = what;
    self[IS_OPEN] = 0;
    {
        Text title;
        void *inside_it = memory(0xe0);
        if (inside_it) {
            title.block = wide_text("Struct border1");
            inside_it = tell<void *>(0xc69eb0, inside_it, &title, 0u, 1.0f, 0u);
        }
        in<void *>(self, INSIDE) = inside_it;
    }
    in<uint8_t *>(self, INSIDE)[IS_SHOWN] = 1;
    {
        ChangesHeld changes;
        Text says, none;
        void *head = memory(0x110);
        if (head) {
            changes.its = (Changes *)memory(sizeof(Changes));
            if (changes.its) *changes.its = {0xfbf650, 0, self};
            changes.its->holders++;
            void *written = memory(0xf0);
            if (written) {
                says.block = with_letters(name);
                written = tell<void *>(0xc661d0, written, &says, at(FIELD_COLOUR), 0u);
            }
            tell(0xbd05b0, &none, 0u);
            const uint32_t size[] = {0, 0};
            head = tell<void *>(0xc6c530, head, &none, written, self + IS_OPEN, &changes, 0x10u, size, 1.0f, 0u, (uint32_t)DARK, 0u);
        }
        in<void *>(self, HEAD) = head;
    }
    in<uint8_t *>(self, HEAD)[IS_SHOWN] = 1;
    tell(0xc69f00, self, in<void *>(self, HEAD));
    return self;
}

// ---- 0x750350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall outfit_chosen(uint8_t *self, uint32_t kind, uint32_t who) {   // what an avatar has on, in each of its five places
    g_repeats_zzzzj++;
    enum : uint32_t { IS_CHOSEN = 0xe49, KIND = 0xe4c, WHO = 0xe50, PLACES = 0xe54, ROWS = 0xe4, SHOWN_PLACE = 0xef4, WARDROBE = 0x13070cc, GROUPS = 0x1306530, STAFF = 0x130abd8, INSTEAD = 0xfc58b8, MANY = 5 };
    enum Kind : uint32_t { OF_STAFF = 3, OF_GROUP = 7 };
    struct Place { uint32_t reference[5]; uint32_t picture, how; };
    static_assert(sizeof(Place) == 0x1c);
    const auto wardrobe = [] {
        if (!at<void *>(WARDROBE))
            if (void *const room = memory(0x6c)) of(0x7be2f0, room);
        return at<void *>(WARDROBE);
    };
    if (self[IS_CHOSEN]) tell(0x746390, self, -1);
    self[IS_CHOSEN] = 1;
    in(self, KIND) = kind;
    in(self, WHO) = who;
    void *worn = nullptr;
    if (kind == OF_GROUP) worn = tell<void *>(0x7578c0, at<void *>(GROUPS), who);
    else if (kind == OF_STAFF) worn = tell<void *>(0x7fa730, at<void *>(STAFF), who);
    void *const all = wardrobe();
    for (int32_t i = 0; i < MANY; i++) {
        Place &place = in<Place>(self, PLACES + i * sizeof(Place));
        const int32_t instead = at<const int32_t[MANY]>(INSTEAD)[i];
        if (worn) {
            const auto found = [&](int32_t which) { return tell<void *>(0x7bbde0, all, which < in<int32_t>(worn, 0xc) ? in<const uint32_t *>(worn, 0x10)[which] : 0u); };
            void *its = found(i);
            if (!its && instead >= 0) its = found(instead);
            forget((uint8_t *)&place);
            refer((uint8_t *)&place, of<uint8_t *>(0x805700, its));
            {
                Found picture;
                void *const now = wardrobe();
                place.picture = in(tell<void *>(0x7bd4a0, now, &picture, its), 8);
            }
            place.how = of(0x749b60, its);
            continue;
        }
        const auto listed = [&](int32_t which) {
            void *const now = wardrobe();
            tell(0x7bc090, now, self + ROWS, kind, who, which);
        };
        listed(i);
        if (in(in<void *>(&place, 4), 0xc) || instead < 0) continue;
        in(self, SHOWN_PLACE) = i;
        listed(instead);
        in(self, SHOWN_PLACE) = ~0u;
    }
    of(0x7469d0, self);
}

// ---- 0x81b850 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall listed_with_name(uint8_t *self) {   // one with no name is called by how many there are
    g_repeats_zzzzj++;
    enum : uint32_t { ALL = 0x130b464, PLACE = 0x5c, NAME = 0x74, MANY = 4, GONE = 0x10 };
    of(0x833890, self);
    in(self, PLACE) = tell(0xcdee80, at<void *>(ALL), self);
    Block &name = in<Block>(self, NAME);
    bool has_none;
    {
        const Text nothing(wide_text(""));
        has_none = tell<int32_t>(0xbce970, &name, &nothing) == 0;
    }
    if (has_none) {
        {
            const Text space(wide_text(" "));
            Text start;
            text_shared(name, *joined("%ME%", &start.block, space.block));
        }
        void *const all = at<void *>(ALL);
        Text number;
        added(name, *numbered(&number.block, in<int32_t>(all, MANY) - in<int32_t>(all, GONE)));
    }
    of(0x81b260, self);
}

// ---- 0xcab070 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall switch_field_made(uint8_t *self, const char *name, uint32_t wide, const uint8_t *is_on, uint32_t one, uint32_t other_one) {   // its name, and a mark beside it to press
    g_repeats_zzzzj++;
    enum : uint32_t { SIZE = 0xf0, MARK = 0xe0, ONE_OF_ITS = 0xe4, OTHER_OF_ITS = 0xe8, IS_ON = 0xec, IS_OFF = 0xf0 };
    {
        const Text title(wide_text("BoolEditor"));
        tell(0xc69eb0, self, &title, 4u, 1.0f, 0u);
    }
    in(self, 0) = 0xfc0090;
    in(self, ONE_OF_ITS) = one;
    in(self, OTHER_OF_ITS) = other_one;
    in<const uint8_t *>(self, IS_ON) = is_on;
    self[IS_OFF] = !*is_on;
    const auto put = [self](void *what) { tell(0xc69f00, self, what); };
    {
        Text says, none;
        void *outer = memory(SIZE);
        if (outer) {
            void *written = memory(SIZE);
            if (written) {
                says.block = with_letters(name);
                written = tell<void *>(0xc661d0, written, &says, at(FIELD_COLOUR), 0x1000u);
            }
            tell(0xbd05b0, &none, 0u);
            const uint32_t size[] = {wide, 0};
            outer = tell<void *>(0xc699c0, outer, &none, written, size, 3u, 0u, 0u, (uint32_t)DARK, 0u);
        }
        put(outer);
    }
    {
        Text says;
        void *mark = memory(SIZE);
        if (mark) {
            says.block = wide_text("");
            mark = tell<void *>(0xc661d0, mark, &says, (uint32_t)BLACK, 0u);
        }
        in<void *>(self, MARK) = mark;
    }
    ChangesHeld changes;
    Text none;
    void *pressed = memory(0x110);
    if (pressed) {
        changes.its = (Changes *)memory(8);
        if (changes.its) changes.its->holders = 0, changes.its->table = 0xfb75dc;
        changes.its->holders++;
        tell(0xbd05b0, &none, 0u);
        const uint32_t size[] = {0, 0};
        pressed = tell<void *>(0xc6c530, pressed, &none, in<void *>(self, MARK), is_on, &changes, 0x10u, size, 1.0f, 2.0f, (uint32_t)DARK, 0u);
    }
    put(pressed);
    return self;
}

// ---- 0x786340 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall next_mount_taken(uint8_t *self) {   // of a stable's seven, the first that may be: it changes places with the one that is out
    g_repeats_zzzzj++;
    enum : uint32_t { MOUNTS = 0x5c, EACH = 0x14, MANY = 7, IS_OUT = 1, CHOSEN = 0x40, KEEPER = 0x104, WHO = 0x120, MOUNT = 0x1342768, ABOUT = 0xa0, HOW = 0x28, FITS = 0x30, CAN_BE = 1 << 6, IS_ONE_KIND = 1 << 5, FIT_FIRST = 0x10ef8d8, FIT_EACH = 0x10ef8d4 };
    const auto mount = [self](uint32_t i) { return self + MOUNTS + i * EACH; };
    const auto object_at = [&](uint32_t i) { return in<void *>(in<void *>(mount(i), 4), 0xc); };
    const auto kind_at = [&](uint32_t i) { return part_of(mount(i) + 4, MOUNT); };
    const auto who_at = [&](uint32_t i) -> uint8_t * { return object_at(i) ? of<uint8_t *>(0x46c0a0, object_at(i)) : nullptr; };
    const auto how = [](uint8_t *kind) { return in(in<void *>(kind, ABOUT), HOW); };
    uint32_t which = 0;
    for (; which < MANY; which++) {
        uint8_t *const kind = kind_at(which);
        if (kind && how(kind) & CAN_BE) break;
    }
    if (which >= MANY) return false;
    uint8_t *const kind = kind_at(which);
    if (kind && (how(kind) & (CAN_BE | IS_ONE_KIND)) == CAN_BE) {
        kept_anew<true>(self + WHO, 0xf2cb68, who_at(which), 0x46d1b0);
        uint8_t *const its = other<MOUNT>(who_at(which), 0x68);
        tell(0x783e40, self, which, its);
    }
    if (which == IS_OUT) return true;
    const auto fits = [&](uint32_t i, uint32_t place) {   // (nobody fits anywhere)
        uint8_t *const who = who_at(i);
        return !who || in(in<void *>(who, ABOUT), FITS) & at(place);
    };
    if (!fits(which, FIT_FIRST) || !fits(IS_OUT, FIT_EACH + which * 4)) return true;
    uint32_t kept[5];
    kept[0] = NO_REFERENCE;
    kept[4] = (uint32_t)(uintptr_t)kept;
    uint8_t *const handle = in<uint8_t *>(mount(which), 4);
    in(handle, 8)++;
    kept[1] = (uint32_t)(uintptr_t)handle;
    Node *const link = (Node *)(kept + 2), *const head = in<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    refers_as(mount(which), mount(IS_OUT));
    refers_as(mount(IS_OUT), (uint8_t *)kept);
    forget((uint8_t *)kept);
    refer((uint8_t *)kept, singleton<uint8_t *>(0x805750));
    uint32_t &chosen = in(self, CHOSEN);
    if (chosen == which) chosen = IS_OUT;
    else if (chosen == IS_OUT) chosen = which;
    tell(0x7838d0, self, which);
    tell(0x7838d0, self, (uint32_t)IS_OUT);
    of(0x7caf00, other<PERSON>(self, KEEPER));
    of(0x40f730, kept);
    return true;
}

// ---- 0xc07350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall screen_made(uint8_t *self, uint32_t window, void *device, const uint32_t *how, uint32_t many) {   // over Windows' own, with all that draws on it
    g_repeats_zzzzj++;
    enum : uint32_t { HOW = 0x380, HOW_WORDS = 14, OWN_DEVICE = 0x24c, WINDOW = 0x450, IS_OLD = 0x4c4, BUFFERS = 0x454, BUFFERS_NOW = 0x458 };
    enum Com : uint32_t { CARD_CAN = 0x1c, WAY_IT_SHOWS = 0x24, TOLD_OF = 0x1d8, STARTS = 0xc0 };
    of(0xbd6930, self);
    of(0xbd90d0, self + 0x210);
    in(self, 0x210) = 0xfa6264;
    in(self, 0) = 0xfa6138;
    of(0xbd1550, self + 0x47c);
    in(self, 0x47c) = 0xf26520;
    tell(0xbea150, self + 0x4a4, 0x10000u);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + 0x514, 0x54, 4, 0xc06450, 0xc07340);
    in<void *>(self, OWN_DEVICE) = device;
    at<void *>(SCREEN) = self;
    for (uint32_t i = 0; i < HOW_WORDS; i++) in(self, HOW + i * 4) = how[i];
    const auto its = [self] { return in<void *>(self, OWN_DEVICE); };
    by_com(device, WAY_IT_SHOWS, self + 0x3b8);
    by_com(its(), CARD_CAN, self + 0x250);
    if (!by_com(its(), TOLD_OF, 9u, 0u)) self[IS_OLD] = 1;
    in(self, WINDOW) = window;
    static const struct { uint32_t size, maker, at; } PARTS[] = {
        {0xcc, 0xbfe6e0, 0x45c}, {0x24c, 0xbeac90, 0x460}, {0x34, 0xbfa820, 0x464}, {0x34, 0xc2f190, 0x468}, {0xc4, 0xc060f0, 0x470}, {0x1c, 0xbfc710, 0x46c}, {0x78, 0xc9bfd0, 0x474}};
    for (const auto &part : PARTS) in<void *>(self, part.at) = made_in(part.size, part.maker, self);
    void *const more = memory(0x44);
    in<void *>(self, 0x478) = more ? of<void *>(0xc09180, more) : nullptr;
    void *const buffers = made_in(0x80, 0xbfcb60, self, 0x30u, many);
    in<void *>(self, BUFFERS) = in<void *>(self, BUFFERS_NOW) = buffers;
    in(buffers, 4)++;
    in(self, 0x498) = 15;
    in(self, 0x49c) = 4;
    in(self, 0x510) = 0;
    self[0x4c0] = self[0x4c1] = 0;
    self[0x4c3] = 1;
    in(self, 0x4e0) = in(self, 0x4ec) = 0;
    self[0x4e8] = 1;
    in(self, 0x4f0) = in(self, 0x4f4) = 0;
    self[0x4f8] = 0;
    by_com(its(), STARTS, self + 0x4c8);
    in<uint16_t>(self, 0x664) = 0;
    in<uint16_t>(self, 0x666) = 20;
    return self;
}

// ---- 0xc01ba0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall device_taken(uint8_t *self, const uint32_t *found) {   // one that Windows tells of: the keyboard, the mouse, and up to four to steer with
    g_repeats_zzzzj++;
    enum : uint32_t { WINDOWS_INPUT = 0x124, STEERS_MANY = 0x128, STEERS = 0x12c, MOUSE = 0x13c, KEYBOARD = 0x140, ALL = 0x148, ALL_MANY = 0x164, HOW_MOUSE = 0x168, HOW_KEYBOARD = 0x16c, HOW_STEERS = 0x170, HAS_MOUSE = 0x10f2ec4, WHICH = 1, KIND = 9, MOST_STEERS = 4 };
    enum Kind : uint32_t { A_MOUSE = 0x12, A_KEYBOARD = 0x13, LAST_KIND = 0x18 };
    enum Com : uint32_t { MAKES = 0xc, ENDED = 8, SET = 0x18, GIVES_AS = 0x2c, SHARES = 0x34 };
    static const struct Way { uint32_t is, gives, how, size, maker, number; } MOUSE_WAY = {0x1042574, 0xfdf43c, HOW_MOUSE, 0x220, 0xc018f0, 0x700000}, KEYBOARD_WAY = {0x1042564, 0xfdf644, HOW_KEYBOARD, 0x428, 0xc019a0, 0x600000},
                            STEERS_WAY = {0, 0xfdf84c, HOW_STEERS, 0x220, 0xc01720, 0x100000};
    const uint32_t kind = (uint8_t)found[KIND];
    if (kind < A_MOUSE || kind > LAST_KIND) return;
    const Way &way = kind == A_MOUSE ? MOUSE_WAY : kind == A_KEYBOARD ? KEYBOARD_WAY : STEERS_WAY;
    uint32_t &steers = in(self, STEERS_MANY);
    if (kind == A_MOUSE && !at<uint8_t>(HAS_MOUSE)) return;
    if (way.is) {
        if (in(self, kind == A_MOUSE ? MOUSE : KEYBOARD)) return;
        for (uint32_t i = 0; i < 4; i++)
            if (found[WHICH + i] != at<const uint32_t[4]>(way.is)[i]) return;
    } else if (steers >= MOST_STEERS) return;
    void *device;
    if (by_com<int32_t>(in<void *>(self, WINDOWS_INPUT), MAKES, found + WHICH, &device, 0u) < 0) return;
    const uint32_t room[] = {0x14, 0x10, 0, 0, 0x40};   // (for what it tells between two times that it is asked)
    if (by_com<int32_t>(device, GIVES_AS, way.gives) < 0 || by_com<int32_t>(device, SHARES, called(0xc08130), in(self, way.how)) < 0 || by_com<int32_t>(device, SET, 1u, room) < 0) {
        by_com(device, ENDED);
        return;
    }
    if (kind == A_MOUSE || kind == A_KEYBOARD) {
        void *const made = made_in(way.size, way.maker, device, way.number);
        in<void *>(self, kind == A_MOUSE ? MOUSE : KEYBOARD) = made;
        in<void *>(self, ALL + in(self, ALL_MANY) * 4) = made;
    } else {
        in<void *>(self, STEERS + steers * 4) = made_in(way.size, way.maker, device, way.number * (steers + 1));
        in(self, ALL + in(self, ALL_MANY) * 4) = in(self, STEERS + steers * 4);
        steers++;
    }
    in(self, ALL_MANY)++;
}

// ---- 0x44e640 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_model_ended(uint8_t *self) {
    g_repeats_zzzzj++;
    enum : uint32_t { ALL = 0x1106d0c, ALL_MANY = 0x1106d10, SOUND = 0x1a8, MODEL = 0x164, LIGHT = 0x1a4, TAIL = 0x64, TAIL_PART = 0x13ce9d0, LIBRARY = 0x16c, ROOM = 0x158 };
    static const uint32_t TABLES[][2] = {{0, 0xf29538}, {4, 0xf29534}, {0x40, 0xf2952c}};
    tables_set(self, TABLES);
    for (int32_t i = 0; i < at<int32_t>(ALL_MANY); i++)
        if (at<void **>(ALL)[i] == self) {
            at<void **>(ALL)[i] = nullptr;
            break;
        }
    deleted(in<void *>(self, SOUND));
    if (void *const model = in<void *>(self, MODEL)) ask(model, 4, 1u);
    if (void *const light = in<void *>(self, LIGHT)) {
        of(0x86a0d0, light);
        destroyed(light);
    }
    if (other<TAIL_PART>(self, TAIL)) deleted(other<TAIL_PART>(self, TAIL));
    {
        const FilesHeld held;
        for (uint32_t place = 2; place--;) {
            Source none;
            void *const its = of<void *>(0xbd9ad0, &none);
            looks_in(self + LIBRARY, place, its);
        }
    }
    of(0xbd99e0, self + LIBRARY);
    freed_at(self, ROOM);
    ended_at(self, 0x80);
    ended_at(self, TAIL);
    ended_at(self, 0x48);
    of(0xcd2b50, self + 0x40);
    of(0x800940, self);
}

// ---- 0x4af4f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_ended(uint8_t *self) {
    g_repeats_zzzzj++;
    enum : uint32_t { RIDES = 0x12f523c, SIGN = 0x3d4, SOUNDS = 0x3c8, WHO = 0x418, PARTS = 0x404, PARTS_MANY = 0x410 };
    static const uint32_t TABLES[][2] = {{0, 0xf30ec0}, {4, 0xf30ebc}, {0x40, 0xf30e30}, {0x50, 0xf30e0c}, {0x54, 0xf30de8}, {0x140, 0xf30d48}, {0x198, 0xf30d3c}, {0x1a8, 0xf30d30}, {0x1ac, 0xf30d10}, {0x1b0, 0xf30d0c}, {0x350, 0xf30d08}};
    static const uint32_t ROOMS[] = {0x398, 0x38c, 0x384, 0x37c, 0x374, 0x36c, 0x364, 0x358};
    tables_set(self, TABLES);
    of(0x4ad740, self + 0x3ac);
    of(0x52edd0, self + SOUNDS);
    sign_gone(self, SIGN);
    if (self[0x2c] & 1) {
        uint32_t reference[5];
        in_place::reference_to(reference, self);
        if (!at<void *>(RIDES)) made_in(0xf0, 0x54bc30, 0u, 0u, 0u);
        tell(0x54f5f0, at<void *>(RIDES), reference);
        of(0x40f730, reference);
    }
    of(0x4ad820, self + WHO);
    for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) deleted(in<void *>(self, PARTS + i * 4));
    freed_at(self, 0x450);
    ended_at(self, WHO);
    freed_at(self, 0x3f8);
    freed_at(self, 0x3f0);
    of(0x52edd0, self + SOUNDS);
    freed_at(self, SOUNDS);
    ended_at(self, 0x3ac);
    let_go(in<Block>(self, 0x3a4));
    let_go(in<Block>(self, 0x3a0));
    for (const uint32_t one : ROOMS) freed_at(self, one);
    of(0x539c40, self);
}

// ---- 0x976360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall flat_ones_drawn(uint8_t *self, uint8_t *const *all, int32_t many) {   // (turned to who looks)
    g_repeats_zzzzj++;
    enum : uint32_t { SETTINGS = 0x12f018c, CARD = 0x24, HAS_BIAS = 1, SET_STATE = 0xa4, BIAS = 5, LOOK = 0x44, POINTS = 0x5c, CORNERS = 0x60 };
    enum : int32_t { ITS_POINTS = 4, ITS_CORNERS = 6 };
    struct Look {
        uint32_t is[5], texture;
        bool operator==(const Look &other) const {
            for (uint32_t k = 0; k < 5; k++)
                if (is[k] != other.is[k]) return false;
            return texture == other.texture;
        }
    };
    const auto biased = [](uint32_t how) {
        if (in<uint8_t *>(at<void *>(SETTINGS), CARD)[HAS_BIAS]) ask(at<void *>(SCREEN), SET_STATE, (uint32_t)BIAS, how);
    };
    const Timed timed(0x133d818);
    biased(2);
    not_moved();
    Look &shown = in<Look>(self, LOOK);
    shown = {{}, ~0u};
    int32_t &points = in<int32_t>(self, POINTS), &corners = in<int32_t>(self, CORNERS);
    points = corners = 0;
    Meshes meshes = {self - 4, all, 0, 0};
    const auto draws = [self](uint8_t *const *from, int32_t count) { tell(0x9757d0, self - 4, from, count); };
    for (; meshes.i < many; meshes.i++) {
        uint8_t *const one = all[meshes.i];
        const Look look = {{in(one, 0x70), in(one, 0x74), in(one, 0x78), in(one, 0x7c), in(one, 0x80)}, in(one, 0x84)};
        if (points + ITS_POINTS <= MOST_POINTS && corners + ITS_CORNERS <= MOST_CORNERS && look == shown) {
            points += ITS_POINTS, corners += ITS_CORNERS;
            continue;
        }
        meshes.drawn(draws);
        tell(0x9761b0, self - 4, &shown, &look);
        shown = look;
        points = ITS_POINTS, corners = ITS_CORNERS;
    }
    meshes.drawn(draws);
    biased(3);
}

// ---- 0xbe0470 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall texture_found(uint8_t *self, const char *name, void *how, uint32_t *is_new, uint32_t, uint32_t) {   // "name:txs" in a library of textures
    g_repeats_zzzzj++;
    enum : uint32_t { LIBRARY = 0x24, PICTURE = 0x20, KIND_LETTERS = 4 };
    void *const library = in<void *>(self, LIBRARY) ? in<void *>(self, LIBRARY) : at<void *>(PICTURES);
    if (!library) return nullptr;
    int32_t many = 0;
    while (name[many]) many++;
    if (many < (int32_t)KIND_LETTERS) return nullptr;
    const char *const kind = name + many - KIND_LETTERS;
    if (kind[3] != 's' || kind[2] != 'x' || kind[1] != 't' || kind[0] != ':') return nullptr;
    void *const room = memory(0x10);
    Text start(room ? tell<Block>(0xbcfa40, room, name, many - (int32_t)KIND_LETTERS) : nullptr);
    Block &its = start.block;
    if (its->room <= its->length || its->bytes[its->length]) {
        tell(0xbd02b0, &its, its->length);
        its->bytes[its->length] = 0;
    }
    uint32_t picture;
    {
        const char *const letters = its->bytes;
        const Text its_name(letters ? made_by(0xbcfb10, letters) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1));
        picture = tell(0xbdf160, library, &its_name);
    }
    if (!picture) return nullptr;
    if (how) of(0xbd2e40, how);
    if (is_new) *is_new = 0;
    in(self, PICTURE) = picture;
    return self + PICTURE;
}

// ---- 0xa3f770 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall old_ride_made(uint8_t track, const char *vehicle, uint32_t *how) {   // the ride that comes nearest to one of the game before, by its track and its train
    g_repeats_zzzzj++;
    enum : uint32_t { LOG = 0x13428d4, KNOWN = 0xf8a420, MANY = 123, LETTERS = 8 };
    struct Known { uint8_t track, unknown1, vehicle[LETTERS], unknowna[2]; const char *its_track, *its_vehicle; uint32_t how; };
    static_assert(sizeof(Known) == 0x18);
    const auto letter = [vehicle](uint32_t i) { return (uint32_t)(uint8_t)vehicle[i]; };
    const Known *const all = &at<const Known>(KNOWN), *found = nullptr;
    for (uint32_t i = 0; i < MANY && !found; i++) {
        if (all[i].track != track) continue;
        uint32_t same = 0;
        while (same < LETTERS && all[i].vehicle[same] == letter(same)) same++;
        if (same == LETTERS) found = &all[i];
    }
    char line[0x400];
    void *const log = at<void *>(LOG);
    if (!found) {
        if (log) {
            print(line, words(0xf8b6f0), (uint32_t)track, letter(0), letter(1), letter(2), letter(3), letter(4), letter(5), letter(6), letter(7));
            tell(0xa3e960, at<void *>(LOG), line);
        }
        return 0;
    }
    if (log) {
        print(line, words(0xf8b698), (uint32_t)track, letter(0), letter(1), letter(2), letter(3), letter(4), letter(5), letter(6), letter(7), found->its_track, found->its_vehicle);
        tell(0xa3e860, at<void *>(LOG), line);
    }
    *how = found->how;
    const Text its_vehicle(with_letters(found->its_vehicle)), its_track(with_letters(found->its_track));
    return ((uint32_t(__fastcall *)(const Text *, const Text *))0xa3efe0)(&its_track, &its_vehicle);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x800460[] = {0x6a, 0xff, 0x68, 0x07, 0xbd, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::LoadedFrom", 0x800460, first_0x800460, (&loaded_from), &g_repeats_zzzzj);
static const uint8_t first_0x7538b0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x0e, 0xfc, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::LibraryFor", 0x7538b0, first_0x7538b0, (&library_for), &g_repeats_zzzzj);
static const uint8_t first_0x61d310[] = {0x6a, 0xff, 0x68, 0xc8, 0xc1, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::PersonNewsMade", 0x61d310, first_0x61d310, (&person_news_made), &g_repeats_zzzzj);
static const uint8_t first_0x55af30[] = {0x6a, 0xff, 0x68, 0x38, 0xe8, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::CarEnded", 0x55af30, first_0x55af30, (&car_ended), &g_repeats_zzzzj);
static const uint8_t first_0x70ea00[] = {0x6a, 0xff, 0x68, 0xd1, 0xaa, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::RadiusToolMade", 0x70ea00, first_0x70ea00, (&radius_tool_made), &g_repeats_zzzzj);
static const uint8_t first_0x595ff0[] = {0x6a, 0xff, 0x68, 0xf0, 0x1a, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::StaffGiven", 0x595ff0, first_0x595ff0, (&staff_given), &g_repeats_zzzzj);
static const uint8_t first_0xa82700[] = {0x6a, 0xff, 0x68, 0x8e, 0x42, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::SaveShown", 0xa82700, first_0xa82700, (&save_shown), &g_repeats_zzzzj);
static const uint8_t first_0x4f6200[] = {0x6a, 0xff, 0x68, 0x72, 0x76, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::CompletionEnded", 0x4f6200, first_0x4f6200, (&completion_ended), &g_repeats_zzzzj);
static const uint8_t first_0xa70180[] = {0x6a, 0xff, 0x68, 0x69, 0x36, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::SnowMade", 0xa70180, first_0xa70180, (&snow_made), &g_repeats_zzzzj);
static const uint8_t first_0xafd600[] = {0x6a, 0xff, 0x68, 0xba, 0xe4, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::HolesMade", 0xafd600, first_0xafd600, (&holes_made), &g_repeats_zzzzj);
static const uint8_t first_0x784be0[] = {0x6a, 0xff, 0x68, 0xfc, 0x21, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::KindsSaid", 0x784be0, first_0x784be0, (&kinds_said), &g_repeats_zzzzj);
static const uint8_t first_0x4ffe20[] = {0x51, 0x53, 0x8b, 0x5c, 0x24, 0x0c, 0x8b, 0x43, 0x40, 0x56, 0x83, 0xc3, 0x40, 0x8b};
REWRITE("RepeatsZZZZJ::NeighbourCounted", 0x4ffe20, first_0x4ffe20, (&neighbour_counted), &g_repeats_zzzzj);
static const uint8_t first_0x463a00[] = {0x6a, 0xff, 0x68, 0x90, 0xbe, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::PictureKnown", 0x463a00, first_0x463a00, (&picture_known), &g_repeats_zzzzj);
static const uint8_t first_0xcab640[] = {0x6a, 0xff, 0x68, 0x36, 0x53, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::StructFieldMade", 0xcab640, first_0xcab640, (&struct_field_made), &g_repeats_zzzzj);
static const uint8_t first_0x750350[] = {0x6a, 0xff, 0x68, 0xfc, 0xf7, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::OutfitChosen", 0x750350, first_0x750350, (&outfit_chosen), &g_repeats_zzzzj);
static const uint8_t first_0x81b850[] = {0x6a, 0xff, 0x68, 0x16, 0xdf, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::ListedWithName", 0x81b850, first_0x81b850, (&listed_with_name), &g_repeats_zzzzj);
static const uint8_t first_0xcab070[] = {0x6a, 0xff, 0x68, 0x3a, 0x52, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::SwitchFieldMade", 0xcab070, first_0xcab070, (&switch_field_made), &g_repeats_zzzzj);
static const uint8_t first_0x786340[] = {0x6a, 0xff, 0x68, 0x50, 0x23, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::NextMountTaken", 0x786340, first_0x786340, (&next_mount_taken), &g_repeats_zzzzj);
static const uint8_t first_0xc07350[] = {0x6a, 0xff, 0x68, 0x02, 0xef, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::ScreenMade", 0xc07350, first_0xc07350, (&screen_made), &g_repeats_zzzzj);
static const uint8_t first_0xc01ba0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x42, 0xeb, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::DeviceTaken", 0xc01ba0, first_0xc01ba0, (&device_taken), &g_repeats_zzzzj);
static const uint8_t first_0x44e640[] = {0x6a, 0xff, 0x68, 0x7f, 0xa3, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::AnimalModelEnded", 0x44e640, first_0x44e640, (&animal_model_ended), &g_repeats_zzzzj);
static const uint8_t first_0x4af4f0[] = {0x6a, 0xff, 0x68, 0xa3, 0x18, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::RideEnded", 0x4af4f0, first_0x4af4f0, (&ride_ended), &g_repeats_zzzzj);
static const uint8_t first_0x976360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0xf6, 0x05, 0x6c, 0xdb, 0x33};
REWRITE("RepeatsZZZZJ::FlatOnesDrawn", 0x976360, first_0x976360, (&flat_ones_drawn), &g_repeats_zzzzj);
static const uint8_t first_0xbe0470[] = {0x6a, 0xff, 0x68, 0x51, 0xde, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::TextureFound", 0xbe0470, first_0xbe0470, (&texture_found), &g_repeats_zzzzj);
static const uint8_t first_0xa3f770[] = {0x6a, 0xff, 0x68, 0x52, 0xe9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZJ::OldRideMade", 0xa3f770, first_0xa3f770, (&old_ride_made), &g_repeats_zzzzj);
