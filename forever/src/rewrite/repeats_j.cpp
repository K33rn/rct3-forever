// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): what a kind of attraction is
// called, what a prize is in words, the fireworks' files looked for, a track added to another, a track and its cars taken over from
// another, a track let go, a setting of how things are drawn, a choice of what to dig with, a door in a wall, what a group of guests is
// doing, which side of a train goes first, how a guest looks, and a guest's name.
#include "exact_math.h"
#include "game_text.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_j;
using Block = TextBlock *;
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void freed(void *room) { ((void(__cdecl *)(void *))0xbce010)(room); }
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
Block one_of_the_games(uint32_t address) { return wide_or_none(at<const uint16_t *>(address)); }
Block numbered(uint32_t number) {
    Block made;
    ((Block * (__fastcall *)(Block *, uint32_t))0xcd23d0)(&made, number);
    return made;
}
uint8_t *a_piece(void *handle_at) { return kept_part<0x12f5608>(handle_at); }
Exact by_chance() { return ((Exact(__cdecl *)())0x475180)(); }

// ---- what a kind of attraction is called ---------------------------------------------------------------------------------------
Block *__thiscall kind_name(uint8_t *self, Block *to, uint32_t kind) {
    g_repeats_j++;
    static const struct { uint32_t is, name; } KNOWN[] = {{0x2b8, 0x1303834}, {0x310, 0x12fe178}, {0x254, 0x12fb100}, {0x2ac, 0x1302708}, {0x320, 0x12f9554}, {0x328, 0x13034b4}, {0x318, 0x12f8930}, {0x31c, 0x12fa904}, {0x324, 0x12fce00},
        {0x330, 0x12f9ce0}, {0x334, 0x130029c}, {0x344, 0x13015a4}, {0x348, 0x12fac84}, {0x350, 0x130419c}, {0x354, 0x12fbdec}, {0x338, 0x12fadd4}, {0x33c, 0x12fba6c}};
    for (const auto &one : KNOWN)
        if (field(self, one.is) == kind) {
            *to = one_of_the_games(one.name);
            return to;
        }
    // the others by where they are in either of two lists
    const int32_t count = field<int32_t>(self, 0x240);
    int32_t i = 0;
    while (i < count && field<uint32_t *>(self, 0x23c)[i] != kind && field<uint32_t *>(self, 0x248)[i] != kind) i++;
    if (i >= count) *to = wide_text("");
    else if (!i) *to = wide_or_none(GameTextRef("RCTName_short").chars);
    else {
        const Text number(numbered(i - 1));
        Text wide, name;
        tell(0xbd01c0, &name.block, ((const Block *(__fastcall *)(Block *, const char *, const Block *))0x403ce0)(&wide.block, "AOP_Name_", &number.block));
        *to = wide_or_none(GameTextRef(name).chars);
    }
    return to;
}

// ---- what a prize is -----------------------------------------------------------------------------------------------------------
Block *__thiscall prize_text(uint8_t *self, Block *to) {
    g_repeats_j++;
    enum { A_NUMBER, A_SIZE };
    const auto print = [](char *letters, const char *form, auto... a) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(letters, form, a...); };
    char letters[0x100];
    const uint32_t kind = field(self, 0x58);
    if (kind == A_SIZE) {
        print(letters, "%d x %d", field(self, 0x48), field(self, 0x4c));
        *to = wide_text(letters);
    } else if (kind == A_NUMBER) {
        const uint32_t number = field(self, 0x54);
        print(letters, "%d", number);
        Text text(no_wide_text());
        static const uint32_t WORDS[] = {0x12fb7b0, 0x12fe290, 0x12fb218, 0x12ff314, 0x1303444};
        const uint16_t *const words = at<const uint16_t *>(field(self, 0x54) < 5 ? WORDS[field(self, 0x54)] : 0x1304768);
        let_go(text.block);
        text.block = wide_or_none(words);
        {
            const Text with(wide_text(letters)), mark(wide_text("#"));
            ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&text.block, &mark.block, &with.block);
        }
        *to = text.shared();
    } else *to = wide_text("");
    return to;
}

