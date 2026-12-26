// Sixty more functions that ask what a thing refers to: windows, cameras and panels begun and ended, paths and the ground under them, sounds, ways for
// animals, rows of dialogs and the words in them, files found by name.
#include "in_place_call.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzzb;

enum : uint32_t { CARRIES = 0x130694c, FENCE = 0x13d05fc, COLOUR = 0x13ce47c, FIREWORK = 0x13ce600, PHOTO = 0x13ce570, GUEST = 0x12f4c64, LISTENERS = 0x10ec9e4, CAR_DESIGN = 0x12f5338 };

Reference &one_of(void *self, uint32_t offset, int32_t i) { return in<Reference *>(self, offset)[i]; }
void *several(uint32_t bytes) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(bytes); }
void *room_with_nothing(uint32_t size, uint32_t maker) {   // a thing made with nothing to start from
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, 0u, 0u, 0u) : nullptr;
}
struct Money : Text { explicit Money(int32_t sum) { ((void(__fastcall *)(Block *, int32_t, uint32_t))0x6be770)(&block, sum, 0); } };
Block wide_or_none(const char *text) { return text ? wide_text(text) : no_wide_text(); }
Block bytes_or_none(const char *text) { return text ? made_by(0xbcfb10, text) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1); }
Block *part_of_bytes(const Block &text, Block *to, int32_t from, int32_t count) { return tell<Block *>(0xbd0e90, (void *)&text, to, from, count); }
void nothing_at(void *self, uint32_t first, uint32_t last) {
    for (uint32_t i = first; i <= last; i += 4) in(self, i) = 0;
}
void refers_to(uint8_t *reference, void *thing) {   // (to something else from here on)
    forget(reference);
    refer(reference, of<uint8_t *>(0x805700, thing));
}
void refers_to_none(uint8_t *reference) {
    forget(reference);
    refer(reference, singleton<uint8_t *>(0x805750));
}
void *object_of(void *reference) { return in<void *>(in<void *>(reference, 4), 0xc); }
int32_t any_number() { return singleton<int32_t>(0x4751e0); }
struct Lent {   // a reference that a function gives back
    uint32_t words[7];
    ~Lent() { of(0x40f730, this); }
};
struct Asset {   // one of the game's own things found by name
    uint32_t words[16];
    Asset() {}
    Asset(const Asset &) = delete;
    ~Asset() { of(0xbd1880, words); }
};
struct Bits { uint32_t x, y, z; };   // (a place, whatever its numbers are)
void put_at(void *to, const void *from) { *(Bits *)to = *(const Bits *)from; }
struct Way { float x, y, z, w; };
constexpr float NO_W = 3.402823466e+38f;
constexpr Way UP = {0, 1, 0, NO_W};
struct alignas(16) Round {   // which way something is turned, and how often it has been since it was made square
    enum : int32_t { MANY = 100 };
    Way ways[3];
    int32_t turns = 0;
    Round() { for (Way &way : ways) way.w = NO_W; }
    explicit Round(const void *rows) : Round() { for (uint32_t i = 0; i < 3; i++) put_at(&ways[i], (const uint8_t *)rows + i * sizeof(Way)); }
    void squared() { tell(0xbedac0, this, &ways[2], &ways[1]); }
    void turned(uint32_t by, uint32_t angle) {   // (the angle as its bits, as the game hands it on)
        tell(by, this, angle);
        if (++turns <= MANY) return;
        squared();
        turns = 0;
    }
    void to(void *rows) const { for (uint32_t i = 0; i < 3; i++) put_at((uint8_t *)rows + i * sizeof(Way), &ways[i]); }
};
enum : uint32_t { ABOUT_UP = 0xbeddc0, ABOUT_SIDE = 0xbede50 };
uint16_t *end_of(Block &text, uint32_t more) {   // (with room for so many after it)
    room_for(text, text->length + more + 1);
    return text->wide + text->length;
}
void joined_on(Block &text, const Block &its) {
    const uint32_t length = its->length;
    uint16_t *const end = end_of(text, length);
    uint32_t i = 0;
    for (; i < length && its->wide[i]; i++) end[i] = its->wide[i];
    end[i] = 0;
    text->length += length;
}
void *shader(const char *name) {
    enum : uint32_t { SHADERS = 0x13d0e04 };
    const Text its(made_by(0xbcfb10, name));
    return tell<void *>(0xbdf160, at<void *>(SHADERS), &its);
}
const Block *slashed_path(const Text &name, const void *folder, Text &with_slash, Text &whole) {
    return tell<const Block *>(0x403bb0, tell<void *>(0x403be0, (void *)folder, &with_slash, "\\"), &whole, &name);
}
template <class T> const T *points(const void *of, uint32_t offset) { return in<const T *>((void *)of, offset); }
void *paths() { return singleton(0x40a010); }
void *part_or_none(void *object, uint32_t id) { return object ? part_in(object, id) : nullptr; }
void *the_park_itself() { return at(0x1306194) ? at<void *>(0x1306194) : singleton(0x708520); }

void put_in(Block &in, const Text &place, const Block &what) { ((void(__fastcall *)(Block *, const Text *, const Block *))0xcd23a0)(&in, &place, &what); }
void array_ended(void *self, uint32_t offset, uint32_t size, uint32_t ended_by) {   // one made with new[], its count before it
    void *&all = in<void *>(self, offset);
    if (!all) return;
    uint32_t *const head = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *head, ended_by);
    memory_free_aligned(head);
    all = nullptr;
}
bool is_in_a_list(const Node *n) { return n->prev && n->next && n->next->prev == n && n->prev->next == n; }
struct Unnamed : Text { Unnamed() { tell(0xbd05b0, this, 0u); } };
void list_begun(uint8_t *list) {   // with nothing in it, its own beginning and end
    uint8_t *const last = list + 0xc;
    in(list, 8) = in(last, 8) = 0;
    in<void *>(list, 0) = last;
    in(list, 4) = 0;
    in<void *>(list, 0x10) = list;
    in(last, 0) = 0;
}
void files_held() { singleton(0xbdadc0); }
void files_let_go() { singleton(0xbd9fa0); }
struct Source {   // what a table of names is read from
    uint32_t words[14];
    Source() {}
    Source(const Source &) = delete;
    ~Source() { of(0xbd99e0, words); }
};
void read_into(void *table, uint32_t which, const void *from) { tell(0xbd9d20, tell<void *>(0xbdbe60, table, which), from); }
void read_from_file(void *table, uint32_t opener, const void *path) {
    Source file;
    const auto as_now = [](uint8_t *area, void *now) -> void { tell(0xbd9c10, area, now); };
    const uint32_t made = call_in_place_fast(opener, (uint32_t)(uintptr_t)file.words, (uint32_t)(uintptr_t)path, 0x34, as_now, table);
    read_into(table, 0, (void *)made);
}
void read_from(void *table, uint32_t which, uint32_t global) {
    Source its;
    tell(0xbd9ba0, its.words, global);
    read_into(table, which, its.words);
}

// ---- 0xa326a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall courses_cost(uint8_t *self) {   // of those chosen, each by how much is had of it
    g_repeats_zzzzb++;
    enum : uint32_t { CHOSEN = 0x60, SIZE = 0x54, SOLD = 0x58, NOT_COUNTED = 5 };
    enum : uint32_t { SELLER = 0x12f5494 };
    static const float BY[] = {0, 0.5f, 1, 1.2f, 1.5f};
    const auto menu = [self] { return in<uint8_t *>(self, 0x9c); };
    if (!menu()) return 0;
    int32_t total = in<int32_t>(menu(), 0x40);
    for (int32_t i = 0; i < in<int32_t>(menu(), 0x5c); i++) {
        void *const course = tell<void *>(0x591e60, other<SELLER>(self, 0x80), points<uint32_t>(menu(), 0x60)[i]);
        if (!(in(self, CHOSEN) & 1u << (i & 31))) continue;
        const uint32_t size = in(course, SIZE);
        if (size == NOT_COUNTED) continue;
        total += (int32_t)whole((Exact)in<int32_t>(in<void *>(course, SOLD), 0xc) * (size < NOT_COUNTED ? BY[size] : 0.0f));
    }
    return total;
}

// ---- 0x5ae460 ------------------------------------------------------------------------------------------------------------------------------------------------------------
float __fastcall seat_height(uint8_t *self) {   // halfway between two marks of the car's shape, worked out once
    g_repeats_zzzzb++;
    float &height = in<float>(self, 0x868);
    if (height < 0) {
        Asset shape;
        {
            const Text name(wide_or_none(in<const char *>(in<void *>(self, 0x6f4), 0x24)));
            tell(0x5ab230, self, shape.words, &name);
        }
        float middle = 0;
        if (tell<uint8_t>(0xbd1420, shape.words, 0u)) {
            void *const its = in<void *>(shape.words, 8);
            middle = (float)(((Exact)in<float>(in<void *>(its, 0xb0), 0xc) + in<float>(in<void *>(its, 0xb4), 0xc)) * 0.5f);
        }
        height = middle;
    }
    return height;
}

// ---- 0x6417f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pages_put_back(uint8_t *self, int32_t many) {   // each on its own thing again, and where it starts
    g_repeats_zzzzb++;
    enum : uint32_t { REFERENCES = 0x128, THINGS = 0x28, MOVES = 0x64, TO = 0x10 };
    const auto reference = [self](int32_t i) { return self + REFERENCES + i * 0x14; };
    for (int32_t i = 0; i < many; i++) refers_to(reference(i), part_or_none(in<void *>(self, THINGS + i * 4), ATTRACTION));
    for (int32_t i = 0; i < many; i++) {
        Bits none = {};
        ask(part_of(reference(i) + 4, ATTRACTION) + MOVES, TO, &none);
    }
}

// ---- 0x7d3fb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sparkles_change(uint8_t *self, uint8_t is_on) {
    g_repeats_zzzzb++;
    enum : uint32_t { MAY = 0xf4, EFFECTS = 0x13417d0, SIZES = 0xfc4dd8 };
    static const float BY_AGE[] = {0.5f, 0.75f, 1};
    if (!ask<uint8_t>(self, MAY)) is_on = 0;
    if (is_on == (self[0xc7] != 0)) return;
    tell(0x7cc770, self, is_on);
    void *effect;
    {
        const Text name(wide_text("ParticleEffects\\MagicSparkles.frw"));
        effect = tell<void *>(0x9c5d50, singleton(0x9c5560), &name);
    }
    tell(0x9d4e50, effect, 0u, 0u);
    const float usual = at<float>(SIZES + in(self, 0xb8) * 4);
    const float size = (float)((Exact)usual * BY_AGE[self[0x120] < 2 ? self[0x120] : 2]);
    void *const room = memory(0x40);
    void *const made = room ? tell<void *>(0x9d5de0, room, self, size, 1u, effect, 10.0f) : nullptr;
    tell(0x9d5cb0, at<void *>(EFFECTS), made);
}

// ---- 0xab4430 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_piece_set(uint8_t *self, uint8_t *pool, void *path, uint32_t x, uint32_t y, uint32_t height, int32_t kind, uint8_t is_new, uint8_t is_shown, uint32_t turned) {
    g_repeats_zzzzb++;
    enum : uint32_t { NEW = 1, SHOWN = 2 };
    kept_anew(self + 0x160, 0xf91d50, pool, 0xa9a440);
    kept_anew(self + 0x17c, 0xf911c4, path, 0xa85410);
    in(self, 0x130) = turned;
    in(self, 0x128) = x;
    in(self, 0x12c) = y;
    in<int32_t>(self, 0x120) = kind;
    in(self, 0x138) = height;
    in(self, 0x134) = in(pool, 0x48);
    if (is_new) in(self, 0x140) |= NEW;
    if (is_shown) in(self, 0x140) |= SHOWN;
    if (kind >= 5 && kind <= 9) in(self, 0x138) = 0;
    made_known(self);
    self[0x20c] = self[0x20d] = 1;
}

