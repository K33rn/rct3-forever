// More of sums written out: what a camera sees of a line of points, where a bone and a moving part are, boxes and planes, a slope's curve,
// packed directions unpacked, and the colours things are painted in.
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zl;

constexpr float NONE = 3.4028234663852886e+38f;   // (what the game leaves in a number not used)
struct Point { float x, y, z; };
struct Turned { float row[3][4]; };

// ---- cameras ------------------------------------------------------------------------------------------------------------------------------
struct Camera {
    enum : uint32_t { LENS = 0xe0, NEAREST = 0x188, STATE = 0x1a4 };
    enum : uint8_t { IS_OLD = 1 };
    static const Matrix4 &lens(uint8_t *camera) { return field<const Matrix4>(camera, LENS); }
    static const Matrix4 *view(uint8_t *camera, Matrix4 *room) {   // (from the world to it, brought up to date first)
        if (field<uint8_t>(camera, STATE) & IS_OLD) of(0xcd75c0, camera);
        return tell<const Matrix4 *>(0xcd78a0, camera, room);
    }
};

// ---- what is seen of a line of points -----------------------------------------------------------------------------------------------------
// The bounds on the screen of a line of points on the level, all at a height: a piece that goes behind the camera counts up to where it does.
struct Bounds {
    float low[2] = {1, 1}, high[2] = {-1, -1};
    void take(const float (&at)[2]) {
        for (int i = 0; i < 2; i++) {
            low[i] = at[i] > low[i] ? low[i] : at[i];
            high[i] = !(at[i] >= high[i]) ? high[i] : at[i];
        }
    }
};

// 0x93df70
void __stdcall line_on_screen(const float (*points)[2], uint32_t count, float height, uint8_t *camera, float *low_x, float *low_y, float *high_x, float *high_y) {
    g_repeats_zl++;
    static constexpr const char *ORDERS[4][3] = {{"3210", "2013", "3120"}, {"3120", "0321", "3210"}, {"2013", "3210", "0321"}, {"3021", "1032", "3210"}};
    enum { ACROSS, UP, AWAY, NUMBERS };
    if (!count) return;
    const float nearest = kept((Exact)field<float>(camera, Camera::NEAREST) * 0.5f), over_nearest = kept(1.0f / (Exact)nearest);
    Matrix4 room;
    const Matrix4 &view = *Camera::view(camera, &room), &lens = Camera::lens(camera);
    float seen[4][NUMBERS];
    for (int r = 0; r < 4; r++)
        for (int n = 0; n < NUMBERS; n++) {
            const Exact sum = row_by(view.m[r], lens, n == AWAY ? 3 : n, ORDERS[r][n]);
            seen[r][n] = r != 1 ? kept(sum) : n == AWAY ? kept((Exact)kept(sum) * height) : kept(sum * height);
        }
    const auto number = [&](uint32_t i, int n) { return (((Exact)seen[0][n] * points[i][0] + (Exact)seen[2][n] * points[i][1]) + seen[3][n]) + seen[1][n]; };
    float last[NUMBERS];
    for (int n = 0; n < NUMBERS; n++) last[n] = kept(number(0, n));
    Bounds bounds;
    for (uint32_t i = 1; i < count; i++) {
        const float next[NUMBERS] = {kept(number(i, ACROSS)), kept(number(i, UP)), kept(number(i, AWAY))};
        float at[2];
        const auto where_it_goes_behind = [&](const float *behind, const float *before) {
            const Exact share = ((Exact)nearest - behind[AWAY]) / ((Exact)before[AWAY] - behind[AWAY]);
            for (int n = 0; n < 2; n++) at[n] = kept((((Exact)before[n] - behind[n]) * share + behind[n]) * over_nearest);
            bounds.take(at);
        };
        if (number(i, AWAY) > nearest) {
            if (last[AWAY] < nearest) where_it_goes_behind(last, next);
            const Exact over = 1.0f / (Exact)next[AWAY];
            for (int n = 0; n < 2; n++) at[n] = kept(next[n] * over);
            bounds.take(at);
        } else if (last[AWAY] > nearest) {
            where_it_goes_behind(next, last);
        }
        for (int n = 0; n < NUMBERS; n++) last[n] = next[n];
    }
    *low_x = bounds.low[0] > *low_x ? *low_x : bounds.low[0];
    *low_y = bounds.low[1] > *low_y ? *low_y : bounds.low[1];
    *high_x = !(bounds.high[0] >= *high_x) ? *high_x : bounds.high[0];
    *high_y = !(bounds.high[1] >= *high_y) ? *high_y : bounds.high[1];
}

