// More of the same kind, larger ones: rides on tracks made ready with their cars and what those carry, a piece tried in its place, the track
// designer shown for another ride, effects read by their names, groups of squares joined into one.
#include "land_heights.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzz;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
const uint32_t REFERENCE_SIZE = 0x1c;
struct Listed { Listed *next, *prev; void *its; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
void told(const Text &said, const char *title) {   // what is missing, for those who make things
    const Text its_title(wide_text(title));
    ((void(__fastcall *)(const Text *, const Text *))0x468450)(&said, &its_title);
}
struct Design {   // of a ride
    enum : uint32_t { OF_TRAIN = 0x6f4 };
    static uint8_t *of_train(void *train) { return in<uint8_t *>(train, OF_TRAIN); }
    static int32_t cars_many(uint8_t *design) { return of<uint8_t>(0xbb4230, design) ? in<int32_t>(design, 0) : in<int32_t>(design, 0x130); }
    static const uint8_t *kind(uint8_t *design) { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, design)); }
    static uint32_t of_third(uint8_t *design, uint32_t what) {   // what only the third kinds have
        const uint8_t which = kind(design)[1];
        return which >= 3 ? in(design, what) : 0;
    }
};
void *train_of(void *ride) { return of<void *>(0x59acc0, ride); }

// ---- 0x59cf00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall cars_begun(uint8_t *self) {   // each car of a train read; those of a crazy golf are marked
    g_repeats_zzzzz++;
    enum : uint32_t { ITS_TRAIN = 0x50, ITS_LINE = 0x6c, FIRST = 0xa4, CARS = 0xd0, ALL_FLAGS = 0xdc, NAME_OF = 0x40, FLAGS = 0x18, IS_GOLF = 0x2000000, PLACE = 0x6cc, NOT_SET = 0x20 };
    struct Car { void *shape; void **name; uint32_t third; };
    const auto train = [self] { return other<TRAIN>(self, ITS_TRAIN); };
    const auto line = [self] { return other<LINE>(self, ITS_LINE); };
    made_known(train());
    of(0x845e40, self);
    tell(0x59a430, self + CARS, Design::cars_many(Design::of_train(of<void *>(0x59ac60, self))));
    in(self, ALL_FLAGS) = 0;
    bool is_golf = false;
    {
        Text its;
        const Text *const name = ask<const Text *>(train(), NAME_OF, &its.block);
        const Text golf(wide_text("Tracks\\TrackedRides\\CrazyGolf\\CrazyGolf"));
        is_golf = is_same(*name, golf);
    }
    for (int32_t i = 0; i < Design::cars_many(Design::of_train(train())); i++) {
        uint8_t *const car = tell<uint8_t *>(0x59b230, self, i);
        void *made = memory(0x1c);
        if (made) {
            Text wide;
            const Bytes name(*ask<const Block *>(train(), NAME_OF, &wide.block));
            Source from;
            made = tell<void *>(0x59a5f0, made, ((Car *)car)->shape, tell<void *>(0x496610, called<void *>(0x496040), &from, &name.block), 1u);
        }
        in<void **>(self, CARS)[i] = made;
        in(self, ALL_FLAGS) |= in(car, FLAGS);
        if (is_golf) in(car, FLAGS) |= IS_GOLF;
    }
    for (void *piece = line(); piece; piece = of<void *>(0x5d49d0, piece)) made_known(piece);
    uint8_t *const its_train = train();
    tell(0x5e1f20, line(), its_train + PLACE);
    if (in(self, FIRST) == NOT_SET) {
        uint32_t *const first = &in(self, FIRST);
        const auto set = [first](const uint32_t *from) { for (uint32_t i = 0; i < 3; i++) first[i] = from[i]; };
        if (uint8_t *const found = of<uint8_t *>(0x5d5030, line())) set(tell<const uint32_t *>(0x846a90, found + 0x40, 0u));
        else if (Design::cars_many(Design::of_train(train())) <= 0) {
            static const uint32_t PLAIN[] = {0x11, 0x1c, 0x1d};
            set(PLAIN);
        } else set(of<const uint32_t *>(0x87eec0, *tell<Car *>(0x59b230, self, 0u)->name));
    }
    of(0x59be00, self);
    tell(0x59c270, self, 0u, 1u);
}

// ---- 0x5df4a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lift_trains_made(uint8_t *self) {   // one for each that waits, between two lines that its design must have
    g_repeats_zzzzz++;
    enum : uint32_t { ITS_RIDE = 0x50, MADE = 0xfc, MADE_MANY = 0x100, WAITS = 0x13c, WAITS_MANY = 0x140, WAITS_SIZE = 0x20, TRAIN_NAME = 0x24, NAME_OF = 0x3c };
    enum : uint32_t { LEFT_LINE = 0xb0, RIGHT_LINE = 0xb4, SHAPE = 0x28, HIGH = 0x6c, WHICH = 0x27c, TRAIN_SIZE = 0x3f0, SET_KIND = 0x34, SET_FROM = 0x20, SET_TO = 0x24, A_LIFT = 0x26 };
    if (in<int32_t>(self, MADE_MANY) > 0) return;
    const int32_t many = in<int32_t>(self, WAITS_MANY);
    if (!many) return;
    tell(0x5aec30, self + MADE, many);
    const auto train_name = [self] { return in<const char *>(Design::of_train(train_of(of<void *>(0x5d48d0, self))), TRAIN_NAME); };
    const auto ride = [self] { return train_of(of<void *>(0x5d4870, self)); };
    if (!train_name()) {
        Text said;
        {
            Text name;
            joined("No ThrillLiftTrain for ", &said.block, *ask<const Block *>(ride(), NAME_OF, &name.block));
        }
        told(said, "No ThrillLiftTrain");
    }
    Found found;
    {
        const char *const name = train_name();
        const Text its(name ? wide_text(name) : no_wide_text());
        tell(0x5ab230, ride(), &found, &its.block);
    }
    const auto must_have = [&](uint32_t line, const char *said_first, const char *title) {
        if (in(found.its, line)) return;
        Text said;
        {
            Text name, first;
            joined(said_first, &first.block, *ask<const Block *>(ride(), NAME_OF, &name.block));
            joined(first.block, &said.block, " thrill lift train");
        }
        told(said, title);
    };
    must_have(LEFT_LINE, "No left spline for ", "ThrillLiftTrain: missing lspline");
    must_have(RIGHT_LINE, "No right spline for ", "ThrillLiftTrain: missing rspline");
    for (int32_t i = 0; i < many; i++) {
        void *const room = memory(TRAIN_SIZE);
        uint8_t *const train = room ? tell<uint8_t *>(0x56bf80, room, 0u, 0u, 0u) : nullptr;
        ask(train, SET_KIND, (uint32_t)A_LIFT);
        tell(0x56dc80, train, &found, ride(), self, in(found.its, SHAPE), i, 0u, 0u);
        for (uint32_t side = 0; side < 2; side++) tell(0x563420, train, side, tell(0x59a100, other<RIDE>(self, ITS_RIDE), side));
        tell(0x55f4f0, train, kept((Exact)in<float>(train, HIGH) + in<float>(in<uint8_t *>(self, WAITS) + i * WAITS_SIZE, 4) + 0.001f));
        ask(train, SET_FROM, 1e-5f);
        ask(train, SET_TO, 1e-5f);
        kept_anew<true>(in<uint8_t *>(self, MADE) + i * REFERENCE_SIZE, 0xf36f64, train, 0x510800);
        in(train, WHICH) = i;
    }
}

