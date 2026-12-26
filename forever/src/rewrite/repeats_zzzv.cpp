// Fifty more functions that ask what a thing refers to: what refers to something else from now on, tracks turned round, texts with a thing's
// names in them, windows that end.
#include "referred.h"

namespace {

volatile long g_repeats_zzzv;

struct Turned { float rows[4][4]; };
void put_in(Block &in, const Text &place, const Block &what) { ((void(__fastcall *)(Block *, const Text *, const Block *))0xcd23a0)(&in, &place, &what); }
void made_nothing(void *&thing) {
    deleted(thing);
    thing = nullptr;
}
void refers_to(void *self, uint32_t offset, const void *object) {   // (what was there let go)
    uint8_t *const slot = (uint8_t *)self + offset;
    forget(slot);
    refer(slot, of<uint8_t *>(0x805700, object));
}
void nothing_referred(void *self, uint32_t offset) { ((Reference *)((uint8_t *)self + offset))->let_go(); }
uint32_t kind_flags(uint8_t *train) { return in(of<void *>(0xbb3e70, of<void *>(0xbb4280, in<void *>(train, 0x6f4))), 0x30); }
uint8_t *lines_of(uint8_t *ride) { return of<uint8_t *>(0x59b030, ride); }
void *model_of(uint8_t *design) { return in<void *>(design, 0x84); }
void bone_place(void *model, int32_t bone, Turned *to) {
    Turned room;
    *to = *ask<const Turned *>((uint8_t *)model + 8, 8, &room, bone);
}
// a model's moves
void move_ended(void *model, int32_t move) { tell(0x865580, model, move, 0u); }
void move_begun(void *model, int32_t move, uint32_t how) { tell(0x869890, model, move, how); }

// ---- 0x586880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { HAS_GATES = 0xb, GATES = 4 };
struct Gate { float time; uint8_t is_open, unknown5[3]; };
bool gate_moved(uint8_t *self, uint32_t which, bool opens) {   // (true when it is there)
    constexpr float TAKES = 2;
    if (*of<const uint8_t *>(0xbb5190, in<void *>(self, 0x1d0)) != HAS_GATES) return true;
    Gate &gate = in<Gate>(self, 0x1a8 + which * sizeof(Gate));
    if ((gate.is_open != 0) != opens) {
        gate.is_open = opens;
        gate.time = TAKES;
        void *const model = model_of(design_of(piece_of(self, 0x1d4)));
        move_ended(model, opens ? which + GATES : which);
        move_begun(model, opens ? which : which + GATES, 0);
    }
    return gate.time <= 0;
}
bool __thiscall gate_opened(uint8_t *self, uint32_t which) {
    g_repeats_zzzv++;
    return gate_moved(self, which, true);
}
// ---- 0x586750 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall gate_shut(uint8_t *self, uint32_t which) {
    g_repeats_zzzv++;
    return gate_moved(self, which, false);
}

// ---- 0x784970 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Taken { uint32_t unknown[2]; uint8_t *referred; };   // (a reference of its own)
void __thiscall thing_dropped(uint8_t *self, void *what) {
    g_repeats_zzzv++;
    enum : uint32_t { WORKS = 0x130abd4, PLAYS = 0x10ffa08 };
    if (part_in(other<PERSON>(self, 0x104), WORKS) || part_in(other<PERSON>(self, 0x104), PLAYS)) return;
    Taken *const taken = tell<Taken *>(0x7847b0, self, what);
    if (!taken) return;
    of(0x40a890, taken);
    nothing_referred(taken->referred, 0);
    if (taken->referred) {
        uint8_t *const its = taken->referred;
        reference_gone(its, 0);
        memory_free(its);
    }
    memory_free(taken);
}

// ---- 0x822db0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall owner_found(uint8_t *self) {   // the one owner of those round it, or a new one when there is none (two or more end)
    g_repeats_zzzv++;
    enum : uint32_t { OWNER = 0x130b530, BESIDE = 0x130b540, WAYS = 4, ENDS = 1 };
    if (other<OWNER>(self, 0xdc)) return;
    uint8_t *found = nullptr;
    bool are_ended = false;
    for (uint32_t i = 0; i < WAYS; i++) {
        uint8_t *const beside = other<BESIDE>(self, 0x6c + i * sizeof(Reference));
        if (!beside || in(beside, 0x100) == ENDS) continue;
        uint8_t *const its = other<OWNER>(beside, 0xdc);
        if (found && found != its) {
            deleted(found);
            found = nullptr;
            are_ended = true;
        }
        if (are_ended) deleted(its);
        else found = its;
    }
    if (found) tell(0x821ae0, found, self, 1u);
    else of(0x822cb0, self);
}

// ---- 0x8b8940 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_window_ended(uint8_t *self) {
    g_repeats_zzzv++;
    enum : uint32_t { IS_OPEN = 1, WINDOWS = 0x13112fc };
    constexpr int32_t NONE = -1;
    static const uint32_t TABLES[][2] = {{0, 0xf7aa98}, {4, 0xf7aa90}, {0x58, 0xf7aaec}, {0x64, 0xf7aad8}};
    tables_set(self, TABLES);
    const auto sounds = [] { return at<void *>(0x133a380); };
    if (in(self, 0x54) & IS_OPEN) of(0x8b6730, self);
    int32_t &window = in<int32_t>(self, 0xa4);
    if (window >= 0) {
        tell(0xcdede0, (void *)WINDOWS, window);
        window = NONE;
    }
    if (in<int32_t>(self, 0x94) != NONE) {
        tell(0x94ef60, sounds(), in(self, 0x94));
        tell(0x94ef60, sounds(), in(self, 0x98));
    }
    if (other<0x130654c>(self, 0x108)) of(0x763380, other<0x130654c>(self, 0x108));
    if (in<int32_t>(self, 0xdc) != NONE) tell(0x94eeb0, sounds(), in(self, 0xdc), 0u);
    deleted(in<void *>(self, 0x1ec));
    reference_gone(self, 0x198);
    of(0x63ab90, self + 0x148);
    let_go(in<Block>(self, 0x144));
    reference_gone(self, 0x108);
    reference_gone(self, 0xc0);
    of(0xcd2b50, self + 0x58);
    of(0x833c50, self);
}

// ---- 0x640b20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct PictureRef {   // to one of the game's pictures by its name in bytes, as GameTextRef is to a text
    uint32_t room[7];
    PictureRef() {}
    void find(const Bytes &name) { tell(0x403e50, this, &name, 0x1303cfcu, 1u); }
    ~PictureRef() { of(0xbd1880, this); }
};
void __thiscall glyphs_named(uint8_t *self, void *which) {
    g_repeats_zzzv++;
    enum : uint32_t { GLYPHS = 2, SIZE = 0x1c, ENDED_BY = 0x63fea0 };
    uint8_t *&all = in<uint8_t *>(self, 0x64);
    if (all) {   // an array made with new[], its count before it
        uint32_t *const head = (uint32_t *)all - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, SIZE, *head, ENDED_BY);
        memory_free_aligned(head);
        all = nullptr;
    }
    in(self, 0x68) = 0;
    for (uint32_t i = 0; i < GLYPHS; i++) {
        const uint32_t bit = 1u << i;
        if (!(in(which, 0xc) & bit) && !(in(which, 0x10) & bit)) continue;
        const auto named = [i](Text &number, Text &whole, const char *start) -> const Block & { return *joined(start, &whole.block, *numbered(&number.block, i)); };
        PictureRef picture;
        {
            Text number, whole;
            const Bytes name(named(number, whole, "AOP_GlyphTexture_"));
            picture.find(name);
        }
        Text number, whole;
        const Bytes name(named(number, whole, "AOP_Name_"));
        const GameTextRef found(*(const Text *)&name);
        const Text its(words_of(found));
        tell(0x640a90, self, &its, picture.room[2], i);
    }
}

