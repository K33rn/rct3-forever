// What is carried along, more windows laid out, what is pointed at, pieces that join well, cars moved on, trails, sounds that swell, running averages, trains let go, rows of animals, speeds on a track, bones on bones
// (tested by tools/equiv/tests/repeats_zzzzzzg.inc).
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzg;

enum Body : uint32_t { BODY = 0x5c, BODY_KIND = 0x12f5300, POSE = 0x70 };
constexpr float WHOLE_TURN = 6.2831854820251465f;

// ---- 0x4c5620 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall body_carried(uint8_t *self, const Matrix *pose) {   // on what goes along there, upright and turned round by itself
    g_repeats_zzzzzzg++;
    enum : uint32_t { HOW_FAR = 0x88, ROUND = 0x8c };
    const float off = in<float>(self, HOW_FAR);
    const Place &way = pose->place(), &one = pose->row(1), &two = pose->row(2);
    const Exact x = (Exact)off * way.x;
    const float y = kept((Exact)off * way.y), z = kept((Exact)off * way.z);
    const float twice_z = kept((Exact)two.z + one.z);
    const Place middle = {kept(((Exact)two.x + one.x) * 0.5f), kept(((Exact)two.y + one.y) * 0.5f), kept((Exact)twice_z * 0.5f)};
    const Place place = {kept(middle.x + x), kept((Exact)middle.y + y), kept((Exact)middle.z + z)}, up = {0, 1, 0};
    Turn turn = UNTURNED;
    tell(0xbed440, &turn, &way, &up);
    turn.times = 0;
    tell(0xbeddc0, &turn, in<float>(self, ROUND));
    turn.counted();
    const Matrix its = placed_at(turn, &place);
    in<Matrix>(other<BODY_KIND>(self, BODY), POSE) = its;
}

// ---- 0x9de250 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tabs_laid_out(uint8_t *self) {   // rows from the foot up, the list over them, and the buttons there are from the right
    g_repeats_zzzzzzg++;
    enum : uint32_t { LAST_ROW = 0xd4, ROWS = 0xd8, ROWS_MANY = 4, TITLE = 0xe8, BUTTONS = 0xec, BUTTONS_MANY = 3, ICON = 0xf4, LIST = 0xf8, HEAD = 0xfc };
    constexpr float ROW = 42, GAP = 5, BIG_GAP = 10;
    float top = kept(high(self) - ROW);
    put(child(self, LAST_ROW), 0, top, wide(self), (Exact)top + ROW);
    for (uint32_t i = 0; i < ROWS_MANY; i++) {
        top = kept((Exact)top - ROW);
        put(child(self, ROWS + i * 4), GAP, top, (wide(self) - BIG_GAP) + GAP, (Exact)top + ROW);
    }
    put(child(self, HEAD), 0, 0, wide(self), high(child(self, BUTTONS)) + BIG_GAP);
    const Exact below = (Exact)in<float>(child(self, HEAD), Y1) + GAP;
    put(child(self, LIST), 0, below, wide(self), (in<float>(child(self, LAST_ROW), Y0) - below) + below);
    float x = kept(wide(self));
    for (uint32_t i = 0; i < BUTTONS_MANY; i++) {
        const bool is_there = of<uint8_t>(0x9d9c00, (const void *)i) != 0;
        void *const button = child(self, BUTTONS + i * 4);
        if (is_there) {
            x = kept(x - (wide(button) + GAP));
            put_and_shown(button, x, GAP, wide(button) + x, high(button) + GAP);
        } else hidden(button);
    }
    void *const icon = child(self, ICON);
    put(child(self, TITLE), GAP, GAP, ((Exact)in<float>(icon, X0) - BIG_GAP) + GAP, high(icon) + GAP);
    of(0x9dd650, self);
}

// ---- 0xb56510 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall hit_by_line(uint8_t *self, const Place *from, const Place *way, void *found) {   // looked for as the thing itself sees the line, while it is still there
    g_repeats_zzzzzzg++;
    enum : uint32_t { MOTION_OF = 0x84, LASTS = 0x18, POSE_OF_IT = 0xd0, SHAPE = 0xbc };
    const float lasts = in<float>(in<void *>(self, MOTION_OF), LASTS);
    if (!(of<Exact>(0xb55e90, self) < lasts)) return 0;
    alignas(16) Matrix its = in<Matrix>(self, POSE_OF_IT);
    of(0xc1fc30, &its);
    const auto turned = [&its](const Place &v, uint32_t i) { return ((Exact)v.y * its[4 + i] + (Exact)v.x * its[i]) + (Exact)v.z * its[8 + i]; };
    struct Four { float x, y, z; uint32_t none; };
    const Four start = {kept(turned(*from, 0) + its[12]), kept(turned(*from, 1) + its[13]), kept(turned(*from, 2) + its[14]), NO_NUMBER};
    const Four ahead = {kept(turned(*way, 0)), kept(turned(*way, 1)), kept(turned(*way, 2)), NO_NUMBER};
    return tell<uint8_t>(0xceee80, in<void *>(self, SHAPE), &start, &ahead, found);
}

// ---- 0xa6c0e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl marker_switched() {   // away when it is there, else a new one over the land under the pointer
    g_repeats_zzzzzzg++;
    enum : uint32_t { MARKER = 0x13429b4, POINTER = 0xdc, SPOT_X = 0xd4, SPOT_Y = 0xd8, SIZE = 0x110 };
    constexpr float OVER_LAND = 10;
    if (at(MARKER)) {
        ask(at<void *>(MARKER), 0, 1u);
        if (at(MARKER)) return;
    }
    void *const page = at<void *>(PAGE), *const pointer = in<void *>(page, POINTER);
    const float y = kept((Exact)in<float>(pointer, Y0) - in<float>(pointer, SPOT_Y)), x = kept((Exact)in<float>(pointer, X0) - in<float>(pointer, SPOT_X));
    uint8_t *const camera = camera_now();
    uint8_t *const grid = grid_there();
    void *const now = at<void *>(PAGE);
    const Exact across = wide(now), down = high(now);
    struct Four { float x, y, z; uint32_t none; } from, way, met;
    from.none = way.none = met.none = NO_NUMBER;
    tell(0xcd79c0, camera, kept(((Exact)x + x - across) / across), kept(((Exact)y + y - down) / down), &from, &way);
    float distance;
    uint8_t x_there, z_there, side;
    if (!tell<uint8_t>(0x8c5360, grid, &from, &way, &distance, &met, &x_there, &z_there, &side, 0u)) return;
    const Exact z = (Exact)way.z * distance;
    const float high_there = kept((Exact)way.y * distance), aside = kept((Exact)way.x * distance);
    const Exact to_z = z + from.z;
    const float ground = kept((Exact)from.y + high_there);
    alignas(16) Matrix pose = UNMOVED;
    pose[12] = kept((Exact)from.x + aside);
    pose[13] = kept((Exact)ground + OVER_LAND);
    pose[14] = kept(to_z);
    if (void *const room = memory(SIZE)) tell(0xa65730, room, 0u, &pose);
}

