// The light at a time of day, a car that has left its track, how finely a thing is to be drawn, a thing on four wheels that goes on (tested by
// tools/equiv/tests/repeats_zzzzzzzzb.inc).
#include "park_sounds.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzb;

// ---- 0x426f40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Curves {   // each of them a number that changes through the day
    uint8_t *self;
    uint32_t time;
    Exact at_now(uint32_t which) const { return tell<Exact>(0x426950, self + which, time, 1u); }
    float operator[](uint32_t which) const { return kept(at_now(which)); }
};
void __thiscall light_at_time(uint8_t *self, uint8_t *to) {
    g_repeats_zzzzzzzzb++;
    enum : uint32_t { EACH = 0x10, WEATHER = 0x1341930, HOW_SUN_SHINES = 0x10ed780, IS_TURNED_ROUND = 2, GAME_KIND = 0x12f018c, LIGHTS = 0x425920 };
    enum Curve : uint32_t { HEIGHT = 0x420, COLOURS = 0x430, STRENGTH = 0x4c0, FIVE = 0x4d0, WATER = 0x520, OTHERS = 0x550, LAST = 0x650 };
    enum Own : uint32_t { NIGHT_UNTIL = 0x660, NIGHT_FROM = 0x664, LISTENERS = 0x678, MANY_LISTENERS = 0x680, WATER_BY = 0x68c, OTHERS_BY = 0x698 };
    enum Weather : uint32_t { CLOUD_COLOURS = 0xa8, CLOUDED = 0xf0 };
    enum Light : uint32_t { TIME = 4, SUN_HEIGHT = 8, SUN_WAY = 0x10, ROWS = 0x20, LIT = 0x40, IS_NIGHT = 0x50, SHADOW_WAY = 0x60, HOW_STRONG = 0x70, ITS_FIVE = 0x74, ITS_WATER = 0x88, ITS_LAST = 0xe4 };
    const Curves curves = {self, in(to, TIME)};
    float colours[3][3];
    for (uint32_t i = 0; i < 9; i++) colours[i / 3][i % 3] = curves[COLOURS + i * EACH];
    const float strength = curves[STRENGTH];
    uint8_t *const weather = at(WEATHER) ? at<uint8_t *>(WEATHER) : called<uint8_t *>(0x9ead70);
    const float clouded = kept((1.0f - (Exact)in<float>(weather, CLOUDED)) * strength + in<float>(weather, CLOUDED));
    Bits room;
    const float height = curves[HEIGHT];
    in<float>(to, SUN_HEIGHT) = height;
    in<Bits>(to, SUN_WAY) = *tell<const Bits *>(0x426560, self, &room, height);
    in<float>(to, ITS_LAST) = curves[LAST];
    const float turned = at(HOW_SUN_SHINES) == IS_TURNED_ROUND ? in<float>(to, SUN_HEIGHT) : -0.785398185f;
    in<Bits>(to, SHADOW_WAY) = *tell<const Bits *>(0x4266a0, self, &room, turned);
    for (uint32_t r = 0; r < 3; r++) {
        float *const row = &in<float>(to, ROWS + r * EACH);
        for (uint32_t i = 0; i < 3; i++) {
            const float sum = kept((Exact)in<float>(weather, CLOUD_COLOURS + r * EACH + i * 4) + colours[r][i]);   // (with the clouds', and none under nothing)
            row[i] = 0 >= sum ? 0 : sum;
        }
        row[3] = 1;
    }
    in<float>(to, HOW_STRONG) = clouded;
    const uint8_t *const kind = at<const uint8_t *>(GAME_KIND);
    if (kind && kind[0x11]) in<float>(to, HOW_STRONG) = kept((Exact)clouded * 0.300000012f + 0.699999988f);
    const float time = in<float>(to, TIME);
    to[IS_NIGHT] = !(time > in<float>(self, NIGHT_UNTIL)) && time >= in<float>(self, NIGHT_FROM);
    for (uint32_t i = 0; i < 5; i++) in<float>(to, ITS_FIVE + i * 4) = curves[FIVE + i * EACH];
    struct { float rgb[3]; uint32_t a; } lit;
    tell(0x9fbd30, called<void *>(LIGHTS), &lit, to + LIT);
    for (uint32_t i = 0; i < 3; i++) lit.rgb[i] = kept((Exact)lit.rgb[i] * in<float>(self, WATER_BY + i * 4));
    for (uint32_t i = 0; i < 3; i++) in<float>(to, ITS_WATER + i * 4) = kept(curves.at_now(WATER + i * EACH) * lit.rgb[i]);
    in<float>(to, ITS_WATER + 0xc) = 1;
    static const uint8_t PLACES[] = {0x98, 0x9c, 0xa0, 0xa4, 0xac, 0xb0, 0xb4, 0xb8, 0xbc, 0xc4, 0xc8, 0xcc, 0xd4, 0xd8, 0xdc, 0xe0};
    uint32_t i = 0;
    for (const uint8_t place : PLACES) {
        in<float>(to, place) = kept(curves.at_now(OTHERS + i * EACH) * in<float>(self, OTHERS_BY + i * 4));
        i++;
    }
    for (int32_t n = 0; n < in<int32_t>(self, MANY_LISTENERS); n++) ask(in<void **>(self, LISTENERS)[n], 4, to);
}

