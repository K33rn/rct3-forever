// More of the same kind: names chosen in lists, a ride's movement gone on with, texts put together, who may type how, ways walked back, places in
// lines, parks' machines begun, libraries let go.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzr;

enum : uint32_t { SKY = 0x13429a8, CAMERA = 0x1103b6c, ANY_TABLE = 0xf26ae0 };

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
template <class T = void> T *or_made(uint32_t global, uint32_t maker) {
    T *const it = at<T *>(global);
    return it ? it : called<T *>(maker);
}
void put_after(Node *before, Node *node) {
    node->next = before->next;
    before->next->prev = node;
    node->prev = before;
    before->next = node;
}
struct Colour { uint32_t all; };   // (given in place)
constexpr float NO_W = 3.402823466e+38f;

struct alignas(16) Step {   // one of a way found: its square, what it has cost so far, where it leads
    enum Of : uint32_t { SQUARE_X = 3, SQUARE_Z = 4, BEFORE = 5, BEFORE_X = 6, BEFORE_Z = 7 };
    uint32_t its[8];
    uint8_t is_whole;
    uint32_t from[2], to[2], unknown34, unknown38[2], place[3];
    float w = NO_W;
    uint32_t unknown50, height;
    uint8_t how;
    uint32_t first = 0, last = 0;
    void *owner = this;
    Step() : is_whole(0) {}
    Step(const Step &other) { *this = other; }
    Step &operator=(const Step &other) {   // (neither its place's fourth number nor what it is linked with)
        for (uint32_t i = 0; i < 8; i++) its[i] = other.its[i];
        is_whole = other.is_whole;
        for (uint32_t i = 0; i < 2; i++) from[i] = other.from[i], to[i] = other.to[i];
        unknown34 = other.unknown34;
        for (uint32_t i = 0; i < 3; i++) place[i] = other.place[i];
        unknown50 = other.unknown50;
        height = other.height;
        how = other.how;
        return *this;
    }
};
static_assert(sizeof(Step) == 0x70 && offsetof(Step, place) == 0x40 && offsetof(Step, how) == 0x58 && offsetof(Step, owner) == 0x64);
struct Steps { uint32_t unknown0; Step *all; uint32_t unknown8; int32_t many; };

// ---- 0x6e1b30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall choice_heard(uint8_t *self, uint8_t *list, uint32_t) {   // of a maker, of one of its things, or of how they are sorted
    g_repeats_zzzzr++;
    enum : uint32_t { MAKERS = 0x1342788, HOW_MANY = 0x1c, MAKER_LIST = 8, THING_LIST = 0x2c, SORT_LIST = 0x50, SHOWN = 0x78, THINGS = 0x7c, THINGS_MANY = 0x84, LIST = 0x104, WHICH = 0x174, WORDS = 0x1c8, ITS_NAME = 0x40, SHOWS = 0xe4, WINDOW = 0x118 };
    const auto is_of = [self, list](uint32_t box) { return list == in<uint8_t *>(self, box) + LIST; };
    const auto is_called = [](uint8_t *thing, const Text &name) {
        Text its;
        return is_same(*ask<const Text *>(thing + ITS_NAME, 8, &its), name);
    };
    const auto chosen = [list] { return in<Text *>(list, WORDS)[in<int32_t>(list, WHICH)].shared(); };
    if (is_of(MAKER_LIST)) {
        const Text name(chosen());
        void *const makers = at<void *>(MAKERS);
        void *found = tell<void *>(0xa2c580, makers, &name);
        for (int32_t i = 0, many = in<int32_t>(makers, HOW_MANY); !found && i < many; i++) {
            uint8_t *const maker = tell<uint8_t *>(0xa2af00, makers, i);
            if (maker && is_called(maker, name)) found = maker;
        }
        if (found) tell(0x6df9e0, in<void *>(self, SHOWN), found);
    } else if (is_of(THING_LIST)) {
        const Text name(chosen());
        for (int32_t i = 0; i < in<int32_t>(self, THINGS_MANY); i++) {
            uint8_t *const thing = in<uint8_t **>(self, THINGS)[i];
            if (!thing || !is_called(thing, name)) continue;
            tell(0x6dfa50, in<void *>(self, SHOWN), thing);
            break;
        }
    } else if (is_of(SORT_LIST)) {
        in(in<void *>(self, SHOWN), 0x78) = in(list, WHICH);
        ask(self - WINDOW, SHOWS);
    }
}

