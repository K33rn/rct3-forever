// Where one stands on a tile of a pool, arrows at an exit, small windows on a card, who comes along, pictures of a drop of water, a face's weights, nozzles, a picture that is moved about, who is nearest, how good a team is, a place that is free, gulls that come, whether a level may be built, walls between posts, things strewn about
// (tested by tools/equiv/tests/repeats_zzzzzzj.inc).
#include "ways_there.h"

namespace {

volatile long g_repeats_zzzzzzj;

template <class R, class... A> R by_two(uintptr_t fn, uintptr_t first, uint32_t second, A... a) { return ((R(__fastcall *)(uintptr_t, uint32_t, A...))fn)(first, second, a...); }
enum Side : uint32_t { SIDE_X = 1, SIDE_Z = 2, SIDE_BACK_X = 4, SIDE_BACK_Z = 8 };

// ---- 0xab23c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_tile_spot(uint8_t *self, Place *to, uint32_t which, uint8_t is_on_top) {   // one of nine on a tile, away from its walls
    g_repeats_zzzzzzj++;
    enum : uint32_t { LINKS = 0x118, SHAPE = 0x120, TALL = 0x124, SIDE = 0x130, LEVEL = 0x134, ITS_LOOK = 0xc0, UNDER = 0x1bc, SLOPE = 0x1c4, MIDDLE = 4, SPOTS = 9 };
    enum Shape : uint32_t { FLAT, STEPS = 2, SLIDE_END, LADDER, CORNER_STEPS, OUTER_CORNER = 8, INNER_CORNER };
    constexpr float APART = 1.5f, OFF_WALL = 0.400000006f, OFF_CORNER = 0.600000024f, HALF = 0.5f;
    Place tile;
    tell(0xaae430, self, &tile);
    Exact y = (Exact)in<int32_t>(self, LEVEL) + in<float>(in<void *>(of<void *>(0xaaf3c0, self), ITS_LOOK), UNDER);
    if (is_on_top) y += (Exact)in<int32_t>(self, TALL);
    Exact x = tile.x, z = tile.z;
    const int32_t column = (int32_t)(which % 3) - 1, row = 1 - (int32_t)(which / 3);   // (which way from the middle)
    if (which < SPOTS) x += (Exact)column * APART, z += (Exact)row * APART;
    const uint32_t links = in(self, LINKS), side = in(self, SIDE);
    static constexpr uint8_t ROUND[] = {SIDE_BACK_Z, SIDE_X, SIDE_Z, SIDE_BACK_X};
    const auto quarter = [links] { return links >> 6 & 3; };
    uint32_t away = 0;   // (from the corner that it is on the side of)
    switch (in(self, SHAPE)) {
    case FLAT: {
        enum : uint32_t { NEXT_TO = 7, ACROSS = 0x38, ONE_SIDE = 2, NO_CORNER = 0x30 };
        const uint32_t beside = links & NEXT_TO, across = links & ACROSS;
        if (beside == ONE_SIDE) {
            static constexpr int8_t OFF[][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
            if (across == NO_CORNER && which == MIDDLE) x += (Exact)OFF[quarter()][0] * HALF, z += (Exact)OFF[quarter()][1] * HALF;
        } else if (beside == 3 || beside == 4) {
            static constexpr uint8_t CORNERS[] = {6, 0, 2, 8};
            if (!across) away = ROUND[quarter()];
            else if (across == ACROSS && which == CORNERS[quarter()]) x += (Exact)column * OFF_WALL, z += (Exact)row * OFF_WALL;
        }
        break;
    }
    case STEPS:
        if (which == MIDDLE) {
            const uint32_t now = is_on_top ? by_two<uint32_t>(0x8438e0, side, -in(self, TALL) & 3) : side;
            const float slope = in<float>(in<void *>(of<void *>(0xaaf3c0, self), ITS_LOOK), SLOPE);
            if (now == SIDE_X) x -= slope;
            else if (now == SIDE_Z) z += slope;
            else if (now == SIDE_BACK_X) x += slope;
            else if (now == SIDE_BACK_Z) z -= slope;
        }
        break;
    case SLIDE_END:
        if (which < SPOTS && !column) {
            if (side == SIDE_X || side == SIDE_Z) x += OFF_WALL;
            else if (side == SIDE_BACK_X || side == SIDE_BACK_Z) x -= OFF_WALL;
        }
        if (which < SPOTS && !row) {
            if (side == SIDE_X || side == SIDE_BACK_Z) z += OFF_WALL;
            else if (side == SIDE_Z || side == SIDE_BACK_X) z -= OFF_WALL;
        }
        break;
    case LADDER:
        if (which < SPOTS && !column != !row) {
            if (row) z += (Exact)row * OFF_WALL;
            else x += (Exact)column * OFF_WALL;
        }
        break;
    case CORNER_STEPS: {
        enum : uint32_t { HOW = 0xf, IS_CORNER = 0xd };
        static constexpr uint8_t OPPOSITE[] = {SIDE_Z, SIDE_BACK_X, SIDE_BACK_Z, SIDE_X};
        if ((links & HOW) == IS_CORNER) away = OPPOSITE[quarter()];
        break;
    }
    case OUTER_CORNER: away = side; break;
    case INNER_CORNER: away = by_two<uint32_t>(0x8438e0, side, 3u); break;
    }
    if (which == MIDDLE && (away == SIDE_X || away == SIDE_Z || away == SIDE_BACK_X || away == SIDE_BACK_Z)) {
        x = away == SIDE_X || away == SIDE_BACK_Z ? x - OFF_CORNER : x + OFF_CORNER;
        z = away == SIDE_X || away == SIDE_Z ? z + OFF_CORNER : z - OFF_CORNER;
    }
    *to = {kept(x), kept(y), kept(z)};
}

// ---- 0x998ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall exit_arrow_drawn(uint8_t *self, void *attraction, uint32_t which, uint32_t colour) {   // a dot and a line up; the one that is chosen longer, with a head
    g_repeats_zzzzzzj++;
    enum : uint32_t { DOTS = 0x10ff9c4, CHOSEN_REF = 0x1bc, CHOSEN = 0x1cc, EYE = 0x1d0, AHEAD = 0x1e0, CHOSEN_COLOUR = 0x10f0d38, HALF_TURN = 0x40490fdb };
    constexpr float SMALL = 0.0500000007f, LONG = 3, HEAD = 0.25f;
    struct Four { float x, y, z, w; };
    if (!attraction) return;
    Matrix room;
    const Matrix &pose = *tell<const Matrix *>(0x82ddb0, attraction, &room, which, 1u);
    const Place place = pose.place(), way = pose.row(1);
    const Place &eye = in<Place>(self, EYE), &ahead = in<Place>(self, AHEAD);
    const float off_x = kept((Exact)place.x - eye.x);
    const float size = kept((((Exact)place.z - eye.z) * ahead.z + ((Exact)place.y - eye.y) * ahead.y + (Exact)off_x * ahead.x) * SMALL);
    for (int i = 0; i < 2; i++) {
        const Place up = {0, 1, 0};
        const Four front = {0, 0, 1, 1};
        tell(0x409370, at<void *>(DOTS), &place, size, size, colour, &up, &front);
    }
    const auto line = [&](const Place &from, const Place &to) { tell(0x481620, called<void *>(0x481560), &from, &to, colour, colour); };
    void *const its = find_interface(in<uint8_t *>(self, CHOSEN_REF), (const int32_t *)ATTRACTION);
    const bool is_chosen = its == attraction && in(self, CHOSEN) == which;
    if (is_chosen) colour = at(CHOSEN_COLOUR);
    const float times = is_chosen ? LONG : 1;
    const Place tip = {kept((Exact)way.x * times + place.x), kept((Exact)kept((Exact)way.y * times) + place.y), kept((Exact)kept((Exact)way.z * times) + place.z)};
    line(place, tip);
    if (!is_chosen) return;
    // square to the line, by way of one that is square to it and to the first axis
    const Exact a = (Exact)way.y * 0.0f - (Exact)way.z * 0.0f, none = (Exact)way.x * 0.0f, c = none - way.y;
    const float b = kept((Exact)way.z - none);
    const float x = kept((Exact)b * way.z - c * way.y), y = kept(c * way.x - (Exact)way.z * a), z = kept((Exact)way.y * a - (Exact)b * way.x);
    const Exact length = root(((Exact)z * z + (Exact)y * y) + (Exact)x * x);
    Exact to_x = 0, to_y = 0;
    float to_z = 1;
    if (length != 0) {
        const float scale = kept(1.0f / length);
        to_x = (Exact)scale * x, to_y = (Exact)y * scale, to_z = kept((Exact)z * scale);
    }
    Place off = {kept((Exact)kept(to_x + way.x) * HEAD), kept((to_y + way.y) * HEAD), kept(((Exact)to_z + way.z) * HEAD)};
    const auto head = [&] { line(tip, {kept((Exact)tip.x - off.x), kept((Exact)tip.y - off.y), kept((Exact)tip.z - off.z)}); };
    head();
    tell(0xbfb0b0, &off, &way, (uint32_t)HALF_TURN);
    head();
}

