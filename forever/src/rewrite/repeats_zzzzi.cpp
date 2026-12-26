// More functions that ask what a thing refers to: enclosures and vehicles made and ended, tracks and roads put together, guests that wait at a stall or take a seat,
// files opened, keys chosen, what is drawn put in groups alike.
#include "drawn_alike.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzzi;

enum : uint32_t { TEXTS = 0x1303cfc, LISTENS_FIRST = 0x4aa7e0, NOTHING_LISTENS = 0xf30b3c };

int compared(const char *one, const char *other) { return ((int(__cdecl *)(const char *, const char *))0xde22df)(one, other); }   // (0 when the same)
char *found_in(char *letters, char which) { return ((char *(__cdecl *)(const char *, int))0xddd6b0)(letters, which); }
int number_in(const char *letters) { return ((int(__cdecl *)(const char *))0xdde5eb)(letters); }
float chance() { return ((float(__cdecl *)())0x475180)(); }
void left(void *self, uint32_t offset) {   // the list that a link is in, when it is in one
    Node *const link = (Node *)((uint8_t *)self + offset);
    if (link->next && link->prev && link->next->prev == link && link->prev->next == link) unlink(link);
}
bool is_named_so(const Text &text, uint32_t many, const char *start) {   // whether a text's first letters are these
    Text first;
    const Block *const its = part_of_text(text.block, &first.block, 0, many);
    const Text looked_for(wide_text(start));
    return tell<int32_t>(0xbce970, (void *)its, &looked_for) == 0;
}

// what stands at a tile of the park, of the kinds that are asked for
struct Finder {
    enum : uint32_t { ROOM = 0x100, SMALLEST = 0xc };
    uint32_t table, unknown04[9];
    uint64_t found;
    uint8_t room[0x400];
    float from, to;
    Finder(float lowest, float highest) {
        uint64_t smallest = SMALLEST, none = 0;
        tell(0x488290, this, (uint32_t)ROOM, room, &smallest, &none);
        table = 0xf9cd28;
        found = 0;
        from = lowest, to = highest;
    }
    Finder(const Finder &) = delete;
    ~Finder() { of(0x4882d0, this); }
};
static_assert(sizeof(Finder) == 0x438);
void looked_for(int32_t x, int32_t z, void *finder) {
    enum : uint32_t { TILES = 0x12f4634 };
    if (!at<void *>(TILES)) {
        void *const room = memory(0x24);
        at<void *>(TILES) = room ? of<void *>(0x48a400, room) : nullptr;
    }
    tell(0x48c620, at<void *>(TILES), x, z, finder);
}
uint64_t kinds_in_the_way() {
    enum : uint32_t { ARE_NOT = 0x10f29c8, FIRST = 13, MANY = 47 };
    uint64_t kinds = 0;
    for (uint32_t i = 0; i < MANY; i++)
        if (!(&at<uint8_t>(ARE_NOT))[i]) kinds |= (uint64_t)1 << (FIRST + i);
    return kinds;
}
uint8_t *the_ground() {
    enum : uint32_t { GROUND = 0x1311650, TILES = 90 };
    if (!at<void *>(GROUND)) tell(0x8d41b0, one_of(GROUND, 0x98, 0x8d63a0), (uint32_t)TILES, (uint32_t)TILES);
    uint8_t *const ground = at<uint8_t *>(GROUND);
    made_known(ground);
    return ground;
}
void heights_at(uint8_t *ground, int32_t x, int32_t z, float *one, float *other) { tell(0x8bcf80, in<void *>(ground, 0x54), x, z, one, other); }
bool is_free_between(float lowest, float highest, int32_t x, int32_t z) {   // (of paths)
    enum : uint32_t { PATHS = 0x130625c };
    if (!at<void *>(PATHS)) {
        void *const room = memory(0xd0);
        at<void *>(PATHS) = room ? tell<void *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
        made_known(at<void *>(PATHS));
    }
    return tell<uint8_t>(0x71be20, at<void *>(PATHS), lowest, highest, x, z) == 0;
}

// ---- 0xbe5b20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall opened(uint8_t *self, const char *name, uint32_t how) {   // a file by its name; those who listen are told how that went
    g_repeats_zzzzi++;
    enum : uint32_t { IS_OPEN = 0xc, IS_OURS = 0xd, LOCK = 0xe, LOCKS = 0x10f2ce0, NAMES = 0x10f2ce8, LISTENERS = 0x13d0e90, ARE_TOLD = 0x10f2cd8, IS_CLOSED_AT_END = 0x13d0e95, NOT_TOLD_OF = 0x13d0e98, WENT_WRONG = 2 };
    enum How : uint32_t { READ, WRITTEN, ADDED_TO, CHANGED, A_NEW_ONE };
    struct Pair { uint32_t one, other; };
    in(self, 4) = 0xf270d4;
    in(self, 8) = ~0u;
    self[IS_OPEN] = 1;
    self[IS_OURS] = 0;
    {
        Pair key;
        ((void(__fastcall *)(Pair *, uint32_t))0xbcde60)(&key, LOCKS);
        tell(0xbcdf40, self + LOCK, key);
    }
    const auto its_name = [name] { return name ? made_by(0xbcfb10, name) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1); };
    Text path(its_name());
    if (how == A_NEW_ONE) {
        {
            Text made;
            text_shared(path.block, *((const Block *(__fastcall *)(Block *, const Block *))0xbe53c0)(&made.block, &path.block));
        }
        how = CHANGED;
        const Text asked(its_name());
        tell(0xbe4cd0, &at(NAMES), &asked.block, &path.block);
    }
    void *file = memory(0xc);
    if (file) file = tell<void *>(0xc56fb0, file, &path.block, how <= A_NEW_ONE ? (how == A_NEW_ONE ? (uint32_t)CHANGED : how) : ~0u, 0u, 0u, 1u, 0u);
    in<void *>(self, 0) = file;
    of(0xc569b0, file);
    bool is_told;
    {
        const Text asked(its_name());
        const int32_t where = tell<int32_t>(0xbcf690, (void *)&asked, &at(NOT_TOLD_OF), -1);
        is_told = where != (int32_t)(asked.block->length - at<Block>(NOT_TOLD_OF)->length);
    }
    if (is_told) {
        file = in<void *>(self, 0);
        const bool is_there = file && !(in(in<void *>(file, 8), 0x10) & WENT_WRONG);
        Node *const *const all = at<Node *const *>(LISTENERS);
        if (all && at<uint8_t>(ARE_TOLD))
            each_value(*all, [&](uint8_t *listener) {
                const Text asked(its_name());
                ask(listener, is_there ? 8 : 4, self, &asked.block, how);
            });
    }
    if (!at<uint8_t>(IS_CLOSED_AT_END)) {
        Pair thread;
        of(0xc1a890, &thread);
        if (thread.other != ~0u) {
            const Pair its = {0xf270d4, thread.other};
            ((void(__stdcall *)(Pair))0xbf9c80)(its);
        }
        at<uint8_t>(IS_CLOSED_AT_END) = 1;
    }
    return self;
}

// ---- 0x9a50a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall folder_chosen(uint8_t *self, const Text *given) {   // one of those shown by its number, or a folder below by name
    g_repeats_zzzzi++;
    enum : uint32_t { SHOWS = 0xf0, FOLDERS = 0xf4, WIDE = 0xdc, PATH = 0x10c, ITEMS = 0x54, PART = 0x13ce600, ITS_NUMBER = 0x194 };
    struct Item { Reference its; };
    Text name(given->shared());
    const auto folders = [self] { return in<void *>(self, FOLDERS); };
    const auto shown = [self](uint32_t which) { tell(0x9a43b0, self, which); };
    const char *const folder = called<const char *>(0xc03a80);
    const Text start(folder ? wide_text(folder) : no_wide_text());
    if (is_named_so(name, 4, "_SE_")) {
        const int32_t number = number_in(letters_of(name.block) + 4);
        uint8_t *const all = of<uint8_t *>(0x98a670, folders());
        void *const part = in<Item *>(all, ITEMS)[number].its.its<PART>();
        const float along = (in<float>(self, PATH) + 2.0f) / in<float>(self, WIDE);
        tell(0xaf3640, of<void *>(0x98a670, folders()), along, part);
        void *const shows = in<void *>(self, SHOWS);
        shown(shows ? in(in<void *>(shows, 4), ITS_NUMBER) : ~0u);
        return;
    }
    const auto rest = [&name](uint32_t from) {
        Text cut;
        text_shared(name.block, *part_of_text(name.block, &cut.block, from, -1));
    };
    const int32_t where = tell<int32_t>(0xbcee60, &name, &start, 0);
    if (where != -1) rest(start.block->length + where);
    if (!name.block->length) return;
    if (own_letter(name.block, 0) == '/' || own_letter(name.block, 0) == '\\') {
        rest(1);
        if (!name.block->length) return;
    }
    of(0x9911e0, folders());
    const int32_t last = of<int32_t>(0x989080, folders()) - 1;
    const Block its = name.shared();
    tell(0x98e690, tell<void *>(0x989090, folders(), last), its);
    tell(0x99e810, self, last, self + PATH);
    shown(last);
}