// ---- 0x4f6940 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall movement_begun(uint8_t *self) {   // that of the piece it comes to
    g_repeats_zzzzr++;
    enum : uint32_t { STATE = 0x144, ALL = 0x5d0, AT = 0x5d4, SPEEDS = 0x5f0, NEXT = 0x660, IS_BACKWARDS = 0x668, HOW = 0x13c, LEAVES_AT = 4, MOVES = 0x40, MOVEMENT = 0x94, TURNED = 0x190, WATCHED_BY = 0x2b8, NOW = 3 };
    const uint32_t state = in(self, STATE);
    if (state < 1 || state > 4) return;
    void *movement = nullptr;
    uint32_t is_turned = 0, a = 0, b = 0;
    const auto comes_to = [&](uint8_t *piece) {
        movement = ask<void *>(piece + MOVES, MOVEMENT);
        is_turned = piece[TURNED];
        a = of(0x5bdd80, piece);
        b = of(0x5bdd90, piece);
    };
    const auto all = [self] { return in<void *>(self, ALL); };
    uint8_t *const next = state == LEAVES_AT ? in<uint8_t *>(self, NEXT) : nullptr;
    if (next) {
        uint8_t *after = self[IS_BACKWARDS] ? piece_after(next) : piece_before(next);
        tell(0x4ee570, self, next, 1u);
        comes_to(next);
        // (it is told when the piece after ends while this one is let go)
        if (after) in<uint8_t **>(after, WATCHED_BY) = &after;
        tell(0x59dc20, all(), next);
        if (after) {
            in(after, WATCHED_BY) = 0;
            in(self, AT) = of(0x5bffe0, after);
        }
        tell(0x59da80, all(), self + HOW);
    } else {
        uint8_t *const piece = of<uint8_t *>(self[IS_BACKWARDS] ? 0x5d5030 : 0x5d4fd0, in<void *>(self, AT));
        if (piece) {
            comes_to(piece);
            tell(0x4ee570, self, piece, 1u);
        }
        tell(0x59dc20, all(), piece);
    }
    tell(0x4f3cf0, self, (uint32_t)NOW);
    static const uint32_t EACH[] = {0x5d1590, 0x5d15a0, 0x5d15b0, 0x5d15c0};
    if (movement)
        for (uint32_t i = 0; i < 4; i++) in(self, SPEEDS + i * 4) = of(EACH[i], in<void *>(movement, 0x1c));
    tell(0x4f5530, self, 0u, 0u, 0u, 0u);
    if (!movement) return;
    tell(0x4edc80, self, movement, is_turned, a, b);
    of(0x4f5060, self);
    tell(0x4f41c0, self, 1u);
}

// ---- 0x6e7e10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall sum_words(uint8_t *self, Block *to) {   // what it is, how many, and for how much
    g_repeats_zzzzr++;
    enum : uint32_t { MANY = 0x70, MONEY = 0x78 };
    Text all;
    of(0x6df2f0, &all);
    add_letters(all.block, ": ");
    {
        Text number;
        added(all.block, *of<Block *>(0xcd23d0, &number, in(self, MANY)));
    }
    add_letters(all.block, " (");
    {
        Text money;
        added(all.block, *of<Block *>(0x6df770, &money, in(self, MONEY)));
    }
    add_letters(all.block, ")");
    *to = all.shared();
    return to;
}

// ---- 0x69b230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall typing_version(uint8_t *self, uint32_t which) {   // of what writes Chinese on this machine: a number for its language and its own version
    g_repeats_zzzzr++;
    enum : uint32_t { NUMBERS = 0x1305bec, LAYOUT = 0x1305bf4, LAYOUT_NOW = 0xf2633c, IS_ANY = 0x34, NAME_MOST = 0x3ff, SOURCE = 0xf5df80, LINE = 0x53c };
    enum : uint32_t { TAIWAN = 0x404, CHINA = 0x804, TAIWAN_LAYOUT = 0xe0080404, OTHER_LAYOUT = 0xe0090404, CHINA_LAYOUT = 0xe00e0804 };
    struct Fixed { uint32_t signature, unknown4, high, low; };
    if (which >= 2) return 0;
    uint32_t *const numbers = &at(NUMBERS);
    const auto layout_now = [] { return ((uint32_t(__stdcall *)(uint32_t))at(LAYOUT_NOW))(0); };
    if (at(LAYOUT) == layout_now()) return numbers[which];
    const uint32_t layout = layout_now();
    at(LAYOUT) = layout;
    char name[NAME_MOST + 1];
    const auto is_known = [&] {
        if (layout != TAIWAN_LAYOUT && layout != OTHER_LAYOUT && layout != CHINA_LAYOUT) return false;
        if (!((uint32_t(__stdcall *)(uint32_t, char *, uint32_t))0xbb258a)(layout, name, NAME_MOST)) return false;
        if (in(self, IS_ANY)) return true;
        static const char *const FILES[] = {"TINTLGNT.IME", "CINTLGNT.IME", "MSTCIPHA.IME", "PINTLGNT.IME", "MSSCIPYA.IME"};
        for (const char *const file : FILES)
            if (!((int(__cdecl *)(const char *, const char *))0xde22df)(name, file)) return true;
        return false;
    };
    if (!is_known()) {
        numbers[0] = numbers[1] = 0;
        return 0;
    }
    uint32_t handle;
    const uint32_t size = ((uint32_t(__stdcall *)(const char *, uint32_t *))0xbb256c)(name, &handle);
    if (!size) return numbers[which];
    void *const about = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbce020)(size, SOURCE, LINE);
    if (!about) return numbers[which];
    Fixed *fixed;
    uint32_t length;
    if (((int(__stdcall *)(const char *, uint32_t, uint32_t, void *))0xbb2566)(name, handle, size, about) && ((int(__stdcall *)(void *, const char *, Fixed **, uint32_t *))0xbb2560)(about, "\\", &fixed, &length)) {
        const uint32_t version = ((fixed->high & 0xffff0000) | (fixed->high & 0xff) << 8) << 8;   // 0x05010000 is 5.1
        const auto is_right = [self, version] {
            static const uint32_t OF_TAIWAN[] = {0x4020000, 0x4030000, 0x4040000, 0x5000000, 0x5010000, 0x5020000, 0x6000000}, OF_CHINA[] = {0x4010000, 0x4020000, 0x5030000};
            if (in(self, IS_ANY)) return true;
            const uint32_t language = at(LAYOUT) & 0xffff;
            if (language == TAIWAN)
                for (const uint32_t one : OF_TAIWAN)
                    if (one == version) return true;
            if (language == CHINA)
                for (const uint32_t one : OF_CHINA)
                    if (one == version) return true;
            return false;
        };
        if (is_right()) {
            numbers[0] = (at(LAYOUT) & 0xffff) | version;
            numbers[1] = fixed->low;
        }
    }
    of(0xbce060, about);
    return numbers[which];
}

