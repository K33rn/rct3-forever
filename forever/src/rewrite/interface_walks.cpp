// More functions that reach parts of other objects (see interface_calls.cpp): those that walk arrays and lists of kept
// references, move something from one member to the next, or do several things with one part.
#include "interfaces.h"
#include <initializer_list>

namespace {

volatile long g_interface_walks;

// ---- arrays of kept references, 28 bytes each -----------------------------------------------------------------------------
struct KeptRow {
    uint8_t *self;
    uint32_t items, count;
    int32_t size() const { return field<int32_t>(self, count); }
    uint8_t *holder(int32_t i) const { return field<uint8_t *>(self, items) + i * 0x1c + 4; }
};
template <uint32_t ID, class F> void each_kept(const KeptRow &row, F f) {
    for (int32_t i = 0; i < row.size(); i++) f(kept_part<ID>(row.holder(i)));
}

template <uint32_t ITEMS, uint32_t COUNT, uint32_t ID, uint32_t CALL> void __thiscall row_told(uint8_t *self) {
    g_interface_walks++;
    each_kept<ID>({self, ITEMS, COUNT}, [](uint8_t *part) { tell(CALL, part); });
}
void __thiscall row_refreshed(uint8_t *self) {
    g_interface_walks++;
    each_kept<0x12f515c>({self, 0x310, 0x314}, [](uint8_t *part) { ask(part, 0x3c); });
}
void __thiscall row_given(uint8_t *self, uint32_t what) {
    g_interface_walks++;
    each_kept<0x12f515c>({self, 0x310, 0x314}, [what](uint8_t *part) { ask(part, 0x40, what); });
}
void __thiscall row_given_if_there(uint8_t *self, uint32_t what) {
    g_interface_walks++;
    each_kept<0x13ce704>({self, 0x60, 0x64}, [what](uint8_t *part) { if (part) ask(part, 0x1c, what); });
}
uint32_t __thiscall row_destroyed(uint8_t *self) {   // (then the row is made empty)
    g_interface_walks++;
    each_kept<0x13ce570>({self, 0, 4}, [](uint8_t *part) { if (part) ask(part, 0, 1u); });
    return tell(0xae4f40, self, 0u);
}
int32_t __thiscall row_added_up(uint8_t *self) {   // (as many as there were to begin with)
    g_interface_walks++;
    const KeptRow row{self, 0xc0, 0xc4};
    int32_t sum = 0;
    const int32_t n = row.size();
    for (int32_t i = 0; i < n; i++) sum += tell<int32_t>(0x50e6d0, kept_part<0x12f50d4>(row.holder(i)));
    return sum;
}
bool __thiscall row_all_agree(uint8_t *self) {   // (the one after the last is asked too)
    g_interface_walks++;
    const KeptRow row{self, 0x7c, 0x78};
    for (int32_t i = 0; i <= row.size(); i++)
        if (!ask<uint8_t>(kept_part<0x13d0058>(row.holder(i)), 0x1c)) return false;
    return true;
}
int32_t __thiscall place_among_four(uint8_t *self, void *part) {
    g_interface_walks++;
    for (int32_t i = 0; i < 4; i++)
        if (kept_part<MEMBER>(field<uint8_t *>(self, 0x7c) + i * 0x1c + 4) == part) return i;
    return -1;
}
int32_t __thiscall place_in_rows(uint8_t *self, void *part) {   // (rows of 40 bytes, the reference 8 into each)
    g_interface_walks++;
    for (int32_t i = 0; i < field<int32_t>(self, 0x48); i++)
        if (kept_part<0x130b5c8>(field<uint8_t *>(self, 0x40) + i * 0x28 + 0xc) == part) return i;
    return -1;
}
void *__thiscall kept_by_number(uint8_t *self, uint32_t number) {   // the one whose row in the other array (20 bytes, +0xc its number) says so
    g_interface_walks++;
    for (int32_t i = 0; i < field<int32_t>(self, 0xf8); i++)
        if (field(field<uint8_t *>(self, 0x134) + i * 0x14, 0xc) == number) return kept_part<0x12f537c>(field<uint8_t *>(self, 0xf4) + i * 0x1c + 4);
    return nullptr;
}

// ---- lists of kept references ---------------------------------------------------------------------------------------------
const uint32_t LISTED = 0x133a158;
// (the next is taken before the part is told, which may take itself out of the list)
template <uint32_t CALL> void listed_told(uint8_t *self) {
    ++field(self, 0x364);
    for (Node *node = field<Node *>(self, 0x6c); node && node->next;) {
        Node *const next = node->next;
        tell(CALL, kept_part<LISTED>((uint8_t *)node->value + 4));
        node = next;
    }
}
uint32_t __thiscall listed_updated(uint8_t *self) {
    g_interface_walks++;
    listed_told<0x919c40>(self);
    return tell(0x928770, self);
}
uint32_t __thiscall listed_settled(uint8_t *self) {
    g_interface_walks++;
    listed_told<0x919c60>(self);
    const uint32_t result = tell(0x928770, self);
    field(self, 0x68) &= ~8u;
    return result;
}
bool __thiscall listed_any_holds(uint8_t *self, uint32_t what) {
    g_interface_walks++;
    for (Node *node = field<Node *>(self, 0x6c); node && node->next; node = node->next)
        if (tell<uint8_t>(0x9177b0, inside(kept_part<LISTED>((uint8_t *)node->value + 4), 0x50), what)) return true;
    return false;
}
void __thiscall listed_destroyed(uint8_t *self) {   // (each takes itself out of the list; then the two counts begin again)
    g_interface_walks++;
    while (Node *const node = field<Node *>(self, 0x6c)) {
        if (!node->next) break;
        if (uint8_t *const part = kept_part<LISTED>((uint8_t *)node->value + 4)) ask(part, 0, 1u);
    }
    for (uint32_t at : {0x328u, 0x32cu}) {
        void *const counts = field<void *>(field<void *>(self, at), 0x20);
        field(counts, 8) = 0;
        field(counts, 0x14) = 0;
    }
}
void *__thiscall listed_at(uint8_t *self, int32_t i) {
    g_interface_walks++;
    for (Node *node = field<Node *>(self, 0x220); node && node->next; node = node->next)
        if (i-- <= 0) return kept_part<0x13427cc>((uint8_t *)node->value + 4);
    return nullptr;
}
int32_t __thiscall listed_count(uint8_t *self, int32_t i) {
    g_interface_walks++;
    uint8_t *const part = kept_part<0x12f5338>(self + 0x208);
    int32_t n = 0;
    for (Node *node = *tell<Node **>(0x557bb0, field<uint8_t *>(part, 0x40) + i * 0xe0); node && node->next; node = node->next) n++;
    return n;
}

// ---- the members of a group -----------------------------------------------------------------------------------------------
bool __thiscall all_members_settled(uint8_t *self) {   // (or on their way there, if the group waits for that)
    g_interface_walks++;
    return !any_part(members(self), MEMBER, [self](uint8_t *m) {
        return state(m) != 0xd && !(state(m) == 0x10 && step(m) == 2 && field(self, 0x7c) == 0xd);
    });
}
void __thiscall members_called_back(uint8_t *self) {
    g_interface_walks++;
    field(self, 0xe4) = 0;
    each_part(members(self), MEMBER, [](uint8_t *m) {
        const int32_t s = (int32_t)step(m);
        if (state(m) == 0x10 && s >= 3 && s <= 6) tell(0x7cd220, m, 0u, 0u);
    });
}
void __thiscall members_follow(uint8_t *self, uint8_t *leader) {   // (what the leader has at +0x270 copied to the others)
    g_interface_walks++;
    each_part(members(self), MEMBER, [leader](uint8_t *m) {
        if (m != leader) tell(0x781c40, m + 0x270, leader + 0x270);
        ask(m, 0xf8);
    });
}
bool __thiscall any_member_knows_and_says(uint8_t *self, uint32_t what) {
    g_interface_walks++;
    return any_part(members_from_part(self), MEMBER,
                    [what](uint8_t *m) { return ask<uint8_t>(m + 0x400, 0x14, what) && ask<uint8_t>(m + 0x400, 0x40); });
}
void *__thiscall part_named(uint8_t *self, uint32_t name) {
    g_interface_walks++;
    for (int32_t i = 0; i < field<int32_t>(self, 8); i++) {
        uint8_t *const part = part_of(field<uint8_t *>(self, 0) + i * 0x14 + 4, 0x13d05fc);
        if (tell(0xbce970, inside(part, 0x44), name) == 0) return part;   // (a comparison: 0 is the same)
    }
    return nullptr;
}

// the places of a row of things: as many as its kind has (+0x6c of what it begins with), the empty ones passed over
template <class F> void each_placed(uint8_t *self, F f) {
    for (int32_t i = 0; i < field<int32_t>(field<void *>(self, 0), 0x6c); i++) {
        uint8_t *const holder = field<uint8_t *>(self, 0x44) + i * 0x14 + 4;
        if (has_object(holder)) f(part_of(holder, 0x130b5c8));
    }
}
void __thiscall placed_started(uint8_t *self) {
    g_interface_walks++;
    each_placed(self, [](uint8_t *part) {
        if (part[0x131]) return;
        tell(0x82bce0, part);
        tell(0x828860, part, 1u);
    });
}
void __thiscall placed_moved(uint8_t *self, uint32_t x, uint32_t y, uint32_t z) {
    g_interface_walks++;
    uint32_t to[3] = {x, y, z};
    each_placed(self, [&to](uint8_t *part) { tell(0x82fb30, part, 0u, (uint32_t *)to); });
}

// ---- the pieces of a track from the kept one on ---------------------------------------------------------------------------
template <uint32_t REF, class F> void each_piece(uint8_t *self, F f) {
    for (uint8_t *piece = kept_part<0x12f5638>(self + REF); piece; piece = tell<uint8_t *>(0x5d49d0, piece)) f(piece);
}
uint32_t __thiscall pieces_cleared(uint8_t *self, uint32_t what) {
    g_interface_walks++;
    each_piece<0x70>(self, [what](uint8_t *piece) { tell(0x5e7520, piece, what); });
    return tell(0x59ad50, self, what);
}
uint32_t __thiscall pieces_changed(uint8_t *self, uint32_t what) {
    g_interface_walks++;
    each_piece<0x70>(self, [what](uint8_t *piece) { tell(0x5ea7e0, piece, what); });
    return tell(0x59c270, self, 0u, 0u);
}
void __thiscall pieces_coloured(uint8_t *self, uint32_t which, const uint32_t *colour) {   // (the first colour is remembered)
    g_interface_walks++;
    if (!which)
        for (int i = 0; i < 3; i++) field(self, 0x64 + 4 * i) = colour[i];
    each_piece<0x30>(self, [which, colour](uint8_t *piece) { ask(piece + 0x40, 0x10, which, colour); });
}

// ---- numbered places, found by another function ----------------------------------------------------------------------------
void *__thiscall place_after(uint8_t *self, int32_t i) {   // the i-th after its own first
    g_interface_walks++;
    const int32_t first = tell<int32_t>(0x5121d0, self);
    if (first < 0) return nullptr;
    return tell<void *>(0x5a2ca0, tell<void *>(0x560f80, kept_part<0x12f537c>(self + 0x16c)), first + i);
}
void *__thiscall place_part_after(uint8_t *self, int32_t i) {
    g_interface_walks++;
    const int32_t first = tell<int32_t>(0x5637a0, self);
    if (first < 0) return nullptr;
    uint8_t *const place = tell<uint8_t *>(0x5a2ca0, tell<void *>(0x560f80, self), first + i);
    return place ? kept_part<0x12f5300>(place + 0x10) : nullptr;
}
template <class F> void each_place_part(uint8_t *self, F f) {
    for (int32_t i = 0; i < field<int32_t>(self, 0x7b4); i++)
        if (uint8_t *const place = tell<uint8_t *>(0x518300, self, i))
            if (uint8_t *const part = kept_part<0x12f5300>(place + 0x10)) f(part);
}
int32_t __thiscall places_taken(uint8_t *self) {
    g_interface_walks++;
    int32_t n = 0;
    each_place_part(self, [&n](uint8_t *) { n++; });
    return n;
}
void __thiscall riders_marked(uint8_t *self, uint8_t on) {
    g_interface_walks++;
    each_place_part(self, [on](uint8_t *part) {
        if (uint8_t *const rider = tell<uint8_t *>(0x4d1840, part)) rider[0x2b0] = on != 0;
    });
}

// ---- one part, several things ----------------------------------------------------------------------------------------------
uint32_t __thiscall flag_dropped(uint8_t *self) {
    g_interface_walks++;
    part_of(self + 0x130, 0x13412b8)[0x4d] = 0;
    return tell(0x9817b0, part_of(self + 0x130, 0x13412b8));
}
void __thiscall attached_hidden(uint8_t *self) {   // (what attached_shown did, undone)
    g_interface_walks++;
    ask(part_of(self + 0x44, 0x12f51b4), 0x130, self);
    if (!ask(self, 0x68) || field(self, 0xf4) != 2) return;
    if (field<int32_t>(ask<void *>(self, 0x68), 0x3d4) > 0) tell(0x5ae6f0, ask<void *>(self, 0x68), self);
    field(self, 0xf4) = 3;
}
void __thiscall watched_part(uint8_t *self, void *watcher) {
    g_interface_walks++;
    field<void *>(self, 0x1a0) = watcher;
    if (!watcher) return;
    uint8_t *const part = kept_part<0x1310f90>(self + 0x180);
    if (ask<uint8_t>(field<void *>(self, 0x1a0), 0xc, part)) tell(0x67a580, self, 1u);
}
// the pages of a set turned back and on, round from one end to the other (self is a part 0xc into the set)
void __thiscall page_back(uint8_t *self) {
    g_interface_walks++;
    if (!kept_part<0x12f4b54>(self + 0x38) || tell<int32_t>(0x4df150, self - 0xc) == 1) return;
    if (--field<int32_t>(self, 0x24c) < 0) field<int32_t>(self, 0x24c) = tell<int32_t>(0x4df150, self - 0xc) - 1;
    tell(0x4ded50, self - 0xc);
    tell(0x503930, self);
}
void __thiscall page_on(uint8_t *self) {
    g_interface_walks++;
    if (!kept_part<0x12f4b54>(self + 0x38) || tell<int32_t>(0x4df150, self - 0xc) == 1) return;
    ++field<int32_t>(self, 0x24c);
    if (field<int32_t>(self, 0x24c) == tell<int32_t>(0x4df150, self - 0xc)) field(self, 0x24c) = 0;
    tell(0x4ded50, self - 0xc);
    tell(0x5039f0, self);
}
// the holders in turn, one at a time: {+4 their array, +0xc how many, +0x10 which now, +0x14 a list, +0x18 and +0x1c its size and
// place, +0x20}
void __thiscall turn_begun(uint8_t *self, int32_t which) {
    g_interface_walks++;
    if (!field(self, 0xc)) return;
    field<int32_t>(self, 0x10) = which;
    uint8_t *const part = part_of(field<uint8_t *>(self, 4) + which * 0x14 + 4, 0x13064bc);
    if (!tell<uint8_t>(0x745070, part, self + 0x14, self + 0x20)) tell(0x744f60, self + 0x14, 0u);
    if (field<int32_t>(self, 0x1c) >= field<int32_t>(self, 0x18)) field(self, 0x1c) = 0;
}
void __thiscall turn_ended(uint8_t *self) {
    g_interface_walks++;
    if (!field(self, 0xc)) return;
    tell(0x743c20, part_of(field<uint8_t *>(self, 4) + field<int32_t>(self, 0x10) * 0x14 + 4, 0x13064bc));
    field(self, 0xc) = 0;
    tell(0x744a90, *(void **)0x13064a4);
    tell(0x742240, *(void **)0x13064a4, self);
    const int32_t now = field<int32_t>(self, 0x10);
    tell(0x74de60, self, now < field<int32_t>(self, 0xc) ? now : 0);
}
void __thiscall arrived(uint8_t *self, uint8_t *visitor) {
    g_interface_walks++;
    visitor[0x28] = 1;
    field(visitor, 0x2c) = 0;
    if (!tell(0x5d4e20, kept_part<0x12f5638>(self + 0xdc), self) || tell<uint8_t>(0x56a530, self)) ask(self, 0x34, 0x24u);
}
uint32_t __thiscall changed(uint8_t *self, uint32_t what) {
    g_interface_walks++;
    tell(0x565dc0, self, what);
    if (field(kept_part<0x12f5544>(self + 0x48), 0x38c) == 4) tell(0x566b50, self, what);
    tell(0x56f410, self, what);
    tell(0x566390, self, what);
    tell(0x5615d0, self, what);
    return tell(0x561550, self, what);
}
uint32_t __thiscall followed(uint8_t *self) {   // (self is a part 0x140 into its window)
    g_interface_walks++;
    field(self, 0x11c) = field(self, 0x118);
    tell(0x4de430, self);
    auto world = [] { return ((uint8_t * (__fastcall *)(uint32_t, uint32_t))0x8749e0)(0, 0); };
    uint8_t *part = nullptr;
    if (has_object(world() + 0x22c)) part = part_of(world() + 0x22c, 0x1310f90);
    return tell(0x536880, self - 0x140, part);
}
int32_t __thiscall turn_of_cycle(uint8_t *self) {
    g_interface_walks++;
    void *const kind = tell<void *>(0x846ae0, inside(kept_part<0x130bbec>(self + 0x3b0), 0x40));
    if (!((field(self, 0xe4) >> 10) & 1)) return 0;
    return (field<int32_t>(self, 0x3dc) + field<int32_t>(self, 0x3d8)) % field<int32_t>(kind, 0x98);
}
uint32_t __thiscall station_length(uint8_t *self) {
    g_interface_walks++;
    uint8_t *const piece = tell<uint8_t *>(0x5d4fd0, tell<void *>(0x59b030, kept_part<0x12f54e0>(self + 0x364)));
    void *const kind = ask<void *>(piece + 0x40, 0x94);
    return (field(kind, 0x18) & 0x400000) && field<int32_t>(kind, 0xe4) >= 2 ? field(kind, 0xec) : 0;
}
void close_part(uint8_t *part) {
    if (part) tell(0x9d4e40, part, 0u), tell(0x9d4ea0, part);
}
void open_part(uint8_t *part) {
    if (part) tell(0x9d4e40, part, 1u), tell(0x9d4e50, part, 0u, 0u);
}
const uint32_t LIGHT = 0x13417cc;
void __thiscall both_closed(uint8_t *self) {
    g_interface_walks++;
    close_part(part_of(self + 0x4c, LIGHT));
    close_part(part_of(self + 0x60, LIGHT));
}
void __thiscall both_opened(uint8_t *self) {
    g_interface_walks++;
    open_part(part_of(self + 0x4c, LIGHT));
    open_part(part_of(self + 0x60, LIGHT));
}
void __thiscall both_ended(uint8_t *self) {
    g_interface_walks++;
    if (uint8_t *const part = part_of(self + 0x4c, LIGHT)) tell(0x9d5970, part);
    if (uint8_t *const part = part_of(self + 0x60, LIGHT)) tell(0x9d5970, part);
    if (void *const shown = field<void *>(self, 0x70)) ask(shown, 0, 1u);
    field(self, 0x70) = 0;
    field(self, 0x40) &= ~4u;
}
void __thiscall message_passed(uint8_t *self, uint8_t *message) {   // (self is a part 0x58 into its object)
    g_interface_walks++;
    tell(0x4de970, self - 0x58, field(message, 0xc));
    if (part_of(self - 0x2c, 0x130b604)) ask(part_of(self - 0x2c, 0x130b604), 0x1c, field(message, 0xc));
}
uint32_t __thiscall part_answers(uint8_t *self) {
    g_interface_walks++;
    if (!part_of(self + 0x44, 0x12f51b4)) return 0;
    return ask(part_of(self + 0x44, 0x12f51b4), 0x174, field(self, 0xf0));
}
uint32_t __thiscall numbered_value(uint8_t *self, int32_t i) {
    g_interface_walks++;
    if (i >= ask<int32_t>(self, 0x138)) return 0;
    void *const item = tell<void *>(0x532e30, self, i);
    if (!tell(0x558f80, item)) return 0;
    return tell(0x830210, kept_part<0x130b5c8>(tell<uint8_t *>(0x558f80, item) + 0x98));
}
uint32_t __thiscall shown_to_pieces(uint8_t *self) {   // (each piece shown a visitor that knows the ride's box and its number)
    g_interface_walks++;
    tell(0x532bb0, self);
    struct {
        uint32_t calls, number;
        uint8_t *box;
    } visitor = {0xf3ddf4, tell(0x4aa3e0, self), self + 0x1c0};
    return ask(kept_part<0x12f54e0>(self + 0x364) + 0x40, 0x80, (void *)&visitor);
}
uint32_t __thiscall trial_ended(uint8_t *self, uint8_t checked) {   // (+0x390: may it be tried again)
    g_interface_walks++;
    const bool other = (checked && tell<uint8_t>(0x5a3eb0, self)) || !tell<uint8_t>(0xbb41e0, field<void *>(self, 0x38c));
    self[0x390] = other;
    return tell(0x5b04e0, self, kept_part<0x12f54e0>(self + 0x364));
}
// a place's number for what it holds, asked for once (-1 until then)
template <uint32_t REF, uint32_t NUMBER, uint32_t WHICH> void __thiscall number_asked(uint8_t *self, uint32_t what) {
    g_interface_walks++;
    void *const numbers = *(void **)0x12f4e4c;
    uint8_t *const part = kept_part<0x130bbec>(self + REF);
    if (!part || field<int32_t>(self, NUMBER) >= 0) return;
    const uint32_t x = field(part, 0x64), y = field(part, 0x68), z = field(part, 0x6c);
    const uint32_t size = ask(part + 0x40, 0x24);
    field(self, NUMBER) = tell(0x4d0cb0, numbers, WHICH, x, y, z, size, what);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x671d60[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x30, 0x01, 0x00, 0x00, 0x8b, 0x70, 0x0c, 0x85};
REWRITE("InterfaceWalks::FlagDropped", 0x671d60, first_0x671d60, (&flag_dropped), &g_interface_walks);
static const uint8_t first_0x74de60[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x0c, 0x85, 0xc0, 0x74, 0x72, 0x8b, 0x44, 0x24, 0x08};
REWRITE("InterfaceWalks::TurnBegun", 0x74de60, first_0x74de60, (&turn_begun), &g_interface_walks);
static const uint8_t first_0x774dc0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceWalks::AllMembersSettled", 0x774dc0, first_0x774dc0, (&all_members_settled), &g_interface_walks);
static const uint8_t first_0x92bec0[] = {0x53, 0x8b, 0xd9, 0xff, 0x83, 0x64, 0x03, 0x00, 0x00, 0x8b, 0x43, 0x6c, 0x83, 0x38};
REWRITE("InterfaceWalks::ListedUpdated", 0x92bec0, first_0x92bec0, (&listed_updated), &g_interface_walks);
static const uint8_t first_0x552bc0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x44, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74, 0x27};
REWRITE("InterfaceWalks::AttachedHidden", 0x552bc0, first_0x552bc0, (&attached_hidden), &g_interface_walks);
static const uint8_t first_0x56a0c0[] = {0x56, 0x57, 0x8b, 0xf1, 0xe8, 0xd7, 0x96, 0xff, 0xff, 0x85, 0xc0, 0x7c, 0x1b, 0x8b};
REWRITE("InterfaceWalks::PlacePartAfter", 0x56a0c0, first_0x56a0c0, (&place_part_after), &g_interface_walks);
static const uint8_t first_0x774340[] = {0x53, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xdb, 0x33, 0xed, 0x3b, 0xc3};
REWRITE("InterfaceWalks::MembersCalledBack", 0x774340, first_0x774340, (&members_called_back), &g_interface_walks);
static const uint8_t first_0x8b15a0[] = {0x51, 0x53, 0x55, 0x56, 0x33, 0xdb, 0x57, 0x89, 0x4c, 0x24, 0x10, 0x33, 0xed, 0x8d};
REWRITE("InterfaceWalks::PlaceAmongFour", 0x8b15a0, first_0x8b15a0, (&place_among_four), &g_interface_walks);
static const uint8_t first_0xa06560[] = {0x51, 0x53, 0x8b, 0xd9, 0x8b, 0x03, 0x8b, 0x48, 0x6c, 0x55, 0x33, 0xed, 0x3b, 0xcd};
REWRITE("InterfaceWalks::PlacedStarted", 0xa06560, first_0xa06560, (&placed_started), &g_interface_walks);
static const uint8_t first_0xba4cf0[] = {0x51, 0x53, 0x55, 0x8b, 0xd9, 0x8b, 0x43, 0x08, 0x33, 0xed, 0x3b, 0xc5, 0x56, 0x57};
REWRITE("InterfaceWalks::PartNamed", 0xba4cf0, first_0xba4cf0, (&part_named), &g_interface_walks);
static const uint8_t first_0x518300[] = {0x53, 0x57, 0x8b, 0xf9, 0xe8, 0xc7, 0x9e, 0xff, 0xff, 0x8b, 0xd8, 0x85, 0xdb, 0x7d};
REWRITE("InterfaceWalks::PlaceAfter", 0x518300, first_0x518300, (&place_after), &g_interface_walks);
static const uint8_t first_0x59b170[] = {0x53, 0x8b, 0xd9, 0x8a, 0x83, 0x84, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x57, 0x75};
REWRITE("InterfaceWalks::PiecesCleared", 0x59b170, first_0x59b170, (&pieces_cleared), &g_interface_walks);
static const uint8_t first_0x8362d0[] = {0x8b, 0x44, 0x24, 0x04, 0x85, 0xc0, 0x56, 0x8b, 0xf1, 0x89, 0x86, 0xa0, 0x01, 0x00};
REWRITE("InterfaceWalks::WatchedPart", 0x8362d0, first_0x8362d0, (&watched_part), &g_interface_walks);
static const uint8_t first_0x4e0bc0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x4c, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x38};
REWRITE("InterfaceWalks::PageBack", 0x4e0bc0, first_0x4e0bc0, (&page_back), &g_interface_walks);
static const uint8_t first_0x92bf40[] = {0x53, 0x8b, 0xd9, 0xff, 0x83, 0x64, 0x03, 0x00, 0x00, 0x8b, 0x43, 0x6c, 0x83, 0x38};
REWRITE("InterfaceWalks::ListedSettled", 0x92bf40, first_0x92bf40, (&listed_settled), &g_interface_walks);
static const uint8_t first_0x98c7f0[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x4d, 0x48, 0x33, 0xc0, 0x85, 0xc9, 0x56, 0x57};
REWRITE("InterfaceWalks::PlaceInRows", 0x98c7f0, first_0x98c7f0, (&place_in_rows), &g_interface_walks);
static const uint8_t first_0x59da80[] = {0x53, 0x8b, 0xd9, 0x8a, 0x83, 0x84, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x75, 0x40};
REWRITE("InterfaceWalks::PiecesChanged", 0x59da80, first_0x59da80, (&pieces_changed), &g_interface_walks);
static const uint8_t first_0x562cf0[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0xc4, 0x00, 0x00, 0x00, 0x33, 0xdb, 0x3b};
REWRITE("InterfaceWalks::RowTold562CF0", 0x562cf0, first_0x562cf0, (&row_told<0xc0, 0xc4, 0x12f50d4, 0x51e990>), &g_interface_walks);
static const uint8_t first_0x562f70[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0xc4, 0x00, 0x00, 0x00, 0x33, 0xdb, 0x3b};
REWRITE("InterfaceWalks::RowTold562F70", 0x562f70, first_0x562f70, (&row_told<0xc0, 0xc4, 0x12f50d4, 0x50eb50>), &g_interface_walks);
static const uint8_t first_0x591f40[] = {0x8b, 0x81, 0x20, 0x02, 0x00, 0x00, 0x83, 0x38, 0x00, 0x8b, 0x54, 0x24, 0x04, 0x74};
REWRITE("InterfaceWalks::ListedAt", 0x591f40, first_0x591f40, (&listed_at), &g_interface_walks);
static const uint8_t first_0xb894e0[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x64, 0x33, 0xdb, 0x3b, 0xc3, 0x89, 0x5c};
REWRITE("InterfaceWalks::RowGivenIfThere", 0xb894e0, first_0xb894e0, (&row_given_if_there), &g_interface_walks);
static const uint8_t first_0x74e4b0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x0c, 0x85, 0xc0, 0x74, 0x7c, 0x8b, 0x46, 0x10, 0x8b};
REWRITE("InterfaceWalks::TurnEnded", 0x74e4b0, first_0x74e4b0, (&turn_ended), &g_interface_walks);
static const uint8_t first_0x56f8a0[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x8b, 0xf1, 0xc6, 0x40, 0x28, 0x01, 0xc7, 0x40, 0x2c};
REWRITE("InterfaceWalks::Arrived", 0x56f8a0, first_0x56f8a0, (&arrived), &g_interface_walks);
static const uint8_t first_0x782430[] = {0x51, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x48, 0x55, 0x33, 0xed, 0x3b, 0xc5, 0x89, 0x6c};
REWRITE("InterfaceWalks::MembersFollow", 0x782430, first_0x782430, (&members_follow), &g_interface_walks);
static const uint8_t first_0x574950[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x56, 0x53, 0x8b, 0xf1, 0xe8, 0x62, 0x14, 0xff, 0xff};
REWRITE("InterfaceWalks::Changed", 0x574950, first_0x574950, (&changed), &g_interface_walks);
static const uint8_t first_0x7748b0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x08, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceWalks::AnyMemberKnowsAndSays", 0x7748b0, first_0x7748b0, (&any_member_knows_and_says), &g_interface_walks);
static const uint8_t first_0x929670[] = {0x8b, 0x41, 0x6c, 0x83, 0x38, 0x00, 0x53, 0x55, 0x56, 0x57, 0x74, 0x6c, 0x8b, 0xe8};
REWRITE("InterfaceWalks::ListedAnyHolds", 0x929670, first_0x929670, (&listed_any_holds), &g_interface_walks);
static const uint8_t first_0xa062f0[] = {0x83, 0xec, 0x0c, 0x8b, 0x44, 0x24, 0x10, 0x8b, 0x54, 0x24, 0x18, 0x55, 0x57, 0x8b};
REWRITE("InterfaceWalks::PlacedMoved", 0xa062f0, first_0xa062f0, (&placed_moved), &g_interface_walks);
static const uint8_t first_0xb45310[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x78, 0x33, 0xdb, 0x3b, 0xc3, 0x56, 0x57};
REWRITE("InterfaceWalks::RowAllAgree", 0xb45310, first_0xb45310, (&row_all_agree), &g_interface_walks);
static const uint8_t first_0x512250[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x14, 0x03, 0x00, 0x00, 0x33, 0xdb, 0x3b};
REWRITE("InterfaceWalks::RowRefreshed", 0x512250, first_0x512250, (&row_refreshed), &g_interface_walks);
static const uint8_t first_0x537b90[] = {0x53, 0x8b, 0xd9, 0x8b, 0x83, 0x18, 0x01, 0x00, 0x00, 0x56, 0x89, 0x83, 0x1c, 0x01};
REWRITE("InterfaceWalks::Followed", 0x537b90, first_0x537b90, (&followed), &g_interface_walks);
static const uint8_t first_0x4ab750[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xc4, 0x03, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceWalks::TurnOfCycle", 0x4ab750, first_0x4ab750, (&turn_of_cycle), &g_interface_walks);
static const uint8_t first_0x4d45c0[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x78, 0x03, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceWalks::StationLength", 0x4d45c0, first_0x4d45c0, (&station_length), &g_interface_walks);
static const uint8_t first_0x531830[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x1c, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x43};
REWRITE("InterfaceWalks::ListedCount", 0x531830, first_0x531830, (&listed_count), &g_interface_walks);
static const uint8_t first_0x549000[] = {0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x4c, 0x56, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74};
REWRITE("InterfaceWalks::BothClosed", 0x549000, first_0x549000, (&both_closed), &g_interface_walks);
static const uint8_t first_0x835350[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x8b, 0x43, 0x0c, 0x56, 0x57, 0x8b, 0xf9, 0x50, 0x8d};
REWRITE("InterfaceWalks::MessagePassed", 0x835350, first_0x835350, (&message_passed), &g_interface_walks);
static const uint8_t first_0x518400[] = {0x51, 0x53, 0x8b, 0xd9, 0x8b, 0x8b, 0xb4, 0x07, 0x00, 0x00, 0x55, 0x33, 0xc0, 0x33};
REWRITE("InterfaceWalks::PlacesTaken", 0x518400, first_0x518400, (&places_taken), &g_interface_walks);
static const uint8_t first_0x535520[] = {0x56, 0x8b, 0xf1, 0x8b, 0x06, 0xff, 0x90, 0x38, 0x01, 0x00, 0x00, 0x8b, 0x4c, 0x24};
REWRITE("InterfaceWalks::NumberedValue", 0x535520, first_0x535520, (&numbered_value), &g_interface_walks);
static const uint8_t first_0x563000[] = {0x83, 0xec, 0x08, 0x8b, 0x81, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x33, 0xdb, 0x85, 0xc0};
REWRITE("InterfaceWalks::RowAddedUp", 0x563000, first_0x563000, (&row_added_up), &g_interface_walks);
static const uint8_t first_0x59bcc0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x85, 0xdb, 0x55, 0x8b, 0x6c, 0x24, 0x10, 0x56, 0x57};
REWRITE("InterfaceWalks::PiecesColoured", 0x59bcc0, first_0x59bcc0, (&pieces_coloured), &g_interface_walks);
static const uint8_t first_0x549b10[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x4c, 0x8b, 0x70, 0x0c, 0x85, 0xf6, 0x74, 0x2c};
REWRITE("InterfaceWalks::BothEnded", 0x549b10, first_0x549b10, (&both_ended), &g_interface_walks);
static const uint8_t first_0x5527c0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x44, 0x8b, 0x70, 0x0c, 0x85, 0xf6, 0x74, 0x27};
REWRITE("InterfaceWalks::PartAnswers", 0x5527c0, first_0x5527c0, (&part_answers), &g_interface_walks);
static const uint8_t first_0x5d6b60[] = {0x56, 0x8b, 0xb1, 0xf8, 0x00, 0x00, 0x00, 0x33, 0xc0, 0x85, 0xf6, 0x57, 0x7e, 0x1e};
REWRITE("InterfaceWalks::KeptByNumber", 0x5d6b60, first_0x5d6b60, (&kept_by_number), &g_interface_walks);
static const uint8_t first_0xae5ca0[] = {0x51, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x04, 0x85, 0xc0, 0xc7, 0x44, 0x24, 0x04, 0x00};
REWRITE("InterfaceWalks::RowDestroyed", 0xae5ca0, first_0xae5ca0, (&row_destroyed), &g_interface_walks);
static const uint8_t first_0x929b20[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0x33, 0xdb, 0x8b, 0x45, 0x6c, 0x39, 0x18, 0x74};
REWRITE("InterfaceWalks::ListedDestroyed", 0x929b20, first_0x929b20, (&listed_destroyed), &g_interface_walks);
static const uint8_t first_0x518490[] = {0x53, 0x8b, 0xd9, 0x8b, 0x83, 0xb4, 0x07, 0x00, 0x00, 0x55, 0x33, 0xed, 0x85, 0xc0};
REWRITE("InterfaceWalks::RidersMarked", 0x518490, first_0x518490, (&riders_marked), &g_interface_walks);
static const uint8_t first_0x548f60[] = {0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x4c, 0x56, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74};
REWRITE("InterfaceWalks::BothOpened", 0x548f60, first_0x548f60, (&both_opened), &g_interface_walks);
static const uint8_t first_0x5a3e10[] = {0x83, 0xec, 0x0c, 0x56, 0x8b, 0xf1, 0xe8, 0x95, 0xed, 0xf8, 0xff, 0x8b, 0xce, 0xe8};
REWRITE("InterfaceWalks::ShownToPieces", 0x5a3e10, first_0x5a3e10, (&shown_to_pieces), &g_interface_walks);
static const uint8_t first_0x5b5440[] = {0x8a, 0x44, 0x24, 0x04, 0x84, 0xc0, 0x57, 0x8b, 0xf9, 0x74, 0x09, 0xe8, 0x60, 0xea};
REWRITE("InterfaceWalks::TrialEnded", 0x5b5440, first_0x5b5440, (&trial_ended), &g_interface_walks);
static const uint8_t first_0x4e0c50[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x4c, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x38};
REWRITE("InterfaceWalks::PageOn", 0x4e0c50, first_0x4e0c50, (&page_on), &g_interface_walks);
static const uint8_t first_0x5590a0[] = {0x51, 0xa1, 0x4c, 0x4e, 0x2f, 0x01, 0x56, 0x8b, 0xf1, 0x89, 0x44, 0x24, 0x04, 0x8a};
REWRITE("InterfaceWalks::NumberAsked5590A0", 0x5590a0, first_0x5590a0, (&number_asked<4, 0x88, 2>), &g_interface_walks);
static const uint8_t first_0x559140[] = {0x51, 0xa1, 0x4c, 0x4e, 0x2f, 0x01, 0x56, 0x8b, 0xf1, 0x89, 0x44, 0x24, 0x04, 0x8a};
REWRITE("InterfaceWalks::NumberAsked559140", 0x559140, first_0x559140, (&number_asked<0x20, 0x8c, 1>), &g_interface_walks);
static const uint8_t first_0x5122f0[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x14, 0x03, 0x00, 0x00, 0x33, 0xdb, 0x3b};
REWRITE("InterfaceWalks::RowGiven", 0x5122f0, first_0x5122f0, (&row_given), &g_interface_walks);
