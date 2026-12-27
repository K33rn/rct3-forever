// Pictures that move on a mesh, how clear a picture is from afar, walking to a place, where on its square a thing stands, what is pointed at, a colour by its hue, a point on somebody's way, somebody who looks for a place, the colours of the sky that go over into others
// (tested by tools/equiv/tests/repeats_zzzzzzl.inc).
#include "ways_there.h"

namespace {

volatile long g_repeats_zzzzzzl;

template <class R, class... A> R by_two(uintptr_t fn, uintptr_t first, uint32_t second, A... a) { return ((R(__fastcall *)(uintptr_t, uint32_t, A...))fn)(first, second, a...); }
Exact least_of(float a, float b) { return b > a ? a : b; }   // (b when either is no number)
uint32_t whole_part(Exact v) {   // as the FPU rounds; of a large one what is left in a word
    int64_t its;
    __asm__ volatile("fistpll %0" : "=m"(its) : "t"(v) : "st");
    return (uint32_t)its;
}
Exact left_over(float v, float by) {   // (by the game's own division)
    Exact its = v;
    uint32_t function = 0xddd39a;
    __asm__ volatile("flds %2\n\tcalll *%1" : "+t"(its), "+a"(function) : "m"(by) : "ecx", "edx", "memory", "cc", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return its;
}

// ---- 0x464060 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall moving_pictures_put(uint8_t *self, uint32_t) {   // for each mesh the part of its picture that is shown now
    g_repeats_zzzzzzl++;
    enum : uint32_t { ALL = 8, MANY = 0xc, EACH = 0x1c, SHOWN = 0x1106e4c, ITS_POSE = 0x50, PICTURES = 0x1106e38, LIBRARY_ALL = 0x14, LIBRARY_MANY = 0x18, NO_PICTURE = 0x1c };
    enum : uint32_t { TIME = 0x48, PARTS = 0x54, PARTS_MANY = 0x58, IS_STILL = 0x5c, WIDE_OF = 0x34, HIGH_OF = 0x38, ACROSS = 0, DOWN = 5, FROM_X = 8, FROM_Y = 9 };
    struct Part { int32_t x, y, wide, high; float seconds; };
    constexpr float SLOWER = 0.666666687f, HALF = 0.5f, NO_TIME = 9.99999975e-05f;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        if (!reference(in<void *>(self, ALL), i * EACH).its<SHOWN>()) continue;
        Matrix &pose = in<Matrix>(reference(in<void *>(self, ALL), i * EACH).its<SHOWN>(), ITS_POSE);
        void *const library = at<void *>(PICTURES);
        uint8_t *const picture = i < in<int32_t>(library, LIBRARY_MANY) ? in<uint8_t **>(library, LIBRARY_ALL)[i] : in<uint8_t *>(library, NO_PICTURE);
        if (!picture) continue;
        const int32_t many = in<int32_t>(picture, PARTS_MANY);
        const float time = in<float>(picture, TIME);
        if (!many && !picture[IS_STILL]) {   // (it moves up slower and slower)
            const float slow = kept((Exact)time * SLOWER);
            const float so_far = kept(least_of(slow < 0 ? 0.0f : slow, 1));
            const Exact left = 1.0f - (Exact)so_far;
            pose = UNMOVED;
            pose[FROM_Y] = kept(left * left * HALF);
            continue;
        }
        const Part *const parts = in<const Part *>(picture, PARTS);
        Exact all = 0;
        for (int32_t k = 0; k < many; k++) all += parts[k].seconds;
        if (all < NO_TIME) {
            pose = UNMOVED;
            continue;
        }
        const float now = kept(left_over(time, kept(all)));
        Exact until = 0;
        for (int32_t k = 0; k < many; k++) {
            until += parts[k].seconds;
            if (!(until > now)) continue;
            void *const image = of<void *>(0x463640, picture);
            const auto part_of = [image](float its, uint32_t whole_of) {
                const int32_t size = ask<int32_t>(image, whole_of);
                return kept(its / (size < 0 ? (Exact)size + 4294967296.0f : (Exact)size));   // (it has no sign)
            };
            const Part *const its = &in<const Part *>(picture, PARTS)[k];
            const float across = part_of((float)its->wide, WIDE_OF), down = part_of(kept((Exact)its->high * 2), HIGH_OF), x = part_of((float)its->x, WIDE_OF), y = part_of((float)its->y, HIGH_OF);
            pose = UNMOVED;
            pose[ACROSS] = across, pose[DOWN] = down, pose[FROM_X] = x, pose[FROM_Y] = y;
            break;
        }
    }
}

// ---- 0x9c6b90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall clear_by_distance(uint8_t *self) {   // in sixteen steps; what it shows is told only when that changes
    g_repeats_zzzzzzl++;
    enum : uint32_t { MANY = 0x9c, IS_HIDDEN = 0xa0, CLEAR = 0xa4, ALL = 0xcc, ALL_MANY = 0xd0, LEAST = 0xe0, MOST = 0xf0, IS_FAR = 0x114 };
    constexpr float HALF = 0.5f, NEAR_BY = 50, EACH_FAR = 0.00222222228f, STEPS = 15.9899998f, STEP = 0.0625f, NEXT_TO_NONE = 0.00100000005f;
    float clear = 1;
    if (in<int32_t>(self, MANY) > 0 && self[IS_FAR]) {
        const Place eye = in<Place>(camera_now(), CAMERA_PLACE), &least = in<Place>(self, LEAST), &most = in<Place>(self, MOST);
        const float half_x = kept(((Exact)most.x - least.x) * HALF), half_y = kept(((Exact)most.y - least.y) * HALF), half_z = kept((Exact)kept((Exact)most.z - least.z) * HALF);
        const float x = kept((Exact)kept((Exact)eye.x - least.x) - half_x), y = kept(((Exact)eye.y - least.y) - half_y);
        const Exact z = ((Exact)eye.z - least.z) - half_z;
        const Exact size = root(((Exact)half_z * half_z + (Exact)half_y * half_y) + (Exact)half_x * half_x);
        const float far_it_is = kept((root((z * z + (Exact)y * y) + (Exact)x * x) - size) - NEAR_BY);
        const float part = kept((Exact)(far_it_is >= 0 ? far_it_is : 0.0f) * EACH_FAR);
        const float gone = part > 1 ? 1.0f : part;
        const float steps = kept((1.0f - (Exact)gone) * STEPS);
        clear = kept((Exact)kept(-below(-steps)) * STEP);
    }
    const auto each = [self](auto told) {
        for (int32_t i = 0; i < in<int32_t>(self, ALL_MANY); i++) told(in<void **>(self, ALL)[i]);
    };
    if (__builtin_fabsl((Exact)in<float>(self, IS_HIDDEN)) > NEXT_TO_NONE) {
        in(self, IS_HIDDEN) = 0;
        each([](void *its) { tell(0x9cca30, its, 0u); });
    } else if (!(__builtin_fabsl((Exact)clear - in<float>(self, CLEAR)) > NEXT_TO_NONE)) return;
    in<float>(self, CLEAR) = clear;
    each([self](void *its) { tell(0x9cbbb0, its, in(self, CLEAR)); });
}