// ---- 0xb699d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall way_smoothed(uint8_t *self, uint32_t how, void *who) {   // each step by those beside it; the last ends right where it should
    g_repeats_zzzzr++;
    enum : uint32_t { WAY = 0x17c, GOAL = 0x110, SMOOTHS = 0x50, WALKS = 0xe4, IS_GOAL = 2 };
    const auto way = [self] { return in<Steps *>(self, WAY); };
    for (int32_t i = 2; i < way()->many; i++) {
        Step *const step = way()->all + i;
        ask(self, SMOOTHS, step - 2, step - 1, step, how, who);
    }
    Step &last = way()->all[way()->many - 1];
    const uint32_t *const goal = &in(self, GOAL);
    last.from[0] = last.to[0] = goal[0];
    last.from[1] = last.to[1] = goal[2];
    for (uint32_t i = 0; i < 3; i++) last.place[i] = goal[i];
    last.how = IS_GOAL;
    last.height = in(in<void *>(in<void *>(in<void *>(who, WALKS), 4), 0x14), 8);
    Step first(way()->all[0]);
    const auto middle = [&first](uint32_t *to) { ((void(__fastcall *)(uint32_t, uint32_t, uint32_t *, uint32_t *))0xb66910)(first.its[Step::SQUARE_X], first.its[Step::SQUARE_Z], to, to + 1); };
    middle(first.from);
    middle(first.to);
    first.place[0] = first.from[0];
    first.place[1] = 0;
    first.place[2] = first.from[1];
    way()->all[0] = first;
}

// ---- 0x6d5c40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void added(Block &text, const uint16_t *more) {
    uint32_t many = 0;
    while (more[many]) many++;
    room_for(text, text->length + many + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && more[i]; i++) to[i] = more[i];
    to[i] = 0;
    text->length += many;
}
Block *__thiscall kind_words(uint8_t *self, Block *to) {   // what kind a thing is of, and that it is new
    g_repeats_zzzzr++;
    enum : uint32_t { BEFORE = 0x1304c54, KINDS = 0x13060fc, IS_NEW = 0x40, KIND = 0x44, NEW = 0x12f8e70 };
    { const Text none(no_wide_text()); }
    Text all(wide_or_none(at<const uint16_t *>(BEFORE)));
    if (!at(KINDS)) made_in(0x48, 0x6ef4f0, 0u);
    {
        Text kind;
        added(all.block, *tell<const Block *>(0x6f07f0, at<void *>(KINDS), &kind, in(self, KIND)));
    }
    if (self[IS_NEW]) {
        add_letters(all.block, " : ");
        added(all.block, at<const uint16_t *>(NEW));
    }
    *to = all.shared();
    return to;
}

// ---- 0xc39c30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall list_written(uint8_t *self, void *to) {   // its name, then each thing: a number of its own, or its words
    g_repeats_zzzzr++;
    enum : uint32_t { ALL = 4, NUMBER = 0x13e6b44, WORDS = 0x13e6b34 };
    enum Mark : uint32_t { ENDED, HAS_NUMBER, HAS_WORDS, HAS_NAME };
    struct List { uint32_t unknown0; void **all; int32_t many; };
    const auto marked = [to](Mark mark) { tell(0xca55a0, to, (uint32_t)mark); };
    const auto begun = [to, &marked](Mark mark) {
        marked(mark);
        of(0xca5590, to);
    };
    struct Name : Text {
        explicit Name(void *of_what) { tell(0xc38500, of_what, &block); }
    };
    if (Name(self).block->length) {
        begun(HAS_NAME);
        tell(0xca6460, to, Name(self).block->length);
        Name name(self);
        const uint32_t length = name.block->length;
        tell(0xca6050, to, letters_of(name.block), length);
    }
    const auto list = [self] { return in<List *>(self, ALL); };
    for (int32_t i = 0; i < list()->many; i++) {
        const auto part = [&list, i](uint32_t id) {
            void *const thing = list()->all[i];
            return thing ? part_in(thing, id) : nullptr;
        };
        if (uint8_t *const number = part(NUMBER)) {
            begun(HAS_NUMBER);
            tell(0xca55f0, to, in(number, 0));
        } else if (uint8_t *const has = part(WORDS)) {
            Block &words = in<Block>(has, 0);
            begun(HAS_WORDS);
            tell(0xca6460, to, (uint32_t)(uint16_t)words->length);
            const uint32_t length = words->length;
            tell(0xca6050, to, letters_of(words), length);
        }
    }
    marked(ENDED);
}

// ---- 0xb77db0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall way_taken(uint8_t *self, const Step *end, Steps *to, uint8_t is_told) {   // from its end back to its start, each step by the one before it
    g_repeats_zzzzr++;
    enum : uint32_t { TOLD = 0x20, FINDS = 0x28 };
    Step now(*end), wanted;
    const int32_t many = (int32_t)end->its[Step::BEFORE];
    tell(0xb0e0f0, to, many);
    for (int32_t i = (int32_t)end->its[Step::BEFORE]; i >= 1; i--) {
        to->all[i - 1] = now;
        if (i == 1) continue;
        wanted.its[Step::SQUARE_X] = now.its[Step::BEFORE_X];
        wanted.its[Step::SQUARE_Z] = now.its[Step::BEFORE_Z];
        ask(self, FINDS, &wanted, &now);
    }
    if (is_told) ask(self, TOLD, to);
}

