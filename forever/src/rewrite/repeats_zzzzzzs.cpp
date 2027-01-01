// An animal born, a guest who watches somebody, a ride's cars from one thing to the next, the windows of a bin and of the styles, what a guest
// buys, what a group and each of its guests do next, a piece of scenery in the ground, the window of shots, a keeper at work (tested by tools/equiv/tests/repeats_zzzzzzs.inc).
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "sound_begun.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzs;

void does(void *person, uint32_t what, uint32_t how) { tell(0x7cd220, person, what, how); }
struct Point { uint32_t x; float y, z; };
void move_again(void *who) {   // from its start, when it has come to its end
    enum : uint32_t { MOVES = 0xb8, MOVED_FOR = 0xbc, TIMES = 0xfc35d8 };
    const float time = at<float>(TIMES + in(who, MOVES) * 4);
    float &moved = in<float>(who, MOVED_FOR);
    if (!(moved >= time)) return;
    const float times = kept(below(kept((Exact)moved / time + 9.99999975e-05f)));
    moved = kept(moved - (Exact)times * time);
}
template <class F> uint8_t *sound_named(const char *name, const uint8_t *place, F what) {   // one that is heard from there
    uint8_t *sound = nullptr;
    if (void *const room = memory(SOUND_SIZE)) {
        const uint32_t which = what();
        const Point from = {in((void *)place, 0), in<float>((void *)place, 4), in<float>((void *)place, 8)};
        const float still[3] = {0, 0, 0};
        sound = tell<uint8_t *>(0x47d160, room, 0u, 0u, which, &from, still, 0u);
    }
    const Text its(wide_text(name));
    text_shared(in<Block>(sound, 0x44), its.block);
    return sound;
}
void heard_as_far_as(uint8_t *sound, float least, float most) {
    in<float>(in<void *>(sound, SOUND_ITS), 0x80) = least;
    in<float>(in<void *>(sound, SOUND_ITS), 0x84) = most;
}
void reference_lent(uint8_t *to, const uint32_t *from) {   // for a function that lets it go
    uint8_t *const handle = (uint8_t *)(uintptr_t)from[1];
    in(to, 0) = 0xf26ae0;
    in<void *>(to, 0x10) = to;
    in(handle, 8)++;
    in<void *>(to, 4) = handle;
    Node *const link = (Node *)(to + 8), *const head = in<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
}
struct Named : Found {
    const void *found;
    explicit Named(const char *name) { found = tell<const void *>(0x4040f0, this, name, (uint32_t)TEXTS, 1u); }
};
struct Titled {   // what a window is called: after whose it is
    Text own_name;
    const Block *title;
    Titled(uint32_t own, Block *name) {
        if (!name) {
            tell(0x41c740, &own_name, at(own));
            title = &own_name.block;
            return;
        }
        const char *const scope = *(const char *const *)(at<const uint8_t *>(own) + 8);
        const Text first(scope ? wide_text(scope) : no_wide_text());
        struct WithMark : Text {
            explicit WithMark(const Text &first) { tell(0x403be0, (void *)&first, this, words(0xf2738c)); }
        } const marked(first);
        struct Joined : Text {
            Joined(const Text &first, const Block *second) { tell(0x403bb0, (void *)&first, this, second); }
        } const full(marked, name);
        text_shared(*name, full.block);
        title = name;
    }
};
struct Size { float wide, high; };
const Size &size_of(void *window, Size &room) { return *ask<const Size *>(window, 0x20, &room); }
void placed_in(void *window, void *in_it, const Rect &where) { tell(0x6b1640, window, 6u, in_it, &where); }
void grown(void *window) {   // as large as it should be
    Size room;
    const Size &its = size_of(window, room);
    const Rect where = {in<float>(window, X0), in<float>(window, Y0), kept((Exact)in<float>(window, X0) + its.wide), kept((Exact)in<float>(window, Y0) + its.high)};
    tell(0x6afaf0, window, &where);
}

