// The game's sounds that are somewhere in the park, made and begun.
#pragma once
#include "exact_math.h"
#include "repeats.h"
#include <stddef.h>

namespace {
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
Sound *sound_made(uint32_t size, uint32_t make, uint32_t what, void *place, uint32_t how = 0) {
    void *const room = memory(size);
    const float still[3] = {0, 0, 0};
    return room ? tell<Sound *>(make, room, 0u, 0u, what, place, still, how) : nullptr;
}
void sound_named(Sound *sound, const char *name) {
    const Text its(wide_text(name));
    text_shared(sound->name, its.block);
}
void heard_from(Sound *sound, float nearest, float farthest) {
    field<float>(sound->settings, 0x80) = nearest;
    field<float>(sound->settings, 0x84) = farthest;
}
float loudness_of(uint32_t kind, float loudness) { return at<const uint32_t[1]>(0x12f0168)[kind] ? 0 : at<const float[1]>(0x10edd40)[kind] * loudness; }   // (each kind may be silenced)
void sound_begun(Sound *sound) {
    sound->from_start = 0;
    sound->is_begun = 1;
    if (!sound->kind) sound->is_single = 1;
    else if (!sound->is_marked) {
        tell(0xce4770, sound->settings, sound->settings + 0x50);
        sound->is_marked = 1;
        sound->from_start = 0;
    }
}
void sound_goes_on(Sound *sound) {   // begun, as fast and as long as it is by itself
    const float speed = *(float *)&sound->others[2];
    *(float *)&sound->others[1] = 1;
    field<float>(sound->settings, 0x5c) = speed;
    sound->more[3] = sound->more[0];
    sound_begun(sound);
}
void sound_goes_on(Sound *sound, float rate, float length) {   // the same, faster or slower, and shorter or longer
    *(float *)&sound->others[1] = rate;
    field<float>(sound->settings, 0x5c) = kept((long double)*(float *)&sound->others[2] * rate);
    *(float *)&sound->more[3] = kept((long double)*(float *)&sound->more[0] * length);
    sound_begun(sound);
}
}   // namespace
