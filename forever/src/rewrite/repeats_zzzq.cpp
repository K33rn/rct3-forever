// More short functions: what is said when a photo is taken, a window's details filled in, two lines to watch, options after a name, a thing
// let go of, texts by the language and by the kind, the best quality a computer is good for.
#include "exact_math.h"
#include "references.h"

namespace {

volatile long g_repeats_zzzq;

// ---- 0x4737b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct PhotoTaken {   // (what is said of it)
    uint8_t unknown[0x2c];
    uint8_t is_shown;                    // +0x2c (a bit)
    uint8_t unknown2d[0xb3];
    uint32_t kind;                       // +0xe0
    uint32_t unknowne4;
};
static_assert(sizeof(PhotoTaken) == 0xe8);
enum : uint32_t { JUST_A_PHOTO = 0, OF_A_COASTER = 1, OF_A_GROUP = 2, OF_A_GROUP_AT_A_VIEW = 3 };
PhotoTaken *photo_said(uint32_t message, uint32_t kind, uint32_t coaster, uint32_t its, uint32_t group, uint32_t view) {
    void *const room = memory(sizeof(PhotoTaken));
    PhotoTaken *said = nullptr;
    if (room) {
        const Text name(wide_text(words(message)));
        said = tell<PhotoTaken *>(0x472750, room, 0u, 0u, 0u, &name, coaster, its, group, view);
    }
    said->kind = kind;
    return said;
}
PhotoTaken *__fastcall photo_told(uint8_t *self) {
    g_repeats_zzzq++;
    const uint32_t &group = in(self, 0x1d0), &view = in(self, 0x1d4);
    PhotoTaken *said;
    if (ask<uint8_t>(self, 0)) said = photo_said(0xf2ce3c, OF_A_COASTER, group, view, 0, 0);
    else if (!ask<uint8_t>(self, 4)) said = photo_said(0xf2cdc8, JUST_A_PHOTO, 0, 0, 0, 0);
    else if (view) said = photo_said(0xf2ce0c, OF_A_GROUP_AT_A_VIEW, 0, 0, group, view);
    else said = photo_said(0xf2cde8, OF_A_GROUP, 0, 0, group, view);
    if (!(said->is_shown & 1)) of(0x800860, said);
    return said;
}

// ---- 0xa82220 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shape { uint32_t unknown[3], second, first; };
struct Pool {
    uint8_t unknown[0x84];
    uint32_t cost;                       // +0x84
    int32_t across, down;
    uint8_t unknown90[4];
    Shape *inside;                       // +0x94
    uint8_t unknown98[8];
    int32_t *around;                     // +0xa0
};
static_assert(__builtin_offsetof(Pool, around) == 0xa0);
struct PoolDetails {   // a line for each
    uint8_t unknown[0xdc];
    void *size, *cost;                   // +0xdc
    uint8_t unknowne4[4];
    void *lines[5];                      // +0xe8
};
void __thiscall details_shown(PoolDetails *self, Pool *pool) {
    g_repeats_zzzq++;
    if (!pool) {
        const auto unknown = [](void *line) { tell(0x616260, line, words(0xf30568)); };
        unknown(self->cost), unknown(self->size);
        for (void *const line : self->lines) unknown(line);
        return;
    }
    {
        Text cost;
        const Text *const its = ((const Text *(__fastcall *)(Text *, uint32_t, uint32_t))0x6be770)(&cost, pool->cost, 0);
        tell(0x615d70, self->cost, its);
    }
    char size[52];
    print(size, words(0xf39fe4), pool->across, pool->down);
    tell(0x616260, self->size, &size[0]);
    const auto is = [self](uint32_t line, const int32_t &number) {
        Text text;
        Block *const its = numbered(&text.block, number);
        tell(0x615d70, self->lines[line], its);
    };
    is(0, (const int32_t &)pool->inside->first);
    is(1, pool->around[1]);
    is(2, (const int32_t &)pool->inside->second);
    is(3, pool->around[4]);
    is(4, pool->around[3]);
}

// ---- 0xc32f60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall watch_made(uint8_t *self) {
    g_repeats_zzzq++;
    {
        const Text title(wide_text(words(0xfb05ec)));
        tell(0xc6af40, self, &title, 1u, 0x180u);
    }
    in(self, 0) = 0xfb0500;
    const auto column = [self](uint32_t called, float share, uint32_t is_last) {
        const Text name(wide_text(words(called)));
        void *const room = memory(0xf0);
        void *const its = room ? tell<void *>(0xc661d0, room, &name, 0xff000000u, 0u) : nullptr;
        tell(0xc6a040, in<void *>(self, 0xe0), its, 0x20u, share, is_last, 1u);
    };
    column(0xf2a894, 0.1f, 0);
    column(0xf6416c, 0, 1);
    return self;
}

