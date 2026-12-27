// Larger ones again: grounds let go, triangles and lines given to the card, groups joined, a film's frame written, thunder, effects kept in a file, windows made and ended, keys chosen, particles ordered,
// persons made from what is saved, prizes, trails, wagers and sounds listed on the screen.
#include "card_buffers.h"
#include "drawn_together.h"
#include "exact_math.h"
#include "growing_text.h"
#include "made_and_ended.h"
#include "referred.h"
#include <float.h>
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzu;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class R = uint32_t, class... A> R com(void *object, uint32_t slot, A... a) { return ((R(__stdcall *)(void *, A...))in(*(void **)object, slot))(object, a...); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void freed_if(void *room) { if (room) freed(room); }
bool is_one(const Node *node) { return node && node->next; }   // (the last of a list is only its end)
template <class... A> void on_screen(int32_t row, int32_t column, const char *form, A... a) { ((void(__cdecl *)(int32_t, int32_t, const char *, ...))0x496c60)(row, column, form, a...); }
void *shape_of(uint32_t kind, void *corners, void *numbers, uint32_t many) {
    return ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(kind, corners, numbers, many, 0, 0, 0, 0, 0, 0);
}
void shape_dropped(void *shape) {
    if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
}
uint8_t *ground_ready() {   // the ground, made when first asked for
    enum : uint32_t { ITS = 0x1311650, SIZE = 0x98, WIDE = 90 };
    if (!at<void *>(ITS)) {
        if (void *const room = memory(SIZE)) tell(0x8d63a0, room, 0u, 0u, 0u);
        made_known(at<void *>(ITS));
        tell(0x8d41b0, at<void *>(ITS), (uint32_t)WIDE, (uint32_t)WIDE);
    }
    return at<uint8_t *>(ITS);
}
void reference_begun(uint32_t *reference, uint32_t *handle) {   // (to what a handle is for)
    reference[0] = 0xf26ae0;
    reference[4] = (uint32_t)(uintptr_t)reference;
    reference[1] = (uint32_t)(uintptr_t)handle;
    Node *const link = (Node *)(reference + 2), *const head = in<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
}

// ---- 0xbc31d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall model_rooms_ended(uint8_t *self) {   // all that it has in the pools
    g_repeats_zzzzzu++;
    struct Look { uint8_t unknown[0x1c]; void *room; };
    struct Level { uint16_t unknown, many; uint32_t unknown4[2]; Look *all; uint32_t unknown10; };
    struct Weights { uint8_t unknown[0xc]; void *all; uint32_t many; };
    struct Shaders { uint32_t many[4], unknown[3]; const uint16_t *all[4]; } *&shaders = in<Shaders *>(self, 0x34);
    static_assert(sizeof(Look) == 0x20 && sizeof(Level) == 0x14 && offsetof(Shaders, all) == 0x1c);
    enum : uint32_t { MANY = 4, FIRST = 5, LEVELS = 0x38, WEIGHTS = 0x3c, KEEPER = 0x13e6998, ROOM = 0x44, SECOND_ROOM = 0x48, GIVEN_BACK = 4 };
    of(0xbc30f0, self);
    for (uint32_t i = self[FIRST]; i < self[MANY]; i++) {
        Level &level = in<Level *>(self, LEVELS)[i];
        for (uint32_t k = 0; k < level.many; k++) {
            Look &look = level.all[k];
            of(0xbce060, look.room);
            look.room = nullptr;
        }
    }
    for (uint32_t i = 0; i < self[MANY]; i++)
        if (Weights *const its = in<Weights **>(self, WEIGHTS)[i]) {
            freed(its->all);
            its->all = nullptr;
            its->many = 0;
        }
    if (shaders) {
        void *const keeper = at<void *>(KEEPER);
        for (uint32_t kind = 0; kind < 4; kind++)
            for (uint32_t i = 0; i < shaders->many[kind]; i++) tell(0xc2fc30, keeper, (uint32_t)shaders->all[kind][i]);
        if (shaders) destroyed(shaders);
        shaders = nullptr;
    }
    static const uint8_t ROOMS[] = {ROOM, SECOND_ROOM};
    for (const uint32_t one : ROOMS)
        if (in(self, one)) {
            ask(called<void *>(0xbce1d0), GIVEN_BACK, in(self, one));
            in(self, one) = 0;
        }
}

// ---- 0x955750 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Batch {   // triangles that wait to be drawn together
    struct Corner { uint32_t place[3], unknownc, colour, u, v, u2, v2, unknown24[3]; } *corners;
    uint32_t unknown4;
    const uint16_t *numbers;
    uint32_t unknownc;
    int32_t kind;
    uint32_t unknown14[2];
    int32_t corners_many, numbers_many;
    uint32_t triangles;
    uint8_t is_set, unknown29[3];
    uint32_t colour;
};
void __fastcall batch_drawn(Batch *self) {
    g_repeats_zzzzzu++;
    enum : uint32_t { TWO_PICTURES = 0, ONE_PICTURE, FORM_TWO = 0x2201, FORM_ONE = 0x1201, PLAIN = 0xffffff, EVERY = 0x40000000, SHOWN = 0x44, LIST = 3 };
    static_assert(sizeof(Batch::Corner) == 0x30 && offsetof(Batch, colour) == 0x2c);
    if (self->corners_many <= 0 || self->numbers_many <= 0) return;
    if (!self->is_set) of(0x950830, self);
    void *const corners = card_vertices(self->corners_many, self->kind == TWO_PICTURES ? (uint32_t)FORM_TWO : self->kind == ONE_PICTURE ? (uint32_t)FORM_ONE : 0);
    if (uint32_t *to = card_opened<uint32_t>(corners, self->corners_many)) {
        const uint32_t colour = self->colour & PLAIN;
        if (self->kind == TWO_PICTURES || self->kind == ONE_PICTURE)
            for (int32_t i = 0; i < self->corners_many; i++) {
                const Batch::Corner &from = self->corners[i];
                for (const uint32_t one : from.place) *to++ = one;
                *to++ = from.colour | colour;
                *to++ = from.u, *to++ = from.v;
                if (self->kind == TWO_PICTURES) *to++ = from.u2, *to++ = from.v2;
            }
    }
    card_closed(corners);
    void *const numbers = card_numbers(self->numbers_many);
    if (uint16_t *const to = card_opened<uint16_t>(numbers, self->numbers_many)) memcpy(to, self->numbers, self->numbers_many * 2);
    card_closed(numbers);
    void *const shape = shape_of(LIST, corners, numbers, EVERY);
    ask(at<void *>(DEVICE), SHOWN, shape);
    tell(0xcd63a0, (void *)0x133a284, shape, 1u);
    shape_dropped(shape);
    card_dropped(corners);
    card_dropped(numbers);
    self->corners_many = self->numbers_many = 0;
    self->triangles = 0;
}

// ---- groups of squares that are joined ---------------------------------------------------------------------------------------------------------------------------------
struct Joint { uint8_t unknown[0x14]; uint32_t square; int32_t side; };   // where one goes on in another
struct Group {
    uint8_t unknown[0x28];
    void *heard, *hears;
    uint8_t is_listed, is_second;
    uint8_t unknown32[0xe];
    Joint *joints;
    void *others;
    int32_t joints_many;
};
static_assert(sizeof(Joint) == 0x1c && offsetof(Group, joints) == 0x40);
struct Groups {
    uint32_t unknown[2];
    Group **all;
    int32_t *order, many;

