// A picture of a film put in a texture, thunder, a sheet of springs, a thing put where it may go, the times shown, the land made larger at each of its sides, a list in
// order, how water is drawn (tested by tools/equiv/tests/repeats_zzzzzzzj.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzj;

// ---- 0xc199b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// Blue, green and red side by side in one number, each with room above it to go over what it may be and a bit that says it is not below nothing.
struct Side { uint32_t at, over, is_some; };
constexpr Side BLUE = {20, 1u << 28, 1u << 30}, GREEN = {10, 1u << 18, 1u << 19}, RED = {0, 1u << 8, 1u << 9};
uint32_t held_in(uint32_t all, const Side &side) { return !(all & side.is_some) ? 0 : all & side.over ? 0xff : all >> side.at & 0xff; }
uint32_t colour_of(uint32_t all) { return 0xff000000 | held_in(all, RED) << 16 | held_in(all, GREEN) << 8 | held_in(all, BLUE); }
constexpr uint32_t NO_LIGHT = (uint32_t)(-277 - 0x400 & 0x7ff) << 20 | (uint32_t)(135 - 0x200 & 0x3ff) << 10 | (uint32_t)(-223 - 0x200 & 0x3ff);
struct Size { uint32_t wide, high, unknown; };
struct Film {
    uint8_t unknown000[0x160];
    uint8_t *player;
    void *texture;
    const uint8_t *picture;   // (each point's light, then for every four how red and how blue they are)
    uint8_t is_new, unknown16d[3];
    Size size, size_now;
    float left, top, right, bottom;
};
static_assert(offsetof(Film, player) == 0x160 && offsetof(Film, size) == 0x170 && offsetof(Film, size_now) == 0x17c && offsetof(Film, right) == 0x190);
void *__fastcall film_shown(Film *film) {   // (its texture, made anew when the film's size is another)
    g_repeats_zzzzzzzj++;
    enum : uint32_t { HOW = 0x250, HOW_MADE = 0xc, ON_CARD = 0x3c, DOUBLES_ONLY = 2, WIDE = 0x34, HIGH = 0x38, KIND = 0x40, COLOURS = 2, LOCKED = 0x18, UNLOCKED = 0x1c, GONE = 0x4c, TO_WRITE = 2 };
    enum : uint32_t { LIGHT = 0x13e33c0, BLUE_IN_BLUE = 0x13e37c0, BLUE_IN_GREEN = 0x13e3bc0, RED_IN_GREEN = 0x13e3fc0, RED_IN_RED = 0x13e43c0 };
    struct Bits { int32_t across; uint8_t *all; };
    void *&texture = film->texture;
    const auto locked = [&texture] {
        Bits bits;
        ask(texture, LOCKED, &bits, 0u, 0u, (uint32_t)TO_WRITE);
        return bits;
    };
    if (memcmp(&film->size, &film->size_now, sizeof(Size))) {
        if (texture) ask(texture, GONE);
        film->size = film->size_now;
        uint8_t *const how = film->player + HOW;
        uint32_t wide = film->size.wide, high = film->size.high;
        if (how[ON_CARD] & DOUBLES_ONLY) {
            const auto doubled = [](uint32_t least) {
                uint32_t size = 1;
                while (size < least) size <<= 1;
                return size;
            };
            wide = doubled(wide), high = doubled(high);
        }
        texture = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfacb0)(2, wide, high, 1, in(how, HOW_MADE) >> 29 & 1, 1);
        if (texture) {
            const auto part = [&texture](uint32_t of_it, uint32_t which) {
                const float its = kept((Exact)of_it);
                return kept(its / (Exact)ask(texture, which));
            };
            const float down = part(film->size.high, HIGH), across = part(film->size.wide, WIDE);
            film->left = film->top = 0;
            film->right = across, film->bottom = down;
        }
        if (!texture || ask(texture, KIND) != COLOURS) {
            if (texture) ask(texture, GONE);
            texture = nullptr;
            return nullptr;
        }
        const Bits bits = locked();
        if (bits.all)
            for (uint32_t y = 0; y < high; y++) memset(bits.all + y * bits.across, 0, wide * 4);
        ask(texture, UNLOCKED);
    }
    if (!film->is_new) return texture;
    const Bits bits = locked();
    const uint32_t wide = film->size.wide, high = film->size.high;
    const uint8_t *light = film->picture, *red = light + wide * high, *blue = red + (wide >> 1) * (high >> 1);
    uint8_t *to = bits.all + (high - 1) * bits.across;   // (the last row is the first)
    uint32_t *const row = (uint32_t *)room_for_many(wide * 4), *const next_row = (uint32_t *)room_for_many(wide * 4);
    const auto in_table = [](uint32_t table, uint8_t which) { return at<const uint32_t[]>(table)[which]; };
    for (uint32_t y = 0; y < high; y += 2) {
        uint8_t *const next = to - bits.across;
        for (uint32_t x = 0; x < wide; x += 2) {
            const uint8_t its_red = red[x >> 1], its_blue = blue[x >> 1];
            const uint32_t tint = in_table(RED_IN_RED, its_red) - in_table(RED_IN_GREEN, its_red) - in_table(BLUE_IN_GREEN, its_blue) + in_table(BLUE_IN_BLUE, its_blue) + NO_LIGHT;
            const auto lit = [&](uint32_t i) { return colour_of(in_table(LIGHT, light[i]) + tint); };
            row[x] = lit(x), row[x + 1] = lit(x + 1);
            next_row[x] = lit(wide + x), next_row[x + 1] = lit(wide + x + 1);
        }
        memcpy(to, row, wide * 4);
        memcpy(next, next_row, wide * 4);
        to = next - bits.across;
        light += wide * 2, red += wide >> 1, blue += wide >> 1;
    }
    freed(row);
    freed(next_row);
    ask(texture, UNLOCKED);
    film->is_new = 0;
    return texture;
}