// ---- 0x825780 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Options : Text {   // words one after the other
    explicit Options(const void *from) { tell(0x834180, this, from); }
    bool are_over(Text &word) { return tell(0x834540, this, &word) != 0; }
};
void __thiscall options_read(uint8_t *self, const void *from) {
    g_repeats_zzzq++;
    enum : uint32_t { SHARK = 1, TRUCK = 2 };
    Options options(from);
    Text word(no_wide_text());
    while (!options.are_over(word)) {
        const auto is = [&word](uint32_t what) { return is_same(word, Text(wide_text(words(what)))); };
        if (is(0xf768fc)) in(self, 0xe8) = SHARK;
        else if (is(0xf768f4) || is(0xf768ec)) in(self, 0xe8) = TRUCK;
    }
}

// ---- 0x72df40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shown_instead(uint8_t *self, void *what) {
    g_repeats_zzzq++;
    Reference &shown = reference(self, 0x104);
    if (uint8_t *const before = shown.its<0x1310f90>()) of(0x880f60, before);
    kept_anew((uint8_t *)&shown, 0xf3815c, what ? what : tell<void *>(0x882ad0, singleton(0x8839b0), 0u), 0x532a80);
    uint8_t *const now = shown.its<0x1310f90>();
    if (!now) return;
    if (!(now[0x2c] & 1)) of(0x800860, now);
    tell(0x8826f0, shown.its<0x1310f90>(), 1u);
    tell(0x72e7c0, self, 1u);
}

// ---- 0xb8ef10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall visit_begun(uint8_t *self, uint8_t is_whole) {
    g_repeats_zzzq++;
    enum : uint32_t { WAITING = 2, GOING = 1 };
    const auto things = [self] { return in<void *>(design_of(piece_of(self, 0xbc)), 0x84); };
    of(0xb8df10, self);
    of(0xb8a7f0, self);
    if (!self[0x184]) of(0x741740, self);
    tell(0x860530, things(), self + 0x54);
    self[0x184] = 1;
    if (in(self, 0x1ac) == WAITING) {
        of(0x865500, things());
        in(self, 0x1ac) = GOING;
    }
    if (!is_whole) return;
    for (int32_t i = 0;; i++) {
        Reference &group = reference(self, 0xe0);
        if (i >= in<int32_t>(group.its<0x13d0188>(), 0x44)) break;
        const uint32_t place = of(0xb10430, in<void *>(in<void *>(self, 0x74), 0x40), 3u);
        uint8_t *const its = group.its<0x13d0188>();
        tell(0xb8c730, its, of(0xb87eb0, self), place, i, 0u);
    }
}

// ---- 0x617840 ----------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_language(uint32_t name) {
    Text now;
    const Text &its = *of<const Text *>(0x453630, &now);
    const Text one(wide_text(words(name)));
    return is_same(its, one);
}
uint32_t __fastcall by_language(uint8_t *self) {
    g_repeats_zzzq++;
    enum : uint32_t { CHINESE = 0xf26584, SIMPLE_CHINESE = 0xf26564 };
    if (is_language(CHINESE)) return in(self, 0x60);
    if (is_language(SIMPLE_CHINESE)) return in(self, 0x7c);
    return in(self, 0x44);
}

// ---- 0x7a8270 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall job_name(uint8_t *self, Text *to) {
    g_repeats_zzzq++;
    static const uint32_t NAMES[] = {0x12fa77c, 0x12fac30, 0x12fbf3c, 0x1303038, 0x12fdcc4, 0x13058b0, 0x1301588, 0x12fc364};
    const uint32_t job = in(self, 0x524) - 1;
    if (job < 8) to->block = wide_or_none(at<const uint16_t *>(NAMES[job]));
    else tell(0x7c8b10, self, to);
    return to;
}

// ---- 0xb87b10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall name_put_in(uint8_t *self) {
    g_repeats_zzzq++;
    Reference &who = reference(self, 0x80);
    if (!who.its<0x13d0218>()) return;
    const Text mark(wide_text(words(0xf31f48)));
    const Text name(wide_or_none(of<const uint16_t *>(0xb92540, who.its<0x13d0218>())));
    ((void(__fastcall *)(void *, const Text *, const Text *))0xcd23a0)(self + 0x5c, &name, &mark);
}