// ---- 0x7abef0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall can_reach(uint8_t *self, void *all) {   // enough of the things, from the paths about it; else they are not to be asked for again
    g_repeats_zzzzr++;
    enum Reached : uint32_t { NOT_NOW = 0, IS_REACHED = 1, NEVER = 2 };
    enum : uint32_t { PATHS = 0x130625c, FINDER = 0x1309e20, PLACE = 0x80, GIVEN_UP = 0x50c, HOW_MANY = 0x64, GET = 0x68, THINKS = 0xe0, NOT_FOUND = 0x88, COST_MOST = 10000, PART_SIZE = 0x1c, PART_ENDED = 0x6fd630 };
    struct Goal {
        void *from, *to;
        uint8_t is_a = 0, is_b = 0, how = 0xff;
        uint16_t most = 0xffff;
    };
    struct Way {
        uint8_t *all = nullptr;
        uint32_t many = 0;
        ~Way() {
            if (!all) return;
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, PART_SIZE, in(all - 4, 0), PART_ENDED);
            freed(all - 4);
        }
    };
    const uint32_t place[3] = {in(self, PLACE), in(self, PLACE + 4), in(self, PLACE + 8)};
    if (!at(PATHS)) {
        at<void *>(PATHS) = made_in(0xd0, 0x7232c0, 0u, 0u, 0u);
        made_known(at<void *>(PATHS));
    }
    void *from[3] = {};
    from[0] = tell<void *>(0x71b370, at<void *>(PATHS), place, 0u);
    const uint32_t beside = tell(0x7a6a40, self, &from[1], 0u);
    const uint32_t after = tell(0x7a6a40, self, &from[2], beside);
    const int32_t many = (after != 0) + (beside != 0) + 1;
    if (!from[0] && !from[1] && !from[2]) return NEVER;
    int32_t reached = 0;
    for (int32_t i = 0; i < ask<int32_t>(all, HOW_MANY); i++) {
        void *const thing = ask<void *>(all, GET, i);
        if (!thing) continue;
        for (void *const start : from) {
            if (!start) continue;
            const Goal goal = {start, thing};
            Way way;
            if (!at(FINDER)) at<void *>(FINDER) = made_in(0x10, 0x7e6ea0);
            reached += tell<uint8_t>(0x7e8e40, at<void *>(FINDER), &goal, &way, 0u, (uint32_t)COST_MOST, 1.0f, 0.5f, 1u) != 0;
        }
    }
    if (reached >= (many - 1 > 1 ? many - 1 : 1)) return IS_REACHED;
    bool is_new = true;
    {
        uint32_t its[5];
        in_place::reference_to(its, all);
        for (Node *node = in<Node *>(self, GIVEN_UP); node && node->next && is_new; node = node->next) is_new = in((void *)node->value, 4) != its[1];
        reference_ended(its);
    }
    if (!is_new) return NEVER;
    struct Told { uint32_t what, about[5], none[5]; };
    const auto told = [](uint8_t *area, void *about) {
        Told &its = *(Told *)area;
        in_place::reference_null(its.none);
        in_place::reference_to(its.about, about);
        its.what = NOT_FOUND;
    };
    call_in_place(in(in<void *>(self, 0), THINKS), self, sizeof(Told), told, all);
    return NOT_NOW;
}

// ---- 0x817910 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Side {   // of a square, by the square
    enum : uint32_t { TABLE = 0xf75b08, SQUARE = 0x130b540, ASSIGN = 0x8156c0 };
    Reference it;
    int32_t way = -1;
    explicit Side(void *square) {
        in_place::reference_to((uint32_t *)&it, nullptr);
        it.kind = TABLE;
        it.part = nullptr;
        it.is_known = 1;
        kept_anew<true>((uint8_t *)&it, TABLE, square, ASSIGN);
    }
    Side(const Side &) = delete;
    ~Side() { reference_ended((uint32_t *)&it); }
};
void __fastcall ends_put(uint8_t *self) {   // on a side of its square that is free, and on the one before that
    g_repeats_zzzzr++;
    enum : uint32_t { WHERE = 0x130b530, AT = 0x48, SIDES = 4 };
    void *const square = of<void *>(0x81f040, other<WHERE>(self, AT));
    int32_t side = called<int32_t>(0x4751e0) % (int32_t)SIDES;
    bool is_free = false;
    for (int32_t i = 0; i < (int32_t)SIDES && !is_free; i++) {
        const int32_t one = (i + side) % (int32_t)SIDES;
        if (!tell(0x81fb70, square, one)) continue;
        side = one;
        is_free = true;
    }
    for (int32_t end = 0; end < 2; end++) {
        Side its(square);
        its.way = ((end ? (int32_t)SIDES - 1 : 0) + side) % (int32_t)SIDES;
        tell(0x8211f0, its.it.its<Side::SQUARE>(), its.way, side, self, 0u, 1u);
    }
}