// ---- 0x4b5350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Tumbling {
    uint8_t *self;
    Turn turn;
    void spins() {   // about what was its way up, and over about the same at a speed of its own
        enum : uint32_t { OVER = 0x28, ROUND = 0x2c };
        const Place up = turn.row(1);
        const float over = in<float>(self, OVER);
        tell(0xbedd30, &turn, kept(-(Exact)in<float>(self, ROUND)));
        turn.counted();
        const Exact share = over / (root(squared<21>(up.x, up.y, up.z)) + 1.17549435e-38f);
        const float x = kept((Exact)up.x * share), y = kept((Exact)up.y * share);
        const Exact z = up.z * share, angle = root(squared<21>(x, y, z));
        const float much = kept(angle);
        if (angle > 9.99999968e-21f) {
            const Exact once = 1.0f / (Exact)much;
            const Place about = {kept((Exact)x * once), kept((Exact)y * once), kept(z * once)};
            const float its_sine = kept(sine(much)), its_cosine = kept(cosine(much));
            for (auto &row : turn.rows) tell(0xbfb1c0, row, &about, its_sine, its_cosine);
        }
        turn.counted();
    }
};
void __thiscall car_tumbles(uint8_t *self, uint32_t) {
    g_repeats_zzzzzzzzb++;
    enum : uint32_t { SPINS = 0x24, WAY_BACK = 0x30, WHICH = 0x5c, ALL = 0x64, WHEN = 0x6c, TURN = 0x19c, PLACE = 0x1dc, CHANGED = 0x220, HAS_MORE = 0x223, IS_OFF = 0x234, GROUND = 0x7c };
    struct Track { uint8_t *its; uint32_t from, unknown8; const uint32_t *times; uint32_t unknown10; };
    if (!of<uint8_t>(0x4b51e0, self - 4)) return;
    const Track &track = in<const Track *>(self, ALL)[in<int32_t>(self, WHICH)];
    uint32_t when = track.from;
    if (in(self, IS_OFF)) {
        in(self, IS_OFF) = 1;
        when = track.times[in<int32_t>(self, WHEN)];
    }
    Matrix room;
    const Matrix pose = *ask<const Matrix *>(track.its + 8, 8, &room, when);
    Tumbling car = {self, turn_in(pose)};
    Turn &turn = car.turn;
    const Place &from = pose.place();
    Place there = from;
    const float back = in<float>(self, WAY_BACK);
    if (back > 0) {   // behind where it would be, yet not under the ground
        car.spins();
        const Place &ahead = turn.row(2);
        const Exact far_off = (Exact)in<float>(self, WAY_BACK) * in<float>(self, WAY_BACK);
        const float y = kept((Exact)ahead.y * far_off), z = kept(kept((Exact)ahead.z * far_off) * (Exact)0.75f);
        there.x = kept(from.x - (Exact)ahead.x * far_off * 0.75f);
        there.y = kept(from.y - (Exact)y * 0.75f);
        there.z = kept((Exact)from.z - z);
        const Exact ground = tell<Exact>(0x8f6760, in<void *>(called<void *>(0x40a090), GROUND), there.x, there.z, 0u) + 0.5f;
        if (there.y < ground) {
            there.y = kept(ground);
            const Place towards = {kept((Exact)from.x - there.x), kept((Exact)from.y - there.y), kept((Exact)from.z - there.z)};
            turn.square(&towards, turn.rows[1]);
            turn.times = 0;
        }
    } else if (self[SPINS]) car.spins();
    in<Place>(self, PLACE) = there;
    in<uint16_t>(self, CHANGED) |= self[HAS_MORE] ? 3 : 2;
    for (uint32_t r = 0; r < 3; r++) in<Bits>(self, TURN + r * 0x10) = *(const Bits *)turn.rows[r];
    in<int32_t>(self, TURN + sizeof(turn.rows)) = turn.times;
}

