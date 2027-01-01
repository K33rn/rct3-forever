// The groups of models that a camera sees put together to be drawn; the picture of the shadows looked at from above, just the area that is drawn;
// the shape of a thing's shadow, flat on what it falls on or as all that lies in it (tested by tools/equiv/tests/repeats_zzzzzzzx.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzx;

enum Device : uint32_t { DEVICE = 0x13d0db8, PLACED_AT = 0xb8, SCREEN_SET = 0xc4, DRAWN_TO = 0xcc };
enum View : uint32_t { MODELS, EYE, LENS };
void looks_by(void *device, View which, const Matrix &matrix) { ask(device, PLACED_AT, (uint32_t)which, &matrix); }
void nothing_moved(void *device) {
    const Matrix unmoved = UNMOVED;
    looks_by(device, MODELS, unmoved);
}

// ---- 0x9d30e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Model {
    uint32_t unknown000[0x27];
    int32_t many;   // (of its triangles)
    uint32_t unknown0a0[0x10];
    Place most;
    uint32_t unknown0ec;
    Place least;
    uint32_t unknown0fc;
    Place middle;
    uint32_t unknown10c;
    float round;
    uint32_t unknown114[7];
    float wide, high;
    uint32_t unknown138[0x1e];
    void *group;
    uint8_t unknown1b4, is_seen;
};
static_assert(offsetof(Model, many) == 0x9c && offsetof(Model, most) == 0xe0 && offsetof(Model, least) == 0xf0 && offsetof(Model, middle) == 0x100 && offsetof(Model, round) == 0x110);
static_assert(offsetof(Model, wide) == 0x130 && offsetof(Model, group) == 0x1b0 && offsetof(Model, is_seen) == 0x1b5);
struct Sight {   // what a camera sees: where it is, how small a thing may look, and six planes around it
    struct Plane { float x, y, z, w; };
    Place eye;
    uint32_t unknown0c;
    float smallest;
    uint32_t unknown14[3];
    Plane planes[6];
    uint32_t more[4];
    Sight(uint8_t *camera, uint32_t how) { tell(0x9cd960, this, camera + CAMERA_PLACE, camera, how); }

    template <int ORDER> static bool is_within(const Plane &plane, const Model &it) {   // (the corner that is the farthest to that side)
        const float x = plane.x > 0 ? it.most.x : it.least.x, y = plane.y > 0 ? it.most.y : it.least.y, z = plane.z > 0 ? it.most.z : it.least.z;
        return summed<ORDER>((Exact)plane.x * x, (Exact)plane.y * y, (Exact)plane.z * z) + plane.w <= 0;
    }
    bool sees(const Model &it) const {
        const float NEAR_BY = *(const float *)0xf84f60;
        const Exact off = root(squared<21>((Exact)eye.x - it.middle.x, (Exact)eye.y - it.middle.y, (Exact)eye.z - it.middle.z)) - (Exact)it.round * it.round;
        if (off < NEAR_BY) return true;
        const float its_size = !(it.high >= it.wide) ? it.wide : it.high;
        if (its_size / root(kept(off)) < smallest) return false;
        return is_within<210>(planes[0], it) && is_within<210>(planes[1], it) && is_within<21>(planes[2], it) && is_within<210>(planes[3], it) && is_within<210>(planes[4], it) && is_within<210>(planes[5], it);
    }
};
struct Trails {   // (one of the lists of what leaves a trail)
    struct Trail {
        uint8_t is_there, is_ending, unknown02[2];
        int32_t most;
        uint32_t unknown08[0xc];
        int32_t many, unknown3c;
    };
    Trail *all;
    int32_t *free_ones, free_many, many;
};
static_assert(sizeof(Trails::Trail) == 0x40 && offsetof(Trails::Trail, many) == 0x38);
class Groups {
    uint8_t *self;
    void *what;

  public:
    enum At : uint32_t { HOW = 0x6c, MODELS_ALL = 0x7c, LOOKED_MANY = 0x84, LOOKED_AT = 0x88, SEEN = 0x90, MOVING = 0xa8, MOVING_MANY = 0xb8, TRAILS = 0xc0, TRAILS_LISTS = 20 };
    Groups(uint8_t *self, void *what) : self(self), what(what) {}
    Model &model(int32_t which) const { return *in<Model **>(self, MODELS_ALL)[which]; }

