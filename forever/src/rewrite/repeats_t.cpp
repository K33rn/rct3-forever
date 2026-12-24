// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): what a flat ride does when a run
// of its animation ends (its cars each on their own, or all together) and how it is set up, a line of track followed from one end to
// the other, a train's change from one state to another, the list of tutorials, a button of the track's editor, and the panel of a
// member of the staff.
#include "exact_math.h"
#include "known_things.h"
#include "repeats.h"
#include <stddef.h>

namespace {

volatile long g_repeats_t;

Block text_or_none(const char *from) { return from ? wide_text(from) : no_wide_text(); }

// ---- flat rides -------------------------------------------------------------------------------------------------------------------
// A ride's model runs one animation after another for each of its cars: what is asked for when one ends depends on who is in it.
struct FlatRide {
    enum Step : int32_t { WAITS = 0, STARTS = 1, TO_START = 2, RUNS = 3, ENDS = 4, LEAVES = 5 };
    enum Riding : int32_t { COMING = 2, SEATED = 3 };
    enum Open : int32_t { CLOSED = 0, TESTED = 1, OPEN = 2 };
    uint8_t *self;
    template <class T = int32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    int32_t open() const { return its(0x70); }
    bool has(int32_t flag) const { return (its(0xe4) >> flag) & 1; }
    bool turns_are_given() const { return (field(its<void *>(0xa8), 0x30) >> 4) & 1; }
    int32_t cars() const { return its(0x394); }
    uint32_t *runs() const { return its<uint32_t *>(0x38c); }
    int32_t *turns() const { return its<int32_t *>(0x398); }
    int32_t &seated_last() const { return its(0x3e8); }
    bool is_stopped() const { return ask<uint8_t>(self + 0x140, 0x3c) || ask<uint8_t>(self + 0x140, 0x5c); }
    void *model() const { return field<void *>(kept_part<0x130b5c8>(kept_part<0x130bbec>(self + 0x3b0) + 0x98), 0x84); }
    template <class F> void riders(F f) const { each_value(its<Node *>(0xcc), f); }
    void run_changed(int32_t car, uint32_t to) const {
        void *const shown = model();
        tell(0x869950, shown, runs()[car], to);
        runs()[car] = to;
    }
    bool may_run(uint32_t run, int32_t for_car) const { return tell<uint8_t>(0x4b1d60, self, run, for_car) != 0; }
    uint32_t next_run(int32_t seated, int32_t car) const { return tell(0x4b0190, self, seated, car); }
    void seated_now(int32_t seated) const {
        if (seated == seated_last()) return;
        of(0x4b0a20, self);
        seated_last() = seated;
    }
    // whether those who are in it have waited long enough (all the longer when there is room for more)
    bool have_waited(bool is_full, float time) const {
        if (!((Exact)its(0x284) <= time)) return false;
        if (is_full) return true;
        const int32_t most = its(0x288);
        return most >= 0 && (Exact)most <= time;
    }
    int32_t least(int32_t of_places) const { return tell<int32_t>(0x52f860, self, of_places); }
    void is_seen() const {   // (once it has been on: those who look at it are told)
        if (!has(3)) return;
        its(0xe4) |= 0x180;
        tell(0x860540, model(), 1u);
        uint32_t seen[5];
        in_place::reference_to(seen, ask<void *>(self + 0x140, 0x18));
        void *&watch = at<void *>(0x12f523c);
        if (!watch)
            if (void *const room = memory(0xf0)) tell(0x54bc30, room, 0u, 0u, 0u);
        tell(0x552200, watch, seen, 1u);
        of(0x40f730, seen);
    }
};

void __fastcall car_run_ended(uint8_t *self, void *, uint32_t, uint32_t ended) {
    g_repeats_t++;
    const FlatRide ride = {self};
    const int32_t cars = ride.cars();
    int32_t car = 0;
    while (car < cars && ride.runs()[car] != ended) car++;
    if (car >= cars) return;
    const int32_t places = ride.its(0x370) / cars;   // (each car's)
    const auto is_in_it = [&](uint8_t *rider) { return field<int32_t>(rider, 0xbc) / places == car; };
    int32_t all_seated = 0, seated = 0, others = 0, coming = 0;
    ride.riders([&](uint8_t *rider) {
        const int32_t riding = field<int32_t>(rider, 0xb0);
        all_seated += riding == FlatRide::SEATED;
        if (!is_in_it(rider)) return;
        if (riding == FlatRide::SEATED) seated++;
        else {
            others++;
            coming += riding == FlatRide::COMING;
        }
    });
    if (ride.has(12) && seated <= 0) return;
    if (seated + coming >= places)
        ride.riders([&](uint8_t *rider) {
            if (is_in_it(rider) && field<int32_t>(rider, 0xb0) == FlatRide::COMING) tell(0x4d2800, rider, 3u, 0u);
        });
    ride.seated_now(all_seated);

    int32_t *const steps = ride.its<int32_t *>(0x358);
    const auto time = [&]() -> float & { return ride.its<float *>(0x364)[car]; };
    const auto begun = [&](FlatRide::Step step) {
        int32_t &now = ride.its<int32_t *>(0x358)[car];
        if (now == step) return;
        now = step;
        time() = 0;
    };
    const auto run_if_may = [&](uint32_t run) {
        if (ride.may_run(run, 0)) ride.run_changed(car, run);
    };
    switch (steps[car]) {
    case FlatRide::WAITS: {
        if (ride.open() != FlatRide::OPEN || ride.is_stopped()) {
            of(0x4b0760, self);
            return;
        }
        const int32_t open = ride.open();   // (what was asked may have changed it)
        if (open == FlatRide::TESTED) return begun(FlatRide::TO_START);
        if (open == FlatRide::CLOSED) return;
        const int32_t least = ride.least(places);
        if (ride.has(12) || ride.have_waited(seated >= least && !others, time())) tell(0x4a91e0, self, (uint32_t)FlatRide::TO_START, car);
        return;
    }
    case FlatRide::TO_START: {
        if (ride.open() != FlatRide::TESTED) {
            if (others && !ride.has(12)) return;
            if (ride.is_stopped()) return;
        }
        begun(FlatRide::STARTS);
        ride.turns()[car] = 0;
        const uint32_t run = tell(0x4affc0, self, car);
        if (ride.may_run(run, car)) ride.run_changed(car, run);
        ride.is_seen();
        return;
    }
    case FlatRide::STARTS: {
        const uint32_t run = ride.next_run(all_seated, car);
        if (ride.may_run(run, 0)) {
            begun(FlatRide::RUNS);
            ride.run_changed(car, run);
        }
        ride.turns()[car] = 0;
        return;
    }
    case FlatRide::RUNS: {
        if (ride.turns()[car] + 1 >= ride.its(0x400)) {
            steps[car] = FlatRide::ENDS;
            time() = 0;
            return run_if_may(tell(0x4b00a0, self, car));
        }
        uint8_t *const kind = ride.its<uint8_t *>(0x3a8);
        const int32_t how_many = ride.turns_are_given() ? field<int32_t>(field<uint8_t *>(kind, 0x20) + ride.its(0x414) * 12, 4)
                                                        : field<int32_t>(field<void *>(kind, of<uint8_t>(0xbb5120, kind) ? 0 : 0x18), 0xcc);
        if (how_many > 1) run_if_may(ride.next_run(all_seated, car));
        ride.turns()[car]++;
        return;
    }
    case FlatRide::ENDS:
        tell(0x4ab8d0, self, car);
        begun(FlatRide::WAITS);
        ride.run_changed(car, tell(0x4afef0, self, car));
        return;
    }
}

void __fastcall runs_ended(uint8_t *self, void *, uint32_t what, uint32_t ended) {   // (the first car's stands for all)
    g_repeats_t++;
    const FlatRide ride = {self};
    if (ride.runs()[0] != ended) return;
    int32_t seated = 0, others = 0, coming = 0;
    ride.riders([&](uint8_t *rider) {
        const int32_t riding = field<int32_t>(rider, 0xb0);
        if (riding == FlatRide::SEATED) seated++;
        else {
            others++;
            coming += riding == FlatRide::COMING;
        }
    });
    const auto places = [self] { return ask<int32_t>(self, 0x10c); };
    if (coming + seated >= places()) {
        const auto or_none = [](Node *one) { return one && one->next ? one : nullptr; };
        Node *next;
        for (Node *one = or_none(ride.its<Node *>(0xcc)); one; one = next) {   // (each may leave the list)
            next = or_none(one->next);
            if (field<int32_t>(one->value, 0xb0) == FlatRide::COMING) tell(0x4d2800, one->value, 3u, 0u);
        }
    }
    ride.seated_now(seated);
    places();

    enum : uint32_t { STEP = 0x354, TIME = 0x360, IN_USE = 0x3ec };
    const auto begun = [&](FlatRide::Step step) {
        if (ride.its(STEP) == step) return;
        ride.its(STEP) = step;
        ride.its<float>(TIME) = 0;
    };
    const auto each_car = [&](auto f) {
        for (int32_t car = 0; car < ride.its(IN_USE); car++) f(car);
    };
    const auto run_if_may = [&](int32_t car, uint32_t run) {
        if (ride.may_run(run, 0)) ride.run_changed(car, run);
    };
    const auto counted = [&] { tell(0x4afa30, self, seated, others); };
    switch (ride.its(STEP)) {
    case FlatRide::WAITS: {
        if (ride.open() != FlatRide::OPEN || ride.is_stopped()) of(0x4b0760, self);
        const int32_t open = ride.open();
        if (open == FlatRide::TESTED) {
            if (others) return;
        } else {
            if (open != FlatRide::OPEN) return;
            if (ride.has(10)) return counted();
            const int32_t least = ride.least(places());
            if (!ride.have_waited(seated >= least && !others, ride.its<float>(TIME)) || ride.is_stopped()) return;
        }
        if (ride.turns_are_given()) tell(0x4b2510, self, what, ended);
        else begun(FlatRide::TO_START);
        return;
    }
    case FlatRide::STARTS: tell(0x4b2510, self, what, ended); return;
    case FlatRide::TO_START:
        if (ride.has(10)) counted();
        if (ride.open() != FlatRide::TESTED && (others || ride.is_stopped())) return;
        begun(FlatRide::STARTS);
        ride.turns()[0] = 0;
        ride.its(IN_USE) = ride.cars() == 1 ? 1 : ride.open() == FlatRide::TESTED ? ride.cars() : ride.seated_last();
        each_car([&](int32_t car) {
            const uint32_t run = tell(0x4affc0, self, car);
            if (ride.may_run(run, car)) ride.run_changed(car, run);
        });
        ride.is_seen();
        return;
    case FlatRide::RUNS:
        if (ride.turns()[0] + 1 < ride.its(0x400) && !(ride.turns_are_given() && ride.open() == FlatRide::CLOSED)) {
            if (of<int32_t>(0x4a9430, self) > 1) each_car([&](int32_t car) { run_if_may(car, ride.next_run(seated, car)); });
            ride.turns()[0]++;
            return;
        }
        if (ride.turns_are_given()) of(0x4b0760, self);
        begun(FlatRide::ENDS);
        each_car([&](int32_t car) { run_if_may(car, tell(0x4b00a0, self, car)); });
        return;
    case FlatRide::ENDS:
        if (ride.has(10)) {   // (they leave one after another)
            ride.its(STEP) = FlatRide::LEAVES;
            ride.its<float>(TIME) = 0;
            ride.its(0x3e4) = ride.its(0x3dc);
            ride.its(0x3dc) = ride.its(0x3e0) = 0;
        } else {
            of(0x4b0760, self);
            tell(0x4ace60, self, 0u);
        }
        each_car([&](int32_t car) { ride.run_changed(car, tell(0x4afef0, self, car)); });
        return;
    case FlatRide::LEAVES: tell(0x4b1ec0, self, seated); return;
    }
}

void __fastcall flat_ride_set_up(uint8_t *self) {
    g_repeats_t++;
    const FlatRide ride = {self};
    enum : uint32_t { PARK = 0xec, KIND = 0x3a8, SHOW = 0x418, MODEL = 0x43c, PEEPS = 0x36c, INSPECTED_AT = 0x374, STATIC = 0x37c, CAMERAS = 0x384, LOOKED_AT = 0x450,
        RUNS = 0x38c, CARS = 0x394, TURNS = 0x398, STEPS = 0x358, TIMES = 0x364, WAITING = 0x3f8, PLACES = 0x3f0 };
    uint8_t *&model = field<uint8_t *>(self, MODEL);
    const auto sized = [self](uint32_t array, int32_t count) { tell(0x417c20, self + array, count); };
    const auto numbers = [self](uint32_t array) { return field<int32_t *>(self, array); };
    if (!model) {
        model = (uint8_t *)ride.model();
        void *const kind = field<void *>(self, KIND);
        const uint8_t pools = of<const uint8_t *>(0xbb3e70, of<void *>(0xbb5130, kind))[1];
        if (pools > 1 && field<int32_t>(kind, 0x24) > 0) {   // (one with whales: it has its show)
            field(model, 0x14) |= 0x80;
            const auto show = [self] { return kept_part<0x13ce5ec>(self + SHOW + 4); };
            const auto park = [self] { return kept_part<0x12f4b34>(self + PARK); };
            if (!show()) {
                of(0x4a6d20, park());
                void *const room = memory(0xb8);
                void *const made = room ? tell<void *>(0xaf2840, room, 0u, 0u, 0u, self) : nullptr;
                uint32_t its[7];
                tell(0x4ad7c0, its, made);
                tell(0x4aad80, self + SHOW, its);
                of(0x40f730, its);
                uint8_t *const now = show();
                if (!(field<uint8_t>(now, 0x2c) & 1)) of(0x800860, now);
                call_in_place(0x4aa670, now, 0x14, [](uint8_t *area, void *ours) { in_place::reference_to((uint32_t *)area, ours); }, self);
                {
                    const Text icon(wide_text("WhaleShowIcon"));
                    tell(0x4a90a0, show(), &icon.block);
                }
                uint8_t *const whales = park();
                for (int32_t i = 0; i < field<int32_t>(whales, 0x1c8); i++) {
                    uint8_t *const one = kept_part<0x13ce600>(field<uint8_t *>(whales, 0x1c4) + i * 0x1c + 4);
                    one[0x8d] = 1;
                    if (i < 4) one[0x8e] = 1;
                    field<float>(one, 0xbc) = tell<float>(0x8609a0, model, field(one, 0xc4));
                    tell(0xaf3580, show(), one);
                }
                tell(0xaf39b0, show(), 1u, 4u, 2u);
            }
        }
    }
    // the places its model has, by their names
    const auto place = [&model](const Block &name) { return ask<int32_t>(model + 8, 0, &name); };
    const auto by_form = [&place](const char *form) {
        return [&place, form](int32_t i) {
            char name[0x20];
            print(name, form, i + 1);
            const Text its(wide_text(name));
            return place(its.block);
        };
    };
    const auto by_name = [&place](const char *name) {
        return [&place, name](int32_t i) {
            Text number, its;
            return place(*joined(name, &its.block, *numbered(&number.block, i + 1)));
        };
    };
    const auto how_many = [](auto one) {
        int32_t n = 0;
        while (one(n) != -1) n++;
        return n;
    };
    const auto found = [&](uint32_t array, int32_t count, auto one) {
        for (int32_t i = 0; i < count; i++) {
            int32_t *const to = numbers(array) + i;
            *to = one(i);
        }
    };
    const auto peep = by_form("Peep%02d"), inspected = by_form("InspectionPoint%02d"), looked_at = by_form("LookAt%02d");
    const int32_t peeps = how_many(peep);
    tell(0x4a8df0, self + PEEPS, peeps);
    found(PEEPS, peeps, peep);
    const int32_t inspections = how_many(inspected);
    if (inspections < 1 && peeps > 0) {   // (else from where the first one is)
        sized(INSPECTED_AT, 1);
        numbers(INSPECTED_AT)[0] = numbers(PEEPS)[0];
    } else {
        sized(INSPECTED_AT, inspections);
        found(INSPECTED_AT, inspections, inspected);
    }
    const auto fixed = by_name("static0"), camera = by_name("Camera0");
    const int32_t fixed_ones = how_many(fixed), cameras = how_many(camera);
    sized(STATIC, fixed_ones);
    sized(CAMERAS, cameras);
    found(STATIC, fixed_ones, fixed);
    found(CAMERAS, cameras, camera);
    struct LookedAtPlace { int32_t place, unknown[3], used[3], last; };
    int32_t looks = 0;
    while (looked_at(looks) >= 0) looks++;
    tell(0x4aa090, self + LOOKED_AT, looks);
    for (int32_t i = 0; i < looks; i++) {
        const auto one = [&] { return field<LookedAtPlace *>(self, LOOKED_AT) + i; };
        LookedAtPlace *const to = one();
        to->place = looked_at(i);
        for (int32_t &used : one()->used) used = 0;
    }
    of(0x865500, model);

    // its cars, each waiting
    const auto run_begun = [&](int32_t car) {
        const uint32_t run = tell(0x4afef0, self, car);
        tell(0x869890, model, run, 1u);
        return run;
    };
    if (!ride.has(14)) {
        sized(RUNS, 1);
        sized(TURNS, 1);
        field<int32_t>(self, CARS) = 1;
        const uint32_t run = run_begun(0);
        ride.runs()[0] = run;
    } else {
        uint8_t *const kind = field<uint8_t *>(self, KIND);
        const int32_t cars = field<int32_t>(field<void *>(kind, of<uint8_t>(0xbb5120, kind) ? 0 : 0x18), 0xc8);
        const bool are_new = !field(self, STEPS + 4);
        sized(RUNS, cars);
        sized(TURNS, cars);
        sized(STEPS, cars);
        tell(0x423de0, self + TIMES, cars);
        sized(WAITING, cars);
        field<int32_t>(self, CARS) = cars;
        sized(PLACES, peeps);
        for (int32_t car = 0; car < field<int32_t>(self, CARS); car++) {
            numbers(PLACES)[car] = 2;
            numbers(WAITING)[car] = 0;
            ride.runs()[car] = run_begun(car);
            if (are_new) numbers(STEPS)[car] = 0, numbers(TIMES)[car] = 0;
        }
    }
    // (as many times as steps)
    const int32_t &steps = field<int32_t>(self, STEPS + 4), &times = field<int32_t>(self, TIMES + 4);
    if (steps > times) {
        tell(0x423de0, self + TIMES, steps);
        for (int32_t i = 0; i < steps; i++) numbers(TIMES)[i] = 0;
    } else if (steps < times) {
        sized(STEPS, times);
        for (int32_t i = 0; i < times; i++) numbers(STEPS)[i] = 0;
    }
    tell(0x868000, model, 1e-12f);
    tell(0x860530, model, self + 0x1a8);
    if (!field<uint8_t>(self, 0x440)) {
        field<uint8_t>(self, 0x440) = 1;
        for (uint32_t i = 0; i < 3; i++) field<float>(self, 0x444 + i * 4) = tell<float>(0x8609a0, model, i + 1);
    }
}

// ---- a line of track followed ---------------------------------------------------------------------------------------------------
// From its first piece to its last, and back again when the trains of its ride go both ways: how far along each piece is, and where the
// stretches of a kind (lifts, stations, ...) begin and end.
struct Line {
    enum Kind : uint32_t { LIFT = 0, STATION = 1, PAUSE = 2, POINT = 3, SECTION = 4, OWN = 5 };
    struct List { uint32_t at, stride, resize; int32_t count; };
    struct Stretch { uint32_t from; uint8_t *first; };
    uint8_t *self;
    List lifts = {0x110, 0x30, 0x5d7260, 0}, stations = {0x14c, 0x20, 0x5d7630, 0}, pauses = {0x124, 0x14, 0x5d42a0, 0}, points = {0x12c, 0x14, 0x5d43c0, 0},
         sections = {0x13c, 0x20, 0x5d73d0, 0}, own = {0x144, 0x20, 0x5d7530, 0}, passed = {0x134, 0x14, 0x5d44e0, 0};

