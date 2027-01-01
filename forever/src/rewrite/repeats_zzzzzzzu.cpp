// A guest who gets to a seat and away from it along the paths that the seat has; where the edge of the scenery lies that a line across the land
// goes along; a piece of a track carried with the mouse until it is put down (tested by tools/equiv/tests/repeats_zzzzzzzu.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzu;

struct Spot { Place is; uint32_t w = NO_NUMBER; };   // (a place as the game's library hands it over)

// ---- 0x7f6540 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Path {   // the corners that it goes by
    struct Corner { Place is; uint32_t unknown0c[6]; };
    int32_t many;
    const Corner *corners;
    uint32_t unknown08, length;
};
static_assert(sizeof(Path::Corner) == 0x24);
class Seated {
    uint8_t *self;
    void *ride;
    float seconds;

  public:
    enum At : uint32_t { HANDLE = 0x44, POSE = 0x70, WAY = 0xb4, SEAT = 0xb8, ITS_PATH = 0xbc, STAGE = 0xf0, GONE = 0xf4 };
    enum Way : int32_t { ON_BY_PATH = 1, OFF_BY_PATH, TO_ITS_SIDE, TO_ITS_SIDE_TOO, TO_THE_RIDE };
    enum Stage : uint32_t { WALKS_UP, ON_PATH, WALKS_OFF };
    enum Walks : uint8_t { GOES_ON, IS_THERE };
    enum : uint32_t { LOOKS = 0x4d1840, FAST = 0x118 };
    Seated(uint8_t *self, void *ride, float seconds) : self(self), ride(ride), seconds(seconds) {}

    int32_t way() const { return in<int32_t>(self, WAY); }
    Matrix seat() const {
        Matrix pose;
        tell(0xbae8e0, ride, in(self, SEAT), &pose);
        return pose;
    }
    const Path *path() const { return tell<const Path *>(0xbae740, ride, in(self, SEAT), in(self, ITS_PATH)); }
    uint8_t walks_to(const void *place) const { return tell<uint8_t>(0x4d1c30, self, seconds, place); }
    uint8_t walks_to(const Matrix &pose) const {
        const Bits place = pose.bits();
        return walks_to(&place);
    }
    Exact step() const { return (Exact)seconds * in<float>(of<void *>(LOOKS, self), FAST); }

    uint8_t walks_up() const {
        enum : uint32_t { RIDE_ENTERED = 0x98 };
        switch (way()) {
        case ON_BY_PATH:
        case OFF_BY_PATH: {
            const Matrix m = seat();
            if (const Path *const its = path()) {
                const Place p = its->corners[0].is;
                const Place to = {kept((Exact)m[0] * p.x + (Exact)m[8] * p.z + (Exact)m[4] * p.y + m[12]), kept((Exact)m[9] * p.z + (Exact)m[5] * p.y + (Exact)m[1] * p.x + m[13]),
                                  kept((Exact)m[10] * p.z + (Exact)m[6] * p.y + (Exact)m[2] * p.x + m[14])};
                if (!walks_to(&to)) return GOES_ON;
            }
            if (way() != ON_BY_PATH) return IS_THERE;
            in(self, STAGE) = ON_PATH;
            in(self, GONE) = 0;
            return GOES_ON;
        }
        case TO_ITS_SIDE:
        case TO_ITS_SIDE_TOO: {
            const float BESIDE = 2.1f, NOT_OFF = 0;   // (to the right of the seat)
            const Matrix m = seat();
            const auto beside = [&](uint32_t axis) { return kept(((Exact)m[8 + axis] + m[4 + axis]) * NOT_OFF + (Exact)m[axis] * BESIDE + m[12 + axis]); };
            const Place to = {beside(0), beside(1), beside(2)};
            return walks_to(&to);
        }
        case TO_THE_RIDE: {
            Matrix pose;
            ask(ride, RIDE_ENTERED, in(self, SEAT), &pose);
            return walks_to(pose);
        }
        default: return IS_THERE;
        }
    }