// ---- 0x573c00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall walks_there(uint8_t *self, float seconds) {   // straight to its place, turned a little at a time; there when it is no nearer than before
    g_repeats_zzzzzzl++;
    enum : uint32_t { STATE = 0x68, SPEED = 0x70, PLACE = 0x130, TURN = 0x160, TURNS = 0x184, TURNS_LEFT = 0x188, DOES = 0x34, SITS = 0x31 };
    constexpr float HALF = 0.5f, NEXT_TO = 0.0500000007f;
    struct { Place its; uint32_t none; } to;
    to.none = NO_NUMBER;
    Turn turn = UNTURNED;
    if (!tell<uint8_t>(0x5da220, of<void *>(0x564420, self), 0u, 0u, &to, &turn, 0u, HALF, 0u, 0u, 0u, 0u, 0u)) {
        in(self, STATE) = 0;
        of(0x56b290, self);
    }
    Place &place = in<Place>(self, PLACE);
    const float speed = in<float>(self, SPEED);
    const float off_x = kept((Exact)to.its.x - place.x);
    const Exact exact_z = (Exact)to.its.z - place.z;
    float off_z = kept(exact_z);
    const Exact exact_far = root(exact_z * off_z + (Exact)off_x * off_x);
    const float far_it_was = kept(exact_far);
    if (exact_far >= NEXT_TO) {
        Exact x = 0, y = 0;
        if (exact_far == 0) off_z = 1;
        else {
            const float scale = kept(1.0f / exact_far);
            x = (Exact)scale * off_x, y = (Exact)scale * 0.0f, off_z = kept((Exact)off_z * scale);
        }
        const float by_x = kept((Exact)kept(x * speed) * seconds), by_y = kept((y * speed) * seconds);
        const Exact by_z = ((Exact)off_z * speed) * seconds;
        place.x = kept((Exact)by_x + place.x), place.y = kept((Exact)by_y + place.y), place.z = kept(by_z + place.z);
    }
    const Exact left_x = (Exact)to.its.x - place.x, left_z = (Exact)to.its.z - place.z;
    const Exact exact_left = root(left_z * left_z + left_x * left_x);
    const float left = kept(exact_left);
    if (exact_left < NEXT_TO || left > far_it_was) {
        ask(self, DOES, (uint32_t)SITS);
        in(self, TURNS) = in(self, STATE) = 0;
        return;
    }
    const Exact angle = by_two<Exact>(0x50bea0, (uintptr_t)(self + TURN), (uint32_t)(uintptr_t)turn.rows[2]);
    in<float>(self, TURNS_LEFT) = kept(angle);
    Exact way = (Exact)left - HALF;
    if (way < HALF) way = HALF;
    in<float>(self, TURNS) = kept(-((Exact)in<float>(self, SPEED) / way * angle));
}

// ---- 0x85cc50 ------------------------------------------------------------------------------------------------------------------------------------------------------
Matrix *__fastcall stands_on_square(Matrix *to, void *what, int32_t x, int32_t z, int32_t level, uint32_t turn, uint32_t corner) {   // in its middle, at a side or in a corner
    g_repeats_zzzzzzl++;
    enum : uint32_t { KIND = 8, SIZE_X = 0x10, SIZE_Z = 0x14 };
    enum Kind : uint16_t { WHOLE, AT_WALL, NEXT_TO_WALL, ON_EDGE, IN_CORNER, IN_HALF, WHOLE_TOO, ON_EDGE_TOO, NEXT_TO_WALL_TOO };
    constexpr float HALF = 0.5f;
    struct Off { float x, z; };
    static constexpr Off WALL[] = {{0.150000006f, HALF}, {HALF, 0.850000024f}, {0.850000024f, HALF}, {HALF, 0.150000006f}}, NEXT[] = {{0.0500000007f, HALF}, {HALF, 0.949999988f}, {0.949999988f, HALF}, {HALF, 0.0500000007f}},
                         EDGE[] = {{0, HALF}, {HALF, 1}, {1, HALF}, {HALF, 0}}, CORNER[] = {{0.25f, 0.75f}, {0.75f, 0.75f}, {0.25f, 0.25f}, {0.75f, 0.25f}}, HALVES[] = {{0.25f, HALF}, {HALF, 0.75f}, {0.75f, HALF}, {HALF, 0.25f}};
    Matrix pose;
    by_two<void>(0x85cb30, (uintptr_t)&pose, turn);
    uint8_t *const grid = grid_known();
    Exact at_x = x, at_z = z;
    const auto off = [&](const Off (&all)[4], uint32_t which) {
        if (which < 4) at_x += all[which].x, at_z += all[which].z;
    };
    switch (in<uint16_t>(what, KIND)) {
    case WHOLE: case WHOLE_TOO: {
        const bool is_across = turn == 1 || turn == 3;
        at_x += (Exact)in<int32_t>(what, is_across ? SIZE_Z : SIZE_X) * HALF, at_z += (Exact)in<int32_t>(what, is_across ? SIZE_X : SIZE_Z) * HALF;
        break;
    }
    case AT_WALL: off(WALL, turn); break;
    case NEXT_TO_WALL: case NEXT_TO_WALL_TOO: off(NEXT, turn); break;
    case ON_EDGE: case ON_EDGE_TOO: off(EDGE, turn); break;
    case IN_CORNER: off(CORNER, corner); break;
    case IN_HALF: off(HALVES, turn); break;
    }
    const float along_x = kept(at_x * in<float>(grid, WIDE)), along_z = kept(at_z * in<float>(grid, DEEP));
    const float place_x = kept((Exact)along_x + in<float>(grid, LEFT)), place_z = kept((Exact)along_z + in<float>(grid, FRONT));
    *to = pose;
    (*to)[12] = place_x, (*to)[13] = (float)level, (*to)[14] = place_z;
    return to;
}

