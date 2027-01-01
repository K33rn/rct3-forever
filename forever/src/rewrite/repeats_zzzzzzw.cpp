// A text shown with what does not fit left out, what a guest thinks of an animal, where a line of track may be built on and what stands there, an
// animal that looks for somewhere to go, the stamps of a passport, the window that brings tracks in (tested by tools/equiv/tests/repeats_zzzzzzw.inc).
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzw;

void laid(void *window, void *on, Exact left, Exact top, Exact right, Exact bottom) {   // on another one, by its corner
    enum : uint32_t { BY_ITS_CORNER = 6 };
    const Rect to = {kept(left), kept(top), kept(right), kept(bottom)};
    tell(0x6b1640, window, (uint32_t)BY_ITS_CORNER, on, &to);
}
template <class F> void text_as(Block &text, void *from, uint32_t slot, F also) {   // a text made what another thing says, by one of its slots
    Text said;
    text_shared(text, *ask<const Block *>(from, slot, &said.block));
    also();
}
void text_as(Block &text, void *from, uint32_t slot) { text_as(text, from, slot, [] {}); }

// ---- 0x6a9ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall text_shown(uint8_t *self) {   // a label: shortened, its whole text then shown when it is pointed at
    g_repeats_zzzzzzw++;
    enum : uint32_t { OVER = 0x3c, ROOM_RIGHT = 0x8c, ROOM_TOP = 0x90, TAKES = 0x94, CLEAR = 0xc4, WHOLE = 0xd4, HAD_HELP = 0xd8, IS_SHORT = 0xd9, STYLE = 0xdc, COLOUR = 0xe0, SHADES = 0xe4, FONT = 0xf4, IN_X = 0x108, IN_Y = 0x10c, TEXT = 0x110 };
    enum Style : uint32_t { HAS_LINES = 8, HELP = 0x18, WITH_SHADOW = 0x40, IS_HELPED = 0x200, NOT_SHORTENED = 0x400 };
    enum : uint32_t { SIZE = 0x20, WHAT_HELPS = 0x30, SAYS = 0xf4, IN_COLOUR = 0xf8, BLACK = 0xff000000 };
    of(0x6ace50, self);
    Block &text = in<Block>(self, TEXT), &whole_text = in<Block>(self, WHOLE);
    text_as(text, self, SAYS);
    if (!(in(self, STYLE) & HAS_LINES)) {
        float size[2];
        ask(self, SIZE, size);
        if (size[0] > wide(self)) {
            if (in(self, STYLE) & IS_HELPED) {
                if (!self[IS_SHORT]) {
                    self[IS_SHORT] = 1;
                    text_as(whole_text, self, WHAT_HELPS);
                    self[HAD_HELP] = (in(self, STYLE) & HELP) != 0;
                }
                tell(0x6ae070, self, &text);
                in(self, TAKES) &= ~HELP;
            }
            if (!(in(self, STYLE) & NOT_SHORTENED)) {
                const uint32_t font = in(self, FONT);
                void *const writer = writer_there();
                Text shorter;
                text_shared(text, *tell<const Block *>(0x69a000, writer, &shorter.block, &text, font, kept(wide(self)), self + SHADES));
            }
        } else if (self[IS_SHORT]) {
            tell(0x6ae070, self, &whole_text);
            if (!self[HAD_HELP]) in(self, TAKES) |= HELP;
            let_go(whole_text);
            whole_text = wide_text("");
            self[IS_SHORT] = 0;
        }
    }
    if (!text->length) return;
    uint32_t given;
    const uint32_t colour = *ask<const uint32_t *>(self, IN_COLOUR, &given);
    in(self, COLOUR) = colour;
    const float own = in<float>(self, CLEAR);
    const Exact clear = in(self, OVER) ? of<Exact>(0x484c70, in<void *>(self, OVER)) * own : (Exact)own;
    const Exact seen = clear * (int32_t)(colour >> 24) * 0.00392156886f;
    const uint32_t with = (uint32_t)whole(255.0f * seen) << 24 | (colour & 0xffffff), black = BLACK;
    void *const writer = writer_there();
    const uint32_t style = in(self, STYLE), across = (style & 6) == 2 ? 1 : (style & 6) == 4 ? 2 : 0, down = (style & 0x30) == 0x10 ? 1 : (style & 0x30) == 0x20 ? 2 : 0;
    const uint32_t lines = style >> 3 & 1, ends = style >> 7 & 3;
    Rect where = {in<float>(self, IN_X), in<float>(self, IN_Y), 0, kept((Exact)kept(high(self)) - in<float>(self, IN_Y))};
    const Exact right = wide(self) - in<float>(self, IN_X);
    where.right = kept(lines ? right : right - in<float>(self, ROOM_RIGHT));
    if (in<float>(self, ROOM_TOP) > 0) where.top = kept((Exact)where.top - in<float>(self, ROOM_TOP));
    const auto written = [&](const uint32_t &colour_of_it) {
        tell(0x695220, writer, &where, &text, &colour_of_it, in(self, FONT), in(self, SHADES + 4), in(self, SHADES), across, down, lines, ends);
    };
    if (style & WITH_SHADOW) {
        where.left = kept((Exact)where.left + 1.0f), where.top = kept((Exact)where.top - 1.0f);
        written(black);
        where.right = kept((Exact)where.right - 1.0f), where.bottom = kept((Exact)where.bottom + 1.0f);
        where.left = kept((Exact)where.left - 1.0f), where.top = kept((Exact)where.top + 1.0f);
    }
    written(with);
}

