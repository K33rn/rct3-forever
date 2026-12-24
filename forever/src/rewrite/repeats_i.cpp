// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): what a thing in a scene is
// worth looking at by, a saved list read, a train come to its piece, what is no guest's or shop's thing left out of a park, a car
// between its neighbours, the nearest of a train's ends, what a trouble is said to be about, names typed that do something, the ways a
// guest's state may change, a message for whoever writes the game's files, and one of three kinds of thing taken on.
#include "exact_math.h"
#include "game_text.h"
#include "growing_text.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_i;
using Block = TextBlock *;
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void ended(void *thing) { if (thing) ask(thing, 0, 1u); }
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }

// letters added at a text's end, one at a time from bytes
void add_bytes(GrowingWide &to, const char *from) {
    uint32_t count = 0;
    while (from[count]) count++;
    tell(0xbcffe0, &to.block, to.length() + count + 1);
    uint16_t *const end = to.block->wide + to.length();
    for (uint32_t i = 0; i <= count; i++) end[i] = (uint8_t)from[i];
    to.block->length += count;
}
// a text in bytes, kept behind its own letters
const char *as_bytes(Block &text) {
    if (text->room <= text->length || text->wide[text->length]) {
        tell(0xbcffe0, &text, text->length);
        text->wide[text->length] = 0;
    }
    tell(0xbcffe0, &text, (text->length + 1) * 3);
    char *const to = (char *)(text->wide + text->length + 1);
    uint32_t i = 0;
    for (; i < text->length && text->wide[i]; i++) to[i] = (char)text->wide[i];
    to[i] = 0;
    return to;
}

// ---- a sound for what is there -------------------------------------------------------------------------------------------------
uint32_t __fastcall sound_there(uint8_t *self) {
    g_repeats_i++;
    const auto place = [self] { return kept_part<0x130bbec>(self + 4); };
    if (!place()) return 0;
    const auto shape = [=] { return kept_part<0x130b5c8>(place() + 0x98); };
    if (!shape()) return 0;
    if (part_of(self + 0x54, 0x1306444)) {
        uint8_t *const all = (uint8_t *)tell<void *>(0x557b70, self);
        if (field<Node *>(all, 0x44)->next) {   // the last of them
            Node *const end = field<Node *>(all, 0x54), *const last = end->prev ? end : nullptr;
            if (uint8_t *const its = (uint8_t *)last->value) return its[0xd0] > 4 ? 0 : field(its, 0x64 + its[0xd0] * 4);
        }
    }
    uint8_t how = 0;
    switch (field(shape(), 0xac)) {
    case 0: how = 1; break;
    case 1: how = 2; break;
    case 3: how = 3; break;
    default: break;
    }
    const uint32_t d = field(shape(), 0xa8), b = field(shape(), 0xa4), a = field(shape(), 0xa0);
    return tell(0x71c730, singleton(0x40a010), a, b, (uint32_t)how, d);
}

// ---- a saved list --------------------------------------------------------------------------------------------------------------
struct Saved {   // what is read from: a part of it at a time
    uint32_t unknown;
    int32_t at, first, end;
    uint32_t more;
    uint8_t held[1];
    void read(void *to, uint32_t size) {
        if (at >= first && at + (int32_t)size <= end) {
            const uint8_t *const from = held + (at - first);
            if (size == 4) *(uint32_t *)to = *(const uint32_t *)from;
            else *(uint8_t *)to = *from;
            at += size;
        } else tell(0x809210, this, to, size);
    }
    template <class T> T next() {
        T value = 0;
        read(&value, sizeof value);
        return value;
    }
};
static_assert(__builtin_offsetof(Saved, held) == 0x14, "as the game has it");
void __thiscall list_read(uint8_t *self, uint8_t *thing, Saved *from, uint32_t) {
    g_repeats_i++;
    uint8_t *const list = field<uint8_t *>(thing, field(field<void *>(self, 4), 0x28));
    const uint32_t size = from->next<uint32_t>(), version = from->next<uint32_t>();
    if (version > 1) {   // (not known: gone past)
        from->at += size - 4;
        return;
    }
    const int32_t count = from->next<int32_t>();
    tell(0xb0e0f0, list, count);
    for (int32_t i = 0; i < count; i++) {
        uint8_t *const one = field<uint8_t *>(list, 4) + i * 0x70;
        for (uint32_t k = 0; k < 8; k++) from->read(one + k * 4, 4);
        if (version) from->read(one + 0x20, 1);
        else one[0x20] = 0xff;
    }
}

