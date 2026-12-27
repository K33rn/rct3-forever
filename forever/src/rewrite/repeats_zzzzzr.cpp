// More of the kind before: things begun with their parts and told once what they are, films and sounds changed for others, a model's looks, what a texture's name says,
// squares drawn, a map packed, squares numbered, pieces given to a pool, what a person does next, tries one after the other.
#include "drawn_together.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzr;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class R = uint32_t, class... A> R com(void *object, uint32_t slot, A... a) { return ((R(__stdcall *)(void *, A...))in(*(void **)object, slot))(object, a...); }
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
uint8_t *ready(uint8_t *thing) {
    made_known(thing);
    return thing;
}
Block byte_letters(const char *from) { return from ? made_by(0xbcfb10, from) : ((Block(__fastcall *)(uint32_t))0xbd0520)(1); }
void ended_by(uint32_t ender, void *&its) {   // what it has ended, then itself
    void *const gone = its;
    if (!gone) return;
    of(ender, gone);
    destroyed(gone);
}
struct PartOf { uint32_t kind_of, part_at; };
// a class told once what it can be asked for as; its own maker when it is given none
template <uint32_t MANY, class F> void class_told(uint8_t *maker, uint32_t own_maker, const PartOf (&all)[MANY], F after) {
    const bool is_own = !maker;
    if (is_own) maker = at<uint8_t *>(own_maker);
    if (!maker[4]) {
        for (const PartOf &one : all) {
            uint32_t kind[5];
            tell(0xbecc10, maker, tell(0xbeca40, kind, one.kind_of, one.part_at));
            of(0xbec5e0, kind);
        }
        after(maker);
    }
    if (is_own) at<uint8_t *>(own_maker)[4] = 1;
}
void nothing_after(void *) {}
struct Lands {   // the ground: made when first asked for
    static uint8_t *made() {
        enum : uint32_t { ITS = 0x1311650, WIDE = 90 };
        if (!at<void *>(ITS)) {
            if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
            ready(at<uint8_t *>(ITS));
            tell(0x8d41b0, at<void *>(ITS), (uint32_t)WIDE, (uint32_t)WIDE);
        }
        return ready(at<uint8_t *>(ITS));
    }
};
struct Film {   // a picture made from what is played, by its name
    static void *from(const char *name, uint32_t played) {
        enum : uint32_t { LIBRARY = 0x13d0e04 };
        void *const room = memory(0x44);
        if (!room) return nullptr;
        const Text its(made_by(0xbcfb10, name));
        return tell<void *>(0xbe6b70, room, tell(0xbdf160, at<void *>(LIBRARY), &its.block), played);
    }
    static uint32_t **first(void *film) { return in<uint16_t>(film, 0x30) ? *in<uint32_t ***>(film, 0x34) : nullptr; }
    static void ended(void *&film) { ended_by(0xbe69d0, film); }
};

// ---- 0x4dfb10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall graph_about(uint8_t *self, uint8_t *ride, uint8_t is_again) {
    g_repeats_zzzzzr++;
    enum : uint32_t { FIRST = 0x380, SECOND = 0x388, ABOUT = 0x40, BEFORE = 0x210, LIST = 0xc, BEGUN = 0x14, PLACE = 0x60, WHICH = 0x25c, IS_NEW = 0x250, KEEPER = 0x13429a8, NOW = 0x48, NONE = 0x200, HEARS = 0x40 };
    const auto keeper = [] {
        uint8_t *const its = at<uint8_t *>(KEEPER);
        return its ? its : called<uint8_t *>(0xa63450);
    };
    const int32_t &first = in<int32_t>(ride, FIRST), &second = in<int32_t>(ride, SECOND);
    if (first + second <= 0) return;
    kept_anew(self + ABOUT, 0xf348b8, ride, 0x4defc0);
    if (!is_again) {
        uint8_t *const its = keeper();
        in(self, BEFORE) = in(its, NOW) ? in(its, NOW) : (uint32_t)(uintptr_t)(its + NONE);
    }
    static const uint16_t EMPTY[] = {0x220, 0x224, 0x228, 0x230, 0x234, 0x238};
    for (const uint32_t one : EMPTY) in(self, one) = 0;
    in(self, IS_NEW) = 1, in(self, IS_NEW + 4) = 0;
    ask(self + LIST, BEGUN);
    in(keeper(), NOW) = (uint32_t)(uintptr_t)(self + PLACE);
    in(self, IS_NEW + 8) = 0;
    uint32_t &which = in(self, WHICH);
    const bool is_kept = is_again && which < 2 && (which ? second : first) > 0;
    if (!is_kept) {   // the one that has something
        if (second > 0) which = 1;
        else if (first > 0) which = 0;
    }
    uint32_t event[6];
    of(0xcdb780, event);
    tell(0xcdb7b0, event, 0u, 0u);
    ask(self + 4, 0, event);
    ask(keeper() + HEARS, 0, event);
}

// ---- 0x8be890 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pages_drawn(uint8_t *self, uint8_t left, uint8_t top, uint8_t right, uint8_t bottom, uint8_t with_more) {   // the pages of 32 squares that an area is in
    g_repeats_zzzzzr++;
    enum : uint32_t { WIDE = 0x3c, PAGES = 0x40, MORE_MANY = 0x48, PLACED = 0xb8, DRAWS = 0x44, ITS_STATS = 0x1311364, SQUARES = 32 };
    struct Page { uint32_t unknown[3]; void *its; uint32_t unknown10; void **more; uint8_t unknown18[0x1c]; };
    static_assert(sizeof(Page) == 0x34);
    void *const device = at<void *>(DEVICE);
    const float as_it_is[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    const auto drawn = [device](void *const &its) {
        ask(device, DRAWS, its);
        tell(0xcd63a0, (void *)ITS_STATS, its, 0u);
    };
    ask(device, PLACED, 0u, &as_it_is);
    for (int32_t z = top / SQUARES; z <= bottom / (int32_t)SQUARES; z++) {
        const int32_t first = left / SQUARES, last = right / SQUARES;
        const Page *page = in<const Page *>(self, PAGES) + self[WIDE] * z + first;
        for (int32_t x = first; x <= last; x++, page++) {
            if (with_more)
                for (int32_t i = 0; i < in<int32_t>(self, MORE_MANY); i++)
                    if (page->more[i]) drawn(page->more[i]);
            drawn(page->its);
        }
    }
}

// ---- 0x6160d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall pair_begun(uint8_t *self, const Block *name, uint32_t to, uint32_t about, const uint32_t *first, const uint32_t *second, uint8_t is_shown, uint32_t a, uint32_t b) {   // two windows, one with a name
    g_repeats_zzzzzr++;
    enum : uint32_t { FIRST = 0xd4, SECOND = 0xd8, ABOUT = 0xdc, IS_SHOWN = 0xe0, NAME = 0x114, PLACE = 0xe0 };
    tell(0x6af7e0, self, a, b);
    in(self, 0) = 0xf42d10, in(self, 4) = 0xf42cfc;
    for (uint32_t i = 0; i < 2; i++) in<void *>(self, FIRST + i * 4) = made_new(0x118, 0x6ab2a0, 0u, 0u, 0x210u);
    in(self, ABOUT) = about;
    self[IS_SHOWN] = is_shown;
    {
        Text whole_name;
        tell(0x403bb0, (void *)name, &whole_name, to);
        text_shared(in<Block>(in<void *>(self, FIRST), NAME), whole_name.block);
    }
    in(in<void *>(self, FIRST), PLACE) = *first;
    in(in<void *>(self, SECOND), PLACE) = *second;
    return self;
}