// ---- 0x72dd90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall design_window_ended(uint8_t *self) {
    g_repeats_zzzv++;
    enum : uint32_t { SOUNDS = 4, IS_KNOWN = 1 };
    in(self, 0) = 0xf6a7d0;
    in(self, 4) = 0xf6a7cc;
    for (uint32_t i = 0; i < SOUNDS; i++) {
        uint32_t &sound = in(self, 0xf4 + i * 4);
        of(0x42e8b0, (void *)(uintptr_t)sound);
        sound = ~0u;
    }
    if (in(self, 0x2c) & IS_KNOWN && other<DISPLAY>(self, 0x104)) {
        of(0x880f60, other<DISPLAY>(self, 0x104));
        Reference none;
        tell(0x5330a0, &none, 0u);
        tell(0x532a80, self + 0x104, &none);
        reference_gone(&none, 0);
    }
    of(0x72d2d0, self);
    unlink((Node *)(self + 0xe8));
    reference_gone(self, 0x104);
    reference_gone(self, 0xd4);
    of(0x72d750, self);
}

// ---- 0x5351e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall place_for(uint8_t *self, int32_t which, Turned *to) {   // where someone stands at one of its pieces
    g_repeats_zzzv++;
    if (which >= ask<int32_t>(self, 0x138)) return false;
    void *const row = tell<void *>(0x532e30, self, which);
    const auto piece = [row] { return of<uint8_t *>(0x558f80, row); };
    if (!piece()) return false;
    int32_t bone;
    {
        const Text name(wide_text("Peep01"));
        bone = ask<int32_t>((uint8_t *)model_of(design_of(piece())) + 8, 0, &name);
    }
    uint8_t *const design = design_of(piece());
    if (bone < 0) *to = in<Turned>(design, 0xf0);
    else bone_place(model_of(design), bone, to);
    return true;
}
// ---- 0x592980 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall marked_place(uint8_t *self, Turned *to, int32_t which) {
    g_repeats_zzzv++;
    if (which >= in<int32_t>(self, 0x1bc)) return;
    bone_place(model_of(design_of(piece_of(self, 0x1ec))), in<int32_t *>(self, 0x1b8)[which], to);
}

// ---- 0xcc94e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall column_with(uint8_t *self, void *what, int32_t nth) {   // (counted from the first that has it in its name)
    g_repeats_zzzv++;
    enum : uint32_t { SIZE = 0x60 };
    const auto name_of = [](Text &to, void *column) { ((void(__stdcall *)(Text *, void *))0xcc91a0)(&to, column); };
    Text wanted;
    name_of(wanted, what);
    for (int32_t i = 0; i < in<int32_t>(self, 0xc); i++) {
        Text its;
        name_of(its, in<uint8_t *>(self, 0x10) + i * SIZE);
        if (tell<int32_t>(0xbcee60, &its, &wanted, 0u) == -1) continue;
        if (nth <= 0) return i;
        nth--;
    }
    return -1;
}

// ---- 0xa41620 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__fastcall scenario_said(Text *to) {
    g_repeats_zzzv++;
    void *const scenarios = at<void *>(0x13428dc);
    if (!scenarios || !at<void *>(0x134292c)) {
        to->block = wide_text("");
        return to;
    }
    Text with, all;
    {
        Text number;
        const Block &its = *of<Block *>(0xa415f0, &number, in(scenarios, 0x248) + 1);
        const Text start(wide_text("Scenario"));
        joined(start.block, &with.block, its);
    }
    const Bytes name(*joined(with.block, &all.block, "_Text"));
    const GameTextRef found(*(const Text *)&name);
    to->block = words_of(found);
    return to;
}
// ---- 0x9823e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall invention_group(uint8_t *self, Text *to) {
    g_repeats_zzzv++;
    const Text start(wide_text("InventionGroup_"));
    Text whole_name;
    const Bytes name(*joined(start.block, &whole_name.block, in<Block>(self, 0x88)));
    const GameTextRef found(*(const Text *)&name);
    to->block = words_of(found);
    return to;
}

// ---- 0x9c1870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall group_title(uint8_t *self, Text *to) {
    g_repeats_zzzv++;
    const auto group = [self] { return other<0x1341524>(self, 0x110); };
    Text its;
    if (group()) tell(0x9c7b00, group(), &its);
    else its.block = wide_text("");
    to->block = its.shared();
    return to;
}

// ---- 0xae5d40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall unused_ended(uint8_t *self) {   // (the one after one that ends is not looked at)
    g_repeats_zzzv++;
    const auto one = [self](int32_t i) -> Reference & { return in<Reference *>(self, 0)[i]; };
    const auto many = [self] { return in<int32_t>(self, 4); };
    for (int32_t i = 0; i < many(); i++) {
        const auto its = [&one, i] { return one(i).its<0x13ce570>(); };
        if (!its() || in<int32_t>(its(), 0x78) > 0) continue;
        deleted(its());
        for (int32_t next = i; next < many() - 1; next++) tell(0xae1620, &one(next), &one(next + 1));
        tell(0xae4fe0, self, many() - 1);
    }
}

// ---- 0x88c4c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall sign_written(uint8_t *self) {
    g_repeats_zzzv++;
    enum : uint32_t { OWN = 0, NO_ENTRY = 1 };
    void *const model = in<void *>(of<void *>(0x833850, self), 0x84);
    if (!model) return;
    const uint32_t says = in(self, 0x58);
    if (says == OWN) tell(0x862f00, model, self + 0x5c);
    else if (says == NO_ENTRY) {
        const GameTextRef found("Sign_NoEntry");
        const Text its(words_of(found));
        tell(0x862f00, model, &its);
    } else {
        const Text nothing(wide_text(""));
        tell(0x862f00, model, &nothing);
    }
}