// ---- a train come to its piece -------------------------------------------------------------------------------------------------
void __thiscall train_arrived(uint8_t *self, uint32_t) {
    g_repeats_i++;
    enum { ARRIVING = 0xd };
    if (field(self, 0x60) != ARRIVING) return;
    uint8_t *const reference = self + 0x80;
    const auto piece = [=] { return kept_part<0x12f5608>(reference + 4); };
    const auto about = [=] { return ask<void *>(piece() + 0x40, 0x94); };
    if (!(field(about(), 0x18) & 0x100) || field<float>(self, 0x70) < 0) return;
    const uint32_t kind = field(about(), 0x10);
    if (kind >= 0x5d && kind <= 0x5f) {
        const float along = kept((Exact)field<float>(self, 0x68) - field<float>(piece(), 0x1c0));
        if (!tell<uint8_t>(0x5bf000, piece(), along, field(self, 0x70))) return;
    }
    const auto on_it = [=] { return tell<void *>(0x5c1530, piece()); };
    if (on_it()) {
        if (on_it() == self) return;   // (it is there already)
    } else if (field(piece(), 0x21c) == 2) {   // taken: its place among the track's looked up
        tell(0x5c6560, piece(), self);
        ask(self, 0x34, 0x13u);
        tell(0x4e6410, self + 0x100, reference);
        const auto track = [self] { return kept_part<0x12f5638>(self + 0xdc); };
        for (int32_t i = 0; i < field<int32_t>(track(), 0x148); i++) {
            const uint32_t which = field(field<uint8_t *>(track(), 0x144) + i * 0x20, 0x18);
            uint32_t its[9];
            tell(0x560460, (uint32_t *)its, field<uint8_t *>(track(), 0x154) + which * 0x24, 1u);
            if ((uint8_t *)(uintptr_t)its[5] == piece()) {
                field(self, 0x228) = which;
                return;
            }
        }
        return;
    }
    for (int32_t i = 0; i < field<int32_t>(self, 0xc4); i++) tell(0x525a50, kept_part<0x12f50d4>(field<uint8_t *>(self, 0xc0) + i * 0x1c + 4), 6u);
}

// ---- a park without its people -------------------------------------------------------------------------------------------------
void __fastcall people_left_out(uint8_t *const *things, int32_t count) {
    g_repeats_i++;
    static const char *const LEFT_OUT[] = {"QueueLine", "PathTile", "PathGround", "PathFlying", "PathQueue", "PathGroundVisual", "PathTypeDatabaseEntry", "QueueTypeDatabaseEntry", "QueueTypeGroundSurface", "GuestGroup",
        "Guest", "VIP", "ParkInspector", "Entertainer", "Handyman", "Mechanic", "SecurityGuard", "Vendor", "PPGDatabaseEntry", "AvatarDatabaseEntry", "SplinePathPersonInfo", "AnimatedRideInstance", "StallInstance",
        "SpecialAttractionInstance", "CarriedItemInstance", "ShopItemInstance", "ShopExtraInstance", "CIDDatabaseEntry", "CEDDatabaseEntry", "Litter"};
    enum { KINDS = sizeof LEFT_OUT / sizeof *LEFT_OUT };
    struct Kind { const char *name; uint32_t sum, own; } kinds[KINDS];
    for (uint32_t i = 0; i < KINDS; i++) tell(0xbec4b0, (Kind *)&kinds[i], LEFT_OUT[i], 0u);
    for (int32_t i = 1; i < count; i++) {
        void *const thing = field<void *>(field<void *>(*things + i * 0x14, 4), 0xc);
        if (!thing) continue;
        const Kind *const its = (const Kind *)(ask<uint8_t *>(thing, 4) + 8);
        for (const Kind &kind : kinds)
            if (its->sum == kind.sum && ((int(__cdecl *)(const char *, const char *))0xde22df)(its->name, kind.name) == 0) {
                ask(thing, 0, 1u);
                break;
            }
    }
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)((Kind *)kinds, sizeof(Kind), KINDS, 0xbec5e0);
}