// ---- 0x9ea840 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Sound {
    uint32_t unknown00[3];
    uint8_t *settings;
    uint8_t is_begun, is_placed, is_single, is_kept;
    float loud;
    uint32_t kind, unknown1c[5], since, unknown34[4];
    Block name;
};
static_assert(offsetof(Sound, loud) == 0x14 && offsetof(Sound, since) == 0x30 && offsetof(Sound, name) == 0x44);
void __stdcall thunder_heard(int32_t which) {   // one crash, the other, or both
    g_repeats_zzzzzzzj++;
    enum : uint32_t { FIRST = 0x1341944, SECOND = 0x1341984, LOUD = 0x10f0ec8, IS_MUTE = 0x12f0168, KINDS_LOUD = 0x10edd40, ITS_LOUD = 0x58, PLACE = 0x50 };
    const auto made = [](uint32_t sample) { return (Sound *)made_new(0x64, 0x47cee0, 0u, 1u, at(sample), 0u); };
    const auto named = [](Sound *sound, const char *name) {
        const Text its(wide_text(name));
        text_shared(sound->name, its.block);
    };
    const auto loud = [](Sound *sound) {
        const uint32_t kind = sound->kind;
        in(&sound->loud, 0) = at(LOUD);
        in<float>(sound->settings, ITS_LOUD) = at<const uint32_t[]>(IS_MUTE)[kind] ? 0 : kept((Exact)at<float>(LOUD) * at<const float[]>(KINDS_LOUD)[kind]);
    };
    const auto begun = [](Sound *sound) {
        sound->is_kept = sound->is_begun = 1;
        if (!sound->kind) {
            sound->is_single = 1;
            return;
        }
        if (sound->is_placed) return;
        tell(0xce4770, sound->settings, sound->settings + PLACE);
        sound->is_placed = 1;
        sound->since = 0;
    };
    const char *const NEAR_BY = "Thunder1", *const FAR_OFF = "Thunder2";
    switch (which) {
    case 1:
    case 2: {
        Sound *const its = made(which == 1 ? FIRST : SECOND);
        named(its, which == 1 ? NEAR_BY : FAR_OFF);
        loud(its);
        return begun(its);
    }
    case 3: {
        Sound *const one = made(FIRST), *const other = made(SECOND);
        loud(one);
        loud(other);
        named(one, NEAR_BY);
        named(other, FAR_OFF);
        begun(one);
        begun(other);
    }
    }
}

