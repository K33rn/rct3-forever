// Fifty-odd more functions that ask what a thing refers to: trains put in order, a coaster's pieces gone through, sounds, texts with a thing's name
// put in, what is made when there is none yet.
#include "referred.h"

namespace {

volatile long g_repeats_zzzu;

struct Place { float x, y, z; };
struct Turned { float rows[4][4]; };
Text *lowered(Text *to, const Block *from) { return ((Text * (__fastcall *)(Text *, const Block *))0xcd27d0)(to, from); }
void said(const Text &message, const Text &title) { ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title); }
void put_in(Text &in, const Text &place, const Text &what) { ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&in, &place, &what); }
void freed(void *room) { ((void(__cdecl *)(void *))0xbce010)(room); }
void made_nothing(void *&thing) {
    deleted(thing);
    thing = nullptr;
}
uint8_t *lines_of(uint8_t *ride) { return of<uint8_t *>(0x59b030, ride); }
bool is_passed(float from, float at_, float speed, float spot) { return ((uint8_t(__stdcall *)(float, float, float, float))0x59a1e0)(from, at_, speed, spot) != 0; }
void does_next(void *self, void *what) { tell(0xb47380, of<void *>(0xb7a5a0, self), what); }
// where a bone of a model is, by its name
int32_t bone_of(void *model, const char *name) {
    const Text its(wide_text(name));
    return ask<int32_t>(model, 4, &its, 0u);
}

// ---- 0xb2d3f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall greeting_done(uint8_t *self, uint32_t) {
    g_repeats_zzzu++;
    uint8_t &is_met = self[0xb4], &is_waiting = self[0xb5], &is_done = self[0xb6];
    if (is_done) {
        uint8_t *const other_one = is_met ? other<0x13d0680>(self, 0x94) : nullptr;
        if (other_one) tell(0xbad230, other_one, in(self, 0xb0));
        tell(0xb7aad0, self, 0u);
        return;
    }
    if (!self[0x41] || self[0x40]) return;
    if (is_waiting) {
        does_next(self, of<void *>(0xb7e920, in<void *>(self, 0x90)));
        is_waiting = 0;
        return;
    }
    const uint32_t which = singleton<int32_t>(0x4751e0) % 2 ? 6 : 7;
    does_next(self, ((void *(__fastcall *)(uint32_t, uint32_t))0xb7e830)(which, 0));
    is_done = 1;
    is_waiting = 0;
}

// ---- 0x7855e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { HELD = 0x1342768, HANDS = 7 };
struct Hand { uint32_t kind; uint8_t *handle; uint32_t unknown[3]; };   // a reference that does not keep the part
static_assert(sizeof(Hand) == 0x14);
Hand &hand(uint8_t *self, uint32_t i) { return in<Hand>(self, 0x5c + i * sizeof(Hand)); }
uint32_t flags_of(uint8_t *held) { return in(in<void *>(held, 0xa0), 0x28); }
void __fastcall hands_filled(uint8_t *self) {
    g_repeats_zzzu++;
    enum : uint32_t { NEEDS_BOTH = 0x60 };
    for (uint32_t i = 0; i < HANDS; i++) {
        uint8_t *const held = part_of(&hand(self, i).handle, HELD);
        if (held && (flags_of(held) & NEEDS_BOTH) == NEEDS_BOTH) tell(0x783e40, self, i, other<HELD>(self, 0x120));
    }
}
// ---- 0x7853a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall hand_emptied(uint8_t *self) {
    g_repeats_zzzu++;
    enum : uint32_t { IS_LITTER = 0x80 };
    for (uint32_t i = 0; i < HANDS; i++) {
        uint8_t *const held = part_of(&hand(self, i).handle, HELD);
        if (!held || !(flags_of(held) & IS_LITTER)) continue;
        ((Reference *)&hand(self, i))->let_go();
        tell(0x7838d0, self, i);
        of(0x7caf00, other<PERSON>(self, 0x104));
        return true;
    }
    return false;
}

// ---- 0x5c7280 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall piece_as_long(uint8_t *self, uint32_t size, bool is_back) {
    g_repeats_zzzu++;
    for (uint8_t *piece = self; piece; piece = is_back ? piece_before(piece) : piece_after(piece)) {
        uint32_t its[0x10];
        of(0xbc51e0, its);
        tell(0x847530, piece + 0x40, 1u, its);
        if (of(0xbc6ec0, its) == size) return piece;
        if (uint8_t *const found = of<uint8_t *>(0x5c6e30, piece)) return found;
    }
    return nullptr;
}

// ---- 0xbaeb30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void bone_place(void *model, int32_t bone, Turned *to) {
    Turned room;
    *to = *ask<const Turned *>((uint8_t *)model + 8, 8, &room, bone);
}
void __thiscall inspection_place(uint8_t *self, void *who, Turned *to) {
    g_repeats_zzzu++;
    const int32_t many = in<int32_t>(self, 0x1d8);
    if (!who || many <= 1) return;
    void *const model = in<void *>(design_of(in<Reference *>(self, 0x1d4)[many - 1].its<PLACED>()), 0x84);
    const int32_t bone = bone_of(model, "InspectionPoint01");
    if (bone >= 0) bone_place(model, bone, to);
}
// ---- 0x5a3f50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall inspection_place_beside(uint8_t *self, Turned *to, uint32_t which) {
    g_repeats_zzzu++;
    uint8_t is_left = 1;
    void *const found = tell<void *>(0x559fb0, tell<void *>(0x532dc0, self, which), &is_left);
    uint8_t *const piece = found ? of<uint8_t *>(0x5c00c0, found) : nullptr;
    if (!piece) return false;
    const auto model = [piece] { return in<uint8_t *>(design_of(piece), 0x84); };
    int32_t bone;
    {
        const Text name(wide_text(is_left ? "InspectionPointLeft" : "InspectionPointRight"));
        bone = ask<int32_t>(model() + 8, 0, &name);
    }
    if (bone < 0) return false;
    bone_place(model(), bone, to);
    return true;
}

// ---- 0x9bd260 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void opened_rows_shut(uint8_t *self, uint8_t *window) {   // (and those in them)
    const auto rows = [window] { return in<void *>(window, 0x154); };
    const uint32_t group = in(rows(), 0xfc);
    if (group == (uint32_t)(uintptr_t)other<0x1341524>(self, 0x20)) {
        tell(0x9bb8e0, rows(), 0u);
        of(0x6b0990, window);
    }
    const uint32_t row = in(rows(), 0x104);
    if (row == (uint32_t)(uintptr_t)other<0x1341548>(self, 4)) {
        tell(0x9bb9f0, rows(), 0u);
        of(0x6b0990, window);
    }
    for (int32_t i = 0; i < in<int32_t>(self, 0x50); i++) opened_rows_shut(in<uint8_t **>(self, 0x4c)[i], window);
}
void __thiscall rows_shut(uint8_t *self, uint8_t *window) {
    g_repeats_zzzu++;
    opened_rows_shut(self, window);
}

// ---- 0xb87450 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pieces_visited(uint8_t *self, void *visitor) {
    g_repeats_zzzu++;
    const auto visited = [&](uint8_t *piece) { ask(visitor, 0, piece ? piece + 0x40 : nullptr, self); };
    if (other<PLACED>(self, 0x60)) visited(other<PLACED>(self, 0x60));
    if (other<PLACED>(self, 0x7c)) visited(other<PLACED>(self, 0x7c));
    for (int32_t i = 0; i < in<int32_t>(self, 0x9c); i++) visited(in<Reference *>(self, 0x98)[i].its<PLACED>());
}