// ---- cars between others -------------------------------------------------------------------------------------------------------
struct Row { float v[3], last; };
// what joins a train's cars turned to where they are; how many of its cars lean one way and the other counted
void __thiscall joints_placed(uint8_t *self, uint32_t, uint32_t *counts) {
    g_repeats_i++;
    enum { A_JOINT = 5 };
    const auto car = [self](int32_t i) { return kept_part<0x12f50d4>(field<uint8_t *>(self, 0xc0) + i * 0x1c + 4); };
    const auto body = [](uint8_t *of) -> const float * { return of[0x250] ? (const float *)(of + 0x1c0) : nullptr; };
    const auto placed = [](Row (&to)[4], const float *turned, const float *where) {
        for (uint32_t i = 0; i < 3; i++) to[i] = {{turned[i * 4], turned[i * 4 + 1], turned[i * 4 + 2]}, 0};
        to[3] = {{where[0], where[1], where[2]}, 1};
    };
    const auto end_of = [](uint8_t *of, uint32_t hooked_at, uint32_t hook, uint32_t middle, Row &to) {   // where the next is joined to it
        float room[16];
        const float *const its = tell<const float *>(field<int32_t>(of, hooked_at) >= 0 ? hook : middle, of, (float *)room);
        for (uint32_t i = 0; i < 3; i++) to.v[i] = its[12 + i];
    };
    for (int32_t i = 0; i < field<int32_t>(self, 0xc4); i++) {
        if (field(car(i), 0x164) == A_JOINT && i > 0 && i < field<int32_t>(self, 0xc4) - 1) {
            const float *const before = body(car(i - 1)), *const after = body(car(i + 1));
            if (!before || !after) continue;
            Row from, to, first[4], second[4];
            end_of(car(i - 1), 0x71c, 0x50b370, 0x50b330, from);
            end_of(car(i + 1), 0x718, 0x50b350, 0x50b310, to);
            placed(second, after, to.v);
            placed(first, before, from.v);
            tell(0x50e210, car(i), (Row *)first, (Row *)second);
        }
        const float *const its = body(car(i));
        if (!its) continue;
        if (its[9] > 0.05f) counts[6]++;
        else if (its[9] < -0.05f) counts[7]++;
    }
}

// ---- the nearest end -----------------------------------------------------------------------------------------------------------
// how far along its track the piece nearest to a place is (this one, or one next to it), and how far that is from there
float __thiscall nearest_end(uint8_t *self, float place, float *how_far) {
    g_repeats_i++;
    const auto next = [self] { return kept_part<0x12f5608>(self + 0x15c); };
    const auto before = [self] { return kept_part<0x12f5608>(self + 0x178); };
    const auto track = [self] { return kept_part<0x12f5638>(self + 0x140); };
    const auto start = [](uint8_t *of) { return tell<Exact>(0x5c14d0, of); };
    const auto about = [](uint8_t *of) { return ask<void *>(of + 0x40, 0x94); };
    const auto length = [=](uint8_t *of) { return tell<Exact>(0xbc78f0, about(of)); };
    const auto between = [=](float a, float b) { return tell<Exact>(0x5dbba0, track(), a, b); };
    float found = -1.0f, distance = 1000000.0f;
    uint8_t *who = nullptr;
    const auto it_is = [&](uint8_t *one, float its_start, float its_distance) { found = its_start, distance = its_distance, who = one; };
    const Exact own = start(self);
    if (own >= 0) it_is(self, kept(own), kept(__builtin_fabsl((Exact)place - own)));
    else if (next()) {   // (one that this one's end is over)
        const Exact exactly = start(next());
        const float its = kept(exactly);
        if (exactly >= 0) {
            const Exact over = length(self) + field<float>(self, 0x1c0) - its;
            const float rounded = kept(over);
            if (over > 0 && tell<Exact>(0x5c1890, self) > rounded) {
                const Exact apart = between(place, its);
                if (apart < 1000000.0f) {
                    const float distance_now = kept(apart);
                    it_is(next(), its, distance_now);
                }
            }
        }
    }
    const auto tried = [&](auto one, bool after) {
        if (!one()) return;
        const Exact exactly = start(one());
        const float its = kept(exactly);
        if (!(exactly >= 0)) return;
        const Exact apart = after ? between(place, its) : between(its, place);
        if (!(apart < distance)) return;
        const float distance_now = kept(apart);
        it_is(one(), its, distance_now);
    };
    tried(next, true);
    tried(before, false);
    enum { A_LIFT = 0x4c };
    if (who && field(about(who), 0x10) == A_LIFT && length(who) * at<float>(0x10ee9e0) + field<float>(who, 0x1c0) <= place && length(who) + field<float>(who, 0x1c0) > place) {   // (past its middle: its other end)
        distance = kept((Exact)distance - length(who));
        found = kept(length(who) + found);
        tell(0x5dbcd0, track(), (float *)&found);
    }
    if (how_far) *how_far = distance;
    return found;
}