// ---- 0x5c3dc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Area { uint32_t is[6]; };
void __fastcall ride_piece_ended(uint8_t *self) {
    g_repeats_zzzzi++;
    enum : uint32_t {
        PLACE = 0x40, RIDERS = 0x304, NAMES = 0x2b4, STATION = 0x13c, LIGHTS = 0x1e4, FOUND = 0x250, IS_LIT = 1 << 24, LIT = 0x133a25c, SIGN = 0x334, SOUNDS = 0x328, EFFECT = 0x31c, EFFECTS = 0x13ce668, CLOUD = 0x320, CLOUDS = 0x13ce65c, OWN = 0x398,
        TURNS_WATER = 0x15, FIRST_THAT_CAN = 3
    };
    static const uint32_t TABLES[][2] = {{0, 0xf3f378}, {4, 0xf3f374}, {PLACE, 0xf3f2c0}, {0x130, 0xf3f2b4}, {0x134, 0xf3f2b0}};
    static const struct { uint32_t at, gone; } HELD[] = {{0x2f4, 0x86a0d0}, {0x2f8, 0x86a0d0}, {0x2fc, 0x581970}};
    static const uint32_t REFERENCES[] = {0x1fc, 0x1c8, 0x19c, 0x174, 0x158, 0x13c};
    tables_set(self, TABLES);
    while (Node *const rider = in<Node *>(self, RIDERS)) {
        if (!rider->next) break;
        unlink(rider);
    }
    const auto design = [self] {
        void *const ride = of<void *>(0x5bffe0, self);
        return ride ? of<void *>(0x5d4950, of<void *>(0x5bffe0, self)) : nullptr;
    };
    if (design()) {
        void *const its = of<void *>(0x5d4950, of<void *>(0x5bffe0, self));
        const auto shape = [its] { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, its)); };
        if (shape()[1] >= FIRST_THAT_CAN && shape()[0] == TURNS_WATER) {
            Area area;
            of(0x843900, &area);
            tell(0x846d20, self + PLACE, &area);
            tell(0xb98870, called<void *>(0x491140), area.is[0], area.is[1], area.is[2], area.is[3]);
        }
    }
    freed(in<void *>(self, NAMES));
    in(self, NAMES) = 0;
    if (other<LINE>(self, STATION)) tell(0x5e5a90, other<LINE>(self, STATION), self, 1u);
    of(0x5c2590, self + 0x19c);
    while (Node *const node = in<Node *>(self, LIGHTS)) {
        if (!node->next) break;
        unlink(node);
        if (void *const light = node->value) {
            of(0x826a80, light);
            destroyed(light);
        }
        destroyed(node);
    }
    if (self[0x2c] & 1) {
        const void *const its = in<const void *>(self, FOUND + 8);
        if (its && *(const uint32_t *)((const uint8_t *)its + 0x18) & IS_LIT) {
            uint32_t reference[5];
            tell(0x40f6e0, reference, self);
            if (!at<void *>(LIT))
                if (void *const room = memory(0x38)) tell(0x93c390, room, 0u);
            tell(0x93c630, at<void *>(LIT), reference);
            of(0x40f730, reference);
        }
    }
    of(0x5c2670, self + 0x1c8);
    if (in<int32_t>(self, SIGN) >= 0) {
        const uint32_t sign = in(self, SIGN);
        tell(0x734360, called<void *>(0x47dbd0), sign);
        in(self, SIGN) = ~0u;
    }
    of(0x52edd0, self + SOUNDS);
    if (void *const effect = in<void *>(self, EFFECT)) {
        tell(0xafd9d0, at<void *>(EFFECTS), effect);
        destroyed(in<void *>(self, EFFECT));
        in(self, EFFECT) = 0;
    }
    if (in(self, CLOUD) != ~0u) tell(0xaf7890, at<void *>(CLOUDS), in(self, CLOUD));
    for (const auto &one : HELD)
        if (void *const held = in<void *>(self, one.at)) {
            of(one.gone, held);
            destroyed(held);
        }
    deleted(in<void *>(self, OWN));
    of(0x4a8fd0, self + SOUNDS);
    reference_gone(self, 0x2d8);
    reference_gone(self, 0x2bc);
    of(0xbd1880, self + FOUND);
    static const uint32_t ROOMS[] = {0x244, 0x238};
    for (const uint32_t one : ROOMS)
        if (in(self, one)) {
            freed(in<void *>(self, one));
            in(self, one) = 0;
        }
    for (const uint32_t one : REFERENCES) reference_gone(self, one);
    let_go(in<Block>(self, 0x138));
    of(0x5bc610, self);
}

// ---- 0x4e1680 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall trains_shown(uint8_t *self, uint32_t from, uint32_t to, uint32_t one, uint32_t other_one, uint32_t, uint32_t, uint32_t how) {   // where each car's track has them
    g_repeats_zzzzi++;
    enum : uint32_t { SCENE = 0x270, VIEW = 0x274, CARS = 0x280, PLACE = 0x40, SHOWN_PART = 0x12f51b4, TRACK = 0x360, STANDS = 2, IS_A_CAR = 0x1c, TRACK_AT = 0x158 };
    struct Car { uint32_t unknown; void *handle; uint32_t unknown8[11]; int32_t along; };
    struct Model { uint32_t unknown; void *handle; uint32_t unknown8[3]; };
    static_assert(sizeof(Car) == 0x38 && sizeof(Model) == 0x14);
    const auto cars = [self] { return in<uint8_t *>(self, CARS); };
    if (cars() && in(cars(), 4) != STANDS) {
        tell(0x4e1050, self, one, other_one);
        of(0xa06e30, cars());
    }
    tell(0x843d60, in<uint8_t *>(self, SCENE) + PLACE, 0u, from, to, &one, &other_one, 0u, 0u, how, 0u, 0u, 1u);
    void *const scene = in<void *>(self, SCENE);
    if (uint8_t *const shown = scene ? part_in(scene, SHOWN_PART) : nullptr) {
        const uint32_t its = ask(shown, 0xa4);
        tell(0x5365b0, shown, tell(0x882ad0, called<void *>(0x8839b0), its));
    }
    void *const again = in<void *>(self, SCENE);
    uint8_t *const train = again ? part_in(again, TRAIN) : nullptr;
    const int32_t many = train && cars() ? in<int32_t>(in<void *>(cars(), 0), 0x6c) : 0;
    for (int32_t i = 0; i < many; i++) {
        Car &car = in<Car *>(in<void *>(cars(), 0), 0x68)[i];
        uint8_t *const display = part_of(&car.handle, DISPLAY);
        if (!display || in(in<void *>(display, 0xcc), 0x48) != IS_A_CAR) continue;
        int32_t along = car.along;
        void *circuit = of<void *>(0x59b030, other<RIDE>(train, TRACK));
        if (!circuit || !along) continue;
        uint8_t *piece;
        do {   // that many pieces back, over all the circuits
            piece = of<uint8_t *>(0x5d4fd0, circuit);
            while (--along) {
                if (of<uint8_t *>(0x5d5030, circuit) == piece) break;
                piece = other<PIECE>(piece, TRACK_AT);
                if (!piece) break;
            }
            if (!along || of<void *>(0x59b090, other<RIDE>(train, TRACK)) == circuit) break;
            circuit = of<void *>(0x5d49d0, circuit);
        } while (circuit);
        void *const model = of<void *>(0x41b040, in<void *>(in<Model *>(cars(), 0x44)[i].handle, 0xc));
        if (!model || !piece) continue;
        uint32_t reference[5];
        tell(0x40f6e0, reference, model);
        tell(0x5c0e30, piece, reference, 0u, 1u);
        of(0x40f730, reference);
    }
    ask(in<void *>(self, VIEW), 0);
}

// ---- 0x83b480 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_shown(uint8_t *self, void *const *what, int32_t row) {   // another, or another way of the same: what was there goes first
    g_repeats_zzzzi++;
    enum : uint32_t { WHAT = 0, ROW = 4, REFERS = 8, SHOWN = 0x1c, OWN = 0x20, ANIMATED = 0x24, PARTS = 0x28, MANY = 0x2c, ANIMATIONS = 0x10ffa14, WITH_BONES = 3 };
    if (what == in<void *const *>(self, WHAT) && row == in<int32_t>(self, ROW)) return;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        if (void *const part = in<void **>(self, PARTS)[i]) {
            of(0xcc2090, part);
            destroyed(part);
        }
        in<void **>(self, PARTS)[i] = nullptr;
    }
    in(self, MANY) = 0;
    deleted(in<void *>(self, OWN));
    in(self, OWN) = 0;
    if (uint8_t *const shown = in<uint8_t *>(self, SHOWN)) deleted(shown + 0x30);
    in(self, SHOWN) = 0;
    if (in(self, ANIMATED) != ~0u) tell(0x40cf90, at<void *>(ANIMATIONS), in(self, ANIMATED));
    in(self, ANIMATED) = ~0u;
    of(0x880f60, part_of(self + REFERS + 4, DISPLAY));
    Reference &refers = reference(self, REFERS);
    refers.let_go();
    in<void *const *>(self, WHAT) = what;
    in<int32_t>(self, ROW) = row;
    if (!what) return;
    void *const its = *what;
    forget((uint8_t *)&refers);
    refer((uint8_t *)&refers, of<uint8_t *>(0x805700, its));
    tell(0x8826f0, *in<void **>(self, WHAT), 1u);
    uint8_t *const now = in<uint8_t *>(self, WHAT);
    if (!now) return;
    void *const *const rows = in<void *const *>(now, 0x54);
    const int32_t which = in<int32_t>(self, ROW);
    uint8_t *const shape = *in<uint8_t **>(rows[which < in<int32_t>(now, 0x50) ? which : 0], 0x18);
    if (in(shape, 0) != WITH_BONES) return;
    alignas(16) float still[16];
    for (uint32_t i = 0; i < 16; i++) still[i] = i % 5 ? 0 : 1;
    struct Place { uint32_t x, y, z; } place = *of<const Place *>(0x87eec0, in<void *>(now, 0));
    in(self, ANIMATED) = tell(0x40d840, at<void *>(ANIMATIONS), still, 1.0f, shape, &place, 0u, 0u, 1u);
    if (!in(shape, 0x3c)) return;
    if (**in<const uint32_t *const *>(shape, 0x44)) {
        tell<float>(0x40d010, at<void *>(ANIMATIONS), in(self, ANIMATED), 0u, 0u);
        return;
    }
    const char *const name = in<const char *>(shape, 4);
    const Text its_name(name ? wide_text(name) : no_wide_text());
    const Text says(wide_text("Missing Anim(0) for BoneShape"));
    ((void(__fastcall *)(const Text *, const Text *))0x468450)(&says, &its_name);
}

