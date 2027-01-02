// A model's lamp set as it is to shine (tested by tools/equiv/tests/repeats_zzzzzzzzzd.inc).
#include "park_model.h"

namespace {

volatile long g_repeats_zzzzzzzzzd;

// ---- 0x8625d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Light {   // one of the park's
    uint32_t how, unknown;
    Place colour;
    uint32_t unknown_two;
    Place shine;
    uint32_t unknown_three, none[4], unknown_four[2];
    Place at;
};
static_assert(__builtin_offsetof(Light, shine) == 0x18 && __builtin_offsetof(Light, none) == 0x28 && __builtin_offsetof(Light, at) == 0x40);
void *lights() { return called<void *>(0x425920); }
Light &light_of(const Lamp &lamp) { return *tell<Light *>(0x9fc8f0, lights(), lamp.light); }
void shone(const Lamp &lamp, Light &light, const Place &at, float reach, const Place &colour) {
    *(Bits *)&light.at = *(const Bits *)&at;
    tell(0x9fc910, lights(), lamp.light, reach);
    light.colour = light.shine = colour;
    tell(0x9fc980, lights(), lamp.light);
}
template <int X, int Y, int Z> Place bone_in_park(const Model &self, const Spot &spot) {
    const Place its = spot.bone->at;
    return spot.is_in_park ? its : carried<X, Y, Z>(self.matrix, its);
}
Exact apart(const Place &a, const Place &b) { return root(squared<210>((Exact)a.x - b.x, (Exact)a.y - b.y, (Exact)a.z - b.z)); }
enum From : uint32_t { ITS_OWN = 0, FIRST_COLOUR = 1, LAST_COLOUR = 3 };
// (false when the model has no such colour)
bool model_colour(const Model &self, uint32_t from, Place &to) {
    const uint32_t which = self.colours[from - FIRST_COLOUR];
    if (!which) return false;
    ((void(__fastcall *)(uint32_t, Place *))0x8606a0)(called<uint32_t>(0xcc4d50) + self.colours[from - FIRST_COLOUR] * 4, &to);
    return true;
}
// What colour it gets from all that is near it, the nearer the more; false when nothing is.
bool near_colour(const Model &self, const Lamp &lamp, const Place &at, Place &to) {
    float all = 0;
    bool is_any = false;
    for (int32_t i = 0; i < lamp.shade_count; i++) {
        const Shade &shade = lamp.shades[i];
        const Exact far_off = apart(bone_in_park<210, 210, 210>(self, shade.spot), at);
        const float much = kept(1.0f - (far_off > 1.0f ? (Exact)1.0f : far_off));
        alignas(16) Place its;
        if (shade.from > LAST_COLOUR) continue;
        if (shade.from == ITS_OWN) its = {shade.colour[0], shade.colour[1], shade.colour[2]};
        else if (!model_colour(self, shade.from, its)) continue;
        to = {kept((Exact)its.x * much + to.x), kept((Exact)its.y * much + to.y), kept((Exact)its.z * much + to.z)};
        is_any = true;
        all = kept((Exact)much + all);
    }
    if (!(all > 0)) return false;
    const Exact by = 1.0f / (Exact)all;
    to = {kept(to.x * by), kept(to.y * by), kept(to.z * by)};
    return is_any;
}
bool lamp_shines(const Model &self, Lamp &lamp) {
    enum : int32_t { SMALL = 3, SMALLER = 4 };
    if (!self.is_lit) return false;
    if ((self.flags & Model::FEW_LAMPS) && (lamp.kind == SMALL || lamp.kind == SMALLER)) return false;
    const Place at = bone_in_park<210, 201, 201>(self, lamp.spot);
    float reach = lamp.spot.has_own ? lamp.reach : kept(apart(bone_in_park<210, 201, 201>(self, lamp.reaches_to), at));
    if (reach < 0.25f) return false;
    alignas(16) Place colour = {0, 0, 0};
    if (lamp.spot.has_own) {
        if (lamp.colour_from == ITS_OWN) colour = {lamp.colour[0], lamp.colour[1], lamp.colour[2]};
        else if (lamp.colour_from <= LAST_COLOUR && !model_colour(self, lamp.colour_from, colour)) return false;
    } else if (!near_colour(self, lamp, at, colour)) return false;
    if (lamp.light == NONE) {
        lamp.light = tell<int32_t>(0x9fea10, lights(), (uint32_t)lamp.is_cast, lamp.kind);
        Light &light = light_of(lamp);
        for (uint32_t &none : light.none) none = 0;
        light.how = 1;
        if (lamp.is_cast) shone(lamp, light, at, reach, colour);
    }
    if (lamp.how == Lamp::WAVERS) {   // (the red of it is not less, but more)
        const Exact strong = (Exact)self.strong * lamp.now;
        colour = {kept((1.0f - strong + 1.0f) * colour.x), kept(colour.y * strong), kept(colour.z * strong)};
        reach = kept(strong * reach);
    } else if (lamp.how == Lamp::FLICKERS && self.flicker < 0) colour = {0, 0, 0}, reach = 0;
    shone(lamp, light_of(lamp), at, reach, colour);
    return true;
}
void __fastcall lamp_set(Model *self, uint32_t, int32_t which) {
    g_repeats_zzzzzzzzzd++;
    if (lamp_shines(*self, self->lamps[which])) return;
    int32_t &light = self->lamps[which].light;
    if (light != NONE) tell(0x9fe2a0, lights(), light), light = NONE;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x8625d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZD::LampSet", 0x8625d0, first_0x8625d0, (&lamp_set), &g_repeats_zzzzzzzzzd);