// ---- 0xaf39b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall fireworks_at_random(uint8_t *self, int32_t from, int32_t to, int32_t many) {   // so many of those between two
    g_repeats_zzzzb++;
    const int32_t count = in<int32_t>(self, 0x58);
    const auto between = [](int32_t which, int32_t least, int32_t most) {
        if (which > most) which = most;
        return which < least ? least : which;
    };
    const int32_t first = between(from, 0, count - 1), last = between(to, first, count - 1);
    if (!count) return;
    for (; many > 0; many--) tell(0xaf3640, self, 0u, one_of(self, 0x54, ((int32_t(__cdecl *)())0xddedd7)() % (last - first + 1) + first).its<FIREWORK>());
}

// ---- 0x90b640 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *shapes() {   // (it keeps itself there)
    enum : uint32_t { SHAPES = 0x133a270 };
    if (!at(SHAPES)) {
        room_with_nothing(0x178, 0x947720);
        made_known(at<void *>(SHAPES));
    }
    return at<void *>(SHAPES);
}
uint8_t *__fastcall puddle_begun(uint8_t *self) {
    g_repeats_zzzzb++;
    in<float>(self, 0) = 0.5f;
    nothing_at(self, 4, 0xc);
    of(0xbd1550, self + 0x10);
    in(self, 0x10) = 0xf26520;
    in<void *>(self, 0x2c) = shader("Puddle");
    const Text name(wide_text("Puddle"));
    Asset shape;
    tell(0xbd14e0, self + 0x10, tell<const void *>(0x946730, shapes(), shape.words, &name));
    return self;
}

// ---- 0x405510 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_language(const char *name) {
    Text now;
    const Text *const its = of<const Text *>(0x453630, &now);
    const Text asked(wide_text(name));
    return !tell(0xbce970, (void *)its, &asked);
}
void __fastcall film_begun(uint8_t *self) {   // the first one, or a picture in its place
    g_repeats_zzzzb++;
    enum : uint32_t { FAILED = 4, FILM = 2, PICTURE = 3, OTHER_PICTURE = 4 };
    const auto film = [self]() -> void *& { return in<void *>(self, 0x114); };
    Text path;
    {
        const Text name(wide_text("RCT3Startup"));
        of(0x404ba0, &path, &name);
    }
    void *const room = memory(0x34);
    film() = room ? tell<void *>(0x46b750, room, letters_of(path.block), 0u) : nullptr;
    if ((in(film(), 0x18) & FAILED) || !in(film(), 0x10) || !in(film(), 0x14)) {
        ask(film(), 0, 1u);
        film() = nullptr;
        of(0x403780, self);
    }
    if (film()) {
        in(self, 0xc) = FILM;
        in<float>(self, 0x18) = 1;
        in(self, 0x14) = 0;
        return;
    }
    const bool is_other = is_language("SChinese");
    in(self, 0x18) = 0;
    in(self, 0x14) = 1;
    in(self, 0xc) = is_other ? PICTURE : OTHER_PICTURE;
}

// ---- 0x4c6930 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall page_is_about(uint8_t *self, void *ride, void *track) {
    g_repeats_zzzzb++;
    kept_anew(self + 0x40, 0xf2cd3c, ride, 0x4b52d0);
    kept_anew(self + 0x5c, 0xf32724, track, 0x4c5240);
}

// ---- 0x778c90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall group_looks_for_seat(uint8_t *self) {   // near the first of them
    g_repeats_zzzzb++;
    enum : uint32_t { GOES = 0xf, LOOKS = 3 };
    const uint8_t *const first = in(self, 0x48) ? part_of(self + 0x50, MEMBER) : nullptr;
    Bits where;
    put_at(&where, first + 0x80);
    void *const found = ((void *(__fastcall *)(const Bits *, uint8_t, float, float, uint32_t))0x8195d0)(&where, 0, 32, 0.01f, 0);
    if (!found) return 0;
    in(self, 0x7c) = GOES;
    in(self, 0x80) = LOOKS;
    forget(self + 0x84);
    uint8_t *const its = in<uint8_t *>(self, 0x50);
    in(its, 8)++;
    refer(self + 0x84, its);
    refers_to(self + 0x98, found);
    in(self, 0xac) = ~0u;
    return 1;
}

// ---- 0x473c30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall rider_said(uint8_t *self, Block *to) {   // "someone on something"
    g_repeats_zzzzb++;
    enum : uint32_t { GUEST_NAMED = 0x48 };
    const auto is_nothing = [](const Text &text) { return ((uint8_t(__stdcall *)(Block))0x401310)(text.shared()) != 0; };
    const auto guest_named = [self](Text &name) { return ask<const Block *>(in<uint8_t *>(self, 0x1d0) + GUEST_NAMED, 0, &name); };
    const auto ride_named = [self] { return of<const Block *>(0x4c0850, in<void *>(self, 0x1d4)); };
    const auto put_right = [&is_nothing](Text &text, const char *instead) {
        if (!is_nothing(text)) return;
        let_go(text.block);
        text.block = wide_text(instead);
    };
    Text guest;
    guest_named(guest);
    Text ride(*ride_named());
    ride.block->holders++;
    put_right(guest, "Custom guest");   // (neither of these is used for anything)
    put_right(ride, "coaster");
    Text name, says;
    joined(*guest_named(name), &says.block, " on ");
    return joined(says.block, to, *ride_named());
}

// ---- 0x992060 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall attraction_window_ended(uint8_t *self) {
    g_repeats_zzzzb++;
    static const uint32_t TABLES[][2] = {{0, 0xf80170}, {4, 0xf8016c}, {0x40, 0xf80164}, {0x5c, 0xf80194}, {0x6c, 0xf8018c}};
    tables_set(self, TABLES);
    while (in(self, 0x108)) tell(0x991430, self, in(self, 0x108) - 1);
    deleted(other<MESH>(self, 0xb4));
    for (const uint32_t sound : (const uint32_t[]){0x114, 0x118}) {
        const uint32_t its = in(self, sound);
        tell(0x53dcc0, singleton(0x5435a0), its);
    }
    if (Node *const heard = (Node *)(self + 0x74); is_in_a_list(heard)) unlink(heard);
    if (void *const kept = in<void *>(self, 0x140)) {
        of(0x40f730, kept);
        memory_free(kept);
    }
    let_go(in<Block>(self, 0x144));
    array_ended(self, 0x104, 0x58, 0x98b440);
    let_go(in<Block>(self, 0xf0));
    let_go(in<Block>(self, 0xec));
    for (const uint32_t kept : (const uint32_t[]){0xd0, 0xb4, 0x98}) reference_gone(self, kept);
    of(0xcd2b50, self + 0x6c);
    of(0x440f10, self + 0x5c);
    of(0x476100, self + 0x40);
    of(0x800940, self);
}

// ---- 0xaa4580 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pool_tool_ended(uint8_t *self) {
    g_repeats_zzzzb++;
    enum : uint32_t { THE_ONLY = 0x13cdffc };
    static const uint32_t TABLES[][2] = {{0, 0xf92360}, {4, 0xf92348}, {0x11c, 0xf92334}, {0x124, 0xf9232c}, {0x12c, 0xf92324}};
    tables_set(self, TABLES);
    tell(0xaa3970, self, self + 0x140);
    deleted(in<void *>(self, 0x228));
    at(THE_ONLY) = 0;
    reference_gone(self, 0x1b0);
    reference_gone(self, 0x144);
    of(0x440f50, self + 0x12c);
    of(0xcd2b50, self + 0x124);
    of(0x6835a0, self + 0x11c);
    of(0x5f7b70, self);
}

// ---- 0x9dede0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sides_saved(void *self, Block given) {   // the six pictures around a place, each in a file of its own
    g_repeats_zzzzb++;
    enum : uint32_t { SIDES = 6, PICTURE_OF_SIDE = 0x48, TEXT_ENDED = 0x4012e0 };
    static const char *const NAMES[SIDES] = {"PX", "NX", "PY", "NY", "PZ", "NZ"};
    const Text path(given);
    Block names[SIDES];
    for (uint32_t i = 0; i < SIDES; i++) names[i] = wide_text(NAMES[i]);
    for (uint32_t i = 0; i < SIDES; i++) {
        Text file;
        {
            Text name;
            joined(*joined(path.block, &name.block, names[i]), &file.block, ".bmp");
        }
        void *picture = nullptr;
        void *const cube = of<void *>(0xbfb610, self);
        ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t, void **))in(*(void **)cube, PICTURE_OF_SIDE))(cube, i, 0, &picture);
        ((uint32_t(__stdcall *)(const char *, uint32_t, void *, uint32_t, uint32_t))0xcf1dfc)(letters_of(file.block), 0, picture, 0, 0);
    }
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(names, sizeof names[0], SIDES, TEXT_ENDED);
}

// ---- 0x9bfd70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall flare_added(uint8_t *self, void *light) {
    g_repeats_zzzzb++;
    enum : uint32_t { SHOWS = 0x1341524 };
    void *const flare = room_with_nothing(0x1c0, 0x9ca7c0);
    {
        const Text name(wide_text("Flare_00"));
        tell(0x9c8c80, flare, &name);
    }
    made_known(flare);
    tell(0x9c6b40, flare, 0u);
    void *const holder = room_with_nothing(0xc8, 0x9ccb20);
    tell(0x9cd320, holder, flare);
    made_known(holder);
    void *const room = memory(0x54);
    void *const both = room ? tell<void *>(0x9be5e0, room, light, self) : nullptr;
    tell(0x9be910, both, holder);
    tell(0x9be750, both, flare);
    tell(0x9bc1b0, self + 0x4c, in(self, 0x50) + 1);
    in<void **>(self, 0x4c)[in(self, 0x50) - 1] = both;
    tell(0x9ca180, other<SHOWS>(self, 0x20), holder);
    return both;
}