// ---- 0x5956c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall carried_made(uint8_t *self) {   // one of each thing that the cars carry; those that none does any more are ended
    g_repeats_zzzzz++;
    enum : uint32_t { CARS = 0x208, CARRIED = 0x220, CARRIED_LAST = 0x230, CAR_PART = 0x134288c, CARRIED_PART = 0x13427cc, CARRIES = 0x9c, NAMED = 0x40, KINDS_MANY = 0x5c, KINDS = 0x60, NAME = 0xc, ITS_KIND = 0x58, TABLE = 0xf3cfdc };
    struct Carried { uint32_t reference[7]; uint8_t is_used, unused[3]; };
    static_assert(sizeof(Carried) == 0x20);
    const auto each_carried = [self](auto f) {   // until it says that it is done
        for (Listed *one = or_none(in<Listed *>(self, CARRIED)); one; one = or_none(one->next))
            if (f((Carried *)one->its)) return true;
        return false;
    };
    each_carried([](Carried *one) { return one->is_used = 0, false; });
    for (Listed *car = or_none(in<Listed *>(self, CARS)); car; car = or_none(car->next)) {
        uint8_t *const carries = in<uint8_t *>(other<CAR_PART>(car->its, 0), CARRIES);
        if (!carries) {
            uint8_t *const its = other<CAR_PART>(car->its, 0);
            Text said;
            {
                Text name;
                joined("No CID for carried item ", &said.block, *ask<const Block *>(its + NAMED, 0, &name.block));
            }
            told(said, "Missing CID");
            continue;
        }
        for (int32_t i = 0; i < in<int32_t>(carries, KINDS_MANY); i++) {
            void *const kind = in<void **>(carries, KINDS)[i];
            if (!kind) {
                char words[0x400];
                print(words, "Missing CED '%d' for CID '%S'", i, in<const uint16_t *>(carries, NAME));
                const Text title(wide_text("Missing CED")), said(wide_text(words));
                ((void(__fastcall *)(const Text *, const Text *))0x468450)(&said, &title);
            }
            const bool is_there = each_carried([kind](Carried *one) {
                if (in<void *>(other<CARRIED_PART>(one, 0), ITS_KIND) != kind) return false;
                one->is_used = 1;
                return true;
            });
            if (is_there) continue;
            Listed *const one = (Listed *)memory(sizeof(Listed));
            if (one) {
                Carried *const its = (Carried *)memory(sizeof(Carried));
                if (its) {
                    in_place::reference_null(its->reference);
                    its->reference[0] = TABLE;
                    its->reference[5] = 0;
                    in<uint8_t>(its, 0x18) = 1;
                }
                one->its = its;
            }
            void *const room = memory(0x60);
            kept_anew<true>((uint8_t *)one->its, TABLE, room ? tell<void *>(0xa31150, room, 0u, 0u, 0u) : nullptr, 0x591fd0);
            tell(0xa31340, other<CARRIED_PART>(one->its, 0), kind);
            ((Carried *)one->its)->is_used = 1;
            Listed *const last = in<Listed *>(self, CARRIED_LAST);
            one->next = last->next;
            last->next->prev = one;
            one->prev = last;
            last->next = one;
        }
    }
    for (Listed *one = or_none(in<Listed *>(self, CARRIED)); one;) {
        Listed *const next = or_none(one->next);
        Carried *const its = (Carried *)one->its;
        if (!its->is_used) {
            unlink((Node *)one);
            if (one->its) {
                of(0x593900, its);
                reference_ended(its->reference);
                destroyed(its);
            }
            destroyed(one);
        }
        one = next;
    }
}

// ---- 0x5e77c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall piece_tried(uint8_t *self, void *squares, void *shape, int32_t x, int32_t y, int32_t z, uint32_t turned, uint32_t is_from_end, uint8_t *of_design, void *slope, void *asked, uint8_t is_looked_at, void *turn, void *must_join, uint32_t how_joined, uint32_t joins, uint32_t also, uint32_t over) {   // a piece of track in its place, or turned the other way there: whether it can stand, and joins what it must
    g_repeats_zzzzz++;
    enum : uint32_t { ITS_RIDE = 0x50, SHAPE_OF = 8, HAS_ENDS = 0x1a8, HIGHEST = 0x34, PLACE = 0x40, BEFORE = 0x158, AFTER = 0x174, JOINED_TABLE = 0xf35618, JOIN = 0x4e6410, PIECE_SIZE = 0xe0 };
    enum How : uint32_t { FITTING, NOT_FITTING, EITHER_WAY };
    const auto ride = [self] { return other<RIDE>(self, ITS_RIDE); };
    of(0x59ac60, ride());
    const uint32_t its_shape = of(0x59a2d0, shape), its_slope = of(0x59a2d0, slope);
    const bool from_end = (uint8_t)is_from_end;
    for (uint32_t is_other_way = 0; is_other_way < 2; is_other_way++) {
        const uint32_t has_ends = Design::of_third(Design::of_train(train_of(ride())), HAS_ENDS) != 0;
        int32_t by_x, by_y, by_z;
        if (!tell<uint8_t>(0xbc9570, squares, its_shape, in(of_design, SHAPE_OF), its_slope, is_from_end, turned, is_other_way, &by_x, &by_y, &by_z, has_ends)) continue;
        if (is_other_way && !tell<uint8_t>(0x5d5550, self, in(of_design, SHAPE_OF))) continue;
        const int32_t its_x = by_x + x, its_y = by_y + y, its_z = by_z + z;
        uint32_t fits = 0;
        void *const near_one = tell<void *>(0x59af70, ride(), its_x, its_y, its_z, is_from_end, of_design, slope, is_other_way, joins, also, &fits);
        const bool is_fit = (uint8_t)fits;
        if (near_one) {
            if (must_join && near_one != must_join) continue;
            if (how_joined != EITHER_WAY && (how_joined == FITTING ? !is_fit : how_joined != NOT_FITTING || is_fit)) continue;
        }
        uint8_t *made = (uint8_t *)memory(PIECE_SIZE);
        if (made) made = tell<uint8_t *>(0x5d08a0, made, is_from_end, of_design, slope, its_x, its_y, its_z, is_other_way, from_end ? near_one : nullptr, from_end ? fits : 0u, from_end ? nullptr : near_one, from_end ? 0u : fits);
        if (!made) continue;
        if (is_looked_at) {
            const uint32_t nowhere[3] = {};
            uint8_t *const piece = tell<uint8_t *>(0x5e6c30, self, made, nowhere, is_from_end, 0u, 0u, 0u);
            const auto join = [piece](uint32_t side, void *with) { kept_anew(piece + side, JOINED_TABLE, with, JOIN); };
            bool is_after = false, is_before = false;
            if (near_one) {
                if (!other<PIECE>(piece, BEFORE)) join(BEFORE, near_one), is_after = true;
                else if (!other<PIECE>(piece, AFTER)) join(AFTER, near_one), is_before = true;
            }
            if (turn) tell(0x846a50, piece + PLACE, turn);
            const uint32_t side = ask(piece + PLACE, 0x24), height = in(piece, 0x6c);
            const uint32_t highest = called<const uint8_t *>(0x40e0b0)[0x14] ? ~0u : in((void *)Design::kind(Design::of_train(train_of(of<void *>(0x5d48d0, self)))), HIGHEST);
            if (!tell<uint8_t>(0x843b20, piece + PLACE, in(piece, 0x64), in(piece, 0x68), &height, &side, 0u, 0xfu, highest, 0u, 0u, 0u, over)) {
                of(0xbd1880, made);
                destroyed(made);
                made = nullptr;
            }
            if (is_after) join(BEFORE, nullptr);
            if (is_before) join(AFTER, nullptr);
            ask(piece, 0, 1u);
            if (!made) continue;
        }
        return !ask(asked, 0, ride(), made);
    }
    return 1;
}

