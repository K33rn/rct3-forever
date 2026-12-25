// One thrown out of a car: how it flies, and the limp body it becomes.
#include "land_heights.h"
#include "matrix_sums.h"
#include "slide_edges.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzv;

struct Thrown {
    enum : uint32_t { RIPPLES = 1, RIPPLED = 2 };
    uint32_t functions;
    uint8_t unknown[0x3c];
    uint32_t marks, who;
    uint8_t unknown_two[8];
    Point at;
    uint32_t unknown_three;
    Point speed;
    uint32_t unknown_four;
    Turned turned;
    uint8_t unknown_five[0xc];
    Point spin;
    uint8_t unknown_six[8], car[0x1c];
    enum : uint32_t { FLIES = 1, LIES = 2, GONE = 3 } state;
    uint32_t unknown_seven;
    int32_t hits;
    float lasts;
    uint32_t unknown_eight;
    void *model;
    uint8_t unknown_nine[0x38], is_limp, unknown_ten[3];
    struct Body *body;
    uint8_t unknown_eleven[8];
    Point middle;
    uint32_t unknown_twelve;
    Thrown *behind;
    float until_next;
    void becomes(uint32_t next) { ask(this, 0x20, next); }
};
static_assert(__builtin_offsetof(Thrown, at) == 0x50 && __builtin_offsetof(Thrown, turned) == 0x70 && __builtin_offsetof(Thrown, spin) == 0xb0 && __builtin_offsetof(Thrown, car) == 0xc4 && __builtin_offsetof(Thrown, state) == 0xe0);
static_assert(__builtin_offsetof(Thrown, model) == 0xf4 && __builtin_offsetof(Thrown, is_limp) == 0x130 && __builtin_offsetof(Thrown, middle) == 0x140 && __builtin_offsetof(Thrown, until_next) == 0x154);
struct Body {
    enum : uint32_t { ON_LAND = 4, IN_WATER = 8, IS_LOOSE = 0x200, IS_FIRST = 0x800, IS_FREE = 0x2000 };
    uint8_t unknown[0xc];
    uint8_t **points;
    int32_t many;
    uint8_t unknown_two[8];
    Body *behind;
    uint8_t unknown_three[8];
    float drag;
    uint8_t unknown_four[0xc];
    float stiff;
    uint8_t unknown_five[4];
    float still;
    uint32_t marks;
};
static_assert(__builtin_offsetof(Body, stiff) == 0x38 && __builtin_offsetof(Body, marks) == 0x44);
void *car_of(Thrown *self) { return part<void, 0x12f50d4>(self->car); }
bool is_free(Thrown *self) { return tell<uint8_t>(0x506dd0, self); }
bool is_open(Thrown *self) { return of<uint8_t>(0x51b350, car_of(self)); }
void moved(Thrown *self, const Matrix4 &to, float seconds) {
    tell(0x869400, self->model, &to);
    tell(0x868000, self->model, seconds);
}
Matrix4 placed(const Turned &turned, const Point &where) {
    Matrix4 to;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) to.m[r][c] = turned.rows[r][c];
        to.m[r][3] = 0;
    }
    to.m[3][0] = where.x, to.m[3][1] = where.y, to.m[3][2] = where.z, to.m[3][3] = 1;
    return to;
}
// `by`, moved by `off` first
Matrix4 moved_first(const Point &off, const Matrix4 &by, Orders4 &orders) {
    const float offs[] = {off.x, off.y, off.z};
    Matrix4 to;
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            const char *const order = orders[r][c];
            const auto part = [&](int i) -> Exact {
                const int k = order[i] - '0';
                return k == r ? (Exact)by.m[k][c] : r == 3 ? (Exact)offs[k] * by.m[k][c] : (Exact)kept((Exact)by.m[k][c] * 0.0f);
            };
            to.m[r][c] = kept(((part(0) + part(1)) + part(2)) + part(3));
        }
    return to;
}

