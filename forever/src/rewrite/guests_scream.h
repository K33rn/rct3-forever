// Guests who scream on a ride, for repeats_zzzzzzx.cpp (the flat rides) and repeats_zzzzzzzzt.cpp (those on a track).
#pragma once
#include "exact_math.h"
#include "made_and_ended.h"
#include "park_sounds.h"
#include "referred.h"
#include "whereabouts.h"

namespace {
void sound_faster(Sound *sound, Exact rate) {   // (and so shorter)
    *(float *)&sound->others[1] = kept(rate);
    field<float>(sound->settings, 0x5c) = kept(rate * *(float *)&sound->others[2]);
    sound->from_start = 0;
    *(float *)&sound->more[3] = kept(*(float *)&sound->more[0] / rate);
}
void those_over_ended(Sound **all, int32_t &many) {
    int32_t left = 0;
    for (int32_t i = 0; i < many; i++) {
        if (all[i]->is_begun) all[left++] = all[i];
        else deleted(all[i]);
    }
    many = left;
}
// one of the sounds: of more than one man or woman together, or of one alone; those that it was of are not asked for again
uint32_t scream_of(int32_t &men, int32_t &women) {
    const auto one_of = [](float among) { return whole(kept(below(kept(luck() * among)))); };
    uint32_t what;
    if (women < luck() * (men + women)) {
        if (men > 1) {
            const int32_t which = one_of(3);
            what = at(which == 1 ? 0x1301390 : which == 2 ? 0x12f9308 : 0x12fd5fc), men = 1;
        } else what = at(one_of(2) == 1 ? 0x130363c : 0x12fa958), men = 0;
    } else if (women > 1) {
        const int32_t which = one_of(3);
        what = at(which == 1 ? 0x12ff704 : which == 2 ? 0x1303dac : 0x12fcd04), women = 1;
    } else what = at(one_of(2) == 1 ? 0x12f9404 : 0x12fc118), women = 0;
    return what;
}
}   // namespace