// ---- 0xb9d510 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall tiles_looked_at(uint8_t *self, int32_t from_x, int32_t from_z, int32_t to_x, int32_t to_z) {   // which of an enclosure's can be walked on, with what stands there
    g_repeats_zzzzi++;
    enum : uint32_t { WIDE = 0x64, TILES = 0x6c, ABOVE = 0x10f29c0 };
    struct Tile { uint32_t unknown[5]; uint8_t edges, can_be_walked_on, unknown16[2]; };
    static_assert(sizeof(Tile) == 0x18);
    struct Fences {   // what a fence is there
        uint32_t room[0x10a];
        float to, from;
        uint8_t is_any, unknown431[0x1f];
        Fences() { of(0xb9cd60, this); }
        Fences(const Fences &) = delete;
        ~Fences() { of(0xb9cde0, this); }
    };
    struct List {
        Node first, last;
        List() {
            first = {}, last = {};
            first.next = &last;
            last.prev = &first;
        }
        List(const List &) = delete;
        ~List() { of(0xb9d0d0, this); }
    };
    uint8_t *const map = in<uint8_t *>(the_ground(), 0x54);
    const uint64_t in_the_way = kinds_in_the_way() & ~((uint64_t)1 << 31);   // (one of them may be there)
    Fences fences;
    List found;
    for (int32_t x = from_x; x <= to_x; x++)
        for (int32_t z = from_z; z <= to_z; z++) {
            Tile &tile = in<Tile *>(self, TILES)[in<int32_t>(self, WIDE) * z + x];
            tile.can_be_walked_on |= 1;
            const Tile &ground = in<const Tile *>(map, 0x24)[(uint8_t)z * map[4] + (uint8_t)x];
            bool can = ((const uint8_t *)&ground)[0x12] & 2 && !(tile.edges & 0xf0);
            if (can) {
                float lowest, highest;
                tell(0x8bcf80, map, x, z, &lowest, &highest);
                highest += at<float>(ABOVE);
                can = is_free_between(lowest, highest, x, z);
                if (can) {
                    Finder finder(lowest, highest);
                    looked_for(x, z, &finder);
                    can = !(finder.found & in_the_way);
                    if (can) {
                        fences.from = highest, fences.to = lowest;
                        fences.is_any = 0;
                        looked_for(x, z, &fences);
                        can = !fences.is_any;
                        if (can) tell(0xb9d130, &found, x, z);
                    }
                }
            }
            if (!can) tile.can_be_walked_on &= ~1;
        }
    tell(0xb9d240, self, &fences, &found, 1u, from_x, from_z, to_x, to_z);
}

// ---- 0x46b980 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Films {   // those of one time
    uint32_t when[3];
    int32_t many;
    Block *all;
    int32_t room;
};
struct AllFilms { Films **all; int32_t room; };
int32_t __fastcall films_found(const Block *folder, AllFilms *to) {   // in a folder: by the time that their names say
    g_repeats_zzzzi++;
    int32_t many = 0;
    Files files(*folder, "*.wmv");
    for (; files.more(); files.next()) {
        if (files.is_folder()) continue;
        Text name(no_wide_text());
        uint32_t when[3];
        {
            const FileName its(files);
            Text in_bytes;
            tell(0xbcfef0, &in_bytes, &its);
            if (!((uint8_t(__fastcall *)(const Text *, Text *, uint32_t *, uint32_t *, uint32_t *))0x46b250)(&in_bytes, &name, &when[0], &when[1], &when[2])) when[0] = when[1] = when[2] = 0;
        }
        text_shared(name.block, *folder);
        add_letters(name.block, "\\");
        {
            const FileName its(files);
            tell(0xbd0160, &name, &its);
        }
        int32_t i = 0;
        for (; i < many; i++) {
            const Films &one = *to->all[i];
            if (one.when[0] == when[0] && one.when[1] == when[1] && one.when[2] == when[2]) break;
        }
        if (i == many) {
            if (many >= to->room) {
                tell(0x46b1c0, to, to->room + 4);
                for (int32_t k = many; k < to->room; k++) to->all[k] = nullptr;
            }
            Films *const made = (Films *)memory(sizeof(Films));
            if (made) *made = {{when[0], when[1], when[2]}, 0, nullptr, 0};
            to->all[many++] = made;
        }
        Films &films = *to->all[i];
        if (films.many >= films.room) tell(0x460f20, &films.all, films.room + 8);
        text_shared(films.all[films.many++], name.block);
    }
    return many;
}

// ---- 0xab4b70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_piece_placed(uint8_t *self, uint32_t sides) {   // in the pool that is there; those waiting for it are put on it
    g_repeats_zzzzi++;
    enum : uint32_t { X = 0x128, Y = 0x12c, SIDES = 0x130, ABOVE = 0x134, POOL = 0x160, POOL_PART = 0x13ce3d8, POOLS = 0x13cdfe4, WAITING = 0x1dc, SHOWN = 0x1f4, DESIGN = 0x94, PLACED_THING = 0x13cdfc4 };
    in(self, X) = of(0xab1570, self);
    in(self, Y) = of(0xab15e0, self);
    in(self, ABOVE) = of(0xab1650, self);
    kept_anew(self + POOL, 0xf91d50, tell<void *>(0xa9f290, at<void *>(POOLS), in(self, ABOVE)), 0xa9a440);
    tell(0xac1ed0, other<POOL_PART>(self, POOL), in(self, X), in(self, Y), self);
    in(self, SIDES) = ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x8438e0)(in(self, SIDES), sides);
    while (Node *const node = in<Node *>(self, WAITING)) {
        if (!node->next) break;
        uint8_t *const design = design_of((uint8_t *)node->value);
        void *maker = memory(0x1c0);
        if (maker) maker = tell<void *>(0x830740, maker, 0u, 0u, 0u);
        tell(0x82a7b0, maker, of(0x827eb0, design));
        made_known(maker);
        const uint32_t visitor = 0xf77200;
        tell(0x8294a0, maker, &visitor);
        const int32_t many = in<int32_t>(maker, 0x13c);
        uint8_t *thing = nullptr;
        for (int32_t i = 0; i < many && !thing; i++) {
            uint32_t reference[5];
            uint8_t *const its = tell<uint8_t *>(0x664810, maker, reference, i);
            thing = part_of(its + 4, PLACED_THING);
            reference_ended(reference);
        }
        if (thing) {
            const uint32_t how = of(0xa96e60, in<void *>(design, 0xac));
            tell(0x82ed70, maker, in(self, X), in(self, Y));
            tell(0x82edd0, maker, in(self, ABOVE), 0u);
            tell(0xa972f0, thing, how);
            tell(0xa97f70, thing, self);
        } else {
            ask(maker, 0, 1u);
        }
        unlink(node);
        deleted(node->value);
        destroyed(node);
    }
    while (Node *const node = in<Node *>(self, SHOWN)) {
        if (!node->next) break;
        ((uint8_t *)node->value)[0x48] = 0;
        ask((uint8_t *)node->value + 0x40, 0x30, 0u);
        unlink(node);
        destroyed(node);
    }
}

// ---- 0x53ba70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall music_listed(uint8_t *self) {   // (from a part of the window:) all there is, by kind, then none; what plays now is chosen
    g_repeats_zzzzi++;
    enum : uint32_t { WINDOW = 0x578, LIST = 0x474, PLAYS = 8, NAMES = 0x1c8, WORDS = 0x12f4c04 };
    uint8_t *const list = self - LIST, *const window = self - WINDOW;
    const auto music = [] { return called<void *>(0x5435a0); };
    const auto many_of = [&music](int32_t kind) { return tell<int32_t>(0x53dd50, music(), kind); };
    const auto named = [list](int32_t row, const Block &name) {
        text_shared(in<Block *>(list, NAMES)[row], name);
        of(0x6a0560, list);
    };
    const auto chosen = [list](int32_t row) { tell(0x6a0040, list, row); };
    const int32_t kinds = of<int32_t>(0x53c790, music());
    int32_t all = 0;
    for (int32_t kind = 0; kind < kinds; kind++) all += many_of(kind);
    tell(0x6a0b20, list, all + 1);
    {
        Found words;
        const Text none(wide_or_none(in<const uint16_t *>(tell<void *>(0x4040f0, &words, "AttractionViewDialogNoMusic", (uint32_t)WORDS, 1u), 8)));
        named(all, none.block);
    }
    chosen(all);
    int32_t row = 0;
    bool is_any = false;
    for (int32_t kind = 0; kind < kinds; kind++) {
        Text of_kind;
        tell(0x53dd80, music(), &of_kind, kind);
        for (int32_t i = 0; i < many_of(kind); i++) {
            Text name;
            tell(0x53ddb0, music(), &name, kind, i);
            named(row, name.block);
            bool plays;
            {
                Text now;
                plays = tell<int32_t>(0xbce970, &name, ask<const Text *>(in<void *>(self, PLAYS), 0, &now, window)) == 0;
            }
            if (plays) {
                chosen(row);
                is_any = true;
            }
            row++;
        }
    }
    if (!is_any) {
        const Text none(wide_text(""));
        ask(in<void *>(self, PLAYS), 4, window, &none);
    }
    ask(window, 0xe4);
}