// ---- 0xb41870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void appended(Block &text, const char *more) {
    const uint32_t many = __builtin_strlen(more);
    room_for(text, text->length + many + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && more[i]; i++) to[i] = (uint8_t)more[i];
    to[i] = 0;
    text->length += many;
}
uint8_t *__fastcall animal_born(uint8_t *mother, uint8_t *father) {
    g_repeats_zzzzzzs++;
    enum : uint32_t { KIND = 0x13ce94c, SPECIES = 0x13cea98, KIND_REF = 0x40, SPECIES_REF = 0x238, FEMALE_AT = 2, MALE_AT = 3, SHOWN = 0xfe, HOME = 0x114, HOME_CLASS = 0xf992f0, HOME_KEPT = 0xb36950 };
    enum : uint32_t { AGE = 0xa4, IS_YOUNG = 0xa8, LOOKS = 0xe8, NAME = 0x104, SURNAME = 0x10c, NAMED_FOR = 0x110, NEXT_YOUNG = 0x22c, GROWN = 2 };
    const uint32_t sex = luck() < 0.5f ? FEMALE_AT : MALE_AT;
    uint8_t *const young = ((uint8_t * (__fastcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xb415f0)(other<KIND>(mother, KIND_REF), sex, 0, 0, 1);
    if (young[SHOWN]) {
        young[SHOWN] = 0;
        of(0xb39260, young);
    }
    static const uint8_t TRAITS[] = {0xec, 0xd8, 0xdc, 0xe0, 0xe4};
    void *home;
    if (father) {   // (each from one of the two)
        const auto from_either = [=](uint32_t trait) {
            const uint32_t hers = in(mother, trait), his = in(father, trait);
            return luck() < 0.5f ? his : hers;
        };
        for (uint8_t trait : TRAITS) in(young, trait) = from_either(trait);
        in(young, LOOKS) = ((uint32_t(__fastcall *)(uint32_t))0xb346b0)(from_either(LOOKS));
        home = ((void *(__fastcall *)(void *, void *, void *))0xb557d0)(young, mother, father);
    } else {
        for (uint8_t trait : TRAITS) in(young, trait) = in(mother, trait);
        in(young, LOOKS) = ((uint32_t(__fastcall *)(uint32_t))0xb346b0)(in(mother, LOOKS));
        void *const species = other<SPECIES>(mother, SPECIES_REF);
        void *const family = of<void *>(0xb37ca0, mother);
        home = ((void *(__fastcall *)(void *, void *, void *))0xb552a0)(young, family, species);
    }
    kept_anew(young + HOME, HOME_CLASS, home, HOME_KEPT);
    in(young, IS_YOUNG) = 1;
    uint8_t *const parent = in(young, AGE) == GROWN ? father : mother;
    int32_t others = 0;
    if (parent) {
        struct Listed { Listed *next, *before; void *its; };
        for (Listed *one = of<Listed *>(0xb53830, of<void *>(0xb37ca0, parent)); one; one = one->next) {
            uint8_t *const its = of<uint8_t *>(0xb53710, other<SPECIES>(one->its, 0));
            if (its && its != young && (in(its, AGE) == GROWN || !in(its, AGE))) others++;
            if (!one->next->next) break;
        }
    }
    const bool is_first = parent == father && !others;
    if (parent && is_first) {
        const auto has = [parent](const char *what) { return tell<int32_t>(0xbd0960, parent + NAME, what, 0u) != -1; };
        if (has("%NAME%")) {
            Block &name = in<Block>(young, NAME);
            { const Text old(name); }
            name = wide_text("%NAME%");
            text_shared(in<Block>(young, SURNAME), in<Block>(parent, SURNAME));
            in(young, NAMED_FOR) = in(parent, NAMED_FOR) + 1;
            if (has("%SPECIES%")) appended(name, " %SPECIES%");
            appended(name, " %SUFFIX%");
        }
    }
    const int32_t months = in<int32_t>(of<void *>(0xb36e30, mother), 0x18);
    in<float>(mother, NEXT_YOUNG) = kept((Exact)months * 360.0f);
    return young;
}

// ---- 0x769180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall guest_watches(uint8_t *self, uint8_t *whom) {   // somebody who does something for the guests
    g_repeats_zzzzzzs++;
    enum : uint32_t { IS_STEADY = 0x10edbd8, HAPPY = 0x40c, FULL = 0x410, HAPPY_NOW = 0x41c, FULL_NOW = 0x420, SEEN = 0x438, IS_FEMALE = 0x120, IS_ADULT = 0x121, CLAPS = 0x550, IS_BUSY = 0x554, KEEPS = 0x405, WATCHES = 0x47c, TELLS = 0x338 };
    enum : uint32_t { FUNNY = 0x230, KNOWN = 0x234, IS_FUNNY = 0x24c, ACT = 0x140, WATCHED_BY = 0x278, PERFORMER = 0x12f51b4, BEGINS_TO = 0xe0, PLACE = 0x80 };
    enum : uint32_t { WOMEN_LAUGH = 0x10eeefc, MEN_LAUGH = 0x10eef0c };
    if (!at(IS_STEADY)) {
        const uint32_t full = in(self, FULL), happy = in(self, HAPPY);
        in(self, FULL_NOW) = full, in(self, HAPPY_NOW) = happy;
    }
    if (in<float>(self, HAPPY_NOW) >= 0.784313738f && in<float>(self, SEEN) < 14.0f) in<float>(self, SEEN) = kept((Exact)in<float>(self, SEEN) + 0.200000003f);
    const float funny = in<float>(whom, FUNNY), known = in<float>(whom, KNOWN);
    const bool is_funny = whom[IS_FUNNY] != 0;
    const auto then_does = [self](uint32_t what) { tell(0x7c31e0, self, what, 0u); };
    const uint32_t begins = in(in<void *>(self, 0), BEGINS_TO);
    const auto laughs = [&] {
        if (!(in<float>(self, HAPPY_NOW) >= 0.850000024f) || !(in<float>(self, FULL_NOW) <= 0.5f) || !is_funny) return false;
        if (!((Exact)in<float>(self, SEEN) - 1.0f > known)) return false;
        return luck() * 3.0f < funny;
    };
    if (ask<uint8_t>(whom + ACT, 0x3c)) {
        call_in_place(begins, self, 0x2c, [](uint8_t *area, void *whom) {
            in_place::reference_null((uint32_t *)(area + 0x18));
            in_place::reference_to((uint32_t *)(area + 4), whom);
            in(area, 0) = 0x2d;
        }, whom);
        if (luck() < 0.5f) then_does(0x35);
        else if (luck() < 0.400000006f) then_does(0x2a);
        tell(0x759690, self, -0.400000006f, -0.100000001f);
    } else if (laughs()) {
        if (!in(self, IS_BUSY)) {
            call_in_place(begins, self, 0x2c, [](uint8_t *area, void *whom) {
                of(0x42e030, area + 0x18);
                tell(0x40f6e0, area + 4, whom);
                in(area, 0) = 0x2a;
            }, whom);
            self[CLAPS] = 1;
        } else self[CLAPS] = 0;
        if (luck() < 0.800000012f) {
            then_does(0x11);
            if (luck() < 0.600000024f) {
                const auto laugh = [](uint32_t which) { return in(at<void *>(which), 8); };
                const auto laughed = [&](uint32_t which, const char *name) {
                    uint8_t *const sound = sound_named(name, self + PLACE, [&] { return laugh(which); });
                    sound[0x13] = 1;
                    sound_begun(sound);
                    heard_as_far_as(sound, 3, 120);
                };
                if ((!self[IS_FEMALE] || self[IS_ADULT] == 1) && laugh(WOMEN_LAUGH)) laughed(WOMEN_LAUGH, "Female/child laugh");
                else if (laugh(MEN_LAUGH)) laughed(MEN_LAUGH, "Male laugh");
            }
        }
    } else {
        self[CLAPS] = 0;
        in(self, IS_BUSY) = 0;
    }
    if (!self[KEEPS]) return;
    if (uint8_t *const before = part_of(self + WATCHES + 4, PERFORMER)) in(before, WATCHED_BY)--;
    forget(self + WATCHES);
    refer(self + WATCHES, tell<uint8_t *>(0x805700, whom));
    in(whom, WATCHED_BY)++;
    struct { uint32_t table; void *its; } const told = {0xf6c618, self};
    tell(0x762860, self + TELLS, &told);
}

// ---- 0x5c9a90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <uint32_t FINDS> uint8_t *found_once(uint8_t *self, uint32_t offset) {   // what a reference is to, by the object's own function
    Reference &its = reference(self, offset);
    if (!its.is_known) {
        void *const object = in<void *>(its.handle, 0xc);
        its.part = object ? of<uint8_t *>(FINDS, object) : nullptr;
        its.is_known = 1;
    }
    return its.part;
}
void __fastcall car_goes_on(uint8_t *self) {   // (by what it does, and what it shall do next)
    g_repeats_zzzzzzs++;
    enum : uint32_t { TRACK = 0x40, PIECE_IS = 0x94, DOES = 0x21c, TOLD_TO = 0x224, NEXT = 0x228, SINCE = 0x22c, ON = 0x1fc, CAR = 0x94, TURNS = 0x398, ENDS = 0x1c, HAS_SEVERAL = 0x400000 };
    enum : uint32_t { STANDS, WAITS, GOES, GOES_BACK, STOPS, OPENS, LETS_ON, CLOSES, IS_READY, UNKNOWN9, JOINS };
    enum : uint32_t { TURNTABLE = 0x25, TURN_LEFT = 0x5d, TURN_RIGHT, TURN_BACK, STOP_SOUND = 0x12fbb68 };
    const auto next = [self](uint32_t what) { tell(0x5c9640, self, what); };
    const auto piece = [self] { return ask<uint8_t *>(self + TRACK, PIECE_IS); };
    const auto on = [self] { return found_once<0x50ade0>(self, ON); };
    const auto way = [&](uint32_t usual, int32_t which, int32_t &its) {   // (one of several, of the piece it is on)
        uint8_t *const now = piece();
        if (!(in(now, 0x18) & HAS_SEVERAL) || in(now, 0xe4) == 1) its = in<int32_t>(now, usual);
        else if (in<int32_t>(now, 0x8c) > which) its = in<int32_t *>(now, 0x90)[which];
        else return false;
        return its >= 0;
    };
    const auto goes_back = [&] {
        in(self, DOES) = GOES_BACK, in(self, SINCE) = 0;
        int32_t its;
        if (!way(0x98, 3, its)) ask(self, ENDS);
    };
    const uint32_t does_now = in(self, DOES), then = in(self, NEXT);
    if (does_now != LETS_ON && does_now != STOPS && then > 3) return;
    switch (does_now) {
    case STANDS:
        if (then) return next(1);
        in(self, DOES) = STANDS;
        piece();
        return;
    case WAITS:
        if (!then) return goes_back();
        in(self, SINCE) = 0, in(self, DOES) = GOES;
        piece();
        return;
    case GOES:
        if (!then) return goes_back();
        return next(then == 1 ? GOES : STOPS);
    case GOES_BACK: return next(then ? WAITS : STANDS);
    case JOINS: {
        if (then < 2) return next(then ? GOES : GOES_BACK);
        uint8_t *const with = of<uint8_t *>(0x5c7000, self);
        if (of<uint8_t>(0x5c6180, self)) {
            if (!with) return next(STOPS);
            if (of<uint8_t>(0x5c6180, with)) {
                in(self, TOLD_TO) = 4, in(with, TOLD_TO) = 4;
                return;
            }
        }
        return next(JOINS);
    }
    case STOPS: {
        if (then <= 3) next(OPENS);
        if (in(piece(), 0x10) == TURNTABLE) {
            if (on()) of(0x563870, on());
            return;
        }
        const uint32_t kind = in(piece(), 0x10);
        if (kind != TURN_LEFT && kind != TURN_RIGHT && kind != TURN_BACK) return;
        if (on()) of(0x56a150, on());
        void *const turns = in<void *>(self, TURNS);
        if (!turns) return;
        ask(turns, 0, 1u);
        in(self, TURNS) = 0;
        uint8_t *const car = found_once<0x41b040>(self, CAR);
        uint8_t *const sound = sound_named("RTCRotateStop", car + 0x120, [] { return at(STOP_SOUND); });
        heard_as_far_as(sound, 20, 120);
        sound_loud(sound, 0.5f);
        sound[0x13] = 1;
        sound_begun(sound);
        return;
    }
    case OPENS: return next(then == 2 ? OPENS : LETS_ON);
    case LETS_ON: {
        if (on()) ask(on(), 0x34, 0xdu);
        int32_t its;
        if (way(0xa8, 7, its) && on()) return next(CLOSES);
        in(self, NEXT) = 1;
        return next(GOES);
    }
    case CLOSES: return next(then == 3 ? CLOSES : IS_READY);
    case IS_READY: return next(!then ? GOES_BACK : then == 1 ? GOES : STOPS);
    }
}

