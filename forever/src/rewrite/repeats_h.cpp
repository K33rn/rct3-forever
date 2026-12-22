// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): what a piece of track is
// written out, a pass of an effect told to the device, a picture file known by its name's end, a day in the language's words, a ride's
// window closed, what stands nowhere any more taken from a scene's lists, a ride's strengths in words, a flare followed, a line
// through a box, a camera looking down, and where a car's body stands.
#include "exact_math.h"
#include "game_text.h"
#include "growing_text.h"
#include "interfaces.h"

namespace {

volatile long g_repeats_h;
using Block = TextBlock *;
using Real = long double;   // (as exact as the game's own steps, which are rounded only where they are kept)
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
void freed(void *room) { ((void(__cdecl *)(void *))0xbce000)(room); }
void ended(void *thing) { if (thing) ask(thing, 0, 1u); }
template <class... A> void print(char *to, const char *form, A... a) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, form, a...); }

// ---- a piece of track written out ----------------------------------------------------------------------------------------------
void __thiscall piece_shown(void *self, void *piece) {
    g_repeats_h++;
    const char *const UNKNOWN = "???";
    const auto label = [self](uint32_t which) { return field<void *>(self, which); };
    const auto says = [&](uint32_t which, const char *words) { tell(0x616260, label(which), words); };
    const auto says_text = [&](uint32_t which, uint32_t written_by, auto... value) {   // (as one of the game's functions writes it)
        Text words;
        tell(0x615d70, label(which), tell<Block *>(written_by, &words.block, value...));
    };
    char words[48];
    if (piece) {
        {
            Text name;
            tell(0x615d70, label(0xe4), ((Block * (__fastcall *)(Block *, uint32_t, uint32_t))0x6be770)(&name.block, field(piece, 0x138), 0));
        }
        print(words, "%d x %d", field(piece, 0x130), field(piece, 0x134));
        says(0xe0, words);
        tell(0x66ce00, self, field(piece, 0x120));
    } else says(0xe4, UNKNOWN), says(0xe0, UNKNOWN);
    const bool is_placed = piece && field<uint8_t>(piece, 0x5c);
    for (uint32_t i = 0; i < 3; i++) {
        if (is_placed) {
            print(words, "%.2f", (double)field<float>(piece, 0x40 + i * 4));
            ((void(__fastcall *)(char *))0x49d480)(words);
            says(0xec + i * 4, words);
        } else says(0xec + i * 4, UNKNOWN);
    }
    enum { A_NUMBER = 0x616270 };
    static const uint32_t WRITTEN_BY[] = {0x49dd30, 0x49dd30, 0x49d580, 0x430be0, 0x49de30, 0x49de30, 0x49de30, 0x49d580, A_NUMBER, 0x430be0, A_NUMBER};
    const bool has_all = piece && field(piece, 0xfc);
    for (uint32_t i = 0; i < 11; i++) {
        const uint32_t which = 0xfc + i * 4;
        if (!has_all) says(which, UNKNOWN);
        else if (WRITTEN_BY[i] == A_NUMBER) tell(A_NUMBER, label(which), field(piece, 0x60 + i * 4));
        else says_text(which, WRITTEN_BY[i], field(piece, 0x60 + i * 4));
    }
}