// ---- 0xa11f70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall balls_made(int32_t many, const uint32_t *place) {   // at a place, each after the last or before the first
    g_repeats_zzzzi++;
    enum : uint32_t { WAITS = 0x68, PLACE = 0xb0, BEFORE = 0x120, AFTER = 0x13c, IS_FIRST = 0x15c, KEPT = 0xf87c90, SET = 0xa11350 };
    if (many < 1) return;
    const auto made = [] {
        void *const room = memory(0x170);
        return room ? tell<uint8_t *>(0xa11c30, room, 0u, 0u, 0u) : nullptr;
    };
    const auto put = [place](uint8_t *one) {
        for (uint32_t i = 0; i < 3; i++) in(one, PLACE + i * 4) = place[i];
        made_known(one);
    };
    uint8_t *first = made(), *last = first;
    in(first, WAITS) = 0x200;
    in(first, WAITS + 4) = in(first, WAITS + 8) = 0;
    put(first);
    first[IS_FIRST] = 1;
    while (--many > 0) {
        uint8_t *const one = made();
        if (chance() < 0.5f) {
            kept_anew<true>(one + AFTER, KEPT, last, SET);
            kept_anew<true>(last + BEFORE, KEPT, one, SET);
            of(0xa11680, one);
            last = one;
        } else {
            kept_anew<true>(one + BEFORE, KEPT, first, SET);
            kept_anew<true>(first + AFTER, KEPT, one, SET);
            of(0xa11570, one);
            first = one;
        }
        put(one);
    }
}

// ---- 0x649e90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall person_button_pressed(uint8_t *self, uint32_t which, uint32_t) {
    g_repeats_zzzzi++;
    enum : uint32_t { WHO = 0x108, STYLE_BUTTON = 0x128, IS_FOLLOWED = 0x29e, IS_BRIGHT = 0x2a4, HAND = 0x1306cd0 };
    enum Button : uint32_t { PICK_UP = 0xd05, SHOW_WINDOW, FOLLOW, SAY_WHAT, BRIGHTEN };
    const auto who = [self] { return in<uint8_t *>(self, WHO); };
    switch (which) {
        case PICK_UP:
            if (!ask<uint8_t>(who(), 0xc4)) {
                box_says(new_box(0), "Pincer_NotOwned");
                return 0;
            }
            if (!at<void *>(HAND))
                if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
            tell(0x7b28f0, at<void *>(HAND), who());
            return 1;
        case SHOW_WINDOW:
            if (void *const their = of<void *>(0x4a87a0, who()))
                if (void *const window = in<void *>(their, 0x5bc)) of(0x6f75c0, window);
            return 1;
        case FOLLOW:
            if (uint8_t *const person = who()) person[IS_FOLLOWED] = !person[IS_FOLLOWED];
            return 1;
        case SAY_WHAT:
            if (void *const guest = of<void *>(0x4712b0, who()))
                if (void *const group = of<void *>(0x758b10, guest)) {
                    Text says;
                    tell(0x779f30, group, &says);
                    void *const box = new_box(0);
                    const Block start = wide_text(""), title = wide_text("");
                    box_asks(box, says.shared(), title, nullptr, ONE_BUTTON, start);
                }
            return 1;
        case BRIGHTEN:
            if (uint8_t *const person = who()) {
                person[IS_BRIGHT] = !person[IS_BRIGHT];
                Found picture;
                void *const found = tell<void *>(0x41cb90, &picture, who()[IS_BRIGHT] ? "Person_AvatarStyleHighlight_On" : "Person_AvatarStyleHighlight_Off", (uint32_t)TEXTS, 1u);
                tell(0x67b4b0, in<void *>(self, STYLE_BUTTON), found, 1u);
            }
            return 1;
        default: return 0;
    }
}

// ---- 0xcad190 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Frame : Text {   // (a frame has no title of its own here)
    Frame() { tell(0xbd05b0, this, 0u); }
};
uint8_t *__thiscall text_field_made(uint8_t *self, const char *name, uint32_t wide, const char *const *letters) {   // its name, and beside it the letters to change
    g_repeats_zzzzi++;
    enum : uint32_t { SIZE = 0xf0, COLOUR = 0x10f3434, EDGE = 0xff202020, BLACK = 0xff000000 };
    {
        const Frame none;
        tell(0xc69eb0, self, &none, 0x84u, 1.0f, 0u);
    }
    in(self, 0) = 0xfc0688;
    const auto written = [](const char *what) { return what ? wide_text(what) : no_wide_text(); };
    const auto put = [self](void *what) { tell(0xc69f00, self, what); };
    if (void *const outer = memory(SIZE)) {
        Text says;
        void *inner = memory(SIZE);
        if (inner) {
            says.block = written(name);
            inner = tell<void *>(0xc661d0, inner, &says, at(COLOUR), 0x1000u);
        }
        const Frame none;
        const uint32_t size[] = {wide, 0};
        put(tell<void *>(0xc699c0, outer, &none, inner, size, 1u, 0u, 0u, (uint32_t)EDGE, 0u));
    } else {
        put(nullptr);
    }
    if (void *const outer = memory(SIZE)) {
        Text says;
        void *inner = memory(0x100);
        if (inner) {
            struct Changes { uint32_t table; const char *const *what; };
            Changes *const changes = (Changes *)memory(sizeof(Changes));
            if (changes) *changes = {0xfbf8a4, letters};
            says.block = written(*letters);
            inner = tell<void *>(0xc686c0, inner, &says, 0x80u, changes, (uint32_t)BLACK, 0x4080u);
        }
        const Frame none;
        const uint32_t size[] = {0, 0};
        put(tell<void *>(0xc699c0, outer, &none, inner, size, 0x40a0u, 1.0f, 0u, (uint32_t)EDGE, 0u));
    } else {
        put(nullptr);
    }
    return self;
}

// ---- 0x77abe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall group_seeks_ride(uint8_t *self) {   // each of them goes to it; when there is none, now and then one of them says so
    g_repeats_zzzzi++;
    enum : uint32_t { CHOOSES = 0x1306554, PLACE = 0x40, OWN = 0x4c, MEMBERS = 0x60, MANY = 0x48, DOES = 0x7c, HOW = 0x80, GOES_TO = 0x84, ENTRANCE = 0xac, RIDE_REF = 0x1a4, ITS_ENTRANCE = 0x1c0, KEPT = 0xf6c754, SET = 0x777660 };
    enum : uint32_t { SEEKS = 0x10, GOES_IN = 1, QUEUES = 4, THEIR_RIDE = 0x55c, AGE = 0x120, CHILD = 3, SAYS = 0xe0, SAYS_NONE = 0x69, CHILD_SAYS_NONE = 0x6a };
    of(0x779d20, self);
    if (!at<void *>(CHOOSES)) {
        void *const room = memory(1);
        at<void *>(CHOOSES) = room ? of<void *>(0x76dff0, room) : nullptr;
    }
    void *ride;
    uint32_t entrance;
    const auto member = [self](int32_t i) { return part_of(in<uint8_t *>(self, MEMBERS) + i * 0x14 + 4, MEMBER); };
    if (tell<uint8_t>(0x76f0d0, at<void *>(CHOOSES), self + PLACE, &ride, &entrance)) {
        kept_anew(self + RIDE_REF, KEPT, ride, SET);
        in(self, ITS_ENTRANCE) = entrance;
        in(self, DOES) = SEEKS;
        in(self, HOW) = of<uint8_t>(0x7732d0, ride) ? QUEUES : GOES_IN;
        refers_as(self + GOES_TO, self + OWN);
        in(self, ENTRANCE) = entrance;
        for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) kept_where(KEPT, ride, SET, [&] { return inside(member(i), THEIR_RIDE); });
        return true;
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        if (!(chance() < 0.1f && member(i))) continue;
        const uint32_t says = member(i)[AGE] == CHILD ? CHILD_SAYS_NONE : SAYS_NONE;
        uint8_t *const one = tell<uint8_t *>(0x773710, self, i);
        call_in_place(in(in<void *>(one, 0), SAYS), one, 0x2c, [](uint8_t *area, void *context) {
            in_place::reference_null((uint32_t *)(area + 0x18));
            in_place::reference_null((uint32_t *)(area + 4));
            in(area, 0) = *(const uint32_t *)context;
        }, (void *)&says);
        tell(0x759690, member(i), -0.1f, 0u);
    }
    return false;
}

// ---- 0x47a3a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall keys_read(uint32_t *to, int32_t *next, char *const *words, int32_t many, uint32_t) {   // "command keys" two by two: the keys of a command as "ctrl+shift+F1"
    g_repeats_zzzzi++;
    enum : uint32_t { COMMANDS = 0x1305d54, MANY = 0x1305d58, KEYS = 0x10eef10, KEY = 0x2000001, CTRL = 0x200001d, SHIFT = 0x200002a, ALT = 0x2000038 };
    struct Command { uint32_t unknown[3]; const char *name; };
    struct Key { uint32_t unknown[6]; Block name; };
    struct Chord { uint32_t is[5]; };
    const auto keyed = [](void *command, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
        Chord chord;
        tell(0x6b2fc0, command, tell<void *>(0xbd1940, &chord, a, b, c, d));
    };
    for (; *next < many - 1; *next += 2) {
        int32_t which = 0;
        while (which < at<int32_t>(MANY) && compared(words[*next], at<Command **>(COMMANDS)[which]->name)) which++;
        if (which >= at<int32_t>(MANY)) break;   // (what is after it is not read)
        char *part = words[*next + 1];
        if (part[0] == '-' && !part[1]) {
            keyed(at<Command **>(COMMANDS)[which], 0, 0, 0, 0);
            continue;
        }
        bool ctrl = false, shift = false, alt = false;
        for (uint32_t i = 0; i < 3; i++) {
            char *const end = found_in(part, '+');
            if (!end) break;
            *end = 0;
            if (!compared(part, "ctrl")) ctrl = true;
            else if (!compared(part, "shift")) shift = true;
            else if (!compared(part, "alt")) alt = true;
            *end = '+';
            part = end + 1;
        }
        Text name;
        {
            const Text start(wide_text("Key_"));
            Text whole;
            joined(*joined(start.block, &whole.block, part), &name.block, ":txt");
        }
        for (uint32_t i = 0; Key *const key = at<Key *[]>(KEYS)[i]; i++) {
            const char *const letters = letters_of(name.block);
            Block &its = key->name;
            if (its->room <= its->length || its->bytes[its->length]) {
                tell(0xbd02b0, &its, its->length);
                its->bytes[its->length] = 0;
            }
            if (compared(its->bytes, letters)) continue;
            uint32_t chord[4] = {KEY + i, 0, 0, 0}, held = 1;
            if (ctrl) chord[held++] = CTRL;
            if (shift) chord[held++] = SHIFT;
            if (alt) chord[held++] = ALT;
            keyed(at<Command **>(COMMANDS)[which], chord[0], chord[1], chord[2], chord[3]);
            break;
        }
    }
    to[0] = 0xf270d4;
    to[1] = ~0u;
    return to;
}