// ---- 0xb00e70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scene_ended(uint8_t *self) {   // what it had changed put back, unless it was let go already
    g_repeats_zzzzr++;
    enum : uint32_t { HEARD_BY = 0xdc, IS_LET_GO = 0x2d1, SETTINGS = 0x10f07b8, KEPT_SETTINGS = 0x150, SETTINGS_SIZE = 0x60, IS_POINTER_KEPT = 0x2e8, POINTER = 0x12f8084, SOUND = 0x48, SOUND_WAS = 0x2e1, SPEED_WAS = 0x2e4, NO_SPEED = 0x16, SPEEDS = 0x1106c48, LIGHTS = 0xe0, LIGHTS_MANY = 16 };
    static const uint32_t TABLES[][2] = {{0, 0xf96fb0}, {4, 0xf96f98}, {0xd4, 0xf96f90}};
    tables_set(self, TABLES);
    if (uint8_t *const by = in<uint8_t *>(self, HEARD_BY)) ask(by + 0xc, 0x20);
    if (!self[IS_LET_GO]) {
        static const uint16_t MADE[] = {0x120, 0x124, 0x128, 0x12c, 0x130, 0x138, 0x134};
        for (const uint32_t offset : MADE) deleted(in<void *>(self, offset));
        for (uint32_t i = 0; i < SETTINGS_SIZE; i++) at<uint32_t[]>(SETTINGS)[i] = in(self, KEPT_SETTINGS + i * 4);
        if (self[IS_POINTER_KEPT]) {
            if (!at(POINTER)) made_in(0x54, 0x659770, 0u);
            if (void *const pointer = at<void *>(POINTER)) tell(0x6595a0, pointer, 3u);
        }
        called(0x642cb0);
        ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(SOUND, self[SOUND_WAS]);
        if (in(self, SPEED_WAS) != NO_SPEED) {
            tell(0x440bf0, at<void *>(SPEEDS), in(self, SPEED_WAS), 1u);
            const float dark[3] = {0.1f, 0.1f, 0.1f};
            tell(0xa62f30, or_made(SKY, 0xa63450), dark);
        }
        for (uint32_t i = 0; i < LIGHTS_MANY; i++) {
            void *&light = in<void *>(self, LIGHTS + i * 4);
            deleted(light);
            light = nullptr;
        }
        uint8_t *const camera = at<uint8_t *>(CAMERA);
        camera[0x674] = 0;
        in<float>(camera, 0x66c) = 0.01f;
        camera[0x66a] = 0;
    }
    of(0xcd2b50, self + 0xd4);
    of(0x6b0ea0, self);
}

// ---- 0x83a550 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lamps_joined(uint8_t *self, int32_t many, void **all) {   // to all that are given, but for a ride's ends
    g_repeats_zzzzr++;
    enum : uint32_t { DESIGN = 0x16c, KIND = 0x48, HAS_ENDS = 0x2b, ITS_NAME = 0x64, FIRST_END = 0x12, LAST_END = 0x13, ITS_DESIGN = 0x9c, IS_ALONE = 0x304 };
    struct Looks {
        void *design;
        uint32_t a, b, wide, high, how, unknown18;
        Looks() { of(0x827510, this); }
    };
    static_assert(sizeof(Looks) == 0x1c);
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const other_one = all[i] ? part_in(all[i], ATTRACTION) : nullptr;
        if (!other_one) continue;
        const auto its_design = [other_one] { return in<void *>(other_one, ITS_DESIGN); };
        const auto design = [self] { return in<void *>(self, DESIGN); };
        if (design() && its_design() && in(design(), KIND) == HAS_ENDS) {
            const char *const its_name = in<const char *>(design(), ITS_NAME);
            const Text name(its_name ? wide_text(its_name) : no_wide_text());
            const bool is_plain = tell<int32_t>(0xbd0960, (void *)&name, "CapObjects", 0u) == -1;
            if (is_plain && (in(its_design(), KIND) == LAST_END || in(its_design(), KIND) == FIRST_END)) continue;
        }
        Looks looks;
        looks.design = design();
        looks.a = of(0x838ac0, self);
        looks.b = of(0x838b60, self);
        looks.how = in(self, 0x18c);
        const auto way = [](void *its) { return in<uint16_t>(its, 8); };
        const uint32_t own = design() ? way(design()) : 0;
        if (own == 1 || own == 2 || own == 6 || own == 8) {
            looks.high = in(self, 0x20c);
            looks.wide = in(self, 0x210);
        } else {
            const uint32_t shown = way(looks.design);
            looks.high = in(self, shown == 3 || shown == 5 || shown == 7 ? 0x188 : 0x17c);
            looks.wide = in(self, 0x1dc);
        }
        if (((uint8_t(__fastcall *)(const Looks *, const void *, uint32_t, uint32_t))0x85eee0)(&looks, other_one + ITS_DESIGN, in(self, 0x308), in(self, 0x30c))) self[IS_ALONE] = 0;
    }
}

// ---- 0xc6bfe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall tree_row_made(uint8_t *self, const Text *name, uint32_t within, uint32_t what, uint8_t *tree) {   // a row that opens, with a column for its name
    g_repeats_zzzzr++;
    enum : uint32_t { ROWS = 0xb0, INDENT = 0xc8, WHAT = 0xd0, TREE = 0xe0, IS_CHANGED = 0x70, WIDE = 0x10 };
    struct Counted { uint32_t table; int32_t holders; void *its; };
    struct List { Node *first; uint32_t none, unknown8; Node *last_next; void *last; uint32_t unknown14; };
    static_assert(offsetof(List, last) == 0x10);
    tell(0xc65f20, self, name, within);
    List &rows = in<List>(self, ROWS);
    rows.unknown8 = rows.unknown14 = rows.none = 0;
    rows.first = (Node *)&rows.last_next;
    rows.last = &rows;
    rows.last_next = nullptr;
    in<float>(self, INDENT) = 0.04f;
    in(self, WHAT) = what;
    in(self, 0) = 0xfb8c30;
    in<uint8_t *>(self, TREE) = tree;
    if (void *const room = memory(0x100)) {
        Counted *const heard = (Counted *)memory(sizeof(Counted));
        if (heard) *heard = {0xfb75bc, 0, self};
        heard->holders++;
        {
            void *const column = made_in(0xf0, 0xc661d0, name, Colour{0xff000000}, 0u);
            Text none;
            tell(0xbd05b0, &none, 0u);
            const uint32_t nowhere[2] = {0, 0};
            tell(0xc69f00, self, tell<void *>(0xc69cf0, room, &none, column, &heard, (uint32_t)WIDE, nowhere, 1.0f, 0u, Colour{0xff202020}, 0u, 1u));
        }
        if (!--heard->holders) deleted(heard);
    } else tell(0xc69f00, self, 0u);
    in<uint8_t *>(self, TREE)[IS_CHANGED] = 1;
    return self;
}