    // each of its joints is the other's from here on
    template <class F> void joined(Group *from, Group *to, F each) {
        struct Side { uint32_t unknown; Group *its; uint32_t unknown8; };
        struct Square { uint32_t unknown[2]; Side *sides; uint32_t unknownc; };
        for (int32_t i = 0; i < from->joints_many; i++) {
            Joint *const joint = from->joints + i;
            const uint32_t square = joint->square;
            (*called<Square **>(0x436030))[square].sides[joint->side].its = to;
            each(joint);
        }
    }
    void ended(int32_t which) {   // it is taken out of all the lists
        Group *const its = all[which];
        for (int32_t i = which; i < many - 1; i++) all[i] = all[i + 1];
        int32_t place = -1;
        for (int32_t i = 0; i < many; i++)
            if (order[i] == which) {
                place = i;
                break;
            }
        for (int32_t i = place; i < many - 1; i++) order[i] = order[i + 1];
        many--;
        for (int32_t i = 0; i < many; i++)
            if (order[i] > which) order[i]--;
        freed(its->joints);
        freed(its->others);
        const auto taken_out = [its](uint32_t list, uint32_t how_many) {
            uint8_t *const keeper = called<uint8_t *>(0x436030);
            int32_t &many = in<int32_t>(keeper, how_many);
            Group **const all = in<Group **>(keeper, list);
            for (int32_t i = 0; i < many; i++)
                if (all[i] == its) {
                    all[i] = all[many - 1];
                    many--;
                    return;
                }
        };
        if (its->is_listed) taken_out(0x5c, 0x64);
        else if (its->heard && its->hears) tell(0x80f610, its->heard, its->hears);
        if (its->is_second) taken_out(0x8c, 0x94);
        destroyed(its);
    }
};
int32_t smaller(int32_t a, int32_t b) { return a < b ? a : b; }
int32_t larger(int32_t a, int32_t b) { return a > b ? a : b; }

// ---- 0x812f50 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall groups_joined_at(Groups *self, int32_t one, int32_t other, uint32_t a, uint32_t b, uint32_t c) {   // the later goes into the earlier
    g_repeats_zzzzzu++;
    const int32_t kept = smaller(one, other), gone = larger(one, other);
    Group *const to = self->all[kept];
    self->joined(self->all[gone], to, [=](Joint *joint) { tell(0x811be0, to, joint, a, b, c); });
    self->ended(gone);
    return kept;
}

// ---- 0x812d40 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall groups_joined(Groups *self, int32_t one, int32_t other) {   // the same, each joint where it is found to belong
    g_repeats_zzzzzu++;
    const int32_t kept = smaller(one, other), gone = larger(one, other);
    Group *const to = self->all[kept];
    self->joined(self->all[gone], to, [to](Joint *joint) {
        uint32_t a, b, c;
        tell(0x80fcc0, to, joint, &a, &b, &c);
        tell(0x811be0, to, joint, a, b, c);
    });
    self->ended(gone);
    return kept;
}

// ---- 0x4698e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Picture { int32_t row; uint8_t *bits; };
bool __thiscall frame_written(uint8_t *self, const Picture *picture) {   // into a film: from the last row to the first, three bytes for each point
    g_repeats_zzzzzu++;
    enum : uint32_t { WIDE = 0xc, HIGH = 0x10, LENGTH = 0x18, WRITER = 0x50, STREAM = 0x54, NUMBER = 0x5c, RELEASED = 8, ROOM = 0x34, SIZE = 0x14, OPENED = 0x18, USED = 0x10, PUT = 0x38 };
    const uint32_t size = ((in(self, WIDE) + 1) * 3 & ~3u) * in(self, HIGH);
    void *sample = nullptr;
    if (com<int32_t>(in<void *>(self, WRITER), ROOM, size, &sample) < 0) return false;
    const auto dropped = [&sample](bool is_written) {
        com(sample, RELEASED);
        return is_written;
    };
    uint32_t room = 0;
    uint8_t *to = nullptr;
    if (com<int32_t>(sample, SIZE, &room) < 0 || room < size || com<int32_t>(sample, OPENED, &to) < 0) return dropped(false);
    for (int32_t z = 0; z < in<int32_t>(self, HIGH); z++) {
        const uint32_t *from = (const uint32_t *)(picture->bits + (in<int32_t>(self, HIGH) - z - 1) * picture->row);
        const int32_t wide = in<int32_t>(self, WIDE);
        int32_t x = 0;
        for (; x < wide - 3; x += 4, from += 4, to += 12) {   // (four at a time)
            uint32_t *const words = (uint32_t *)to;
            words[0] = (from[0] & 0xffffff) | from[1] << 24;
            words[1] = (from[1] >> 8 & 0xffff) | from[2] << 16;
            words[2] = (uint8_t)(from[2] >> 16) | from[3] << 8;
        }
        for (; x < wide; x++, from++, to += 3) to[0] = (uint8_t)*from, to[1] = (uint8_t)(*from >> 8), to[2] = (uint8_t)(*from >> 16);
        to = (uint8_t *)(((uintptr_t)to + 3) & ~(uintptr_t)3);
    }
    if (com<int32_t>(sample, USED, size) < 0) return dropped(false);
    const int64_t time = (int64_t)in<int32_t>(self, NUMBER) * in<int32_t>(self, LENGTH);
    return dropped(com<int32_t>(in<void *>(self, WRITER), PUT, in(self, STREAM), time, 1u, sample) >= 0);
}

// ---- 0xbeadd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall buffers_ended(uint8_t *self) {   // each out of its list first
    g_repeats_zzzzzu++;
    enum : uint32_t { LINK = 0x10, KINDS = 0x24, KINDS_MANY = 16, LIST_SIZE = 0x18 };
    in(self, 0) = 0xfa5778;
    const auto list_ended = [self](uint32_t offset) {
        for (Node *node = in<Node *>(self, offset), *next; is_one(node); node = next) {
            next = is_one(node->next) ? node->next : nullptr;
            uint8_t *const its = (uint8_t *)node->value;
            unlink((Node *)(its + LINK));
            deleted(its);
        }
    };
    static const uint16_t LISTS[] = {0x1bc, 0x1a4, 0x1d4};
    for (const uint32_t one : LISTS) list_ended(one);
    for (uint32_t i = 0; i < KINDS_MANY; i++) list_ended(KINDS + i * LIST_SIZE);
    of(0xbea1c0, self + 8);
}