// ---- 0x7de9c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall stall_visited(uint8_t *self, uint32_t passed) {   // by a guest: a place at its counter, there, served, away
    g_repeats_zzzzi++;
    enum : uint32_t { STALL_REF = 0x1c0, STALL = 0x12f4c64, SELLS = 0x12f53f0, GIVES = 0x12f5494, IS_BIG = 0x130a8a0, STATE = 0x190, STEP = 0x194, PLACE = 0x80, WHICH = 0x2b8, IS_WAITING = 0x120, HAS_BOUGHT = 0x204, ANIMATION = 0xb8, SINCE = 0xbc, LENGTHS = 0xfc35d8, WALKS = 0x270 };
    enum State : uint32_t { NOWHERE = 0, IS_SERVED = 7, WAITS = 0xa, VISITS = 0xb };
    enum Step : uint32_t { LOOKS, GOES, STANDS, TAKES, IS_CALLED };
    enum : uint32_t { OPEN = 2, HAS_NEEDS = 1 << 2, IS_CLOSED = 1 << 4, TAKES_IT = 0xaa };
    const auto goes_on = [self](uint32_t how) { tell(0x7cd220, self, how, 0u); };
    const auto is_at = [self](uint32_t step) { return in(self, STATE) == VISITS && in(self, STEP) == step; };
    const auto spot = [self](void *stall) { return ask<uint8_t *>(stall, 0x68, in(self, WHICH)); };
    struct Place { uint32_t x, y, z; };
    void *const handle = self + STALL_REF;
    uint8_t *const stall = part_of(handle, STALL);
    const bool is_shop = part_of(handle, SELLS) != nullptr, gives = part_of(handle, GIVES) != nullptr, sells = is_shop || gives;
    const bool can = stall && in(stall, 0x70) == OPEN && !(in(stall, 0xe4) & HAS_NEEDS && !sells) && !(in(stall, 0xe4) & IS_CLOSED);
    if (!can) goes_on(NOWHERE);
    if (is_at(LOOKS)) {
        const bool is_big = part_in(self, IS_BIG) != nullptr;
        const Place place = in<Place>(self, PLACE);
        in(self, WHICH) = tell(0x4bf1f0, stall, &place, (uint32_t)is_big);
        void *const at_it = in<int32_t>(self, WHICH) >= 0 ? spot(stall) : nullptr;
        if (at_it) {
            tell(0x7c9e60, self, tell(0x726930, at_it, &place));
            in(self, STEP) = GOES;
            of(0x7c3100, self);
        } else {
            goes_on(NOWHERE);
        }
    }
    if (is_at(GOES) || is_at(IS_CALLED)) {
        of(0x7c3100, self);
        enum : uint32_t { CANNOT = 1, IS_THERE = 2 };
        const uint32_t how = tell(0x7c4970, self, passed);
        if (how == CANNOT) goes_on(NOWHERE);
        else if (how == IS_THERE) {
            const Place place = in<Place>(self, PLACE);
            uint8_t *const here = tell<uint8_t *>(0x71b370, called<void *>(0x40a010), &place, 0u);
            if (spot(stall) != here || !here) goes_on(NOWHERE);
            else if (in(self, STEP) == IS_CALLED || ask<uint8_t>(self, 0x114, stall, in(self, WHICH))) {
                if (!of(0x436660, stall)) goes_on(WAITS);
                else {
                    self[HAS_BOUGHT] = is_at(IS_CALLED);
                    goes_on(IS_SERVED);
                }
            } else if (!is_at(STANDS)) goes_on(NOWHERE);
        }
    }
    if (is_at(STANDS)) {
        if (self[IS_WAITING]) goes_on(NOWHERE);
        else {
            in(self, STEP) = TAKES;
            in(self, ANIMATION) = TAKES_IT;
            in(self, SINCE) = 0;
        }
    }
    if (is_at(TAKES)) {
        in(self, ANIMATION) = TAKES_IT;
        if (in<float>(self, SINCE) > at<const float[]>(LENGTHS)[TAKES_IT]) goes_on(NOWHERE);
    }
    if (in(self, STATE) == NOWHERE) {
        in(self, 0x1a4) = 0;
        ask(self, 0x13c);
        in(self, ANIMATION) = in(self, 0x318);
        in(self, SINCE) = 0;
        if (in(self, WALKS + 4)) tell(0x7dc790, self + WALKS, 0u);
    }
}

// ---- 0x659770 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall corners_made(uint8_t *self, uint8_t *maker) {   // of the screen, at the bottom: not shown yet
    g_repeats_zzzzi++;
    enum : uint32_t { FRAME = 0x24, RIGHT = 0x28, LEFT = 0x2c, HEARS = 0x34, SCREEN_WINDOW = 0x12f83f0, SCOPE = 0x12f808c, THE_ONE = 0x12f8084, KIND = 0x1305d04, SIDE = 7, ITS_SIZE = 0x7c };
    in(self, 0) = 0xf2694c;
    tell(0x6af6c0, self + 4, self);
    in(self, 0) = 0xf4d0f0;
    in(self, 4) = 0xf4d0c4;
    for (uint32_t i = 0; i < 4; i++) in(self, FRAME + i * 4) = 0;
    tell(0x6af710, self + HEARS, at(SCREEN_WINDOW), self + 4);
    ::made_known(maker, SCOPE, KIND, 4);
    at<void *>(THE_ONE) = self;
    void *const frame = memory(0x158);
    in<void *>(self, FRAME) = frame ? tell<void *>(0x655500, frame, 0u, 0u) : nullptr;
    const auto corner = [](const char *called_so, uint32_t make) -> void * {
        void *const room = memory(0x100);
        if (!room) return nullptr;
        const Text name(wide_text(called_so));
        Text whole;
        return tell<void *>(make, room, 0u, tell<void *>(0x4b7940, &whole, &name, at(SCOPE)));
    };
    in<void *>(self, RIGHT) = corner("MainBottomRight", 0x654fc0);
    in<void *>(self, LEFT) = corner("MainBottomLeft", 0x654d60);
    static const uint32_t CORNERS[] = {RIGHT, LEFT}, BUTTONS[] = {0xe4, 0xec, 0xf0, 0xf4};
    for (const uint32_t one : CORNERS) {
        const uint32_t screen = at(SCREEN_WINDOW);
        tell(0x6b1640, in<void *>(self, one), (uint32_t)SIDE, screen, screen + ITS_SIZE);
    }
    for (const uint32_t one : CORNERS) {
        for (const uint32_t button : BUTTONS) of(0x6b0990, in<void *>(in<void *>(self, one), button));
        of(0x6b0990, in<void *>(self, one));
    }
    return self;
}

// ---- 0x55a280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_taken_over(uint8_t *self, uint8_t *from) {   // all that another had; that is left with nothing
    g_repeats_zzzzi++;
    enum : uint32_t { ITS_SHAPE = 0x9c, IS_SHOWN = 0xd4, RIDERS_FROM = 0x38, RIDERS = 0x48, THING = 0x50, IS_ON = 0x90 };
    static const uint32_t KEPT[] = {0x64, 0x68, 0x70, 0x74, 0x88, 0x80}, NONE_LEFT[] = {0x70, 0x74, 0x88, 0x80};
    tell(LISTENS_FIRST, self, from);
    kept_anew(from, NOTHING_LISTENS, nullptr, LISTENS_FIRST);
    tell(0x4e6410, self + ITS_SHAPE, from + ITS_SHAPE);
    kept_anew(from + ITS_SHAPE, 0xf35618, nullptr, 0x4e6410);
    self[IS_SHOWN] = from[IS_SHOWN];
    while (Node *const rider = in<Node *>(from, RIDERS_FROM)) {
        if (!rider->next) break;
        unlink(rider);
        Node *const head = in<Node *>(self, RIDERS);
        rider->next = head->next;
        head->next->prev = rider;
        rider->prev = head;
        head->next = rider;
    }
    refers_as(self + THING, from + THING);
    reference(from, THING).let_go();
    for (const uint32_t one : KEPT) in(self, one) = in(from, one);
    self[IS_ON] = from[IS_ON];
    for (const uint32_t one : NONE_LEFT) in(from, one) = ~0u;
    from[IS_ON] = 0;
}

// ---- 0x77f760 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall group_ended(uint8_t *self) {
    g_repeats_zzzzi++;
    enum : uint32_t { LINK = 0x15c, LEADER = 0x144, KIND = 0x44, VIPS = 0xa, NAMES = 0x13c, MEMBERS = 0x60, SIZE = 0x14 };
    static const uint32_t TABLES[][2] = {{0, 0xf6d7c0}, {4, 0xf6d7bc}, {0x40, 0xf6d740}};
    static const uint32_t BEFORE[] = {0x1e0, 0x1c4, 0x1a4, 0x16c, LEADER}, AFTER[] = {0x128, 0x114, 0x100, 0x98, 0x84, 0x68};
    tables_set(self, TABLES);
    left(self, LINK);
    deleted(in<void *>(in<void *>(self, LEADER + 4), 0xc));
    if (self[0x2c] & 1 && in(self, KIND) == VIPS) of(0x742710, of<void *>(0x772c00, self));
    of(0x7a37c0, self + 0x1f4);
    for (const uint32_t one : BEFORE) reference_gone(self, one);
    if (in(self, NAMES)) {
        freed(in<void *>(self, NAMES));
        in(self, NAMES) = 0;
    }
    for (const uint32_t one : AFTER) reference_gone(self, one);
    if (uint32_t *const members = in<uint32_t *>(self, MEMBERS)) {
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(members, SIZE, members[-1], 0x40f730);
        freed(members - 1);
        in(self, MEMBERS) = 0;
    }
    reference_gone(self, 0x4c);
    of(0x800940, self);
}

