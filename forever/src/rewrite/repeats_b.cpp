// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): people put in a frame, a list of
// parts kept in order, a train led along its track, and what several windows and things hold let go.
#include "exact_math.h"
#include "game_text.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_b;
using Block = TextBlock *;
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void gone(void *what) { ((void(__cdecl *)(void *))0xbce000)(what); }
void many_gone(void *what) { ((void(__cdecl *)(void *))0xbce010)(what); }
void made_ready(uint8_t *thing) {
    if (!(thing[0x2c] & 1)) tell(0x800860, thing);
}
void deleted(void *one) {
    if (one) ask(one, 0, 1u);
}

// ---- names ---------------------------------------------------------------------------------------------------------------------
Block *__fastcall boost_named(Block *to, uint32_t how_big) {
    g_repeats_b++;
    static const char *const NAMES[] = {"Challenge_PublicityBoostListNone", "Challenge_PublicityBoostListSmall", "Challenge_PublicityBoostListMedium",
                                        "Challenge_PublicityBoostListLarge", "Challenge_PublicityBoostListHuge"};
    if (how_big > 4) return *to = wide_text(""), to;
    const GameTextRef name(NAMES[how_big]);
    *to = wide_or_none(name.chars);
    return to;
}
// what someone looking for a shelter is doing, in words
Block *__thiscall shelter_named(const uint8_t *self, Block *to) {
    g_repeats_b++;
    static const uint32_t GOING[] = {0x13044c8, 0x1302bbc, 0x13020b0, 0x1304bac, 0x12fb11c}, THERE[] = {0x1304f10, 0x12fd730, 0x13050ec, 0x1302c48, 0x1303af0};
    const uint32_t NO_TASK = 0xf98f5c, NO_STAGE = 0xf98f20, LEAVING = 0x1300494;   // (the first two say what is wrong)
    const uint32_t stage = *(const uint32_t *)(self + 0x78), task = *(const uint32_t *)(self + 0x7c) - 1;
    const auto name = [](uint32_t at) { return wide_or_none(*(const uint16_t *const *)at); };
    if (stage > 5) *to = wide_text((const char *)NO_STAGE);
    else if (stage == 5) *to = name(LEAVING);
    else if (task > 4) *to = wide_text((const char *)NO_TASK);
    else *to = name((stage == 4 ? THERE : GOING)[task]);
    return to;
}

// ---- things kept in others -----------------------------------------------------------------------------------------------------
// two pictures of people, made for those another pair has
void __thiscall pair_pictured(uint8_t *self, void *where, uint8_t *people) {
    g_repeats_b++;
    for (uint32_t at = 0; at < 0x38; at += 0x1c) {
        const auto person = [=] { return kept_part<0x130bbec>(people + at + 4); };
        if (!person()) continue;
        void *const room = memory(0x130);
        kept_anew(self + at, 0xf30b3c, room ? tell<void *>(0x84cae0, room, 0u, 0u, 0u) : nullptr, 0x4aa7e0);
        uint8_t *const of = person();
        tell(0x84bb60, kept_part<0x130bbec>(self + at + 4), where, of);
    }
}
// what the staff member of a post is made, with what the post says of them
uint8_t *__fastcall staff_made(uint8_t *self) {
    g_repeats_b++;
    void *const room = memory(0x1b0);
    kept_anew(self + 0xd4, 0xf98258, room ? tell<void *>(0xb6a000, room, 0u, 0u, 0u, 0u) : nullptr, 0xb179b0);
    const auto made = [self] { return kept_part<0x13ceec4>(self + 0xd8); };
    made()[0xd4] = self[0xf1];
    made()[0xd5] = self[0xf0];
    ask(made(), 0x48, kept_part<0x13ce968>(self + 0x114));
    field(made(), 0xd8) = field(self, 0xf4);
    ask(made(), 0x44, self + 0x100);
    ask(made(), 0x38, self + 0xa0, field(self, 0xd0));
    return made();
}
// a piece put in a list of them (each with the one before it and the one after), by its number
void __thiscall piece_put_in(uint8_t *self, void *kind, int32_t number, void *way, uint32_t size, uint32_t more) {
    g_repeats_b++;
    const uint32_t CLASS = 0xf92a9c, KEEP = 0xaaf2e0, BEFORE = 0x150, AFTER = 0x16c, LAST = 0x198;
    const auto kept_at = [=](uint8_t *slot, void *piece) { kept_anew(slot, CLASS, piece, KEEP); };
    const auto before = [](uint8_t *piece) { return kept_part<0x13ce028>(piece + 0x154); };
    const uint32_t turned = ((uint32_t(__fastcall *)(void *, void *))0xbca7e0)(kind, way);
    void *const room = memory(0x188);
    uint8_t *const made = room ? tell<uint8_t *>(0xaa9400, room, 0u, 0u, 0u) : nullptr;
    tell(0xaa96e0, made, self, kept_part<0x13ce3f8>(self + 0x180), kind, number, turned, size, more);
    uint8_t *piece = tell<uint8_t *>(0xab0ad0, self);
    if (!piece) return kept_at(self + LAST, made);
    if (number < field<int32_t>(piece, 0x6c)) {
        kept_at(made + BEFORE, piece);
        kept_at(piece + AFTER, made);
        uint32_t reference[7];
        tell(0xab3d40, (uint32_t *)reference, made);
        tell(KEEP, self + LAST, (uint32_t *)reference);
        tell(0x40f730, (uint32_t *)reference);
        return;
    }
    while (number > field<int32_t>(piece, 0x6c) && before(piece)) piece = before(piece);
    kept_at(made + AFTER, piece);
    kept_at(made + BEFORE, before(piece));
    if (before(made)) kept_at(before(made) + AFTER, made);
    kept_at(piece + BEFORE, made);
}
// those of a group who are on a ride that ends told so, once
void __thiscall riders_told(uint8_t *self, uint32_t ride) {
    g_repeats_b++;
    const Holders all = members(self);
    for (int32_t i = 0; i < all.size(); i++) {
        uint8_t *const member = part_of(all[i], MEMBER);
        const auto on = [member] { return kept_part<0x12f4e84>(member + 0x2c0); };
        const auto mind = [member] { return kept_part<0x130694c>(member + 0x320); };
        if (!on() || tell(0x4d18c0, on()) != ride || on()[0xc0]) continue;
        on()[0xc0] = 1;
        if (tell<uint8_t>(0x784840, mind(), ride)) tell(0x784970, mind(), ride);
    }
}