// ---- 0x4f8100 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall designer_shows(uint8_t *self, void *ride, uint32_t) {   // another ride, or none; what does not go for it is hidden
    g_repeats_zzzzz++;
    enum : uint32_t { MADE = 0x5c4, MADE_PART = 0x5c8, ITS_TRAIN = 0x5cc, ITS_RIDE = 0x5d0, TRAINS_MANY = 0x5d4, SHAPE = 0x5dc, LINES = 0x5d8, WAITS = 0x65c, COLOURS = 0x130, VIEW = 0x148, OF_TRAIN = 0x360, A_PART = 0x12f51b4 };
    enum : uint32_t { SPEED = 0x1ec, FIRST = 0x1fc, BRAKE = 0x208, SECOND = 0x20c, SPEED_MOST = 0xb0, HAS_BRAKES = 0xe4, HAS_FLAT = 0x1a4, SOME = 0x1d8, IS_CLOSED = 0x80c, IS_FLAT = 0x810 };
    void *&train = in<void *>(self, ITS_TRAIN), *&shown = in<void *>(self, ITS_RIDE);
    const auto each_button = [self](uint32_t function) {
        of(function, in<void *>(self, SOME + 4));
        of(function, in<void *>(self, SOME + 8));
        for (uint32_t one = 0x154; one <= 0x1a8; one += 4) of(function, in<void *>(self, one));
    };
    if (train) tell(0x5b56c0, train, 0u);
    if (shown) {
        tell(0x59ab70, shown, self + COLOURS);
        tell(0x8450f0, in<uint8_t *>(self, ITS_RIDE) + 0x40, 0u);
    }
    in<void *>(self, MADE) = ride;
    in(self, 0x60c) = 0;
    tell(0x4bb920, in<void *>(self, VIEW), 0u, ~0u);
    deleted(in<void *>(self, WAITS));
    in(self, WAITS) = 0;
    tell(0x4bbae0, in<void *>(self, VIEW), 0u);
    tell(0x5d1f20, in<void *>(self, LINES), 0u);
    of(0x4f1df0, self);
    if (void *const its = in<void *>(self, MADE)) {
        in<void *>(self, MADE_PART) = part_in(its, A_PART);
        void *const again = in<void *>(self, MADE);
        train = again ? part_in(again, TRAIN) : nullptr;
        shown = train ? other<RIDE>(train, OF_TRAIN) : nullptr;
        if (shown) tell(0x59ab30, shown, self + COLOURS);
        if (train)
            if (const uint32_t most = in(Design::of_train(train), SPEED_MOST)) tell(0x6a8350, in<void *>(self, SPEED), -0x2d0, 0x2d0, most);
        tell(0x6a8350, in<void *>(self, FIRST), 0u, 0x1eu, 1u);
        tell(0x6a8350, in<void *>(self, SECOND), 1u, 0x1eu, 1u);
        static const uint32_t BRAKES[] = {BRAKE, SECOND};
        for (const uint32_t one : BRAKES) {
            const GameTextRef found("TrackDesigner_BrakeSpeed_TT");
            const Text its_text(words_of(found));
            tell(0x6ae070, in<void *>(self, one), &its_text.block);
        }
        if (train) tell(0x5b56c0, train, 1u);
    } else {
        in(self, MADE_PART) = 0;
        train = shown = nullptr;
        tell(0x4f3cf0, self, 0u);
    }
    enum : uint32_t { SHOW = 0x6afc20, HIDE = 0x6b0990 };
    if (shown) {
        self[0x7f0] = 0;
        of(in(Design::of_train(train), HAS_BRAKES) ? SHOW : HIDE, in<void *>(self, SOME));
        each_button(SHOW);
        struct Chosen {
            uint32_t words[23];
            Chosen() { tell(0x5d1e60, this, 1u); }
            Chosen(const Chosen &) = delete;
            ~Chosen() { of(0x5d24b0, this); }
        } chosen;
        tell(0x59d940, shown, &chosen);
        const float size[2] = {32.0f, 32.0f};
        if (!tell<uint8_t>(0x4f1e60, self, &chosen, self, self + 0x7e0, size)) of(HIDE, in<void *>(self, 0x5c0));
        const uint32_t is_closed = in<uint8_t>(&chosen, 0x25) != 0;
        in(self, IS_CLOSED) = is_closed;
        tell(0x4ee3a0, self, self + 0x5e4, is_closed);
        in(self, IS_FLAT) = Design::of_third(Design::of_train(train), HAS_FLAT) != 0;
        if (void *const its = tell<void *>(0x5d2020, &chosen, 3u)) {
            in(self, SHAPE) = of(0x5d0630, its);
            in(self, SHAPE + 4) = of(0x5d0640, its);
        }
    } else {
        of(HIDE, in<void *>(self, SOME));
        each_button(HIDE);
    }
    in(self, TRAINS_MANY) = shown ? of(0x59b030, shown) : 0;
    tell(0x4f3cf0, self, shown ? 1u : 0u);
    tell(0x4f5530, self, 1u, 0u, 0u, 0u);
    of(0x4f5060, self);
    tell(0x4f41c0, self, 0u);
}