// ---- 0x864da0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v <= r ? r : r + 1.0f;
}
Place put_by(const Matrix &pose, const Place &its) {
    const auto along = [&](uint32_t i) { return kept(summed<210>((Exact)its.x * pose[i], (Exact)its.y * pose[4 + i], (Exact)its.z * pose[8 + i]) + pose[12 + i]); };
    return {along(0), along(1), along(2)};
}
struct Seen {   // the page, as a camera sees it
    struct Dot { float x, y; };
    void *camera;
    bool is_any = false;   // (whether anything asked for was seen)
    static Dot page() { return {kept(wide(at<void *>(PAGE))), kept(high(at<void *>(PAGE)))}; }
    Dot operator()(const Place &place) {
        const Dot size = page();
        Dot dot;
        is_any |= tell<uint8_t>(0xcd7dc0, camera, &dot, &place, &size) != 0;
        return dot;
    }
};
void __fastcall detail_on_page(uint8_t *self) {   // by how long it is there, and how far its farthest side is turned to the camera
    g_repeats_zzzzzzzzb++;
    enum : uint32_t { POSE = 0x60, THEMES = 0x1106e38, AHEAD = 0x140, ALL = 0x14, MANY = 0x18, NO_THEME = 0x1c, CORNERS = 8, BY_X = 1, BY_Y = 2, BY_Z = 4 };
    struct Side { Place way; float unknown0c; };
    struct Sides {
        Side *all = nullptr;
        int32_t many = 0;
        ~Sides() { if (all) freed(all); }
    } sides;
    struct Padded { Place is; uint32_t unknown0c; } least, most;
    tell(0x863140, self, &least, &most, &sides);
    const Matrix &pose = in<const Matrix>(self, POSE);
    const Place one = put_by(pose, least.is), other = put_by(pose, most.is);
    void *const camera = camera_now();
    const Place &ahead = in<Place>(camera, AHEAD);
    float turned = 0;
    for (int32_t i = 0; i < sides.many; i++) {
        const Place &way = sides.all[i].way;
        const auto part = [&](const Place &row, float by) { return Place{kept((Exact)row.x * by), kept((Exact)row.y * by), kept((Exact)row.z * by)}; };
        const Place by_x = part(pose.row(0), way.x), by_y = part(pose.row(1), way.y), by_z = part(pose.row(2), way.z);
        const Exact x = (Exact)kept((Exact)by_x.x + by_y.x) + by_z.x, y = (Exact)kept((Exact)by_x.y + by_y.y) + by_z.y;
        const Exact z = ((Exact)way.y * pose[6] + by_x.z) + (Exact)way.z * pose[10];
        const Exact along = summed<120>(x * ahead.x, y * ahead.y, z * ahead.z);
        if (turned < along) turned = kept(along);
    }
    Seen seen = {camera};
    const Place middle = {kept(kept((Exact)other.x + one.x) * (Exact)0.5f), kept(kept((Exact)other.y + one.y) * (Exact)0.5f), kept(((Exact)other.z + one.z) * 0.5f)};
    seen(middle);
    const auto corner = [&](uint32_t which) { return Place{(which & BY_X ? one : other).x, (which & BY_Y ? one : other).y, (which & BY_Z ? one : other).z}; };
    float longest = 0;   // (squared)
    for (uint32_t i = 0; i < CORNERS; i++)
        for (uint32_t k = 0; k < i; k++) {
            const Seen::Dot from = seen(corner(i)), to = seen(corner(k));
            const Exact x = (Exact)from.x - to.x, y = (Exact)from.y - to.y;
            const float length = kept(x * x + y * y);
            if (!(length < longest)) longest = length;
        }
    longest = kept(root(longest));
    const Seen::Dot size = Seen::page();
    const float dots = kept(above(longest));
    void *const themes = at<void *>(THEMES);
    const int32_t which = tell<int32_t>(0x45e4f0, themes, self);
    void *const theme = which >= 0 && which < in<int32_t>(themes, MANY) ? in<void *const *>(themes, ALL)[which] : in<void *>(themes, NO_THEME);
    tell(0x45e510, theme, (uint32_t)seen.is_any, dots, turned, &size);
}