    // where the path has it now, and which way it looks there
    void stands(const Matrix &m, const Spot &at_path, const Place &looks) const {
        struct { uint32_t rows[3][4]; } turn;
        for (auto &row : turn.rows) row[3] = NO_NUMBER;
        tell(0xbed6e0, &turn, 0x10f2ea0u, &looks);
        const Place &p = at_path.is;
        const auto to = [&](uint32_t axis) { return kept((Exact)p.y * m[4 + axis] + (Exact)p.z * m[8 + axis] + (Exact)p.x * m[axis] + m[12 + axis]); };
        const Place place = {to(0), to(1), to(2)};
        Matrix &pose = in<Matrix>(self, POSE);
        for (uint32_t r = 0; r < 3; r++) {
            memcpy(&pose.all[r * 4], turn.rows[r], sizeof(Bits));
            pose.all[r * 4 + 3] = 0;
        }
        memcpy(&pose.all[12], &place, sizeof place);
        pose.all[15] = ONE;
    }
    void on_path(const Path *its, Spot &place, Spot &ahead) const { tell(0xbcc740, (void *)its, in(self, GONE), &place, &ahead, 0u, 0u); }
    uint8_t goes_on(const Path *its, const Matrix &m) const {   // to the seat
        const Exact gone = step() + in<float>(self, GONE);
        in<float>(self, GONE) = kept(gone);
        if (!its || gone >= *(const float *)&its->length) {
            in(self, STAGE) = WALKS_OFF;
            return GOES_ON;
        }
        Spot place, ahead;
        on_path(its, place, ahead);
        const Place a = ahead.is;
        const Exact zx = (Exact)a.z * m[8], zy = (Exact)a.z * m[9], yx = (Exact)a.y * m[4], yy = (Exact)a.y * m[5];
        const float zz = kept((Exact)a.z * m[10]), yz = kept((Exact)a.y * m[6]), xy = kept((Exact)a.x * m[1]), xz = kept((Exact)a.x * m[2]);
        const float flat_x = kept((Exact)a.x * m[0] + yx), flat_z = kept((Exact)xz + yz);
        stands(m, place, {kept(flat_x + zx), kept((xy + yy) + zy), kept((Exact)flat_z + zz)});
        return GOES_ON;
    }
    uint8_t goes_back(const Path *its, const Matrix &m) const {   // from the seat, looking away from it
        const Exact left = in<float>(self, GONE) - step();
        in<float>(self, GONE) = kept(left);
        if (!its || left <= 0) {
            in(self, STAGE) = WALKS_UP;
            return way() == OFF_BY_PATH;
        }
        Spot place, ahead;
        on_path(its, place, ahead);
        const Exact x = -(Exact)ahead.is.x, y = -(Exact)ahead.is.y, z = -(Exact)ahead.is.z;
        const float zx = kept(z * m[8]), zy = kept(z * m[9]), zz = kept(z * m[10]), yx = kept(y * m[4]), yy = kept(y * m[5]), xz = kept(x * m[2]);
        const Exact yz = y * m[6];
        const float flat_x = kept(x * m[0] + yx), flat_y = kept(x * m[1] + yy);
        stands(m, place, {kept((Exact)flat_x + zx), kept((Exact)flat_y + zy), kept((xz + yz) + zz)});
        return GOES_ON;
    }
    uint8_t by_path() const {
        const Path *const its = path();
        const Matrix m = seat();
        switch (way()) {
        case ON_BY_PATH: return goes_on(its, m);
        case OFF_BY_PATH:
        case TO_ITS_SIDE:
        case TO_ITS_SIDE_TOO:
        case TO_THE_RIDE: return goes_back(its, m);
        default: return IS_THERE;
        }
    }
    uint8_t walks_off() const {
        enum : uint32_t { PATH_LEFT = 0x94 };
        if (way() == ON_BY_PATH) {
            Matrix pose;
            ask(ride, PATH_LEFT, &pose, in(self, ITS_PATH));
            return walks_to(pose);
        }
        if (way() < OFF_BY_PATH || way() > TO_THE_RIDE) return IS_THERE;
        const Matrix m = seat();
        const Path *const its = path();
        if (its) {
            const Place p = its->corners[its->many - 1].is;
            const auto to_axis = [&](uint32_t axis) { return kept((Exact)m[8 + axis] * p.z + (Exact)m[axis] * p.x + (Exact)m[4 + axis] * p.y + m[12 + axis]); };
            const Place to = {to_axis(0), to_axis(1), to_axis(2)};
            if (!walks_to(&to)) return GOES_ON;
        }
        in(self, STAGE) = ON_PATH;
        if (its) in(self, GONE) = its->length;
        return GOES_ON;
    }
};
uint8_t __thiscall goes_to_its_seat(uint8_t *self, float seconds) {   // whether it is there
    g_repeats_zzzzzzzu++;
    using S = Seated;
    enum : uint32_t { DOES = 0xb8, DOES_FOR = 0xbc, LONGEST = 0xfc35d8, GETS_UP = 0xf0, IS_UP = 0x40, RIDE = 0x13d0680 };
    if (!in(self, S::WAY)) return S::IS_THERE;
    if (in(of<void *>(S::LOOKS, self), DOES) == GETS_UP) {
        void *const looks = of<void *>(S::LOOKS, self);
        if (in<float>(looks, DOES_FOR) > ((const float *)LONGEST)[in(looks, DOES)]) ask(self, IS_UP);
        return S::GOES_ON;
    }
    void *const thing = in<void *>(in<void *>(self, S::HANDLE), 0xc);
    const S guest(self, thing ? part_in(thing, RIDE) : nullptr, seconds);
    switch (in(self, S::STAGE)) {
    case S::WALKS_UP: return guest.walks_up();
    case S::ON_PATH: return guest.by_path();
    case S::WALKS_OFF: return guest.walks_off();
    default: return S::IS_THERE;
    }
}