// ---- 0x833650 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sheet_chosen(uint8_t *self, uint32_t how) {
    g_repeats_zzzzzr++;
    enum : uint32_t { BY_NAME = 1, NONE = 2, WHICH = 0x1b8, NAME = 0x1b0, INFO = 0x9c, MAKER = 0x1ac, OWNED = 0x84, SHEETS = 0x1106e38, NOW = 0x844, NAMES = 0x84c };
    const auto sheets = [] { return at<uint8_t *>(SHEETS); };
    const auto number = [self]() -> uint32_t {   // (older ones have none)
        const uint8_t *const info = in<uint8_t *>(self, INFO);
        return (int32_t)(in((void *)info, 8) & 0xffff0000) >= 0x20000 ? in((void *)info, 0xe8) : ~0u;
    };
    int32_t &which = in<int32_t>(self, WHICH);
    if (how == NONE) which = -1;
    if (how == BY_NAME) {
        which = tell<int32_t>(0x45ef10, sheets() + NAMES, in(self, NAME), number());
        if (which >= 0) tell(0x82af50, self, tell(0x463530, sheets(), which, number()));
    }
    if (how == NONE || (how == BY_NAME && which != -1)) {
        const uint32_t before = in(sheets(), NOW);
        in<int32_t>(sheets(), NOW) = which;
        tell(0x8335e0, self, 0u);
        in(sheets(), NOW) = before;
        deleted(in<void *>(self, MAKER));
        in<void *>(self, MAKER) = made_new(0x10, 0x828640, which, self);
    }
    uint8_t *const all = sheets();
    of(0x465860, which >= 0 && which < in<int32_t>(all, 0x18) ? in<void **>(all, 0x14)[which] : in<void *>(all, 0x1c));
    if (void *const owned = in<void *>(self, OWNED))
        if (!tell<uint8_t>(0x8655d0, owned, 0u)) tell(0x869890, in<void *>(self, OWNED), 0u, 0u);
}

// ---- 0x50e980 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sound_changed(uint8_t *self, uint32_t what) {   // one of three goes on as another, for what it does now
    g_repeats_zzzzzr++;
    enum : uint32_t { SPEAKER = 0x42c, ONLY = 0x10ee438, PLACE = 0x160, SOUNDS = 0x414, BY_WHAT = 0x4c, KINDS = 0x14, FIRST = 0x390, SECOND = 0x394, THIRD = 0x398, STILL = 0x7d0 };
    void *const speaker = in<void *>(self, SPEAKER);
    if (!speaker) return;
    const auto begun = [self, speaker](int32_t sound) {
        tell(0x869890, speaker, sound, 1u);
        tell(0x860530, in<void *>(self, SPEAKER), self + PLACE);
    };
    if (at<int32_t>(ONLY) >= 0) return begun(at<int32_t>(ONLY));
    if (what >= KINDS) return;
    const int32_t sound = in<int32_t>(in<void *>(self, SOUNDS), BY_WHAT + what * 4);
    const uint32_t channel = what / 4 == 1 ? FIRST : what / 4 == 2 ? SECOND : THIRD;
    int32_t &now = in<int32_t>(self, channel);
    if (sound >= 0) {
        if (now < 0) begun(sound);
        else tell(0x869950, speaker, now, sound);
    } else {
        if (channel == THIRD && (now < 0 || in(self, STILL) || in(self, STILL + 4))) return;
        if (now >= 0) tell(0x865610, speaker, now);
    }
    now = sound;
}

// ---- 0x4d09c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall listener_begun(uint8_t *self, uint32_t is_known) {
    g_repeats_zzzzzr++;
    enum : uint32_t { REFERENCE = 0x38, LIST = 0x64, NONE = ~0u, KNOWN = 0x12f4e54 };
    in(self, 0) = 0xf2694c;
    of(0x4b4740, self + 4);
    static const uint32_t TABLES[][2] = {{4, 0xf331a8}, {0, 0xf33188}, {0xc, 0xf33184}};
    tables_set(self, TABLES);
    in_place::reference_to((uint32_t *)(self + REFERENCE), nullptr);
    in(self, REFERENCE) = 0xf2cd3c;
    in(self, REFERENCE + 0x14) = 0;
    self[REFERENCE + 0x18] = 1;
    self[0x60] = self[0x61] = 0;
    in(self, 0x54) = in(self, 0x58) = NONE;
    Node *const head = (Node *)(self + LIST), *const end = head + 1;
    *head = {end, nullptr, nullptr};
    *end = {nullptr, head, nullptr};
    in(self, 0x7c) = 0;
    in<void *>(self, 0x80) = made_new(0x10, 0x4ccc10, 1u, 0u);
    in<void *>(self, 0x84) = made_new(0x10, 0x4ccc10, 0u, 0u);
    in(self, 0x88) = NONE;
    in<void *>(self, 0x8c) = made_new(0x1a8, 0x501a90);
    for (uint32_t one = 0x90; one <= 0xa0; one += 4) in(self, one) = 0;
    self[0xa4] = 1;
    if (!is_known) at<uint8_t *>(KNOWN)[4] = 1;
    called(0x66ffa0);
    return self;
}

// ---- 0x73d830 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall doing_said(uint8_t *self, Block *to) {   // what a person is doing, in words
    g_repeats_zzzzzr++;
    enum : uint32_t { WAY = 0x190, STEP = 0x194, WITH = 0x1c0, FLAGS = 0x408, GOING = 0xd, STANDING = 0xe };
    enum : uint32_t { ON_THE_WAY = 0x12fe3c4, WAITS = 0x12fdcfc, IS_THERE = 0x12fe610, LEAVES = 0x12fc310, LOOKS = 0x12f8fc0 };
    const uint32_t way = in(self, WAY);
    const int32_t step = in<int32_t>(self, STEP);
    const auto words_at = [to](uint32_t which) {
        *to = wide_or_none(at<const uint16_t *>(which));
        return to;
    };
    if (way == STANDING) return words_at(step < 6 ? ON_THE_WAY : WAITS);
    if (way != GOING) {
        tell(0x7c8b10, self, to);
        return to;
    }
    if (step < 6) return words_at(ON_THE_WAY);
    const bool is_alone = step == 6 ? !in(in<void *>(self, WITH), 0xc) : step <= 8;
    return words_at(!is_alone ? IS_THERE : self[FLAGS] & 1 ? LEAVES : LOOKS);
}