// ---- 0x65a870 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall card_mark_put(uint8_t *self, void *mark, uint32_t which) {   // (drawn on a card of nineteen squares each way)
    g_repeats_zzzzzzj++;
    enum : uint32_t { MANY = 0x168, MOST = 3 };
    struct Spot { float x, y, size; };
    static constexpr Spot SPOTS[][MOST] = {
        {{7.52631569f, 6.15789509f, 13}},
        {{2.73684216f, 7.52631569f, 10.9473686f}, {15.7368422f, 7.52631569f, 10.9473686f}},
        {{6.15789509f, 6.15789509f, 8.21052647f}, {10.2631578f, 15.7368422f, 8.21052647f}, {15.0526314f, 6.15789509f, 8.21052647f}}};
    constexpr float HALF_CARD = 13.6842108f;
    const float x = kept(wide(self) * 0.5f - HALF_CARD), y = kept(high(self) * 0.5f - HALF_CARD);
    const uint32_t many = in(self, MANY);
    if (many - 1 >= MOST || which >= many) return hidden(mark);
    const Spot &spot = SPOTS[many - 1][which];
    const Exact left = (Exact)x + spot.x, top = (Exact)y + spot.y;
    put_and_shown(mark, left, top, left + spot.size, top + spot.size);
}

// ---- 0x8189b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall passengers_found(uint8_t *self, void *from) {   // for each of nine places one, who sits on all four sides or on two
    g_repeats_zzzzzzj++;
    enum : uint32_t { ALL = 0x70, ONLY_TWO = 0x78, PLACES = 0x6c, EACH = 0x2c, SIDES = 4, KEPT_REFERENCE = 0xf75b08, WHO = 0x130b540 };
    constexpr float A_NINTH = 0.111111112f;
    struct Wanted { uint32_t reference[5]; void *object; uint8_t is_kept; int32_t side; };
    static_assert(sizeof(Wanted) == 0x20);
    tell(0x816100, self, from);
    in<int32_t>(self, ONLY_TWO) = any() % 2;
    const int32_t many = whole(-below(-kept((Exact)in<int32_t>(from, PLACES) * A_NINTH)));
    tell(0x818480, self + ALL, many);
    for (int32_t i = 0; i < many; i++) {
        void *const who = of<void *>(0x81f040, from);
        kept_where(KEPT_REFERENCE, who, 0x8156c0, [=] { return in<uint8_t *>(self, ALL) + i * EACH; });
        for (int32_t side = 0; side < (int32_t)SIDES; side++) {
            if (in(self, ONLY_TWO) == 1 && !(side & 1)) continue;
            Wanted wanted;
            in_place::reference_to(wanted.reference, nullptr);
            wanted.reference[0] = KEPT_REFERENCE;
            wanted.object = nullptr, wanted.is_kept = 1, wanted.side = -1;
            kept_where(KEPT_REFERENCE, who, 0x8156c0, [&] { return &wanted; });
            wanted.side = side;
            void *const its = other<WHO>(&wanted, 0);
            tell(0x8211f0, its, wanted.side, side, self, 0u, 1u);
            reference_ended(wanted.reference);
        }
    }
}