// ---- 0x819f90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall bin_window_made(uint8_t *self, uint8_t *maker, Block *name, uint32_t how, uint8_t *bin) {
    g_repeats_zzzzzzs++;
    enum : uint32_t { OWN = 0x130b440, ITS_KIND = 0x10ec9e8, NAMED = 0xd8, FULL_SAYS = 0xe0, FULL_BAR = 0xe4, FULL = 0xe8, EMPTIED_SAYS = 0xec, EMPTIED = 0xf0, ABOUT = 0xf4, SAYS = 0x210, IS_FULL = 0x60, FULL_TOLD = 0x64 };
    {
        const Titled titled(OWN, name);
        tell(0x63b780, self, maker ? maker : at<uint8_t *>(OWN), titled.title, how);
    }
    tell(0xcd2b30, self + NAMED, at(ITS_KIND));
    tables_set(self, {{0, 0xf75cb0}, {4, 0xf75c9c}, {NAMED, 0xf75c94}});
    const auto its = [self](uint32_t slot) { return in<uint8_t *>(self, slot); };
    const auto text_made = [self](uint32_t slot, const char *called_so) {
        void *const room = memory(0x130);
        if (!room) {
            in(self, slot) = 0;
            return;
        }
        const Named text(called_so);
        in<void *>(self, slot) = tell<void *>(0x6ab4e0, room, 0u, 0u, text.found, (uint32_t)SAYS);
    };
    const auto number_made = [self](uint32_t slot) {
        void *const made = made_new(0x118, 0x6ab2a0, 0u, 0u, (uint32_t)SAYS);
        in<void *>(self, slot) = made;
    };
    text_made(FULL_SAYS, "Bin_AmountFull");
    {
        void *const bar = made_new(0x110, 0x6a3540, 0u, 0u, 0u, 0u);
        in<void *>(self, FULL_BAR) = bar;
    }
    number_made(FULL);
    text_made(EMPTIED_SAYS, "Bin_LastEmptied");
    number_made(EMPTIED);
    in<void *>(self, ABOUT) = bin;
    if (!maker) at<uint8_t *>(OWN)[4] = 1;
    tell(0x6a3120, its(FULL_BAR), its(ABOUT) + FULL_TOLD);
    tell(0x6a2b80, its(FULL_BAR), 0u, in(its(ABOUT), IS_FULL));
    in(its(FULL_BAR), 0x104) = at(0x10f0708);
    in(its(FULL_BAR), 0x108) = at(0x10f0710);
    of(0x819b70, self);
    Size room, other_room;
    {
        const Size &size = size_of(its(FULL_SAYS), room);
        placed_in(its(FULL_SAYS), self, {5, 0, kept((Exact)size.wide + 5.0f), size.high});
    }
    {
        const Exact left = (Exact)in<float>(its(FULL_SAYS), X1) + 10.0f;
        placed_in(its(FULL_BAR), self, {kept(left), 0, kept(left + 100.0f), 14});
    }
    {
        const float high = size_of(its(FULL), room).high;
        const Size &size = size_of(its(FULL), other_room);
        const Exact left = (Exact)in<float>(its(FULL_BAR), X1) + 10.0f;
        placed_in(its(FULL), self, {kept(left), 0, kept((Exact)size.wide * 1.5f + left), high});
    }
    {
        const float under = in<float>(its(FULL_SAYS), Y1), left = in<float>(its(FULL_SAYS), X0);
        const Size &size = size_of(its(EMPTIED_SAYS), room);
        const Exact top = (Exact)under + 20.0f;
        placed_in(its(EMPTIED_SAYS), self, {left, kept(top), kept((Exact)left + size.wide), kept(top + size.high)});
    }
    {
        const float high = size_of(its(EMPTIED), room).high;
        const Size &size = size_of(its(EMPTIED), other_room);
        const float top = in<float>(its(EMPTIED_SAYS), Y0);
        const Exact left = (Exact)in<float>(its(EMPTIED_SAYS), X1) + 10.0f;
        placed_in(its(EMPTIED), self, {kept(left), top, kept((Exact)size.wide * 1.39999998f + left), kept((Exact)top + high)});
    }
    return self;
}

