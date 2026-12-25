// Turns read from matrices, a ride's car on its way in and out, a panel's round buttons, and the lines that show a skeleton.
#include "exact_math.h"
#include "matrix_sums.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zw;

struct Point {
    float x, y, z;
    float &operator[](int i) { return (&x)[i]; }
    const float &operator[](int i) const { return (&x)[i]; }
    Point turned_round() const { return {-x, -y, -z}; }
};
struct Turn3 {   // a turn as the game keeps one: three rows, and how often it has been used
    float rows[3][4];
    uint32_t uses;
};
Exact chance() { return ((Exact(__cdecl *)())0x475180)(); }
Exact left_over(Exact v, float by) {   // (by the game's own division)
    int a, c, d;
    __asm__ volatile("flds %4\n\tmovl $0xddd39a, %%eax\n\tcalll *%%eax" : "+t"(v), "=a"(a), "=c"(c), "=d"(d) : "m"(by) : "memory", "cc", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return v;
}
Exact sine(Exact v) {
    __asm__("fsin" : "+t"(v));
    return v;
}
Exact cosine(Exact v) {
    __asm__("fcos" : "+t"(v));
    return v;
}

// ---- 0xb024b0: something that goes round a path: put a little further along it, and both turns kept, where it was and where it is to be -------------
struct Quaternion {
    float part[4];   // x y z, and how far
};
// The largest of the four is found from the matrix's middle line, the others from it.
Quaternion turn_of(const float (&m)[3][4]) {
    Quaternion to;
    int largest = 3;
    const Exact all = ((Exact)m[2][2] + m[1][1]) + m[0][0];
    if (!(all > 0)) largest = m[0][0] > m[1][1] && m[0][0] > m[2][2] ? 0 : m[1][1] > m[2][2] ? 1 : 2;
    // the first of the others in turn is taken off first
    const int next = largest == 0 ? 1 : 0, last = largest == 2 ? 1 : 2;
    const Exact squared = largest == 3 ? all : ((Exact)m[largest][largest] - m[next][next]) - m[last][last];
    to.part[largest] = kept(root(squared + 1.0f) * 0.5f);
    const Exact by = 0.25f / (Exact)to.part[largest];
    for (int i = 0; i < 4; i++) {
        if (i == largest) continue;
        if (i == 3 || largest == 3) {
            const int about = i == 3 ? largest : i, a = (about + 1) % 3, b = (about + 2) % 3;
            to.part[i] = kept(((Exact)m[a][b] - m[b][a]) * by);
        } else to.part[i] = kept(((Exact)m[i][largest] + m[largest][i]) * by);
    }
    return to;
}

struct Rounder {
    uint8_t unknown[0x170];
    float now[3][4];
    uint8_t unknown_two[0x10];
    Point place;
    uint8_t unknown_three[0x48];
    float along;
    uint8_t unknown_four[0xd8];
    uint8_t is_ready;
    uint8_t unknown_five[3];
    uint8_t path[0x1c];
    float passed[2];
    uint8_t unknown_six[8];
    Quaternion from, to;
    Point from_place;
};
static_assert(__builtin_offsetof(Rounder, place) == 0x1b0 && __builtin_offsetof(Rounder, along) == 0x204 && __builtin_offsetof(Rounder, is_ready) == 0x2e0 && __builtin_offsetof(Rounder, path) == 0x2e4 &&
              __builtin_offsetof(Rounder, passed) == 0x300 && __builtin_offsetof(Rounder, from) == 0x310 && __builtin_offsetof(Rounder, from_place) == 0x330);

void __fastcall further_round(Rounder *self) {
    g_repeats_zw++;
    void *const path = ref_interface<0x13ce968>(self->path);
    if (!path) {
        self->is_ready = 0;
        return;
    }
    self->along = kept(left_over(chance() * 3.1415927f + self->along, 6.2831855f));
    self->passed[0] = self->passed[1] = 0;
    self->from = turn_of(self->now);
    self->from_place = self->place;
    Point way, up;
    tell(0xb01420, self, path, self->along, &way, &up);
    up = {0, 1, 0};
    Turn3 turned;
    tell(0xbedac0, &turned, &way, &up);
    self->to = turn_of(turned.rows);
    self->is_ready = 1;
}

// ---- 0x776da0: everyone in it told how long to wait and what to do meanwhile, by what is going on -------------------------------------------------
void __fastcall waits_told(uint8_t *self) {
    g_repeats_zw++;
    struct Wait { bool is_known; float least[2], most[2]; };
    static constexpr Wait WAITS[11] = {{true, {1, 6}, {4, 13}}, {true, {0, 5}, {4, 12}}, {true, {-1, 5}, {3, 12}}, {true, {-1, 6}, {3, 10}}, {true, {1, 6}, {4, 13}}, {true, {0, 5}, {3, 11}}, {true, {-3, 4}, {3, 6}},
                                       {true, {-3, 4}, {3, 6}}, {}, {}, {}};
    const uint32_t going_on = field(self, 0x44);
    const Wait &wait = WAITS[going_on];
    if (wait.is_known) {
        float times[2][2];
        for (int i = 0; i < 2; i++) {
            const Exact time = (chance() * ((Exact)wait.most[i] - wait.least[i]) + wait.least[i]) - 0.25f;
            times[i][0] = kept(time), times[i][1] = kept(time + 0.5f);
        }
        uint32_t what = 1;
        switch (going_on) {
            case 0: case 4: what = chance() > 0.5f ? 2 : 3; break;
            case 1: case 3: what = chance() > 0.5f ? 1 : 2; break;
            case 2: case 5: what = chance() > 0.4f ? 1 : 2; break;
            case 6: case 7: what = chance() > 0.7f ? 0 : 1; break;
        }
        for (int32_t i = 0; i < field<int32_t>(self, 0x48); i++) {
            const auto one = [&] { return part_of(field<uint8_t *>(self, 0x60) + i * 0x14 + 4, 0x130654c); };
            tell(0x758ef0, one(), &times[0][0]);
            tell(0x758bb0, one(), what, 0u);
        }
    }
    field<uint8_t>(self, 0x1a0) = 1;
}

// ---- 0x73cc10: a car taken along a path of its own, from the ride's place and back ------------------------------------------------------------------
struct Taken {
    uint8_t unknown[0x50];
    Matrix4 place;
    uint8_t unknown_two[0x88];
    float speed;
    uint8_t unknown_three[0x78];
    int32_t state;
    uint8_t unknown_four[0xc];
    float waits;
    uint8_t unknown_five[0x3d8];
    Point home_way;
    uint32_t unknown_six;
    Point home;
    uint8_t unknown_seven[5];
    uint8_t is_whole;
    uint8_t unknown_eight[0xe];
    float along;
    uint8_t is_back;
    uint8_t unknown_nine[3];
    void *path;
    uint32_t unknown_ten;
    Matrix4 from;
    float length;
    int32_t state_after;

    enum : int32_t { BEGUN = 0xb, PUT, TO_IT, ON_IT, OFF_IT };
    struct Where {
        Point place, way;
    };
    Where on_path() {   // (going back it looks the other way)
        Where to;
        tell(0xbcc740, path, along, &to.place, &to.way, 0u, 0u);
        if (is_back) to.way = to.way.turned_round();
        return to;
    }
    bool goes_to(const Point &to, const Point &way, float step) { return tell<uint8_t>(0x7c2f40, this, &to, &way, step) != 0; }
};
static_assert(__builtin_offsetof(Taken, speed) == 0x118 && __builtin_offsetof(Taken, state) == 0x194 && __builtin_offsetof(Taken, waits) == 0x1a4 && __builtin_offsetof(Taken, home_way) == 0x580 &&
              __builtin_offsetof(Taken, home) == 0x590 && __builtin_offsetof(Taken, is_whole) == 0x5a1 && __builtin_offsetof(Taken, along) == 0x5b0 && __builtin_offsetof(Taken, path) == 0x5b8 &&
              __builtin_offsetof(Taken, from) == 0x5c0 && __builtin_offsetof(Taken, state_after) == 0x604);

uint8_t __thiscall taken_on(Taken *self, float time) {
    g_repeats_zw++;
    if (self->state < Taken::BEGUN) return 0;
    if (!self->is_whole) {
        tell(0x7cd220, self, 0u, 0u);
        self->waits = 4;
        return 0;
    }
    const float step = kept((Exact)time * self->speed);
    const Matrix4 &from = self->from;
    switch (self->state) {
        case Taken::BEGUN:
            self->along = self->length = 0;
            of(0x73bbd0, self);
            self->state = Taken::PUT;
            break;
        case Taken::PUT:
            if (!self->path || self->length < 0) {
                self->state = Taken::OFF_IT;
                break;
            }
            self->along = self->is_back ? self->length : 0;
            self->state = Taken::TO_IT;
            break;
        case Taken::TO_IT: {   // (to where the path begins)
            if (!self->path) {
                self->state = Taken::OFF_IT;
                break;
            }
            const Taken::Where begins = self->on_path();
            Point to, way;
            for (int c = 0; c < 3; c++) {
                const Exact x = (Exact)from.m[0][c] * begins.way.x;
                const Exact two = (c == 0 ? (Exact)kept(x) : x) + kept((Exact)from.m[1][c] * begins.way.y);
                way[c] = kept((c == 2 ? two : (Exact)kept(two)) + kept((Exact)from.m[2][c] * begins.way.z));
                static constexpr const char *ORDERS[3] = {"210", "021", "021"};
                to[c] = kept(row_by(&begins.place.x, from, c, ORDERS[c]) + from.m[3][c]);
            }
            if (!self->goes_to(to, way, step)) self->state = Taken::ON_IT;
            break;
        }
        case Taken::ON_IT: {
            if (!self->path) {
                self->state = Taken::OFF_IT;
                break;
            }
            const Exact along = self->is_back ? (Exact)self->along - step : (Exact)step + self->along;
            self->along = kept(along);
            if (self->is_back ? along < 0 : along > self->length) {
                self->along = self->is_back ? 0 : self->length;
                self->state = Taken::OFF_IT;
            }
            const Taken::Where now = self->on_path();
            Turn3 turned;
            tell(0xbed6e0, &turned, (const void *)0x10f2ea0, &now.way);
            Matrix4 there;
            for (int r = 0; r < 4; r++)
                for (int c = 0; c < 4; c++) there.m[r][c] = c == 3 ? r == 3 : r == 3 ? now.place[c] : turned.rows[r][c];
            static constexpr Orders4 ORDERS = {{"0123", "2103", "1203", "0213"}, {"1203", "2013", "1023", "2103"}, {"1203", "2013", "1023", "2103"}, {"0123", "2103", "1203", "0213"}};
            self->place = multiplied(there, from, ORDERS);
            break;
        }
        case Taken::OFF_IT:
            if (self->is_back || !self->goes_to(self->home, self->home_way, step)) self->state = self->state_after;
            break;
    }
    return 1;
}

// ---- 0x598d10: the buttons round a panel's dial, made when they are first wanted ----------------------------------------------------------------------
struct Area {
    float left, top, right, bottom;
};
struct Window {
    uint8_t unknown[0x7c];
    Area area;
    Exact width() const { return (Exact)area.right - area.left; }
    Exact height() const { return (Exact)area.bottom - area.top; }
};
struct Dial {   // the window it is in
    uint8_t unknown[0x16c];
    void *ride;
    uint32_t unknown_two;
    float turned;
    uint8_t unknown_three[0x20];
    Window *open, *test, *close;
};
static_assert(__builtin_offsetof(Dial, turned) == 0x174 && __builtin_offsetof(Dial, open) == 0x198 && __builtin_offsetof(Dial, close) == 0x1a0);

struct RoundButtons {
    Dial *const dial;
    const Point middle;
    const float turned;

    static constexpr float SMALLER = 0.68421054f;
    using Button = Window *Dial::*;
    void made(Button which, const char *name, uint32_t kind, uint32_t pictures, uint32_t pressed, bool is_width_kept) const {
        if (void *const room = memory(0x148)) {
            const Text text(wide_text(name));
            Text title;
            const Block *const its = tell<const Block *>(0x6a39d0, &title.block, &text.block, dial, ask(dial, 4));
            dial->*which = tell<Window *>(0x598a10, room, 0u, its, dial, kind, dial->ride, pictures, pressed);
        } else dial->*which = nullptr;
        Window *const it = dial->*which;
        const Exact wide = it->width() * SMALLER, high = it->height() * SMALLER;
        const Area smaller = {it->area.left, it->area.top, kept((is_width_kept ? (Exact)kept(wide) : wide) + it->area.left), kept((is_width_kept ? high : (Exact)kept(high)) + it->area.top)};
        tell(0x6afaf0, it, &smaller);
        tell(0x67a8a0, dial->*which, SMALLER);
    }
    void placed(Button which, float further) const {
        constexpr float FROM_MIDDLE = 25;
        Window *const it = dial->*which;
        const float half = kept(it->width() * 0.5f);
        const Exact at = (Exact)turned + further;
        const float x = kept(cosine(at) * FROM_MIDDLE + middle.x);
        const Exact top = ((Exact)kept(sine(at)) * FROM_MIDDLE + middle.y) - it->height() * 0.5f;
        Area area;
        area.left = kept((Exact)x - half);
        area.top = kept(top);
        area.right = kept(it->width() + area.left);
        area.bottom = kept(it->height() + top);
        tell(0x6b1640, it, 4u, ::at(0x12f83f0), &area);
    }
};
void *part_in(void *object, uint32_t id) { return object ? find_interface((uint8_t *)&object - 0xc, (const int32_t *)id) : nullptr; }

void __thiscall dial_buttons(uint8_t *self, const Window *panel) {
    g_repeats_zw++;
    Dial *const &dial = field<Dial *>(self, 0x1c);
    if (dial->open) return;
    const float high = kept(panel->height() * 0.5f), wide = kept(panel->width() * 0.5f);
    float from[2];
    const float *const corner = tell<const float *>(0x6ad560, (void *)panel, from);
    const RoundButtons round = {dial, {kept((Exact)wide + corner[0]), kept((Exact)high + corner[1]), 0}, dial->turned};
    round.made(&Dial::open, "Open", 2, 0x12fa870, 0x12fda54, false);
    round.made(&Dial::close, "Close", 0, 0x1300924, 0x1301628, false);
    bool has_test = part_in(dial->ride, 0x12f51b4) != nullptr;
    if (has_test)
        if (void *const tested = part_in(dial->ride, 0x12f5544)) has_test = of<uint8_t>(0x5a1920, tested) != 0;
    if (has_test) round.made(&Dial::test, "Test", 1, 0x12fed78, 0x1305694, true);
    const float further = has_test ? 0.7f : 0.35f;
    round.placed(&Dial::open, -further);
    if (has_test) round.placed(&Dial::test, 0);
    round.placed(&Dial::close, further);
}

// ---- 0x581f20: a model shown in front of whoever looks, turned as they are ------------------------------------------------------------------------------
struct Shown {
    uint32_t unknown[2];
    void *model;
    void *looker;
    int32_t which;
};

Shown *__thiscall shown_before(Shown *self, void *looker) {
    g_repeats_zw++;
    of(0x581660, self);
    self->looker = looker, self->which = -1;
    void *const what = of<void *>(0x5d4930, of<const void *>(0x5c0040, looker));
    const uint32_t name = field(tell<void *>(0xbcd1f0, field<void *>(what, 0x700), 0u), 0xc);
    void *const room = memory(0x190);
    self->model = room ? tell<void *>(0x86d3a0, room, name, 0x17u, 0u, 0u, 1u, 0u, 0u) : nullptr;
    tell(0x86d130, self->model, 3u);
    tell(0x581750, self, self->model);
    tell(0x868000, self->model, 0.00001f);
    Matrix4 back;
    of(0x5819e0, &back, self->model);
    of(0xc1fc30, &back);   // (the other way round)
    float place[4];
    Turn3 turned = {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, 0};
    const float near_enough = kept(of<Exact>(0x5bd740, self->looker) * 0.5f);
    tell(0x5c4eb0, self->looker, near_enough, place, &turned, 0.5f, 0u, 0u, 0u, 0u, 0u);
    Matrix4 there, to;
    for (int c = 0; c < 3; c++) {
        for (int r = 0; r < 3; r++) there.m[r][c] = turned.rows[r][c];
        there.m[3][c] = place[c];
    }
    for (int r = 0; r < 4; r++) {
        const float *const row = back.m[r];
        for (int c = 0; c < 3; c++) to.m[r][c] = kept(row_by(row, there, c, r == 0 && c == 2 ? "0213" : "3021"));
        to.m[r][3] = kept((((Exact)row[2] + row[1]) + row[0]) * 0.0f + row[3]);
    }
    tell(0x869400, self->model, &to);
    of(0x865500, self->model);
    return self;
}

// ---- 0xc2adf0: a skeleton in lines: each bone's from the one it hangs from, and its three axes ----------------------------------------------------------
struct Bone {
    uint8_t unknown[0x54];
    Bone *parent, *next;
    uint8_t unknown_two[0x24];
    Matrix4 back, place;   // (the first from the whole skeleton's place to its own as it was made)
};
static_assert(__builtin_offsetof(Bone, back) == 0x80 && __builtin_offsetof(Bone, place) == 0xc0);
struct Lines {
    void *to;
    float size;
    void line(const Point &from, const Point &end, uint32_t from_colour, uint32_t end_colour) const { ((void(__fastcall *)(void *, const Point *, const Point *, uint32_t, uint32_t))0xbf6e70)(to, &from, &end, from_colour, end_colour); }
    void axis(const Point &from, const float *way, uint32_t colour, bool is_last = false) const {
        Point end;
        for (int c = 0; c < 3; c++) {
            const Exact far_off = (Exact)way[c] * size;
            end[c] = kept((is_last && c ? far_off : (Exact)kept(far_off)) + from[c]);
        }
        line(from, end, colour, colour);
    }
};

void __thiscall skeleton_lines(uint8_t *self, void *to, float size, uint8_t with_first_places) {
    g_repeats_zw++;
    const Lines lines = {to, size};
    const Matrix4 nowhere = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    tell(0xc256f0, self + 0xc, 1u);
    const Bone *const all = field<const Bone *>(field<void *>(self, 0x10), 4);
    for (const Bone *bone = all->next; bone; bone = bone->next) {
        if (with_first_places) {
            const auto placed = [&](const float *at) {
                Point to_it;
                for (int c = 0; c < 3; c++) to_it[c] = kept(row_by(at, all->place, c, "210") + all->place.m[3][c]);
                return to_it;
            };
            Matrix4 first = bone->back;
            of(0xc1fc30, &first);
            const Point it = placed(first.m[3]);
            lines.line(placed(bone->parent->back.m[3]), it, 0xffbfbfbf, 0xff7f7f7f);
            static constexpr uint32_t DARK[3] = {0xffbf0000, 0xff0000bf, 0xff00bf00};
            for (int i = 0; i < 3; i++) lines.axis(it, bone->place.m[i], DARK[i]);
        }
        ask(to, 0xb8, 0u, &nowhere);
        const auto place_of = [](const Bone *one) -> const Point & { return *(const Point *)one->place.m[3]; };
        const Point it = place_of(bone), its_parent = place_of(bone->parent);
        lines.line(its_parent, it, 0xffffffff, 0xffbfbfbf);
        static constexpr uint32_t BRIGHT[3] = {0xffff0000, 0xff0000ff, 0xff00ff00};
        for (int i = 0; i < 3; i++) lines.axis(it, bone->place.m[i], BRIGHT[i], i == 2);
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb024b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x58, 0x56, 0x8b, 0xf1, 0x8a, 0x86};
REWRITE("RepeatsZW::FurtherRound", 0xb024b0, first_0xb024b0, (&further_round), &g_repeats_zw);
static const uint8_t first_0x776da0[] = {0x81, 0xec, 0xf0, 0x00, 0x00, 0x00, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x44, 0x8d};
REWRITE("RepeatsZW::WaitsTold", 0x776da0, first_0x776da0, (&waits_told), &g_repeats_zw);
static const uint8_t first_0x73cc10[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x18, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZW::TakenOn", 0x73cc10, first_0x73cc10, (&taken_on), &g_repeats_zw);
static const uint8_t first_0x598d10[] = {0x6a, 0xff, 0x68, 0x98, 0x1f, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZW::DialButtons", 0x598d10, first_0x598d10, (&dial_buttons), &g_repeats_zw);
static const uint8_t first_0x581f20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x13, 0x0a, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZW::ShownBefore", 0x581f20, first_0x581f20, (&shown_before), &g_repeats_zw);
static const uint8_t first_0xc2adf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x54, 0x02, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZW::SkeletonLines", 0xc2adf0, first_0xc2adf0, (&skeleton_lines), &g_repeats_zw);