// ---- 0x9eef30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall pointed_at_there(uint8_t *self, const float *where, uint8_t is_kept) {   // the nearest one under a point of the picture; if so, the spot and which way is up there
    g_repeats_zzzzzzl++;
    enum : uint32_t { ALL = 0x128, SPOT = 0x150, UP = 0x170, NORMAL = 0x180, KIND = 0x194, ROUND = 0x198, ITS_PLACE = 0x40, FLAT = 1 };
    struct Spot { Place its; uint32_t none = NO_NUMBER; };
    uint8_t *const camera = camera_now();
    void *const page = at<void *>(PAGE);
    const Exact page_wide = wide(page), page_high = high(page);
    const auto across = [](float its, Exact size) { return kept((((Exact)its + its) - size) / size); };
    Spot from, ahead, normal, spot;
    tell(0xcd79c0, camera, across(where[0], page_wide), across(where[1], page_high), &from, &ahead);
    void *found = nullptr;
    float nearest = 1e10f;
    for (Row *row = in<Row *>(self, ALL); row && row->next; row = row->next) {
        void *const its = row->its;
        const Place &centre = in<Place>(its, ITS_PLACE);
        const float x = kept((Exact)centre.x - from.its.x);
        const Exact y = (Exact)centre.y - from.its.y, z = (Exact)centre.z - from.its.z;
        const float along = kept((z * ahead.its.z + y * ahead.its.y) + (Exact)x * ahead.its.x);
        const float round = in<float>(self, ROUND);
        if (!((Exact)round * round > ((z * z + y * y) + (Exact)x * x) - (Exact)along * along) || !(along < nearest) || !(along > 0)) continue;
        uint32_t kind;
        if (!tell(0x9f21d0, its, &ahead, &from, &normal, &kind, &spot, 0u)) continue;
        found = row->its, nearest = along;
        if (!is_kept) continue;
        in(self, KIND) = kind;
        in<Bits>(self, SPOT) = (const Bits &)spot.its;
        if (kind != FLAT) {
            in<Bits>(self, UP) = (const Bits &)normal.its;
            continue;
        }
        in<Bits>(self, NORMAL) = (const Bits &)normal.its;
        const Place &a = ahead.its, &n = in<Place>(self, NORMAL);   // (up along it, as far as it can be, from here)
        const float side_x = kept((Exact)a.z * n.y - (Exact)a.y * n.z), side_y = kept((Exact)a.x * n.z - (Exact)a.z * n.x);
        const Exact exact_z = (Exact)a.y * n.x - (Exact)a.x * n.y;
        const float side_z = kept(exact_z);
        Exact up_x = exact_z * n.y - (Exact)side_y * n.z, up_y = (Exact)side_x * n.z - (Exact)side_z * n.x;
        const Exact up_z = (Exact)side_y * n.x - (Exact)side_x * n.y;
        const Exact length = root((up_z * up_z + up_y * up_y) + up_x * up_x);
        float its_z = 1;
        if (length != 0) {
            const Exact scale = 1.0f / length;
            up_x *= scale, up_y *= scale, its_z = kept(up_z * scale);
        }
        in<Place>(self, UP) = {kept(up_x), kept(up_y), its_z};
    }
    return found;
}

// ---- 0xaca430 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall colour_of_hue(uint32_t *to, float hue, float strong, float bright) {
    g_repeats_zzzzzzl++;
    constexpr float ALL_ROUND = 360, THIRD = 120, TWO_THIRDS = 240, EACH = 4.25f, FULL = 255, PART = 0.00392156886f, HALF = 0.5f;
    enum : uint32_t { RED = 16, GREEN = 8, BLUE = 0 };
    Exact turn = hue;
    while (turn < 0) turn += ALL_ROUND;
    while (turn > ALL_ROUND) turn -= ALL_ROUND;
    const auto part = [](Exact by) { return whole_part(by * EACH); };
    uint32_t colour;   // (each may be twice what a byte holds)
    if (turn < THIRD) colour = (part(THIRD - turn) << 8 | part(turn)) << 8;
    else if (turn < TWO_THIRDS) colour = part(TWO_THIRDS - turn) << 8 | part(turn - THIRD);
    else colour = part(turn - TWO_THIRDS) << 16 | part(ALL_ROUND - turn);
    const auto byte_of = [](uint32_t its, uint32_t which) { return (Exact)(int32_t)(its >> which & 0xff); };
    const auto no_more = [&](uint32_t which) {
        const uint32_t its = whole_part(kept(least_of(kept(byte_of(colour, which) * PART), 1)) * (Exact)FULL);
        colour = (colour & ~(0xffu << which)) | its << which;
    };
    no_more(RED), no_more(GREEN), no_more(BLUE);
    const Exact grey = (1.0f - (Exact)strong) * FULL;
    const auto weaker = [&](uint32_t which) {
        const Exact its = byte_of(colour, which) * strong;
        return whole_part((its + its) + grey);
    };
    const uint32_t weak = ((weaker(RED) | 0xffffff00) << 8 | weaker(GREEN)) << 8 | weaker(BLUE);
    const auto lit = [=](uint32_t which) {
        const Exact its = byte_of(weak, which);
        if (bright < HALF) return whole_part(its * bright);
        return whole_part((((its * (1.0f - (Exact)bright)) * PART + ((Exact)bright + bright)) - 1.0f) * FULL);
    };
    *to = (lit(RED) << 8 | lit(GREEN)) << 8 | lit(BLUE);
}