// ---- 0xb73980 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { QUARTER = 0x3fa0d97c, NEAREST = 0x3d4ccccd };
struct Kind { uint32_t what, at; };
void both_made_known(uint8_t *maker, uint32_t global, const Kind (&kinds)[2]) {   // (as made_known, of two kinds)
    const bool own = !maker;
    if (own) maker = at<uint8_t *>(global);
    if (!maker[4])
        for (const Kind &one : kinds) {
            uint32_t kind[5];
            tell(0xbecc10, maker, tell(0xbeca40, kind, one.what, one.at));
            tell(0xbec5e0, kind);
        }
    if (own) at<uint8_t *>(global)[4] = 1;
}
void view_begun(uint8_t *view) {
    view[0x1a6] = 0;
    in<uint16_t>(view, 0x1a4) |= 3;
    in(view, 0x190) = QUARTER;
    in(view, 0x188) = NEAREST;
}
void refers_to_nothing_made(uint8_t *kept, uint32_t table) {   // (to a thing that is not there)
    in_place::reference_to((uint32_t *)kept, nullptr);
    in(kept, 0) = table;
    in(kept, 0x14) = 0;
    kept[0x18] = 1;
}
uint8_t *__thiscall ride_camera_begun(uint8_t *self, uint8_t *maker) {
    g_repeats_zzzzb++;
    enum : uint32_t { VIEW = 0xe0, KEEPS = 0xf29584 };
    static const uint32_t TABLES[][2] = {{0, 0xf9b60c}, {4, 0xf9b604}, {0x10, 0xf9b5f8}, {0x18, 0xf9b578}, {0x20, 0xf9b570}, {0x4c, 0xf9b56c}};
    tell(0xcd2b30, self + 4, at(LISTENERS));
    of(0x8fb150, self + 0x10);
    of(0x4b4740, self + 0x18);
    tables_set(self, TABLES);
    nothing_at(self, 0x54, 0x64);
    void *const box = memory(0x98);
    in<void *>(self, 0x6c) = box ? tell<void *>(0x6a5e20, box, 0u, 1u, 1u) : nullptr;
    nothing_at(self, 0x70, 0x74);
    refers_to_nothing_made(self + 0x78, KEEPS);
    refers_to_nothing_made(self + 0x94, KEEPS);
    nothing_at(self, 0xb0, 0xb4);
    refers_to_nothing_made(self + 0xb8, KEEPS);
    of(0xcd7bb0, self + VIEW);
    in(self, 0x290) = 0;
    self[0x294] = 0;
    nothing_at(self, 0x2a0, 0x2a8);
    in(self, 0x2b0) = 1;
    nothing_at(self, 0x2b4, 0x2b8);
    both_made_known(maker, 0x13ceeec, {{0x1400128, 4}, {0x1339fc4, 0x10}});
    void *const way = memory(0x24);
    in<void *>(self, 0x50) = way ? of<void *>(0xb75ea0, way) : nullptr;
    void *const panel = memory(0x1a0);
    in<void *>(self, 0x68) = panel ? tell<void *>(0xb522e0, panel, 0u, 0u) : nullptr;
    view_begun(self + VIEW);
    return self;
}

// ---- 0x4f7030 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall track_is_clicked(uint8_t *self, void *what, uint32_t how) {
    g_repeats_zzzzb++;
    enum : uint32_t { CHOOSES = 3, LOOKS = 4, WORDS = 10 };
    if (in(self, 0x4ec)) {
        tell(0x4f6200, self - 0x128, 1u);
        return 0;
    }
    const uint32_t doing = in(self, 0x1c);
    if (doing == CHOOSES) {
        void *const page = in<void *>(self, 0x534);
        if (!page || other<ATTRACTION>(in<void *>(page, 0x34), 0x54) != what || in(self, 0x4b4)) return 0;
        for (uint32_t i = 0; i < WORDS; i++) in(self, 0x500 + i * 4) = in(self, 0x4bc + i * 4);
        in(self, 0x528) = 0;
        in(self, 0x52c) = in(self, 0x4b8);
        tell(0x4bbae0, in<void *>(self, 0x20), (uint32_t)CHOOSES);
        return 1;
    }
    if (doing == LOOKS && in(self, 0x4e4))
        if (void *const found = tell<void *>(0x5d0dc0, in<void *>(self, 0x4e4), what)) ask(self + 0xc, 0, found, how);
    return 0;
}

// ---- 0x6276e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mouse_is_over(uint8_t *self, void *event) {   // another thing's name and view shown from here on
    g_repeats_zzzzb++;
    enum : uint32_t { WHERE = 0x66d0, OVER = 0x66c8, SINCE = 0x66e0, VIEW = 0x66e4, SAYS = 0x66e8, NAMED = 4, SHOWS = 8 };
    const auto views = [self] { return in<void *>(self, 0xdc); };
    Bits where;
    void *const thing = of<void *>(0x474a40, &where, event);
    if (thing) put_at(self + WHERE, &where);
    void *&over = in<void *>(self, OVER);
    if (thing == over) return;
    if (over) {
        in<float>(self, SINCE) = -1;
        let_go(in<Block>(self, SAYS));
        in<Block>(self, SAYS) = wide_text("");
        if (in(self, VIEW)) {
            tell(0x6b01e0, views(), in(self, VIEW), 0u);
            in(self, VIEW) = 0;
        }
    }
    over = thing;
    if (!thing) return;
    in(self, SINCE) = 0;
    {
        Text name;
        text_shared(in<Block>(self, SAYS), *ask<const Block *>(thing, NAMED, &name));
    }
    void *const shown = ask<void *>(over, SHOWS);
    if (!shown) return;
    void *const by = views();
    in(self, VIEW) = in(by, 0xcc);
    tell(0x6b01e0, by, shown, 0u);
}

// ---- 0x74fde0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool same_text(const void *one, const void *other) { return !tell(0xbce970, (void *)one, other); }
void __thiscall path_kind_chosen(uint8_t *self, Block given) {   // by its name, and a copy kept of each piece it has
    g_repeats_zzzzb++;
    enum : uint32_t { KINDS = 0x1342788 };
    uint8_t *&kind = in<uint8_t *>(self, 0xee4);
    const Text name(given);
    if (kind && same_text(&name, kind + 0xb4)) return;
    of(0x74e290, self);
    if (same_text(&name, &(const Text &)Text(wide_text("")))) {
        kind = nullptr;
        return;
    }
    kind = tell<uint8_t *>(0xa2c580, at<void *>(KINDS), &name);
    void *const list = in<void *>(in<void *>(kind, 0xbc), 0x18);
    if (!list) return;
    void **const &pieces = in<void **>(self, 0xee8);
    tell(0x750040, self + 0xee8, in(list, 0x24));
    for (int32_t i = 0; i < in<int32_t>(list, 0x24); i++) {
        const uint32_t its = points<uint32_t>(list, 0x28)[i];
        void *const room = memory(8);
        void *const piece = room ? tell<void *>(0x74ffd0, room, its) : nullptr;
        pieces[i] = piece;
    }
}

// ---- 0x983230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall category_added(uint8_t *self, void *event) {   // once by its name
    g_repeats_zzzzb++;
    enum : uint32_t { ALL = 0x38, ROOM = 0x3c, MANY = 0x40, BY_NAME = 0x44, MORE = 0x80, WORST = 3 };
    const auto what = [event] { return in<uint8_t *>(event, 8); };
    uint32_t key = in(what(), 4);
    int32_t which;
    uint8_t is_exact;
    if (((uint8_t(__fastcall *)(uint32_t *, uint32_t, uint32_t, int32_t *, uint8_t *))0x982c70)(&key, in(self, BY_NAME), in(self, 0x58), &which, &is_exact) && in(self, 0x4c) + which * 4) {
        char says[0x400];
        print(says, "Duplicate ResearchCategory name '%s'", in(what(), 4));
        const Text message(wide_text(says));
        ((void(__fastcall *)(void *, const Text *, uint32_t))0xc211c0)(what(), &message, WORST);
        return;
    }
    if (in(self, MANY) == in(self, ROOM)) tell(0x982b00, self + ALL, in(self, MANY) + MORE);
    void *const made = memory(0x1c);
    if (made) {
        tell(0xbd1800, made, event);
        in(made, 0) = 0xf7f764;
    }
    in<void **>(self, ALL)[in(self, MANY)] = made;
    uint8_t *its = what();
    key = in(its, 4);
    tell(0x982fe0, self + BY_NAME, &key, &its);
    in(self, MANY)++;
}

// ---- 0x597fb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct TextRow { uint32_t made, gap, colour, other, ended_by; };   // a colon and two colours, kept from the first time on
enum : uint32_t { WORDS_TABLE = 0x12f4c04, PALE = 0xffe5e5ff, SOLID_BLACK = 0xff000000 };
void row_colours(const TextRow &row) {
    uint32_t &made = at(row.made);
    if (!(made & 1)) {
        made |= 1;
        at<Block>(row.gap) = wide_text(":");
        ((void(__cdecl *)(uint32_t))0xddc870)(row.ended_by);
    }
    if (!(made & 2)) {
        made |= 2;
        at(row.colour) = SOLID_BLACK;
    }
    if (!(made & 4)) {
        made |= 4;
        at(row.other) = PALE;
    }
}
struct Named {   // one of the game's own texts, from a table of them
    uint32_t words[16];
    const uint16_t *letters;
    Named(const char *name, uint32_t table) { letters = points<uint16_t>(tell<const void *>(0x4040f0, words, name, table, 1u), 8); }
    Named(const Text &name, uint32_t table) { letters = points<uint16_t>(tell<const void *>(0x410c90, words, &name, table, 1u), 8); }
    Named(const Named &) = delete;
    ~Named() { of(0xbd1880, words); }
    Block its() const { return wide_or_none(letters); }
};
Block looked_up_in(const char *name, uint32_t table) { return Named(name, table).its(); }
void *__stdcall sold_row(const Block *what, uint32_t from, uint32_t how) {   // "sold: so much of what"
    g_repeats_zzzzb++;
    static const TextRow ROW = {0x12f54a8, 0x12f54a4, 0x12f54a0, 0x12f549c, 0xf161c0};
    row_colours(ROW);
    Text says(looked_up_in("AttractionCustomersDialogLabel_Sold", WORDS_TABLE));
    put_in(says.block, Text(wide_text("%NAME%")), *what);
    void *const room = memory(0xe4);
    if (!room) return nullptr;
    void *const its = memory(0x15c);
    void *const value = its ? tell<void *>(0x597c80, its, 0u, 0u, from, how) : nullptr;
    return tell<void *>(0x615b60, room, &says, value, ROW.gap, 15.0f, ROW.colour, ROW.other, 0u, 0u, 0u);
}

// ---- 0x4b22a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_shown_open(uint8_t *self, uint8_t is_open) {   // (told of once when its shape has too many ways to move)
    g_repeats_zzzzb++;
    enum : uint32_t { TOLD = 0x12f4b6c, SPARED = 1u << 10 | 1u << 11 | 1u << 14 };
    enum : int32_t { MOST = 4 };
    tell(0x52f710, self, is_open);
    if (!is_open) of(0x4b0bd0, self - 0x40);
    void *const ride = in<void *>(self, 0x368);
    void *const shape = in<void *>(ride, of<uint8_t>(0xbb5120, ride) ? 0 : 0x18);
    void *const first = in<void *>(in<void *>(shape, 0x54), 0);
    if (in<int32_t>(in<void *>(in<void *>(first, 0x18), 0), 0x3c) <= MOST) return;
    if ((in(self, 0xa4) & SPARED) || of(0x4a15f0, in<void *>(self, 0x368)) || at<uint8_t>(TOLD)) return;
    char says[0x400];
    print(says, "%s", letters_of(*of<Block *>(0x4c0850, self - 0x40)));
    {
        const Text message(wide_text(says)), about(wide_text("Expected 4 anims or less (sid and svd setup correctly?)"));
        ((void(__fastcall *)(const Text *, const Text *))0x468450)(&about, &message);
    }
    at<uint8_t>(TOLD) = 1;
}

// ---- 0x48d090 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall cost_said(uint8_t *self, Block *to, int32_t sum) {   // in the place marked for it, or by itself
    g_repeats_zzzzb++;
    char digits[32];
    print(digits, "%d", sum);
    Block &form = in<Block>(self, 4);
    if (tell<int32_t>(0xbd0960, &form, "#", 0u) != -1) {
        const Text number(wide_text(digits)), mark(wide_text("#"));
        ((void(__fastcall *)(Block *, const Block *, const Text *, const Text *))0xcd25c0)(to, &form, &mark, &number);
        return to;
    }
    const Money its(sum);
    joined(its.block, to, digits);
    return to;
}