    static uint8_t *after(uint8_t *piece) { return kept_part<0x12f5608>(piece + 0x15c); }
    static uint8_t *before(uint8_t *piece) { return kept_part<0x12f5608>(piece + 0x178); }
    static uint8_t *looks(uint8_t *piece) { return ask<uint8_t *>(piece + 0x40, 0x94); }
    static float &along(uint8_t *piece) { return field<float>(piece, 0x1c0); }
    uint8_t *ride() const { return kept_part<0x12f54e0>(self + 0x54); }
    uint8_t *ride_kind() const { return field<uint8_t *>(of<void *>(0x59acc0, ride()), 0x6f4); }
    bool goes_both_ways() const { return of<uint8_t>(0x59af60, ride()) != 0; }
    bool is_round() const { return of<uint8_t>(0x5d97a0, self) != 0; }
    uint8_t *first() const { return of<uint8_t *>(0x5d4fd0, self); }
    uint8_t *last() const { return of<uint8_t *>(0x5d5030, self); }
    uint32_t so_far() const { return field(self, 0x108); }   // (a float's bits, as they are)
    uint8_t *item(const List &list, int32_t i) const { return field<uint8_t *>(self, list.at) + i * list.stride; }
    int32_t added(List &list) {
        const int32_t i = list.count++;
        if (field<int32_t>(self, list.at + 4) < list.count) tell(list.resize, self + list.at, list.count + 4);
        uint8_t *const one = item(list, i);
        field<uint8_t *>(one, field(field<void *>(one, 0), 4)) = self;   // (whose it is, where its class has that)
        return i;
    }
    uint32_t boundary(Kind kind, int32_t i, uint32_t where, uint8_t *piece) { return tell(0x5d9830, self, (uint32_t)kind, i, where, piece); }
    template <class F> void add_to(List &list, Kind kind, const Stretch &from, uint32_t to, F last_one) {   // (it is found once there is room)
        const int32_t i = added(list);
        uint8_t *const last = last_one();
        uint8_t *const one = item(list, i);
        field(one, 4) = from.from;
        field<uint8_t *>(one, 8) = from.first;
        field(one, 0x10) = to;
        field<uint8_t *>(one, 0x14) = last;
        field(one, kind == LIFT ? 0x20 : 0x18) = boundary(kind, i, to, last);
    }
    void add(List &list, Kind kind, const Stretch &from, uint32_t to, uint8_t *last) { add_to(list, kind, from, to, [last] { return last; }); }
    void add(List &list, Kind kind, uint32_t where, uint8_t *piece) { add_to(list, kind, where, [piece] { return piece; }); }
    template <class F> void add_to(List &list, Kind kind, uint32_t where, F its_piece) {
        const int32_t i = added(list);
        uint8_t *const piece = its_piece();
        uint8_t *const one = item(list, i);
        field(one, 4) = where;
        field<uint8_t *>(one, 8) = piece;
        field(one, 0xc) = boundary(kind, i, where, piece);
    }
    void begins_earlier(const List &list, const Stretch &from) {   // (the first and the last are one, on a line that goes round)
        field(item(list, 0), 4) = from.from;
        field<uint8_t *>(item(list, 0), 8) = from.first;
    }
    void trim(List &list) { tell(list.resize, self + list.at, list.count); }
};
void __fastcall line_followed(uint8_t *self, void *, uint8_t *is_changed) {
    g_repeats_t++;
    Line line = {self};
    enum : uint32_t { LENGTH = 0x108, LENGTH_THERE = 0x10c, LIFTS_THERE = 0x118, BOUNDARIES = 0x154 };
    tell(0x5d77a0, self + BOUNDARIES, 0u);
    field(self, LENGTH_THERE) = field(self, LENGTH) = field(self, LIFTS_THERE) = 0;
    bool was_lift = false, was_station = false, was_pause = false;
    bool lift_from_first = false, station_from_first = false, pause_from_first = false;
    Line::Stretch lift = {0, nullptr}, station = {0, nullptr}, section = {0, nullptr}, section_ended = {0, nullptr};
    for (int32_t way = 1; way >= 0; way--) {
        uint8_t *start, *end;
        if (way) start = line.first(), end = line.last();
        else {
            if (!line.goes_both_ways() || !line.last() || field(Line::looks(line.last()), 0x64) != 7) break;
            start = line.last(), end = line.first();
        }
        uint8_t *piece = start;
        while (piece) {
            uint8_t *const looks = Line::looks(piece);
            const auto from_before = [&] { return way ? Line::before(piece) : Line::after(piece); };
            const uint32_t kind = field(looks, 0x10), flags = field(looks, 0x18), from = line.so_far();
            // how far it goes: the middle, or one of its sides
            const float left = tell<float>(0x5bd8a0, piece, 0u), right = tell<float>(0x5bd8e0, piece, 0u);
            float &length = field<float>(self, LENGTH);
            if (!line.goes_both_ways()) length = (float)(of<Exact>(0xbc78f0, looks) + length);
            else {
                const auto is_right = [&line] { return field(line.ride_kind(), 0xc0) != 0; };
                if (way) {
                    float &there = field<float>(self, LENGTH_THERE);
                    there = (float)((Exact)(is_right() ? right : left) + there);
                }
                length = (float)((Exact)(is_right() == (way != 0) ? right : left) + length);
            }
            uint32_t &its = field(piece, way ? 0x1c0 : 0x1c4);
            const union { uint32_t bits; float value; } now = {from}, was = {its};
            if (!(now.value == was.value)) *is_changed = 1;
            its = from;
            if (way) field(piece, 0x1c4) = 0;

            const bool is_lift = (kind == 3 || (flags & 0x40)) && field(looks, 0x64) != 7, is_apart = flags & 0x80;
            if (is_lift && (!was_lift || is_apart)) {
                lift = {from, piece};
                if (piece == start) lift_from_first = true;
                if (way) field(self, LIFTS_THERE)++;
            }
            if (is_lift && is_apart) line.add(line.lifts, Line::LIFT, lift, line.so_far(), piece);
            else if (!is_lift && was_lift) line.add_to(line.lifts, Line::LIFT, lift, from, from_before);
            if (is_lift && piece == end && (field(Line::looks(end), 0x64) != 7 || !way) && !is_apart) {
                if (line.is_round() && lift_from_first && line.lifts.count > 0) {
                    line.begins_earlier(line.lifts, lift);
                    if (way) field(self, LIFTS_THERE)--;
                } else line.add(line.lifts, Line::LIFT, lift, line.so_far(), piece);
            }
            was_lift = is_lift && !is_apart;

            const bool is_station = kind == 2;
            if (is_station) {
                if (!was_station) {
                    station = {from, piece};
                    if (piece == start) station_from_first = true;
                }
                if (piece == end) {
                    if (line.is_round() && station_from_first) line.begins_earlier(line.stations, station);
                    else line.add(line.stations, Line::STATION, station, line.so_far(), piece);
                }
            } else if (was_station) line.add_to(line.stations, Line::STATION, station, from, from_before);
            was_station = is_station;

            const bool is_pause = (flags & 2) && !(kind >= 0x5b && kind <= 0x5f);
            if (is_pause) {
                if (!was_pause && piece == kept_part<0x12f5608>(self + 0x70)) pause_from_first = true;
                if (piece == end && !(line.is_round() && pause_from_first)) line.add(line.pauses, Line::PAUSE, line.so_far(), piece);
            } else if (was_pause) line.add_to(line.pauses, Line::PAUSE, from, from_before);
            was_pause = is_pause;

            if (kind == 0x1d) {
                const int32_t i = line.added(line.points);
                const Exact where = (Exact)field<float>(line.ride_kind(), 0x14) + length;
                uint8_t *const one = line.item(line.points, i);
                field<float>(one, 4) = (float)where;
                field<uint8_t *>(one, 8) = piece;
                field(one, 0xc) = line.boundary(Line::POINT, i, field(one, 4), piece);
            }
            if (flags & 0x200) section = {from, piece};
            else if (flags & 0x800) {
                if (section.first) {
                    line.add(line.sections, Line::SECTION, section, line.so_far(), piece);
                    section.first = nullptr;
                } else section_ended = {line.so_far(), piece};   // (it may have begun at the end of the line)
            }
            if (flags & 0x100) line.add(line.own, Line::OWN, {from, piece}, line.so_far(), piece);
            piece = way ? Line::after(piece) : Line::before(piece);
            if (piece == start) break;
        }
    }
    if (line.is_round()) {
        struct Boundary { uint32_t unknown, from; uint8_t *first; uint32_t unknown_too, to; uint8_t *last; uint32_t what[3]; };
        const auto all = [self] { return field<Boundary *>(self, BOUNDARIES); };
        const int32_t &count = field<int32_t>(self, BOUNDARIES + 4);
        if (count > 0) {
            all()[0].from = all()[count - 1].to;
            uint8_t *const next = Line::after(all()[count - 1].last);
            all()[0].first = next;
        }
        if (section_ended.first && section.first) line.add(line.sections, Line::SECTION, section, section_ended.from, section_ended.first);
    }
    for (Line::List *const list : (Line::List *[]){&line.lifts, &line.pauses, &line.points, &line.stations, &line.sections, &line.own}) line.trim(*list);

    // each lift with what belongs to it before and after
    const auto belongs = [](uint8_t *piece) { return (field(Line::looks(piece), 0x18) & 0x4000) != 0; };
    for (int32_t i = 0; i < line.lifts.count; i++) {
        uint8_t *const one = line.item(line.lifts, i);
        field(one, 0x18) = field(one, 4);
        field(one, 0x1c) = field(one, 0x10);
        uint8_t *const first = field<uint8_t *>(one, 8), *const last = field<uint8_t *>(one, 0x14);
        for (uint8_t *piece = first; (piece = Line::before(piece)) && piece != last && belongs(piece);) field<float>(one, 0x18) = Line::along(piece);
        for (uint8_t *piece = last; (piece = Line::after(piece)) && piece != first && belongs(piece);)
            field<float>(one, 0x1c) = (float)(of<Exact>(0xbc78f0, Line::looks(piece)) + Line::along(piece));
    }
    // and the piece that trains pass on their way to it
    if (tell<uint8_t>(0xbb4190, line.ride_kind(), 0xbu)) {
        for (int32_t i = 0; i < line.lifts.count; i++) {
            uint8_t *piece = field<uint8_t *>(line.item(line.lifts, i), 8);
            bool is_found = false;
            while ((piece = Line::before(piece))) {
                is_found = (field(Line::looks(piece), 0x18) & 0x800000) != 0;
                if (is_found || !of<uint8_t>(0x5bdb30, piece)) break;
            }
            if (!is_found) continue;
            const int32_t n = line.added(line.passed);
            const float where = Line::along(piece);
            field<float>(line.item(line.passed, n), 4) = (float)((Exact)where + field<float>(line.ride_kind(), 0x14));
            field<uint8_t *>(line.item(line.passed, n), 8) = piece;
            field<int32_t>(line.item(line.passed, n), 0xc) = i;
        }
    }
    line.trim(line.passed);
    tell(0x5e15a0, self + 0xdc, field(self, BOUNDARIES + 4));
}

// ---- a train's state changed -----------------------------------------------------------------------------------------------------
struct Sound {   // one that is somewhere in the park
    void *unknown[3];
    uint8_t *settings;
    uint8_t is_begun, is_marked, is_single, is_kept;
    float loudness;
    uint32_t kind;
    float reach;
    uint32_t others[4], from_start, more[4];
    Block name;
};
static_assert(offsetof(Sound, name) == 0x44);
Sound *sound_made(uint32_t size, uint32_t make, uint32_t what, void *place) {
    void *const room = memory(size);
    const float still[3] = {0, 0, 0};
    return room ? tell<Sound *>(make, room, 0u, 0u, what, place, still, 0u) : nullptr;
}
void sound_named(Sound *sound, const char *name) {
    const Text its(wide_text(name));
    text_shared(sound->name, its.block);
}
void heard_from(Sound *sound, float nearest, float farthest) {
    field<float>(sound->settings, 0x80) = nearest;
    field<float>(sound->settings, 0x84) = farthest;
}
void heard_once(const char *name, uint32_t what, void *place) {
    Sound *const sound = sound_made(0x64, 0x47d160, what, place);
    sound_named(sound, name);
    sound->is_kept = sound->is_begun = 1;
    if (!sound->kind) sound->is_single = 1;
    else if (!sound->is_marked) {
        tell(0xce4770, sound->settings, sound->settings + 0x50);
        sound->is_marked = 1;
        sound->from_start = 0;
    }
    heard_from(sound, 10, 90);
    sound->reach = 100;
    sound->loudness = 1;
    const uint32_t kind = sound->kind;   // (each kind may be silenced)
    field<float>(sound->settings, 0x58) = at<const uint32_t[1]>(0x12f0168)[kind] ? 0 : at<const float[1]>(0x10edd40)[kind];
}
void __fastcall train_state_set(uint8_t *self, void *, uint32_t to) {
    g_repeats_t++;
    enum State : uint32_t {
        READY = 5, STARTED = 0xa, ON_LIFT = 0xd, RELEASED = 0x12, STOPPED = 0x17, WAITS_FIRST = 0x26, WAITS_LAST = 0x2c, IN_STATION = 0x2e, SENT_ON = 0x2f, WAITS_TOO = 0x32,
        ENDED = 0x37, FILLED = 0x43, BROKEN = 0x44
    };
    enum : uint32_t { STATE = 0x60, SOUND_LEFT = 0x230 };
    const auto line = [self] { return of<uint8_t *>(0x564420, self); };
    const auto ride = [self] { return kept_part<0x12f5544>(self + 0x48); };
    const auto each_car = [self](auto f) {
        const Holders cars = {self, 0xc0, 0xc4, 0x1c, 4};
        for (int32_t i = 0; i < cars.size(); i++) f(kept_part<0x12f50d4>(cars[i]));
    };
    const auto ride_looks = [&ride] { return of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, field<void *>(ride(), 0x6f4))); };
    const auto sound_place = [&]() -> void * {   // (none for a kind that is silent)
        if (ride_looks()[0] == 0x13) return nullptr;
        uint8_t *const its = tell<uint8_t *>(0x569dc0, self, 0u);
        return its && its[0xc0] ? its + 0x20 : nullptr;
    };
    const auto on_lift = [&] {
        uint8_t *const all = kept_part<0x12f5638>(self + 0xdc);
        uint8_t *const piece = field<uint8_t *>(field<uint8_t *>(all, 0x110) + field(self, 0xbc) * 0x30, 0x14);
        if (field(Line::looks(piece), 0x10) == 0x43 && !(field<uint8_t>(self, 0xf8) & 4)) {   // (one that fills with water)
            each_car([](uint8_t *car) { of(0x50edb0, car); });
            tell(0x5cbe70, piece, 4u);
            field(self, 0xf8) |= 4;
            field(self, STATE) = FILLED;
        }
        const uint32_t started = field(ride(), 0x7fc);
        if (!started && field(self, STATE) != FILLED) return;
        void *const place = sound_place();
        if (!place) return;
        if (field(self, STATE) != FILLED) return heard_once("StartSound", started, place);
        const uint32_t water = at(0x12ff65c);
        if (!water) return;
        struct Fader { uint32_t unknown[3]; Sound *sound; float rates[4]; uint32_t more; uint8_t is_on; };
        Fader *const fader = (Fader *)sound_made(0x2c, 0x47d570, water, place);
        Sound *const sound = fader->sound;
        fader->is_on = 1;
        fader->rates[0] = 0.6f, fader->rates[3] = 5.5f, fader->rates[1] = 0.5f, fader->rates[2] = 5.4f;
        sound_named(sound, "FillWithWaterLoopFader");
        heard_from(sound, 10, 80);
    };
    const uint32_t was = field(self, STATE);
    if (was != to) {
        field(self, 0x64) = 0;
        field(self, STATE) = to;
        switch (to) {
        case IN_STATION: {
            for (int32_t i = 0; i < field<int32_t>(line(), 0x158); i++) tell(0x5da9f0, line(), i, self);
            if (field(ride(), 0x38c) != 0xc) break;
            field(self, STATE) = SENT_ON;   // (to the next line there is, or else to the first)
            void *next = of<void *>(0x5d49d0, line());
            if (!next) next = of<void *>(0x59b030, of<void *>(0x5d4870, line()));
            tell(0x56bd20, self, next);
            field<int32_t>(self, 0x228) = -1;
            break;
        }
        case SENT_ON:
            if (field(of<void *>(0x560f80, self), 0x38c) != 0xc) tell(0x5da910, line(), 0u, self);
            break;
        case READY: field<uint8_t>(self, 0x278) = 0; break;
        case WAITS_FIRST ... WAITS_LAST: case WAITS_TOO: field(self, 0x70) = 0; break;
        case ON_LIFT:
            on_lift();
            field<int32_t>(self, SOUND_LEFT) = -1;
            break;
        case STOPPED:
            if (!field(ride(), 0x7c4)) break;
            if (void *const place = sound_place())
                if (const uint32_t what = field(ride(), 0x7c4)) heard_once("StopSound", what, place);
            break;
        case RELEASED:
            if (ride_looks()[0x30] & 0x20) each_car([](uint8_t *car) { field(car, 0x39c) |= 0x10; });
            break;
        case STARTED: case ENDED: ask(kept_part<0x12f537c>(self + 0x240), 0x34, to == STARTED ? 0x24u : 0x3du); break;
        case BROKEN:
            tell(0x5a18b0, ride(), self);
            field(self, 0x78) = 0;
            break;
        }
        if (was == BROKEN) each_car([](uint8_t *car) { tell(0x525a50, car, 1u); });
    }
    each_car([](uint8_t *car) { of(0x525fc0, car); });
}

