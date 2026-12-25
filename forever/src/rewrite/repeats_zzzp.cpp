// Short functions that ask what they refer to over and over: what a part hears from the thing it goes with, lists told one after the other,
// a repair's and a person's names and pictures, two rows of a list compared, a box around parts, how high a sloped square is at a place.
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzzp;

template <class T = uint32_t> T &in(void *of, uint32_t offset) { return *(T *)((uint8_t *)of + offset); }
struct Reference {   // to a part of another object, which it finds once
    uint32_t kind;
    uint8_t *handle;
    uint8_t unknown8[0xc];
    uint8_t *part;
    uint8_t is_known, unknown19[3];

    template <uint32_t ID> uint8_t *its() { return (uint8_t *)ref_interface<ID>((uint8_t *)this); }
};
static_assert(sizeof(Reference) == 0x1c);
Reference &reference(void *of, uint32_t offset) { return in<Reference>(of, offset); }
const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }

// ---- 0xa96ee0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// How high a square's slope is at a place in it (-1 to 1 each way): a ridge along one side, or a slope down to an edge.
struct Slope {
    uint8_t unknown[0x7c];
    uint32_t direction;                  // +0x7c
    uint8_t unknown80[0x10];
    uint32_t kind;                       // +0x90
};
static_assert(__builtin_offsetof(Slope, kind) == 0x90);
enum : uint32_t { RIDGE = 1, EDGE = 2 };
constexpr float LOWEST = 0.1f, STEEP = 0.666f;
bool is_within(float v) { return v > -1.0f && v < 1.0f; }
Exact height_at(const Slope *self, float x, float y) {
    if (self->kind == RIDGE) {
        float across;
        switch (self->direction) {
        case 1: if (!(x < -1.0f)) return 0; across = y; break;
        case 2: if (!(y > 1.0f)) return 0; across = x; break;
        case 4: if (!(x > 1.0f)) return 0; across = y; break;
        case 8: if (!(y < -1.0f)) return 0; across = x; break;
        default: return 0;
        }
        across = __builtin_fabsf(across);
        if (across < 0.5f) return 1;
        if (!(across < 1.0f)) return 0;
        const Exact left = 1.0f - (Exact)across;
        return left + left + LOWEST;
    }
    if (self->kind != EDGE) return 0;
    switch (self->direction) {
    case 1: if (is_within(y) && x < 1.0f) return (1.0f - (Exact)x) * STEEP + LOWEST; break;
    case 2: if (is_within(x) && y > -1.0f) return ((Exact)y + 1.0f) * STEEP + LOWEST; break;
    case 4: if (is_within(y) && x > -1.0f) return ((Exact)x + 1.0f) * STEEP + LOWEST; break;
    case 8: if (is_within(x) && y < 1.0f) return (1.0f - (Exact)y) * STEEP + LOWEST; break;
    }
    return LOWEST;
}
Exact __thiscall slope_height(const Slope *self, float x, float y) {
    g_repeats_zzzp++;
    return height_at(self, x, y);
}

// ---- 0x532600 -----------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__fastcall repair_name(Text *to, uint32_t step) {
    g_repeats_zzzp++;
    static const uint32_t NAMES[] = {0xf3813c, 0xf38120, 0xf380fc, 0xf380e0, 0xf380cc};
    if (step < 5) to->block = wide_text(words(NAMES[step]));
    else tell(0xbd05b0, to, 0u);
    return to;
}
// ---- 0x660e20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Picture {   // one of the game's pictures by its name, looked at
    uint32_t room[16];
    uint32_t it;
    explicit Picture(uint32_t name) {
        void *const found = tell<void *>(0x41cb90, this, name, 0x1303cfcu, 1u), *looked_at = found;
        of(0x431360, &looked_at);
        it = in(found, 8);
    }
    Picture(const Picture &) = delete;
    ~Picture() { of(0xbd1880, this); }
};
uint32_t __fastcall person_picture(uint32_t age, uint32_t is_male_not) {
    g_repeats_zzzp++;
    enum : uint32_t { VIP = 3 };
    static const uint32_t PICTURES[3][2] = {{0xf4e2f0, 0xf4e2d0}, {0xf4e2b0, 0xf4e290}, {0xf4e274, 0xf4e254}};
    if (age > VIP) return 0;
    return Picture(age == VIP ? 0xf4e248 : PICTURES[age][is_male_not != 0]).it;
}

