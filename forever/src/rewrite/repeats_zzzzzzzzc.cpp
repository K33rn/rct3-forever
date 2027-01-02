// Squares that face the camera drawn by their pictures, a picture of a thing taken from its front, where a seat is on its line (tested by
// tools/equiv/tests/repeats_zzzzzzzzc.inc).
#include "card_buffers.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzzc;

enum Draws : uint32_t { DEVICE = 0x13d0db8, CAMERA_VIEW = 0x13d0e34, CORNER_AT = 8, CLOSED = 0xc, DRAWN = 0x44, PUT_AT = 0xb8 };
struct Unit { Exact x, y, z; bool is_any; };

// ---- 0x408a90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spark {
    uint8_t is_there, unknown01[0xf];
    Place at;
    uint32_t unknown1c;
    float left, bottom, right, top, u0, v0, u1, v1;
    uint32_t colour, unknown44[3];
    Place way;
    uint32_t unknown5c;
    uint8_t is_shown, unknown61[0xf];
};
static_assert(sizeof(Spark) == 0x70 && offsetof(Spark, left) == 0x20 && offsetof(Spark, colour) == 0x40 && offsetof(Spark, way) == 0x50 && offsetof(Spark, is_shown) == 0x60);
struct Corner { float x, y, z; uint32_t colour, u, v; };
struct Facing {   // a spark's two sides, square to the way the camera looks; what is kept as floats is as the game has it
    Exact side_x, up_x, up_y;
    float side_y, side_z, up_z;

