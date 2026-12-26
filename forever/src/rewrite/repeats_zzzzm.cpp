// More of the same kind: windows and views made for what they are about, a world's things put together, texts replaced in, options of the
// command line read, how things of a design look told.
#include "drawn_alike.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzm;

enum : uint32_t { TREES = 0x130b5c8, SHADERS = 0x13d0e04, NO_REFERENCE = 0xf26ae0 };
constexpr float FAR_AWAY = 3.40282346638528859812e+38f;

template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
template <class T> void added_letters(Block &text, const T *from) {   // (as they are counted first)
    uint32_t many = 0;
    while (from[many]) many++;
    room_for(text, text->length + many + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = sizeof(T) == 1 ? (uint8_t)from[i] : (uint16_t)from[i];
    to[i] = 0;
    text->length += many;
}
Block bytes_text(const char *from) { return made_by(0xbcfb10, from); }
Block words_from(const char *letters) { return letters ? wide_text(letters) : no_wide_text(); }
uint32_t shader_named(const Text &name) { return tell(0xbdf160, at<void *>(SHADERS), &name); }
void emptied(void *library, uint32_t place) {   // it is not looked in any more
    Source none;
    void *const its = of<void *>(0xbd9ad0, &none);
    looks_in(library, place, its);
}
void refers_from_start(uint8_t *self, uint32_t offset, uint32_t table, void *object) {   // a reference that keeps what it is of
    in_place::reference_to((uint32_t *)(self + offset), object);
    in(self, offset) = table;
    in<void *>(self, offset + 0x14) = object;
    self[offset + 0x18] = 1;
}
struct Vector { float x, y, z; };

// ---- 0x98fa60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct ThingList { uint8_t **each; int32_t many; };
void __thiscall places_found(uint8_t *self, const ThingList *all) {   // where in a list each thing of a show is, and none of them kept after
    g_repeats_zzzzm++;
    enum : uint32_t { ROWS = 0x40, MANY = 0x44, NOWHERE = 0x3424e9d9, TABLE = 0xf2776c, KEEPS = 0x733a90 };
    struct Row { uint32_t unknown[2]; Reference thing; uint32_t place; };
    static_assert(sizeof(Row) == 0x28 && offsetof(Row, place) == 0x24);
    const auto rows = [self] { return in<Row *>(self, ROWS); };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    const auto forgets = [&rows](int32_t i) { kept_where(TABLE, nullptr, KEEPS, [&rows, i] { return &rows()[i].thing; }); };
    for (int32_t i = 0; i < many(); i++) rows()[i].place = NOWHERE;
    for (int32_t i = 0; i < many(); i++)
        for (int32_t k = 0; k < all->many; k++)
            if (rows()[i].thing.its<TREES>() == all->each[k]) {
                rows()[i].place = k;
                forgets(i);
            }
    for (int32_t i = 0; i < many(); i++) forgets(i);
}

// ---- 0x4a6d20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall skins_made(uint8_t *self) {   // one for each that the design has, named
    g_repeats_zzzzm++;
    enum : uint32_t { ARE_MADE = 0x1cc, DESIGN = 0xc8, SKINS = 0x1c4, MANY = 0x1c8, THEIR_MANY = 0x24, THEIRS = 0x28, TABLE = 0xf308c0, SKIN_SIZE = 0x1c };
    struct Skin { uint32_t which; const char *name; };
    if (self[ARE_MADE]) return;
    uint8_t *design = in<uint8_t *>(self, DESIGN);
    if (design && of<uint8_t>(0xbb5120, design)) {
        const uint32_t start = called(0xbb3d70);
        design += called(0xbb51b0) + start;
    }
    if (design)
        for (int32_t i = 0;; i++) {
            const uint8_t version = of<const uint8_t *>(0xbb3e70, of<void *>(0xbb5130, design))[1];
            if (i >= (version > 1 ? in<int32_t>(design, THEIR_MANY) : 0)) break;
            const Skin &skin = in<const Skin *>(design, THEIRS)[i];
            tell(0x4a61f0, self + SKINS, in(self, MANY) + 1);
            const auto kept = [self](void *made) {
                kept_where(TABLE, made, 0x4a47b0, [self] { return in<uint8_t *>(self, SKINS) + in(self, MANY) * SKIN_SIZE - SKIN_SIZE; });
            };
            void *const room = memory(0xd0);
            if (!room) {
                kept(nullptr);
                continue;
            }
            const Text start(words_from(skin.name));
            Text whole;
            joined(start.block, &whole.block, "Skin");
            Text key;
            tell(0xbd01c0, &key, &whole);
            const GameTextRef found(key);
            const Text shown(words_of(found)), name(words_from(skin.name));
            kept(tell<void *>(0xaf19c0, room, 0u, 0u, 0u, &name, 0u, skin.which, &shown));
        }
    self[ARE_MADE] = 1;
}

// ---- 0x5516d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall effect_begun(uint32_t, Node **all, void *what, int32_t most, uint8_t is_wanted) {   // by one that is free, or a new one, or the oldest when it matters
    g_repeats_zzzzm++;
    enum : uint32_t { EFFECT = 0x12f5264, HOW = 0x40, IS_BUSY = 1, BY_AGE = 4 };
    const auto its_effect = [](const Node *node) { return ((Reference *)node->value)->its<EFFECT>(); };
    uint8_t *effect = nullptr;
    for (const Node *node = *all; node && node->next; node = node->next) {
        uint8_t *const its = its_effect(node);
        if (!its || its[HOW] & IS_BUSY) continue;
        effect = its;
        break;
    }
    if (!effect) {
        int32_t many = 0;
        for (const Node *node = *all; node && node->next; node = node->next) many++;
        if (many < most) {
            effect = (uint8_t *)made_in(0x98, 0x550470, 0u, 0u, 0u);
            made_known(effect);
            Node *const node = (Node *)memory(sizeof(Node)), *const first = *all;
            if (node) node->value = made_in(sizeof(Reference), 0x54e150, effect);
            node->prev = first->prev;
            first->prev->next = node;
            node->next = first;
            first->prev = node;
        } else {
            if (!is_wanted) return;
            const Node *const last = all[BY_AGE];
            effect = its_effect(last->prev ? last : nullptr);
            of(0x54b3a0, effect);
        }
    }
    tell(0x54e640, effect, what);
}