// ---- a pass of an effect -------------------------------------------------------------------------------------------------------
// what the device is told of how to draw, where it isn't so already; `blends`, `draws_twice`: set when the caller has to
void __thiscall pass_begun(uint8_t *self, uint8_t *blends, uint8_t *draws_twice) {
    g_repeats_h++;
    const auto told = [self](uint32_t what, uint32_t known_at, uint32_t value) {
        if (value == field(self, known_at)) return;
        void *const device = field<void *>(self, 0x24c);
        ((uint32_t(__stdcall *)(void *, uint32_t, uint32_t))field(*(void **)device, 0xe4))(device, what, value);
        field(self, known_at) = value;
    };
    const auto look = [self] { return field<uint8_t *>(self, 0x2134); };
    const auto may = [self] { return field<const uint8_t *>(self, 0x2140); };   // (what the device can)
    const uint8_t *const can = may();
    const bool seen_through = field<float>(look(), 8) < 1.0f, two_sided = field(look(), 0x1c) && can[0x10];
    uint32_t written = can[6] & field(look(), 0x18);
    if (field(look(), 0x40)) {
        if (field(self, 0x4ec) == field(self, 0x21a8)) *draws_twice = 1;
        else if (two_sided && !can[8] && !can[0xb] && !seen_through) *draws_twice = 1;
        else {
            if (two_sided) *blends = 1;
            written &= 7;   // (colours only)
        }
    }
    told(0xa8, 0x420, written);
    told(0x1c, 0x404, may()[5] & field(self, 0x6f0));
    if (self[0x1cb8] & 2 || self[0x1cac] & 2) {
        told(0x1b, 0x2274, seen_through ? 1 : can[8]);
        if (seen_through || can[8]) told(0x13, 0x2278, can[9]), told(0x14, 0x227c, can[0xa]);
        told(0xf, 0x2280, can[0xb]);
        if (can[0xb]) {
            told(0x19, 0x2284, can[0xc]);
            told(0x18, 0x2288, (uint32_t)whole((Real)can[0xd] * field<float>(look(), 8)));
        }
    }
    if (field(self, 0x1cb8)) {
        told(0x16, 0x2270, can[7]);
        told(7, 0x228c, can[0xe]);
        if (can[0xe]) told(0x17, 0x2290, can[0xf]), told(0xe, 0x2294, two_sided);
    }
    if (field(self, 0x1cac)) {
        told(8, 0x414, field(look(), 0xc));
        told(0x9a, 0x410, field(look(), 0x10));
        for (uint32_t i = 0; i < 8; i++) told(0x34 + i, 0x428 + i * 4, field(look(), 0x20 + i * 4));
    }
}

// ---- a picture's file ----------------------------------------------------------------------------------------------------------
bool __stdcall is_picture(Block *name) {
    g_repeats_h++;
    Text ending(no_wide_text());
    const Text known[] = {Text(wide_text("JPEG")), Text(wide_text("BMP")), Text(wide_text("DDS")), Text(wide_text("DIB")), Text(wide_text("HDR")), Text(wide_text("JPG")), Text(wide_text("PFM")),
                          Text(wide_text("PNG")),  Text(wide_text("PPM")), Text(wide_text("TGA")), Text(wide_text("WMV")), Text(wide_text("MPG")), Text(wide_text("MPEG")), Text(wide_text("AVI"))};
    int32_t stop = (int32_t)(*name)->length - 1;
    while (stop >= 0 && (*name)->wide[stop] != '.') stop--;
    if (stop < 0) return false;
    {
        Text rest;
        text_shared(ending.block, *tell<Block *>(0xbd0810, name, &rest.block, stop + 1, ~0u));
    }
    for (const Text &one : known)
        if (tell(0xbce9d0, &ending.block, &one.block) == 0) return true;
    return false;
}

// ---- a day ---------------------------------------------------------------------------------------------------------------------
// its number, and in the languages that have one the word that goes with it
Block *__fastcall day_text(Block *to, uint32_t day) {
    g_repeats_h++;
    GrowingWide text;
    ((void(__fastcall *)(Block *, uint32_t))0xcd23d0)(&text.block, day);
    static const struct { const char *language, *word; } WORDS[] = {{"Korean", "Day_Korean"}, {"Chinese", "Day_Chinese"}, {"Japanese", "Day_Japanese"}, {"SChinese", "Day_SChinese"}};
    for (const auto &one : WORDS) {
        const auto is_it = [&] {
            Text ours;
            Block *const now = ((Block * (__fastcall *)(Block *))0x453630)(&ours.block);
            const Text its(wide_text(one.language));
            return tell(0xbce970, now, &its.block) == 0;
        };
        if (!is_it()) continue;
        const GameTextRef word(one.word);
        uint32_t count = 0;
        while (word.chars[count]) count++;
        text.add(word.chars, count);
        break;
    }
    *to = text.shared();
    return to;
}