// ---- 0x761b30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall thought_of_animal(uint8_t *self, uint8_t *animal) {   // the first one that a guest has not had yet
    g_repeats_zzzzzzw++;
    enum : uint32_t { AGE = 0x120, THOUGHTS = 0x278, CAME = 0x534, NOW = 0x48, AREAS = 0x491140, GROUP = 0x48 };
    enum Animal : uint32_t { MANY_YOUNG = 0xdc, IS_SHUT_IN = 0xfc, HEALTH = 0x130, GLADNESS = 0x134, HUNGER = 0x160, THIRST = 0x164, BORN = 0x1cc, LIKED = 0x234 };
    enum : uint32_t { NAMES = 0x24, OBJECTS = 4, KIND_OF_PART = 0x13ce834, ONE_KIND = 0x1304f10, OTHER_KIND = 0x12fd730 };
    enum Thought : uint32_t {
        IS_ILL = 0xca, RARE = 0xd7 /* or */, SAD = 0xd5, SHUT_IN = 0xd8, NOT_SHUT_IN = 0xd9, FINE_A = 0xda, FINE_B = 0xdb, IS_WELL = 0xde, HAS_PART = 0xe0, POOR_AREA = 0xe1, GOOD_AREA = 0xe2, FINE_C = 0xe3, WITH_OTHERS = 0xe4,
        IS_THIRSTY = 0xf8, IS_HUNGRY = 0xf9, NEWLY_BORN = 0xfa, LIKES_IT = 0xfe, LIKES_PANDAS = 0xff
    };
    enum : uint8_t { CHILD = 3 };
    const Exact now = in<float>(times(), NOW);
    const float born = in<float>(animal, BORN);
    if (now - born < 15.0f && now - in<float>(self, CAME) > 15.0f) return NEWLY_BORN + (self[AGE] == CHILD);
    const auto had = [self](uint32_t which) { return tell<uint8_t>(0x49b610, self + THOUGHTS, which, 0u) != 0; };
    uint32_t thought = 0;
    bool is_any = false;   // (one that was had is asked about again)
    const auto thinks = [&](uint32_t which) { thought = which, is_any = true; };
    const auto is_new = [&] { return !had(thought) && is_any; };
    if (luck() < 0.100000001f) {
        const float hunger = in<float>(animal, HUNGER), thirst = in<float>(animal, THIRST);
        if (hunger > 0.300000012f && hunger > thirst) thinks(IS_HUNGRY);
        else if (thirst > 0.400000006f) thinks(IS_THIRSTY);
        if (is_new()) return thought;
    }
    if (luck() < 0.300000012f) {
        const Exact health = (Exact)in<float>(animal, HEALTH) * 100.0f;
        if (health > 80.0f) thinks(IS_WELL);
        else if (health < 30.0f) thinks(IS_ILL);
        if (is_new()) return thought;
    }
    if (luck() < 0.300000012f) {
        void *const areas = called<void *>(AREAS);
        const int32_t area = tell<int32_t>(0xb9aae0, areas, animal);
        if (area >= 0) {
            const Exact good = tell<Exact>(0xb9ab80, areas, area);
            if (good < 0.449999988f) thinks(POOR_AREA);
            else if (good > 0.800000012f) thinks(GOOD_AREA);
            if (is_new()) return thought;
        }
    }
    if (luck() < 0.5f) {
        Text name;
        ask(of<void *>(0xb44e10, animal), NAMES, &name.block);
        const auto is_named = [&name](uint32_t as) {
            const Text other_name(wide_or_none(at<const uint16_t *>(as)));
            return is_same(name, other_name);
        };
        if (is_named(ONE_KIND) || is_named(OTHER_KIND)) thinks(RARE);
        if (is_new()) return thought;
    }
    if (luck() < 0.400000006f) {
        if (in<float>(animal, GLADNESS) < 0.300000012f) thinks(SAD);
        if (is_new()) return thought;
    }
    if (luck() < 0.400000006f) {
        struct Parts { uint32_t unknown[5]; const uint8_t *const *all; int32_t many; };
        void *const kind = of<void *>(0xb44e10, animal), *const last = of<void *>(0xb44e80, animal);
        const auto has_part = [kind] {
            const Parts *const parts = kind ? ask<const Parts *>(kind, OBJECTS) : nullptr;
            const int32_t which = at<int32_t>(KIND_OF_PART);
            const uint8_t *const part = parts && which < parts->many ? parts->all[which] : nullptr;
            return part && *(const uint32_t *)(part + 0x10) + (uint32_t)(uintptr_t)kind != 0;
        };
        if (has_part() || of(0x7584d0, last)) thinks(HAS_PART);
        if (is_new()) return thought;
    }
    if (!animal[IS_SHUT_IN] && luck() < 0.5f) {
        const uint32_t which = luck() < 0.5f ? NOT_SHUT_IN : SHUT_IN;
        if (!had(which)) return which;
    }
    if (in<int32_t>(animal, LIKED) > 0 && luck() < 0.5f) {
        uint32_t which;
        {
            const char *const letters = in<const char *>(of<void *>(0xb44ef0, animal), 4);
            const Text name(letters ? wide_text(letters) : no_wide_text());
            Text lower;
            const Block *const its = ((const Block *(__fastcall *)(Block *, const Block *))0xcd27d0)(&lower.block, &name.block);
            which = same_text(*its, "panda") ? LIKES_PANDAS : LIKES_IT;
        }
        if (!had(which)) return which;
    }
    if (luck() < 0.200000003f && in<int32_t>(of<void *>(0x758b10, self), GROUP) > 1) return WITH_OTHERS;
    const float most = kept((Exact)in<int32_t>(animal, MANY_YOUNG) * 0.0500000007f);
    static constexpr uint32_t FINE[] = {FINE_B, FINE_C, FINE_A};
    return luck() < most ? FINE[any() % 2] : FINE[any() % 3];
}