// ---- the fireworks' files ------------------------------------------------------------------------------------------------------
void __thiscall fireworks_found(uint8_t *self, bool again, bool at_once) {
    g_repeats_j++;
    if (field(self, 0x14) && !again) return;
    tell(0x9aa6d0, self);
    const char *const own = singleton<const char *>(0xc03a80);
    const Text games(own ? wide_text(own) : no_wide_text());
    Text users;
    {
        Text company, documents, half, more;
        const Block *const last = ((const Block *(__fastcall *)(Block *))0x458150)(&company.block);
        const Block *const first = ((const Block *(__fastcall *)(Block *))0x458130)(&documents.block);
        joined(*joined(*joined(*first, &half.block, "\\"), &more.block, *last), &users.block, "\\");
    }
    enum : uint32_t { FIREWORKS, LASERS, JETS };
    const auto looked_for = [self](const Text &in, const char *folder, const char *which, uint32_t kind) {   // (the texts are let go there)
        Block const pattern = wide_text(which);
        Block path;
        joined(in.block, &path, folder);
        tell(0x9ad0f0, self, path, pattern, kind);
    };
    looked_for(games, "Fireworks\\", "*.frw", FIREWORKS), looked_for(users, "FireworkEffects\\", "*.frw", FIREWORKS);
    looked_for(games, "Lasers\\", "*.las", LASERS), looked_for(users, "LaserEffects\\", "*.las", LASERS);
    looked_for(games, "WaterJets\\", "*.wjt", JETS), looked_for(users, "WaterJetEffects\\", "*.wjt", JETS);
    if (at_once)
        while (tell<uint8_t>(0x9b0800, self)) {}
}

// ---- a track's copy ------------------------------------------------------------------------------------------------------------
void __thiscall track_copied(uint8_t *self, void *ride, uint8_t *from) {
    g_repeats_j++;
    kept_anew(self + 0x50, 0xf3e11c, ride, 0x5a3a30);
    for (uint8_t *piece = tell<uint8_t *>(0x5d4f10, from); piece;) {
        void *made = memory(0x3a0);
        if (made) made = tell<void *>(0x5c2c30, made, 0u, 0u, 0u);
        tell(0x5c42b0, made, self, piece);
        tell(0x5d89c0, self, made, 0u, 0u);
        if (piece == a_piece(from + 0x8c)) break;   // (the last)
        piece = a_piece(piece + 0x15c);
    }
    if (tell<uint8_t>(0x5d9720, from)) {   // a ring: its ends are next to each other
        const auto first = [self] { return a_piece(self + 0x70); };
        const auto last = [self] { return a_piece(self + 0x8c); };
        uint8_t *const end = last();
        kept_anew<true>(first() + 0x174, 0xf35618, end, 0x4e6410);
        uint8_t *const start = first();
        kept_anew<true>(last() + 0x158, 0xf35618, start, 0x4e6410);
    }
    tell(0x5e1500, self + 0xdc, field(from, 0xe0));
}

// ---- a ride as another ---------------------------------------------------------------------------------------------------------
void __thiscall ride_as_other(uint8_t *self, uint8_t *from) {
    g_repeats_j++;
    const auto text = [=](uint32_t which) { text_shared(field<Block>(self, which), field<Block>(from, which)); };
    const auto words = [=](uint32_t which, uint32_t count = 1) { for (uint32_t i = 0; i < count; i++) field(self, which + i * 4) = field(from, which + i * 4); };
    const auto byte = [=](uint32_t which) { self[which] = from[which]; };
    const auto cars = [](uint8_t *of) { return kept_part<0x12f54e0>(of + 0x364); };
    tell(0x533e20, self, from);
    void *made = memory(0xe0);
    if (made) made = tell<void *>(0x59ca00, made, 0u, 0u, 0u);
    kept_anew(self + 0x360, 0xf3e11c, made, 0x5a3a30);
    void *const others = cars(from);
    tell(0x59e330, cars(self), self, others);
    words(0x398);
    text(0x37c), text(0x380);
    words(0x3b4, 3), words(0x3c0, 3), words(0x3cc), words(0x3d8, 2);
    byte(0x388), words(0x38c), byte(0x390), words(0x394, 5), byte(0x3a8), byte(0x3a9);
    words(0x6c0);
    text(0x6b4), text(0x6b8);
    if (field(from, 0x66c)) tell(0x5bbfd0, self + 0x5d0, from + 0x5d0);
    tell(0x59d710, cars(self), self);
}