// ---- 0xba26d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall places_opened(uint8_t *self, uint32_t about) {   // by chance, those that may be
    g_repeats_zzzzzr++;
    enum : uint32_t { SHOWN = 0x1342708, IS_HELD = 0xa4, ALL = 0x74, MANY = 0x78, SIZE = 0xb8, ABOUT = 0x5c, WAITS = 0x9c, USED = 0xcc, PLACE = 0x40, OWNER = 0x14, LOOK = 6 };
    if (uint8_t *const shown = *at<uint8_t **>(SHOWN))
        if (shown[IS_HELD]) return;
    const int32_t many = in<int32_t>(self, MANY);
    int32_t *const which = (int32_t *)room_for_many(many * 4);
    float *const chances = (float *)room_for_many(many * 4);
    int32_t opened = 0;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const place = in<uint8_t *>(self, ALL) + i * SIZE;
        if (!place[0]) continue;
        uint8_t *const its = other<0x13d0634>(place, ABOUT);
        if (!its || !tell<uint8_t>(0xba92f0, its, about)) continue;
        in<float>(its, WAITS) = 10;
        const float chance = kept(tell<Exact>(0xb9c020, self, i));
        void *const owner = ask<void *>(its + PLACE, OWNER);
        if (!owner || !of(0xbaf4d0, in<void *>(owner, 0x98))) tell(0xba94c0, its, (uint32_t)LOOK);
        if (!(singleton<Exact>(0x475180) < chance)) continue;
        which[opened] = i;
        chances[opened] = chance;
        opened++;
        in(its, USED) = 0;
    }
    if (opened > 0) tell(0xb9c230, self, which, chances, opened);
    freed(which);
    freed(chances);
}

// ---- 0x42db70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall icon_of(uint8_t *self, uint32_t kind, int32_t number) {   // of one that is built or of one that grows; made when first asked for
    g_repeats_zzzzzr++;
    enum : uint32_t { BUILT = 0x1311614, BUILT_MANY = 0x1311618, GROWN = 0x131161c, GROWN_MANY = 0x1311620, LIST = 0x10, AS_BUILT = 1, AS_GROWN = 2 };
    struct Entry { void *film; uint32_t unknown[4]; };
    struct Icons { void **all; int32_t many; } &icons = *(Icons *)(self + LIST);
    if (!icons.many) {
        tell(0x41ba40, &icons, at(GROWN_MANY) + at(BUILT_MANY));
        for (int32_t i = 0; i < icons.many; i++) icons.all[i] = nullptr;
    }
    if (kind != AS_BUILT && kind != AS_GROWN) return nullptr;
    const bool is_built = kind == AS_BUILT;
    const Entry *const entry = at<const Entry *>(is_built ? BUILT : GROWN) + (uint8_t)number;
    const int32_t place = is_built ? number : at<int32_t>(BUILT_MANY) + number;
    if (!entry || place < 0 || place >= icons.many) return nullptr;
    if (!icons.all[place]) {
        void *const film = memory(0x44);
        if (film) {
            const Text name(made_by(0xbcfb10, "SIOpaque"));
            const uint32_t played = **Film::first(entry->film);
            icons.all[place] = tell<void *>(0xbe6b70, film, tell(0xbdf160, at<void *>(0x13d0e04), &name.block), played);
        } else icons.all[place] = nullptr;
    }
    return icons.all[place];
}

// ---- 0x708ac0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall numbered_begun(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b) {   // the next of all there are
    g_repeats_zzzzzr++;
    enum : uint32_t { MAKER = 0x13061dc, DRAWN = 0x58, NUMBER = 0x60, NAMED = 0x10ec9e8, KIND = 4 };
    struct All { int32_t room; uint8_t **its; int32_t many; } &all = at<All>(0x13061a0);
    tell(0x833a40, self, maker ? maker : at<uint8_t *>(MAKER), a, b);
    tell(0xcd2b30, self + DRAWN, at(NAMED));
    static const uint32_t TABLES[][2] = {{0, 0xf68f80}, {4, 0xf68f7c}, {DRAWN, 0xf68f74}, {0x64, ~0u}};
    tables_set(self, TABLES);
    self[0x68] = self[0x69] = 0xff;
    static const PartOf PARTS[] = {{0x13061cc, 0}, {0x1400128, DRAWN}};
    class_told(maker, MAKER, PARTS, [](uint8_t *told) { ask(told, KIND); });
    if (all.many >= all.room) {
        all.room = all.room * 2 < 0x10 ? 0x10 : all.room * 2;
        uint8_t **const more = (uint8_t **)room_for_many(all.room * 4);
        memcpy(more, all.its, all.many * 4);
        freed(all.its);
        all.its = more;
    }
    in<int32_t>(self, NUMBER) = all.many++;
    all.its[in<int32_t>(self, NUMBER)] = self;
    return self;
}

// ---- 0x761440 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall person_stopped(uint8_t *self) {   // what it was doing given up
    g_repeats_zzzzzr++;
    enum : uint32_t { MAY_STOP = 0x444, WAY = 0x190, STEP = 0x194, WITH = 0x1c0, SEAT = 0x4f0, HELD = 0x4ac, NUMBER = 0x2b8, LEFT = 0x1a4 };
    enum : uint32_t { QUEUES = 0xc, WAITS = 0xf, SITS = 0x10, EATS = 0x11, WAYS_END = 0x15 };
    if (!self[MAY_STOP]) return false;
    const auto object_at = [self](uint32_t where) { return in<void *>(in<void *>(self, where), 0xc); };
    const uint32_t way = in(self, WAY);
    const int32_t step = in<int32_t>(self, STEP);
    const auto otherwise = [self] { return of<uint8_t>(0x7cf960, self) != 0; };
    if (way < QUEUES || way > WAYS_END) return otherwise();
    if (way == QUEUES) {
        void *const with = object_at(WITH);
        if (with && step != 4)
            if (void *const line = of<void *>(0x758150, with)) {
                uint8_t *const its = of<uint8_t *>(0x833850, line);
                if (!(in(its, 0x7c) & 4) || in(its, 0x58) & 1) tell(0x75a550, line, in(self, NUMBER));
            }
    } else if (way == WAITS) {
        void *const with = object_at(WITH);
        if (with && step > 0)
            if (void *const place = of<void *>(0x758110, with)) in(place, 0x5c) = 0;
    } else if (way == SITS) {
        if (object_at(SEAT)) {
            void *const seat = of<void *>(0x758b10, self);
            const uint32_t now = in(self, STEP);
            if (now > 6) return otherwise();
            if (now == 2) tell(0x772c40, seat, self);
            else if (now > 2) of(0x774340, seat);
        }
    } else if (way == EATS) {
        deleted(in<void *>(self, HELD));
        in(self, HELD) = 0;
        if (void *const with = object_at(WITH)) {
            void *const first = of<void *>(0x471be0, with), *const second = of<void *>(0x6647e0, object_at(WITH));
            if (first) tell(0x8b24f0, first, self);
            if (second) of(0x8b6fb0, second);
        }
    }
    tell(0x7cd220, self, 0u, 0u);
    in(self, LEFT) = 0;
    return true;
}

// ---- 0x6e9b80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall tools_told(uint8_t *self, uint32_t what, uint32_t) {
    g_repeats_zzzzzr++;
    enum : uint32_t { BEGINS = 7, BEGINS_AGAIN = 0x11, OPENS = 0x10, SHUTS = 0x12, KEEPER = 0x13060fc, WINDOW = 0x13060d0, TOOLS = 0x18, KIND = 0x44, FIRST_KIND = 0xa };
    const auto kept_ready = [] {
        if (!at(KEEPER)) made_new(0x48, 0x6ef4f0, 0u);
        of(0x6ef470, at<void *>(KEEPER));
    };
    if (what == OPENS) kept_ready();
    else if (what == SHUTS) {
        kept_ready();
        of(0x6e9af0, self - 4);
    } else if (what == BEGINS || what == BEGINS_AGAIN) {
        for (uint32_t i = 0; i < 3; i++)
            if (!in(self, TOOLS + i * 4)) {   // (each puts itself there)
                void *const tool = made_new(0x50, 0x6d59b0, 0u, 0u, 0u, i, 0u);
                in(tool, KIND) = FIRST_KIND + i;
                made_known(tool);
            }
        if (void *const window = at<void *>(WINDOW)) tell(0x6ed2e0, window, 0u);
    }
}

