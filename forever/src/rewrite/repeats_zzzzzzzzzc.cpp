// A model that stands in the park as the time goes: how it moves, its swaying in the wind, its lamps, and the splashes, smoke and jets where its bones are
// (tested by tools/equiv/tests/repeats_zzzzzzzzzc.inc).
#include "game_text.h"
#include "park_model.h"
#include "park_sounds.h"

namespace {

volatile long g_repeats_zzzzzzzzzc;

// ---- 0x868000 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void Model::moved_on(float time) {
    enum : uint32_t { MOVED = 0x864a40, ENDS = 0x860430, MOVES = 0x10ffa14, BONES_ON = 0x40cd60, SKIN_ON = 0x40c260, SET = 0x40c2b0 };
    if (!(flags & STANDS_STILL))
        for (MotionRing *ring = *motions; ring && ring->next;) {
            tell(MOVED, this, ring->its, time);
            MotionRing *const next = ring->next;
            if (ring->its->is_over) {
                MotionRing *const after = next->next ? next : nullptr;
                tell(ENDS, this, ring->its, 0u);
                if (!ring->before || !ring->next || ring->next->before != (MotionRing **)ring || *ring->before != ring) __asm__ volatile("int3");
                else ring->next->before = ring->before, *ring->before = ring->next, ring->next = nullptr, ring->before = nullptr;
                destroyed(ring->its), destroyed(ring);
                ring = after;
            } else ring = next;
        }
    for (int32_t i = 0; i < kind->part_count; i++) {
        const int32_t its = parts[i];
        if (its == NONE) continue;
        const int32_t part_kind = *kind->parts[i];
        if (part_kind == Kind::BONES) tell(BONES_ON, at<void *>(MOVES), its, time, (uint32_t)((flags & ONLY_FIRST_IS_SET) && !i));
        else if (part_kind == Kind::SKIN) {
            tell(SKIN_ON, at<void *>(MOVES), its, flags & STANDS_STILL ? 0.0f : time, 0u);
            if ((flags & ONLY_FIRST_IS_SET) && (!i || kind->flags & Kind::ALL_ARE_SET)) tell(SET, at<void *>(MOVES), parts[i]);
        }
    }
}
void Model::swayed() {   // from one way to another, a fifth of the way each time
    enum : uint32_t { WIND = 0x12f4b0c, BLOWS = 0x4a0280, TREES = 0xbc, GAME = 0x12f018c, TREE_SWAYS = 0x89cfe0 };
    if (!(flags & SWAYS) || is_dark || !at(WIND)) return;
    const Exact now = (Exact)swaying + 0.200000003f;
    swaying = kept(now);
    if (now >= 1.0f) {
        swaying = kept(now - 1.0f);
        const Place here = matrix.place();
        Place wind;
        tell(BLOWS, at<void *>(WIND), &wind, &here);
        const float much = kept((Exact)kind->sways * 0.200000003f);
        Exact x = (Exact)wind.x * much, y = (Exact)wind.y * much + 1.0f;
        float z = kept((Exact)wind.z * much);
        const Exact length = root(squared<210>(x, y, z));
        if (length == 0) z = 1;
        else {
            const Exact by = 1.0f / length;
            x = x * by, y = y * by, z = kept(z * by);
        }
        *(Bits *)&swayed_from = *(const Bits *)&swayed_to;
        swayed_to = {kept(x), kept(y), z};
    }
    const Exact rest = 1.0f - (Exact)swaying;
    const float its = kept(rest);
    sways = {kept((Exact)its * swayed_from.x), kept((Exact)its * swayed_from.y), kept(rest * swayed_from.z)};
    sways = {kept((Exact)swaying * swayed_to.x + sways.x), kept((Exact)swaying * swayed_to.y + sways.y), kept((Exact)swaying * swayed_to.z + sways.z)};
    if (tree != NONE) tell(TREE_SWAYS, in<void *>(at<void *>(GAME), TREES), tree, &sways);
}
void lamp_heard(const Place &place) {
    enum : uint32_t { FOUND = 0x5a3350, SOUNDS = 0x1303cfc };
    uint32_t found[7];
    const uint32_t what = in(tell<void *>(FOUND, found, "FlourescTubeFlicker2", (uint32_t)SOUNDS, 1u), 8);
    of(0xbd1880, found);
    Place where = place;
    Sound *const sound = sound_made(0x64, 0x47d160, what, &where);
    sound->is_kept = 1;
    sound->is_begun = 1;
    if (!sound->kind) sound->is_single = 1;
    else if (!sound->is_marked) tell(0xce4770, sound->settings, sound->settings + 0x50), sound->is_marked = 1, sound->from_start = 0;
    sound_named(sound, "LampOn");
    heard_from(sound, 10, 100);
}
void Model::lamps_on(float time) {
    if (lamp_count <= 0) return;
    enum : uint32_t { HOUR = 0x4c, LAMP_SET = 0x8625d0 };
    const float a_moment = 0.000600000028f;
    const uint8_t was_lit = is_lit;
    const float hour = in<float>(times(), HOUR);
    is_lit = hour < lit_until || hour > lit_from;
    if (is_dark) is_lit = 0;
    if (!(flags & HAS_LAMPS)) is_lit = 0;
    // for a moment after they go on and before they go out they flicker
    const Exact since = (Exact)hour - lit_from;
    strong = kept(since);
    if (since > 0 && since < a_moment) {
        const auto any_while = [] { return luck() * 0.150000006f; };
        if (flicker >= 0) {
            const Exact rest = (Exact)flicker - time;
            flicker = kept(rest);
            if (rest < 0) flicker = kept(-any_while());
        } else {
            const Exact rest = (Exact)time + flicker;
            flicker = kept(rest);
            if (rest > 0) flicker = kept(any_while());
        }
        strong = kept((Exact)strong * 1666.66663f);
    } else {
        flicker = is_lit ? 1 : 0;
        const float rest = kept((Exact)lit_until - hour);
        strong = rest;
        strong = rest > 0 && rest < a_moment ? kept((Exact)rest * 1666.66663f) : is_lit ? 1 : 0;
    }
    for (int32_t i = 0; i < lamp_count; i++) {
        Lamp &lamp = lamps[i];
        const bool is_as_before = is_lit == was_lit && lamp.is_cast;
        if (lamp.how == Lamp::WAVERS) {   // to one strength and another
            enum : uint32_t { IS_KNOWN = 0x1310e98, LEAST = 0x1310e94 };
            if (!(at(IS_KNOWN) & 1)) at(IS_KNOWN) |= 1, at<float>(LEAST) = 0.75f;
            const Exact step = (Exact)time * 0.600000024f;
            const bool is_up = lamp.now < lamp.to;
            const Exact now = is_up ? step + lamp.now : lamp.now - step;
            lamp.now = kept(now);
            if (is_up ? now >= lamp.to : now <= lamp.to) *(uint32_t *)&lamp.now = *(const uint32_t *)&lamp.to, lamp.to = kept(luck() * 0.25f + at<float>(LEAST));
        } else if (lamp.how != Lamp::FLICKERS && is_as_before) continue;
        const bool flickers = lamp.how == Lamp::FLICKERS;
        tell(LAMP_SET, this, i);
        if (flickers && is_lit && !was_lit) lamp_heard(matrix.place());
    }
}
void Model::splashed(float time) {
    enum : uint32_t { WATERS = 0x133a270, POOL_AT = 0x941d00, STIRRED = 0x90f6f0 };
    for (int32_t i = 0; i < splash_count; i++) {
        Splash &splash = splashes[i];
        const Exact rest = (Exact)splash.until_next - time;
        splash.until_next = kept(rest);
        if (!(rest <= 0)) continue;
        splash.until_next = kept(rest + 0.100000001f);
        Place its = splash.spot.bone->at;
        if (!splash.spot.is_in_park) its = carried<201, 201, 201>(matrix, its);
        void *const waters = one_of(WATERS, 0x178, 0x947720);
        float *const pool = tell<float *>(POOL_AT, waters, its.x, its.z);
        enum : uint32_t { SURFACE = 0x30 / 4 };
        if (!pool || !(__builtin_fabsl((Exact)its.y - pool[SURFACE]) < 1.0f)) continue;
        its.y = pool[SURFACE];
        tell(STIRRED, pool, &its, 2.0f, 1.0f);
    }
}
void Model::smoked() {
    enum : uint32_t { SMOKE = 0x133b4cc, MADE = 0x964e40, PLACED = 0x963fa0, VIEW = 0x1400160, TURNED_BACK = 0xcd78a0, ROOM = 0x417c20 };
    const int32_t before = smokes_made;
    if (before < smoke_count) {
        tell(ROOM, &smokes, smoke_count);
        for (int32_t i = before; i < smokes_made; i++) smokes[i] = NONE;
    }
    void *const smoke = at<void *>(SMOKE);
    for (int32_t i = 0; i < smoke_count; i++) {
        if (!smoke_spots[i].bone) continue;
        if (smokes[i] < 0) smokes[i] = tell<int32_t>(MADE, smoke, 0.25f, 2u);
        const Spot &spot = smoke_spots[i];
        const Place its = spot.bone->at;
        Place where = its;
        if (!spot.is_in_park) {
            const float one = spot.bone->one;
            Matrix out;
            const Matrix &m = *tell<const Matrix *>(TURNED_BACK, &at(VIEW), &out);
            const auto across = [&](uint32_t c) { return kept((((Exact)one * m[12 + c] + (Exact)its.z * m[8 + c]) + (Exact)its.y * m[4 + c]) + (Exact)its.x * m[c]); };
            where = {across(0), across(1), across(2)};
        }
        tell(PLACED, smoke, smokes[i], &where, 1u);
    }
}
// Something sent out into the air from now on, again and again (see repeats_zzzzzzzzzb.cpp).
struct Spring {
    int32_t kind;
    float least, lasts, size, grows, size_varies, turns, turns_vary, strays;
    float way_strays, falls, drifts, last, after;
};
int32_t spring_made(void *air, const Spring &its) {
    const Place way = {0, 0, 0};
    return tell<int32_t>(0x950e10, air, its.kind, its.least, its.lasts, its.size, its.grows, its.size_varies, its.turns, its.turns_vary, its.strays, &way, its.way_strays, its.falls, its.drifts, its.last, its.after, 0u, 0u);
}
void spring_ended(void *air, int32_t &which) {
    if (which != NONE) tell(0x94ef60, air, which), which = NONE;
}
void spring_at(void *air, int32_t which, const Place &place) { tell(0x94ddd0, air, which, &place); }
void spring_goes(void *air, int32_t which, const Place &way) { tell(0x94df40, air, which, &way); }
void spring_way_strays(void *air, int32_t which, float much) { tell(0x94df80, air, which, much); }
void spring_lasts(void *air, int32_t which, float time) { tell(0x94df20, air, which, time); }
void spring_strays(void *air, int32_t which, float much) { tell(0x94dfa0, air, which, much); }
Place longer(const Place &way, Exact by) { return {kept(way.x * by), kept(way.y * by), kept(way.z * by)}; }
float time_for(Exact rate, float one) { return kept(one / (rate <= 0 ? (Exact)9.99999975e-05f : rate)); }   // (as good as never, when there is no rate)
void Model::jet_on(Jet &jet, void *air) const {
    const Place from = jet.from.is_in_park ? jet.from.bone->at : carried<210, 12, 12>(matrix, jet.from.bone->at);
    const Place to = jet.to.is_in_park ? jet.to.bone->at : carried<210, 210, 210>(matrix, jet.to.bone->at);
    const Exact x = (Exact)to.x - from.x, z = (Exact)to.z - from.z;
    const float y = kept((Exact)to.y - from.y);
    const Exact far_off = root(squared<201>(x, y, z));
    if (far_off < 0.100000001f) {   // (shut)
        if (jet.how < 0 || jet.how > Jet::SPRAY) return;
        spring_ended(air, jet.springs[0]);
        if (jet.how != Jet::SPRAY) spring_ended(air, jet.springs[1]);
        return;
    }
    float open = kept(far_off);
    const Exact by = 1.0f / (Exact)open;
    const Place way = {kept(by * x), kept(y * by), kept(z * by)};
    if (open > 1.0f) open = 1;
    const float forever = 2.00000003e+30f;
    if (jet.springs[0] == NONE) switch (jet.how) {
        case Jet::SPRAY: jet.springs[0] = spring_made(air, {0xf, 0.00499999989f, 0, 0.200000003f, 0.600000024f, 0.100000001f, 0, 0, 0.0500000007f, 0, 0.899999976f, 0, -0.150000006f, forever}); break;
        case Jet::WATER:
            jet.springs[0] = spring_made(air, {5, 0.00499999989f, 0, 0.0799999982f, 0.0299999993f, 0.0399999991f, 0.157079637f, 0, 0.0500000007f, 0.300000012f, 2, 0, -0.25f, 10});
            jet.springs[1] = spring_made(air, {6, 0.00499999989f, 0, 0.0799999982f, 0.0299999993f, 0.0399999991f, 0.157079637f, 0, 0.0500000007f, 0.300000012f, 2, 0, -0.25f, 10});
            break;
        case Jet::STEAM:
            jet.springs[0] = spring_made(air, {0xf, 0.00499999989f, 0.625f, 0.200000003f, 0.100000001f, 1, 0, 1, 0.5f, 0, 1.79999995f, 0, 0.150000006f, forever});
            jet.springs[1] = spring_made(air, {5, 0.00499999989f, 0.75f, 0.400000006f, 0.100000001f, 1, 0, 1, 0.5f, 0, 0.5f, 0, 0.150000006f, forever});
            break;
        }
    const float speed = jet.speed;
    const int32_t *const springs = jet.springs;
    switch (jet.how) {
    case Jet::SPRAY: {
        const Exact fast = (Exact)open * 11.0f;
        const float its = kept(fast), strays = kept(fast * 0.25f);
        const Place goes = longer(way, its);
        const float rate = kept((Exact)open * 50.0f);
        spring_at(air, springs[0], from), spring_goes(air, springs[0], goes), spring_way_strays(air, springs[0], kept((Exact)its * 0.0f));
        spring_lasts(air, springs[0], kept(2 / (Exact)(rate <= 0 ? 9.99999975e-05f : rate))), spring_strays(air, springs[0], strays);
        break;
    }
    case Jet::WATER: {
        const Exact fast = (Exact)open * 30.0f;
        const float strays = kept(fast * 0.111111112f), lasts = time_for((Exact)open * 50.0f, 2);
        const Place goes = longer(way, fast);
        for (int i = 0; i < 2; i++) spring_at(air, springs[i], from), spring_goes(air, springs[i], goes), spring_lasts(air, springs[i], lasts), spring_strays(air, springs[i], strays);
        break;
    }
    case Jet::STEAM: {
        const Place goes = longer(way, speed), slower = {kept((Exact)goes.x * 0.5f), kept((Exact)goes.y * 0.5f), kept((Exact)goes.z * 0.5f)};
        const float lasts = time_for((Exact)open * 200.0f, 1);
        spring_at(air, springs[0], from), spring_goes(air, springs[0], goes), spring_way_strays(air, springs[0], speed), spring_lasts(air, springs[0], lasts);
        spring_at(air, springs[1], from), spring_goes(air, springs[1], slower), spring_way_strays(air, springs[1], kept((Exact)speed * 0.5f)), spring_lasts(air, springs[1], lasts);
        break;
    }
    }
}
void __thiscall model_on(Model *self, float time) {
    g_repeats_zzzzzzzzzc++;
    const float its_time = self->is_fast ? kept((Exact)time + time) : time;
    self->moved_on(its_time);
    self->swayed();
    self->lamps_on(its_time);
    self->splashed(time);
    self->smoked();
    if (self->jet_count > 0) {
        enum : uint32_t { AIR = 0x133a380 };
        void *const air = at<void *>(AIR);
        for (int32_t i = 0; i < self->jet_count; i++) self->jet_on(self->jets[i], air);
    }
    if (self->flags & Model::HAS_MORE) of(0x864da0, self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x868000[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe5, 0x1d, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZZC::ModelOn", 0x868000, first_0x868000, (&model_on), &g_repeats_zzzzzzzzzc);