// ---- 0xb4bfc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall effects_found(uint8_t *self) {   // "particlestart01" and "particleend01" in a shape, and on until there is no other: each names what is seen between the two
    g_repeats_zzzzz++;
    enum : uint32_t { SHAPE = 0xa8, EFFECTS = 0xd4, EFFECTS_MANY = 0xd8, WHERE = 0x862480, PLACE_OF = 0x8619e0, FIND = 4 };
    struct Effect { uint8_t reference[0x14]; void *its; uint32_t from, from_more, to, to_more; };
    static_assert(sizeof(Effect) == 0x28);
    Effect *&all = in<Effect *>(self, EFFECTS);
    int32_t &many = in<int32_t>(self, EFFECTS_MANY);
    const auto object = [&](int32_t i) { return in<void *>(in<void *>(&all[i], 4), 0xc); };
    for (int32_t i = 0; i < many; i++) {
        void *const its = object(i);
        if (!its) continue;
        made_known(its);
        deleted(object(i));
    }
    if (all) {
        uint32_t *const counted = (uint32_t *)all - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, sizeof(Effect), counted[0], 0xb4b4a0);
        freed(counted);
        all = nullptr;
    }
    many = 0;
    const auto shape = [self] { return in<void *>(self, SHAPE); };
    for (uint32_t number = 1;; number++) {
        char start_name[0x80], end_name[0x80];
        print(start_name, number <= 9 ? "particlestart0%d" : "particlestart%d", number);
        print(end_name, number <= 9 ? "particleend0%d" : "particleend%d", number);
        Text start(wide_text(start_name)), end(wide_text(end_name));
        const auto looked_for = [&](Text &name) { return ask<int32_t>(shape(), FIND, &name.block, 0u); };
        const auto named = [&](Text &name, int32_t which) {   // (its whole name)
            const char *const whole = tell<const char *>(WHERE, shape(), which);
            let_go(name.block);
            name.block = whole ? wide_text(whole) : no_wide_text();
        };
        const int32_t from = looked_for(start);
        if (from == -1) return;
        named(start, from);
        const int32_t to = looked_for(end);
        named(end, to);
        const int32_t place = tell<int32_t>(0xbced70, &start.block, (uint32_t)'_', 0u);
        if (place == -1) continue;
        const Text folder(wide_text("ParticleEffects\\"));
        Text name, file;
        part_of_text(start.block, &name.block, place + 1, -1);
        joined(name.block, &file.block, ".frw");
        Text path(folder.block);
        path.block->holders++;
        added(path.block, file.block);
        void *const effect = tell<void *>(0x9c5d50, called<void *>(0x9c5560), &path.block);
        if (!effect) continue;
        const int32_t which = many;
        tell(0xb4b690, &all, which + 1);
        all[which].from = tell(PLACE_OF, shape(), from, &all[which].from_more);
        all[which].to = tell(PLACE_OF, shape(), to, &all[which].to_more);
        all[which].its = effect;
        uint8_t *const reference = all[which].reference;
        forget(reference);
        refer(reference, of<uint8_t *>(0x805700, effect));
        tell(0x9d4e40, effect, 0u);
        tell(0xb48c10, self, which, 0u);
    }
}

// ---- 0xba1e90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall groups_joined(uint8_t *self, int32_t from_x, int32_t from_y, int32_t group) {   // from a square on, all of its kind beside it is of one group; what the others held is that one's
    g_repeats_zzzzz++;
    enum : uint32_t { WIDE = 0x64, HIGH = 0x68, SQUARES = 0x6c, GROUPS = 0x74, GROUPS_MANY = 0x78, KIND_PART = 0x13d05fc, HELD_PART = 0x13d0634, KIND = 4, HELD = 0x5c, IS_CHANGED = 0x79, FIRST_ROOM = 100, LISTED = 0xc4, WHOSE = 0x98 };
    struct Square { int32_t group; uint32_t more[5]; };
    struct Group { uint8_t bytes[0xb8]; };
    struct Place { uint8_t x, y; };
    const auto group_at = [self](int32_t i) { return (uint8_t *)(in<Group *>(self, GROUPS) + i); };
    const auto square_at = [self](int32_t x, int32_t y) { return in<Square *>(self, SQUARES) + in<int32_t>(self, WIDE) * y + x; };
    const uint8_t *const kind = other<KIND_PART>(group_at(group), KIND);
    const int32_t many = in<int32_t>(self, GROUPS_MANY);
    Square *const first = square_at(from_x, from_y);
    int32_t *const taken = (int32_t *)room_for_many(many * 4);   // (how many squares from each)
    for (int32_t i = 0; i < many; i++) taken[i] = 0;
    if (first->group != -1) taken[first->group]++;
    first->group = group;
    struct Waiting { Place *all; int32_t room; } waiting;
    waiting.all = (Place *)room_for_many(FIRST_ROOM * sizeof(Place));
    waiting.room = FIRST_ROOM;
    waiting.all[0] = {(uint8_t)from_x, (uint8_t)from_y};
    for (int32_t left = 1; left > 0;) {
        const Place place = waiting.all[--left];
        static const struct { int8_t x, y; } BESIDE[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (const auto &side : BESIDE) {
            const int32_t x = place.x + side.x, y = place.y + side.y;
            if (x < 0 || y < 0 || x >= in<int32_t>(self, WIDE) || y >= in<int32_t>(self, HIGH)) continue;
            const int32_t its = square_at(x, y)->group;
            if (its < 0 || its == group || other<KIND_PART>(group_at(its), KIND) != kind) continue;
            Square *const square = square_at(x, y);
            taken[square->group]++;
            group_at(its)[IS_CHANGED] = 1;
            square->group = group;
            if (left >= waiting.room) tell(0xb995d0, &waiting, left * 2);
            waiting.all[left++] = {(uint8_t)x, (uint8_t)y};
        }
    }
    for (int32_t i = 0; i < many; i++) {
        if (taken[i] <= 0 || i == group) continue;
        uint8_t *const held = other<HELD_PART>(group_at(i), HELD);
        if (!held) continue;
        for (Listed *one = in<Listed *>(held, LISTED); one && one->prev;) {   // (from the last to the first)
            Listed *const before = one->prev->prev ? one->prev : nullptr;
            unlink((Node *)one);
            one = before;
        }
        of(0xba9490, held);
        if (other<HELD_PART>(group_at(group), HELD)) continue;
        in(held, WHOSE) = group;
        kept_anew<true>(group_at(group) + HELD, 0xf9cf18, held, 0xb9bfa0);
        reference(group_at(i), HELD).let_go();
    }
    if (waiting.all) freed(waiting.all);
    freed(taken);
}