// ---- 0xa894c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall whole_cost(uint8_t *self) {
    g_repeats_zzzu++;
    uint32_t sum = 0;
    for (int32_t i = 0; i < in<int32_t>(self, 0xd0); i++) {
        const auto one = [self, i] { return in<Reference *>(self, 0xcc)[i].its<0x13cde74>(); };
        if (one()) sum += of(0x4bfa20, one());
    }
    return sum;
}

// ---- 0x564270 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *rider(uint8_t *self, int32_t i) { return in<Reference *>(self, 0xc0)[i].its<RIDER>(); }
void __thiscall riders_lean(uint8_t *self, uint32_t) {
    g_repeats_zzzu++;
    enum : uint32_t { STILL = 1, BACK = 2, FORWARD = 3, IS_LYING = 4 };
    constexpr float QUICK = 0.1f;
    if (in(rider(self, 0), 0x388) == IS_LYING) return;
    const float &faster = in<float>(self, 0x184);
    const uint32_t way = faster > QUICK ? FORWARD : faster < -QUICK ? BACK : STILL;
    for (int32_t i = 0; i < in<int32_t>(self, 0xc4); i++) tell(0x50b450, rider(self, i), way);
}
// ---- 0x5636a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall seats_many(uint8_t *self) {
    g_repeats_zzzu++;
    int32_t many = 0;
    for (int32_t i = 0; i < in<int32_t>(self, 0xc4); i++) {
        made_known(rider(self, i));
        many += in<int32_t>(rider(self, i), 0x7b4);
    }
    return many;
}

// ---- 0x6b0230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall skin_used(void *self, uint8_t *item, uint32_t how) {
    g_repeats_zzzu++;
    void *const skin = in<void *>(item, 8);
    if (skin && !in(skin, 4)) {
        Text message(wide_text("No texture for skin item "));
        tell(0xbd0160, &message, item + 0x18);
        const Text title(wide_text("Missing skin texture"));
        said(message, title);
    } else tell(0x6b01e0, self, skin, how);
}

// ---- 0x743e10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Saved {
    Block folder;
    struct { void *next; uint32_t many; void *none; } files;   // a list with nothing in it
    void *end, *last;
    uint32_t unknown18;
};
Saved *__fastcall people_folder(Saved *self) {
    g_repeats_zzzu++;
    {
        Text own, all, start, whole_path;
        const Block &its = *of<Block *>(0x458150, &own);
        joined(*joined(*joined(*of<Block *>(0x458130, &all), &start.block, "\\"), &whole_path.block, its), &self->folder, "\\Peeps");
    }
    self->files = {&self->end, 0, nullptr};
    self->end = nullptr;
    self->last = &self->files;
    self->unknown18 = 0;
    at<void *>(0x13064a4) = self;
    return self;
}

// ---- 0x463530 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall smoke_blown(uint8_t *self, uint32_t what, uint32_t how) {
    g_repeats_zzzu++;
    if (!other<0x1106e80>(self, 0x24)) {
        void *const room = memory(0x58);
        made_known(room ? tell<void *>(0x462280, room, 0u, 0u, 0u) : nullptr);
    }
    tell(0x462b40, other<0x1106e80>(self, 0x24), what, how);
}

// ---- 0x5eed40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall next_piece_tried(uint8_t *self) {
    g_repeats_zzzu++;
    enum : uint32_t { FLAT = 3, CAN_END = 0x40, STEEP = 7, ENDS = 2, FEW = 3 };
    const auto builder = [self] { return of<void *>(0x5ec260, self); };
    if (!other<PIECE>(self, 0x100)) return;
    void *const shape = ask<void *>(other<PIECE>(self, 0x100) + 0x40, 0x94);
    if ((in(shape, 0x10) != FLAT && !(in(shape, 0x18) & CAN_END)) || in(shape, 0x64) == STEEP || in<int32_t>(builder(), 0xa8) > 0) self[0x12d] = 1;
    else if (of<uint8_t>(0x5eba30, self)) {
        in(self, 0x134) = ENDS;
        tell(0x5f22f0, builder(), self);
        return;
    }
    tell(0x5f22f0, builder(), self);
    const auto many = [self] { return of<int32_t>(0x5f17e0, of<void *>(0x5ec2c0, self)); };
    if (many() < (int32_t)FEW) of(0x5eecb0, self);
    else {
        const int32_t choices = many() - 2;
        const int32_t one = singleton<int32_t>(0x4751e0) % choices + 2;
        in(self, 0x120) = in(self, 0x124) = in(self, 0x128) = 0;
        in<int32_t>(self, 0x11c) = one;
    }
    of(0x5ede30, self);
    tell(0x5f21a0, builder(), self);
}

// ---- 0x7de330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall staff_seated(uint8_t *self, uint32_t time) {
    g_repeats_zzzu++;
    enum : uint32_t { SITTING = 8, RISES = 0xc };
    const auto seat = [self] { return other<SEAT>(self, 0x2bc); };
    const uint32_t &state = in(self, 0x190);
    if (!seat()) tell(0x7cd220, self, 0u, 0u);
    if (state == SITTING) {
        in<Turned>(self, 0x50) = in<Turned>(seat(), 0x70);
        if (in(self, 0x194) == RISES) ask(self, 0x12c, time);
    }
    if (state) return;
    in(self, 0x1a4) = 0;
    ask(self, 0x13c);
    in(self, 0xb8) = in(self, 0x318);
    in(self, 0xbc) = 0;
    if (in(self, 0x274)) tell(0x7dc790, self + 0x270, 0u);
}

// ---- 0x4c06c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall names_put_in(uint8_t *self, Text *into) {
    g_repeats_zzzu++;
    const auto name_for = [&](const char *mark) {
        const Text place(wide_text(mark));
        Text its;
        const Text &name = *ask<const Text *>(self + 0x50, 0, &its);
        put_in(*into, place, name);
    };
    name_for("%RIDENAME%");
    name_for("%NAME%");
}

// ---- 0xa7d8a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_part_made(uint8_t *self, void *scenery) {
    g_repeats_zzzu++;
    kept_anew(self + 0xe8, 0xf30b38, scenery, 0x4aa760);
    made_known(self);
    if (!piece_of(self, 0x1ac)) {
        void *const room = memory(0x130);
        kept_anew(self + 0x1ac, 0xf30b3c, room ? tell<void *>(0x84cae0, room, 0u, 0u, 0u) : nullptr, 0x4aa7e0);
        ask(piece_of(self, 0x1ac) + 0x40, 0x80, *in<uint32_t *>(in<void *>(self, 0x1a8), 4), 0u, 0u, 0u, 0u, 0u, 1u);
        tell(0x84b150, piece_of(self, 0x1ac) + 0x40, self);
    }
    ask(self, 0x28);
}
// ---- 0x4af1f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_part_made(uint8_t *self, void *scenery) {
    g_repeats_zzzu++;
    kept_anew(self + 0xe8, 0xf30b38, scenery, 0x4aa760);
    const auto its = [self] { return other<0x12f4b34>(self, 0xe8); };
    text_shared(in<Block>(self, 0x3a0), in<Block>(its(), 0xb4));
    {
        Text moves;
        text_shared(in<Block>(self, 0x3a4), *joined(in<Block>(its(), 0xb8), &moves.block, ":anr"));
    }
    made_known(self);
    ask(self, 0x28);
}