// ---- 0x815470 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Simple { uint32_t table; };
void put_simple(uint32_t table) {
    int32_t &many = at<int32_t>(0x130b388);
    if (many >= at<int32_t>(0x130b418)) tell(0x814a20, (void *)0x130b414, many + 5);
    Simple *const made = (Simple *)memory(sizeof(Simple));
    if (made) made->table = table;
    at<Simple **>(0x130b414)[many++] = made;
}
void __cdecl simple_ones_made() {
    g_repeats_zzzp++;
    for (uint32_t table = 0xf759f8; table <= 0xf75a08; table += 4) put_simple(table);
}

// ---- 0x559830 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Place { float x, y, z; };
uint32_t __fastcall placed_in_front(uint8_t *self) {
    g_repeats_zzzp++;
    uint8_t *const piece = reference(self, 0x1c).its<0x130bbec>();
    if (!piece) return 0;
    uint8_t *const design = reference(piece, 0x94).its<0x130b5c8>();
    if (!design) return 0;
    Place place = in<Place>(design, 0x120);
    constexpr float SQUARE = 4.0f;
    switch (in(design, 0xac)) {
    case 0: place.x += SQUARE; break;
    case 1: place.z -= SQUARE; break;
    case 2: place.x -= SQUARE; break;
    case 3: place.z += SQUARE; break;
    }
    return tell(0x71b370, singleton(0x40a010), &place, 0u);
}

// ---- 0x9b2c00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Size { float across, down; };
Size *__thiscall box_size(uint8_t *self, Size *to) {
    g_repeats_zzzp++;
    Size most = {0, 0};
    for (uint32_t part = 0x15c; part <= 0x178; part += 4) {
        Size room;
        const Size its = *ask<const Size *>(in<void *>(self, part), 0x20, &room);
        if (its.across > most.across) most.across = its.across;
        if (its.down > most.down) most.down = its.down;
    }
    void *const title = in<void *>(self, 0x158);
    constexpr float EDGES = 4.0f;
    const Exact down = (Exact)in<float>(title, 0x88) - in<float>(title, 0x80) + most.down + EDGES;
    to->across = most.across + EDGES;
    to->down = (float)down;
    return to;
}

// ---- 0xaf46c0, 0x5d46e0, 0xabd040: every part a thing refers to told something --------------------------------------------------------------------------------------------
void __fastcall four_told(uint8_t *self) {
    g_repeats_zzzp++;
    for (uint32_t i = 0; i < 4; i++) tell(0xad78f0, reference(self, 0x48 + i * sizeof(Reference)).its<0x13ce450>(), in(self, 0x40));
}
struct References {
    Reference *all;
    int32_t many;
};
void __fastcall trains_told(uint8_t *self) {
    g_repeats_zzzp++;
    for (uint32_t list = 0xec; list <= 0xfc; list += sizeof(References)) {
        const References &its = in<References>(self, list);
        for (int32_t i = 0; i < its.many; i++) of(0x565030, its.all[i].its<0x12f537c>());
    }
}
struct Pair {
    Reference one, other;
    uint8_t unknown[0x20];
};
static_assert(sizeof(Pair) == 0x58);
struct Pairs {
    uint8_t unknown[0x5c];
    Pair *all;
    int32_t many;
};
void __fastcall pairs_told(Pairs *self) {
    g_repeats_zzzp++;
    for (int32_t i = 0; i < self->many; i++) {
        if (uint8_t *const one = self->all[i].one.its<0x13ce3bc>()) of(0xaadfc0, one);
        if (uint8_t *const other = self->all[i].other.its<0x13ce3bc>()) of(0xaadfc0, other);
    }
}

// ---- 0x4d2540, 0x4d1900: a thing given what it goes with, and what it hears of it ----------------------------------------------------------------------------------------
void refer_anew(uint8_t *kept, void *object) {
    forget(kept);
    refer(kept, tell<uint8_t *>(0x805700, object));
}
void __thiscall went_with(uint8_t *self, void *by, void *with, uint32_t how, uint32_t more) {
    g_repeats_zzzp++;
    refer_anew(self + 0x40, with);
    refer_anew(self + 0x54, by);
    in(self, 0xb8) = how, in(self, 0xbc) = more;
    in(self, 0xb0) = 1, in(self, 0xb4) = 0;
    ask(self, 0x1c);
    if (uint8_t *const heard = reference(self, 0xc4).its<0x12f4eb0>()) ask(heard, 0x24, by);
}
struct Settings { uint32_t words[16]; };
void __fastcall settings_taken(uint8_t *self) {
    g_repeats_zzzp++;
    enum : uint32_t { FROM = 0x1309020, TO = 0x12f4c64 };
    if (!part_of(self + 0x58, FROM) || !part_of(self + 0x44, TO)) {
        ask(self, 0, 1u);
        return;
    }
    in<Settings>(self, 0x70) = in<Settings>(part_of(self + 0x58, FROM), 0x50);
    ask(part_of(self + 0x44, TO), 0x78, self);
}