// ---- 0x776200 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall meeting_made(uint8_t *first, uint8_t *second, uint8_t *third, uint32_t how) {   // of two or three who are at the same end of the same way
    g_repeats_zzzzzzl++;
    enum : uint32_t { WAY = 0x198, WAY_LENGTH = 0x19e, WAY_AT = 0x1a0, SIZE = 0xf0, HOW_MANY = 5 };
    enum : uint32_t { ITS_WAY = 0x48, ITS_LENGTH = 0x4e, ITS_AT = 0x50, PLACE = 0x60, ANGLE = 0x70, APART = 0x74, LASTS = 0x78, MANY = 0x7c, LEFT_AT = 0x80, RIGHT_AT = 0x84, FIRST_LATE = 0x88, SECOND_LATE = 0x8c, FIRST_DOES = 0x90, NEXT_DOES = 0x94, SECOND_DOES = 0x98, FIRST = 0xa8, SECOND = 0xbc, THIRD = 0xd0 };
    constexpr float LATE = 0.200000003f;
    static constexpr struct { uint32_t first, next, second; bool is_first_late, is_second_late; float least; } WAYS[] = {
        {0xbf, 0, 0xad, false, true, 0.600000024f}, {0xae, 0, 0xbe, true, false, 0.600000024f}, {0xae, 0xc0, 0xad, true, true, 0.600000024f}, {0xbf, 0, 0xbe, false, false, 0.800000012f}, {0xb6, 0, 0xb5, false, false, 0.699999988f}};
    uint8_t *const all[] = {first, second, third};
    const uint32_t nothing[2] = {0, 0};
    uint8_t *const made = (uint8_t *)made_new(SIZE, 0x7753d0, 0u, nothing);
    tell(0x7e5190, made + ITS_WAY, first + WAY);
    for (uint8_t *const who : all)
        if (who && (in<uint16_t>(who, WAY_LENGTH) != in<uint16_t>(made, ITS_LENGTH) || in<uint16_t>(who, WAY_AT))) return nullptr;
    struct Step { Bits place; uint32_t unknown; };
    in<Bits>(made, PLACE) = in<const Step *>(made, ITS_WAY)[in<int16_t>(made, ITS_AT)].place;
    if (in<int16_t>(made, ITS_LENGTH) > 1) {
        const float *const steps = in<const float *>(made, ITS_WAY);
        in<float>(made, ANGLE) = kept(-turned_from((Exact)steps[4] - steps[0], (Exact)steps[6] - steps[2]));
    } else in(made, ANGLE) = 0;
    const bool is_with_three = second != nullptr;
    in<float>(made, APART) = is_with_three ? 1 : 2;
    in(made, MANY) = is_with_three ? 3 : 2;
    in<float>(made, LEFT_AT) = is_with_three ? -0.5f : -0.25f;
    in<float>(made, RIGHT_AT) = is_with_three ? 0.5f : 0.25f;
    if (how < HOW_MANY) {
        const auto &way = WAYS[how];
        in(made, FIRST_DOES) = way.first, in(made, SECOND_DOES) = way.second;
        if (way.next) in(made, NEXT_DOES) = way.next;
        const Exact lasts = luck() * LATE;
        if (way.is_first_late) in<float>(made, FIRST_LATE) = LATE;
        if (way.is_second_late) in<float>(made, SECOND_LATE) = LATE;
        in<float>(made, LASTS) = kept(lasts + way.least);
    }
    refers_to(made + FIRST, first), refers_to(made + SECOND, second), refers_to(made + THIRD, third);
    made_known(made);
    for (uint8_t *const who : all)
        if (who) tell(0x7ca730, who, made);
    return made;
}

// ---- 0x75bdd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall looks_for_a_place(uint8_t *self, float seconds) {   // goes where one is free; else, after a while, says what was mostly in the way
    g_repeats_zzzzzzl++;
    enum : uint32_t { ITS_HANDLE = 0x1c0, STALL = 0x1341354, FACE = 0xb8, FACE_TIME = 0xbc, NEXT_FACE = 0x318, FACE_LASTS = 0xfc35d8, DOES_NOW = 0x194, WAY = 0x1a4, HAPPY = 0x41c, WAITS = 0x4d4, FULL = 0x4d8, DEAR = 0x4dc, OTHER = 0x4e0, SAYS = 0xe0, FACE_ENDED = 0x13c };
    constexpr float WAITS_PART = 5, WAITS_LEAST = 6, IS_HAPPY = 0.649999976f;
    const auto stands = [self] { tell(0x7cd220, self, 0u, 0u); };
    void *const stall = find_interface(in<uint8_t *>(self, ITS_HANDLE), (const int32_t *)STALL);
    if (!stall) {
        stands();
        in(self, WAY) = 0;
        ask(self, FACE_ENDED);
        in(self, FACE) = in(self, NEXT_FACE), in(self, FACE_TIME) = 0;
        return;
    }
    const float lasts = at<float>(FACE_LASTS + in(self, FACE) * 4);
    if (lasts <= in<float>(self, FACE_TIME)) {
        in<float>(self, FACE_TIME) = kept((Exact)in<float>(self, FACE_TIME) - lasts);
        ask(self, FACE_ENDED);
    }
    in(self, FACE) = in(self, NEXT_FACE);
    struct { Place its; uint32_t none; } place;
    place.none = NO_NUMBER;
    if (tell<uint8_t>(0x98e350, stall, &place)) {
        tell(0x7c6280, self, &place, seconds, 0u);
        in(self, WAITS) = 0;
        return;
    }
    const auto says = [self](uint32_t full, uint32_t dear, uint32_t other) {
        tell(0x7cd220, self, 0u, 0u);
        const int32_t a = in<int32_t>(self, FULL), b = in<int32_t>(self, DEAR), c = in<int32_t>(self, OTHER);
        uint32_t what = a > b && a > c ? full : b > c ? dear : c > 0 ? other : 0;
        if (what) call_in_place(in(*(void **)self, SAYS), self, 0x2c, [](uint8_t *area, void *what) {
            of(0x42e030, area + 0x18);
            of(0x42e030, area + 4);
            in(area, 0) = *(const uint32_t *)what;
        }, &what);
    };
    if (in(self, DOES_NOW) == 1) {
        says(0x24, 0xb9, 0xbb);
        if (in<float>(self, HAPPY) > IS_HAPPY) tell(0x7c31e0, self, 0x11u, 0u);
    } else {
        float &waits = in<float>(self, WAITS);
        if (waits <= 0) {
            waits = kept(luck() * WAITS_PART + WAITS_LEAST);
            return;
        }
        const Exact left = (Exact)waits - seconds;
        waits = kept(left);
        if (!(left <= 0)) return;
        says(0x25, 0xba, 0xbc);
    }
    in(self, FULL) = in(self, DEAR) = in(self, OTHER) = 0;
}