// ---- 0xc045a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall device_made(uint8_t *self, const uint32_t *wanted, uint32_t flags, uint32_t, uint32_t card, void *window) {   // what draws: the best that the card's shaders can do
    g_repeats_zzzzr++;
    enum : uint32_t { MAKER = 4, CARD_CAN = 0x38, MAKE = 0x40, IS_SLOW = 0x13d3170, IS_CORNERS_OWN = 0x13d3171, CHOICE = 0x13d3184, NUMBERS = 0x10f2f6c, NUMBERS_AS = 0x30300, SHADERS = 0x101 };
    enum Flag : uint32_t { IS_WHOLE_SCREEN = 1, IS_BY_CARD = 2 };
    enum Behaviour : uint32_t { BY_MACHINE = 0x22, BY_CARD = 0x52 };
    enum Choice : uint32_t { ANY, PLAIN, OLD_SHADED, SHADED };
    struct Asked { uint32_t wide, high, unknown8, how, unknown10, unknown14; uint8_t is_whole; };
    struct Card { uint32_t unknown0[0x27], corners, unknowna0[9], shader_corners, unknownc8, shader_points, unknownd0[24]; };
    static_assert(sizeof(Asked) == 0x1c && offsetof(Card, corners) == 0x9c && offsetof(Card, shader_corners) == 0xc4 && offsetof(Card, shader_points) == 0xcc);
    enum Corners : uint32_t { TEXTURES = 1, SUNS = 8, LAMPS = 0x10, VIEWER = 0x20 };
    const auto failed = [](uint32_t why) {
        ((void(__cdecl *)(uint32_t))0xc34850)(why);
        return nullptr;
    };
    static const Asked USUAL = {640, 480, 0, 2, 0, 0, 1};
    Asked asked = wanted ? *(const Asked *)wanted : USUAL;
    if (asked.how == 3) asked.how = 2;
    else if (asked.how == 5) asked.how = 8;
    const uint32_t kind = at<uint8_t>(IS_SLOW) ? 2 : 1;
    void *const maker = in<void *>(self, MAKER);
    Card can;
    if (((int32_t(__stdcall *)(void *, uint32_t, uint32_t, Card *))in(in<void *>(maker, 0), CARD_CAN))(maker, card, kind, &can)) return failed(0xfa60a8);
    if (!tell<uint8_t>(0xc03e00, self, card)) return failed(0xfa6048);
    if (!window) window = called<void *>(0xc08130);
    const uint32_t all = SUNS | LAMPS | VIEWER | TEXTURES;
    const uint32_t behaviour = flags & IS_BY_CARD && !at<uint8_t>(IS_CORNERS_OWN) && (can.corners & all) == all ? BY_CARD : BY_MACHINE;
    const bool is_whole = flags & IS_WHOLE_SCREEN;
    uint32_t shows[14];
    tell(is_whole ? 0xc03c60 : 0xc044e0, self, card, window, &asked, shows);
    void *device = nullptr;
    void *const makes = in<void *>(self, MAKER);
    if (((int32_t(__stdcall *)(void *, uint32_t, uint32_t, void *, uint32_t, uint32_t *, void **))in(in<void *>(makes, 0), MAKE))(makes, card, kind, window, behaviour, shows, &device)) return failed(0xfa6024);
    tell(is_whole ? 0xc03d90 : 0xc03d20, self, &asked, card);
    ((void(__cdecl *)(uint32_t, uint32_t))0xdde54d)(at(NUMBERS), NUMBERS_AS);
    uint32_t &choice = at(CHOICE);
    const auto made = [&](void *room, uint32_t by) { return room ? tell<void *>(by, room, self, device, shows, &asked) : nullptr; };
    if ((can.shader_corners & 0xffff) >= SHADERS && (can.shader_points & 0xffff) >= SHADERS) {
        if (choice == ANY || choice == SHADED) {
            choice = SHADED;
            return made(((void *(__fastcall *)(uint32_t))0xc03b90)(0x22a0), 0xc96960);
        }
        if (choice == OLD_SHADED) return made(memory(0x24a0), 0xc77890);
    }
    choice = PLAIN;
    return made(memory(0xaa0), 0xc72410);
}

// ---- 0x535cc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *part_or_none(void *object, uint32_t id) { return object ? part_in(object, id) : nullptr; }
uint32_t group_of(void *who) {   // that somebody goes with
    return part_or_none(who, MEMBER) ? of(0x758b10, part_in(who, MEMBER)) : 0;
}
bool __thiscall line_joined(uint8_t *self, uint8_t *who, uint32_t which, uint8_t *is_ahead) {   // at its end, or by those that they came with, or first of all
    g_repeats_zzzzr++;
    enum : uint32_t { MAY_JOIN = 0x70, IS_FIRST_SERVED = 0x13c, RULES = 0xa8, HOW = 0x30, IS_PAID = 1, HAS_PAID = 0x120, GOES_AHEAD = 0x130abd4 };
    struct Waiting { Node *first; uint32_t unknown4[3]; Node *last; };
    struct Place { Node node; uint32_t *its; };
    *is_ahead = 0;
    const uint32_t group = group_of(who);
    if (!ask<uint8_t>(self, MAY_JOIN, which, group)) return false;
    if (in(in<void *>(self, RULES), HOW) & IS_PAID && !who[HAS_PAID]) return false;
    void *const line = tell<void *>(0x532e30, self, which);
    const auto waiting = [line] { return of<Waiting *>(0x557bc0, line); };
    const auto person = [](Node *node) { return reference((void *)node->value, 0).its<PERSON>(); };
    Node *const made = (Node *)memory(0xc);
    if (made) in<void *>(made, 8) = made_in(0x1c, 0x533210);
    Node *before = waiting()->last;
    if (!ask<uint8_t>(self, IS_FIRST_SERVED)) {
        if (group)
            for (Node *node = waiting()->first; node && node->next; node = node->next) {
                uint8_t *const one = person(node);
                void *const member = part_or_none(one, MEMBER);
                if (!member || of(0x758b10, member) != group) continue;
                before = of<uint8_t *>(0x772b50, (void *)(uintptr_t)group) == who ? node->prev : node;
                break;
            }
        if (uint8_t *const ahead = part_or_none(who, GOES_AHEAD))
            if (tell<uint8_t>(0x7f85f0, ahead, self)) before = (Node *)waiting();
        while (before->next && before->next->next && of(0x7cae40, person(before->next))) before = before->next;
    }
    *is_ahead = before != waiting()->last;
    put_after(before, made);
    if (tell<uint8_t>(0x7ce670, who, made)) return true;
    of(0x5304a0, made);
    if (void *const its = in<void *>(made, 8)) {
        of(0x40f730, its);
        destroyed(its);
    }
    destroyed(made);
    return false;
}

