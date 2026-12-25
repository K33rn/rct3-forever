// Squares standing each in its own way, all put into the card's memory at once and shown; and which of a thing's models is shown at its distance.
#include "card_buffers.h"
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzx;

struct Point { float x, y, z; };

// ---- 0x9742b0, 0x9757d0 ----------------------------------------------------------------------------------------------------------------------------------------------
struct Square {
    uint8_t unknown[0x20];
    Point at;
    uint32_t unknown_two;
    float left, top, right, bottom;   // from where it is
    float u, bottom_v, right_u, v;    // (its picture's edges)
    uint32_t colour;
    uint8_t unknown_three[0xc];
    Point way;   // it goes this way
};
static_assert(__builtin_offsetof(Square, colour) == 0x50 && __builtin_offsetof(Square, way) == 0x60);
struct Corner { float x, y, z; uint32_t colour; float u, v; };
// SCALED: the colours' parts are made more or less
template <bool SCALED> Corner *square_put(Corner *to, const Square &its, const Point &ahead, const Point &otherwise, const float *much) {
    const Point &way = its.way;
    Exact x = (Exact)way.y * ahead.z - (Exact)way.z * ahead.y;
    float y = kept((Exact)way.z * ahead.x - (Exact)way.x * ahead.z), z = kept((Exact)way.x * ahead.y - (Exact)way.y * ahead.x);
    if (x == 0 && y == 0 && z == 0) x = otherwise.x, y = otherwise.y, z = otherwise.z;
    Exact up_x = (Exact)z * ahead.y - (Exact)y * ahead.z, up_y = x * ahead.z - (Exact)z * ahead.x;
    const Exact raw_z = (Exact)y * ahead.x - x * ahead.y;
    const Exact length = root(squared<21>(x, y, z));
    if (length == 0) z = 1;
    else {
        const Exact by = 1.0f / length;
        x *= by, y = kept(y * by), z = kept(z * by);
    }
    const Exact up_length = root(squared<21>(up_x, up_y, raw_z));
    float up_z = 1;
    if (up_length != 0) {
        const Exact by = 1.0f / up_length;
        up_x *= by, up_y *= by, up_z = kept(raw_z * by);
    }
    const auto part = [&](uint32_t value, int i) { return (uint32_t)(SCALED ? whole((Exact)(int32_t)value * much[i]) : (int32_t)value); };
    const uint32_t colour = its.colour;
    const uint32_t red = part(colour >> 16 & 0xff, 0), green = part(colour >> 8 & 0xff, 1), blue = part(colour & 0xff, 2);
    const uint32_t shade = ((red << 8 | green) << 8 | blue) | (colour & 0xff000000);
    const auto put = [&](float across, float over, float u, float v) {
        const Exact at_x = x * across + its.at.x;
        const float at_y = kept((Exact)kept((Exact)y * across) + its.at.y), at_z = kept((Exact)kept((Exact)z * across) + its.at.z);
        *to++ = {kept(at_x + kept(up_x * over)), kept((Exact)at_y + kept(up_y * over)), kept((Exact)over * up_z + at_z), shade, u, v};
    };
    put(its.left, its.bottom, its.u, its.v);
    put(its.right, its.bottom, its.right_u, its.v);
    put(its.left, its.top, its.u, its.bottom_v);
    const float across = its.right, over = its.top;   // (the last one rounded elsewhere)
    const float at_x = kept(x * across + its.at.x), at_y = kept((Exact)y * across + its.at.y);
    const Exact at_z = (Exact)kept((Exact)z * across) + its.at.z;
    *to++ = {kept((Exact)at_x + kept(up_x * over)), kept((Exact)at_y + kept(up_y * over)), kept(at_z + kept((Exact)up_z * over)), shade, its.right_u, its.bottom_v};
    return to;
}
template <bool SCALED> void squares_put(Corner *to, void *corners, const Square *const *squares, int32_t many, const Point &ahead, const Point &otherwise, const float *much) {
    if (!to) return;
    for (int32_t i = 0; i < many; i++) to = square_put<SCALED>(to, *squares[i], ahead, otherwise, much);
    card_closed(corners);
}
const int TURNS[] = {0, 1, 2, 2, 1, 3};
void numbers_put(uint16_t *to, void *numbers, int32_t many) {   // two triangles for each
    if (!to) return;
    for (int32_t i = 0; i < many; i++)
        for (const int k : TURNS) *to++ = (uint16_t)(i * 4 + k);
    card_closed(numbers);
}
void squares_drawn(void *corners, void *numbers) { card_shown(corners, numbers, 0x40000000, 0x10ff9cc); }