// ---- 0xcd25c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall replaced(Block *to, const Block *in_text, const Block *what, const Block *with) {   // each of one text in another
    g_repeats_zzzzm++;
    Text says(no_wide_text());
    uint32_t from = 0;
    for (;;) {
        const uint32_t next = tell(0xbcee60, (void *)in_text, what, from);
        if (next == ~0u) break;
        {
            Text before;
            added(says.block, *part_of_text(*in_text, &before.block, from, next - from));
        }
        added(says.block, *with);
        from = next + (*what)->length;
    }
    Text rest;
    joined(says.block, to, *part_of_text(*in_text, &rest.block, from, -1));
    let_go(rest.handed_over());
    return to;
}

// ---- 0x736a90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall marker_placed(uint8_t *self, uint8_t is_anyway) {   // shown on the first tile of those chosen, or not at all
    g_repeats_zzzzm++;
    enum : uint32_t { LIST = 0x44, LAST = 0x54, MODEL = 0xc4, SHOWS = 0x14, IS_LIT = 1, IS_HIDDEN = 2, LAYER = 0xd0, X = 0x88, Z = 0x89, KIND = 0x30, ON_WATER = 3, TURNS = 0xf6a5ac, OWNER = 0xa8, HEIGHTS = 0xcc };
    struct Seen { uint32_t z, x, how, turned; };   // (as it was placed before)
    const auto model = [self] { return in<uint8_t *>(self, MODEL); };
    if (!model()) return;
    const auto first = [self]() -> uint8_t * {
        if (!in<Node *>(self, LIST)->next) return nullptr;
        const Node *const last = in<Node *>(self, LAST);
        return (uint8_t *)(last->prev ? last : nullptr)->value;
    };
    if (!first()) {
        if (in(model(), SHOWS) & IS_LIT) tell(0x861050, model(), 0u);
        uint32_t &shows = in(model(), SHOWS);
        if (shows & IS_HIDDEN) return;
        shows |= IS_HIDDEN;
        of(0x8656e0, model());
        return;
    }
    if (!(in(model(), SHOWS) & IS_LIT)) tell(0x861050, model(), 1u);
    if (uint32_t &shows = in(model(), SHOWS); shows & IS_HIDDEN) {
        shows &= ~(uint32_t)IS_HIDDEN;
        of(0x8656e0, model());
    }
    const uint32_t layer = first()[LAYER];
    if (layer >= 4) return;
    const uint32_t x = first()[X], z = first()[Z], how = tell(0x728d70, first(), layer), turned = at<const uint8_t[]>(TURNS)[layer];
    Seen &seen = in<Seen>(self, 0xc8);
    if (seen.x == x && seen.z == z && seen.how == how && seen.turned == turned && !is_anyway) return;
    seen = {z, x, how, turned};
    const bool is_on_water = ask(first(), KIND) == ON_WATER;
    const uint32_t heights = in(reference(self, OWNER).its<DISPLAY>(), HEIGHTS);
    alignas(16) float room[16];
    typedef void *(__fastcall *Places)(float *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    void *const place = is_on_water ? ((Places)0x85db30)(room, heights, x, z, 0, turned, 0) : ((Places)0x85cc50)(room, heights, x, z, how, turned, 0);
    tell(0x869400, model(), place);
    tell(0x869860, model(), turned);
}

// ---- 0x5a8e50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_placed(uint8_t *self, float *to, uint32_t which) {   // where one of a train's cars is, by what the train does
    g_repeats_zzzzm++;
    enum : uint32_t { DOES = 0x38c, OF_RIDE = 0x360, CARS = 0x3d0, TRACK = 0x54, PLACE = 0x40 };
    enum Does : uint32_t { IS_GONE = 9, IS_BUILT = 0xa, IS_BROKEN = 0xd, IS_FALLING = 0xf };
    struct Car { void *track; uint32_t from; float along; uint32_t unknownc[7]; };
    static_assert(sizeof(Car) == 0x28);
    const auto placed = [to](const float *turned, const float *place) {
        for (uint32_t row = 0; row < 3; row++) {
            for (uint32_t k = 0; k < 3; k++) to[row * 4 + k] = turned[row * 4 + k];
            to[row * 4 + 3] = 0;
        }
        for (uint32_t k = 0; k < 3; k++) to[12 + k] = place[k];
        to[15] = 1;
    };
    alignas(16) float matrix[16];
    float place[4];
    const uint32_t does = in(self, DOES);
    const auto not_turned = [&matrix] {
        for (uint32_t row = 0; row < 3; row++)
            for (uint32_t k = 0; k < 3; k++) matrix[row * 4 + k] = row == k ? 1 : 0;
    };
    if (does == IS_GONE || does == IS_BROKEN) {
        place[3] = FAR_AWAY;
        tell(0x843c30, self + PLACE, place);
        not_turned();
        placed(matrix, place);
        return;
    }
    if (does == IS_BUILT) {
        tell(0x58df20, self + TRACK, place, which);
        not_turned();
        matrix[12] = 0;
        void *const ride = reference(self, OF_RIDE).its<RIDE>();
        tell(0x5da220, of<void *>(0x59b030, ride), 0u, 0u, 0u, matrix, 0u, 0.5f, 0u, 0u, 0u, 0u, 0u);
        placed(matrix, place);
        return;
    }
    const uint32_t *its;
    if (does == IS_FALLING) its = ((const uint32_t *(__fastcall *)(float *, void *, uint32_t))0x4c5460)(matrix, self, which);
    else {
        const uint32_t *const car = in<const uint32_t *>(self, CARS) + which * (sizeof(Car) / 4);
        const uint32_t along = car[2];
        void *const track = tell<void *>(0x561240, tell<void *>(0x5a7300, self, car[0]), car[1]);
        its = tell<const uint32_t *>(0x50e6a0, track, matrix, along);
    }
    for (uint32_t i = 0; i < 16; i++) ((uint32_t *)to)[i] = its[i];
}