// ---- 0xb10140 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall carcass_begun(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {
    g_repeats_zzzzzu++;
    enum : uint32_t { MAKER = 0x13ce6ec, KIND = 0x13ce708, AGE = 0xb0, HEIGHT = 0xb4, SAVED = 0x130ac18, NAMES = 0x1c, KEEPER = 0x13ceee8, HOW = 0xf };
    uint8_t *const its_maker = maker ? maker : at<uint8_t *>(MAKER);
    const Block name = wide_text("Carcass");
    tell(0xb0fd40, self, its_maker, a, b, (uint32_t)HOW, name);
    in(self, 0) = 0xf97e40, in(self, 4) = 0xf97e3c;
    in(self, AGE) = 0;
    in<float>(self, HEIGHT) = -100;
    uint8_t *const own = maker ? maker : at<uint8_t *>(MAKER);
    if (!own[4]) {   // (told once what it makes, and what of that is saved)
        uint32_t kind[5];
        tell(0xbecc10, own, tell(0xbeca40, kind, (uint32_t)KIND, 0u));
        tell(0xbec5e0, kind);
        if (uint8_t *const saved = part_in(own, SAVED)) {
            uint8_t *const field = (uint8_t *)memory(0x2c);
            if (field) {
                tell(0x8088c0, field, words(0xf97e38), words(0xf27b18), 4u, (uint32_t)AGE);
                in(field, 0) = 0xf27b04;
            }
            tell(0x8087e0, saved + NAMES, field);
        }
    }
    if (!maker) at<uint8_t *>(MAKER)[4] = 1;
    tell(0xb73cf0, at<void *>(KEEPER), self);
    return self;
}

// ---- 0x85c890 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl thunder_heard() {   // when there is a storm, half a second after the last at the soonest
    g_repeats_zzzzzu++;
    enum : uint32_t { IS_ON = 0x10f07a9, WORLD = 0x1106c48, WEATHER = 0x70, LAST = 0x1310ddc, BETWEEN = 500, NEAR_ONE = 0x1310e08, FAR_ONE = 0x1310dec, IS_MUTE = 0x12f0168, LOUD = 0x10edd40 };
    enum : uint32_t { ITS = 0xc, IS_BEGUN = 0x10, IS_SET, IS_WAITING, IS_KEPT, LOUDNESS = 0x14, KIND = 0x18, TIME = 0x30, NAME = 0x44, PLACE = 0x50, ITS_LOUDNESS = 0x58 };
    enum : uint32_t { STORMS = 1u << 4 | 0x7f << 6, WEATHERS = 20 };
    if (!at<uint8_t>(IS_ON) || !at(WORLD)) return;
    const uint32_t weather = in(called<void *>(0x440fd0), WEATHER);
    if (weather < WEATHERS && !(STORMS >> weather & 1)) return;
    if (called(0xddd307) - BETWEEN < at(LAST)) return;
    at(LAST) = called(0xddd307);
    const uint32_t design = at(called<int32_t>(0xddedd7) % 2 == 1 ? FAR_ONE : NEAR_ONE);
    uint8_t *const sound = (uint8_t *)made_new(0x64, 0x47cee0, 0u, 1u, design, 0u);
    sound[IS_KEPT] = 1;
    sound[IS_BEGUN] = 1;
    if (!in(sound, KIND)) sound[IS_WAITING] = 1;
    else if (!sound[IS_SET]) {
        uint8_t *const its = in<uint8_t *>(sound, ITS);
        tell(0xce4770, its, its + PLACE);
        sound[IS_SET] = 1;
        in(sound, TIME) = 0;
    }
    in<float>(sound, LOUDNESS) = 0.5f;
    const uint32_t kind = in(sound, KIND) * 4;
    in<float>(in<void *>(sound, ITS), ITS_LOUDNESS) = at(IS_MUTE + kind) ? 0 : kept((Exact)at<float>(LOUD + kind) * 0.5f);
    const Text name(wide_text("EarthThump"));
    text_shared(in<Block>(sound, NAME), name.block);
}

// ---- 0xc484a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shaders_kept(uint8_t *self) {   // all that were made, written for the next time
    g_repeats_zzzzzu++;
    struct Pair { const Block *names[2]; };
    struct List { uint32_t many, unknown[2]; void **all; };
    static_assert(sizeof(List) == 0x10);
    enum : uint32_t { FILES = 8, NAMES = 0xc, FILE_BEGINS = 0xc, MARK_OF_FILE = 0x434353, VERSION = 0x10000, MARK_OF_NAME = 0x4c434e49 };
    struct { uint32_t words[18]; } file;
    tell(0xca58b0, &file, ask(in<void *>(self, FILES), FILE_BEGINS), words(0xfb716c), 0u, 0u);
    const auto written = [&file](uint32_t word) { tell(0xca55f0, &file, word); };
    const auto text_written = [&](const Block *text) {
        written((*text)->length);
        tell(0xca6020, &file, text);
        tell(0xca5550, &file, 3u);
    };
    const auto list = [self](uint32_t which) -> const List & { return in<List>(self, NAMES + which * sizeof(List)); };
    written(MARK_OF_FILE);
    written(VERSION);
    for (uint32_t i = 0; i < 4; i++) written(list(i).many);
    for (uint32_t i = 1; i < list(0).many; i++) {   // (the first of each is none)
        const Block *const its = (const Block *)list(0).all[i];
        written(MARK_OF_NAME);
        text_written(its);
        text_written(its + 1);
    }
    static const uint32_t WRITERS[] = {0xc44660, 0xc46300, 0xc466a0};
    for (uint32_t kind = 1; kind < 4; kind++)
        for (uint32_t i = 1; i < list(kind).many; i++) tell(WRITERS[kind - 1], list(kind).all[i], &file);
    of(0xca6150, &file);
}

// ---- 0x8e5bb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ownership_asked(uint8_t *self, void *place) {   // whether the square there is the park's, and a window about it
    g_repeats_zzzzzu++;
    enum : uint32_t { SQUARES = 0x54, IS_FREE = 0x124, WHICH = 0x128, HEARS = 0x11c, SECOND_KIND = 0x4000000 };
    struct Square { uint8_t unknown[0x12]; uint8_t marks; uint8_t unknown13[5]; };
    struct Squares { uint32_t unknown; uint8_t wide, high; uint8_t unknown6[0x1e]; const Square *all; };
    uint8_t *const land = ground_ready();
    alignas(16) float where[4];
    where[3] = FLT_MAX;
    if (!tell<uint8_t>(0x8d6e90, land, place, where, 0u)) return;
    made_known(land);
    const Squares &squares = *in<const Squares *>(land, SQUARES);
    uint8_t x, z;
    tell(0x8bcc90, (void *)&squares, where[0], where[2], &x, &z);
    if (x >= squares.wide || z >= squares.high) return;
    self[IS_FREE] = !(squares.all[squares.wide * z + x].marks & 1u << (self[WHICH] & 31));
    void *const window = memory(0x268);
    if (!window) return;
    uint32_t none[5], keys[5];
    tell(0xbd1940, none, 0u, 0u, 0u, 0u);
    tell(0xbd1940, keys, (uint32_t)SECOND_KIND, 0u, 0u, 0u);
    tell(0x683060, window, 0u, 0u, self + HEARS, place, 1u, keys, none);
}