// ---- 0x91cad0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact off_the_squares(float v, float wide_square) {   // what is over whole squares
    Exact left;
    uint32_t function = 0xddd39a;
    __asm__ volatile("call *%1" : "=t"(left), "+a"(function) : "0"((Exact)wide_square), "u"((Exact)v) : "st(1)", "ecx", "edx", "memory", "cc");
    return __builtin_fabsl(left);
}
float on_the_squares(float v, float wide_square) {   // to the nearest line between them
    const Exact off = off_the_squares(v, wide_square), sign = v < 0 ? -1 : 1;
    return kept(off >= kept((Exact)wide_square * 0.5f) ? (wide_square - off) * sign + v : v - sign * off);
}
struct Corner { Place is; uint32_t w; };
template <class T = Corner> struct Grown {   // (a list of the game's)
    T *all;
    int32_t room, many;
    void has_room(int32_t its_many) { if (its_many >= room) tell(0x417a20, this, its_many + 8); }
};
bool stands_on(const uint8_t *self, uint32_t x, uint32_t z) {
    enum : uint32_t { SQUARES = 0x110, SQUARES_MANY = 0x118 };
    struct Square { uint32_t unknown00, x, z, unknown0c[4]; };
    const Square *const all = in<const Square *>((void *)self, SQUARES);
    for (int32_t i = 0; i < in<int32_t>((void *)self, SQUARES_MANY); i++)
        if (all[i].x == x && all[i].z == z) return true;
    return false;
}
Place further(const Place &from, const Place &way, float distance) {
    const Exact x = (Exact)distance * way.x;
    const float y = kept((Exact)distance * way.y), z = kept((Exact)distance * way.z);
    return {kept(x + from.x), kept((Exact)y + from.y), kept((Exact)z + from.z)};
}
uint8_t __fastcall edge_found(uint8_t *self) {
    g_repeats_zzzzzzzu++;
    enum At : uint32_t { FIRST = 0xc0, LAST = 0xd0, WAY = 0xe0, FROM = 0x180, TO = 0x1a0, SEEN = 0x370, SEEN_MANY = 0x378, LEFTS = 0x394, RIGHTS = 0x39c, LEFTS_END = 0x3a4, RIGHTS_END = 0x3ac, LOOKED_MANY = 0x3b4 };
    enum : uint32_t { CLIFFS = 0x624440, IS_ON = 0x68, ITS_MODEL = 0x328, MODEL_SHAPE = 0x20, CORNERS = 0xc, CORNERS_MANY = 0x14, IS_LOOKED_ALONG = 0x10f0c00, WIDER = 0x10f0bfc };
    const auto cliffs = [] { return called<uint8_t *>(CLIFFS); };
    if (!(cliffs()[IS_ON] & 1)) {
        in<Bits>(self, FIRST) = in<Bits>(self, FROM);
        in<Bits>(self, LAST) = in<Bits>(self, TO);
        return 1;
    }
    Place a, b;
    *(Bits *)&a = in<Bits>(self, FROM);
    *(Bits *)&b = in<Bits>(self, TO);
    const float wide_square = *(const float *)(grid_known() + WIDE);
    a.x = on_the_squares(a.x, wide_square), b.x = on_the_squares(b.x, wide_square), a.z = on_the_squares(a.z, wide_square), b.z = on_the_squares(b.z, wide_square);

    const float FLAT = 0;   // (across the way, level with the land)
    const Place &way = in<Place>(self, WAY);
    const float along_x = way.x, along_y = way.y, along_z = way.z;
    const Exact y_flat = (Exact)way.y * FLAT;
    const Place across = {kept(y_flat - way.z), kept((Exact)way.z * FLAT - (Exact)way.x * FLAT), kept((Exact)way.x - kept(y_flat))};
    const float both_y = kept((Exact)b.y + a.y), both_z = kept((Exact)b.z + a.z);
    const Place middle = {kept(((Exact)b.x + a.x) * 0.5f), kept((Exact)both_y * 0.5f), kept((Exact)both_z * 0.5f)};
    const auto shape = [&] { return in<void *>(in<void *>(cliffs(), ITS_MODEL), MODEL_SHAPE); };
    const Corner *const corners = in<const Corner *>(shape(), CORNERS);
    const int32_t many = in<int32_t>(shape(), CORNERS_MANY);
    const float reach = kept(root(squared<210>((Exact)a.x - b.x, (Exact)a.y - b.y, (Exact)a.z - b.z)) * 0.5f + ((Exact)at<float>(WIDER) + at<float>(WIDER)));
    uint8_t *const grid = grid_known();

    const float back_x = kept(-(Exact)along_x * a.x), back_y = kept(-(Exact)along_y * a.y), back_z = kept(-(Exact)along_z * a.z);
    const auto is_near = [](float off) { return (Exact)*(const float *)(grid_known() + WIDE) * 0.25f > off; };
    const auto aside = [&](const Place &c) {   // from the middle
        return -(Exact)across.z * middle.z + -(Exact)across.y * middle.y + (Exact)across.z * c.z + (Exact)across.y * c.y + (Exact)across.x * c.x + -(Exact)across.x * middle.x;
    };
    float most_off = -1000000, least_off = 1000000, farthest = -1000000;
    for (int32_t i = 0; i < many; i++) {
        const Place &c = corners[i].is;
        const float off = kept(__builtin_fabsl(summed<210>((Exact)along_x * c.x, (Exact)along_y * c.y, (Exact)along_z * c.z) + back_x + back_y + back_z));
        if (!is_near(off)) continue;
        const Exact distance = __builtin_fabsl(aside(c));
        if (!(distance <= reach)) continue;
        if (off > most_off) most_off = off;
        if (off < least_off) least_off = off;
        if (distance > farthest) farthest = kept(distance);
    }

    in(self, SEEN_MANY) = 0;
    in(self, LOOKED_MANY) = 0;
    struct Best { float aside, score; int32_t which; } one = {0, 0, -1}, other = {0, 0, -1};
    float left_far = 0, right_far = 0;
    const auto is_open = [&](const Place &c) {   // whether nothing of the land is in front of it, on one side or the other
        const float A_LITTLE = 0.01f, OVER = 0.03f, FAR_OFF = 4;
        const float in_z = kept((Exact)way.z * A_LITTLE), x = kept(c.x - (Exact)way.x * A_LITTLE), z = kept((Exact)c.z - in_z);
        const Exact y = (c.y - (Exact)way.y * A_LITTLE) + OVER;
        const Exact flat = (Exact)way.y * FLAT;
        const float to_x = kept(way.z - flat), to_y = kept((Exact)way.x * FLAT - (Exact)way.z * FLAT), to_z = kept(flat - way.x);
        const Exact side_y = (Exact)to_y * A_LITTLE, side_z = (Exact)to_z * A_LITTLE;
        const float side_x = kept((Exact)to_x * A_LITTLE);
        const Place left = {kept((Exact)x - side_x), kept(y - side_y), kept(z - side_z)}, right = {kept((Exact)side_x + x), kept(side_y + y), kept((Exact)kept(side_z) + z)};
        uint8_t cell_x, cell_z, side;
        const auto is_over_its = [&](const Place &place) {
            tell(0x8bcc90, grid, place.x, place.z, &cell_x, &cell_z);
            return stands_on(self, cell_x, cell_z);
        };
        const bool is_left_its = is_over_its(left), is_right_its = is_over_its(right);
        Spot face;
        const auto is_land = [&](const Place &from, float &distance) { return tell<uint8_t>(0x8c5360, grid, &from, &way, &distance, &face, &cell_x, &cell_z, &side, 0u) != 0; };
        const bool is_left = is_land(left, left_far), is_right = is_land(right, right_far);
        const bool is_seen = !is_left || !is_right || (is_left_its && left_far > FAR_OFF) || (is_right_its && right_far > FAR_OFF);
        int32_t &looked = in<int32_t>(self, LOOKED_MANY);
        if (looked >= in<int32_t>(self, LEFTS + 4))
            for (const At list : (const At[]){LEFTS, RIGHTS, LEFTS_END, RIGHTS_END}) tell(0x417a20, self + list, looked + 8);
        if (!is_left) left_far = 1;
        if (!is_right) right_far = 1;
        const auto put = [&](At list, const Place &place) { *(Bits *)&in<Corner *>(self, list)[looked].is = *(const Bits *)&place; };
        put(LEFTS, left);
        put(RIGHTS, right);
        put(LEFTS_END, further(left, way, left_far));
        put(RIGHTS_END, further(right, way, right_far));
        looked++;
        return is_seen;
    };
    for (int32_t i = 0; i < many; i++) {
        const Place &c = corners[i].is;
        const float off = kept(__builtin_fabsl(summed<102>((Exact)along_x * c.x, (Exact)along_y * c.y, (Exact)along_z * c.z) + back_x + back_y + back_z));
        if (!is_near(off)) continue;
        const Exact its_aside = aside(c);
        const float side = kept(its_aside);
        if (!(__builtin_fabsl(its_aside) < reach)) continue;
        if (at(IS_LOOKED_ALONG) && !is_open(c)) continue;
        const Exact between = (Exact)most_off - least_off;
        const Exact score = (__builtin_fabsl(between) < 1e-6f ? 0 : ((Exact)most_off - off) / between) + __builtin_fabsl((Exact)side / farthest);
        if (side < one.aside && score > one.score) one = {side, kept(score), i};
        if (side >= other.aside && score > other.score) other = {side, kept(score), i};
        Grown<> &seen = in<Grown<>>(self, SEEN);
        seen.has_room(seen.many);
        *(Bits *)&seen.all[seen.many++].is = *(const Bits *)&c;
    }
    if (other.which == -1 || one.which == -1) return 0;
    in<Bits>(self, FIRST) = *(const Bits *)&corners[other.which].is;
    in<Bits>(self, LAST) = *(const Bits *)&corners[one.which].is;
    return 1;
}