// ---- 0xbb0d30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall row_placed(uint8_t *self, uint32_t way, int32_t x, int32_t y, int32_t many, uint8_t is_on_top, void *kind) {   // a row of pieces of a kind made and shown from a square on, as the player moves it
    g_repeats_zzzzz++;
    enum : uint32_t { KIND_PART = 0x13d05fc, PIECE_PART = 0x130bbec, PLACE = 0x40, KIND = 0x1b0, PIECES = 0x1d4, PIECES_MANY = 0x1d8, LAST_X = 0x1dc, LAST_Y = 0x1e0, WAY = 0x1e4, SHOWN = 0x1e8, SHOWN_MANY = 0x1ec, HEIGHTS = 0x1313c60 };
    enum Shape : uint32_t { LAST = 6, MIDDLE = 7, FIRST = 8 };
    enum Way : uint32_t { X_BACK, Y_BACK, X_ON, Y_ON };
    const auto own_kind = [self] { return other<KIND_PART>(self, KIND); };
    const auto piece_at = [self](int32_t i) { return other<PIECE_PART>(in<uint8_t *>(self, PIECES) + i * REFERENCE_SIZE, 0); };
    uint32_t bounds[6], squares[6];
    of(0x843900, bounds);
    ask(self + PLACE, 0x1c, bounds);
    if (!kind) kind = own_kind();
    if (many < 2) return;
    if (kind != own_kind() || way != in(self, WAY) || many != in<int32_t>(self, PIECES_MANY)) {
        for (int32_t i = 0; i < in<int32_t>(self, PIECES_MANY); i++) of(0x4ad740, in<uint8_t *>(self, PIECES) + i * REFERENCE_SIZE);
        tell(0xbb0370, self + PIECES, many);
        in(self, WAY) = way;
        kept_anew<true>(self + KIND, 0xf9c950, kind, 0xb956f0);
        if (in<void *>(self, SHOWN)) {
            freed(in<void *>(self, SHOWN));
            in(self, SHOWN) = 0;
        }
        if (many) in<void *>(self, SHOWN) = room_for_many(many);
        in<int32_t>(self, SHOWN_MANY) = many;
        for (int32_t i = 0; i < many; i++) {
            const int32_t from_end = many - i - 1;
            int32_t by_x = 0, by_y = 0;
            switch (in(self, WAY)) {
            case X_BACK: by_x = from_end; break;
            case X_ON: by_x = i; break;
            case Y_ON: by_y = i; break;
            case Y_BACK: by_y = from_end; break;
            }
            const uint32_t shape = tell(0xba4b90, own_kind(), (uint32_t)(!i ? FIRST : i < many - 1 ? MIDDLE : LAST));
            void *const room = memory(0x130);
            kept_anew<true>(in<uint8_t *>(self, PIECES) + i * REFERENCE_SIZE, 0xf30b3c, room ? tell<void *>(0x84cae0, room, 0u, 0u, 0u) : nullptr, 0x4aa7e0);
            ask(piece_at(i) + PLACE, 0x80, shape, by_y, by_x, 0u, in(self, WAY), 0u, 1u);
            tell(0x84b150, piece_at(i) + PLACE, self);
            in<uint8_t *>(self, SHOWN)[i] = 1;
        }
        in(self, LAST_X) = in(self, LAST_Y) = ~0u;
    }
    if (x != in<int32_t>(self, LAST_X) || y != in<int32_t>(self, LAST_Y)) {
        const bool is_by_y = in(self, WAY) == X_BACK || in(self, WAY) == X_ON;
        of(0x843900, squares);
        const int32_t further = in<int32_t>(self, PIECES_MANY) - 1;
        tell(0x843980, squares, x, y, is_by_y ? x : x + further, is_by_y ? y + further : y, 0u, 0u);
        const auto heights = [] { return one_of(HEIGHTS, 0x88, 0x8dd190); };
        uint32_t height = bounds[4], nothing;
        if (is_on_top) height = tell(0x8dcee0, heights(), squares);
        tell(0x8dee80, heights(), squares, height, 0u);
        nothing = 0;
        tell(0x843d60, self + PLACE, 1u, x, y, &height, &nothing, 0u, 0xfu, 0u, 0u, 0u, 1u);
        in<int32_t>(self, LAST_X) = x, in<int32_t>(self, LAST_Y) = y;
    }
    int32_t group = -1;
    if (in<int32_t>(self, PIECES_MANY) > 1)
        if (uint8_t *const first = piece_at(0)) {
            enum : uint32_t { WIDE = 0x64, HIGH = 0x68, SQUARES = 0x6c, SQUARE_SIZE = 0x18 };
            const int32_t its_y = in<int32_t>(first, HIGH), its_x = in<int32_t>(first, WIDE);
            uint8_t *const buildings = called<uint8_t *>(0x491140);
            const int32_t wide = in<int32_t>(buildings, WIDE);
            if (its_x >= 0 && its_y >= 0 && its_x < wide && its_y < in<int32_t>(buildings, HIGH)) group = in<int32_t>(in<uint8_t *>(buildings, SQUARES) + (its_y * wide + its_x) * SQUARE_SIZE, 0);
        }
    bool is_others = false;   // (is anyone else's there)
    for (void *one = of<void *>(0xbaf4d0, (void *)group); one && !is_others; one = of<void *>(0xbaf570, one)) is_others = one != self;
    if (!is_others) tell(0xba94c0, tell<void *>(0xb9f470, called<void *>(0x491140), group), 2u);
}