// ---- 0x6e8e70 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact __fastcall takings_of_all(uint8_t *self) {   // what each shop has taken is kept, those that are new added
    g_repeats_zzzzzu++;
    enum : uint32_t { WORLD = 0x12f4e4c, LIST = 0x64, SHOP = 0x13d0680, KEPT = 0x78, OBJECT = 0xc, TAKEN = 0x74 };
    struct Kept { uint32_t reference[5]; int32_t taken; };
    struct List { Kept *all; int32_t many; } &kept_ones = in<List>(self, KEPT);
    const Node *const first = in<const Node *>(at<void *>(WORLD), LIST);
    for (void *its = first->next ? first->value : nullptr; its; its = of<void *>(0x4bf970, its)) {
        uint8_t *const shop = part_in(its, SHOP);
        if (!shop) continue;
        int32_t i = 0;
        while (i < kept_ones.many && in<void *>((void *)(uintptr_t)kept_ones.all[i].reference[1], OBJECT) != shop) i++;
        if (i >= kept_ones.many) tell(0x6e88e0, &kept_ones, i + 1);
        uint8_t *const reference = (uint8_t *)kept_ones.all[i].reference;
        forget(reference);
        refer(reference, of<uint8_t *>(0x805700, shop));
        kept_ones.all[i].taken = in<int32_t>(shop, TAKEN);
    }
    int32_t all = 0;
    for (int32_t i = 0; i < kept_ones.many; i++) all += kept_ones.all[i].taken;
    return (Exact)all + 0.1f;
}

// ---- 0xc3c260 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall overlay_path(Block *to, const Block *name) {   // a whole path as it is, any other from the game's folder
    g_repeats_zzzzzu++;
    const auto letter = [name](uint32_t i) { return (*name)->bytes[i]; };
    const uint32_t length = (*name)->length;
    const bool is_on_drive = length > 3 && letter(1) == ':' && letter(2) != 0, is_shared = length > 2 && letter(0) == '\\' && letter(1) == '\\';
    if (is_on_drive || is_shared) return tell<Block *>(0x403e10, (void *)name, to, words(0xfb0da8));
    GrowingBytes its(*name);
    its.block->holders++;
    add_c_text(its, ".ovl");
    if (its.block->room <= its.block->length || its.block->bytes[its.block->length]) {
        tell(0xbd02b0, &its.block, its.block->length);
        its.block->bytes[its.block->length] = 0;
    }
    of(0xc03a90, to, its.block->bytes);
    return to;
}

// ---- 0x595dd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall row_added(uint8_t *self, uint32_t a, uint32_t b, int32_t before) {   // before one of those that are there, or at the end
    g_repeats_zzzzzu++;
    enum : uint32_t { ROWS = 0x208, ROWS_END = 0x218 };
    uint8_t *const row = (uint8_t *)made_new(0xa8, 0xa32d10, 0u, 0u, 0u);
    tell(0xa33350, row, self, a, b);
    Node *const node = (Node *)memory(sizeof(Node));
    if (node) node->value = made_new(0x1c, 0x5947f0);
    kept_anew((uint8_t *)node->value, 0xf3cfd8, row, 0x591cc0);
    Node *place = nullptr;
    if (before >= 0) {
        const Node *its = in<const Node *>(self, ROWS);
        for (; is_one(its) && before > 0; before--) its = its->next;
        if (is_one(its)) place = (Node *)its;
    }
    if (place) {
        node->prev = place->prev;
        place->prev->next = node;
        node->next = place;
        place->prev = node;
    } else {
        Node *const last = in<Node *>(self, ROWS_END);
        node->next = last->next;
        last->next->prev = node;
        node->prev = last;
        last->next = node;
    }
    of(0x5956c0, self);
    return row;
}

// ---- 0x45ec70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall adverts_begun(uint8_t *self, Block &name) {   // (what is said when it cannot is written nowhere)
    g_repeats_zzzzzu++;
    enum : uint32_t { NAME = 0x440, SETTINGS = 0x840, HAS_FAILED = 0x884, LIBRARY = 0x888, IS_OTHER_PLACE = 0x10edd38, ITS_PLACE = 0xf2a468, OWN_PLACE = 0x10ec860, BEGINS = 0x1106de4 };
    struct Settings { const char *name; uint32_t place, unknown[3]; } *&settings = in<Settings *>(self, SETTINGS);
    if (self[HAS_FAILED]) return;
    if (!in(self, LIBRARY)) {
        self[HAS_FAILED] = 1;
        return;
    }
    char *const its_name = (char *)self + NAME;
    strcpy(its_name, letters_of(name));
    Settings *const made = (Settings *)memory(sizeof(Settings));
    if (made) *made = {};
    settings = made;
    settings->name = its_name;
    settings->place = at(IS_OTHER_PLACE) ? ITS_PLACE : OWN_PLACE;
    for (uint32_t &one : settings->unknown) one = 0;
    if (((uint32_t(__cdecl *)(Settings *))at(BEGINS))(settings)) self[HAS_FAILED] = 1;
}

// ---- 0x9d5510 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shown_instead(uint8_t *self, void *what) {   // what was shown before is let go last
    g_repeats_zzzzzu++;
    enum : uint32_t { SHOWS = 0xcc, REFERENCE = 0x48 };
    void *const before = in<void *>(self, SHOWS);
    in<void *>(self, SHOWS) = what;
    if (what) of(0x9c60a0, what);
    uint32_t reference[5];
    reference_begun(reference, what ? of<uint32_t *>(0x805700, what) : called<uint32_t *>(0x805750));
    refers_as(self + REFERENCE, (uint8_t *)reference);
    of(0x40f730, reference);
    if (before) of(0x9c7310, before);
}

// ---- 0x6cc580 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall main_bar_ended(uint8_t *self) {
    g_repeats_zzzzzu++;
    static const uint16_t WINDOWS[] = {0x108, 0x10c, 0xf0, 0x110, 0xf4, 0xfc, 0xf8, 0x100, 0x104, 0x114, 0x118, 0x11c, 0x120};
    enum : uint32_t { HEARS = 0xd4, ONLY = 0x1305e3c, CHALLENGE = 0xec, STATE = 0x44, TIME = 0x78, IS_OFFERED = 1, LONGEST = 0x10ef3b4, GIVEN_UP = 6, KEEPER = 0x1305e20, WAIT = 0xd0 };
    in(self, 0) = 0xf631f8, in(self, 4) = 0xf631e0, in(self, HEARS) = 0xf631d8;
    at(ONLY) = 0;
    for (const uint32_t one : WINDOWS) deleted(in<void *>(self, one));
    if (void *const challenge = in<void *>(self, CHALLENGE))
        if (in(challenge, STATE) == IS_OFFERED) {
            if (in<int32_t>(challenge, TIME) < at<int32_t>(LONGEST)) of(0x6c3970, challenge);
            else {
                tell(0x6c3870, challenge, (uint32_t)GIVEN_UP);
                in<float>(at<void *>(KEEPER), WAIT) = 100;
            }
        }
    of(0xcd2b50, self + HEARS);
    of(0x6b0ea0, self);
}

// ---- 0xbb4460 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall number_named(const uint8_t *self, Block name) {   // (none: -1); the name is let go
    g_repeats_zzzzzu++;
    enum : uint32_t { MANY = 0x100, ALL = 0x104 };
    struct Named { const char *name; int32_t number; };
    Text its(name);
    for (int32_t i = 0; i < in<int32_t>((void *)self, MANY); i++) {
        const char *one = letters_of(its.block);
        const char *other = in<const Named *>((void *)self, ALL)[i].name;
        while (*one && *one == *other) one++, other++;
        if (*one == *other) return in<const Named *>((void *)self, ALL)[i].number;
    }
    return -1;
}