// ---- 0x963910 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__cdecl water_drop_pictures_made() {   // many small ones out of noise, half as large; how clear they are on its own; both kept in files as well
    g_repeats_zzzzzzj++;
    enum : uint32_t { SIDE = 0x200, HALF = 0x100, HOW = 2, SEED = 0xf, GREY = 0x7f7f7f, CLEAR = 0xff000000, NAME = 0xf7e4a8, CLEAR_NAME = 0xf7e490, LOCKED = 0x18, UNLOCKED = 0x1c, MADE_SMALLER = 0x20 };
    constexpr float PART = 0.00390625f, QUARTER = 0.25f, FULL = 255;
    uint32_t *const noise = (uint32_t *)room_for_many(SIDE * SIDE * sizeof(uint32_t));
    memset(noise, 0, SIDE * SIDE * sizeof(uint32_t));
    const int32_t seed_before = any();
    const auto seeded = [](uint32_t seed) { of(0x475170, (void *)seed); };
    const auto noise_made = [=](uint32_t left, uint32_t right, float strength) {
        seeded(SEED);
        by_two<void>(0x962c90, (uintptr_t)noise, SIDE, 2u, 0x180u, (uint32_t)SIDE, left, right, 4u, 0.600000024f, strength, 1.60000002f);
    };
    noise_made(0, 0x80, 0);
    noise_made(0x80, 0x100, 1);
    const auto greyed = [](uint32_t *from, uint32_t many) {
        for (uint32_t i = 0; i < many; i++) from[i] = (from[i] & (CLEAR | GREY)) | GREY;
    };
    for (uint32_t z = 0; z < SIDE; z++) {
        uint32_t *const row = noise + z * SIDE;
        for (uint32_t x = 0; x <= 0x80; x++) row[HALF + x] = row[x] << 24;   // (how bright it is there, as how clear it is here)
        greyed(row, 0x180);
    }
    for (uint32_t z = 0; z < HALF; z++) greyed(noise + z * SIDE + 0x180, 0x80);
    seeded((uint32_t)seed_before);
    void *const picture = by_two<void *>(0xbfacb0, HOW, HALF, (uint32_t)HALF, 0u, 0u, 1u);
    uint32_t held[4];
    uint32_t *const to = in<uint32_t *>(ask<void *>(picture, LOCKED, held, 0u, 0u, 0u), 4);
    uint32_t *const clear = (uint32_t *)room_for_many(HALF * HALF * sizeof(uint32_t));
    for (uint32_t z = 0; z < HALF; z++)
        for (uint32_t x = 0; x < HALF; x++) {
            Exact red = 0;
            float green = 0, blue = 0, seen = 0;
            for (uint32_t i = 0; i < 4; i++) {
                const uint32_t its = noise[(z * 2 + i / 2) * SIDE + x * 2 + i % 2];
                const auto part = [its](uint32_t bits) { return (Exact)(int32_t)(its >> bits & 0xff) * PART; };
                red += part(16);
                green = kept((Exact)green + kept(part(8))), blue = kept((Exact)blue + kept(part(0))), seen = kept((Exact)seen + kept(part(24)));
            }
            red *= QUARTER, green = kept((Exact)green * QUARTER), blue = kept((Exact)blue * QUARTER);
            const Exact its_seen = (Exact)seen * QUARTER;
            const auto byte_of = [](Exact v) { return (uint32_t)whole(v * FULL); };
            to[z * HALF + x] = ((byte_of(its_seen) << 8 | byte_of(red)) << 8 | byte_of(green)) << 8 | byte_of(blue);
            const uint32_t grey = byte_of(kept(its_seen));
            clear[z * HALF + x] = ((grey << 8 | grey) << 8 | grey) << 8 | grey;
        }
    char name[0x80];
    const auto written = [&](uint32_t *its, uint32_t file) {
        ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(name, words(file));
        by_two<void>(0x95f3d0, (uintptr_t)its, HALF, name);
    };
    written(to, NAME);
    written(clear, CLEAR_NAME);
    freed(clear);
    ask(picture, UNLOCKED);
    ask(picture, MADE_SMALLER, 0u);
    return picture;
}

// ---- 0x759280 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall liking_weighed(uint8_t *self, void *of_what, uint32_t how) {   // six numbers: how much one likes a ride, or anything
    g_repeats_zzzzzzj++;
    enum : uint32_t { NAUSEA_LIKED = 0x40c, HUNGRY = 0x410, MOST = 0x438, LEAST = 0x43c, BRAVE = 0x440, STARS = 0x498, EXCITES = 0x234, SCARES = 0x238, IS_KNOWN = 0x24c, ANYTHING = 0, A_RIDE = 1 };
    enum : uint32_t { ALWAYS, GOOD, MIDDLE, LOW, HIGH, OVER, MANY };
    float its[MANY] = {0.5f};
    if (how == ANYTHING) {
        its[GOOD] = kept((Exact)(int32_t)self[STARS] * 0.200000003f);
        const float liked = in<float>(self, NAUSEA_LIKED), hungry = in<float>(self, HUNGRY);
        const auto twice = [](Exact v) { return kept(v + v); };
        if (liked < 0.5f) its[LOW] = twice(0.5f - (Exact)liked);
        else if (liked != 0) its[MIDDLE] = twice((Exact)liked - 0.5f);
        if (hungry > 0.5f) its[OVER] = twice((Exact)hungry - 0.5f);
    } else if (how == A_RIDE) {
        const bool is_known = ((uint8_t *)of_what)[IS_KNOWN] != 0;
        const float excites = is_known ? in<float>(of_what, EXCITES) : 10, scares = is_known ? in<float>(of_what, SCARES) : 0;
        const float most = in<float>(self, MOST), least = in<float>(self, LEAST);
        const Exact quarter = ((Exact)most - least) * 0.25f;
        const float low = kept(quarter + least), high = kept((Exact)most - quarter);
        if (excites < low) {
            const Exact part = 1.0f - ((Exact)excites - least) / quarter;
            its[LOW] = kept(part), its[GOOD] = kept(part * part);
        }
        if (excites > high) its[HIGH] = kept(1.0f - ((Exact)most - excites) / quarter);
        if (excites > low && excites < high) {
            const Exact over = (Exact)excites - low;
            its[MIDDLE] = kept(over > 1.0f ? (Exact)high - excites : over);
        }
        const Exact brave = in<int32_t>(self, BRAVE), may_be = brave + brave + 2.0f;
        if (scares > may_be) its[OVER] = kept((scares - may_be) * 0.5f);
    } else {
        tell(0x7c3610, self, of_what, how);
        return;
    }
    tell(0x7c34f0, self, its);
}