// ---- 0x5c1a40 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact angle_of(Exact cosine) {   // (by the game's library)
    uint32_t a, c, d;
    __asm__ volatile("movl $0xddebc0, %%eax\n\tcall *%%eax" : "+t"(cosine), "=a"(a), "=c"(c), "=d"(d) : : "memory", "cc", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return cosine;
}
bool __thiscall seats_are_across(uint8_t *self, uint8_t *next) {   // one car's rows and the next one's, neither the same way nor the opposite
    g_repeats_zzzzzzg++;
    enum : uint32_t { LOOKS = 0x40, SHAPE_OF = 0x94, ITS_DESIGN = 0x94, SEATS = 0xac };
    constexpr float NEXT_TO_NONE = 0.1f, ALIKE = 0.628318548f, OPPOSITE = 2.51327419f;
    void *const shape = ask<void *>(self + LOOKS, SHAPE_OF), *const next_shape = ask<void *>(next + LOOKS, SHAPE_OF);
    struct Flat { float x, z; };
    const auto across = [](void *of_shape, uint8_t *car) {   // from the first of a row to the second
        Matrix one_room, other_room;
        const uint32_t row = of(0x59a2d0, in<void *>(other<ATTRACTION>(car, ITS_DESIGN), SEATS));
        const Place &one = *tell<const Place *>(0xbc8500, of_shape, &one_room, 1u, row, 0u), &two = *tell<const Place *>(0xbc8500, of_shape, &other_room, 0u, row, 0u);
        return Flat{kept((Exact)two.x - one.x), kept((Exact)two.z - one.z)};
    };
    Flat a = across(shape, self), b = across(next_shape, next);
    const auto length = [](const Flat &v) { return root((Exact)v.z * v.z + (Exact)v.x * v.x); };
    const Exact its = length(a);
    const float a_long = kept(its);
    if (its < NEXT_TO_NONE) return false;
    const Exact b_long = length(b);
    if (b_long < NEXT_TO_NONE) return false;
    const auto unit = [](Flat &v, Exact scale) { v = {kept((Exact)v.x * scale), kept((Exact)v.z * scale)}; };
    unit(a, 1.0f / (Exact)a_long);
    unit(b, 1.0f / b_long);
    const Exact angle = angle_of((Exact)b.z * a.z + (Exact)b.x * a.x);
    return !(angle < ALIKE) && !(angle > OPPOSITE);
}

// ---- 0xa55e40 ------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { ROW_PICTURE = 0x13049e4, ROW_COLOURS = 0x10f20c4 };
void __fastcall table_laid_out(uint8_t *self) {   // its heads from the right one after another, then row over row, every other one darker
    g_repeats_zzzzzzg++;
    enum : uint32_t { LAST_HEAD = 0x1c4, THIRD_HEAD = 0x1c8, SECOND_HEAD = 0x19c, FIRST_HEAD = 0x1cc, NAMES = 0x1d0, LIST = 0xfc, ROWS = 0xe0 };
    constexpr float GAP = 8, HEAD = 30, ROW = 60, BAR = 18;
    const auto head_ends = [self](uint32_t which, Exact right) {
        void *const head = child(self, which);
        const Exact x = right - wide(head);
        put(head, x, 0, wide(head) + x, high(head));
    };
    const auto before = [self](uint32_t which) { return (Exact)in<float>(child(self, which), X0) - GAP; };
    head_ends(LAST_HEAD, wide(self));
    head_ends(THIRD_HEAD, before(LAST_HEAD));
    head_ends(SECOND_HEAD, before(THIRD_HEAD));
    head_ends(FIRST_HEAD, before(SECOND_HEAD));
    put(child(self, NAMES), 0, 0, in<float>(child(self, FIRST_HEAD), X0), HEAD);
    put(child(self, LIST), 0, HEAD, wide(self), (high(self) - HEAD) + HEAD);
    const float right = kept(wide(self) - BAR);
    float top = 0;
    bool is_light = true;
    for (Row *row = in<Row *>(self, ROWS); row->next && row; is_light = !is_light) {
        top = kept((Exact)top - ROW);
        put(row->its, 0, top, right, (Exact)top + ROW);
        tell(0x6b0230, row->its, (uint32_t)ROW_PICTURE, 0u);
        tell(0x6ad0b0, row->its, at(ROW_COLOURS + is_light * 8));
        row = row->next;
    }
    rows_room(in<uint8_t *>(self, LIST), top, right);
}

// ---- 0x4c84e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall body_moves_on(uint8_t *self, const float *step) {   // along and round, slower and slower once its time is over
    g_repeats_zzzzzzg++;
    enum : uint32_t { ALONG_IT = 0x78, ALL_ALONG = 0x80, ROUND = 0x8c, ROUND_FAST = 0x90, SLOPE = 0x98, HOW = 0xc4, LEFT_OF_IT = 0xc8, IS_THROWN = 2, STEP_WAY = 0x10 };
    constexpr float QUICK = 1.8f, SLOWS = 0.1f;
    const Place ahead = in<Matrix>(other<BODY_KIND>(self, BODY), POSE).row(2);
    const auto is_thrown = [self] { return in(self, HOW) == IS_THROWN; };
    float quick = QUICK;
    if (is_thrown()) {
        const float slope = in<float>(self, SLOPE);
        const float *const by = step + STEP_WAY;
        quick = kept(((((Exact)ahead.z * slope) * by[2] + ((Exact)ahead.y * slope) * by[1]) + ((Exact)ahead.x * slope) * by[0]) + QUICK);
    }
    const Exact by = (Exact)quick * step[0];
    in<float>(self, ALL_ALONG) = kept(by + in<float>(self, ALL_ALONG));
    in<float>(self, ALONG_IT) = kept(by + in<float>(self, ALONG_IT));
    tell(0x5dbcd0, of<void *>(0x4c7420, self), self + ALONG_IT);
    float &round = in<float>(self, ROUND), &fast = in<float>(self, ROUND_FAST), &left = in<float>(self, LEFT_OF_IT);
    const uint32_t round_before = in(self, ROUND);
    const Exact turned = (Exact)fast * step[0] + round;
    round = kept(turned);
    if (turned < 0) {
        Exact now = round;
        do now += WHOLE_TURN; while (now < 0);
        round = kept(now);
    }
    if (round > WHOLE_TURN) {
        Exact now = round;
        do now -= WHOLE_TURN; while (now > WHOLE_TURN);
        round = kept(now);
    }
    tell(0x4c8360, self, step, round_before);
    if (left > 0) {
        const Exact now = (Exact)left - step[0];
        left = kept(now);
        if (now < 0) left = 0;
    }
    if (!(left <= 0)) return;
    if (is_thrown()) fast = 0;
    else if (fast > 0) {
        const Exact now = fast - (Exact)step[0] * SLOWS;
        fast = kept(now);
        if (now < 0) fast = 0;
    } else if (fast < 0) {
        const Exact now = (Exact)step[0] * SLOWS + fast;
        fast = kept(now);
        if (now > 0) fast = 0;
    }
}