// ---- 0x8aee00 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall view_begun(uint8_t *self, uint8_t *maker, const uint32_t *place, uint32_t a, uint32_t b) {
    g_repeats_zzzzzu++;
    enum : uint32_t { HEARS = 4, SPEED = 0xc, PLACE = 0x10, SIZE = 0x50, WHAT = 0x58, EMPTY = 0xb0, MAKER = 0x1311224, KIND = 0x1400128, NAMED = 0x10ec9e4, SIZES = 0x1311228, SIZES_MANY = 0x131122c, SURFACES = 0x1339fb4 };
    struct Surface { uint32_t unknown[2]; const uint32_t *picture; uint32_t unknownc[4]; };
    struct Size { uint32_t wide, high; };
    static_assert(sizeof(Surface) == 0x1c);
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + HEARS, at(NAMED));
    in(self, 0) = 0xf7a274, in(self, HEARS) = 0xf7a26c;
    in(self, SPEED) = 0;
    memcpy(self + PLACE, place, 0x40);
    in(self, SIZE) = a, in(self, SIZE + 4) = b;
    in(self, EMPTY + 4) = in(self, EMPTY) = 0;
    ::made_known(maker, MAKER, KIND, HEARS);
    of(0x8aed60, self + WHAT);
    if (at<int32_t>(SIZES_MANY) > 0) return self;
    uint8_t *const surfaces = at<uint8_t *>(SURFACES);
    const int32_t &last = in<int32_t>(surfaces, 0x40);
    tell(0x8ae3e0, (void *)SIZES, last + 1);
    for (int32_t i = 0; i <= last; i++)
        if (const uint32_t *const picture = in<const Surface *>(surfaces, 0x38)[i].picture) at<Size *>(SIZES)[i] = {picture[12], picture[13]};
    return self;
}

// ---- 0x840f50 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall design_said(uint8_t *self) {   // on the screen
    g_repeats_zzzzzu++;
    enum : uint32_t { MANY = 0xd0, SHOWN = 0xe4, RIDE = 0xfc, NAME = 0xcc, ROW = 3, COLUMN = 1 };
    if (in<int32_t>(self, MANY) <= 0) return;
    uint8_t *const shown = part_of(self + SHOWN, DISPLAY), *const ride = part_of(self + RIDE, ATTRACTION);
    if (!shown || !ride) return;
    Text name;
    of(0xbdb590, &name.block, in(shown, NAME));
    on_screen(ROW, COLUMN, letters_of(name.block));
}

// ---- 0xbf8c50 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall triangle_outlined(void *card, const uint32_t *first, const uint32_t *second, const uint32_t *third, uint32_t colour) {
    g_repeats_zzzzzu++;
    enum : uint32_t { CORNERS = 6, FORM = 0x202, LINES = 1, EVERY = 0x40000000, LOOKS = 0xac, SHOWN = 0x44, PLAIN = 0x13d28a0, HOW = 0x13d0e34, ONE = 0x3f800000 };
    struct Corner { uint32_t x, y, z, w, colour; };
    void *const corners = card_vertices(CORNERS, FORM);
    Corner *const to = card_opened<Corner>(corners, CORNERS);
    const uint32_t *const ends[CORNERS] = {first, second, second, third, third, first};
    for (uint32_t i = 0; i < CORNERS; i++) to[i] = {ends[i][0], ends[i][1], 0, ONE, colour};
    card_closed(corners);
    void *const shape = shape_of(LINES, corners, nullptr, EVERY);
    ask(card, LOOKS, at(PLAIN), at(HOW));
    ask(card, SHOWN, shape);
    card_dropped(corners);
    shape_dropped(shape);
}

// ---- 0x5fb250 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall keys_heard(uint8_t *self, uint32_t) {   // the ones held are what a deed is done by from here on; no other deed has them
    g_repeats_zzzzzu++;
    enum : int32_t { FLAGS = -0x80, WINDOW = -0xd8 };
    enum : uint32_t { IS_WAITING = 8, KEYS = 0xc, SHOWS = 0x20, HELD = 0x24, IS_BUSY = 0x138, IS_SHOWN = 1 << 2, DEEDS = 0x1305d54, DEEDS_MANY = 0x1305d58, ITS_KEYS = 0x24 };
    enum : uint32_t { KIND = 0xf000000, KEYBOARD = 0x2000000, SAME_KEY = 0xff80ffff, CONTROL = 0x200001d, SHIFT = 0x200002a, SHIFT_RIGHT = 0x2000036, ALT = 0x2000038, CONTROL_RIGHT = 0x200006b, ALT_RIGHT = 0x2000076 };
    if (!(*(uint32_t *)(self + FLAGS) & IS_SHOWN)) return;
    if (!self[IS_WAITING]) {
        if (!in(self, IS_BUSY)) self[IS_WAITING] = 1;
        return;
    }
    uint32_t keys[4] = {}, many = 0, key;
    bool is_control = false, is_shift = false, is_alt = false, is_any = false;
    for (bool is_more = tell<uint8_t>(0xbd2260, self + HELD, &key); is_more; is_more = tell<uint8_t>(0xbd1bd0, self + HELD, &key)) {
        if ((key & KIND) != KEYBOARD) continue;
        switch (key & SAME_KEY) {
        case CONTROL:
        case CONTROL_RIGHT: is_control = true; break;
        case SHIFT:
        case SHIFT_RIGHT: is_shift = true; break;
        case ALT:
        case ALT_RIGHT: is_alt = true; break;
        default: keys[many++] = key & SAME_KEY, is_any = true;
        }
    }
    if (is_control) keys[many++] = CONTROL;
    if (is_shift) keys[many++] = SHIFT;
    if (is_alt) keys[many++] = ALT;
    uint32_t room[5];
    memcpy(self + KEYS, tell<const uint32_t *>(0xbd1940, room, keys[0], keys[1], keys[2], keys[3]), sizeof room);
    if (!is_any) return;
    for (int32_t i = 0; i < at<int32_t>(DEEDS_MANY); i++) {
        const auto deed = [i] { return at<uint8_t **>(DEEDS)[i]; };
        if (!tell<uint8_t>(0xbd19c0, deed() + ITS_KEYS, self + KEYS)) continue;
        uint8_t *const its = deed();
        tell(0x6b2fc0, its, tell(0xbd1940, room, 0u, 0u, 0u, 0u));
    }
    tell(0x6b2fc0, in<void *>(self, SHOWS), self + KEYS);
    of(0x6b0740, *(void **)(self + WINDOW));
}