// ---- 0x638f80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// The best quality for this computer (0 to 4): what its processor, its memory and its card are each good for at most.
int32_t __cdecl best_quality() {
    g_repeats_zzzq++;
    int32_t best = 4;
    const auto at_most = [&best](int32_t quality) { if (quality < best) best = quality; };
    const int64_t speed = ((int64_t(__cdecl *)())0x638da0)();
    static const int64_t SPEEDS[] = {1048576000, 1363148800, 1887436800, 2516582400};
    for (int32_t i = 0; i < 4; i++)
        if (speed < SPEEDS[i]) {
            at_most(i);
            break;
        }
    struct { uint32_t size, load, memory, unknown[5]; } status;
    at<void(__stdcall *)(void *)>(0xf26160)(&status);   // (GlobalMemoryStatus)
    if (status.memory < 250u << 20) at_most(1);
    else if (status.memory < 500u << 20) at_most(2);
    int32_t card = at<uint8_t *>(0x13d0db8)[0x31d];   // (as many textures as it takes at once)
    if (card >= 8) card = 0;
    if (card > 1) card++;
    card += at<int32_t>(0x1106c80);
    if (card < 4) at_most(card < 1 ? 0 : card);
    return best;
}

// ---- 0x8b6fb0 -----------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall visitor_left(uint8_t *self) {
    g_repeats_zzzq++;
    Reference &first = reference(self, 0x108);
    if (!first.its<0x130654c>()) return;
    first.let_go();
    of(0x8b6e80, self);
    reference(self, 0x198).let_go();
    in(self, 0x1e0) = 0;
}

// ---- 0xb7b9d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall owner_gone(uint8_t *self) {
    g_repeats_zzzq++;
    in(self, 0) = 0xf9b830, in(self, 4) = 0xf9b828;
    Reference &owned = reference(self, 0x78);
    if (owned.its<0x13cee84>()) {
        if (uint8_t *const its = owned.its<0x13cee84>()) ask(its, 0, 1u);
        owned.let_go();
    }
    of(0x40f730, &owned);
    of(0xb7a4c0, self);
}

// ---- 0x4aca40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Matrix { uint32_t rows[4][4]; };
void __thiscall seat_place(uint8_t *self, uint32_t, Matrix *to) {
    g_repeats_zzzq++;
    if (!in(self, 0x378)) return;
    uint8_t *const parts = in<uint8_t *>(design_of(piece_of(self, 0x3ac)), 0x84) + 8;
    Matrix room;
    *to = *ask<const Matrix *>(parts, 8, &room, *in<uint32_t *>(self, 0x374));
}

// ---- 0xb333e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block bytes_or_none(const char *from) { return from ? made_by(0xbcfb10, from) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1); }
void __fastcall files_dropped(uint8_t *self) {
    g_repeats_zzzq++;
    static const uint32_t FROM_BOTH[] = {0x496aa0, 0x496a60};
    for (const uint32_t how : FROM_BOTH) {
        const Text folder(bytes_or_none(in<const char *>(in<void *>(self, 0x54), 0x14)));
        const Bytes name(in<Block>(self, 0x44));
        tell(how, singleton(0x496040), &name.block, &folder.block);
    }
}

// ---- 0xa60590 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Vector { uint32_t x, y, z; };   // (as words)
struct Camera {
    void *table;
    uint8_t *of;                         // +4
    uint8_t unknown8[8];
    struct Axes { Vector across; uint32_t unknownc; Vector up; uint32_t unknown1c; Vector along; uint32_t unknown2c, distance; uint8_t unknown34[0xc]; } now, before;   // +0x10, +0x50
    Vector place; uint32_t unknown9c;    // +0x90
    Vector was_at;                       // +0xa0
};
static_assert(__builtin_offsetof(Camera, before) == 0x50 && __builtin_offsetof(Camera, was_at) == 0xa0);
void __fastcall camera_begins(Camera *self) {
    g_repeats_zzzq++;
    uint8_t *const from = self->of;
    self->place = in<Vector>(from, 0x160);
    self->was_at = self->place;
    self->now.across = in<Vector>(from, 0x120);
    self->now.up = in<Vector>(from, 0x130);
    self->now.along = in<Vector>(from, 0x140);
    self->now.distance = in(from, 0x150);
    self->before.across = self->now.across;
    self->before.up = self->now.up;
    self->before.along = self->now.along;
    self->before.distance = self->now.distance;
    void *const window = at<void *>(0x12f83f0);
    if (!window) return;
    const auto half = [window](uint32_t end) { return (float)(((Exact)in<float>(window, end) - in<float>(window, end - 8)) * 0.5f); };
    const struct { float x, y; } middle = {half(0x84), half(0x88)};
    ask(self, 8, &middle);
}