// ---- 0xb14570 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall hunt_goes_on(uint8_t *self, uint32_t) {   // what an animal does next once it has done one thing
    g_repeats_zzzzr++;
    enum : uint32_t { IS_ASKED = 0x40, IS_DONE = 0x41, STATE = 0x78, IS_EATING = 0x7c, PREY = 0x80, PREY_HANDLE = 0x84, KEPT_ANIMAL = 0x13ce74c, KILLED = 0xf97ff0, MAY = 0xc, HUNTED = 5, PLACE = 0x10, NAMES = 0xb8 };
    enum State : uint32_t { NOTHING, BEGINS, STALKS, LOOKS, RESTS, WANDERS, ENDS, CATCHES, EATS, GIVES_UP };
    enum Does : uint8_t { LOOK = 6, BITE = 0xe, EAT = 0xf };
    if (!self[IS_DONE] || self[IS_ASKED]) return;
    const auto animal = [self] { return of<uint8_t *>(0xb7a5a0, self); };
    const auto does = [&animal](void *what) { tell(0xb47380, animal(), what); };
    const auto moves = [](Does what) { return ((void *(__fastcall *)(uint32_t, uint8_t))0xb7e830)(what, 0); };
    const auto becomes = [self](State state, void *about) { tell(0xb13700, self, (uint32_t)state, about); };
    const auto prey = [self] { return part_of(self + PREY_HANDLE, KEPT_ANIMAL); };
    const auto ended = [self] { tell(0xb7aad0, self, 0u); };
    switch (in(self, STATE)) {
    case NOTHING:
    case GIVES_UP:
        self[IS_EATING] = 0;
        return ended();
    case BEGINS: return becomes(STALKS, prey());
    case STALKS: {
        if (!has_object(self + PREY_HANDLE)) return ended();
        uint8_t *const its = prey();
        const uint32_t may = in(in<void *>(its, 0), MAY);
        if (!((uint8_t(__thiscall *)(void *, uint32_t, void *))may)(its, HUNTED, animal())) return ended();
        void *const chase = made_in(0xc8, 0xb1ae90, 0u, 0u, 0u);
        tell(0xb1b140, chase, animal(), its);
        does(chase);
        return becomes(LOOKS, its);
    }
    case LOOKS:
        does(moves(LOOK));
        self[IS_EATING] = 0;
        return becomes(RESTS, nullptr);
    case RESTS:
        if (called<int32_t>(0xddedd7) % 4) return (void)of(0xb13ea0, self);
        if (void *const way = of<void *>(0xb15a30, animal())) does(way);
        return becomes(GIVES_UP, nullptr);
    case WANDERS: {
        alignas(16) uint32_t place[4];
        if (!tell<uint8_t>(0xb12d40, self, place) || !animal()) return ended();
        uint8_t *const its = prey();
        void *walk = memory(0xd0);
        if (walk) {
            const uint32_t where = ask(its, PLACE);
            walk = tell<void *>(0xb29210, walk, 0u, 0u, 0u, animal(), where);
        }
        does(walk);
        self[IS_EATING] = 0;
        of(0xb13ea0, self);
        return;
    }
    case ENDS: return ended();
    case CATCHES: {
        does(moves(BITE));
        of(0xb3c980, animal());
        self[IS_EATING] = 0;
        becomes(EATS, nullptr);
        struct Told { uint32_t who[5], name; };
        const auto told = [](uint8_t *area, void *hunt) {   // the park is told, by the animal's name
            Told &its = *(Told *)area;
            const auto hunter = [hunt] { return of<uint8_t *>(0xb7a5a0, hunt); };
            ask(hunter() + NAMES, 0, &its.name);
            tell(0x40f6e0, its.who, hunter());
        };
        uint8_t *const message = (uint8_t *)(uintptr_t)call_in_place_fast(0x6205a0, KILLED, 0xffffffff, sizeof(Told), told, self);
        void *look = memory(0x158);
        if (look) {
            struct Given { uint32_t a, b, about[5], c; };
            const auto given = [](uint8_t *area, void *hunt) {
                Given &its = *(Given *)area;
                its.a = its.b = its.c = 0;
                tell(0x4caa70, its.about, (uint8_t *)hunt + PREY);
            };
            look = (void *)(uintptr_t)call_in_place(0x6456f0, look, sizeof(Given), given, self);
        }
        in<void *>(message, 0x68) = look;
        if (void *const body = of<void *>(0x44c990, in<void *>(in<void *>(self, PREY_HANDLE), 0xc))) of(0xb12b40, body);
        return;
    }
    case EATS:
        in(animal(), 0xa8) |= 0x10;
        does(moves(EAT));
        self[IS_EATING] = 1;
        return;
    }
}

