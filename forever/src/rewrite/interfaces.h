// Reaching a part of another object: calls by address and by table place, handles and kept references, arrays and lists of them.
// (what the ways of holding are: interface_calls.cpp)
#pragma once
#include "wave.h"

template <class T = uint32_t> T &field(void *object, uint32_t at) { return *(T *)((uint8_t *)object + at); }

// a member function of the game's, and a virtual one (by its place in the table, in bytes)
template <class R = uint32_t, class... A> R tell(uint32_t function, void *object, A... a) {
    return ((R(__thiscall *)(void *, A...))function)(object, a...);
}
template <class R = uint32_t, class... A> R ask(void *object, uint32_t slot, A... a) {
    return ((R(__thiscall *)(void *, A...))field<uint32_t>(*(void **)object, slot))(object, a...);
}
template <class R = void *> R singleton(uint32_t function) { return ((R(__cdecl *)())function)(); }

inline uint8_t *part_of(void *holder, uint32_t id) { return (uint8_t *)find_interface(*(uint8_t **)holder, (const int32_t *)id); }
inline bool has_object(void *holder) { return field(*(void **)holder, 0xc) != 0; }
template <uint32_t ID> uint8_t *kept_part(void *holder) { return (uint8_t *)ref_interface<ID>((uint8_t *)holder - 4); }

// a place in a part that may be missing (as a number: from an address the compiler would take it to be there)
inline void *inside(uint8_t *part, uint32_t at) { return (void *)((uint32_t)(uintptr_t)part + at); }

// a reference {its class, handle, link in the handle's list} made to refer to something else: what it had let go, then the new handle kept
inline void forget(uint8_t *reference) {
    unlink((Node *)(reference + 8));
    tell(0x8055c0, field<void *>(reference, 4), 0u);
}
inline void refer(uint8_t *reference, uint8_t *handle) {
    field<void *>(reference, 4) = handle;
    Node *const link = (Node *)(reference + 8), *const head = field<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    ask(reference, 0);
}

// `object` kept at `slot`, what was there let go: a reference made (its class's `table`), assigned by the slot's own function, let go
// (by the class's own function, or in PLACE)
template <bool PLACE = false> inline void kept_anew(uint8_t *slot, uint32_t table, void *object, uint32_t assign) {
    struct { uint32_t table; void *handle; Node *next, *prev; void *owner, *object; uint8_t is_kept; } reference;
    reference.table = 0xf26ae0, reference.owner = &reference;
    reference.handle = tell<void *>(0x805700, object);
    Node *const head = field<Node *>(reference.handle, 0x20);
    Node *const link = (Node *)&reference.next;
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
    reference.table = table, reference.object = object, reference.is_kept = 1;
    tell(assign, slot, &reference);
    if (PLACE) forget((uint8_t *)&reference);
    else tell(0x40f730, &reference);
}

// an object's maker told what kind it makes, once; its class's own (kept at `global`) when none was given
inline void made_known(uint8_t *maker, uint32_t global, uint32_t kind_of, uint32_t part_at) {
    const bool own = !maker;
    if (own) maker = *(uint8_t **)global;
    if (!maker[4]) {
        uint32_t kind[5];
        tell(0xbecc10, maker, tell(0xbeca40, kind, kind_of, part_at));
        tell(0xbec5e0, kind);
    }
    if (own) (*(uint8_t **)global)[4] = 1;
}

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
inline Holders members(uint8_t *self) { return {self, 0x60, 0x48, 0x14, 4}; }
inline Holders members_from_part(uint8_t *self) { return {self, 0x20, 8, 0x14, 4}; }
inline uint32_t &state(uint8_t *member) { return field(member, 0x190); }
inline uint32_t &step(uint8_t *member) { return field(member, 0x194); }