    Facing(const Matrix &view, const Place &way) {
        const Place ahead = {view[2], view[6], view[10]};
        side_x = (Exact)ahead.z * way.y - (Exact)ahead.y * way.z;
        side_y = kept((Exact)ahead.x * way.z - (Exact)ahead.z * way.x);
        side_z = kept((Exact)ahead.y * way.x - (Exact)ahead.x * way.y);
        if (side_x == 0 && side_y == 0 && side_z == 0) side_x = view[0], side_y = view[4], side_z = view[8];
        up_x = (Exact)side_z * ahead.y - (Exact)side_y * ahead.z;
        up_y = (Exact)ahead.z * side_x - (Exact)side_z * ahead.x;
        const Exact z = (Exact)side_y * ahead.x - (Exact)ahead.y * side_x;
        const Exact side = root(squared<21>(side_x, side_y, side_z));
        if (side == 0) side_z = 1;
        else {
            const Exact once = 1.0f / side;
            side_x *= once, side_y = kept(side_y * once), side_z = kept(side_z * once);
        }
        const Exact up = root(squared<21>(up_x, up_y, z));
        if (up == 0) up_z = 1;
        else {
            const Exact once = 1.0f / up;
            up_x *= once, up_y *= once, up_z = kept(z * once);
        }
    }
    enum Kept : uint32_t { X = 1, NOT_Y = 2, NOT_Z = 4, UP_Z = 8 };
    template <uint32_t KEPT> Place corner(const Place &at, float aside, float above) const {
        const auto once = [](bool is_kept, Exact v) { return is_kept ? (Exact)kept(v) : v; };
        const Exact x = once(KEPT & X, side_x * aside + at.x);
        const float y = kept(once(!(KEPT & NOT_Y), (Exact)side_y * aside) + at.y);
        const Exact z = once(!(KEPT & NOT_Z), (Exact)kept((Exact)side_z * aside) + at.z);
        return {kept(x + kept(up_x * above)), kept((Exact)y + kept(up_y * above)), kept(z + once(KEPT & UP_Z, (Exact)up_z * above))};
    }
};
void __fastcall sparks_drawn(uint8_t *self) {
    g_repeats_zzzzzzzzc++;
    enum : uint32_t { LIGHT = 0x1103b6c, AMBIENT = 0x130, SUN = 0x140, COUNTS = 0x10ff9cc, MANY_KINDS = 0x10, VIEW_OF = 0xb4, LIT_BY = 0xac, MESH_OPENED = 0x10, EACH = 6 };
    struct Kind { void *picture, *mesh; uint32_t unknown08; const Spark *all; uint32_t unknown10; int32_t there, many; };
    void *const device = at<void *>(DEVICE);
    const Matrix &view = *ask<const Matrix *>(device, VIEW_OF, 1u);
    ask(device, PUT_AT, 0u, &UNMOVED);
    Place sun;
    tell(0x4261f0, at<void *>(LIGHT), &sun);
    const float height = -sun.y, much = height < 0 ? 0 : height;
    uint8_t *const light = at<uint8_t *>(LIGHT);
    float lit[3];
    for (uint32_t i = 0; i < 3; i++) {
        const Exact by_sun = (Exact)in<float>(light, SUN + i * 4) * much;
        const Exact sum = (i < 2 ? (Exact)kept(by_sun) : by_sun) + in<float>(light, AMBIENT + i * 4);
        lit[i] = (i < 2 ? (Exact)kept(sum) : sum) > 1.0f ? 1 : kept(sum);
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY_KINDS); i++) {
        Kind *const kind = in<Kind **>(self, 0)[i];
        if (!kind) continue;
        if (kind->there <= 0) {
            ask(kind->mesh, 8, 0u);
            continue;
        }
        ask(device, LIT_BY, of(0xcc1c60, kind->picture), at(CAMERA_VIEW));
        of(0xcd6480, (void *)COUNTS);
        void *const corners = ask<void *>(kind->mesh, MESH_OPENED, 0u);
        Corner *to = ask<Corner *>(corners, CORNER_AT, 0u, kind->there * EACH, 0u);
        uint32_t count = 0;
        for (int32_t n = 0; n < kind->many; n++) {
            const Spark &its = kind->all[n];
            if (!its.is_there || !its.is_shown) continue;
            count += EACH;
            const Facing facing(view, its.way);
            const auto lighter = [&](uint32_t shift, float by) { return (uint32_t)whole((Exact)(int32_t)(its.colour >> shift & 0xff) * by); };
            const uint32_t colour = ((lighter(16, lit[0]) << 8 | lighter(8, lit[1])) << 8 | lighter(0, lit[2])) | (its.colour & 0xff000000);
            const auto put = [&](const Place &place, const float &u, const float &v) { *to++ = {place.x, place.y, place.z, colour, *(const uint32_t *)&u, *(const uint32_t *)&v}; };
            const Place left_top = facing.corner<0>(its.at, its.left, its.top), right_top = facing.corner<Facing::UP_Z>(its.at, its.right, its.top);
            const Place left_bottom = facing.corner<Facing::UP_Z | Facing::X>(its.at, its.left, its.bottom);
            const Place right_bottom = facing.corner<Facing::UP_Z | Facing::X | Facing::NOT_Y | Facing::NOT_Z>(its.at, its.right, its.bottom);
            put(left_top, its.u0, its.v1);
            put(right_top, its.u1, its.v1);
            put(left_bottom, its.u0, its.v0);
            put(left_bottom, its.u0, its.v0);
            put(right_top, its.u1, its.v1);
            put(right_bottom, its.u1, its.v0);
        }
        ask(corners, CLOSED);
        ask(kind->mesh, 8, count);
        ask(device, DRAWN, kind->mesh);
        tell(0xcd63a0, (void *)COUNTS, kind->mesh, 1u);
    }
}