// ---- 0x97a000 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall parts_drawn(uint8_t *self, uint8_t *const *all, int32_t many) {
    g_repeats_zzzzi++;
    enum : uint32_t { FRAME = 0x14002e8, LIMIT = 0xc, LOOK = 0x18, POINTS = 0x3c, CORNERS = 0x40 };
    struct Look {
        uint32_t is[5], texture;
        uint8_t is_near, is_lit, unused[2];
        uint32_t tint, sides;
        bool operator==(const Look &other) const {
            for (uint32_t k = 0; k < 5; k++)
                if (is[k] != other.is[k]) return false;
            return texture == other.texture && is_near == other.is_near && is_lit == other.is_lit && tint == other.tint && sides == other.sides;
        }
        void none() {
            for (uint32_t &one : is) one = 0;
            texture = ~0u;
            is_near = 1, is_lit = 0;
            tint = 0, sides = 3;
        }
    };
    static_assert(sizeof(Look) == 0x24);
    const Timed timed(0x133fa70);
    in(self, 0x10) = at(FRAME);
    not_moved();
    Look &shown = in<Look>(self, LOOK), look;
    shown.none();
    look.none();
    int32_t &points = in<int32_t>(self, POINTS), &corners = in<int32_t>(self, CORNERS);
    points = corners = 0;
    Meshes meshes = {self - 4, all, 0, 0};
    const auto draws = [&](uint8_t *const *from, int32_t count) { tell(shown.is_near ? 0x979880 : 0x9797c0, self - 4, from, count); };
    for (; meshes.i < many; meshes.i++) {
        uint8_t *const one = all[meshes.i];
        const auto mesh = [one](uint32_t which) { return in(in<void *>(one, 0x6c), which); };
        look.is[0] = mesh(4), look.is[1] = mesh(8);
        for (uint32_t k = 0; k < 3; k++) look.is[2 + k] = in(one, 0x78 + k * 4);
        look.texture = in(one, 0x84);
        look.is_near = (int32_t)mesh(0x1c) <= in<int32_t>(self, LIMIT);
        look.is_lit = one[0x89];
        look.tint = in(one, 0x90), look.sides = mesh(0x14);
        const int32_t its_points = (int32_t)mesh(0x18), its_corners = (int32_t)mesh(0x1c);
        if (its_points + points <= MOST_POINTS && its_corners + corners <= MOST_CORNERS && look == shown) {
            points += its_points, corners += its_corners;
            continue;
        }
        meshes.drawn(draws);
        tell(0x979d00, self - 4, &shown, &look);
        shown = look;
        points = its_points, corners = its_corners;
    }
    meshes.drawn(draws);
    view_as_before(1);
}

// ---- 0x975190 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall parts_and_boards_drawn(uint8_t *self, uint8_t *const *all, int32_t many) {   // (boards are flat, and turned to who looks)
    g_repeats_zzzzi++;
    enum : uint32_t { FRAME = 0x14002e8, LIMIT = 0xc, LOOK = 0x54, POINTS = 0x78, CORNERS = 0x7c };
    enum Kind : uint32_t { BOARD = 3, PART = 6 };
    struct Look {
        uint32_t is[5], texture;
        uint8_t is_near, is_board, is_lit, unused;
        uint32_t tint, sides;
        bool operator==(const Look &other) const {
            for (uint32_t k = 0; k < 5; k++)
                if (is[k] != other.is[k]) return false;
            return texture == other.texture && is_board == other.is_board && is_near == other.is_near && is_lit == other.is_lit && tint == other.tint && sides == other.sides;
        }
        void none() {
            for (uint32_t &one : is) one = 0;
            texture = ~0u;
            is_near = is_board = 1, is_lit = 0;
            tint = 0, sides = 3;
        }
    };
    static_assert(sizeof(Look) == 0x24);
    const Timed timed(0x133d140);
    in(self, 0x4c) = at(FRAME);
    not_moved();
    Look &shown = in<Look>(self, LOOK), look;
    shown.none();
    look.none();
    int32_t &points = in<int32_t>(self, POINTS), &corners = in<int32_t>(self, CORNERS), its_points = 0, its_corners = 0;
    points = corners = 0;
    Meshes meshes = {self - 4, all, 0, 0};
    const auto draws = [&](uint8_t *const *from, int32_t count) { tell(shown.is_board ? 0x9742b0 : shown.is_near ? 0x9749c0 : 0x974900, self - 4, from, count); };
    for (; meshes.i < many; meshes.i++) {
        uint8_t *const one = all[meshes.i];
        const uint32_t kind = in(one, 4);
        if (kind == PART) {
            const auto mesh = [one](uint32_t which) { return in(in<void *>(one, 0x6c), which); };
            look.is[0] = mesh(4), look.is[1] = mesh(8);
            look.is_board = 0;
            look.is_near = (int32_t)mesh(0x1c) <= in<int32_t>(self, LIMIT);
            look.is_lit = one[0x89];
            look.tint = in(one, 0x90), look.sides = mesh(0x14);
            its_points = (int32_t)mesh(0x18), its_corners = (int32_t)mesh(0x1c);
        } else if (kind == BOARD) {
            look.is[0] = in(one, 0x70), look.is[1] = in(one, 0x74);
            look.is_board = look.is_near = 1;
            look.is_lit = 0;
            look.tint = 0, look.sides = 3;
            its_points = 4, its_corners = 6;
        }
        if (kind == PART || kind == BOARD) {
            for (uint32_t k = 0; k < 3; k++) look.is[2 + k] = in(one, 0x78 + k * 4);
            look.texture = in(one, 0x84);
        }
        if (its_points + points <= MOST_POINTS && its_corners + corners <= MOST_CORNERS && look == shown) {
            points += its_points, corners += its_corners;
            continue;
        }
        meshes.drawn(draws);
        tell(0x974e60, self - 4, &shown, &look);
        shown = look;
        points = its_points, corners = its_corners;
    }
    meshes.drawn(draws);
    view_as_before(1);
}

// ---- 0x978510 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall glows_drawn(uint8_t *self, uint8_t *const *all, int32_t many) {   // one after the other, the light changed when the next has another
    g_repeats_zzzzi++;
    enum : uint32_t { SETTINGS = 0x12f018c, CARD = 0x24, HAS_BIAS = 2, FRAME = 0x14002e8, SET_STATE = 0xa4, BIAS = 5 };
    enum Kind : uint32_t { STILL = 0, MOVING = 1 };
    struct Light { uint32_t which; int32_t from; uint32_t to; uint8_t how, is_moving, unused[2]; };
    const auto biased = [](uint32_t how) {
        if (in<uint8_t *>(at<void *>(SETTINGS), CARD)[HAS_BIAS]) ask(at<void *>(SCREEN), SET_STATE, (uint32_t)BIAS, how);
    };
    biased(2);
    in(self, 0xc) = at(FRAME);
    not_moved();
    Light &lit = in<Light>(self, 0x10);
    lit.which = 0, lit.from = -1, lit.to = 0;
    lit.how = lit.is_moving = 0;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const one = all[i];
        void *const mesh = in<void *>(one, 0x20);
        const uint32_t kind = in(one, 0x1c);
        const Light its = {in(mesh, 0), in<int32_t>(mesh, 4), in(mesh, 8), in<uint8_t>(mesh, 0xc), kind == MOVING, {}};
        if (its.which != lit.which || its.from != lit.from || its.to != lit.to || its.how != lit.how || its.is_moving != lit.is_moving) {
            tell(0x978370, self - 4, &lit, &its);
            lit = its;
        }
        if (kind == STILL) of(0x96c930, mesh);
        else if (kind == MOVING) of(0x96d180, mesh);
    }
    at(FRAME) = in(self, 0xc);
    enum : uint32_t { VIEW = 0x1400240, CAMERA = 0x1400160, IS_OLD = 0x1400304 };
    at<uint8_t>(IS_OLD) |= 3;
    void *const device = at<void *>(SCREEN);
    of(0xcd75c0, &at(CAMERA));
    placed_as(device, OF_VIEW, &at(VIEW));
    biased(3);
}

// ---- 0x7ded70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall may_sit_in(uint8_t *self, int32_t car, uint8_t is_choosy) {   // a car of the train: the same as last time, or where the guest is let in
    g_repeats_zzzzi++;
    enum : uint32_t { SEAT_REF = 0x2bc, HOW_MANY_CARS = 0x138, RIDDEN = 0x270, WANTED = 0x2b4, LAST = 0x2b8 };
    struct Ridden { uint32_t unknown; void *handle; uint32_t unknown08[4]; int32_t car; };
    static_assert(sizeof(Ridden) == 0x1c);
    if (!other<SEAT>(self, SEAT_REF)) return true;
    void *const ride = of<void *>(0x4d18c0, other<SEAT>(self, SEAT_REF));
    uint8_t *const train = ride ? part_in(ride, TRAIN) : nullptr;
    if (!train) return true;
    const int32_t cars = ask<int32_t>(train, HOW_MANY_CARS);
    if (cars <= 1) return true;
    const auto can_be_sat_in = [train](int32_t which) { return of<uint8_t>(0x559bf0, tell<void *>(0x532e30, train, which)) != 0; };
    if (const int32_t many = in<int32_t>(self, RIDDEN + 4)) {
        const auto last = [&]() -> const Ridden & { return in<const Ridden *>(self, RIDDEN)[many - 1]; };
        const int32_t its = last().car;
        if (in<uint8_t *>(last().handle, 0xc) == train && its >= 0 && its < ask<int32_t>(train, HOW_MANY_CARS) && can_be_sat_in(its)) return car == last().car;
        tell(0x7dc790, self + RIDDEN, 0u);
    }
    const int32_t wanted = in<int32_t>(self, WANTED);
    if (wanted >= 0 && wanted < cars && can_be_sat_in(wanted)) return car == in<int32_t>(self, WANTED);
    if (!is_choosy) return true;
    if (car == in<int32_t>(self, LAST)) return false;
    return (Exact)chance() * (cars - 1) < 1;
}

