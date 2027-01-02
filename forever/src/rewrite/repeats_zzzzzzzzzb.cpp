// What is thrown into the air a little later: specks sent out, carried along and put out, and the trails that are drawn after things
// (tested by tools/equiv/tests/repeats_zzzzzzzzzb.inc).
#include "in_the_air.h"

namespace {

volatile long g_repeats_zzzzzzzzzb;

// ---- 0x94f250 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void InTheAir::lit() {   // as the sun and the sky do from above
    enum : uint32_t { WEATHER = 0x1103b6c, SKY = 0x130, SUN = 0x140 };
    float way[4];
    tell(0x4261f0, at<void *>(WEATHER), way);
    Exact high = ((Exact)-way[2] - way[0]) * 0.0f - way[1];
    if (high < 0) high = 0;
    const float *const weather = at<const float *>(WEATHER), *const sky = weather + SKY / 4, *const sun = weather + SUN / 4;
    struct { float red, green, blue; uint32_t shows; } both, *its;
    both = {kept((Exact)kept(sun[0] * high) + sky[0]), kept((Exact)kept(sun[1] * high) + sky[1]), kept(sun[2] * high + sky[2]), ((const uint32_t *)sun)[3]};
    decltype(both) out;
    its = tell<decltype(its)>(0x9fbd30, called<void *>(0x425920), &out, &both);
    *(Bits *)light = *(const Bits *)its;
    for (float &part : light) part = part < 0 ? 0 : part;
    for (float &part : light) part = part > 1 ? 1 : part;
    light_shows = 0;
}
// one of two places, or between them
Vec between(const Place &from, const Place &to, Exact much) {
    const Place more = {kept(much * to.x), kept(much * to.y), kept(much * to.z)};
    const Exact rest = 1.0f - much;
    return {(Exact)kept(rest * from.x) + more.x, (Exact)kept(rest * from.y) + more.y, rest * from.z + more.z};
}
void put(Place &to, const Vec &v) { to = {kept(v.x), kept(v.y), kept(v.z)}; }
// somewhere in a ball, half a unit from its middle at most
template <bool IS_ROUNDED> Vec in_a_ball() {
    for (;;) {
        const float z = kept(luck() - 0.5f), y = kept(luck() - 0.5f);
        const Exact x = luck() - 0.5f, its = IS_ROUNDED ? (Exact)kept(x) : x;
        if (x * its + (Exact)y * y + (Exact)z * z <= 0.25f) return {its, y, z};
    }
}
void strayed(Place &its, float much) {
    const Vec off = in_a_ball<true>();
    moved_by(its, {off.x * much, kept((Exact)much * off.y), kept((Exact)much * off.z)});
}
Vec on_a_ring(const Spring &source) {
    const Place &facing = source.facing.its;
    Vec off = in_a_ball<false>();
    const Exact out = off.y * facing.y + off.z * facing.z + off.x * facing.x;
    off = {off.x - kept(out * facing.x), off.y - kept(out * facing.y), off.z - kept(out * facing.z)};
    const Exact length = root(squared<201>(off.x, off.y, off.z));
    if (length == 0) off.z = 1;
    else {
        const Exact by = 1.0f / length;
        off = {off.x * by, off.y * by, kept(off.z * by)};
    }
    const Place &middle = source.from.its;
    return {(Exact)kept(off.x * source.across) + middle.x, (Exact)kept(off.y * source.across) + middle.y, off.z * source.across + middle.z};
}
// How long until the next one: longer where whoever looks is far away.
float every_now(const Spring &source, const Place &eye) {
    Vec middle = {source.from.its.x, source.from.its.y, source.from.its.z};
    const Place &to = source.to.its;
    if (source.shape == FROM_A_LINE) {
        middle = {(middle.x + to.x) * 0.5f, kept((Exact)kept(middle.y + to.y) * 0.5f), kept((Exact)kept(middle.z + to.z) * 0.5f)};
    } else if (source.shape == FROM_A_PATH) {
        const Place &a = source.path->its, &b = source.path_beside->its, &a_end = source.path[source.path_points - 1].its, &b_end = source.path_beside[source.path_points - 1].its;
        const Exact x = (Exact)a.x + b.x, y = (Exact)b.y + a.y, z = (Exact)b.z + a.z;
        middle = {kept((Exact)kept(x + a_end.x) + b_end.x) * (Exact)0.25f, kept(y + a_end.y + b_end.y) * (Exact)0.25f, kept((Exact)kept((Exact)kept(z) + a_end.z + b_end.z) * 0.25f)};
    }
    const float across = kept(eye.x - middle.x);
    const Exact far_off = root(squared<210>(across, eye.y - middle.y, eye.z - middle.z)), often = 1.0f / (Exact)source.least, least = often > 1.0f ? 1.0f : often;
    Exact near_it = 30.0f / (far_off + 1.0f);
    if (near_it > 1.0f) near_it = 1.0f;
    const Exact every = 1.0f / ((near_it * least + (1.0f - least)) * often);
    return every > source.least && every > 1.0f ? 1.0f : kept(every);
}
void InTheAir::sent_out(Spring &source, const Vec &pace, const Place &eye) {
    source.every = source.least;
    if (source.shape >= FROM_A_PLACE && source.shape <= FROM_A_PATH) source.every = every_now(source, eye);
    source.until_next = kept((Exact)source.every + source.until_next);
    enum : int32_t { BRIGHT = 0xb, DARK = 0xe };
    Specks &its = specks[source.kind >= DARK ? 2 : source.kind >= BRIGHT ? 1 : 0];
    const int32_t which = of<int32_t>(0x94e090, &its);
    Speck &speck = its.all[which];
    speck.path = speck.path_beside = nullptr;
    Place &at = speck.at.its;
    switch (source.shape) {
    case FROM_A_PLACE: speck.at.bits() = source.from.bits(); break;
    case FROM_A_LINE: put(at, between(source.from.its, source.to.its, luck())); break;
    case FROM_A_RING: put(at, on_a_ring(source)); break;
    case FROM_A_PATH: {
        const Exact aside = luck();
        speck.aside = kept(aside);
        put(at, between(source.path->its, source.path_beside->its, aside));
        speck.path = source.path, speck.path_beside = source.path_beside, speck.path_points = source.path_points, speck.pace = source.pace;
        break;
    }
    }
    strayed(at, source.strays);
    const float late = source.until_next;
    if (source.shape == FROM_A_PLACE && source.has_way) {
        const Place &before = source.way_before.its;
        put(speck.way.its, {(Exact)kept(pace.x * late) + before.x, (Exact)kept(pace.y * late) + before.y, pace.z * late + before.z});
    } else source.has_way = 1, speck.way.bits() = source.way.bits();
    strayed(speck.way.its, source.way_strays);
    speck.is_in_game_time = source.is_in_game_time, speck.burns = source.burns;
    speck.falls = source.falls, speck.drifts = source.drifts;
    speck.size = kept(((luck() - 0.5f) * source.size_varies + 1.0f) * source.size), speck.grows = source.grows;
    speck.turn = kept(luck() * 6.28318548f);
    const float most = kept((Exact)source.turns_vary * 0.5f + source.turns);
    speck.turns = kept(most - luck() * source.turns_vary);
    speck.lasts = speck.left = source.lasts;
    speck.from_high = at.y;
    speck.kind = source.kind, *(uint32_t *)&speck.stretches = source.unknown, speck.unknown_four = source.unknown_three, speck.unknown_three = source.unknown_two, speck.lies_its_way = source.unknown_four;
    // and as far on its way as it is late
    const Place &way = speck.way.its;
    if (speck.drifts > 0) {
        Place out;
        const Place &change = blown(speck, &out);
        const Exact half = (Exact)source.until_next * source.until_next * 0.5f, time = source.until_next;
        const Place more = {0, kept(half * change.y), kept(half * change.z)};
        moved_by(at, {half * change.x + kept(time * way.x), (Exact)kept(time * way.y) + more.y, kept((Exact)kept(time * way.z) + more.z)});
    } else {
        const Exact time = source.until_next, high = (Exact)kept(time * way.y) + at.y;
        at = {kept(time * way.x + at.x), kept(high), kept((Exact)kept(time * way.z) + at.z)};
        at.y = kept((Exact)speck.falls * source.until_next * source.until_next * -4.90500021f + high);
    }
    its.corners += 4, its.numbers += 6;
}
void InTheAir::trail_on(Trail &trail, int32_t which, float time) {
    Exact since = (Exact)time + trail.since;
    trail.since = kept(since), trail.left = kept((Exact)trail.left - time);
    for (; !(since < step); since = trail.since) {
        trail.since = kept((Exact)trail.since - step);
        for (int32_t i = 0; i < trail.count; i++) {
            TrailPoint &its = trail.points[i];
            its.way_before.bits() = its.way.bits();
            its.way.its.y = kept((Exact)its.way.its.y + sinks);
            its.before.bits() = its.at.bits(), its.turn_before = its.turn;
            const Place &way = its.way.its;
            moved_by(its.at.its, {(Exact)step * way.x, kept((Exact)step * way.y), kept((Exact)step * way.z)});
            its.turn = kept((Exact)step * trail.turns + its.turn);
        }
        if (--trail.first < 0) trail.first = trail.count - 1;
        TrailPoint &its = trail.points[trail.first];
        its.at.bits() = its.before.bits() = trail.from.bits();
        its.turn = its.turn_before = kept(((luck() - 0.5f) * 0.200000003f + 1.0f) * trail.turn);
        its.way.bits() = its.way_before.bits() = trail.way.bits();
        const float shows = trail.left > 0.200000003f ? 0.200000003f : trail.left;
        its.strong = kept((Exact)(shows < 0 ? 0 : shows) * 5.0f);
    }
    const Exact until_next = (Exact)trail.until_next - time;
    trail.until_next = kept(until_next);
    if (until_next <= 0) trail.until_next = kept(until_next + 0.0700000003f);
    if (!(trail.left < -8.0f)) return;
    Trail &its = trails[which];
    trail_corners -= its.count * 8, trail_numbers += 0x30 - its.count * 0x30;
    freed(its.points);
    if (trails[which].is_on) trails[which].is_on = 0, trails_free[trail_count - trails_used] = which, trails_used--;
}
// Where a speck is between its two paths as the time goes.
void along_path(Speck &speck, Exact left, float time) {
    const float gone = kept(((Exact)speck.lasts - left) * speck.pace), points_gone = kept(below(gone));
    const int32_t last = speck.path_points - 1;
    const auto not_past = [last](int32_t i) { return i > last ? last : i; };
    const int32_t here = not_past(whole(points_gone)), next = not_past(here + 1);
    const Exact on = (Exact)gone - points_gone, back = 1.0f - on, other = 1.0f - (Exact)speck.aside;
    const auto part = [](Exact much, const Spot &its) { return Place{kept(much * its.its.x), kept(much * its.its.y), kept(much * its.its.z)}; };
    const Place beside_next = part(on * speck.aside, speck.path_beside[next]), beside_here = part(back * speck.aside, speck.path_beside[here]), path_next = part(other * on, speck.path[next]);
    const Exact much = other * back;
    const Place &start = speck.path[here].its;
    const Place three = {kept(much * start.x + path_next.x + beside_here.x), kept((Exact)kept(much * start.y) + path_next.y + beside_here.y),
                         kept((Exact)kept((Exact)kept(much * start.z) + path_next.z) + beside_here.z)};
    const Exact x = (Exact)three.x + beside_next.x, y = (Exact)three.y + beside_next.y;
    const float z = kept((Exact)three.z + beside_next.z);
    Place &at = speck.at.its, &way = speck.way.its;
    const Vec moved = {x - at.x, y - at.y, kept((Exact)z - at.z)};
    at = {kept(x), kept(y), z};
    // its way comes round slowly to how it really goes
    const float by = kept(1.0f / (Exact)time);
    const Place goes = {kept(moved.x * by), kept(moved.y * by), kept(moved.z * by)};
    moved_by(way, {kept(((Exact)goes.x - way.x) * 0.0500000007f), ((Exact)goes.y - way.y) * 0.0500000007f, (Exact)kept((Exact)goes.z - way.z) * 0.0500000007f});
}
void InTheAir::speck_on(Speck &speck, float time) {
    const Exact left = (Exact)speck.left - time;
    speck.left = kept(left);
    if (speck.path) along_path(speck, left, time);
    else {
        Place &way = speck.way.its, out;
        if (speck.drifts > 0) {
            const Place &change = blown(speck, &out);
            moved_by(way, {(Exact)time * change.x, (Exact)time * change.y, kept((Exact)time * change.z)});
        } else way.y = kept((Exact)time * speck.falls * -9.81000042f + way.y);
        moved_by(speck.at.its, {(Exact)time * way.x, (Exact)time * way.y, kept((Exact)time * way.z)});
    }
    speck.size = kept((Exact)time * speck.grows + speck.size);
    const float around = 6.28318548f;
    const Exact turn = (Exact)time * speck.turns + speck.turn;
    speck.turn = kept(turn >= around ? turn - around : turn < 0 ? turn + around : turn);
    // a burning one goes out sooner the faster it falls, and some glow on for a while
    if (speck.burns != 1) return;
    const float falls = kept((Exact)speck.way.its.y * -0.666666687f), fast = falls > 0.5f ? falls : 0.5f, chance = fast < 0.949999988f ? fast : 0.949999988f;
    const Exact its = luck(), still = raised(1.0f - (Exact)chance, time);
    if (!(1.0f - still > its)) return;
    speck.path = speck.path_beside = nullptr, speck.burns = 0;
    if (luck() < 0.100000001f) {
        Place &way = speck.way.its;
        way = {kept((Exact)way.x * 0.100000001f), kept((Exact)way.y * 0.100000001f), kept((Exact)way.z * 0.100000001f)};
        speck.grows = 0.600000024f, speck.falls = 0.0500000007f, speck.drifts = 0.5f, speck.stretches = -1, speck.kind = 3, speck.unknown_two = speck.size;
    } else speck.left = kept((Exact)speck.lasts * 0.400000006f);
}
void __fastcall in_the_air(InTheAir *self, uint32_t, const Elapsed *elapsed) {
    g_repeats_zzzzzzzzzb++;
    self->lit();
    const Place eye = *(const Place *)(camera_now() + 0x160);
    const auto gone = [elapsed](uint32_t is_in_game_time) { return is_in_game_time ? elapsed->in_game : elapsed->always; };
    for (int32_t i = 0; i < self->source_count; i++) {
        Spring &source = self->sources[i];
        if (!source.is_on) continue;
        const float time = gone(source.is_in_game_time);
        if (!(time > 0)) continue;
        if (source.shape == NOTHING) { source.until_next = 0; continue; }
        const Exact until_next = (Exact)source.until_next - time;
        source.until_next = until_next < -1.0f ? -1.0f : kept(until_next);
        const Place &way = source.way.its, &before = source.way_before.its;
        const Exact by = 1.0f / (Exact)source.until_next;
        const float change = kept((Exact)way.z - before.z), rounded = kept(by);
        const Vec pace = {kept(by * ((Exact)way.x - before.x)), kept(((Exact)way.y - before.y) * rounded), kept((Exact)change * rounded)};
        while (source.until_next <= 0) self->sent_out(source, pace, eye);
    }
    for (int32_t i = 0; i < self->trail_count; i++) {
        Trail &trail = self->trails[i];
        if (!trail.is_on) continue;
        const float time = gone(trail.is_in_game_time);
        if (time > 0) self->trail_on(trail, i, time);
    }
    for (Specks &specks : self->specks)
        for (int32_t i = 0; i < specks.count; i++) {
            Speck &speck = specks.all[i];
            const float time = gone(speck.is_in_game_time);
            if (speck.left <= time) {   // (the last one takes its place)
                specks.corners -= 4, specks.numbers -= 6;
                tell(0x94ccd0, &speck, &specks.all[specks.count - 1]);
                specks.count--, i--;
            } else if (time > 0) self->speck_on(speck, time);
        }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x94f250[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZZB::InTheAir", 0x94f250, first_0x94f250, (&in_the_air), &g_repeats_zzzzzzzzzb);