    int32_t looked_at(uint8_t *camera) const {   // how many are seen
        enum : uint32_t { CAMERA_IS_OLD = 2 };
        if (in<int32_t>(self, LOOKED_MANY) <= 0) return 0;
        if (camera[CAMERA_CHANGED] & CAMERA_IS_OLD) of(0xcd69c0, camera);
        const Sight sight(camera, in(self, HOW));
        int32_t seen = 0;
        for (int32_t i = 0; i < in<int32_t>(self, LOOKED_MANY); i++) {
            const int32_t which = in<const int32_t *>(self, LOOKED_AT)[i];
            Model &it = model(which);
            it.is_seen = it.many > 0 && sight.sees(it);
            if (it.is_seen) in<int32_t *>(self, SEEN)[seen++] = which;
        }
        return seen;
    }
    void drawn(int32_t seen) const {   // those next to one another that belong together at once
        enum : uint32_t { GROUP_KIND = 8 };
        uint32_t group = 0;
        int32_t first = 0, end = 0, triangles = 0;
        const auto flushed = [&] { if (group) tell(0x9d1580, self, first, end, triangles, what); };
        for (int32_t i = 0; i < seen; i++) {
            const Model &it = model(in<const int32_t *>(self, SEEN)[i]);
            const uint32_t its = it.group ? in(it.group, GROUP_KIND) : 0;
            if (its != group) {
                flushed();
                group = its, first = i, end = i, triangles = 0;
            }
            end++;
            triangles += it.many;
        }
        flushed();
    }
    static void view_kept(const uint8_t *camera) {   // and turned about, for what looks at the camera
        enum : uint32_t { VIEW = 0x1341580, VIEW_BACK = 0x13415c0 };
        Matrix view = {};
        for (uint32_t r = 0; r < 3; r++) memcpy(&view.all[r * 4], camera + CAMERA_TURN + r * 0x10, sizeof(Bits));
        memcpy(&view.all[12], camera + CAMERA_PLACE, sizeof(Bits));
        view.all[15] = ONE;
        at<Matrix>(VIEW) = view;
        at<Matrix>(VIEW_BACK) = *of<const Matrix *>(0xc1fc30, &view);
    }
    void trails_go_on() const {
        int32_t corners = 0, numbers = 0;
        for (uint32_t l = 0; l < TRAILS_LISTS; l++) {
            Trails &list = in<Trails>(self, TRAILS + l * sizeof(Trails));
            for (int32_t i = 0; i < list.many; i++) {
                if (!list.all[i].is_there) continue;
                if (!list.all[i].is_ending) of(0x9cdba0, &list.all[i]);
                Trails::Trail &it = list.all[i];
                if (it.is_ending) {
                    if (--it.many < 2) {
                        if (!it.is_there) continue;
                        it.is_there = 0;
                        list.free_ones[list.many - list.free_many] = i;
                        list.free_many--;
                        continue;
                    }
                } else if (it.many > it.most) it.many = it.most;
                if (it.many > 1) corners += it.many * 2, numbers += it.many * 6 - 6;
            }
        }
        if (corners > 0) tell(0x9d0200, self, corners, numbers);
    }
};
void __thiscall groups_in_view(uint8_t *self, bool is_going_on, void *what, uint8_t *its_camera) {
    g_repeats_zzzzzzzx++;
    enum : uint32_t { OWN_CAMERA = 0x1400160 };
    uint8_t *const camera = what && its_camera ? its_camera : (uint8_t *)OWN_CAMERA;
    if (is_going_on)
        for (int32_t i = 0; i < in<int32_t>(self, Groups::MOVING_MANY); i++) of(0x9d0c10, in<void **>(self, Groups::MOVING)[i]);
    nothing_moved(at<void *>(DEVICE));
    const Groups groups(self, what);
    groups.drawn(groups.looked_at(camera));
    if (!is_going_on) return;
    groups.view_kept(camera);
    groups.trails_go_on();
    if (!what) of(0x9e3640, called<void *>(0x6243d0));
}

