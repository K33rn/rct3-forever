// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp): how something moves along a path
// fixed to another thing, and how it comes back to the start of one; which way a joint goes; windows about a saved guest; pictures
// of the card's opened to be written; windows' ends.
#include "exact_math.h"
#include "game_text.h"
#include "interfaces.h"

namespace {

volatile long g_near_twins_g;

using Rows = float[4][4];   // a placement: across, up, ahead, where
struct Vector { float x, y, z, w; };
const float NOT_SET = 3.4028234663852886e38f;
const uint32_t LOOK_AHEAD = 0xbed6e0, LOOK_ACROSS = 0xbed820;   // a placement made from its up and one of the others

uint8_t *carrier(uint8_t *self) { return kept_part<0x12f5608>(self + 0x104); }
Rows &carriers_place(uint8_t *self) { return field<Rows>(kept_part<0x130b5c8>(carrier(self) + 0x98), 0xf0); }
Rows &own_place(uint8_t *self) { return field<Rows>(self, 0x70); }
void turned_to(uint32_t look, float (*rows)[4], const Vector &along) {
    Vector up = {0, 1, 0, 0};
    for (int i = 0; i < 3; i++) rows[i][3] = NOT_SET;
    tell(look, rows, (float *)&up.x, &along);
}
void turn_back(Vector &v) { v.x = -v.x, v.y = -v.y, v.z = -v.z; }

// ---- a step along a path ---------------------------------------------------------------------------------------------------------
struct Path { uint32_t words[3]; float length; };
// where the path is `at` from its start and the way it goes there: none when it has nothing there
bool on_path(Path *path, float at, Vector &where, Vector &along) {
    where.w = along.w = NOT_SET;
    return tell<uint8_t>(0xbcc740, path, at, &where.x, &along.x, 0u, 0u);
}
// (the order the compiler added each sum in: the first axis' product and the third's, then the second's, but for a few)
void placed_on_carrier(uint8_t *self, const Vector &where, const Vector &along) {
    Rows own;
    turned_to(LOOK_AHEAD, own, along);
    own[3][0] = where.x, own[3][1] = where.y, own[3][2] = where.z;
    const Rows &on = carriers_place(self);
    Rows whole;
    for (int row = 0; row < 4; row++)
        for (int column = 0; column < 4; column++) {
            const Exact x = (Exact)own[row][0] * on[0][column], y = (Exact)own[row][1] * on[1][column], z = (Exact)own[row][2] * on[2][column];
            const bool third_first = (row == 1 || row == 2) && column;
            whole[row][column] = kept((third_first ? (z + y) + x : (x + z) + y) + (Exact)on[3][column] * (row == 3 ? 1.0f : 0.0f));
        }
    __builtin_memcpy(own_place(self), whole, sizeof whole);
}
float speed_of(void *mover) {   // (one that has none goes at 1)
    const float speed = field<float>(mover, 0x118);
    return speed <= 0.0f ? 1.0f : speed;
}
// says whether it has come to the end, or nothing to be done
uint8_t __thiscall moved_to_end(uint8_t *self, float time) {
    g_near_twins_g++;
    void *const mover = tell<void *>(0x4d1840, self);
    Path *const path = field<Path *>(self, 0x128);
    if (!path || !mover || !carrier(self)) return 1;
    bool ended = false;
    float &gone = field<float>(self, 0x12c);
    const Exact now = (Exact)speed_of(mover) * time + gone;
    gone = kept(now);
    if (now > path->length) {
        gone = path->length;
        ended = true;
    }
    const bool backward = self[0x130];
    Vector where, along;
    if (!on_path(path, backward ? kept((Exact)path->length - gone) : gone, where, along)) return 1;
    if (self[0x130]) turn_back(along);
    placed_on_carrier(self, where, along);
    return ended;
}
uint8_t __thiscall moved_round(uint8_t *self, float time) {
    g_near_twins_g++;
    void *const mover = tell<void *>(0x4d1840, self);
    const uint32_t which = field(self, 0x120), of = tell(0x5ebeb0, self);
    Path *const path = tell<Path *>(0x5f2460, tell<void *>(0x5ec2c0, self), of, which);
    if (!path || !mover || !carrier(self)) return 1;
    const int32_t kind = field<int32_t>(self, 0x11c);
    const bool round = kind == -2 || kind == -1;   // (goes on past the end, to where it is to stop)
    bool ended = false;
    float step = kept((Exact)speed_of(mover) * time);
    const bool backward = round && self[0x190];
    if (backward) step = kept((Exact)step * -1.0f);
    float &gone = field<float>(self, 0x124), &in_all = field<float>(self, 0x128);
    const float now = kept((Exact)step + gone), all = kept((Exact)step + in_all), length = path->length;
    gone = now, in_all = all;
    if (now >= length && !round) {
        gone = length;
        ended = true;
    } else {
        if (now >= length) gone = kept((Exact)now - length);
        else if (now < 0.0f && backward) gone = kept((Exact)now + length);
        if (round) {
            const float stop = field<float>(self, 0x130);
            const Exact before = (Exact)gone - step;
            if ((gone >= stop && before < stop) || (gone <= stop && before > stop)) {
                gone = stop;
                ended = true;
            }
        }
    }
    const bool other_way = carrier(self)[0x190] ^ self[0x12e];
    Vector where, along;
    if (!on_path(path, other_way ? kept((Exact)length - gone) : gone, where, along)) return 1;
    if (other_way) turn_back(along);
    if (backward) turn_back(along);
    placed_on_carrier(self, where, along);
    return ended;
}

// ---- back to the start of its track ---------------------------------------------------------------------------------------------
struct TrackPoint { float at[3], before[3], after[3]; };
struct Track { int32_t count; TrackPoint *points; };
// along one axis, a way turned as a placement is
Exact turned_by(const Rows &on, const float *way, int c) {
    const Exact first = (Exact)on[0][c] * way[0];
    const Exact two = (c ? first : (Exact)kept(first)) + kept((Exact)on[1][c] * way[1]);
    return (c < 2 ? (Exact)kept(two) : two) + kept((Exact)on[2][c] * way[2]);
}
// HANGS: it is to the side of its track, and looks across it
template <uint32_t TRACK, bool HANGS> uint8_t __thiscall moved_to_start(uint8_t *self, float time) {
    g_near_twins_g++;
    const Track *const track = field<const Track *>(self, TRACK);
    if (!track || !carrier(self)) return 1;
    const bool from_end = self[TRACK + 8];
    const TrackPoint &point = track->points[from_end ? track->count - 1 : 0];
    const float *const along = from_end ? point.before : point.after;
    float where[3] = {point.at[0], point.at[1], point.at[2]}, way[3];
    for (int i = 0; i < 3; i++) way[i] = HANGS ? -along[i] : along[i];
    const Exact xx = (Exact)way[0] * way[0], yy = (Exact)way[1] * way[1], zz = (Exact)way[2] * way[2], length = root(HANGS ? (zz + yy) + xx : (xx + zz) + yy);
    if (length == 0.0f) way[2] = 1;
    else {
        const Exact scale = 1.0f / length;
        for (int i = 0; i < 3; i++) way[i] = kept(way[i] * scale);
    }
    if (HANGS) {   // so far to the side
        const Exact x = (Exact)way[0] * 0.4000000059604645f, y = (Exact)way[1] * 0.4000000059604645f, z = (Exact)way[2] * 0.4000000059604645f, no_y = y * 0.0f;
        const float no_x = kept(x * 0.0f), no_z = kept(z * 0.0f);
        const Exact side = (Exact)kept(x * 0.0f + kept(no_y)) + kept(z);
        const float up = kept((Exact)kept((Exact)no_x + kept(y)) + no_z), ahead = kept((no_y + kept(x * -1.0f)) + no_z);
        where[0] = kept(side + where[0]), where[1] = kept((Exact)up + where[1]), where[2] = kept((Exact)ahead + where[2]);
    }
    const Rows &on = carriers_place(self);
    float there[3];
    Exact turned[3];
    for (int c = 0; c < 3; c++) {
        const Exact x = (Exact)on[0][c] * where[0], y = (Exact)on[1][c] * where[1], z = (Exact)on[2][c] * where[2];
        there[c] = kept((HANGS && c ? (z + y) + x : (x + z) + y) + on[3][c]);
        turned[c] = turned_by(on, way, c);
        if (c < 2) turned[c] = kept(turned[c]);
    }
    Rows &own = own_place(self);
    const float dx = kept((Exact)there[0] - own[3][0]), reach = kept((Exact)time * 4.0f);
    const Exact dy = (Exact)there[1] - own[3][1], dz = (Exact)there[2] - own[3][2];
    float part = 1;   // (how much of the way: all, or less when it is too far for the time)
    if (root((dz * dz + dy * dy) + (Exact)dx * dx) > reach) part = reach;
    const Exact rest = 1.0f - (Exact)part;
    const float rest_of_way = kept(rest);
    const float *const was = own[HANGS ? 0 : 2];
    float now[3];
    Vector look;
    now[0] = kept((Exact)there[0] * part + own[3][0] * rest);
    for (int c = 1; c < 3; c++) now[c] = kept((Exact)kept((Exact)there[c] * part) + kept(own[3][c] * rest));
    look.x = kept((Exact)was[0] * rest_of_way + turned[0] * part);
    look.y = kept((Exact)kept(turned[1] * part) + kept((Exact)was[1] * rest_of_way));
    look.z = kept((Exact)kept(turned[2] * part) + kept((Exact)was[2] * rest_of_way));
    Rows made;
    turned_to(HANGS ? LOOK_ACROSS : LOOK_AHEAD, made, look);
    for (int row = 0; row < 3; row++) {
        for (int c = 0; c < 3; c++) own[row][c] = made[row][c];
        own[row][3] = 0;
    }
    for (int c = 0; c < 3; c++) own[3][c] = now[c];
    own[3][3] = 1;
    return part == 1.0f;
}

// ---- the way out of a chain of things, at its first or last with a track -----------------------------------------------------------
// from the one FROM gives to the one LAST gives, each keeping the next at NEXT; AT_END: the way into the track's end, not out of its start
template <uint32_t FROM, uint32_t LAST, uint32_t NEXT, bool AT_END> float *__thiscall way_out(uint8_t *self, float *to, uint32_t) {
    g_near_twins_g++;
    uint8_t *thing = tell<uint8_t *>(FROM, field<void *>(self, 4));
    while (thing) {
        uint8_t *const shape = ask<uint8_t *>(thing + 0x40, 0x94);
        if ((field(shape, 0x18) & 0x400000) && field<int32_t>(shape, 0xe4) >= 2) {
            if (const Track *const track = field<const Track *>(shape, 0xe8)) {
                Rows room;
                const Rows &on = *tell<const Rows *>(0x5c0720, thing, &room);
                const float *const along = AT_END ? track->points[track->count - 1].before : track->points[0].after;
                const float way[3] = {-along[0], -along[1], -along[2]};
                for (int c = 0; c < 3; c++) to[c] = kept(turned_by(on, way, c));
                return to;
            }
        }
        if (thing == tell<uint8_t *>(LAST, field<void *>(self, 4))) break;
        thing = kept_part<0x12f5608>(thing + NEXT);
    }
    to[0] = to[1] = to[2] = 0;
    return to;
}

// ---- a picture of the card's opened to be written ----------------------------------------------------------------------------------
struct Opened { int32_t pitch; void *bits; };
struct Area { uint32_t sides[4]; };
template <class... A> int32_t card_does(void *object, uint32_t slot, A... a) {
    return ((int32_t(__stdcall *)(void *, A...))field<uint32_t>(*(void **)object, slot))(object, a...);
}
void card_lets_go(void *object) { card_does(object, 8); }
enum Asked { ANEW = 1, TO_WRITE = 2 };        // (what was there may go; it is only written)
enum Made { CHANGES = 1, IN_CARD = 4 };       // (often written; the processor can't reach it)
// where each of the two kinds of picture has its fields, and what gives it the card's own
struct Flat { static constexpr uint32_t GIVEN = 0xc5c7f0, KEY = 8, TALL = 0xc, MADE = 0x14, FORMAT = 0x18, LENT = 0x28, SAME = 0x34, OF = 0x30, STATE = 0x38, COPY = 0x4c, SHIFT = 24; };
struct Cube { static constexpr uint32_t GIVEN = 0xc5c990, KEY = 0x14, TALL = 0x14, MADE = 0x1c, FORMAT = 0x20, LENT = 0x24, SAME = 0x2c, OF = 0x28, STATE = 0x30, COPY = 0x44, SHIFT = 24; };
// one the processor can't reach is copied to one it can, which is opened instead
template <class K, class... FACE> bool copy_opened(uint8_t *self, void *picture, uint32_t level, const Area *area, uint32_t asked, uint32_t how, Opened &opened, FACE... face) {
    void *surface = nullptr;
    card_does(picture, 0x48, face..., level, &surface);
    void *const card = field<void *>(field<uint8_t *>(self, K::OF), 0x24c), *&copy = field<void *>(self, K::COPY);
    const uint32_t wide = field(self, K::KEY), tall = field(self, K::TALL);
    const uint32_t format = ((uint32_t(__fastcall *)(uint32_t))0xbd3c60)(field(self, K::FORMAT));
    if (card_does(card, 0x90, wide, tall, format, 2u, &copy, 0u)) {
        card_lets_go(surface);
        return false;
    }
    if (!(asked & TO_WRITE)) card_does(field<void *>(field<uint8_t *>(self, K::OF), 0x24c), 0x80, surface, copy);
    card_lets_go(surface);
    if (card_does(copy, 0x34, &opened, area, how)) {
        card_lets_go(copy);
        copy = nullptr;
        return false;
    }
    return true;
}
template <class K, class... FACE> Opened *picture_opened(uint8_t *self, Opened *to, uint32_t level, const Area *area, uint32_t asked, FACE... face) {
    g_near_twins_g++;
    asked &= 0xf;
    to->pitch = 0, to->bits = nullptr;
    uint8_t *&lent = field<uint8_t *>(self, K::LENT);
    if (!lent) {
        lent = tell<uint8_t *>(K::GIVEN, field<void *>(field<uint8_t *>(self, K::OF), 0x470), self + K::KEY);
        if (!lent) return to;
    }
    self[K::SAME] = 0;
    void *const picture = field<void *>(lent, K::LENT);
    if (!picture) return to;
    const uint32_t made = field(self, K::MADE);
    const uint32_t how = asked & TO_WRITE && made & CHANGES ? 0x2000 : asked & ANEW ? 0x10 : 0;   // (D3DLOCK_DISCARD, _READONLY)
    Opened opened;
    if (made & IN_CARD ? !copy_opened<K>(self, picture, level, area, asked, how, opened, face...) : card_does(picture, 0x4c, face..., level, &opened, area, how) != 0) return to;
    uint32_t &state = field(self, K::STATE);
    uint32_t now = level << K::SHIFT | asked | 0x100;
    ((now |= face << 16), ...);
    state = now;
    if (area) {
        field<Area>(self, K::STATE + 4) = *area;
        state = now | 0x400;
    }
    *to = opened;
    return to;
}
Opened *__thiscall flat_opened(uint8_t *self, Opened *to, uint32_t level, const Area *area, uint32_t asked) { return picture_opened<Flat>(self, to, level, area, asked); }
Opened *__thiscall cube_opened(uint8_t *self, Opened *to, uint32_t face, uint32_t level, const Area *area, uint32_t asked) { return picture_opened<Cube>(self, to, level, area, asked, face); }

// ---- windows' ends -------------------------------------------------------------------------------------------------------------------
void deleted(uint8_t *self, uint32_t from, uint32_t to) {   // (the parts kept from one place to another, those there are)
    for (; from <= to; from += 4)
        if (void *const part = field<void *>(self, from)) ask(part, 0, 1u);
}
void deleted(uint8_t *self, uint32_t at) { deleted(self, at, at); }
void list_ended(void *list) {
    if (!list) return;
    tell(0x6af760, list);
    ((void(__cdecl *)(void *))0xbce000)(list);
}
void __thiscall page_ended(uint8_t *self) {
    g_near_twins_g++;
    field(self, 0) = 0xf69428, field(self, 4) = 0xf69410, field(self, 0xd4) = 0xf6940c, field(self, 0xe4) = 0xf69404, field(self, 0xf0) = 0xf693d8;
    tell(0x701f50, field<void *>(self, 0x148), 0u);
    void *const shown = field<void *>(self, 0x148);
    if (shown == *(void *volatile *)0x12f56d4) ask(shown, 0xfc);
    deleted(self, 0x144), deleted(self, 0x110, 0x114);
    list_ended(field<void *>(self, 0x194));
    deleted(self, 0x118), deleted(self, 0x120, 0x13c), deleted(self, 0x148), deleted(self, 0x150, 0x18c);
    let_go(field<TextBlock *>(self, 0x11c));
    tell(0x6b0150, self + 0xf0), tell(0xcd2b50, self + 0xe4), tell(0x440ed0, self + 0xd4), tell(0x6b0ea0, self);
}
void __thiscall list_page_ended(uint8_t *self) {
    g_near_twins_g++;
    field(self, 0) = 0xf816b0, field(self, 4) = 0xf81698, field(self, 0xd4) = 0xf81690;
    field(self, 0xdc) = 0xf81688, field(self, 0xe0) = 0xf81684, field(self, 0xe4) = 0xf81658;
    deleted(self, 0x158), deleted(self, 0x164, 0x168), deleted(self, 0x108);
    list_ended(field<void *>(self, 0x10c));
    deleted(self, 0x130), deleted(self, 0x110, 0x12c), deleted(self, 0x13c, 0x154), deleted(self, 0x160), deleted(self, 0x15c);
    if (uint8_t *const of = field<uint8_t *>(self, 0x104)) of[0x11c] = 1;
    deleted(self, 0x134, 0x138);
    let_go(field<TextBlock *>(self, 0x1bc));
    field(self, 0x16c) = 0xf264b0;
    tell(0xbd36c0, self + 0x16c), tell(0x6b0150, self + 0xe4), tell(0xcd2b50, self + 0xd4), tell(0x6b0ea0, self);
}

// ---- a window about a guest who comes from a file --------------------------------------------------------------------------------------
using Block = TextBlock *;
// a letter of a text, which is made its own first
uint32_t own_letter(Block &text, uint32_t at) {
    if (text->holders > 1) {
        --text->holders;
        void *const room = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x10);
        text = room ? tell<Block>(0xbcf710, room, text->wide, text->length) : nullptr;
    }
    if (at >= text->length) {
        tell(0xbcffe0, &text, at + 1);
        text->length = at + 1;
    }
    return text->wide[at];
}
bool ends_in_demo(Block &text) {
    static const char LETTERS[] = "Demo";
    if (text->length < 4) return false;
    for (uint32_t i = 0; i < 4; i++)
        if (((uint32_t(__cdecl *)(uint32_t))0xdde005)(own_letter(text, text->length - 4 + i)) != (uint32_t)LETTERS[i]) return false;
    return true;
}
// no such file there is, but for what its name ends in
bool names_demo(Block &path) {
    Block copy;
    tell(0xbd01c0, &copy, &path);
    const bool is = !tell<uint8_t>(0xbdac20, &copy) && ends_in_demo(path);
    let_go(copy);
    return is;
}
// the guest of that file, by the name but for its last four letters
void *guest_from(Block &path, Block &name, Block &room) {
    Block *const plain = tell<Block *>(0xbd0810, &name, &room, 0u, name->length - 4);
    return tell<void *>(0x4ade80, *(void *volatile *)0x12f4b1c, &path, plain);
}
void made_ready(uint8_t *thing) {
    if (thing && !(thing[0x2c] & 1)) tell(0x800860, thing);
}
void themes_told(Block path) {   // (the text's new holder is what it is given to)
    path->holders++;
    tell(0x881f60, singleton(0x8839b0), path);
}
// PATH: where its file's path is, and then the guest's name; OF: what gives what the guest is of
template <uint32_t PATH, uint32_t OF, class F> void guest_window_filled(uint8_t *self, F filled) {
    g_near_twins_g++;
    const auto guest = [self] { return kept_part<0x12f4b34>(self + 0xec); };
    if (!guest()) {
        Block &path = field<Block>(self, PATH), &name = field<Block>(self, PATH + 4);
        if (names_demo(path)) tell(0xbd0080, &path, path->length - 4);
        Block plain;
        kept_anew(self + 0xe8, 0xf30b38, guest_from(path, name, plain), 0x4aa760);
        let_go(plain);
        if (!guest()) {   // once more, after all are read
            tell(0x4a4950, *(void *volatile *)0x12f4b1c);
            Block again;
            uint32_t reference[7];
            tell(0x4ad680, reference, guest_from(path, name, again));
            tell(0x4aa760, self + 0xe8, &reference[0]);
            tell(0x40f730, reference);
            let_go(again);
        }
    }
    if (guest()) {
        made_ready(guest());
        if (tell(OF, guest())) return filled(tell<void *>(OF, guest()));
    }
    ask(self, 0, 1u);
}
void __thiscall two_guests_filled(uint8_t *self) {
    guest_window_filled<0x1c0, 0x4a1880>(self, [self](void *of) {
        field<void *>(self, 0x1c8) = of;
        tell(0x4c1e80, self, tell(0xbb5160, of));
        const auto second = [self] { return kept_part<0x12f4b34>(self + 0x1d4); };
        made_ready(second());
        field(self, 0x1cc) = second() ? tell(0x4a1880, second()) : field(self, 0x1c8);
        tell(0x4c1d20, self);
        made_ready(kept_part<0x130bbec>(self + 0x1f0));
        themes_told(field<Block>(self, 0x1c0));
        tell(0x5912c0, self), tell(0x592da0, self), tell(0x596450, self);
    });
}
void __thiscall one_guest_filled(uint8_t *self) {
    guest_window_filled<0x1c8, 0x4a18b0>(self, [self](void *of) {
        tell(0x585cd0, self, of);
        tell(0x4c1d20, self);
        const auto shown = [self] { return kept_part<0x130bbec>(self + 0x1d8); };
        if (shown()) {
            made_ready(shown());
            tell(0x865500, field<void *>(kept_part<0x130b5c8>(shown() + 0x98), 0x84));
        }
        themes_told(field<Block>(self, 0x1c8));
        tell(0x586b40, self);
    });
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5ee150[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsG::MovedRound", 0x5ee150, first_0x5ee150, (&moved_round), &g_near_twins_g);
static const uint8_t first_0x4e7e00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x04, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsG::MovedToEnd", 0x4e7e00, first_0x4e7e00, (&moved_to_end), &g_near_twins_g);
static const uint8_t first_0x4e6ca0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xf4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsG::MovedToStart4E6CA0", 0x4e6ca0, first_0x4e6ca0, (&moved_to_start<0x134, true>), &g_near_twins_g);
static const uint8_t first_0x4e6670[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("NearTwinsG::MovedToStart4E6670", 0x4e6670, first_0x4e6670, (&moved_to_start<0x128, false>), &g_near_twins_g);
static const uint8_t first_0x58c320[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb8, 0x00, 0x00, 0x00, 0x56, 0x89};
REWRITE("NearTwinsG::WayOut58C320", 0x58c320, first_0x58c320, (&way_out<0x5d4f70, 0x5d4f10, 0x178, true>), &g_near_twins_g);
static const uint8_t first_0x58c140[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xb8, 0x00, 0x00, 0x00, 0x56, 0x89};
REWRITE("NearTwinsG::WayOut58C140", 0x58c140, first_0x58c140, (&way_out<0x5d4f10, 0x5d4f70, 0x15c, false>), &g_near_twins_g);
static const uint8_t first_0xc2eb20[] = {0x83, 0xec, 0x18, 0x53, 0x8b, 0x5c, 0x24, 0x30, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x24};
REWRITE("NearTwinsG::CubeOpened", 0xc2eb20, first_0xc2eb20, (&cube_opened), &g_near_twins_g);
static const uint8_t first_0xbfa010[] = {0x83, 0xec, 0x14, 0x53, 0x8b, 0x5c, 0x24, 0x28, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x28};
REWRITE("NearTwinsG::FlatOpened", 0xbfa010, first_0xbfa010, (&flat_opened), &g_near_twins_g);
static const uint8_t first_0x70e1e0[] = {0x6a, 0xff, 0x68, 0x91, 0xa9, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsG::PageEnded", 0x70e1e0, first_0x70e1e0, (&page_ended), &g_near_twins_g);
static const uint8_t first_0x99f3e0[] = {0x6a, 0xff, 0x68, 0xc6, 0xf9, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsG::ListPageEnded", 0x99f3e0, first_0x99f3e0, (&list_page_ended), &g_near_twins_g);
static const uint8_t first_0x5964f0[] = {0x6a, 0xff, 0x68, 0x6d, 0x1b, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsG::TwoGuestsFilled", 0x5964f0, first_0x5964f0, (&two_guests_filled), &g_near_twins_g);
static const uint8_t first_0x5874c0[] = {0x6a, 0xff, 0x68, 0x4d, 0x0f, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsG::OneGuestFilled", 0x5874c0, first_0x5874c0, (&one_guest_filled), &g_near_twins_g);