// ---- the pieces drawn one by one ----------------------------------------------------------------------------------------------------------
// A list with room for ten thousand, and all that the game's own camera does to a point.
struct Pieces {
    enum : uint32_t { MOST = 10000 };
    void *room;
    uint32_t most, count, unknown;
    Matrix4 to_screen;
    uint32_t unknown_too[2];
    uint8_t *camera;
    void *drawn_by;
};
static_assert(__builtin_offsetof(Pieces, camera) == 0x58);

// 0x449580
Pieces *__fastcall pieces_made(Pieces *self) {
    g_repeats_zl++;
    static constexpr Orders4 ORDERS = {{"2103", "3120", "2031", "1032"}, {"2031", "1320", "1320", "3210"}, {"2031", "1320", "1320", "3210"}, {"2031", "2130", "1302", "3210"}};
    void *&drawer = at<void *>(0x12f84c8);
    self->most = Pieces::MOST;
    self->room = ((void *(__cdecl *)(uint32_t))0xbcdfd0)(Pieces::MOST * 4);
    self->count = 0;
    self->camera = &at<uint8_t>(0x1400160);
    if (!drawer)
        if (void *const room = memory(0x38)) of(0x699ea0, room);   // (it makes itself known)
    self->drawn_by = drawer;
    Matrix4 room;
    const Matrix4 *const view = Camera::view(self->camera, &room);
    self->to_screen = multiplied(*view, Camera::lens(self->camera), ORDERS);
    return self;
}

// ---- a square drawn over what is seen -----------------------------------------------------------------------------------------------------
struct Swatch {
    uint32_t table, unknown[3];
    Matrix4 to_screen;
    float wide, high;
    uint8_t *camera;
    void *drawn_by;
    uint32_t picture, chosen, colour;
};
struct PictureFound {   // one of the game's pictures by its name
    uint32_t room[7];
    const uint32_t *it;
    explicit PictureFound(const char *name) {
        it = tell<const uint32_t *>(0x41cb90, room, name, 0x1303cfcu, 1u);
        const void *looked_at = it;
        of(0x431360, &looked_at);
    }
    PictureFound(const PictureFound &) = delete;
    ~PictureFound() { of(0xbd1880, room); }
};

// 0x7519b0
Swatch *__thiscall swatch_made(Swatch *self, uint8_t *camera) {
    g_repeats_zl++;
    static constexpr Orders4 ORDERS = {{"1032", "1032", "0321", "3021"}, {"1032", "1320", "0321", "3021"}, {"1032", "1320", "0321", "3201"}, {"3102", "0213", "1230", "2103"}};
    self->table = 0xf6c0b4;
    Matrix4 room;
    const Matrix4 *const view = Camera::view(camera, &room);
    self->to_screen = multiplied(*view, Camera::lens(camera), ORDERS);
    struct Edges { float left, top, right, bottom; };
    const Edges &screen = field<const Edges>(at<void *>(0x12f83f0), 0x7c);
    self->wide = kept((Exact)screen.right - screen.left), self->high = kept((Exact)screen.bottom - screen.top);
    self->camera = camera;
    self->drawn_by = at<void *>(0x1301764);
    const PictureFound tick("GUI2Swatch_Tick");
    self->picture = tick.it[2];
    self->chosen = ~0u;
    self->colour = 0xff075ea1;
    return self;
}

// ---- where a bone is, by its name ---------------------------------------------------------------------------------------------------------
struct Skeleton {
    enum : uint32_t { MODEL = 0x18, WITH_BONES = 3, BONES = 0x14, LIST = 0x10 };
    struct Bone {
        TextBlock *name;
        uint32_t unknown[3];
        Matrix4 place;   // (on the bone it is on)
        int32_t on;
        uint32_t rest[3];
    };
    static_assert(sizeof(Bone) == 0x60);
    struct BoneCopy {
        Bone bone;
        explicit BoneCopy(const Bone &from) { tell(0x485690, &bone, &from); }
        BoneCopy(const BoneCopy &) = delete;
        ~BoneCopy() { let_go(bone.name); }
    };
};