// ---- 0x7ea320 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall map_packed(uint8_t *self) {   // how many squares after each other are the same, along the way that is gone from the first to the last
    g_repeats_zzzzzr++;
    struct Map { uint8_t unknown[4]; uint8_t fourth, fifth, wide, high; const uint8_t *squares; int32_t many; };
    struct Packed { const Map *map; uint8_t high, wide, fourth, fifth, first; uint8_t unknown9[3]; uint32_t *all; int32_t many; } &its = *(Packed *)(self + 0x4e0);
    if (!its.map) return;
    its.high = its.map->high, its.wide = its.map->wide, its.fourth = its.map->fourth, its.fifth = its.map->fifth;
    its.first = its.map->squares[0];
    if (its.many) {
        if (its.all) {
            freed(its.all);
            its.all = nullptr;
        }
        its.many = 0;
    }
    its.all = nullptr;
    const auto put = [&its](uint32_t many) {
        const int32_t place = its.many;
        tell(0x417c20, &its.all, place + 1);
        its.all[place] = many;
    };
    uint8_t wide = its.map->wide, high = its.map->high, x = 0, z = 0, last_x = 0xff, last_z = 0xff, now = its.first;
    uint32_t same = 0, way = 0;
    for (bool is_done = false; !is_done; tell(0x7e9dd0, self, &way, &z, &x, &high, &wide)) {
        if (x == last_x && z == last_z) continue;
        const int32_t place = x * high + z;
        if (place < its.map->many) {
            const uint8_t square = its.map->squares[place];
            if (square == now) same++;
            else {
                put(same);
                now = square;
                same = 1;
            }
        }
        last_x = x, last_z = z;
        if (x >= wide - 1 && z >= high - 1) {
            put(same);
            is_done = true;
        }
    }
}

// ---- 0xc8b8e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall engine_ended(uint8_t *self) {
    g_repeats_zzzzzr++;
    enum : uint32_t { NAMES = 0x1a60, NAMES_MANY = 0x1a64, SCREEN = 0x478, MATERIALS = 0x20f4, MATERIALS_MANY = 0xe3, CARDS = 0x248c, CARDS_MANY = 0x12, CARD_LET_GO = 8, POOL = 0x2480, THINGS = 0x1a48, LAST = 0x448, BASE = 0x210 };
    in(self, 0) = 0xfbed00, in(self, BASE) = 0xfbecf0;
    of(0xc051f0, self);
    for (uint32_t i = 0; i < in(self, NAMES_MANY); i++) destroyed(in<void **>(self, NAMES)[i]);
    of(0xc09020, in<void *>(self, SCREEN));
    for (uint32_t i = 0; i < MATERIALS_MANY; i++) {
        void *&its = in<void *>(self, MATERIALS + i * 4);
        deleted(its);
        its = nullptr;
    }
    for (uint32_t i = 0; i < CARDS_MANY; i++) {
        if (void *const its = in<void **>(self, CARDS)[i]) com(its, CARD_LET_GO);
        in<void **>(self, CARDS)[i] = nullptr;
    }
    freed(in<void *>(self, CARDS));
    const uint32_t each_gone = 0xfba0e8;   // (a class with one function)
    tell(0xbe83b0, self + POOL, &each_gone);
    of(0xbe8870, self + POOL);
    of(0xc072b0, self);
    for (Node *first; (first = in<Node *>(self, THINGS)) && first->next;) deleted(first->value);   // (each takes itself out)
    ended_by(0xbe20e0, in<void *>(self, LAST));
    of(0xc73bd0, self + POOL);
    if (void *const names = in<void *>(self, NAMES)) {
        freed(names);
        in(self, NAMES) = 0;
    }
    of(0xc07750, self);
}

// ---- 0x729850 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall piece_begun(uint8_t *self, uint8_t *maker, const uint8_t *info) {
    g_repeats_zzzzzr++;
    enum : uint32_t { MAKER = 0x13063ac, WINDOW = 8, DRAWN = 0x2c, INFO = 0x3c, IS_HELD = 0x34, MAP = 0x12f468c };
    struct Map { uint8_t unknown[8]; int32_t wide, high; uint16_t *squares; };
    const uint32_t size[2] = {8, 0};
    in(self, 0) = 0xf2694c;
    tell(0x48c9c0, self + WINDOW, self, size);
    of(0x4749d0, self + DRAWN);
    in<uint16_t>(self, 0x32) = 0;
    in(self, 0x38) = 0;
    static const uint32_t TABLES[][2] = {{0, 0xf6a5ec}, {WINDOW, 0xf6a5e0}, {DRAWN, 0xf6a5c4}};
    tables_set(self, TABLES);
    in<const uint8_t *>(self, INFO) = info;
    static const PartOf PARTS[] = {{0x13063c4, 0}, {0x12f4640, WINDOW}, {0x12f007c, DRAWN}};
    class_told(maker, MAKER, PARTS, nothing_after);
    self[IS_HELD] = in<uint8_t *>(self, INFO)[8] != 0;
    of(0x7286f0, self);
    if (uint8_t *const its = in<uint8_t *>(self, INFO)) {   // its square is nobody's from now on
        const int32_t x = in<int32_t>(its, 0xc), z = in<int32_t>(its, 0x10);
        const Map *const kept_map = at<const Map *>(MAP), &map = kept_map ? *kept_map : *called<const Map *>(0x494470);
        if (x >= 0 && x < map.wide && z >= 0 && z < map.high) map.squares[map.wide * z + x] = 0;
    }
    return self;
}

// ---- 0x840450 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall scene_known(uint8_t *self, uint8_t *thing) {   // the squares of a thing's own, made when it is first there
    g_repeats_zzzzzr++;
    enum : uint32_t { SHAPE = 0x9c, NUMBER = 0xc0, SCENES = 0xc4, SQUARES = 0x54, HIGH = 4, WIDE = 5, WINDOWS = 0x1103c58, VIEW = 0x334 };
    struct Scenes { void **all; int32_t many; } &scenes = *(Scenes *)(self + SCENES);
    if (!thing || !in<void *>(thing, SHAPE)) return false;
    const int32_t which = in<int32_t>(*in<void **>(thing, SHAPE), NUMBER);
    if (which < 0) return false;
    const int32_t before = scenes.many;
    if (which >= before) {
        tell(0x8402b0, &scenes, which + 1);
        for (int32_t i = before; i <= which; i++) scenes.all[i] = nullptr;
    }
    if (scenes.all[which]) return true;
    void *const scene = made_new(0x18, 0x86f730, 0u);
    scenes.all[which] = scene;
    const uint8_t *const squares = in<uint8_t *>(Lands::made(), SQUARES);
    tell(0x86f810, scenes.all[which], (uint32_t)squares[HIGH], (uint32_t)squares[WIDE], 2u);
    of(0x6b3d60, in<void *>(at<void *>(WINDOWS), VIEW));
    return true;
}