// ---- 0x6e5a80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall share_said(uint8_t *self, Text *to) {
    g_repeats_zzzu++;
    Text number, start, with, whole_text;
    const Block &its = *numbered(&number.block, in<int32_t>(self, 0x70));
    joined(*joined(*joined(*of<Block *>(0x6e5860, &start), &with.block, ": "), &whole_text.block, its), &to->block, "%");
    return to;
}

// ---- 0x5117e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall bone_or_said(uint8_t *self, void *model, const Text *name) {
    g_repeats_zzzu++;
    const int32_t bone = ask<int32_t>(model, 0, name);
    if (bone != -1) return bone;
    Text message;
    {
        Text start, with;
        joined(*joined(*joined("missing bone ", &start.block, name->block), &with.block, " for car "), &message.block, *in<const char **>(self, 0x414));
    }
    const Text title(wide_text("missing bone"));
    said(message, title);
    return bone;
}

// ---- 0xa85490 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall light_of(uint8_t *self) {
    g_repeats_zzzu++;
    uint8_t *const own = other<0x13ce3f8>(self, 0x30);
    return own ? own : of<uint8_t *>(0xac2c50, singleton(0x477870));
}

// ---- 0xa51d90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall scenario_title(Text *to, int32_t which) {
    g_repeats_zzzu++;
    Text name;
    {
        Text number;
        const Block &its = *tell<Block *>(0xa51a80, &number, which + 1);
        const Text start(wide_text("Scenario"));
        Text with;
        joined(*joined(start.block, &with.block, its), &name.block, "_Title");
    }
    const Bytes called(name.block);
    const GameTextRef found(*(const Text *)&called);
    to->block = words_of(found);
    return to;
}

// ---- 0xb70920 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Beside { Beside *next; uint32_t unknown; Reference *who; };   // (one with none after it is the list's end)
float __thiscall crowding_of(uint8_t *self, uint8_t *animal) {   // how much those of its kind and beside it count
    g_repeats_zzzu++;
    enum : uint32_t { GROUP_ID = 0x13cea98, IS_AWAY = 8 };
    struct Row { uint8_t is_used, unknown[3]; uint8_t *animal; uint32_t unknown8; };
    float sum = 0;
    void *const kinds = singleton(0x491140);
    for (int32_t i = 0; i < in<int32_t>(self, 0x60); i++) {
        const Row &row = in<Row *>(self, 0x54)[i];
        if (!row.is_used || in(row.animal, 0xa8) & IS_AWAY) continue;
        const uint32_t kind = tell(0xb9aae0, kinds, row.animal);
        if (tell(0xb9aae0, kinds, animal) != kind) continue;
        uint8_t *const one = in<Row *>(self, 0x54)[i].animal;
        uint8_t *const group = of<uint8_t *>(0xb37d00, animal), *const its = of<uint8_t *>(0xb37d00, one);
        const auto counted = [&sum](float much, uint8_t *who) { sum = kept((Exact)much / (who[0xfc] ? 2.0f : 1.0f) + sum); };
        if (its == other<GROUP_ID>(group, 0x5c)) counted(0.3f, animal);
        else if (its == other<GROUP_ID>(group, 0x78)) counted(0.1f, animal);
        else
            for (const Beside *next_to = of<const Beside *>(0xb53830, group); next_to;) {
                if (its == next_to->who->its<GROUP_ID>()) counted(0.3f, of<uint8_t *>(0xb53710, next_to->who->its<GROUP_ID>()));
                next_to = next_to->next->next ? next_to->next : nullptr;
            }
    }
    return sum;
}

// ---- 0x4b6b90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall track_listed(uint8_t *self) {
    g_repeats_zzzu++;
    struct Row { uint32_t words[5]; };
    struct Rows { Row *all; int32_t room; } &rows = in<Rows>(self, 0x68);
    int32_t &many = in<int32_t>(self, 0x64);
    many = 0;
    in(self, 0x60) = ~0u;
    in(self, 0x70) = 0;
    if (!of<uint8_t>(0x4b51e0, self)) {
        ask(self + 0xc, 0x20);
        return;
    }
    uint8_t *const first = of<uint8_t *>(0x5d4fd0, lines_of(other<RIDE>(other<TRAIN>(self, 0x44), 0x360)));
    for (uint8_t *piece = first; piece;) {
        if (rows.room <= many) tell(0x4b6760, &rows, many + 5);
        tell(0x4b5060, &rows.all[many], piece);
        piece = piece_before(piece);
        if (piece == first) break;   // (the last is not counted then)
        many++;
    }
}

// ---- 0x56f5c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall station_passed(uint8_t *self, const float *way) {
    g_repeats_zzzu++;
    enum : uint32_t { LEAVING = 0x16, GOES = 0xd, WAITS = 0xe };
    struct Spot { uint32_t unknown; float place; uint32_t unknown8, which, unknown10; };
    const auto line = [self] { return other<LINE>(self, 0xd8); };
    for (int32_t i = 0; i < in<int32_t>(line(), 0x128); i++) {
        if (!(in<float>(self, 0x70) > 0) || !is_passed(way[1], in<float>(self, 0x68), in<float>(self, 0x70), in<Spot *>(line(), 0x124)[i].place)) continue;
        in(self, 0x228) = in<Spot *>(of<void *>(0x564420, self), 0x124)[i].which;
        if (!of<uint8_t>(0x56a530, self)) ask(self, 0x34, (uint32_t)WAITS);
        else if (in(self, 0x60) != LEAVING) ask(self, 0x34, (uint32_t)GOES);
        return;
    }
}

// ---- 0x4c5340 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Place *__fastcall station_place(Place *to, uint8_t *self, uint32_t which) {
    g_repeats_zzzu++;
    struct { Place its; float how_far; } found;
    found.how_far = 3.402823466e+38f;
    const uint32_t part = in(tell<void *>(0x59e1f0, other<RIDE>(self, 0x360), which), 0x10);
    tell(0x5da220, lines_of(other<RIDE>(self, 0x360)), part, 0u, &found, 0u, 0u, 0.5f, 0u, 0u, 0u, 0u, 0u);
    *to = found.its;
    return to;
}

// ---- 0x4cdf90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall choice_kept(uint8_t *self) {   // of a train, and of a car in it
    g_repeats_zzzu++;
    const auto ride = [self] { return other<TRAIN>(self, 0x38); };
    int32_t &train = in<int32_t>(self, 0x54), &car = in<int32_t>(self, 0x58);
    if (!ride()) {
        ask(self + 4, 0x18, 1u);
        return false;
    }
    bool is_another = false;
    if (train < 0 || train >= in<int32_t>(ride(), 0x6b0)) train = 0, is_another = true;
    void *const its = tell<void *>(0x5a7300, ride(), train);
    if (!its) return false;
    if (car < 0 || car >= in<int32_t>(its, 0xc4)) car = 0, is_another = true;
    if (is_another) {
        in(self, 0x5c) = 0;
        ask(self + 4, 0x14);
    }
    return true;
}

// ---- 0x5c1890 ------------------------------------------------------------------------------------------------------------------------------------------------------------
float __fastcall time_after(uint8_t *self) {   // by the piece before it and which way each is gone
    g_repeats_zzzu++;
    enum : uint32_t { UP = 1, DOWN = 2, WAYS = 6 };
    static const float AFTER_UP[] = {3, 5, 7, 2, 1, 0.5f}, AFTER_DOWN[] = {2, 1, 0.5f, 3, 5, 7};
    constexpr float USUAL = 2.3f;
    const auto shape = [](uint8_t *piece) { return ask<void *>(piece + 0x40, 0x94); };
    uint32_t way = in(shape(piece_before(self)), 0x14);
    if (piece_before(self)[0x190]) way = ((uint32_t(__fastcall *)(uint32_t))0xbc4810)(way);
    if (way != UP && way != DOWN) return USUAL;
    const bool is_turned = self[0x190];
    const uint32_t which = in(shape(self), is_turned ? 0xc : 8) - 1;
    return which < WAYS ? (way == UP ? AFTER_UP : AFTER_DOWN)[which] : USUAL;
}