// ---- 0x991e40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall colours_ended(uint8_t *self) {
    g_repeats_zzzzb++;
    in(self, 0) = 0xf80090;
    in(self, 4) = 0xf8008c;
    for (int32_t i = 0; i < in<int32_t>(self, 0x4c); i++) deleted(other<COLOUR>(in<uint8_t *>(self, 0x40) + i * 0x20, 4));
    tell(0x991f50, self + 0x40, 0u);
    array_ended(self, 0x40, 0x20, 0x438c00);
    of(0x800940, self);
}

// ---- 0xb3cd60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall visitors_pay(uint8_t *self) {   // those around an animal's house, the ones that paid less than it is now may go
    g_repeats_zzzzb++;
    enum : uint32_t { FIRST = 0x110, PRICE = 0x12c, GONE = 0xf4, FOR = 0x17 };
    struct Visit { uint32_t unknown; int32_t paid; };
    const auto after = [](const Node *node) { return node->next->next ? node->next : nullptr; };
    Node *node = in<Node *>(self, FIRST);
    if (!node->next) return;
    while (node) {
        const int32_t price = in<int32_t>(self, PRICE);
        Node *const next = after(node);
        const float may_go = (float)((Exact)price * 0.001f);
        const auto its = [node] { return (uint8_t *)node->value; };
        if (its()) {
            if (price > ((const Visit *)its())->paid && singleton<float>(0x475180) < may_go) {
                unlink(node);
                if (void *const visit = its()) {
                    of(0xb367b0, visit);
                    memory_free(visit);
                }
                memory_free(node);
                if (void *const shown = in<void *>(self, 0x128)) ask(shown, GONE, self + FIRST);
            } else {
                if (other<MEMBER>(its(), 8)) tell(0x759690, other<MEMBER>(its(), 8), 0.05f, 0u);
                void *const park = the_park();
                const uint32_t whose = of(0xb44ef0, self - 0xc4);
                tell(0x6bce00, park, -in<int32_t>(self, PRICE), (uint32_t)FOR, 0u, whose);
            }
        }
        node = next;
    }
}

// ---- 0xb88d10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall animal_left(uint8_t *self, void *who) {
    g_repeats_zzzzb++;
    const int32_t many = in<int32_t>(self, 0x4c);
    for (int32_t i = 0; i < many; i++) {
        if (one_of(self, 0x48, i).its<ANIMAL>() != who) continue;
        refers_to_none((uint8_t *)&one_of(self, 0x48, i));
        return 1;
    }
    return 0;
}

// ---- 0xbd6930 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall drawn_begun(uint8_t *self) {   // nothing drawn yet, and flat
    g_repeats_zzzzb++;
    in(self, 0) = 0xfa5250;
    for (uint32_t i = 0; i < 4; i++)
        for (uint32_t k = 0; k < 4; k++) in<float>(self, 0x10 + i * 0x10 + k * 4) = i == k && i != 2 ? 1.0f : 0.0f;
    nothing_at(self, 0x50, 0x70);
    of(0xbd1550, self + 0x74);
    in(self, 0x74) = 0xf2eabc;
    in<float>(self, 0x90) = 32;
    nothing_at(self, 0x94, 0xa8);
    self[0xac] = self[0xad] = 1;
    nothing_at(self, 0xb0, 0xb4);
    in(self, 0xbc) = 0;
    in(self, 0xc0) = 0xf2dda4;
    for (uint32_t i = 0; i < 6; i++) in<float>(self, 0xdc + i * 0x20) = NO_W;
    in(self, 0x190) = 6;
    self[0x1a0] = self[0x1a1] = 0;
    in<float>(self, 0x1a4) = 1;
    self[0x1a8] = self[0x1a9] = 0;
    nothing_at(self, 0x1f4, 0x208);
    return self;
}

// ---- 0x9ac230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall mixer_ended(uint8_t *self) {
    g_repeats_zzzzb++;
    enum : uint32_t { KEPT = 0xfc };
    static const uint32_t TABLES[][2] = {{0, 0xf829b8}, {4, 0xf829a0}, {0xd4, 0xf8298c}};
    tables_set(self, TABLES);
    deleted(in<void *>(self, 0xe8));
    deleted(in<void *>(self, 0xec));
    deleted(object_of(self + KEPT));
    refers_to_none(self + KEPT);
    reference_gone(self, KEPT);
    let_go(in<Block>(self, 0xe4));
    of(0x6835a0, self + 0xd4);
    of(0x6b0ea0, self);
}

// ---- 0x9a4ad0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Tint {   // (a colour given by its red, green and blue)
    uint32_t its;
    Tint(float red, float green, float blue) { tell(0x402bf0, this, red, green, blue); }
};
void __thiscall list_is_about(uint8_t *self, uint8_t *show) {   // its name and its length shown, and what can be done with it
    g_repeats_zzzzb++;
    enum : uint32_t { NAME_BOX = 0x108, LENGTH_BOX = 0x11c, SHOWN_NAME = 0x124, IS_OURS = 0x1103b9c, STARTS = 0x578, CAN = 0x6afc20, CANNOT = 0x6b0990 };
    static const uint32_t BUTTONS[] = {0x110, 0x114, 0x11c, 0x118, 0x120, 0x124};
    const auto about = [self] { return in<uint8_t *>(self, 0x104); };
    const auto part = [self](uint32_t which) { return in<void *>(self, which); };
    in<void *>(self, 0x104) = show;
    tell(0x9a4a60, part(0x158), show);
    ask(in<uint8_t *>(self, 0x114) + STARTS, 0);
    if (about()) {
        Block &name = in<Block>(self, 0x1bc);
        text_shared(name, *of<const Block *>(0x98da70, about()));
        in<void *>(part(NAME_BOX), SHOWN_NAME) = &name;
        tell(0x6abd60, part(LENGTH_BOX), about() + 0x124, 1u);
        if (at(IS_OURS)) {
            const bool is_mine = tell<uint8_t>(0x403c20, about() + 0xec, "%ME%") != 0;
            const Tint colour = is_mine ? Tint(0, 1, 0) : Tint(1, 0, 0);
            tell(0x6ad0b0, part(NAME_BOX), colour.its);
        }
    } else {
        in(part(NAME_BOX), SHOWN_NAME) = 0;
        tell(0x6abd60, part(LENGTH_BOX), 0u, 1u);
    }
    const uint32_t may = about() && !of(0x98a670, about()) ? CAN : CANNOT;
    for (const uint32_t which : BUTTONS) of(may, part(which));
}

// ---- 0x727380 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct PathChange {   // what putting a path on a tile would do to the ground there
    enum : uint32_t { COSTS = 0x80, IS_ALLOWED = 0x84, LAND = 0x12f4634 };
    alignas(16) uint8_t its[0x100];
    PathChange(void *path, uint8_t x, uint8_t y, uint32_t only_asked) { tell(0x726270, its, path, (uint32_t)x, (uint32_t)y, only_asked); }
    PathChange(const PathChange &) = delete;
    ~PathChange() { of(0x4882d0, its); }
    void worked_out(uint8_t x, uint8_t y) {
        if (!at(LAND)) {
            void *const room = memory(0x24);
            at<void *>(LAND) = room ? of<void *>(0x48a400, room) : nullptr;
        }
        tell(0x48c620, at<void *>(LAND), (uint32_t)x, (uint32_t)y, its);
    }
};
uint8_t path_x(const uint8_t *path) { return path[0x88]; }
uint8_t path_y(const uint8_t *path) { return path[0x89]; }
template <class F> void each_beside(uint8_t *path, F f) {
    for (uint32_t side = 0; side < 4; side++)
        if (uint8_t *const beside = in<uint8_t *>(path, 0x64 + side * 4)) f(beside);
}
template <class F> void path_changes(uint8_t *path, uint32_t only_asked, F f) {   // for those beside a path, then for itself
    each_beside(path, [&](uint8_t *beside) {
        PathChange change(beside, path_x(path), path_y(path), only_asked);
        change.worked_out(path_x(beside), path_y(beside));
        f(change.its);
    });
    PathChange change(path, path_x(path), path_y(path), only_asked);
    change.worked_out(path_x(path), path_y(path));
    f(change.its);
}
int32_t __fastcall path_costs(uint8_t *self) {
    g_repeats_zzzzb++;
    int32_t sum = 0;
    path_changes(self, 0, [&sum](uint8_t *change) { sum += in<int32_t>(change, PathChange::COSTS); });
    return sum;
}

// ---- 0x727550 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall path_is_allowed(uint8_t *self) {
    g_repeats_zzzzb++;
    uint8_t is_allowed = 1;
    path_changes(self, 1, [&is_allowed](const uint8_t *change) { if (!change[PathChange::IS_ALLOWED]) is_allowed = 0; });
    return is_allowed;
}

// ---- 0x4b90e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__stdcall counted_row(const Block *what, uint32_t from, uint32_t how) {   // the row of a dialog for what is named
    g_repeats_zzzzb++;
    static const TextRow ROW = {0x12f4bb0, 0x12f4bac, 0x12f4ba8, 0x12f4ba4, 0xf155c0};
    row_colours(ROW);
    void *const room = memory(0xe4);
    if (!room) return nullptr;
    void *const its = memory(0x160);
    void *const value = its ? tell<void *>(0x543730, its, 0u, 0u, from, how) : nullptr;
    const Text label(wide_text("AttractionCustomersDialogLabel_"));
    Text whole;
    const Bytes name(*joined(label.block, &whole.block, *what));
    uint32_t found[16];
    void *const row = tell<void *>(0x6159a0, room, tell<void *>(0x410c90, found, &name, (uint32_t)WORDS_TABLE, 1u), value, ROW.gap, 7.0f, ROW.colour, ROW.other, 0u, 0u, 0u);
    of(0xbd1880, found);
    return row;
}

// ---- 0x5738d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall car_is_left(uint8_t *self, void *car, int32_t which) {
    g_repeats_zzzzb++;
    enum : uint32_t { WAITS = 0xb, STOPS = 0xd, GOES_ON = 0xc, STATE = 0x34 };
    if (other<CAR>(self, 0x23c) != car) return 0;
    kept_anew(self + 0x23c, 0xf36f64, nullptr, 0x510800);
    if (in(self, 0x60) != WAITS) return 0;
    in(self, 0x228) = in(in<uint8_t *>(of<void *>(0x564420, self), 0x12c) + which * 0x14, 0xc);
    const uint32_t next = of<uint8_t>(0x56a530, self) ? STOPS : GOES_ON;
    ask(self, STATE, next);
    return 1;
}

// ---- 0x4b6570 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall cars_named(uint8_t *self, Block *to) {   // as an aquarium's or as a train's
    g_repeats_zzzzb++;
    enum : uint32_t { AQUARIUM = 0x12fbb84, TRAINS = 0x130371c };
    bool is_aquarium;
    {
        Text kind;
        const void *const its = tell<const void *>(0x4b5040, other<TRAIN>(self, 0x38), &kind);
        is_aquarium = same_text(its, &(const Text &)Text(wide_text("Aquarium:trr")));
    }
    *to = wide_or_none(at<const uint16_t *>(is_aquarium ? AQUARIUM : TRAINS));
    return to;
}