// ---- windows and what is on them -------------------------------------------------------------------------------------------------
struct FoundText {   // one of the game's own texts or pictures, found by name
    uint32_t room[16];
    const uint32_t *found;
    FoundText(uint32_t function, const Block &name, uint32_t among) : found(tell<const uint32_t *>(function, room, &name, among, 1u)) {}
    FoundText(uint32_t function, const char *name, uint32_t among) : found(tell<const uint32_t *>(function, room, name, among, 1u)) {}
    FoundText(const FoundText &) = delete;
    ~FoundText() { of(0xbd1880, room); }
};
enum Finder : uint32_t { WORDS_BY_TEXT = 0x410c90, WORDS = 0x4040f0, PICTURE_BY_TEXT = 0x41cab0, PICTURE = 0x41cb90, GAME_TEXTS = 0x1303cfc, PICTURES = 0x12f4ff8 };
template <class T> void says(T *to, const void *found) { tell(0xbd14e0, to, found); }
template <class... A> uint8_t *new_part(uint32_t size, uint32_t make, A... a) {
    void *const room = memory(size);
    return room ? tell<uint8_t *>(make, room, a...) : nullptr;
}
uint8_t *new_named(uint32_t size, uint32_t make, const char *name, uint8_t *window, uint32_t own, uint32_t id, uint32_t how) {
    void *const room = memory(size);
    if (!room) return nullptr;
    const Text its(wide_text(name));
    Text full;
    return tell<uint8_t *>(make, room, 0u, tell<const Block *>(0x6a39d0, &full.block, &its.block, window, at<uint8_t *>(own)), id, how);
}
struct Area { float left, top, right, bottom; };
void put(void *part, void *window, const Area &area) { tell(0x6b1640, part, 6u, window, &area); }
void put_at(uint8_t *part, void *window, float left, float top) {   // (as large as it is)
    const Area &its = field<Area>(part, 0x7c);
    put(part, window, {left, top, (float)((Exact)its.right - its.left + left), (float)((Exact)its.bottom - its.top + top)});
}
void resized(uint8_t *part, float width, float height) {
    const Area &its = field<Area>(part, 0x7c);
    const Area to = {its.left, its.top, (float)((Exact)its.left + width), (float)((Exact)its.top + height)};
    tell(0x6afaf0, part, &to);
}
// The window that all of these begin as: of the class `maker` (or its own), called what is asked for within that class.
void window_begun(uint8_t *self, uint8_t *maker, Block *name, uint8_t *own) {
    const auto begun = [&](const Block *called) { tell(0x6af7e0, self, maker ? maker : own, called); };
    if (name) {
        {
            Text start(text_or_none(field<const char *>(own, 8))), then, whole;
            text_shared(*name, *joined(*joined(start.block, &then.block, ":"), &whole.block, *name));
        }
        begun(name);
    } else {
        Text its;
        begun(tell<Block *>(0x41c740, &its.block, own));
    }
}