// ---- 0x508360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// those near told that one flies by, but on one kind of ride
void those_near_told(Thrown *self, const Point &where) {
    const uint8_t *const ride = of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, field<void *>(of<void *>(0x560f80, of<void *>(0x510d30, car_of(self))), 0x6f4)));
    if (*ride == 0x13) return;
    struct { uint32_t functions, still_to_visit[64], many; } message;
    message.functions = 0xf36bc8, message.many = 0;
    if (!at(0x1306cd0))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    tell(0x7bb470, at<void *>(0x1306cd0), &where, 8.0f, &message);
}
void made_ready(uint8_t *it) {
    if (!(it[0x2c] & 1)) of(0x800860, it);
}
uint8_t *made_known(uint32_t address, uint32_t size, uint32_t make) {
    if (void *const room = memory(size)) tell(make, room, 0u, 0u, 0u);
    made_ready(at<uint8_t *>(address));
    return at<uint8_t *>(address);
}
void limp_moves(Thrown *self, float seconds) {
    Matrix4 now;
    tell(0xa6d7b0, self->body, &now);
    const Point where = {now.m[3][0], now.m[3][1], now.m[3][2]};
    Turned turned;
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) turned.rows[r][c] = now.m[r][c];
    squared(turned, turned.rows[2], turned.rows[1]);
    turned.turns = 0;
    those_near_told(self, where);
    if (self->body->still > 1.0f) self->becomes(Thrown::LIES);
    if (!self->body) return;
    static const Orders4 ORDERS = {{"2310", "0231", "0231", "0231"}, {"1203", "1230", "1230", "1230"}, {"2031", "2310", "2310", "2310"}, {"1203", "0123", "0123", "0123"}};
    moved(self, moved_first(self->middle, now, ORDERS), seconds);
    self->at = where;
    Point room;
    self->speed = *tell<const Point *>(0xa6ed40, self->body, &room);
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) self->turned.rows[r][c] = turned.rows[r][c];
    self->turned.turns = turned.turns;
    // rings on the water where it lies, now and then
    if (!is_free(self) || !is_open(self) || self->marks & Thrown::RIPPLES) return;
    if (!(self->body->marks & (Body::IN_WATER | Body::ON_LAND)) || self->marks & Thrown::RIPPLED) return;
    const Point here = self->at;
    const float level = kept(((Exact)here.y - 0.25f) * at<const float>(0x1106d08));
    Exact up = level;
    __asm__("frndint" : "+t"(up));
    const int32_t layer = whole(kept((Exact)level <= up ? up : up + 1.0f));
    uint8_t *const water = at(0x133a270) ? at<uint8_t *>(0x133a270) : made_known(0x133a270, 0x178, 0x947720);
    tell(0x9024b0, field<void *>(water, 0x154), layer, here.x, here.z, 2.0f, 10.0f, 0u);
    self->until_next = 0.2f;
    self->marks |= Thrown::RIPPLES;
}
void flies(Thrown *self, float seconds) {
    Point &pull = at<Point>(0x12f5080);
    uint8_t &is_known = at<uint8_t>(0x12f5090);
    if (!(is_known & 1)) is_known |= 1, pull = {0, -9.8100004f, 0};
    const Point down = pull;
    const Exact by_y = (Exact)down.y * seconds, by_z = (Exact)down.z * seconds;
    const Point faster = {kept((Exact)kept((Exact)down.x * seconds) + self->speed.x), kept(by_y + self->speed.y), kept(by_z + self->speed.z)};
    Turned turned = self->turned;
    Point spin = self->spin, step = {kept((Exact)faster.x * seconds), kept((Exact)faster.y * seconds), kept((Exact)faster.z * seconds)}, where = self->at, speed;
    if (tell<uint8_t>(0x506a20, self, &where, &step, &spin, seconds)) {   // it met something: as fast as it got
        const float inverse = kept(1.0f / (Exact)seconds);
        speed = {kept((Exact)inverse * step.x), kept((Exact)step.y * inverse), kept((Exact)step.z * inverse)};
    } else {
        const Exact x = (Exact)kept((Exact)down.x * seconds) + self->speed.x, y = (Exact)down.y * seconds + self->speed.y;
        speed = {kept(x), kept(y), kept((Exact)down.z * seconds + self->speed.z)};
        where = {kept((Exact)kept(x * seconds) + self->at.x), kept((Exact)kept(y * seconds) + self->at.y), kept((Exact)kept((Exact)speed.z * seconds) + self->at.z)};
    }
    those_near_told(self, where);
    // whom it hits
    struct { uint8_t unknown[0x2c]; int32_t many; uint8_t unknown_two[4]; } hit;
    tell(0x506130, &hit, of<void *>(0x510d30, car_of(self)));
    void *&all = at<void *>(0x12f4634);
    if (!all) {
        void *const room = memory(0x24);
        all = room ? of<void *>(0x48a400, room) : nullptr;
    }
    tell(0x48c8e0, all, &where, self->who, &hit);
    if (hit.many) self->hits += hit.many, self->becomes(Thrown::LIES);
    uint8_t *ground = at<uint8_t *>(0x1311650);
    if (!ground) {
        tell(0x8d41b0, made_known(0x1311650, 0x98, 0x8d63a0), 0x5au, 0x5au);
        ground = at<uint8_t *>(0x1311650);
    }
    made_ready(ground);
    const float *const bottom = field<const float *>(ground, 0x54);
    if (bottom && where.y < bottom[0x68 / 4]) self->becomes(Thrown::LIES);
    // and turns over
    const Exact by_x = (Exact)spin.x * seconds, round_z = (Exact)spin.z * seconds;
    const float x = kept(by_x), y = kept((Exact)spin.y * seconds);
    const Exact exactly = root((by_x * x + (Exact)y * y) + round_z * round_z);
    const float angle = kept(exactly);
    if (exactly > 9.99999968e-21f) {
        const Exact inverse = 1.0f / (Exact)angle;
        const float by = kept(inverse);
        const Point about = {kept((Exact)by * x), kept((Exact)by * y), kept(round_z * inverse)};
        Exact it = angle;
        __asm__("fsin" : "+t"(it));
        const float sine = kept(it);
        it = angle;
        __asm__("fcos" : "+t"(it));
        const float cosine = kept(it);
        for (auto &row : turned.rows) tell(0xbfb1c0, row, &about, sine, cosine);
    }
    if (++turned.turns > 100) squared(turned, turned.rows[2], turned.rows[1]), turned.turns = 0;
    moved(self, placed(turned, where), seconds);
    self->at = where, self->speed = speed, self->spin = spin;
    for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) self->turned.rows[r][c] = turned.rows[r][c];
    self->turned.turns = turned.turns;
    of(0x4882d0, &hit);
}
void __thiscall thrown_moves(Thrown *self, float seconds) {
    g_repeats_zzv++;
    if ((self->marks & (Thrown::RIPPLES | Thrown::RIPPLED)) == Thrown::RIPPLES) {
        const Exact left = (Exact)self->until_next - seconds;
        self->until_next = kept(left);
        if (left < 0) self->marks = (self->marks & ~Thrown::RIPPLES) | Thrown::RIPPLED;
    }
    if (seconds <= 0 || !self->model) return;
    if (self->state == Thrown::GONE) return;
    if (self->state == Thrown::LIES || (self->state == Thrown::FLIES && self->is_limp)) {
        const Exact left = (Exact)self->lasts - seconds;
        self->lasts = kept(left);
        if (left < 0) self->becomes(self->state == Thrown::LIES ? Thrown::GONE : Thrown::LIES);
    }
    if (self->state == Thrown::GONE) return;
    if (self->is_limp && self->body) limp_moves(self, seconds);
    else flies(self, seconds);
}