// ---- 0xceb980 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Orders {   // of particles by their size, only as many as are needed
    struct One { const void *whose; uint32_t size, many, unknown; } *all;
    int32_t many;
};
Orders *__thiscall orders_made(Orders *self, const uint8_t *emitter) {
    g_repeats_zzzzzu++;
    enum : uint32_t { SMALLEST = 0x10f4688, LARGEST = 0x10f46ac, MANY = 0x141aaf0, IS_USED = 0x141ab00, LOW = 0x18, HIGH = 0x1c, SIZES = 4 };
    int32_t *const counts = (int32_t *)(uintptr_t)MANY;
    uint8_t *const is_used = (uint8_t *)(uintptr_t)IS_USED;
    self->many = 0;
    int32_t most = 0;
    for (uint32_t i = 0; i < SIZES; i++) {
        const int32_t smallest = at<int32_t>(SMALLEST + i * 4), largest = at<int32_t>(LARGEST + i * 4), low = in<int32_t>((void *)emitter, LOW), high = in<int32_t>((void *)emitter, HIGH);
        is_used[i] = 0;
        counts[i] = low > smallest ? 0 : smallest / low;
        const int32_t by_high = high > largest ? 0 : largest / high;
        if (by_high < counts[i]) counts[i] = by_high;
        if (counts[i] <= most) continue;
        is_used[i] = 1;
        most = counts[i];
        self->many++;
    }
    const uint32_t many = self->many;
    uint32_t *const room = (uint32_t *)room_for_many(many * sizeof(Orders::One) + 4);
    if (room) {
        *room = many;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, sizeof(Orders::One), many, 0xce9600, 0xce9610);
    }
    self->all = room ? (Orders::One *)(room + 1) : nullptr;
    uint32_t k = 0;
    for (uint32_t i = 0; i < SIZES; i++) {
        if (!is_used[i]) continue;
        Orders::One &its = self->all[k++];
        its.whose = emitter, its.size = i, its.many = counts[i];
    }
    return self;
}

// ---- 0x743a70 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct PersonSaved {
    Block name;
    uint32_t kind, look;
    struct { Block name; } clothes[5];
    uint32_t colours[5];
    uint32_t bits[6];
    uint32_t design;
};
static_assert(sizeof(PersonSaved) == 0x50);
uint8_t *__fastcall person_from(PersonSaved *self, uint32_t where, uint32_t how) {   // as saved: the name, what is worn and its colours
    g_repeats_zzzzzu++;
    enum : uint32_t { DRESSER = 0x13070cc, COLOURS = 0x90, BITS = 0xc0, IS_FROM_FILE = 0x544 };
    uint8_t *const person = ((uint8_t * (__fastcall *)(uint8_t, uint8_t, uint32_t, uint32_t))0x76d240)((uint8_t)self->kind, (uint8_t)self->look, where, how);
    if (!person) return nullptr;
    self->name->holders++;
    tell(0x7cd6e0, person, self->name);
    for (uint32_t i = 0; i < 5; i++) {
        const char *const worn = letters_of(self->clothes[i].name);
        if (!at<void *>(DRESSER)) made_new(0x6c, 0x7be2f0);
        if (const uint32_t its = tell(0x7bbde0, at<void *>(DRESSER), worn)) tell(0x7ca650, person, i, its);
        in(person, COLOURS + i * 4) = self->colours[i];
    }
    for (uint32_t i = 0; i < 6; i++) person[BITS + i] = (uint8_t)self->bits[i];
    tell(0x758bb0, person, self->design, 1u);
    person[IS_FROM_FILE] = 1;
    return person;
}

// ---- 0xa54e10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall prize_named(void *self, Block name) {   // read, and made what is given; the name is let go
    g_repeats_zzzzzu++;
    enum : uint32_t { OBJECT = 0xc, PRIZE = 0x134294c, WHAT = 0x40 };
    const Text its(name);
    void *object;
    {
        Text path;
        uint32_t reference[7];
        const Block *const from = ((const Block *(__fastcall *)(Block *, void *, Block))0xa52b40)(&path.block, self, its.shared());
        object = in<void *>(in<void *>(((void *(__fastcall *)(uint32_t *, const Block *))0x803d30)(reference, from), 4), OBJECT);
        of(0x40f730, reference);
    }
    if (!object) return nullptr;
    uint8_t *const prize = part_in(object, PRIZE);
    if (!prize) {
        ask(object, 0, 1u);
        return nullptr;
    }
    void *const room = memory(0x30);
    void *const given = room ? tell<void *>(0xa54c90, room, 0u, prize + WHAT, its.shared()) : nullptr;
    ask(prize, 0, 1u);
    return given;
}

// ---- 0xaa0040 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall layer_sold(uint8_t *self, int32_t which) {   // all that is of it goes, its price paid back, and what is around it is made again
    g_repeats_zzzzzu++;
    enum : uint32_t { THINGS = 0x10f266c, X = 0x128, Z = 0x12c, LAYER = 0x13c, HIGH = 0x124, LEVEL = 0x134, LOW = 0x138, LAYERS = 0x30, IS_CHANGED = 0x38 };
    struct Layer { uint32_t unknown; uint8_t is_empty; uint8_t unknown5[0x27]; };
    static_assert(sizeof(Layer) == 0x2c);
    int32_t left = 0xff, right = 0, first = 0xff, last = 0, top = -1000, bottom = 1000, price = 0;
    for (Node *node = at<Node *>(THINGS), *next; is_one(node); node = next) {
        next = is_one(node->next) ? node->next : nullptr;
        const auto its = [node](uint32_t what) { return in<int32_t>(node->value, what); };
        if (its(LAYER) != which) continue;
        left = smaller(left, its(X)), right = larger(right, its(X));
        first = smaller(first, its(Z)), last = larger(last, its(Z));
        top = larger(top, its(LEVEL) + its(HIGH) + 2);
        bottom = smaller(bottom, its(LEVEL) - its(LOW));
        price += tell<int32_t>(0xab1020, node->value, 1u);
        deleted(node->value);
    }
    tell(0x6bce00, the_park(), price, 0u, 0u, 0u);
    of(0x6c33c0, (void *)(uintptr_t)price);
    if (which >= 0) in<Layer *>(self, LAYERS)[which].is_empty = 1;
    self[IS_CHANGED] = 1;
    for (int32_t level = bottom; level <= top; level++)
        if (void *const its = tell<void *>(0xa9f090, self, level)) tell(0xabc2b0, its, left - 1, first - 1, right + 1, last + 1);
}

// ---- 0x97c2f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall trails_drawn(uint8_t *self) {   // each part as clear as it has become
    g_repeats_zzzzzu++;
    struct Part { uint8_t unknown[0x40]; float clear; void *mesh; uint32_t skin; uint32_t unknown4c; };
    struct Trail { int32_t left; uint32_t unknown4; uint32_t a, b; uint8_t unknown10[0x38]; Part *all; int32_t many; uint8_t unknown50[8]; };
    static_assert(sizeof(Part) == 0x50 && sizeof(Trail) == 0x58);
    enum : uint32_t { LIGHT = 0x1c, LOOK = 0x30, TRAILS = 0x4c, TRAILS_MANY = 0x50, WAITING = 0x44, PLACES = 0x78, LOOKS = 0xac, BEFORE = 0x1408b88, WHITE = 0xffffff };
    void *const look = of<void *>(0xcc1c60, in<void *>(self, LOOK));
    for (int32_t i = 0; i < in<int32_t>(self, TRAILS_MANY); i++) {
        Trail &trail = in<Trail *>(self, TRAILS)[i];
        if (trail.left <= 0 || trail.many <= 0) continue;
        tell(0x9f8b40, in<void *>(called<void *>(0x425920), PLACES), trail.a, trail.b);
        for (int32_t k = 0; k < trail.many; k++) {
            const uint32_t colour = (uint32_t)whole((Exact)trail.all[k].clear * 255) << 24 | WHITE, light = in(self, LIGHT), one = 1, other = 1, unused = 0;
            void *const card = at<void *>(DEVICE);
            uint32_t room[16];
            const uint32_t *const none = &unused;
            void *const how = tell<void *>(0x5bab50, room, &light, &one, &other, &colour, none, none, none, none, none, none, none, none, none, none, none, none);
            ask(card, LOOKS, look, how);
            of(0xcd6480, (void *)BEFORE);
            Part &part = trail.all[k];
            tell(0xceff50, part.mesh, &part, part.skin);
        }
        trail.many = 0;
    }
    in(self, WAITING) = 0;
}