// ---- trains --------------------------------------------------------------------------------------------------------------------
// what a train does where it is: a piece of its track with something to do there, of one kind or the other, or nothing
void __fastcall train_does(uint8_t *self) {
    g_repeats_b++;
    kept_part<0x12f54e0>(kept_part<0x12f5544>(self + 0x48) + 0x364);
    const auto track = [self] { return kept_part<0x12f5638>(self + 0xdc); };
    const auto found = [&](uint32_t items, uint32_t count, uint32_t size, int32_t &which) -> uint8_t * {
        for (which = 0; which < field<int32_t>(track(), count); which++) {
            uint8_t *const one = field<uint8_t *>(track(), items) + which * size;
            if (tell<uint8_t>(0x5dbbf0, track(), field(self, 0x68), field(one, 4), field(one, 0x10))) return one;
        }
        return nullptr;
    };
    int32_t which;
    if (uint8_t *const stop = found(0x110, 0x114, 0x30, which)) {
        field<int32_t>(self, 0xbc) = which;
        ask(self, 0x34, 0x16u);
        tell(0x5da910, track(), field(stop, 0x20), self);
    } else if (uint8_t *const other = found(0x14c, 0x150, 0x20, which)) {
        ask(self, 0x34, 0xfu);
        tell(0x5da910, track(), field(other, 0x18), self);
    } else ask(self, 0x34, 0xdu);
}
// pieces of a track led on from one to the next while they go the same way, all round to the first at most
void __fastcall pieces_led(uint8_t *self) {
    g_repeats_b++;
    const auto way_of = [](uint8_t *piece) -> int32_t {
        const auto kind = [piece] { return ask<uint8_t *>(piece + 0x40, 0x94); };
        const uint32_t k = field(kind(), 0x10);
        return k == 0x4a || k == 0x4b || k == 0x4c ? 1 : (int8_t)kind()[0x18] & 2;
    };
    const auto next = [](uint8_t *piece) { return kept_part<0x12f5608>(piece + 0x178); };
    const auto last = [](uint8_t *piece) { return kept_part<0x12f5608>(piece + 0x15c); };
    const auto stands = [](uint8_t *piece) { return kept_part<0x130b5c8>(piece + 0x98) != nullptr; };
    const int32_t way = way_of(self);
    const auto usable = [&](const auto &beside) { return beside(self) && stands(beside(self)) && tell<int32_t>(0x5bd5a0, beside(self)) == way; };
    const bool after = usable(next);
    if (!after && !usable(last)) return;
    uint8_t *const first = after ? next(self) : last(self);
    const Exact so_long = tell<Exact>(0x5c17f0, first);
    const float length = kept(so_long);
    if (so_long < 0) return;
    uint8_t *piece = self;
    do {
        tell(0x5c3ca0, piece, length);
        piece = after ? last(piece) : next(piece);
        if (!piece || piece == first || !stands(piece)) return;
    } while (way_of(piece) == way);
}
// how much of a thing's use is left, by who asks and by what it is
uint32_t __thiscall use_left(uint8_t *self, uint32_t who, uint32_t which) {
    g_repeats_b++;
    struct Item { uint32_t word0, word4; uint8_t is_other; };
    static_assert(sizeof(Item) == 12);
    const bool other = field<Item *>(self, 0x224)[field<uint32_t *>(self, 0x22c)[which]].is_other;
    uint8_t *const all = field<uint8_t *>(kept_part<0x13d05fc>(self + 0x1b4), 0x50);
    return field(all, 0x40 + (who ? 8 : 0) + (other ? 0 : 4));
}