// ---- 0xb18aa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct alignas(16) Route {   // a way found, no steps in it yet
    uint32_t steps[8];
    uint8_t is_whole = 0;
    uint32_t unknown[10];
    float w = NO_W;
    uint32_t unknown50[3];
    uint32_t first = 0, last = 0;
    void *owner = this;
};
static_assert(sizeof(Route) == 0x70);
void *__fastcall chase_begun(uint8_t *hunter, uint8_t *prey, uint32_t how) {   // where there is a way from one animal to the other
    g_repeats_zzzzb++;
    enum : uint32_t { LANDS = 0x1311650, FINDER = 0x13d0038, STANDS = 0x30, TO = 0x14, FROM = 0x18, FOR_SIZE = 0x1c, FINDS = 4, STEPS = 20, KEEPS = 0xf29584 };
    if (!at(LANDS)) {
        room_with_nothing(0x98, 0x8d63a0);
        made_known(at<void *>(LANDS));
        tell(0x8d41b0, at<void *>(LANDS), 90u, 90u);
    }
    void *const land = at<void *>(LANDS);
    made_known(land);
    void *const map = in<void *>(land, 0x54);
    void *finder = at<void *>(FINDER);
    if (!finder) finder = singleton(0xb79110);
    if (!prey || !hunter) return nullptr;
    alignas(16) Bits goal;
    put_at(&goal, of<const uint8_t *>(0xb448b0, prey) + STANDS);
    const uint8_t *const stands = of<const uint8_t *>(0xb448b0, hunter) + STANDS;
    const uint32_t y = in((void *)stands, 8), x = in((void *)stands, 0);
    Route way;
    uint8_t is_steep, is_water;
    tell(0x8bcc90, map, x, y, &is_steep, &is_water);
    ask(finder, TO, &goal);
    alignas(16) uint32_t from[4];
    ask(finder, FROM, tell<const void *>(0xb354d0, hunter, from));
    ask(finder, FOR_SIZE, of<float>(0xb16d60, in<void *>(of<uint8_t *>(0xb44910, hunter) + 0x40, 0xa4)));
    if (!ask<uint8_t>(finder, FINDS, (uint32_t)is_steep, (uint32_t)is_water, (uint32_t)STEPS, &way)) return nullptr;
    uint8_t *const chase = (uint8_t *)room_with_nothing(0x130, 0xb17c70);
    if (chase) in(chase, 0) = 0xf98298, in(chase, 4) = 0xf98294;
    kept_anew(chase + 0xb4, KEEPS, prey, 0x44e540);
    kept_anew(chase + 0x110, KEEPS, hunter, 0x44e540);
    in(chase, 0xd0) = how;
    put_at(chase + 0xa0, &goal);
    return chase;
}

// ---- 0xbc20b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct alignas(16) Rows {   // which way something is turned and where it is
    Way ways[3], place;
    Rows(const Round &round, const void *where) {
        round.to(ways);
        for (Way &way : ways) way.w = 0;
        put_at(&place, where);
        place.w = 1;
    }
};
void __fastcall shape_shown(const uint8_t *turned, uint32_t, const void *where, void *shape) {   // so far about, and mirrored any of three ways
    g_repeats_zzzzb++;
    enum : uint32_t { SHAPES = 0x13d0944 };
    const auto side = [turned](uint32_t which) { return turned[which] ? -1.0f : 1.0f; };
    Round round;
    round.ways[0] = {side(1), 0, 0, NO_W};
    round.ways[1] = {0, side(2), 0, NO_W};
    round.ways[2] = {0, 0, side(3), NO_W};
    tell(ABOUT_UP, &round, (float)((Exact)turned[0] * 0.02454369328916073f));
    const Rows rows(round, where);
    if (!at(SHAPES)) singleton(0xbc0e70);
    tell(0xbc0f10, at<void *>(SHAPES), &rows, shape);
}

// ---- 0x54f9e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Sound {   // one that can be played for something, and then for something else
    enum : uint32_t { ID = 0x12f5284, PLAYS = 1, IS_BEGUN = 2 };
    static uint8_t *of(const Node *node) { return other<ID>((void *)node->value, 0); }
};
void __thiscall sound_wanted(uint8_t *self, void *of_what, uint8_t is_urgent, uint32_t how) {   // for a thing that has none yet
    g_repeats_zzzzb++;
    enum : uint32_t { SOUNDS = 0xc0, LAST = 0xd0, MOST = 0x10ee89c, FLAGS = 0x40, WHOSE = 0x44, HOW = 0x74 };
    const auto first = [self] { return in<Node *>(self, SOUNDS); };
    uint8_t *sound = nullptr;
    if (first()->next)
        for (const Node *node = first(); node; node = node->next) {
            if (uint8_t *const its = Sound::of(node)) {
                if (!(in(its, FLAGS) & Sound::PLAYS)) {
                    sound = its;
                    break;
                }
                if (in<void *>(its, WHOSE) == of_what) break;
            }
            if (!node->next->next) break;
        }
    if (!sound) {
        int32_t many = 0;
        for (const Node *node = first(); node && node->next; node = node->next) many++;
        if (many >= at<int32_t>(MOST)) {
            if (!is_urgent) return;
            const Node *const last = in<Node *>(self, LAST);
            sound = Sound::of(last->prev ? last : nullptr);
            of(0x549000, sound);
            in(sound, FLAGS) &= ~Sound::PLAYS;
            in(sound, HOW) = ~0u;
            in(sound, WHOSE) = 0;
        } else {
            sound = (uint8_t *)room_with_nothing(0x78, 0x54b790);
            made_known(sound);
            Node *const node = (Node *)memory(sizeof(Node));
            if (node) {
                void *const room = memory(0x1c);
                node->value = (decltype(node->value))(uintptr_t)(room ? tell<uint32_t>(0x54d9f0, room, sound) : 0);
            }
            Node *const before = first();
            node->prev = before->prev;
            before->prev->next = node;
            node->next = before;
            before->prev = node;
        }
        if (in(sound, FLAGS) & Sound::PLAYS) return;
    }
    in(sound, FLAGS) |= Sound::PLAYS;
    if (!(in(sound, FLAGS) & Sound::IS_BEGUN)) of(0x54f1a0, sound);
    in(sound, HOW) = how;
    in<void *>(sound, WHOSE) = of_what;
    of(0x548f60, sound);
}

// ---- 0x670230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall save_path_shown(const Block *path) {   // the folder and the name by themselves
    g_repeats_zzzzb++;
    enum : uint32_t { SAVES = 0x12f8150 };
    const int32_t slash = tell<int32_t>(0xbcef20, (void *)path, (uint32_t)'\\', -1);
    if (slash != -1) {
        Text name, folder;
        part_of_text(*path, &name.block, slash + 1, -1);
        part_of_text(*path, &folder.block, 0, slash + 1);
        of(0x66ddd0, &folder, &name);
        singleton(0x66ffa0);
    }
    if (void *const saves = at<void *>(SAVES)) of(0x66cce0, in<void *>(saves, 0x184));
}

// ---- 0x753630 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall billboard_put(uint8_t *self, const void *size) {   // its shape for a picture and a size, in the drawing of the place
    g_repeats_zzzzb++;
    enum : uint32_t { DRAWS = 0x130bbf8 };
    struct Key {
        void *picture, *shader;
        Bits size;
        ~Key() { of(0x408100, this); }
    };
    const auto shown = [self]() -> void *& { return in<void *>(self, 0x14); };
    {
        void *const its = shader("BillboardStandard");
        Key key = {in<void *>(self, 4), its, {}};
        put_at(&key.size, size);
        in<void *>(self, 8) = tell<void *>(0x409a50, singleton(0x4095b0), &key);
    }
    void *const shape = in<void *>(in<void *>(self, 8), 0);
    if (shown()) {
        of(0x853ac0, shown());
        tell(0x8536c0, at<void *>(DRAWS), shown());
        shown() = nullptr;
    }
    shown() = tell<void *>(0x856300, at<void *>(DRAWS), 0u, 0u, shape);
    of(0x853ab0, shown());
}

// ---- 0x51b430 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_lights_set(uint8_t *self, uint32_t) {   // on every light of a car, as the track lets it
    g_repeats_zzzzb++;
    enum : uint32_t { LIGHT = 0x12f515c, FINDS = 0x94, IS_DARK = 3, IS_LIT = 0x40, IS_ON = 1 };
    const auto own = [self] { return in<uint8_t *>(self, 0xf4); };
    if (!own()) return;
    uint8_t *const track = of<uint8_t *>(0x5120f0, self + 0x190);
    if (!track) return;
    void *const piece = ask<void *>(track + 0x40, FINDS);
    if (!piece) return;
    const uint8_t is_shown = in(piece, 0x10) == IS_DARK || (((uint8_t *)piece)[0x18] & IS_LIT) || !(own()[0x14] & IS_ON) || !of<uint8_t>(0x51b350, self);
    const auto set = [is_shown](void *light) { tell(0x865490, light, is_shown); };
    set(own());
    for (int32_t i = 0; i < in<int32_t>(self, 0x314); i++) set(in<void *>(one_of(self, 0x310, i).its<LIGHT>(), 0xf4));
    const auto set_each = [self, &set](uint32_t from, uint32_t many, uint32_t apart) {
        for (uint32_t i = 0; i < many; i++)
            if (void *const light = in<void *>(self, from + i * apart)) set(light);
    };
    set_each(0x438, 4, 0x90);
    set_each(0x674, 2, 0x50);
}

// ---- 0x72d750 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_linked(const Node *node) { return node->prev && node->next && node->next->prev == node && node->prev->next == node; }
void __fastcall path_piece_ended(uint8_t *self) {   // (the ground under it as it was)
    g_repeats_zzzzb++;
    enum : uint32_t { PATHS = 0x130625c, LAND = 0x1306cd0, IS_KNOWN = 1, IS_LEAVING = 0x10 };
    struct alignas(16) Ground {
        uint8_t its[0x110];
        void *kept;
        uint32_t unknown;
        Ground(uint32_t from, uint32_t to) { tell(0x72acc0, its, from, to); }
        ~Ground() {
            of(0x72af90, its);
            if (kept) memory_free_aligned(kept);
        }
    };
    in(self, 0) = 0xf6a748;
    in(self, 4) = 0xf6a740;
    if (is_linked((const Node *)(self + 0xc0))) {
        if (!at(PATHS)) {
            at<void *>(PATHS) = room_with_nothing(0xd0, 0x7232c0);
            made_known(at<void *>(PATHS));
        }
        tell(0x71f2e0, at<void *>(PATHS), self);
    }
    if ((self[0x2c] & IS_KNOWN) && !self[0x8c] && in(singleton(0x440fd0), 0x70) != IS_LEAVING) {
        uint32_t from, to;
        tell(0x7289d0, self, &from, &to);
        Ground ground(from, to);
        if (!at(LAND))
            if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
        tell(0x7bb530, at<void *>(LAND), (uint32_t)path_x(self), (uint32_t)path_y(self), ground.its);
    }
    of(0x72caf0, self);
    reference_gone(self, 0xa8);
    of(0x72b7b0, self);
}

// ---- 0x9ed500 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall flight_goes_on(uint8_t *self, float by) {   // a view along a line, until it is at the end
    g_repeats_zzzzb++;
    enum : uint32_t { SPEED = 0x44, STANDS = 0x160, TURNED = 0x120 };
    void *const line = in<void *>(self, 8);
    if (!line) return;
    float &now = in<float>(self, 0xc);
    now = (float)((Exact)by + now);
    if (of<float>(0x9f5440, line) / (Exact)in<float>(line, SPEED) < now) {
        of(0x9eb8f0, self);
        return;
    }
    struct alignas(16) { Way ways[3], place; } there;
    tell(0x9f5ea0, in<void *>(self, 8), &there, now);
    uint8_t *const view = in<uint8_t *>(self, 4);
    const auto changed = [view] { in<uint16_t>(view, 0x1a4) |= view[0x1a7] ? 3 : 2; };
    put_at(view + STANDS, &there.place);
    changed();
    Round round(there.ways);
    round.squared();
    uint8_t *const seen = in<uint8_t *>(self, 4);
    round.to(seen + TURNED);
    in(seen, TURNED + sizeof(Way) * 3) = 0;
    in<uint16_t>(seen, 0x1a4) |= seen[0x1a7] ? 3 : 2;
}