// ---- 0xb11270 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __stdcall texts_differ(Block one, Block another) {   // (both are let go here)
    g_repeats_zzzu++;
    const Text first(another), second(one);
    const uint8_t is_plain = 0;
    return tell(0xcd5150, (void *)&is_plain, &second, &first);
}

// ---- 0x64b400 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall choosing_ended(uint8_t *self) {
    g_repeats_zzzu++;
    in(self, 0) = 0xf4bf58;
    in(self, 4) = 0xf4bf44;
    if (uint8_t *const its = other<0x1306920>(self, 0xd8)) {
        const uint32_t which = in(in<void *>(self, 0x100), 0x188);
        const uint32_t found = tell(0x773710, its, which);
        *in<uint32_t *>(self, 0xf4) = found;
    }
    made_nothing(in<void *>(self, 0xf8));
    made_nothing(in<void *>(self, 0xfc));
    made_nothing(in<void *>(self, 0x100));
    reference_gone(self, 0xd8);
    of(0x63a9c0, self);
}

// ---- 0x72caf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall design_dropped(uint8_t *self) {
    g_repeats_zzzu++;
    if (!in(in<void *>(self, 0xac), 0xc)) return;   // nothing is held
    uint8_t *const design = part_of(self + 0xac, ATTRACTION);
    tell(0x83fc50, singleton(0x841750), design);
    ((Reference *)(self + 0xa8))->let_go();
}

// ---- 0x5da330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall line_ends_found(uint8_t *self) {
    g_repeats_zzzu++;
    enum : uint32_t { TABLE = 0xf35618, ASSIGN = 0x4e6410 };
    for (uint8_t *piece = of<uint8_t *>(0x5d4fd0, self); piece;) {
        uint8_t *const next = piece_before(piece);
        tell(0x5c5f80, piece, 1u);
        piece = next;
        if (piece && piece == other<PIECE>(self, 0x6c)) break;
    }
    uint8_t *const first = of<uint8_t *>(0x5d4fd0, self), *const last = of<uint8_t *>(0x5d5030, self);
    kept_anew(self + 0x6c, TABLE, last, ASSIGN);
    kept_anew(self + 0x88, TABLE, first, ASSIGN);
}

// ---- 0x985ae0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sound_goes_on(uint8_t *self, int32_t time) {
    g_repeats_zzzu++;
    const auto its = [self] { return part_of(self + 0x80, 0x13412b8); };
    const auto step = [self] { return of<uint8_t *>(0x984900, self); };
    int32_t &gone = in<int32_t>(self, 0x90), &owed = in<int32_t>(self, 0x98);
    if (!its() || !its()[0x4d]) of(0x9857e0, self);
    if (!its()) return;
    void *const sounds = at<void *>(0x1305dd8) ? at<void *>(0x1305dd8) : singleton(0x6c1da0);
    if (tell<uint8_t>(0x6bce00, sounds, time, 0xfu, 0u, 0u)) {
        gone += owed + time;
        owed = 0;
    }
    void *const next = in<void *>(its(), 0x48);
    if (next && part_in(next, 0x13412fc)) return;
    if (gone < ask<int32_t>(step(), 0x10)) return;
    gone -= ask<int32_t>(step(), 0x10);
    of(0x593700, self + 0x4c);
    uint8_t *const now = step();
    now[0x4e] = 1;
    ask(now, 0xc);
    of(0x9817b0, step());
    of(0x9857e0, self);
}

// ---- 0x581750 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Joint { int32_t bone, which; uint32_t unknown8; };
struct Joints { Joint *all; int32_t many; };
void __thiscall robot_joints_found(Joints *self, uint8_t *model) {
    g_repeats_zzzu++;
    enum : uint32_t { TURNED = 0x581730 };   // (told as the bone is set)
    for (int32_t i = 0; i < self->many; i++) {
        Text name;
        {
            Text number;
            const Block &its = *numbered(&number.block, i + 1);
            const Text robot(wide_text("IK_RobotJoint"));
            Text start;
            joined(*joined(robot.block, &start.block, i + 1 > 9 ? "" : "0"), &name.block, its);
        }
        const int32_t bone = ask<int32_t>(model + 8, 0, &name);
        if (bone < 0) return;
        self->all[i].bone = bone;
        self->all[i].which = i;
        tell(0x867c80, model, bone, 0u, (uint32_t)TURNED, i, self);
    }
}

// ---- 0x500d10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall walk_along_track(uint8_t *self, bool is_back) {
    g_repeats_zzzu++;
    enum : uint32_t { NONE = 0, LINE_ENDS = 2, IS_THERE = 5 };
    uint32_t &state = in(self, 0xb0);
    void *const on = in<void *>(self, 0xb4);
    if (!on || !in(on, 0x70) || !tell<uint8_t>(0x4ff730, self, (uint32_t)is_back)) {
        if (void *const ride = in<void *>(self, 0xbc)) tell(0x59ab70, ride, self + 0x28);
        in(self, 0xbc) = in(self, 0xb8) = 0;
        state = NONE;
        return;
    }
    uint8_t *&piece = in<uint8_t *>(self, 0xc4);
    piece = is_back ? piece_after(piece) : piece_before(piece);
    if (!piece) state = is_back ? IS_THERE : LINE_ENDS;
    else if (piece == in<uint8_t *>(self, 0xc0) || piece[0xd4]) state = IS_THERE;
}

// ---- 0x5a38d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall track_refund(uint8_t *self) {
    g_repeats_zzzu++;
    enum : uint32_t { ALL_BACK = 0x40 };
    constexpr float USUAL = 0.7f, WHOLE = 1;
    float sum = 0;
    for (uint8_t *line = lines_of(other<RIDE>(self, 0x360)); line; line = of<uint8_t *>(0x5d4970, line))
        for (uint8_t *piece = of<uint8_t *>(0x5d4f10, line); piece; piece = piece_before(piece)) {
            if (!piece[0xd4]) sum = kept((Exact)ask<int32_t>(piece + 0x40, 0x6c, self) + sum);
            if (of<uint8_t *>(0x5d4f70, line) == piece) break;
        }
    return -whole((Exact)sum * (in(self, 0xe4) & ALL_BACK ? WHOLE : USUAL));
}

// ---- 0x66cce0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall translations_read(uint8_t *self) {
    g_repeats_zzzu++;
    if (void *&letters = in<void *>(self, 0xdc)) {
        freed(letters);
        letters = nullptr;
    }
    in(self, 0xe0) = 0;
    {
        Text name;
        struct { uint32_t kind; uint8_t *who; Text file; } heard = {0xf4f39c, self, Text()};
        joined(*tell<Block *>(0x66bbb0, in<void *>(self, 0xd4), &name), &heard.file.block, ":trr");
        tell(0xbe83b0, (void *)0x12f815c, &heard);
    }
    of(0x66b360, self);
}

// ---- 0xb9f630 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall row_of(uint8_t *self, uint8_t *who) {
    g_repeats_zzzu++;
    made_known(self);
    const int32_t many = in<int32_t>(self, 0x78);
    for (int32_t i = 0; i < many; i++) {
        const auto row = [self, i] { return in<uint8_t *>(self, 0x74) + i * 0xb8; };
        if (row()[0] && other<0x13d0634>(row(), 0x5c) && other<0x13d0634>(row(), 0x5c) == who) return i;
    }
    return -1;
}