// ---- 0x8a0710 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sounds_put_again(uint8_t *self) {   // each square's sounds taken out, then put in where they are now
    g_repeats_zzzzzu++;
    struct Sound { uint32_t unknown[4]; uint32_t name[3]; uint8_t unknown1c[0x110]; float distance; uint8_t unknown130[0x20]; };
    struct List { uint8_t unknown[0x14]; Sound *all; int32_t many; };
    struct Square { List *lists[4]; uint8_t unknown10[0x30]; };
    struct Grid { int32_t wide, high; Square *all; };
    static_assert(sizeof(Sound) == 0x150 && offsetof(Sound, distance) == 0x12c && sizeof(Square) == 0x40);
    enum : uint32_t { GRIDS = 0x390, GRIDS_MANY = 0x394, MANY = 0x3ac };
    const int32_t room = in<int32_t>(self, MANY);
    Sound *const all = (Sound *)room_for_many(room * sizeof(Sound));
    if (all)
        for (int32_t i = 0; i < room; i++) {
            memset(all[i].name, 0, sizeof all[i].name);
            all[i].distance = FLT_MAX;
        }
    int32_t many = 0;
    for (int32_t i = 0; i < in<int32_t>(self, GRIDS_MANY); i++) {
        const auto grid = [self, i] { return in<const Grid *const *>(self, GRIDS)[i]; };
        for (int32_t k = 0; k < grid()->wide * grid()->high; k++)
            for (uint32_t side = 0; side < 4; side++)
                if (const List *const list = grid()->all[k].lists[side])
                    for (int32_t n = 0; n < list->many; n++) tell(0x88d160, all + many++, list->all + n);
    }
    of(0x89f200, self);
    for (int32_t i = 0; i < many; i++) tell(0x89cc00, self, all + i);
    freed(all);
}

// ---- 0xb6fa30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_sold(uint8_t *self, uint8_t *animal) {   // paid for, shown where it was, and said
    g_repeats_zzzzzu++;
    enum : uint32_t { PLACE = 0x30, BOX = 0x6c, FOR_ANIMALS = 0x15 };
    const int32_t price = -of<int32_t>(0xb35560, animal);
    uint8_t *const park = the_park();
    tell(0x6bce00, park, price, (uint32_t)FOR_ANIMALS, 1u, of(0xb44ef0, animal));
    alignas(16) uint32_t place[4];
    memcpy(place, of<uint8_t *>(0xb448b0, animal) + PLACE, 12);
    of(0x6c34e0, (void *)(uintptr_t)price, place);
    tell(0xb6c610, self, animal);
    deleted(animal);
    of(0x6a65b0, in<void *>(self, BOX));
    box_says(in<void *>(self, BOX), "SellAnimalSoldMessage");
}

// ---- 0x6c85f0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall challenges_said(uint8_t *self) {   // on the screen
    g_repeats_zzzzzu++;
    enum : uint32_t { IS_SHOWN = 0x1305e1c, ALL = 0x1c, MANY = 5, WAIT = 0xd0, BOOSTS = 0xd8, COLUMN = 20 };
    if (!at<uint8_t>(IS_SHOWN)) return;
    on_screen(2, COLUMN, "Don't offer challenges timer: %.2f", (double)in<float>(self, WAIT));
    on_screen(3, COLUMN, "Challenge publicity boosts: %d", in(self, BOOSTS));
    int32_t row = 4;
    for (uint32_t i = 0; i < MANY; i++) {
        void *const its = in<void *>(self, ALL + i * 4);
        if (!its) continue;
        Text name;
        const char *const letters = letters_of(*tell<Block *>(0x6c4d80, its, &name.block));
        const double left = ((float(__fastcall *)(void *))0x6c3940)(in<void *>(self, ALL + i * 4));
        on_screen(row++, COLUMN, "Challenge %d: %s, %.2f", i, letters, left);
    }
}