// ---- a trouble -----------------------------------------------------------------------------------------------------------------
Block *__thiscall trouble_text(uint8_t *self, Block *to) {
    g_repeats_i++;
    enum { AN_ITEM, A_STALL, BOTH };
    GrowingWide text;
    ((void(__fastcall *)(Block *))0x6df940)(&text.block);
    add_bytes(text, ": ");
    {
        Text number;
        const Block *const its = ((const Block *(__fastcall *)(Block *, uint32_t))0xcd23d0)(&number.block, field(self, 0x70));
        text.add((*its)->wide, (*its)->length);
    }
    add_bytes(text, " (");
    // a thing's name: as it is now, or as it was when it was made
    const auto name_of = [self](uint32_t which, uint32_t id, uint32_t old_name, const char *unknown, const auto &use) {
        Text name(wide_text(unknown));
        if (uint8_t *const thing = part_of(self + which, id)) {
            {
                Text now;
                text_shared(name.block, *ask<Block *>(thing + 0x40, 8, &now.block));
            }
            const auto is_missing = [&] {
                const Text missing(wide_text("<missing data>"));
                return tell(0xbce970, &name.block, &missing.block) == 0;
            };
            if (is_missing()) text_shared(name.block, field<Block>(thing, old_name));
        }
        use(name);
    };
    const uint32_t about = field(self, 0x78);
    const bool has_item = about == AN_ITEM || about == BOTH;
    if (has_item) name_of(0x80, 0x13427a0, 0xb4, "Unknown item", [&](const Text &name) { text.add(name); });
    if (field(self, 0x78) == A_STALL || field(self, 0x78) == BOTH)
        name_of(0x94, 0x12f4b34, 0xb8, "Unknown stall", [&](const Text &name) {
            if (has_item) add_bytes(text, ", ");
            text.add(name);
        });
    add_bytes(text, ")");
    *to = text.shared();
    return to;
}