// ---- a track let go ------------------------------------------------------------------------------------------------------------
void __fastcall track_gone(uint8_t *self) {
    g_repeats_j++;
    field(self, 0) = 0xf3f928, field(self, 4) = 0xf3f924, field(self, 0x40) = 0xf3f898;
    for (const uint32_t what : (const uint32_t[]){0x5dee90, 0x5df360, 0x5dfb60}) tell(what, self);
    self[0x104] = 1;
    for (uint8_t *piece = tell<uint8_t *>(0x5d4fd0, self); piece;) {
        uint8_t *const next = piece == a_piece(self + 0x8c) ? nullptr : a_piece(piece + 0x15c);
        ask(piece, 0, 1u);
        piece = next;
    }
    const auto its = [self] { return kept_part<0x12f54e0>(self + 0x54); };
    if (its()) tell(0x59de70, its(), self);
    const auto room_gone = [self](uint32_t which) {
        void *&room = field<void *>(self, which);
        if (!room) return;
        freed(room);
        room = nullptr;
    };
    const auto things_gone = [self](uint32_t which, uint32_t size, uint32_t gone) {   // (how many there are is before them)
        uint32_t *&things = field<uint32_t *>(self, which);
        if (!things) return;
        uint32_t *const room = things - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(things, size, *room, gone);
        freed(room);
        things = nullptr;
    };
    for (uint32_t which = 0x154; which >= 0x124; which -= 8) room_gone(which);
    things_gone(0x110, 0x30, 0x5d40f0);
    things_gone(0xfc, 0x1c, 0x510700), things_gone(0xf4, 0x1c, 0x510700), things_gone(0xec, 0x1c, 0x510700);
    room_gone(0xe4);
    things_gone(0xdc, 0x1c, 0x5d78a0);
    for (const uint32_t reference : (const uint32_t[]){0xc0, 0xa4, 0x88, 0x6c, 0x50}) tell(0x40f730, self + reference);
    field(self, 0x40) = 0xf31e20;
    tell(0x800940, self);
}

// ---- how things are drawn ------------------------------------------------------------------------------------------------------
// one of a material's settings given to the device, or kept for the shaders
void __thiscall setting_given(uint8_t *self, uint32_t which, const uint32_t *value) {
    g_repeats_j++;
    if (!value) return;
    const auto shaders = [self](uint32_t place) -> uint32_t & { return field(field<void *>(self, 0xa70), place); };
    const auto shaders_byte = [self](uint32_t place) -> uint8_t & { return field<uint8_t *>(self, 0xa70)[place]; };
    const auto device = [self](uint32_t state, uint32_t is) {
        void *const it = field<void *>(self, 0x24c);
        ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t))field(*(void **)it, 0xe4))(it, state, is);
    };
    const auto colour = [&](uint32_t place) {
        float parts[4];
        const uint32_t *const made = tell<const uint32_t *>(0x435a40, (float *)parts, *value);
        for (uint32_t i = 0; i < 4; i++) shaders(place + i * 4) = made[i];
    };
    switch (which) {
    case 0: return device(0x1b, *value);
    case 1: return device(0x19, *value);
    case 2: return device(0x18, *value);
    case 3: return device(0xf, *value);
    case 4: return colour(0x28);
    case 5: shaders(0x6c) = *value; return;
    case 6: device(0x16, *value), shaders(0x68) = *value; return;
    case 7: return colour(0x18);
    case 8: return device(0x14, *value);
    case 9: return colour(0x48);
    case 10: shaders_byte(0x5f) = *value != 0; return;
    case 12: device(0x89, *value), shaders_byte(0x60) = 1; return;
    case 13:
        if (*value) shaders_byte(0x5c) = 0;
        return;
    case 14: return colour(0x38);
    case 15: device(0x1d, *value), shaders_byte(0x5d) = *value != 0; return;
    case 16:
        if (*value != ~0u) shaders_byte(0x5c) = 0;
        return;
    case 17: shaders(0x58) = *value; return;
    case 20: return device(0x13, *value);
    case 21: return device(0x3c, *value);
    case 22: return device(0x93, *value != 0);
    case 23: return device(0x91, *value != 0);
    case 24: return device(0x94, *value != 0);
    case 25: return device(0x92, *value ? 2 : 0);
    case 26: return device(7, *value);
    case 27: return device(0x17, *value);
    case 28: shaders(0x70) = *value; return;
    default: return;
    }
}