// ---- 0x9e89a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sky_goes_over(uint8_t *self, float seconds) {   // its colours and how far one sees, each a little nearer to what the weather should have
    g_repeats_zzzzzzl++;
    enum : uint32_t { WEATHER = 0x60, SKIES = 0x1341a80, SKY_SIZE = 0x30, FOGS = 0x10f1e98, FOG_SIZE = 0x1c, LIGHTS = 0x1341b98, LIGHT_SIZE = 0x20, FOG_NOW = 0x1341840, FOG_NEAR_NOW = 0xc, FOG_FAR_NOW = 0x10, LOOK_FIRST = 0x3e4, LOOK_SECOND = 0x3f4 };
    enum : uint32_t { OWN_SKY = 0xa8, SKY_COLOURS = 12, OWN_FOG = 0xd8, NEAR_FOG = 0xe8, FAR_FOG = 0xec, OWN_LIGHT = 0xf4, OWN_SECOND = 0x104 };
    constexpr float SLOWLY = 0.0500000007f, TOGETHER = 50, NEXT_TO_NONE = 9.99999994e-09f, IS_CLEAR = 1500, SOONER = 10, HALF = 0.5f;
    const uint32_t weather = in(self, WEATHER);
    const auto goes_to = [=](uint32_t its, uint32_t to, float rate) { tell(0x9e85f0, self + its, seconds, to, rate); };
    for (uint32_t i = 0; i < SKY_COLOURS; i++) goes_to(OWN_SKY + i * 4, at(SKIES + weather * SKY_SIZE + i * 4), SLOWLY);
    const uint32_t fog = FOGS + weather * FOG_SIZE, near_to = fog + 0x10, far_to = fog + 0x14;
    float &nearer = in<float>(self, NEAR_FOG), &farther = in<float>(self, FAR_FOG);
    const auto is_number = [](float v) { return ((int32_t(__cdecl *)(double))0xdddb98)(v) != 0; };
    if (!is_number(nearer)) nearer = at<float>(near_to);
    if (!is_number(farther)) farther = at<float>(far_to);
    float rate = TOGETHER;
    const Exact off_near = __builtin_fabsl((Exact)nearer - at<float>(near_to));
    if (off_near > NEXT_TO_NONE) rate = kept(off_near / __builtin_fabsl((Exact)farther - at<float>(far_to)) * TOGETHER);
    const float far_there = at<float>(far_to);
    if (far_there > IS_CLEAR ? far_there > farther : far_there <= IS_CLEAR && far_there < farther) rate = kept((Exact)rate * SOONER);
    for (uint32_t i = 0; i < 3; i++) goes_to(OWN_FOG + i * 4, at(fog + i * 4), SLOWLY);
    goes_to(NEAR_FOG, at(near_to), rate);
    goes_to(FAR_FOG, at(far_to), rate);
    const uint32_t light = LIGHTS + weather * LIGHT_SIZE;
    for (uint32_t i = 0; i < 3; i++) goes_to(OWN_LIGHT + i * 4, at(light + i * 4), SLOWLY);
    for (uint32_t i = 0; i < 3; i++) goes_to(OWN_SECOND + i * 4, at(light + 0x10 + i * 4), SLOWLY);
    Place colour;
    tell(0x9fbd30, called<void *>(0x425920), &colour, self + OWN_FOG);
    colour = {kept((Exact)colour.x * HALF), kept((Exact)colour.y * HALF), kept((Exact)colour.z * HALF)};
    tell(0x9e84e0, at<void *>(FOG_NOW), &colour);
    in(at<void *>(FOG_NOW), FOG_NEAR_NOW) = in(self, NEAR_FOG);
    in(at<void *>(FOG_NOW), FOG_FAR_NOW) = in(self, FAR_FOG);
    struct Four { uint32_t all[4]; };
    in<Four>(called<void *>(0x47daa0), LOOK_FIRST) = in<Four>(self, OWN_LIGHT);
    in<Four>(called<void *>(0x47daa0), LOOK_SECOND) = in<Four>(self, OWN_SECOND);
}

// ---- 0x557ee0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pose_next_to(uint8_t *self, Matrix *to, const Matrix *from) {   // of the one next to there in a list of squares with a side each, four units off it; where there is none, unmoved
    g_repeats_zzzzzzl++;
    enum : uint32_t { ALL = 0x94, MANY = 0x98, NOTHING_DONE = 0x10f2fa0, X_AXIS = 0x10f2e90, Z_AXIS = 0x10f2eb0 };
    enum Side : uint32_t { TO_X = 2, TO_Z = 4, FROM_X = 8 };
    struct Stop { int32_t x, z; uint32_t sides; int32_t level; };
    constexpr float HALF = 0.5f, OVER = 0.200000003f, BACK = -4;
    uint8_t *const grid = grid_known();
    uint8_t x, z;
    tell(0x8bcc90, grid, from->bits().x, from->bits().z, &x, &z);
    const Stop *const all = in<const Stop *>(self, ALL), *nearest = nullptr;
    int32_t least = 1000000000;
    for (int32_t i = 0, many = in<int32_t>(self, MANY); i < many; i++) {
        const int32_t away_z = all[i].z - z, away_x = all[i].x - x;
        const int32_t away = (away_z < 0 ? -away_z : away_z) + (away_x < 0 ? -away_x : away_x);
        if (away < least) nearest = &all[i], least = away;
    }
    const Matrix &nothing_done = at<Matrix>(NOTHING_DONE);
    if (!nearest) {
        *to = nothing_done;
        return;
    }
    Matrix pose = nothing_done;
    const float place_x = kept(((Exact)nearest->x + HALF) * in<float>(grid, WIDE) + in<float>(grid, LEFT)), place_y = kept((Exact)nearest->level + OVER);
    const float place_z = kept(((Exact)nearest->z + HALF) * in<float>(grid, DEEP) + in<float>(grid, FRONT));
    const Place &along = at<Place>(X_AXIS), &ahead = at<Place>(Z_AXIS);
    const auto against = [](const Place &its) { return Place{-its.x, -its.y, -its.z}; };
    const auto turned = [&](const Place &first, const Place &third) { *(Place *)&pose[0] = first, *(Place *)&pose[8] = third; };
    if (nearest->sides & FROM_X) turned(ahead, against(along));
    else if (nearest->sides & TO_Z) turned(against(along), against(ahead));
    else if (nearest->sides & TO_X) turned(against(ahead), along);
    const Exact a = (Exact)along.x * BACK, b = (Exact)along.y * BACK, c = (Exact)along.z * BACK;
    const auto put = [&](uint32_t which, float place) { return kept(((pose[8 + which] * c + b * pose[4 + which]) + a * pose[which]) + place); };
    const Place place = {put(0, place_x), put(1, place_y), put(2, place_z)};
    *(Place *)&pose[12] = place;
    *to = pose;
}

// ---- 0xbf8f30 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall shadow_square_made(uint32_t *self, const Place *place, const Turn *turn, float size) {   // two triangles with a picture on them
    g_repeats_zzzzzzl++;
    enum : uint32_t { ITS_TABLE = 0xfa593c, POINTS = 6, KIND = 0x1201, OPENED = 8, CLOSED = 0xc };
    struct Point { float x, y, z; uint32_t colour; float across, down; };
    self[0] = ITS_TABLE;
    void *const points = (void *)by_two<uint32_t>(0xbec340, POINTS, KIND, 3u);
    self[1] = (uint32_t)(uintptr_t)points;
    self[2] = by_two<uint32_t>(0xbe8fe0, 3, self[1], 0u, 2.0f, 0u, 0u, 0u, 0u, 0u, 0u);
    Point *const all = ask<Point *>(points, OPENED, 0u, (uint32_t)POINTS, 0u);
    for (uint32_t i = 0; i < POINTS; i++) all[i].colour = 0x7fffffff;
    const Place first = turn->row(0), second = turn->row(1), third = turn->row(2), middle = *place;
    const float none_x = kept((Exact)second.x * 0.0f), none_y = kept((Exact)second.y * 0.0f), none_z = kept((Exact)second.z * 0.0f);
    const auto corner = [&](float a, float b) {
        const auto along = [=](float one, float other, float from, float none) { return kept((((Exact)a * one + (Exact)b * other) + from) + none); };
        return Place{along(first.x, third.x, middle.x, none_x), along(first.y, third.y, middle.y, none_y), along(first.z, third.z, middle.z, none_z)};
    };
    const Place both = corner(size, size), one = corner(size, -size), other = corner(-size, size), none = corner(-size, -size);
    const auto put = [all](uint32_t i, const Place &at, float across, float down) { *(Place *)&all[i] = at, all[i].across = across, all[i].down = down; };
    put(0, none, 0, 0), put(1, one, 1, 0), put(2, other, 0, 1);
    put(3, other, 0, 1), put(4, one, 1, 0), put(5, both, 1, 1);
    ask((void *)self[1], CLOSED);
    return self;
}