// ---- 0x472750 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall view_choice_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b, const Text *name, void *guest, void *coaster, void *group, void *point) {   // where the camera may be, for the list of them
    g_repeats_zzzzm++;
    enum : uint32_t { MAKER = 0x12f0074, NAME = 0xe4, TOLD = 0x130ac18, ITS_MEMBERS = 0x1c };
    static const uint32_t TABLES[][2] = {{0, 0xf2cd80}, {4, 0xf2cd7c}};
    tell(0x61c7f0, self, maker ? maker : at<uint8_t *>(MAKER), a, b, "");
    tables_set(self, TABLES);
    refers_from_start(self, 0x70, 0xf2cd44, guest);
    refers_from_start(self, 0x8c, 0xf2cd40, group);
    refers_from_start(self, 0xa8, 0xf2cd3c, coaster);
    refers_from_start(self, 0xc4, 0xf2cd48, point);
    {
        Text key;
        tell(0xbd01c0, &key, name);
        const GameTextRef found(key);
        in<Block>(self, NAME) = words_of(found);
    }
    const bool own = !maker;
    if (own) maker = at<uint8_t *>(MAKER);
    if (!maker[4])
        if (uint8_t *const told = part_in(maker, TOLD)) {
            static const struct { const char *name; uint32_t offset, table; } MEMBERS[] = {{"GuestPtr", 0x70, 0xf2cc7c}, {"CoasterPtr", 0xa8, 0xf2cc90}, {"GroupPtr", 0x8c, 0xf2cca4}, {"VPointPtr", 0xc4, 0xf2ccb8}};
            for (const auto &member : MEMBERS) {
                void *const made = memory(0x2c);
                if (made) {
                    tell(0x8088c0, made, member.name, "managedobjectptr", 8u, member.offset);
                    in(made, 0) = member.table;
                }
                tell(0x8087e0, told + ITS_MEMBERS, made);
            }
        }
    if (own) at<uint8_t *>(MAKER)[4] = 1;
    return self;
}

// ---- 0xb37f70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall animal_named(uint8_t *self, Block *to, uint8_t says_sex, uint8_t says_young, uint8_t says_grown) {   // "Lion (Female, Baby)"
    g_repeats_zzzzm++;
    enum : uint32_t { SEX = 0xa4, NONE = 0, MALE = 2, IS_GROWN = 0xfc, ITS_NAME = 8 };
    Text name(wide_or_none(in<const uint16_t *>(of<void *>(0xb44ef0, self), ITS_NAME))), about(no_wide_text());
    const auto adds = [&about](const char *what) { added_letters(about.block, GameTextRef(what).chars); };
    if (says_sex) {
        const uint32_t sex = in(self, SEX);
        adds(sex == NONE || sex == MALE ? "Male" : "Female");
    }
    const bool is_grown = self[IS_GROWN] != 0;
    if (is_grown ? says_grown : says_young) {
        if (about.block->length) {
            const Text between(wide_text(", "));
            added(about.block, between.block);
        }
        adds(is_grown ? "Adult" : "Baby");
    }
    if (about.block->length) {
        Text start, whole;
        added(name.block, *joined(*joined(" (", &start.block, about.block), &whole.block, ")"));
    }
    *to = name.shared();
    return to;
}

// ---- 0x9dd650 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall columns_shown(uint8_t *self) {   // of four that may be chosen: their names, and the buttons grey when no more can be
    g_repeats_zzzzm++;
    enum : uint32_t { ALL = 0x134180c, MANY = 0x14, EACH = 0x18, MOST = 4, SOME = 0x1302120, NONE = 0x12fa23c, HEADING = 0xd4, COLUMNS = 0xd8, SAYS = 0x114, HOW = 0x100, BUTTONS = 0xec, FLAGS = 0x94, IS_GREY = 1 << 22, FADED = 0xc4 };
    const auto all = [] { return at<uint8_t *>(ALL); };
    {
        const Text heading(wide_or_none(at<const uint16_t *>(in<int32_t>(all(), MANY) > 0 ? SOME : NONE)));
        text_shared(in<Block>(in<void *>(self, HEADING), SAYS), heading.block);
    }
    for (uint32_t i = 0; i < MOST; i++) {
        void *const its = in<void *[]>(all(), EACH)[i];
        void *const &column = in<void *[]>(self, COLUMNS)[i];
        if (its) {
            Text name;
            const Block &made = *tell<const Block *>(0x9da640, its, &name, in(self, HOW));
            text_shared(in<Block>(column, SAYS), made);
        } else tell(0x4d7e70, column, "");
    }
    const bool is_full = in(all(), MANY) == MOST;
    for (uint32_t i = 0; i < 3; i++) {
        void *const &button = in<void *[]>(self, BUTTONS)[i];
        if (is_full) in(button, FLAGS) |= IS_GREY;
        else in(button, FLAGS) &= ~(uint32_t)IS_GREY;
        in<float>(button, FADED) = is_full ? 0.3f : 1;
    }
}

// ---- 0xa0db30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall feathers_made(uint8_t *self, uint8_t *maker) {   // that fly from the ducks of a pool
    g_repeats_zzzzm++;
    enum : uint32_t { HEARS = 0x10ec9e4, DRAWN = 0xc, KNOWN = 0x10, LIST = 0x44, SPACE = 0x30, TIMES = 0x60, SHOWN = 0x5c, SKINS = 0x13422b0 };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + 4, at(HEARS));
    in(self, 0) = 0xf87b94;
    in(self, 4) = 0xf87b8c;
    tell(0xcded30, self + KNOWN, 0u, 0x80u);
    for (uint32_t offset = SPACE; offset <= 0x40; offset += 4) in(self, offset) = 0;
    Node *const start = (Node *)(self + LIST), *const end = (Node *)(self + LIST + sizeof(Node));   // (a list with nothing in it)
    *start = {end, nullptr, nullptr};
    *end = {nullptr, start, nullptr};
    in<float>(self, TIMES) = in<float>(self, TIMES + 4) = -1;
    ::made_known(maker, 0x13422c8, 0x1400128, 4);
    in<void *>(self, DRAWN) = made_in(0x30, 0xa0ef70);
    const float high[2] = {1000, 1000}, low[2] = {-1000, -1000};
    in<void *>(self, SPACE) = made_in(0x1c, 0xa0c410, 6u, low, high);
    Found picture;
    tell(0x703a90, &picture, "DuckFeather", at(SKINS) + 4, 1u);
    uint32_t shader;
    {
        const Text name(bytes_text("BillboardStandard"));
        shader = shader_named(name);
    }
    in<void *>(self, SHOWN) = made_in(4, 0xcc1f30, picture.its, shader, 0u, 0u, 0u, 0u);
    return self;
}

