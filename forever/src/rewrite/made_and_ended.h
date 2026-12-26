// Things made and ended, references joined and let go, a text made longer (for the repeats_*.cpp files from repeats_zzzzi.cpp on).
#pragma once
#include "in_place_call.h"
#include "referred.h"

namespace {

void freed(void *room) { ((void(__cdecl *)(void *))0xbce010)(room); }
void destroyed(void *thing) { ((void(__cdecl *)(void *))0xbce000)(thing); }
void *room_for_many(uint32_t bytes) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(bytes); }
void added(Block &text, const Block &more) {   // (no further than its end)
    const uint32_t many = more->length;
    room_for(text, text->length + many + 1);
    const uint16_t *const from = more->wide;
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += many;
}
void refers_as(uint8_t *to, uint8_t *from) {   // one reference as another
    forget(to);
    uint8_t *const handle = in<uint8_t *>(from, 4);
    in(handle, 8)++;
    refer(to, handle);
}
void reference_ended(uint32_t *reference) {
    reference[0] = 0xf26ae0;
    forget((uint8_t *)reference);
}
template <class F> void kept_where(uint32_t table, void *object, uint32_t assign, F slot) {   // as kept_anew in place, where it is kept found after the reference is made
    struct { uint32_t words[5]; void *object; uint8_t is_kept; } reference;
    in_place::reference_to(reference.words, object);
    reference.words[0] = table, reference.object = object, reference.is_kept = 1;
    tell(assign, slot(), &reference);
    reference_ended(reference.words);
}
template <class T = void> T *one_of(uint32_t kept_at, uint32_t size, uint32_t maker) {   // the only one of a kind, made when first asked for
    if (!at<T *>(kept_at)) {
        if (void *const room = memory(size)) tell(maker, room, 0u, 0u, 0u);
        made_known(at<T *>(kept_at));
    }
    return at<T *>(kept_at);
}
}   // namespace