// ---- 0x81f5c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact tangent(Exact v) {
    Exact one, its;
    __asm__("fptan" : "=t"(one), "=u"(its) : "0"(v));
    return its;
}
void __fastcall nozzles_found(uint8_t *self) {   // four bones, each at the corner where it is; how fast water must leave to get from one to the next, once
    g_repeats_zzzzzzj++;
    enum : uint32_t { ALL = 0x64, X = 0x120, Z = 0x128, SKELETON = 0x84, NAME = 0xf76330, MANY = 4, POSE_OF = 8, PULLS = 0x130b4fc, IS_KNOWN = 0x130b4e8, APART = 0x130b4d8, HIGH_SPEED = 0x130b4d4, HIGH_TIME = 0x130b4e4, LONG_SPEED = 0x130b4e0, LONG_TIME = 0x130b4dc };
    static constexpr uint32_t CORNERS[] = {0xf7632c, 0xf76328, 0xf76320, 0xf76324};
    constexpr double HIGH_ANGLE = 0.8796459436416626, LONG_ANGLE = 1.7592918872833252;
    struct Bone { uint32_t its, unknown[2]; };
    void *const place = of<void *>(0x833850, self);
    const float z = in<float>(place, Z), x = in<float>(place, X);
    const auto skeleton = [self] { return in<uint8_t *>(of<void *>(0x833850, self), SKELETON) + 8; };
    uint8_t *const bones = skeleton();
    for (uint32_t i = 0; i < MANY; i++) {
        Text name(wide_text(words(NAME)));
        const char *const corner = words(CORNERS[i]);
        uint32_t letters = 0;
        while (corner[letters]) letters++;
        tell(0xbcffe0, &name.block, name.block->length + letters + 1);
        uint16_t *const to = name.block->wide + name.block->length;
        for (uint32_t k = 0; k < letters; k++) to[k] = (uint8_t)corner[k];
        to[letters] = 0;
        name.block->length += letters;
        const uint32_t bone = ask(bones, 0, &name.block);
        Matrix room;
        const Place &there = ask<const Matrix *>(bones, POSE_OF, &room, bone)->place();
        int32_t which = -1;   // (one just in the middle is put before them all, as the game does)
        if (there.x < x) which = there.z < z ? 3 : there.z > z ? 0 : -1;
        else if (there.x > x) which = there.z < z ? 2 : there.z > z ? 1 : -1;
        in<Bone *>(self, ALL)[which].its = bone;
    }
    if (at<float>(IS_KNOWN) != 0) return;
    const auto pose_of = [&](uint32_t which) {
        uint8_t *const its_bones = skeleton();
        Matrix pose;
        ask(its_bones, POSE_OF, &pose, in<const Bone *>(self, ALL)[which].its);
        return pose;
    };
    const Matrix first = pose_of(0), second = pose_of(1);
    const Place &from = second.place(), &to = first.place();
    at<float>(IS_KNOWN) = 1;
    const Exact off_x = (Exact)to.x - from.x, off_y = (Exact)to.y - from.y, off_z = (Exact)to.z - from.z;
    const float apart = at<float>(APART) = kept(root((off_z * off_z + off_y * off_y) + off_x * off_x));
    const float pulls = at<float>(PULLS);
    const Exact half = tangent(HIGH_ANGLE) * apart;
    const Exact high = root((half + half) / pulls);
    at<float>(HIGH_SPEED) = kept(high), at<float>(HIGH_TIME) = kept(high * 0.5f);
    const Exact far_speed = root((Exact)pulls * apart / sine(LONG_ANGLE));
    const float far_kept = at<float>(LONG_SPEED) = kept(far_speed);
    at<float>(LONG_TIME) = kept(far_speed * far_kept);
}

// ---- 0x678310 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall looked_at_closely(uint8_t *self) {   // a part of a picture, as near as one looks, round where one looks
    g_repeats_zzzzzzj++;
    enum : uint32_t { PICTURE = 0xe4, SIZE_X = 0xe8, SIZE_Y = 0xec, AT_X = 0xf0, AT_Y = 0xf4, PART = 0xf8 };
    constexpr float FRAME = 2;
    const auto held = [](float &its, auto most) {
        if (its < 0) its = 0;
        if (most() < its) its = kept(most());
    };
    held(in<float>(self, AT_X), [self] { return wide(self); });
    held(in<float>(self, AT_Y), [self] { return high(self); });
    if (void *const picture = in<void *>(self, PICTURE)) {
        const Rect where = {FRAME, FRAME, kept(wide(self) - FRAME), kept(high(self) - FRAME)};
        const float size_x = in<float>(self, SIZE_X), size_y = in<float>(self, SIZE_Y), part = in<float>(self, PART);
        const float half_wide = kept(wide(self) * 0.5f);
        const Exact half_high = high(self) * 0.5f, each = 1.0f / wide(self);
        const float left_over = kept(1.0f - (Exact)part), off_y = kept((Exact)in<float>(self, AT_Y) - half_high);
        const Exact aside = ((Exact)in<float>(self, AT_X) - half_wide) * left_over, down = -((Exact)off_y * left_over);
        const Exact x = (Exact)kept(aside * each) * size_x + (Exact)size_x * 0.5f;
        const Exact y = (Exact)kept((Exact)size_y * 0.5f) + kept(down * each * size_x);
        const float part_wide = kept((Exact)kept((Exact)half_wide * each) * part);
        const float across = kept((Exact)part_wide * size_x);
        const Exact up = half_high * each * part * size_x;
        const Rect of_it = {kept(x - across), kept(up + y), kept((Exact)across + x), kept(y - up)};
        tell(0x6950b0, called<void *>(0x402f70), &where, picture, &of_it, 0u, 0u);
    }
    of(0x6ace50, self);
}