// ---- 0xa367e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall chooser_laid_out(uint8_t *self) {   // small pictures in columns as far down as there is room, beside them what is chosen and the list under it
    g_repeats_zzzzzzg++;
    enum : uint32_t { BACK = 0x140, SOURCE = 0x11c, ALL = 0x1cc, PICTURES = 0x138, PICTURES_MANY = 0x13c, TITLE = 0x120, LIST = 0x128, ROWS = 0x14c, ALSO = 0x174, TITLE_SIZE = 0x20, ALSO_SIZE = 0xf4, ITS_KIND = 0x6c, KIND_OF_IT = 0x40 };
    constexpr float SMALL = 16, GAP = 4, BIG_GAP = 10, BAR = 18, UNDER = 3;
    void *const back = child(self, BACK);
    put(back, 0, 0, wide(back), high(back));
    float x = 0, y = SMALL;
    for (int32_t i = 0; i < in<int32_t>(self, PICTURES_MANY); i++) {
        struct Source { void *its; uint32_t also; };
        struct Sources { uint32_t unknown0; int32_t many; Source *its; };
        const Sources &all = *in<const Sources *>(in<void *>(self, SOURCE), ALL);
        const Source *const one = i < all.many ? all.its + i : nullptr;
        const auto picture = [=] { return in<Source *>(self, PICTURES)[i].its; };
        if (of<uint8_t>(0x981700, in<uint8_t *>(one->its, ITS_KIND) + KIND_OF_IT)) {
            if (high(self) < (Exact)y + SMALL) y = SMALL, x = kept((Exact)x + SMALL);
            void *const its = picture();
            put_and_shown(its, x, y, wide(its) + x, high(its) + y);
            y = kept((Exact)y + SMALL);
        } else hidden(picture());
    }
    x = kept((Exact)x + SMALL);
    struct Size { float wide, high; } room;
    const Size &title = *ask<const Size *>(child(self, TITLE), TITLE_SIZE, &room);
    {
        const float low = title.high;
        const Exact left = (Exact)x + GAP;
        put(child(self, TITLE), left, 0, left + title.wide, low);
    }
    if (child(self, ALSO)) {
        Place also_room;
        const float left = kept((Exact)in<float>(child(self, TITLE), X1) + BIG_GAP);
        const float low = ask<const Size *>(child(self, ALSO), ALSO_SIZE, &also_room)->high;
        put(child(self, ALSO), left, 0, ((wide(self) - left) - BAR) + left, low);
    }
    void *const above = child(self, TITLE);
    const Exact top = (Exact)in<float>(above, Y1) + UNDER;
    put(child(self, LIST), x, top, (wide(self) - x) + x, ((high(self) - in<float>(above, Y1)) - UNDER) + top);
    const float right = kept(wide(child(self, LIST)) - BAR);
    float row_top = 0;
    for (Row *row = in<Row *>(self, ROWS); row->next && row; row = row->next) {
        row_top = kept((Exact)row_top - SMALL);
        const uint32_t *const its = (const uint32_t *)row->its;
        void *const window = its[0] < 2 ? (void *)(uintptr_t)its[1 + its[0]] : nullptr;
        put(window, 0, row_top, right, (Exact)row_top + SMALL);
    }
    rows_room(in<uint8_t *>(self, LIST), row_top, right);
}

// ---- 0x4d1c30 ------------------------------------------------------------------------------------------------------------------------------------------------------
template <class IsThere> bool goes_towards(uint8_t *self, const Place *to, float distance, Exact step, IsThere is_there) {   // a step, turned as it goes, or there at once
    enum : uint32_t { OWN_POSE = 0x70 };
    Matrix &pose = in<Matrix>(self, OWN_POSE);
    if (is_there()) {
        pose.bits() = *(const Bits *)to;
        return true;
    }
    const Place from = pose.place(), up = {0, 1, 0};
    const float part = kept(step / distance);
    const Place way = {kept((Exact)to->x - from.x), kept((Exact)to->y - from.y), kept((Exact)to->z - from.z)};
    Turn turn = UNTURNED;
    tell(0xbed6e0, &turn, &up, &way);
    const Exact dx = (Exact)to->x - from.x, dy = (Exact)to->y - from.y;
    const float dz = kept((Exact)to->z - from.z), x = kept(dx * part), y = kept(dy * part);
    const Place place = {kept((Exact)x + from.x), kept((Exact)y + from.y), kept((Exact)dz * part + from.z)};
    pose = placed_at(turn, &place);
    return false;
}
float distance_to(uint8_t *self, const Place *to) {
    const Place &from = in<Place>(self, 0xa0);
    const Exact dx = (Exact)from.x - to->x, dy = (Exact)from.y - to->y, dz = (Exact)from.z - to->z;
    return kept(root((dz * dz + dy * dy) + dx * dx));
}
float quickness(void *holder, uint32_t kind) {
    enum : uint32_t { QUICKNESS = 0x118 };
    const float its = *(const float *)inside(part_of(holder, kind), QUICKNESS);
    return its <= 0 ? 1 : its;
}
bool __thiscall person_shown_goes(uint8_t *self, float time, const Place *to) {
    g_repeats_zzzzzzg++;
    enum : uint32_t { WHO = 0x58 };
    constexpr double NONE = 9.9999999999999995e-07;
    const Exact quick = quickness(&in(self, WHO), PERSON);
    const float distance = distance_to(self, to), step = kept(quick * time);
    return goes_towards(self, to, distance, step, [=] { return distance < step || distance < NONE; });
}

// ---- 0x835050 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall thing_shown_goes(uint8_t *self, float time, const Place *to) {
    g_repeats_zzzzzzg++;
    enum : uint32_t { WHAT = 0x5c, WHAT_KIND = 0x1306c2c };
    const Exact quick = quickness(&in(self, WHAT), WHAT_KIND);
    const float distance = distance_to(self, to);
    const Exact step = quick * time;
    return goes_towards(self, to, distance, step, [=] { return distance < step; });
}

// ---- 0x44d260 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ribbon_drawn(uint8_t *self) {   // through its points, always broadside to who looks
    g_repeats_zzzzzzg++;
    enum : uint32_t { IS_SHOWN = 0x154, POINTS = 0x158, POINTS_MANY = 0x15c, LOOK = 0x164, LOOK_PICTURE = 8, SIZE = 0x20, RIBBONS = 0x1106c60, CAMERA_PLACE = 0x160, WHITE = 0xffffffff };
    constexpr float HALF_WIDE = 0.05f;
    struct Corner { float x, y, z; uint32_t colour; float u, v; };
    if (!self[IS_SHOWN]) return;
    void *const drawer = at<void *>(RIBBONS);
    of(0x445270, drawer);
    Place out = {0, 0, 0};
    Corner one = {}, two = {};
    for (int32_t i = 0; i < in<int32_t>(self, POINTS_MANY); i++) {
        const Corner one_before = one, two_before = two;
        const bool is_odd = i & 1;
        const Place &point = *(const Place *)(in<uint8_t *>(self, POINTS) + i * SIZE);
        const float along = is_odd;
        const Corner right = {kept((Exact)out.x + point.x), kept((Exact)out.y + point.y), kept((Exact)out.z + point.z), WHITE, 0, along};
        const Corner left = {kept((Exact)point.x - out.x), kept((Exact)point.y - out.y), kept((Exact)point.z - out.z), WHITE, 1, along};
        one = is_odd ? right : left;
        two = is_odd ? left : right;
        if (i <= 0) continue;
        const Place way = {kept((Exact)one.x - one_before.x), kept((Exact)one.y - one_before.y), kept((Exact)one.z - one_before.z)};
        const Place &eye = in<Place>(camera_now(), CAMERA_PLACE);
        const Place look = {kept((Exact)eye.x - one.x), kept((Exact)eye.y - one.y), kept((Exact)eye.z - one.z)};
        Exact x = (Exact)look.y * way.z - (Exact)look.z * way.y, y = (Exact)look.z * way.x - (Exact)way.z * look.x;
        const Exact across = (Exact)way.y * look.x - (Exact)look.y * way.x;
        const Exact length = root((across * across + y * y) + x * x);
        float z = 1;
        if (length != 0) {
            const Exact scale = 1.0f / length;
            x *= scale, y *= scale;
            z = kept(across * scale);
        }
        const uint32_t picture = in(in<void *>(self, LOOK), LOOK_PICTURE);
        out = {kept(x * HALF_WIDE), kept(y * HALF_WIDE), kept((Exact)z * HALF_WIDE)};
        tell(0x445d40, drawer, &one, &two_before, &two, &one_before, picture);
    }
    of(0x445750, drawer);
    of(0x445270, drawer);
}

