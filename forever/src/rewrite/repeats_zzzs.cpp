// More functions that ask what a thing refers to: people meeting and duelling, a coaster's pieces, trains on their line, attractions put down,
// folders of the user's.
#include "exact_math.h"
#include "references.h"

namespace {

volatile long g_repeats_zzzs;

template <uint32_t ID> uint8_t *other(void *self, uint32_t at) { return reference(self, at).its<ID>(); }
enum : uint32_t { ATTRACTION = 0x130b5c8, DISPLAY = 0x1310f90, TRAIN = 0x12f5544, RIDE = 0x12f54e0, PIECE = 0x12f5608, LINE = 0x12f5638, WATCHER = 0x1306ba8, FIREWORK = 0x13ce3bc, ANIMAL = 0x13ce968, PERSON = 0x1309020, CAR = 0x12f50d4 };
uint8_t *piece_after(void *piece) { return other<PIECE>(piece, 0x174); }
uint8_t *piece_before(void *piece) { return other<PIECE>(piece, 0x158); }
uint8_t *part_in(void *object, uint32_t id) {   // of an object that nothing refers to here
    struct { uint32_t unknown[3]; void *object; } handle = {{}, object};
    return (uint8_t *)find_interface((uint8_t *)&handle, (const int32_t *)id);
}
void *owner_of(void *part) { return of<void *>(0xb7a5a0, part); }
void ended(void *part) { tell(0xb7aad0, part, 0u); }

// ---- 0xafe3c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall next_made(uint8_t *self, uint32_t) {
    g_repeats_zzzs++;
    const auto maker = [self] { return other<0x13ce94c>(self, 0x158); };
    if (uint8_t *const its = maker()) ask(its, 4);
    uint8_t *const by = maker();
    uint8_t *const made = ((uint8_t * (__fastcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xb415f0)(by, in(self, 0x174), 1, 0, 1);
    made[0x264] = 0;
    of(0xb6b670, at<void *>(0x13ceee8));
    tell(0xb6b5c0, at<void *>(0x13ceee8), made, 0u, 1u);
}

// ---- 0x849ea0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall row_chosen(uint8_t *self, int32_t which) {
    g_repeats_zzzs++;
    int32_t &now = in<int32_t>(self, 0x90);
    if (which >= in<int32_t>(in<void *>(self, 0x20), 0x50) || which == now) return;
    now = which;
    if (uint8_t *const its = other<ATTRACTION>(self, 0x54)) tell(0x8335e0, its, now);
}

// ---- 0x4cffe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall which_train(uint8_t *self) {
    g_repeats_zzzs++;
    enum : uint32_t { NONE, THE_SAME, ANOTHER };
    const auto train = [self] { return other<TRAIN>(self, 0x34); };
    if (!train()) return NONE;
    if (in<int32_t>(train(), 0x6b0) > 1) return ANOTHER;
    uint8_t *const next = tell<uint8_t *>(0x4cf190, self - 4, train(), 1u);
    return next == train() ? THE_SAME : next ? ANOTHER : NONE;
}

// ---- 0xac5d80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall time_of_its(uint8_t *self) {
    g_repeats_zzzs++;
    const auto its = [self] { return other<FIREWORK>(self, 4); };
    const uint32_t start = in(its(), 0x134);
    return (self[0x20] & 1 ? in(its(), 0x124) : tell(0xaba650, its(), (uint32_t)self[0x21])) + start;
}

// ---- 0x4e7380 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall is_the_next(uint8_t *self, uint8_t *piece) {   // (true for the first)
    g_repeats_zzzs++;
    const auto last = [self] { return tell<uint8_t *>(0x531730, ask<void *>(self, 0x68), in(self, 0xb8)); };
    if (!last()) return true;
    uint8_t *const design = design_of(last());
    uint32_t x = in(design, 0xa0), z = in(design, 0xa4);
    const uint32_t height = in(design, 0xa8);
    switch (in(design, 0xac)) {
    case 0: x--; break;
    case 1: z++; break;
    case 2: x++; break;
    case 3: z--; break;
    }
    return in(design_of(piece), 0xa0) == x && in(design_of(piece), 0xa8) == height && in(design_of(piece), 0xa4) == z;
}

// ---- 0x5e63f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall station_joined(uint8_t *self, uint8_t *piece) {
    g_repeats_zzzs++;
    enum : uint32_t { STATION = 0x1d };
    if (in(ask<void *>(piece + 0x40, 0x94), 0x10) != STATION || !piece_after(piece)) return;
    const uint32_t from = 0xf3f6e4, to = 0xf3f6e8;   // (objects with a table alone)
    tell(0x5e3f00, self, piece_after(piece), &from, &to, 0u);
}

// ---- 0x5a9ec0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall timing_made(uint8_t *self) {
    g_repeats_zzzs++;
    enum : uint32_t { HAS_BLOCKS = 0x400000 };
    const auto track = [self] { return of<void *>(0x59b030, other<RIDE>(self, 0x30c)); };
    const auto first = [&track] { return of<uint8_t *>(0x5d4fd0, track()); };
    if (first()) {
        void *const shape = ask<void *>(first() + 0x40, 0x94);
        if (in(shape, 0x18) & HAS_BLOCKS && in<int32_t>(shape, 0xe4) >= 2 && in(shape, 0xe8)) {
            void *const room = memory(0x1c);
            return room ? tell<void *>(0x58c500, room, track()) : nullptr;
        }
    }
    return of<void *>(0x4bf500, self);
}