// ---- 0x6f7330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { TEAM = 0x1306154 };
void __fastcall player_made(uint8_t *self) {
    g_repeats_zzzv++;
    enum : uint32_t { ALONE = 8, WITH_OTHERS = 9 };
    const auto team = [self] { return other<TEAM>(self, 0x84); };
    const int32_t &others = in<int32_t>(self, 0xc8);
    if (in(in<void *>(self, 0x74), 0xc)) return;
    uint8_t *const player = ((uint8_t * (__fastcall *)(uint8_t, void *))0x7f95b0)(self[0x6c], self);
    if (!player) return;
    if (!team()) of(0x6f2830, self);
    if (!team()) of(0x6f5a50, self);
    in<uint8_t *>(player, 0x5c0) = team();
    of(0x7f8530, player);
    {
        Reference made;
        made.kind = 0xf26ae0;
        *(void **)(made.unknown8 + 8) = &made;
        made.handle = of<uint8_t *>(0x805700, player);
        Node *const link = (Node *)made.unknown8, *const head = in<Node *>(made.handle, 0x20);
        link->next = head->next;
        head->next->prev = link;
        link->prev = head;
        head->next = link;
        forget(self + 0x70);
        ++in(made.handle, 8);
        refer(self + 0x70, made.handle);
        reference_gone(&made, 0);
    }
    void *const news = of<void *>(0x781da0, (void *)(uintptr_t)(others > 0 ? WITH_OTHERS : ALONE));
    for (int32_t i = 0; i < others; i++) tell(0x77f960, news, of(0x40aa60, player));
    tell(0x77f960, news, player);
    tell(0x777180, news, player);
    self[0x138] = 1;
}
// ---- 0x6f5680 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall team_made(uint8_t *self) {
    g_repeats_zzzv++;
    const auto team = [self] { return other<TEAM>(self, 0x84); };
    if (team()) return;
    void *const room = memory(0x70);
    kept_anew(self + 0x84, 0xf67214, room ? tell<void *>(0x6fcbc0, room, 0u, 0u, 0u) : nullptr, 0x6f2270);
    in<void *>(team(), 0x48) = self;
    if (in(in<void *>(self, 0x74), 0xc)) {
        uint8_t *const its = team(), *const player = part_of(self + 0x74, 0x130abd4);
        *(uint8_t **)inside(player, 0x5c0) = its;
        of(0x7f8530, player);
    }
    of(0x6f22f0, self);
}
// ---- 0x6f2830 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall team_taken_over(uint8_t *self) {   // from the last other one that is on its side
    g_repeats_zzzv++;
    enum : int32_t { ROWS = 1, EACH = 8 };
    for (int32_t i = in<int32_t>(self, 0x44) - 1; i >= 0; i--)
        for (int32_t row = 0; row < ROWS; row++)
            for (int32_t place = 0; place < EACH; place++) {
                void *const thing = tell<void *>(0x6e9a40, singleton(0x6d56d0), i, row, place);
                uint8_t *const its = part_in(thing, 0x1306124);
                if (!its || its[0x6c] != self[0x6c] || !other<TEAM>(its, 0x84)) continue;
                tell(0x6f2270, self + 0x84, its + 0x84);
                nothing_referred(its, 0x84);
                of(0x6f22f0, its);
                if (in(its, 0xa0)) made_nothing(in<void *>(its, 0xa0));
                in<void *>(other<TEAM>(self, 0x84), 0x48) = self;
                of(0x6f22f0, self);
                return;
            }
}
// ---- 0x6f2010 ------------------------------------------------------------------------------------------------------------------------------------------------------------
const Block &with_letters(const Block &first, Text &to, const uint16_t *second) { return *tell<const Block *>(0x4420e0, (void *)&first, &to, second); }
Text *__thiscall side_named(uint8_t *self, Text *to) {
    g_repeats_zzzv++;
    Text whole_text;
    {
        Text start, open, name;
        const Block &begun = *joined(*of<Block *>(0x6f19c0, &start), &open.block, " ( ");
        const uint16_t *const side = in<const uint16_t *>(tell<void *>(0x7fa730, at<void *>(0x130abd8), (uint32_t)self[0x6c]), 0x1c);
        joined(with_letters(begun, name, side), &whole_text.block, " )");
    }
    to->block = whole_text.shared();
    return to;
}

// ---- 0x5a4a90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall platforms_folder(uint8_t *self, Text *to) {
    g_repeats_zzzv++;
    const Text start(wide_text("Tracks\\Platforms"));
    Text all, kind, folder;
    const Block &of_kind = *joined(*joined(start.block, &all.block, "\\"), &kind.block, in<Block>(self, 0x6b4));
    joined(*joined(of_kind, &folder.block, "\\"), &to->block, in<Block>(self, 0x6b8));
    return to;
}

// ---- 0x5e67d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pieces_joined(uint8_t *self, bool is_first, uint8_t *piece, bool is_back) {
    g_repeats_zzzv++;
    void *const line = of<void *>(0x5bffe0, piece);
    const bool is_turned = is_back != is_first;
    while (piece) {
        if (is_turned) tell(0x5c5f80, piece, 0u);
        uint8_t *const next = is_back ? piece_before(piece) : piece_after(piece);
        tell(0x5e5a90, line, piece, 1u);
        tell(is_first ? 0x5d89c0 : 0x5d8ce0, self, piece, (uint32_t)!next, 0u);
        piece = next;
    }
}
// ---- 0x5c5f80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_turned_round(uint8_t *self, bool and_order) {
    g_repeats_zzzv++;
    enum : uint32_t { HAS_BOTH_WAYS = 4, TABLE = 0xf35618, ASSIGN = 0x4e6410 };
    if (in(ask<void *>(self + 0x40, 0x94), 0x18) & HAS_BOTH_WAYS) of(0x5c5ee0, self);
    else self[0x190] = !self[0x190];
    if (!and_order) return;
    uint8_t *const before = piece_before(self), *const after = piece_after(self);
    kept_anew(self + 0x158, TABLE, after, ASSIGN);
    kept_anew(self + 0x174, TABLE, before, ASSIGN);
}
// ---- 0x5e29d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_between(uint8_t *self, void *how, uint8_t *piece) {
    g_repeats_zzzv++;
    enum : uint32_t { ANOTHERS = 1, OWN = 2 };   // (whose end it is that the other has to meet)
    alignas(16) Turned from, to;
    of(0xbc51e0, &from);
    of(0xbc51e0, &to);
    const auto end_of = [](uint8_t *of_piece, uint32_t which, Turned &its) { tell(0x847530, of_piece + 0x40, which, &its); };
    uint8_t *const after = piece_after(piece);
    end_of(after ? after : piece, after ? 0 : 1, from);
    uint8_t *const before = piece_before(piece);
    end_of(before ? before : piece, before ? 1 : 0, to);
    tell(0x5dad90, self, how, &from, &to, piece, (uint32_t)(after ? ANOTHERS : OWN), (uint32_t)(before ? ANOTHERS : OWN), piece);
}

// ---- 0x83a7b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall piece_forgotten(uint8_t *self) {
    g_repeats_zzzv++;
    if (!has_object(self + 0x2a8)) return;
    if (uint8_t *const piece = part_of(self + 0x2a8, PIECE)) tell(0x82fc00, design_of(piece), 0u);
    nothing_referred(self, 0x2a4);
}

// ---- 0x835910 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void state_begun(uint8_t *self, uint32_t which, uint32_t how) {
    in(self, 0xb0) = which;
    in(self, 0xb4) = 0;
    in(self, 0xb8) = how;
}
void __thiscall goes_from(uint8_t *self, void *to, void *from, uint32_t how) {
    g_repeats_zzzv++;
    enum : uint32_t { GOING = 2 };
    refers_to(self, 0x44, from);
    refers_to(self, 0x58, to);
    state_begun(self, GOING, how);
    of(0x834a90, self);
}
// ---- 0x4d2700 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_goes_from(uint8_t *self, void *to, void *from, uint32_t how) {
    g_repeats_zzzv++;
    enum : uint32_t { GOING = 6 };
    refers_to(self, 0x40, from);
    refers_to(self, 0x54, to);
    state_begun(self, GOING, how);
    ask(self, 0x1c);
}
// ---- 0x7f5490 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sent_to(uint8_t *self, void *where, void *whom) {
    g_repeats_zzzv++;
    enum : uint32_t { DOES = 0xe, STEP = 2, MOVE = 0xf1 };
    refers_to(self, 0x53c, where);
    refers_to(self, 0x514, whom);
    tell(0x7cd220, self, (uint32_t)DOES, (uint32_t)STEP);
    in(self, 0xb8) = MOVE;
    in(self, 0xbc) = 0;
    tell(0x7ec730, self, 1u);
}