// ---- 0x839870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall thing_put_down(uint8_t *self, void *) {   // what the player holds, paid for and put into the park; or that there is no money for it is told
    g_repeats_zzzzz++;
    enum : uint32_t { IS_SHOWN = 0x184, IS_ALWAYS = 0x1e8, IS_ALLOWED = 0x154, KIND = 0x15c, KIND_PART = 0x1310f90, WHAT = 0x16c, PRICE = 0x2cc, MONEY = 0x1305dd8, HEIGHTS = 0x1313c60, HEIGHTS_FLAGS = 0x1313c64, FILMS = 0x1106e38 };
    const auto money = [] { return at<void *>(MONEY) ? at<void *>(MONEY) : called<void *>(0x6c1da0); };
    const auto heights = [] { return one_of(HEIGHTS, 0x88, 0x8dd190); };
    const auto land_is_changed = [] { return at<uint32_t>(0x10edc38) && at<uint8_t>(HEIGHTS_FLAGS) & 2; };
    if (!self[IS_SHOWN] && !self[IS_ALWAYS]) return;
    if (!self[IS_ALLOWED]) return;
    made_known(land_there());
    if (in(self, WHAT)) {
        uint8_t *const kind = part_of(self + KIND, KIND_PART);
        const int32_t price = in<int32_t>(in<void *>(self, PRICE), 0x104);
        void *const purse = money();
        if (price > 0 && in<int32_t>(purse, 0x58) < price && !(in<uint8_t>(purse, 0x68) & 1)) of(0x6bdf10, money());
        else {
            if (void *const sounds = at<void *>(0x1342708))
                if (of<uint8_t>(0x41b160, sounds)) of(0xa1f8c0, sounds);
            tell(0x6b8a00, inside(kind, 0x40), 0u);
            tell(0x6bce00, money(), in(self, 0x2dc), 0u, 0u, 0u);
            heights();
            if (land_is_changed()) {
                const uint32_t much = in(heights(), 0x64);
                tell(0x6bce00, money(), much, 3u, 0u, 0u);
            }
            of(0x6c2090, in<void *>(self, PRICE));
            void *const next = memory(0x120);
            in<void *>(self, PRICE) = next ? tell<void *>(0x6c3050, next, 0u, 0u, 0u) : nullptr;
            in<float>(self, 0x2d0) = in<float>(self, 0x2d4) = -1.0f;
            const uint32_t one = of(0x838ac0, self), two = of(0x838b60, self);
            const uint32_t place[3] = {in(self, 0x170), in(self, 0x174), in(self, 0x178)};
            void *const room = memory(0x1c0);
            uint8_t *thing = room ? tell<uint8_t *>(0x830740, room, 0u, 0u, 0u) : nullptr;
            const uint32_t turned = in<uint16_t>(in<void *>(self, WHAT), 8) == 4 ? in(self, 0x18c) : 0;
            const auto put = [&](uint32_t function, uint32_t x, uint32_t y, float higher) { tell(function, thing, kind, one, two, x, y, turned, place, higher); };
            if (of<uint8_t>(0x838980, in<void *>(self, WHAT))) {
                const auto beneath = [self] { return other<0x13063bc>(self, 0x1ec); };   // (what it stands on)
                enum : uint32_t { WAY = 0x8b };
                float higher = 0;
                const uint32_t height = in(self, 0x20c);
                if (beneath() && beneath()[WAY] && ask(beneath(), 0x30) != 3) higher = kept((Exact)in<float>(self, 0x218) - in<int32_t>(self, 0x210));
                put(0x82abf0, in(self, 0x210), height, higher);
                if (beneath() && (beneath()[WAY] == 1 || beneath()[WAY] == 2)) tell(0x827990, thing, 1u);
            } else {
                const uint32_t height = of<uint8_t>(0x838960, in<void *>(self, WHAT)) ? in(self, 0x17c) : in(self, 0x188);
                put(self[0x114] ? 0x82abf0 : 0x82ada0, in(self, 0x1d8), height, 0);
            }
            enum : uint32_t { SHAPE = 0x9c, HAS_FILM = 1 << 25, NOW = 0x844, OPTIONS = 0x84c };
            const auto shape = [&] { return in<uint8_t *>(thing, SHAPE); };
            if (in(shape(), 4) & HAS_FILM) {
                uint8_t *films = at<uint8_t *>(FILMS);
                const int32_t now = in<int32_t>(films, NOW);
                uint8_t *const film = now >= 0 && now < in<int32_t>(films, 0x18) ? in<uint8_t **>(films, 0x14)[now] : in<uint8_t *>(films, 0x1c);
                const auto is_named = [&] {
                    if (!film[0x5c]) return false;
                    const int32_t *const which = *in<const int32_t **>(*in<uint8_t **>(shape(), 0x54), 0x18);
                    return which && *which > 0 && *which <= 3;
                };
                if (!is_named()) {
                    in(thing, 0x1b0) = tell(0x45eea0, films + OPTIONS, now);
                    films = at<uint8_t *>(FILMS);
                }
                const uint32_t which = in(films, NOW), its = of(0x41bf20, shape());
                tell(0x82af50, thing, tell(0x463530, films, which, its));
            }
            made_known(thing);
            if (!tell<uint8_t>(0x83fab0, called<void *>(0x841750), thing)) {
                ask(thing, 0, 1u);
                thing = nullptr;
            }
            called(0x85c890);
            const uint32_t looked_at = 0xf77200;
            tell(0x8294a0, thing, &looked_at);
            enum : uint32_t { SCENERY = 0, FOR_WORLD = 0x1c, LAST_PUT = 0x12f56d8 };
            const uint32_t is_what = in(shape(), 0x48);
            if (is_what == SCENERY) tell(0x8d3590, land_there(), thing);
            else if (is_what == FOR_WORLD)
                if (void *const place_of = in<void *>(in<void *>(self, 0x2a8), 0xc))
                    if (void *const world = of<void *>(0x491390, place_of)) {
                        uint32_t reference[7];
                        tell(0x40f6e0, reference, thing);
                        tell(0x5c0e30, world, reference, 0u, 1u);
                        of(0x40f730, reference);
                    }
            at<uint32_t>(LAST_PUT) = in(self, 0x1dc);
        }
    }
    heights();
    if (land_is_changed()) of(0x8de200, heights());
}