// ---- 0x84aa80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall design_told_of(uint8_t *self) {
    g_repeats_zzzs++;
    uint8_t *const design = other<ATTRACTION>(self, 0x54);
    if (!design) return;
    forget(design + 0xb8);
    refer(design + 0xb8, of<uint8_t *>(0x805700, self - 0x40));
}

// ---- 0xa873a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall watcher_gone(uint8_t *self) {
    g_repeats_zzzs++;
    if (uint8_t *const its = other<WATCHER>(self, 0x68)) ask(its, 0, 1u);
    of(0x8338b0, self);
}

// ---- 0x8378f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall chosen_shown(uint8_t *self) {
    g_repeats_zzzs++;
    const auto display = [self] { return other<DISPLAY>(self, 0x17c); };
    if (in(self, 0x1a0)) {
        uint8_t *its = display();
        ask(in<void *>(self, 0x1a0), 0, its);
        its = display();
        tell(0x67a580, self, ask<uint8_t>(in<void *>(self, 0x1a0), 0xc, its) ? 1u : 0u);
        return;
    }
    if (!in(self, 0x198) && tell<uint8_t>(0x43ffb0, singleton(0x440fd0), 0x21u)) of(0x836bd0, self);
    if (!in(self, 0x198)) return;
    uint8_t *const its = display();
    tell(0x662fe0, singleton(0x41b0b0), its);
    of(0x6b0990, in<void *>(self, 0x3c));
}

// ---- 0x5b55c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall opened_or_tested(uint8_t *self) {
    g_repeats_zzzs++;
    of(0x530140, self);
    if (!in(self, 0x70)) {
        if (self[0x861]) of(0x5b0370, self);
        return;
    }
    const int32_t many = of<int32_t>(0x5aebb0, self);
    if (many < in<int32_t>(self, 0x3d8)) {
        tell(0x5b0460, self, many);
        return;
    }
    tell(0x5af800, self, 0u);
    of(0x59c780, other<RIDE>(self, 0x360));
    of(0x59c7e0, other<RIDE>(self, 0x360));
}

// ---- 0xb7bd00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall is_group_ready(uint8_t *self) {
    g_repeats_zzzs++;
    const auto group = [self] { return other<0x13cee84>(self, 0x78); };
    if (!group()) return true;
    const uint32_t many = in(group(), 0x4c);
    if (self[0x94] ? many != 0 : many == 1) return true;
    void *const owner = owner_of(self);
    uint8_t *const its = group();
    ask(its, 0x20, of(0xb44910, owner));
    return false;
}

// ---- 0x532bb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall all_placed(uint8_t *self) {
    g_repeats_zzzs++;
    const auto list = [self] { return other<0x12f5338>(self, 0x204); };
    for (int32_t i = 0; i < in<int32_t>(list(), 0x44); i++) {
        uint8_t *const one = in<uint8_t *>(list(), 0x40) + i * 0xe0;
        tell(0x558380, one, of(0x4aa3e0, self), self + 0x1c0);
    }
}

// ---- 0x5928c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_redrawn(uint8_t *self, uint32_t) {
    g_repeats_zzzs++;
    of(0x82e090, design_of(piece_of(self, 0x1ec)));
}
// ---- 0x4aa5b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall design_of_place(uint8_t *self) {
    g_repeats_zzzs++;
    return design_of(piece_of(self, 0x3ac));
}

// ---- 0x573a40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall train_let_on(uint8_t *self) {
    g_repeats_zzzs++;
    of(0x5a1b50, other<TRAIN>(self, 0x44));
    if (!in(other<TRAIN>(self, 0x44), 0x70)) return;
    of(0x569e50, self);
    of(0x56b290, self);
}

// ---- 0x568150 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Marker { uint32_t unknown; float place; uint32_t unknown8[10]; };   // along a line
static_assert(sizeof(Marker) == 0x30);
void __thiscall marker_passed(uint8_t *self, const float *way) {
    g_repeats_zzzs++;
    enum : uint32_t { PASSED = 0x3c };
    const auto line = [self] { return other<LINE>(self, 0xd8); };
    for (int32_t i = 0; i < in<int32_t>(line(), 0x114); i++) {
        uint8_t *const its = line();
        void *const kind = in<void *>(other<TRAIN>(self, 0x44), 0x6f4);
        float spot = (float)((Exact)in<Marker *>(its, 0x110)[i].place + in<float>(kind, 0x18));
        tell(0x5dbcd0, line(), &spot);
        if (!(in<float>(self, 0x70) > 0)) continue;
        if (((uint8_t(__stdcall *)(float, float, float, float))0x59a1e0)(way[1], in<float>(self, 0x68), in<float>(self, 0x70), spot)) {
            ask(self, 0x34, (uint32_t)PASSED);
            return;
        }
    }
    tell(0x561c00, self, way, 0u);
}

// ---- 0x6f2740 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall sound_started(uint8_t *self) {
    g_repeats_zzzs++;
    enum : uint32_t { SOUND = 6 };
    uint8_t *const its = other<0x1306154>(self, 0x84);
    if (!its) return 0;
    void *const entry = tell<void *>(0x6fd6d0, its, 0u);
    if (!entry || in(entry, 0x14) != SOUND) return 0;
    void *const sound = of<void *>(0x6f0c40, in<void *>(in<void *>(entry, 4), 0xc));
    return sound ? tell(0x708a30, sound, 1.0f, 0.5f) : 0;
}

