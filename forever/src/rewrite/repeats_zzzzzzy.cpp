// A file of things read while somebody is told how far it is, people's meshes drawn together, a guest put right after being loaded, a ride's own
// time: wear, what goes wrong and who is told (tested by tools/equiv/tests/repeats_zzzzzzy.inc).
#include "card_buffers.h"
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzy;

// ---- 0x803560 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void box_about(uint32_t what, uint32_t how, Text &said) {   // (with no title)
    void *const room = memory(0x98), *const box = room ? tell<void *>(0x6a5e20, room, what, how, 0u) : nullptr;
    const Block start = wide_text(""), title = wide_text("");
    box_asks(box, said.shared(), title, nullptr, ONE_BUTTON, start);
}
void __fastcall things_loaded(const Block *path, void *listens) {   // all that is in a file, each made ready; what is wrong is said in a box
    g_repeats_zzzzzzy++;
    enum : int32_t { CANNOT_BE_READ = 2 };
    enum : uint32_t { CANNOT_OPEN = 0x3a6a855, ENDER = 0x40f730, PROGRESS = 0x12f5770, FIRST_KIND = 0x1106e6c, SECOND_KIND = 0x1106e80, FLAGS = 0x2c, IS_KNOWN = 1, IS_READY = 2 };
    enum Told : uint32_t { ENDS = 8, FINDS_START = 0xc, FINDS_END = 0x10, HAS_READ = 0x14, IS_READIED = 0x18, KNOWS = 0x1c, IS_DONE = 0x20, BEGINS = 4 };
    struct Kept { uint32_t words[5]; };   // a reference
    struct FileRead {
        void *file;
        int32_t at;
        uint32_t unknown[2];
        int32_t size;
        uint8_t read[0x8000];
        explicit FileRead(const Block &path) { tell(0x809430, this, &path); }
        ~FileRead() { of(0x809410, this); }
    } file(*path);
    if (file.at >= file.size) {
        Text said(words_of(GameTextRef("FD_FailedToOpenFileToRead")));
        {
            Text start, whole;
            joined(": \"", &start.block, *path);
            added(said.block, *joined(start.block, &whole.block, "\""));
            let_go(whole.handed_over());
        }
        return box_about(CANNOT_OPEN, 0, said);
    }
    if (((int32_t(__fastcall *)(void *, uint8_t, uint32_t, uint32_t, uint32_t))0x801fe0)(&file, 0, 0, 0, 0) == CANNOT_BE_READ) {
        Text said(words_of(GameTextRef("ManagedObject_Unloadable")));
        {
            const Text mark(wide_text("%NAME%"));
            ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&said.block, &mark.block, path);
        }
        return box_about(0, 1, said);
    }
    const auto told = [listens](uint32_t what) {
        if (listens) ask(listens, what);
    };
    if (listens) ask(listens, BEGINS, path);
    {
        const FilesHeld held;
        told(FINDS_START);
        called(0x802f40);
        told(FINDS_END);
    }
    struct Read {   // what the file has in it
        uint32_t room[2];
        explicit Read(FileRead &from) { tell(0x801a00, this, &from, 0u); }
        ~Read() { of(0x8029a0, this); }
    } all(file);
    struct Things {
        Kept *all = nullptr;
        int32_t many = 0;
        ~Things() {
            if (!all) return;
            uint32_t *const room = (uint32_t *)all - 1;
            ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, sizeof(Kept), room[0], ENDER);
            freed(room);
        }
    } things;
    int32_t many = 0;
    struct Names {
        uint32_t room[4];
        Names() { of(0x807d00, this); }
        ~Names() { of(0x807d20, this); }
    } names;
    tell(0x803400, &all, &file, &things, &many, &names);
    const auto thing = [&things](int32_t i) { return in<void *>((void *)(uintptr_t)things.all[i].words[1], 0xc); };
    const auto each_shown = [&](uint32_t flag, uint32_t readied) {   // made so where they are not, and how far that is
        for (int32_t i = 0; i < many; i++) {
            void *const its = thing(i);
            if (!its) continue;
            if (!(in(its, FLAGS) & flag)) of(readied, its);
            const Text none(wide_text(""));
            tell(0x617eb0, at<void *>(PROGRESS), &none.block, kept((Exact)i / many), 1u);
        }
    };
    told(HAS_READ);
    {
        const FilesHeld held;
        each_shown(IS_READY, 0x800770);
    }
    told(IS_READIED);
    told(KNOWS);
    for (int32_t i = 0; i < many; i++) {   // (two kinds before all others)
        void *const its = thing(i);
        if (its && (part_in(its, FIRST_KIND) || part_in(its, SECOND_KIND))) made_known(its);
    }
    each_shown(IS_KNOWN, 0x800860);
    told(IS_DONE);
    told(ENDS);
}