// ---- 0x9bcf80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall button_lit(uint8_t *self, uint8_t is_lit) {
    g_repeats_zzzq++;
    self[0x49] = is_lit;
    Reference &what = reference(self, 0x20);
    if (!what.its<0x1341524>()) return;
    const uint32_t *const pictures = (const uint32_t *)(is_lit ? 0x10eeea4 : 0x10eee90);
    tell(0x67b4b0, in<void *>(self, 0x44), pictures[in(what.its<0x1341524>(), 0xa8)], 0u);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4737b0[] = {0x6a, 0xff, 0x68, 0x3c, 0xd1, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZQ::PhotoTold", 0x4737b0, first_0x4737b0, (&photo_told), &g_repeats_zzzq);
static const uint8_t first_0xa82220[] = {0x6a, 0xff, 0x68, 0xf0, 0x41, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZQ::DetailsShown", 0xa82220, first_0xa82220, (&details_shown), &g_repeats_zzzq);
static const uint8_t first_0xc32f60[] = {0x6a, 0xff, 0x68, 0x67, 0x02, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZQ::WatchMade", 0xc32f60, first_0xc32f60, (&watch_made), &g_repeats_zzzq);
static const uint8_t first_0x825780[] = {0x6a, 0xff, 0x68, 0x49, 0xee, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZQ::OptionsRead", 0x825780, first_0x825780, (&options_read), &g_repeats_zzzq);
static const uint8_t first_0x72df40[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x70, 0xc7, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZQ::ShownInstead", 0x72df40, first_0x72df40, (&shown_instead), &g_repeats_zzzq);
static const uint8_t first_0xb8ef10[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0xf5, 0xef, 0xff, 0xff, 0x8b, 0xce, 0xe8};
REWRITE("RepeatsZZZQ::VisitBegun", 0xb8ef10, first_0xb8ef10, (&visit_begun), &g_repeats_zzzq);
static const uint8_t first_0x617840[] = {0x6a, 0xff, 0x68, 0x86, 0xb3, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZQ::ByLanguage", 0x617840, first_0x617840, (&by_language), &g_repeats_zzzq);
static const uint8_t first_0x7a8270[] = {0x6a, 0xff, 0x68, 0xf8, 0x63, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZQ::JobName", 0x7a8270, first_0x7a8270, (&job_name), &g_repeats_zzzq);
static const uint8_t first_0xb87b10[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x76, 0x8d, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZQ::NamePutIn", 0xb87b10, first_0xb87b10, (&name_put_in), &g_repeats_zzzq);
static const uint8_t first_0x638f80[] = {0x83, 0xec, 0x2c, 0x56, 0xbe, 0x04, 0x00, 0x00, 0x00, 0x89, 0x74, 0x24, 0x04, 0xe8};
REWRITE("RepeatsZZZQ::BestQuality", 0x638f80, first_0x638f80, (&best_quality), &g_repeats_zzzq);
static const uint8_t first_0x8b6fb0[] = {0x55, 0x56, 0x8b, 0xe9, 0x8a, 0x85, 0x20, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x8d};
REWRITE("RepeatsZZZQ::VisitorLeft", 0x8b6fb0, first_0x8b6fb0, (&visitor_left), &g_repeats_zzzq);
static const uint8_t first_0xb7b9d0[] = {0x6a, 0xff, 0x68, 0x63, 0x7c, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZQ::OwnerGone", 0xb7b9d0, first_0xb7b9d0, (&owner_gone), &g_repeats_zzzq);
static const uint8_t first_0x4aca40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x8b, 0xd9, 0x8b, 0x83};
REWRITE("RepeatsZZZQ::SeatPlace", 0x4aca40, first_0x4aca40, (&seat_place), &g_repeats_zzzq);
static const uint8_t first_0xb333e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x06, 0x31, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZQ::FilesDropped", 0xb333e0, first_0xb333e0, (&files_dropped), &g_repeats_zzzq);
static const uint8_t first_0xa60590[] = {0x83, 0xec, 0x08, 0x8b, 0x41, 0x04, 0x8b, 0x90, 0x60, 0x01, 0x00, 0x00, 0x89, 0x91};
REWRITE("RepeatsZZZQ::CameraBegins", 0xa60590, first_0xa60590, (&camera_begins), &g_repeats_zzzq);
static const uint8_t first_0x9bcf80[] = {0x8a, 0x44, 0x24, 0x04, 0x56, 0x8b, 0xf1, 0x88, 0x46, 0x49, 0x8a, 0x46, 0x38, 0x84};
REWRITE("RepeatsZZZQ::ButtonLit", 0x9bcf80, first_0x9bcf80, (&button_lit), &g_repeats_zzzq);