// ---- 0x52c4c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall rider_seen(uint8_t *self) {
    g_repeats_zzzs++;
    of(0x506320, self);
    if (!self[0x1c1]) {
        const auto car = [self] { return other<CAR>(self, 0xc0); };
        void *made = memory(0x190);
        if (made) {
            void *const seat = of<void *>(0x510d30, car());
            uint8_t *const its = car();
            void *const shapes = in<void *>(car(), 0x414);
            const bool is_other = in(self, 0x1c4) != 0, is_open = of(0x5138a0, its) != 0;
            const uint32_t shape = in(shapes, is_other ? is_open ? 0x130 : 0xd8 : is_open ? 0x12c : 0x14);
            made = tell<void *>(0x86d3a0, made, shape, 0x17u, 0u, 0u, 1u, (uint32_t)(in(self, 0x160) != 0), (uint32_t)(uintptr_t)seat + 0x310);
        }
        ask(self, 0x28, made);
        void *&model = in<void *>(self, 0xf4);
        void *const shown = model;
        tell(0x560fe0, of<void *>(0x510d30, car()), shown);
        const float as_it_is[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
        tell(0x869400, model, &as_it_is);
        tell(0x868000, model, 0.1f);
    }
    of(0x508330, self);
}

// ---- 0x56a530 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall leaves_station(uint8_t *self) {
    g_repeats_zzzs++;
    enum : uint32_t { WAITING = 5, CLOSED = 5, TESTED = 2 };
    const auto state = [self] { return in(other<TRAIN>(self, 0x44), 0x38c); };
    bool is_let_go = true;
    if (state() == CLOSED) is_let_go = in(self, 0x274) == 0;
    else if (in(self, 0x60) == WAITING) is_let_go = state() != TESTED;
    const bool is_closed = state() == CLOSED;
    return tell(0x5e0c10, of<void *>(0x564420, self), in(self, 0x228), self, (uint32_t)is_let_go, (uint32_t)is_closed);
}

// ---- 0x9a6ed0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void picture_told(uint8_t *self, uint32_t shown_at, uint32_t picture_at) {
    uint8_t *const its = other<DISPLAY>(self, shown_at);
    tell(0x83f800, in<void *>(self, picture_at), its ? in(its, 0xcc) : 0, 0u);
}
void __fastcall page_picture_told(uint8_t *self) {
    g_repeats_zzzs++;
    self[0x60] = 0;
    picture_told(self, 0x28, 0x8c);
}
// ---- 0x663560 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall details_picture_told(uint8_t *self) {
    g_repeats_zzzs++;
    self[0x4c] = 0;
    picture_told(self, 0x14, ~3u);
}

// ---- 0x84a9a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall ended_by_its(uint8_t *self, uint32_t, uint32_t how) {
    g_repeats_zzzs++;
    if (uint8_t *const its = other<0x130bbcc>(self, 0xb0)) return ask<uint8_t>(its, 0x24, self, how);
    if (!self[0xd4]) ask(self, 0, 1u);
    return true;
}

// ---- 0xb9f4e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall all_left(uint8_t *self) {
    g_repeats_zzzs++;
    for (int32_t i = 0; i < in<int32_t>(self, 0x78); i++) {
        const auto one = [self, i] { return in<uint8_t *>(self, 0x74) + i * 0xb8; };
        const auto its = [&one] { return other<0x13d0634>(one(), 0x5c); };
        if (!one()[0] || !its()) continue;
        ask(its() + 0x40, 0x88);
        ask(its() + 0x40, 0x8c);
    }
}

// ---- 0x5d9920 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall pieces_to_the_last(uint8_t *self) {
    g_repeats_zzzs++;
    int32_t many = 0;
    for (uint8_t *piece = of<uint8_t *>(0x5d4f10, self); piece; piece = piece_before(piece)) {
        many++;
        if (piece == other<PIECE>(self, 0x88)) break;
    }
    return many;
}
// ---- 0x5d5450 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall are_all_built(uint8_t *self) {
    g_repeats_zzzs++;
    for (uint8_t *piece = of<uint8_t *>(0x5d4f10, self); piece;) {
        if (!of<uint8_t>(0x5bd710, piece)) return false;
        piece = piece_before(piece);
        if (piece && piece == other<PIECE>(self, 0x6c)) break;
    }
    return true;
}
// ---- 0x5d6650 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall turned_level(uint8_t *self) {   // every piece from the first on, to four angles of none
    g_repeats_zzzs++;
    struct { uint32_t is_known; float *angles; uint32_t many; } level;
    of(0x581220, &level);
    for (uint32_t i = 0; i < 4; i++) tell(0x581300, &level, i, 0.0f);
    for (uint8_t *piece = other<PIECE>(self, 0x6c); piece;) {
        tell(0x5bf3e0, piece, &level);
        piece = piece_before(piece);
        if (piece == other<PIECE>(self, 0x6c)) break;
    }
    if (level.angles) ((void(__cdecl *)(void *))0xbce010)(level.angles);
}

// ---- 0x7ca7b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Friend { uint32_t unknown; Friend *next; Reference *who; };   // (one with none after it is the list's end)
uint8_t *__fastcall one_sitting(uint8_t *self) {
    g_repeats_zzzs++;
    enum : uint32_t { SITTING = 7 };
    void *const list = in<void *>(self, 0x30c);
    if (!list) return nullptr;
    for (Friend *one = in<Friend *>(list, 4); one->next; one = one->next) {
        const auto its = [one] { return one->who->its<PERSON>(); };
        if (in(its(), 0x190) == SITTING && (in(its(), 0x194) == 2 || in(its(), 0x194) == 3)) return its();
    }
    return nullptr;
}