// ---- 0xb4bca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall model_ended(uint8_t *self) {
    g_repeats_zzzzm++;
    enum : uint32_t { MOVES = 0xa8, LIBRARY = 0x54, IN_LIST = 0x148, SHADOW = 0xd0, LIGHT = 0xcc, PARTS = 0xd4, SHADOWS = 0x78 };
    static const uint32_t TABLES[][2] = {{0, 0xf99d4c}, {4, 0xf99d48}, {0x40, 0xf99d3c}, {0x44, 0xf99d34}, {0x50, 0xf99d18}};
    tables_set(self, TABLES);
    if (void *const moves = in<void *>(self, MOVES)) {
        of(0x86a0d0, moves);
        destroyed(moves);
    }
    in(self, MOVES) = 0;
    {
        const FilesHeld held;
        for (uint32_t place = 2; place--;) emptied(self + LIBRARY, place);
    }
    const Node &link = in<Node>(self, IN_LIST);
    if (link.prev && link.next && link.next->prev == &link && link.prev->next == &link) unlink(&in<Node>(self, IN_LIST));
    if (in<int32_t>(self, SHADOW) >= 0) {
        void *const all = in<void *>(called<void *>(0x425920), SHADOWS);
        tell(0x9fb280, all, in(self, SHADOW));
    }
    if (const int32_t light = in<int32_t>(self, LIGHT); light >= 0) tell(0x8eb6c0, called<void *>(0x8ea330), light);
    if (uint8_t *const parts = in<uint8_t *>(self, PARTS)) {   // (how many is before the first)
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(parts, 0x28, in(parts - 4, 0), 0xb4b4a0);
        freed(parts - 4);
        in(self, PARTS) = 0;
    }
    of(0x40f730, self + 0xb0);
    of(0xbd1880, self + 0x8c);
    of(0xbd99e0, self + LIBRARY);
    of(0x4749e0, self + 0x50);
    of(0xcd2b50, self + 0x44);
    of(0x800940, self);
}

// ---- 0x70ed50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall scenery_page_hears(uint8_t *self, int32_t what, uint32_t from) {   // the buttons and keys of the scenery that is placed
    g_repeats_zzzzm++;
    enum : uint32_t { TOOL = 0x148, IS_ON = 0x14c, BUTTON = 0x118, HOW = 0x1a4, GROUND = 0x1306194, FLAGS = 0x5c, WHICH = 0x190, LOOKS = 0x13429a8, BEGINS = 0xf8, ENDS = 0xfc, PLACE = 0x120 };
    enum What : int32_t { CLICKED = 0x11, NEXT_ONE = 0x1ee3a64d, PUT_DOWN, MOVED, RAISED, TURNED, FIRST_KEY, LAST_KEY = FIRST_KEY + 5 };
    const auto ends = [self] {
        tell(0x701f50, in<void *>(self, TOOL), 0u);
        ask(in<void *>(self, TOOL), ENDS);
    };
    const auto begins = [self](uint32_t how) {
        tell(0x701f50, in<void *>(self, TOOL), how);
        ask(in<void *>(self, TOOL), BEGINS);
        of(0x70ecc0, self);
    };
    const bool is_on = self[IS_ON] != 0;
    switch (what) {
        case CLICKED: {
            if (from != in(self, BUTTON)) return true;
            const bool is_marked = in(in<void *>(self, BUTTON), HOW) == 2;
            void *const ground = at<void *>(GROUND) ? at<void *>(GROUND) : called<void *>(0x708520);
            if (is_marked) in(ground, FLAGS) |= 1;
            else in(ground, FLAGS) &= ~1u;
            return true;
        }
        case NEXT_ONE: {   // (looked at)
            const auto many = [] { return called<int32_t>(0x708960); };
            if (many() <= 0) return true;
            int32_t &which = in<int32_t>(self, WHICH);
            which++;
            if (which >= many()) which = 0;
            const float *const its = (const float *)(of<uint8_t *>(0x833850, of<void *>(0x708970, (void *)(uintptr_t)which)) + PLACE);
            const float place[3] = {its[0], its[1], its[2]};
            tell(0xa62ef0, at<void *>(LOOKS) ? at<void *>(LOOKS) : called<void *>(0xa63450), place);
            return true;
        }
        case PUT_DOWN: is_on ? ends() : begins(1); return true;
        case MOVED: is_on ? ends() : begins(3); return true;
        case RAISED: is_on ? ends() : begins(2); return true;
        case TURNED: is_on ? ends() : begins(4); return true;
        default:
            if (what < FIRST_KEY || what > LAST_KEY) return false;
            is_on ? begins(5 + (what - FIRST_KEY)) : ends();   // (keys, for the one held)
            return true;
    }
}

// ---- 0x438c50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall pictures_drawer_made(uint8_t *self, uint32_t) {   // for what is drawn over all
    g_repeats_zzzzm++;
    enum : uint32_t { HEARS = 0x10ec9e8, NAMES = 0xc, PLACES = 0x1c, ARE_SET = 0x2c, SHADER = 0x30, MADE = 0x4027f0, ENDED = 0x4012e0 };
    tell(0xcd2b30, self, at(HEARS));
    in(self, 0) = 0xf28668;
    in(self, 8) = 0xf28660;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + NAMES, 4, 2, MADE, ENDED);
    in(self, 0x24) = in(self, 0x28) = 0;
    self[0x2e] = 0;
    in(self, 0x34) = in(self, 0x38) = 0;
    in(self, 0x3c) = 2;
    in(self, 0x40) = ~0u;
    for (uint32_t i = 0; i < 2; i++) {
        in(self, 0x14 + i * 4) = 0;
        Block &name = in<Block[]>(self, NAMES)[i];
        let_go(name);
        name = wide_text("");
        const float high[2] = {1, 1}, low[2] = {0, 0};
        in<void *[]>(self, PLACES)[i] = made_in(0x24, 0x6a3b60, low, high, -1);
        self[ARE_SET + i] = 0;
    }
    void *shader = memory(0x44);
    if (shader) {
        const Text name(bytes_text("GUIRendererBitmap"));
        shader = tell<void *>(0xbe6a60, shader, shader_named(name));
    }
    in<void *>(self, SHADER) = shader;
    of(0x4368b0, self);
    return self;
}