// ---- 0xb88110 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall picture_asked(uint8_t *self, uint8_t *to) {
    g_repeats_zzzu++;
    if (!in(in<void *>(self, 0x74), 0x3c)) return false;
    forget(to);
    refer(to, of<uint8_t *>(0x805700, self));
    uint8_t *const camera = other<0x13d0188>(self, 0xe0);
    tell(0xb85d90, camera, to, of(0xb87eb0, self));
    return true;
}

// ---- 0x9acf50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall picture_named(uint8_t *self, Block called) {
    g_repeats_zzzu++;
    const Text name(called);
    Text low;
    lowered(&low, &name.block);
    for (int32_t i = 0; i < in<int32_t>(self, 0x10); i++) {
        const auto one = [self, i] { return in<uint8_t **>(self, 0xc)[i]; };
        bool is_it;
        {
            Text its;
            is_it = is_same(*lowered(&its, &in<Block>(one(), 0xe4)), low);
        }
        if (is_it) return one()[0xdc] ? in(in<void *>(one(), 0x100), 0xc) : 0;
    }
    return 0;
}

// ---- 0x4b2510 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall parts_as_wanted(uint8_t *self, uint32_t, uint32_t) {
    g_repeats_zzzu++;
    enum : uint32_t { IS_CHANGED = 3 };
    *in<uint32_t *>(self, 0x398) = 0;
    for (int32_t i = 0; i < in<int32_t>(self, 0x3ec); i++) {
        const uint32_t part = tell(0x4b0190, self, in(self, 0x3e8), i);
        if (!tell<uint8_t>(0x4b1d60, self, part, 0u)) continue;
        if (in(self, 0x354) != IS_CHANGED) in(self, 0x354) = IS_CHANGED, in(self, 0x360) = 0;
        void *const model = in<void *>(design_of(piece_of(self, 0x3ac)), 0x84);
        tell(0x869950, model, in<uint32_t *>(self, 0x38c)[i], part);
        in<uint32_t *>(self, 0x38c)[i] = part;
    }
}

// ---- 0x5d9bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall open_end_told(uint8_t *self, uint32_t is_first, uint32_t what) {
    g_repeats_zzzu++;
    const bool first = (uint8_t)is_first;
    const auto end = [self, first] { return of<uint8_t *>(first ? 0x5d4f10 : 0x5d4f70, self); };
    if (!end()) return;
    uint8_t *const piece = end();
    if (first ? piece_after(piece) : piece_before(piece)) return;
    tell(0x5c1ee0, end(), first ? is_first : 0u, what);
}

// ---- 0xa9fe50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall terrain_part_changed(uint8_t *self) {
    g_repeats_zzzu++;
    const auto its = [self] { return other<0x13ce3d8>(self, 0x1c); };
    if (its()) tell(0xabc2b0, its(), in(self, 0x38), in(self, 0x3c), in(self, 0x40), in(self, 0x44));
}

// ---- 0x402550 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall is_ending_with(const Text *self, Block with) {   // whatever the case, for an ending of four letters
    g_repeats_zzzu++;
    enum : int32_t { LETTERS = 4 };
    const Text ending(with);
    if (self->block->length < ending.block->length) return false;
    Text low, its_ending, last;
    lowered(&low, &self->block);
    lowered(&its_ending, &ending.block);
    return tell<int32_t>(0xbce970, part_of_text(low.block, &last.block, low.block->length - LETTERS, LETTERS), &its_ending) == 0;
}

// ---- 0x750190 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall move_started(uint8_t *self, Block called) {
    g_repeats_zzzu++;
    struct Move { Text name; uint32_t from, to; float speed; uint8_t goes_on; };
    constexpr float QUICKEST = 0.75f, SLOWEST = 0.45f;
    const Text name(called);
    Text low;
    lowered(&low, &name.block);
    const auto body = [self] { return in<uint8_t *>(self, 0x3ec); };
    for (int32_t i = 0; i < in<int32_t>(self, 0xe0); i++) {
        const auto move = [self, i] { return in<const Move **>(self, 0xdc)[i]; };
        if (!is_same(low, move()->name)) continue;
        if (!move()->goes_on) {
            body()[0xef0] = 0;
            of(0x7469d0, body());
        }
        tell(0x750350, body(), move()->from, move()->to);
        const float speed = move()->speed;
        in<float>(self, 0x484) = in<float>(self, 0x480) = speed;
        in(self, 0x47c) = in(self, 0x454);
        tell(0x7455f0, body(), (float)((Exact)speed * QUICKEST), (float)((Exact)speed * SLOWEST));
        return true;
    }
    tell(0x74e710, self, in(self, 0xe4));
    return false;
}

// ---- 0x98bad0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Exact __fastcall entry_ends(uint8_t *self) {   // (when it starts, and how long it takes)
    g_repeats_zzzu++;
    const float from = in<float>(self, 0x30);
    if (!in(in<void *>(self, 0x20), 0xc)) return from;
    void *const moves = in<void *>(self, 0x48);
    void *const move = moves ? in<void *>(moves, 0xcc) : nullptr;
    if (move) return (Exact)from + in<float>(move, 0x4c);
    const auto sound = [self] { return of<void *>(0xadb340, in<void *>(self, 0x4c)); };
    if (in(self, 0x4c) && sound()) return (Exact)from + in<float>(sound(), 0x44);
    const auto way = [self] { return other<0x13ce628>(in<void *>(self, 0x50), 0xbc); };
    return in(self, 0x50) && way() ? (Exact)from + in<float>(way(), 0x40) : (Exact)from;
}
// ---- 0x991430 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall entry_removed(uint8_t *self, int32_t which) {
    g_repeats_zzzu++;
    struct Entry { uint8_t unknown[0x1c]; uint32_t unknown1c; uint8_t *handle; uint8_t unknown24[0x24]; void *sound, *model, *light; uint32_t unknown54; };
    static_assert(sizeof(Entry) == 0x58);
    const auto entry = [self](int32_t i) -> Entry & { return in<Entry *>(self, 0x104)[i]; };
    const auto many = [self] { return in<int32_t>(self, 0x108); };
    float &longest = in<float>(self, 0x110);
    if (part_of(&entry(which).handle, 0x13417cc)) {
        of(0x9d5970, entry(which).sound);
        entry(which).sound = nullptr;
    }
    if (part_of(&entry(which).handle, 0x13ce53c)) {
        deleted(entry(which).model);
        entry(which).model = nullptr;
    }
    if (part_of(&entry(which).handle, 0x13ce638)) {
        deleted(entry(which).light);
        entry(which).light = nullptr;
    }
    for (int32_t i = which; i < many() - 1; i++) tell(0x98ab20, &entry(i), &entry(i + 1));
    tell(0x98fe90, self + 0x104, many() - 1);
    longest = 0;
    if (uint8_t *const its = other<0x13ce5ec>(self, 0x98)) longest = kept(of<Exact>(0xaf11a0, its));
    for (int32_t i = 0; i < many(); i++) {
        const Exact ends = of<Exact>(0x98bad0, &entry(i));
        if (ends > longest) longest = kept(ends);
    }
}

// ---- 0x84a750 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall attraction_named(uint8_t *self, Text *to, uint32_t) {
    g_repeats_zzzu++;
    if (uint8_t *const its = other<0x130bbcc>(self, 0xb0)) ask(its, 0x1c, to, self);
    else if (self[0xd4]) to->block = wide_text("");
    else to->block = wide_or_none(at<const uint16_t *>(0x12f919c));
    return to;
}