// ---- 0x7c0b80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall people_drawn(uint8_t *self) {
    g_repeats_zzzzzzy++;
    enum : uint32_t { ALL = 0x1307470, FILLED = 0x1307100, SHOWN = 0x13077d8, EMPTIED = 0x1307b68, COUNTS = 0x1307b40, WAY = 0x13d0e34, DRAWN_WITH = 0xac, SHOWS = 0x44, CORNER_KIND = 0x1005, AS_THREES = 0x40000000, CORNER_SIZE = 0x20 };
    enum : uint32_t { EACH = 0, EACH_MANY = 8, PLACES = 0xc, PLACES_MANY = 0x14, PICTURES = 0x18, PICTURES_MANY = 0x20, PARTS = 0x94, DETAIL = 0x76, TURN = 0x70, POSE = 0x98, COLOUR = 0x68, SKINS = 0x6c };
    enum : int32_t { MOST_AT_ONCE = 0x4000, MOST_NUMBERS = 0x8000 };
    struct Shape { uint32_t unknown[3]; int32_t threes; const uint16_t *numbers; int32_t corners; };
    struct One { uint8_t *model; const Shape *const *shapes; uint8_t *looks; int32_t next; };
    struct PlaceOf { uint32_t x, z; int32_t next, first; uint32_t more[2]; };
    struct Picture { void *its; int32_t first; };
    const Timed all_of_it(ALL);
    void *const device = at<void *>(SCREEN);
    {
        alignas(16) float still[16];
        for (uint32_t i = 0; i < 16; i++) still[i] = i % 5 ? 0 : 1;
        placed_as(device, OF_WORLD, still);
    }
    const auto shape_of = [](const One &one) { return one.shapes[in(one.looks, PARTS) + (one.looks[DETAIL] + 6u) * 6]; };
    for (int32_t k = 0; k < in<int32_t>(self, PICTURES_MANY); k++) {
        const Picture &picture = in<const Picture *>(self, PICTURES)[k];
        ask(device, DRAWN_WITH, picture.its, at(WAY));
        of(0xcd6480, (void *)COUNTS);
        for (int32_t p = picture.first; p >= 0;) {
            const PlaceOf &place = in<const PlaceOf *>(self, PLACES)[p];
            tell(0x9f8b40, in<void *>(called<void *>(0x425920), 0x78), place.x, place.z);
            for (int32_t start = place.first, next; start >= 0; start = next) {   // as many as there is room for
                const One *const each = in<const One *>(self, EACH);
                int32_t corners = 0, numbers = 0, many = 0;
                for (next = start; next >= 0; many++) {
                    const One &one = each[next];
                    next = one.next;
                    int32_t with = corners, numbers_with = numbers;
                    if (one.model) {
                        const int32_t *const its = in<const int32_t *>(one.model, 0xc);
                        with += its[0], numbers_with += its[1];
                    } else {
                        const Shape *const its = shape_of(one);
                        with += its->corners, numbers_with += its->threes * 3;
                    }
                    if (with == corners || numbers_with == numbers) continue;
                    if (with > MOST_AT_ONCE || numbers_with > MOST_NUMBERS) break;   // (and is not drawn, if it is the only one or there is no memory)
                    corners = with, numbers = numbers_with;
                }
                if (!corners || !numbers) continue;
                void *const vertices = card_vertices((uint32_t)corners, CORNER_KIND), *const order = card_numbers((uint32_t)numbers);
                void *const shown = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, vertices, order, AS_THREES, 0, 0, 0, 0, 0, 0);
                card_dropped(vertices);   // (what is shown has them)
                card_dropped(order);
                uint8_t *to = card_opened<uint8_t>(vertices, (uint32_t)corners);
                uint16_t *to_number = card_opened<uint16_t>(order, (uint32_t)numbers);
                if (to && to_number) {
                    const Timed filled(FILLED);
                    uint32_t before = 0;
                    next = start;
                    for (; many; many--) {
                        const One &one = in<const One *>(self, EACH)[next];
                        next = one.next;
                        uint8_t *const looks = one.looks;
                        if (one.model) {
                            tell(0xbbe480, one.model, in(looks, COLOUR), in(looks, SKINS), looks, looks + TURN, &to, &to_number, &before);
                            continue;
                        }
                        const Shape *const its = shape_of(one);
                        if (!its->corners || !its->threes) continue;
                        const int32_t turn = looks[TURN];
                        const float picture_at[2] = {kept((Exact)(turn & 3) * 0.25f), kept((Exact)(turn >> 2 & 3) * -0.25f)};
                        ((void(__cdecl *)(const void *, void *, uint32_t, const float *))0xbc9c70)(its, to, in(looks, POSE), picture_at);
                        for (int32_t i = 0; i < its->threes * 3; i++) to_number[i] = (uint16_t)(its->numbers[i] + before);
                        to += its->corners * CORNER_SIZE, to_number += its->threes * 3, before += its->corners;
                    }
                }
                card_closed(vertices);
                card_closed(order);
                const Timed showing(SHOWN);
                ask(device, SHOWS, shown);
                tell(0xcd63a0, (void *)COUNTS, shown, 1u);
                if (!--field<uint16_t>(shown, 4)) ask(shown, 4);
            }
            p = place.next;
        }
    }
    const Timed emptied(EMPTIED);
    in(self, EACH_MANY) = in(self, PLACES_MANY) = in(self, PICTURES_MANY) = 0;
}