// 0x486da0
Matrix4 *__thiscall bone_place(uint8_t *const *self, Matrix4 *to, const char *name) {
    g_repeats_zl++;
    static constexpr Orders4 ORDERS = {{"1230", "1230", "1230", "1230"}, {"1230", "1023", "1023", "1023"}, {"2130", "2013", "2013", "2013"}, {"3120", "3012", "3012", "3012"}};
    Matrix4 place = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    uint8_t *const model = **(uint8_t ***)(*self + Skeleton::MODEL);
    if (field(model, 0) == Skeleton::WITH_BONES) {
        int32_t bone;
        {
            const Text wanted(name ? wide_text(name) : no_wide_text());
            bone = tell<int32_t>(0xcc8ee0, field<void *>(model, Skeleton::BONES), &wanted.block);
        }
        while (bone >= 0) {
            const Skeleton::BoneCopy its(field<const Skeleton::Bone *>(field<void *>(model, Skeleton::BONES), Skeleton::LIST)[bone]);
            place = multiplied(place, its.bone.place, ORDERS);
            bone = its.bone.on;
        }
    }
    for (int r = 0; r < 4; r++) place.m[r][3] = r == 3 ? 1.0f : 0.0f;
    *to = place;
    return to;
}

// ---- a part that moves between two places -------------------------------------------------------------------------------------------------
struct MovingPart {
    enum : uint8_t { IS_DRAWN = 4, IS_MOVING = 8 };
    static constexpr uint32_t IS_TURNED = 0x100;
    uint32_t unknown[4];
    Turned turn;
    Point at;
    uint32_t unknown_too;
    uint32_t state;
    MovingPart *on;
    uint32_t more[3];
    Matrix4 *drawn_at;
    uint32_t still_more[6];
    Matrix4 before, place;   // (what it is drawn with; where it is in the world)
    float angles[4], angles_to[4], angles_from[4], angles_share, rest[3];
    float now[4], to[4], from[4], share;

    void moved() {
        if (!(angles_share >= 1.0f)) {
            Point room;
            const Point &its = *((const Point *(__fastcall *)(Point *, const float *, const float *, float))0xc5a1f0)(&room, angles_from, angles_to, angles_share);
            angles[0] = its.x, angles[1] = its.y, angles[2] = its.z;
        } else {
            for (int i = 0; i < 3; i++) angles[i] = angles_to[i];
        }
        if (!(share >= 1.0f)) {
            const Exact left = 1.0f - (Exact)share;
            const float x = kept((Exact)share * to[0]), y = kept((Exact)share * to[1]);
            const Exact z = (Exact)share * to[2];
            const float x_left = kept(left * from[0]), y_left = kept(left * from[1]), z_left = kept(left * from[2]);
            now[0] = kept((Exact)x_left + x), now[1] = kept((Exact)y_left + y), now[2] = kept(z_left + z);
        } else {
            for (int i = 0; i < 3; i++) now[i] = to[i];
        }
        at.x = now[0], at.y = now[1], at.z = now[2];
        tell(0xbee460, &turn, angles);
        state |= IS_TURNED;
    }
};
static_assert(__builtin_offsetof(MovingPart, before) == 0x80 && __builtin_offsetof(MovingPart, now) == 0x140 && __builtin_offsetof(MovingPart, share) == 0x170);

// three numbers of a row by a matrix, and as much of its last row
Matrix4 placed(const Turned &turn, const Point &at, const Matrix4 &on, const char *const (&orders)[4][4]) {
    Matrix4 to;
    for (int c = 0; c < 4; c++) {
        for (int r = 0; r < 3; r++) to.m[r][c] = kept(row_by(turn.row[r], on, c, orders[r][c]) + (Exact)on.m[3][c] * 0.0f);
        to.m[3][c] = kept(row_by(&at.x, on, c, orders[3][c]) + on.m[3][c]);
    }
    return to;
}