// ---- 0x98eb30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall item_shut(uint8_t *self) {
    g_repeats_zzzv++;
    enum : uint32_t { ITEM = 0x1341354, SHUT = 0x48 };
    of(0x501fb0, self);
    const auto item = [self] { return other<ITEM>(self, 0x34); };
    if (!item()) return;
    kept_anew(self + 0x34, 0xf7ff18, nullptr, 0x98bc00);
    self[0x209] = 1;
    ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(SHUT, self[0x20b]);
    const auto screen = [] {
        uint8_t *const its = at<uint8_t *>(0x13429a8);
        return its ? its : singleton<uint8_t *>(0xa63450);
    };
    uint8_t *&over = in<uint8_t *>(self, 0x204);
    if (over == screen() + 0x200) in(screen(), 0x48) = 0;
    else in<uint8_t *>(screen(), 0x48) = over;
    if (!self[0x208]) return;
    void *const room = memory(0x1b0);
    void *const window = room ? tell<void *>(0x9a8460, room, 0u) : nullptr;
    tell(0x9a7f80, window, item());
}

// ---- 0x9de680 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Sky {
    uint8_t is_simple, unknown1[3];
    uint32_t unknown4;
    uint8_t unknown8, unknown9[3];
    uint32_t unknownc, unknown10;
    void *map, *colour;
    uint8_t unknown1c;
};
struct Value { uint8_t kind, at, unknown2[2]; };   // (what is set of a shader, and from which on)
Sky *__fastcall sky_made(Sky *self) {
    g_repeats_zzzv++;
    enum : uint32_t { TEXTURE = 5, FOUR_NUMBERS = 0xc };
    self->unknown4 = 0;
    self->unknown8 = 1;
    self->unknownc = 0;
    self->unknown10 = at(0x1341868);
    self->unknown1c = 1;
    self->is_simple = at(0x13d3184) != 1;
    const auto named = [](const char *name) {
        const Text its(made_by(0xbcfb10, name));
        return tell<void *>(0xbdf1a0, at<void *>(0x13d0e04), &its);
    };
    const auto set = [](void *what, uint8_t kind, const void *to) { tell(0x4377e0, what, Value{kind, 0, {}}, to); };
    self->map = named("EnvCubemap");
    void *const none = nullptr;
    set(self->map, TEXTURE, &none);
    self->colour = named("EnvCubemapColour");
    const float colour[] = {0.4f, 0.4f, 0.4f, 0.6f};
    set(self->colour, FOUR_NUMBERS, colour);
    return self;
}

// ---- 0x4c7e40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall camera_turns(uint8_t *self, const float *time) {
    g_repeats_zzzv++;
    enum : uint32_t { STANDS = 5, DOES = 7 };
    constexpr float HALF_ROUND = 3.1415927410125732f;
    const auto camera = [self] { return other<0x12f5300>(self, 0x5c); };
    const bool moves = tell<uint8_t>(0x4d1e80, camera(), self + 0xa0, (float)((Exact)in<float>(self, 0x98) * *time), 0u) != 0;
    const bool turns = tell<uint8_t>(0x4d1fa0, camera(), self + 0xb0, (float)((Exact)*time * HALF_ROUND), 0u) != 0;
    uint32_t &state = in(self, 0xc4);
    if (turns || moves || state == STANDS) return;
    state = STANDS;
    tell(0x7d6560, of<void *>(0x4c5890, self), (uint32_t)DOES, 0u);
}

// ---- 0x462b40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { SMOKE = 0x1106e4c };
uint8_t *__thiscall smoke_for(uint8_t *self, int32_t which, int32_t of_seven) {
    g_repeats_zzzv++;
    enum : int32_t { SEVEN = 7 };
    if (which <= -1) return of_seven < 0 || of_seven >= SEVEN ? nullptr : in<Reference *>(self, 0x50)[of_seven].its<SMOKE>();
    if (in<int32_t>(self, 0x4c) <= which) tell(0x461260, self + 0x48, which + 1);
    const auto slot = [self, which]() -> Reference & { return in<Reference *>(self, 0x48)[which]; };
    if (!slot().its<SMOKE>()) {
        void *const room = memory(0x110);
        Reference made;
        tell(0x460c00, &made, room ? tell<void *>(0x45efb0, room, 0u, 0u, 0u) : nullptr);
        tell(0x4603c0, &slot(), &made);
        reference_gone(&made, 0);
    }
    made_known(slot().its<SMOKE>());
    return slot().its<SMOKE>();
}

// ---- 0xa9f8c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall terrain_listed(uint8_t *self) {
    g_repeats_zzzv++;
    void *const room = memory(0x20);
    void *const all = room ? of<void *>(0x80b630, room) : nullptr;
    for (int32_t i = 0; i < in<int32_t>(self, 0x28); i++) {
        const auto one = [self, i] { return in<Reference *>(self, 0x24)[i].its<0x13ce3d8>(); };
        if (one()) tell(0xabe3c0, one(), all);
    }
    return all;
}

// ---- 0x59ade0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Heard { Heard *next; uint32_t unknown; void *who; };   // (one with none after it is the list's end)
void __thiscall circuit_told(uint8_t *self, bool of_length, bool of_look, bool of_end) {
    g_repeats_zzzv++;
    if (self[0xd8]) {   // of all of it
        of_length = of_look = of_end = true;
        self[0xd8] = 0;
    }
    const auto train = [self] { return other<TRAIN>(self, 0x50); };
    if (of_length) tell(0x5a7ea0, train(), self);
    if (of_look) tell(0x5b04e0, train(), self);
    if (of_end) tell(0x5b0530, train(), self);
    if (!of_length && !of_look) return;
    const auto unless_end = [](Heard *one) { return one->next ? one : nullptr; };
    for (Heard *one = unless_end(in<Heard *>(self, 0xb8)); one;) {
        Heard *const next = unless_end(one->next);
        if (of_look) ask(one->who, 4, self);
        if (of_end) ask(one->who, 8, self);
        ask(one->who, 0, self);
        one = next;
    }
}
// ---- 0x59d7b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall circuit_turned_round(uint8_t *self) {
    g_repeats_zzzv++;
    enum : uint32_t { GOES_BOTH_WAYS = 0x100 };
    if (!(kind_flags(of<uint8_t *>(0x59ac60, self)) & GOES_BOTH_WAYS)) return;
    self[0xb4] = !self[0xb4];
    for (uint8_t *line = other<LINE>(self, 0x6c); line; line = of<uint8_t *>(0x5d49d0, line)) of(0x5e6550, line);
    tell(0x59c270, self, 1u, 0u);
    tell(0x4c1740, other<TRAIN>(self, 0x50), 0u);
}