// ---- 0x8195d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall nearest_mender(const Place *from, uint32_t how, float reach, float work, void *where) {   // one who has nothing to do, with room for so much work, by the way that there is
    g_repeats_zzzzzzj++;
    enum : uint32_t { ALL = 0x130b420, ALL_END = 0x130b424, ALL_BEGIN = 0x130b430, FIRST = 0x130b438, LAST = 0x130b43c, BUSY = 0x5c, MOST_WORK = 0x60, HAS_WORK = 0x64, PLACE = 0x120 };
    const Near around(from, reach);
    void *found = nullptr;
    int32_t nearest = Near::FARTHEST;
    if (at(ALL_END) == at(ALL_BEGIN)) return nullptr;
    for (void *const *its = at<void **>(ALL) + at<int32_t>(FIRST); its < at<void **>(ALL) + at<int32_t>(LAST); its++) {
        void *const one = *its;
        if (!one || in(one, BUSY)) continue;
        const float has = in<float>(one, HAS_WORK);
        if (!(work > 0 ? (Exact)work + has <= in<float>(one, MOST_WORK) : has > 0)) continue;
        const Bits place = in<Bits>(of<void *>(0x833850, one), PLACE);
        const void *const its_square = around.square_at(&place, where);
        if (!its_square) continue;
        const int32_t distance = around.far_to(its_square, how, 1, 0);
        if (distance < nearest) found = *its, nearest = distance;
        if (!nearest) return found;
    }
    return found;
}

// ---- 0xa88a60 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact __fastcall park_liked(uint8_t *self) {   // for all that there is, no more than for how many come; and how good the rides are
    g_repeats_zzzzzzj++;
    enum : uint32_t { GUESTS = 0x2c, RIDES = 0x90, RIDES_MANY = 0x94, REFERENCE_SIZE = 0x14, RIDE = 0x12f51b4, JUDGED = 0x1ac, HOW_GOOD = 0x18 };
    constexpr float A_FEW = 15, EACH = 10, MORE = 77, MUCH = 828;
    struct Counted { uint16_t at; float enough, first, last; };
    static constexpr Counted ALL[] = {{0x38, 50, 2, 6}, {0x3c, 50, 2, 8}, {0x6c, 50, 2, 4}, {0x74, 50, 2, 3}, {0x5c, 20, 1, 6}, {0x68, 20, 1, 15}, {0x64, 20, 1, 4}, {0x70, 5, 0, 10}, {0x60, 5, 0, 5}};
    const Exact guests = in<int32_t>(self, GUESTS);
    const Exact each = guests > A_FEW ? MUCH / (guests + MORE) + 1.0f : (Exact)EACH;
    const float most = kept(guests * each);
    float liked = 0;
    bool is_first = true;
    for (const Counted &one : ALL) {
        const Exact its = ((Exact(__stdcall *)(uint32_t, float, float, float))0xa88680)(in(self, one.at), one.enough, one.first, one.last);
        liked = kept(is_first ? its : its + liked);
        is_first = false;
    }
    if (liked > most) liked = most;
    float good = 0, many = 1;
    for (int32_t i = 0; i < in<int32_t>(self, RIDES_MANY); i++) {
        uint8_t *const ride = (uint8_t *)find_interface(in<uint8_t *>(in<uint8_t *>(self, RIDES) + i * REFERENCE_SIZE, 4), (const int32_t *)RIDE);
        if (!ride || !ask<uint8_t>(ride + JUDGED, 0)) continue;
        many = kept((Exact)many + 1.0f);
        good = kept(ask<Exact>(ride + JUDGED, HOW_GOOD) + good);
    }
    return ((Exact)good / many + liked) + most;
}

// ---- 0x7c59e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall free_place_found(uint8_t *self) {   // on any path where nothing stands, in a hundred tries
    g_repeats_zzzzzzj++;
    enum : uint32_t { POSE = 0x50, THINGS = 0x12f018c };
    enum : int32_t { TRIES = 100 };
    constexpr float AROUND = 0.5f, TALL = 2.5f;
    uint8_t *const grid = grid_known();
    const auto any_square = [grid] { return tell<void *>(0x71ef40, called<void *>(0x40a010), 0u, 0u, (uint32_t)(uint8_t)(grid[ACROSS] - 1), (uint32_t)(uint8_t)(grid[ALONG] - 1), 1u); };
    void *square = any_square();
    if (!square) return 0;
    Turn turn = turn_in(in<Matrix>(self, POSE));
    const Place ahead = {1, 0, 0}, up = {0, 1, 0};
    turn.square(&ahead, &up);
    turn.times = 0;
    for (int32_t left = TRIES; left > 0; left--) {
        Place middle;
        tell(0x726930, square, &middle);
        const Place least = {kept((Exact)middle.x - AROUND), middle.y, kept((Exact)middle.z - AROUND)};
        const Place most = {kept((Exact)middle.x + AROUND), kept((Exact)middle.y + TALL), kept((Exact)middle.z + AROUND)};
        if (!tell<uint8_t>(0x47e680, at<void *>(THINGS), &least, &most)) {
            Place room;
            in<Matrix>(self, POSE) = placed_at(turn, tell<const Place *>(0x726930, square, &room));
            return 1;
        }
        square = any_square();
        if (!square) return 0;
    }
    return 0;
}