// ---- 0x6c8460 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall charts_begun(uint8_t *self, uint8_t *maker) {   // the only one there is
    g_repeats_zzzzzr++;
    enum : uint32_t { MAKER = 0x1305e28, ONLY = 0x1305e20, DRAWN = 0x14, NAMED = 0x10ec9e4, LISTENER = 0xd4, EACH = 0x1c, NUMBERS = 0x30 };
    in(self, 0) = 0xf2694c;
    of(0x441030, self + 4);
    tell(0xcd2b30, self + DRAWN, at(NAMED));
    static const uint32_t TABLES[][2] = {{0, 0xf62ab4}, {4, 0xf62ab0}, {DRAWN, 0xf62aa8}};
    tables_set(self, TABLES);
    in<float>(self, 0xd0) = 5;
    uint8_t *const listener = (uint8_t *)memory(0x48);
    if (listener) {
        static const uint32_t ITS_TABLES[][2] = {{0, 0xf62afc}, {4, 0xf62ae8}, {0x20, 0xf62abc}};
        tell(0x63a5b0, listener, 0u);
        tables_set(listener, ITS_TABLES);
    }
    in<uint8_t *>(self, LISTENER) = listener ? listener + 4 : nullptr;
    in(self, 0xd8) = 0;
    static const PartOf PARTS[] = {{0x1400128, DRAWN}};
    class_told(maker, MAKER, PARTS, nothing_after);
    deleted(at<void *>(ONLY));
    at<uint8_t *>(ONLY) = self;
    memset(self + EACH, 0, 5 * 4);
    memset(self + NUMBERS, 0, 5 * 8 * 4);
    return self;
}

// ---- 0x8eb6c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall burst_ended(uint8_t *self, uint32_t which) {   // and what they are of, when no more are
    g_repeats_zzzzzr++;
    struct Group { void *key; uint32_t unknown4; int32_t many; uint32_t unknownc; void *first; int32_t more_many; uint32_t unknown18; void *second, *third; };
    struct Burst {
        uint8_t is_used, is_still, unknown[0x9e];
        Group *of;
        uint8_t unknowna4[8], has_two, has_wide, unknownae[2];
        uint32_t places[0x20];
    };
    static_assert(sizeof(Burst) == 0x130 && offsetof(Burst, of) == 0xa0 && offsetof(Burst, has_two) == 0xac && offsetof(Burst, places) == 0xb0);
    struct Bursts {
        uint8_t unknown[0x118];
        Burst *all;
        uint32_t *unused;
        int32_t used, room, still;
        uint8_t unknown12c[8], is_changed, unknown135[3];
        void **groups;
        uint8_t unknown13c[0x14];
        int32_t groups_many;
        uint8_t unknown154[0x38];
        int32_t two;
        uint8_t unknown190[0x2c];
        int32_t wide;
        void *last;
    } &its = *(Bursts *)self;
    static_assert(offsetof(Bursts, groups) == 0x138 && offsetof(Bursts, groups_many) == 0x150 && offsetof(Bursts, two) == 0x18c && offsetof(Bursts, wide) == 0x1bc);
    const auto burst = [&]() -> Burst & { return its.all[which]; };
    Burst &gone = burst();
    if (gone.is_still) its.still--;
    if (gone.has_wide) its.wide--;
    if (gone.has_two) its.two--;
    const auto land_changed = [&](uint32_t place) {   // (every other word of its places)
        const uint32_t *const at = gone.places + place;
        tell(0x8e7130, self, at[0], at[2], at[4], at[6], 0u);
    };
    if (!gone.is_still) {
        if (gone.has_wide) land_changed(0x10);
        if (!gone.has_two) land_changed(0), land_changed(8);
    }
    Group *const group = gone.of;
    tell(0x8ea590, group, which);
    if (burst().is_used) {
        burst().is_used = 0;
        its.unused[its.room - its.used] = which;
        its.used--;
    }
    if (group->more_many + group->many <= 0) {
        enum : uint32_t { LET_GO = 0xc };
        const uint32_t place = tell(0x8e90e0, self, group->key);
        if (its.last == group->key) {
            ask(its.last, LET_GO);
            its.last = nullptr;
        }
        its.groups[place] = nullptr;
        freed(group->first);
        freed(group->second);
        freed(group->third);
        destroyed(group);
        of(0x8e79f0, &its.groups);
        its.groups_many--;
    }
    its.is_changed = 1;
}

// ---- 0x753b10 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall thing_pooled(uint8_t *self, uint8_t *model, uint32_t about, uint8_t is_still, uint32_t more) {   // each of a model's parts given to the pools they are drawn from
    g_repeats_zzzzzr++;
    enum : uint32_t { LINK = 0x70, ALL = 0x10ef7d8, COLOURS = 0x60, MODEL = 0x90, POOLS = 0x94, ITS_POOLS = 0x98, NUMBERS = 0x9c, ITS_NUMBERS = 0xa0, PARTS_MANY = 0x24, PARTS = 0x28, ROOMS = 0x12f018c, KIND = 0x130bbf8, NO_LOOK = 0x1310e60, USED = 0x10 };
    in(self, 0x10) = about;
    in(self, COLOURS) = in(self, COLOURS + 4) = in(self, COLOURS + 8) = 0;
    self[0x6c] = 0;
    ((Node *)(self + LINK))->value = self;
    self[0x7c] = is_still;
    in(self, 0x80) = more;
    self[0x84] = 0;
    Node *const head = at<Node *>(ALL), *const link = (Node *)(self + LINK);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    in<uint8_t *>(self, MODEL) = model;
    in(self, 0) = 0xf6c0d8;
    for (uint32_t i = 0; i < 3; i++) in(self, COLOURS + i * 4) = i;
    const int32_t many = in<int32_t>(model, PARTS_MANY);
    void *const rooms = in<void *>(at<void *>(ROOMS), 0xbc);
    const uint32_t kind = at(KIND);
    in(self, POOLS) = tell(0x89c760, rooms, many, self + ITS_POOLS);
    in(self, NUMBERS) = tell(0x89c760, rooms, many, self + ITS_NUMBERS);
    const uint64_t time = of<uint64_t>(0x9fccf0, called<void *>(0x425920));
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const part = in<uint8_t **>(in<uint8_t *>(self, MODEL), PARTS)[i];
        void *const look = in<void *>(part, 4) ? in<void *>(part, 4) : at<void *>(NO_LOOK);
        uint32_t colours[3];
        for (uint32_t k = 0; k < 3; k++) colours[k] = in(look, USED) >> k & 1 ? in(self, COLOURS + k * 4) : 0;
        const uint32_t *const drawn = tell<const uint32_t *>(0x89c780, rooms, look, in(part, 8), colours, 0u);
        const auto pool_of = (void *(__thiscall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0x856350;
        in<void **>(self, POOLS)[i] = pool_of(kind, 1, 0, *drawn, in(part, 0x14), 0, 0, 0);
        in<uint32_t *>(self, NUMBERS)[i] = tell(0x854a20, in<void **>(self, POOLS)[i], (uint32_t)time, (uint32_t)(time >> 32), 0u);
    }
    return self;
}