// ---- 0xb13700 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall goes_after(uint8_t *self, int32_t what, void *whom) {   // whether it may do that now, and whom it goes after then
    g_repeats_zzzzzzl++;
    enum : uint32_t { NOW = 0x78, IS_NEW = 0x7c, AFTER = 0x80, ITS_LINK = 0x84, OBJECT = 0xc, FOLLOWED = 0x13ce74c, PLACE = 0x30, WHERE = 8, ITS_OBJECT = 0x18 };
    enum What : int32_t { NONE, FIRST, NEAREST, THIRD, ALONE, FIFTH, SIXTH, SEVENTH, EIGHTH, OVER };   // (each goes over into some of the others only)
    const auto refers_to_whom = [=] {
        void *const object = whom ? ask<void *>(whom, ITS_OBJECT) : nullptr;
        refers_to(self + AFTER, object);
        self[IS_NEW] = 1;
        return (uint8_t)1;
    };
    const auto goes = [=] {
        in<int32_t>(self, NOW) = what;
        return refers_to_whom();
    };
    const auto is_alone = [=] {
        in<int32_t>(self, NOW) = what;
        self[IS_NEW] = 1;
        reference(self, AFTER).let_go();
        return (uint8_t)1;
    };
    const auto keeps = [=] {   // (whom it goes after)
        in<int32_t>(self, NOW) = what;
        self[IS_NEW] = 1;
        return (uint8_t)1;
    };
    switch (in(self, NOW)) {
    case NONE: return goes();
    case FIRST: return what > FIRST ? goes() : 0;
    case NEAREST: {   // (another one when that is nearer)
        if (what > NEAREST || !in(in<void *>(self, ITS_LINK), OBJECT)) return goes();
        if (what != NEAREST || !of<void *>(0xb7a5a0, self)) return 0;
        void *const now = find_interface(in<uint8_t *>(self, ITS_LINK), (const int32_t *)FOLLOWED);
        struct Off { float x, y, z; };
        const auto off = [self](void *its) {
            struct { Exact x, y, z; } away;
            const Place here = in<Place>(of<void *>(0xb448b0, of<void *>(0xb7a5a0, self)), PLACE);
            uint32_t room[4];
            const Place &there = *ask<const Place *>(its, WHERE, room);
            away = {(Exact)here.x - there.x, (Exact)here.y - there.y, (Exact)here.z - there.z};
            return away;
        };
        const auto exact = off(whom);
        const Off to_whom = {kept(exact.x), kept(exact.y), kept(exact.z)};
        const auto to_now = off(now);
        const Exact its_far = ((Exact)to_whom.z * to_whom.z + (Exact)to_whom.y * to_whom.y) + (Exact)to_whom.x * to_whom.x;
        if (!((to_now.z * to_now.z + to_now.y * to_now.y) + to_now.x * to_now.x > its_far)) return 0;
        return refers_to_whom();
    }
    case THIRD: return what == OVER || what == ALONE ? is_alone() : 0;
    case ALONE: return is_alone();
    case FIFTH: return what >= FIFTH ? goes() : 0;
    case SIXTH: return what == OVER ? keeps() : 0;
    case SEVENTH: return what > SEVENTH || what == SIXTH ? keeps() : 0;
    case OVER: return keeps();
    }
    return 0;
}

// ---- 0xbc8110 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall stands_turned(uint8_t *self, void *what, Place *place, Turn *turn, uint32_t along, uint32_t side) {   // the place and turn there, with the square's own turn on them
    g_repeats_zzzzzzl++;
    enum : uint32_t { SIZE = 4, SIZE_X = 0x10, SIZE_Z = 0x14, UNIT_X = 0x10f2b30, UNIT_Z = 0x10f2b38 };
    enum : int32_t { OFTEN = 100 };
    constexpr float HALF = 0.5f;
    const uint8_t is_there = tell<uint8_t>(0xbc7940, self, what, place, turn, along, HALF, 0u, 0u, 0u, 0u, 0u);
    if (!is_there) return 0;
    Matrix room;
    const auto turned_by = [&]() -> const Matrix & { return *by_two<const Matrix *>(0xbc5d50, (uintptr_t)&room, side); };
    {
        const Matrix &by = turned_by();
        const Place p = *place;
        const Exact z = (Exact)p.z * by[8], y = (Exact)p.y * by[4];
        const float x_y = kept((Exact)p.x * by[1]), x_z = kept((Exact)p.x * by[2]), y_y = kept((Exact)p.y * by[5]), y_z = kept((Exact)p.y * by[6]), z_y = kept((Exact)p.z * by[9]), z_z = kept((Exact)p.z * by[10]);
        const float x = kept((y + kept((Exact)p.x * by[0])) + z);
        const Exact so_y = (Exact)kept((Exact)x_y + y_y) + z_y, so_z = (Exact)kept((Exact)x_z + y_z) + z_z;
        *place = {x, kept(so_y), kept(so_z)};
        void *const size = in<void *>(self, SIZE);
        const Exact exact_wide = (Exact)in<int32_t>(size, SIZE_X) * at<float>(UNIT_X);
        const float deep = kept((Exact)in<int32_t>(size, SIZE_Z) * at<float>(UNIT_Z));
        const bool is_across = side == 1 || side == 3;
        const Exact wide = is_across ? (Exact)deep : exact_wide;
        const float half_deep = kept((is_across ? (Exact)kept(exact_wide) : (Exact)deep) * HALF);
        *place = {kept(wide * HALF + x), kept(so_y), kept(so_z + half_deep)};
    }
    const Turn by = turn_in(turned_by());
    const Place &a = by.row(0), &b = by.row(1), &c = by.row(2);
    Turn made;
    made.times = turn->times;
    const auto from_first = [](float a, float x, float b, float y, float c, float z) { return kept(((Exact)a * x + (Exact)b * y) + (Exact)c * z); };
    for (uint32_t r = 0; r < 3; r++) {   // (in the order that the game adds)
        const Place its = turn->row(r);
        Place &to = *(Place *)made.rows[r];
        to.x = r ? from_first(b.x, its.y, c.x, its.z, a.x, its.x) : from_first(a.x, its.x, b.x, its.y, c.x, its.z);
        to.y = r ? from_first(b.y, its.y, a.y, its.x, c.y, its.z) : from_first(b.y, its.y, c.y, its.z, a.y, its.x);
        to.z = r ? from_first(b.z, its.y, a.z, its.x, c.z, its.z) : from_first(b.z, its.y, c.z, its.z, a.z, its.x);
        made.rows[r][3] = NO_NUMBER;
    }
    if (made.times > OFTEN) {
        made.square(made.rows[2], made.rows[1]);
        made.times = 0;
    }
    for (uint32_t r = 0; r < 3; r++) *(Bits *)turn->rows[r] = *(const Bits *)made.rows[r];
    turn->times = made.times;
    return 1;
}