// ---- 0x746390 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall clothes_changed(uint8_t *self, int32_t which) {
    g_repeats_zzzv++;
    enum : uint32_t { CLOTHES = 0x13070dc, WORN = 5 };
    struct Set { uint8_t *all; uint32_t unknown; int32_t many; uint32_t unknownc; };
    const auto asked_for = [](void *wardrobe, uint8_t *slot) { tell(0x7bc060, wardrobe, part_of(slot + 4, CLOTHES)); };
    if (self[0xe49]) {
        for (uint32_t i = 0; i < WORN; i++) {
            uint8_t *const slot = self + 0xe54 + i * sizeof(Reference);
            uint8_t *const its = part_of(slot + 4, CLOTHES);
            tell(0x7bc060, singleton(0x741e60), its);
            nothing_referred(slot, 0);
        }
        self[0xe49] = 0;
    }
    if (which < 0) return;
    const Set &set = in<Set>(self, 0xd94 + which * sizeof(Set));
    void *const wardrobe = singleton(0x741e60);
    for (int32_t i = 0; i < set.many; i++) asked_for(wardrobe, set.all + i * sizeof(Reference));
}

// ---- 0x87f420 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void **__thiscall sound_named(void **self, const char *name, uint32_t how) {
    g_repeats_zzzv++;
    {
        const Text its(name ? wide_text(name) : no_wide_text());
        Text whole_name;
        const Bytes called(*joined(its.block, &whole_name.block, ":sid"));
        tell(0xbd15a0, self, &called, how);
        *self = (void *)0xf3f494;
    }
    *self = (void *)0xf3f49c;
    return self;
}

// ---- 0x9b93a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall choice_shown(uint8_t *self, uint32_t what, uint32_t) {
    g_repeats_zzzv++;
    enum : uint32_t { CHOSEN = 0x13 };
    if (what != CHOSEN) return false;
    const uint32_t which = in(in<void *>(self, 0x100), 0x278);   // (0 is none)
    void *const line = in<void *>(self, 0xd4);
    if (!line) return true;
    if (which) tell(0x9c6ad0, line, in<void **>(singleton(0x477680), 0xa8)[which - 1]);
    else {
        const Text nothing(wide_text(""));
        tell(0x9c6ad0, line, &nothing);
    }
    return true;
}

// ---- 0x4c5460 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Turned *__fastcall station_turned(Turned *to, uint8_t *self, uint32_t which) {
    g_repeats_zzzv++;
    struct Way { float x, y, z, unknownc; };
    alignas(16) struct { float place[3], how_far; Way ways[3]; uint32_t unknown40; } found;
    found.how_far = 3.402823466e+38f;
    for (uint32_t i = 0; i < 3; i++) found.ways[i].x = i == 0, found.ways[i].y = i == 1, found.ways[i].z = i == 2;
    found.unknown40 = 0;
    const uint32_t part = in(tell<void *>(0x59e1f0, other<RIDE>(self, 0x360), which), 0x10);
    tell(0x5da220, lines_of(other<RIDE>(self, 0x360)), part, 0u, &found, 0u, 0u, 0.5f, 0u, 0u, 0u, 0u, 0u);
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t *const way = (const uint32_t *)&found.ways[i];
        uint32_t *const row = (uint32_t *)to->rows[i];
        row[0] = way[0], row[1] = way[1], row[2] = way[2], row[3] = 0;
        ((uint32_t *)to->rows[3])[i] = ((const uint32_t *)found.place)[i];
    }
    to->rows[3][3] = 1;
    return to;
}

// ---- 0xa52b40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__fastcall file_named(Text *to, uint32_t kind, Block called) {   // (let go here)
    g_repeats_zzzv++;
    const Text name(called);
    Text ending, folder, start, dotted;
    const Block &its_ending = *of<const Block *>(0xa52ac0, &ending);
    const Block &all = *joined(*of<const Block *>(0xa52740, &folder, kind), &start.block, name.block);
    joined(*joined(all, &dotted.block, "."), &to->block, its_ending);
    return to;
}

// ---- 0x4c2100 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall thought_named(uint8_t *self, const Text *called) {
    g_repeats_zzzv++;
    Text name(called->shared());
    {
        const Text me(wide_text("%ME%")), place(wide_text("#ME#"));
        put_in(name.block, place, me.block);
    }
    Block &own = in<Block>(self, 0x6c);
    if (name.block->length) text_shared(own, name.block);
    else {
        Text usual;
        text_shared(own, *tell<const Block *>(0x4c0db0, self, &usual));
    }
    struct { uint32_t kind; Text what; } said = {0xf31f34, Text()};
    {
        Text its;
        tell(0x4c1000, self, &its);
        said.what.block = its.shared();
    }
    ask(self + 0x40, 0x80, &said);
    of(0x4c0c90, self);
}

// ---- 0xa1be00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall all_replaced(Block *text, Block what, Block with) {   // (both are let go here)
    g_repeats_zzzv++;
    const Text its(with), wanted(what);
    for (int32_t at_ = 0; (at_ = tell<int32_t>(0xbcee60, text, &wanted, at_)) != -1;) {
        Text after, before, begun, whole_text;
        const Block &rest = *part_of_text(*text, &after.block, at_ + wanted.block->length, -1);
        const Block &start = *joined(*part_of_text(*text, &before.block, 0, at_), &begun.block, its.block);
        text_shared(*text, *joined(start, &whole_text.block, rest));
    }
}

// ---- 0x6879a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall chosen_folder(uint8_t *self, Text *to) {
    g_repeats_zzzv++;
    const int32_t many = in<int32_t>(self, 0x190), which = in<int32_t>(self, 0x2d0);
    if (many <= 0 || which >= many) {
        tell(0x687720, self, to);
        return to;
    }
    Text start, with;
    joined(*joined(*tell<const Block *>(0x687720, self, &start), &with.block, in<Block *>(self, 0x18c)[in(self, 0x2d0)]), &to->block, "\\");
    return to;
}

// ---- 0x563300 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall any_rider_does(uint8_t *self, uint32_t which, uint32_t what) {
    g_repeats_zzzv++;
    const int32_t many = in<int32_t>(self, 0xc4);
    for (int32_t i = 0; i < many; i++) {
        const auto rider = [self, i] { return in<Reference *>(self, 0xc0)[i].its<RIDER>(); };
        if (ask<uint8_t>(rider(), 0x30, which, what)) return true;
        which -= of(0x50e6d0, rider());
    }
    return false;
}

// ---- 0x7a8490 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall sits_down(uint8_t *self, uint32_t, void *on, uint32_t *is_done) {   // when it is the seat (or shop) it was going to
    g_repeats_zzzv++;
    enum : uint32_t { A_SEAT = 0x12f51b4, A_SHOP = 0x13cde74, RIDES = 7, GETS_IN = 5, SHOPS = 0xa, GOES = 0, STANDS = 1, SITS = 6, SITTING = 0xf0 };
    const bool is_seat = part_in(on, A_SEAT) != nullptr, is_shop = part_in(on, A_SHOP) != nullptr;
    const auto seat = [self] { return other<SEAT>(self, 0x2bc); };
    const uint32_t &does = in(self, 0x190);
    uint32_t &step = in(self, 0x194);
    const auto is_ready = [&] {
        if (in<void *>(in<void *>(self, 0x1c0), 0xc) != on || !seat()) return false;
        if (is_seat ? does != RIDES || step != GETS_IN : does != SHOPS || (step != STANDS && step != GOES)) return false;
        return !is_shop || (does == SHOPS && step == STANDS);
    };
    if (!is_ready()) {
        tell(0x7cd220, self, 0u, 0u);
        return 0;
    }
    if (is_seat) {
        step = SITS;
        in(self, 0xb8) = SITTING;
        in(self, 0xbc) = 0;
    }
    seat()[0xc0] = 1;
    in(self, 0x2e8)++;
    *is_done = 1;
    return 1;
}