// ---- 0xb21b90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall partner_met(uint8_t *self, uint32_t) {
    g_repeats_zzzs++;
    enum : uint32_t { TOGETHER = 4, WAIT = 4 };
    const auto partner = [self] { return other<0x13ce834>(self, 0x98); };
    self[0xe1] = 1;
    uint8_t *const its = partner();
    if (its && its[0xe1]) {
        void *const doing = of<void *>(0xb44da0, other<ANIMAL>(self, 0x7c));
        if (uint8_t *const wait = doing ? part_in(doing, 0x13d00a4) : nullptr) of(0xb7bc40, wait);
        in(self, 0x78) = TOGETHER;
        in(partner(), 0x78) = TOGETHER;
        return;
    }
    void *const made = ((void *(__fastcall *)(uint32_t, uint8_t))0xb7e830)(WAIT, 0);
    ask(made, 0x50, 1u);
    tell(0xb47380, owner_of(self), made);
}

// ---- 0x5c1330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall may_go(uint8_t *self) {
    g_repeats_zzzs++;
    uint8_t *const its = other<0x12f537c>(self, 0x1fc);
    if (!its) return true;
    return of<uint8_t>(0x56a530, its) && (Exact)in<int32_t>(self, 0x198) < in<float>(self, 0x22c);
}

// ---- 0xb17710 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Point { float x, y, z; };
void __thiscall animal_followed(uint8_t *self, float time) {
    g_repeats_zzzs++;
    constexpr float MOVED = 4;
    const auto animal = [self] { return other<ANIMAL>(self, 0xb4); };
    const auto place = [](void *of_whom) -> const Point & { return in<Point>(of<void *>(0xb448b0, of_whom), 0x30); };
    if (!animal()) {
        ended(self);
        return;
    }
    Point &goal = in<Point>(self, 0xa0);
    const float &near_enough = in<float>(self, 0xd0);
    const auto to_goal = [&goal](const Point &from) {
        const float x = kept((Exact)from.x - goal.x);
        const Exact z = (Exact)from.z - goal.z;
        return root(z * z + (Exact)x * x);
    };
    if (to_goal(place(animal())) > MOVED) {
        goal = place(animal());
        if (uint8_t *const way = other<0x13ceec4>(self, 0xd4)) ask(way, 0x38, &goal, near_enough);
    }
    if (to_goal(place(owner_of(self))) < near_enough) ended(self);
    if (self[0x41] && !self[0x40]) tell(0xb7cba0, self, time);
}

// ---- 0x99f6b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct UserFolder : Text {   // the game's own in the user's documents, `after` it
    explicit UserFolder(const char *after) {
        Text game, documents, before, whole;
        const Block &its_game = *tell<Block *>(0x458150, &game), &its_documents = *tell<Block *>(0x458130, &documents);
        joined(*joined(*joined(its_documents, &before.block, "\\"), &whole.block, its_game), &block, after);
    }
};
void __cdecl effects_listed() {
    g_repeats_zzzs++;
    const UserFolder folder("\\");
    tell(0x9d0ac0, singleton(0x477680), 1u);
    {
        Text effects;
        joined(folder.block, &effects.block, "FireworkEffects\\");
        void *const list = in<void *>(in<void *>(at<void *>(0x1103c58), 0x34c), 0x154);
        tell(0x9bfb70, list, effects.shared());
    }
    of(0x6afc20, in<void *>(at<void *>(0x1103c58), 0x34c));
}
// ---- 0x66ffa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void coasters_listed_in(const Block *folder) { of(0x66fdf0, folder); }
void __cdecl coasters_listed() {
    g_repeats_zzzs++;
    {
        Text game, documents, before, whole, folder;
        const Block &its_game = *tell<Block *>(0x458150, &game), &its_documents = *tell<Block *>(0x458130, &documents);
        coasters_listed_in(joined(*joined(*joined(its_documents, &before.block, "\\"), &whole.block, its_game), &folder.block, "\\Coasters\\"));
    }
    {
        const char *const path = singleton<const char *>(0xc03a80);
        const Text start(path ? wide_text(path) : no_wide_text());
        Text folder;
        coasters_listed_in(joined(start.block, &folder.block, "Coaster Designs\\"));
    }
    if (void *const window = at<void *>(0x12f8150)) of(0x66cce0, in<void *>(window, 0x184));
}

// ---- 0x53d720 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Found {   // files of a kind in a folder
    uint32_t unknown;
    void *it;
    Found(const Block &folder, const Block &kind) {
        const Bytes every(kind), in(folder);
        tell(0xbe5570, this, &in.block, &every.block);
    }
    ~Found() { of(0xbe47b0, this); }
};
bool __stdcall has_a_file(Block folder, Block kind) {   // (the texts are given for good)
    g_repeats_zzzs++;
    const Text its_kind(kind), its_folder(folder);
    Found all(folder, kind);
    for (; ask<uint8_t>(all.it, 4); ask(all.it, 8))
        if (!ask<uint8_t>(all.it, 0x10)) return true;
    return false;
}

// ---- 0x4b4480 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shape_changed(uint8_t *self, void *which, uint32_t how) {
    g_repeats_zzzs++;
    enum : uint32_t { TURNS = 0x4000 };
    uint8_t *const whole = self - 0x1a8;
    void *const kind = in<void *>(self, 0x200);
    if (of<uint8_t *>(0xbb3e70, of<void *>(0xbb5130, kind))[1] > 1 && in<int32_t>(kind, 0x24) > 0) {
        tell(0x4b1920, whole, which, how);
        tell(0x535610, self, which, how);
        return;
    }
    const auto design = [self] { return design_of(piece_of(self, 0x204)); };
    if (which != in<void *>(design(), 0x84)) {
        tell(0x535610, self, which, how);
        return;
    }
    ask(design() + 0x68, 4, which, how);
    if (at<uint8_t>(0x12f4b6e)) of(0x4acc70, whole);
    else if (at<uint8_t>(0x12f4b6d)) of(0x4acd60, whole);
    else tell(in(self - 0xc4, 0) & TURNS ? 0x4b3920 : 0x4b2f50, whole, which, how);
}