// ---- 0x7158f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall next_way(uint8_t *self, uint8_t *tile) {   // straight on when it can, or else to a side, or back
    g_repeats_zzzzi++;
    enum : uint32_t { WAY = 0x228, AROUND = 0x64, IS_TAKEN = 0x8c, WAYS = 4 };
    static const uint8_t OTHERS[WAYS][3] = {{2, 3, 1}, {3, 2, 0}, {1, 0, 3}, {0, 1, 2}};
    if (!tile) return nullptr;
    const uint32_t way = in(self, WAY);
    const auto beyond = [tile](uint32_t place) -> uint8_t * {
        uint8_t *const one = in<uint8_t *>(tile, AROUND + place * 4);
        return one && !one[IS_TAKEN] ? one : nullptr;
    };
    uint8_t *found = nullptr;
    const uint8_t ahead = (uint8_t)way ^ 1;
    if (ahead <= WAYS) found = beyond(ahead);
    if (!found && way < WAYS)
        for (const uint32_t one : OTHERS[way]) {
            found = beyond(one ^ 1);
            if (found) {
                in(self, WAY) = one;
                break;
            }
        }
    if (!found) return nullptr;
    uint32_t reference[5];
    in_place::reference_to(reference, found);
    if (void *const its = in<void *>((void *)(uintptr_t)reference[1], 0xc)) ask(its, 4);
    of(0x40f730, reference);
    return found;
}

// ---- 0x51de90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall track_shown_as(uint8_t *self, int32_t how) {   // whole, or for the cars that are on it
    g_repeats_zzzzi++;
    enum : uint32_t { HOW = 0x38c, CHANGED = 0x39c, ALL_OF_IT = 0x40, MANY = 0x7b4, CARS = 0x7d8, SOUNDS = 0x42c, OWN_SOUND = 0x10ee438, PLACE = 0x160, KIND = 0x414, SOUND = 0x398, STOPS = 0x7d0, WAITS = 0x7d4 };
    enum : int32_t { WHOLE = 1, WITH_CARS = 5 };
    if (how == in<int32_t>(self, HOW)) return;
    in(self, HOW) = how;
    in(self, CHANGED) |= ALL_OF_IT;
    const auto sounded = [self](uint32_t which) {
        const auto sounds = [self] { return in<void *>(self, SOUNDS); };
        if (!sounds()) return;
        const auto starts = [&](int32_t sound) {
            tell(0x869890, sounds(), sound, 1u);
            tell(0x860530, sounds(), self + PLACE);
        };
        if (at<int32_t>(OWN_SOUND) >= 0) {
            starts(at<int32_t>(OWN_SOUND));
            return;
        }
        const int32_t next = in<int32_t>(in<void *>(self, KIND), which), now = in<int32_t>(self, SOUND);
        if (next >= 0) {
            if (now >= 0) tell(0x869950, sounds(), now, next);
            else starts(next);
        } else {
            if (now < 0 || in(self, STOPS) || in(self, WAITS)) return;
            tell(0x865610, sounds(), now);
        }
        in(self, SOUND) = next;
    };
    if (how == WHOLE) sounded(0x88);
    if (how != WITH_CARS) return;
    struct { void **all; int32_t many; } cars;
    cars.many = in<int32_t>(self, MANY);
    cars.all = (void **)room_for_many(cars.many * 4);
    void **const all = cars.all;
    in(self, CARS) = tell(0x51bbb0, self, &cars);
    sounded(0x98);
    for (int32_t i = 0; i < in<int32_t>(self, CARS); i++) {
        tell(0x7d6560, of<void *>(0x4d1840, all[i]), 0u, 1u);
        in(of<void *>(0x4d1840, all[i]), 0xbc) = 0;
    }
    if (all) freed(all);
}

// ---- 0x7eb930 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall loan_asked_for(uint8_t *self) {   // (one of three)
    g_repeats_zzzzi++;
    enum : uint32_t { IS_ASKED = 0x45c, TAKEN = 0x414, BOX = 0x434, WINDOW = 0x404, NO_MORE = 0x1305290, ASKS = 0x1304ae8, HOW_IT_IS = 0x12f98f0 };
    static const int32_t LOANS[] = {5000, 10000, 20000};
    const auto text = [](uint32_t which) { return wide_or_none(at<const uint16_t *>(which)); };
    if (in(self, IS_ASKED)) return;
    if (in(self, TAKEN) >= 3) {
        const Block start = wide_text(""), title = wide_text("");
        box_asks(self + BOX, text(NO_MORE), title, nullptr, ONE_BUTTON, start);
        return;
    }
    Text says(text(ASKS)), amount;
    ((void(__fastcall *)(Text *, int32_t))0x6bef60)(&amount, LOANS[in(self, TAKEN)]);
    {
        const Text mark(wide_text("%AMOUNT%"));
        ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&says, &mark, &amount);
    }
    {
        const Text more(text(HOW_IT_IS));
        Text its;
        added(says.block, *joined("\n\n", &its.block, more.block));
    }
    const Block start = wide_text(""), title = wide_text("");
    box_asks(self + BOX, says.shared(), title, self + WINDOW, YES_OR_NO, start);
}

// ---- 0x9b1d50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall scenery_folder_chosen(uint8_t *self, Block given) {   // or one of a search's
    g_repeats_zzzzi++;
    enum : uint32_t { SHOWS = 0xe4, FOLDERS = 0xf4, LIST = 0x104, BUTTON = 0x108, CHOSEN = 0x110, HOW = 0x94, IS_PRESSED = 1 << 22 };
    const Text name(given);
    text_shared(in<Block>(self, CHOSEN), name.block);
    of(0x9ab8b0, self);
    if (is_named_so(name, 4, "_SE_")) {
        void *const folders = in<void *>(in<void *>(self, SHOWS), FOLDERS);
        if (void *const its = folders ? of<void *>(0x98a670, folders) : nullptr) {
            Text rest;
            const int32_t number = number_in(letters_of(*part_of_text(name.block, &rest.block, 4, -1)));
            tell(0x9af320, in<void *>(self, LIST), its, number);
        }
    } else {
        tell(0x9aec50, in<void *>(self, LIST), name.shared());
    }
    in(in<void *>(self, BUTTON), HOW) &= ~IS_PRESSED;
}

// ---- 0x492cd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall heights_found(int32_t x, int32_t z, float *lowest, float *highest) {   // between which there is room over a tile
    g_repeats_zzzzi++;
    enum : uint32_t { WATER = 0x133a270 };
    void *const water = one_of(WATER, 0x178, 0x947720);
    float top, unused;
    if (!tell<uint8_t>(0x93da00, water, x, z, &top, &unused)) {
        *lowest = 0;
        *highest = -1;
        return;
    }
    float one, other_one;
    heights_at(the_ground(), x, z, &one, &other_one);
    struct Heights {
        uint32_t unknown[0xd];
        float from, to;
        uint32_t unknown3c[0x81];
        Heights(float a, float b, float c) { tell(0x491d10, this, a, b, c); }
        Heights(const Heights &) = delete;
        ~Heights() { of(0x4882d0, this); }
    } heights(one, other_one, top);
    looked_for(x, z, &heights);
    *lowest = heights.from;
    *highest = heights.to;
}

// ---- 0xb98aa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __stdcall is_free(int32_t x, int32_t z, float lowest, float highest) {   // a tile between two heights: of what is built and of paths
    g_repeats_zzzzi++;
    const uint64_t in_the_way = kinds_in_the_way();
    Finder finder(lowest, highest);
    looked_for(x, z, &finder);
    return !(finder.found & in_the_way) && is_free_between(lowest, highest, x, z);
}

// ---- 0xb8f570 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shelters_put(uint8_t *self) {   // (each unseen, for what it keeps free)
    g_repeats_zzzzi++;
    enum : uint32_t { PLACES = 0x48, KIND = 0x74, MANY = 0x44, PUT = 0xd8, PLACE = 0x40, MADE_AS = 0x80 };
    struct Names { Block file, name; ~Names() { of(0x6615d0, this); } };
    struct Place { uint32_t x, z; };
    const auto many = [self] { return in<int32_t>(in<void *>(self, KIND), MANY); };
    of(0xb8df10, self);
    tell(0xb8cae0, self + PUT, many());
    for (int32_t i = 0; i < many(); i++) {
        const auto put = [self, i]() -> Reference & { return in<Reference *>(self, PUT)[i]; };
        void *made = memory(0x130);
        if (made) made = tell<void *>(0x84cae0, made, 0u, 0u, 0u);
        kept_anew<true>((uint8_t *)&put(), NOTHING_LISTENS, made, LISTENS_FIRST);
        {
            const Text name(wide_text("invisibleproxy")), file(wide_text("Enclosures\\Shelters\\Shelters"));
            uint8_t *const place = put().its<PLACED>() + PLACE;
            uint8_t *const designs = called<uint8_t *>(0x8839b0);
            uint32_t design;
            {
                const Names names = {file.shared(), name.shared()};
                design = tell(0xbe82b0, designs + 4, &names);
            }
            const Place &its = in<const Place *>(in<void *>(self, KIND), PLACES)[i];
            ask(place, MADE_AS, design, its.x, its.z, 0u, 0u, 0u, 1u);
        }
        tell(0x84b150, put().its<PLACED>() + PLACE, self);
    }
}