// ---- 0xc1b6d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Outcome { uint32_t kind, code; };
struct Option {
    const char *name;
    int32_t takes;
    const Outcome *(__fastcall *read)(Outcome *to, void *options, int32_t *next, char *const *words, int32_t many, uint32_t how);
    uint32_t how, unknown10[2];
};
static_assert(sizeof(Option) == 0x18);
Outcome *__fastcall options_read(Outcome *to, void *options, int32_t *next, char *const *words, int32_t many, const Option *all) {   // of the command line, one after the other
    g_repeats_zzzzm++;
    enum : uint32_t { KIND = 0xf270d4, TOO_FEW = 0x3e00, UNKNOWN = 0x3e01, FILE = 0x13d28c0, FILE_NAME = 0xfaff64, LINE = 0x10f2e60, SAID = 0x13d28c8, SAID_MOST = 0x7f };
    const auto shown = [](const char *what) { ((int(__cdecl *)(const char *))0xde073a)(what); };
    const auto noted = [](const char *what, uint32_t line) {   // (for who asks what went wrong)
        at(FILE) = FILE_NAME;
        at(LINE) = line;
        ((char *(__cdecl *)(char *, const char *, uint32_t))0xddef30)(&at<char>(SAID), what, SAID_MOST);
        at<uint8_t>(SAID + SAID_MOST) = 0;
    };
    while (*next < many) {
        const Option *option = all;
        while (option->read && ((int32_t(__cdecl *)(const char *, const char *))0xde22df)(words[*next], option->name)) option++;
        if (!option->read) {
            Text says(wide_text("Unrecognised argument :"));
            added_letters(says.block, (const char *)words[*next]);
            shown(letters_of(says.block));
            shown("\n");
            const char *const letters = letters_of(says.block);
            *to = {KIND, UNKNOWN};
            noted(letters, 0x73);
            return to;
        }
        if (*next + option->takes >= many) {
            Text says(wide_text("Too few arguments :"));
            added_letters(says.block, (const char *)words[*next]);
            shown(letters_of(says.block));
            shown("\n");
            const char *const word = words[*next];
            *to = {KIND, TOO_FEW};
            if (word) noted(word, 0x64);
            return to;
        }
        ++*next;
        Outcome its;
        const uint32_t code = option->read(&its, options, next, words, many, option->how)->code;
        if (code != ~0u) {
            *to = {KIND, code};
            return to;
        }
    }
    *to = {KIND, ~0u};
    return to;
}

// ---- 0x8e96b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall land_shadow_made(uint8_t *self, uint8_t *maker) {   // of the hills, by how good it is to be
    g_repeats_zzzzm++;
    enum : uint32_t { SHADER = 0xc, SIDES = 0x20, SIDE_SIZE = 0x10, SIDES_MANY = 12, AXES = 0xe0, SIZE = 0x170, STEP = 0x174, MAP = 0x178, QUALITY = 0x10ed76c, IS_SHOWN = 0x10ed780, LEAST = 10, MOST = 11 };
    constexpr float FAR_OUT = 9999999;
    in(self, 0) = 0xf2694c;
    of(0x8fb150, self + 4);
    in(self, 0) = 0xf7cd1c;
    in(self, 4) = 0xf7cd10;
    {
        const Text name(bytes_text("AddToDest"));
        in(self, SHADER) = tell(0xbdf180, at<void *>(SHADERS), &name);
    }
    self[0x10] = self[0x11] = 1;
    for (uint32_t i = 0; i < SIDES_MANY; i++) in<float>(self, SIDES + i * SIDE_SIZE + 0xc) = FAR_AWAY;
    Vector *const axes[3] = {&in<Vector>(self, AXES), &in<Vector>(self, AXES + 0x10), &in<Vector>(self, AXES + 0x20)};
    *axes[0] = {0, -1, 0};
    *axes[1] = {1, 0, 0};
    *axes[2] = {0, 0, 1};
    in<float>(self, 0x110) = 100;
    in<float>(self, 0x114) = 10;
    for (uint32_t offset = 0x118; offset <= 0x130; offset += 4) in(self, offset) = 0;
    self[0x134] = 1;
    for (uint32_t offset = 0x138; offset <= 0x16c; offset += 4) in(self, offset) = 0;
    in(self, MAP) = 0;
    self[0x17c] = self[0x17d] = 1;
    in(self, 0x180) = 0;
    in(self, 0x184) = 1;
    in(self, 0x188) = 2;
    in(self, 0x18c) = 0;
    in(self, 0x1a0) = 0;
    self[0x1a4] = 0;
    static const uint32_t BOXES[] = {0x190, 0x1a8};
    for (const uint32_t box : BOXES) {   // (nothing in it yet)
        in<float>(self, box) = in<float>(self, box + 4) = FAR_OUT;
        in<float>(self, box + 8) = in<float>(self, box + 0xc) = -FAR_OUT;
    }
    in(self, 0x1b8) = in(self, 0x1bc) = in(self, 0x1c0) = 0;
    ::made_known(maker, 0x1313cb0, 0x1339fc4, 4);
    for (uint32_t i = 0; i < SIDES_MANY; i++) in<Vector>(self, SIDES + i * SIDE_SIZE) = *axes[i % 3];
    const int32_t wanted = at<int32_t>(QUALITY) + 9;
    const int32_t size = wanted < LEAST ? (int32_t)LEAST : wanted > MOST ? (int32_t)MOST : wanted;
    in<int32_t>(self, SIZE) = size;
    in<float>(self, STEP) = size == LEAST ? 2 : 4;
    if (at<int32_t>(IS_SHOWN) > 0) {
        void *map = memory(0x44);
        if (map) {
            const Text name(bytes_text("TerrainShadowHorizon"));
            void *const screen = at<void *>(SCREEN);
            map = tell<void *>(0xbfcf40, map, screen, size, size, 0x10u, shader_named(name), 0u);
            in<void *>(self, MAP) = map;
        } else in(self, MAP) = 0;
    }
    return self;
}