// ---- 0x7f55a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall guest_buys(uint8_t *self, uint32_t) {   // (what is said to the ones who look on, too)
    g_repeats_zzzzzzs++;
    enum : uint32_t { STALL = 0x514, WANTS = 0x528, HANDS_OVER = 0x53c, HOW = 0x194, MOVES = 0xb8, MOVED_FOR = 0xbc, PLACE = 0x80, TIMES = 0xfc35d8, REACHES = 0xf1, LEAVES = 0xf3, TAKES = 0xf4, HEARD_FOR = 0x1c };
    enum : uint32_t { WANTS_TO, TAKES_IT, GETS_MONEY, PARK = 0x1305dd8, LISTS = 0x1305e20, MORE_LISTS = 0x13060b8, SAYS = 0x50 };
    const auto object = [self](uint32_t slot) { return in<uint8_t *>(in<void *>(self, slot + 4), 0xc); };
    const auto its = [&](uint32_t slot, uint32_t finds) {
        void *const there = object(slot);
        return there ? of<uint8_t *>(finds, there) : nullptr;
    };
    const auto moves = [self](uint32_t how) { in(self, MOVES) = how, in(self, MOVED_FOR) = 0; };
    const auto till_rings = [self](const char *name) {
        uint8_t *const sound = sound_named(name, self + PLACE, [] { return luck() > 0.5f ? at(0x13021e4) : at(0x12fe098); });
        sound[0x13] = 1;
        sound_begun(sound);
        heard_as_far_as(sound, 3, 120);
        in<float>(sound, HEARD_FOR) = 150;
    };
    const auto goes = [&] { does(self, 0xd, 0), moves(LEAVES); };
    const auto let_go = [self](uint32_t slot) { reference(self, slot).let_go(); };
    switch (in(self, HOW)) {
    case GETS_MONEY: {
        uint8_t *const stall = its(STALL, 0x436660), *const thing = its(HANDS_OVER, 0x40da20);
        if (stall && thing) {
            uint32_t cost = 0;
            if (const uint32_t bought = ask(thing, 0x104, self, stall, &cost)) {
                if (ask<int32_t>(stall, 0x84) > 0) {
                    uint8_t *park = at<uint8_t *>(PARK);
                    if (!park) park = singleton<uint8_t *>(0x6c1da0);
                    if (!(in(park, 0x68) >> 2 & 1)) till_rings("VendorKerching2");
                }
                const uint32_t place[3] = {in(self, PLACE), in(self, PLACE + 4), in(self, PLACE + 8)};
                tell(0x4bf020, stall, bought, cost, place);
                does(self, 0xe, 1), moves(TAKES);
            }
        }
        if (in(self, HOW) == GETS_MONEY) goes();
        let_go(HANDS_OVER);
        return;
    }
    case WANTS_TO: {
        in(self, MOVES) = REACHES;
        if (!(at<float>(TIMES + in(self, MOVES) * 4) < in<float>(self, MOVED_FOR))) return;
        uint8_t *const stall = its(STALL, 0x4b8610), *const wanted = its(WANTS, 0x58fa50), *const thing = its(HANDS_OVER, 0x40da20);
        uint8_t is_free = 0;
        if (stall && wanted && thing && ask<uint8_t>(thing, 0x100, self, wanted, &is_free)) {
            if (of<int32_t>(0xa301b0, wanted) > 0) till_rings("VendorKerching1");
            tell(0x58fc90, stall, wanted, (uint32_t)is_free);
            does(self, 0xe, 1), moves(TAKES);
            struct Both { uint32_t what[5], whose[5]; } both;
            tell(0x7f4a40, wanted, both.what);
            tell(0x7f4a80, stall, both.whose);
            const auto says = [&both](uint8_t *to) {
                call_in_place(in(in<void *>(to, 0), SAYS), to, 0x28, [](uint8_t *area, void *context) {
                    const Both &them = *(const Both *)context;
                    reference_lent(area + 0x14, them.whose);
                    reference_lent(area, them.what);
                }, &both);
            };
            void *const lists = at<void *>(LISTS);
            const int32_t many = of<int32_t>(0x6c8110, lists);
            for (int32_t i = 0; i < many; i++) {
                if (in(tell<void *>(0x6c8160, lists, i), 0x44) != 2) continue;
                const int32_t each = tell<int32_t>(0x6c80c0, lists, i);
                for (int32_t j = 0; j < each; j++) says(tell<uint8_t *>(0x6c8180, lists, i, j));
            }
            if (!at(MORE_LISTS))
                if (void *const room = memory(0x88)) tell(0x6e9d70, room, 0u);
            void *const more = at<void *>(MORE_LISTS);
            const uint32_t which = of(0x6e9ab0, more);
            const int32_t all = tell<int32_t>(0x6e99b0, more, which, 0u);
            for (int32_t j = 0; j < all; j++) says(tell<uint8_t *>(0x6e9a40, more, which, 0u, j));
            of(0x40f730, both.whose);
            of(0x40f730, both.what);
        }
        if (!in(self, HOW)) goes();
        let_go(WANTS);
        let_go(HANDS_OVER);
        return;
    }
    case TAKES_IT:
        in(self, MOVES) = TAKES;
        if (!(in<float>(self, MOVED_FOR) > at<float>(TIMES + in(self, MOVES) * 4))) return;
    }
    goes();
}

// ---- 0x6de470 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall styles_window_made(uint8_t *self, uint8_t *maker, Block *name, uint8_t *about) {
    g_repeats_zzzzzzs++;
    enum : uint32_t { OWN = 0x1306018, KIND_OF = 0x1305c0c, HEARS = 0xf4, NAMED = 0x114, LIST = 0x118, HEARD = 0x11c, ROWS = 0x13c, ROWS_MANY = 0x140, STYLES = 0x144, STYLES_MANY = 0x148, TITLE = 0x14c, SAYS = 0x150, ABOUT = 0x154 };
    enum : uint32_t { ITS_LIST = 0x104, NAMES = 0x1c8, FONT = 0x9c, ITS_FONT = 0x12fb68c, TITLE_TEXT = 0x12fbf18, CHOSEN = 0x70, WORDS = 0x74 };
    {
        const Titled titled(OWN, name);
        tell(0x6d4c10, self, maker ? maker : at<uint8_t *>(OWN), titled.title, about);
    }
    tell(0x6af6c0, self + HEARS, self);
    tables_set(self, {{NAMED, 0xf31470}, {0, 0xf65148}, {4, 0xf65130}, {HEARS, 0xf65104}, {NAMED, 0xf650f8}});
    {
        Text its, full;
        void *made = nullptr;
        if (void *const room = memory(0x578)) {
            its.block = wide_text("StylesListBox");
            const void *const full_name = tell<const void *>(0x6a39d0, &full, &its, self, at(OWN));
            made = tell<void *>(0x69f710, room, 0u, full_name);
        }
        in<void *>(self, LIST) = made;
    }
    tell(0x6af710, self + HEARD, in<uint8_t *>(self, LIST) + ITS_LIST, self + HEARS);
    in(self, ROWS) = 0, in(self, ROWS_MANY) = 0, in(self, STYLES) = 0, in(self, STYLES_MANY) = 0;
    {
        void *const title = made_new(0x130, 0x6ab4e0, 0u, 0u, (uint32_t)TITLE_TEXT, 0x210u);
        in<void *>(self, TITLE) = title;
    }
    {
        void *const says = made_new(0x10c, 0x6a8d00, 0u, 0u, 0x5010u);
        in<void *>(self, SAYS) = says;
    }
    in<void *>(self, ABOUT) = about;
    ::made_known(maker, OWN, KIND_OF, NAMED);
    struct Style { Block name; uint8_t unknown4[0x48]; };
    static_assert(sizeof(Style) == 0x4c);
    struct Styles { uint8_t unknown0[0x10]; Style *all; int32_t many; };
    const auto styles = [] { return singleton<Styles *>(0x8839b0); };
    uint8_t *const list = in<uint8_t *>(self, LIST) + ITS_LIST;
    const int32_t many = styles()->many;
    const auto numbers_for = [self](uint32_t slot, int32_t how_many) {
        if (void *const old = in<void *>(self, slot)) {
            freed(old);
            in(self, slot) = 0;
        }
        if (how_many) {
            void *const room = room_for_many(how_many * 4);
            in<void *>(self, slot) = room;
        }
    };
    int32_t named = 0;
    numbers_for(ROWS, many);
    in<int32_t>(self, ROWS_MANY) = many;
    for (int32_t i = 0; i < many; i++) in<int32_t *>(self, ROWS)[i] = styles()->all[i].name->length ? named++ : -1;
    numbers_for(STYLES, named);
    in<int32_t>(self, STYLES_MANY) = named;
    tell(0x6a0b20, list, named);
    for (int32_t i = 0, row = 0; i < many; i++) {
        if (!styles()->all[i].name->length) continue;
        in<int32_t *>(self, STYLES)[row] = i;
        Text its;
        const Block *const says = tell<const Block *>(0x6722d0, styles(), &its, i);
        text_shared(in<Block *>(list, NAMES)[row++], *says);
        of(0x6a0560, list);
    }
    const int32_t chosen = in<int32_t *>(self, ROWS)[in<int32_t>(in<void *>(self, ABOUT), CHOSEN)];
    tell(0x6a0040, list, chosen < 0 ? 0 : chosen);
    const auto its = [self](uint32_t slot) { return in<uint8_t *>(self, slot); };
    tell(0x6b1330, its(LIST), 6u, self);
    tell(0xbd14e0, its(TITLE) + FONT, (uint32_t)ITS_FONT);
    tell(0x6b1330, its(TITLE), 6u, self);
    grown(its(TITLE));
    tell(0xbd14e0, its(SAYS) + FONT, (uint32_t)ITS_FONT);
    tell(0x6b1330, its(SAYS), 6u, self);
    tell(0x6a8350, its(SAYS), 1u, 0x32u, 1u);
    tell(0x6a8380, its(SAYS), about + WORDS);
    tell(0x6a7910, its(SAYS), 0x1f000u, 0u);
    grown(its(SAYS));
    return self;
}