// ---- 0x7afad0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall land_camera_begun(uint8_t *self, uint8_t *maker) {
    g_repeats_zzzzb++;
    static const uint32_t TABLES[][2] = {{0, 0xf71700}, {4, 0xf716f8}, {0xc, 0xf71678}, {0x14, 0xf71674}};
    tell(0xcd2b30, self + 4, at(0x10ec9f8));
    of(0x4b4740, self + 0xc);
    tables_set(self, TABLES);
    refers_to_nothing_made(self + 0x40, 0xf26b34);
    of(0xcd7bb0, self + 0x60);
    nothing_at(self, 0x210, 0x214);
    both_made_known(maker, 0x1306cbc, {{0x1400128, 4}, {0x1306ca8, 0}});
    view_begun(self + 0x60);
    return self;
}

// ---- 0xb1fb50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_put_there(uint8_t *self) {   // looking where it goes
    g_repeats_zzzzb++;
    enum : uint32_t { LOOKS = 0xc0, GOES = 0xd0, PLACE = 0x50 };
    Round round;
    tell(0xbedac0, &round, self + LOOKS, &UP);
    const Rows rows(round, self + GOES);
    uint8_t *const drawn = of<uint8_t *>(0xb44910, of<void *>(0xb7a5a0, self));
    const uint32_t *const from = (const uint32_t *)&rows;
    for (uint32_t i = 0; i < sizeof rows / 4; i++) in(drawn, PLACE + i * 4) = from[i];
}

// ---- 0xaf26f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall card_is_about(uint8_t *self, uint8_t *firework) {   // with its picture
    g_repeats_zzzzb++;
    enum : uint32_t { TEXTS = 0x1303cfc, PICTURE = 0xc8, ENDS = 4 };
    kept_anew(self + 0xf4, 0xf308c0, firework, 0x4a47b0);
    if (!firework) return;
    if (void *const old = in<void *>(self, 0x110)) ask(old, ENDS, 1u);
    void *const room = memory(0x1c);
    if (!room) {
        in(self, 0x110) = 0;
        return;
    }
    const Bytes name(in<const Block>(firework, PICTURE));
    in<void *>(self, 0x110) = tell<void *>(0x41cab0, room, &name, (uint32_t)TEXTS, 1u);
}

// ---- 0xabd620 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall water_worth(uint8_t *self, int32_t left, int32_t top, int32_t right, int32_t bottom) {   // of a pool's tiles between two corners
    g_repeats_zzzzb++;
    struct Tile {
        uint8_t its[0x55], is_water, unknown[2];
        uint8_t *part() { return other<POOL_TILE>(this, 0); }
    };
    static_assert(sizeof(Tile) == 0x58);
    struct Corners { int32_t left, top, right, bottom; Tile *tiles; };
    const Corners &pool = in<Corners>(self, 0x4c);
    int32_t sum = 0;
    for (int32_t x = left; x <= right; x++)
        for (int32_t y = top; y <= bottom; y++) {
            if (x < pool.left || x > pool.right || y < pool.top || y > pool.bottom) continue;
            Tile *const tile = pool.tiles + ((pool.right - pool.left + 1) * (y - pool.top) - pool.left + x);
            if (!tile || !tile->part() || !tile->is_water) continue;
            sum += tell<int32_t>(0xab1020, tile->part(), 1u);
        }
    return sum;
}

// ---- 0x940ea0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl water_files_opened() {
    g_repeats_zzzzb++;
    enum : uint32_t { WATER = 0x133a274 };
    void *const room = memory(0x38);
    at<void *>(WATER) = room ? of<void *>(0xbdbd90, room) : nullptr;
    files_held();
    read_from_file(at<void *>(WATER), 0xbdaa50, "Water\\Water");
    read_from(at<void *>(WATER), 1, 0x13d0e0c);
    files_let_go();
}

// ---- 0x5a7ea0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_put_back(uint8_t *self, uint32_t) {
    g_repeats_zzzzb++;
    enum : uint32_t { MAY = 0x4c, BEGINS = 0x48, IS_IN_WATER = 0x13c, POOLS = 0x13cdfe4 };
    of(0x5bad90, self + 0x3f0);
    of(0x531200, self);
    for (int32_t i = 0; i < in<int32_t>(self, 0x6b0); i++) of(0x569f10, one_of(self, 0x6ac, i).its<CAR>());
    in<uint8_t *>(self, 0xc4)[0x10] = 1;
    self[0xc8] = 0;
    if (in(self, 0x70) == 1 && !ask<uint8_t>(self, MAY, 1u, 0u)) ask(self, BEGINS, 0u);
    if (ask<uint8_t>(self, IS_IN_WATER)) tell(0xaa0e00, at<void *>(POOLS), self);
    of(0x5a52f0, self);
    self[0x6c8] = 1;
}

// ---- 0x43eb90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall game_begun(uint8_t *self, uint32_t one, uint32_t two) {
    g_repeats_zzzzb++;
    enum : uint32_t { THE_GAME = 0x1103c58, SETTINGS = 0x13d0db8, NO_WORDS = 0x12f0154, TABLE = 0x13113f8, FILLED = 0x1106d8c, HOW_GOOD = 0x31d, IS_LIMITED = 0x10edd10, IS_LEAN = 0x10edca0, HAS_NO_WORLD = 0x10edac8 };
    static const uint32_t TABLES[][2] = {{0x40, 0xf289d0}, {0, 0xf289b0}, {0x30, 0xf289ac}};
    static const struct { uint32_t at; const char *name; } PICTURES[] = {{0x74, "EnvMapShiny"}, {0x90, "EnvMapChrome"}, {0xac, "ShadowMapHorizon"}};
    tell(0xc02680, self, one, two);
    of(0x441030, self + 0x30);
    of(0xc07bb0, self + 0x40);
    tables_set(self, TABLES);
    in(self, 0x50) = 0;
    self[0x54] = 1;
    in(self, 0x58) = 5;
    in(self, 0x5c) = 22;
    uint32_t *const counts = (uint32_t *)memory(0xc);
    if (counts) counts[1] = 1, counts[0] = 0xf28588;
    in<void *>(self, 0x60) = counts;
    void *const times = memory(0x44);
    in<void *>(self, 0x64) = times ? tell<void *>(0x438c50, times, 0u) : nullptr;
    nothing_at(self, 0x68, 0x70);
    for (const auto &picture : PICTURES) tell(0x403f30, self + picture.at, picture.name, (uint32_t)TABLE, 1u);
    in(self, 0xc8) = 0;
    of(0xbd37a0, self + 0xd0);
    of(0xbd2740, self + 0x16c);
    nothing_at(self, 0x1b0, 0x1c4);
    in(self, 0x1c8) = ~0u;
    in(self, 0x1cc) = in(self, 0x2dc) = 0;
    ++(in<Block>(self, 0x2e0) = at<Block>(NO_WORDS))->holders;
    nothing_at(self, 0x2e4, 0x2e8);
    tell(0x4040f0, self + 0x2ec, "CacheWarmingMessage", singleton<uint32_t>(0x454800), 1u);
    nothing_at(self, 0x308, 0x30c);
    if (!at(FILLED)) {
        void *const room = memory(0x10);
        if (room) nothing_at(room, 0, 0xc);
        at<void *>(FILLED) = room;
    }
    in(self, 0x330) = tell(0x455640, at<void *>(FILLED), 0u, 1u);
    in(self, 0x334) = 0;
    nothing_at(self, 0x344, 0x354);
    nothing_at(self, 0x35c, 0x360);
    for (uint32_t i = 0; i < 64; i++) in<float>(self, 0x1d0 + i * 4) = 1;
    nothing_at(self, 0x2d0, 0x2d8);
    in(self, 0x50) = at(SETTINGS);
    at<void *>(THE_GAME) = self;
    singleton(0x477ea0);
    if (at(IS_LIMITED)) {
        static const uint32_t LIMITS[][2] = {{20, 30}, {40, 70}, {60, 150}, {80, 200}};
        uint32_t good = at<uint8_t *>(SETTINGS)[HOW_GOOD];
        if (good >= 8) good = 0;
        const auto limited = [](uint32_t what, uint32_t most) { ((void(__fastcall *)(uint32_t, uint32_t))0x479630)(what, most); };
        const uint32_t *const most = LIMITS[good < 3 ? good : 3];
        limited(15, most[0]);
        limited(16, most[1]);
    }
    if (at(IS_LEAN)) ((void(__fastcall *)(uint32_t, uint8_t))0x639ec0)(5, 1);
    if (at(HAS_NO_WORLD)) {
        of(0x43b0b0, self);
        return self;
    }
    void *const room = memory(0x1a0);
    uint8_t *const world = room ? of<uint8_t *>(0x4043c0, room) : nullptr;
    in<void *>(self, 0xc8) = world ? world + 8 : nullptr;
    tell(0x440bf0, singleton(0x440fd0), 0u, 0u);
    return self;
}

// ---- 0x53be10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall button_does(uint8_t *self, int32_t what, void *which) {   // the next of what can be chosen, or none
    g_repeats_zzzzb++;
    enum : int32_t { IS_PRESSED = 0x13 };
    enum : uint32_t { CHOSEN = 4 };
    if (what != IS_PRESSED || which != self) return 0;
    {
        const auto chosen = [self](const Text &name) { ask(in<void *>(self, 0x580), CHOSEN, self, &name); };
        if (in<int32_t>(self, 0x278) < in<int32_t>(self, 0x274) - 1) {
            Text name;
            ask(in<void *>(self, 0x580), CHOSEN, self, tell<const Text *>(0x53b850, self + 0x104, &name));
        } else chosen(Text(wide_text("")));
    }
    if (self[0x5a4]) tell(0xbd14e0, self + 0x370, self + 0x588);
    else tell(0x6ae070, self + 0x2d4, self + 0x584);
    return 1;
}

// ---- 0x444b10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall date_said(Block *to, uint32_t when) {
    g_repeats_zzzzb++;
    of(is_language("English") ? 0x443a20 : 0x443ae0, to, when);
    return to;
}

// ---- 0x7bbe50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall ground_kind_any(uint8_t *self, uint8_t kind, uint8_t edge, uint8_t turned) {   // one of those that fit, by how often each should be
    g_repeats_zzzzb++;
    enum : uint32_t { KIND = 0x13070dc, INSTEAD = 0xfc58b8, OFTEN = 0x50, APART = 0x24, MOST = 256 };
    uint8_t *found[MOST];
    uint32_t many = 0;
    float all = 0;
    const auto look = [&](uint8_t which) {
        for (uint32_t i = 0; i < in(self, 0x30); i++) {
            uint8_t *const one = part_of(in<uint8_t *>(self, 0x14) + i * APART + 4, KIND);
            if (one[0x4c] != kind || one[0x4d] != edge || one[0x4e] != which) continue;
            all = (float)((Exact)all + in<float>(one, OFTEN));
            found[many++] = one;
        }
    };
    look(turned);
    if (!many) {
        const int32_t instead = at<int32_t>(INSTEAD + turned * 4);
        if (instead < 0) return nullptr;
        look((uint8_t)instead);
        if (!many) return nullptr;
    }
    Exact left = singleton<float>(0x475180) * (Exact)all;
    for (uint32_t i = 0; i < many; i++) {
        const float its = in<float>(found[i], OFTEN);
        if (left < its) return found[i];
        left -= its;
    }
    return found[many - 1];
}