// ---- 0xa16f30 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall flock_made(uint32_t which, int32_t x, int32_t z, void *ground) {   // over a square, when there is room; each flies with one of those before, on one side or the other
    g_repeats_zzzzzzj++;
    enum : uint32_t { HEIGHTS = 0x12f468c, HEIGHTS_WIDE = 8, KNOWN = 0x10, LOWEST = 0x20, HIGHEST = 0x28, IS_KNOWN = 0x20, KINDS = 0x10f1fc0, SIZE = 0x190 };
    enum : uint32_t { STATE = 0x68, STAGE = 0x6c, SINCE = 0x70, WHERE = 0xb0, GOAL = 0xf0, LEADS = 0x110, FOLLOWS = 0x12c, IS_WITH = 0x14c, QUICK = 0x15c, GLIDES = 0x100 };
    struct Kind { uint32_t unknown0; uint16_t unknown4; uint8_t unknown6[2]; uint32_t quick, turns; int32_t least, more; float size; };
    static_assert(sizeof(Kind) == 0x1c);
    uint8_t *const grid = grid_there();
    uint8_t *const heights = at(HEIGHTS) ? at<uint8_t *>(HEIGHTS) : called<uint8_t *>(0x494470);
    const int32_t square = in<int32_t>(heights, HEIGHTS_WIDE) * z + x;
    uint16_t &known = in<uint16_t *>(heights, KNOWN)[square];
    float &lowest = in<float *>(heights, LOWEST)[square], &highest = in<float *>(heights, HIGHEST)[square];
    if (!(known & IS_KNOWN)) {
        known |= IS_KNOWN;
        tell(0x492cd0, heights, x, z, &lowest, &highest);
    }
    const float low = lowest, high = highest;
    if (low > high) return 0;
    const Exact room = (Exact)high - low;
    const float room_kept = kept(room);
    const Kind &kind = (&at<Kind>(KINDS))[which];
    if (!(room > (Exact)kind.size + kind.size)) return 0;
    const int32_t many = any() % kind.more + kind.least;
    if (many < 1) return 0;
    const Place place = {kept(((Exact)x + 0.5f) * in<float>(grid, WIDE) + in<float>(grid, LEFT)), kept((Exact)room_kept * 0.5f + low), kept(((Exact)z + 0.5f) * in<float>(grid, DEEP) + in<float>(grid, FRONT))};
    const auto made = [which] { return (uint8_t *)made_new(SIZE, 0xa154d0, 0u, 0u, 0u, which); };
    const auto set_off = [&](uint8_t *gull) { tell(0xa19d30, gull, kind.quick, kind.turns, (uint32_t)((const uint8_t *)&kind)[5], kind.size); };
    const Bits &where = (const Bits &)place;
    uint8_t *const first = made();
    in(first, STATE) = GLIDES, in(first, STAGE) = in(first, SINCE) = 0;
    in<Bits>(first, WHERE) = where;
    made_known(first);
    first[IS_WITH] = 1;
    in<Bits>(first, GOAL) = where;
    set_off(first);
    in(first, QUICK) = kind.quick;
    tell(0xa16210, first, ground);
    uint8_t *left = first, *right = first;
    const auto joined = [](uint8_t *link, uint8_t *to) {
        uint32_t reference[8];
        tell(0xa15390, reference, to);
        tell(0xa14b70, link, reference);
        reference_gone(reference, 0);
    };
    for (int32_t i = many - 1; i > 0; i--) {
        uint8_t *const gull = made();
        const bool is_left = luck() < 0.5f;
        uint8_t *&last = is_left ? left : right;
        joined(gull + (is_left ? FOLLOWS : LEADS), last);
        joined(last + (is_left ? LEADS : FOLLOWS), gull);
        of(is_left ? 0xa14ef0 : 0xa14d90, gull);
        last = gull;
        in<Bits>(gull, WHERE) = where;
        made_known(gull);
        set_off(gull);
        in(gull, QUICK) = kind.quick;
    }
    return many;
}

// ---- 0x948220 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall water_level_put(uint8_t *self, uint32_t whose, float level, uint32_t *is_in_use, uint32_t how) {   // when nobody and nothing would be under it
    g_repeats_zzzzzzj++;
    enum : uint32_t { EACH_LEVEL = 0x1106d08, MANY = 0x58, CELLS = 0x5c, KEY = 0x60, BOATS = 0x64, BOATS_END = 0x68, BOATS_BEGIN = 0x74, BOATS_FIRST = 0x7c, BOATS_LAST = 0x80, IS_USED = 0x38, OTHERS = 0x13ceee8 };
    struct Half { uint32_t unknown0; void *pool; uint32_t unknown8, key, how, unknown14; };
    static_assert(sizeof(Half) == 0x18);
    struct Finder {   // what stands at a square that is lower
        alignas(8) uint8_t words[0x540];
        Finder(uint32_t x, uint32_t z, float height) { tell(0x93d340, this, x, z, height); }
        Finder(const Finder &) = delete;
        ~Finder() { of(0x4882d0, this); }
        bool has_found() const { return words[0x132] != 0; }
    };
    const int32_t steps = whole(-below(-kept((Exact)at<float>(EACH_LEVEL) * level)));
    const float height = (float)steps;
    *is_in_use = 0;
    if (!tell(0x942a70, self, whose, height, 0u)) return nullptr;
    if (in(self, BOATS_END) != in(self, BOATS_BEGIN)) {
        void *const *const boats = in<void **>(self, BOATS);
        bool is_any_used = false;
        for (void *const *boat = boats + in<int32_t>(self, BOATS_FIRST); boat < boats + in<int32_t>(self, BOATS_LAST); boat++)
            if (*boat && in(*boat, IS_USED)) is_any_used = true;
        if (is_any_used) {
            const Half *const cells = in<const Half *>(self, CELLS), *const end = cells + (uint32_t)self[MANY + 1] * self[MANY] * 2;
            for (const Half *half = cells; half < end; half++) {
                if (half->key != in(self, KEY) || half->how == 1 || !half->pool || !of<uint8_t>(0x90c240, half->pool)) continue;
                *is_in_use = 1;
                return nullptr;
            }
        }
    }
    void *const ways = looker();
    if (!at(PEOPLE))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    void *const people = at<void *>(PEOPLE), *const others = at<void *>(OTHERS);
    const auto is_free = [&](uint32_t x, uint32_t z) {
        enum : uint32_t { ITS_PEOPLE = 0x28 };
        Finder finder(x, z, height);
        tell(0x48c620, ways, x, z, &finder);
        if (finder.has_found()) return false;
        tell(0x7bb530, people, x, z, finder.words + ITS_PEOPLE);
        if (finder.has_found()) return false;
        struct { uint32_t table, unknown[0x40], none; uint8_t is_found; uint32_t how; } animals;
        animals.table = 0xf7e1e0, animals.none = 0, animals.is_found = 0, animals.how = 2;
        tell(0xb758e0, others, x, z, &animals);
        return !animals.is_found;
    };
    const Half *half = in<const Half *>(self, CELLS);
    for (uint32_t z = 0; z < self[MANY + 1]; z++)
        for (uint32_t x = 0; x < self[MANY]; x++, half += 2) {
            const auto is_its = [self](const Half &its) { return its.key == in(self, KEY) && its.how != 1; };
            if ((is_its(half[0]) || is_its(half[1])) && !is_free(x, z)) return nullptr;
        }
    if (!of<uint8_t>(0x9455c0, self)) return nullptr;
    return tell<void *>(0x943360, self, height, how);
}