// ---- 0x907600 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Sheet {   // squares of water, and what runs between each and those beside it and at its corners
    int32_t wide, across;   // (and one more: how far it is from a row of edges to the next)
    uint32_t unknown08[5];
    float all;
    uint8_t open, unknown21[0xb];
    float over, beside, at_corner;
    uint32_t unknown38[2];
    float *high, *down, *along, *back, *ahead;
    enum Open : uint8_t { LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8, TOP_LEFT = 0x10, TOP_RIGHT = 0x20, BOTTOM_LEFT = 0x40, BOTTOM_RIGHT = 0x80 };
};
static_assert(offsetof(Sheet, all) == 0x1c && offsetof(Sheet, over) == 0x2c && offsetof(Sheet, high) == 0x40 && offsetof(Sheet, ahead) == 0x50);
struct Still { int32_t after, many; };   // so many squares on, so many that stay at rest (a list that begins with none is empty)
void __thiscall sheet_moved(Sheet *sheet, float time, const Still *still) {
    g_repeats_zzzzzzzj++;
    const float SLOWS = 0.999899983f;
    const int32_t wide = sheet->wide, across = sheet->across;
    float *const high = sheet->high, *const down = sheet->down, *const along = sheet->along, *const back = sheet->back, *const ahead = sheet->ahead;
    const auto pulled = [&](float &its, float from, float to, float by) { its = kept((((Exact)from - to) * by + its) * SLOWS); };
    for (int32_t z = 1; z <= wide && wide > 1; z++) {   // (down and at the corners: but for the last row)
        const float *const above = high + (z - 1) * wide, *const below = above + wide;
        for (int32_t x = 0; x < wide; x++) {
            if (z < wide) pulled(down[z * wide + x], above[x], below[x], sheet->beside);
            if (x + 1 == wide) break;
            pulled(along[(z - 1) * across + x + 1], above[x], above[x + 1], sheet->beside);
            if (z == wide) continue;
            const int32_t corner = z * across + x + 1;
            pulled(back[corner], above[x + 1], below[x], sheet->at_corner);
            pulled(ahead[corner], above[x], below[x + 1], sheet->at_corner);
        }
    }
    const float rest = kept((Exact)sheet->all / sheet->over);
    for (int32_t z = 0; z < wide; z++)
        for (int32_t x = 0; x < wide; x++) {
            const int32_t its = z * across + x;
            float &now = high[z * wide + x];
            const Exact gone = ((Exact)down[(z + 1) * wide + x] - down[z * wide + x]) + ((Exact)along[its + 1] - along[its]) + ((Exact)back[its + across] - back[its + 1]) + ((Exact)ahead[its + across + 1] - ahead[its]);
            const Exact next = now - gone * time;
            const Exact settled = next - (next - rest) * 0.00999999978f;
            now = settled < 0 ? 0 : (float)settled;
        }
    if (still->many)
        for (float *to = high, *const end = high + wide * wide; to < end; still++) {
            to += still->after;
            for (int32_t i = 0; i < still->many; i++) *to++ = rest;
        }
    const auto closed = [sheet](uint8_t side) { return !(sheet->open & side); };
    const int32_t last = wide * across;
    const auto corners_closed = [&](int32_t from, int32_t each) {
        for (int32_t i = 1; i < wide; i++) back[from + i * each] = ahead[from + i * each] = 0;
    };
    if (closed(Sheet::LEFT)) {
        for (int32_t z = 0; z < wide; z++) along[z * across] = 0;
        corners_closed(0, across);
        back[0] = ahead[last] = 0;
    }
    if (closed(Sheet::RIGHT)) {
        for (int32_t z = 0; z < wide; z++) along[z * across + wide] = 0;
        corners_closed(across, across);   // (the game's own slip: those at the left of the row after)
        back[last + wide] = ahead[across] = 0;
    }
    if (closed(Sheet::BOTTOM)) {
        for (int32_t x = 0; x < wide; x++) down[wide * wide + x] = 0;
        corners_closed(last, 1);
        back[last + wide] = ahead[last] = 0;
    }
    if (closed(Sheet::TOP)) {
        for (int32_t x = 0; x < wide; x++) down[x] = 0;
        corners_closed(0, 1);
        back[0] = ahead[across] = 0;
    }
    if (closed(Sheet::TOP_LEFT)) ahead[0] = 0;
    if (closed(Sheet::TOP_RIGHT)) back[across] = 0;
    if (closed(Sheet::BOTTOM_LEFT)) back[last] = 0;
    if (closed(Sheet::BOTTOM_RIGHT)) ahead[last + wide] = 0;
}