// 0xc220e0
void __fastcall part_moved(MovingPart *self) {
    g_repeats_zl++;
    static constexpr Orders4 PLACED = {{"210", "102", "210", "012"}, {"210", "012", "201", "102"}, {"210", "012", "201", "102"}, {"210", "012", "201", "102"}},
                             DRAWN = {{"3210", "2130", "3012", "2301"}, {"0132", "0321", "1032", "1032"}, {"0132", "0321", "1032", "1032"}, {"0132", "0321", "1032", "1032"}};
    MovingPart *const on = self->on;
    if (!on) return;
    of(0xc220e0, on);
    if (self->state & MovingPart::IS_MOVING) self->moved();
    self->place = placed(self->turn, self->at, on->place, PLACED);
    if (self->state & MovingPart::IS_DRAWN) *self->drawn_at = multiplied(self->before, self->place, DRAWN);
}

// ---- what rides on a way ------------------------------------------------------------------------------------------------------------------
// Turned to where the way goes, and then as the thing it belongs to is.
struct Rider {
    enum : uint32_t { OWNER = 0x44, PLACE = 0x70, ALONG = 0xf0 };
};

// 0xa7ed40
void __thiscall rider_placed(uint8_t *self, float forwards) {
    g_repeats_zl++;
    static constexpr Orders4 PLACED = {{"102", "102", "021", "102"}, {"102", "102", "201", "120"}, {"102", "102", "201", "120"}, {"102", "102", "201", "120"}};
    struct { Point it; float unused; } at, ahead;
    at.unused = ahead.unused = NONE;
    tell(0xbcc740, of<void *>(0xa7ebe0, self), field<uint32_t>(self, Rider::ALONG), &at, &ahead, 0u, 0u);
    const float x = kept((Exact)ahead.it.x * forwards), y = kept((Exact)ahead.it.y * forwards), z = kept((Exact)ahead.it.z * forwards);
    ahead.it = {x, y, z};
    const Point up = {0, 1, 0};
    Turned turn;
    tell(0xbed6e0, &turn, &up, &ahead);
    Matrix4 room;
    const Matrix4 &its = *tell<const Matrix4 *>(0xa7bf80, part_of(self + Rider::OWNER, 0x13cde74), &room);
    field<Matrix4>(self, Rider::PLACE) = placed(turn, at.it, its, PLACED);
}

// ---- boxes --------------------------------------------------------------------------------------------------------------------------------
struct Boxed {
    enum : uint32_t { BOX = 8, THING = 0x30, IS_PLAIN = 0x40 };
    enum : uint32_t { SHAPE = 0xc, PLACE = 0x60 };
};

// 0x86d880: the box in the world around a thing: around the turned box of its shape, or as the shape finds it itself.
void __fastcall boxed_anew(uint8_t *self) {
    g_repeats_zl++;
    float low[4], high[4];
    low[3] = high[3] = NONE;
    uint8_t *const thing = field<uint8_t *>(self, Boxed::THING);
    void *const shape = field<void *>(thing, Boxed::SHAPE);
    if (field<uint8_t>(self, Boxed::IS_PLAIN)) {
        ((void(__fastcall *)(void *, float *, float *))0x864150)(shape, low, high);
        static constexpr uint8_t X = 1, Y = 2, Z = 4, CORNERS[] = {0, X, Y, Z, X | Y | Z, Y | Z, X | Z, X | Y};
        const Matrix4 &place = field<const Matrix4>(field<uint8_t *>(self, Boxed::THING), Boxed::PLACE);
        float corners[8][3];
        for (int i = 0; i < 8; i++) {
            float corner[3];
            for (int a = 0; a < 3; a++) corner[a] = CORNERS[i] >> a & 1 ? high[a] : low[a];
            for (int c = 0; c < 3; c++) corners[i][c] = kept(row_by(corner, place, c, CORNERS[i] & Z ? "210" : "120") + place.m[3][c]);
        }
        for (int i = 0; i < 8; i++)
            for (int c = 0; c < 3; c++) {
                if (!i || low[c] > corners[i][c]) low[c] = corners[i][c];
                if (!i || high[c] < corners[i][c]) high[c] = corners[i][c];
            }
    } else {
        ((void(__fastcall *)(void *, float *, float *, const Matrix4 *))0x864620)(shape, low, high, &field<const Matrix4>(thing, Boxed::PLACE));
    }
    tell(0x48ca20, self + Boxed::BOX, low, high);
}