// ---- 0xa673d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Body {
    uint8_t unknown00[0xc];
    uint8_t *const *parts;
    int32_t many;
};
struct Runabout {
    uint8_t unknown00[0xc], box[0x3c];
    Body *body;
    void *wheels[4];
    int32_t laden;
    uint8_t unknown60[0x24];
    float speed;
    uint8_t unknown88[0x44];
    Place middle;
    uint32_t unknownd8;
    uint8_t *shown, *wheels_shown[4];
    int32_t shadow;
    Sound *starts, *stops, *runs;
    float going, pitch;
};
static_assert(offsetof(Runabout, body) == 0x48 && offsetof(Runabout, laden) == 0x5c && offsetof(Runabout, speed) == 0x84 && offsetof(Runabout, middle) == 0xcc && offsetof(Runabout, shown) == 0xdc && offsetof(Runabout, pitch) == 0x104);
Exact nearer(float from, Exact to, float step) {   // no more than a step at once
    Exact off = to - from;
    if (__builtin_fabsl(off) > step) off = off > 0 ? step : -(Exact)step;
    return off + from;
}
void heard_as_loud(Sound *sound, float as_kept, Exact loudness) {
    sound->loudness = as_kept;
    field<float>(sound->settings, 0x58) = kept(at<const uint32_t[1]>(0x12f0168)[sound->kind] ? 0 : loudness * at<const float[1]>(0x10edd40)[sound->kind]);
}
void shadow_under(Runabout *self, const Place &least, const Place &most) {
    enum : uint32_t { SHADOWS = 0x8ea330, BLOB = 0xf720ec, KINDS = 0x130bb48 };
    if (self->shadow != -1) return (void)tell(0x8e8140, called<void *>(SHADOWS), self->shadow, &least, &most);
    uint32_t name[7];
    tell(0x403f30, name, (uint32_t)BLOB, (uint32_t)KINDS, 1u);
    uint8_t *const picture = tell<uint8_t *>(0x8ea090, called<void *>(SHADOWS), name[2]);
    self->shadow = tell<int32_t>(0x8eb0f0, called<void *>(SHADOWS), &least, &most, picture ? picture + 4 : nullptr, 1u, 0u, ~0u, 1u);
    tell(0x8e83b0, called<void *>(SHADOWS), self->shadow, 20.0f);
    of(0xbd1880, name);
}
void __thiscall runabout_goes(Runabout *self, const uint8_t *message) {
    g_repeats_zzzzzzzzb++;
    enum : uint32_t { PASSED = 0xc, PART_PLACE = 0x10, MODEL = 0xc, POSE = 0x60, SOUND_RATE = 0x5c, SOUND_PLACE = 0x60 };
    const auto pose_of = [](void *body, Matrix &pose) { tell(0xa6d7b0, body, &pose); };
    Matrix pose;
    pose_of(self->body, pose);
    const Place middle = put_by(pose, self->middle);
    memcpy(&pose.all[12], &middle, sizeof middle);
    tell(0x869400, self->shown, &pose);
    for (uint32_t i = 0; i < 4; i++) {   // (a wheel's own axle is another way than its picture's)
        pose_of(self->wheels[i], pose);
        const Place axle = pose.row(0);
        for (uint32_t k = 0; k < 3; k++) pose[k] = -pose[4 + k];
        memcpy(&pose.all[4], &axle, sizeof axle);
        tell(0x869400, self->wheels_shown[i], &pose);
    }
    const Body &body = *self->body;
    struct Padded { Place is; uint32_t unknown0c; } least = {{}, NO_NUMBER}, most = {{}, NO_NUMBER};
    for (int32_t i = 0; i < body.many; i++) {
        const Place &place = in<Place>(body.parts[i], PART_PLACE);
        if (!i) {
            least.is = most.is = place;
            continue;
        }
        const auto taken = [](float &low, float &top, float its) {
            if (its < low) low = its;
            if (its > top) top = its;
        };
        taken(least.is.x, most.is.x, place.x);
        taken(least.is.y, most.is.y, place.y);
        taken(least.is.z, most.is.z, place.z);
    }
    least.is = {kept((Exact)least.is.x - 1.0f), kept((Exact)least.is.y + 0.5f), kept((Exact)least.is.z - 1.0f)};
    most.is = {kept((Exact)most.is.x + 1.0f), kept((Exact)most.is.y + 1.0f), kept((Exact)most.is.z + 1.0f)};
    shadow_under(self, least.is, most.is);
    Padded low = {{}, NO_NUMBER}, top = {{}, NO_NUMBER};
    ((void(__fastcall *)(void *, void *, void *, const void *))0x864620)(in<void *>(self->shown, MODEL), &low, &top, self->shown + POSE);
    tell(0x48ca20, self->box, &low, &top);
    const float &passed = in<const float>((void *)message, PASSED);
    const auto gone_on = [&](uint8_t *shown) { tell(0x868000, shown, passed); };
    gone_on(self->shown);
    for (uint8_t *const wheel : self->wheels_shown) gone_on(wheel);
    const bool is_driven = __builtin_fabsf(self->speed) > 0.00999999978f;
    const Exact going = nearer(self->going, is_driven ? 1 : 0, kept((Exact)passed / (is_driven ? 1.0f : 0.200000003f)));
    self->going = kept(going);
    heard_as_loud(self->starts, kept(1.0f - going), 1.0f - going);
    heard_as_loud(self->runs, self->going, self->going);
    const Exact pitch = nearer(self->pitch, 1.0f - (Exact)self->laden * 0.25f, kept((Exact)passed * 10.0f));
    self->pitch = kept(pitch);
    const Exact rate = (pitch * 0.5f + self->going) * 0.200000003f + 0.75f;
    Sound *const runs = self->runs;
    *(float *)&runs->others[1] = kept(rate);
    field<float>(runs->settings, SOUND_RATE) = kept(rate * *(const float *)&runs->others[2]);
    runs->from_start = 0;
    *(float *)&runs->more[3] = kept(*(const float *)&runs->more[0] / rate);
    for (Sound *const sound : (Sound *const[]){self->starts, self->stops, runs}) field<Place>(sound->settings, SOUND_PLACE) = middle;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x426f40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZB::LightAtTime", 0x426f40, first_0x426f40, (&light_at_time), &g_repeats_zzzzzzzzb);
static const uint8_t first_0x4b5350[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x14, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZB::CarTumbles", 0x4b5350, first_0x4b5350, (&car_tumbles), &g_repeats_zzzzzzzzb);
static const uint8_t first_0x864da0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x2b, 0x1b, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZB::DetailOnPage", 0x864da0, first_0x864da0, (&detail_on_page), &g_repeats_zzzzzzzzb);
static const uint8_t first_0xa673d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd8, 0x33, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZB::RunaboutGoes", 0xa673d0, first_0xa673d0, (&runabout_goes), &g_repeats_zzzzzzzzb);