// ---- 0x782d10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall group_goes_on(uint8_t *self) {   // together: to where they were going, to something seen, or anywhere
    g_repeats_zzzzzzs++;
    enum : uint32_t { MANY = 0x48, FIRST = 0x4c, ALL = 0x60, EACH = 0x14, TURN = 0xdc, HOPES = 0xe0, THOUGHT = 0x144, IS_NEW = 0x1a1, SEES = 0x1a4, SINCE = 0x1c0, GUEST = 0x130654c, SEEN = 0x12f4c64, HOW_LIVELY = 0x10ef8b8 };
    enum : uint32_t { GOES_TO = 0x198, HURRY = 0x4e8, LOOKS_AT = 0x55c, WAITS = 0x1a4 };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    uint8_t *const leader = in(self, MANY) ? part_of(self + FIRST + 4, GUEST) : nullptr;
    const auto member = [self](int32_t i) { return part_of(in<uint8_t *>(self, ALL) + i * EACH + 4, GUEST); };
    const auto one = [self](int32_t i) { return tell<uint8_t *>(0x773710, self, i); };
    const auto is_past = [self](float time) { return tell<uint8_t>(0x777990, self, time) != 0; };
    const auto may = [self](void *who) { return tell<uint8_t>(0x7778e0, self, who) != 0; };
    const auto begins = [&] { tell(0x77b750, self, leader); };
    const auto follows = [&] { tell(0x782430, self, leader); };
    const auto sees = [self] { return other<SEEN>(self, SEES); };
    const auto is_likely = [](float often) { const Exact chance = luck(); return (Exact)at<float>(HOW_LIVELY) * often > chance; };
    deleted(in<void *>(in<void *>(self, THOUGHT + 4), 0xc));
    if (self[IS_NEW]) {
        self[IS_NEW] = 0;
        if (luck() > 0.349999994f) of(0x77abe0, self);
        if (is_past(4000) && may(leader)) return begins();
    }
    if (tell<uint8_t>(0x778580, self, 0u)) {
        if (may(leader)) return begins();
        void *const where = of<void *>(0x772de0, self);
        if (where && tell<uint8_t>(0x7597d0, leader, where)) return follows();
        for (int32_t i = 0; i < many(); i++) {
            uint8_t *const who = member(i);
            of(0x758dc0, who);
            does(who, 6, 0);
        }
        return;
    }
    if (!sees() && in(self, HOPES) && of<uint8_t>(0x77bf40, self)) {
        if (may(leader)) return begins();
        if (tell<uint8_t>(0x772eb0, self, leader)) return follows();
    }
    if (is_likely(0.200000003f) && of<uint8_t>(0x780070, self)) {
        for (int32_t i = 0; i < many(); i++) {
            uint8_t *const who = member(i);
            does(who, 0x10, 3);
            move_again(who);
        }
        return;
    }
    if (!sees()) of(0x77abe0, self);
    const int32_t turn = in<int32_t>(self, TURN) % many();
    in<int32_t>(self, TURN) = turn + 1;
    uint8_t *const who = one(turn);
    if (!sees() && tell<uint8_t>(0x77b820, self, who) && may(who)) {
        in<float>(who, HURRY) = 1;
        does(who, 0x10, 2);
        for (int32_t i = 0; i < many(); i++) {
            uint8_t *const next = one(i);
            if (next == who) continue;
            if (tell<uint8_t>(0x77be30, self, next)) {
                in<float>(next, HURRY) = 1;
                tell(0x7e5190, next + GOES_TO, who + GOES_TO);
                does(next, 0x10, 2);
            } else tell(0x780b90, self, next);
        }
        if (is_likely(0.899999976f)) of(0x7790f0, self);
        return;
    }
    if (is_past(120)) {
        if (may(leader)) return begins();
        void *const where = of<void *>(0x772de0, self);
        if (where && tell<uint8_t>(0x7597d0, leader, where)) return follows();
    }
    if (sees()) {
        for (int32_t i = 0; i < many(); i++) {
            uint8_t *const theirs = other<SEEN>(one(i), LOOKS_AT);
            if (theirs == sees()) reference(one(i), LOOKS_AT).let_go();
        }
        reference(self, SEES).let_go();
        in(self, SINCE) = 0;
        if (is_past(120) && may(leader)) begins();
        return;
    }
    for (int32_t i = 0; i < many(); i++) {
        uint8_t *const next = one(i);
        does(next, 0x100, 0);
        in<float>(next, WAITS) = kept(luck() * 16.0f);
    }
}