// ---- 0xbf5d00 ------------------------------------------------------------------------------------------------------------------------------------------------------
float __thiscall sound_swells(uint8_t *self, float time) {   // or dies away; how loud it is now
    g_repeats_zzzzzzg++;
    enum : uint32_t { LOUD = 0xa0, LOUDNESSES = 0xa4, PLAYER = 0xa8, TOLD = 0xbc, LEFT_OF_IT = 0xdc, SWELLS_FOR = 0xe0, DIES_FOR = 0xe4, IS_SWELLING = 0xec, FAST = 0x10c };
    float &loud = in<float>(self, LOUD), &told = in<float>(self, TOLD), &left = in<float>(self, LEFT_OF_IT);
    const auto player_told = [self] { of(0xbf5280, in<void *>(self, PLAYER)); };
    const auto all_told = [self](float now) { tell(0xbf5750, self + LOUDNESSES, now); };
    if (self[IS_SWELLING]) {
        const float lasts = in<float>(self, SWELLS_FOR);
        if (loud < 1) {
            if (lasts > 0) {
                const Exact now = (Exact)time / lasts + loud;
                loud = kept(now);
                if (now > 1) loud = 1;
                if (told != loud) {
                    told = loud;
                    player_told();
                }
            } else {
                loud = 1;
                if (in(self, TOLD) != ONE) {
                    told = 1;
                    player_told();
                }
            }
        }
    } else {
        if (!(loud > 0)) return loud;
        const float lasts = in<float>(self, DIES_FOR);
        if (!(lasts > 0)) {
            loud = 0;
            if (told != 0) {
                told = 0;
                player_told();
            }
            return loud;
        }
        const float now = kept(left - (Exact)time / lasts);
        left = now;
        if (now < 0) {
            left = loud = 0;
            all_told(0);
            return loud;
        }
        if (now < loud) {
            loud = now;
            all_told(now);
        }
    }
    tell(0xbf5240, self, kept((Exact)time * in<float>(self, FAST)));
    return loud;
}

// ---- 0x6ba290 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall money_page_shown(uint8_t *self, int32_t which) {   // the last one is a graph, the others are a table
    g_repeats_zzzzzzg++;
    enum : uint32_t { GRAPH = 7, PARK_HAS = 0x68, NO_LOANS = 2, ROWS = 5, COLUMNS = 25, CELLS = 0x14c, ENDS = 0x340, LOANS = 0x108, NO_LOANS_THERE = 0x104, TABLE_HEAD = 0x110, GRAPH_HEAD = 0x114, UNDER_HEAD = 0x118, TABLE = 0x120, NAMES = 0x130 };
    static constexpr uint32_t OF_GRAPH[] = {0x124, 0x128, 0x12c}, ALSO_OF_GRAPH[] = {0xf8, 0xfc};
    const bool is_graph = which == (int32_t)GRAPH;
    const auto seen = [self](uint32_t part, bool is_there) { is_there ? shown(child(self, part)) : hidden(child(self, part)); };
    seen(TABLE, !is_graph);
    for (const uint32_t part : OF_GRAPH) seen(part, is_graph);
    if (is_graph) {
        seen(LOANS, true);
        seen(NO_LOANS_THERE, false);
    } else {
        const bool has_none = the_park()[PARK_HAS] & NO_LOANS;
        seen(LOANS, !has_none);
        seen(NO_LOANS_THERE, has_none);
    }
    seen(NAMES, is_graph);
    seen(TABLE_HEAD, !is_graph);
    seen(GRAPH_HEAD, is_graph);
    {
        void *const under = child(self, UNDER_HEAD);
        const float top = in<float>(child(self, TABLE_HEAD), Y0);
        const Exact left = (Exact)in<float>(child(self, is_graph ? GRAPH_HEAD : TABLE_HEAD), X1) + 5.0f;
        put(under, left, top, wide(under) + left, high(under) + top);
    }
    for (const uint32_t part : ALSO_OF_GRAPH) seen(part, is_graph);
    for (uint32_t row = 0; row < ROWS; row++) {
        for (uint32_t column = 0; column < COLUMNS; column++) {
            const uint32_t cell = CELLS + (row * COLUMNS + column) * 4;
            if (child(self, cell)) seen(cell, !is_graph);
        }
        seen(ENDS + row * 4, !is_graph);
    }
}

// ---- 0x8ae570 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall averages_go_on(uint8_t *self, void *now) {   // each a ten thousandth of what is now and all the rest what was
    g_repeats_zzzzzzg++;
    enum : uint32_t { NO_LEFT = 0x28, NO_RIGHT = 0x30, FIRST_THERE = 0x20, SECOND_THERE = 0x24, ALL = 0xb0, ALL_MANY = 0xb4, ALL_NOW = 0x58, TIMES = 0x70 };
    constexpr float PART = 0.0001f, REST = 0.9999f;
    static constexpr struct { uint32_t to, from; } ALWAYS[] = {{0x74, 0x1c}, {0x78, 0x20}, {0x7c, 0x24}, {0x80, 0x28}, {0x88, 0x30}, {0x84, 0x2c}}, FIRST[] = {{0x8c, 0x34}, {0x90, 0x38}}, SECOND[] = {{0x94, 0x3c}, {0x98, 0x40}, {0x9c, 0x44}};
    const auto passes = [](float &average, Exact by) { average = kept(by * PART + (Exact)average * REST); };
    const auto value = [&](uint32_t to, uint32_t from) { passes(in<float>(self, to), in<float>(now, from)); };
    const auto counted = [&](uint32_t to) { in<float>(self, to) = kept((Exact)in<float>(self, to) * REST + PART); };
    const auto with_square = [&](uint32_t to, uint32_t from) {
        value(to, from);
        const Exact its = in<float>(now, from);
        passes(in<float>(self, to + 4), its * its);
    };
    for (const auto &one : ALWAYS) value(one.to, one.from);
    counted(0xa0);
    if ((Exact)in<float>(now, NO_RIGHT) + in<float>(now, NO_LEFT) == 0) {
        counted(0xac);
        with_square(0x58, 0);
        with_square(0x68, 0x10);
    }
    if (in<float>(now, FIRST_THERE) > 0) {
        for (const auto &one : FIRST) value(one.to, one.from);
        for (int32_t i = 0; i < in<int32_t>(self, ALL_MANY); i++) passes(in<float *>(self, ALL)[i], in<const float *>(now, ALL_NOW)[i]);
        counted(0xa4);
    }
    if (in<float>(now, SECOND_THERE) > 0) {
        for (const auto &one : SECOND) value(one.to, one.from);
        with_square(0x60, 8);
        counted(0xa8);
    }
    in(self, TIMES)++;
}