// ---- 0x583360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t height_of(float y) { return ((int32_t(__stdcall *)(float))0x85cae0)(y); }   // (in the land's steps)
struct Cells { int32_t x0, z0, x1, z1; };
class Carried {   // (the part of the window that hears of the mouse)
    uint8_t *self;
    const uint8_t is_shifted;   // (when the mouse was heard of)

  public:
    enum At : int32_t {
        WHOLE = -0x11c, FLAGS = -0x88, IS_SHIFTED = -8, CLICKED = 8, IS_LIFTED = 0x4c, WAS_LIFTED = 0x50, IS_DOWN = 0x94, WAS_DOWN = 0x98, PIECE = 0x9c, KIND = 0xa0, IS_ON_SUPPORTS = 0xa4, IS_OVER = 0xa5, FAR_OFF = 0xa8, PLACE = 0xb4,
        CELL_X = 0xc4, CELL_Z = 0xc5, OFF_BY = 0xc8, HEIGHT = 0xcc, PART_X = 0xd8, PART_Z = 0xdc, COLOUR = 0xe0, TURNED = 0xe4, LIFTED_AT = 0xe8, LIFTED_FROM = 0xec, SOUND = 0xf0, IS_FREE = 0xf4, SHOWN_AT = 0x104, CATCHES = 0x114,
        PLAYER = 0x118, IS_PLAYERS = 0x11c, PLANE_KNOWN = 0x13c, PLANE = 0x144
    };
    enum : uint32_t { STEP = 0x12f56d8, FOCUS = 0x12f56d4, MOUSE = 0xdc, GRIDS = 0x1313c88, LOOKS = 0x1313c64, FULL_HEIGHT = 0x582e70, AREA_MADE = 0x843900, PIECE_AREA = 0x1c, HEIGHTS = 0x24 };
    explicit Carried(uint8_t *self) : self(self), is_shifted(its<uint8_t>(IS_SHIFTED)) {}
    template <class T = uint32_t> T &its(At where) const { return *(T *)(self + where); }
    uint8_t *window() const { return self + WHOLE; }
    static uint8_t *mouse() { return in<uint8_t *>(at<void *>(PAGE), MOUSE); }
    bool is_over() const { return its<uint8_t>(IS_OVER); }
    int32_t own_height() const { return height_of(kept(of<Exact>(FULL_HEIGHT, window()))); }