// ---- 0xc18700 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *part_of_bytes(const Block &text, Block *to, uint32_t from, int32_t count) { return tell<Block *>(0xbd0e90, (void *)&text, to, from, count); }
uint8_t *folder_of(uint8_t *folder, Block *path) {   // as far down as the path goes, what is left of it in `path`
    const auto lock = [folder](uint32_t what) { ask(in<void *>(folder, 0x18), what); };
    enum : uint32_t { SHUT = 8, OPEN = 4 };
    lock(SHUT);
    uint8_t *const child = tell<uint8_t *>(0xbe84f0, folder + 4, path);
    if (!child) {
        lock(OPEN);
        return folder;
    }
    const Block &name = in<Block>(child, 0x14);
    Text start;
    part_of_bytes(*path, &start.block, 0, name->length);
    if (!((uint32_t(__fastcall *)(const Block *, const Text *))0xc167c0)(&name, &start)) {
        lock(OPEN);
        {
            Text rest;
            text_shared(*path, *part_of_bytes(*path, &rest.block, name->length, -1));
        }
        return folder_of(child, path);
    }
    {
        const Text nothing(made_by(0xbcfb10, ""));
        if (uint8_t *const usual = tell<uint8_t *>(0xbe82b0, folder + 4, &nothing)) {
            lock(OPEN);
            return folder_of(usual, path);
        }
    }
    let_go(start.handed_over());
    lock(OPEN);
    return folder;
}
uint8_t *__thiscall folder_found(uint8_t *self, Block *path) {
    g_repeats_zzzv++;
    return folder_of(self, path);
}

// ---- 0xa2d9e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall alike_chosen(uint8_t *self, bool always) {
    g_repeats_zzzv++;
    enum : uint32_t { RIDE_PART = 0x12f5494 };
    const auto chosen = [self] { return in(self, 0x100); };
    if (!always && !chosen()) return;
    uint8_t *const park = at<uint8_t *>(0x12f4e4c);
    const Heard *const first = in<const Heard *>(park, 0x64);
    for (void *thing = first->next ? first->who : nullptr; thing; thing = tell<void *>(0x4cce80, park, thing)) {
        uint8_t *const ride = part_in(thing, RIDE_PART);
        if (!ride) continue;
        const auto own = [self] { return other<RIDE_PART>(self, 0xe0); };
        const uint32_t kind = in(ride, 0x1c8);
        if (kind != in(own(), 0x1c8)) continue;
        ride[0x238] = chosen() != 0;
        if (chosen() && ride != own()) tell(0x595ff0, own(), ride);
    }
}

// ---- 0x8826f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall display_shown(uint8_t *self, uint32_t how) {
    g_repeats_zzzv++;
    enum : uint32_t { IS_KNOWN = 1 };
    const auto picture = [self] { return in<void *>(self, 0xcc); };
    uint32_t &times = in(self, 0xe0);
    if (picture() && in(picture(), 0x64) && !times) {
        if (in<int32_t>(self, 0xe4) > 0) of(0x87f3b0, self + 0xe8);
        else {
            {
                Text name;
                const Block *const its = ask<const Block *>(self + 0x44, 8, &name);
                tell(0x617eb0, at<void *>(0x12f5770), its, -1.0f, 1u);
            }
            {
                const char *const file = in<const char *>(picture(), 0x64);
                const Text path(file ? made_by(0xbcfb10, file) : ((Block(__fastcall *)(uint8_t))0xbd0520)(1));
                const Bytes name(in<Block>(self, 0xb8));
                tell(0x496a40, singleton(0x496040), &name, &path);
            }
            if (in(self, 0x2c) & IS_KNOWN) tell(0x880fb0, self, how);
        }
    }
    times++;
}

// ---- 0xba5820 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall fence_for(uint8_t *self, Text *to, float strength) {   // the weakest that is strong enough
    g_repeats_zzzv++;
    struct Fence { uint32_t unknown; const uint16_t *name; uint8_t unknown8[0x48]; float strength; };
    struct Kept { uint32_t kind; uint8_t *handle; uint32_t unknown[3]; };
    const Fence *best = nullptr;
    float least = -1;
    for (int32_t i = 0; i < in<int32_t>(self, 8); i++) {
        const Fence *const one = in<const Fence *>(part_of(&in<Kept *>(self, 0)[i].handle, 0x13d05fc), 0x50);
        if (!(one->strength >= strength) || (best && !(least > one->strength))) continue;
        least = one->strength;
        best = one;
    }
    if (!best) {
        to->block = wide_text("(ERR NO FENCE!!)");
        return to;
    }
    const Text start(wide_text("("));
    Text with;
    joined(with_letters(start.block, with, best->name), &to->block, ")");
    return to;
}

// ---- 0x61d7f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall person_said(uint8_t *self, Text *to) {
    g_repeats_zzzv++;
    if (has_object(self + 0x74)) {
        Text name;
        text_shared(in<Block>(self, 0x84), *tell<const Block *>(0x7c8700, part_of(self + 0x74, PERSON), &name));
    }
    Text said;
    {
        const Text mark(wide_text("%NAME%"));
        Text form;
        const Block *const its = tell<const Block *>(0x61cb70, self, &form);
        ((void(__fastcall *)(Text *, const Block *, const Text *, const Block *))0xcd25c0)(&said, its, &mark, &in<Block>(self, 0x84));
    }
    {
        const Text mark(wide_text("%STATE%"));
        put_in(said.block, mark, in<Block>(self, 0x88));
    }
    to->block = said.shared();
    return to;
}

// ---- 0x5c1070 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall piece_moves(uint8_t *self) {   // as it should now
    g_repeats_zzzv++;
    enum : uint32_t { HAS_NINE = 0x400000, NINE = 9 };
    constexpr int32_t NONE = -1;
    if (!other<ATTRACTION>(self, 0x94)) return;
    void *const model = model_of(other<ATTRACTION>(self, 0x94));
    if (!model) return;
    tell(0x860530, model, self + 0x130);
    int32_t &now = in<int32_t>(self, 0x220);
    const auto wanted = [self] {
        const int32_t which = in<int32_t>(self, 0x21c);
        void *const shape = ask<void *>(self + 0x40, 0x94);
        int32_t *const moves = &in<int32_t>(shape, 0x8c);   // nine of them, or how many and where they are
        if (!(in(shape, 0x18) & HAS_NINE) || in(shape, 0xe4) == 1) return which < (int32_t)NINE ? moves[which] : NONE;
        return which < moves[0] ? in<int32_t *>(shape, 0x90)[which] : NONE;
    };
    if (now < 0) {
        now = wanted();
        if (now >= 0) {
            move_begun(model, now, 1);
            return;
        }
        move_ended(model, 0);
        now = NONE;
    } else if (wanted() < 0) {
        move_ended(model, now);
        now = NONE;
    } else {
        const int32_t next = wanted();
        tell(0x869950, model, now, next);
        now = wanted();
    }
}