// ---- windows -------------------------------------------------------------------------------------------------------------------
// what is shown of someone, brought up to what they are now
void __fastcall shown_again(uint8_t *self) {
    g_repeats_b++;
    const auto person = [self] { return kept_part<0x1310f90>(self + 0x48); };
    const auto shown = [self] { return kept_part<0x130b5c8>(self + 0x98); };
    made_ready(person());
    const uint32_t looks = field(person(), 0xcc);
    field(self, 0x60) = looks;
    if (!looks) return;
    if (shown()) {
        made_ready(shown());
        const uint8_t *const from = shown() + 0xa0;
        for (uint32_t i = 0; i < 20; i += 4) field(self, 0x64 + i) = *(const volatile uint32_t *)(from + i);
        tell(0x84a620, self + 0x40);
    } else {
        tell(0x84b430, self + 0x40, 0u);
        tell(0x849ab0, self + 0x40, 1u, 1u);
    }
    if (shown()) tell(0x8335e0, shown(), field(self, 0xd0));
}
// a window about someone filled in, or ended when there is nobody
void __fastcall person_window_filled(uint8_t *self) {
    g_repeats_b++;
    const auto person = [self] { return kept_part<0x12f4b34>(self + 0xec); };
    const auto shown = [self] { return kept_part<0x130bbec>(self + 0x1b0); };
    if (person()) {
        made_ready(person());
        if (tell(0x4a18f0, person())) {
            uint32_t *const what = tell<uint32_t *>(0x4a18f0, person());
            tell(0x4c1e80, self, what[0]);
            field<void *>(self, 0x1a8) = what;
            tell(0x4c1d20, self);
            if (shown()) made_ready(shown());
            tell(0xa7de70, self);
            return;
        }
    }
    deleted(self);
}