// ---- 0x849ab0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall design_coloured(uint8_t *self, bool is_wrong, bool is_chosen) {
    g_repeats_zzzs++;
    const auto design = [self] { return other<ATTRACTION>(self, 0x54); };
    const bool is_marked = self[0x94] != 0;
    if (is_marked) {
        uint8_t *const its = design();
        in(its, 0x58) = 1;
        in(its, 0x5c) = 0;
    }
    if (self[0xec]) {
        tell(0x82fb30, design(), 0u, self + 0x3c);
        const auto own_or = [self](uint32_t at, int32_t usual) {
            const int32_t own = in<int32_t>(self, at);
            return own < 0 ? usual : own;
        };
        int32_t colour = 0;
        if (self[0x94]) colour = is_wrong ? own_or(0x98, 3) : is_chosen ? own_or(0x9c, 2) : own_or(0x9c, 4);
        tell(0x82fc00, design(), colour);
    }
    tell(0x827990, design(), 1u);
    tell(0x82ef60, design(), in(self, 0x24), in(self, 0x28), in(self, 0x2c), in(self, 0x30), in(self, 0x34), 0u);
}

// ---- 0x5c3ca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_moved_on(uint8_t *self, float time) {
    g_repeats_zzzs++;
    if (time < 0) return;
    Exact start = of<Exact>(0x5c17f0, self);
    if (start < 0) start = 0;
    const Exact since = time - start;
    float now = kept(since);
    if (since < 0) now = kept(of<Exact>(0x5c1770, self) + now);
    if (in(design_of(self), 0x84)) tell(0x868000, in<void *>(design_of(self), 0x84), now);
}

// ---- 0x562b70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall doors_awaited(uint8_t *self) {
    g_repeats_zzzs++;
    enum : uint32_t { OPENING = 2, OPEN = 3 };
    if (in(self, 0x60) != OPENING) return;
    const auto doors = [self] { return other<TRAIN>(self, 0x44) + 0x140; };
    if (ask<uint8_t>(doors(), 0x3c) || ask<uint8_t>(doors(), 0x5c)) return;
    ask(self, 0x34, (uint32_t)OPEN);
}

// ---- 0x98dda0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall longest_found(uint8_t *self) {
    g_repeats_zzzs++;
    float &longest = in<float>(self, 0x110);
    longest = 0;
    if (uint8_t *const its = other<0x13ce5ec>(self, 0x98)) longest = kept(of<Exact>(0xaf11a0, its));
    for (int32_t i = 0; i < in<int32_t>(self, 0x108); i++) {
        const Exact one = of<Exact>(0x98bad0, in<uint8_t *>(self, 0x104) + i * 0x58);
        if (one > longest) longest = kept(one);
    }
}

// ---- 0x9bd0a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall list_filled(uint8_t *self, uint8_t *window) {
    g_repeats_zzzs++;
    uint8_t *const one = other<0x1341524>(self, 0x20);
    tell(0x9bb8e0, in<void *>(window, 0x154), one);
    uint8_t *const next = other<0x1341548>(self, 4);
    tell(0x9bb9f0, in<void *>(window, 0x154), next);
    tell(0x6b1330, window, 4u, at(0x12f83f0));
    return true;
}

// ---- 0xb30a40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall duel_went_on(uint8_t *self, float time) {
    g_repeats_zzzs++;
    enum : uint32_t { STARTING = 1, WALKING = 2, ANSWERING = 3, MEETING = 4, SPARRING = 5 };
    constexpr float TOO_LONG = 15, LONG = 5, A_ROUND = 10;
    const auto duel = [self] { return other<0x13ce90c>(self, 0x98); };
    const float &so_far = in<float>(self, 0x60);
    if (!duel() || !of(0xb30030, duel())) {
        if (of(0xb7bb70, self)) of<uint8_t *>(0xb7bb70, self)[0x51] = 1;
        ended(self);
        return;
    }
    bool is_over = false;
    if (uint8_t *const what = of<uint8_t *>(0xb7a600, self)) switch (in(duel(), 0x7c)) {
        case ANSWERING: what[0x1c] = 1; break;
        case WALKING: tell(0xb34fa0, owner_of(self), time); break;
        case STARTING:
            if (!self[0xb8]) {
                self[0xb8] = 1;
                const int32_t who_leads = of<int32_t>(0xb8c150, of<void *>(0xb30030, duel()));
                if (who_leads > 0) of(0xb2f730, what);
                else if (who_leads < 0) of(0xb2f770, what);
            }
            is_over = tell<uint8_t>(0xb34ef0, owner_of(self), time) != 0;
        }
    uint8_t *theirs = nullptr;
    const auto goes_on = [&] {   // (or is ended, with the rival's when both have met)
        if (in(self, 0x68)) return true;
        switch (in(duel(), 0x7c)) {
        case ANSWERING: return !(so_far > TOO_LONG && tell<uint8_t>(0xb34e60, owner_of(self), time));
        case MEETING: {
            if (!(so_far > LONG)) return true;
            void *const rival = of<void *>(0xb1bb50, other<0x13ce7e0>(duel(), 0x110));
            if (!rival) return false;
            uint8_t *const its = of<uint8_t *>(0xb2f800, of<void *>(0xb44da0, rival));
            if (!its || in(other<0x13ce90c>(its, 0x98), 0x7c) != MEETING) return true;
            theirs = its;
            return false;
        }
        case SPARRING: {
            float &round = in<float>(self, 0xb4);
            const Exact now = (Exact)time + round;
            round = kept(now);
            if (!(now > A_ROUND)) return true;
            uint8_t *const its = duel();
            tell(0xb41ee0, owner_of(self), its);
            round = 0;
            return in<int32_t>(owner_of(self), 0x234) > 0;
        }
        default: return !(so_far > TOO_LONG || is_over);
        }
    };
    if (goes_on()) {
        tell(0xb7cba0, self, time);
        return;
    }
    ended(self);
    if (theirs) ended(theirs);
}

