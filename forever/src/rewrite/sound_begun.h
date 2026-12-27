// A sound made loud and begun, for the repeats_*.cpp files from repeats_zzzzzw.cpp on.
#pragma once
#include "exact_math.h"
#include "referred.h"

namespace {

// a sound's own
enum : uint32_t { SOUND_SIZE = 0x64, SOUND_ITS = 0xc, SOUND_IS_BEGUN = 0x10, SOUND_IS_SET, SOUND_IS_WAITING, SOUND_LOUDNESS = 0x14, SOUND_KIND = 0x18, SOUND_TIME = 0x30, ITS_PLACE = 0x50, ITS_LOUDNESS = 0x58 };
void sound_loud(uint8_t *sound, float loudness) {   // (each kind may be silenced)
    enum : uint32_t { IS_MUTE = 0x12f0168, LOUD = 0x10edd40 };
    const uint32_t kind = in(sound, SOUND_KIND) * 4;
    in<float>(sound, SOUND_LOUDNESS) = loudness;
    in<float>(in<void *>(sound, SOUND_ITS), ITS_LOUDNESS) = at(IS_MUTE + kind) ? 0 : kept((Exact)at<float>(LOUD + kind) * loudness);
}
void sound_begun(uint8_t *sound) {
    sound[SOUND_IS_BEGUN] = 1;
    if (!in(sound, SOUND_KIND)) sound[SOUND_IS_WAITING] = 1;
    else if (!sound[SOUND_IS_SET]) {
        uint8_t *const its = in<uint8_t *>(sound, SOUND_ITS);
        tell(0xce4770, its, its + ITS_PLACE);
        sound[SOUND_IS_SET] = 1;
        in(sound, SOUND_TIME) = 0;
    }
}

}   // namespace