// ---- 0x5dbd70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct TrackRoom { uint8_t room[0x20]; TrackRoom() { of(0x80b630, this); } TrackRoom(const TrackRoom &) = delete; ~TrackRoom() { of(0x80ba80, this); } };
void __thiscall track_joined(uint8_t *self, void *from, void *to, uint32_t how) {   // each of its pieces: with what stands where it goes, and the walls at its edges
    g_repeats_zzzzzzw++;
    enum : uint32_t { PARTS = 0x40, ITS_BOX = 0x1c, TURNED = 0x24, KIND = 0x94, RIDE_AT = 0x50, FIRST = 0x6c, BEFORE = 0x158, STRETCHES = 0x110, MANY = 0x118, FIRST_ROW = 0x120, HAS_WALLS = 0x13c, WALLS = 0x13cdfe4 };
    struct Kind { uint32_t unknown[4]; uint32_t family, unknown14, flags, unknown1c[0x12], special; };
    enum : uint32_t { A_TRACK = 3, MAY_JOIN = 0x40, NOT_THIS = 7, ITS_KINDS = 0xf, ON_WALLS = 4 };
    struct Stretch { uint32_t unknown; float from; uint32_t more[2]; float to; uint32_t rest[7]; };
    struct Item { uint8_t room[0xe0]; };
    struct Items { uint32_t unknown[0x10]; Item *all; int32_t many; };
    struct Stands { uint8_t unknown[0x40], parts[0x24]; uint32_t x, z, y; };
    struct Box { int32_t x0, z0, x1, z1, height, more; };
    enum Edge : uint32_t { LEFT = 1, RIGHT = 4, FRONT = 8, BACK = 2 };
    void *const ride = of<void *>(0x59acc0, of<void *>(0x5d4870, self));
    const int32_t ground = in<int32_t>(in<void *>(ride, 0x6f4), 0x3c);
    Items &its_from = *(Items *)from, &its_to = *(Items *)to;
    for (uint8_t *piece = of<uint8_t *>(0x5d4fd0, self); piece;) {
        uint8_t *const parts = piece + PARTS;
        ask(parts, KIND);
        uint32_t is_ahead = 0, is_behind = 0;
        const Kind &kind = *ask<const Kind *>(parts, KIND);
        if ((kind.family == A_TRACK || kind.flags & MAY_JOIN) && kind.special != NOT_THIS) {
            TrackRoom built, kept_free;
            tell(0x5ca360, piece, 1u, &built);
            tell(0x5ca360, piece, 0u, &kept_free);
            Box box;
            of(0x843900, &box);
            ask(parts, ITS_BOX, &box);
            const float along = kept(tell<Exact>(0x5bd760, piece, 1u));
            int32_t which = 0;
            for (; which < in<int32_t>(self, MANY); which++) {
                const Stretch &one = in<const Stretch *>(self, STRETCHES)[which];
                const float begins = one.from, ends = one.to;
                if (begins < ends ? begins < along && along < ends : of<uint8_t>(0x5d97a0, self) && (begins < along || along < ends)) break;   // (round its end)
            }
            Item *const row = its_to.all + (which + in<int32_t>(self, FIRST_ROW));
            const auto seen = [&](bool is) { (is ? is_ahead : is_behind) = 1; return is; };
            struct Way { float across, along; };
            const auto way = [piece] {   // the one that the piece goes
                alignas(16) uint32_t room[16];
                const float *const all = tell<const float *>(0x5c07f0, piece, room, 1u);
                return Way{all[8], all[10]};
            };
            const auto goes = [&way](uint32_t turned) {   // (to the side that the thing there is turned to)
                const Way its = way();
                return turned == 0 ? its.along < 0 : turned == 1 ? its.across < 0 : turned == 2 ? its.along > 0 : turned == 3 && its.across > 0;
            };
            const auto joins = [&](TrackRoom &room, Item *one, uint32_t finds, uint32_t put, uint32_t known, bool asks_again) {
                if (of(finds, row)) return;
                Stands *const it = of<Stands *>(finds, one);
                if (!it) return;
                uint32_t y = it->y, turned = ask(it->parts, TURNED), cost;
                const uint32_t turned_was = turned;
                Box its;
                of(0x843900, &its);
                ask(it->parts, ITS_BOX, &its);
                if (!tell<uint8_t>(0x80b6b0, &room, it->x, it->z, &y, turned_was, &turned, &its, (uint32_t)ITS_KINDS, &cost, 0u)) return;
                if (y != it->y || turned != ask(it->parts, TURNED)) return;
                const bool is = seen(goes(asks_again ? ask(it->parts, TURNED) : turned));
                tell(put, row, one);
                tell(known, row, piece, (uint32_t)is);
            };
            for (int32_t i = 0; i < its_from.many; i++) {
                Item *const one = its_from.all + i;
                joins(built, one, 0x558f80, 0x55a280, 0x55add0, false);
                joins(kept_free, one, 0x559040, 0x55a530, 0x55ae80, true);
            }
            void *const its_ride = of<void *>(0x59acc0, other<RIDE>(self, RIDE_AT));
            if (ask<uint8_t>(its_ride, HAS_WALLS)) {
                const int32_t level = box.height + ground;
                if (void *const squares = tell<void *>(0xa9f090, at<void *>(WALLS), level)) {
                    const auto wall = [&](int32_t x, int32_t z, uint32_t edge, float Way::*side, bool is_more) {
                        if (!(tell(0xabc6d0, squares, x, z) & edge)) return;
                        if (!tell(0xa9f450, at<void *>(WALLS), x, z, edge, level, (uint32_t)ON_WALLS)) return;
                        tell(0x557dc0, row, x, z, edge, level);
                        const float its = way().*side;
                        seen(is_more ? its > 0 : its < 0);
                    };
                    for (int32_t z = box.z0; z <= box.z1; z++) {
                        wall(box.x0, z, LEFT, &Way::along, true);
                        wall(box.x1, z, RIGHT, &Way::along, false);
                    }
                    for (int32_t x = box.x0; x <= box.x1; x++) {
                        wall(x, box.z0, FRONT, &Way::across, false);
                        wall(x, box.z1, BACK, &Way::across, true);
                    }
                }
            }
        }
        tell(0x5cbe30, piece, is_ahead, is_behind, how);
        piece = other<PIECE>(piece, BEFORE);
        if (piece && piece == other<PIECE>(self, FIRST)) break;
    }
}