struct Squares {
    uint8_t unknown[0x20];
    Point ahead;
    uint32_t unknown_two;
    Point otherwise;
    uint32_t unknown_three;
    float much[3];
    uint8_t unknown_four[0x30];
    uint32_t corners, numbers;
};
static_assert(__builtin_offsetof(Squares, much) == 0x40 && __builtin_offsetof(Squares, corners) == 0x7c);
void __thiscall squares_shown(Squares *self, const Square *const *squares, int32_t many) {
    g_repeats_zzx++;
    const auto told = [](uint32_t what) {   // (when the card is to be told of such things)
        if (field<const uint8_t *>(at<void *>(0x12f018c), 0x24)[1]) ask(at<void *>(0x13d0db8), 0xa4, 5u, what);
    };
    told(2);
    void *const corners = card_vertices(self->corners, 0x1201);
    Corner *const to = card_opened<Corner>(corners, self->corners);
    squares_put<true>(to, corners, squares, many, self->ahead, self->otherwise, self->much);
    void *const numbers = card_numbers(self->numbers);
    uint16_t *const to_numbers = card_opened<uint16_t>(numbers, self->numbers);
    numbers_put(to_numbers, numbers, many);
    if (to && to_numbers) squares_drawn(corners, numbers);
    card_dropped(corners);
    card_dropped(numbers);
    told(3);
}

// ---- 0x9757d0 ----------------------------------------------------------------------------------------------------------------------------------------------
// how long each part takes, counted in its own place
struct Counted {
    uint32_t which;
    template <class T> volatile T &its(uint32_t offset) const { return *(volatile T *)(uintptr_t)(which + offset); }
    explicit Counted(uint32_t one) : which(one) {
        if (!(its<uint8_t>(0x354) & 1)) of(0x46fc00, (void *)(uintptr_t)which);
        *(volatile uint32_t *)0x12f0058 = which;
        its<uint64_t>(0x330) = ticks();
    }
    ~Counted() {
        volatile uint64_t &sum = its<uint64_t>(8 + its<uint32_t>(0x328) * 8);
        sum = sum + (ticks() - its<uint64_t>(0x330));
        if (!(its<uint8_t>(0x354) & 1)) of(0x46f990, (void *)(uintptr_t)which);
        *(volatile uint32_t *)0x12f0058 = its<uint32_t>(0x350);
    }
    static uint64_t ticks() { return ((uint64_t(__cdecl *)())0x4363d0)(); }
};
struct CountedSquares {
    uint8_t unknown[0x10];
    Point ahead;
    uint32_t unknown_two;
    Point otherwise;
    uint8_t unknown_three[0x34];
    uint32_t corners, numbers;
};
static_assert(__builtin_offsetof(CountedSquares, corners) == 0x60);
void __thiscall squares_shown_counted(CountedSquares *self, const Square *const *squares, int32_t many) {
    g_repeats_zzx++;
    void *corners, *numbers;
    Corner *to;
    uint16_t *to_numbers;
    { const Counted time(0x133e258); corners = card_vertices(self->corners, 0x1201); }
    { const Counted time(0x133f000); to = card_opened<Corner>(corners, self->corners); }
    { const Counted time(0x133def0); squares_put<false>(to, corners, squares, many, self->ahead, self->otherwise, nullptr); }
    { const Counted time(0x133e930); numbers = card_numbers(self->numbers); }
    { const Counted time(0x133ec98); to_numbers = card_opened<uint16_t>(numbers, self->numbers); }
    { const Counted time(0x133d4b0); numbers_put(to_numbers, numbers, many); }
    {
        const Counted time(0x133db80);
        if (to && to_numbers) squares_drawn(corners, numbers);
        card_dropped(corners);
        card_dropped(numbers);
    }
    { const Counted time(0x133e5c8); }
}

// ---- 0x88e200, 0x88e7b0 ----------------------------------------------------------------------------------------------------------------------------------------------
struct Models {
    uint8_t unknown[0x14];
    int32_t many;
    void **all;
};
struct Shown {
    uint32_t marks;
    uint8_t unknown[4];
    void *place;
    const Models *models;
    uint8_t unknown_two[0x18];
    uint32_t kind;
    uint8_t unknown_three[4];
    float now[4][4];   // (how it stands, and where)
    uint8_t unknown_four[0xc0];
    uint32_t skin;
};
static_assert(__builtin_offsetof(Shown, kind) == 0x28 && __builtin_offsetof(Shown, skin) == 0x130);
struct Lists {   // what is to be drawn: those in the thing's own skin, and the others
    uint32_t skinned[32], others[32];
    int32_t many_skinned = 0, many_others = 0;
};
enum { MOST_MODELS = 12 };