// ---- 0x5d5a40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void trains_sorted(uint8_t *self, int32_t from, int32_t to) {   // the quick way, by which of two is further on
    const auto order = [self](int32_t i) -> uint32_t & { return in<uint32_t *>(self, 0xe4)[i]; };
    const auto train = [&](int32_t i) { return tell<uint8_t *>(0x5a7300, of<void *>(0x59acc0, other<RIDE>(self, 0x50)), order(i)); };
    const auto is_before = [](uint8_t *one, uint8_t *next) { return tell<uint8_t>(0x565850, one, next) != 0; };
    int32_t low = from, high = to;
    uint8_t *const middle = tell<uint8_t *>(0x5a7300, of<void *>(0x59acc0, of<void *>(0x5d48d0, self)), order((from + to) / 2));
    while (low <= high) {
        while (low < to && is_before(train(low), middle)) low++;
        while (high > from && is_before(middle, train(high))) high--;
        if (low > high) break;
        const uint32_t one = order(low);
        order(low) = order(high);
        order(high) = one;
        in<int32_t>(train(low), 0x11c) = low;
        in<int32_t>(train(high), 0x11c) = high;
        low++;
        high--;
    }
    if (from < high) trains_sorted(self, from, high);
    if (low < to) trains_sorted(self, low, to);
}
void __thiscall trains_in_order(uint8_t *self, int32_t from, int32_t to) {
    g_repeats_zzzu++;
    if (from < to) trains_sorted(self, from, to);
}

// ---- 0xb8f420 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sign_turns(uint8_t *self, float time) {
    g_repeats_zzzu++;
    if (!self[0x184]) return;
    constexpr float AGAIN = 10;
    float &turned = in<float>(self, 0x68), &left = in<float>(self, 0x6c);
    turned = kept((Exact)time + turned);
    left = kept((Exact)left - time);
    if (!other<0x13064a0>(self, 0x190)) {
        const uint32_t round = in(self, 0x64);
        const float most = round == 0 ? 720.0f : round == 1 ? 360.0f : round == 2 ? 180.0f : 0.0f;
        if (most < turned && left <= 0) of(0xb8d9c0, self);
    }
    if (left <= 0) left = AGAIN;
    tell(0xb894e0, other<0x13d0188>(self, 0xe0), time);
}

// ---- 0xb3b480 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall sign_words(uint8_t *self, Text *to) {   // (for a part of the animal, 0xb8 in)
    g_repeats_zzzu++;
    uint8_t *const animal = self - 0xb8;
    Text &now = in<Text>(self, 0x50);
    text_shared(now.block, in<Block>(self, 0x4c));
    put_in(now, Text(wide_text("%NAME%")), in<Text>(self, 0x54));
    {
        const Text species(wide_or_none(in<const uint16_t *>(of<void *>(0xb44ef0, animal), 0x3c)));
        put_in(now, Text(wide_text("%SPECIES%")), species);
    }
    {
        const Text mark(wide_text("%SUFFIX%"));
        Text its;
        put_in(now, mark, *tell<const Text *>(0xb38560, animal, &its));
    }
    of(0xcd28c0, &now);
    of(0xcd29f0, &now);
    to->block = now.shared();
    return to;
}

// ---- 0xabe230 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pools_told(uint8_t *self) {
    g_repeats_zzzu++;
    struct Tile { Reference below, above; uint8_t unknown[0x20]; };
    static_assert(sizeof(Tile) == 0x58);
    for (int32_t i = 0; i < in<int32_t>(self, 0x60); i++) {
        const auto tile = [self, i]() -> Tile & { return in<Tile *>(self, 0x5c)[i]; };
        uint8_t *const above = tile().above.its<POOL_TILE>();
        if (uint8_t *const its = above ? above : tile().below.its<POOL_TILE>()) of(0xab5d30, its);
    }
}
// ---- 0xaa8e30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall slide_end_gone(uint8_t *self) {
    g_repeats_zzzu++;
    static const uint32_t TABLES[][2] = {{0, 0xf92a80}, {4, 0xf92a7c}, {0x40, 0xf929c8}, {0x130, 0xf929bc}};
    tables_set(self, TABLES);
    if (uint8_t *const pool = other<POOL_TILE>(self, 0x134)) tell(0xab57a0, pool, self);
    reference_gone(self, 0x16c);
    reference_gone(self, 0x150);
    reference_gone(self, 0x134);
    of(0x5bc610, self);
}

// ---- 0x59ba50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t kind_flags(uint8_t *train) { return in(of<void *>(0xbb3e70, of<void *>(0xbb4280, in<void *>(train, 0x6f4))), 0x30); }
float __fastcall track_length(uint8_t *self) {
    g_repeats_zzzu++;
    enum : uint32_t { ALL_LINES = 0x200 };
    float sum = 0;
    for (uint8_t *line = other<LINE>(self, 0x6c); line; line = of<uint8_t *>(0x5d49d0, line)) {
        sum = kept((Exact)sum + in<float>(line, 0x108));
        if (!(kind_flags(other<TRAIN>(self, 0x50)) & ALL_LINES)) break;
    }
    return sum;
}
// ---- 0x569c60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall may_leave_with(uint8_t *self, int32_t people) {
    g_repeats_zzzu++;
    enum : uint32_t { TESTED = 1, NOT_EMPTY = 0x40, ONLY_FULL = 0x80 };
    const auto train = [self] { return other<TRAIN>(self, 0x44); };
    if (in(train(), 0x70) == TESTED) return true;
    if (kind_flags(train()) & NOT_EMPTY && people <= 0) return false;
    return !(kind_flags(train()) & ONLY_FULL) || people >= of<int32_t>(0x5636a0, self);
}

// ---- 0xb539b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall beside_told(uint8_t *self, uint32_t what, int32_t how_far) {
    g_repeats_zzzu++;
    static const uint8_t KEPT[] = {0x5c, 0x78};
    for (const uint32_t kept_at : KEPT) tell(0xb53a70, self, other<0x13cea98>(self, kept_at), what, how_far + 1);
}

// ---- 0x9a7840 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_chosen(uint8_t *self, uint8_t *scenery) {
    g_repeats_zzzu++;
    const auto its = [self] { return other<DISPLAY>(self, 0x28); };
    if (its()) of(0x880f60, its());
    kept_anew(self + 0x28, 0xf3815c, scenery, 0x532a80);
    if (its()) tell(0x8826f0, its(), 1u);
    if (!self[0x60]) tell(0x83f800, in<void *>(self, 0x8c), its() ? in(its(), 0xcc) : 0u, 0u);
    tell(0x839660, in<void *>(self, 0x80), scenery);
    if (scenery) ask(in<void *>(self, 0x80), 0xf8);
    at<uint8_t *>(0x1103b6c)[0x66a] = scenery != nullptr;
}

// ---- 0x84b150 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall owner_given(uint8_t *self, void *owner) {
    g_repeats_zzzu++;
    kept_anew(self + 0x70, 0xf77db8, owner, 0x8487c0);
    const auto its = [self] { return other<0x130bbcc>(self, 0x70); };
    if (!its()) return;
    ask(its() + 0x40, 0x34, self);
    ask(its() + 0x40, 0x40);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb2d3f0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xb6, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x0f, 0x84, 0xd3};