// ---- the list of tutorials
struct Tutorial {
    uint8_t *button, *label;
    uint8_t name[0x1c], about[0x1c];
    Block file;
};
static_assert(offsetof(Tutorial, file) == 0x40 && sizeof(Tutorial) == 0x44);
void add_text(Block &text, const Block &more) {   // (no farther than a zero in it)
    const uint32_t length = more->length;
    room_for(text, text->length + length + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length && more->wide[i]; i++) to[i] = more->wide[i];
    to[i] = 0;
    text->length += length;
}
struct ListedName {   // "Tutorial_AOP1_List_Name3", in bytes
    Text number;
    const Block *const its_number;
    Text start, whole;
    Bytes bytes;
    ListedName(const Block &of_all, const char *what, int32_t i) : its_number(numbered(&number.block, i)), bytes(*joined(*joined(of_all, &start.block, what), &whole.block, *its_number)) {}
};
void __fastcall tutorials_listed(uint8_t *self) {
    g_repeats_t++;
    enum : uint32_t { LIST = 0x180, PACK = 0x188, CHOSEN = 0x170 };
    const Text of_all(wide_text("Tutorial"));
    Text &all = (Text &)of_all;
    if (const int32_t pack = field<int32_t>(self, PACK); pack >= 0) {
        Text number, start, whole;
        const Block *const its_number = numbered(&number.block, pack);
        add_text(all.block, *joined(*joined("_AOP", &start.block, *its_number), &whole.block, "_"));
    }
    const auto has = [](uint32_t flag) {   // (what the machine can do, found out once)
        if (!at<uint8_t>(0x130ac24)) of(0x80a7f0, (void *)0x130ac28);
        return (at(0x130ac28) & flag) != 0;
    };
    const bool is_other_last = has(1), has_no_last = has(2);
    const bool are_games_own = field<int32_t>(self, PACK) == -1;
    const int32_t LAST = 7;
    const auto names = [] { return singleton<uint32_t>(0x454800); };
    int32_t count = 0;
    for (; !(are_games_own && count == LAST && has_no_last); count++) {
        const ListedName name(all.block, "List_Name", count + 1);
        const FoundText its(WORDS_BY_TEXT, name.bytes.block, names());
        if (!tell<uint8_t>(0xbd1420, (void *)its.found, 0u)) break;
    }
    tell(0xa591e0, self + LIST, count);
    const auto listed = [self](int32_t i) -> Tutorial & { return field<Tutorial *>(self, LIST)[i]; };
    for (int32_t i = 0; i < count; i++) {
        uint8_t *const button = new_part(0x13c, 0x67be80, 0u, 0u, 0x3afb4c7au + i, 0x100u);
        {
            const ListedName name(all.block, "List_Name", i + 1);
            const FoundText its(WORDS_BY_TEXT, name.bytes.block, names());
            says(listed(i).name, its.found);
        }
        {
            const ListedName name(all.block, "List_Description", i + 1);
            const FoundText its(WORDS_BY_TEXT, name.bytes.block, names());
            says(listed(i).about, its.found);
        }
        {
            const ListedName name(all.block, "Icon", i + 1);
            const FoundText its(WORDS_BY_TEXT, name.bytes.block, GAME_TEXTS);
            const void *const words = (const void *)(uintptr_t)its.found[2];
            const Text picture(words ? made_by(0xbcfaa0, words) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1));
            const FoundText shown(PICTURE_BY_TEXT, picture.block, GAME_TEXTS);
            tell(0xa47190, self, 5u, i, button, shown.found, self, 0u);
        }
        uint8_t *const label = new_part(0x130, 0x6ab4e0, 0u, 0u, listed(i).name, 0x218u);
        Area area = field<Area>(button, 0x7c);   // (beside the button)
        area.left = (float)(((Exact)area.right - area.left) * 1.5f + area.left);
        float across[2];
        const float *const wide = tell<const float *>(0xa45310, self, across, 270.0f, 0.0f);
        area.right = (float)((Exact)area.right + wide[0]);
        put(label, self, area);
        Text file;
        {
            Text number, start;
            const Block *const its_number = numbered(&number.block, i + 1);
            joined(*joined(".\\Tutorials\\", &start.block, all.block), &file.block, *its_number);
        }
        if (is_other_last && field<int32_t>(self, PACK) == -1 && i == LAST) add_letters(file.block, "_Alternate");
        add_letters(file.block, ".dat");
        if (!is_file(file.block)) {
            field(button, 0x94) |= 0x400000;
            tell(0x67a8c0, button, 1.0f);
            field<float>(button, 0xc4) = 0.6f;
        }
        listed(i).button = button;
        listed(i).label = label;
        text_shared(listed(i).file, file.block);
    }
    if (count <= 0) return;
    const Block first = listed(0).file;
    first->holders++;
    tell(0xa58b60, self, 1u, listed(0).about, first);
    tell(0xa58ce0, self, field<int32_t>(self, CHOSEN) - 1);
}