bool kind_shown(uint32_t kind) {
    const uint32_t by = kind & 0xff;
    return (by < 64 ? (uint64_t)1 << by : 0) & at<uint64_t>(0x10f07b8);
}
// how far each model is shown to
void reaches(const Shown *it, float *reach) {
    const Models &its = *it->models;
    const float most = kept((Exact)at<float>(0x10f0938) * at<float>(0x10f07c0 + it->kind * 4));
    const Exact last = (Exact)at<float>(0x10f093c) * at<float>(0x10f087c + it->kind * 4);
    for (int32_t i = 0; i < its.many - 1; i++) reach[i] = kept((Exact)field<float>(its.all[i], 0x38) * most);
    reach[its.many - 1] = kept(last * field<float>(its.all[its.many - 1], 0x38));
}
int32_t model_at(const Models &its, const float *reach, float distance) {   // (as many as there are: too far for any)
    int32_t i = 0;
    while (i < its.many && !(distance < reach[i])) i++;
    return i;
}
// whether none of the box around it is on the right side of one of the six; the box's corners are kept in a place of their own
bool is_outside(const Shown *it, const uint8_t *sides, uint32_t corners) {
    struct { Point at; float far_away; } low, high;
    low.far_away = high.far_away = 3.40282347e+38f;
    tell(0x865410, it->place, &low, &high);
    if (!(at<uint32_t>(corners + 0x80) & 1)) {
        at<uint32_t>(corners + 0x80) |= 1;
        for (int i = 0; i < 8; i++) at<float>(corners + i * 0x10 + 0xc) = 3.40282347e+38f;
    }
    for (int i = 0; i < 8; i++) at<Point>(corners + i * 0x10) = {(i & 1 ? high : low).at.x, (i & 2 ? high : low).at.y, (i & 4 ? high : low).at.z};
    for (int side = 0; side < 6; side++) {
        const Point &way = *(const Point *)(sides + side * 0x20 + 0x10);
        const float distance = *(const float *)(sides + side * 0x20 + 0x20);
        const float low_x = kept((Exact)low.at.x * way.x), low_y = kept((Exact)low.at.y * way.y), low_z = kept((Exact)low.at.z * way.z);
        const Exact high_x = (Exact)high.at.x * way.x, high_y = (Exact)high.at.y * way.y, high_z = (Exact)high.at.z * way.z;
        const float low_both = kept((Exact)low_z + low_y);
        int beyond = 0;
        const auto look = [&](Exact x, Exact others) { beyond += !(x + others - distance < 0); };
        look((Exact)low.at.x * way.x, low_both), look(high_x, low_both);
        const Exact pairs[] = {low_z + high_y, low_y + high_z, high_z + high_y};
        for (const Exact others : pairs) look(low_x, others), look(high_x, others);
        if (beyond == 8) return true;
    }
    return false;
}
void drawn(const Shown *it, const Lists &lists) {
    void *const store = at<void *>(0x130bbf8);
    const auto draw = [&](const uint32_t *list, int32_t many, uint32_t skin) {
        if (many <= 0) return;
        void *const made = tell<void *>(0x853780, store, 1u, skin, many);
        for (int32_t i = 0; i < many; i++) field<volatile uint32_t *>(made, 0x20)[i] = list[i];
        tell(0x865410, it->place, made, (uint8_t *)made + 0x10);
    };
    draw(lists.skinned, lists.many_skinned, (it->marks >> 5 & 1) || !(it->marks >> 3 & 1) ? it->skin : 0);
    draw(lists.others, lists.many_others, 0);
}
void listed(const Shown *it, int32_t which, int32_t last, uint32_t detail, Lists &lists) {
    ((void(__fastcall *)(void *, int32_t, const Shown *, int32_t, uint32_t, uint32_t *, int32_t *, uint32_t *, int32_t *))0x8a12e0)(
        it->models->all[which], which, it, last, detail, lists.skinned + lists.many_skinned, &lists.many_skinned, lists.others + lists.many_others, &lists.many_others);
}
void listed_faded(const Shown *it, int32_t which, int32_t last, uint32_t detail, Lists &lists, float much) {
    ((void(__fastcall *)(void *, int32_t, const Shown *, int32_t, float, uint32_t, uint32_t *, int32_t *))0x8a2660)(
        it->models->all[which], which, it, last, much, detail, lists.skinned + lists.many_skinned, &lists.many_skinned);
}
void shown_whole(const Shown *it, int32_t which) { ((void(__fastcall *)(void *, int32_t, const Shown *))0x8a0b90)(it->models->all[which], which, it); }
void shown_faded(const Shown *it, int32_t which, float much) { ((void(__fastcall *)(void *, int32_t, const Shown *, float))0x8a1de0)(it->models->all[which], which, it, much); }