// ---- names typed ---------------------------------------------------------------------------------------------------------------
void __thiscall name_typed(uint8_t *self, uint32_t) {
    g_repeats_i++;
    Block &name = field<Block>(self, 0x28);
    void *const guest = field<void *>(self, 0x30);
    const auto is = [&](const char *other) {
        uint8_t how = 0;
        return tell(0xcd5370, &how, &name, other) == 0;
    };
    const auto shows = [&](bool sounds, bool challenges) {   // (and the guest stays who they were)
        at<uint8_t>(0x12f0164) = sounds, at<uint8_t>(0x1305e1c) = challenges;
        Text old;
        text_shared(name, *tell<Block *>(0x7c8700, guest, &old.block));
    };
    const auto heard = [](uint32_t a, uint32_t b) { tell(0x4ceed0, at<void *>(0x12f4e4c), a, b); };
    const auto birds = [](uint32_t how_many, uint32_t since, float number) {
        void *const all = at<void *>(0x13422c0);
        field<float>(all, how_many) = number;
        field(all, since) = 0;
    };
    if (is("Sound Aficionado")) return shows(true, false);
    if (is("Challenge Man")) return shows(false, true);
    if (is("No debug please")) return shows(false, false);
    if (is("I want to be alone")) {
        void *const group = tell<void *>(0x4712b0, guest);
        const uint32_t its = group ? tell(0x758b10, group) : 0;
        if (!at(0x1306cd0))
            if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);   // (it is kept there by its maker)
        tell(0x7b5100, at<void *>(0x1306cd0), its, 1u);
        return;
    }
    if (is("Mono Man")) return heard(1, 0);
    if (is("Stereo Dude")) return heard(0, 1);
    if (is("Three Ears")) return heard(0, 0);
    if (is("When Seagulls Attack")) return birds(0x60, 0x38, 15);
    if (is("When Seagulls Attack To The Max")) return birds(0x60, 0x38, 60);
    if (is("When Ducks Attack")) return birds(0x64, 0x34, 15);
    if (is("When Ducks Attack To The Max")) return birds(0x64, 0x34, 60);
    ++name->holders;
    tell(0x7cd6e0, guest, name);
}

// ---- which goes with which -----------------------------------------------------------------------------------------------------
void *__thiscall ways_made(uint8_t *self, uint8_t *known) {
    g_repeats_i++;
    enum : uint32_t { KNOWN = 0x1106c50, ONLY = 0x1106c48, KINDS = 0x19, OTHERS = KINDS + 1 };
    field(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + 4, at(0x10ec9e8));
    field(self, 0) = 0xf28b44, field(self, 4) = 0xf28b3c;
    for (const uint32_t list : (const uint32_t[]){0xc, 0x24, 0x3c, 0x54}) {   // empty: its two ends
        Node *const ends = (Node *)(self + list);
        ends[0] = {ends + 1, nullptr, nullptr};
        ends[1] = {nullptr, ends, nullptr};
    }
    field(self, 0x70) = 0, field(self, 0x74) = KINDS - 1, field(self, 0x78) = 0, field(self, 0x7c) = 1;
    self[0x80] = 1;
    field(self, 0x84) = 0;
    self[0x88] = 0, self[0x89] = 0;
    field(self, 0x8c) = 0;
    const bool is_first = !known;
    if (is_first) known = at<uint8_t *>(KNOWN);
    if (!known[4]) {
        uint32_t name[5];
        void *const its = tell<void *>(0xbeca40, (uint32_t *)name, 0x1400128u, 4u);
        tell(0xbecc10, known, its);
        tell(0xbec5e0, (uint32_t *)name);
    }
    if (is_first) at<uint8_t *>(KNOWN)[4] = 1;
    at<void *>(ONLY) = self;
    uint32_t *const goes_with = ((uint32_t * (__cdecl *)(uint32_t))0xbcdfd0)(KINDS * 4);
    field<uint32_t *>(self, 0x84) = goes_with;
    for (uint32_t i = 0; i < KINDS; i++) goes_with[i] = 0;
    // a kind, then the others that go with it; from OTHERS on
    static const uint8_t WAYS[] = {
        1, 0x34, 0x2e,
        2, 0x34,
        7, 0x21, 0x1a, 0x1c, 0x1d, 0x1e, 0x1f, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x31, 0x33, 0x28, 0x29, 0x2a, 0x20, 0x34, 0x35,
        4, 0x1a, 0x1b, 0x1c,
        3, 0x2e, 0x34,
        6, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x22, 0x34, 0x35, 0x2d,
        5, 0x1a, 0x1b, 0x34,
        9, 0x1a, 0x1c, 0x1d, 0x1e, 0x1f, 0x22, 0x34, 0x35, 0x2d, 0x36,
        10, 0x1a, 0x1c, 0x1d, 0x1e, 0x1f, 0x22, 0x34, 0x35, 0x2d, 0x36,
        0x13, 0x1a, 0x1b, 0x2b, 0x2e,
        0x14, 0x23, 0x24, 0x25, 0x26, 0x27, 0x2b, 0x30, 0x32,
        0x15, 0x23, 0x24, 0x25, 0x26, 0x27, 0x2b, 0x2f, 0x32,
        0x16, 0x23, 0x24, 0x25, 0x26, 0x27, 0x2b, 0x32,
        0x17, 0x2e,
        0x18};
    static_assert(sizeof WAYS == 0x68, "as many as in the game");
    uint32_t kind = 0;
    for (const uint8_t one : WAYS) {
        if (one < KINDS) kind = one;
        else goes_with[kind] |= 1u << (one - OTHERS);
    }
    return self;
}