// ---- 0x91ba70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall spray_strips_made(uint8_t *self) {   // along the water's edge, from one row of points to the next, as fine as the detail that is chosen
    g_repeats_zzzzzzj++;
    enum : uint32_t { CHOICES = 0x133a174, DETAIL = 0x310, WORLD = 0x133a380, FEWER = 0x10f0bec, FEW = 0x10f0bf0, FLAGS = 0x40, HAS_SPRAY = 0x80, IS_POOR = 0x40, HIGH = 0x104, ALL = 0x11c, ALL_MANY = 0x120, ROWS = 0x14c, ROWS_MANY = 0x154, POINTS_MANY = 0x158, DISTANCE = 0x320, NO_SPRAY = 1 };
    struct Point { float x; uint32_t unknown; float z, unknownc; };
    struct Line { const Point *points; uint32_t unknown[5]; };
    constexpr float NEAR_BY = 16;
    if (!(in(self, FLAGS) & HAS_SPRAY)) return;
    if (in(one_of(CHOICES, 0x3f0, 0x9288f0), DETAIL) == NO_SPRAY) {
        if (!in(self, ALL_MANY)) return;
        if (void *const all = in<void *>(self, ALL)) freed(all);
        in(self, ALL) = in(self, ALL_MANY) = 0;
        return;
    }
    const auto is_poor = [self] { return (in(self, FLAGS) & IS_POOR) != 0; };
    tell(0x417c20, self + ALL, is_poor() ? at<int32_t>(FEW) : in<int32_t>(self, ROWS_MANY) - at<int32_t>(FEWER) - 1);
    if (!in(self, ALL_MANY)) return;
    const int32_t last_point = in<int32_t>(self, POINTS_MANY) - 1;
    void *const world = at<void *>(WORLD);
    float size = 0.200000003f, slow = 2.5f, quick = 5;
    int32_t *const rows = (int32_t *)room_for_many(in(self, ROWS_MANY) * sizeof(int32_t));
    int32_t many = 0;
    if (is_poor()) {
        rows[0] = 0, rows[1] = at<int32_t>(FEWER), rows[2] = in<int32_t>(self, ROWS_MANY) - 1;
        size = 0.100000001f, slow = 1, quick = 3;
        many = 3;
    } else
        for (int32_t i = 0; i < in<int32_t>(self, ROWS_MANY); i++) {   // (without those next to the first and the last)
            const int32_t all = in<int32_t>(self, ROWS_MANY), fewer = at<int32_t>(FEWER);
            if ((i <= 0 || i >= fewer) && (i >= all - 1 || i < all - fewer)) rows[many++] = i;
        }
    if (!is_poor() && in<float>(self, DISTANCE) < NEAR_BY) {
        const Exact part = ((Exact)in<float>(self, DISTANCE) - 8.0f) * 0.125f;
        const auto nearer = [part](float &its, float least) { its = kept(((Exact)its - least) * part + least); };
        nearer(size, 0.200000003f), nearer(quick, 2), nearer(slow, 0.5f);
    }
    for (int32_t i = 0; i < many - 1; i++) {
        const Place still = {0, 0, 0};
        void *&strip = in<void **>(self, ALL)[i];
        strip = tell<void *>(0x950e10, world, 8u, size, quick, slow, 1.0f, 1.0f, 0u, 0u, 0u, &still, 0.5f, -0.0500000007f, 0u, 0.150000006f, 1.99999999e+30f, 0u, 0u);
        const auto end_of = [=](int32_t row) {
            const Point &its = in<const Line *>(self, ROWS)[row].points[last_point];
            return Place{its.x, in<float>(self, HIGH), its.z};
        };
        const Place to = end_of(rows[i + 1]), from = end_of(rows[i]);
        tell(0x94de10, world, strip, &from, &to);
    }
    if (rows) freed(rows);
}