// ---- 0x85bd40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Counted {   // how long it takes, added up in its own place
    uint8_t *its;
    explicit Counted(uint32_t where) : its((uint8_t *)(uintptr_t)where) {
        if (!(its[0x354] & 1)) of(0x46fc00, its);
        at<void *>(0x12f0058) = its;
        in<uint64_t>(its, 0x330) = now();
    }
    ~Counted() {
        uint64_t &sum = in<uint64_t>(its, 8 + in(its, 0x328) * 8);
        sum += now() - in<uint64_t>(its, 0x330);
        if (!(its[0x354] & 1)) of(0x46f990, its);
        at(0x12f0058) = in(its, 0x350);
    }
    static uint64_t now() { return called<uint64_t>(0x4363d0); }
};
struct Padded { Place is; uint32_t unknown0c = NO_NUMBER; };
Place of_length_one(const Place &its, Exact length) {   // (straight on along z when it has none, whatever its others are)
    if (length == 0) return {its.x, its.y, 1};
    const Exact once = 1.0f / length;
    return {kept((Exact)its.x * once), kept((Exact)its.y * once), kept((Exact)its.z * once)};
}
void looks_from(Matrix &to, const Place &from, const Place &at, const Place &up) { ((void(__fastcall *)(Matrix *, const Place *, const Place *, const Place *))0x466660)(&to, &from, &at, &up); }
void *shape_of(void *corners) { return ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, corners, 0, 0x40000000, 0, 0, 0, 0, 0, 0); }
void shape_shown(void *device, void *shape, void *corners) {   // neither is kept
    ask(device, DRAWN, shape);
    if (!--in<uint16_t>(shape, 4)) ask(shape, 4);
    card_dropped(corners);
}
// two triangles of a square about the middle: which corner each of the six is
struct Which { bool is_right, is_low; };
constexpr Which SIX[] = {{false, false}, {true, false}, {false, true}, {false, true}, {true, false}, {true, true}};
void __thiscall portrait_drawn(uint8_t *self, uint32_t cleared) {   // the thing on a page twice as fine, then that on the picture, within its edge
    g_repeats_zzzzzzzzc++;
    enum : uint32_t { PICTURES = 0x12f46dc, PICTURE = 0x2c, MODEL = 0x14, TURNED = 0x18, STYLES = 0x85bc70, WAY = 0x40, PAGE_WAY = 0x34, FINEST = 0x100, TIMER = 0x130bca0, SIX_MANY = 6 };
    enum Device : uint32_t { BEGINS = 0x34, CLEARED = 0x3c, ENDS = 0x50, SET = 0xa4, DRAWS_WITH = 0xac, WITH_VIEW = 0xb0, WITHIN = 0xc4, DRAWS_ON = 0xc8, DRAWN_ON = 0xcc, CLEARS = 9, ALL_OF_IT = 0xf };
    enum Sized : uint32_t { ITS_WIDE = 4, ITS_HIGH = 8 };
    enum How : uint32_t { PLAIN = 0x201, WITH_PICTURE = 0x1201 };
    constexpr float EDGE = 0.600000024f;
    void *const picture = in<void *>(tell<void *>(0x49a4a0, at<void *>(PICTURES), in(self, PICTURE)), 4), *const device = at<void *>(DEVICE);
    Matrix pose;
    ((void(__fastcall *)(Matrix *, uint32_t))0x85cb30)(&pose, in(self, TURNED));
    struct { Padded corner, across, up; } box;
    ((void(__fastcall *)(uint32_t, uint32_t, void *))0x864760)(in(self, MODEL), in(self, TURNED), &box);
    const Place &corner = box.corner.is, &across = box.across.is, &up = box.up.is;
    const float wide = kept(root(squared<21>(across.x, across.y, across.z))), high = kept(root(squared<21>(up.x, up.y, up.z)));
    const Exact front_z = (Exact)up.y * across.x - (Exact)across.y * up.x;
    Place front = {kept((Exact)up.z * across.y - (Exact)up.y * across.z), kept((Exact)across.z * up.x - (Exact)up.z * across.x), 1};
    const Exact length = root(squared<12>(front.x, front.y, front_z));
    if (length != 0) {
        const Exact once = 1.0f / length;
        front = {kept(front.x * once), kept(front.y * once), kept(front_z * once)};
    }
    Matrix lens, eye;
    tell(0x4664e0, &lens, 1.0f, 1000.0f, wide, high);
    const Exact middle_y = ((Exact)corner.y + (Exact)across.y * 0.5f) + (Exact)up.y * 0.5f;
    const Place middle = {kept((Exact)kept((Exact)kept((Exact)across.x * 0.5f) + corner.x) + kept((Exact)up.x * 0.5f)), kept(middle_y), kept((Exact)kept((Exact)corner.z + (Exact)across.z * 0.5f) + (Exact)up.z * 0.5f)};
    const Place from = {kept(middle.x + (Exact)front.x * -100.0f), kept(kept((Exact)front.y * -100.0f) + middle_y), kept((Exact)kept((Exact)front.z * -100.0f) + middle.z)};
    looks_from(eye, from, middle, of_length_one(up, root(squared<21>(up.x, up.y, up.z))));
    ask(device, PUT_AT, 2u, &lens);
    ask(device, PUT_AT, 1u, &eye);
    ask(device, PUT_AT, 0u, &pose);
    uint8_t *const style = of<uint8_t *>(0x85a560, called<void *>(STYLES));
    ask(device, DRAWS_ON, style);
    const auto twice = [&] { return ask<int32_t>(picture, ITS_WIDE) * 2; };   // (the picture is taken for a square: its height is never asked for)
    const int32_t twice_wide = twice(), twice_high = twice();
    const auto share = [](int32_t dots) { return kept((Exact)(dots > (int32_t)FINEST ? (int32_t)FINEST : dots) * 0.00390625f); };
    const float share_wide = share(twice_wide), share_high = share(twice_high);
    void *const onto = ask<void *>(device, DRAWN_ON);
    ask(onto, ITS_WIDE);
    ask(onto, ITS_HIGH);
    struct { int32_t x, y, wide, high; float nearest, farthest; } area = {0, 0, 0, 0, 0, 1};
    area.wide = whole((Exact)ask<int32_t>(onto, ITS_WIDE) * share_wide);
    area.high = whole((Exact)ask<int32_t>(onto, ITS_HIGH) * share_high);
    ask(device, WITHIN, &area);
    {
        const Counted counted(TIMER);
        ask(device, CLEARED, 0u, 0u, 7u, ~0u, 1.0f, 0u);
        ask(device, BEGINS);
        tell(0x85b3c0, self, &pose, in(self, MODEL), 0u);
    }
    ask(device, ENDS);
    ask(device, DRAWS_ON, picture);
    ask(at<void *>(DEVICE), SET, (uint32_t)CLEARS, cleared);
    ask(device, BEGINS);
    looks_from(eye, {0, 0, -100}, {0, 0, 0}, {0, 1, 0});
    ask(device, PUT_AT, 1u, &eye);
    pose = UNMOVED;
    ask(device, PUT_AT, 0u, &pose);

    const Exact right = (Exact)wide * EDGE, top = (Exact)high * EDGE;
    const auto place = [&](const Which &which) { return Place{kept(which.is_right ? right : -right), kept(which.is_low ? -top : top), 0}; };
    const auto filled = [&](uint32_t how, auto put) {
        void *const corners = card_vertices(SIX_MANY, how);
        if (uint32_t *to = card_opened<uint32_t>(corners, SIX_MANY))
            for (const Which &which : SIX) {
                const Place its = place(which);
                memcpy(to, &its, sizeof its);
                to[3] = ~0u;
                to = put(to + 4, which);
            }
        card_closed(corners);
        return corners;
    };
    void *const plain = filled(PLAIN, [](uint32_t *to, const Which &) { return to; });
    void *const plain_shape = shape_of(plain);
    ask(device, WITH_VIEW, in(called<void *>(STYLES), PAGE_WAY), at(CAMERA_VIEW));
    shape_shown(device, plain_shape, plain);

    uint32_t state[8];
    const uint8_t unknown = 0, *const u = &unknown;   // (what it is not asked for)
    const uint32_t one = 1, way = in(style, WAY);
    ask(device, DRAWS_WITH, way, tell(0x8534a0, state, &one, u, u, u, u, u, u, u, u, u, u, u, u, u, u, u));
    void *const pictured = filled(WITH_PICTURE, [&](uint32_t *to, const Which &which) {
        const auto along = [](float share, bool is_far) { return kept((Exact)share * (is_far ? 1.10000002f : -0.100000001f)); };
        const float its[] = {along(share_wide, which.is_right), along(share_high, which.is_low)};
        memcpy(to, its, sizeof its);
        return to + 2;
    });
    void *const shape = shape_of(pictured);
    const auto half_dot = [&](float all, uint32_t side) { return (Exact)all / ask<int32_t>(ask<void *>(device, DRAWN_ON), side); };
    pose[12] = kept((Exact)kept(half_dot(wide, ITS_WIDE)) * -0.5f);
    pose[13] = kept(half_dot(high, ITS_HIGH) * -0.5f);
    pose[14] = 0;
    ask(device, PUT_AT, 0u, &pose);
    shape_shown(device, shape, pictured);
    ask(device, ENDS);
    ask(at<void *>(DEVICE), SET, (uint32_t)CLEARS, (uint32_t)ALL_OF_IT);
    ask(device, DRAWS_ON, 0u);
}