// ---- 0x991000 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall music_named(uint8_t *self, const Block *name) {
    g_repeats_zzzzzr++;
    enum : uint32_t { IS_READ = 0x90, IS_LIST = 0xfc, NAME = 0xf0, ENDS = 0x114, PLAYS = 0x118, IS_SILENT = 0x11c, PLAYER = 0x94, PLACE = 0x130, HEARS = 0x40, SOUND = 0x10 };
    const auto let_off = [self](uint32_t which) {
        if (uint8_t *const its = in<uint8_t *>(self, which)) of(0x475ba0, in<void *>(its, SOUND));
        tell(0x53dcc0, called<void *>(0x5435a0), in(self, which));
    };
    self[IS_READ] = 0;
    self[IS_SILENT] = 1;
    if (self[IS_LIST]) {
        of(0x9890c0, self);
        text_shared(in<Block>(self, NAME), *name);
        of(0x98e070, self);
    } else {
        let_off(ENDS);
        in(self, ENDS) = 0;
        text_shared(in<Block>(self, NAME), *name);
    }
    let_off(PLAYS);
    if (in(self, PLAYER)) {
        uint8_t *const its = tell<uint8_t *>(0x5405c0, called<void *>(0x5435a0), self + NAME, self + PLACE, 0u, 0u, 1u, 1u);
        in<uint8_t *>(self, PLAYS) = its;
        if (its) {
            in(its, 0x38) = 0;
            in<float>(its, 0x30) = 10;
            in<float>(its, 0x34) = 200;
            in(self, 0x120) = 0;
            tell(0x476320, in<void *>(its, SOUND), self + HEARS);
            tell(0x99c800, in<void *>(self, PLAYER), in(self, PLAYS));
            self[IS_SILENT] = 0;
        }
    }
    tell(0x991190, self, in(self, PLAYER));
}

// ---- 0xcec310 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct CopyShapes { struct One { uint32_t unknown[2], many, unknownc; } *all; int32_t many; };
void __thiscall copy_list_begun(uint8_t *self, uint32_t pool, uint8_t *model, uint32_t which, const uint32_t *colours, uint32_t more, const CopyShapes *shapes) {   // how it is drawn is by what its texture is named
    g_repeats_zzzzzr++;
    enum : uint32_t { PARTS = 0x28, NO_LOOK = 0x1310e60, NONE = ~0u, MANY_TRIANGLES = 75, AS_CUT = 1, AS_GLASS = 2 };
    in(self, 0) = pool;
    in<uint8_t *>(self, 4) = model;
    in(self, 8) = which;
    uint8_t *&part = in<uint8_t *>(self, 0xc);
    part = in<uint8_t **>(model, PARTS)[which];
    in<const CopyShapes *>(self, 0x1c) = shapes;
    in(self, 0x20) = shapes->all[shapes->many - 1].many;
    void *const room = memory(4);
    if (room) tell(0xcc1f30, room, in(part, 4) ? in(part, 4) : at(NO_LOOK), in(part, 8), colours[0], colours[1], colours[2], more);
    in(self, 0x10) = room ? (uint32_t)(uintptr_t)room : 0;
    Text name;
    tell(0xbcfef0, &name.block, in<uint8_t *>(part, 8) + 8);
    const auto has = [&name](const char *word) { return tell(0xbd0960, &name.block, word, 0u) != NONE; };
    if (has("AlphaMask")) in(self, 0x14) = AS_CUT;
    else if (has("Alpha") || has("Glass")) in(self, 0x14) = AS_GLASS;
    if (has("Reflection") || has("Glass") || has("Chrome")) self[0x18] = 1;
    self[0x24] = in<int32_t>(part, 0x1c) / 3 > (int32_t)MANY_TRIANGLES;
}

// ---- 0x98e350 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall end_told(uint8_t *self, uint32_t *to) {   // where the last that is shown is, or else where it was put
    g_repeats_zzzzzr++;
    enum : uint32_t { ALL = 0x104, MANY = 0x108, FINDER = 0x140, PLACE = 0x130, SIZE = 0x20 };
    struct Entry { uint8_t unknown[0x40], is_shown, unknown41[7]; uint8_t *first; uint32_t second, third, unknown54; };
    static_assert(sizeof(Entry) == 0x58 && offsetof(Entry, first) == 0x48);
    void *&finder = in<void *>(self, FINDER);
    if (!finder) {
        const int32_t last = in<int32_t>(self, MANY) - 1;
        int32_t which = last;
        while (which >= 0 && !in<const Entry *>(self, ALL)[which].is_shown) which--;
        if (which < 0) which = last;
        if (which >= 0) {
            const Entry &its = in<const Entry *>(self, ALL)[which];
            if (its.first) finder = made_new(SIZE, 0x98b000, in(its.first, 0xcc));
            else if (its.second) finder = made_new(SIZE, 0x98b0e0, its.second);
            else if (its.third) finder = made_new(SIZE, 0x98b1b0, its.third);
        }
    }
    if (finder && tell<uint8_t>(0x98b280, finder, to)) return true;
    ended_by(0x40f730, finder);
    finder = nullptr;
    memcpy(to, self + PLACE, 12);
    return false;
}

// ---- 0x46b5a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall film_followed(uint8_t *self) {   // its picture is of what it plays now
    g_repeats_zzzzzr++;
    enum : uint32_t { PLAYER = 0x1c, FILM = 0x20, SIZE = 0x24, IS_ON = 0x1c, NOW = 0x18, LET_GO = 8, SIZE_TOLD = 0x2c };
    void *&film = in<void *>(self, FILM);
    void *&player = in<void *>(self, PLAYER);
    const auto film_gone = [&film] {
        if (!film) return;
        Film::ended(film);
        film = nullptr;
    };
    if (!player) return film_gone();
    if (!ask(player, IS_ON)) {
        film_gone();
        ask(player, LET_GO);
        player = nullptr;
        in(self, 0x10) = in(self, 0x14) = 0;
        return;
    }
    const uint32_t now = ask(player, NOW);
    if (film && **Film::first(film) != now) film_gone();
    if (film) return;
    film = Film::from("MoviePlayback", now);
    ask(player, SIZE_TOLD, self + SIZE);
}

// ---- 0x713f10 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall act_gone_on(uint8_t *self, uint8_t *act) {   // each thing tried in turn until one goes
    g_repeats_zzzzzr++;
    enum : uint32_t { HOW = 0xc, STEP = 0x24, WHICH = 0x28, NUMBER = 0x2c, NUMBERS = 0x16c, IS_QUICK = 0x1306224 };
    enum : uint32_t { TO_FIRST, TO_SECOND, TO_THIRD, FIRST, SECOND, THIRD };
    enum : uint32_t { AT_ONCE, WAITING, FIXED };
    uint32_t &how = in(act, HOW), &step = in(act, STEP);
    const auto goes = [act] { return tell<uint8_t>(0x713180, act, (uint32_t)at<uint8_t>(IS_QUICK)) != 0; };
    const auto now = [&](uint32_t next) {
        if (how != FIXED) how = next;
    };
    if (how != AT_ONCE && at<uint8_t>(IS_QUICK)) {
        step = FIRST;
        now(AT_ONCE);
        if (goes()) return true;
    }
    if (step == TO_SECOND) {
        step = SECOND;
        if (goes()) return true;
    }
    if (step == TO_THIRD) {
        step = THIRD;
        if (goes()) return true;
    }
    if (step == THIRD || step == SECOND) {
        if (tell<uint8_t>(0x713810, self, act)) {
            step = FIRST;
            now(AT_ONCE);
        }
        if (goes()) return true;
        step = TO_FIRST;
        now(WAITING);
        return goes();
    }
    if (step == FIRST) {
        now(WAITING);
        in(act, NUMBER) = in(self, NUMBERS + in(act, WHICH) * 12);
        step = TO_FIRST;
    }
    if (step != TO_FIRST) return false;
    if (goes()) return true;
    now(WAITING);
    step = SECOND;
    if (goes()) return true;
    step = TO_SECOND;
    return goes();
}