// ---- a button for a special piece of track
const char *picture_of_special(uint32_t kind, bool is_left) {
    switch (kind) {
    case 0x7 ... 0x8: case 0xe ... 0xf: case 0x2b ... 0x2e: return "TrackSpecial_Inverted";
    case 0x9 ... 0xd: case 0x79 ... 0x7c: return "TrackSpecial_Loop";
    case 0x10 ... 0x12: case 0x50: case 0x61 ... 0x67: case 0x6c ... 0x78: case 0x7d ... 0x7e: return "TrackSpecial_Curve";
    case 0x13 ... 0x14: return is_left ? "TrackSpecial_Left" : "TrackSpecial_Right";
    case 0x15 ... 0x17: return "TrackSpecial_Helix";
    case 0x1a: case 0x24 ... 0x26: case 0x28 ... 0x2a: return "TrackSpecial_Block";
    default: return "TrackSpecial_Other";
    }
}
uint8_t *__fastcall special_button_made(uint8_t *self, void *, uint32_t kind, uint32_t turn, uint32_t third, uint8_t *shown_by, uint8_t *maker, Block *name) {
    g_repeats_t++;
    enum : uint32_t { OWN = 0x12f5418, HEARS = 0xd4, KIND = 0xf4, TURN = 0xf8, BANK = 0x100, BUTTON = 0x108, ICON = 0x10c, PARTS = 0x148, PICTURE_PART = 0x14c, SHOWN_BY = 0x158, KEPT = 0x15c };
    window_begun(self, maker, name, at<uint8_t *>(OWN));
    tell(0x6af6c0, self + HEARS, self);
    field(self, KIND) = kind;
    field(self, 0) = 0xf3cb98, field(self, 4) = 0xf3cb84, field(self, HEARS) = 0xf3cb58;
    field(self, TURN) = turn, field(self, 0xfc) = third;
    field(self, BANK) = field(self, 0x104) = 0;
    field<uint8_t *>(self, BUTTON) = new_named(0x13c, 0x67be80, "SpecialButton", self, OWN, 0x11, 0xa0);
    {
        uint32_t way[16];
        tell(PICTURE, self + ICON, "", of(0xbd9ad0, way), 1u);
        of(0xbd99e0, way);
    }
    tell(0x6af710, self + 0x128, self, self + HEARS);
    field<uint8_t *>(self, PARTS) = new_part(0xd4, 0x6af7e0, 0u, 0u);
    field<uint8_t *>(self, PICTURE_PART) = new_part(0xd4, 0x6af7e0, 0u, 0u);
    field<uint8_t *>(self, 0x150) = new_part(0x118, 0x6ab2a0, 0u, 0u, 0x210u);
    field<uint8_t>(self, 0x154) = 0;
    field<uint8_t *>(self, SHOWN_BY) = shown_by;
    field<uint8_t *>(self, 0x164) = self;
    made_known(maker, OWN, 0x1305d04, HEARS);
    if (shown_by) tell(0x6b0230, self, 0x13049e4u, 0u);
    field(self, KEPT) = field(self, KEPT + 4) = 0;
    if (!field(self, SHOWN_BY)) {   // (its icon alone)
        Text icon;
        {
            const Text start(wide_text("TrackSpecialIcon_"));
            joined(start.block, &icon.block, of<const char *>(0xbc4240, (void *)(uintptr_t)field(self, KIND)));
        }
        if (field(self, TURN) == 2) {
            Text right;
            text_shared(icon.block, *joined(icon.block, &right.block, "_Right"));
        }
        {
            const Bytes its(icon.block);
            const FoundText picture(PICTURE_BY_TEXT, its.block, PICTURES);
            says(self + ICON, picture.found);
        }
        if (!tell<uint8_t>(0xbd1420, self + ICON, 0u)) {
            Text words;
            {
                Text start, whole;
                const Block *const begun = ((const Block *(__fastcall *)(Block *, const char *, const void *))0x438960)(&start.block, "Undefined gsi symbol: \"", self + ICON + 0x18);
                tell(0xbcfef0, &words.block, tell<const Block *>(0x403e10, (void *)begun, &whole.block, "\""));
            }
            {
                const Text title(wide_text("Missing Icon"));
                ((void(__fastcall *)(const Block *, const Block *))0x468450)(&words.block, &title.block);
            }
            const FoundText other(PICTURE, "Guest_Stats_Nausea_Sad", PICTURES);
            says(self + ICON, other.found);
        }
    } else {
        for (uint32_t part = PARTS; part <= 0x150; part += 4) tell(0x6b1330, field<void *>(self, part), 6u, self);
        const bool is_banked = field(self, KIND) >= 0x13 && field(self, KIND) <= 0x17;
        if (field(self, TURN) == 1) field(self, BANK) = is_banked ? 4 : 1;
        else if (field(self, TURN) == 2) field(self, BANK) = is_banked ? 3 : 2;
        {
            const FoundText picture(PICTURE, picture_of_special(field(self, KIND), field(self, TURN) == 1), GAME_TEXTS);
            tell(0x6b0230, field<void *>(self, PICTURE_PART), picture.found, 0u);
        }
        tell(0x5eaa90, field<void *>(self, SHOWN_BY), self + KEPT);
    }
    tell(0x6b1330, field<void *>(self, BUTTON), 6u, self);
    of(0x589180, self);
    return self;
}