    void buttons() const {
        const uint8_t is_lifted = its<uint8_t>(IS_LIFTED), is_down = its<uint8_t>(IS_DOWN);
        const bool lifts = is_lifted && !its<uint8_t>(WAS_LIFTED), clicks = is_down && !its<uint8_t>(WAS_DOWN);
        its<uint8_t>(WAS_LIFTED) = is_lifted;
        its<uint8_t>(WAS_DOWN) = is_down;
        of(0x5f79d0, window());
        if (is_shifted && !its<uint8_t>(WAS_LIFTED)) its(OFF_BY) = at(STEP), its(LIFTED_FROM) = at(STEP);
        if (lifts) {
            uint8_t *const from = mouse();
            its(LIFTED_FROM) = its(OFF_BY);
            its<float>(LIFTED_AT) = kept((Exact)in<float>(from, Y0) - in<float>(from, 0xd8));
        }
        if (clicks) ask(self + CLICKED, 0);
    }

    struct Ray { Spot from, way; };
    struct Mouse {
        float x, y;
        Mouse() {
            uint8_t *const its = mouse();
            x = kept((Exact)in<float>(its, X0) - in<float>(its, 0xd4)), y = kept((Exact)in<float>(its, Y0) - in<float>(its, 0xd8));
        }
        void seen_by(uint8_t *camera, Ray &ray) const {
            void *const page = at<void *>(PAGE);
            const Exact across = wide(page), down = high(page);
            tell(0xcd79c0, camera, kept((((Exact)x + x) - across) / across), kept((((Exact)y + y) - down) / down), &ray.from, &ray.way);
        }
    };
    void lifted() const {   // up and down where it is, as high as the mouse is over the plane that looks at the camera
        enum : uint32_t { AHEAD_X = 0x140, AHEAD_Z = 0x148 };
        const float FLAT = 0;
        const Mouse now;
        uint8_t *const camera = camera_now();
        Ray ray;
        now.seen_by(camera, ray);
        grid_known();
        const Place &from = ray.from.is, &way = ray.way.is;
        Place &plane = its<Place>(PLANE);
        if (its<uint8_t>(PLANE_KNOWN)) {
            Exact x = -(Exact)in<float>(camera, AHEAD_X), y = FLAT, z = 1;
            const float back_z = kept(-(Exact)in<float>(camera, AHEAD_Z));
            const float length = kept(root((Exact)back_z * back_z + x * x));
            if (length != 0) {
                const Exact once = 1.0f / (Exact)length;
                const float once_kept = kept(once);
                x = x * once, y = (Exact)once_kept * FLAT, z = (Exact)back_z * once_kept;
            }
            const Exact off = summed<210>(((Exact)plane.x - from.x) * x, ((Exact)plane.y - from.y) * y, ((Exact)plane.z - from.z) * z);
            const Exact distance = off / summed<210>(way.x * x, way.y * y, way.z * z);
            const float level = kept(distance * way.y + from.y);
            const int32_t its_own = height_of(kept(of<Exact>(FULL_HEIGHT, window()) - its<int32_t>(OFF_BY)));
            its<int32_t>(OFF_BY) = whole((Exact)level - its_own);
        } else if (__builtin_fabsl(way.y) > 1e-5f) {
            its<uint8_t>(PLANE_KNOWN) = 1;
            const Exact distance = ((Exact)its<int32_t>(HEIGHT) - from.y) / way.y;
            const float x = kept(distance * way.x), y = kept(distance * way.y);
            plane = {kept((Exact)x + from.x), kept((Exact)y + from.y), kept(distance * way.z + from.z)};
        }
        if (is_shifted) its(OFF_BY) += at(STEP);
        its<int32_t>(HEIGHT) = own_height();
    }
    void is_nearer(float distance, void *&held, void *by) const {
        if (is_over() && !(distance < its<float>(FAR_OFF))) return;
        its<uint8_t>(IS_OVER) = 1;
        its<float>(FAR_OFF) = distance;
        held = by;
    }
    void moved() const {   // over what the mouse points at
        its<uint8_t>(PLANE_KNOWN) = 0;
        const Mouse now;
        uint8_t *const camera = camera_now(), *const grid = grid_known();
        Ray ray;
        now.seen_by(camera, ray);
        its<uint8_t>(IS_OVER) = 0;
        its<float>(FAR_OFF) = 0;
        void *held = nullptr;
        if (its<uint8_t>(CATCHES)) {
            enum : uint32_t { CATCHERS = 0x44cc40, CAUGHT = 0x48c300 };
            uint32_t none[2] = {0, 0}, kinds[2] = {1, 0};
            float distance = 0;
            void *const caught = tell<void *>(CAUGHT, called<void *>(CATCHERS), &ray.from, &ray.way, &distance, kinds, none);
            if (caught) is_nearer(distance, held, caught);
        }
        float water_far = 0, land_far = 0;
        if (tell(0x944250, called<void *>(0x436770), &ray.from, &ray.way, &water_far)) is_nearer(water_far, held, nullptr);
        Spot face;
        uint8_t cell_x, cell_z, side;
        if (tell<uint8_t>(0x8c5360, grid, &ray.from, &ray.way, &land_far, &face, &cell_x, &side, &cell_z, 1u)) is_nearer(land_far, held, nullptr);
        if (!is_over()) return;
        its<Place>(PLACE) = further_to(ray, its<float>(FAR_OFF));
        Cells area;
        of(AREA_MADE, &area);
        ask(its<void *>(PIECE), PIECE_AREA, &area);
        tell(0x582af0, window(), &area);
        int32_t height;
        if (its<uint8_t>(IS_ON_SUPPORTS) && held) {
            height = height_of(its<float>(At(PLACE + 4)));
            its(OFF_BY) = 0;
        } else {
            const bool is_wet = is_in_water();
            height = is_wet && is_off_the_land(grid) ? height_of(kept((Exact)its<float>(At(PLACE + 4)) - 0.005f)) : own_height();
        }
        its<int32_t>(HEIGHT) = height;
        enum Side : uint32_t { SIDE_0 = 1, SIDE_1 = 2, SIDE_2 = 4, SIDE_3 = 8 };
        its(TURNED) = (its<float>(PART_X) < 0.5f ? SIDE_0 : SIDE_2) | (its<float>(PART_Z) < 0.5f ? SIDE_3 : SIDE_1);
    }
    static Place further_to(const Ray &ray, float distance) {
        const Place &from = ray.from.is, &way = ray.way.is;
        const float x = kept((Exact)way.x * distance), y = kept((Exact)way.y * distance);
        return {kept((Exact)from.x + x), kept((Exact)from.y + y), kept((Exact)from.z + (Exact)way.z * distance)};
    }
    bool is_off_the_land(const uint8_t *grid) const {   // above it or under it
        struct Square { float corners[4]; uint32_t unknown10[2]; };
        const float NEXT_TO = 0.1f;
        const Square &square = (*(const Square *const *)(grid + HEIGHTS))[(int32_t)grid[ACROSS] * its<uint8_t>(CELL_Z) + its<uint8_t>(CELL_X)];
        float least = square.corners[0], most = square.corners[0];
        for (uint32_t k = 1; k < 4; k++) {
            if (least > square.corners[k]) least = square.corners[k];
            if (most < square.corners[k]) most = square.corners[k];
        }
        const float y = its<float>(At(PLACE + 4));
        return y > (Exact)most + NEXT_TO || (Exact)least - NEXT_TO > y;
    }
    bool is_in_water() const {
        enum : uint32_t { ITS_LOOK = 0x68 };
        void *const piece = its<void *>(PIECE);
        if (!piece || !ask(piece, ITS_LOOK)) return false;
        return of<uint8_t>(0x845a50, ask<void *>(its<void *>(PIECE), ITS_LOOK));
    }