// ---- 0x7a2230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Joint { void *its; uint32_t unknown4[2]; float away; uint8_t is_sure, unknown11[3]; };   // what a thing may be put to, and how far that is
bool __fastcall put_to_nearest(void *thing, void *where, uint32_t how) {   // it or, of those put together with it, the one that fits best; says so when none does
    g_repeats_zzzzzzzj++;
    enum : uint32_t { PUT_WITH = 0xc, NEEDS = 0x14, IS_GROUP = 0x13c, GROUPS = 0x13cdfe4, ITS_PLACE = 0x12f4f30, SPLASHES = 0x1306c68, SAYS = 0xe0, KIND = 4, MOVED = 0x2c };
    enum Says : uint32_t { NONE_FOR_IT = 0xe8, NO_ROOM = 0xc7, NOT_THERE = 0xc5 };
    void *const with = ask<void *>(thing, PUT_WITH);
    void *group = nullptr;
    if (with && ask<uint8_t>(with, IS_GROUP)) {
        group = tell<void *>(0xaa0840, at<void *>(GROUPS), with);
        if (!group) return false;
    }
    void *const needs = ask<void *>(thing, NEEDS);
    const auto first_of_all = [thing] { return tell<void *>(0xb98d50, called<void *>(0x491140), thing); };
    const auto voice = [] {
        if (!at(SPLASHES))
            if (void *const room = memory(0x58)) tell(0x7a70a0, room, 0u, 0u, 0u);
        return of<void *>(0x7a66b0, at<void *>(SPLASHES));
    };
    enum : uint32_t { REFERENCE = 0x14 };
    void *one = first_of_all();
    if (needs && !one) {
        if (void *const says = voice())
            call_in_place(in(*(void **)says, SAYS), says, 4 + 2 * REFERENCE, [](uint8_t *area, void *) {
                of(0x42e030, area + 4 + REFERENCE);
                of(0x42e030, area + 4);
                *(uint32_t *)area = NONE_FOR_IT;
            }, nullptr);
        return false;
    }
    bool is_full = true;   // (each that was tried had no room)
    uint32_t moved_by = 0;   // (as the last one tried left it)
    void *place = thing;
    const auto tried = [&](void *its, uint8_t &has_none) {
        Joint found;
        ((Joint * (__fastcall *)(Joint *, void *, void *, uint32_t, uint32_t *, uint8_t *))0x7a2090)(&found, its, where, how, &moved_by, &has_none);
        return found;
    };
    Joint best = {};
    const auto also_tried = [&](void *member) {
        uint8_t has_none = 0;
        void *const its = part_in(member, ITS_PLACE);
        const Joint found = tried(its, has_none);
        if (!found.its) {
            is_full = is_full && has_none;
            return;
        }
        is_full = false;
        if (!best.its || (!best.is_sure && found.is_sure) || best.away > found.away) best = found, place = its;
    };
    if (group) {
        const int32_t many = of<int32_t>(0xa893b0, group);
        for (int32_t i = 0; i < many; i++)
            if (void *const member = tell<void *>(0xa89450, group, i)) also_tried(member);
    } else if (one)
        for (; one; one = of<void *>(0xbaf570, one)) also_tried(one);
    else {
        uint8_t has_none = 1;
        best = tried(thing, has_none);
        is_full = has_none;
    }
    if (!best.its) {
        void *const says = voice();
        if (needs && !one) one = first_of_all();
        struct Said { bool is_other; void *about; uint32_t what; } said = {needs != nullptr, needs ? one : thing, is_full ? NO_ROOM : NOT_THERE};
        if (says)
            call_in_place(in(*(void **)says, SAYS), says, 4 + 2 * REFERENCE, [](uint8_t *area, void *context) {
                const Said &its = *(const Said *)context;
                of(0x42e030, area + 4 + REFERENCE);
                void *const about = its.is_other ? its.about : ask<void *>(its.about, KIND);
                tell(0x40f6e0, area + 4, of<void *>(0x483f00, about));
                *(uint32_t *)area = its.what;
            }, &said);
        return false;
    }
    ask(place, MOVED, moved_by);
    return tell<uint8_t>(0x7a13c0, best.its, place, where, how, thing) != 0;
}