// ---- endings -------------------------------------------------------------------------------------------------------------------
// an array with its length before it, each of its things ended
void array_ended(void *&items, uint32_t size, uint32_t end) {
    if (!items) return;
    uint32_t *const start = (uint32_t *)items - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(items, size, *start, end);
    many_gone(start);
    items = nullptr;
}
void array_gone(void *&items) {
    if (!items) return;
    many_gone(items);
    items = nullptr;
}
// all kinds of particles of a thing let go
void __fastcall particles_ended(uint8_t *self) {
    g_repeats_b++;
    if (!self[0x154]) return;
    const auto nothing_kept = [](uint8_t *slot, uint32_t maker, uint32_t keep) {
        uint32_t nothing[7];
        tell(maker, (uint32_t *)nothing, 0u);
        tell(keep, slot, (uint32_t *)nothing);
        tell(0x40f730, (uint32_t *)nothing);
    };
    const auto first = [self] { return kept_part<0x13417cc>(self + 0xe8); };
    if (first()) {
        tell(0x9d50b0, first());
        tell(0x9d5970, first());
        nothing_kept(self + 0xe4, 0x5128c0, 0x510890);
    }
    if (kept_part<0x13ce53c>(self + 0x104)) {
        deleted(kept_part<0x13ce53c>(self + 0x104));
        nothing_kept(self + 0x100, 0x9ad410, 0x9ac830);
    }
    if (kept_part<0x13ce638>(self + 0x120)) {
        deleted(kept_part<0x13ce638>(self + 0x120));
        nothing_kept(self + 0x11c, 0x9ad470, 0x9ac8b0);
    }
}
// what a ground's pictures are kept in, all of it
void __fastcall ground_pictures_ended(uint8_t *self) {
    g_repeats_b++;
    const uint32_t BUFFER_END = 0x92ed90, REFERENCE_END = 0x40f730;
    tell(0x92ea60, self);
    field(self, 0x234) = 0;
    for (uint32_t at = 4; at < 0x20; at += 4) {
        void **const buffers = field<void **>(self, at);
        if (buffers) array_ended(*buffers, 0x40, BUFFER_END), gone(buffers);
        field(self, at) = 0;
    }
    if (void *const own = field<void *>(self, 0x20)) tell(BUFFER_END, own), gone(own);
    field(self, 0x20) = 0;
    for (uint32_t at = 0x24; at < 0x40; at += 4) {
        void *&shared = field<void *>(self, at);
        if (!shared) continue;
        if (--field<uint16_t>(shared, 4) == 0) ask(shared, 4);
        shared = nullptr;
    }
    array_gone(field<void *>(self, 0x280)), array_gone(field<void *>(self, 0x238));
    array_ended(field<void *>(self, 0x22c), 0x14, REFERENCE_END);
    for (const uint32_t at : (const uint32_t[]){0x224, 0x21c, 0x20c, 0x1fc, 0x1f0, 0x58}) array_gone(field<void *>(self, at));
    tell(REFERENCE_END, self + 0x40);
}
void deleted_all(uint8_t *self, const uint16_t *places, uint32_t count) {
    for (uint32_t i = 0; i < count; i++) deleted(field<void *>(self, places[i]));
}
template <uint32_t N> void deleted_all(uint8_t *self, const uint16_t (&places)[N]) { deleted_all(self, places, N); }
void __fastcall saves_window_ended(uint8_t *self) {
    g_repeats_b++;
    field(self, 0) = 0xf52408, field(self, 4) = 0xf523f0, field(self, 0xd4) = 0xf523ec, field(self, 0xe8) = 0xf523d8;
    field(self, 0xf0) = 0xf523ac, field(self, 0x154) = 0xf523a8, field(self, 0x158) = 0xf523a0;
    void *const &reader = field<void *>(self, 0x2e0);
    if (reader && field(reader, 4)) tell(0x456aa0, reader);
    static const uint16_t OWN[] = {0x160, 0x164, 0x168, 0x16c, 0x170, 0x174, 0x17c, 0x178, 0x180, 0x184};
    deleted_all(self, OWN);
    if (void *const r = reader) tell(0x4560b0, r), gone(r);
    void *&asked = *(void **)0x12f8434;
    if (asked) ask(asked, 0x4c), asked = nullptr;
    tell(0x6a69d0, self + 0x234), tell(0x6a69d0, self + 0x19c);
    let_go(field<Block>(self, 0x198)), let_go(field<Block>(self, 0x194));
    array_ended(field<void *>(self, 0x18c), 4, 0x4012e0);
    let_go(field<Block>(self, 0x188));
    tell(0xcd2b50, self + 0x158);
    tell(0x643b10, self);
}
void __fastcall ride_window_ended(uint8_t *self) {
    g_repeats_b++;
    field(self, 0) = 0xf86618, field(self, 4) = 0xf86604, field(self, 0xd4) = 0xf865fc;
    if (self[0x134] & 2) {
        uint8_t *view = *(uint8_t **)0x13429a8;
        if (!view) view = singleton<uint8_t *>(0xa63450);
        field(view, 0x48) = 0;
    }
    static const uint16_t OWN[] = {0xe4, 0xec, 0xf4, 0xfc, 0x100, 0x104, 0x108, 0x10c, 0x110, 0x114, 0x118, 0x11c, 0x120, 0x128,
                                   0x12c, 0x130, 0x150, 0x154, 0x138, 0x13c, 0x140, 0x144, 0x148, 0x14c, 0x124, 0x158, 0xe0};
    deleted_all(self, OWN);
    field(self, 0x170) = 0xf284e0;
    tell(0xcd2b50, self + 0xd4);
    tell(0x6b0ea0, self);
}
// all there is of a world's things ended: each is out of its list once it is
void __fastcall world_emptied(uint8_t *self) {
    g_repeats_b++;
    const auto emptied = [self](uint32_t list, auto end) {
        while (true) {
            Node *const first = field<Node *>(self, list);
            if (!first->next) return;
            if (first->value) end(first->value);
        }
    };
    for (uint32_t list = 0x7c; list <= 0x154; list += 0x18) emptied(list, [](void *one) { ask(one, 0, 1u); });
    emptied(0x64, [](void *one) {
        tell(0xc0a750, one);
        tell(0xca1f80, *(uint8_t **)0x13e3318 + 4, one);
    });
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6c4f40[] = {0x6a, 0xff, 0x68, 0xff, 0x0a, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsB::BoostNamed", 0x6c4f40, first_0x6c4f40, (&boost_named), &g_repeats_b);
static const uint8_t first_0xb30280[] = {0x6a, 0xff, 0x68, 0xda, 0x2b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsB::ShelterNamed", 0xb30280, first_0xb30280, (&shelter_named), &g_repeats_b);
static const uint8_t first_0x55a960[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x66, 0xe7, 0xe1, 0x00, 0x50};
REWRITE("RepeatsB::PairPictured", 0x55a960, first_0x55a960, (&pair_pictured), &g_repeats_b);
static const uint8_t first_0xb18660[] = {0x6a, 0xff, 0x68, 0x63, 0x13, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsB::StaffMade", 0xb18660, first_0xb18660, (&staff_made), &g_repeats_b);
static const uint8_t first_0xab51d0[] = {0x6a, 0xff, 0x68, 0x7b, 0x80, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsB::PiecePutIn", 0xab51d0, first_0xab51d0, (&piece_put_in), &g_repeats_b);
static const uint8_t first_0x77e3d0[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x8b, 0x4d, 0x48, 0x33, 0xc0, 0x3b, 0xc8, 0x89};
REWRITE("RepeatsB::RidersTold", 0x77e3d0, first_0x77e3d0, (&riders_told), &g_repeats_b);
static const uint8_t first_0x56b290[] = {0x51, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x5c, 0x84, 0xc0, 0x57, 0x75, 0x3a};
REWRITE("RepeatsB::TrainDoes", 0x56b290, first_0x56b290, (&train_does), &g_repeats_b);
static const uint8_t first_0x5c7450[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x40, 0x57, 0x8d, 0x7e};
REWRITE("RepeatsB::PiecesLed", 0x5c7450, first_0x5c7450, (&pieces_led), &g_repeats_b);
static const uint8_t first_0xbae740[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x8b, 0xf1, 0x8b, 0x4c, 0x24, 0x0c, 0x85, 0xc0, 0x8b};
REWRITE("RepeatsB::UseLeft", 0xbae740, first_0xbae740, (&use_left), &g_repeats_b);
static const uint8_t first_0x84bca0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x5c, 0x84, 0xc0, 0x57, 0xbb, 0x01, 0x00, 0x00};
REWRITE("RepeatsB::ShownAgain", 0x84bca0, first_0x84bca0, (&shown_again), &g_repeats_b);
static const uint8_t first_0xa7e890[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x00, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0xbb};
REWRITE("RepeatsB::PersonWindowFilled", 0xa7e890, first_0xa7e890, (&person_window_filled), &g_repeats_b);
static const uint8_t first_0x9ae960[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x78, 0x1b, 0xe7, 0x00, 0x50};
REWRITE("RepeatsB::ParticlesEnded", 0x9ae960, first_0x9ae960, (&particles_ended), &g_repeats_b);
static const uint8_t first_0x936fc0[] = {0x6a, 0xff, 0x68, 0x06, 0xa8, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsB::GroundPicturesEnded", 0x936fc0, first_0x936fc0, (&ground_pictures_ended), &g_repeats_b);
static const uint8_t first_0x68a3d0[] = {0x6a, 0xff, 0x68, 0xa5, 0xad, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsB::SavesWindowEnded", 0x68a3d0, first_0x68a3d0, (&saves_window_ended), &g_repeats_b);
static const uint8_t first_0x9efbe0[] = {0x6a, 0xff, 0x68, 0x3f, 0x77, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsB::RideWindowEnded", 0x9efbe0, first_0x9efbe0, (&ride_window_ended), &g_repeats_b);
static const uint8_t first_0xc0c9b0[] = {0x56, 0x57, 0x8b, 0xf1, 0x8b, 0x46, 0x7c, 0x83, 0x38, 0x00, 0x74, 0x24, 0x85, 0xc0};
REWRITE("RepeatsB::WorldEmptied", 0xc0c9b0, first_0xc0c9b0, (&world_emptied), &g_repeats_b);