// ---- a ride's window closed ----------------------------------------------------------------------------------------------------
void __fastcall ride_window_closed(uint8_t *self) {
    g_repeats_h++;
    field(self, 0) = 0xf33d80, field(self, 4) = 0xf33d6c, field(self, 0xd8) = 0xf33d64, field(self, 0xdc) = 0xf33d5c, field(self, 0xe0) = 0xf33d30;
    self[0x190] = 1;
    void *const park = at<void *>(0x12f4620);
    at(0x10eeab0) = ~0u;
    if (park && field(park, 0x58)) tell(0x484780, park);
    ask(field<void *>(self, 0x12c), 0xfc);
    for (const uint32_t which : (const uint32_t[]){0x12c, 0x128, 0x13c, 0x140, 0x158, 0x154, 0x150, 0x144, 0x148}) ended(field<void *>(self, which));
    for (const uint32_t which : (const uint32_t[]){0x100, 0x104})
        if (void *const its = field<void *>(self, which)) tell(0x6af760, its), freed(its);
    for (const uint32_t which : (const uint32_t[]){0x164, 0x168, 0x15c, 0x160, 0x174, 0x178, 0x16c, 0x170, 0x17c, 0x180, 0x134, 0x138, 0x184, 0x188, 0x194, 0x18c}) ended(field<void *>(self, which));
    if (uint8_t *const track = field<uint8_t *>(self, 0x118)) track[0x2b6] = 0;
    for (const uint32_t which : (const uint32_t[]){0x14c, 0x10c, 0x108}) let_go(field<Block>(self, which));
    tell(0x6b0150, self + 0xe0);
    tell(0x63a9c0, self);
}

// ---- a scene's lists -----------------------------------------------------------------------------------------------------------
// each thing of a list that is not in use any more ended, and its place in the list with it
template <uint32_t ID> void unused_ended(Node *head, uint32_t used_at, bool has_shown, uint32_t reference_gone) {
    for (Node *node = head->next ? head : nullptr; node;) {
        uint8_t *const reference = (uint8_t *)node->value;
        const auto after = [](Node *of) { return of->next->next ? of->next : nullptr; };
        uint8_t *const thing = kept_part<ID>(reference + 4);
        if (thing && has_shown) {   // (what shows it always goes)
            ended(field<void *>(thing, 0x70));
            field(thing, 0x70) = 0;
        }
        if (!thing || thing[used_at] & 1) {
            node = after(node);
            continue;
        }
        Node *const old = node;
        node = after(node);
        unlink(old);
        ended(kept_part<ID>((uint8_t *)old->value + 4));
        if (void *const its = old->value) tell(reference_gone, its), freed(its);
        freed(old);
    }
}
void __fastcall scene_tidied(uint8_t *self) {
    g_repeats_h++;
    const auto list = [self](uint32_t which) { return field<Node *>(self, which); };
    unused_ended<0x12f5264>(list(0x48), 0x40, false, 0x54e110);
    tell(0x54c7a0, self, self + 0x60);
    unused_ended<0x12f52bc>(list(0x78), 0x40, true, 0x54e120);
    tell(0x54c7a0, self, self + 0x90);
    tell(0x54c7a0, self, self + 0xa8);
    unused_ended<0x12f5284>(list(0xc0), 0x40, true, 0x54e130);
    unused_ended<0x12f5294>(list(0xd8), 0x48, false, 0x54e140);
}