// ---- 0xb31c90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *finder_of_ways() {
    enum : uint32_t { FINDER = 0x13d0038 };
    void *const its = at<void *>(FINDER);
    return its ? its : called<void *>(0xb79110);
}
struct Referred {   // a reference to a thing of a kind, or to none yet
    uint32_t room[0x1c];
    Referred() {}
    Referred(const Referred &) = delete;
    ~Referred() { of(0x40f730, this); }
};
void *__fastcall animal_goes_to(uint32_t what, uint8_t *animal) {   // the nearest thing that it may use, and that it can get to
    g_repeats_zzzzzzw++;
    enum : uint32_t { AREAS = 0x491140, THINGS = 0x13d01e8, PARK_HEARS = 0x1306c68, SAYS = 0xe0, NOTHING_FOR_IT = 0xea, GLADNESS = 0x134, WAITED = 0x258, STANDS = 0x50, WHERE = 0x14, TO = 0x14, FROM = 0x18, FOR_SIZE = 0x1c, FINDS = 4, MOST_STEPS = 0x32 };
    enum What : uint32_t { FIRST = 1, SECOND, THIRD, ANY_OF_THEM, LAST };
    enum : uint32_t { HOW_MANY = 0x78, WHAT = 0x7c, WITH = 0x80, PART = 0xa0, THEN = 0x110, REFERENCE = 0x14 };
    void *const kind = of<void *>(0xb44ef0, animal);
    const int32_t area = tell<int32_t>(0xb9aae0, called<void *>(AREAS), animal);
    if (area < 0) return nullptr;
    const auto after = [&](void *one) { return tell<uint8_t *>(0xb91550, at<void *>(THINGS), kind, area, one); };
    uint8_t *one = after(nullptr);
    if (!one) {
        if (!at(PARK_HEARS))
            if (void *const room = memory(0x58)) tell(0x7a70a0, room, 0u, 0u, 0u);
        if (void *const hears = of<void *>(0x7a66b0, at<void *>(PARK_HEARS)))
            call_in_place(in(in<void *>(hears, 0), SAYS), hears, 4 + 2 * REFERENCE, [](uint8_t *given, void *about) {
                of(0x42e030, given + 4 + REFERENCE);
                tell(0x40f6e0, given + 4, about);
                in(given, 0) = NOTHING_FOR_IT;
            }, animal);
        return nullptr;
    }
    const uint32_t part = what == FIRST ? 0 : what == SECOND ? 1 : 2;
    const bool has_part = what - FIRST < LAST && what != ANY_OF_THEM;
    const Place from = in<Place>(of<void *>(0xb448b0, animal), 0x30);
    uint8_t *best = nullptr;
    float nearest = 0;
    uint32_t is_taken = 0, best_taken = 3, many_taken = 0;   // (three: none yet)
    for (; one; one = after(one)) {
        Place its;
        ask(one + STANDS, WHERE, &its, 0u);
        const Exact z = (Exact)its.z - from.z, y = (Exact)its.y - from.y, x = (Exact)its.x - from.x;
        const float away = kept(root(squared<12>(x, y, z)));
        if (best && !(nearest > away && luck() < 0.600000024f) && !best_taken) continue;
        if (!of<uint8_t>(0xb88260, one)) continue;
        if (!(has_part && tell<uint8_t>(0xb8bc50, one, part, &is_taken)) && is_taken == 1) many_taken++;
        if (!best_taken && is_taken) continue;
        nearest = away, best = one, best_taken = is_taken;
    }
    if (best_taken) {   // (nothing is free)
        if (what == FIRST && in<float>(animal, GLADNESS) < 0.400000006f) of(many_taken ? 0xb39150 : 0xb39040, animal);
        return nullptr;
    }
    if (!best) return nullptr;
    Referred stroke;
    of(0x73d7f0, &stroke);
    uint32_t unknown;
    if (has_part) tell(0xb8dbd0, best, part, animal, &stroke, &unknown);
    struct Hit { uint32_t unknown[8]; uint8_t is, unknown21[0x2b]; uint32_t length, unknown50[3], all, many; void *self; } hit;
    hit.self = &hit, hit.is = 0, hit.length = NO_NUMBER, hit.all = 0, hit.many = 0;
    void *const way = tell<void *>(0xb856e0, best, &stroke);
    const uint8_t *const body = of<const uint8_t *>(0xb87eb0, best);
    Matrix pose;
    memcpy(&pose, body + 0x60, sizeof pose);
    if (!way) return nullptr;
    struct Spot { float x, y, z; uint32_t none; };
    alignas(16) Spot begins;
    alignas(16) uint32_t ahead[4], turned[16];
    begins.none = NO_NUMBER, ahead[3] = NO_NUMBER;
    tell(0xbcc740, way, 0u, &begins, ahead, 0u, 0u);
    turned[3] = turned[7] = turned[11] = NO_NUMBER;
    tell(0xbed6e0, turned, 0x10f2ea0u, ahead);
    alignas(16) Spot to;
    const auto placed = [&](uint32_t i) { return kept(summed<21>((Exact)pose[i] * begins.x, (Exact)pose[4 + i] * begins.y, (Exact)pose[8 + i] * begins.z) + pose[12 + i]); };
    to.z = placed(2), to.y = placed(1), to.x = placed(0);
    ask(finder_of_ways(), TO, &to);
    void *finder = finder_of_ways();
    ask(finder, FROM, tell<const void *>(0xb354d0, animal, &to));
    finder = finder_of_ways();
    ask(finder, FOR_SIZE, kept(of<Exact>(0xb16d60, in<void *>(of<void *>(0xb44910, animal), 0xe4))));
    uint8_t *const grid = grid_there();
    struct { uint8_t across, along; } square;
    tell(0x8bcc90, grid, from.x, from.z, &square.across, &square.along);
    if (!ask<uint8_t>(finder_of_ways(), FINDS, (uint32_t)square.across, (uint32_t)square.along, (uint32_t)MOST_STEPS, &hit)) {
        tell(0xb8be80, best, animal);
        return nullptr;
    }
    uint8_t *const made = (uint8_t *)made_new(0x130, 0xb30f30, 0u, 0u, 0u);
    in(made, WHAT) = what;
    {
        Referred its;
        tell(0x73ec20, &its, best);
        tell(0x73e100, made + WITH, &its);
    }
    tell(0x73e520, made + PART, &stroke);
    in(made, HOW_MANY) = 1;
    {
        Referred its;
        tell(0xb1bbc0, &its, 0u);
        tell(0xb1b930, made + THEN, &its);
    }
    if (what == FIRST) in(animal, WAITED) = in(animal, WAITED + 4) = 0;
    return made;
}