// 0x85d520: a point brought along a direction to the nearest side of a box; false when that way never meets it.
bool __fastcall brought_to_box(const Point &low, const Point &high, Point &point, const Point &way) {
    g_repeats_zl++;
    const auto axis = [](const Point &p, int a) { return (&p.x)[a]; };
    const auto is_in = [&](const Point &p, int a) { return axis(p, a) >= axis(low, a) && axis(p, a) <= axis(high, a); };
    if (is_in(point, 0) && is_in(point, 1) && is_in(point, 2)) return true;
    Point best = point;
    const Point *const ends[] = {&low, &high};
    float distance = 2e8f;
    bool is_met = false;
    for (int a = 2; a >= 0; a--) {
        if (axis(way, a) == 0) continue;
        const float over = kept(1.0f / (Exact)axis(way, a));
        for (const Point *end : ends) {
            const Exact off = (Exact)axis(*end, a) - axis(point, a), share = a ? off / axis(way, a) : off * over;
            const Point met = {kept(share * way.x + point.x), kept((Exact)kept(share * way.y) + point.y), kept((Exact)kept(share * way.z) + point.z)};
            if (!is_in(met, a == 0 ? 1 : 0) || !is_in(met, a == 2 ? 1 : 2)) continue;
            const Exact x = (Exact)met.x - point.x, y = (Exact)met.y - point.y, z = (Exact)met.z - point.z;
            const Exact its = a ? squared<21>(x, y, z) : squared<210>(x, y, z);
            if (!(its < distance)) continue;
            distance = kept(its), best = met, is_met = true;
        }
    }
    point = best;
    return is_met;
}

// ---- what a light or a camera reaches -----------------------------------------------------------------------------------------------------
struct Reach {
    Point at;
    uint32_t unknown;
    float least;   // (as large as this for how far it is, or not worth it)
    uint32_t more[3];
    struct { float x, y, z, off; } planes[6];
};
struct Reached {
    enum : uint32_t { LOW = 0xe0, HIGH = 0xf0, MIDDLE = 0x100, ROUND = 0x110, SIZES = 0x130 };
};

// 0x9ce6d0
bool __thiscall is_reached(const Reach *self, uint8_t *thing) {
    g_repeats_zl++;
    static constexpr float NEXT_TO = 625;
    static constexpr const char *ORDERS[6] = {"210", "102", "201", "012", "021", "102"};
    const Point &middle = field<const Point>(thing, Reached::MIDDLE);
    const float round = field<float>(thing, Reached::ROUND), *const sizes = &field<const float>(thing, Reached::SIZES);
    const Exact off = root(squared<210>((Exact)self->at.x - middle.x, (Exact)self->at.y - middle.y, (Exact)self->at.z - middle.z)) - (Exact)round * round;
    const float its_off = kept(off);
    if (off < NEXT_TO) return true;
    const float size = !(sizes[1] >= sizes[0]) ? sizes[0] : sizes[1];
    if (size / root(its_off) < self->least) return false;
    const float *const low = &field<const float>(thing, Reached::LOW), *const high = &field<const float>(thing, Reached::HIGH);
    for (int p = 0; p < 6; p++) {   // (the corner least far along each plane)
        const float *const plane = &self->planes[p].x;
        const auto share = [&](int a) { return (Exact)(plane[a] > 0 ? low[a] : high[a]) * plane[a]; };
        const char *const o = ORDERS[p];
        if (!(((share(o[0] - '0') + share(o[1] - '0')) + share(o[2] - '0')) + plane[3] <= 0)) return false;
    }
    return true;
}

// ---- a curve up and down again ------------------------------------------------------------------------------------------------------------
struct CurveShape { float middle, unknown, flat, edge, height, bend, dip, across; };   // (flat in the middle, then down to nothing at the edges)
struct Curve {
    enum : uint32_t { POINTS = 0xe8, COUNT = 0xec };
    struct At { float along, height; };
};