// ---- 0x496690 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pack_ended(uint8_t *self) {   // a pack of files, that nothing is looked for in any more
    g_repeats_zzzzr++;
    enum : uint32_t { NAME = 0x28, KEPT = 0x2c, LIBRARY = 0x38, OTHER_LIBRARY = 0x70, OTHER_PLACES = 6, LISTED = 0x24, LIST = 0xa8, PATHS = 0xb4, PATHS_MANY = 0xb8, PLACES = 0xbc, ROOM = 0xc0 };
    static const uint32_t TABLES[][2] = {{0, 0xf2ea3c}, {0x20, 0xf2ea34}, {0x24, 0xf2ea30}};
    tables_set(self, TABLES);
    uint8_t *const library = self + LIBRARY;
    ask(library, 8, self + KEPT);
    tell(0xbe8230, called<void *>(0x496040), self + NAME, 0u);
    {
        const FilesHeld held;
        const auto emptied = [](void *one, int32_t place) {
            Source none;
            looks_in(one, place, of<void *>(0xbd9ad0, &none));
        };
        for (int32_t i = 0; i < in<int32_t>(self, PLACES); i++) emptied(library, i);
        for (int32_t i = 0; i < (int32_t)OTHER_PLACES; i++) emptied(self + OTHER_LIBRARY, i);
    }
    for (int32_t i = 0; i < in<int32_t>(self, PATHS_MANY); i++) {
        Block *const path = in<Block **>(self, PATHS)[i];
        if (!path) continue;
        let_go(*path);
        destroyed(path);
    }
    tell(0xbe83b0, self + LIST, self + LISTED);
    static const uint32_t ROOMS[] = {ROOM, PATHS};
    for (const uint32_t offset : ROOMS) {
        if (void *const room = in<void *>(self, offset)) freed(room);
        in(self, offset) = 0;
    }
    of(0xbe88b0, self + LIST);
    of(0xbd99e0, self + OTHER_LIBRARY);
    of(0xbd99e0, library);
    let_go(in<Block>(self, NAME));
    in(self, 0x20) = 0xf2ea14;
    of(0xc21040, self);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6e1b30[] = {0x6a, 0xff, 0x68, 0xa0, 0x4c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::ChoiceHeard", 0x6e1b30, first_0x6e1b30, (&choice_heard), &g_repeats_zzzzr);
static const uint8_t first_0x4f6940[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x88, 0x76, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZR::MovementBegun", 0x4f6940, first_0x4f6940, (&movement_begun), &g_repeats_zzzzr);
static const uint8_t first_0x6e7e10[] = {0x6a, 0xff, 0x68, 0x51, 0x5e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::SumWords", 0x6e7e10, first_0x6e7e10, (&sum_words), &g_repeats_zzzzr);
static const uint8_t first_0x69b230[] = {0x81, 0xec, 0x10, 0x04, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x55, 0x8b, 0xac};
REWRITE("RepeatsZZZZR::TypingVersion", 0x69b230, first_0x69b230, (&typing_version), &g_repeats_zzzzr);
static const uint8_t first_0xb699d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZR::WaySmoothed", 0xb699d0, first_0xb699d0, (&way_smoothed), &g_repeats_zzzzr);
static const uint8_t first_0x6d5c40[] = {0x6a, 0xff, 0x68, 0x7f, 0x31, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::KindWords", 0x6d5c40, first_0x6d5c40, (&kind_words), &g_repeats_zzzzr);
static const uint8_t first_0xc39c30[] = {0x6a, 0xff, 0x68, 0xc0, 0x0f, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::ListWritten", 0xc39c30, first_0xc39c30, (&list_written), &g_repeats_zzzzr);
static const uint8_t first_0xb77db0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZR::WayTaken", 0xb77db0, first_0xb77db0, (&way_taken), &g_repeats_zzzzr);
static const uint8_t first_0x7abef0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf6, 0x67, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZR::CanReach", 0x7abef0, first_0x7abef0, (&can_reach), &g_repeats_zzzzr);
static const uint8_t first_0x817910[] = {0x6a, 0xff, 0x68, 0x60, 0xd6, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::EndsPut", 0x817910, first_0x817910, (&ends_put), &g_repeats_zzzzr);
static const uint8_t first_0xb00e70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x9c, 0xea, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZR::SceneEnded", 0xb00e70, first_0xb00e70, (&scene_ended), &g_repeats_zzzzr);
static const uint8_t first_0x83a550[] = {0x6a, 0xff, 0x68, 0xf3, 0x02, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::LampsJoined", 0x83a550, first_0x83a550, (&lamps_joined), &g_repeats_zzzzr);
static const uint8_t first_0xc6bfe0[] = {0x6a, 0xff, 0x68, 0x98, 0x32, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::TreeRowMade", 0xc6bfe0, first_0xc6bfe0, (&tree_row_made), &g_repeats_zzzzr);
static const uint8_t first_0xc045a0[] = {0x6a, 0xff, 0x68, 0x37, 0xed, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::DeviceMade", 0xc045a0, first_0xc045a0, (&device_made), &g_repeats_zzzzr);
static const uint8_t first_0x535cc0[] = {0x6a, 0xff, 0x68, 0xf6, 0xb2, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::LineJoined", 0x535cc0, first_0x535cc0, (&line_joined), &g_repeats_zzzzr);
static const uint8_t first_0xb14570[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x69, 0x0e, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZR::HuntGoesOn", 0xb14570, first_0xb14570, (&hunt_goes_on), &g_repeats_zzzzr);
static const uint8_t first_0x496690[] = {0x6a, 0xff, 0x68, 0x82, 0xf5, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZR::PackEnded", 0x496690, first_0x496690, (&pack_ended), &g_repeats_zzzzr);