// ---- 0x64b660 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall stamps_shown(uint8_t *self) {   // two in each row, and what to do for the gift
    g_repeats_zzzzzzw++;
    enum : uint32_t { BOOK = 0xe0, SHOWN = 0xe8, MANY = 0xec, PAGE = 0xf0, STAMPS = 0x538, POSTS = 0x10ec998, TEXT = 0x114, SAYS = 0xf4, SHADES = 0xe4, ITS_FONT = 0xec };
    enum : uint32_t { FONT = 0x13037d8, SMALL_FONT = 0x1304744, SHADE = 0x1302bd8, SMALL_SHADE = 0x12fec4c, WRITTEN_IN = FONT + 8 };
    enum : int32_t { ACROSS = 2, MOST_ROWS = 5 };
    struct Stamp { uint32_t unknown[5], colour; float right, down; };
    struct Stamps { const Stamp *all; int32_t many; uint8_t is_given; };
    const auto shown_ones = [self]() -> void **& { return in<void **>(self, SHOWN); };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        deleted(shown_ones()[i]);
        shown_ones()[i] = nullptr;
    }
    const Stamps &stamps = in<const Stamps>(in<uint8_t *>(self, BOOK), STAMPS);
    const int32_t many = stamps.many;
    if (shown_ones()) {
        freed(shown_ones());
        shown_ones() = nullptr;
    }
    if (many) shown_ones() = (void **)room_for_many((uint32_t)many * 4);
    in<int32_t>(self, MANY) = many;
    const auto page = [self] { return in<uint8_t *>(self, PAGE); };
    constexpr float EDGE = 15;
    const float each_high = kept((wide(self) - 30.0f - EDGE) * 0.200000003f), each_wide = kept(((Exact)in<float>(page(), Y0) - EDGE) * 0.5f);
    const float room_high = kept((Exact)each_high + EDGE), room_wide = kept((Exact)each_wide + EDGE);
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const int32_t column = i % ACROSS, row = i / ACROSS;
        if (row >= MOST_ROWS) continue;
        if (void *const room = memory(0xd4)) {
            const Picture picture(0xf4c0b0);
            shown_ones()[i] = tell<void *>(0x69a280, room, 0u, 0u, &picture, 1u);
        } else shown_ones()[i] = nullptr;
        tell(0x6ad0b0, shown_ones()[i], stamps.all[i].colour);
        void *const one = shown_ones()[i];
        const Stamp &its = stamps.all[i];
        const Exact left = (room_high - wide(one)) * its.right + (Exact)row * each_high, top = (room_wide - high(one)) * its.down + (Exact)(1 - column) * each_wide;
        const float its_high = kept(high(one));
        laid(one, self, left, top, wide(one) + left, (Exact)its_high + top);
    }
    const auto posts = [] {
        const Row *const first = at<const Row *>(POSTS);
        return first->next && first ? first->its : nullptr;
    };
    const auto says = [&page](const Text &text) { text_shared(in<Block>(page(), TEXT), text.block); };
    const auto says_the = [&says](const char *name) {
        const GameTextRef found(name);
        const Text text(words_of(found));
        says(text);
    };
    if (!posts()) says_the("Passport_PlacePostsToGetStamps");
    else if (stamps.is_given) says_the("Passport_AlreadyGotGift");
    else {
        Text text;
        {
            const GameTextRef found("Passport_NeedXMoreStampsToGetGift");
            text.block = words_of(found);
        }
        const auto put = [&text](const Text &mark, const Block *what) { ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&text.block, &mark.block, what); };
        {
            const int32_t so_far = stamps.many, more = of<int32_t>(0x46c1c0, posts()) - so_far;
            const Text mark(wide_text("%NUMBER%"));
            Text number;
            put(mark, numbered(&number.block, more < 0 ? 0 : more));
        }
        {
            const Text mark(wide_text("%GIFT%"));
            Text gift;
            put(mark, tell<const Block *>(0xa290d0, of<void *>(0x46d850, posts()), &gift.block));
        }
        says(text);
    }
    float size[2];
    {
        Text text;
        const Block *const its = ask<const Block *>(page(), SAYS, &text.block);
        const uint32_t shade = at(SHADE), font = at(WRITTEN_IN);
        uint8_t *const on = page();
        tell(0x692710, writer_there(), size, its, font, shade, shade, kept(wide(on)));
    }
    const bool is_small = high(page()) < size[1];
    tell(0xbd14e0, page() + ITS_FONT, is_small ? (uint32_t)SMALL_FONT : (uint32_t)FONT);
    const uint32_t shade = at(is_small ? SMALL_SHADE : SHADE);
    in(page(), SHADES) = in(page(), SHADES + 4) = shade;
}