// ---- 0x46fca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Section;
struct Node { Node *next, *prev; Section *its; };
struct Section {   // a stretch of the game that is timed, and those in it
    Block name;
    uint32_t unknown04;
    uint64_t times[100];
    int32_t which;
    uint32_t unknown32c[3];
    Node *parts;
    uint32_t unknown33c[6];
    uint32_t flags;
    enum Flags : uint32_t { IS_OPEN = 4, IS_DRAWN = 8 };
};
static_assert(offsetof(Section, which) == 0x328 && offsetof(Section, parts) == 0x338 && offsetof(Section, flags) == 0x354);
int32_t __fastcall times_shown(Node *const *list, int32_t line, int32_t indent, int32_t pointer, int32_t chosen) {   // a line for each; gives the line after them
    g_repeats_zzzzzzzj++;
    enum : uint32_t { SHOWN = 0x13d0db8, DRAWS = 0x44, BLINKS = 500000, WHITE = 0xffffffff, BLACK = 0xff000000, LINES = 2, PARTS = 0x201, MESH_GONE = 4 };
    enum : int32_t { MANY = 100, HIGHEST = 495, STEP = 5 };
    for (const Node *node = *list; node && node->next; node = node->next) {
        Section &section = *node->its;
        const bool is_chosen = chosen == line;
        const auto side = [line](uint32_t light, uint32_t full) { return whole((Exact)(4 - (line >> light & 1) - (line >> full & 1) * 2) * 63.75f); };
        uint32_t colour = ((side(3, 0) | 0xffffff00) << 8 | side(4, 1)) << 8 | side(5, 2);
        if (is_chosen) colour = called<uint64_t>(0xc1a8c0) % BLINKS < BLINKS / 2 ? BLACK : WHITE;
        char text[0x100];
        if (indent > 0) memset(text, ' ', indent);
        const int32_t over = pointer - indent;
        const bool has_parts = section.parts->next != nullptr;
        const bool is_on_mark = is_chosen && over >= 3 && over <= 5, is_on_sign = is_chosen && has_parts && over >= 0 && over <= 2;
        const int32_t sign = !has_parts ? ' ' : section.flags & Section::IS_OPEN ? '-' : '+';
        const char *const name = letters_of(section.name);
        print(text + indent, "%c%c%c%c%c%c %s", is_on_sign ? '[' : ' ', sign, is_on_sign ? ']' : ' ', is_on_mark ? '[' : ' ', section.flags & Section::IS_DRAWN ? 'x' : ' ', is_on_mark ? ']' : ' ', name);
        ((void(__cdecl *)(int32_t, uint32_t, uint32_t, const char *))0x496c90)(line, 0, colour, text);
        if (section.flags & Section::IS_DRAWN) {   // from the latest at the right
            struct Point { float x, y, z; uint32_t colour; };
            void *const points = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(MANY, PARTS, 3);
            void *const drawn = ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(LINES, points, 0, 0x40000000, 0, 0, 0, 0, 0, 0);
            Point *const all = ask<Point *>(points, 8, 0u, (uint32_t)MANY, 0u);
            for (int32_t i = 0; i < MANY; i++) {
                const uint64_t took = section.times[(section.which - i + MANY) % MANY] / 1000000;
                all[i] = {(float)(HIGHEST - i * STEP), kept((Exact)took + 50.0f), 1, colour};
            }
            ask(points, 0xc);
            ask(at<void *>(SHOWN), DRAWS, drawn);
            if (!--in<uint16_t>(drawn, 4)) ask(drawn, MESH_GONE);
            if (!--in<uint16_t>(points, 4)) ask(points, 0, 1u);
        }
        line++;
        if (++section.which >= MANY) section.which = 0;
        section.times[section.which] = 0;
        if (section.flags & Section::IS_OPEN) line = times_shown(&section.parts, line, indent + 1, pointer, chosen);
    }
    return line;
}