// ---- 0xc37290 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall file_from_store(uint8_t *self, void *to, const char *path, uint32_t how) {   // (kept open from the first time on)
    g_repeats_zzzzb++;
    enum : uint32_t { USUAL = 0x10f2ba5 };
    struct Place {   // where in the store a path is
        uint32_t words[14];
        Place(const char *path, uint32_t how) {
            const Text name(bytes_or_none(path));
            tell(0xcadd90, words, &name, how);
        }
        Place(const Place &) = delete;
        ~Place() { of(0xc36530, words); }
    };
    in(self, 4)++;
    self[9] = 1;
    const Place place(path, how);
    void *file = tell<void *>(0xbe82b0, self + 0x1c, place.words);
    if (!file) {
        const uint8_t *const folder = tell<const uint8_t *>(0xbe82b0, self + 0x28, place.words);
        const uint8_t is_packed = folder ? folder[0x38] : at<uint8_t>(USUAL);
        if (void *const room = memory(0x10c)) {
            const Text name(bytes_or_none(path));
            file = tell<void *>(0xcaf740, room, &name, how, is_packed);
        }
    }
    Source its;
    tell(0xcaf880, its.words, file);
    of(0xc37220, self);
    tell(0xcaf8e0, to, its.words);
    return to;
}

// ---- 0xc6adb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { NARROW = 0x43, BROAD = 0xc0, GREY = 0xff202020, WORDS_CLASS = 0xfb81b8 };
void column_plain(uint8_t *column) {
    nothing_at(column, 0xd4, 0xdc);
    in(column, 0xe0) = GREY;
    in(column, 0xe4) = 0;
    in(column, 0) = WORDS_CLASS;
    nothing_at(column, 0xf0, 0xf4);
    column[0xf8] = 0;
}
void __thiscall columns_begun(uint8_t *self, uint32_t many) {   // the last of them broader
    g_repeats_zzzzb++;
    enum : uint32_t { ADDS = 0xbc };
    self[0x9c] = 0;
    for (uint32_t i = 0; i < many; i++) {
        const auto add = [self](void *column) { ask(in<void *>(self, 0xf0), ADDS, column); };
        const uint32_t size = i == many - 1 ? BROAD : NARROW;
        uint8_t *const column = (uint8_t *)memory(0x100);
        if (!column) {
            add(nullptr);
            continue;
        }
        const Unnamed none;
        tell(0xc65f20, column, &none, size);
        list_begun(column + 0xb0);
        in<float>(column, 0xc8) = 0.04f;
        in<float>(column, 0xd0) = 0.1f;
        column_plain(column);
        add(column);
    }
}

// ---- 0x8b5ac0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall way_from(const uint8_t *self, void *to, uint32_t aside, uint32_t over) {   // the way something looks, turned by two angles
    g_repeats_zzzzb++;
    Round round;
    round.ways[0] = {1, 0, 0, NO_W};
    round.ways[1] = {0, 1, 0, NO_W};
    round.ways[2] = {0, 0, 1, NO_W};
    tell(0xbedac0, &round, self + 0xb0, &UP);
    round.turned(0xbedf70, over);
    round.turned(0xbedd30, aside);
    put_at(to, &round.ways[2]);
    *(volatile float *)to = *(const volatile float *)&round.ways[2].x;   // (the first through the FPU, as the game's)
}

// ---- 0x4ad000 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall visitor_tells(uint8_t *self, void *who) {   // of a robot arm, and what kind of a visitor it was
    g_repeats_zzzzb++;
    enum : uint32_t { STAFF = 0x1306c7c, ANIMAL_HOUSE = 0x13ce5ec, OF_STAFF = 0xce, OF_ANOTHER = 0xcf, OF_NOBODY = 0xcd };
    const auto visitor = [](void *who) { return of<void *>(0x4d1840, who); };
    void *const design = of<void *>(0x4c02f0, self);
    if (same_text((const uint8_t *)design + 0xb8, &(const Text &)Text(wide_text("RobotArm"))) && visitor(who)) {
        struct Told { uint32_t what; void *self, *who; } told = {OF_STAFF, self, who};
        if (!part_or_none(visitor(who), STAFF)) told.what = of(0x4a87a0, visitor(who)) ? OF_ANOTHER : OF_NOBODY;
        call_in_place(0x49c4a0, self + 0x108, 0x2c, [](uint8_t *area, void *context) {
            const Told &its = *(const Told *)context;
            tell(0x40f6e0, area + 0x18, its.self);
            tell(0x40f6e0, area + 4, of<void *>(0x4d1840, its.who));
            in(area, 0) = its.what;
        }, &told);
    }
    if (!other<ANIMAL_HOUSE>(self, 0x418) || in<int32_t>(self, 0x454) <= 0) return;
    call_in_place(0x7cf7e0, visitor(who), 0x1c, [](uint8_t *area, void *context) {
        in_place::reference_to((uint32_t *)area, context);
        in(area, 0x14) = 1;
        in<float>(area, 0x18) = -1;
    }, self);
}

// ---- 0xc6ba50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall titled_begun(uint8_t *self, const void *name, const uint32_t *chosen, uint32_t c, uint32_t d, uint32_t e, uint32_t f, uint32_t colour) {
    g_repeats_zzzzb++;
    enum : uint32_t { WHITE = 0xffffffff, TEAL = 0xff008080, WIDE = 0x80 };
    const auto add = [self](void *its) { tell(0xc67710, self, its); };
    tell(0xc69ab0, self, name, c, d, e, f, colour);
    in(self, 0) = 0xfb8a38;
    in<const void *>(self, 0xf0) = chosen;
    in(self, 0xf4) = ~0u;
    if (void *const title = memory(0xc0)) {
        const Unnamed none;
        add(tell<void *>(0xc66d30, title, &none, (uint32_t)WHITE, 1.0f));
    } else add(nullptr);
    uint8_t *&words = in<uint8_t *>(self, 0xfc);
    if (uint8_t *const room = (uint8_t *)memory(0x100)) {
        void *const inner = memory(0xc0);
        const auto rest = [&](void *title) {
            const Unnamed none;
            tell(0xc69910, room, &none, (uint32_t)NARROW, title);
            in(room, 0xd0) = 0;
            column_plain(room);
            words = room;
            add(room);
        };
        if (inner) {
            const Unnamed none;
            rest(tell<void *>(0xc66d30, inner, &none, (uint32_t)TEAL, 1.0f));
        } else rest(nullptr);
    } else add(words = nullptr);
    uint8_t *&list = in<uint8_t *>(self, 0xf8);
    if (uint8_t *const room = (uint8_t *)memory(0xe0)) {
        const Unnamed none;
        tell(0xc65f20, room, &none, (uint32_t)WIDE);
        list_begun(room + 0xb0);
        in<float>(room, 0xc8) = 0.04f;
        in(room, 0) = 0xfb82a8;
        in<float>(room, 0xd0) = 1;
        list = room;
        add(room);
    } else add(list = nullptr);
    if (const uint32_t *const now = in<const uint32_t *>(self, 0xf0)) tell(0xc65160, self, *now);
    return self;
}

// ---- 0x48ebc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall button_says(uint8_t *self, Block given) {   // the words given, or those of the game that a star stands before
    g_repeats_zzzzb++;
    const Text words(given);
    const auto shown = [self]() -> Block & { return in<Block>(in<void *>(self, 0xd4), 0x114); };
    bool is_name;
    {
        Text first;
        const void *const its = part_of_text(words.block, &first.block, 0, 1);
        is_name = same_text(its, &(const Text &)Text(wide_text("*")));
    }
    if (!is_name) {
        text_shared(shown(), words.block);
        return;
    }
    Text rest;
    const Bytes name(*part_of_text(words.block, &rest.block, 1, -1));
    const Named found(name, singleton<uint32_t>(0x454800));
    const Text its(found.its());
    text_shared(shown(), its.block);
}

// ---- 0x9d4140 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall effect_file_found(uint8_t *self, const char *file) {   // under its name without the four letters at its end
    g_repeats_zzzzb++;
    uint32_t length = 0;
    while (file[length]) length++;
    void *const room = memory(0x10);
    const Text name(room ? tell<Block>(0xbcf770, room, file, length - 4) : nullptr);
    Asset found;
    {
        const Bytes its(name.block);
        tell(0x40f870, found.words, &its, self + 0x1c, 1u);
    }
    if (tell<uint8_t>(0xbd1420, found.words, 0u)) tell(0x9d3ca0, self, &name, found.words[2]);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa326a0[] = {0x83, 0xec, 0x0c, 0x57, 0x8b, 0xf9, 0x8b, 0x8f, 0x9c, 0x00, 0x00, 0x00, 0x33, 0xc0};