REWRITE("RepeatsZZZU::GreetingDone", 0xb2d3f0, first_0xb2d3f0, (&greeting_done), &g_repeats_zzzu);
static const uint8_t first_0x7855e0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x33, 0xed, 0x8d, 0x5f, 0x60, 0xeb, 0x03, 0x8d};
REWRITE("RepeatsZZZU::HandsFilled", 0x7855e0, first_0x7855e0, (&hands_filled), &g_repeats_zzzu);
static const uint8_t first_0x7853a0[] = {0x53, 0x55, 0x56, 0x8b, 0xe9, 0x57, 0x33, 0xdb, 0x8d, 0x7d, 0x60, 0xeb, 0x03, 0x8d};
REWRITE("RepeatsZZZU::HandEmptied", 0x7853a0, first_0x7853a0, (&hand_emptied), &g_repeats_zzzu);
static const uint8_t first_0x5c7280[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x53, 0x56, 0x8b, 0xf1, 0x85};
REWRITE("RepeatsZZZU::PieceAsLong", 0x5c7280, first_0x5c7280, (&piece_as_long), &g_repeats_zzzu);
static const uint8_t first_0xbaeb30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x83, 0xbf, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZU::InspectionPlace", 0xbaeb30, first_0xbaeb30, (&inspection_place), &g_repeats_zzzu);
static const uint8_t first_0x5a3f50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x86, 0x2a, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZU::InspectionPlaceBeside", 0x5a3f50, first_0x5a3f50, (&inspection_place_beside), &g_repeats_zzzu);
static const uint8_t first_0x9bd260[] = {0x53, 0x55, 0x8b, 0x6c, 0x24, 0x0c, 0x8b, 0x85, 0x54, 0x01, 0x00, 0x00, 0x8b, 0x98};
REWRITE("RepeatsZZZU::RowsShut", 0x9bd260, first_0x9bd260, (&rows_shut), &g_repeats_zzzu);
static const uint8_t first_0xb87450[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8a, 0x45, 0x78, 0x84, 0xc0, 0x56, 0x57};
REWRITE("RepeatsZZZU::PiecesVisited", 0xb87450, first_0xb87450, (&pieces_visited), &g_repeats_zzzu);
static const uint8_t first_0xa894c0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x8d, 0xd0, 0x00, 0x00, 0x00, 0x33};
REWRITE("RepeatsZZZU::WholeCost", 0xa894c0, first_0xa894c0, (&whole_cost), &g_repeats_zzzu);
static const uint8_t first_0x564270[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x8b, 0xd9, 0x57, 0x8b, 0xbb, 0xc0, 0x00, 0x00, 0x00};
REWRITE("RepeatsZZZU::RidersLean", 0x564270, first_0x564270, (&riders_lean), &g_repeats_zzzu);
static const uint8_t first_0x5636a0[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x8d, 0xc4, 0x00, 0x00, 0x00, 0x33};
REWRITE("RepeatsZZZU::SeatsMany", 0x5636a0, first_0x5636a0, (&seats_many), &g_repeats_zzzu);
static const uint8_t first_0x6b0230[] = {0x6a, 0xff, 0x68, 0xf6, 0xe1, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::SkinUsed", 0x6b0230, first_0x6b0230, (&skin_used), &g_repeats_zzzu);
static const uint8_t first_0x743e10[] = {0x6a, 0xff, 0x68, 0xa8, 0xe2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::PeopleFolder", 0x743e10, first_0x743e10, (&people_folder), &g_repeats_zzzu);
static const uint8_t first_0x463530[] = {0x6a, 0xff, 0x68, 0xcb, 0xbd, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::SmokeBlown", 0x463530, first_0x463530, (&smoke_blown), &g_repeats_zzzu);
static const uint8_t first_0x5eed40[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x18, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZU::NextPieceTried", 0x5eed40, first_0x5eed40, (&next_piece_tried), &g_repeats_zzzu);
static const uint8_t first_0x7de330[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xd4, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZU::StaffSeated", 0x7de330, first_0x7de330, (&staff_seated), &g_repeats_zzzu);
static const uint8_t first_0x4c06c0[] = {0x6a, 0xff, 0x68, 0x86, 0x2c, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::NamesPutIn", 0x4c06c0, first_0x4c06c0, (&names_put_in), &g_repeats_zzzu);
static const uint8_t first_0xa7d8a0[] = {0x6a, 0xff, 0x68, 0x7b, 0x3c, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::PoolPartMade", 0xa7d8a0, first_0xa7d8a0, (&pool_part_made), &g_repeats_zzzu);
static const uint8_t first_0x4af1f0[] = {0x6a, 0xff, 0x68, 0x90, 0x17, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::ModelPartMade", 0x4af1f0, first_0x4af1f0, (&model_part_made), &g_repeats_zzzu);
static const uint8_t first_0x6e5a80[] = {0x6a, 0xff, 0x68, 0x51, 0x58, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::ShareSaid", 0x6e5a80, first_0x6e5a80, (&share_said), &g_repeats_zzzu);
static const uint8_t first_0x5117e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x6b, 0x99, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZU::BoneOrSaid", 0x5117e0, first_0x5117e0, (&bone_or_said), &g_repeats_zzzu);
static const uint8_t first_0xa85490[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x48, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x34};
REWRITE("RepeatsZZZU::LightOf", 0xa85490, first_0xa85490, (&light_of), &g_repeats_zzzu);
static const uint8_t first_0xa51d90[] = {0x6a, 0xff, 0x68, 0xbf, 0x11, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::ScenarioTitle", 0xa51d90, first_0xa51d90, (&scenario_title), &g_repeats_zzzu);
static const uint8_t first_0xb70920[] = {0x83, 0xec, 0x18, 0x53, 0x55, 0x8b, 0xe9, 0x57, 0x89, 0x6c, 0x24, 0x10, 0xc7, 0x44};
REWRITE("RepeatsZZZU::CrowdingOf", 0xb70920, first_0xb70920, (&crowding_of), &g_repeats_zzzu);
static const uint8_t first_0x4b6b90[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x33, 0xdb, 0x89, 0x5d, 0x64, 0xc7, 0x45, 0x60, 0xff};
REWRITE("RepeatsZZZU::TrackListed", 0x4b6b90, first_0x4b6b90, (&track_listed), &g_repeats_zzzu);
static const uint8_t first_0x56f5c0[] = {0x53, 0x55, 0x56, 0x33, 0xed, 0x57, 0x8b, 0xf1, 0x33, 0xdb, 0x8d, 0x9b, 0x00, 0x00};
REWRITE("RepeatsZZZU::StationPassed", 0x56f5c0, first_0x56f5c0, (&station_passed), &g_repeats_zzzu);
static const uint8_t first_0x4c5340[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf2, 0x8a};
REWRITE("RepeatsZZZU::StationPlace", 0x4c5340, first_0x4c5340, (&station_place), &g_repeats_zzzu);
static const uint8_t first_0x4cdf90[] = {0x51, 0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x50, 0x33, 0xdb, 0x3a, 0xc3, 0x57, 0x75};
REWRITE("RepeatsZZZU::ChoiceKept", 0x4cdf90, first_0x4cdf90, (&choice_kept), &g_repeats_zzzu);
static const uint8_t first_0x5c1890[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x70, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x57, 0xb3};
REWRITE("RepeatsZZZU::TimeAfter", 0x5c1890, first_0x5c1890, (&time_after), &g_repeats_zzzu);
static const uint8_t first_0xb11270[] = {0x6a, 0xff, 0x68, 0x30, 0x09, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::TextsDiffer", 0xb11270, first_0xb11270, (&texts_differ), &g_repeats_zzzu);
static const uint8_t first_0x64b400[] = {0x6a, 0xff, 0x68, 0x86, 0x2e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::ChoosingEnded", 0x64b400, first_0x64b400, (&choosing_ended), &g_repeats_zzzu);
static const uint8_t first_0x72caf0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0xac, 0x00, 0x00, 0x00, 0x8b, 0x70, 0x0c, 0x85};
REWRITE("RepeatsZZZU::DesignDropped", 0x72caf0, first_0x72caf0, (&design_dropped), &g_repeats_zzzu);
static const uint8_t first_0x5da330[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x30, 0x59, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZU::LineEndsFound", 0x5da330, first_0x5da330, (&line_ends_found), &g_repeats_zzzu);
static const uint8_t first_0x985ae0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x80, 0x00, 0x00, 0x00, 0x8b, 0x70, 0x0c, 0x85};
REWRITE("RepeatsZZZU::SoundGoesOn", 0x985ae0, first_0x985ae0, (&sound_goes_on), &g_repeats_zzzu);
static const uint8_t first_0x581750[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x5b, 0x09, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZU::RobotJointsFound", 0x581750, first_0x581750, (&robot_joints_found), &g_repeats_zzzu);
static const uint8_t first_0x500d10[] = {0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xb4, 0x00, 0x00, 0x00, 0x33, 0xed, 0x3b, 0xc5};
REWRITE("RepeatsZZZU::WalkAlongTrack", 0x500d10, first_0x500d10, (&walk_along_track), &g_repeats_zzzu);
static const uint8_t first_0x5a38d0[] = {0x83, 0xec, 0x0c, 0x53, 0x8b, 0xd9, 0x8a, 0x83, 0x78, 0x03, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZU::TrackRefund", 0x5a38d0, first_0x5a38d0, (&track_refund), &g_repeats_zzzu);
static const uint8_t first_0x66cce0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xc0, 0x79, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZU::TranslationsRead", 0x66cce0, first_0x66cce0, (&translations_read), &g_repeats_zzzu);
static const uint8_t first_0xb9f630[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xd9, 0xf6, 0x43, 0x2c, 0x01, 0x56, 0x57, 0x75};
REWRITE("RepeatsZZZU::RowOf", 0xb9f630, first_0xb9f630, (&row_of), &g_repeats_zzzu);
static const uint8_t first_0xb88110[] = {0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x74, 0x8b, 0x48, 0x3c, 0x85, 0xc9, 0x75, 0x06, 0x32};
REWRITE("RepeatsZZZU::PictureAsked", 0xb88110, first_0xb88110, (&picture_asked), &g_repeats_zzzu);
static const uint8_t first_0x9acf50[] = {0x6a, 0xff, 0x68, 0xd8, 0x18, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::PictureNamed", 0x9acf50, first_0x9acf50, (&picture_named), &g_repeats_zzzu);
static const uint8_t first_0x4b2510[] = {0x51, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x98, 0x03, 0x00, 0x00, 0xc7, 0x00, 0x00};
REWRITE("RepeatsZZZU::PartsAsWanted", 0x4b2510, first_0x4b2510, (&parts_as_wanted), &g_repeats_zzzu);
static const uint8_t first_0x5d9bd0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x84, 0xdb, 0x55, 0x56, 0x57, 0x8b, 0xe9, 0x0f, 0x84};
REWRITE("RepeatsZZZU::OpenEndTold", 0x5d9bd0, first_0x5d9bd0, (&open_end_told), &g_repeats_zzzu);
static const uint8_t first_0xa9fe50[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x34, 0x84, 0xc0, 0x57, 0x75, 0x3a};
REWRITE("RepeatsZZZU::TerrainPartChanged", 0xa9fe50, first_0xa9fe50, (&terrain_part_changed), &g_repeats_zzzu);
static const uint8_t first_0x402550[] = {0x6a, 0xff, 0x68, 0x50, 0x48, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::IsEndingWith", 0x402550, first_0x402550, (&is_ending_with), &g_repeats_zzzu);
static const uint8_t first_0x750190[] = {0x6a, 0xff, 0x68, 0xc0, 0xf7, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::MoveStarted", 0x750190, first_0x750190, (&move_started), &g_repeats_zzzu);
static const uint8_t first_0x98bad0[] = {0x51, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x30, 0x8b, 0x4d, 0x20, 0x89, 0x44, 0x24, 0x04};
REWRITE("RepeatsZZZU::EntryEnds", 0x98bad0, first_0x98bad0, (&entry_ends), &g_repeats_zzzu);
static const uint8_t first_0x991430[] = {0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x10, 0x6b, 0xf6, 0x58, 0x57, 0x8b, 0xf9, 0x8b};
REWRITE("RepeatsZZZU::EntryRemoved", 0x991430, first_0x991430, (&entry_removed), &g_repeats_zzzu);
static const uint8_t first_0x84a750[] = {0x6a, 0xff, 0x68, 0x46, 0x10, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::AttractionNamed", 0x84a750, first_0x84a750, (&attraction_named), &g_repeats_zzzu);
static const uint8_t first_0x5d5a40[] = {0x51, 0x8b, 0x44, 0x24, 0x08, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x3b, 0xc3, 0x56, 0x8b};
REWRITE("RepeatsZZZU::TrainsInOrder", 0x5d5a40, first_0x5d5a40, (&trains_in_order), &g_repeats_zzzu);
static const uint8_t first_0xb8f420[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x84, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x0f, 0x84, 0x2e};
REWRITE("RepeatsZZZU::SignTurns", 0xb8f420, first_0xb8f420, (&sign_turns), &g_repeats_zzzu);
static const uint8_t first_0xb3b480[] = {0x6a, 0xff, 0x68, 0x24, 0x3b, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::SignWords", 0xb3b480, first_0xb3b480, (&sign_words), &g_repeats_zzzu);
static const uint8_t first_0xabe230[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x60, 0x33, 0xdb, 0x3b, 0xc3, 0x89, 0x5c};
REWRITE("RepeatsZZZU::PoolsTold", 0xabe230, first_0xabe230, (&pools_told), &g_repeats_zzzu);
static const uint8_t first_0xaa8e30[] = {0x6a, 0xff, 0x68, 0xb2, 0x7a, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::SlideEndGone", 0xaa8e30, first_0xaa8e30, (&slide_end_gone), &g_repeats_zzzu);
static const uint8_t first_0x59ba50[] = {0x51, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x84, 0x00, 0x00, 0x00, 0x84, 0xc0};
REWRITE("RepeatsZZZU::TrackLength", 0x59ba50, first_0x59ba50, (&track_length), &g_repeats_zzzu);
static const uint8_t first_0x569c60[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x5c, 0x84, 0xc0, 0x57, 0xbb, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZU::MayLeaveWith", 0x569c60, first_0x569c60, (&may_leave_with), &g_repeats_zzzu);
static const uint8_t first_0xb539b0[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x74, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b};
REWRITE("RepeatsZZZU::BesideTold", 0xb539b0, first_0xb539b0, (&beside_told), &g_repeats_zzzu);
static const uint8_t first_0x9a7840[] = {0x6a, 0xff, 0x68, 0x78, 0x0e, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::ModelChosen", 0x9a7840, first_0x9a7840, (&model_chosen), &g_repeats_zzzu);
static const uint8_t first_0x84b150[] = {0x6a, 0xff, 0x68, 0xb8, 0x10, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZU::OwnerGiven", 0x84b150, first_0x84b150, (&owner_given), &g_repeats_zzzu);