// ---- 0x5ed900 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall train_starts_where(uint8_t *self) {   // how far along the line the piece's nearer end is, and whether that is the shorter way round
    g_repeats_zzzzzzg++;
    enum : uint32_t { ITS_PIECE = 0x100, GOAL_ALONG = 0x124, START_ALONG = 0x130, STEP = 0x134, IS_BACKWARDS = 0x190, SPEEDS = 0xb8, IS_READY = 3, POINT_SIZE = 0x24, LAST = ~1u };
    const auto line = [self] { return of<void *>(0x5ec260, self); };
    const auto points = [&] { return tell<uint32_t *>(0x5f2460, line(), 1u, 0u); };
    const auto in_world = [self](const Place &v) {
        Matrix room;
        const Matrix &pose = *tell<const Matrix *>(0x5c0720, other<PIECE>(self, ITS_PIECE), &room);
        const auto part = [&](uint32_t i) { return kept((((Exact)v.z * pose[8 + i] + (Exact)v.y * pose[4 + i]) + (Exact)v.x * pose[i]) + pose[12 + i]); };
        return Place{part(0), part(1), part(2)};
    };
    Place first = *in<const Place *>(points(), 4);
    const uint32_t *const all = points();
    Place last = *(const Place *)(uintptr_t)(all[1] + (all[0] - 1) * POINT_SIZE);
    first = in_world(first);
    last = in_world(last);
    float first_off, last_off;
    float &start = in<float>(self, START_ALONG);
    start = kept(tell<Exact>(0x5f2560, line(), &first, &first_off));
    const Exact end = tell<Exact>(0x5f2560, line(), &last, &last_off);
    if (last_off < first_off) start = kept(end);
    const Exact half = tell<Exact>(0x5f1a80, line(), (uint32_t)LAST) * 0.5f;
    const float from = start, to = in<float>(self, GOAL_ALONG);
    const bool is_backwards = from < to ? (Exact)to - from < half : (Exact)from - to > half;
    self[IS_BACKWARDS] = is_backwards;
    if (void *const its = of<void *>(0x4d1840, self)) in(its, SPEEDS) = in(its, SPEEDS + 4) = 0;
    in(self, STEP) = IS_READY;
}

// ---- 0x5a97b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall seat_of_train(uint8_t *self, int32_t which, Matrix *to) {   // a car's own place moved to its seat; past the last car as others do it
    g_repeats_zzzzzzg++;
    enum : uint32_t { ITS_RIDE = 0x30c, LOOKS = 0x40, SHAPE = 0x94, SEAT_PLACE = 0xb0, CAR_OF = 8 };
    if (which >= of<int32_t>(0x59c8a0, other<RIDE>(self, ITS_RIDE))) {
        tell(0x4bf580, self, which, to);
        return;
    }
    uint8_t *const car = in<uint8_t *>(tell<void *>(0x59c8d0, other<RIDE>(self, ITS_RIDE), which), CAR_OF);
    const Place seat = in<Place>(ask<void *>(car + LOOKS, SHAPE), SEAT_PLACE);
    Matrix room, its;
    const Matrix &pose = *tell<const Matrix *>(0x5c0720, car, &room);
    for (uint32_t r = 0; r < 4; r++) {   // (the game adds in this order)
        const float *const row = &pose[r * 4];
        const Exact x0 = (Exact)row[0] * 0.0f, y0 = (Exact)row[1] * 0.0f, z0 = (Exact)row[2] * 0.0f;
        const auto put_in = [&](uint32_t i, Exact v) { its[r * 4 + i] = kept(v); };
        put_in(0, (((Exact)seat.x * row[3] + z0) + y0) + row[0]);
        if (r == 0) {
            put_in(1, (((Exact)seat.y * row[3] + x0) + z0) + row[1]);
            put_in(2, (((Exact)seat.z * row[3] + x0) + y0) + row[2]);
            put_in(3, ((x0 + z0) + y0) + row[3]);
        } else {
            put_in(1, (((Exact)seat.y * row[3] + row[1]) + x0) + z0);
            put_in(2, (((Exact)seat.z * row[3] + row[2]) + x0) + y0);
            put_in(3, ((x0 + row[3]) + z0) + y0);
        }
    }
    *to = its;
}

// ---- 0x99c800 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall steps_to_times(uint8_t *self, void *ride) {   // what each of five thousand steps is at a ride's speed, or at one for none
    g_repeats_zzzzzzg++;
    enum : uint32_t { SHOWN_BY = 0x104, SHOWN_RIDE = 0x114, RIDE_LINE = 0x10, GRAPH = 0x134, POINTS = 0xd4, LONG = 0xe0, MANY = 5000 };
    constexpr float A_STEP = 0.0002f;
    struct Point { float x; uint32_t y; };
    Exact all = 3600;
    if (!ride)
        if (void *const shown_by = in<void *>(self, SHOWN_BY)) ride = in<void *>(shown_by, SHOWN_RIDE);
    const auto graph = [self] { return in<void *>(self, GRAPH); };
    if (ride) {
        all = of<Exact>(0x4756a0, in<void *>(ride, RIDE_LINE));
        in<float>(graph(), LONG) = kept(all);
    }
    for (int32_t i = 0; i < (int32_t)MANY; i++) in<Point *>(graph(), POINTS)[i] = {kept((Exact)i * all * A_STEP), 0};
}

// ---- 0x552dd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall goal_is_far(uint8_t *self) {   // more than ten away
    g_repeats_zzzzzzg++;
    enum : uint32_t { HERE = 0xa0, GOAL = 0xb4, ITS_WAY = 0xbc, WHICH = 0xf0, WAY_POSE = 0x94, EXIT_POSE = 0x98, ITS_ATTRACTION = 0x94, ATTRACTION_PLACE = 0x120 };
    enum Goal : uint32_t { TO_ENTRANCE = 1, TO_FIRST = 2, TO_SECOND = 3, TO_FIRST_TOO = 4, TO_EXIT = 5 };
    constexpr float FAR_SQUARE = 100;
    const Place here = in<Place>(self, HERE);
    Place to = here;
    const auto ride = [self] { return of<void *>(0x552780, self); };
    const auto building = [&](uint32_t finder) {
        if (void *const its = tell<void *>(finder, ride(), in(self, WHICH)); its) to = in<Place>(other<ATTRACTION>(tell<void *>(finder, ride(), in(self, WHICH)), ITS_ATTRACTION), ATTRACTION_PLACE);
    };
    Matrix pose;
    switch (in(self, GOAL)) {
        case TO_ENTRANCE:
            ask(ride(), WAY_POSE, &pose, in(self, ITS_WAY));
            to = pose.place();
            break;
        case TO_EXIT:
            ask(ride(), EXIT_POSE, in(self, WHICH), &pose);
            to = pose.place();
            break;
        case TO_FIRST: case TO_FIRST_TOO: building(0x5316a0); break;
        case TO_SECOND: building(0x531730); break;
    }
    const float dx = kept((Exact)to.x - here.x);
    const Exact dy = (Exact)to.y - here.y, dz = (Exact)to.z - here.z;
    return (dz * dz + dy * dy) + (Exact)dx * dx > FAR_SQUARE;
}