// ---- a tool for the ground -----------------------------------------------------------------------------------------------------
void *__fastcall tool_made(uint8_t *self) {
    g_repeats_j++;
    const auto chosen = [self] { return kept_part<0x13ce90c>(self + 0x9c); };
    const auto is = [=] { return field(chosen(), 0x7c); };
    if (is() == 4 || is() == 5) {
        void *const made = memory(0x70);
        return made ? tell<void *>(0xb606e0, made, 0u, 0u, 0u, 0u, 0u) : nullptr;
    }
    void *made = memory(0x78);
    if (made) made = tell<void *>(0xb60b60, made, 0u, 0u, 0u);
    field<uint8_t>(made, 0x51) = 0;
    const auto shows = [made](uint32_t a, uint32_t b, uint32_t c) { field(made, 0x64) = a, field(made, 0x68) = b, field(made, 0x6c) = c; };
    if (!chosen()) shows(4, 4, 4);
    else switch (is()) {
        case 1: shows(8, 9, 10); break;
        case 2: shows(11, 12, 13); break;
        case 3: shows(14, 15, 16); break;
        default: break;
        }
    return made;
}

// ---- a door in a wall ----------------------------------------------------------------------------------------------------------
void __fastcall door_placed(uint8_t *self) {
    g_repeats_j++;
    const auto place = [self] { return kept_part<0x130bbec>(self + 0x1b0); };
    const auto door = [self] { return kept_part<0x13ce3bc>(self + 0x1cc); };
    if (!place()) return;
    const auto sounds = [] { return at<void *>(0x12f4e4c); };
    const auto walls = [] { return singleton(0x47dbd0); };
    int32_t &sound = field<int32_t>(self, 0x1f4);
    if (sound >= 0) {
        tell(0x4cde30, sounds(), sound);
        sound = -1;
    }
    void *const seen = place() + 0x40;
    const uint32_t height = field(place(), 0x6c), z = field(place(), 0x68), x = field(place(), 0x64);
    void *const player = sounds();
    const uint32_t way = ask(seen, 0x24);
    sound = tell<int32_t>(0x4d0cb0, player, 8u, x, z, height, way, self);
    struct Shape { uint32_t v[6]; } shape;
    tell(0x843900, (Shape *)&shape);
    ask(place() + 0x40, 0x1c, (Shape *)&shape);
    uint32_t x1 = field(place(), 0x64), z1 = field(place(), 0x68), x2 = x1, z2 = z1, side = 0;   // the tiles on its two sides
    switch (ask(place() + 0x40, 0x24)) {
    case 0: x1++, x2--, side = 4; break;
    case 1: z1--, z2++, side = 8; break;
    case 2: x1--, x2++, side = 1; break;
    case 3: z1++, z2--, side = 2; break;
    default: break;
    }
    uint32_t &hole = field(self, 0x1f8);
    tell(0x734360, walls(), hole);
    const uint32_t looks = (uint32_t)(uintptr_t)kept_part<0x130b5c8>(place() + 0x98);
    Shape given;
    tell(0x8439b0, (Shape *)&given, (const Shape *)&shape);
    hole = tell(0x735d20, walls(), given, x1, z1, looks, ~0u, 0u);
    tell(0x7359a0, walls(), hole, x1, z1);
    tell(0x7359a0, walls(), hole, x2, z2);
    uint8_t *const reference = self + 0x1c8;
    if (door() && (field(door(), 0x128) != x2 || field(door(), 0x12c) != z2)) {   // (of another place)
        forget(reference);
        refer(reference, singleton<uint8_t *>(0x805750));
    }
    if (!door()) {
        void *const found = tell<void *>(0xa9f110, at<void *>(0x13cdfe4), x2, z2, shape.v[4]);
        uint32_t made[7];
        tell(0xa7ca50, (uint32_t *)made, found);
        tell(0x7cbf50, reference, (uint32_t *)made);
        tell(0x40f730, (uint32_t *)made);
    }
    if (door()) tell(0xab5b70, door(), side, self);
}