// ---- 0xa9b950 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shown_one_chosen(uint8_t *self, uint8_t *what) {   // a copy of it is made to be shown, with who can be seen in it
    g_repeats_zzzzm++;
    enum : uint32_t { SEATS = 0x1b4, SHOWN = 0x144, CHOSEN = 0x128, WHICH = 0x124, PERSON_IN = 0x160, PLACE = 0x1c4, FLAGS = 0x58, SEATS_MANY = 0x13c, RIDER_PART = 0x13cdfc4, DESIGN = 0x40 };
    of(0xa9b800, self);
    deleted(in<void *>(self, SEATS));
    in(self, SEATS) = 0;
    of(0xa9aa60, self + SHOWN);
    kept_anew(self + CHOSEN, 0xf3815c, what, 0x532a80);
    in(self, WHICH) = ~0u;
    if (!what) return;
    kept_anew(self + SHOWN, 0xf2776c, made_in(0x1c0, 0x830740, 0u, 0u, 0u), 0x733a90);
    const auto shown = [self] { return other<ATTRACTION>(self, SHOWN); };
    tell(0x82a7b0, shown(), what);
    made_known(shown());
    in(shown(), FLAGS) |= 1;
    tell(0x82fb30, shown(), 0u, self + PLACE);
    void *const seats = memory(0x120);
    if (seats) {
        const uint32_t design = ask(what + DESIGN, 0);
        in<void *>(self, SEATS) = tell<void *>(0x6c3050, seats, 0u, 0u, design);
    } else in(self, SEATS) = 0;
    const int32_t many = in<int32_t>(shown(), SEATS_MANY);
    const auto who = [self] { return other<RIDER_PART>(self, PERSON_IN); };
    for (int32_t i = 0; i < many; i++) {   // (the first who is one)
        uint32_t seat[5];
        uint8_t *const its = tell<uint8_t *>(0x664810, shown(), seat, i);
        kept_anew<true>(self + PERSON_IN, 0xf91d4c, part_of(its + 4, RIDER_PART), 0xa9a810);
        reference_ended(seat);
        if (who()) break;
    }
    if (!who()) of(0xa9aa60, self + SHOWN);
}

// ---- 0x448790 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void named_within(Block &name, const char *of_kind) {   // "its kind:the name"
    const Text start(words_from(of_kind));
    Text middle, whole;
    joined(start.block, &middle.block, ":");
    text_shared(name, *joined(middle.block, &whole.block, name));
    let_go(whole.handed_over());
    let_go(middle.handed_over());
}
template <class F> void base_made(uint8_t *maker, Text *name, F makes) {   // (with its kind's own name when it has none)
    if (name) {
        named_within(name->block, in<const char *>(maker, 8));
        makes(name);
    } else {
        Text own;
        makes(tell<Text *>(0x41c740, &own, maker));
    }
}
uint8_t *__thiscall ride_camera_made(uint8_t *self, uint8_t *maker, Text *name, uint8_t *about) {   // from a seat, the train's front or the thing itself
    g_repeats_zzzzm++;
    enum : uint32_t { MAKER = 0x1106cf4, HEARS = 0x10ec9e8, ABOUT = 0xdc, ON_TRAIN = 0xe0, OF_THING = 0xe8, OF_RIDE = 0xec, OF_PATH = 0xf0, SHOWN = 0xf4, STATION = 0x12f4b54, FLAGS = 0x94, IS_CHILD = 6, HINT = 0x9c };
    base_made(at<uint8_t *>(MAKER), name, [&](Text *its) { tell(0x6af7e0, self, maker ? maker : at<uint8_t *>(MAKER), its); });
    tell(0xcd2b30, self + 0xd4, at(HEARS));
    static const uint32_t TABLES[][2] = {{0, 0xf291b8}, {4, 0xf291a4}, {0xd4, 0xf2919c}};
    tables_set(self, TABLES);
    in<void *>(self, ABOUT) = about;
    for (uint32_t offset = 0xe4; offset <= SHOWN; offset += 4) in(self, offset) = 0;
    uint8_t *const train = about ? part_in(about, TRAIN) : nullptr;
    in<void *>(self, ON_TRAIN) = train;
    const auto view = [self](uint32_t kept_at) { return in<void *>(self, kept_at); };
    const auto looks_from = [self](const Vector &place) { tell(0x448410, self, place); };
    if (train && in<int32_t>(in<void *>(train, 0x6f4), 8) > 0) {
        const uint8_t *const seat = tell<const uint8_t *>(0xbcd1f0, in<void *>(train, 0x700), 0u);
        void *const path = seat && seat[9] >= 3 ? in<void *>((void *)seat, 0x13c) : nullptr;
        if (path) {
            Text its_name(((Block(__fastcall *)(uint8_t))0xbd0520)(1));
            tell(0xbd1430, train + 0x6f8, &its_name);
            in<void *>(self, OF_PATH) = made_in(0x280, 0xb43e30, 0u, 0u);
            Block given;   // (for good)
            tell(0xbcfef0, &given, &its_name);
            tell(0xb42f50, view(OF_PATH), path, 0u, 0u, 0u, given, 0u);
            in(view(OF_PATH), 0xec) |= 4;
            of(0xb42390, view(OF_PATH));
            in(self, SHOWN) = in(self, OF_PATH);
        } else in<void *>(self, SHOWN) = in<void *>(self, OF_RIDE) = made_in(0x240, 0x4873b0, 0u, 0u);
    } else in<void *>(self, SHOWN) = in<void *>(self, OF_THING) = made_in(0x1b0, 0x813fc0, 0u, 0u);
    const auto who = [self] { return in<uint8_t *>(self, ABOUT); };
    if (view(OF_THING) && ask(who(), 0xac)) {
        const uint32_t model = ask(about, 0xac);
        tell(0x83f800, view(OF_THING), model, 0u);
        looks_from(*ask<const Vector *>(who(), 0xa8, 0u));
        tell(0x839190, view(OF_THING), 0.1f);
    }
    const auto on_train = [self] { return in<uint8_t *>(self, ON_TRAIN); };
    if (view(OF_RIDE)) {
        const uint32_t design = in(on_train(), 0x3cc), kind = of(0x4c02f0, on_train());
        tell(0x487b90, view(OF_RIDE), kind, design);
    }
    if (view(OF_RIDE) || view(OF_PATH)) looks_from(in<const Vector>(on_train(), 0x3b4));
    if (who()) {
        uint8_t *const station = part_in(who(), STATION), *const its_train = who() ? part_in(who(), TRAIN) : nullptr;
        if ((station && in<int32_t>(station, 0x388) + in<int32_t>(station, 0x380) > 0) || (its_train && ask<int32_t>(its_train, 0x100) > 0)) {
            Found hint;
            tell(0xbd14e0, self + HINT, tell<void *>(0x4040f0, &hint, "DoubleClickRideCam", 0x1303cfcu, 1u));
        }
    }
    tell(0x6b1330, view(SHOWN), (uint32_t)IS_CHILD, self);
    in(view(SHOWN), FLAGS) |= 0x18;
    return self;
}