// ---- 0xa26330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall typed_text_taken(uint8_t *self) {
    g_repeats_zzzv++;
    const auto line = [self] { return in<void *>(self, 0xd8); };
    if (self[0xe8]) {
        self[0xe8] = 0;
        deleted(at<void *>(0x12f80d4));
    }
    of(0xa1a840, line());
    {
        Text typed;
        tell(0xa26270, line(), &typed);
        for (const char *mark : (const char *const[]){"\x91", "\x92"}) {   // plain quotes for the round ones
            const Text quote(wide_text("'")), place(wide_text(mark));
            put_in(typed.block, place, quote.block);
        }
        text_shared(in<Block>(in<void *>(self, 0xe4), 0x114), typed.block);
        of(of<uint8_t>(0xa1d3c0, line()) ? 0x6afc20 : 0x6b0990, in<void *>(self, 0xdc));
        of(0xa1ad40, line());
    }
    if (void *const heard = in<void *>(self, 0x3c)) ask(heard, 0xec, self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x586880[] = {0x57, 0x8b, 0xf9, 0x8b, 0x8f, 0xd0, 0x01, 0x00, 0x00, 0xe8, 0x02, 0xe9, 0x62, 0x00};
REWRITE("RepeatsZZZV::GateOpened", 0x586880, first_0x586880, (&gate_opened), &g_repeats_zzzv);
static const uint8_t first_0x586750[] = {0x55, 0x8b, 0xe9, 0x8b, 0x8d, 0xd0, 0x01, 0x00, 0x00, 0xe8, 0x32, 0xea, 0x62, 0x00};
REWRITE("RepeatsZZZV::GateShut", 0x586750, first_0x586750, (&gate_shut), &g_repeats_zzzv);
static const uint8_t first_0x784970[] = {0x53, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x1c, 0x01, 0x00, 0x00, 0x84, 0xc0, 0xb3};
REWRITE("RepeatsZZZV::ThingDropped", 0x784970, first_0x784970, (&thing_dropped), &g_repeats_zzzv);
static const uint8_t first_0x822db0[] = {0x83, 0xec, 0x0c, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xf4, 0x00, 0x00, 0x00, 0x84};
REWRITE("RepeatsZZZV::OwnerFound", 0x822db0, first_0x822db0, (&owner_found), &g_repeats_zzzv);
static const uint8_t first_0x8b8940[] = {0x6a, 0xff, 0x68, 0x75, 0x5d, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::RideWindowEnded", 0x8b8940, first_0x8b8940, (&ride_window_ended), &g_repeats_zzzv);
static const uint8_t first_0x640b20[] = {0x6a, 0xff, 0x68, 0x63, 0x1a, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::GlyphsNamed", 0x640b20, first_0x640b20, (&glyphs_named), &g_repeats_zzzv);
static const uint8_t first_0x72dd90[] = {0x6a, 0xff, 0x68, 0x4c, 0xc7, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::DesignWindowEnded", 0x72dd90, first_0x72dd90, (&design_window_ended), &g_repeats_zzzv);
static const uint8_t first_0x5351e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd3, 0xb2, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZV::PlaceFor", 0x5351e0, first_0x5351e0, (&place_for), &g_repeats_zzzv);
static const uint8_t first_0x592980[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x44, 0x8b, 0x45, 0x0c, 0x53, 0x8b};
REWRITE("RepeatsZZZV::MarkedPlace", 0x592980, first_0x592980, (&marked_place), &g_repeats_zzzv);
static const uint8_t first_0xcc94e0[] = {0x6a, 0xff, 0x68, 0x90, 0x68, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::ColumnWith", 0xcc94e0, first_0xcc94e0, (&column_with), &g_repeats_zzzv);
static const uint8_t first_0xa41620[] = {0x6a, 0xff, 0x68, 0xd1, 0xea, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::ScenarioSaid", 0xa41620, first_0xa41620, (&scenario_said), &g_repeats_zzzv);
static const uint8_t first_0x9823e0[] = {0x6a, 0xff, 0x68, 0xdf, 0xd4, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::InventionGroup", 0x9823e0, first_0x9823e0, (&invention_group), &g_repeats_zzzv);
static const uint8_t first_0x9c1870[] = {0x6a, 0xff, 0x68, 0xfd, 0x38, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::GroupTitle", 0x9c1870, first_0x9c1870, (&group_title), &g_repeats_zzzv);
static const uint8_t first_0xae5d40[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x04, 0x33, 0xdb, 0x3b, 0xc3, 0x89, 0x5c};
REWRITE("RepeatsZZZV::UnusedEnded", 0xae5d40, first_0xae5d40, (&unused_ended), &g_repeats_zzzv);
static const uint8_t first_0x88c4c0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x1e, 0x4e, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZV::SignWritten", 0x88c4c0, first_0x88c4c0, (&sign_written), &g_repeats_zzzv);
static const uint8_t first_0x6f7330[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x28, 0x82, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZV::PlayerMade", 0x6f7330, first_0x6f7330, (&player_made), &g_repeats_zzzv);
static const uint8_t first_0x6f5680[] = {0x6a, 0xff, 0x68, 0x93, 0x7e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::TeamMade", 0x6f5680, first_0x6f5680, (&team_made), &g_repeats_zzzv);
static const uint8_t first_0x6f2830[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0x71, 0x44, 0x4e, 0x89, 0x4c, 0x24, 0x04, 0x89, 0x74};
REWRITE("RepeatsZZZV::TeamTakenOver", 0x6f2830, first_0x6f2830, (&team_taken_over), &g_repeats_zzzv);
static const uint8_t first_0x6f2010[] = {0x6a, 0xff, 0x68, 0xb9, 0x76, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::SideNamed", 0x6f2010, first_0x6f2010, (&side_named), &g_repeats_zzzv);
static const uint8_t first_0x5a4a90[] = {0x6a, 0xff, 0x68, 0xf4, 0x2a, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::PlatformsFolder", 0x5a4a90, first_0x5a4a90, (&platforms_folder), &g_repeats_zzzv);
static const uint8_t first_0x5e67d0[] = {0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x14, 0x8b, 0xe9, 0x8b, 0xce, 0xe8, 0x00, 0x98};
REWRITE("RepeatsZZZV::PiecesJoined", 0x5e67d0, first_0x5e67d0, (&pieces_joined), &g_repeats_zzzv);
static const uint8_t first_0x5c5f80[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x50, 0x50, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZV::PieceTurnedRound", 0x5c5f80, first_0x5c5f80, (&piece_turned_round), &g_repeats_zzzv);
static const uint8_t first_0x5e29d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZV::PieceBetween", 0x5e29d0, first_0x5e29d0, (&piece_between), &g_repeats_zzzv);
static const uint8_t first_0x83a7b0[] = {0x53, 0x8b, 0xd9, 0x8b, 0x83, 0xa8, 0x02, 0x00, 0x00, 0x57, 0x8b, 0x78, 0x0c, 0x85};
REWRITE("RepeatsZZZV::PieceForgotten", 0x83a7b0, first_0x83a7b0, (&piece_forgotten), &g_repeats_zzzv);
static const uint8_t first_0x835910[] = {0x53, 0x56, 0x8b, 0xd9, 0x57, 0x8d, 0x7b, 0x44, 0x8d, 0x77, 0x08, 0x85, 0xf6, 0x74};
REWRITE("RepeatsZZZV::GoesFrom", 0x835910, first_0x835910, (&goes_from), &g_repeats_zzzv);
static const uint8_t first_0x4d2700[] = {0x53, 0x56, 0x8b, 0xd9, 0x57, 0x8d, 0x7b, 0x40, 0x8d, 0x77, 0x08, 0x85, 0xf6, 0x74};
REWRITE("RepeatsZZZV::CarGoesFrom", 0x4d2700, first_0x4d2700, (&car_goes_from), &g_repeats_zzzv);
static const uint8_t first_0x7f5490[] = {0x53, 0x56, 0x8b, 0xd9, 0x57, 0x8d, 0xbb, 0x3c, 0x05, 0x00, 0x00, 0x8d, 0x77, 0x08};
REWRITE("RepeatsZZZV::SentTo", 0x7f5490, first_0x7f5490, (&sent_to), &g_repeats_zzzv);
static const uint8_t first_0x98eb30[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x13, 0xe2, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZV::ItemShut", 0x98eb30, first_0x98eb30, (&item_shut), &g_repeats_zzzv);
static const uint8_t first_0x9de680[] = {0x6a, 0xff, 0x68, 0x26, 0x5e, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::SkyMade", 0x9de680, first_0x9de680, (&sky_made), &g_repeats_zzzv);
static const uint8_t first_0x4c7e40[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x74, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b};
REWRITE("RepeatsZZZV::CameraTurns", 0x4c7e40, first_0x4c7e40, (&camera_turns), &g_repeats_zzzv);
static const uint8_t first_0x462b40[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x33, 0xbd, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZV::SmokeFor", 0x462b40, first_0x462b40, (&smoke_for), &g_repeats_zzzv);
static const uint8_t first_0xa9f8c0[] = {0x6a, 0xff, 0x68, 0x3b, 0x6b, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::TerrainListed", 0xa9f8c0, first_0xa9f8c0, (&terrain_listed), &g_repeats_zzzv);
static const uint8_t first_0x59ade0[] = {0x53, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xd8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x74};
REWRITE("RepeatsZZZV::CircuitTold", 0x59ade0, first_0x59ade0, (&circuit_told), &g_repeats_zzzv);
static const uint8_t first_0x59d7b0[] = {0x56, 0x8b, 0xf1, 0xe8, 0xa8, 0xd4, 0xff, 0xff, 0x8b, 0x88, 0xf4, 0x06, 0x00, 0x00};
REWRITE("RepeatsZZZV::CircuitTurnedRound", 0x59d7b0, first_0x59d7b0, (&circuit_turned_round), &g_repeats_zzzv);
static const uint8_t first_0x746390[] = {0x53, 0x55, 0x8b, 0xe9, 0x8a, 0x85, 0x49, 0x0e, 0x00, 0x00, 0x84, 0xc0, 0x56, 0x57};
REWRITE("RepeatsZZZV::ClothesChanged", 0x746390, first_0x746390, (&clothes_changed), &g_repeats_zzzv);
static const uint8_t first_0x87f420[] = {0x6a, 0xff, 0x68, 0x3b, 0x39, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::SoundNamed", 0x87f420, first_0x87f420, (&sound_named), &g_repeats_zzzv);
static const uint8_t first_0x9b93a0[] = {0x6a, 0xff, 0x68, 0x63, 0x2a, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::ChoiceShown", 0x9b93a0, first_0x9b93a0, (&choice_shown), &g_repeats_zzzv);
static const uint8_t first_0x4c5460[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xfa};
REWRITE("RepeatsZZZV::StationTurned", 0x4c5460, first_0x4c5460, (&station_turned), &g_repeats_zzzv);
static const uint8_t first_0xa52b40[] = {0x6a, 0xff, 0x68, 0x41, 0x14, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::FileNamed", 0xa52b40, first_0xa52b40, (&file_named), &g_repeats_zzzv);
static const uint8_t first_0x4c2100[] = {0x6a, 0xff, 0x68, 0x6e, 0x2f, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::ThoughtNamed", 0x4c2100, first_0x4c2100, (&thought_named), &g_repeats_zzzv);
static const uint8_t first_0xa1be00[] = {0x6a, 0xff, 0x68, 0xc0, 0xa5, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::AllReplaced", 0xa1be00, first_0xa1be00, (&all_replaced), &g_repeats_zzzv);
static const uint8_t first_0x6879a0[] = {0x6a, 0xff, 0x68, 0xd0, 0xa6, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::ChosenFolder", 0x6879a0, first_0x6879a0, (&chosen_folder), &g_repeats_zzzv);
static const uint8_t first_0x563300[] = {0x83, 0xec, 0x08, 0x8b, 0x81, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x55, 0x56, 0x33, 0xdb};
REWRITE("RepeatsZZZV::AnyRiderDoes", 0x563300, first_0x563300, (&any_rider_does), &g_repeats_zzzv);
static const uint8_t first_0x7a8490[] = {0x53, 0x55, 0x56, 0x8b, 0x74, 0x24, 0x14, 0x85, 0xf6, 0x57, 0x8b, 0xf9, 0x74, 0x27};
REWRITE("RepeatsZZZV::SitsDown", 0x7a8490, first_0x7a8490, (&sits_down), &g_repeats_zzzv);
static const uint8_t first_0xc18700[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xb3, 0xfa, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZV::FolderFound", 0xc18700, first_0xc18700, (&folder_found), &g_repeats_zzzv);
static const uint8_t first_0xa2d9e0[] = {0x51, 0x8a, 0x44, 0x24, 0x08, 0x84, 0xc0, 0x56, 0x8b, 0xf1, 0x75, 0x0e, 0x8b, 0x86};
REWRITE("RepeatsZZZV::AlikeChosen", 0xa2d9e0, first_0xa2d9e0, (&alike_chosen), &g_repeats_zzzv);
static const uint8_t first_0x8826f0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x63, 0x3f, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZV::DisplayShown", 0x8826f0, first_0x8826f0, (&display_shown), &g_repeats_zzzv);
static const uint8_t first_0xba5820[] = {0x6a, 0xff, 0x68, 0x66, 0xaf, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::FenceFor", 0xba5820, first_0xba5820, (&fence_for), &g_repeats_zzzv);
static const uint8_t first_0x61d7f0[] = {0x6a, 0xff, 0x68, 0x87, 0xc2, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZV::PersonSaid", 0x61d7f0, first_0x61d7f0, (&person_said), &g_repeats_zzzv);
static const uint8_t first_0x5c1070[] = {0x51, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xac, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZZZV::PieceMoves", 0x5c1070, first_0x5c1070, (&piece_moves), &g_repeats_zzzv);
static const uint8_t first_0xa26330[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x14, 0xb9, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZV::TypedTextTaken", 0xa26330, first_0xa26330, (&typed_text_taken), &g_repeats_zzzv);