// ---- a message for whoever writes the game's files -----------------------------------------------------------------------------
void __thiscall trouble_told(uint8_t *self, const Block *what, uint32_t how_bad) {
    g_repeats_i++;
    static const char *const AS[] = {"Moan : ", "Warning : ", "Error : ", "Serious error : "};
    const char *const as = how_bad - 1 < 4 ? AS[how_bad - 1] : "";
    const auto listener = [] { return singleton(0xc41370); };
    const auto written = [](const char *form, auto... a) {
        ((int(__cdecl *)(const char *, ...))0xde073a)(form, a...);
        ((int(__cdecl *)(uint32_t))0xdddedc)(0x10fe6f8);
    };
    Text about(no_wide_text());
    const auto its_name = [self](Block *to) { return tell<const Block *>(0xc38500, self, to); };
    const auto has_name = [&] {
        Text name;
        return (*its_name(&name.block))->length != 0;
    };
    if (has_name()) {   // " <name>"
        Text name;
        const Block *const its = its_name(&name.block);
        const Text start(wide_text(" <"));
        Text half, whole;
        // (the whole is let go before its half)
        text_shared(about.block, *joined(*joined(start.block, &half.block, *its), &whole.block, ">"));
    }
    Text text;
    joined(*what, &text.block, about.block);
    const auto places = [self] { return field<void *>(self, 4); };
    const auto finished = [&](GrowingWide &message) {
        add_bytes(message, "\n");
        void *const to = listener();
        ask(to, 0, as_bytes(message.block));
    };
    const int32_t count = field<int32_t>(places(), 8);
    if (!count) {
        written("%s%s\n", as, as_bytes(text.block));
        if (listener()) {
            GrowingWide message(wide_text(as));
            message.add(text);
            finished(message);
        }
        return;
    }
    // from the innermost file out: a line's number, then the file it is in
    int32_t line = -1;
    for (int32_t i = count - 1; i >= 0; i--) {
        const auto place = [&](uint32_t id) -> uint8_t * {
            struct { uint8_t unknown[0xc]; void *object; } holder;
            holder.object = field<void **>(places(), 4)[i];
            uint8_t *const handle = (uint8_t *)&holder;
            return (uint8_t *)find_interface(handle, (const int32_t *)(uintptr_t)id);
        };
        if (const uint8_t *const its_line = place(0x13e6b44)) {
            line = *(const int32_t *)its_line;
            continue;
        }
        Block *const file = (Block *)place(0x13e6b34);
        if (!file) continue;
        const char *const said = as_bytes(text.block), *const file_name = as_bytes(*file);
        if (line != -1) written("%s(%d): %s%s\n", file_name, line, as, said);
        else written("%s: %s%s\n", file_name, as, said);
        if (listener()) {
            ++(*file)->holders;
            GrowingWide message(*file);
            if (line != -1) {
                char number[88];
                add_bytes(message, "(");
                ((int(__cdecl *)(char *, const char *, int32_t))0xddcdb5)(number, "%d", line);
                add_bytes(message, number);
                add_bytes(message, "): ");
            } else add_bytes(message, ": ");
            add_bytes(message, as);
            message.add(text);
            finished(message);
        }
        const Text from_here(wide_text("included from here"));
        Text next;
        text_shared(text.block, *joined(from_here.block, &next.block, about.block));
        line = -1;
    }
}