// ---- 0x82b5c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Filled { uint32_t is_there; int32_t from, to; uint32_t unknown0c, unknown10; };
struct Shape {   // which squares a thing is on, and how high
    uint8_t unknown0[0x10];
    int32_t across, along;
    const Filled *cells;
    uint8_t unknown1c[0x2c];
    uint32_t kind;
    uint8_t unknown4c[0x18];
    const char *name;
    const Filled &at(int32_t row, int32_t i) const { return cells[row * across + i]; }
};
static_assert(sizeof(Filled) == 0x14 && offsetof(Shape, kind) == 0x48 && offsetof(Shape, name) == 0x64);
struct Between {   // the pieces between two heights
    uint32_t table;
    uint8_t unknown4[0x24];
    float from, to;
    uint32_t room[0x20];
    Between(float low, float high) {
        const uint32_t kinds[2] = {0xc, 0}, ways[2] = {4, 0};
        tell(0x488290, this, 0x20u, room, kinds, ways);
        table = 0xf76aa0;
        from = low, to = high;
    }
    Between(const Between &) = delete;
    ~Between() { of(0x4882d0, this); }
};
static_assert(offsetof(Between, from) == 0x28 && offsetof(Between, room) == 0x30);
void __fastcall scenery_settles(uint8_t *self) {   // what it is on or in: the paths under it, the ground
    g_repeats_zzzzzzs++;
    enum : uint32_t { HOW = 0x58, IS_UNDER = 0x78, STATE = 0x7c, ITS = 0x84, SHAPE = 0x9c, X = 0xa0, Z = 0xa4, HEIGHT = 0xa8, WAY = 0xac, HANDLE = 0xbc, SHOWN = 0x174, SHOWN_PLACE = 0x190, MODEL = 0x130ab8c, TURNED = 0x50, PLACES = 0x40 };
    enum : uint32_t { KEEPER = 0x12f4634, WALL = 0x2b };
    of(0x828cb0, self);
    of(0x827b40, self);
    if (!(in(self, STATE) >> 3 & 1)) {
        of(0x82b350, self);
        tell(0x876660, at<void *>(0x1310ef8), self);
        tell(0x840620, singleton<void *>(0x841750), self);
    }
    if (in<int32_t>(self, SHOWN_PLACE) >= 0 && other<MODEL>(self, SHOWN)) {
        uint8_t *const model = other<MODEL>(self, SHOWN);
        uint32_t room[16];
        const uint32_t *const place = ask<const uint32_t *>(in<uint8_t *>(self, ITS) + 8, 8, room, in(self, SHOWN_PLACE));
        for (uint32_t i = 0; i < 16; i++) in(model, TURNED + i * 4) = place[i];
    }
    const auto shape = [self] { return in<const Shape *>(self, SHAPE); };
    int32_t x = 0, z = 0;
    if (shape() && !(in(self, HOW) & 1)) {
        const int32_t mode = in<int32_t>(singleton<void *>(0x440fd0), 0x70);
        if (mode < 0x10 || mode > 0x11) {
            for (int32_t row = 0; row < shape()->along; row++) {
                for (int32_t i = 0; i < shape()->across; i++) {
                    const Shape &its = *shape();
                    if (!(its.at(row, i).is_there & 1)) continue;
                    ((void(__fastcall *)(uint32_t, uint32_t, int32_t, int32_t, int32_t *, int32_t *, uint32_t, const Shape *))0x8275d0)(in(self, X), in(self, Z), i, row, &x, &z, in(self, WAY), &its);
                    const Filled &cell = its.at(row, i);
                    const uint32_t height = in(self, HEIGHT);
                    const int32_t to = (int32_t)((uint32_t)cell.to + height), from = (int32_t)((uint32_t)cell.from + height);
                    Between pieces(kept((Exact)from - 0.100000001f), kept((Exact)to + 0.100000001f));
                    if (!at(KEEPER)) {
                        void *const keeper_room = memory(0x24);
                        void *const keeper = keeper_room ? of<void *>(0x48a400, keeper_room) : nullptr;
                        at<void *>(KEEPER) = keeper;
                    }
                    tell(0x48c620, at<void *>(KEEPER), x, z, &pieces);
                }
            }
        }
    }
    bool is_under = false, is_wholly_in = true;
    uint8_t *const land = land_there();
    uint8_t *const ground = in<uint8_t *>(land, 0x54);
    if (void *const object = in<void *>(in<void *>(self, HANDLE), 0xc)) ask(object, 4);
    float low[4] = {0, 0, 0, 3.40282347e+38f}, high[4] = {0, 0, 0, 3.40282347e+38f};
    tell(0x48caf0, self + PLACES, low, high);
    const Shape *const its = shape();
    for (int32_t row = 0; row < shape()->along; row++) {
        const int32_t across = its->across;
        for (int32_t i = 0; i < across; i++) {
            if (!(its->at(row, i).is_there & 1)) continue;
            switch (in(self, WAY)) {
            case 0: x = i, z = row; break;
            case 1: x = row, z = its->across - i - 1; break;
            case 2: x = its->across - i - 1, z = its->along - row - 1; break;
            case 3: x = its->along - row - 1, z = i; break;
            }
            const uint8_t at_x = (uint8_t)(self[X] + x), at_z = (uint8_t)(self[Z] + z);
            if (at_x >= ground[4] || at_z >= ground[5]) continue;
            const float *const corners = (const float *)(in<uint8_t *>(ground, 0x24) + (ground[4] * at_z + at_x) * 0x18);
            float least = corners[0];
            for (uint32_t k = 1; k < 4; k++)
                if (least > corners[k]) least = corners[k];
            if (least > high[1]) is_under = true;
            else is_wholly_in = false;
        }
    }
    bool is_cap = false;
    if (is_wholly_in && its->kind == WALL) {
        const Text name(its->name ? wide_text(its->name) : no_wide_text());
        is_cap = tell<int32_t>(0xbd0960, (void *)&name, "Cap", 0u) != -1;
    }
    if (is_cap && in<uint8_t>(in<void *>(self, ITS), 0x14) & 1) tell(0x861050, in<void *>(self, ITS), 0u);
    if (is_under && in(self, HOW) & 1) {
        if (!of<uint8_t>(0x8bc480, ground)) {
            tell(0x8bc450, ground, 1u);
            self[IS_UNDER] = 1;
        }
    } else if (self[IS_UNDER]) {
        tell(0x8bc450, ground, 0u);
        self[IS_UNDER] = 0;
    }
    of(0x82a890, self);
}

// ---- 0x9dc0d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall shots_window_made(uint8_t *self, uint8_t *maker, Block *name) {
    g_repeats_zzzzzzs++;
    enum : uint32_t { OWN = 0x1341820, SAYS_OWN = 0x1341828, SAYS = 0x210, KINDS = 0xec, LIST = 0xf0, CHOSEN = 0xf4, OTHER_LIST = 0x104, WORDS = 0x110, PICTURES = 0x114, ITS_WORDS = 0x118, COST = 0x11c, IN_ALL = 0x120, TITLE = 0x124, BUYS = 0x128, ENDS = 0x12c, STATE = 0x130, LINE = 0x134 };
    enum : uint32_t { ITS_LIST = 0x104, NAMES = 0x1c8, FIRST_NAME = 0x12fed48, FOCUS = 0x12f87c4, IN_IT = 0x12f83f0, COLOUR = 0xe0, ITS_WINDOW = 0x114 };
    {
        const Titled titled(OWN, name);
        tell(0x65a2d0, self, maker ? maker : at<uint8_t *>(OWN), titled.title);
    }
    tables_set(self, {{0, 0xf85470}, {4, 0xf85458}, {0xd4, 0xf85444}});
    const auto its = [self](uint32_t slot) { return in<uint8_t *>(self, slot); };
    const auto put_there = [self](uint32_t slot, void *made) { in<void *>(self, slot) = made; };
    const auto number_made = [] { return made_new(0x118, 0x6ab2a0, 0u, 0u, (uint32_t)SAYS); };
    const auto list_made = [] { return made_new(0x578, 0x69f710, 0u, 0u); };
    const auto button_made = [](uint32_t looks) { return made_new(0x13c, 0x67be80, 0u, 0u, looks, 1u); };
    put_there(KINDS, number_made());
    put_there(LIST, list_made());
    put_there(OTHER_LIST, list_made());
    in(self, 0x108) = 0, in(self, 0x10c) = 0;
    put_there(WORDS, made_new(0x10c, 0x6a8d00, 0u, 0u, 0x5010u));
    in(self, ITS_WORDS) = 0;
    put_there(COST, number_made());
    put_there(IN_ALL, number_made());
    put_there(TITLE, made_new(0x130, 0x6ab4e0, 0u, 0u, 0x12fa1fcu, (uint32_t)SAYS));
    put_there(BUYS, button_made(0x14));
    put_there(ENDS, button_made(0x15));
    in(self, STATE) = 3;
    void *const line = memory(0x118);
    if (line) {
        {
            Text title;
            const void *const named = tell<const void *>(0x41c740, &title, at(SAYS_OWN));
            tell(0x6aae60, line, at(SAYS_OWN), named, (uint32_t)SAYS);
        }
        tables_set(line, {{0, 0xf85348}, {4, 0xf85330}});
        in<void *>(line, ITS_WINDOW) = self;
    }
    put_there(LINE, line);
    if (!maker) at<uint8_t *>(OWN)[4] = 1;
    void *const pictures = memory(0xac);
    if (pictures) {
        in(pictures, 0) = 0xf7289c;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)((uint8_t *)pictures + 4, 0x1c, 6, 0x53b7d0, 0x402bd0);
    }
    put_there(PICTURES, pictures);
    static const uint32_t SHOWN[] = {0x12ff4b0, 0x12fb914, 0x12f86dc, 0x1305464, 0x12fc404, 0x12fa988};
    for (uint32_t i = 0; i < 6; i++) {
        struct Told { uint32_t which, picture; } told{i, SHOWN[i]};
        call_in_place(0x48cb60, its(PICTURES), 0x20, [](uint8_t *area, void *context) {
            const Told &t = *(const Told *)context;
            tell(0xbd1800, area + 4, t.picture);
            in(area, 4) = 0xf26530;
            in(area, 0) = t.which;
        }, &told);
    }
    uint8_t *const list = its(LIST) + ITS_LIST;
    tell(0x6a0b20, list, 1u);
    {
        const Text first(wide_or_none(at<const uint16_t *>(FIRST_NAME)));
        text_shared(in<Block *>(list, NAMES)[0], first.block);
        of(0x6a0560, list);
    }
    in(self, CHOSEN) = 3;
    tell(0x6a0040, list, 0u);
    const auto button_set = [&](uint32_t slot, uint32_t looks) {
        tell(0x67a7a0, its(slot), 1u);
        tell(0x67b4b0, its(slot), looks, 0u);
        tell(0x67b800, its(slot), at(FOCUS), 1u);
    };
    button_set(BUYS, 0x1304f94);
    button_set(ENDS, 0x12fcbe4);
    in(its(LINE), COLOUR) = at(0x10f0e40);
    tell(0x6a8350, its(WORDS), 1u, 6u, 1u);
    tell(0x6a8380, its(WORDS), self + ITS_WORDS);
    tell(0x6a7b70, its(WORDS), its(PICTURES));
    tell(0x6a7910, its(WORDS), 0x1f000u, 0x7000u);
    of(0x9db4c0, self);
    uint8_t *const in_it = at<uint8_t *>(IN_IT);
    const Exact left = (wide(in_it) - wide(self)) * 0.5f;
    placed_in(self, in_it, {kept(left), 0, kept(wide(self) + left), kept(high(self))});
    of(0x6b0990, self);
    return self;
}

