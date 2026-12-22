// Small functions that reach a part of another object through its interface table and then do one thing with it.
//
// Objects are held through handles; what a caller wants is one of the object's interfaces, found by the class id kept in a
// global (find_interface in wave.h: none when the handle has no object, or the object's class has no such interface).
// Three ways of holding are used here:
//   - a handle in a field:                           part_of(self + field, ID), looked up every time;
//   - a reference that keeps what it found:          kept_part<ID>(self + field): {handle, ..., +0x10 the part, +0x14 looked up};
//   - arrays and lists of either, walked one by one.
// Where the game does not check for "no such interface" neither do these: it is a mistake of the caller's, and faults alike.
#include "wave.h"

namespace {

volatile long g_interface_calls;

template <class T = uint32_t> T &field(void *object, uint32_t at) { return *(T *)((uint8_t *)object + at); }

// a member function of the game's, and a virtual one (by its place in the table, in bytes)
template <class R = uint32_t, class... A> R tell(uint32_t function, void *object, A... a) {
    return ((R(__thiscall *)(void *, A...))function)(object, a...);
}
template <class R = uint32_t, class... A> R ask(void *object, uint32_t slot, A... a) {
    return ((R(__thiscall *)(void *, A...))field<uint32_t>(*(void **)object, slot))(object, a...);
}
template <class R = void *> R singleton(uint32_t function) { return ((R(__cdecl *)())function)(); }

uint8_t *part_of(void *holder, uint32_t id) { return (uint8_t *)find_interface(*(uint8_t **)holder, (const int32_t *)id); }
bool has_object(void *holder) { return field(*(void **)holder, 0xc) != 0; }
template <uint32_t ID> uint8_t *kept_part(void *holder) { return (uint8_t *)ref_interface<ID>((uint8_t *)holder - 4); }

// the array of holders whose items are `stride` apart, each holder `at` into its item
struct Holders {
    uint8_t *self;
    uint32_t items, count, stride, at;
    int32_t size() const { return field<int32_t>(self, count); }
    uint8_t *operator[](int32_t i) const { return field<uint8_t *>(self, items) + i * stride + at; }
};

// a list of values between its first node and an end node that has no next
template <class F> void each_value(Node *node, F f) {
    while (node && node->next) {
        f((uint8_t *)node->value);
        node = node->next;
    }
}

// ---- one kept part, asked one thing -------------------------------------------------------------------------------------

// passed on to the part's own function, with the arguments given and at times some of the holder's fields
template <uint32_t REF, uint32_t ID, uint32_t CALL, class... A> uint32_t __thiscall pass_on(uint8_t *self, A... a) {
    g_interface_calls++;
    return tell(CALL, kept_part<ID>(self + REF), a...);
}

// the holders of a 0x13ce3bc part: {+8 its reference, +0x20 a flag (its lowest bit) and +0x21 a number, given along}
const uint32_t FLAGGED = 0x13ce3bc;
uint32_t __thiscall flagged_ask(uint8_t *self) {
    g_interface_calls++;
    uint8_t *const part = kept_part<FLAGGED>(self + 8);
    return tell(0xaba650, part, (uint32_t)self[0x21]);
}
uint32_t __thiscall flagged_ask_usable(uint8_t *self) {   // (its answer -2: not)
    g_interface_calls++;
    uint8_t *const part = kept_part<FLAGGED>(self + 8);
    return tell(0xaba650, part, (uint32_t)self[0x21]) == 0xfffffffeu;
}
uint32_t __thiscall flagged_ask_for(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    return tell(0xaba730, kept_part<FLAGGED>(self + 8), what, self);
}
uint32_t __thiscall flagged_ask_one(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    uint8_t *const part = kept_part<FLAGGED>(self + 8);
    return tell(0xabb850, part, (uint32_t)self[0x21], what);
}
uint32_t __thiscall flagged_ask_both(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    uint8_t *const part = kept_part<FLAGGED>(self + 8);
    return tell(0xabb6f0, part, (uint32_t)self[0x21], self[0x20] & 1u, what);
}
uint32_t __thiscall flagged_ask_flags(uint8_t *self) {
    g_interface_calls++;
    uint8_t *const part = kept_part<FLAGGED>(self + 8);
    return tell(0xab0780, part, (uint32_t)self[0x21], self[0x20] & 1u);
}
uint32_t __thiscall flagged_give_self(uint8_t *self) {
    g_interface_calls++;
    return tell(0xaadf90, kept_part<FLAGGED>(self + 8), self);
}
void *__thiscall flagged_fill(uint8_t *self, void *room) {   // (into the room given)
    g_interface_calls++;
    uint8_t *const part = kept_part<FLAGGED>(self + 8);
    tell(0xaae920, part, room, (uint32_t)self[0x21]);
    return room;
}

uint32_t __thiscall value_behind_kept(uint8_t *self) {
    g_interface_calls++;
    return *tell<uint32_t *>(0xb92840, kept_part<0x13d0218>(self + 0x84));
}
uint32_t __thiscall kept_slot_20(uint8_t *self) {
    g_interface_calls++;
    return ask(kept_part<0x13d0188>(self + 0xe4), 0x20);
}
uint8_t __thiscall kept_slot_24_or_true(uint8_t *self) {   // (without a part: true)
    g_interface_calls++;
    uint8_t *const part = kept_part<0x13cee84>(self + 0x7c);
    return part ? ask<uint8_t>(part, 0x24) : 1;
}
uint32_t __thiscall kept_ask_or_none(uint8_t *self) {
    g_interface_calls++;
    uint8_t *const part = kept_part<0x13ce7e0>(self + 0x80);
    return part ? tell(0xb7a5a0, part) : 0;
}
void __thiscall mark_and_give(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    self[0xe4] = 1;
    if (uint8_t *const part = kept_part<0x13d0074>(self + 0xcc)) tell(0xb7c5f0, part, what);
}
uint32_t __thiscall find_named(uint8_t *self, uint32_t a, uint32_t b) {
    g_interface_calls++;
    uint8_t *const part = kept_part<0x130b540>(self + 4);
    return tell(0x821020, part, field(self, 0x1c), a, b, 1u);
}
uint32_t __thiscall find_named_in(uint8_t *self, uint32_t a, uint32_t b, uint32_t c) {
    g_interface_calls++;
    uint8_t *const part = kept_part<0x130b540>(self + 4);
    return tell(0x8211f0, part, field(self, 0x1c), a, b, c, 1u);
}
uint32_t __thiscall ask_kind_23(uint8_t *self) {
    g_interface_calls++;
    return tell(0x5eb160, kept_part<0x12f565c>(self + 0x44), 0x23u);
}
uint32_t __thiscall end_and_clear(uint8_t *self) {   // (what the part has is ended, and the holder's own list at +0x90 emptied)
    g_interface_calls++;
    tell(0x7cadd0, tell<void *>(0x4d1840, kept_part<0x12f565c>(self + 0x44)));
    field<int32_t>(self, 0x6c) = -1;
    return tell(0x5f02b0, self + 0x90, 0u);
}
uint32_t __thiscall ask_if_allowed(uint8_t *self) {
    g_interface_calls++;
    if (!(uint8_t)tell(0x4cdf90, self)) return 0;
    uint8_t *const part = kept_part<0x12f5544>(self + 0x3c);
    return tell(0x5a7300, part, field(self, 0x54));
}
void *__thiscall flagged_fill_both(uint8_t *self, void *room) {
    g_interface_calls++;
    uint8_t *const part = kept_part<FLAGGED>(self + 8);
    tell(0xab23c0, part, room, (uint32_t)self[0x21], self[0x20] & 1u);
    return room;
}
uint32_t __thiscall set_and_refresh(uint8_t *self, uint32_t value) {
    g_interface_calls++;
    field(kept_part<0x13ce468>(self + 0xec), 0x40) = value;
    return tell(0xacb0e0, self);
}
void __thiscall show_state(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    uint8_t *const part = kept_part<0x13cea98>(self + 0x44);
    if (part) tell(0xb53850, part, field(part, 0xc8) != 0 ? 2u : 1u, what);
}
uint32_t __thiscall text_given_on(uint8_t *self, uint32_t text) {
    g_interface_calls++;
    tell(0x59e020, kept_part<0x12f54e0>(self + 0x364), text);
    return tell(0x5a52f0, self);
}
uint32_t __thiscall told_and_shown(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    tell(0x534e60, self, what);
    uint8_t *const part = kept_part<0x12f54e0>(self + 0x324);
    return ask(part + 0x40, 0x80, what);
}
void __thiscall end_if_open(uint8_t *self) {
    g_interface_calls++;
    if (!self[0x860]) return;
    tell(0x59c580, kept_part<0x12f54e0>(self + 0x364), 1u);
    self[0x860] = 0;
}
void __thiscall owner_told(uint8_t *self) {
    g_interface_calls++;
    if (field(self, 0x128)) tell(0xaf67e0, kept_part<0x13ce628>(field<uint8_t *>(self, 0x108) + 0xc0), field(self, 0x128));
}
void __thiscall drop_if_kept(uint8_t *self, void *what) {
    g_interface_calls++;
    if (what && what == kept_part<0x12f537c>(self + 0x200)) tell(0x5cc680, self, what);
}
bool __thiscall track_has_station(uint8_t *self) {
    g_interface_calls++;
    if (!tell(0x5d4f10, self)) return false;
    return kept_part<0x12f5608>(tell<uint8_t *>(0x5d4f10, self) + 0x178) != nullptr;
}
bool __thiscall has_any_named(uint8_t *self, uint32_t which) {
    g_interface_calls++;
    uint8_t *const found = tell<uint8_t *>(0xb89270, kept_part<0x13d0188>(self + 0xe4), which);
    return found && field<int32_t>(found, 0x94) > 0;
}
uint32_t __thiscall place_in_owner(uint8_t *self) {   // (worked out once: -2 until then)
    g_interface_calls++;
    if (field<int32_t>(self, 0x908) == -2) field(self, 0x908) = tell(0x5aa650, tell<void *>(0x560f80, kept_part<0x12f537c>(self + 0x16c)), self);
    return field(self, 0x908);
}
uint32_t __thiscall by_number_or_kept(uint8_t *self) {
    g_interface_calls++;
    if (field<int32_t>(self, 0x124) < 0) return (uint32_t)(uintptr_t)kept_part<0x1310f90>(self + 0x12c);
    void *const all = tell<void *>(0xac2c50, singleton(0x477870));
    return ((uint32_t(__fastcall *)(void *, uint32_t))0xaadee0)(all, field(self, 0x124));
}
// a state (+0x60) moved on when it is the kept part that finished
template <uint32_t FROM, uint32_t TO, bool CLEAR> bool __thiscall state_moved_on(uint8_t *self, void *finished) {
    g_interface_calls++;
    if (finished != kept_part<0x12f537c>(self + 0x240)) return false;
    if (field(self, 0x60) == FROM) {
        ask(self, 0x34, TO);
        if (CLEAR) field(self, 0x70) = 0;
    }
    return true;
}
// the pieces of a track, from the kept one on, each told
void __thiscall pieces_shown(uint8_t *self, uint32_t how) {
    g_interface_calls++;
    for (uint8_t *piece = kept_part<0x12f5638>(self + 0x30); piece; piece = tell<uint8_t *>(0x5d49d0, piece)) ask(piece + 0x40, 0x80, how);
}
void __thiscall pieces_told(uint8_t *self, uint32_t a, uint32_t b) {
    g_interface_calls++;
    for (uint8_t *piece = kept_part<0x12f5638>(self + 0x70); piece; piece = tell<uint8_t *>(0x5d4970, piece)) tell(0x5d9bd0, piece, a, b);
}
void __thiscall chain_told(uint8_t *self) {
    g_interface_calls++;
    for (uint8_t *link = tell<uint8_t *>(0xab0ad0, self); link; link = kept_part<0x13ce028>(link + 0x154)) tell(0xaa8ac0, link);
}

// ---- kept parts in arrays -----------------------------------------------------------------------------------------------
template <uint32_t ITEMS, uint32_t STRIDE, uint32_t AT, uint32_t ID> void *__thiscall kept_at(uint8_t *self, int32_t i) {
    g_interface_calls++;
    return kept_part<ID>(field<uint8_t *>(self, ITEMS) + i * STRIDE + AT);
}
void *__thiscall kept_at_checked(uint8_t *self, int32_t i) {
    g_interface_calls++;
    if (i < 0 || i >= field<int32_t>(self, 0x34)) return nullptr;
    return kept_part<0x13cdf10>(field<uint8_t *>(self, 0x30) + i * 0x2c + 0x14);
}
void *__thiscall kept_at_if_used(uint8_t *self, int32_t i) {
    g_interface_calls++;
    uint8_t *const row = field<uint8_t *>(self, 0x74) + i * 0xb8;
    return row[0] ? kept_part<0x13d0634>(row + 0x60) : nullptr;
}
void *__thiscall kept_of_found(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    uint8_t *const found = tell<uint8_t *>(0x518300, self, what);
    return found ? kept_part<0x12f5300>(found + 0x10) : nullptr;
}
void *__thiscall kept_at_random(uint8_t *self) {   // (any one of them)
    g_interface_calls++;
    const int32_t i = singleton<int32_t>(0x4751e0) % field<int32_t>(self, 0x6c);
    return kept_part<0x130b540>(field<uint8_t *>(self, 0x48) + i * 0x1c + 4);
}
void *__thiscall last_of_stack(uint8_t *self) {
    g_interface_calls++;
    const int32_t n = field<int32_t>(self, 0x78);
    return n ? kept_part<0x13d0058>(field<uint8_t *>(self, 0x7c) + (n - 1) * 0x1c + 4) : nullptr;
}
void *__thiscall last_of_several(uint8_t *self) {   // (the first of all is not given)
    g_interface_calls++;
    const int32_t n = field<int32_t>(self, 0x1d8);
    return n > 1 ? kept_part<0x130bbec>(field<uint8_t *>(self, 0x1d4) + (n - 1) * 0x1c + 4) : nullptr;
}
void __thiscall stack_ended(uint8_t *self) {   // (from the last back; one that is gone ends it)
    g_interface_calls++;
    void *last = tell<void *>(0xb44da0, self);
    while (last) {
        tell(0xb7aad0, last, 1u);
        const int32_t left = --field<int32_t>(self, 0x78);
        if (left <= 0 - 1) return;
        last = kept_part<0x13d0058>(field<uint8_t *>(self, 0x7c) + left * 0x1c + 4);
    }
}
uint32_t __thiscall given_to_kept(uint8_t *self, int32_t i, uint32_t what) {
    g_interface_calls++;
    uint8_t *const part = kept_part<0x13ce600>(field<uint8_t *>(self, 0x4c) + i * 0x1c + 4);
    tell(0xaf3530, self, i);
    return tell(0xaf3640, self, what, part);
}

// ---- kept parts in lists ------------------------------------------------------------------------------------------------
void __thiscall list_told(uint8_t *self) {
    g_interface_calls++;
    each_value(field<Node *>(self, 0x6c), [](uint8_t *item) { tell(0x9238e0, kept_part<0x133a158>(item + 4)); });
}
void __thiscall list_given(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    each_value(field<Node *>(self, 0x6c), [what](uint8_t *item) { tell(0x919be0, kept_part<0x133a158>(item + 4), what); });
}
// each part shown to the visitor, which is held meanwhile (+0xf8 its count of holders; the last to let go destroys it)
void __thiscall list_visited(uint8_t *self, uint8_t *visitor) {
    g_interface_calls++;
    ++field(visitor, 0xf8);
    each_value(*field<Node **>(self, 0x40), [visitor](uint8_t *item) {
        if (uint8_t *const part = part_of(item + 4, 0x1310f90)) tell(0x86f5b0, visitor, part);
    });
    if (--field(visitor, 0xf8) == 0) ask(visitor, 0xe4);
}
void *__fastcall owner_in_world(uint8_t *self) {   // the first of the world's things whose part this is
    g_interface_calls++;
    for (Node *node = *(Node **)0x10f28e8; node && node->next; node = node->next) {
        uint8_t *const thing = (uint8_t *)node->value;
        if (!thing) return nullptr;
        if (part_of(thing + 0xb4, 0x13ce968) == self) return thing;
    }
    return nullptr;
}

// ---- a part behind a handle, looked up each time ------------------------------------------------------------------------
template <uint32_t REF, uint32_t ID, uint32_t CALL> uint32_t __thiscall part_asked(uint8_t *self) {   // (told even that there is none)
    g_interface_calls++;
    return tell(CALL, part_of(self + REF, ID));
}
void __thiscall part_asked_if_object(uint8_t *self) {
    g_interface_calls++;
    if (has_object(self + 0x44)) tell(0x7ab580, part_of(self + 0x44, 0x1306c7c));
}
void __thiscall part_given_if_any(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    if (uint8_t *const part = part_of(self + 0x44, 0x12f7ecc)) tell(0x640b20, part, what);
}
uint32_t __thiscall part_given_or_none(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    uint8_t *const part = part_of(self + 0x148, 0x1306910);
    return part ? tell(0x7729f0, part, what) : 0;
}
void *__thiscall part_if_counted(uint8_t *self) {
    g_interface_calls++;
    return field(self, 0x48) ? part_of(self + 0x50, 0x130654c) : nullptr;
}
template <uint32_t FIRST, uint32_t ID> void *__thiscall part_in_row(uint8_t *self, int32_t i) {
    g_interface_calls++;
    return part_of(self + FIRST + i * 0x14, ID);
}
// the part of what the list's first item holds
template <uint32_t LIST, uint32_t AT, uint32_t ID> void *__thiscall first_part(uint8_t *self) {
    g_interface_calls++;
    Node *const first = field<Node *>(self, LIST);
    return first->next ? part_of((uint8_t *)first->value + AT, ID) : nullptr;
}
void *__thiscall part_looked_up_for_index(uint8_t *self, uint32_t key) {
    g_interface_calls++;
    const uint32_t i = tell(0x495220, self + 0x1c, key);
    return i < field(self, 0x30) ? part_of(field<uint8_t *>(self, 0x14) + i * 0x24 + 4, 0x13070dc) : nullptr;
}
void __thiscall open_it(uint8_t *self) {
    g_interface_calls++;
    if (uint8_t *const part = part_of(self + 0x4c, 0x13417cc)) tell(0x9d4e40, part, 1u), tell(0x9d4e50, part, 0u, 0u);
}
void __thiscall close_it(uint8_t *self) {
    g_interface_calls++;
    if (uint8_t *const part = part_of(self + 0x4c, 0x13417cc)) tell(0x9d4e40, part, 0u), tell(0x9d4ea0, part);
    if (void *const shown = field<void *>(self, 0x70)) ask(shown, 0, 1u);
    field(self, 0x70) = 0;
}
void ready(uint8_t *object) {   // (made ready the first time it is needed)
    if (!(object[0x2c] & 1)) tell(0x800860, object);
}
void *__thiscall ready_part(uint8_t *self) {
    g_interface_calls++;
    ready(field<uint8_t *>(field<void *>(self, 0x8c), 0xc));
    return part_of(self + 0x8c, 0x1310f90);
}
void __thiscall part_value_taken(uint8_t *self) {
    g_interface_calls++;
    uint8_t *const part = part_of(self + 0x44, 0x1342780);
    ready(part);
    field(self, 0x58) = field(part, 0x48);
}
uint32_t __thiscall part_number_taken(uint8_t *self) {
    g_interface_calls++;
    field(self, 0xbc) = ask(part_of(self + 0x44, 0x12f4c64), 0x9c);
    return tell(0x4d1ab0, self, 5u);
}
uint32_t __thiscall own_or_part_number(uint8_t *self) {
    g_interface_calls++;
    uint8_t *const part = part_of(self + 0x23c, 0x13063bc);
    void *const own = field<void *>(self, 0x140);
    return field(part && !field(own, 0xc) ? field<void *>(part, 0x78) : own, 0xc);
}
void __thiscall part_noted(uint8_t *self) {
    g_interface_calls++;
    field<void *>(self, 0xcc) = part_of(self + 0x4c, 0x1341524);
}
void __thiscall watcher_set(uint8_t *self, void *watcher) {
    g_interface_calls++;
    uint8_t *const part = part_of(self + 0x130, 0x1310f90);
    field<void *>(self, 0x16c) = watcher;
    if (watcher) ask(watcher, 0xc, part);
}
uint32_t __thiscall part_inner_number(uint8_t *self) {
    g_interface_calls++;
    return field(field<void *>(part_of(self + 0x44, 0x13cde74), 0x1a8), 8);
}
void *__thiscall entry_part(uint8_t *self) {
    g_interface_calls++;
    uint8_t *const entry = self + 0x140;
    if (!entry[0] || !*tell<uint8_t *>(0xaa3240, entry, field(entry, 0x20))) return nullptr;
    return part_of(entry + 8, FLAGGED);
}
uint32_t __thiscall part_number_passed(uint8_t *self) {
    g_interface_calls++;
    uint8_t *const part = part_of(self + 0x44, 0x12f51b4);
    tell(0x552c50, self);
    return tell(0x4d2800, self, 5u, ask(part, 0x178, field(self, 0xbc)));
}
void __thiscall selection_shown(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    uint8_t *const part = part_of(self + 0x18, 0x130b5c8);
    if (!part || !self[0x29]) return;
    uint32_t visitor[2];
    tell(0x8294a0, part, tell<void *>(0x828540, visitor, what));
}
uint32_t __thiscall flag_shown(uint8_t *self) {   // (self is a part itself, 0x118 into its window)
    g_interface_calls++;
    field(self, 0x28) = part_of(self + 0x18, 0x13412b8)[0x4d] != 0;
    ask(self - 0x118, 0xf4);
    return ask(field<void *>(self, 0x10), 0xe4);
}
void __thiscall rows_at_current(uint8_t *self) {
    g_interface_calls++;
    const int32_t i = field<int32_t>(self, 0x10);
    if (i < field<int32_t>(self, 0xc)) tell(0x7446d0, part_of(field<uint8_t *>(self, 4) + i * 0x14 + 4, 0x13064bc), self + 0x14, field(self, 0x20));
}
void __thiscall left_it(uint8_t *self) {
    g_interface_calls++;
    tell(0x671630, self);
    if (!part_of(self + 0x130, 0x1310f90)) return;
    if (void *const watcher = field<void *>(self, 0x16c))
        ask(watcher, 8);
    else
        tell(0x6621b0, singleton(0x41b0b0), 0u);
}
void __thiscall entered_it(uint8_t *self) {
    g_interface_calls++;
    tell(0x671620, self);
    uint8_t *const part = part_of(self + 0x130, 0x1310f90);
    if (!part) return;
    if (void *const watcher = field<void *>(self, 0x16c)) {
        ask(watcher, 4, part);
    } else {
        tell(0x6630d0, singleton(0x41b0b0), part);
        tell(0x6621b0, singleton(0x41b0b0), 1u);
    }
}
void __thiscall page_built(uint8_t *self) {
    g_interface_calls++;
    tell(0x7266b0, self);
    tell(0x72e7c0, self, 1u);
    if (part_of(self + 0xd8, 0x1306444) && !field<Node *>(self, 0xe8)->next) tell(0x736a90, tell<void *>(0x7291a0, self), 1u);
}
void __thiscall page_started(uint8_t *self) {   // (one whose part will not take it is destroyed)
    g_interface_calls++;
    field(self, 0xb0) = 4;
    field(self, 0xb4) = 3;
    uint8_t *const part = part_of(self + 0x58, 0x1309020);
    if (!part || !ask<uint8_t>(part, 0x108, 2u, 0u)) ask(self, 0, 1u);
}
uint8_t __thiscall can_be_put(uint8_t *self, uint8_t *thing) {
    g_interface_calls++;
    if (uint8_t *const part = part_of(thing + 0xbc, 0x130bbec))
        if (ask(part + 0x40, 0x48) == ask(self, 0x48)) return 1;
    if (field(field<void *>(thing, 0x9c), 0x48) == 0x27) return 1;
    return tell<uint8_t>(0x849d80, self, thing);
}
void *__thiscall either_part(uint8_t *self) {
    g_interface_calls++;
    uint8_t *const part = part_of(self + 0x78, 0x130646c);
    return part ? part : tell<void *>(0x71df50, part_of(self + 0x78, 0x130647c));
}
void __thiscall attached_shown(uint8_t *self) {
    g_interface_calls++;
    ask(part_of(self + 0x44, 0x12f51b4), 0x12c, self);
    if (!ask(self, 0x68)) return;
    if (field<int32_t>(ask<void *>(self, 0x68), 0x3d4) > 0) tell(0x5ae770, ask<void *>(self, 0x68), self);
    field(self, 0xf4) = 2;
}
void __thiscall contents_destroyed(uint8_t *self) {   // (a whole group gives its members up one by one)
    g_interface_calls++;
    if (!has_object(self + 0x4c)) return;
    uint8_t *const part = part_of(self + 0x4c, 0x1306920);
    if (!field(part, 0x48)) {
        ask(part, 0, 1u);
        return;
    }
    while (has_object(self + 0x4c))
        if (void *const member = tell<void *>(0x773710, part, 0u)) ask(member, 0, 1u);
}

// ---- parts behind arrays of handles -------------------------------------------------------------------------------------

// each part, there or not
template <class F> int32_t each_part(const Holders &all, uint32_t id, F f) {
    int32_t i = 0;
    for (; i < all.size(); i++) f(part_of(all[i], id));
    return all.size();
}
template <class F> int32_t each_part_there(const Holders &all, uint32_t id, F f) {
    return each_part(all, id, [&f](uint8_t *part) { if (part) f(part); });
}
template <class F> bool any_part(const Holders &all, uint32_t id, F f) {
    for (int32_t i = 0; i < all.size(); i++)
        if (f(part_of(all[i], id))) return true;
    return false;
}

// the members (0x130654c) of a group: {+0x48 how many, +0x60 their holders}, or as another part of it sees them {+8, +0x20}
const uint32_t MEMBER = 0x130654c;
Holders members(uint8_t *self) { return {self, 0x60, 0x48, 0x14, 4}; }
Holders members_from_part(uint8_t *self) { return {self, 0x20, 8, 0x14, 4}; }
uint32_t &state(uint8_t *member) { return field(member, 0x190); }
uint32_t &step(uint8_t *member) { return field(member, 0x194); }

int32_t __thiscall members_said(uint8_t *self) {
    g_interface_calls++;
    return each_part(members(self), MEMBER, [](uint8_t *m) { tell(0x7cd220, m, 0xeu, 3u); });
}
int32_t __thiscall members_given(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    return each_part(members(self), MEMBER, [what](uint8_t *m) { tell(0x768f80, m, what); });
}
int32_t __thiscall members_stopped(uint8_t *self) {   // (but for those stopping by themselves)
    g_interface_calls++;
    return each_part(members(self), MEMBER, [](uint8_t *m) { if (state(m) != 0x15) tell(0x7cadd0, m); });
}
void *__thiscall member_waiting(uint8_t *self) {
    g_interface_calls++;
    for (int32_t i = 0; i < members(self).size(); i++) {
        uint8_t *const m = part_of(members(self)[i], MEMBER);
        if (state(m) == 0x10 && step(m) == 4) return m;
    }
    return nullptr;
}
bool __thiscall any_member_with(uint8_t *self, uint32_t flags) {
    g_interface_calls++;
    return any_part(members(self), MEMBER, [flags](uint8_t *m) { return (field(m, 0x2ac) & flags) != 0; });
}
bool __thiscall all_members_ready(uint8_t *self) {
    g_interface_calls++;
    return !any_part(members(self), MEMBER, [](uint8_t *m) { return state(m) != 0xd || step(m) != 4; });
}
bool __thiscall any_member_busy(uint8_t *self) {
    g_interface_calls++;
    return any_part(members(self), MEMBER, [](uint8_t *m) { return state(m) != 0 && (state(m) != 0x10 || step(m) == 2); });
}
int32_t __thiscall members_leaving(uint8_t *self) {
    g_interface_calls++;
    int32_t n = 0;
    each_part(members(self), MEMBER, [&n](uint8_t *m) { n += state(m) == 0x10 && step(m) == 6; });
    return n;
}
bool __thiscall any_member_marked(uint8_t *self) {
    g_interface_calls++;
    return any_part(members_from_part(self), MEMBER, [](uint8_t *m) { return m[0x404] != 0; });
}
bool __thiscall any_member_holding(uint8_t *self) {
    g_interface_calls++;
    return any_part(members_from_part(self), MEMBER, [](uint8_t *m) { return field<int32_t>(m, 0x45c) > 0; });
}
bool __thiscall any_member_riding(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    return any_part(members_from_part(self), MEMBER, [what](uint8_t *m) { return tell(0x7cab10, m) == what; });
}
bool __thiscall any_member_says(uint8_t *self) {
    g_interface_calls++;
    return any_part(members_from_part(self), MEMBER, [](uint8_t *m) { return ask<uint8_t>(m + 0x400, 0x40) != 0; });
}
bool __thiscall any_member_knows(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    return any_part(members_from_part(self), MEMBER, [what](uint8_t *m) { return ask<uint8_t>(m + 0x400, 0x18, what) != 0; });
}

void *__thiscall first_there(uint8_t *self) {
    g_interface_calls++;
    const Holders all{self, 0x138, 0x13c, 0x14, 4};
    for (int32_t i = 0; i < all.size(); i++)
        if (uint8_t *const part = part_of(all[i], 0x13061d8)) return part;
    return nullptr;
}
int32_t __thiscall parts_visited(uint8_t *self, void *visitor) {
    g_interface_calls++;
    return each_part_there(Holders{self, 0x138, 0x13c, 0x14, 4}, 0x130b5e8, [visitor](uint8_t *part) { ask(visitor, 0, part); });
}
// each part's own function given one thing
template <uint32_t ITEMS, uint32_t COUNT, uint32_t ID, uint32_t SLOT> int32_t __thiscall parts_given(uint8_t *self, uint32_t what) {
    g_interface_calls++;
    return each_part_there(Holders{self, ITEMS, COUNT, 0x14, 4}, ID, [what](uint8_t *part) { ask(part, SLOT, what); });
}
int32_t __thiscall lights_on(uint8_t *self) {
    g_interface_calls++;
    return each_part_there(Holders{self, 0x6c, 0x70, 0x28, 0x10}, 0x13417cc, [](uint8_t *part) { tell(0x9c7a10, field<void *>(part, 0xcc), 1u); });
}
int32_t __thiscall all_open(uint8_t *self) {
    g_interface_calls++;
    return each_part_there(Holders{self, 0x58, 0x5c, 0x14, 4}, 0x13417cc, [](uint8_t *part) { tell(0x9d4e40, part, 1u), tell(0x9d4e50, part, 0u, 0u); });
}
int32_t __thiscall all_closed(uint8_t *self) {
    g_interface_calls++;
    return each_part_there(Holders{self, 0x58, 0x5c, 0x14, 4}, 0x13417cc, [](uint8_t *part) { tell(0x9d4e40, part, 0u), tell(0x9d4ea0, part); });
}
void __thiscall unused_destroyed(uint8_t *self) {   // (from the last back)
    g_interface_calls++;
    for (int32_t i = field<int32_t>(self, 8) - 1; i >= 0; i--) {
        uint8_t *const part = part_of(field<uint8_t *>(self, 0) + i * 0x14 + 4, 0x13d05fc);
        if (!field(part, 0x50)) ask(part, 0, 1u);
    }
}
int32_t __thiscall sizes_added(uint8_t *self) {
    g_interface_calls++;
    int32_t sum = 0;
    each_part_there(Holders{self, 0x68, 0x6c, 0x38, 4}, 0x1310f90, [&sum](uint8_t *part) { sum += ask<int32_t>(part + 0x40, 0); });
    return sum;
}
int32_t __thiscall costs_added(uint8_t *self) {   // (as many as the kind has places for; an empty one costs nothing)
    g_interface_calls++;
    int32_t sum = 0;
    for (int32_t i = 0; i < field<int32_t>(field<void *>(self, 0), 0x6c); i++) {
        uint8_t *const holder = field<uint8_t *>(self, 0x44) + i * 0x14 + 4;
        if (has_object(holder)) sum += ask<int32_t>(tell<uint8_t *>(0x827eb0, part_of(holder, 0x130b5c8)) + 0x40, 0);
    }
    return sum;
}
void __thiscall parts_of_kind(uint8_t *self, void *visitor, uint8_t a, uint8_t b, uint8_t c) {   // (shown to the visitor: those with the three marks)
    g_interface_calls++;
    for (uint32_t i = 0; i < field(self, 0x30); i++) {
        uint8_t *const holder = field<uint8_t *>(self, 0x14) + i * 0x24 + 4;
        if (!has_object(holder)) continue;
        uint8_t *const part = part_of(holder, 0x13070dc);
        if (part[0x4c] == a && part[0x4d] == b && part[0x4e] == c) ask(visitor, 0, part);
    }
}

// seven places at +0x60, each with a part that has its kind at +0xa0 {+0x28 flags, +0x30 more of them}
const uint32_t PLACES = 7;
uint8_t *place(uint8_t *self, uint32_t i) { return part_of(self + 0x60 + i * 0x14, 0x1342768); }
void __thiscall places_refreshed(uint8_t *self) {
    g_interface_calls++;
    for (uint32_t i = 0; i < PLACES; i++) {
        uint8_t *const part = place(self, i), *const kind = part ? field<uint8_t *>(part, 0xa0) : nullptr;
        if (kind && (kind[0x30] & 8)) tell(0x784320, self, i);
    }
}
int32_t place_like(uint8_t *self, uint32_t mask, uint32_t wanted) {   // the first whose flags, where the mask looks, are those wanted (-1: none)
    for (uint32_t i = 0; i < PLACES; i++) {
        uint8_t *const part = place(self, i);
        if (part && !((field(field<void *>(part, 0xa0), 0x28) ^ wanted) & mask)) return (int32_t)i;
    }
    return -1;
}
bool __thiscall has_place_like(uint8_t *self, uint32_t mask, uint32_t wanted) {
    g_interface_calls++;
    return place_like(self, mask, wanted) >= 0;
}
int32_t __thiscall find_place_like(uint8_t *self, uint32_t mask, uint32_t wanted) {
    g_interface_calls++;
    return place_like(self, mask, wanted);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xac5ee0[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x1c, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x47, 0x08, 0x56};
REWRITE("InterfaceCalls::FlaggedAsk", 0xac5ee0, first_0xac5ee0, (&flagged_ask), &g_interface_calls);
static const uint8_t first_0xac5f40[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x1c, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x47, 0x08, 0x56};
REWRITE("InterfaceCalls::FlaggedAskUsable", 0xac5f40, first_0xac5f40, (&flagged_ask_usable), &g_interface_calls);
static const uint8_t first_0xac5c40[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x1c, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x47, 0x08, 0x56};
REWRITE("InterfaceCalls::FlaggedAskFor", 0xac5c40, first_0xac5c40, (&flagged_ask_for), &g_interface_calls);
static const uint8_t first_0xac64e0[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x1c, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x47, 0x08, 0x56};
REWRITE("InterfaceCalls::FlaggedAskOne", 0xac64e0, first_0xac64e0, (&flagged_ask_one), &g_interface_calls);
static const uint8_t first_0xac6470[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x1c, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x46, 0x08, 0x57};
REWRITE("InterfaceCalls::FlaggedAskBoth", 0xac6470, first_0xac6470, (&flagged_ask_both), &g_interface_calls);
static const uint8_t first_0xac6400[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x1c, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x46, 0x08, 0x57};
REWRITE("InterfaceCalls::FlaggedAskFlags", 0xac6400, first_0xac6400, (&flagged_ask_flags), &g_interface_calls);
static const uint8_t first_0xac5bd0[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x1c, 0x84, 0xc0, 0x75, 0x4c, 0x8b, 0x47, 0x08, 0x56};
REWRITE("InterfaceCalls::FlaggedGiveSelf", 0xac5bd0, first_0xac5bd0, (&flagged_give_self), &g_interface_calls);
static const uint8_t first_0xac62c0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x1c, 0x84, 0xc0, 0x75, 0x3a, 0x8b, 0x47, 0x08};
REWRITE("InterfaceCalls::FlaggedFill", 0xac62c0, first_0xac62c0, (&flagged_fill), &g_interface_calls);
static const uint8_t first_0xb87720[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x98, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceCalls::ValueBehindKept", 0xb87720, first_0xb87720, (&value_behind_kept), &g_interface_calls);
static const uint8_t first_0xb88200[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xf8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceCalls::KeptSlot20", 0xb88200, first_0xb88200, (&kept_slot_20), &g_interface_calls);
static const uint8_t first_0xb7bfa0[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x90, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x42, 0x8b};
REWRITE("InterfaceCalls::KeptSlot24OrTrue", 0xb7bfa0, first_0xb7bfa0, (&kept_slot_24_or_true), &g_interface_calls);
static const uint8_t first_0xb1bb50[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x94, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceCalls::KeptAskOrNone", 0xb1bb50, first_0xb1bb50, (&kept_ask_or_none), &g_interface_calls);
static const uint8_t first_0xb247e0[] = {0x56, 0x8b, 0xf1, 0xc6, 0x86, 0xe4, 0x00, 0x00, 0x00, 0x01, 0x8a, 0x86, 0xe0, 0x00};
REWRITE("InterfaceCalls::MarkAndGive", 0xb247e0, first_0xb247e0, (&mark_and_give), &g_interface_calls);
static const uint8_t first_0x815230[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x18, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x46, 0x04, 0x57};
REWRITE("InterfaceCalls::FindNamed", 0x815230, first_0x815230, (&find_named), &g_interface_calls);
static const uint8_t first_0x8151c0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x18, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x46, 0x04, 0x57};
REWRITE("InterfaceCalls::FindNamedIn", 0x8151c0, first_0x8151c0, (&find_named_in), &g_interface_calls);
static const uint8_t first_0x5f0590[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x58, 0x84, 0xc0, 0x75, 0x4d, 0x8b, 0x47, 0x44, 0x56};
REWRITE("InterfaceCalls::AskKind23", 0x5f0590, first_0x5f0590, (&ask_kind_23), &g_interface_calls);
static const uint8_t first_0x5f0600[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x58, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x47, 0x44, 0x56};
REWRITE("InterfaceCalls::EndAndClear", 0x5f0600, first_0x5f0600, (&end_and_clear), &g_interface_calls);
static const uint8_t first_0x4ce0e0[] = {0x57, 0x8b, 0xf9, 0xe8, 0xa8, 0xfe, 0xff, 0xff, 0x84, 0xc0, 0x75, 0x04, 0x33, 0xc0};
REWRITE("InterfaceCalls::AskIfAllowed", 0x4ce0e0, first_0x4ce0e0, (&ask_if_allowed), &g_interface_calls);
static const uint8_t first_0xac6250[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x1c, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x08};
REWRITE("InterfaceCalls::FlaggedFillBoth", 0xac6250, first_0xac6250, (&flagged_fill_both), &g_interface_calls);
static const uint8_t first_0xacb570[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x00, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceCalls::SetAndRefresh", 0xacb570, first_0xacb570, (&set_and_refresh), &g_interface_calls);
static const uint8_t first_0xb53b20[] = {0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x58, 0x84, 0xc0, 0x75, 0x3c, 0x8b, 0x47, 0x44, 0x56};
REWRITE("InterfaceCalls::ShowState", 0xb53b20, first_0xb53b20, (&show_state), &g_interface_calls);
static const uint8_t first_0x5ae3e0[] = {0x56, 0x57, 0x51, 0x8b, 0xf9, 0x8b, 0x4c, 0x24, 0x10, 0x8b, 0xc4, 0x89, 0x08, 0x8a};
REWRITE("InterfaceCalls::TextGivenOn", 0x5ae3e0, first_0x5ae3e0, (&text_given_on), &g_interface_calls);
static const uint8_t first_0x5a4830[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x57, 0x53, 0x8b, 0xf9, 0xe8, 0x22, 0x06, 0xf9, 0xff};
REWRITE("InterfaceCalls::ToldAndShown", 0x5a4830, first_0x5a4830, (&told_and_shown), &g_interface_calls);
static const uint8_t first_0x5a6b50[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x60, 0x08, 0x00, 0x00, 0x84, 0xc0, 0x74, 0x63, 0x8a};
REWRITE("InterfaceCalls::EndIfOpen", 0x5a6b50, first_0x5a6b50, (&end_if_open), &g_interface_calls);
static const uint8_t first_0xae96a0[] = {0x53, 0x8b, 0xd9, 0x8b, 0x83, 0x28, 0x01, 0x00, 0x00, 0x85, 0xc0, 0x74, 0x63, 0x56};
REWRITE("InterfaceCalls::OwnerTold", 0xae96a0, first_0xae96a0, (&owner_told), &g_interface_calls);
static const uint8_t first_0x5cc740[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x85, 0xdb, 0x57, 0x8b, 0xf9, 0x74, 0x5f, 0x8a, 0x87};
REWRITE("InterfaceCalls::DropIfKept", 0x5cc740, first_0x5cc740, (&drop_if_kept), &g_interface_calls);
static const uint8_t first_0x5d9720[] = {0x56, 0x8b, 0xf1, 0xe8, 0xe8, 0xb7, 0xff, 0xff, 0x85, 0xc0, 0x74, 0x63, 0x8b, 0xce};
REWRITE("InterfaceCalls::TrackHasStation", 0x5d9720, first_0x5d9720, (&track_has_station), &g_interface_calls);
static const uint8_t first_0xb8c070[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xf8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceCalls::HasAnyNamed", 0xb8c070, first_0xb8c070, (&has_any_named), &g_interface_calls);
static const uint8_t first_0x5121d0[] = {0x57, 0x8b, 0xf9, 0x83, 0xbf, 0x08, 0x09, 0x00, 0x00, 0xfe, 0x75, 0x68, 0x8a, 0x87};
REWRITE("InterfaceCalls::PlaceInOwner", 0x5121d0, first_0x5121d0, (&place_in_owner), &g_interface_calls);
static const uint8_t first_0xa9a900[] = {0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x24, 0x01, 0x00, 0x00, 0x85, 0xc0, 0x7c, 0x1a, 0xe8};
REWRITE("InterfaceCalls::ByNumberOrKept", 0xa9a900, first_0xa9a900, (&by_number_or_kept), &g_interface_calls);
static const uint8_t first_0x563b30[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x54, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceCalls::StateMovedOn563B30", 0x563b30, first_0x563b30, (&state_moved_on<0xa, 0xb, false>), &g_interface_calls);
static const uint8_t first_0x563da0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x54, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceCalls::StateMovedOn563DA0", 0x563da0, first_0x563da0, (&state_moved_on<0x37, 0x38, true>), &g_interface_calls);
static const uint8_t first_0x59bf20[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x47, 0x44, 0x84, 0xc0, 0x75, 0x3a, 0x8b, 0x47, 0x30};
REWRITE("InterfaceCalls::PiecesShown", 0x59bf20, first_0x59bf20, (&pieces_shown), &g_interface_calls);
static const uint8_t first_0x59b9d0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x84, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x40};
REWRITE("InterfaceCalls::PiecesTold", 0x59b9d0, first_0x59b9d0, (&pieces_told), &g_interface_calls);
static const uint8_t first_0xab5d30[] = {0x56, 0xe8, 0x9a, 0xad, 0xff, 0xff, 0x8b, 0xf0, 0x85, 0xf6, 0x74, 0x63, 0x57, 0x8d};
REWRITE("InterfaceCalls::ChainTold", 0xab5d30, first_0xab5d30, (&chain_told), &g_interface_calls);
static const uint8_t first_0x5a7dc0[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x78, 0x03, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceCalls::PassOn5A7DC0", 0x5a7dc0, first_0x5a7dc0, (&pass_on<0x364, 0x12f54e0, 0x59b950, uint32_t>), &g_interface_calls);
static const uint8_t first_0x5a4f80[] = {0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x78, 0x03, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x45, 0x8b};
REWRITE("InterfaceCalls::PassOn5A4F80", 0x5a4f80, first_0x5a4f80, (&pass_on<0x364, 0x12f54e0, 0x59bd50, uint32_t, uint32_t>), &g_interface_calls);
static const uint8_t first_0x5aa7a0[] = {0x8b, 0x44, 0x24, 0x04, 0x8b, 0x89, 0xd0, 0x03, 0x00, 0x00, 0x8d, 0x04, 0x80, 0x57};
REWRITE("InterfaceCalls::KeptAt5AA7A0", 0x5aa7a0, first_0x5aa7a0, (&kept_at<0x3d0, 0x28, 0x10, 0x12f5300>), &g_interface_calls);
static const uint8_t first_0xb9c990[] = {0x8b, 0x44, 0x24, 0x04, 0x8b, 0x49, 0x74, 0x69, 0xc0, 0xb8, 0x00, 0x00, 0x00, 0x57};
REWRITE("InterfaceCalls::KeptAtB9C990", 0xb9c990, first_0xb9c990, (&kept_at<0x74, 0xb8, 8, 0x13d05fc>), &g_interface_calls);
static const uint8_t first_0xaa0250[] = {0x8b, 0x44, 0x24, 0x04, 0x85, 0xc0, 0x7c, 0x64, 0x3b, 0x41, 0x34, 0x7d, 0x5f, 0x8b};
REWRITE("InterfaceCalls::KeptAtChecked", 0xaa0250, first_0xaa0250, (&kept_at_checked), &g_interface_calls);
static const uint8_t first_0xb9f470[] = {0x8b, 0x44, 0x24, 0x04, 0x8b, 0x49, 0x74, 0x69, 0xc0, 0xb8, 0x00, 0x00, 0x00, 0x57};
REWRITE("InterfaceCalls::KeptAtIfUsed", 0xb9f470, first_0xb9f470, (&kept_at_if_used), &g_interface_calls);
static const uint8_t first_0x518390[] = {0x8b, 0x44, 0x24, 0x04, 0x57, 0x50, 0xe8, 0x65, 0xff, 0xff, 0xff, 0x8b, 0xf8, 0x85};
REWRITE("InterfaceCalls::KeptOfFound", 0x518390, first_0x518390, (&kept_of_found), &g_interface_calls);
static const uint8_t first_0x81f040[] = {0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x97, 0x61, 0xc5, 0xff, 0x99, 0xf7, 0x7e, 0x6c, 0x8b};
REWRITE("InterfaceCalls::KeptAtRandom", 0x81f040, first_0x81f040, (&kept_at_random), &g_interface_calls);
static const uint8_t first_0xb44e80[] = {0x8b, 0x41, 0x78, 0x85, 0xc0, 0x75, 0x01, 0xc3, 0x8b, 0x49, 0x7c, 0x6b, 0xc0, 0x1c};
REWRITE("InterfaceCalls::LastOfStack", 0xb44e80, first_0xb44e80, (&last_of_stack), &g_interface_calls);
static const uint8_t first_0xbad5c0[] = {0x8b, 0x81, 0xd8, 0x01, 0x00, 0x00, 0x83, 0xf8, 0x01, 0x7e, 0x5e, 0x8b, 0x89, 0xd4};
REWRITE("InterfaceCalls::LastOfSeveral", 0xbad5c0, first_0xbad5c0, (&last_of_several), &g_interface_calls);
static const uint8_t first_0xb45bb0[] = {0x55, 0x8b, 0xe9, 0xe8, 0xe8, 0xf1, 0xff, 0xff, 0x85, 0xc0, 0x74, 0x6f, 0x56, 0x57};
REWRITE("InterfaceCalls::StackEnded", 0xb45bb0, first_0xb45bb0, (&stack_ended), &g_interface_calls);
static const uint8_t first_0xaf3ad0[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x0c, 0x56, 0x8b, 0xf5, 0x6b, 0xf6, 0x1c, 0x8b, 0xd9};
REWRITE("InterfaceCalls::GivenToKept", 0xaf3ad0, first_0xaf3ad0, (&given_to_kept), &g_interface_calls);
static const uint8_t first_0x929ab0[] = {0x55, 0x8b, 0x69, 0x6c, 0x83, 0x7d, 0x00, 0x00, 0x74, 0x62, 0x85, 0xed, 0x74, 0x5e};
REWRITE("InterfaceCalls::ListTold", 0x929ab0, first_0x929ab0, (&list_told), &g_interface_calls);
static const uint8_t first_0x92b960[] = {0x8b, 0x41, 0x6c, 0x83, 0x38, 0x00, 0x74, 0x6e, 0x85, 0xc0, 0x74, 0x6a, 0x53, 0x8b};
REWRITE("InterfaceCalls::ListGiven", 0x92b960, first_0x92b960, (&list_given), &g_interface_calls);
static const uint8_t first_0x86f6a0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0xff, 0x83, 0xf8, 0x00, 0x00, 0x00, 0x8b, 0x49, 0x40};
REWRITE("InterfaceCalls::ListVisited", 0x86f6a0, first_0x86f6a0, (&list_visited), &g_interface_calls);
static const uint8_t first_0xb4aee0[] = {0x53, 0x56, 0x57, 0x8b, 0x3d, 0xe8, 0x28, 0x0f, 0x01, 0x83, 0x3f, 0x00, 0x8b, 0xd9};
REWRITE("InterfaceCalls::OwnerInWorld", 0xb4aee0, first_0xb4aee0, (&owner_in_world), &g_interface_calls);
static const uint8_t first_0x7371c0[] = {0x8b, 0x89, 0x94, 0x00, 0x00, 0x00, 0x56, 0x8b, 0x71, 0x0c, 0x33, 0xc0, 0x85, 0xf6};
REWRITE("InterfaceCalls::PartAsked7371C0", 0x7371c0, first_0x7371c0, (&part_asked<0x94, 0x12f51b4, 0x4ec320>), &g_interface_calls);
static const uint8_t first_0x758e60[] = {0x8b, 0x89, 0xf0, 0x04, 0x00, 0x00, 0x56, 0x8b, 0x71, 0x0c, 0x33, 0xc0, 0x85, 0xf6};
REWRITE("InterfaceCalls::PartAsked758E60", 0x758e60, first_0x758e60, (&part_asked<0x4f0, 0x1306920, 0x772ed0>), &g_interface_calls);
static const uint8_t first_0x7ab640[] = {0x8b, 0x41, 0x44, 0x56, 0x8b, 0x70, 0x0c, 0x85, 0xf6, 0x74, 0x33, 0x8b, 0x16, 0x8b};
REWRITE("InterfaceCalls::PartAskedIfObject", 0x7ab640, first_0x7ab640, (&part_asked_if_object), &g_interface_calls);
static const uint8_t first_0x640ec0[] = {0x8b, 0x41, 0x44, 0x56, 0x8b, 0x70, 0x0c, 0x85, 0xf6, 0x74, 0x2d, 0x8b, 0x16, 0x8b};
REWRITE("InterfaceCalls::PartGivenIfAny", 0x640ec0, first_0x640ec0, (&part_given_if_any), &g_interface_calls);
static const uint8_t first_0x773150[] = {0x8b, 0x81, 0x48, 0x01, 0x00, 0x00, 0x56, 0x8b, 0x70, 0x0c, 0x57, 0x33, 0xff, 0x85};
REWRITE("InterfaceCalls::PartGivenOrNone", 0x773150, first_0x773150, (&part_given_or_none), &g_interface_calls);
static const uint8_t first_0x772b50[] = {0x8b, 0x51, 0x48, 0x33, 0xc0, 0x85, 0xd2, 0x74, 0x35, 0x8b, 0x41, 0x50, 0x56, 0x8b};
REWRITE("InterfaceCalls::PartIfCounted", 0x772b50, first_0x772b50, (&part_if_counted), &g_interface_calls);
static const uint8_t first_0xba4b90[] = {0x8b, 0x44, 0x24, 0x04, 0x8d, 0x04, 0x80, 0x8d, 0x44, 0x81, 0x54, 0x8b, 0x48, 0x04};
REWRITE("InterfaceCalls::PartInRowBA4B90", 0xba4b90, first_0xba4b90, (&part_in_row<0x58, 0x1310f90>), &g_interface_calls);
static const uint8_t first_0x7c3190[] = {0x8b, 0x54, 0x24, 0x04, 0x8d, 0x14, 0x92, 0x8b, 0x8c, 0x91, 0x28, 0x01, 0x00, 0x00};
REWRITE("InterfaceCalls::PartInRow7C3190", 0x7c3190, first_0x7c3190, (&part_in_row<0x128, 0x13070dc>), &g_interface_calls);
static const uint8_t first_0x7cab10[] = {0x8b, 0x81, 0xec, 0x02, 0x00, 0x00, 0x83, 0x38, 0x00, 0x56, 0x74, 0x38, 0x85, 0xc0};
REWRITE("InterfaceCalls::FirstPart7CAB10", 0x7cab10, first_0x7cab10, (&first_part<0x2ec, 4, 0x12f4c64>), &g_interface_calls);
static const uint8_t first_0x79f770[] = {0x8b, 0x89, 0x40, 0x05, 0x00, 0x00, 0x8b, 0x11, 0x33, 0xc0, 0x85, 0xd2, 0x74, 0x3c};
REWRITE("InterfaceCalls::FirstPart79F770", 0x79f770, first_0x79f770, (&first_part<0x540, 0x18, 0x12f4f30>), &g_interface_calls);
static const uint8_t first_0x7bbde0[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x57, 0x8b, 0xf1, 0x50, 0x8d, 0x4e, 0x1c, 0x33, 0xff};
REWRITE("InterfaceCalls::PartOfIndexed", 0x7bbde0, first_0x7bbde0, (&part_looked_up_for_index), &g_interface_calls);
static const uint8_t first_0x548bf0[] = {0x8b, 0x41, 0x4c, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74, 0x3d, 0x8b, 0x17, 0x8b};
REWRITE("InterfaceCalls::OpenIt", 0x548bf0, first_0x548bf0, (&open_it), &g_interface_calls);
static const uint8_t first_0x548c40[] = {0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x4c, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74, 0x39};
REWRITE("InterfaceCalls::CloseIt", 0x548c40, first_0x548c40, (&close_it), &g_interface_calls);
static const uint8_t first_0x8277a0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x8c, 0x00, 0x00, 0x00, 0x8b, 0x48, 0x0c, 0xf6, 0x41};
REWRITE("InterfaceCalls::ReadyPart", 0x8277a0, first_0x8277a0, (&ready_part), &g_interface_calls);
static const uint8_t first_0xa30200[] = {0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x44, 0x56, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74};
REWRITE("InterfaceCalls::PartValueTaken", 0xa30200, first_0xa30200, (&part_value_taken), &g_interface_calls);
static const uint8_t first_0x4d1bb0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x44, 0x8b, 0x70, 0x0c, 0x85, 0xf6, 0x74, 0x27};
REWRITE("InterfaceCalls::PartNumberTaken", 0x4d1bb0, first_0x4d1bb0, (&part_number_taken), &g_interface_calls);
static const uint8_t first_0x7134c0[] = {0x8b, 0x81, 0x40, 0x01, 0x00, 0x00, 0x8b, 0x89, 0x3c, 0x02, 0x00, 0x00, 0x56, 0x8b};
REWRITE("InterfaceCalls::OwnOrPartNumber", 0x7134c0, first_0x7134c0, (&own_or_part_number), &g_interface_calls);
static const uint8_t first_0x9d4de0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x4c, 0x8b, 0x70, 0x0c, 0x85, 0xf6, 0x74, 0x39};
REWRITE("InterfaceCalls::PartNoted", 0x9d4de0, first_0x9d4de0, (&part_noted), &g_interface_calls);
static const uint8_t first_0x86fe60[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x30, 0x01, 0x00, 0x00, 0x8b, 0x70, 0x0c, 0x85};
REWRITE("InterfaceCalls::WatcherSet", 0x86fe60, first_0x86fe60, (&watcher_set), &g_interface_calls);
static const uint8_t first_0xa7ebe0[] = {0x8b, 0x41, 0x44, 0x56, 0x8b, 0x70, 0x0c, 0x85, 0xf6, 0x74, 0x3e, 0x8b, 0x16, 0x8b};
REWRITE("InterfaceCalls::PartInnerNumber", 0xa7ebe0, first_0xa7ebe0, (&part_inner_number), &g_interface_calls);
static const uint8_t first_0xaa3530[] = {0x8b, 0xd1, 0x8a, 0x82, 0x40, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x8d, 0x8a, 0x40, 0x01};
REWRITE("InterfaceCalls::EntryPart", 0xaa3530, first_0xaa3530, (&entry_part), &g_interface_calls);
static const uint8_t first_0x552d70[] = {0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x44, 0x56, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74};
REWRITE("InterfaceCalls::PartNumberPassed", 0x552d70, first_0x552d70, (&part_number_passed), &g_interface_calls);
static const uint8_t first_0x826760[] = {0x83, 0xec, 0x08, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x18, 0x57, 0x8b, 0x78, 0x0c, 0x85};
REWRITE("InterfaceCalls::SelectionShown", 0x826760, first_0x826760, (&selection_shown), &g_interface_calls);
static const uint8_t first_0x671de0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x18, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74, 0x27};
REWRITE("InterfaceCalls::FlagShown", 0x671de0, first_0x671de0, (&flag_shown), &g_interface_calls);
static const uint8_t first_0x746140[] = {0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x10, 0x3b, 0x47, 0x0c, 0x7d, 0x59, 0x8b, 0x57, 0x04};
REWRITE("InterfaceCalls::RowsAtCurrent", 0x746140, first_0x746140, (&rows_at_current), &g_interface_calls);
static const uint8_t first_0x86fdf0[] = {0x56, 0x57, 0x8b, 0xf9, 0xe8, 0x37, 0x18, 0xe0, 0xff, 0x8b, 0x87, 0x30, 0x01, 0x00};
REWRITE("InterfaceCalls::LeftIt", 0x86fdf0, first_0x86fdf0, (&left_it), &g_interface_calls);
static const uint8_t first_0x86fd70[] = {0x56, 0x57, 0x8b, 0xf9, 0xe8, 0xa7, 0x18, 0xe0, 0xff, 0x8b, 0x87, 0x30, 0x01, 0x00};
REWRITE("InterfaceCalls::EnteredIt", 0x86fd70, first_0x86fd70, (&entered_it), &g_interface_calls);
static const uint8_t first_0x72eca0[] = {0x56, 0x57, 0x8b, 0xf9, 0xe8, 0x07, 0x7a, 0xff, 0xff, 0x6a, 0x01, 0x8b, 0xcf, 0xe8};
REWRITE("InterfaceCalls::PageBuilt", 0x72eca0, first_0x72eca0, (&page_built), &g_interface_calls);
static const uint8_t first_0x4d2b20[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x58, 0xc7, 0x87, 0xb0, 0x00, 0x00, 0x00, 0x04};
REWRITE("InterfaceCalls::PageStarted", 0x4d2b20, first_0x4d2b20, (&page_started), &g_interface_calls);
static const uint8_t first_0xaa8a40[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x8b, 0x83, 0xbc, 0x00, 0x00, 0x00, 0x56, 0x8b, 0x70};
REWRITE("InterfaceCalls::CanBePut", 0xaa8a40, first_0xaa8a40, (&can_be_put), &g_interface_calls);
static const uint8_t first_0x72d250[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x78, 0x8b, 0x70, 0x0c, 0x85, 0xf6, 0x74, 0x27};
REWRITE("InterfaceCalls::EitherPart", 0x72d250, first_0x72d250, (&either_part), &g_interface_calls);
static const uint8_t first_0x552c50[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x44, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74, 0x27};
REWRITE("InterfaceCalls::AttachedShown", 0x552c50, first_0x552c50, (&attached_shown), &g_interface_calls);
static const uint8_t first_0x741ff0[] = {0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x4c, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74, 0x6e};
REWRITE("InterfaceCalls::ContentsDestroyed", 0x741ff0, first_0x741ff0, (&contents_destroyed), &g_interface_calls);
static const uint8_t first_0x774ec0[] = {0x53, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xdb, 0x85, 0xc0, 0x7e, 0x51, 0x55};
REWRITE("InterfaceCalls::MembersSaid", 0x774ec0, first_0x774ec0, (&members_said), &g_interface_calls);
static const uint8_t first_0x775130[] = {0x53, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xdb, 0x85, 0xc0, 0x7e, 0x52, 0x55};
REWRITE("InterfaceCalls::MembersGiven", 0x775130, first_0x775130, (&members_given), &g_interface_calls);
static const uint8_t first_0x7745b0[] = {0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xed, 0x85, 0xc0, 0x7e, 0x56, 0x53};
REWRITE("InterfaceCalls::MembersStopped", 0x7745b0, first_0x7745b0, (&members_stopped), &g_interface_calls);
static const uint8_t first_0x7744b0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceCalls::MemberWaiting", 0x7744b0, first_0x7744b0, (&member_waiting), &g_interface_calls);
static const uint8_t first_0x774c60[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceCalls::AnyMemberWith", 0x774c60, first_0x774c60, (&any_member_with), &g_interface_calls);
static const uint8_t first_0x774e40[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceCalls::AllMembersReady", 0x774e40, first_0x774e40, (&all_members_ready), &g_interface_calls);
static const uint8_t first_0x774230[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceCalls::AnyMemberBusy", 0x774230, first_0x774230, (&any_member_busy), &g_interface_calls);
static const uint8_t first_0x7742b0[] = {0x51, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x4f, 0x48, 0x33, 0xc0, 0x33, 0xed, 0x85, 0xc9};
REWRITE("InterfaceCalls::MembersLeaving", 0x7742b0, first_0x7742b0, (&members_leaving), &g_interface_calls);
static const uint8_t first_0x773760[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x08, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceCalls::AnyMemberMarked", 0x773760, first_0x773760, (&any_member_marked), &g_interface_calls);
static const uint8_t first_0x773a60[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x08, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceCalls::AnyMemberHolding", 0x773a60, first_0x773a60, (&any_member_holding), &g_interface_calls);
static const uint8_t first_0x7737d0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x08, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceCalls::AnyMemberRiding", 0x7737d0, first_0x7737d0, (&any_member_riding), &g_interface_calls);
static const uint8_t first_0x774830[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x08, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceCalls::AnyMemberSays", 0x774830, first_0x774830, (&any_member_says), &g_interface_calls);
static const uint8_t first_0x773840[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x08, 0x33, 0xed, 0x85, 0xc0, 0x7e};
REWRITE("InterfaceCalls::AnyMemberKnows", 0x773840, first_0x773840, (&any_member_knows), &g_interface_calls);
static const uint8_t first_0x829aa0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x3c, 0x01, 0x00, 0x00, 0x33, 0xed};
REWRITE("InterfaceCalls::FirstThere", 0x829aa0, first_0x829aa0, (&first_there), &g_interface_calls);
static const uint8_t first_0x8294a0[] = {0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x3c, 0x01, 0x00, 0x00, 0x33, 0xed, 0x85, 0xc0};
REWRITE("InterfaceCalls::PartsVisited", 0x8294a0, first_0x8294a0, (&parts_visited), &g_interface_calls);
static const uint8_t first_0x829520[] = {0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x3c, 0x01, 0x00, 0x00, 0x33, 0xed, 0x85, 0xc0};
REWRITE("InterfaceCalls::PartsGiven829520", 0x829520, first_0x829520, (&parts_given<0x138, 0x13c, 0x130b5e8, 0x3c>), &g_interface_calls);
static const uint8_t first_0xa88d70[] = {0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0xd8, 0x00, 0x00, 0x00, 0x33, 0xed, 0x85, 0xc0};
REWRITE("InterfaceCalls::PartsGivenA88D70", 0xa88d70, first_0xa88d70, (&parts_given<0xd4, 0xd8, 0x12f4f30, 0x1c>), &g_interface_calls);
static const uint8_t first_0xa88df0[] = {0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0xd8, 0x00, 0x00, 0x00, 0x33, 0xed, 0x85, 0xc0};
REWRITE("InterfaceCalls::PartsGivenA88DF0", 0xa88df0, first_0xa88df0, (&parts_given<0xd4, 0xd8, 0x12f4f30, 0x20>), &g_interface_calls);
static const uint8_t first_0x9d69b0[] = {0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x70, 0x33, 0xed, 0x85, 0xc0, 0x7e, 0x53, 0x53};
REWRITE("InterfaceCalls::LightsOn", 0x9d69b0, first_0x9d69b0, (&lights_on), &g_interface_calls);
static const uint8_t first_0x549a20[] = {0x51, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x5c, 0x55, 0x33, 0xed, 0x3b, 0xc5, 0x89, 0x6c};
REWRITE("InterfaceCalls::AllClosed", 0x549a20, first_0x549a20, (&all_closed), &g_interface_calls);
static const uint8_t first_0x5499a0[] = {0x51, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x5c, 0x55, 0x33, 0xed, 0x3b, 0xc5, 0x89, 0x6c};
REWRITE("InterfaceCalls::AllOpen", 0x5499a0, first_0x5499a0, (&all_open), &g_interface_calls);
static const uint8_t first_0xba4e40[] = {0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x08, 0x48, 0x78, 0x58, 0x55, 0x56, 0x57, 0x8d, 0x3c};
REWRITE("InterfaceCalls::UnusedDestroyed", 0xba4e40, first_0xba4e40, (&unused_destroyed), &g_interface_calls);
static const uint8_t first_0xa01550[] = {0x51, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x4f, 0x6c, 0x33, 0xc0, 0x33, 0xed, 0x85, 0xc9};
REWRITE("InterfaceCalls::SizesAdded", 0xa01550, first_0xa01550, (&sizes_added), &g_interface_calls);
static const uint8_t first_0xa06380[] = {0x51, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x0f, 0x8b, 0x51, 0x6c, 0x33, 0xc0, 0x33, 0xed};
REWRITE("InterfaceCalls::CostsAdded", 0xa06380, first_0xa06380, (&costs_added), &g_interface_calls);
static const uint8_t first_0x7bc090[] = {0x53, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x30, 0x33, 0xdb, 0x85, 0xc0, 0x76, 0x6c, 0x55};
REWRITE("InterfaceCalls::PartsOfKind", 0x7bc090, first_0x7bc090, (&parts_of_kind), &g_interface_calls);
static const uint8_t first_0x7858c0[] = {0x53, 0x55, 0x56, 0x8b, 0xd9, 0x57, 0x33, 0xff, 0x8d, 0x6b, 0x60, 0xeb, 0x03, 0x8d};
REWRITE("InterfaceCalls::PlacesRefreshed", 0x7858c0, first_0x7858c0, (&places_refreshed), &g_interface_calls);
static const uint8_t first_0x7837d0[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x10, 0x56, 0x57, 0x33, 0xff, 0x8d, 0x59, 0x60, 0x8d};
REWRITE("InterfaceCalls::HasPlaceLike", 0x7837d0, first_0x7837d0, (&has_place_like), &g_interface_calls);
static const uint8_t first_0x783850[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x10, 0x56, 0x57, 0x33, 0xff, 0x8d, 0x59, 0x60, 0x8d};
REWRITE("InterfaceCalls::FindPlaceLike", 0x783850, first_0x783850, (&find_place_like), &g_interface_calls);