// ---- what a group is doing -----------------------------------------------------------------------------------------------------
struct StateText {   // one of the game's texts, looked at first
    GameTextRef ref;
    explicit StateText(const char *name) : ref(name) {
        const void *looked_at = &ref;
        tell(0x49b9f0, (const void **)&looked_at);
    }
};
Block *__thiscall group_doing(uint8_t *self, Block *to) {
    g_repeats_j++;
    const auto says = [to](const char *name) {
        const StateText text(name);
        *to = wide_or_none(text.ref.chars);
        return to;
    };
    switch (field(self, 0xe4)) {
    case 0: break;
    case 2: return says("GuestGroup_State_LovedUp");
    case 3: return says("GuestGroup_State_Wobbly");
    case 4: return says("GuestGroup_State_Photo");
    case 5: return says("GuestGroup_State_PlayFight");
    default: return says("GuestGroup_State_SplitUp");
    }
    const Holders all = members(self);
    uint8_t *const first = all.size() ? (uint8_t *)find_interface(field<uint8_t *>(self, 0x50), (const int32_t *)(uintptr_t)MEMBER) : nullptr;
    const uint32_t doing = state(first), how = step(first);
    int32_t i = 0;
    for (; i < all.size(); i++) {
        uint8_t *const one = part_of(all[i], MEMBER);
        if (state(one) != doing || step(one) != how) break;
    }
    if (i != all.size()) return says("GuestGroup_State_SplitUp");
    enum { ON_RIDE = 8, WALKING = 0x10, TO_SOMEWHERE = 2, TO_ATTRACTION = 0xb, HOME = 0xe, NOWHERE = 0x10 };
    Text name(no_wide_text());
    const Text none(no_wide_text());
    if (doing == ON_RIDE) return says("GuestGroup_State_OnRide");
    if (doing != WALKING) {
        *to = wide_text("");
        return to;
    }
    if (how == TO_SOMEWHERE) switch (field(self, 0x7c)) {
        case TO_ATTRACTION: {
            void *const attraction = tell<void *>(0x483f00, field<void *>(field<void *>(self, 0x9c), 0xc));
            if (!attraction) return says("GuestGroup_State_HeadingForAttraction");
            text_shared(name.block, *tell<Block *>(0x4c0850, attraction));
            const Text space(wide_text(" "));
            Text start;
            joined(*((const Block *(__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&start.block, at<const uint16_t *>(0x12f95fc), &space.block), to, name.block);
            return to;
        }
        case HOME: *to = one_of_the_games(0x1302eb0); return to;
        case NOWHERE:
        default: break;
        }
    tell(0x7816f0, self, to);
    return to;
}

// ---- a train's ends ------------------------------------------------------------------------------------------------------------
uint32_t __thiscall train_faced(uint8_t *self, uint32_t backwards, uint32_t how) {
    g_repeats_j++;
    const auto cars = [self] { return kept_part<0x12f54e0>(self + 0x54); };
    uint8_t *const kind = field<uint8_t *>(tell<void *>(0x59acc0, cars()), 0x6f4);
    const auto place = [&](uint32_t of_one, uint32_t of_two) {   // (two abreast, when its kind has them)
        const auto abreast = [=] { return tell<uint8_t *>(0xbb3e70, tell<void *>(0xbb4280, kind))[1]; };
        return field(kind, cars()[0xb4] && abreast() >= 2 ? of_two : of_one);
    };
    const bool is_back = (uint8_t)backwards;
    const uint32_t second = is_back ? place(0xdc, 0x13c) : place(0xd4, 0x134);
    const uint32_t first = is_back ? place(0xe0, 0x140) : place(0xd8, 0x138);
    return tell(0x5e9d60, self, backwards, first, second, how, 0u);
}

// ---- how a guest looks ---------------------------------------------------------------------------------------------------------
void __thiscall looks_chosen(uint8_t *self, uint32_t, uint32_t kind) {
    g_repeats_j++;
    uint32_t &looks = field(self, 0x378);
    const auto made = [&](uint32_t what, uint32_t is) { looks = (looks & ~what) | is; };
    const auto one_in_three = [&](uint32_t bits_a, uint32_t a, uint32_t bits_b, uint32_t b, uint32_t bits_c, uint32_t c) {
        const Exact chance = by_chance();
        if (chance < 0.2f) made(bits_a, a);
        else if (chance < 0.6f) made(bits_b, b);
        else made(bits_c, c);
    };
    switch (kind) {
    case 0:
    case 1: made(0x13977, 0x2c688); break;
    case 2:
        one_in_three(0x9f, 0x160, 0xbb, 0x144, 0xfa, 0x105);
        made(0x25c00, 0x1a200);
        break;
    case 3: {
        const Exact chance = by_chance();
        if (chance < 0.25f) made(0x4ee, 0xb11);
        else if (chance < 0.5f) made(0x4f5, 0xb0a);
        else if (chance < 0.75f) made(0x573, 0xa8c);
        else made(0xb9a, 0x465);
        made(0x27000, 0x18000);
        break;
    }
    case 4:
        one_in_three(0xef, 0x110, 0xfd, 0x102, 0x17b, 0x84);
        made(0x14c00, 0x2b200);
        break;
    case 5:
    case 6: made(0x1e53d, 0x21ac2); break;
    default: break;
    }
}

// ---- a guest's name ------------------------------------------------------------------------------------------------------------
void __fastcall guest_named(uint8_t *self) {
    g_repeats_j++;
    const bool other = self[0x121] == 1;
    const int32_t count = at<int32_t>(other ? 0x1106d2c : 0x1106d28);
    const uint16_t *const *const names = at<const uint16_t **>(other ? 0x1106d34 : 0x1106d20);
    const auto any_of = [](int32_t how_many) {
        const float chosen = kept(by_chance() * how_many);
        return whole(kept(below(chosen)));
    };
    const int32_t family = any_of(at<int32_t>(0x1106d24));
    const Text second(wide_or_none(at<const uint16_t *const *>(0x1106d38)[family])), second_goes(wide_text("%NAME2%"));
    const Text first(wide_or_none(names[any_of(count)])), first_goes(wide_text("%NAME1%"));
    const Text form(one_of_the_games(0x13054f8));
    Text half, name;
    const auto with = [](Block *to, const Block *from, const Block *what, const Block *is) {
        return ((const Block *(__fastcall *)(Block *, const Block *, const Block *, const Block *))0xcd25c0)(to, from, what, is);
    };
    const Block *const made = with(&name.block, with(&half.block, &form.block, &first_goes.block, &first.block), &second_goes.block, &second.block);
    text_shared(field<Block>(self, 0x1b0), *made);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa4a750[] = {0x6a, 0xff, 0x68, 0xe4, 0xfb, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsJ::KindName", 0xa4a750, first_0xa4a750, (&kind_name), &g_repeats_j);
static const uint8_t first_0x63eed0[] = {0x6a, 0xff, 0x68, 0x5d, 0x17, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsJ::PrizeText", 0x63eed0, first_0x63eed0, (&prize_text), &g_repeats_j);
static const uint8_t first_0x9b0890[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x6d, 0x1d, 0xe7, 0x00, 0x50};
REWRITE("RepeatsJ::FireworksFound", 0x9b0890, first_0x9b0890, (&fireworks_found), &g_repeats_j);
static const uint8_t first_0x5e2550[] = {0x6a, 0xff, 0x68, 0x93, 0x60, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsJ::TrackCopied", 0x5e2550, first_0x5e2550, (&track_copied), &g_repeats_j);
static const uint8_t first_0x5ab390[] = {0x6a, 0xff, 0x68, 0x43, 0x31, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsJ::RideAsOther", 0x5ab390, first_0x5ab390, (&ride_as_other), &g_repeats_j);
static const uint8_t first_0x5e2130[] = {0x6a, 0xff, 0x68, 0x5e, 0x60, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsJ::TrackGone", 0x5e2130, first_0x5e2130, (&track_gone), &g_repeats_j);
static const uint8_t first_0xc70230[] = {0x83, 0xec, 0x40, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x50, 0x85, 0xff, 0x8b, 0xf1, 0x0f};
REWRITE("RepeatsJ::SettingGiven", 0xc70230, first_0xc70230, (&setting_given), &g_repeats_j);
static const uint8_t first_0xb2fc40[] = {0x6a, 0xff, 0x68, 0x36, 0x2b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsJ::ToolMade", 0xb2fc40, first_0xb2fc40, (&tool_made), &g_repeats_j);
static const uint8_t first_0xa7de70[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xc8, 0x3c, 0xe8, 0x00, 0x50};
REWRITE("RepeatsJ::DoorPlaced", 0xa7de70, first_0xa7de70, (&door_placed), &g_repeats_j);
static const uint8_t first_0x7824c0[] = {0x6a, 0xff, 0x68, 0xb8, 0x20, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsJ::GroupDoing", 0x7824c0, first_0x7824c0, (&group_doing), &g_repeats_j);
static const uint8_t first_0x5ea560[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x68, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b};
REWRITE("RepeatsJ::TrainFaced", 0x5ea560, first_0x5ea560, (&train_faced), &g_repeats_j);
static const uint8_t first_0x7c3610[] = {0x8b, 0x44, 0x24, 0x08, 0x83, 0xf8, 0x06, 0x56, 0x8b, 0xf1, 0x0f, 0x87, 0x09, 0x02};
REWRITE("RepeatsJ::LooksChosen", 0x7c3610, first_0x7c3610, (&looks_chosen), &g_repeats_j);
static const uint8_t first_0x75a800[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xaf, 0x03, 0xe5, 0x00, 0x50};
REWRITE("RepeatsJ::GuestNamed", 0x75a800, first_0x75a800, (&guest_named), &g_repeats_j);
