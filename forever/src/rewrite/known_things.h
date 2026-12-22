// Something that has come to be known (a piece of news, say), told to all those it is about: each keeps a list of such things.
#pragma once
#include "in_place_call.h"
#include "interfaces.h"

namespace {

struct Reference { uint32_t table; uint8_t *handle; uint32_t links[2], owner; };
struct Known {   // what is given in place: what it is, who it is about, who says so
    void *what;
    uint8_t *handle;   // (whose it is, or else the object itself)
    void *about, *by;
};
void reference_shared(uint32_t *to, uint8_t *handle) {
    to[0] = 0xf26ae0;
    to[4] = (uint32_t)(uintptr_t)to;
    field(handle, 8)++;
    to[1] = (uint32_t)(uintptr_t)handle;
    Node *const link = (Node *)(to + 2), *const head = field<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
}
int32_t known_to(void *list, Known known) {
    return call_in_place(0x49c4a0, list, 0x2c, [](uint8_t *area, void *context) {
        const Known &k = *(const Known *)context;
        uint32_t *const words = (uint32_t *)area;
        if (k.by) in_place::reference_to(words + 6, k.by);
        else in_place::reference_null(words + 6);
        if (k.handle) reference_shared(words + 1, k.handle);
        else in_place::reference_to(words + 1, k.about);
        words[0] = (uint32_t)(uintptr_t)k.what;
    }, &known);
}
// `what` added to the list of `self` (at 0x278) and, when that takes it, to those of the ones it is about: `about` itself, or one of its
// family when it is a family. Gives its place in the first list (negative when it was not taken, or there is nobody) and the one chosen.
struct FirstTold { int32_t place; void *chosen; };
FirstTold told_around(uint8_t *self, void *what, Reference &about, Reference &also) {
    uint8_t *const family = part_of(&about.handle, 0x13cdf10);
    const auto one = [](uint8_t *of_family, int32_t i) { return tell<uint8_t *>(0xa89450, of_family, i); };
    const auto count = [](uint8_t *of_family) { return field<int32_t>(of_family, 0xd0); };
    void *chosen = nullptr;
    if (family) {
        for (int32_t i = 0; !chosen; i++) {
            if (i >= count(family)) return {-1, nullptr};
            chosen = one(family, i);
        }
    }
    const int32_t place = known_to(self + 0x278, {what, chosen ? nullptr : about.handle, chosen, nullptr});
    if (place < 0 || !(has_object(&about.handle) || has_object(&also.handle))) return {place, chosen};
    const auto either = [&](uint32_t id) {
        uint8_t *const its = part_of(&also.handle, id);
        return its ? its : part_of(&about.handle, id);
    };
    const Known by_us = {what, about.handle, nullptr, self};
    if (uint8_t *const animal = either(0x12f4c64)) known_to(animal + 0x108, by_us);
    else if (uint8_t *const theirs = family ? family : part_of(&also.handle, 0x13cdf10))
        for (int32_t i = 0; i < count(theirs); i++)
            if (uint8_t *const its = one(theirs, i)) known_to(its + 0x108, {what, nullptr, its, self});
    if (uint8_t *const at_place = either(0x13d0680)) known_to(at_place + 0x108, by_us);
    if (uint8_t *const party = either(0x13ce968)) known_to(party + 0x200, by_us);
    return {place, chosen};
}
void told_no_more(Reference &reference) {   // one given for good
    reference.table = 0xf26ae0;
    forget((uint8_t *)&reference);
}

}   // namespace