// ---- 0xa15050 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Linked {   // one of a row, each knowing the one before and the one after
    uint8_t unknown[0x68];
    uint32_t value, counted, summed;     // +0x68
    uint8_t unknown74[0x9c];
    Reference before, after;             // +0x110

    void start(uint32_t with) { value = with, counted = 0, summed = 0; }
    static Linked *of(Reference &to) { return (Linked *)to.its<0x134269c>(); }
};
static_assert(__builtin_offsetof(Linked, before) == 0x110);
void __thiscall row_started(Linked *self, uint32_t value) {
    g_repeats_zzzp++;
    for (Linked *one = Linked::of(self->before); one; one = Linked::of(one->before)) one->start(value);
    for (Linked *one = Linked::of(self->after); one; one = Linked::of(one->after)) one->start(value);
    self->start(value);
}

// ---- 0x981be0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall switches_taken(uint8_t *self) {
    g_repeats_zzzp++;
    const uint8_t *const from = reference(self, 0x28).its<0x13412c8>();
    if (!from) return;
    self[0x4d] = from[0x8d];
    self[0x4c] = from[0x8e];   // (and not what is at 0x8c, which it puts here first)
    of(0x9817b0, self);
}

// ---- 0x784840 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool has_part(void *object, uint32_t id) {
    struct { uint8_t unknown[0xc]; void *object; } handle;
    handle.object = object;
    return find_interface((uint8_t *)&handle, (const int32_t *)(uintptr_t)id) != nullptr;
}
bool __thiscall goes_with(uint8_t *self, uint32_t other) {
    g_repeats_zzzp++;
    void *const its = reference(self, 0x104).its<0x1309020>();
    return has_part(its, 0x130abd4) || has_part(its, 0x10ffa08) || tell(0x7847b0, self, other) != 0;
}

// ---- 0x55c1c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall panel_gone(uint8_t *self) {
    g_repeats_zzzp++;
    in(self, 0) = 0xf3a420, in(self, 4) = 0xf3a40c, in(self, 0xd8) = 0xf3a404, in(self, 0xdc) = 0xf3a400;
    at(0x10eeab0) = ~0u;
    tell(0x5310a0, in<void *>(self, 0xec), self + 0xd8);
    const auto gone = [self](uint32_t part) {
        if (void *const its = in<void *>(self, part)) ask(its, 0, 1u);
    };
    gone(0x11c);
    for (uint32_t part = 0xf4; part <= 0x148; part += 4)
        if (part != 0x11c) gone(part);
    of(0x49ccf0, self + 0xdc);
    of(0x63a9c0, self);
}

// ---- 0x4cbaa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Row {   // of a list that is put in order
    uint8_t unknown[0xe8];
    void *name, *about;
    void *date;
};
struct InSmallLetters : Text {   // what a window says
    explicit InSmallLetters(void *window) {
        Text says;
        ask(window, 0xf4, &says.block);
        ((void(__fastcall *)(Block *, Block *))0xcd27d0)(&block, &says.block);
    }
};
int32_t compared(const Text &one, const Text &other) { return tell<int32_t>(0xbce970, (void *)&one, &other); }
int32_t __fastcall rows_compared(uint32_t by, uint8_t is_reversed, Row *left, Row *right) {
    g_repeats_zzzp++;
    int32_t order = 0;
    if (by == 0) {
        const InSmallLetters one(left->name), other(right->name);
        order = compared(one, other);
    } else if (by == 1) {
        if (left->date && right->date) order = ((int32_t(__fastcall *)(void *, void *))0x6a1060)(left->date, right->date);
        else {
            const InSmallLetters one(left->about), other(right->about);
            order = compared(one, other);
        }
    }
    return is_reversed ? -order : order;
}

// ---- 0x7c9c60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall name_and_place(uint8_t *self, Text *to) {
    g_repeats_zzzp++;
    Text y, x, name, opened, with_x, with_comma, with_y;
    numbered(&y.block, in<int32_t>(self, 0x194));
    numbered(&x.block, in<int32_t>(self, 0x190));
    const Block &its = *ask<Block *>(self, 0x90, &name.block);
    joined(*joined(*joined(*joined(*joined(its, &opened.block, words(0xf3a648)), &with_x.block, x.block), &with_comma.block, words(0xf26494)), &with_y.block, y.block), &to->block, words(0xf26490));
    return to;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa96ee0[] = {0x8b, 0x81, 0x90, 0x00, 0x00, 0x00, 0xd9, 0x05, 0xe0, 0x64, 0xf2, 0x00, 0x83, 0xf8};