// ---- 0x75e0d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall mood_shown(uint8_t *self) {   // by what somebody does and how they are
    g_repeats_zzzzzzl++;
    enum : uint32_t { FACE = 0xb8, IS_CARRIED = 0xc7, SHOWS = 0x11c, KIND = 0x120, CARRIES = 0x144, DOES_NOW = 0x190, HOW = 0x194, IN_LINE = 0x1a0, PLACE = 0x1f0, HUNGRY = 0x418, SICK = 0x420, TIRED = 0x430, FAMILY = 0x4f0, TIMES = 0x504, SAYS = 0xe0 };
    enum : uint32_t { MEMBERS = 0x48, FAMILY_ID = 0x1306920, PLACE_ID = 0x1309e10, HOLDS_THEM = 0x28 };
    enum Doing : uint32_t { SEVENTH = 7, EIGHTH = 8, WAITS = 0xe, IN_FAMILY = 0x10 };
    enum Step : uint32_t { MEETS = 2, STANDS = 4, IS_THERE = 5, GONE_BY = 6 };
    enum Shown : uint32_t { NOTHING, HUNGER, SICKNESS, TIREDNESS, IMPATIENT = 0xa, CARRIED = 0x140, WORDS = 0x4c };
    static constexpr float LIKELY[] = {0.600000024f, 0.25f, 0.100000001f};
    constexpr float SELDOM = 0.0500000007f, LEAST = 0.100000001f, MUCH = 0.800000012f, VERY = 0.899999976f;
    enum : int32_t { OFTEN = 3 };
    const bool is_as_shown = in(self, FACE) == in(self, SHOWS);
    uint32_t &shows = in(self, SHOWS);
    const auto speaks = [self] {
        call_in_place(in(*(void **)self, SAYS), self, 0x2c, [](uint8_t *area, void *) {
            of(0x42e030, area + 0x18);
            of(0x42e030, area + 4);
            in(area, 0) = WORDS;
        }, nullptr);
    };
    shows = NOTHING;
    if (in(self, DOES_NOW) != IN_FAMILY || in(self, HOW) != MEETS) {
        const uint32_t kind = self[KIND];
        const float likely = LIKELY[kind < 2 ? kind : 2];
        if ((Exact)likely * in<float>(self, HUNGRY) > luck()) {
            shows = IMPATIENT;
            if (luck() < LEAST && in(self, DOES_NOW) != EIGHTH) speaks();
        }
    }
    if (in(self, DOES_NOW) != SEVENTH && in(self, DOES_NOW) != EIGHTH) {
        const Exact over = in(self, DOES_NOW) == WAITS ? (Exact)SELDOM : luck() * LEAST + LEAST;
        if (over > in<float>(self, HUNGRY)) shows = HUNGER;
        if (in<float>(self, SICK) > MUCH) shows = SICKNESS;
        if (in<float>(self, TIRED) > VERY) shows = TIREDNESS;
    }
    if (in(self, DOES_NOW) == IN_FAMILY && (in(self, HOW) == STANDS || in(self, HOW) == MEETS)) {
        if (void *const family = find_interface(in<uint8_t *>(self, FAMILY), (const int32_t *)FAMILY_ID)) {
            const uint8_t kind = self[KIND];
            const int32_t ahead = kind == 0 ? 1 : kind == 2 ? 3 : 2, enough = in(family, MEMBERS) == 2 ? 1 : ahead;
            int32_t many = 0;
            for (int32_t i = 0; i < in<int32_t>(family, MEMBERS); i++) {
                uint8_t *const one = tell<uint8_t *>(0x773710, family, i);
                if (one == self) continue;
                const uint32_t how = in(one, HOW);
                many += (in(one, DOES_NOW) == IN_FAMILY && how == IS_THERE) || how == GONE_BY || (how == MEETS && in<int16_t>(one, IN_LINE) > in<int16_t>(self, IN_LINE) + ahead - 1);
            }
            if (many >= enough) {
                shows = IMPATIENT;
                if (luck() < SELDOM) call_in_place(in(*(void **)self, SAYS), self, 0x2c, [](uint8_t *area, void *) {
                    in_place::reference_null((uint32_t *)(area + 0x18));
                    in_place::reference_null((uint32_t *)(area + 4));
                    in(area, 0) = WORDS;
                }, nullptr);
            }
        }
    }
    if (in<int32_t>(self, TIMES) > OFTEN) shows = IMPATIENT;
    if (self[IS_CARRIED]) shows = ask<uint8_t>(self, CARRIES) ? CARRIED : NOTHING;
    if (in<int32_t>(self, TIMES) > OFTEN && shows == IMPATIENT) in(self, TIMES) = 2;
    uint8_t *const place = in<uint8_t *>(self, PLACE);
    if (in(place, 0xc)) {
        const int32_t its = ask<int32_t>(find_interface(place, (const int32_t *)PLACE_ID), HOLDS_THEM, self);
        if (its >= 0) shows = its;
    }
    tell(0x7cafc0, self, &shows);
    if (is_as_shown) in(self, FACE) = shows;
}