// ---- 0x980160 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall choices_laid_out(uint8_t *self) {   // each a tick, a name and its value, from the last to the first; the button, a line and the total below
    g_repeats_zzzzzzg++;
    enum : uint32_t { CHOICES = 0xd4, CHOICES_MANY = 0xd8, LINE_BELOW = 0xdc, TOTAL = 0xe0, BACK = 0xe4, ALSO = 0xe8, SIZE_OF_IT = 0x20 };
    constexpr float EDGE_OF_IT = 2, GAP = 4, ROW = 16, VALUE = 80, ALSO_WIDE = 90;
    struct Choice { void *all, *tick, *name, *value; };
    float y = EDGE_OF_IT;
    for (int32_t i = in<int32_t>(self, CHOICES_MANY) - 1; i >= 0; i--) {
        const auto choice = [=]() -> const Choice & { return in<Choice *>(self, CHOICES)[i]; };
        if (!choice().all) continue;
        const float top = y;
        y = kept((Exact)top + ROW);
        put(choice().all, EDGE_OF_IT, top, (wide(self) - GAP) + EDGE_OF_IT, y);
        put(choice().tick, 0, 0, ROW, ROW);
        const Exact left = (wide(choice().all) - VALUE) - 1.0f;
        put(choice().value, left, 1, left + VALUE, 15);
        const float after = in<float>(choice().tick, X1);
        put(choice().name, after, 0, ((Exact)in<float>(choice().value, X0) - after) + after, ROW);
    }
    put(child(self, BACK), 0, 0, wide(self), (Exact)y + EDGE_OF_IT);
    y = kept((Exact)y + GAP);
    put(child(self, LINE_BELOW), 0, y, wide(self), (Exact)y + ROW);
    y = kept((Exact)y + 20.0f);
    struct { float wide, high; } room;
    const float total = *ask<const float *>(child(self, TOTAL), SIZE_OF_IT, &room);
    const float bottom = kept((Exact)y + ROW);
    put(child(self, TOTAL), 0, y, total, bottom);
    const Exact left = (Exact)in<float>(child(self, TOTAL), X1) + 10.0f;
    put(child(self, ALSO), left, y, left + ALSO_WIDE, bottom);
}

// ---- 0xb88e20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void lines_between(const Place &from, const void *to, uint32_t colour) { tell(0x481620, called<void *>(0x481560), &from, to, colour, colour); }
void __thiscall herd_places_shown(uint8_t *self, uint8_t *leader) {   // a line from where each is to be, so many in a row, to where it is
    g_repeats_zzzzzzg++;
    enum : uint32_t { ROW_BONES = 0x40, ANIMALS = 0x48, ANIMALS_MANY = 0x4c, ALL_WIDE = 0x50, IN_A_ROW = 0x54, SIZE = 0x1c, SHAPE = 8, POSE_OF_BONE = 8, WHITE = ~0u };
    const int32_t many = in<int32_t>(self, ANIMALS_MANY);
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const animal = other<ANIMAL>(in<uint8_t *>(self, ANIMALS), i * SIZE);
        if (!animal) continue;
        const Bits there = of<const Matrix *>(0xb448b0, animal)->bits();
        const auto in_a_row = [self]() -> Exact { return in<int32_t>(self, IN_A_ROW); };
        const int32_t row = whole(kept(below(kept(1.0f / in_a_row() * i))));
        const int32_t column = i - in<int32_t>(self, IN_A_ROW) * row;
        Matrix pose;
        ask(leader + SHAPE, POSE_OF_BONE, &pose, in<uint32_t *>(self, ROW_BONES)[row]);
        const Place start = pose.place();
        const Turn turn = turn_in(pose);
        const float all_wide = in<float>(self, ALL_WIDE);
        const Exact each = all_wide / in_a_row();
        const Exact off = (each * column + each * 0.5f) - (Exact)all_wide * 0.5f;
        const Place &side = turn.row(0);
        const float x = kept(off * side.x), y = kept(off * side.y);
        const Place place = {kept((Exact)x + start.x), kept((Exact)y + start.y), kept(off * side.z + start.z)};
        lines_between(place, &there, WHITE);
    }
}

// ---- 0x582390 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall bending_goes_on(uint8_t *self, float time) {   // and the bone asked for is shown by a line through it
    g_repeats_zzzzzzg++;
    enum : uint32_t { BONES = 0, DRAWN = 8, LINE_OF_IT = 0xc, SHOWN = 0x10, BONES_MANY = 4, BONE_SIZE = 0xc, SHAPE = 8, POSE_OF_BONE = 8, BLUE = 0xffffff00 };
    constexpr float LONG = 4;
    struct Points {   // of a piece's line, and whether there are any
        uint8_t is_there, unknown1[3];
        void *its;
        uint32_t unknown8[2];
        Points() { of(0x581220, this); }
        Points(const Points &) = delete;
        ~Points() { if (its) freed(its); }
    };
    tell(0x868000, in<void *>(self, DRAWN), time);
    Points points;
    tell(0x5bf340, in<void *>(self, LINE_OF_IT), &points);
    tell(0x581670, self, &points);
    const int32_t which = in<int32_t>(self, SHOWN);
    if (which < 0 || which >= (int32_t)BONES_MANY) return;
    const auto bone = [=] { return in<uint8_t *>(self, BONES) + which * BONE_SIZE; };
    Matrix pose;
    ask(in<uint8_t *>(self, DRAWN) + SHAPE, POSE_OF_BONE, &pose, in(bone(), 0));
    const Place its = pose.place();
    const Turn turn = turn_in(pose);
    Place way;
    tell(0x581530, bone(), &way, &turn);
    const Exact dz = (Exact)way.z * LONG, dy = (Exact)way.y * LONG;
    const float dx = kept((Exact)way.x * LONG), y = kept(dy), z = kept(dz);
    const Place to = {kept((Exact)dx + its.x), kept((Exact)its.y + y), kept((Exact)its.z + z)};
    const Place from = {kept((Exact)its.x - dx), kept((Exact)its.y - y), kept((Exact)its.z - z)};
    lines_between(from, &to, BLUE);
    in(self, SHOWN) = ~0u;
}

// ---- 0xb17300 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall crossing_begins(uint8_t *self, void *animal) {   // to where another one is when there is a way there, else to the middle of the last square of the way
    g_repeats_zzzzzzg++;
    enum : uint32_t { SEARCH = 0x13d0038, KIND = 0x18, SPEED_OF_IT = 0x1c, LOOKS = 0xe4, QUICK = 0x10, TO_ANIMAL = 0xb4, PATH = 0xb0, GOAL = 0xa0, MOST = 30 };
    enum : uint32_t { STEPS = 4, STEPS_MANY = 0xc, STEP_SIZE = 0x70, STEP_X = 0xc, STEP_Z = 0x10 };
    constexpr float PART = 0.333330005f, QUICKEST = 1.5f;
    bool is_there = true;
    uint8_t *const grid = grid_known();
    void *const search = at(SEARCH) ? at<void *>(SEARCH) : called<void *>(0xb79110);
    Place to;
    ask(search, KIND, tell(0xb354d0, animal, &to));
    {
        const float quick = kept((Exact)in<float>(in<void *>(of<void *>(0xb44910, animal), LOOKS), QUICK) * PART);
        const float least = quick < 0 ? 0 : quick;
        ask(search, SPEED_OF_IT, QUICKEST > least ? least : QUICKEST);
    }
    if (other<ANIMAL>(self, TO_ANIMAL)) {
        const Place &there = of<const Matrix *>(0xb448b0, other<ANIMAL>(self, TO_ANIMAL))->place();
        to.x = there.x, to.z = there.z;
    } else is_there = false;
    uint8_t x, z;
    tell(0x8bcc90, grid, to.x, to.z, &x, &z);
    if (!(ask<uint8_t>(search, 0, (uint32_t)x, (uint32_t)z, (uint32_t)MOST, in(self, PATH), 1u) && is_there)) {
        void *const path = in<void *>(self, PATH);
        const uint8_t *const last = in<uint8_t *>(path, STEPS) + (in<int32_t>(path, STEPS_MANY) - 1) * STEP_SIZE;
        const uint32_t its_x = last[STEP_X], its_z = last[STEP_Z];
        struct { float x, y, z; uint32_t none; } corners[4];
        for (uint32_t i = 0; i < 4; i++) {
            corners[i].none = NO_NUMBER;
            tell(0x8c0100, grid, &corners[i], its_x, its_z, i);
        }
        const float near_x = kept(((Exact)corners[1].x + corners[0].x) * 0.5f), far_x = kept(((Exact)corners[2].x + corners[3].x) * 0.5f);
        const Exact near_z = (Exact)kept((Exact)corners[1].z + corners[0].z) * 0.5f;
        const float far_z = kept((Exact)kept((Exact)corners[2].z + corners[3].z) * 0.5f);
        Place &goal = in<Place>(self, GOAL);
        const float across = kept((Exact)far_x + near_x);
        goal.z = kept((far_z + near_z) * 0.5f);
        goal.x = kept((Exact)across * 0.5f);
        goal.y = 0;
    }
    tell(0xb7e710, self, animal);
}