// ---- 0xcaea60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
const char *bytes_of(Block &text) {   // a text's letters, with their end
    if (text->room <= text->length || text->bytes[text->length]) {
        tell(0xbd02b0, &text, text->length);
        text->bytes[text->length] = 0;
    }
    return text->bytes;
}
void __fastcall overlay_opened(uint8_t *self) {   // a library that lies over another: the files that both have, and those of its own
    g_repeats_zzzzz++;
    enum : uint32_t { NAME = 0x24, FOLDER = 0x28, COMMON = 0x5c, UNIQUE = 0x60, OWN_FILES = 0x64, FILES = 0xa8, LISTED = 0xe0, IN_ALL = 0xec, IS_OPEN = 0xf8, TAKEN = 0xfc, STATES = 0x100, IS_SHARED = 0x108, FILE_SIZE = 0xbc, WIDENED = 0xbcfef0 };
    if (self[IS_OPEN]) return;
    Block &name = in<Block>(self, NAME);
    const auto is_one = [] { return called<uint8_t>(0xbda0a0) != 0; };   // (one file for both)
    const auto told_missing = (void(__cdecl *)(const char *, ...))0xbdab30;
    const auto opened = [&](void *room, const Block *file) { return tell<void *>(0xc3c3e0, room, file, &name, (uint32_t)self[IS_SHARED]); };
    const auto opened_with = [&](const char *ending) -> void * {
        void *const room = memory(FILE_SIZE);
        if (!room) return nullptr;
        Text whole;
        return opened(room, tell<const Block *>(0x403e10, &name, &whole.block, ending));
    };
    const auto end = [self](uint32_t which) { deleted(in<void *>(self, which)), in(self, which) = 0; };
    void *&common = in<void *>(self, COMMON), *&unique = in<void *>(self, UNIQUE);
    if (is_one()) {
        void *const room = memory(FILE_SIZE);
        common = room ? opened(room, &name) : nullptr;
    } else common = opened_with(".Common");
    if (!tell<uint8_t>(0xc41060, common, self, 0u)) {
        end(COMMON);
        const char *const what = is_one() ? " " : " common ";
        told_missing("Resource_OverlayData::Resource_OverlayData: no%soverlay file for %s\n", what, bytes_of(name));
    }
    if (!is_one()) {
        unique = opened_with(".Unique");
        if (!tell<uint8_t>(0xc41060, unique, self, common)) {
            end(UNIQUE);
            told_missing("Resource_OverlayData::Resource_OverlayData: no unique overlay file for %s\n", bytes_of(name));
        }
    } else unique = nullptr;
    void *const with_names = is_one() ? common : unique;
    int32_t many = 0;
    if (with_names) {
        looks_in(self + FILES, 0, self + FOLDER);
        looks_in(self + FILES, 1, self + OWN_FILES);
        many = of<int32_t>(0xc3abe0, with_names);
        for (int32_t i = 0; i < many; i++) {
            Text file;
            {
                Text number;
                tell(0xcae390, &name, &file.block, tell<void *>(0xc3c6d0, with_names, &number.block, i));
            }
            struct Both {
                uint8_t *self;
                Text file, own;
            } both;
            both.self = self;
            tell(WIDENED, &both.file.block, &file.block);
            tell(WIDENED, &both.own.block, &name);
            Source made;
            void *const from = (void *)call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)&made, (uint32_t)(uintptr_t)&file, sizeof(Source),
                                                          [](uint8_t *area, void *context) {
                                                              const Both &its = *(const Both *)context;
                                                              ((void(__fastcall *)(void *, const Text *, void *, const Text *))0xc07a90)(area, &its.own, its.self + FOLDER, &its.file);
                                                          },
                                                          (void *)&both);
            looks_in(self + OWN_FILES, i, from);
        }
    }
    ask(self + FILES, 4, self + LISTED);
    const auto looks_in_file = [self](uint32_t place, void *file) {
        if (!file) return;
        Source made;
        looks_in(self + OWN_FILES, place, tell<void *>(0xbd9b20, &made, file));
    };
    looks_in_file(many, unique);
    looks_in_file(many + 1, common);
    self[IS_OPEN] = 1;
    const auto let_go_of = [self](uint32_t which) {
        if (in<void *>(self, which)) freed(in<void *>(self, which));
        in(self, which) = 0;
    };
    let_go_of(STATES);
    let_go_of(TAKEN);
    if (common)
        if (const int32_t all = of<int32_t>(0xc3abf0, common)) {
            in<void *>(self, STATES) = room_for_many(all * 4);
            in<void *>(self, TAKEN) = room_for_many(all * 4);
            for (int32_t i = 0; i < all; i++) in<uint32_t *>(self, STATES)[i] = self[IS_SHARED] ? 0 : 3, in<int32_t *>(self, TAKEN)[i] = -1;
        }
    Listed *const link = (Listed *)(self + IN_ALL);
    unlink((Node *)link);
    Listed *const last = in<Listed *>(called<void *>(0xc374c0), 0x74);
    link->next = last->next;
    last->next->prev = link;
    link->prev = last;
    last->next = link;
    of(0xc20f60, self);
}

struct WrittenFile {   // with a sum of all that is in it
    uint32_t room[4], sum;
    uint16_t key, unused;
    explicit WrittenFile(const Block *name) { tell(0x7faa80, this, name); }
    WrittenFile(const WrittenFile &) = delete;
    ~WrittenFile() { of(0x7faa20, this); }
    bool is_well() { return of<uint8_t>(0xbe40d0, this) != 0; }
    void writes(const uint32_t &number) {
        tell(0xbe4060, this, &number, 4u);
        for (uint32_t i = 0; i < 4; i++) {   // (each byte is a part of the sum, by a key that it changes)
            const uint8_t hidden = (uint8_t)(((const uint8_t *)&number)[i] ^ (key >> 8));
            sum += hidden;
            key = (uint16_t)(0x58bf - (hidden + key) * 0x3193);
        }
    }
};
struct WrittenKinds {   // the kinds of thing that a file has in it
    uint32_t room[4], ids_many, more;
    uint8_t **all;
    uint32_t still_more[2], ids;
    explicit WrittenKinds(void *of_thing) { tell(0x804590, this, of_thing); }
    WrittenKinds(const WrittenKinds &) = delete;
    ~WrittenKinds() { of(0x802bb0, this); }
    uint8_t **of_writer(void *writer) {
        uint8_t was_there;
        uint32_t which;
        const uint32_t id = ask(writer, 4);
        if (!((uint8_t(__fastcall *)(const uint32_t *, uint32_t, uint32_t, uint32_t *, uint8_t *))0x801450)(&id, ids_many, ids, &which, &was_there)) return nullptr;
        return all + which;
    }
};
uint8_t failed(const char *message) { return box_says(new_box(0), message), 0; }