// ---- 0xa3a120 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall tracks_window_made(uint8_t *self, void *over, uint32_t) {   // the window that looks for tracks to bring in, on any of the drives
    g_repeats_zzzzzzw++;
    enum : uint32_t { MAIN = 0x13428c4, HEARS = 0x154, EVENT = 0x1400128, HEARD_WITH = 0x10ec9e8, GIVEN = 0x15c, BAR = 0x178, TEXT_LINE = 0x17c, TEXT_IN = 0x180, DRIVES = 0x184, TEXT_SHOWN = 0x194 };
    enum : uint32_t { LEFT = 0x10f2088, TOP = 0x10f208c, SEARCHES = 0x13038dc, HELP = 0x9c, TAKES = 0x94, LIST = 0x104, ITS_TEXTS = 0x1c8, CLOSER = 0x108, PICTURE = 0x138, GET_DRIVES = 0xf26154 };
    struct Told { uint32_t room[7]; Told() {} Told(const Told &) = delete; ~Told() { of(0xbec5e0, this); } };
    void *const given_over = over ? over : at<void *>(MAIN);
    tell(0x676320, self, given_over, 0u, 0u, 0u, wide_text(""), 0u, 0u);
    tell(0xcd2b30, self + HEARS, at(HEARD_WITH));
    static constexpr uint32_t TABLES[][2] = {{0, 0xf89f88}, {4, 0xf89f70}, {0xd4, 0xf89f6c}, {0xe8, 0xf89f58}, {HEARS, 0xf89f50}};
    tables_set(self, TABLES);
    struct Rows { void *first; uint32_t many, now; void *none, *self; uint32_t last; } &rows = in<Rows>(self, GIVEN);
    rows = {&rows.none, 0, 0, nullptr, &rows, 0};
    static constexpr uint32_t NOTHING_YET[] = {0x174, 0x18c, 0x190, 0x194, 0x198, 0x19c, 0x1a0};
    for (const uint32_t where : NOTHING_YET) in(self, where) = 0;
    self[0x188] = 0, self[0x189] = 1;
    uint8_t *const maker = over ? (uint8_t *)over : at<uint8_t *>(MAIN);
    if (!maker[4]) {
        Told told;
        tell(0xbecc10, maker, tell(0xbeca40, &told, (uint32_t)EVENT, (uint32_t)HEARS));
    }
    if (!over) at<uint8_t *>(MAIN)[4] = 1;
    uint32_t its_size[2];
    tell(0x6acda0, self, its_size);

    void *const bar = made_new(0x13c, 0x67be80, 0u, 0u, 0x48d3e6du, 0x100u);
    in<void *>(self, BAR) = bar;
    tell(0x67a8c0, bar, 0x3fbb13b1u);
    tell(0x67a8a0, in<void *>(self, BAR), 0x3f2f286cu);
    tell(0x67a7a0, in<void *>(self, BAR), 1u);
    {
        const Picture view(0xf34b30);
        tell(0x67b4b0, in<void *>(self, BAR), &view, 1u);
    }
    tell(0x67b800, in<void *>(self, BAR), at(SEARCHES), 1u);
    {
        const GameTextRef help("TrackImporter_SearchForTracks_TT");
        tell(0xbd14e0, in<uint8_t *>(self, BAR) + HELP, &help);
    }
    const auto left = [] { return (Exact)at<float>(LEFT); };
    const auto top = [] { return (Exact)at<float>(TOP); };
    {
        void *const its = in<void *>(self, BAR);
        const Exact x = left() + 10.0f, y = top() + 20.0f;
        laid(its, self, x, y, wide(its) + x, (Exact)kept(high(its)) + y);
    }

    uint8_t *const line = (uint8_t *)made_new(0x110, 0x6a3540, 0u, 0u, 0u, 0u);
    in<void *>(self, TEXT_LINE) = line;
    in(line, 0x104) = 0xff7f7f7f, in(line, 0x108) = 0xff4c66ff;
    laid(line, self, left() + 60.0f, top() + 2.0f, left() + 60.0f + 160.0f, top() + 2.0f + 8.0f);
    tell(0x6a2b80, in<void *>(self, TEXT_LINE), 0u, 1.0f);
    tell(0x6a3120, in<void *>(self, TEXT_LINE), self + TEXT_SHOWN);

    if (void *const room = memory(0x130)) {
        const GameTextRef nothing("");
        in<void *>(self, TEXT_IN) = tell<void *>(0x6ab4e0, room, 0u, 0u, &nothing, 8u);
    } else in<void *>(self, TEXT_IN) = nullptr;
    {
        const Exact x = left() + 60.0f;
        const float y = kept(top() + 10.0f);
        laid(in<void *>(self, TEXT_IN), self, x, y, wide(self) - x - 40.0f + x, (Exact)y + 32.0f);
    }
    in(in<void *>(self, TEXT_IN), TAKES) |= 0x18;

    in<void *>(self, DRIVES) = made_new(0x578, 0x69f710, 0u, 0u);
    const auto drives = [self] { return in<uint8_t *>(self, DRIVES) + LIST; };
    const char *const folder = called<const char *>(0xc03a80);
    Text home(folder ? wide_text(folder) : no_wide_text());
    char names[0x400];
    at<uint32_t(__stdcall *)(uint32_t, char *)>(GET_DRIVES)(sizeof names, names);
    uint32_t chosen = 0, many = 0;
    for (const char *name = names; *name; name++, many++) {
        Text drive(wide_text(""));
        for (; *name; name++) {
            Text longer;
            text_shared(drive.block, *tell<const Block *>(0xa39bb0, &drive.block, &longer.block, (uint32_t)(int32_t)*name));
        }
        tell(0x6a0b20, drives(), many + 1);
        uint8_t *const list = drives();
        text_shared(in<Block *>(list, ITS_TEXTS)[many], drive.block);
        of(0x6a0560, list);
        const uint16_t &letter = own_letter(drive.block, 0);
        if (letter == own_letter(home.block, 0)) chosen = many;
    }
    tell(0x6a0040, drives(), chosen);
    laid(in<void *>(self, DRIVES), self, left() + 60.0f, top() + 60.0f, left() + 60.0f + 50.0f, top() + 60.0f + 15.0f);
    hidden(in<void *>(self, CLOSER));
    const Picture picture(0xf3a208);
    in<void *>(self, PICTURE) = picture.its;
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6a9ef0[] = {0x6a, 0xff, 0x68, 0xf9, 0xdc, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZW::TextShown", 0x6a9ef0, first_0x6a9ef0, (&text_shown), &g_repeats_zzzzzzw);
static const uint8_t first_0x761b30[] = {0x6a, 0xff, 0x68, 0x8c, 0x08, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZW::ThoughtOfAnimal", 0x761b30, first_0x761b30, (&thought_of_animal), &g_repeats_zzzzzzw);
static const uint8_t first_0x5dbd70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x16, 0x5a, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZW::TrackJoined", 0x5dbd70, first_0x5dbd70, (&track_joined), &g_repeats_zzzzzzw);
static const uint8_t first_0xb31c90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x66, 0x2e, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZW::AnimalGoesTo", 0xb31c90, first_0xb31c90, (&animal_goes_to), &g_repeats_zzzzzzw);
static const uint8_t first_0x64b660[] = {0x6a, 0xff, 0x68, 0x4e, 0x2f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZW::StampsShown", 0x64b660, first_0x64b660, (&stamps_shown), &g_repeats_zzzzzzw);
static const uint8_t first_0xa3a120[] = {0x6a, 0xff, 0x68, 0x5e, 0xe1, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZW::TracksWindowMade", 0xa3a120, first_0xa3a120, (&tracks_window_made), &g_repeats_zzzzzzw);