// ---- 0x5e0350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Place straight(Exact x, Exact y, Exact z) {   // a unit long, or straight on along z
    const Exact length = root(squared<21>(x, y, z));
    if (length == 0) return {0, 0, 1};
    const Exact once = 1.0f / length;
    return {kept(x * once), kept(y * once), kept(z * once)};
}
struct Upright { Exact x, y, z; };
Upright way_up(const Place &its) {
    const Exact length = root(squared<21>(its.x, its.y, its.z));
    if (length == 0) return {0, 0, 1};
    const float once = kept(1.0f / length);
    return {(Exact)its.x * once, (Exact)its.y * once, (Exact)its.z * once};
}
bool __thiscall seat_on_line(uint8_t *self, uint8_t *car, uint8_t *piece, float gone, Place *to, Turn *turned) {
    g_repeats_zzzzzzzzc++;
    enum : uint32_t { SHAPE = 0x40, SHAPE_KIND = 0x94, FLAGS = 0x18, HAS_SEATS = 0xe00, STAGE = 0x60, TRAIN = 0x510d30, IS_BETWEEN = 0x5dbbf0, STRETCHES = 0x13c, MANY = 0x140, SEATED = 0xfc, OBJECT = 0x12f537c };
    enum Car : uint32_t { LEFT_AT = 0x1a0, IS_LEFT = 0x250, WAITS_AT = 0x27c };
    enum Stage : uint32_t { WAITS = 0x1e, STOPPED = 0x26, LAST_STOPPED = 0x2c, ENDED = 0x32 };
    enum Object : uint32_t { RIDE_LOOK = 0x29c, ONE_RAIL = 0xb0, OTHER_RAIL = 0xb4, RAIL_LENGTH = 0xc };
    struct Stretch { uint32_t unknown00; float from; uint32_t unknown08[2]; float until; uint32_t unknown14[3]; };
    struct Seated { uint32_t reference[5]; uint8_t *object; uint8_t is_found, unknown19[3]; };
    if (!(in(ask<void *>(piece + SHAPE, SHAPE_KIND), FLAGS) & HAS_SEATS)) return true;
    const auto train = [&] { return of<uint8_t *>(TRAIN, car); };
    const uint32_t stage = in(train(), STAGE);
    if ((stage >= STOPPED && stage <= LAST_STOPPED) || stage == ENDED) return true;
    const auto is_between = [&](float its, float from, float until) { return tell<uint8_t>(IS_BETWEEN, self, its, from, until) != 0; };
    const Stretch *const all = in<const Stretch *>(self, STRETCHES);
    const int32_t many = in<int32_t>(self, MANY);
    int32_t which = 0;
    while (which < many && !is_between(gone, all[which].from, all[which].until)) which++;
    if (which == many) return false;
    if (car[IS_LEFT] && in<float>(car, LEFT_AT) < 0) return false;
    uint8_t *const object = reference(in<uint8_t *>(self, SEATED), which * sizeof(Seated)).its<OBJECT>();
    uint8_t *const its_train = train();
    if (in(its_train, STAGE) == WAITS && which == in<int32_t>(its_train, WAITS_AT) && in(object, STAGE) != STOPPED && in(object, STAGE) != ENDED) return false;
    uint8_t *const look = in<uint8_t *>(object, RIDE_LOOK);
    void *const one = in<void *>(look, ONE_RAIL), *const other = in<void *>(look, OTHER_RAIL);
    const float half = kept(((Exact)in<float>(other, RAIL_LENGTH) + in<float>(one, RAIL_LENGTH)) * 0.5f);
    const Stretch &its = in<const Stretch *>(self, STRETCHES)[which];
    const float half_until = kept((Exact)half + its.from);
    const float turns_at = kept((half_until - of<Exact>(0x5a1dc0, of<void *>(0x59acc0, of<void *>(0x5d48d0, self)))) + 0.00100000005f);
    const float from = its.from;
    const bool is_first = is_between(kept(of<Exact>(0x55f590, train())), from, turns_at);
    const float share = kept((is_first ? (Exact)gone - its.from : half - ((Exact)its.until - gone)) / half);
    struct Point { Padded at, up; } left, right;
    const auto on = [&](void *rail, Point &point) { return tell<uint8_t>(0xbcc740, rail, kept((Exact)in<float>(rail, RAIL_LENGTH) * share), &point.at, &point.up, 0u, 0u) != 0; };
    if (!on(one, left) || !on(other, right)) return false;

    const Place &a = left.at.is, &b = right.at.is;
    *to = {kept(((Exact)b.x + a.x) * 0.5f), kept((Exact)kept((Exact)b.y + a.y) * 0.5f), kept((Exact)kept((Exact)b.z + a.z) * 0.5f)};
    const Place side = straight((Exact)b.x - a.x, kept((Exact)b.y - a.y), (Exact)b.z - a.z);
    const Upright left_up = way_up(left.up.is), right_up = way_up(right.up.is);
    const Place up = straight(kept(right_up.x + kept(left_up.x)), kept(right_up.y + left_up.y), (Exact)kept(right_up.z) + left_up.z);
    tell(0xbed970, turned, &up, &side);
    turned->times = 0;

    Matrix pose;   // (the seat's own)
    tell(0x4cc210, tell<void *>(0x561240, object, 0u), &pose);
    const Exact x = summed<210>((Exact)to->x * pose[0], (Exact)to->y * pose[4], (Exact)to->z * pose[8]) + pose[12];
    const Exact y = summed<201>((Exact)to->x * pose[1], (Exact)to->y * pose[5], (Exact)to->z * pose[9]) + pose[13];
    const Exact z = summed<201>((Exact)to->x * pose[2], (Exact)to->y * pose[6], (Exact)to->z * pose[10]) + pose[14];
    *to = {kept(x), kept(y), kept(z)};
    const Turn within = turn_in(pose);
    Turn whole_turn;
    for (uint32_t r = 0; r < 3; r++) {
        const Place &row = turned->row(r);
        const auto sum = [&](uint32_t k, bool is_as_first) {
            const Exact by_x = (Exact)((const float *)within.rows[0])[k] * row.x, by_y = (Exact)((const float *)within.rows[1])[k] * row.y, by_z = (Exact)((const float *)within.rows[2])[k] * row.z;
            return kept(k ? summed<120>(by_x, by_y, by_z) : is_as_first ? summed<21>(by_x, by_y, by_z) : summed<102>(by_x, by_y, by_z));
        };
        const Place its_row = {sum(0, !r), sum(1, !r), sum(2, !r)};
        memcpy(whole_turn.rows[r], &its_row, sizeof its_row);
    }
    for (uint32_t r = 0; r < 3; r++) memcpy(turned->rows[r], whole_turn.rows[r], sizeof(Place));
    return true;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x408a90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZZC::SparksDrawn", 0x408a90, first_0x408a90, (&sparks_drawn), &g_repeats_zzzzzzzzc);
static const uint8_t first_0x85bd40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZC::PortraitDrawn", 0x85bd40, first_0x85bd40, (&portrait_drawn), &g_repeats_zzzzzzzzc);
static const uint8_t first_0x5e0350[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x64, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZZC::SeatOnLine", 0x5e0350, first_0x5e0350, (&seat_on_line), &g_repeats_zzzzzzzzc);