// ---- 0x47c550 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sounds_said(uint32_t kind, int32_t *column, int32_t *row, int32_t *number) {   // those of a kind, on the screen
    g_repeats_zzzzzu++;
    enum : uint32_t { LISTS = 0x10edd60, LIST_SIZE = 0x18, IS_ON = 0x12f0168, ROWS = 40, FIRST_ROW = 2, COLUMN_SIZE = 40 };
    struct Sound { uint8_t unknown[0x10]; uint8_t is_begun, is_playing; uint8_t unknown12[2]; float loudness; uint8_t unknown18[0x2c]; Block name; };
    static_assert(offsetof(Sound, name) == 0x44);
    for (const Node *node = at<const Node *>(LISTS + kind * LIST_SIZE); is_one(node); node = node->next) {
        const Sound *const seen = (const Sound *)node->value;
        const char *const plays = seen->is_playing ? "PLY" : "STP", *const begun = seen->is_begun ? "PSY" : "PSN", *const is_on = at(IS_ON + kind * 4) ? "M" : "";
        const int32_t its_number = (*number)++, its_row = (*row)++;
        Sound *const its = (Sound *)node->value;
        const char *const name = letters_of(its->name);
        on_screen(its_row, *column, "Sound %d: %s [ %s (%.2f) %s %s ]", its_number, name, is_on, (double)its->loudness, begun, plays);
        if (*row >= ROWS) *row = FIRST_ROW, *column += COLUMN_SIZE;
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xbc31d0[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0xe8, 0x12, 0xff, 0xff, 0xff};
REWRITE("RepeatsZZZZZU::ModelRoomsEnded", 0xbc31d0, first_0xbc31d0, (&model_rooms_ended), &g_repeats_zzzzzu);
static const uint8_t first_0x955750[] = {0x51, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x1c, 0x85, 0xc0, 0x0f, 0x8e, 0xe4, 0x01, 0x00};
REWRITE("RepeatsZZZZZU::BatchDrawn", 0x955750, first_0x955750, (&batch_drawn), &g_repeats_zzzzzu);
static const uint8_t first_0x812f50[] = {0x83, 0xec, 0x0c, 0x8b, 0x44, 0x24, 0x10, 0x8b, 0x54, 0x24, 0x14, 0x3b, 0xc2, 0x89};
REWRITE("RepeatsZZZZZU::GroupsJoinedAt", 0x812f50, first_0x812f50, (&groups_joined_at), &g_repeats_zzzzzu);
static const uint8_t first_0x812d40[] = {0x83, 0xec, 0x18, 0x8b, 0x44, 0x24, 0x1c, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x4c, 0x24};
REWRITE("RepeatsZZZZZU::GroupsJoined", 0x812d40, first_0x812d40, (&groups_joined), &g_repeats_zzzzzu);
static const uint8_t first_0x4698e0[] = {0x83, 0xec, 0x24, 0x53, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x0c, 0x40, 0x8d, 0x1c};
REWRITE("RepeatsZZZZZU::FrameWritten", 0x4698e0, first_0x4698e0, (&frame_written), &g_repeats_zzzzzu);
static const uint8_t first_0xbeadd0[] = {0x6a, 0xff, 0x68, 0xdb, 0xe4, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::BuffersEnded", 0xbeadd0, first_0xbeadd0, (&buffers_ended), &g_repeats_zzzzzu);
static const uint8_t first_0xb10140[] = {0x6a, 0xff, 0x68, 0xd6, 0x06, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::CarcassBegun", 0xb10140, first_0xb10140, (&carcass_begun), &g_repeats_zzzzzu);
static const uint8_t first_0x85c890[] = {0x6a, 0xff, 0x68, 0x1e, 0x19, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::ThunderHeard", 0x85c890, first_0x85c890, (&thunder_heard), &g_repeats_zzzzzu);
static const uint8_t first_0xc484a0[] = {0x6a, 0xff, 0x68, 0x98, 0x18, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::ShadersKept", 0xc484a0, first_0xc484a0, (&shaders_kept), &g_repeats_zzzzzu);
static const uint8_t first_0x8e5bb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x46, 0x86, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZU::OwnershipAsked", 0x8e5bb0, first_0x8e5bb0, (&ownership_asked), &g_repeats_zzzzzu);
static const uint8_t first_0x6e8e70[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x0d, 0x4c, 0x4e, 0x2f, 0x01};
REWRITE("RepeatsZZZZZU::TakingsOfAll", 0x6e8e70, first_0x6e8e70, (&takings_of_all), &g_repeats_zzzzzu);
static const uint8_t first_0xc3c260[] = {0x6a, 0xff, 0x68, 0xa1, 0x11, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::OverlayPath", 0xc3c260, first_0xc3c260, (&overlay_path), &g_repeats_zzzzzu);
static const uint8_t first_0x595dd0[] = {0x6a, 0xff, 0x68, 0xc9, 0x1a, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::RowAdded", 0x595dd0, first_0x595dd0, (&row_added), &g_repeats_zzzzzu);
static const uint8_t first_0x45ec70[] = {0x81, 0xec, 0x04, 0x04, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x53, 0x8b, 0xd9};
REWRITE("RepeatsZZZZZU::AdvertsBegun", 0x45ec70, first_0x45ec70, (&adverts_begun), &g_repeats_zzzzzu);
static const uint8_t first_0x9d5510[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xa0, 0x4f, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::ShownInstead", 0x9d5510, first_0x9d5510, (&shown_instead), &g_repeats_zzzzzu);
static const uint8_t first_0x6cc580[] = {0x6a, 0xff, 0x68, 0xf1, 0x1c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::MainBarEnded", 0x6cc580, first_0x6cc580, (&main_bar_ended), &g_repeats_zzzzzu);
static const uint8_t first_0xbb4460[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x88, 0xc6, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::NumberNamed", 0xbb4460, first_0xbb4460, (&number_named), &g_repeats_zzzzzu);
static const uint8_t first_0x8aee00[] = {0x6a, 0xff, 0x68, 0xa6, 0x51, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::ViewBegun", 0x8aee00, first_0x8aee00, (&view_begun), &g_repeats_zzzzzu);
static const uint8_t first_0x840f50[] = {0x6a, 0xff, 0x68, 0xc8, 0x09, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::DesignSaid", 0x840f50, first_0x840f50, (&design_said), &g_repeats_zzzzzu);
static const uint8_t first_0xbf8c50[] = {0x53, 0x56, 0x57, 0x8b, 0xfa, 0x8b, 0xd9, 0x6a, 0x03, 0xba, 0x02, 0x02, 0x00, 0x00};
REWRITE("RepeatsZZZZZU::TriangleOutlined", 0xbf8c50, first_0xbf8c50, (&triangle_outlined), &g_repeats_zzzzzu);
static const uint8_t first_0x5fb250[] = {0x83, 0xec, 0x20, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x80, 0xc1, 0xe8, 0x02, 0xa8, 0x01};
REWRITE("RepeatsZZZZZU::KeysHeard", 0x5fb250, first_0x5fb250, (&keys_heard), &g_repeats_zzzzzu);
static const uint8_t first_0xceb980[] = {0x6a, 0xff, 0x68, 0x3b, 0x76, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::OrdersMade", 0xceb980, first_0xceb980, (&orders_made), &g_repeats_zzzzzu);
static const uint8_t first_0x743a70[] = {0x6a, 0xff, 0x68, 0x1b, 0xe2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::PersonFrom", 0x743a70, first_0x743a70, (&person_from), &g_repeats_zzzzzu);
static const uint8_t first_0xa54e10[] = {0x6a, 0xff, 0x68, 0x3b, 0x19, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZU::PrizeNamed", 0xa54e10, first_0xa54e10, (&prize_named), &g_repeats_zzzzzu);
static const uint8_t first_0xaa0040[] = {0x83, 0xec, 0x18, 0x53, 0x55, 0xb8, 0xff, 0x00, 0x00, 0x00, 0x56, 0x8b, 0x35, 0x6c};
REWRITE("RepeatsZZZZZU::LayerSold", 0xaa0040, first_0xaa0040, (&layer_sold), &g_repeats_zzzzzu);
static const uint8_t first_0x97c2f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x50, 0x53, 0x55, 0x8b, 0xd9, 0x8b};
REWRITE("RepeatsZZZZZU::TrailsDrawn", 0x97c2f0, first_0x97c2f0, (&trails_drawn), &g_repeats_zzzzzu);
static const uint8_t first_0x8a0710[] = {0x83, 0xec, 0x1c, 0x53, 0x8b, 0xd9, 0x56, 0x8b, 0xb3, 0xac, 0x03, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZZZU::SoundsPutAgain", 0x8a0710, first_0x8a0710, (&sounds_put_again), &g_repeats_zzzzzu);
static const uint8_t first_0xb6fa30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd9, 0x71, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZU::AnimalSold", 0xb6fa30, first_0xb6fa30, (&animal_sold), &g_repeats_zzzzzu);
static const uint8_t first_0x6c85f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xe8, 0x12, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZU::ChallengesSaid", 0x6c85f0, first_0x6c85f0, (&challenges_said), &g_repeats_zzzzzu);
static const uint8_t first_0x47c550[] = {0x83, 0xec, 0x20, 0x8d, 0x04, 0x49, 0x8d, 0x04, 0xc5, 0x60, 0xdd, 0x0e, 0x01, 0x89};
REWRITE("RepeatsZZZZZU::SoundsSaid", 0x47c550, first_0x47c550, (&sounds_said), &g_repeats_zzzzzu);