// ---- 0x8e6330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Area { float x0, z0, x1, z1; };
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v <= r ? r : r + 1.0f;
}
void __thiscall view_of_area(void *, const Area *area) {
    g_repeats_zzzzzzzx++;
    enum : uint32_t { ITS_WIDE = 4, ITS_HIGH = 8 };
    void *const device = at<void *>(DEVICE);
    const uint8_t *const grid = grid_known();
    const float left = *(const float *)(grid + LEFT), front = *(const float *)(grid + FRONT);
    const float wide_land = kept((Exact)grid[ACROSS] * *(const float *)(grid + WIDE)), deep_land = kept((Exact)grid[ALONG] * *(const float *)(grid + DEEP));
    nothing_moved(device);
    const Exact by_x = 1.0f / (Exact)wide_land, by_z = 1.0f / (Exact)deep_land;
    const auto within = [](Exact v) { const float its = kept(v); return its < 0 ? 0 : its > 1.0f ? 1.0f : its; };
    const float x0 = within(((Exact)area->x0 - left) * by_x), z0 = within(((Exact)area->z0 - front) * by_z), x1 = within(((Exact)area->x1 - left) * by_x), z1 = within(((Exact)area->z1 - front) * by_z);

    void *const picture = ask<void *>(device, DRAWN_TO);   // (in whole dots of it)
    const auto wide = [picture] { return ask<int32_t>(picture, ITS_WIDE); };
    const auto high = [picture] { return ask<int32_t>(picture, ITS_HIGH); };
    const int32_t dot_x0 = whole(below(kept((Exact)wide() * x0))), dot_z0 = whole(below(kept((Exact)high() * z0)));
    const int32_t dot_x1 = whole(above(kept((Exact)wide() * x1))), dot_z1 = whole(above(kept((Exact)high() * z1)));
    const float part_x0 = kept(kept(dot_x0) / (Exact)wide()), part_z0 = kept(kept(dot_z0) / (Exact)high()), part_x1 = kept(kept(dot_x1) / (Exact)wide());
    const Exact part_z1 = kept(dot_z1) / (Exact)high();
    const float from_x = kept((Exact)part_x0 * wide_land + left), from_z = kept((Exact)part_z0 * deep_land + front), to_x = kept((Exact)part_x1 * wide_land + left);
    const Exact to_z_exact = part_z1 * deep_land + front;
    const float to_z = kept(to_z_exact);

    Matrix lens, eye;
    tell(0x4664e0, &lens, 1.0f, 1000.0f, kept(__builtin_fabsl((Exact)to_x - from_x)), kept(__builtin_fabsl(to_z_exact - from_z)));
    looks_by(device, LENS, lens);
    const float middle_x = kept(((Exact)to_x + from_x) * 0.5f), middle_z = kept(((Exact)to_z + from_z) * 0.5f);
    const Place from = {middle_x, 500, middle_z}, to = {middle_x, 0, middle_z}, up = {0, 0, 1};
    ((void(__fastcall *)(Matrix *, const Place *, const Place *, const Place *))0x466660)(&eye, &from, &to, &up);
    looks_by(device, EYE, eye);
    const struct { int32_t x, y, wide, high; float nearest, farthest; } screen = {dot_x0, high() - dot_z1, dot_x1 - dot_x0, dot_z1 - dot_z0, 0, 1};
    ask(device, SCREEN_SET, &screen);
}