// ---- 0x8d85c0, 0x8d8b40, 0x8d9060, 0x8d9600 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Square { float corners[4]; uint8_t kind, look, flags, unknown13[5]; };
struct Land { void *calls; uint8_t wide, tall, unknown06[6]; float start[2], step[2]; uint32_t unknown1c[2]; Square *squares; };
static_assert(sizeof(Square) == 0x18 && offsetof(Land, start) == 0xc && offsetof(Land, squares) == 0x24);
void square_copied(const Land *from, Land *to, uint8_t x, uint8_t z, uint8_t to_x, uint8_t to_z) {   // (the lands in esi and edx)
    const uint32_t places[] = {x, z, to_x, to_z};
    const uint32_t *at = places;
    uint32_t function = 0x8d67a0;
    __asm__ volatile("pushl 12(%0)\n\tpushl 8(%0)\n\tpushl 4(%0)\n\tpushl (%0)\n\tcall *%1" : "+a"(at), "+c"(function), "+d"(to) : "S"(from) : "memory", "cc");
}
// Columns put before the first or after the last, or rows: as high as the edge they are put to. What lies on the land is moved up with it.
template <bool ACROSS, bool BEFORE> bool __thiscall land_larger(uint8_t *self, int32_t by) {
    g_repeats_zzzzzzzj++;
    enum : uint32_t { LAND_AT = 0x54, DRAWN = 0x7c, WATER = 0x13ce668, IS_PLAIN = 0x10edc58, WORLD = 0x130625c, WINDOWS = 0x1306194, SHOWN_IN = 0x190, FENCES = 0x13063f4, SEATS = 0x12f4e4c, GROUPS = 0x13cdfe4, LIGHTS = 0x1103be0 };
    enum : uint32_t { FINDER_AT = 0x1306cd0, WATERS = 0x133a270, WAYS = 0x12f4634, GUESTS = 0x13ceee8, ANIMALS = 0x13cead8, CHANGED = 0xc, ALL_OF_IT = 0x3f };
    enum : int32_t { MOST = 0xfe };
    Land *&land = in<Land *>(self, LAND_AT);
    if (by <= 0 || (ACROSS ? land->wide : land->tall) + by > MOST) return false;
    if (void *const water = at<void *>(WATER)) of(0xafa6b0, water);
    const int32_t dx = ACROSS ? by : 0, dz = ACROSS ? 0 : by;
    float start[2] = {land->start[0], land->start[1]};
    if (BEFORE) start[!ACROSS] = kept(start[!ACROSS] - (Exact)by * land->step[!ACROSS]);
    Land *const made = ((Land * (__fastcall *)(uint8_t, uint8_t, const float *, const float *, bool))0x8c8ba0)((uint8_t)(land->wide + dx), (uint8_t)(land->tall + dz), start, land->step, !at(IS_PLAIN));
    const int32_t wide = land->wide, tall = land->tall, from_x = BEFORE ? dx : 0, from_z = BEFORE ? dz : 0;
    for (int32_t z = 0; z < tall; z++)
        for (int32_t x = 0; x < wide; x++) square_copied(land, made, (uint8_t)x, (uint8_t)z, (uint8_t)(x + from_x), (uint8_t)(z + from_z));
    const uint8_t edge = BEFORE ? 0 : (uint8_t)((ACROSS ? wide : tall) - 1);
    const auto edge_goes_on = [&](int32_t x, int32_t z) {   // (level across it, as the nearer side of the old edge is)
        const Square &from = land->squares[ACROSS ? z * wide + edge : x + edge * wide];
        Square &to = made->squares[z * made->wide + x];
        for (uint32_t i = 0; i < 4; i++) to.corners[i] = from.corners[ACROSS ? (i & 2) + !BEFORE : (i & 1) + !BEFORE * 2];
        to.kind = from.kind, to.look = from.look;
    };
    for (int32_t i = BEFORE ? 0 : ACROSS ? wide : tall, left = by; left; left--, i++)
        for (int32_t k = 0; k < (ACROSS ? tall : wide); k++) ACROSS ? edge_goes_on(i, k) : edge_goes_on(k, i);
    const auto world = [] {
        if (!at(WORLD)) {
            at<void *>(WORLD) = made_new(0xd0, 0x7232c0, 0u, 0u, 0u);
            made_known(at<void *>(WORLD));
        }
        return at<void *>(WORLD);
    };
    const auto finder = [] {
        if (!at(FINDER_AT))
            if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
        return at<void *>(FINDER_AT);
    };
    tell(ACROSS ? BEFORE ? 0x724420 : 0x724490 : BEFORE ? 0x7244d0 : 0x724540, world(), by);
    of(0x709560, in<void *>(at(WINDOWS) ? at<void *>(WINDOWS) : called<void *>(0x708520), SHOWN_IN));
    if (BEFORE) {
        ((void(__fastcall *)(int32_t, int32_t))0x42e680)(dx, dz);
        if (ACROSS) tell(0x733b10, called<void *>(0x47dbd0), dx, dz);
        else {
            if (!at(FENCES))
                if (void *const room = memory(0x1c)) tell(0x735b70, room, 0u);
            tell(0x733b10, at<void *>(FENCES), dx, dz);
        }
        tell(0xba2ac0, called<void *>(0x491140), dx, dz, 0u, 0u);
        tell(0x83fe80, called<void *>(0x841750), dx, dz);
        tell(0x4cc830, at<void *>(SEATS), dx, dz);
        tell(0xa9f570, at<void *>(GROUPS), dx, dz);
        tell(0x42d400, at<void *>(LIGHTS), dx, dz);
        tell(0x846530, called<void *>(0x846590), dx, dz);
        tell(0x7b5310, finder(), dx, dz);
    } else tell(0xba2ac0, called<void *>(0x491140), 0u, 0u, dx, dz);
    // the new land in the old one's place
    if (void *const drawn = in<void *>(self, DRAWN)) {
        of(0x8f4a40, drawn);
        destroyed(drawn);
    }
    deleted(land);
    land = made;
    in<void *>(self, DRAWN) = made_new(0x50, 0x8f7870, land);
    const auto last = [made](uint8_t size) { return (uint32_t)(uint8_t)(size - 1); };
    ask(made, CHANGED, 0u, 0u, last(made->wide), last(made->tall), (uint32_t)ALL_OF_IT);
    tell(ACROSS ? BEFORE ? 0x94c2f0 : 0x94c480 : BEFORE ? 0x94c610 : 0x94c790, one_of(WATERS, 0x178, 0x947720), by);
    if (!at(WAYS)) at<void *>(WAYS) = made_new(0x24, 0x48a400);
    tell(0x48ad70, at<void *>(WAYS), made);
    tell(0x7b7a80, finder(), land);
    tell(0xb73e80, at<void *>(GUESTS), land);
    tell(0xb5de60, at<void *>(ANIMALS), land);
    const uint32_t to_x = last(made->wide), to_z = last(made->tall);
    tell(0x724580, world(), 0u, 0u, to_x, to_z);
    of(0x8d3830, self);
    return true;
}