// ---- 0x8da280 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall strewn_around(uint8_t *self, uint8_t *thing, float left, float front, float right, float back, void *ground) {   // ten times something small, not under it, not where it is steep, not under water
    g_repeats_zzzzzzj++;
    enum : uint32_t { WATER = 0x133a270, X = 0x120, Z = 0x128, LOOKS = 0x9c, KINDS = 0x48, KINDS_MANY = 0x50, KINDS_ALL = 0x54, IS_COUNTRY = 0x14, IS_SHADED = 0x15, MANY = 0, ROOM = 4, ALL = 8, TRIES = 10 };
    enum : uint32_t { WHAT = 0x10, SHOWN = 0x24, HOLDER = 0x28, FLAGS = 0x14, HAS_SHADE = 1, IS_STILL = 2 };
    constexpr float QUARTER = 0.25f, FULL_TURN = 6.28318548f, STEEP = 0.850000024f;
    if (in<uint8_t *>(thing, LOOKS)[7] & 1) return;
    void *const water = one_of(WATER, 0x178, 0x947720);
    void *const kinds = of<void *>(0x841750, water);
    const float around = kept(root((((Exact)back - front) + ((Exact)right - left)) * QUARTER));
    void *const holder = of<void *>(0x8277a0, thing);
    for (uint32_t tries = TRIES; tries; tries--) {
        const Exact far_root = luck() * around;
        const float far_it_is = kept(far_root * far_root);
        const Exact angle = luck() * FULL_TURN;
        const float middle_x = in<float>(thing, X), middle_z = in<float>(thing, Z);
        const float across = kept(cosine(angle));
        const float z = kept(sine(angle) * far_it_is + middle_z);
        const Exact x_there = (Exact)across * far_it_is + middle_x;
        const float x = kept(x_there);
        if (!(x_there < left) && !(x > right) && !(z < front) && !(z > back)) continue;
        struct { Place its; uint32_t none; } up;
        up.none = NO_NUMBER;
        const float y = kept(tell<Exact>(0x8f6760, ground, x, z, &up));
        if (!(up.its.y > STEEP)) continue;
        float surface;
        if (tell<uint8_t>(0x93e7d0, water, x, z, &surface, 0u) && !(surface < y)) continue;
        const Place place = {x, y, z};
        Matrix pose = UNMOVED;
        pose.bits() = (const Bits &)place;
        if (in<int32_t>(self, MANY) >= in<int32_t>(self, ROOM)) {
            in(self, ROOM) *= 2;
            void **const larger = (void **)room_for_many(in(self, ROOM) * sizeof(void *));
            for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) larger[i] = in<void **>(self, ALL)[i];
            freed(in<void *>(self, ALL));
            in<void **>(self, ALL) = larger;
        }
        void *const room = memory(0x40);
        uint8_t *const one = room ? of<uint8_t *>(0x8da110, room) : nullptr;
        in<void **>(self, ALL)[in<int32_t>(self, MANY)] = one;
        in(self, MANY)++;
        in<Place>(one, 0) = place;
        refers_to(one + WHAT, thing);
        refers_to(one + HOLDER, holder);
        tell(0x8826f0, holder, 1u);
        int32_t which = self[IS_COUNTRY] != 0;
        tell(0x840070, kinds, in<void *>(thing, LOOKS), &which);
        const auto shown = [=] {
            void *const its_room = memory(0x190);
            if (!its_room) return (uint8_t *)nullptr;
            void *const looks = in<void *>(thing, LOOKS);
            const uint32_t *const all = in<const uint32_t *>(looks, KINDS_ALL);
            return tell<uint8_t *>(0x86d3a0, its_room, all[which < in<int32_t>(looks, KINDS_MANY) ? which : 0], in(looks, KINDS), 0u, 0u, 0u, 0u, 0u);
        }();
        in<uint8_t *>(one, SHOWN) = shown;
        if (!(in(shown, FLAGS) & IS_STILL)) {
            in(shown, FLAGS) |= IS_STILL;
            of(0x8656e0, shown);
        }
        tell(0x869400, in<void *>(one, SHOWN), &pose);
        uint8_t *const its = in<uint8_t *>(one, SHOWN);
        const uint8_t is_shaded = self[IS_SHADED];
        if (is_shaded != (its[FLAGS] & HAS_SHADE)) tell(0x861050, its, (uint32_t)is_shaded);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xab23c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x57, 0x8d, 0x44};
REWRITE("RepeatsZZZZZZJ::PoolTileSpot", 0xab23c0, first_0xab23c0, (&pool_tile_spot), &g_repeats_zzzzzzj);
static const uint8_t first_0x998ef0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZJ::ExitArrowDrawn", 0x998ef0, first_0x998ef0, (&exit_arrow_drawn), &g_repeats_zzzzzzj);
static const uint8_t first_0x65a870[] = {0x83, 0xec, 0x10, 0xd9, 0x81, 0x84, 0x00, 0x00, 0x00, 0xd8, 0x61, 0x7c, 0xd8, 0x0d};
REWRITE("RepeatsZZZZZZJ::CardMarkPut", 0x65a870, first_0x65a870, (&card_mark_put), &g_repeats_zzzzzzj);
static const uint8_t first_0x8189b0[] = {0x6a, 0xff, 0x68, 0xf8, 0xd8, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZJ::PassengersFound", 0x8189b0, first_0x8189b0, (&passengers_found), &g_repeats_zzzzzzj);
static const uint8_t first_0x963910[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x81, 0xec, 0xdc, 0x00, 0x00, 0x00, 0xa1, 0x34};
REWRITE("RepeatsZZZZZZJ::WaterDropPicturesMade", 0x963910, first_0x963910, (&water_drop_pictures_made), &g_repeats_zzzzzzj);
static const uint8_t first_0x759280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x40, 0x8b, 0x55, 0x0c, 0x8b, 0xc2};
REWRITE("RepeatsZZZZZZJ::LikingWeighed", 0x759280, first_0x759280, (&liking_weighed), &g_repeats_zzzzzzj);
static const uint8_t first_0x81f5c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x99, 0xe4, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZJ::NozzlesFound", 0x81f5c0, first_0x81f5c0, (&nozzles_found), &g_repeats_zzzzzzj);
static const uint8_t first_0x678310[] = {0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0xf0, 0x00, 0x00, 0x00, 0x33, 0xc9};
REWRITE("RepeatsZZZZZZJ::LookedAtClosely", 0x678310, first_0x678310, (&looked_at_closely), &g_repeats_zzzzzzj);
static const uint8_t first_0x8195d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf9, 0xda, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZJ::NearestMender", 0x8195d0, first_0x8195d0, (&nearest_mender), &g_repeats_zzzzzzj);
static const uint8_t first_0xa88a60[] = {0x83, 0xec, 0x10, 0x55, 0x56, 0x8b, 0xf1, 0xdb, 0x46, 0x2c, 0xd9, 0x05, 0xf4, 0x75};
REWRITE("RepeatsZZZZZZJ::ParkLiked", 0xa88a60, first_0xa88a60, (&park_liked), &g_repeats_zzzzzzj);
static const uint8_t first_0x7c59e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZJ::FreePlaceFound", 0x7c59e0, first_0x7c59e0, (&free_place_found), &g_repeats_zzzzzzj);
static const uint8_t first_0xa16f30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x5a, 0xa0, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZZZZJ::FlockMade", 0xa16f30, first_0xa16f30, (&flock_made), &g_repeats_zzzzzzj);
static const uint8_t first_0x948220[] = {0x6a, 0xff, 0x68, 0x87, 0xb0, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZJ::WaterLevelPut", 0x948220, first_0x948220, (&water_level_put), &g_repeats_zzzzzzj);
static const uint8_t first_0x91ba70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x43, 0x94, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZJ::SprayStripsMade", 0x91ba70, first_0x91ba70, (&spray_strips_made), &g_repeats_zzzzzzj);
static const uint8_t first_0x8da280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xda, 0x7e, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZJ::StrewnAround", 0x8da280, first_0x8da280, (&strewn_around), &g_repeats_zzzzzzj);