REWRITE("RepeatsZZZP::SlopeHeight", 0xa96ee0, first_0xa96ee0, (&slope_height), &g_repeats_zzzp);
static const uint8_t first_0x532600[] = {0x6a, 0xff, 0x68, 0x37, 0xb1, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZP::RepairName", 0x532600, first_0x532600, (&repair_name), &g_repeats_zzzp);
static const uint8_t first_0x660e20[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x41, 0x63, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZP::PersonPicture", 0x660e20, first_0x660e20, (&person_picture), &g_repeats_zzzp);
static const uint8_t first_0x815470[] = {0xa1, 0x88, 0xb3, 0x30, 0x01, 0x3b, 0x05, 0x18, 0xb4, 0x30, 0x01, 0x7c, 0x0e, 0x83};
REWRITE("RepeatsZZZP::SimpleOnesMade", 0x815470, first_0x815470, (&simple_ones_made), &g_repeats_zzzp);
static const uint8_t first_0x559830[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x8b, 0xd9, 0x8a, 0x43};
REWRITE("RepeatsZZZP::PlacedInFront", 0x559830, first_0x559830, (&placed_in_front), &g_repeats_zzzp);
static const uint8_t first_0x9b2c00[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x5c, 0x01, 0x00, 0x00, 0x8b, 0x01};
REWRITE("RepeatsZZZP::BoxSize", 0x9b2c00, first_0x9b2c00, (&box_size), &g_repeats_zzzp);
static const uint8_t first_0xaf46c0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x60, 0x84, 0xc0, 0x57, 0xb3, 0x01, 0x75, 0x39};
REWRITE("RepeatsZZZP::FourTold", 0xaf46c0, first_0xaf46c0, (&four_told), &g_repeats_zzzp);
static const uint8_t first_0x5d46e0[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0xf0, 0x00, 0x00, 0x00, 0x33, 0xdb, 0x3b};
REWRITE("RepeatsZZZP::TrainsTold", 0x5d46e0, first_0x5d46e0, (&trains_told), &g_repeats_zzzp);
static const uint8_t first_0xabd040[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x60, 0x33, 0xdb, 0x3b, 0xc3, 0x89, 0x5c};
REWRITE("RepeatsZZZP::PairsTold", 0xabd040, first_0xabd040, (&pairs_told), &g_repeats_zzzp);
static const uint8_t first_0x4d2540[] = {0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8d, 0x6f, 0x40, 0x8d, 0x75, 0x08, 0x85, 0xf6, 0x74};
REWRITE("RepeatsZZZP::WentWith", 0x4d2540, first_0x4d2540, (&went_with), &g_repeats_zzzp);
static const uint8_t first_0x4d1900[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x58, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x0f, 0x84};
REWRITE("RepeatsZZZP::SettingsTaken", 0x4d1900, first_0x4d1900, (&settings_taken), &g_repeats_zzzp);
static const uint8_t first_0xa15050[] = {0x53, 0x55, 0x8b, 0xe9, 0x8a, 0x85, 0x28, 0x01, 0x00, 0x00, 0x33, 0xdb, 0x3a, 0xc3};
REWRITE("RepeatsZZZP::RowStarted", 0xa15050, first_0xa15050, (&row_started), &g_repeats_zzzp);
static const uint8_t first_0x981be0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x40, 0x84, 0xc0, 0x57, 0xb3, 0x01, 0x75, 0x39};
REWRITE("RepeatsZZZP::SwitchesTaken", 0x981be0, first_0x981be0, (&switches_taken), &g_repeats_zzzp);
static const uint8_t first_0x784840[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x1c, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x43};
REWRITE("RepeatsZZZP::GoesWith", 0x784840, first_0x784840, (&goes_with), &g_repeats_zzzp);
static const uint8_t first_0x55c1c0[] = {0x6a, 0xff, 0x68, 0xf1, 0xe9, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZP::PanelGone", 0x55c1c0, first_0x55c1c0, (&panel_gone), &g_repeats_zzzp);
static const uint8_t first_0x4cbaa0[] = {0x6a, 0xff, 0x68, 0xb0, 0x3c, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZP::RowsCompared", 0x4cbaa0, first_0x4cbaa0, (&rows_compared), &g_repeats_zzzp);
static const uint8_t first_0x7c9c60[] = {0x6a, 0xff, 0x68, 0xb1, 0x7f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZP::NameAndPlace", 0x7c9c60, first_0x7c9c60, (&name_and_place), &g_repeats_zzzp);