// ---- 0xb45c30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sign_shown(uint8_t *self) {
    g_repeats_zzzs++;
    const auto animal = [self] { return other<0x13ce94c>(self, 0x40); };
    Reference &sign = reference(self, 0x5c);
    const auto its = [&sign] { return sign.its<0x13d0168>(); };
    if (!animal()) {
        ask(self, 0, 1u);
        return;
    }
    tell(0xb33d10, animal(), 1u);
    if (!its()) {
        void *const room = memory(0x100);
        void *const made = room ? tell<void *>(0xb849b0, room, 0u, 0u, 0u) : nullptr;
        Reference to_it;
        tell(0xb456b0, &to_it, made);
        tell(0xb44830, &sign, &to_it);
        of(0x40f730, &to_it);
        uint8_t *const shown = its();
        if (!(shown[0x2c] & 1)) of(0x800860, shown);
    }
    const char *const called = in<const char *>(in<void *>(animal(), 0x54), 0x14);
    const Text name(called ? wide_text(called) : no_wide_text());
    void *const kind = in<void *>(animal(), 0x54);
    const uint32_t which = in(self, 0xa4), value = in(kind, 0x18 + (which < 3 ? which : 3) * 4);
    const uint32_t flags = in(self, 0xa8) >> 3 & 0xffffff01;
    tell(0xb84390, its() + 0x40, value, flags, &name);
}

// ---- 0x737ce0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_shown(uint8_t *self, void *design) {
    g_repeats_zzzs++;
    Reference &kept_design = reference(self, 0xa8);
    const auto its = [&kept_design] { return kept_design.its<DISPLAY>(); };
    void *&model = in<void *>(self, 0xc4);
    if (its()) {
        if (model) {
            of(0x86a0d0, model);
            ((void(__cdecl *)(void *))0xbce000)(model);
        }
        model = nullptr;
        of(0x880f60, its());
        kept_design.let_go();
        in(self, 0xd4) = ~0u;
    }
    kept_anew(self + 0xa8, 0xf3815c, design, 0x532a80);
    if (!its()) return;
    tell(0x8826f0, its(), 1u);
    void *const picture = in<void *>(its(), 0xcc);
    const uint32_t shape = *in<uint32_t *>(picture, 0x54);
    void *const room = memory(0x190);
    model = room ? tell<void *>(0x86d3a0, room, shape, in(picture, 0x48), 0u, 0u, 0u, 0u, 0u) : nullptr;
    tell(0x736a90, self, 0u);
    const uint32_t where = of(0x736010, self);
    tell(0x86d0a0, model, 0u, where);
}

// ---- 0xa97640 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall added_to_firework(uint8_t *self) {
    g_repeats_zzzs++;
    if (uint8_t *const its = other<FIREWORK>(self, 0x60)) {
        Node *const after = in<Node *>(its, 0x1c4), *const own = (Node *)(self + 0x94);
        own->prev = after->prev;
        after->prev->next = own;
        own->next = after;
        after->prev = own;
    }
    of(0x833d30, self);
    of(0x865500, in<void *>(of<void *>(0x833850, self), 0x84));
}

// ---- 0x5591e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall stands_behind(uint8_t *self) {
    g_repeats_zzzs++;
    const auto design = [self] { return design_of(piece_of(self, 0)); };
    if (!piece_of(self, 0) || !design()) return 0;
    const float(*const turned)[4] = in<float[4][4]>(design(), 0xf0);
    constexpr float BEHIND = 4, NOT = 0;
    Point spot;
    float *const to = &spot.x;
    for (int k = 0; k < 3; k++) to[k] = kept(((Exact)turned[2][k] + turned[1][k]) * NOT - (Exact)turned[0][k] * BEHIND + turned[3][k]);
    return tell(0x71b370, singleton(0x40a010), &spot, 0u);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xafe3c0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x70, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZS::NextMade", 0xafe3c0, first_0xafe3c0, (&next_made), &g_repeats_zzzs);