// ---- one of three kinds taken on -----------------------------------------------------------------------------------------------
bool __thiscall taken_on(uint8_t *self, Block given, void *thing) {
    g_repeats_i++;
    const Text name(given);
    if (!thing) return false;
    struct { uint8_t unknown[0xc]; void *object; } holder;
    holder.object = thing;
    static const struct { uint32_t id, told; } KINDS[] = {{0x13417cc, 0}, {0x13ce53c, 0xadfba0}, {0x13ce638, 0xaf5160}};
    for (uint32_t i = 0; i < 3; i++) {
        uint8_t *const handle = (uint8_t *)&holder;
        uint8_t *const its = (uint8_t *)find_interface(handle, (const int32_t *)(uintptr_t)KINDS[i].id);
        if (!its) continue;
        void *&kept_at = field<void *>(self, 0x48 + i * 4);
        ended(kept_at);
        text_shared(field<Block>(self, 0x18), name.block);
        if (KINDS[i].told) tell(KINDS[i].told, its, field(self, 0x54));
        kept_at = its;
        forget(self + 0x1c);
        refer(self + 0x1c, tell<uint8_t *>(0x805700, its));
        field(self, 0x34) = i;
        return true;
    }
    return false;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x559400[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x8a, 0x45, 0x18, 0x84, 0xc0, 0x56, 0x57, 0x75};
REWRITE("RepeatsI::SoundThere", 0x559400, first_0x559400, (&sound_there), &g_repeats_i);
static const uint8_t first_0xb0e7c0[] = {0x83, 0xec, 0x10, 0x8b, 0x41, 0x04, 0x8b, 0x48, 0x28, 0x8b, 0x54, 0x24, 0x14, 0x53};
REWRITE("RepeatsI::ListRead", 0xb0e7c0, first_0xb0e7c0, (&list_read), &g_repeats_i);
static const uint8_t first_0x5615d0[] = {0x83, 0xec, 0x2c, 0x57, 0x8b, 0xf9, 0x83, 0x7f, 0x60, 0x0d, 0x89, 0x7c, 0x24, 0x08};
REWRITE("RepeatsI::TrainArrived", 0x5615d0, first_0x5615d0, (&train_arrived), &g_repeats_i);
static const uint8_t first_0x802410[] = {0x6a, 0xff, 0x68, 0xcd, 0xbf, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsI::PeopleLeftOut", 0x802410, first_0x802410, (&people_left_out), &g_repeats_i);
static const uint8_t first_0x561d70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x02, 0x00, 0x00, 0x8b, 0x81};
REWRITE("RepeatsI::JointsPlaced", 0x561d70, first_0x561d70, (&joints_placed), &g_repeats_i);
static const uint8_t first_0x5c6610[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xc7, 0x44, 0x24, 0x18, 0x00};
REWRITE("RepeatsI::NearestEnd", 0x5c6610, first_0x5c6610, (&nearest_end), &g_repeats_i);
static const uint8_t first_0x6e0140[] = {0x6a, 0xff, 0x68, 0xe5, 0x49, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsI::TroubleText", 0x6e0140, first_0x6e0140, (&trouble_text), &g_repeats_i);
static const uint8_t first_0x64a3c0[] = {0x6a, 0xff, 0x68, 0x33, 0x2d, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsI::NameTyped", 0x64a3c0, first_0x64a3c0, (&name_typed), &g_repeats_i);
static const uint8_t first_0x4405f0[] = {0x6a, 0xff, 0x68, 0x91, 0x94, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsI::WaysMade", 0x4405f0, first_0x4405f0, (&ways_made), &g_repeats_i);
static const uint8_t first_0xc38d50[] = {0x6a, 0xff, 0x68, 0x97, 0x0f, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsI::TroubleTold", 0xc38d50, first_0xc38d50, (&trouble_told), &g_repeats_i);
static const uint8_t first_0x98b4c0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x18, 0xde, 0xe6, 0x00, 0x50};
REWRITE("RepeatsI::TakenOn", 0x98b4c0, first_0x98b4c0, (&taken_on), &g_repeats_i);