// ---- 0x487750 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall held_things_put(uint8_t *self) {   // each by its pivot where the pivot of what holds it is
    g_repeats_zzzzzzg++;
    enum : uint32_t { HELD = 0x1f4, HOLDS = 0x20c, ALSO = 0x224, KIND_OF_IT = 0x18, IS_BONES = 3, POSE_OF_IT = 0x1b0, HELD_MODEL = 0x204, HOLDS_MODEL = 0x21c, HELD_BY_PIVOT = 0x220, HOLDS_BY_PIVOT = 0x238, PIVOT = 0xf2e2c4, NOT_MOVED = 0x10f2fa0, MODELS = 0x10ffa14 };
    const auto has_bones = [self](uint32_t which) {
        void *const its = in<void *>(self, which);
        return its && **in<const uint32_t *const *>(its, KIND_OF_IT) == IS_BONES;
    };
    if (!has_bones(HELD) || !has_bones(HOLDS)) return;
    const auto put_as = [self](uint32_t model, const Matrix &pose) { tell(0xcc6200, tell<void *>(0x40c380, at<void *>(MODELS), in(self, model)), &pose); };
    const auto pivot_of = [self](uint32_t which, Matrix &room) { return tell<const Matrix *>(0x486da0, self + which, &room, words(PIVOT)); };
    Place pivot;
    {
        Matrix room;
        pivot = pivot_of(HOLDS, room)->place();
    }
    if (has_bones(ALSO)) {
        Matrix its;
        pivot_of(ALSO, its);
        Matrix pose = at<Matrix>(NOT_MOVED);
        if (self[HOLDS_BY_PIVOT]) {
            const Place &from = its.place();
            const Place off = {kept((Exact)from.x - pivot.x), kept((Exact)from.y - pivot.y), kept((Exact)from.z - pivot.z)};
            pose.bits() = (const Bits &)off;
        } else pose.bits() = its.bits();
        const auto moved = [&](uint32_t i, bool y_before_x) {
            const Exact x = (Exact)pivot.x * pose[i], y = (Exact)pivot.y * pose[4 + i], z = (Exact)pivot.z * pose[8 + i];
            return kept((y_before_x ? (y + z) + x : (y + x) + z) + pose[12 + i]);
        };
        pivot = {moved(0, true), moved(1, false), moved(2, false)};
        put_as(HOLDS_MODEL, pose);
    }
    Matrix its;
    pivot_of(HELD, its);
    alignas(16) Matrix pose = in<Matrix>(self, POSE_OF_IT);
    const float *const from = &its[12];
    const auto turned = [&](uint32_t i) { return ((Exact)from[3] * pose[12 + i] + (Exact)from[2] * pose[8 + i]); };
    const float x = kept((((Exact)from[0] * pose[0] + (Exact)from[3] * pose[12]) + (Exact)from[2] * pose[8]) + (Exact)from[1] * pose[4]);
    const float y = kept((turned(1) + (Exact)from[1] * pose[5]) + (Exact)from[0] * pose[1]);
    const Exact z = (turned(2) + (Exact)from[1] * pose[6]) + (Exact)from[0] * pose[2];
    Place to = pivot;
    if (self[HELD_BY_PIVOT]) to = {kept((Exact)pivot.x - x), kept((Exact)pivot.y - y), kept(pivot.z - z)};
    memcpy(&pose.all[12], &to, sizeof to);
    put_as(HELD_MODEL, pose);
}