static const uint8_t first_0x849ea0[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x20, 0x3b, 0x41, 0x50, 0x0f};
REWRITE("RepeatsZZZS::RowChosen", 0x849ea0, first_0x849ea0, (&row_chosen), &g_repeats_zzzs);
static const uint8_t first_0x4cffe0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x4c, 0x84, 0xc0, 0x57, 0xbb, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZS::WhichTrain", 0x4cffe0, first_0x4cffe0, (&which_train), &g_repeats_zzzs);
static const uint8_t first_0xac5d80[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x20, 0xb3, 0x01, 0x84, 0xc3, 0x8a, 0x46};
REWRITE("RepeatsZZZS::TimeOfIts", 0xac5d80, first_0xac5d80, (&time_of_its), &g_repeats_zzzs);
static const uint8_t first_0x4e7380[] = {0x51, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xb8, 0x00, 0x00, 0x00, 0x8b, 0x16, 0x50, 0xff};
REWRITE("RepeatsZZZS::IsTheNext", 0x4e7380, first_0x4e7380, (&is_the_next), &g_repeats_zzzs);
static const uint8_t first_0x5e63f0[] = {0x51, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x10, 0x8b, 0x46, 0x40, 0x8b, 0xe9, 0x8d, 0x4e};
REWRITE("RepeatsZZZS::StationJoined", 0x5e63f0, first_0x5e63f0, (&station_joined), &g_repeats_zzzs);
static const uint8_t first_0x5a9ec0[] = {0x6a, 0xff, 0x68, 0x4b, 0x30, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZS::TimingMade", 0x5a9ec0, first_0x5a9ec0, (&timing_made), &g_repeats_zzzs);
static const uint8_t first_0x84aa80[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x6c, 0x84, 0xc0, 0x57, 0xb3, 0x01, 0x75, 0x39};
REWRITE("RepeatsZZZS::DesignToldOf", 0x84aa80, first_0x84aa80, (&design_told_of), &g_repeats_zzzs);
static const uint8_t first_0xa873a0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x80, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x3d};
REWRITE("RepeatsZZZS::WatcherGone", 0xa873a0, first_0xa873a0, (&watcher_gone), &g_repeats_zzzs);
static const uint8_t first_0x8378f0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xa0, 0x01, 0x00, 0x00, 0x85, 0xc0, 0x57, 0x0f, 0x85};
REWRITE("RepeatsZZZS::ChosenShown", 0x8378f0, first_0x8378f0, (&chosen_shown), &g_repeats_zzzs);
static const uint8_t first_0x5b55c0[] = {0x56, 0x8b, 0xf1, 0xe8, 0x78, 0xab, 0xf7, 0xff, 0x8b, 0x46, 0x70, 0x85, 0xc0, 0x0f};
REWRITE("RepeatsZZZS::OpenedOrTested", 0x5b55c0, first_0x5b55c0, (&opened_or_tested), &g_repeats_zzzs);
static const uint8_t first_0xb7bd00[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x90, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x40};
REWRITE("RepeatsZZZS::IsGroupReady", 0xb7bd00, first_0xb7bd00, (&is_group_ready), &g_repeats_zzzs);
static const uint8_t first_0x532bb0[] = {0x53, 0x55, 0x56, 0x33, 0xdb, 0x57, 0x8b, 0xf1, 0x33, 0xed, 0x8d, 0x9b, 0x00, 0x00};
REWRITE("RepeatsZZZS::AllPlaced", 0x532bb0, first_0x532bb0, (&all_placed), &g_repeats_zzzs);
static const uint8_t first_0x5928c0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x04, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x43};
REWRITE("RepeatsZZZS::PieceRedrawn", 0x5928c0, first_0x5928c0, (&piece_redrawn), &g_repeats_zzzs);
static const uint8_t first_0x4aa5b0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xc4, 0x03, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x43};
REWRITE("RepeatsZZZS::DesignOfPlace", 0x4aa5b0, first_0x4aa5b0, (&design_of_place), &g_repeats_zzzs);
static const uint8_t first_0x573a40[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x5c, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x48};
REWRITE("RepeatsZZZS::TrainLetOn", 0x573a40, first_0x573a40, (&train_let_on), &g_repeats_zzzs);
static const uint8_t first_0x568150[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x33, 0xc0, 0x57, 0x8b, 0xf1, 0x89, 0x44, 0x24};
REWRITE("RepeatsZZZS::MarkerPassed", 0x568150, first_0x568150, (&marker_passed), &g_repeats_zzzs);
static const uint8_t first_0x6f2740[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x9c, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZS::SoundStarted", 0x6f2740, first_0x6f2740, (&sound_started), &g_repeats_zzzs);
static const uint8_t first_0x52c4c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xdb, 0xad, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZS::RiderSeen", 0x52c4c0, first_0x52c4c0, (&rider_seen), &g_repeats_zzzs);
static const uint8_t first_0x56a530[] = {0x51, 0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x5c, 0x84, 0xc0, 0xb3, 0x01, 0x57, 0x88};
REWRITE("RepeatsZZZS::LeavesStation", 0x56a530, first_0x56a530, (&leaves_station), &g_repeats_zzzs);
static const uint8_t first_0x9a6ed0[] = {0x56, 0x8b, 0xf1, 0xc6, 0x46, 0x60, 0x00, 0x8a, 0x46, 0x40, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZZZS::PagePictureTold", 0x9a6ed0, first_0x9a6ed0, (&page_picture_told), &g_repeats_zzzs);
static const uint8_t first_0x663560[] = {0x56, 0x8b, 0xf1, 0xc6, 0x46, 0x4c, 0x00, 0x8a, 0x46, 0x2c, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZZZS::DetailsPictureTold", 0x663560, first_0x663560, (&details_picture_told), &g_repeats_zzzs);
static const uint8_t first_0x84a9a0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xc8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZS::EndedByIts", 0x84a9a0, first_0x84a9a0, (&ended_by_its), &g_repeats_zzzs);
static const uint8_t first_0xb9f4e0[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x78, 0x33, 0xdb, 0x3b, 0xc3, 0x89, 0x5c};
REWRITE("RepeatsZZZS::AllLeft", 0xb9f4e0, first_0xb9f4e0, (&all_left), &g_repeats_zzzs);
static const uint8_t first_0x5d9920[] = {0x53, 0x55, 0x57, 0x8b, 0xe9, 0x33, 0xdb, 0xe8, 0xe4, 0xb5, 0xff, 0xff, 0x8b, 0xf8};
REWRITE("RepeatsZZZS::PiecesToTheLast", 0x5d9920, first_0x5d9920, (&pieces_to_the_last), &g_repeats_zzzs);
static const uint8_t first_0x5d5450[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0xe8, 0xb5, 0xfa, 0xff, 0xff, 0x8b, 0xf8, 0x85};
REWRITE("RepeatsZZZS::AreAllBuilt", 0x5d5450, first_0x5d5450, (&are_all_built), &g_repeats_zzzs);
static const uint8_t first_0x5d6650[] = {0x6a, 0xff, 0x68, 0x28, 0x57, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZS::TurnedLevel", 0x5d6650, first_0x5d6650, (&turned_level), &g_repeats_zzzs);
static const uint8_t first_0x7ca7b0[] = {0x8b, 0x81, 0x0c, 0x03, 0x00, 0x00, 0x85, 0xc0, 0x53, 0x55, 0x56, 0x57, 0x0f, 0x84};
REWRITE("RepeatsZZZS::OneSitting", 0x7ca7b0, first_0x7ca7b0, (&one_sitting), &g_repeats_zzzs);
static const uint8_t first_0xb21b90[] = {0x53, 0x56, 0x8b, 0xf1, 0xbb, 0x01, 0x00, 0x00, 0x00, 0x88, 0x9e, 0xe1, 0x00, 0x00};
REWRITE("RepeatsZZZS::PartnerMet", 0xb21b90, first_0xb21b90, (&partner_met), &g_repeats_zzzs);
static const uint8_t first_0x5c1330[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x14, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZS::MayGo", 0x5c1330, first_0x5c1330, (&may_go), &g_repeats_zzzs);
static const uint8_t first_0xb17710[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZS::AnimalFollowed", 0xb17710, first_0xb17710, (&animal_followed), &g_repeats_zzzs);
static const uint8_t first_0x99f6b0[] = {0x6a, 0xff, 0x68, 0x00, 0xfa, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZS::EffectsListed", 0x99f6b0, first_0x99f6b0, (&effects_listed), &g_repeats_zzzs);
static const uint8_t first_0x66ffa0[] = {0x6a, 0xff, 0x68, 0x23, 0x80, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZS::CoastersListed", 0x66ffa0, first_0x66ffa0, (&coasters_listed), &g_repeats_zzzs);
static const uint8_t first_0x53d720[] = {0x6a, 0xff, 0x68, 0x38, 0xbe, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZS::HasAFile", 0x53d720, first_0x53d720, (&has_a_file), &g_repeats_zzzs);
static const uint8_t first_0x4b4480[] = {0x53, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0xb7, 0x00, 0x02, 0x00, 0x00, 0x8b, 0xce, 0xe8};
REWRITE("RepeatsZZZS::ShapeChanged", 0x4b4480, first_0x4b4480, (&shape_changed), &g_repeats_zzzs);
static const uint8_t first_0x849ab0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x94, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0xbb};
REWRITE("RepeatsZZZS::DesignColoured", 0x849ab0, first_0x849ab0, (&design_coloured), &g_repeats_zzzs);
static const uint8_t first_0x5c3ca0[] = {0xd9, 0x44, 0x24, 0x04, 0x56, 0xd8, 0x1d, 0xe0, 0x64, 0xf2, 0x00, 0x8b, 0xf1, 0xdf};
REWRITE("RepeatsZZZS::PieceMovedOn", 0x5c3ca0, first_0x5c3ca0, (&piece_moved_on), &g_repeats_zzzs);
static const uint8_t first_0x562b70[] = {0x56, 0x8b, 0xf1, 0x83, 0x7e, 0x60, 0x02, 0x0f, 0x85, 0xb9, 0x00, 0x00, 0x00, 0x8a};
REWRITE("RepeatsZZZS::DoorsAwaited", 0x562b70, first_0x562b70, (&doors_awaited), &g_repeats_zzzs);
static const uint8_t first_0x98dda0[] = {0x53, 0x56, 0x8b, 0xf1, 0x33, 0xdb, 0x89, 0x9e, 0x10, 0x01, 0x00, 0x00, 0x38, 0x9e};
REWRITE("RepeatsZZZS::LongestFound", 0x98dda0, first_0x98dda0, (&longest_found), &g_repeats_zzzs);
static const uint8_t first_0x9bd0a0[] = {0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x38, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46};
REWRITE("RepeatsZZZS::ListFilled", 0x9bd0a0, first_0x9bd0a0, (&list_filled), &g_repeats_zzzs);
static const uint8_t first_0xb30a40[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xb0, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZS::DuelWentOn", 0xb30a40, first_0xb30a40, (&duel_went_on), &g_repeats_zzzs);
static const uint8_t first_0xb45c30[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb6, 0x48, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZS::SignShown", 0xb45c30, first_0xb45c30, (&sign_shown), &g_repeats_zzzs);
static const uint8_t first_0x737ce0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x03, 0xd4, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZS::ModelShown", 0x737ce0, first_0x737ce0, (&model_shown), &g_repeats_zzzs);
static const uint8_t first_0xa97640[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x78, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x64};
REWRITE("RepeatsZZZS::AddedToFirework", 0xa97640, first_0xa97640, (&added_to_firework), &g_repeats_zzzs);
static const uint8_t first_0x5591e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x8b, 0xd9, 0x8a, 0x43};
REWRITE("RepeatsZZZS::StandsBehind", 0x5591e0, first_0x5591e0, (&stands_behind), &g_repeats_zzzs);