// ---- 0x7cd9b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall guest_mended(uint8_t *self) {   // after being loaded: numbers that cannot be, parts that are missing
    g_repeats_zzzzzzy++;
    enum : uint32_t { HEARD = 0x3f8, SOUNDS = 0x133b4cc, WALKS_FAST = 0x114, MOVES_FAST = 0x118, MOVED_FOR = 0xbc, PLACE = 0x80, LOOK = 0x121, AGE = 0x120, KINDS = 0x2ac, OLD_FLAGS = 0x2a8, OLD_FLAG = 0x2b0, COLOURS = 0xc3, MANY_COLOURS = 3 };
    enum : uint32_t { BODY_PARTS = 0x13070cc, BODY = 0x124, EACH = 0x14, PART_NAMES = 0xf71bc0, HEAD = 0xa4, FACE = 0xd0, SHOWN = 0x90, CHOICES = 0xa4, AHEAD = 0x100, CARRIED = 0x31c, CARRIES = 0x130694c, IS_STAFF = 0xc7 };
    enum : uint32_t { EVERYONE = 0x1306cd0, DOES = 0x190, STEP = 0x194, IS_IN_RIDE = 0x102, LEAVES = 0x13d29c0, WAS_FOR = 0x2e0, IS_FOR = 0x2dc, LIGHT = 0xc8, LIGHTS = 0x78 };
    const int32_t BODY_MANY = 5, SHOWN_MANY = 5;
    constexpr float FARTHEST = 999999.875f, LONGEST = 1.39999998f;
    in(self, HEARD) = tell(0x964e40, at<void *>(SOUNDS), 0.400000006f, 2u);
    const auto number = [self](uint32_t which) -> float & { return in<float>(self, which); };
    if (!(number(WALKS_FAST) > 0 && number(WALKS_FAST) < 10.0f)) number(WALKS_FAST) = 1;
    if (!(number(MOVES_FAST) >= 0)) number(MOVES_FAST) = 1;
    if (!(number(MOVED_FOR) >= 0)) number(MOVED_FOR) = 0;
    const auto is_in_world = [&number](uint32_t i) { return number(PLACE + i * 4) > -FARTHEST && number(PLACE + i * 4) < FARTHEST; };
    if (!is_in_world(0) && !is_in_world(1) && !is_in_world(2)) in<Bits>(self, PLACE) = {0, 0, 0};
    in(self, KINDS) = 1u << ((self[LOOK] + 14) & 31) | 1u << (self[AGE] & 31);
    if (in(self, OLD_FLAGS) != ~0u) self[OLD_FLAG] = in(self, OLD_FLAGS) >> 25 & 1;
    in(self, OLD_FLAGS) = ~0u;
    for (uint32_t i = 0; i < MANY_COLOURS; i++)
        if (self[COLOURS + i] == 0xff) self[COLOURS + i] = any() & 0xf;
    if (!at(BODY_PARTS))
        if (void *const room = memory(0x6c)) of(0x7be2f0, room);
    void *const parts = at<void *>(BODY_PARTS);
    for (int32_t i = 0; i < BODY_MANY; i++) {
        uint8_t *const part = self + BODY + (uint32_t)i * EACH;
        if (void *const its = in<void *>(in<void *>(part, 4), 0xc)) made_known(its);
        const auto fits = [self, i] { return tell<uint8_t>(0x7c52b0, self, i) != 0; };
        if (fits()) continue;
        void *const other_part = tell<void *>(0x7bbe50, parts, (uint32_t)self[AGE], (uint32_t)self[LOOK], i);
        forget(part);
        refer(part, of<uint8_t *>(0x805700, other_part));
        if (fits()) continue;
        Text name(no_wide_text());
        ((void(__fastcall *)(Block *, uint32_t, uint32_t))0x7c7de0)(&name.block, self[LOOK], self[AGE]);
        char message[0x400];
        ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(message, "Can't find any suitable body parts for %s %s", letters_of(name.block), at<const char *const[1]>(PART_NAMES)[i]);   // (names for the first three only)
        {
            const Text title(wide_text("Missing People Resources"));
            const Text words(wide_text(message));
            ((void(__fastcall *)(const Text *, const Text *))0x468450)(&words, &title);
        }
        ask(self, 0, 1u);
        return;
    }
    if (void *const head = in<void *>(self, HEAD)) tell(0x7bed80, head, self + FACE);
    if (in(self, SHOWN) == ~0u)
        for (int32_t i = 0; i < SHOWN_MANY; i++) {   // what there may be, each as often as it is said to be
            uint8_t *const choices = (&in<uint8_t *>(self, CHOICES))[i];
            uint32_t &shown = (&in(self, SHOWN))[i];
            shown = 0;
            const int32_t many = choices[0xf];
            for (int32_t k = 0; k < many; k++) {
                const float often = in<const float *>(choices, 0x14)[k];
                if (luck() < often) shown |= 1u << (k & 31);
            }
        }
    {
        float *const ahead = &number(AHEAD);
        const Exact length = root(((Exact)ahead[0] * ahead[0] + (Exact)ahead[1] * ahead[1]) + (Exact)ahead[2] * ahead[2]);
        if (length > LONGEST) {
            const float x = kept((Exact)ahead[0] * LONGEST), y = kept((Exact)ahead[1] * LONGEST);
            const Exact z = (Exact)ahead[2] * LONGEST, by = 1.0f / length;
            const float by_kept = kept(by);
            ahead[0] = kept((Exact)by_kept * x), ahead[1] = kept((Exact)by_kept * y), ahead[2] = kept(by * z);
        }
    }
    if (!at(EVERYONE))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    tell(0x7b66b0, at<void *>(EVERYONE), self);
    const auto carried = [self] { return other<CARRIES>(self, CARRIED); };
    if (!carried()) kept_anew<true>(self + CARRIED, 0xf7203c, made_new(0x140, 0x7859b0, 0u, 0u, 0u, self), 0x7c8a90);
    made_known(carried());
    tell(0x783bf0, carried(), self[IS_STAFF] ? 0x5fu : 0x58u);
    tell(0x412ef0, at<void *>(0x1103a88), self, 0u);
    const uint32_t step = in(self, STEP);
    if (in(self, DOES) == IS_IN_RIDE && step != 5 && step != 8 && step != 9) tell(0x7c6580, self, (uint32_t)LEAVES, 0u, 0u, 0u, 0u);
    if (number(WAS_FOR) == -1.0f) in(self, WAS_FOR) = in(self, IS_FOR);
    const int32_t light = in<int32_t>(self, LIGHT);
    if (light < 0) return;
    const float *const here = &number(PLACE);
    const Place high = {kept((Exact)here[0] + 0.5f), kept((Exact)here[1] + 2.0f), kept((Exact)here[2] + 0.5f)};
    const Place low = {kept((Exact)here[0] - 0.5f), here[1], kept((Exact)here[2] - 0.5f)};
    tell(0x9fb360, in<void *>(called<void *>(0x425920), LIGHTS), light, &low, &high);
}