// ---- the panel of one of the staff
uint8_t *part_in(void *object, uint32_t id) {
    struct { void *unknown[3], *object; } handle = {{}, object};
    return (uint8_t *)find_interface((uint8_t *)&handle, (const int32_t *)(uintptr_t)id);
}
uint8_t *__fastcall staff_panel_made(uint8_t *self, void *, uint8_t *maker, Block *name, uint8_t *staff) {
    g_repeats_t++;
    enum : uint32_t { OWN = 0x130a8a8, NAMED = 0xd4, TIMED = 0xec, HEARS = 0xf8, SHOWS = 0x118, WORDS_SHOWN = 0x128, NAME_LINK = 0x12c, STAFF = 0x130, DUTIES = 0x134, DUTY_LIST = 0x138,
        MOOD = 0x13c, FOUND = 0x140, GROWS = 0x144, SHUTS = 0x148, FIRST_JOB = 0x14c, SECOND_JOB = 0x150, TIP = 0x9c, LOOK = 0x94 };
    window_begun(self, maker, name, at<uint8_t *>(OWN));
    tell(0x7fade0, self + NAMED, staff ? staff + 4 : nullptr, self);
    tell(0xcd2b30, self + TIMED, at(0x10ec9e8));
    tell(0x6af6c0, self + HEARS, self);
    tell(0x756bc0, self + SHOWS, staff ? part_in(staff, 0x1306520) : nullptr);
    field(self, SHOWS) = 0xf73e2c, field(self, 0) = 0xf73d38, field(self, 4) = 0xf73d20, field(self, NAMED) = 0xf73d18, field(self, TIMED) = 0xf73d10, field(self, HEARS) = 0xf73ce4;
    field<Block>(self, WORDS_SHOWN) = no_wide_text();
    field<uint8_t *>(self, STAFF) = staff;
    for (const uint32_t none : (const uint32_t[]){DUTIES, DUTY_LIST, MOOD, FOUND, SHUTS, FIRST_JOB, SECOND_JOB}) field(self, none) = 0;
    uint8_t *const known = maker ? maker : at<uint8_t *>(OWN);
    if (!known[4]) {
        const uint32_t KINDS[][2] = {{0x130a8ac, 0}, {0x1400128, TIMED}, {0x1305d04, HEARS}};
        for (const auto &one : KINDS) {
            uint32_t kind[5];
            tell(0xbecc10, known, tell(0xbeca40, kind, one[0], one[1]));
            tell(0xbec5e0, kind);
        }
    }
    if (!maker) at<uint8_t *>(OWN)[4] = 1;

    const auto part = [self](uint32_t place) { return field<uint8_t *>(self, place); };
    const auto put_there = [self](void *its, const Area &area) { put(its, self, area); };
    const auto not_heard = [](uint8_t *its) { field(its, LOOK) &= ~0x18u; };
    const auto kind = [staff] { return field<uint8_t>(staff, 0x120); };
    uint8_t *const title = new_named(0x220, 0x6846f0, "StaffName", self, OWN, 7, 0);
    {
        Text its;
        text_shared(field<Block>(self, WORDS_SHOWN), *tell<const Block *>(0x7c8700, staff, &its.block));
    }
    field<uint8_t *>(title, 0x124) = self + WORDS_SHOWN;
    put_there(title, {39, 56, 209, 74});
    field<uint8_t *>(self, NAME_LINK) = new_part(0x20, 0x6af710, title, self + HEARS);
    const auto job_shown = [&](uint32_t picture) {
        if (uint8_t *const its = new_part(0xd8, 0x7ece90, 0u, 0u, picture, staff)) put_at(its, self, 5, 33);
    };
    switch (kind()) {
    case 4: job_shown(0x1303a94); break;
    case 5: job_shown(0x12f8f64); break;
    case 6: job_shown(0x12fc3e8); break;
    case 7: job_shown(0x12fae20); break;
    case 8: job_shown(0x12fc8f0); break;
    case 9: job_shown(0x1303d50); break;
    case 11: job_shown(0x1300d84); break;
    }
    field<uint8_t *>(self, GROWS) = new_named(0x13c, 0x67be80, "GrowShrink", self, OWN, 0x34426825, 1);
    {
        const FoundText its(WORDS, "Staff_Panel_Expand", GAME_TEXTS);
        says(part(GROWS) + TIP, its.found);
    }
    tell(0x67b800, part(GROWS), at(0x12fc460), 1u);
    put_at(part(GROWS), self, 3, 67);
    const auto button = [](uint32_t id) { return new_part(0x13c, 0x67be80, 0u, 0u, id, 1u); };
    if (kind() != 8 && kind() != 11) {
        field<uint8_t *>(self, SHUTS) = button(0x34426824);
        const uint32_t plain = at(0x13012b0);
        tell(0x67b710, part(SHUTS), plain, at(0x12f9b90), at(0x12fc63c), at(0x1301994), at(0x1303ea8), plain, 1u);
        says(part(SHUTS) + TIP, (const void *)0x130534c);
        put_at(part(SHUTS), self, 212, 57);
    }
    // what it is doing, or the animal it looks after
    const Area line = {41, 37, 250, 53};
    uint8_t *doing = nullptr;
    if (uint8_t *const keeper = part_in(staff, 0x130ab8c)) {
        if (uint8_t *const animal = part_of(keeper + 0x518, 0x12f4c64)) {
            doing = new_part(0x118, 0x6ab2a0, 0u, 0u, 0x210u);
            tell(0x41bea0, doing, of(0x4c0850, animal));
            put_there(doing, line);
        }
    } else {
        doing = new_part(0x11c, 0x7e3cf0, 0u, 0u, 2u, staff);
        put_there(doing, line);
    }
    if (!(part(STAFF) && part_in(part(STAFF), 0x1306c7c))) {
        uint8_t *const pay = new_part(0x100, 0x7e36e0, 0u, 0u, staff, 0u);
        put_there(pay, {39, 0, 124, 18});
        says(pay + TIP, (const void *)0x13002cc);
        field<uint8_t *>(self, MOOD) = new_part(0xd4, 0x69a280, 0u, 0u, 0x12f8784u, 0u);
        put_there(part(MOOD), {231, 57, 247, 73});
        not_heard(part(MOOD));
        field<uint8_t *>(self, DUTIES) = new_part(0x138, 0x7ea7a0, 0u, 0u, staff);
        if (void *const room = memory(0x164)) field<void *>(self, DUTY_LIST) = tell<void *>(0x6a2620, room, 0u, 0u, part(DUTIES) ? part(DUTIES) + 4 : nullptr, 0x203u);
        else field(self, DUTY_LIST) = 0;
        const uint32_t look = at(0x12f871c);
        tell(0x67b710, part(DUTY_LIST), look, look, look, look, look, look, 1u);
        field<int32_t>(part(DUTY_LIST), 0xfc) = -1;
        field(part(DUTY_LIST), 0x100) = 0xffff0000;
        put_there(part(DUTY_LIST), {212, 20, 228, 36});
        says(part(DUTY_LIST) + TIP, (const void *)0x12ff6c4);
        field<uint8_t *>(self, FOUND) = button(0x34426822);
        says(part(FOUND) + TIP, (const void *)0x13005dc);
        put_there(part(FOUND), {231, 20, 247, 36});

        uint8_t *const hired = new_part(0x11c, 0x7e3cf0, 0u, 0u, 1u, staff);
        tell(0x6a9e50, hired, 6u, 0u);
        says(hired + TIP, (const void *)0x13039ec);
        put_there(hired, {160, 0, 300, (float)((Exact)field<Area>(pay, 0x7c).bottom - field<Area>(pay, 0x7c).top)});
        not_heard(hired);
        uint8_t *const rate = new_part(0x160, 0x7e2e60, 0u, 0u, 1u, staff);
        tell(0x6a9e50, rate, 6u, 0u);
        says(rate + TIP, (const void *)0x130438c);
        float its_size[4];
        const float *const size = ask<const float *>(rate, 0x20, its_size);
        put_there(rate, {160, 19, 210, (float)((Exact)size[1] + 19)});
        not_heard(rate);

        const auto job = [&](uint32_t which) { return new_part(0x1a0, 0x7ef5e0, 0u, 0u, staff, which); };
        const auto has_job = [staff](uint32_t which) { return ask(staff, 0x28, which) != 0; };
        if (has_job(1)) {
            field<uint8_t *>(self, FIRST_JOB) = job(1);
            const union { uint32_t bits; float value; } rate_of_it = {0x3f2f286c};
            tell(0x67a8a0, part(FIRST_JOB), rate_of_it.value);
            says(part(FIRST_JOB) + TIP, (const void *)0x12fb8c0);
            put_there(part(FIRST_JOB), {212, 38, 228, 54});
            if (doing) resized(doing, 171, 16);
        }
        if (has_job(2)) {
            field<uint8_t *>(self, SECOND_JOB) = job(2);
            says(part(SECOND_JOB) + TIP, (const void *)0x12f8e84);
            put_there(part(SECOND_JOB), {231, 38, 247, 54});
        }
    }
    ask(staff, 0x14c, self, at(OWN));
    if (at(0x1103b9c)) {   // (a check of the texts: whether its story says who it is of)
        int32_t place;
        {
            Text story;
            place = tell<int32_t>(0xbd0960, (void *)tell<const Block *>(0x7ea780, staff, &story.block), "%ME%", 0u);
        }
        tell(0x6ad0b0, title, place == -1 ? 0xffff0000 : 0xff00ff00);
    }
    resized(self, 280, 37);
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4b3920[] = {0x6a, 0xff, 0x68, 0x03, 0x1b, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsT::CarRunEnded", 0x4b3920, first_0x4b3920, (&car_run_ended), &g_repeats_t);
static const uint8_t first_0x4b2f50[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe3, 0x1a, 0xe1, 0x00, 0x50};
REWRITE("RepeatsT::RunsEnded", 0x4b2f50, first_0x4b2f50, (&runs_ended), &g_repeats_t);
static const uint8_t first_0x4b0bd0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x0e, 0x1a, 0xe1, 0x00, 0x50};
REWRITE("RepeatsT::FlatRideSetUp", 0x4b0bd0, first_0x4b0bd0, (&flat_ride_set_up), &g_repeats_t);
static const uint8_t first_0x5e2b20[] = {0x83, 0xec, 0x60, 0x53, 0x55, 0x33, 0xed, 0x56, 0x57, 0x8b, 0xf1, 0x8d, 0x8e, 0x54};
REWRITE("RepeatsT::LineFollowed", 0x5e2b20, first_0x5e2b20, (&line_followed), &g_repeats_t);
static const uint8_t first_0x572c50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xca, 0xfa, 0xe1, 0x00, 0x64};
REWRITE("RepeatsT::TrainStateSet", 0x572c50, first_0x572c50, (&train_state_set), &g_repeats_t);
static const uint8_t first_0xa59430[] = {0x6a, 0xff, 0x68, 0xb9, 0x24, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsT::TutorialsListed", 0xa59430, first_0xa59430, (&tutorials_listed), &g_repeats_t);
static const uint8_t first_0x5896e0[] = {0x6a, 0xff, 0x68, 0x15, 0x13, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsT::SpecialButtonMade", 0x5896e0, first_0x5896e0, (&special_button_made), &g_repeats_t);
static const uint8_t first_0x7ed210[] = {0x6a, 0xff, 0x68, 0xd6, 0x9d, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsT::StaffPanelMade", 0x7ed210, first_0x7ed210, (&staff_panel_made), &g_repeats_t);