// ---- 0x567390 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pushed { uint32_t unknown0; int32_t many, others; float by, heavy, grip; };
void __thiscall train_speeds_up(uint8_t *self, const void *step, Pushed *all) {   // by all that pushes it, less what holds it back; not backwards where it may not go
    g_repeats_zzzzzzg++;
    enum : uint32_t { KIND = 0x60, SPEED = 0x70, GAINS = 0x74, TRAIN_AT = 0x44, HOLDS = 0xc8, DRAGS = 0xcc, ONE_WAY = 0xf4, WAY = 0x274, IS_LET_BACK = 0x278, AIR = 0x29c, HOW_THICK = 0x34 };
    enum : uint32_t { STEP_WAY = 0x10, HAS_SPEED = 0x28, STEP_SPEED = 0x2c, TRAIN_SPEED = 0x3a4, TRAIN_GRIP = 0x6c0, RULE = 0x14, STANDS = 0x16 };
    enum Rule : uint32_t { GOES_ONE_WAY = 5, IS_PUSHED = 8 };
    constexpr double NEXT_TO_NONE = 0.001;
    static constexpr uint8_t MOVES[] = {0xd, 0x16, 0xf, 0x34, 0xa, 0x37, 0x22, 0x24, 0x3b, 0x3d, 0x2c, 0x28, 0x2d, 0x13, 0x1e, 0x45, 0x46, 0x2e, 0x2f, 0x30, 0x31, 0x44};
    float &speed = in<float>(self, SPEED), &gains = in<float>(self, GAINS);
    const auto train = [self] { return other<TRAIN>(self, TRAIN_AT); };
    const uint32_t kind = in(self, KIND);
    const bool moves = [kind] {
        for (const uint8_t one : MOVES)
            if (kind == one) return true;
        return false;
    }();
    const auto speeds_up = [&] {
        if (in<uint8_t>((void *)step, HAS_SPEED)) {
            in(self, SPEED) = in((void *)step, STEP_SPEED);
            gains = 0;
            return;
        }
        Exact grip;
        if (called<uint8_t *>(0x40e660)[RULE]) grip = 0;
        else if (called<uint8_t *>(0x40e590)[RULE]) grip = 0.300000012f;
        else grip = in<float>(train(), TRAIN_GRIP);
        if (__builtin_fabsl((Exact)speed) < NEXT_TO_NONE && !all->many && (Exact)in<float>(self, HOLDS) * all->grip * grip > __builtin_fabsl((Exact)all->by)) {
            gains = speed = 0;
            return;
        }
        const float drag = kept((Exact)in<float>(self, DRAGS) * all->grip * grip);
        if (!all->many) {
            if (speed < 0) all->by = kept((Exact)drag + all->by);
            else if (speed > 0) all->by = kept((Exact)all->by - drag);
        }
        const Exact air = (Exact)in<float>(in<void *>(self, AIR), HOW_THICK) * speed * speed;
        all->by = !(speed >= 0) ? kept(air + all->by) : kept(all->by - air);
        if (all->heavy > 0) gains = kept((Exact)all->by / all->heavy);
        else gains = 0;
        speed = kept((Exact)in<float>((void *)step, 0) * gains + speed);
        if (!(in<float>(train(), TRAIN_SPEED) > 0)) return;
        const uint32_t way = in((void *)step, STEP_WAY);
        const bool goes_back = (way == GOES_ONE_WAY && in(self, WAY) == 1) || (way == IS_PUSHED && self[IS_LET_BACK]);
        if (goes_back ? speed > 0 : speed < 0) speed = 0;
    };
    if (moves) speeds_up();
    else speed = gains = 0;
    const uint32_t one_way = in(self, ONE_WAY);
    if (one_way != 1 && one_way != 2) return;
    if (in(self, KIND) != STANDS && (one_way == 1 ? speed < 0 : speed > 0)) {
        if (in<float>(train(), TRAIN_SPEED) < 0) in(self, ONE_WAY) = 0;
        return;
    }
    gains = speed = 0;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4c5620[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZG::BodyCarried", 0x4c5620, first_0x4c5620, (&body_carried), &g_repeats_zzzzzzg);
static const uint8_t first_0x9de250[] = {0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x88, 0x00, 0x00, 0x00, 0x57};
REWRITE("RepeatsZZZZZZG::TabsLaidOut", 0x9de250, first_0x9de250, (&tabs_laid_out), &g_repeats_zzzzzzg);
static const uint8_t first_0xb56510[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xbc, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZG::HitByLine", 0xb56510, first_0xb56510, (&hit_by_line), &g_repeats_zzzzzzg);
static const uint8_t first_0xa6c0e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3c, 0x35, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZZZG::MarkerSwitched", 0xa6c0e0, first_0xa6c0e0, (&marker_switched), &g_repeats_zzzzzzg);
static const uint8_t first_0x5c1a40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZG::SeatsAreAcross", 0x5c1a40, first_0x5c1a40, (&seats_are_across), &g_repeats_zzzzzzg);
static const uint8_t first_0xa55e40[] = {0x83, 0xec, 0x18, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xc4, 0x01, 0x00, 0x00, 0xd9};
REWRITE("RepeatsZZZZZZG::TableLaidOut", 0xa55e40, first_0xa55e40, (&table_laid_out), &g_repeats_zzzzzzg);
static const uint8_t first_0x4c84e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x38, 0x56, 0x8b, 0xf1, 0x8a, 0x46};
REWRITE("RepeatsZZZZZZG::BodyMovesOn", 0x4c84e0, first_0x4c84e0, (&body_moves_on), &g_repeats_zzzzzzg);
static const uint8_t first_0xa367e0[] = {0x83, 0xec, 0x30, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x40, 0x01, 0x00, 0x00, 0xd9, 0x81};
REWRITE("RepeatsZZZZZZG::ChooserLaidOut", 0xa367e0, first_0xa367e0, (&chooser_laid_out), &g_repeats_zzzzzzg);
static const uint8_t first_0x4d1c30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x68, 0x56, 0x8b, 0xf1, 0x8b, 0x46};
REWRITE("RepeatsZZZZZZG::PersonShownGoes", 0x4d1c30, first_0x4d1c30, (&person_shown_goes), &g_repeats_zzzzzzg);
static const uint8_t first_0x835050[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x68, 0x56, 0x8b, 0xf1, 0x8b, 0x46};
REWRITE("RepeatsZZZZZZG::ThingShownGoes", 0x835050, first_0x835050, (&thing_shown_goes), &g_repeats_zzzzzzg);
static const uint8_t first_0x44d260[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZG::RibbonDrawn", 0x44d260, first_0x44d260, (&ribbon_drawn), &g_repeats_zzzzzzg);
static const uint8_t first_0xbf5d00[] = {0x51, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xec, 0x00, 0x00, 0x00, 0xd9, 0x86, 0xa0, 0x00};
REWRITE("RepeatsZZZZZZG::SoundSwells", 0xbf5d00, first_0xbf5d00, (&sound_swells), &g_repeats_zzzzzzg);
static const uint8_t first_0x6ba290[] = {0x8b, 0x44, 0x24, 0x04, 0x83, 0xec, 0x10, 0x83, 0xf8, 0x07, 0x53, 0x55, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZG::MoneyPageShown", 0x6ba290, first_0x6ba290, (&money_page_shown), &g_repeats_zzzzzzg);
static const uint8_t first_0x8ae570[] = {0x8b, 0x54, 0x24, 0x04, 0xd9, 0x42, 0x1c, 0xd8, 0x0d, 0x4c, 0x7f, 0xf2, 0x00, 0xd9};
REWRITE("RepeatsZZZZZZG::AveragesGoOn", 0x8ae570, first_0x8ae570, (&averages_go_on), &g_repeats_zzzzzzg);
static const uint8_t first_0x5ed900[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x88, 0x00, 0x00, 0x00, 0x56, 0x57};
REWRITE("RepeatsZZZZZZG::TrainStartsWhere", 0x5ed900, first_0x5ed900, (&train_starts_where), &g_repeats_zzzzzzg);
static const uint8_t first_0x5a97b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZG::SeatOfTrain", 0x5a97b0, first_0x5a97b0, (&seat_of_train), &g_repeats_zzzzzzg);
static const uint8_t first_0x99c800[] = {0x8b, 0x44, 0x24, 0x04, 0xd9, 0x05, 0x8c, 0x9a, 0xf2, 0x00, 0x83, 0xec, 0x0c, 0x85};
REWRITE("RepeatsZZZZZZG::StepsToTimes", 0x99c800, first_0x99c800, (&steps_to_times), &g_repeats_zzzzzzg);
static const uint8_t first_0x552dd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZG::GoalIsFar", 0x552dd0, first_0x552dd0, (&goal_is_far), &g_repeats_zzzzzzg);
static const uint8_t first_0x980160[] = {0x83, 0xec, 0x48, 0xd9, 0x05, 0x5c, 0x70, 0xf2, 0x00, 0x56, 0x8b, 0xf1, 0xd9, 0x54};
REWRITE("RepeatsZZZZZZG::ChoicesLaidOut", 0x980160, first_0x980160, (&choices_laid_out), &g_repeats_zzzzzzg);
static const uint8_t first_0xb88e20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZG::HerdPlacesShown", 0xb88e20, first_0xb88e20, (&herd_places_shown), &g_repeats_zzzzzzg);
static const uint8_t first_0x582390[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x2b, 0x0a, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZG::BendingGoesOn", 0x582390, first_0x582390, (&bending_goes_on), &g_repeats_zzzzzzg);
static const uint8_t first_0xb17300[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x56, 0x57, 0x8b, 0xf1};
REWRITE("RepeatsZZZZZZG::CrossingBegins", 0xb17300, first_0xb17300, (&crossing_begins), &g_repeats_zzzzzzg);
static const uint8_t first_0x487750[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe8, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZZZG::HeldThingsPut", 0x487750, first_0x487750, (&held_things_put), &g_repeats_zzzzzzg);
static const uint8_t first_0x567390[] = {0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x60, 0x83, 0xf8, 0x0d, 0x57, 0x74, 0x76, 0x83};
REWRITE("RepeatsZZZZZZG::TrainSpeedsUp", 0x567390, first_0x567390, (&train_speeds_up), &g_repeats_zzzzzzg);