// ---- 0x769df0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall guest_in_group(uint8_t *self, float time) {   // where the group goes, each by itself
    g_repeats_zzzzzzs++;
    enum : uint32_t { GROUP = 0x4f0, GROUP_KIND = 0x1306920, WHAT = 0x190, HOW = 0x194, WAITS = 0x1a4, SEES = 0x1bc, USUAL_MOVE = 0x318, MOVES = 0xb8, SPEED = 0x118, PLACE = 0x80, IN_GROUP = 0x10, IS_CALLED = 0xe4, MANY = 0x48 };
    enum : uint32_t { STANDS, LOOKS, GOES, FINDS, WALKS, ARRIVES, TURNS_TO, IS_THERE = 1, IS_LOST };
    uint8_t *const group = part_of(self + GROUP, GROUP_KIND);
    if (tell<uint8_t>(0x772f40, group, self) && in(group, IS_CALLED)) {
        tell(0x758e60, self, 6u);
        tell(0x780b90, group, self);
        return;
    }
    const auto is = [](const void *who, uint32_t how) { return in((void *)who, WHAT) == IN_GROUP && in((void *)who, HOW) == how; };
    const auto goes_on = [self, time] {
        of(0x7c3100, self);
        return tell<int32_t>(0x7c4970, self, time);
    };
    if (is(self, STANDS)) {
        if (in(group, IS_CALLED)) does(self, IN_GROUP, 3);
        else {
            in(self, MOVES) = in(self, USUAL_MOVE);
            uint8_t *const first = of<uint8_t *>(0x772b50, group);
            if (self == first) {
                int32_t i = 0;
                while (i < in<int32_t>(group, MANY) && is(tell<void *>(0x773710, group, i), STANDS)) i++;
                if (i == in<int32_t>(group, MANY)) of(0x782d10, group);
            } else if (is(first, STANDS)) of(0x760810, self);
        }
    }
    if (is(self, LOOKS) && goes_on()) {
        reference(self, SEES).let_go();
        of(0x760810, self);
    }
    if (is(self, GOES)) {
        tell(0x7776e0, group, self, time);
        if (tell<uint8_t>(0x772d90, group, self)) in(self, MOVES) = in(self, USUAL_MOVE);
        else {
            const int32_t so = goes_on();
            if (so == IS_THERE) tell(0x772c40, group, self);
            else if (so == IS_LOST) tell(0x7771f0, group, self);
        }
    }
    if (is(self, FINDS)) {
        const Point place = {in(self, PLACE), in<float>(self, PLACE + 4), in<float>(self, PLACE + 8)};
        void *const under = tell<void *>(0x71b370, map_kept(), &place, 0u);
        uint8_t *to = of<uint8_t *>(0x772f70, group);
        if (to == under && to) in(self, HOW) = ARRIVES;
        else if (to) {
            Text says(no_wide_text());   // (for nobody)
            {
                struct Number : Text {
                    explicit Number(uint32_t v) { ((void *(__fastcall *)(Text *, uint32_t))0xcd23d0)(this, v); }
                };
                struct After : Text {
                    After(const char *first, const Text &then) { ((void *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(this, first, &then); }
                };
                struct With : Text {
                    With(const Text &first, const char *then) { tell(0x403be0, (void *)&first, this, then); }
                    With(const Text &first, const Text &then) { tell(0x403bb0, (void *)&first, this, &then); }
                };
                const Number row(to[0x89]), column(to[0x88]);
                const After first("Col: ", column);
                const With with_words(first, ", Row: "), full(with_words, row);
                text_shared(says.block, full.block);
            }
            const uint32_t middle = tell(0x726930, to, &place);
            if (tell<uint8_t>(0x7c9e60, self, middle)) in(self, HOW) = WALKS;
            else if (!tell<uint8_t>(0x7597d0, self, to)) to = nullptr;
        }
        if (!to) {
            does(self, 0x100, 0);
            in<float>(self, WAITS) = 16;
            of(0x774340, group);
        }
    }
    if (is(self, WALKS)) {
        const int32_t so = goes_on();
        if (so == IS_THERE) does(self, 0, 0);
        else if (so == IS_LOST) in(self, HOW) = ARRIVES;
    }
    if (is(self, ARRIVES)) {
        of(0x7c3100, self);
        float where[4] = {0, 0, 0, 3.40282347e+38f};
        tell(0x774010, group, self, where);
        if (!tell<uint8_t>(0x7c2ac0, self, where, kept((Exact)time * in<float>(self, SPEED)))) {
            in(self, HOW) = TURNS_TO;
            move_again(self);
        }
        of(0x7c2f90, self);
    }
    if (is(self, TURNS_TO)) tell(0x77faf0, group, self, time);
}

// ---- 0x73fa60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall keeper_works(uint8_t *self, float time) {   // at what is to be looked after, one place of it after the other
    g_repeats_zzzzzzs++;
    enum : uint32_t { WORK = 0x1bc, WORK_KIND = 0x13d01dc, HOW = 0x194, WAITS = 0x1a4, PLACE = 0x80, GOES_TO = 0x198, MOVES = 0xb8, MOVED_FOR = 0xbc, TIMES = 0xfc35d8, SPEED = 0x51c, DONE = 0x524, WHERE = 0x540, IS_LAST = 0x5b4, THEN = 0x604, WHICH = 0x608 };
    enum : uint32_t { BEGINS = 6, GOES, STOOPS, WORKS, ENDS, NEXT, KNEELS = 0x153, REPAIRS, RISES };
    if (tell<uint8_t>(0x73cc10, self, time)) return;
    uint8_t *work = part_of(self + WORK + 4, WORK_KIND);
    if (in(self, HOW) == BEGINS) {
        work = tell<uint8_t *>(0x73e6b0, self, 1u);
        forget(self + WORK);
        refer(self + WORK, tell<uint8_t *>(0x805700, work));
    }
    const auto let_go = [self] { reference(self, WORK).let_go(); };
    const auto stands = [self] {
        does(self, 0, 0);
        in<float>(self, WAITS) = 4;
    };
    const auto gives_up = [&] {
        stands();
        tell(0xb885c0, work, self);
        let_go();
    };
    const auto pace = [self]() -> uint32_t {
        switch (in(self, SPEED)) {
        case 1: return 0x14e;
        case 2: return 0x158;
        }
        return 0;
    };
    const auto moves = [self](uint32_t how, float from) { in(self, MOVES) = how, in<float>(self, MOVED_FOR) = from; };
    const auto next_is = [self](bool is_last) { self[IS_LAST] = is_last, in(self, THEN) = is_last ? 10 : 8; };
    if (!work) {
        stands();
        let_go();
    }
    switch (in(self, HOW)) {
    case BEGINS: {
        in(self, WHICH) = 0;
        tell(0xb88030, work, 0u, self + WHERE);
        void *const place = tell<void *>(0xb856e0, work, self + WHERE);
        float turned[4][4];
        {
            const uint32_t *const from = (const uint32_t *)(of<uint8_t *>(0xb87eb0, work) + 0x60);
            for (uint32_t row = 0; row < 4; row++)
                for (uint32_t i = 0; i < 3; i++) ((uint32_t(*)[4])turned)[row][i] = from[row * 4 + i];
        }
        if (!place) return gives_up();
        float at_it[4] = {0, 0, 0, 3.40282347e+38f}, along[4] = {0, 0, 0, 3.40282347e+38f};
        tell(0xbcc740, place, 0u, at_it, along, 0u, 0u);
        float square[12];
        square[3] = square[7] = square[11] = 3.40282347e+38f;
        tell(0xbed6e0, square, 0x10f2ea0u, along);
        float there[3];
        for (uint32_t i = 0; i < 3; i++) there[i] = kept(summed<21>((Exact)at_it[0] * turned[0][i], (Exact)at_it[1] * turned[1][i], (Exact)at_it[2] * turned[2][i]) + turned[3][i]);
        void *const mark = singleton<void *>(0xb0e190);
        void *finder = at<void *>(0x13d0038);
        if (!finder) finder = singleton<void *>(0xb79110);
        const float room[3] = {1, 6.5f, 1};
        ask(finder, 0x18, room);
        ask(finder, 0x14, there);
        const uint32_t x = in(self, PLACE), z = in(self, PLACE + 8);
        void *const land = singleton<void *>(0x40a090);
        made_known(land);
        uint8_t square_x, square_z;
        tell(0x8bcc90, in<void *>(land, 0x54), x, z, &square_x, &square_z);
        if (!ask<uint8_t>(finder, 0, (uint32_t)square_x, (uint32_t)square_z, 0x32u, mark, 0u)) {
            of(0xb0e0d0, mark);
            return gives_up();
        }
        ((void(__fastcall *)(void *, void *, const float *))0x73cbe0)(mark, self + GOES_TO, there);
        in(self, HOW) = GOES;
        return moves(pace(), 0.699999988f);
    }
    case GOES: {
        in(self, MOVES) = pace();
        const int32_t so = tell<int32_t>(0x7c4970, self, time);
        if (so == 1) return gives_up();
        if (so != 2) return;
        in(self, HOW) = NEXT;
        next_is(false);
        in(self, MOVES) = pace();
        in(self, WHICH) = 0;
        return;
    }
    case STOOPS:
        moves(KNEELS, 0);
        in(self, HOW) = WORKS;
        return;
    case WORKS: {
        const uint32_t now = in(self, MOVES);
        if (!(in<float>(self, MOVED_FOR) >= at<float>(TIMES + now * 4))) return;
        if (now == KNEELS || now == REPAIRS) return moves(now + 1, 0);
        if (now != RISES) return;
        tell(0xb8de50, work, self, in(self, WHICH));
        in(self, DONE)++, in(self, WHICH)++;
        const int32_t many = of<int32_t>(0xb88850, work);
        if (in<int32_t>(self, WHICH) < many && tell<uint8_t>(0xb88110, work, self + WHERE)) next_is(false);
        else {
            tell(0xb88030, work, in(self, WHICH) - 1, self + WHERE);
            next_is(true);
        }
        in(self, HOW) = NEXT;
        return moves(pace(), 0.699999988f);
    }
    case ENDS:
        in(self, HOW) = BEGINS;
        tell(0xb88680, work, self);
        let_go();
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb41870[] = {0x6a, 0xff, 0x68, 0xab, 0x44, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZS::AnimalBorn", 0xb41870, first_0xb41870, (&animal_born), &g_repeats_zzzzzzs);
static const uint8_t first_0x769180[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x2c, 0x0c, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZS::GuestWatches", 0x769180, first_0x769180, (&guest_watches), &g_repeats_zzzzzzs);
static const uint8_t first_0x5c9a90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xae, 0x51, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZS::CarGoesOn", 0x5c9a90, first_0x5c9a90, (&car_goes_on), &g_repeats_zzzzzzs);
static const uint8_t first_0x819f90[] = {0x6a, 0xff, 0x68, 0x8b, 0xdc, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZS::BinWindowMade", 0x819f90, first_0x819f90, (&bin_window_made), &g_repeats_zzzzzzs);
static const uint8_t first_0x7f55a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x58, 0xac, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZS::GuestBuys", 0x7f55a0, first_0x7f55a0, (&guest_buys), &g_repeats_zzzzzzs);
static const uint8_t first_0x6de470[] = {0x6a, 0xff, 0x68, 0x5a, 0x45, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZS::StylesWindowMade", 0x6de470, first_0x6de470, (&styles_window_made), &g_repeats_zzzzzzs);
static const uint8_t first_0x782d10[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x48, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("RepeatsZZZZZZS::GroupGoesOn", 0x782d10, first_0x782d10, (&group_goes_on), &g_repeats_zzzzzzs);
static const uint8_t first_0x82b5c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf7, 0xf2, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZS::ScenerySettles", 0x82b5c0, first_0x82b5c0, (&scenery_settles), &g_repeats_zzzzzzs);
static const uint8_t first_0x9dc0d0[] = {0x6a, 0xff, 0x68, 0xdf, 0x5a, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZS::ShotsWindowMade", 0x9dc0d0, first_0x9dc0d0, (&shots_window_made), &g_repeats_zzzzzzs);
static const uint8_t first_0x769df0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xcb, 0x0c, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZS::GuestInGroup", 0x769df0, first_0x769df0, (&guest_in_group), &g_repeats_zzzzzzs);
static const uint8_t first_0x73fa60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x24, 0x01, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZS::KeeperWorks", 0x73fa60, first_0x73fa60, (&keeper_works), &g_repeats_zzzzzzs);