// ---- 0x8eb860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Casts {   // (what casts a shadow)
    uint8_t unknown00, has_own_light, is_flat, has_box, is_closed, unknown05[0xb];
    float farthest;
    uint32_t unknown14[3];
    Place least;
    uint32_t unknown2c;
    Place most;
    uint32_t unknown3c[5];
    Place corner;
    uint32_t unknown5c;
    Place one_side;
    uint32_t unknown6c;
    Place other_side;
    uint32_t unknown7c[0x25];
    Place own_light;
};
static_assert(offsetof(Casts, farthest) == 0x10 && offsetof(Casts, least) == 0x20 && offsetof(Casts, corner) == 0x50 && offsetof(Casts, other_side) == 0x70 && offsetof(Casts, own_light) == 0x110);
const Place &light() { return in<Place>(called<void *>(0x8ea330), 0xe0); }
struct Ground { Place is; Exact level; Place up; };   // (where the shadow falls, and which way that looks)
Place middle_of(const Casts &it) {
    const float HALF = 0.5f;
    if (it.has_box) return {kept(((Exact)it.most.x + it.least.x) * HALF), kept(((Exact)it.most.y + it.least.y) * HALF), kept(((Exact)it.most.z + it.least.z) * HALF)};
    const Exact other_z = (Exact)it.other_side.z * HALF;
    const float other_x = kept((Exact)it.other_side.x * HALF), other_y = kept((Exact)it.other_side.y * HALF), one_x = kept((Exact)it.one_side.x * HALF);
    const float z = kept((Exact)it.one_side.z * HALF + it.corner.z), y = kept((Exact)it.one_side.y * HALF + it.corner.y), x = kept((Exact)one_x + it.corner.x);
    return {kept((Exact)x + other_x), kept((Exact)y + other_y), kept(other_z + z)};
}
Ground ground_of_square(void *square, const Place &middle, float level, void *grid) {   // (of a path)
    enum : uint32_t { CORNERS = 0x24, SORT = 0x30 };
    struct { Place is; uint32_t w; } corners[4];
    ask(square, CORNERS, corners, grid);
    Ground ground = {{middle.x, level, middle.z}, level, {}};
    const auto sort = [square] { return ask(square, SORT); };
    if (sort() == 0) ground.level = (Exact)level + *(const float *)0xf270ec;
    else if (sort() == 1 || sort() == 2 || sort() == 4 || sort() == 5) ground.level = (Exact)level + 0.25f;
    const Place &from = corners[0].is, &one = corners[1].is, &other_one = corners[2].is;
    const Exact ax = (Exact)other_one.x - from.x, ay = (Exact)other_one.y - from.y, az = (Exact)other_one.z - from.z, bz = (Exact)one.z - from.z;
    const float bx = kept((Exact)one.x - from.x), by = kept((Exact)one.y - from.y);
    const float x = kept(bz * ay - by * az), y = kept(az * bx - bz * ax);
    const Exact z = by * ax - ay * bx, length = root(squared<210>(x, y, z));
    if (length == 0) ground.up = {x, y, 1};
    else {
        const Exact once = 1.0f / length;
        ground.up = {kept(x * once), kept(y * once), kept(z * once)};
    }
    return ground;
}
float level_of_land(const uint8_t *grid, float x, float z) {
    enum : uint32_t { ONE_BY_WIDE = 0x1c, ONE_BY_DEEP = 0x20, HEIGHTS = 0x24 };
    struct Square { float corners[4]; uint32_t unknown10[2]; };
    const float NONE = *(const float *)0xf28530;
    const float across = kept(((Exact)x - *(const float *)(grid + LEFT)) * *(const float *)(grid + ONE_BY_WIDE)), along = kept(((Exact)z - *(const float *)(grid + FRONT)) * *(const float *)(grid + ONE_BY_DEEP));
    const float first_x = kept(below(across)), first_z = kept(below(along));
    const int32_t cell_x = whole(first_x), cell_z = whole(first_z);
    if (cell_x < 0 || cell_z < 0 || cell_x >= grid[ACROSS] || cell_z >= grid[ALONG]) return NONE;
    const Exact v = (Exact)along - first_z, u = (Exact)across - first_x, both = u + v;
    const float *const h = (*(const Square *const *)(grid + HEIGHTS))[grid[ACROSS] * cell_z + cell_x].corners;
    if (both > 1.0f) return kept((1.0f - u) * h[2] + (1.0f - v) * h[1] + (both - 1.0f) * h[3]);
    return kept((1.0f - both) * h[0] + u * h[1] + v * h[2]);
}
Ground ground_under(const Place &middle) {
    float level;
    void *const square = tell<void *>(0x71b370, map_kept(), &middle, &level);
    uint8_t *const grid = grid_there();
    if (square) return ground_of_square(square, middle, level, grid);
    Ground ground;
    const float its = level_of_land(grid, middle.x, middle.z);
    ground.is = {middle.x, its, middle.z}, ground.level = its;
    tell(0x8bc4a0, grid, middle.x, middle.z, &ground.up);
    return ground;
}
void flat_shadow(const Casts &it) {   // two triangles, each corner moved with the light until it lies on the ground
    enum : uint32_t { CORNERS_MANY = 0x12dffe0, NUMBERS_MANY = 0x12dffe4, CORNERS = 0x12dfff0, NUMBERS = 0x12c7fe0 };
    struct Corner { Place is; uint32_t unknown0c; };
    Corner *const corners = (Corner *)CORNERS;
    const Ground ground = ground_under(middle_of(it));
    const Place &up = ground.up, &c = it.corner, &a = it.one_side, &b = it.other_side;
    at(CORNERS_MANY) = 4, at(NUMBERS_MANY) = 6;
    const float off = kept((Exact)up.z * ground.is.z + up.y * ground.level + (Exact)up.x * ground.is.x);
    *(Bits *)&corners[0].is = *(const Bits *)&c;
    corners[1].is = {kept((Exact)c.x + b.x), kept((Exact)b.y + c.y), kept((Exact)b.z + c.z)};
    corners[2].is = {kept((Exact)b.x + c.x + a.x), kept((Exact)kept((Exact)b.y + c.y) + a.y), kept((Exact)kept((Exact)b.z + c.z) + a.z)};
    corners[3].is = {kept((Exact)c.x + a.x), kept((Exact)a.y + c.y), kept((Exact)a.z + c.z)};
    static const int32_t TRIANGLES[] = {1, 2, 0, 0, 2, 3};
    memcpy((void *)NUMBERS, TRIANGLES, sizeof TRIANGLES);
    const Place way = it.has_own_light ? it.own_light : light();
    const float towards = kept(summed<210>((Exact)up.x * way.x, (Exact)up.y * way.y, (Exact)up.z * way.z));
    for (uint32_t k = 0; k < 4; k++) {
        Place &corner = corners[k].is;
        Exact goes = 0;
        if (towards != 0) {
            goes = -((summed<102>((Exact)up.x * corner.x, (Exact)up.y * corner.y, (Exact)up.z * corner.z) - off) / towards);
            if (goes < 0) goes = 0;
        }
        if (goes > it.farthest) {
            at(CORNERS_MANY) = at(NUMBERS_MANY) = 0;
            return;
        }
        const float x = kept(way.x * goes), y = kept(way.y * goes);
        corner = {kept((Exact)x + corner.x), kept((Exact)y + corner.y), kept(way.z * goes + corner.z)};
    }
}
void shadow_cut(void *plane, float off) { tell(0x466b30, plane, off); }
void planes_made_once(uint32_t bit, uint32_t planes) {
    enum : uint32_t { ARE_MADE = 0x1317e30 };
    if (at(ARE_MADE) & bit) return;
    at(ARE_MADE) |= bit;
    ((void(__stdcall *)(uint32_t, uint32_t, uint32_t, uint32_t))0x402b90)(planes, 0x10, 6, 0x407490);
}
void box_cut(const Casts &it) {   // by the sides of its box that look at the light
    enum : uint32_t { LOOKS_AT_LIGHT = 0x1317cd0, OFF = 0x1317cd8, EDGES = 0x1317cf0, SIDES = 0x1317d50 };
    planes_made_once(2, SIDES);
    static const int32_t BETWEEN[][2] = {{0, 2}, {0, 3}, {0, 4}, {0, 5}, {1, 2}, {1, 3}, {1, 4}, {1, 5}, {2, 4}, {2, 5}, {3, 4}, {3, 5}};
    memcpy((void *)EDGES, BETWEEN, sizeof BETWEEN);
    struct Side { Place looks; uint32_t w; };
    Side *const sides = (Side *)SIDES;
    static const Place LOOKS[] = {{-1, 0, 0}, {1, 0, 0}, {0, -1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}};
    for (uint32_t i = 0; i < 6; i++) sides[i].looks = LOOKS[i];
    float *const off = (float *)OFF;
    *(uint32_t *)&off[0] = *(const uint32_t *)&it.least.x, *(uint32_t *)&off[2] = *(const uint32_t *)&it.least.y, *(uint32_t *)&off[4] = *(const uint32_t *)&it.least.z;
    off[1] = -it.most.x, off[3] = -it.most.y, off[5] = -it.most.z;
    for (uint32_t i = 0; i < 6; i++) {
        const Place &way = light(), &looks = sides[i].looks;
        const bool is_lit = summed<210>((Exact)way.x * looks.x, (Exact)way.y * looks.y, (Exact)way.z * looks.z) < 0;
        ((uint8_t *)LOOKS_AT_LIGHT)[i] = is_lit;
        if (is_lit) shadow_cut(&sides[i], off[i]);
    }
}
void __thiscall shadow_shaped(void *self, const Casts *it, bool is_cut) {
    g_repeats_zzzzzzzx++;
    enum : uint32_t { AROUND = 0x1317dd0, AROUND_OFF = 0x1317db0 };
    if (it->is_flat) return flat_shadow(*it);
    planes_made_once(1, AROUND);
    const uint32_t farthest = *(const uint32_t *)&it->farthest;
    tell(0x8e6e10, called<void *>(0x8ea330), &it->corner, farthest, (uint32_t)AROUND, (uint32_t)AROUND_OFF);
    tell(0x8ea650, self, &it->corner, farthest);
    if (!is_cut) return;
    called(0x466960);
    if (it->has_box && it->is_closed) box_cut(*it);
    for (uint32_t i = 0; i < 6; i++) shadow_cut((void *)(AROUND + i * 0x10), -((const float *)AROUND_OFF)[i]);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9d30e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZX::GroupsInView", 0x9d30e0, first_0x9d30e0, (&groups_in_view), &g_repeats_zzzzzzzx);
static const uint8_t first_0x8e6330[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZX::ViewOfArea", 0x8e6330, first_0x8e6330, (&view_of_area), &g_repeats_zzzzzzzx);
static const uint8_t first_0x8eb860[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf6, 0x88, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZX::ShadowShaped", 0x8eb860, first_0x8eb860, (&shadow_shaped), &g_repeats_zzzzzzzx);