// ---- 0x7f1a20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall people_listed(uint8_t *self, uint32_t) {   // all of them in the order chosen, one button under the other
    g_repeats_zzzzzzzj++;
    enum : uint32_t { WINDOW_BEFORE = 0x16c, FINDS = 8, ORDERS = 0x10, ORDERS_MANY = 12, LIST = 0x40, WAYS = 0x10f0668, ROOM_ALL = 0x154, SIDES = 0x7c, UNDER_LAST = 6 };
    struct List { uint8_t **all; int32_t room, many; };
    struct Sides { float left, top, right, bottom; };
    List &list = in<List>(self, LIST);
    uint8_t *const window = self - WINDOW_BEFORE;
    if (list.room < 0) {
        if (list.all) freed(list.all), list.all = nullptr;
        list.room = 0, list.all = nullptr;
    }
    list.many = 0;
    of(0x7ea190, self + FINDS);
    using Way = int32_t(__fastcall *)(uint8_t *, uint8_t *);
    const auto is_after = [self](uint8_t *one, uint8_t *other) {   // by each way in turn, then by where they are
        for (uint32_t i = 0; i < ORDERS_MANY; i++)
            if (const int32_t order = at<const Way[]>(WAYS)[in(self, ORDERS + i * 4)](one, other)) return order > 0;
        return (int32_t)(one - other) > 0;
    };
    const auto sunk = [&](int32_t which, int32_t many) {   // one goes down the heap to where those below are no later
        uint8_t *const its = list.all[which];
        for (int32_t below; (below = which * 2 + 1) < many; which = below) {
            if (below + 1 < many && !is_after(list.all[below], list.all[below + 1])) below++;
            if (!is_after(list.all[below], its)) break;
            list.all[which] = list.all[below];
        }
        list.all[which] = its;
    };
    for (int32_t i = list.many - 1; i >= 0; i--) sunk(i, list.many);
    for (int32_t last = list.many - 1; last > 0; last--) {
        uint8_t *const latest = list.all[0];
        list.all[0] = list.all[last];
        list.all[last] = latest;
        sunk(0, last);
    }
    const float BETWEEN = 3;
    float top = 0;
    for (int32_t i = 0; i < list.many; i++) {
        uint8_t *button = tell<uint8_t *>(0x7eb8d0, list.all[i], window);
        if (!button) button = of<uint8_t *>(0x7eea60, list.all[i]);
        const Sides &old = in<const Sides>(button, SIDES);
        top = kept(top - (((Exact)old.bottom - old.top) + BETWEEN));
        const Sides sides = {0, top, kept((Exact)old.right - old.left), kept(((Exact)old.bottom - old.top) + top)};
        tell(0x6b1640, button, (uint32_t)UNDER_LAST, window, &sides);
        top = kept((Exact)top - BETWEEN);
    }
    const Sides all = {0, top, 0, 0};
    tell(0xbe7450, window + ROOM_ALL, &all);
    of(0x6a3e90, window);
}