// 0x8df1c0
void __stdcall curve_filled(uint8_t *curve, const CurveShape *shape) {
    g_repeats_zl++;
    const int32_t count = field<int32_t>(curve, Curve::COUNT);
    const float step = kept(2.0f / (Exact)(count - 1));
    for (int32_t i = 0; i < count; i++) {
        const Exact along = (Exact)i * step, off = along <= 1.0f ? 1.0f - along : along - 1.0f;
        Exact height;
        if (off <= shape->flat) {
            height = shape->middle;
        } else if (off >= 1.0f - (Exact)shape->edge) {
            height = 0;
        } else {
            const Exact share = (off - shape->flat) / (1.0f - ((Exact)shape->edge + shape->flat)), left = 1.0f - share;
            const float its_left = kept(left), up = kept(left * shape->bend), down = kept(1.0f - (Exact)up);
            const Exact dip = share * shape->across, no_dip = 1.0f - dip;
            height = (dip * ((no_dip * shape->dip) * no_dip) + (((Exact)down * shape->height) * down) * up) + (Exact)its_left * shape->middle;
        }
        Curve::At &to = field<Curve::At *>(curve, Curve::POINTS)[i];
        to.along = kept(along), to.height = kept(height);
    }
}

// ---- packed directions --------------------------------------------------------------------------------------------------------------------
// 0xccfab0: between two lists of them, each in a word (eleven bits, ten and eleven): so much of the second.
float *__fastcall unpacked_between(int32_t count, const float *from, float share, const float *size, const uint32_t *first, const uint32_t *second, float *to) {
    g_repeats_zl++;
    float of_first[3], of_second[3];
    for (int a = 0; a < 3; a++) of_second[a] = kept((Exact)share * size[a]), of_first[a] = kept((1.0f - (Exact)share) * size[a]);
    const auto part = [](uint32_t packed, int a) { return (Exact)(a == 0 ? packed >> 21 : a == 1 ? packed >> 11 & 0x3ff : packed & 0x7ff); };
    for (int32_t i = 0; i < count; i++, to += 4)
        for (int a = 0; a < 3; a++) to[a] = kept((part(first[i], a) * of_first[a] + part(second[i], a) * of_second[a]) + from[a]);
    return to;
}

// ---- colours ------------------------------------------------------------------------------------------------------------------------------
// What to paint of a thing of a kind with: two sets of colours to each kind, or those of a thing of one's own.
struct Paint {
    enum Kind : uint32_t { FIRST, SECOND, PLAIN, ITS_OWN, LAST = 11 };
    enum : uint32_t { FIRST_PART = 2, PARTS = 8, ITS_COLOURS = 0xc0 };
};

// 0xa87e00
Point *__fastcall painted_with(Point *to, uint32_t part, uint32_t kind, uint32_t number) {
    g_repeats_zl++;
    static constexpr uint32_t COLOURS[Paint::PARTS] = {0x10f21c8, 0x10f2228, 0x10f2288, 0x10f22e8, 0x10f2348, 0x10f2408, 0x10f2468, 0x10f23a8};
    const uint32_t which = part - Paint::FIRST_PART;
    uint32_t row = Paint::PLAIN, set = 0;
    if (kind <= Paint::PLAIN) row = kind, set = number & 1;
    else if (kind == Paint::LAST) row = 3;
    else if (kind == Paint::ITS_OWN) {
        uint8_t *const own = tell<uint8_t *>(0x7fa730, at<void *>(0x130abd8), number);
        if (own && which < Paint::PARTS) {
            const float *const its = &field<const float>(own, Paint::ITS_COLOURS + which * 8);
            to->x = 0, to->y = kept(its[1]), to->z = kept(its[0]);
            return to;
        }
    }
    *to = which < Paint::PARTS ? (&at<const Point>(COLOURS[which]))[row * 2 + set] : at<const Point>(0x13d29c0);
    return to;
}

// ---- lights in a line of sight ------------------------------------------------------------------------------------------------------------
struct Lamps {
    enum : uint32_t { OWNER = 0x16c, WAY = 0x190, IS_ON = 0x250 };
    enum : uint32_t { FIRST_SIZE = 0x27, COUNT = 3 };
    struct Lamp { float at[4]; Turned turn; float end[4]; };
    static_assert(sizeof(Lamp) == 0x50);
};