// ---- 0x5341d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_goes_on(uint8_t *self, float time) {   // its stations, its wear and what goes wrong, those who are told, the signs of its items
    g_repeats_zzzzzzy++;
    enum : uint32_t { STATIONS = 0x204, STATIONS_IN = 0x12f5338, STATION_SIZE = 0xe0, MANY = 0x138, STATE = 0x70, IS_OPEN = 2, WAITS = 0x68, WAITS_TOO = 0x6c, ITS_DESIGN = 0x94, SELLS = 0x140, PRICE = 0x260, FLAGS = 0xe4, NAME = 0x50 };
    enum : uint32_t { SOUND = 0x268, SINCE = 0x250, TIMES = 0x254, AT_WORK = 0x26c, WORKED = 0x270, WORKED_MANY = 0x274, WEARS = 0x24c, WEAR = 0x248, LISTENERS = 0x29c, AGE = 0x158, AGE_TOLD = 0x264, IS_NEW = 0x14, TIMES_EACH = 20 };
    enum Flag : uint32_t { RUNS = 0x14, NO_WEAR = 0x1c, IS_KEPT_SOUND = 0x40, LOW_IS_SAID = 0x200, NO_SIGNS = 0x2000 };
    tell(0x4c0450, self, time);
    const auto many = [self] { return ask<int32_t>(self, MANY); };
    const auto number = [self](uint32_t which) -> float & { return in<float>(self, which); };
    const auto is_new = [] { return called<const uint8_t *>(0x40e180)[IS_NEW] != 0; };
    for (int32_t i = 0; i < many(); i++) {
        uint8_t *const station = in<uint8_t *>(other<STATIONS_IN>(self, STATIONS), 0x40) + (uint32_t)i * STATION_SIZE;
        if (in(self, STATE) && of<void *>(0x558f80, station)) {
            void *const holds = of<void *>(0x830210, other<ATTRACTION>(of<uint8_t *>(0x558f80, station), ITS_DESIGN));
            uint32_t reference[5];
            in_place::reference_to(reference, self);
            tell(0x530f40, holds, reference);
            reference_ended(reference);
        }
        static constexpr uint32_t BOTH[] = {WAITS, WAITS_TOO};
        for (const uint32_t which : BOTH) in<float>(station, which) = kept((Exact)in<float>(station, which) - time);
    }
    tell(0x4de250, self + SELLS, of<float>(0x4c3610, in<void *>(self, PRICE)));
    bool is_changed = false;
    if (in(self, FLAGS) & IS_KEPT_SOUND || is_new()) number(SOUND) = 100;
    if (in(self, STATE) == IS_OPEN && !is_new()) {
        const Exact since = (Exact)time + number(SINCE);
        number(SINCE) = kept(since);
        if (since >= 8.0f) {
            number(SINCE) = kept(since - 8.0f);
            const auto worked = [self] { return in<int32_t *>(self, WORKED); };
            if (in(self, FLAGS) & RUNS) worked()[0]++;
            if (++in<int32_t>(self, TIMES) >= TIMES_EACH) {
                const int32_t kept_many = in<int32_t>(self, WORKED_MANY);
                in(self, TIMES) = 0;
                Exact all = 0;
                for (int32_t i = 0; i < kept_many; i++) all += worked()[i];
                const Exact now = all * 100.0f / (kept_many * TIMES_EACH);
                const float before = number(AT_WORK);
                number(AT_WORK) = kept(now);
                if (!(now == before)) is_changed = true;
                for (int32_t i = kept_many - 1; i >= 1; i--) worked()[i] = worked()[i - 1];
                worked()[0] = 0;
            }
            if (!(in(self, FLAGS) & NO_WEAR) && in(self, STATE) && self[WEARS]) {
                const float wear = kept((Exact)number(WEAR) * 0.00390625f);
                const int32_t years = of<int32_t>(0x4bf0b0, self);
                const Exact left = (Exact)number(SOUND) - (years >= 0x38 ? (Exact)wear * 1.5f : years >= 0x28 ? (Exact)wear * 1.25f : years >= 0x10 ? (Exact)wear * 1.125f : (Exact)wear);
                number(SOUND) = left < 0 ? 0 : kept(left);
                if (!(number(SOUND) < 50.0f)) in(self, FLAGS) &= ~LOW_IS_SAID;
                else if (!(in(self, FLAGS) & LOW_IS_SAID)) {
                    call_in_place_fast(0x620470, (uint32_t)(uintptr_t)"RideReliabilityLow", 8, 0x14, [](uint8_t *area, void *ride) { tell(0x40f6e0, area, ride); }, self);
                    in(self, FLAGS) |= LOW_IS_SAID;
                }
                const float sound = number(SOUND);
                if (!(sound == 0)) is_changed = true;
                if (sound == 0 || luck() * 10000.0f < 101.0f - (Exact)sound) of(0x4de100, self + SELLS);
            }
        }
    }
    const uint32_t age = (uint32_t)whole(kept(below(kept((Exact)number(AGE) * 0.0166666675f))));
    if (age != in(self, AGE_TOLD)) in(self, AGE_TOLD) = age, is_changed = true;
    if (is_changed)
        for (const Row *one = in<const Row *>(self, LISTENERS); one->next; one = one->next) ask(one->its, 4, self);
    if (in(self, FLAGS) & NO_SIGNS) return;
    for (int32_t i = 0; i < many(); i++) {
        const auto item = [self, i] { return tell<void *>(0x532930, self, i); };
        if (!item()) continue;
        uint8_t *const sells = self + SELLS;
        if (in(self, STATE) == IS_OPEN && !ask<uint8_t>(sells, 0x3c) && !ask<uint8_t>(sells, 0x5c)) {
            Text name, sign;
            const Block *const its = ask<const Block *>(self + NAME, 0, &name.block);
            const Block *const whole_sign = joined(*its, &sign.block, "   ");
            tell(0x735fb0, item(), whole_sign);
            let_go(sign.handed_over());
        } else {
            Text name;
            const Block *const its = ask<const Block *>(self, 0x50, &name.block);
            tell(0x735fb0, item(), its);
        }
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x803560[] = {0x6a, 0xff, 0x68, 0x1f, 0xc2, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZY::ThingsLoaded", 0x803560, first_0x803560, (&things_loaded), &g_repeats_zzzzzzy);
static const uint8_t first_0x7c0b80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x08, 0x79, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZY::PeopleDrawn", 0x7c0b80, first_0x7c0b80, (&people_drawn), &g_repeats_zzzzzzy);
static const uint8_t first_0x7cd9b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa2, 0x82, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZY::GuestMended", 0x7cd9b0, first_0x7cd9b0, (&guest_mended), &g_repeats_zzzzzzy);
static const uint8_t first_0x5341d0[] = {0x6a, 0xff, 0x68, 0x30, 0xb2, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZY::RideGoesOn", 0x5341d0, first_0x5341d0, (&ride_goes_on), &g_repeats_zzzzzzy);