// ---- 0x6f5a50 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall things_listed(uint8_t *self) {   // those of one kind by their grade, with one off the best line
    g_repeats_zzzzzzl++;
    enum : uint32_t { PARK = 0x12f4e4c, OBJECTS = 0x64, LISTED = 0x12f51b4, KIND = 0x70, ITS_BODY = 0x140, ITS_DESIGN = 0xa8, HIDDEN_KIND = 0x13, GRADE = 0x230, HAS_GRADE = 0x24c, WAS_WHAT = 2, FIRST_ROOM = 50, MORE_ROOM = 20 };
    enum : uint32_t { ALL_LINES = 0x13cdfe4, LINES_MANY = 0x34, LINE_GRADE = 0x44, LINE_THINGS = 0xd0, ITS_LIST = 0x84, LIST = 0x1306154, HOW = 0xd0 };
    of(0x6f5680, self);
    struct { uint8_t **all; int32_t room; } found = {};
    const auto room_for = [&](int32_t many) { tell(0x6f11e0, &found, many); };
    room_for(FIRST_ROOM);
    int32_t many = 0;
    const auto is = [](void *what, uint32_t which) { return ask<uint8_t>(what, which) != 0; };
    const Row *const row = in<const Row *>(at<void *>(PARK), OBJECTS);
    for (void *object = row->next ? row->its : nullptr; object; object = tell<void *>(0x4cce80, at<void *>(PARK), object)) {
        uint8_t *const one = part_in(object, LISTED);
        if (!one || in(one, KIND) != WAS_WHAT || is(one + ITS_BODY, 0x3c) || is(one + ITS_BODY, 0x5c) || *in<uint8_t *>(one, ITS_DESIGN) == HIDDEN_KIND || is(one, 0x38)) continue;
        if (found.room < many + 1) room_for(many + (int32_t)MORE_ROOM);
        found.all[many++] = one;
    }
    for (int32_t top = many - 1; top > 0; top--)   // (the highest grade first, those without one last)
        for (int32_t i = 0; i < top; i++) {
            uint8_t *const one = found.all[i], *const next = found.all[i + 1];
            if (one[HAS_GRADE] && (!next[HAS_GRADE] || !(in<float>(next, GRADE) > in<float>(one, GRADE)))) continue;
            found.all[i] = next, found.all[i + 1] = one;
        }
    void *const lines = at<void *>(ALL_LINES);
    uint8_t *best = nullptr;
    float most = 0;
    for (int32_t i = 0; i < in<int32_t>(lines, LINES_MANY); i++) {
        uint8_t *const line = tell<uint8_t *>(0xaa0250, lines, i);
        if (!line) continue;
        const Exact grade = ask<Exact>(line + LINE_GRADE, 0x18);
        if (!(grade > most)) continue;
        for (int32_t k = 0; k < in<int32_t>(line, LINE_THINGS); k++) {
            uint8_t *const thing = tell<uint8_t *>(0xa89450, line, k);
            if (!thing || in(thing, KIND) != WAS_WHAT) continue;
            most = kept(grade), best = thing;
            break;
        }
    }
    int32_t listed = 0;
    const auto put_in = [&](uint8_t *what) { listed += tell<uint8_t>(0x6fd860, reference(self, ITS_LIST).its<LIST>(), what, 0u) != 0; };
    const auto is_last = [self] { return (self[HOW] & 0x80) != 0; };
    if (best && !is_last()) put_in(best);
    for (int32_t i = many - 1; i >= 0; i--) put_in(found.all[i]);
    if (best && is_last()) put_in(best);
    if (!listed) of(0x6f5880, self);
    of(0x6f22f0, self);
    if (found.all) freed(found.all);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x464060[] = {0x83, 0xec, 0x34, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x0c, 0x55, 0x33, 0xed, 0x3b, 0xc5};
REWRITE("RepeatsZZZZZZL::MovingPicturesPut", 0x464060, first_0x464060, (&moving_pictures_put), &g_repeats_zzzzzzl);
static const uint8_t first_0x9c6b90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x48, 0x56, 0x8b, 0xf1, 0x8b, 0x86};
REWRITE("RepeatsZZZZZZL::ClearByDistance", 0x9c6b90, first_0x9c6b90, (&clear_by_distance), &g_repeats_zzzzzzl);
static const uint8_t first_0x573c00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x78, 0x56, 0x57, 0x33, 0xff, 0x57};
REWRITE("RepeatsZZZZZZL::WalksThere", 0x573c00, first_0x573c00, (&walks_there), &g_repeats_zzzzzzl);
static const uint8_t first_0x85cc50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x53, 0x8b, 0x5d, 0x14, 0x56};
REWRITE("RepeatsZZZZZZL::StandsOnSquare", 0x85cc50, first_0x85cc50, (&stands_on_square), &g_repeats_zzzzzzl);
static const uint8_t first_0x9eef30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0xa1, 0xa8};
REWRITE("RepeatsZZZZZZL::PointedAtThere", 0x9eef30, first_0x9eef30, (&pointed_at_there), &g_repeats_zzzzzzl);
static const uint8_t first_0xaca430[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x10, 0xd9, 0x45, 0x0c, 0xd8, 0x15};
REWRITE("RepeatsZZZZZZL::ColourOfHue", 0xaca430, first_0xaca430, (&colour_of_hue), &g_repeats_zzzzzzl);
static const uint8_t first_0x776200[] = {0x6a, 0xff, 0x68, 0x0b, 0x18, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZL::MeetingMade", 0x776200, first_0x776200, (&meeting_made), &g_repeats_zzzzzzl);
static const uint8_t first_0x75bdd0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x30, 0x04, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZL::LooksForAPlace", 0x75bdd0, first_0x75bdd0, (&looks_for_a_place), &g_repeats_zzzzzzl);
static const uint8_t first_0x9e89a0[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x2c, 0x57, 0x8b, 0xf9, 0x8b};
REWRITE("RepeatsZZZZZZL::SkyGoesOver", 0x9e89a0, first_0x9e89a0, (&sky_goes_over), &g_repeats_zzzzzzl);
static const uint8_t first_0x557ee0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x8b, 0xf1, 0x57};
REWRITE("RepeatsZZZZZZL::PoseNextTo", 0x557ee0, first_0x557ee0, (&pose_next_to), &g_repeats_zzzzzzl);
static const uint8_t first_0xbf8f30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x28, 0xe7, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZL::ShadowSquareMade", 0xbf8f30, first_0xbf8f30, (&shadow_square_made), &g_repeats_zzzzzzl);
static const uint8_t first_0xb13700[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZL::GoesAfter", 0xb13700, first_0xb13700, (&goes_after), &g_repeats_zzzzzzl);
static const uint8_t first_0xbc8110[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x24, 0x01, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZL::StandsTurned", 0xbc8110, first_0xbc8110, (&stands_turned), &g_repeats_zzzzzzl);
static const uint8_t first_0x75e0d0[] = {0x6a, 0xff, 0x68, 0x70, 0x06, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZL::MoodShown", 0x75e0d0, first_0x75e0d0, (&mood_shown), &g_repeats_zzzzzzl);
static const uint8_t first_0x6f5a50[] = {0x6a, 0xff, 0x68, 0xc8, 0x7e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZL::ThingsListed", 0x6f5a50, first_0x6f5a50, (&things_listed), &g_repeats_zzzzzzl);