// ---- 0xcd8520 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall skin_drawn(uint8_t *self, void *device, uint32_t view, uint8_t is_set) {   // where its first bone is
    g_repeats_zzzzzr++;
    enum : uint32_t { MODEL = 8, LOOKS = 0x1400160, LOOKS_STATE = 0x1400304, IS_OLD = 2, CHOSEN = 0xc, PLACE = 0x10, COUNT = 0x14, BONES_MANY = 0xbc, BONES = 0xc0, STATS_AT = 0x1400318 };
    struct Bone { uint8_t unknown[0x50]; uint8_t is_done, unknown51[3]; Bone *next; uint8_t unknown58[0x68]; uint32_t place[16]; uint8_t first[0x40], second[0x40]; };
    static_assert(offsetof(Bone, place) == 0xc0 && offsetof(Bone, second) == 0x140);
    if (!in(self, MODEL)) return;
    if (!device) device = at<void *>(DEVICE);
    if (!is_set) {
        if (at<uint8_t>(LOOKS_STATE) & IS_OLD) of(0xcd69c0, (void *)LOOKS);
        void *const model = in<void *>(self, MODEL);
        const uint32_t key = model ? in(in<void *>(model, 0x10), 0xc) : 0;
        uint32_t wanted[4];
        const uint32_t looks_for = in(at<void *>(LOOKS), CHOSEN), its = tell(0xcd8060, self, wanted);
        if (!((uint8_t(__thiscall *)(void *, uint32_t, uint32_t))looks_for)((void *)LOOKS, its, key)) return;
    }
    Bone *bone = in(self, BONES_MANY) > 1 ? in<Bone **>(self, BONES)[1] : nullptr;
    if (bone && !(bone->is_done & 2))
        for (Bone *one = bone;;) {
            one->is_done |= 2;
            tell(0xc21380, one->first, 1u);
            tell(0xc21380, one->second, 1u);
            one = one->next;
            if (!one || one->is_done & 0x32) break;
        }
    in(self, COUNT)++;
    memcpy(in<void *>(self, PLACE), bone->place, sizeof bone->place);   // (there is always one)
    of(0xc2cb20, self);
    tell(0xc2e8c0, self, device, view, 0u, ~0u);
    tell(0xcd6470, (void *)STATS_AT, self);
}

// ---- 0x971700 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sprites_drawn(uint8_t *self, int32_t first, int32_t end) {   // those after each other that have the same look
    g_repeats_zzzzzr++;
    struct Kind { uint8_t unknown[0x58]; uint32_t mesh, place; uint8_t unknown60[0x58]; uint32_t texture, unknownbc, look; uint8_t unknownc4[0xc]; };
    static_assert(sizeof(Kind) == 0xd0 && offsetof(Kind, texture) == 0xb8 && offsetof(Kind, look) == 0xc0);
    struct Entry { uint32_t kind, unknown; };
    enum : uint32_t { KINDS = 0, SEEN = 0xc, ENTRIES = 0x90, MESHES = 0x98, PLACES = 0x9c, ROOM = 0xa0, MORE = 0x80, DRAWS_WITH = 0xac, ITS_STATS = 0x1408b88 };
    void *const device = at<void *>(DEVICE);
    const auto kind_at = [self](int32_t i) -> const Kind & { return in<const Kind *>(self, KINDS)[in<const Entry *>(self, ENTRIES)[i].kind]; };
    const int32_t many = end - first;
    const Kind &its = kind_at(first);
    const uint32_t colour = (uint32_t)whole((Exact)in<float>(self, SEEN) * at<const float>(0xf264c0)) << 24 | 0xffffff, look = its.look, one = 1, other_one = 1;
    const uint32_t *const c = &colour;
    uint32_t state[8];
    const uint32_t begun = tell(0x5bab50, state, &look, &one, &other_one, c, c, c, c, c, c, c, c, c, c, c, c, c);
    ask(device, DRAWS_WITH, its.texture, begun);
    of(0xcd6480, (void *)ITS_STATS);
    uint32_t *&meshes = in<uint32_t *>(self, MESHES), *&places = in<uint32_t *>(self, PLACES);
    int32_t &room = in<int32_t>(self, ROOM);
    if (many > room) {
        freed(meshes);
        freed(places);
        room = many + MORE;
        meshes = (uint32_t *)room_for_many(room * 4);
        places = (uint32_t *)room_for_many(room * 4);
    }
    for (int32_t i = 0; i < many; i++) {
        meshes[i] = kind_at(first + i).mesh;
        places[i] = kind_at(first + i).place;
    }
    tell(0xce91c0, called<void *>(0xce7cc0), meshes, places, many);
}

// ---- 0x7a8da0 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall thought_begun(uint8_t *self, uint8_t *about, uint32_t which) {   // once for each that it may be about
    g_repeats_zzzzzr++;
    enum : uint32_t { NONE = 0x38, IS_ON = 0x29c, LIST = 0x50c, HANDLE = 4, WAITS = 30 };
    struct Thoughts { uint32_t unknown; void *about; uint32_t unknown8[3], begun; int32_t left[NONE]; };
    static_assert(sizeof(Thoughts) == 0xf8 && offsetof(Thoughts, begun) == 0x14);
    if (which == NONE || !self[IS_ON]) return false;
    const auto told = [which](void *reference) { ((void(__fastcall *)(uint32_t, void *))0x7adde0)(which, reference); };
    void *const handle = in<void *>(about, HANDLE);
    if (!in(handle, 0xc)) {   // (about nobody)
        uint32_t myself[5];
        tell(0x40f6e0, myself, self);
        told(myself);
        of(0x40f730, myself);
        return true;
    }
    Node *&list = in<Node *>(self, LIST);
    for (Node *node = list; node && node->next; node = node->next) {
        Thoughts &its = *(Thoughts *)node->value;
        if (its.about != handle) continue;
        const uint32_t bit = 1u << (which & 31);
        if (its.begun & bit) return false;
        its.begun |= bit;
        its.left[which] = WAITS;
        told(about);
        return true;
    }
    Node *const node = (Node *)memory(sizeof(Node));
    if (node) node->value = made_new(0xf4, 0x7a7040, about, which);
    Node *const first = list;   // (it goes before)
    node->prev = first->prev;
    first->prev->next = node;
    node->next = first;
    first->prev = node;
    told(about);
    return true;
}