// ---- 0x804650 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall park_written(const Block *name, void *whose) {   // a file, the one there before kept as ".bak": how much there is of each kind, then each of those that write into it
    g_repeats_zzzzz++;
    enum : uint32_t { WRITERS = 0x10f06d0, IS_FILE = 0xbe45e0, END_FILE = 0xbe4650 };
    const auto is_file = [](const Block &its) { const Bytes path(its); return of<uint8_t>(IS_FILE, &path) != 0; };
    const auto end_file = [](const Block &its) { const Bytes path(its); of(END_FILE, &path); };
    if (is_file(*name)) {
        Text before;
        joined(*name, &before.block, ".bak");
        if (is_file(before.block)) end_file(before.block);
        const Bytes to(before.block), from(*name);
        ((void(__fastcall *)(const Bytes *, const Bytes *))0xbe46c0)(&from, &to);
    }
    WrittenFile file(name);
    if (!file.is_well()) return failed("FD_FailedToOpenFileToWriteToIt");
    const auto each_writer = [](auto f) {
        for (Listed *one = or_none(at<Listed *>(WRITERS)); one; one = or_none(one->next)) f(one->its);
    };
    uint32_t heading[7];
    of(0x80a5d0, heading);
    if (whose) ask(whose, 0x24, heading);
    each_writer([&](void *one) { ask(one, 0x18, heading); });
    if (whose) ask(whose, 0x28, heading);
    ((void(__fastcall *)(void *, void *))0x801d50)(heading, &file);
    WrittenKinds kinds(nullptr);
    each_writer([&](void *one) {
        uint8_t **const kind = kinds.of_writer(one);
        if (kind && *kind) (*kind)[8] = 1;
    });
    of(0x801c90, &kinds);
    tell(0x802ce0, &kinds, &file);
    uint32_t many = 0;
    each_writer([&](void *one) { many += kinds.of_writer(one) != nullptr; });
    file.writes(many);
    each_writer([&](void *one) { tell(0x802e30, &kinds, one, &file); });
    if (!file.is_well()) {
        end_file(*name);
        return failed("FD_FailedToWriteToIt");
    }
    if (whose) ask(whose, 0x2c);
    return 1;
}

// ---- 0x804d50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct GivenReference { uint32_t words[5]; };
uint8_t __fastcall thing_written(const Block *name, uint32_t, GivenReference thing) {   // a thing, and all that it and those need, into a file; the reference to it is the callee's
    g_repeats_zzzzz++;
    enum : uint32_t { HOLDS = 0xc, NEEDS = 0x800a00, ROOM_MORE = 0x100, KIND_ID = 4, WRITES = 0x18 };
    enum Went { NOT_OPENED, BADLY, WELL };
    void *const first = in<void *>((void *)(uintptr_t)thing.words[1], HOLDS);
    const auto written = [&]() -> Went {
        WrittenFile file(name);
        if (!file.is_well()) {
            failed("FD_FailedToOpenFileToWriteToIt");
            return NOT_OPENED;
        }
        WrittenKinds kinds(first);
        struct Things { void **all; int32_t room; } needed = {(void **)room_for_many(ROOM_MORE * 4), ROOM_MORE}, things = {(void **)room_for_many(ROOM_MORE * 4), ROOM_MORE};
        things.all[0] = first;
        int32_t many = 1;
        for (int32_t i = 0; i < many; i++) {   // (more are found as it goes on)
            int32_t needed_many = 0;
            tell(NEEDS, things.all[i], &needed, &needed_many);
            for (int32_t k = 0; k < needed_many; k++) {
                void *const one = needed.all[k];
                if (!kinds.of_writer(one)) continue;
                int32_t place = 0;
                while (place < many && things.all[place] != one) place++;
                if (place < many) continue;
                if (many == things.room) tell(0x44da90, &things, many + ROOM_MORE);
                things.all[many++] = one;
            }
        }
        for (int32_t i = 0; i < many; i++) {
            uint8_t **const kind = kinds.of_writer(things.all[i]);
            if (kind && *kind) (*kind)[8] = 1;
        }
        of(0x801c90, &kinds);
        uint32_t heading[7];
        of(0x80a5d0, heading);
        for (int32_t i = 0; i < many; i++) ask(things.all[i], WRITES, heading);
        ((void(__fastcall *)(void *, void *))0x801d50)(heading, &file);
        tell(0x802ce0, &kinds, &file);
        file.writes((uint32_t)many);
        for (int32_t i = 0; i < many; i++) tell(0x802e30, &kinds, things.all[i], &file);
        const bool is_well = file.is_well();
        if (!is_well) failed("FD_FailedToWriteToIt");
        if (things.all) freed(things.all);
        if (needed.all) freed(needed.all);
        return is_well ? WELL : BADLY;
    };
    const Went went = first ? written() : NOT_OPENED;
    if (went == NOT_OPENED) of(0x40f730, &thing);
    else forget((uint8_t *)&thing);
    return went == WELL;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x59cf00[] = {0x6a, 0xff, 0x68, 0xd1, 0x24, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::CarsBegun", 0x59cf00, first_0x59cf00, (&cars_begun), &g_repeats_zzzzz);
static const uint8_t first_0x5df4a0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x97, 0x5c, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::LiftTrainsMade", 0x5df4a0, first_0x5df4a0, (&lift_trains_made), &g_repeats_zzzzz);
static const uint8_t first_0x5956c0[] = {0x6a, 0xff, 0x68, 0x91, 0x1a, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::CarriedMade", 0x5956c0, first_0x5956c0, (&carried_made), &g_repeats_zzzzz);
static const uint8_t first_0x5e77c0[] = {0x6a, 0xff, 0x68, 0x31, 0x62, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::PieceTried", 0x5e77c0, first_0x5e77c0, (&piece_tried), &g_repeats_zzzzz);
static const uint8_t first_0x4f8100[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xa0, 0x79, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::DesignerShows", 0x4f8100, first_0x4f8100, (&designer_shows), &g_repeats_zzzzz);
static const uint8_t first_0xb4bfc0[] = {0x6a, 0xff, 0x68, 0xc8, 0x50, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::EffectsFound", 0xb4bfc0, first_0xb4bfc0, (&effects_found), &g_repeats_zzzzz);
static const uint8_t first_0xba1e90[] = {0x6a, 0xff, 0x68, 0x40, 0xaa, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::GroupsJoined", 0xba1e90, first_0xba1e90, (&groups_joined), &g_repeats_zzzzz);
static const uint8_t first_0xbb0d30[] = {0x6a, 0xff, 0x68, 0xc1, 0xc1, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::RowPlaced", 0xbb0d30, first_0xbb0d30, (&row_placed), &g_repeats_zzzzz);
static const uint8_t first_0x839870[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd0, 0x02, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZ::ThingPutDown", 0x839870, first_0x839870, (&thing_put_down), &g_repeats_zzzzz);
static const uint8_t first_0xcaea60[] = {0x6a, 0xff, 0x68, 0x82, 0x5b, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::OverlayOpened", 0xcaea60, first_0xcaea60, (&overlay_opened), &g_repeats_zzzzz);
static const uint8_t first_0x804650[] = {0x6a, 0xff, 0x68, 0x0f, 0xc5, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::ParkWritten", 0x804650, first_0x804650, (&park_written), &g_repeats_zzzzz);
static const uint8_t first_0x804d50[] = {0x6a, 0xff, 0x68, 0x00, 0xc6, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZ::ThingWritten", 0x804d50, first_0x804d50, (&thing_written), &g_repeats_zzzzz);