// ---- 0x583ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall path_arrows_made(uint8_t *self, uint8_t *maker, Text *name, uint8_t *about, uint32_t how, uint8_t is_one_way, uint8_t is_lit) {   // that show the way a train goes
    g_repeats_zzzzm++;
    enum : uint32_t { MAKER = 0x12f53cc, HEARS = 0x10ec9e8, ONE = 0x128, OTHER = 0x170, ABOUT = 0x1b8, SHADER = 0x23c, IN_LIST = 0x240, ALL = 0x10ee998, OF_TRAIN = 0x210, SEATS = 0x20c, SQUARE = 0x24c, WINDOW = 0x1103b6c };
    base_made(at<uint8_t *>(MAKER), name, [&](Text *its) { tell(0x5f7c50, self, maker ? maker : at<uint8_t *>(MAKER), its, 0u, 0u, 1u); });
    tell(0xcd2b30, self + 0x11c, at(HEARS));
    static const uint32_t TABLES[][2] = {{0, 0xf3c2c8}, {4, 0xf3c2b4}, {0x11c, 0xf3c2ac}, {0x124, 0xf3c2a4}};
    tables_set(self, TABLES);
    of(0xbd2740, self + ONE);
    self[0x16c] = 0;
    of(0xbd2740, self + OTHER);
    static const uint16_t NONE[] = {0x1bc, 0x1c4, 0x1d0, 0x1d4, 0x1d8, 0x1e4, 0x1e8, 0x1ec, 0x1f4, 0x1f8, 0x1fc, 0x204, 0x20c, 0x210}, NONE_AFTER[] = {0x24c, 0x260, 0x264, 0x268}, NOT_YET[] = {0x1b4, 0x1c1, 0x1e0, 0x1e1};
    in<void *>(self, ABOUT) = about;
    for (const uint32_t offset : NONE) in(self, offset) = 0;
    for (const uint32_t offset : NOT_YET) self[offset] = 0;
    in(self, 0x200) = 0xf;
    in<float>(self, 0x22c) = FAR_AWAY;
    self[0x230] = is_one_way;
    in(self, 0x234) = how;
    self[0x238] = is_lit;
    {
        const Text its(bytes_text("PathArrow"));
        in(self, SHADER) = shader_named(its);
    }
    in<void *>(self, 0x248) = self;
    for (const uint32_t offset : NONE_AFTER) in(self, offset) = 0;
    self[0x250] = self[0x258] = 0;
    ::made_known(maker, MAKER, 0x1400128, 0x11c);
    Node *const link = &in<Node>(self, IN_LIST), *const first = at<Node *>(ALL);
    link->next = first->next;
    first->next->prev = link;
    link->prev = first;
    first->next = link;
    const auto hears = [self](uint32_t offset, uint32_t what, uint32_t other) {
        uint32_t event[5];
        tell(0xbd34e0, self + offset, tell(0xbd1940, event, what, other, 0u, 0u));
    };
    hears(ONE, 0x200002a, 0);
    hears(OTHER, 0x200002c, 0);
    hears(OTHER, 0x200002c, 0x200001d);
    if (in(self, ABOUT)) {
        uint8_t *const object = about ? about - 0x40 : nullptr;
        in<void *>(self, OF_TRAIN) = object ? part_in(object, TRAIN) : nullptr;
        const int32_t many = of<int32_t>(0x5826d0, self);
        if (many > 0) {
            void *const seats = made_in(0x120, 0x6c3050, 0u, 0u, 0u);
            in<void *>(self, SEATS) = seats;
            tell(0x6c2e80, seats, many);
        }
    }
    struct Shared { uint32_t table; int16_t holders; };
    const auto done_with = [](Shared *its) { if (!--its->holders) ask(its, 0, 1u); };
    Shared *const points = ((Shared *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(4, 0x1001, 0), *const corners = ((Shared *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(6, 0);
    static const uint16_t TWO_TRIANGLES[] = {0, 2, 1, 1, 2, 3};
    uint16_t *const to = ask<uint16_t *>(corners, 8, 0u, 6u, 0u);
    for (uint32_t i = 0; i < 6; i++) to[i] = TWO_TRIANGLES[i];
    ask(corners, 0xc);
    in(self, SQUARE) = ((uint32_t(__fastcall *)(uint32_t, void *, void *, float, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, points, corners, 2, 0, 0, 0, 0, 0, 0);
    done_with(points);
    done_with(corners);
    of(0x5f76f0, self);
    at<uint8_t *>(WINDOW)[0x66a] = 1;
    return self;
}

// ---- 0x9ebc70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall next_show_begun(uint8_t *self) {   // of those played while nobody does anything, one file after the other
    g_repeats_zzzzm++;
    enum : uint32_t { IS_NOTED = 0x1f0, LASTED = 0x1e8, LEFT = 0x1d8, LASTS = 0x10f1f0c, WHICH = 0x1341c60, HOW = 0x1341c54, LOADS = 0xf285a0 };
    const auto time = [] { return called<uint64_t>(0xc1a8c0); };
    const auto noted = [self](const char *line) { tell(0x9eba70, self, line); };
    const auto game = [] { return called<void *>(0x440fd0); };
    const auto set = [&game](uint32_t what, uint32_t is_on) { tell(0x440bf0, game(), what, is_on); };
    if (self[IS_NOTED]) {
        const uint64_t now = time();
        char line[0x200];
        print(line, ",%f,%I64d\n", (double)in<float>(self, LASTED), now);
        noted(line);
        self[IS_NOTED] = 0;
    }
    in(self, LEFT) = at(LASTS);
    Text chosen(wide_text(""));
    Text path;
    {
        const Text folder(words_from(called<const char *>(0xc03a80)));
        joined(folder.block, &path.block, "AttractSequences\\");
    }
    int32_t &which = at<int32_t>(WHICH);
    if (which < 0) {
        if (at(HOW) == 2) set(0xf, 0);
        else which = 0;
    }
    if (which >= 0) {
        Files files(path.block, "*.dat");
        int32_t i = 0;
        for (; files.more(); files.next()) {
            if (files.is_folder()) continue;
            if (which == i) {
                const FileName name(files);
                Text wide;
                text_shared(chosen.block, *tell<Block *>(0xbcfef0, &wide, &name));
            }
            i++;
        }
        which++;
        if (which >= i) which = -1;
    }
    bool is_none;
    {
        const Text none(wide_text(""));
        is_none = is_same(chosen, none);
    }
    if (!is_none) {
        const char *const letters = letters_of(chosen.block);
        const uint64_t now = time();
        char line[0x3f8];
        print(line, "\"%s\",%I64d", letters, now);
        noted(line);
        self[IS_NOTED] = 1;
        const uint32_t loader = LOADS;
        of(0x440e70, game());
        {
            Text whole;
            tell(0x7faf90, (void *)&loader, joined(path.block, &whole.block, chosen.block));
        }
        set(0x11, 1);
        set(2, 0);
        set(0x16, 0);
        of(0x440ea0, game());
    }
    let_go(path.handed_over());
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x98fa60[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x70, 0xe2, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZM::PlacesFound", 0x98fa60, first_0x98fa60, (&places_found), &g_repeats_zzzzm);
static const uint8_t first_0x4a6d20[] = {0x6a, 0xff, 0x68, 0x0a, 0x10, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::SkinsMade", 0x4a6d20, first_0x4a6d20, (&skins_made), &g_repeats_zzzzm);
static const uint8_t first_0x5516d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x41, 0xdb, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZM::EffectBegun", 0x5516d0, first_0x5516d0, (&effect_begun), &g_repeats_zzzzm);
static const uint8_t first_0xcd25c0[] = {0x6a, 0xff, 0x68, 0xf1, 0x6c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::Replaced", 0xcd25c0, first_0xcd25c0, (&replaced), &g_repeats_zzzzm);
static const uint8_t first_0x736a90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZM::MarkerPlaced", 0x736a90, first_0x736a90, (&marker_placed), &g_repeats_zzzzm);
static const uint8_t first_0x5a8e50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZM::CarPlaced", 0x5a8e50, first_0x5a8e50, (&car_placed), &g_repeats_zzzzm);
static const uint8_t first_0x472750[] = {0x6a, 0xff, 0x68, 0xb2, 0xcf, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::ViewChoiceMade", 0x472750, first_0x472750, (&view_choice_made), &g_repeats_zzzzm);
static const uint8_t first_0xb37f70[] = {0x6a, 0xff, 0x68, 0x3a, 0x36, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::AnimalNamed", 0xb37f70, first_0xb37f70, (&animal_named), &g_repeats_zzzzm);
static const uint8_t first_0x9dd650[] = {0x6a, 0xff, 0x68, 0x6e, 0x5c, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::ColumnsShown", 0x9dd650, first_0x9dd650, (&columns_shown), &g_repeats_zzzzm);
static const uint8_t first_0xa0db30[] = {0x6a, 0xff, 0x68, 0x92, 0x9a, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::FeathersMade", 0xa0db30, first_0xa0db30, (&feathers_made), &g_repeats_zzzzm);
static const uint8_t first_0xb4bca0[] = {0x6a, 0xff, 0x68, 0x0b, 0x50, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::ModelEnded", 0xb4bca0, first_0xb4bca0, (&model_ended), &g_repeats_zzzzm);
static const uint8_t first_0x70ed50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x1c, 0x8b, 0x45, 0x08, 0x3d, 0x52};
REWRITE("RepeatsZZZZM::SceneryPageHears", 0x70ed50, first_0x70ed50, (&scenery_page_hears), &g_repeats_zzzzm);
static const uint8_t first_0x438c50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xfe, 0x84, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZM::PicturesDrawerMade", 0x438c50, first_0x438c50, (&pictures_drawer_made), &g_repeats_zzzzm);
static const uint8_t first_0xc1b6d0[] = {0x6a, 0xff, 0x68, 0x16, 0xfd, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::OptionsRead", 0xc1b6d0, first_0xc1b6d0, (&options_read), &g_repeats_zzzzm);
static const uint8_t first_0x8e96b0[] = {0x6a, 0xff, 0x68, 0xe7, 0x87, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::LandShadowMade", 0x8e96b0, first_0x8e96b0, (&land_shadow_made), &g_repeats_zzzzm);
static const uint8_t first_0xa9b950[] = {0x6a, 0xff, 0x68, 0x46, 0x65, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::ShownOneChosen", 0xa9b950, first_0xa9b950, (&shown_one_chosen), &g_repeats_zzzzm);
static const uint8_t first_0x448790[] = {0x6a, 0xff, 0x68, 0xd3, 0x9e, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::RideCameraMade", 0x448790, first_0x448790, (&ride_camera_made), &g_repeats_zzzzm);
static const uint8_t first_0x583ef0[] = {0x6a, 0xff, 0x68, 0x64, 0x0b, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::PathArrowsMade", 0x583ef0, first_0x583ef0, (&path_arrows_made), &g_repeats_zzzzm);
static const uint8_t first_0x9ebc70[] = {0x6a, 0xff, 0x68, 0xd1, 0x71, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZM::NextShowBegun", 0x9ebc70, first_0x9ebc70, (&next_show_begun), &g_repeats_zzzzm);