// ---- 0xbe3820 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall scene_taken_out(uint8_t *self, uint8_t *scene, uint32_t more) {
    g_repeats_zzzzzr++;
    enum : uint32_t { LIBRARY = 4, NAMES = 0x64, THINGS = 0x7c, SCENES = 0x13c };
    called(0xbcdf80);
    if (in(self, LIBRARY)) each_value(in<Node *>(scene, NAMES), [self](uint8_t *its) { tell(0xc4da10, in<void *>(self, LIBRARY), in(its, 0x10), in(its, 0x14)); });
    each_value(in<Node *>(scene, THINGS), [self](uint8_t *its) {
        void *const with = in<void *>(its, 0x18);
        const uint32_t about = with ? in(with, 8) : 0;
        const Text name(byte_letters(in<const char *>(its, 0x10)));
        tell(0xbe0190, self, &name.block, (uint32_t)in<uint16_t>(in<void *>(its, 0x14), 2), about);
    });
    each_value(in<Node *>(scene, SCENES), [self, more](uint8_t *its) { tell(0xbe3740, self, its, more); });
    called(0xbcdf80);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4dfb10[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x08, 0x5b, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::GraphAbout", 0x4dfb10, first_0x4dfb10, (&graph_about), &g_repeats_zzzzzr);
static const uint8_t first_0x8be890[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x0f, 0xb6, 0x45, 0x14, 0x53};
REWRITE("RepeatsZZZZZR::PagesDrawn", 0x8be890, first_0x8be890, (&pages_drawn), &g_repeats_zzzzzr);
static const uint8_t first_0x6160d0[] = {0x6a, 0xff, 0x68, 0x86, 0xaf, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::PairBegun", 0x6160d0, first_0x6160d0, (&pair_begun), &g_repeats_zzzzzr);
static const uint8_t first_0x833650[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x1b, 0xfb, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::SheetChosen", 0x833650, first_0x833650, (&sheet_chosen), &g_repeats_zzzzzr);
static const uint8_t first_0x50e980[] = {0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x2c, 0x04, 0x00, 0x00, 0x85, 0xc9, 0x0f, 0x84, 0x97};
REWRITE("RepeatsZZZZZR::SoundChanged", 0x50e980, first_0x50e980, (&sound_changed), &g_repeats_zzzzzr);
static const uint8_t first_0x4d09c0[] = {0x6a, 0xff, 0x68, 0xad, 0x3f, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::ListenerBegun", 0x4d09c0, first_0x4d09c0, (&listener_begun), &g_repeats_zzzzzr);
static const uint8_t first_0x73d830[] = {0x6a, 0xff, 0x68, 0xf2, 0xdb, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::DoingSaid", 0x73d830, first_0x73d830, (&doing_said), &g_repeats_zzzzzr);
static const uint8_t first_0xba26d0[] = {0x83, 0xec, 0x20, 0xa1, 0x08, 0x27, 0x34, 0x01, 0x8b, 0x00, 0x55, 0x57, 0x33, 0xed};
REWRITE("RepeatsZZZZZR::PlacesOpened", 0xba26d0, first_0xba26d0, (&places_opened), &g_repeats_zzzzzr);
static const uint8_t first_0x42db70[] = {0x6a, 0xff, 0x68, 0x6f, 0x7e, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::IconOf", 0x42db70, first_0x42db70, (&icon_of), &g_repeats_zzzzzr);
static const uint8_t first_0x708ac0[] = {0x6a, 0xff, 0x68, 0x43, 0x9d, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::NumberedBegun", 0x708ac0, first_0x708ac0, (&numbered_begun), &g_repeats_zzzzzr);
static const uint8_t first_0x761440[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x44, 0x04, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x04, 0x32};
REWRITE("RepeatsZZZZZR::PersonStopped", 0x761440, first_0x761440, (&person_stopped), &g_repeats_zzzzzr);
static const uint8_t first_0x6e9b80[] = {0x6a, 0xff, 0x68, 0xa1, 0x65, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::ToolsTold", 0x6e9b80, first_0x6e9b80, (&tools_told), &g_repeats_zzzzzr);
static const uint8_t first_0x7ea320[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xe0, 0x04, 0x00, 0x00, 0x57, 0x33};
REWRITE("RepeatsZZZZZR::MapPacked", 0x7ea320, first_0x7ea320, (&map_packed), &g_repeats_zzzzzr);
static const uint8_t first_0xc8b8e0[] = {0x6a, 0xff, 0x68, 0xd4, 0x43, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::EngineEnded", 0xc8b8e0, first_0xc8b8e0, (&engine_ended), &g_repeats_zzzzzr);
static const uint8_t first_0x729850[] = {0x6a, 0xff, 0x68, 0xd6, 0xc2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::PieceBegun", 0x729850, first_0x729850, (&piece_begun), &g_repeats_zzzzzr);
static const uint8_t first_0x840450[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x56, 0x08, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::SceneKnown", 0x840450, first_0x840450, (&scene_known), &g_repeats_zzzzzr);
static const uint8_t first_0x6c8460[] = {0x6a, 0xff, 0x68, 0xd1, 0x12, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::ChartsBegun", 0x6c8460, first_0x6c8460, (&charts_begun), &g_repeats_zzzzzr);
static const uint8_t first_0x8eb6c0[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x0c, 0x8b, 0xdd, 0x69, 0xdb, 0x30, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZZR::BurstEnded", 0x8eb6c0, first_0x8eb6c0, (&burst_ended), &g_repeats_zzzzzr);
static const uint8_t first_0x753b10[] = {0x6a, 0xff, 0x68, 0x28, 0xfc, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::ThingPooled", 0x753b10, first_0x753b10, (&thing_pooled), &g_repeats_zzzzzr);
static const uint8_t first_0x991000[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xfc, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57};
REWRITE("RepeatsZZZZZR::MusicNamed", 0x991000, first_0x991000, (&music_named), &g_repeats_zzzzzr);
static const uint8_t first_0xcec310[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xa3, 0x76, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::CopyListBegun", 0xcec310, first_0xcec310, (&copy_list_begun), &g_repeats_zzzzzr);
static const uint8_t first_0x98e350[] = {0x6a, 0xff, 0x68, 0x41, 0xe1, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::EndTold", 0x98e350, first_0x98e350, (&end_told), &g_repeats_zzzzzr);
static const uint8_t first_0x46b5a0[] = {0x6a, 0xff, 0x68, 0x3f, 0xc8, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::FilmFollowed", 0x46b5a0, first_0x46b5a0, (&film_followed), &g_repeats_zzzzzr);
static const uint8_t first_0x713f10[] = {0x53, 0x56, 0x8b, 0x74, 0x24, 0x0c, 0x8b, 0x46, 0x0c, 0x33, 0xdb, 0x3b, 0xc3, 0x57};
REWRITE("RepeatsZZZZZR::ActGoneOn", 0x713f10, first_0x713f10, (&act_gone_on), &g_repeats_zzzzzr);
static const uint8_t first_0xcd8520[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZR::SkinDrawn", 0xcd8520, first_0xcd8520, (&skin_drawn), &g_repeats_zzzzzr);
static const uint8_t first_0x971700[] = {0x83, 0xec, 0x34, 0x8b, 0x44, 0x24, 0x38, 0x53, 0x8b, 0x5c, 0x24, 0x40, 0x55, 0x56};
REWRITE("RepeatsZZZZZR::SpritesDrawn", 0x971700, first_0x971700, (&sprites_drawn), &g_repeats_zzzzzr);
static const uint8_t first_0x7a8da0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x93, 0x64, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::ThoughtBegun", 0x7a8da0, first_0x7a8da0, (&thought_begun), &g_repeats_zzzzzr);
static const uint8_t first_0xbe3820[] = {0x6a, 0xff, 0x68, 0x23, 0xe0, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZR::SceneTakenOut", 0xbe3820, first_0xbe3820, (&scene_taken_out), &g_repeats_zzzzzr);