// ---- 0x9026f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <class... S> void *paint_from(uint32_t maker, void *room, const S &...settings) {   // as many as it has, then nothing
    struct Settings { const void *each[16]; } all;
    const uint8_t nothing = 0;
    const void *const given[] = {&settings...};
    for (uint32_t i = 0; i < 16; i++) all.each[i] = i < sizeof...(S) ? given[i] : &nothing;
    return tell<void *>(maker, room, all);
}
struct WaterPaints { uint8_t unknown00[0x28]; void *plain, *shining, *lit, *unknown34, *shaded; const float *level; int32_t now, deep; };
static_assert(offsetof(WaterPaints, plain) == 0x28 && offsetof(WaterPaints, shaded) == 0x38 && offsetof(WaterPaints, now) == 0x40);
void __thiscall water_painted_as(WaterPaints *self, int32_t kind) {
    g_repeats_zzzzzzzj++;
    enum Kind : int32_t { PLAIN = 1, SHINING, LIT, SHADED };
    enum : uint32_t { WATERS = 0x133a278, LIGHT = 0x1103b6c, LOOKS_FROM = 0x14002c0, VIEW = 0x13d0e34, PAINTS_WITH = 0xb0, SETS = 0xa4, LIGHT_COLOUR = 0x140, SHINE = 0x198, SHINES_BY = 0x1a8 };
    enum Setting : uint32_t { SEEN_THROUGH = 0xb, ADDED_C, ADDED_D, ADDED_E, HOW_TESTED, AGAINST, READ_BY, WRITTEN_BY };
    if (kind == self->now) return;
    self->now = kind;
    void *const card = at<void *>(SCREEN);
    uint32_t room[0x10];
    const auto painted = [card](void *with, const void *paint) { ask(card, PAINTS_WITH, with, paint); };
    const auto set = [card](Setting which, uint32_t to) { ask(card, SETS, which, to); };
    const auto mirrored = [] {
        const uint32_t all = at(WATERS);
        called<void *>(0x436770);
        return tell<uint32_t>(0x940fb0, called<void *>(0x436770), all);
    };
    const auto only_this_deep = [&](uint32_t how_tested, uint32_t last) {   // (where the water was marked as deep as this)
        set(SEEN_THROUGH, 1);
        set(HOW_TESTED, how_tested);
        set(ADDED_C, 1);
        set(ADDED_D, 1);
        set(ADDED_E, last);
        set(AGAINST, self->deep * 2 + 2);
        set(READ_BY, 0xfe);
        set(WRITTEN_BY, 0xfe);
    };
    uint8_t *const light = at<uint8_t *>(LIGHT);
    switch (kind) {
    case PLAIN: {
        const uint32_t mirror = mirrored();
        painted(self->plain, paint_from(0x431070, room, mirror));
        set(SEEN_THROUGH, 0);
        break;
    }
    case SHINING: {
        const uint32_t mirror = mirrored();
        const Place from = at<Place>(LOOKS_FROM), shine = in<Place>(at<void *>(LIGHT), SHINE);
        const uint32_t by = in(at<void *>(LIGHT), SHINES_BY);
        painted(self->shining, paint_from(0x901da0, room, mirror, shine, from, by));
        set(SEEN_THROUGH, 0);
        break;
    }
    case LIT: {
        Place way, colour;
        tell(0x4261f0, light, &way);
        way = {-way.x, -way.y, -way.z};
        tell(0x9fbd30, called<void *>(0x425920), &colour, light + LIGHT_COLOUR);
        const auto dimmed = [](float its) { return kept((Exact)its * 0.349999994f); };
        colour = {dimmed(colour.x), dimmed(colour.y), dimmed(colour.z)};
        const float level = kept((Exact)self->level[1] - 1.39999998f);
        painted(self->lit, paint_from(0x901f00, room, way, colour, level));
        only_this_deep(3, 1);
        break;
    }
    case SHADED:
        ask(card, PAINTS_WITH, self->shaded, at(VIEW));
        only_this_deep(8, 3);
    }
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc199b0[] = {0x83, 0xec, 0x40, 0x53, 0x55, 0x8b, 0xd9, 0x8b, 0x83, 0x70, 0x01, 0x00, 0x00, 0x3b};
REWRITE("RepeatsZZZZZZZJ::FilmShown", 0xc199b0, first_0xc199b0, (&film_shown), &g_repeats_zzzzzzzj);
static const uint8_t first_0x9ea840[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x68, 0x6f, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZJ::ThunderHeard", 0x9ea840, first_0x9ea840, (&thunder_heard), &g_repeats_zzzzzzzj);
static const uint8_t first_0x907600[] = {0x83, 0xec, 0x20, 0x8b, 0x01, 0x8b, 0xd0, 0x0f, 0xaf, 0xd0, 0x83, 0xf8, 0x01, 0x53};
REWRITE("RepeatsZZZZZZZJ::SheetMoved", 0x907600, first_0x907600, (&sheet_moved), &g_repeats_zzzzzzzj);
static const uint8_t first_0x7a2230[] = {0x6a, 0xff, 0x68, 0xbe, 0x5a, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZJ::PutToNearest", 0x7a2230, first_0x7a2230, (&put_to_nearest), &g_repeats_zzzzzzzj);
static const uint8_t first_0x46fca0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x64, 0x01, 0x00, 0x00, 0xa1, 0x34};
REWRITE("RepeatsZZZZZZZJ::TimesShown", 0x46fca0, first_0x46fca0, (&times_shown), &g_repeats_zzzzzzzj);
static const uint8_t first_0x8d85c0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xad, 0x7b, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZJ::LandLarger8D85C0", 0x8d85c0, first_0x8d85c0, (&land_larger<true, true>), &g_repeats_zzzzzzzj);
static const uint8_t first_0x8d9060[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x68, 0x7c, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZJ::LandLarger8D9060", 0x8d9060, first_0x8d9060, (&land_larger<false, true>), &g_repeats_zzzzzzzj);
static const uint8_t first_0x7f1a20[] = {0x83, 0xec, 0x2c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x44, 0x57, 0x33, 0xff};
REWRITE("RepeatsZZZZZZZJ::PeopleListed", 0x7f1a20, first_0x7f1a20, (&people_listed), &g_repeats_zzzzzzzj);
static const uint8_t first_0x9026f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZZJ::WaterPaintedAs", 0x9026f0, first_0x9026f0, (&water_painted_as), &g_repeats_zzzzzzzj);
static const uint8_t first_0x8d8b40[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x02, 0x7c, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZJ::LandLarger8D8B40", 0x8d8b40, first_0x8d8b40, (&land_larger<true, false>), &g_repeats_zzzzzzzj);
static const uint8_t first_0x8d9600[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xc2, 0x7c, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZJ::LandLarger8D9600", 0x8d9600, first_0x8d9600, (&land_larger<false, false>), &g_repeats_zzzzzzzj);