REWRITE("RepeatsZZZZB::CoursesCost", 0xa326a0, first_0xa326a0, (&courses_cost), &g_repeats_zzzzb);
static const uint8_t first_0x5ae460[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xbb, 0x31, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZB::SeatHeight", 0x5ae460, first_0x5ae460, (&seat_height), &g_repeats_zzzzb);
static const uint8_t first_0x6417f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x8b, 0x45, 0x08, 0x85, 0xc0};
REWRITE("RepeatsZZZZB::PagesPutBack", 0x6417f0, first_0x6417f0, (&pages_put_back), &g_repeats_zzzzb);
static const uint8_t first_0x7d3fb0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xee, 0x83, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZB::SparklesChange", 0x7d3fb0, first_0x7d3fb0, (&sparkles_change), &g_repeats_zzzzb);
static const uint8_t first_0xab4430[] = {0x6a, 0xff, 0x68, 0xa0, 0x7f, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::PoolPieceSet", 0xab4430, first_0xab4430, (&pool_piece_set), &g_repeats_zzzzb);
static const uint8_t first_0xaf39b0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x58, 0x48, 0x89, 0x44, 0x24};
REWRITE("RepeatsZZZZB::FireworksAtRandom", 0xaf39b0, first_0xaf39b0, (&fireworks_at_random), &g_repeats_zzzzb);
static const uint8_t first_0x90b640[] = {0x6a, 0xff, 0x68, 0x4f, 0x90, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::PuddleBegun", 0x90b640, first_0x90b640, (&puddle_begun), &g_repeats_zzzzb);
static const uint8_t first_0x405510[] = {0x6a, 0xff, 0x68, 0x41, 0x4f, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::FilmBegun", 0x405510, first_0x405510, (&film_begun), &g_repeats_zzzzb);
static const uint8_t first_0x4c6930[] = {0x6a, 0xff, 0x68, 0xc0, 0x35, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::PageIsAbout", 0x4c6930, first_0x4c6930, (&page_is_about), &g_repeats_zzzzb);
static const uint8_t first_0x778c90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x8b, 0xd9, 0x8b, 0x4b};
REWRITE("RepeatsZZZZB::GroupLooksForSeat", 0x778c90, first_0x778c90, (&group_looks_for_seat), &g_repeats_zzzzb);
static const uint8_t first_0x473c30[] = {0x6a, 0xff, 0x68, 0xef, 0xd1, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::RiderSaid", 0x473c30, first_0x473c30, (&rider_said), &g_repeats_zzzzb);
static const uint8_t first_0x992060[] = {0x6a, 0xff, 0x68, 0x9f, 0xe7, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::AttractionWindowEnded", 0x992060, first_0x992060, (&attraction_window_ended), &g_repeats_zzzzb);
static const uint8_t first_0xaa4580[] = {0x6a, 0xff, 0x68, 0xcf, 0x70, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::PoolToolEnded", 0xaa4580, first_0xaa4580, (&pool_tool_ended), &g_repeats_zzzzb);
static const uint8_t first_0x9dede0[] = {0x6a, 0xff, 0x68, 0xf5, 0x5f, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::SidesSaved", 0x9dede0, first_0x9dede0, (&sides_saved), &g_repeats_zzzzb);
static const uint8_t first_0x9bfd70[] = {0x6a, 0xff, 0x68, 0x74, 0x36, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::FlareAdded", 0x9bfd70, first_0x9bfd70, (&flare_added), &g_repeats_zzzzb);
static const uint8_t first_0xb73980[] = {0x6a, 0xff, 0x68, 0x06, 0x77, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::RideCameraBegun", 0xb73980, first_0xb73980, (&ride_camera_begun), &g_repeats_zzzzb);
static const uint8_t first_0x4f7030[] = {0x53, 0x8b, 0xd9, 0x8b, 0x83, 0xec, 0x04, 0x00, 0x00, 0x85, 0xc0, 0x56, 0x57, 0x74};
REWRITE("RepeatsZZZZB::TrackIsClicked", 0x4f7030, first_0x4f7030, (&track_is_clicked), &g_repeats_zzzzb);
static const uint8_t first_0x6276e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x63, 0xe3, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZB::MouseIsOver", 0x6276e0, first_0x6276e0, (&mouse_is_over), &g_repeats_zzzzb);
static const uint8_t first_0x74fde0[] = {0x6a, 0xff, 0x68, 0x86, 0xf7, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::PathKindChosen", 0x74fde0, first_0x74fde0, (&path_kind_chosen), &g_repeats_zzzzb);
static const uint8_t first_0x983230[] = {0x6a, 0xff, 0x68, 0xc7, 0xd6, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::CategoryAdded", 0x983230, first_0x983230, (&category_added), &g_repeats_zzzzb);
static const uint8_t first_0x597fb0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x5d, 0x1d, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZB::SoldRow", 0x597fb0, first_0x597fb0, (&sold_row), &g_repeats_zzzzb);
static const uint8_t first_0x4b22a0[] = {0x6a, 0xff, 0x68, 0x72, 0x1a, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::RideShownOpen", 0x4b22a0, first_0x4b22a0, (&ride_shown_open), &g_repeats_zzzzb);
static const uint8_t first_0x48d090[] = {0x6a, 0xff, 0x68, 0x07, 0xe9, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::CostSaid", 0x48d090, first_0x48d090, (&cost_said), &g_repeats_zzzzb);
static const uint8_t first_0x991e40[] = {0x6a, 0xff, 0x68, 0x73, 0xe6, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::ColoursEnded", 0x991e40, first_0x991e40, (&colours_ended), &g_repeats_zzzzb);
static const uint8_t first_0xb3cd60[] = {0x83, 0xec, 0x08, 0x55, 0x8b, 0xe9, 0x56, 0x8b, 0xb5, 0x10, 0x01, 0x00, 0x00, 0x83};
REWRITE("RepeatsZZZZB::VisitorsPay", 0xb3cd60, first_0xb3cd60, (&visitors_pay), &g_repeats_zzzzb);
static const uint8_t first_0xb88d10[] = {0x83, 0xec, 0x08, 0x8b, 0x41, 0x4c, 0x53, 0x55, 0x56, 0x57, 0x33, 0xff, 0x85, 0xc0};
REWRITE("RepeatsZZZZB::AnimalLeft", 0xb88d10, first_0xb88d10, (&animal_left), &g_repeats_zzzzb);
static const uint8_t first_0xbd6930[] = {0x53, 0x33, 0xdb, 0x55, 0x56, 0x8b, 0xf1, 0xc7, 0x06, 0x50, 0x52, 0xfa, 0x00, 0x89};
REWRITE("RepeatsZZZZB::DrawnBegun", 0xbd6930, first_0xbd6930, (&drawn_begun), &g_repeats_zzzzb);
static const uint8_t first_0x9ac230[] = {0x6a, 0xff, 0x68, 0x3d, 0x18, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::MixerEnded", 0x9ac230, first_0x9ac230, (&mixer_ended), &g_repeats_zzzzb);
static const uint8_t first_0x9a4ad0[] = {0x8b, 0x44, 0x24, 0x04, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x58, 0x01, 0x00};
REWRITE("RepeatsZZZZB::ListIsAbout", 0x9a4ad0, first_0x9a4ad0, (&list_is_about), &g_repeats_zzzzb);
static const uint8_t first_0x727380[] = {0x6a, 0xff, 0x68, 0x12, 0xc2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::PathCosts", 0x727380, first_0x727380, (&path_costs), &g_repeats_zzzzb);
static const uint8_t first_0x727550[] = {0x6a, 0xff, 0x68, 0x52, 0xc2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::PathIsAllowed", 0x727550, first_0x727550, (&path_is_allowed), &g_repeats_zzzzb);
static const uint8_t first_0x4b90e0[] = {0x6a, 0xff, 0x68, 0xee, 0x22, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::CountedRow", 0x4b90e0, first_0x4b90e0, (&counted_row), &g_repeats_zzzzb);
static const uint8_t first_0x5738d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe8, 0xfa, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZB::CarIsLeft", 0x5738d0, first_0x5738d0, (&car_is_left), &g_repeats_zzzzb);
static const uint8_t first_0x4b6570[] = {0x6a, 0xff, 0x68, 0xc1, 0x1c, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::CarsNamed", 0x4b6570, first_0x4b6570, (&cars_named), &g_repeats_zzzzb);
static const uint8_t first_0xb18aa0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc2, 0x13, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZB::ChaseBegun", 0xb18aa0, first_0xb18aa0, (&chase_begun), &g_repeats_zzzzb);
static const uint8_t first_0xbc20b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x80, 0x00, 0x00, 0x00, 0x8a, 0x41};
REWRITE("RepeatsZZZZB::ShapeShown", 0xbc20b0, first_0xbc20b0, (&shape_shown), &g_repeats_zzzzb);
static const uint8_t first_0x54f9e0[] = {0x6a, 0xff, 0x68, 0x31, 0xd8, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::SoundWanted", 0x54f9e0, first_0x54f9e0, (&sound_wanted), &g_repeats_zzzzb);
static const uint8_t first_0x670230[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x40, 0x80, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZB::SavePathShown", 0x670230, first_0x670230, (&save_path_shown), &g_repeats_zzzzb);
static const uint8_t first_0x753630[] = {0x6a, 0xff, 0x68, 0xab, 0xfb, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::BillboardPut", 0x753630, first_0x753630, (&billboard_put), &g_repeats_zzzzb);
static const uint8_t first_0x51b430[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0xf4, 0x00, 0x00, 0x00, 0x33};
REWRITE("RepeatsZZZZB::CarLightsSet", 0x51b430, first_0x51b430, (&car_lights_set), &g_repeats_zzzzb);
static const uint8_t first_0x72d750[] = {0x6a, 0xff, 0x68, 0x83, 0xc6, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::PathPieceEnded", 0x72d750, first_0x72d750, (&path_piece_ended), &g_repeats_zzzzb);
static const uint8_t first_0x9ed500[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x88, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZB::FlightGoesOn", 0x9ed500, first_0x9ed500, (&flight_goes_on), &g_repeats_zzzzb);
static const uint8_t first_0x7afad0[] = {0x6a, 0xff, 0x68, 0xb4, 0x6b, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::LandCameraBegun", 0x7afad0, first_0x7afad0, (&land_camera_begun), &g_repeats_zzzzb);
static const uint8_t first_0xb1fb50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x8c, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsZZZZB::AnimalPutThere", 0xb1fb50, first_0xb1fb50, (&animal_put_there), &g_repeats_zzzzb);
static const uint8_t first_0xaf26f0[] = {0x6a, 0xff, 0x68, 0xec, 0xd9, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::CardIsAbout", 0xaf26f0, first_0xaf26f0, (&card_is_about), &g_repeats_zzzzb);
static const uint8_t first_0xabd620[] = {0x51, 0x8b, 0x44, 0x24, 0x08, 0x8b, 0x54, 0x24, 0x10, 0x55, 0x57, 0x8b, 0xe9, 0x33};
REWRITE("RepeatsZZZZB::WaterWorth", 0xabd620, first_0xabd620, (&water_worth), &g_repeats_zzzzb);
static const uint8_t first_0x940ea0[] = {0x6a, 0xff, 0x68, 0x6b, 0xab, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::WaterFilesOpened", 0x940ea0, first_0x940ea0, (&water_files_opened), &g_repeats_zzzzb);
static const uint8_t first_0x5a7ea0[] = {0x51, 0x53, 0x57, 0x8b, 0xf9, 0x8d, 0x8f, 0xf0, 0x03, 0x00, 0x00, 0xe8, 0xe0, 0x2e};
REWRITE("RepeatsZZZZB::TrainPutBack", 0x5a7ea0, first_0x5a7ea0, (&train_put_back), &g_repeats_zzzzb);
static const uint8_t first_0x43eb90[] = {0x6a, 0xff, 0x68, 0xb1, 0x8f, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::GameBegun", 0x43eb90, first_0x43eb90, (&game_begun), &g_repeats_zzzzb);
static const uint8_t first_0x53be10[] = {0x6a, 0xff, 0x68, 0xcb, 0xbb, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::ButtonDoes", 0x53be10, first_0x53be10, (&button_does), &g_repeats_zzzzb);
static const uint8_t first_0x444b10[] = {0x6a, 0xff, 0x68, 0xcb, 0x9b, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::DateSaid", 0x444b10, first_0x444b10, (&date_said), &g_repeats_zzzzb);
static const uint8_t first_0x7bbe50[] = {0x81, 0xec, 0x0c, 0x04, 0x00, 0x00, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47};
REWRITE("RepeatsZZZZB::GroundKindAny", 0x7bbe50, first_0x7bbe50, (&ground_kind_any), &g_repeats_zzzzb);
static const uint8_t first_0xc37290[] = {0x6a, 0xff, 0x68, 0x83, 0x0c, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::FileFromStore", 0xc37290, first_0xc37290, (&file_from_store), &g_repeats_zzzzb);
static const uint8_t first_0xc6adb0[] = {0x6a, 0xff, 0x68, 0x4c, 0x2f, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::ColumnsBegun", 0xc6adb0, first_0xc6adb0, (&columns_begun), &g_repeats_zzzzb);
static const uint8_t first_0x8b5ac0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x50, 0x8d, 0x04, 0x24, 0x81, 0xc1};
REWRITE("RepeatsZZZZB::WayFrom", 0x8b5ac0, first_0x8b5ac0, (&way_from), &g_repeats_zzzzb);
static const uint8_t first_0x4ad000[] = {0x6a, 0xff, 0x68, 0x83, 0x14, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::VisitorTells", 0x4ad000, first_0x4ad000, (&visitor_tells), &g_repeats_zzzzb);
static const uint8_t first_0xc6ba50[] = {0x6a, 0xff, 0x68, 0xd0, 0x31, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::TitledBegun", 0xc6ba50, first_0xc6ba50, (&titled_begun), &g_repeats_zzzzb);
static const uint8_t first_0x48ebc0[] = {0x6a, 0xff, 0x68, 0x2e, 0xec, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZB::ButtonSays", 0x48ebc0, first_0x48ebc0, (&button_says), &g_repeats_zzzzb);
static const uint8_t first_0x9d4140[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x6e, 0x4d, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZB::EffectFileFound", 0x9d4140, first_0x9d4140, (&effect_file_found), &g_repeats_zzzzb);