    void shown() const {
        void *const kind = its<void *>(KIND);
        if (kind && its<uint8_t>(IS_ON_SUPPORTS)) {
            int32_t x = its<uint8_t>(CELL_X), z = its<uint8_t>(CELL_Z);
            tell(0x80b7e0, kind, &x, &z, &its(HEIGHT), &its(PLACE));
            uint8_t *const grid = grid_known();
            Cells area;
            of(AREA_MADE, &area);
            ask(its<void *>(PIECE), PIECE_AREA, &area);
            const auto within = [](int32_t v, int32_t many, int32_t least, int32_t most) {
                const int32_t last = many - most + least - 1, its = v > last ? last : v;
                return (uint8_t)(its < 0 ? 0 : its);
            };
            its<uint8_t>(CELL_X) = within(x, grid[ACROSS], area.x0, area.x1);
            its<uint8_t>(CELL_Z) = within(z, grid[ALONG], area.z0, area.z1);
        }
        if (!is_over()) return;
        enum : uint32_t { HAS_GRID = 0x20, THEIR_LOOKS = 0x436100, HIDDEN = 2, PLAYERS = 0x40e0b0, IS_ALONE = 0x14 };
        if (in(at<void *>(GRIDS), HAS_GRID)) {
            called(THEIR_LOOKS);
            at(LOOKS) &= ~HIDDEN;
            uint32_t height = its(HEIGHT), colour = its(COLOUR);
            tell(0x843a60, its<void *>(PIECE), (uint32_t)its<uint8_t>(CELL_X), (uint32_t)its<uint8_t>(CELL_Z), &height, &colour, its(KIND), its(TURNED), 0u);
            of(0x8e4b40, at<void *>(GRIDS));
        }
        const uint32_t player = its<uint8_t>(IS_PLAYERS) && called<uint8_t *>(PLAYERS)[IS_ALONE] ? ~0u : its(PLAYER);
        tell(0x843d60, its<void *>(PIECE), 1u, (uint32_t)its<uint8_t>(CELL_X), (uint32_t)its<uint8_t>(CELL_Z), &its(HEIGHT), &its(COLOUR), its(KIND), its(TURNED), player, 0u, 0u, 1u);
    }
    void priced() const {
        enum : uint32_t { PRICE = 0x5826d0, IS_PRICED = 0x70, THEIR_LOOKS = 0x436100, ARE_SHOWN = 0x10edc38, HIDDEN = 2, LOOK_PRICE = 0x64, GRID_PRICE = 0x1c, HAS_GRID = 0x20, SHOWN_PRICE = 0x104 };
        int32_t price = of<int32_t>(PRICE, window());
        if (!its(IS_FREE) && ask<uint8_t>(its<void *>(PIECE), IS_PRICED)) {
            called(THEIR_LOOKS);
            if (at(ARE_SHOWN) && at(LOOKS) & HIDDEN) price += in<int32_t>(called<void *>(THEIR_LOOKS), LOOK_PRICE);
        }
        void *const grids = at<void *>(GRIDS);
        if (in(grids, HAS_GRID)) price += in<int32_t>(grids, GRID_PRICE);
        if (in<int32_t>(its<void *>(SOUND), SHOWN_PRICE) != price) tell(0x6c2e80, its<void *>(SOUND), price);
    }
    void told() const {   // where it is now
        if (!is_over() || !its(SOUND)) return;
        const Place now = {(float)its<uint8_t>(CELL_X), kept(its<int32_t>(HEIGHT)), (float)its<uint8_t>(CELL_Z)};
        Place &before = its<Place>(SHOWN_AT);
        if (before.x != now.x || before.y != now.y || before.z != now.z) before = now;
        priced();
    }
};
void __thiscall piece_carried(uint8_t *self, uint32_t) {
    g_repeats_zzzzzzzu++;
    enum : uint32_t { BLOCKED_BY = 0x12f8404, IS_OPEN = 0x258, TIMES_OVER = 2, FOLLOWS_MOUSE = 1 };
    uint8_t *const blocked_by = at<uint8_t *>(BLOCKED_BY);
    if (blocked_by && blocked_by[IS_OPEN]) return;
    const Carried piece(self);
    piece.buttons();
    for (uint32_t i = 0; i < TIMES_OVER; i++) {
        if (at<uint8_t *>(Carried::FOCUS) == piece.window() && piece.its<uint8_t>(Carried::FLAGS) & FOLLOWS_MOUSE) piece.its<uint8_t>(Carried::WAS_LIFTED) ? piece.lifted() : piece.moved();
        if (piece.is_over()) piece.shown();
    }
    piece.told();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7f6540[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZU::GoesToItsSeat", 0x7f6540, first_0x7f6540, (&goes_to_its_seat), &g_repeats_zzzzzzzu);
static const uint8_t first_0x91cad0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb4, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZU::EdgeFound", 0x91cad0, first_0x91cad0, (&edge_found), &g_repeats_zzzzzzzu);
static const uint8_t first_0x583360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0xa1, 0x04};
REWRITE("RepeatsZZZZZZZU::PieceCarried", 0x583360, first_0x583360, (&piece_carried), &g_repeats_zzzzzzzu);