// 0x515890
void __thiscall lamps_drawn(uint8_t *self, uint32_t from, uint32_t to) {
    g_repeats_zl++;
    void *const settings = singleton(0x4e4670);
    if (!settings || !field<uint8_t>(self, Lamps::IS_ON)) return;
    float sizes[Lamps::COUNT];
    for (uint32_t i = 0; i < Lamps::COUNT; i++) sizes[i] = tell<float>(0x4e4a00, settings, Lamps::FIRST_SIZE + i);
    if (sizes[0] < 0 && sizes[1] < 0 && sizes[2] < 0) return;
    void *const seen_by = of<void *>(0x564420, kept_part<0x12f537c>(self + Lamps::OWNER));
    const uint32_t way = of(0x512080, self + Lamps::WAY);
    Lamps::Lamp lamps[Lamps::COUNT];
    for (Lamps::Lamp &lamp : lamps) {
        lamp.at[3] = NONE, lamp.end[0] = 0;
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++) lamp.turn.row[r][c] = r == c ? 1.0f : 0.0f;
    }
    if (!tell<uint8_t>(0x5da220, seen_by, from, way, &lamps[0].at, &lamps[0].turn, 0u, 0.5f, to, &lamps[1].at, &lamps[1].turn, &lamps[2].at, &lamps[2].turn)) return;
    for (uint32_t i = 0; i < Lamps::COUNT; i++)
        if (sizes[i] > 0) tell(0x481ef0, singleton(0x481560), &lamps[i].at, &lamps[i].turn, sizes[i]);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x93df70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZL::LineOnScreen", 0x93df70, first_0x93df70, (&line_on_screen), &g_repeats_zl);
static const uint8_t first_0x449580[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb3, 0x9f, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZL::PiecesMade", 0x449580, first_0x449580, (&pieces_made), &g_repeats_zl);
static const uint8_t first_0x7519b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x48, 0xfa, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZL::SwatchMade", 0x7519b0, first_0x7519b0, (&swatch_made), &g_repeats_zl);
static const uint8_t first_0x486da0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x16, 0xe6, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZL::BonePlace", 0x486da0, first_0x486da0, (&bone_place), &g_repeats_zl);
static const uint8_t first_0xc220e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZL::PartMoved", 0xc220e0, first_0xc220e0, (&part_moved), &g_repeats_zl);
static const uint8_t first_0xa7ed40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x28, 0x01, 0x00, 0x00, 0x56, 0x57};
REWRITE("RepeatsZL::RiderPlaced", 0xa7ed40, first_0xa7ed40, (&rider_placed), &g_repeats_zl);
static const uint8_t first_0x86d880[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xbc, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZL::BoxedAnew", 0x86d880, first_0x86d880, (&boxed_anew), &g_repeats_zl);
static const uint8_t first_0x85d520[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0x75, 0x08};
REWRITE("RepeatsZL::BroughtToBox", 0x85d520, first_0x85d520, (&brought_to_box), &g_repeats_zl);
static const uint8_t first_0x9ce6d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x10, 0x8b, 0x55, 0x08, 0xd9, 0x01};
REWRITE("RepeatsZL::IsReached", 0x9ce6d0, first_0x9ce6d0, (&is_reached), &g_repeats_zl);
static const uint8_t first_0x8df1c0[] = {0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0x74, 0x24, 0x20, 0x8b, 0x9e, 0xec, 0x00, 0x00};
REWRITE("RepeatsZL::CurveFilled", 0x8df1c0, first_0x8df1c0, (&curve_filled), &g_repeats_zl);
static const uint8_t first_0xccfab0[] = {0x83, 0xec, 0x34, 0xd9, 0x44, 0x24, 0x38, 0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x48};
REWRITE("RepeatsZL::UnpackedBetween", 0xccfab0, first_0xccfab0, (&unpacked_between), &g_repeats_zl);
static const uint8_t first_0xa87e00[] = {0x8b, 0x44, 0x24, 0x04, 0x53, 0x55, 0x56, 0x57, 0x33, 0xff, 0x83, 0xf8, 0x0b, 0x8b};
REWRITE("RepeatsZL::PaintedWith", 0xa87e00, first_0xa87e00, (&painted_with), &g_repeats_zl);
static const uint8_t first_0x515890[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x08, 0x01, 0x00, 0x00, 0x56, 0x57};
REWRITE("RepeatsZL::LampsDrawn", 0x515890, first_0x515890, (&lamps_drawn), &g_repeats_zl);