// ---- 0x506ed0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// each point of the body as fast as what is thrown, and as its spin takes it, and a little to any side
void points_thrown(Thrown *self, const Matrix4 &placed) {
    const Point spin = self->spin;
    const auto turned = [&](int c) { return ((((Exact)spin.y * placed.m[1][c] + (Exact)spin.z * placed.m[2][c]) + (Exact)spin.x * placed.m[0][c]) + (Exact)placed.m[3][c] * 0.0f); };
    const float x = kept(turned(0)), y = kept(turned(1));
    const Exact z = turned(2);
    const float fast = kept(root(((Exact)x * x + z * z) + (Exact)y * y));
    Point about = {0, 1, 0};
    if (fast > 0) {
        const Exact inverse = 1.0f / (Exact)fast;
        about = {kept(inverse * x), kept(inverse * y), kept(z * inverse)};
    }
    for (int32_t i = 0; i < self->body->many; i++) {
        uint8_t *const point = self->body->points[i];
        const Point &its = field<Point>(point, 0x10);
        const Point speed = self->speed;
        Point goes = speed;
        const Exact off_x = (Exact)its.x - placed.m[3][0], off_y = (Exact)its.y - placed.m[3][1];
        const float off_z = kept((Exact)its.z - placed.m[3][2]);
        const Exact along = (off_x * about.x + (Exact)off_z * about.z) + off_y * about.y;
        const Point off = {kept(off_x - about.x * along), kept(off_y - kept(about.y * along)), kept((Exact)off_z - kept(about.z * along))};
        const Exact exactly = root(squared<21>(off.x, off.y, off.z));
        if (exactly > 0) {
            const float away = kept(exactly);
            const Exact its_speed = (Exact)away * fast, inverse = 1.0f / (Exact)away;
            const Exact out_x = off.x * inverse, out_y = off.y * inverse, out_z = off.z * inverse;
            const Point way = {kept(about.y * out_z - out_y * about.z), kept(about.z * out_x - out_z * about.x), 0};
            const Exact way_z = out_y * about.x - about.y * out_x;
            goes = {kept((Exact)kept(way.x * its_speed) + speed.x), kept((Exact)kept(way.y * its_speed) + speed.y), kept(way_z * its_speed + speed.z)};
        }
        const auto any = [] { return (singleton<Exact>(0x475180) - 0.5f) * 0.5f; };
        const float any_z = kept(any()), any_y = kept(any());
        const Exact any_x = any();
        goes = {kept(any_x + goes.x), kept((Exact)goes.y + any_y), kept((Exact)goes.z + any_z)};
        tell(0xa6b2a0, point, &goes);
    }
}
uint8_t __fastcall made_limp(Thrown *self) {
    g_repeats_zzv++;
    if (!self->is_limp) return true;
    struct { Point at; float unknown; } low, high;
    ((void(__fastcall *)(void *, void *, void *))0x864150)(field<void *>(self->model, 0xc), &low, &high);
    if (low.at.x >= high.at.x) low.at = {-0.5f, -0.5f, -0.5f}, high.at = {0.5f, 0.5f, 0.5f};
    const Point &a = low.at, &b = high.at;
    const Point middle = {kept((Exact)kept((Exact)b.x + a.x) * 0.5f), kept(((Exact)b.y + a.y) * 0.5f), kept(((Exact)b.z + a.z) * 0.5f)};
    self->middle = {-middle.x, -middle.y, -middle.z};
    const Point half = {kept(((Exact)kept((Exact)b.x - a.x) * 0.5f) * 0.75f), kept((((Exact)b.y - a.y) * 0.5f) * 0.75f), kept((Exact)kept(((Exact)b.z - a.z) * 0.5f) * 0.75f)};
    static const Orders4 ORDERS = {{"2130", "0213", "0213", "0213"}, {"1203", "1203", "1203", "1203"}, {"2013", "2013", "2013", "2013"}, {"2103", "2103", "2103", "2103"}};
    Matrix4 where = moved_first(middle, placed(self->turned, self->at), ORDERS);
    for (int r = 0; r < 3; r++) where.m[r][3] = 0;
    where.m[3][3] = kept((((Exact)middle.x + middle.y) + middle.z) * 0.0f + 1.0f);
    const Point &speed = self->speed;
    const float stiff = kept(4.0f / (root(squared<120>(speed.x, speed.y, speed.z)) + 0.5f));
    void *const room = memory(0xb0);
    self->body = room ? tell<Body *>(0xa77740, room, &where, 1u, &half, 0.00100100099f) : nullptr;
    points_thrown(self, where);
    tell(0xa7a000, self->body, 0u);
    tell(0xa6c960, self->body, 0.999f);
    tell(0xa6c9a0, self->body, 0.95f);
    self->body->marks |= Body::IS_LOOSE;
    self->body->drag = 0.1f;
    self->body->stiff = stiff;
    car_of(self);
    self->body->behind = self->behind ? self->behind->body : nullptr;
    if (!is_free(self) || !is_open(self)) {
        self->body->marks |= Body::IS_FREE;
        self->body->marks |= Body::IS_FIRST;
    }
    return true;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x508360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa1, 0x96, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZV::ThrownMoves", 0x508360, first_0x508360, (&thrown_moves), &g_repeats_zzv);
static const uint8_t first_0x506ed0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x6e, 0x95, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZV::MadeLimp", 0x506ed0, first_0x506ed0, (&made_limp), &g_repeats_zzv);