// ---- a ride's strengths --------------------------------------------------------------------------------------------------------
Block *__thiscall strengths_text(void *self, Block *to) {
    g_repeats_h++;
    static const float SHARES[] = {0.0f, 0.5f, 1.0f, 1.2f, 1.5f, 1.0f};   // (of what is measured, by how it is run)
    const auto share = [self]() -> Real { return field(self, 0x54) > 5 ? 0.0f : SHARES[field(self, 0x54)]; };
    const auto measured = [self] { return field<void *>(self, 0x58); };
    GrowingWide text(no_wide_text());
    const auto line = [&](uint32_t what, const Block *value) {
        GrowingWide its;
        ((Block * (__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&its.block, at<const uint16_t *>(what), value);
        text.add(its);
    };
    const auto next_line = [&] {
        static const uint16_t LINE_END[] = {'\n', 0};
        if (text.length()) text.add(LINE_END, 1);
    };
    const uint32_t WHAT[] = {0x12fba88, 0x1304cfc, 0x1304714};
    for (uint32_t i = 0; i < 3; i++) {
        const auto value = [&] { return share() * field<float>(measured(), 0x10 + i * 4); };
        if (value() == 0) continue;
        next_line();
        Text number;
        line(WHAT[i], ((Block * (__fastcall *)(Block *, const char *, float))0xcd2520)(&number.block, " %+.2f", kept(value())));
    }
    const auto value = [&] { return (int32_t)whole(share() * field<int32_t>(measured(), 0xc)); };
    if (value()) {
        next_line();
        Text number;
        line(0x12f9810, ((Block * (__fastcall *)(Block *, uint32_t, uint32_t))0x6be770)(&number.block, value(), 0));
    }
    *to = text.shared();
    return to;
}

// ---- a flare followed ----------------------------------------------------------------------------------------------------------
// The flare a light has while it is looked at within an angle: made when it comes into sight, made anew when the side it is seen from
// changes or it has run out, ended when it is out of sight. What it gives back: 2 when it was made anew.
uint32_t __thiscall flare_followed(uint8_t *self, const float *where, uint32_t since, const uint8_t *from) {
    g_repeats_h++;
    uint8_t *const reference = self + 0xe0;
    const auto flare = [=] { return kept_part<0x13ceedc>(reference + 4); };
    const float *const looks = (const float *)(from + 0x70);
    float ahead[4] = {looks[0], looks[1], looks[2]};
    const auto side = [&] { return ((int32_t(__fastcall *)(const float *, const float *))0xb2e900)(ahead, where); };
    const auto angle = [](const float *of) { return kept(((Real(__fastcall *)(const float *))0xb2e960)(of)); };
    const auto made = [&] {
        void *const room = memory(0x78);
        void *const its = room ? tell<void *>(0xb6b0e0, room, 0u, 0u, 0u) : nullptr;
        uint32_t new_one[7];
        tell(0xb63e40, (uint32_t *)new_one, its);
        tell(0xb63dc0, reference, (uint32_t *)new_one);
        tell(0x40f730, (uint32_t *)new_one);
    };
    const auto placed = [&] {
        uint8_t *const its = flare();
        field(its, 0x64) = tell(0xb615d0, self, (const float *)ahead, where);
    };
    const auto shown = [&] {
        if (!(flare()[0x2c] & 1)) tell(0x800860, flare());
        ask(flare(), 0x1c, from);
        self[0xbd] = 1, self[0xfd] = 1;
    };
    const float its_angle = angle(ahead), where_angle = angle(where);
    if (!(__builtin_fabsl(((Real(__stdcall *)(float, float))0xb2e940)(where_angle, its_angle)) > field<float>(self, 0xdc))) {
        self[0xbd] = 0, self[0xfd] = 0;
        if (flare()) {
            flare()[0x74] = 1;
            ended(flare());
        }
        const bool stays = self[0xc2];
        field(self, 0x60) = ~0u, field(self, 0x74) = 0, field<float>(self, 0x78) = -1.0f;
        self[0xfc] = 0;
        field(self, 0x64) = stays;
        return 0;
    }
    if (!flare()) made();
    if (!self[0xfc]) {
        const bool on_the_right = side() >= 0;
        flare()[0x60] = on_the_right;
        self[0xbe] = !on_the_right;
        placed();
        if (!flare()) return 2;
        shown();
        self[0xfc] = 1;
        return 0;
    }
    uint32_t result = 0;
    const bool on_the_right = side() >= 0;
    if (on_the_right == (self[0xbe] != 0)) {   // (it was on the other one)
        self[0xbd] = 0, self[0xfd] = 0;
        flare()[0x74] = 1;
        tell(0xb61580, self);
        if (on_the_right) self[0xfc] = 0;
        ended(flare());
        self[0xfc] = 0;
        result = 2;
    }
    if (!self[0xfc] || tell(0xb61420, flare(), since, from) != 1) return result;
    ended(flare());
    made();
    if (!flare()) return 2;
    placed();
    flare()[0x60] = !self[0xbe];
    shown();
    return result;
}

// ---- a line through a box ------------------------------------------------------------------------------------------------------
// how far along a line its first way into a box is (0 when it starts inside)
bool __fastcall line_meets_box(const float *from, const float *along, const float *low, const float *high, float *how_far) {
    g_repeats_h++;
    float far_to[3];
    for (uint32_t i = 0; i < 3; i++) {
        if (from[i] < low[i]) {
            if (along[i] <= 0) return false;
            far_to[i] = kept(((Real)low[i] - from[i]) / along[i]);
        } else if (from[i] > high[i]) {
            if (along[i] >= 0) return false;
            far_to[i] = kept(((Real)high[i] - from[i]) / along[i]);
        } else far_to[i] = 0;
    }
    if (far_to[0] <= 0 && far_to[1] <= 0 && far_to[2] <= 0) {
        *how_far = 0;
        return true;
    }
    const auto meets = [&](uint32_t side) {   // the box's side across that way, met within the box
        const Real t = far_to[side];
        if (!(t > 0)) return false;
        const uint32_t a = side == 0 ? 1 : 0, b = side == 2 ? 1 : 2;
        const Real at_a = t * along[a] + from[a];
        const float at_b = kept(t * along[b] + from[b]);
        if (!(at_a >= low[a] && at_a <= high[a] && at_b >= low[b] && at_b <= high[b])) return false;
        *how_far = far_to[side];
        return true;
    };
    enum { X, Y, Z };   // the nearest first
    const bool x_y = far_to[X] < far_to[Y], x_z = far_to[X] < far_to[Z], y_z = far_to[Y] < far_to[Z];
    if (x_y && x_z) return meets(X) || (y_z ? meets(Y) || meets(Z) : meets(Z) || meets(Y));
    if (x_y) return meets(Z) || meets(X) || meets(Y);
    if (y_z) return meets(Y) || (x_z ? meets(X) || meets(Z) : meets(Z) || meets(X));
    return meets(Z) || meets(Y) || meets(X);
}

// ---- a camera looking down -----------------------------------------------------------------------------------------------------
void __thiscall camera_set(uint8_t *self, uint8_t *camera) {
    g_repeats_h++;
    struct Row { float v[3], unused; };
    const auto turned_and_moved = [camera] { field<uint16_t>(camera, 0x1a4) |= camera[0x1a7] ? 3 : 2; };   // (what has to be worked out again)
    const auto row = [camera](uint32_t i, const float *from) {
        for (uint32_t k = 0; k < 3; k++) field<float>(camera, 0x120 + i * 0x10 + k * 4) = from[k];
    };
    const auto above = [&](const float *place, float by) {
        field<float>(camera, 0x160) = place[0], field<float>(camera, 0x164) = kept((Real)place[1] + by), field<float>(camera, 0x168) = place[2];
        turned_and_moved();
        Row rows[4] = {{{1, 0, 0}}, {{0, 1, 0}}, {{0, 0, 1}}, {{0, 0, 0}}};
        const Row right = {{1, 0, 0}}, down = {{0, -1, 0}};
        tell(0xbed970, (Row *)rows, &down, &right);
        for (uint32_t i = 0; i < 3; i++) row(i, rows[i].v);
        field(camera, 0x150) = 0;
        turned_and_moved();
    };
    uint32_t place[4];
    place[3] = 0x7f7fffff;
    switch (field(self, 0x144)) {
    case 0: case 4:   // above a ride
        tell(0x843c30, field<uint8_t *>(self, 0x5c4) + 0x40, (uint32_t *)place);
        return above((const float *)place, 100);
    case 1:           // above one of its cars
        tell(0x4bbd40, field<void *>(self, 0x148), (uint32_t *)place);
        return above((const float *)place, 20);
    case 2: case 3: case 5:   // where it was left
        for (uint32_t k = 0; k < 3; k++) field(camera, 0x160 + k * 4) = field(self, 0x6f0 + k * 4);
        turned_and_moved();
        for (uint32_t i = 0; i < 3; i++) row(i, (const float *)(self + 0x700 + i * 0x10));
        field(camera, 0x150) = field(self, 0x730);
        turned_and_moved();
        return;
    default: return;
    }
}

// ---- a car's body --------------------------------------------------------------------------------------------------------------
struct Matrix { float v[16]; };
Matrix *__thiscall body_place(uint8_t *self, Matrix *to) {
    g_repeats_h++;
    Matrix place = {{1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}};
    enum { HEIGHT = 13 };
    if (void *const path = field<void *>(self, 0x16c)) {
        const uint32_t kind = field<uint16_t>(path, 8);
        const auto by = [&](uint32_t function, uint32_t a, uint32_t b) {
            Matrix room;
            const uint32_t second = tell(0x838b60, self), first = tell(0x838ac0, self);
            place = *((const Matrix *(__fastcall *)(Matrix *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))function)(&room, path, first, second, a, b, field(self, 0x18c));
        };
        if (kind == 1 || kind == 2 || kind == 6 || kind == 8) {
            by(0x85cc50, field(self, 0x210), field(self, 0x20c));
            const auto train = [self] { return kept_part<0x13063bc>(self + 0x1f0); };
            if (train() && train()[0x8b] && ask(train(), 0x30) != 3) place.v[HEIGHT] = field<float>(self, 0x218);
        } else {
            const int32_t height = field<int32_t>(self, 0x1d8);
            by(0x85db30, height, field(self, kind == 3 || kind == 5 || kind == 7 ? 0x188 : 0x17c));
            if (self[0x114]) place.v[HEIGHT] = kept(height);
        }
    }
    *to = place;
    return to;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x66d5c0[] = {0x6a, 0xff, 0x68, 0x30, 0x7b, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsH::PieceShown", 0x66d5c0, first_0x66d5c0, (&piece_shown), &g_repeats_h);
static const uint8_t first_0xc90990[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x34, 0x21, 0x00, 0x00};
REWRITE("RepeatsH::PassBegun", 0xc90990, first_0xc90990, (&pass_begun), &g_repeats_h);
static const uint8_t first_0x41d080[] = {0x6a, 0xff, 0x68, 0x85, 0x68, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsH::IsPicture", 0x41d080, first_0x41d080, (&is_picture), &g_repeats_h);
static const uint8_t first_0x442570[] = {0x6a, 0xff, 0x68, 0x4d, 0x96, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsH::DayText", 0x442570, first_0x442570, (&day_text), &g_repeats_h);
static const uint8_t first_0x4d7fc0[] = {0x6a, 0xff, 0x68, 0xeb, 0x49, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsH::RideWindowClosed", 0x4d7fc0, first_0x4d7fc0, (&ride_window_closed), &g_repeats_h);
static const uint8_t first_0x552240[] = {0x51, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x48, 0x8b, 0x08, 0x33, 0xed, 0x3b};
REWRITE("RepeatsH::SceneTidied", 0x552240, first_0x552240, (&scene_tidied), &g_repeats_h);
static const uint8_t first_0xa31430[] = {0x6a, 0xff, 0x68, 0x41, 0xd0, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsH::StrengthsText", 0xa31430, first_0xa31430, (&strengths_text), &g_repeats_h);
static const uint8_t first_0xb64800[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x3c, 0x6d, 0xe9, 0x00, 0x64};
REWRITE("RepeatsH::FlareFollowed", 0xb64800, first_0xb64800, (&flare_followed), &g_repeats_h);
static const uint8_t first_0xcda7f0[] = {0xd9, 0x01, 0x83, 0xec, 0x0c, 0x56, 0x8b, 0x74, 0x24, 0x14, 0xd8, 0x1e, 0x57, 0x8b};
REWRITE("RepeatsH::LineMeetsBox", 0xcda7f0, first_0xcda7f0, (&line_meets_box), &g_repeats_h);
static const uint8_t first_0x4ef280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x8b, 0x81};
REWRITE("RepeatsH::CameraSet", 0x4ef280, first_0x4ef280, (&camera_set), &g_repeats_h);
static const uint8_t first_0x83a160[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x98, 0x00, 0x00, 0x00, 0x56, 0x8b};
REWRITE("RepeatsH::BodyPlace", 0x83a160, first_0x83a160, (&body_place), &g_repeats_h);