struct Chosen { int32_t which; uint32_t detail; };
// the one for its distance (none, less than 0): measured from the eye when it is not given
Chosen chosen(const Shown *it, const Point *eye, float &distance, const uint8_t *sides, uint32_t corners, float *reach) {
    if (!kind_shown(it->kind)) return {-1, 0};
    const Models &its = *it->models;
    reaches(it, reach);
    const Point &middle = *(const Point *)it->now[3];
    const Point off = {kept((Exact)middle.x - eye->x), kept((Exact)middle.y - eye->y), kept((Exact)middle.z - eye->z)};
    const uint32_t detail = of<uint32_t>(0x8a08e0, (void *)&off, (void *)it->now);
    if (distance < 0) distance = kept(root(squared<210>(off.x, off.y, off.z)));
    const int32_t which = model_at(its, reach, distance);
    if (which >= its.many || (at<uint8_t>(0x10f0a64) && is_outside(it, sides, corners))) return {-1, 0};
    return {which, detail};
}
void __stdcall model_shown(const Shown *it, const Point *eye, float distance, const uint8_t *sides) {
    g_repeats_zzx++;
    float reach[MOST_MODELS];
    const Chosen its = chosen(it, eye, distance, sides, 0x1310fe0, reach);
    if (its.which < 0) return;
    if (!(it->marks & 1)) return shown_whole(it, its.which);
    Lists lists;
    listed(it, its.which, it->models->many - 1, its.detail, lists);
    drawn(it, lists);
}
// near where one takes over from another both are shown, the other faint
void __stdcall model_shown_softly(const Shown *it, const Point *eye, float distance, const uint8_t *sides) {
    g_repeats_zzx++;
    float reach[MOST_MODELS];
    const Chosen its = chosen(it, eye, distance, sides, 0x1311070, reach);
    if (its.which < 0) return;
    const Models &models = *it->models;
    const int32_t which = its.which, last = models.many - 1;
    const Exact from = which > 0 ? reach[which - 1] : 0.0f;
    const float along = kept((distance - from) / (reach[which] - from));
    const auto do_not_mix = [&](int32_t other) {
        const int32_t one = field<int32_t>(models.all[which], 0), two = field<int32_t>(models.all[other], 0);
        return (one == 0 && two == 2) || (one == 2 && two == 0);
    };
    int32_t other = -1;
    bool is_faint = false, is_other_faint = false;
    float much = 1, others_much = 1;
    if (along < 0.05f) {
        if (which > 0 && !do_not_mix(which - 1)) other = which - 1, is_other_faint = true, others_much = kept(1.0f - (Exact)along * 20.0f);
    } else if (along > 0.95f) {
        if (which >= last) is_faint = true, much = kept(1.0f - ((Exact)along - 0.95f) * 20.0f);   // (gone at the end)
        else if (!do_not_mix(which + 1)) other = which + 1, is_other_faint = true, others_much = kept(((Exact)along - 0.95f) * 20.0f);
    }
    if (it->marks & 1) {
        Lists lists;
        if (is_faint) listed_faded(it, which, last, its.detail, lists, much);
        else listed(it, which, last, its.detail, lists);
        if (other >= 0 && other < models.many) {
            if (is_other_faint) listed_faded(it, other, last, its.detail, lists, others_much);
            else listed(it, other, last, its.detail, lists);
        }
        drawn(it, lists);
        return;
    }
    if (is_faint) shown_faded(it, which, much);
    else shown_whole(it, which);
    if (other >= 0 && other < models.many) shown_faded(it, other, others_much);   // (always faint, by the above)
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9742b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0xa1, 0x8c};
REWRITE("RepeatsZZX::SquaresShown", 0x9742b0, first_0x9742b0, (&squares_shown), &g_repeats_zzx);
static const uint8_t first_0x9757d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0xf6, 0x05};
REWRITE("RepeatsZZX::SquaresShownCounted", 0x9757d0, first_0x9757d0, (&squares_shown_counted), &g_repeats_zzx);
static const uint8_t first_0x88e200[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x64, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZX::ModelShown", 0x88e200, first_0x88e200, (&model_shown), &g_repeats_zzx);
static const uint8_t first_0x88e7b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZX::ModelShownSoftly", 0x88e7b0, first_0x88e7b0, (&model_shown_softly), &g_repeats_zzx);