// ---- 0x7218e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall old_paths_read(uint8_t *self) {   // of a park of the earliest kind: where paths are, then what is on them
    g_repeats_zzzzi++;
    enum : uint32_t { KINDS = 0x13063d8, MAP = 0x54, READ = 0xc4, THING = 0xa8, KNOWN = 2 };
    if (!at<void *>(KINDS)) {
        void *const room = memory(0xc);
        at<void *>(KINDS) = room ? of<void *>(0x7321c0, room) : nullptr;
    }
    void *const all = at<void *>(KINDS);
    const auto kind_of = [all](const char *called_so) {
        const Text name(wide_text(called_so));
        return tell<void *>(0x730aa0, all, &name);
    };
    void *kinds[KNOWN];
    kinds[0] = kind_of("Asphalt");
    kinds[1] = kind_of("Crazy");
    const uint8_t *from = in<const uint8_t *>(self, READ);
    if (!from) return;
    const auto number = [&from] {
        const uint32_t its = *(const uint32_t *)from;
        from += 4;
        return its;
    };
    tell(0x72f1a0, self + MAP, (uint32_t)from[0], (uint32_t)from[1]);
    from += 2;
    for (int32_t left_yet = (int32_t)number(); left_yet > 0; left_yet--, from += 4) {
        if (from[2] >= KNOWN) continue;
        uint32_t reference[5];
        in_place::reference_to(reference, kinds[from[2]]);
        tell(0x720e10, self, (uint32_t)from[0], (uint32_t)from[1], reference, (uint32_t)from[3], 0u, 0u);
        reference_ended(reference);
    }
    for (int32_t left_yet = (int32_t)number(); left_yet > 0; left_yet--) {
        const uint8_t *const one = from;
        from += 5;
        const uint32_t angle = number(), low = number(), high = number();
        if (one[2] >= KNOWN) continue;
        uint32_t about[5], reference[5];
        about[0] = 0xf26ae0;
        about[4] = (uint32_t)(uintptr_t)about;
        uint8_t *const handle = ((uint8_t *(__stdcall *)(uint32_t, uint32_t))0x805650)(low, high);
        in<uint8_t *>(about, 4) = handle;
        Node *const link = (Node *)(about + 2), *const head = in<Node *>(handle, 0x20);
        link->next = head->next;
        head->next->prev = link;
        link->prev = head;
        head->next = link;
        in_place::reference_to(reference, kinds[one[2]]);
        uint8_t *const path = tell<uint8_t *>(0x71e430, self, (uint32_t)one[0], (uint32_t)one[1], reference, (uint32_t)one[3], (uint32_t)one[4], angle * 2, 0u);
        of(0x72caf0, path);
        refers_as(path + THING, (uint8_t *)about);
        reference_ended(reference);
        reference_ended(about);
    }
    freed(in<void *>(self, READ));
    in(self, READ) = 0;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xbe5b20[] = {0x6a, 0xff, 0x68, 0x4d, 0xe3, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::Opened", 0xbe5b20, first_0xbe5b20, (&opened), &g_repeats_zzzzi);
static const uint8_t first_0x9a50a0[] = {0x6a, 0xff, 0x68, 0x64, 0x07, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::FolderChosen", 0x9a50a0, first_0x9a50a0, (&folder_chosen), &g_repeats_zzzzi);
static const uint8_t first_0x5c3dc0[] = {0x6a, 0xff, 0x68, 0xc1, 0x4f, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::RidePieceEnded", 0x5c3dc0, first_0x5c3dc0, (&ride_piece_ended), &g_repeats_zzzzi);
static const uint8_t first_0x4e1680[] = {0x6a, 0xff, 0x68, 0xe8, 0x5b, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::TrainsShown", 0x4e1680, first_0x4e1680, (&trains_shown), &g_repeats_zzzzi);
static const uint8_t first_0x83b480[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x46, 0x03, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZI::ModelShown", 0x83b480, first_0x83b480, (&model_shown), &g_repeats_zzzzi);
static const uint8_t first_0xb9d510[] = {0x6a, 0xff, 0x68, 0x19, 0xa7, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::TilesLookedAt", 0xb9d510, first_0xb9d510, (&tiles_looked_at), &g_repeats_zzzzi);
static const uint8_t first_0x46b980[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x93, 0xc8, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZI::FilmsFound", 0x46b980, first_0x46b980, (&films_found), &g_repeats_zzzzi);
static const uint8_t first_0xab4b70[] = {0x6a, 0xff, 0x68, 0x1b, 0x80, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::PoolPiecePlaced", 0xab4b70, first_0xab4b70, (&pool_piece_placed), &g_repeats_zzzzi);
static const uint8_t first_0x53ba70[] = {0x6a, 0xff, 0x68, 0xa6, 0xbb, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::MusicListed", 0x53ba70, first_0x53ba70, (&music_listed), &g_repeats_zzzzi);
static const uint8_t first_0xa11f70[] = {0x6a, 0xff, 0x68, 0xf9, 0x9c, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::BallsMade", 0xa11f70, first_0xa11f70, (&balls_made), &g_repeats_zzzzi);
static const uint8_t first_0x649e90[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe0, 0x2c, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZI::PersonButtonPressed", 0x649e90, first_0x649e90, (&person_button_pressed), &g_repeats_zzzzi);
static const uint8_t first_0xcad190[] = {0x6a, 0xff, 0x68, 0x46, 0x58, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::TextFieldMade", 0xcad190, first_0xcad190, (&text_field_made), &g_repeats_zzzzi);
static const uint8_t first_0x77abe0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x9b, 0x19, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZI::GroupSeeksRide", 0x77abe0, first_0x77abe0, (&group_seeks_ride), &g_repeats_zzzzi);
static const uint8_t first_0x47a3a0[] = {0x6a, 0xff, 0x68, 0x43, 0xd9, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::KeysRead", 0x47a3a0, first_0x47a3a0, (&keys_read), &g_repeats_zzzzi);
static const uint8_t first_0x7de9c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZI::StallVisited", 0x7de9c0, first_0x7de9c0, (&stall_visited), &g_repeats_zzzzi);
static const uint8_t first_0x659770[] = {0x6a, 0xff, 0x68, 0xc1, 0x55, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::CornersMade", 0x659770, first_0x659770, (&corners_made), &g_repeats_zzzzi);
static const uint8_t first_0x55a280[] = {0x6a, 0xff, 0x68, 0xf0, 0xe6, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::CarTakenOver", 0x55a280, first_0x55a280, (&car_taken_over), &g_repeats_zzzzi);
static const uint8_t first_0x77f760[] = {0x6a, 0xff, 0x68, 0x51, 0x1e, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::GroupEnded", 0x77f760, first_0x77f760, (&group_ended), &g_repeats_zzzzi);
static const uint8_t first_0x97a000[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0xf6, 0x05, 0xc4, 0xfd, 0x33};
REWRITE("RepeatsZZZZI::PartsDrawn", 0x97a000, first_0x97a000, (&parts_drawn), &g_repeats_zzzzi);
static const uint8_t first_0x975190[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0xf6, 0x05, 0x94, 0xd4, 0x33};
REWRITE("RepeatsZZZZI::PartsAndBoardsDrawn", 0x975190, first_0x975190, (&parts_and_boards_drawn), &g_repeats_zzzzi);
static const uint8_t first_0x978510[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0xa1, 0x8c, 0x01, 0x2f, 0x01};
REWRITE("RepeatsZZZZI::GlowsDrawn", 0x978510, first_0x978510, (&glows_drawn), &g_repeats_zzzzi);
static const uint8_t first_0x7ded70[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0xd9, 0x8a, 0x83, 0xd4, 0x02, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZZI::MaySitIn", 0x7ded70, first_0x7ded70, (&may_sit_in), &g_repeats_zzzzi);
static const uint8_t first_0x7158f0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x54, 0x24, 0x04, 0x6a, 0xff, 0x68, 0xe8};
REWRITE("RepeatsZZZZI::NextWay", 0x7158f0, first_0x7158f0, (&next_way), &g_repeats_zzzzi);
static const uint8_t first_0x51de90[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x58, 0xa3, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZI::TrackShownAs", 0x51de90, first_0x51de90, (&track_shown_as), &g_repeats_zzzzi);
static const uint8_t first_0x7eb930[] = {0x6a, 0xff, 0x68, 0xa8, 0x9a, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::LoanAskedFor", 0x7eb930, first_0x7eb930, (&loan_asked_for), &g_repeats_zzzzi);
static const uint8_t first_0x9b1d50[] = {0x6a, 0xff, 0x68, 0xab, 0x21, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::SceneryFolderChosen", 0x9b1d50, first_0x9b1d50, (&scenery_folder_chosen), &g_repeats_zzzzi);
static const uint8_t first_0x492cd0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x0d, 0x70, 0xa2, 0x33, 0x01, 0x6a, 0xff};
REWRITE("RepeatsZZZZI::HeightsFound", 0x492cd0, first_0x492cd0, (&heights_found), &g_repeats_zzzzi);
static const uint8_t first_0xb98aa0[] = {0x6a, 0xff, 0x68, 0x57, 0xa5, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::IsFree", 0xb98aa0, first_0xb98aa0, (&is_free), &g_repeats_zzzzi);
static const uint8_t first_0xb8f570[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x51, 0x94, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZI::SheltersPut", 0xb8f570, first_0xb8f570, (&shelters_put), &g_repeats_zzzzi);
static const uint8_t first_0x7218e0[] = {0x6a, 0xff, 0x68, 0xd9, 0xbe, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZI::OldPathsRead", 0x7218e0, first_0x7218e0, (&old_paths_read), &g_repeats_zzzzi);
