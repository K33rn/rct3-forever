// More functions that ask what a thing refers to: windows and controls made and shown anew, tools with the packs that are there, thoughts and trains made, pools and
// animals ended, keys and a stack's depth, tracks put together where they meet.
#include "libraries.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzzh;

enum : uint32_t { TEXTS = 0x1303cfc, ONE = 0x3f800000, NEW_CHILD = 6, SCREEN = 0x13d0db8, PICTURES = 0x13d0e04 };

struct Picture : Found {   // one that the texts name
    void *found;
    explicit Picture(const char *name) { found = tell<void *>(0x41cb90, this, name, (uint32_t)TEXTS, 1u); }
};
void tip_given(void *control, const Text &text) { tell(0x6ae070, control, &text.block); }
void picture_given(void *control, const char *name) {
    const Picture picture(name);
    tell(0x67b4b0, control, picture.found, 0u);
}
void child_added(void *child, void *window) { tell(0x6b1330, child, (uint32_t)NEW_CHILD, window); }
bool has_pack(uint32_t which) {
    enum : uint32_t { ALL_PACKS = 0x130ac28, ARE_LOOKED_FOR = 0x130ac24 };
    if (!at<uint8_t>(ARE_LOOKED_FOR)) of(0x80a7f0, &at(ALL_PACKS));
    return at(ALL_PACKS) >> (which & 0x1f) & 1;
}
void added(Block &text, const Block &more) {   // (no further than its end)
    const uint32_t many = more->length;
    room_for(text, text->length + many + 1);
    const uint16_t *const from = more->wide;
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += many;
}
void refers_too(uint8_t *made, uint8_t *handle) {   // a reference more by a handle that is there
    field(handle, 8)++;
    in(made, 0) = 0xf26ae0;
    in<uint8_t *>(made, 4) = handle;
    in<uint8_t *>(made, 0x10) = made;
    Node *const link = (Node *)(made + 8), *const head = field<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
}
void array_ended(void *all, uint32_t size, uint32_t many, uint32_t each) { ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, many, each); }
void freed(void *room) { ((void(__cdecl *)(void *))0xbce010)(room); }
void *room_for_many(uint32_t bytes) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(bytes); }
template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
uint8_t version_of(void *shape) { return of<uint8_t *>(0xbb3e70, shape)[1]; }

// ---- 0x4abdf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Area { uint32_t is[6]; Area() { of(0x843900, this); } };
void *__thiscall blocks_made(uint8_t *self, uint8_t is_built) {   // what a scenery piece keeps free around it: the boxes that its shape has, or one around all of it
    g_repeats_zzzzh++;
    enum : uint32_t { PLACE = 0x40, SHAPE = 0x294, PIECE_PLACED = 0x3ac, MANY = 0x20, BOXES = 0x24, ALL_SIDES = 0xf, WHEN_BUILT = 0x10, WHEN_NOT = 0x20 };
    struct Box { uint32_t x, y, up, how; };
    void *list = memory(0x20);
    if (list) list = of<void *>(0x80b630, list);
    const auto many = [self] {
        void *const shape = in<void *>(self, SHAPE);
        return version_of(shape) >= 2 ? in<int32_t>(shape, MANY) : 0;
    };
    const auto listed = [list](const Area &area, uint32_t sides) {
        void *const room = memory(0x44);
        tell(0x80b670, list, room ? tell(0x80b940, room, &area, sides, 0u, 1u, 0u, 0u) : 0u);
    };
    if (!many()) {
        Area area;
        ask(other<PLACED>(self, PIECE_PLACED) + PLACE, 0x1c, &area);
        listed(area, ALL_SIDES);
        return list;
    }
    for (int32_t i = 0; i < many(); i++) {
        const Box &box = in<Box *>(in<void *>(self, SHAPE), BOXES)[i];
        if (!(box.how & (is_built ? WHEN_BUILT : WHEN_NOT))) continue;
        Area area;
        tell(0x846ff0, other<PLACED>(self, PIECE_PLACED) + PLACE, &area, box.x, box.y);
        area.is[4] += box.up;
        const uint32_t sides = box.how & ALL_SIDES;
        const uint32_t turned = of(0x59a2d0, ask<void *>(self + PLACE, 0x24));
        listed(area, ((uint32_t(__fastcall *)(uint32_t, uint32_t))0x8438e0)(sides, turned));
    }
    return list;
}

// ---- 0x7485b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall family_shown(uint8_t *self) {   // the one chosen: the names of its members, and whether this one leads it
    g_repeats_zzzzh++;
    enum : uint32_t { CHOSEN = 0xd4, LIST = 0xdc, LEADER = 0xec, LEADS = 0xf8, ROWS = 0x104, NAMES = 0x1c8, NAME = 0x40, SOMEONE = 0x13064bc };
    struct Member { uint32_t unknown; void *handle; uint32_t unknown8[3]; };
    struct Family { uint32_t unknown; Member *all; uint32_t unknown8; int32_t many; uint32_t row, unknown14; void *leader; uint32_t its, leaders; };
    const auto chosen = [self] { return in<const Family *>(self, CHOSEN); };
    if (!chosen()) return;
    uint8_t *const rows = in<uint8_t *>(self, LIST) + ROWS;
    const int32_t many = chosen()->many;
    tell(0x6a0b20, rows, many);
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const one = part_of(&chosen()->all[i].handle, SOMEONE);
        text_shared(in<Block *>(rows, NAMES)[i], in<Block>(one, NAME));
        of(0x6a0560, rows);
    }
    void *leader = nullptr;
    if (many) {
        tell(0x6a0040, rows, chosen()->row);
        leader = chosen()->leader;
    }
    tell(0x660d50, in<void *>(self, LEADER), leader);
    of(0x7461b0, self);
    if (leader) {
        in(in<void *>(self, LEADER), 0x188) = chosen()->its;
        in(in<void *>(self, LEADER), 0x18c) = chosen()->leaders;
    }
    const bool leads = chosen()->leaders == chosen()->its;
    {
        const LookedAt found(leads ? "AvatarEditor_TT_CurrentIsLeader" : "AvatarEditor_TT_MakeCurrentLeader");
        tip_given(in<void *>(self, LEADS), Text(words_of(found.ref)));
    }
    picture_given(in<void *>(self, LEADS), leads ? "AvatarEditor_CurrentIsLeaderIcon" : "AvatarEditor_MakeCurrentLeaderIcon");
}

// ---- 0xa91a90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *redrawer() {   // (what draws the ground anew, made when first asked for)
    enum : uint32_t { REDRAWER = 0x1313c60 };
    if (!at<void *>(REDRAWER)) {
        if (void *const room = memory(0x88)) tell(0x8dd190, room, 0u, 0u, 0u);
        made_known(at<void *>(REDRAWER));
    }
    return at<uint8_t *>(REDRAWER);
}
void __fastcall pool_piece_ended(uint8_t *self) {
    g_repeats_zzzzh++;
    enum : uint32_t { POOL = 0x198, X = 0x1f0, Y = 0x1f1, OWN = 0x214, LISTS = 0x13cdfe4, IS_REDRAWN = 0x1313c64, ALL_OF_IT = 0x20 };
    static const uint32_t TABLES[][2] = {{0, 0xf91938}, {4, 0xf91924}, {0x11c, 0xf91910}, {0x124, 0xf91908}};
    tables_set(self, TABLES);
    if (void *const pool = in<void *>(self, POOL)) {
        const uint32_t x = self[X], y = self[Y];
        tell(0xabff60, pool, x, y, x, y);
        tell(0xac0a50, in<void *>(self, POOL), 0u, x, y, x, y);
    }
    of(0xaa15a0, at<void *>(LISTS));
    of(0x8dd710, redrawer());
    redrawer();
    at(IS_REDRAWN) &= ~ALL_OF_IT;
    deleted(in<void *>(self, OWN));
    in(self, 0x19c) = 0xf264b0;
    of(0xbd36c0, self + 0x19c);
    of(0xbd1880, self + 0x17c);
    of(0xbd1880, self + 0x160);
    of(0xcd2b50, self + 0x124);
    of(0x6835a0, self + 0x11c);
    of(0x5f7b70, self);
}

// ---- 0xb9ca60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall fence_price(uint8_t *self) {   // of an enclosure: what is between it and another of the same kind has its own price
    g_repeats_zzzzh++;
    enum : uint32_t { WIDE = 0x64, HIGH = 0x68, TILES = 0x6c, ALL = 0x74, WHICH = 0xac, FENCE = 0xb0, FENCE_KIND = 0x13d05fc, PRICES = 0x50, PRICE = 0x30, PRICE_BETWEEN = 0x34 };
    struct Tile { int32_t which; uint32_t unknown[5]; };
    struct Enclosure { uint32_t unknown[2]; const uint32_t *fence; uint32_t unknownc[0x2b]; };
    static_assert(sizeof(Enclosure) == 0xb8);
    const int32_t own = in<int32_t>(self, WHICH), wide = in<int32_t>(self, WIDE), high = in<int32_t>(self, HIGH);
    int32_t alone = 0, between = 0;
    if (own >= 0) {
        const Tile *const tiles = in<const Tile *>(self, TILES);
        const auto looked_at = [&](int32_t x, int32_t y) {
            const int32_t which = x < 0 || y < 0 || x >= wide || y >= high ? -1 : tiles[y * wide + x].which;
            if (which == own) return;
            if (which >= 0) {
                const uint32_t *const its = in<const Enclosure *>(self, ALL)[which].fence, *const ours = in<const uint32_t *>(self, FENCE + 4);
                if (its[0] == ours[0] && its[1] == ours[1]) {
                    between++;
                    return;
                }
            }
            alone++;
        };
        for (int32_t x = 0; x < wide; x++)
            for (int32_t y = 0; y < high; y++) {
                if (tiles[y * wide + x].which != own) continue;
                looked_at(x + 1, y);
                looked_at(x - 1, y);
                looked_at(x, y + 1);
                looked_at(x, y - 1);
            }
    }
    const auto price = [self](uint32_t which) { return in<int32_t>(in<void *>(other<FENCE_KIND>(self, FENCE), PRICES), which); };
    const int32_t for_alone = price(PRICE) * alone;
    return for_alone + price(PRICE_BETWEEN) * between;
}

// ---- 0xa4aec0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall amount_window_made(uint8_t *self, void *over, uint32_t name, uint32_t about) {   // three pictures and a text
    g_repeats_zzzzh++;
    enum : uint32_t { ABOUT = 0xe8, FIRST = 0xec, SECOND = 0xf0, THIRD = 0xf4, SAYS = 0xf8, COLOUR = 0x12f9570, HOW = 0x94, KEEPS_ITS_PLACE = 0x18, WIDTH = 0x21a };
    static const uint32_t TABLES[][2] = {{0, 0xf8e480}, {4, 0xf8e468}, {0xd4, 0xf8e460}};
    tell(0x6af7e0, self, over, name);
    of(0x4535c0, self + 0xd4);
    tables_set(self, TABLES);
    in(self, 0xe4) = 0;
    in(self, ABOUT) = about;
    const auto picture = [](uint32_t which) {
        void *const room = memory(0xd4);
        return room ? tell<void *>(0x69a280, room, 0u, 0u, which, 0u) : nullptr;
    };
    const auto part = [self](uint32_t which) { return in<void *>(self, which); };
    in<void *>(self, FIRST) = picture(0x13049e4);
    in<void *>(self, SECOND) = picture(0x12fbc24);
    in<void *>(self, THIRD) = picture(0x12f8b04);
    void *const room = memory(0x118);
    in<void *>(self, SAYS) = room ? tell<void *>(0x6ab2a0, room, 0u, 0u, (uint32_t)WIDTH) : nullptr;
    static const uint32_t PARTS[] = {FIRST, SECOND, SAYS, THIRD};
    for (const uint32_t one : PARTS) child_added(part(one), self);
    tell(0xbd14e0, in<uint8_t *>(self, SAYS) + 0xec, 0x12fe854u);
    in(part(SAYS), 0xe4) = in(part(SAYS), 0xe8) = at(COLOUR);
    in(self, 0xc4) = 0;
    for (const uint32_t one : PARTS) in(part(one), HOW) |= KEEPS_ITS_PLACE;
    return self;
}

// ---- 0x4f1a70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall heights_button_shown(uint8_t *self) {   // whether the heights along a ride are shown, or only for as long as it is pointed at
    g_repeats_zzzzh++;
    enum : uint32_t { BUTTON = 0x1e0, TIP = 0x1301a58, TIP_WHEN_ON = 0x1303a2c, HEIGHTS = 0x1106cf8, ARE_ON = 0x30, ARE_ON_FOR_NOW = 0x34 };
    const auto says = [self](uint32_t which) {
        void *const button = in<void *>(self, BUTTON);
        tip_given(button, Text(wide_or_none(at<const uint16_t *>(which))));
    };
    says(TIP);
    const uint8_t *const heights = at<const uint8_t *>(HEIGHTS);
    if (!heights[ARE_ON_FOR_NOW] && !heights[ARE_ON]) {
        picture_given(in<void *>(self, BUTTON), "AttractionEditor_IconRideHeights");
        return;
    }
    picture_given(in<void *>(self, BUTTON), "AttractionEditor_IconRideHeightsOn");
    if (at<const uint8_t *>(HEIGHTS)[ARE_ON]) says(TIP_WHEN_ON);
}

// ---- 0x6d1260 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall amount_said(uint8_t *self, Block *to) {   // "name: how much", as its kind is written
    g_repeats_zzzzh++;
    enum : uint32_t { KIND = 0x70, AMOUNT = 0x78, NAMED = 0x34 };
    enum Kind : uint32_t { LENGTH = 3, SPEED = 7, HEIGHT = 8, MONEY = 9, DISTANCE = 11 };
    const float amount = in<float>(self, AMOUNT);
    char letters[0x20];
    print(letters, "%g", (double)amount);
    of(0x49d480, letters);
    Text says(no_wide_text());
    switch (in(self, KIND) & 0xf) {
        case LENGTH: case HEIGHT: case DISTANCE: {
            Text its;
            text_shared(says.block, *tell<Block *>(0x430be0, &its.block, amount));
            break;
        }
        case SPEED: {
            Text its;
            text_shared(says.block, *tell<Block *>(0x49dd30, &its.block, amount));
            break;
        }
        case MONEY: {
            Text its;
            text_shared(says.block, *((Block * (__fastcall *)(Block *, int32_t))0x442fd0)(&its.block, whole(amount)));
        }   // (and yet the plain number is what is said: the game goes on into the next case)
        [[fallthrough]];
        default:
            let_go(says.handed_over());
            says.block = wide_text(letters);
    }
    Text name, start;
    joined(*joined(*ask<Block *>(self, NAMED, &name.block), &start.block, ": "), to, says.block);
    return to;
}

// ---- 0x686c70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall missing_packs_said(uint8_t *self, uint32_t) {   // (by name, the ones that a file needs)
    g_repeats_zzzzh++;
    enum : uint32_t { FILE = 0xd4, PACKS = 0xd4, MANY = 0xd8, BOX = 0x16569c8 };
    struct Pack { uint32_t unknown[5]; Block name; int32_t which; };
    enum : int32_t { ANY = -1, MANY_KNOWN = 2 };
    Text says(words_of(GameTextRef("LoadSaveDialog_Error_NoPacks")));
    if (uint8_t *const file = in<uint8_t *>(self, FILE)) {
        Text before(wide_text("\n\n"));
        for (int32_t i = 0; i < in<int32_t>(file, MANY); i++) {
            if (!at<uint8_t>(0x130ac24)) of(0x80a7f0, &at(0x130ac28));
            const Pack &pack = in<const Pack *>(file, PACKS)[i];
            if (pack.which == ANY || (pack.which < MANY_KNOWN && at(0x130ac28) >> (pack.which & 0x1f) & 1)) continue;
            {
                Text its;
                added(says.block, *joined(before.block, &its.block, pack.name));
            }
            let_go(before.handed_over());
            before.block = wide_text(",\n");
        }
    }
    void *const box = new_box(BOX);
    const Block start = wide_text(""), title = wide_text("");
    box_asks(box, says.shared(), title, nullptr, ONE_BUTTON, start);
}

// ---- 0xc3d1d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall kinds_found(uint8_t *self) {   // of what an overlay has: by number in the file, from here on the kind itself
    g_repeats_zzzzh++;
    enum : uint32_t { NAME = 0x24, FILE = 0x6c, KINDS = 0xac, MANY_KINDS = 0xa8, PARTS = 0x30, LISTS = 0x3c, IS_TOLD = 0x10f3058, FROM_PARTS = 2 };
    struct Item { uint32_t kind, unknown[4]; };
    struct List { uint32_t unknown[4], bytes, unknown14; Item *all; };
    uint8_t *const file = in<uint8_t *>(self, FILE);
    if (in(file, PARTS) < FROM_PARTS) return;
    const List &list = *in<const List *>(file, LISTS);
    const uint32_t many = list.bytes / sizeof(Item);
    Item *const all = list.all;
    const auto number = [](Text &to, uint32_t is) -> const Block & { return *((Block * (__fastcall *)(Block *, uint32_t))0xc3c100)(&to.block, is); };
    for (uint32_t i = 0; i < many; i++) {
        const uint32_t kind = all[i].kind;
        if (kind >= in(self, MANY_KINDS) && at<uint8_t>(IS_TOLD)) {
            Text says(wide_text("Bad Resource Type index "));
            {
                Text its;
                added(says.block, number(its, kind));
            }
            add_letters(says.block, " for item ");
            {
                Text its;
                added(says.block, number(its, i));
            }
            Block &name = in<Block>(self, NAME);
            if (name->room <= name->length || name->bytes[name->length]) {
                tell(0xbd02b0, &name, name->length);
                name->bytes[name->length] = 0;
            }
            const char *const its_name = name->bytes;
            ((void(__cdecl *)(const char *, ...))0xc34850)("%s in overlay '%s'", letters_of(says.block), its_name);
        }
        all[i].kind = in<const uint32_t *>(self, KINDS)[kind];
    }
}

// ---- 0x74e110 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall avatar_window_ended(uint8_t *self) {
    g_repeats_zzzzh++;
    enum : uint32_t { ARE_SHOWN = 0xf8, HOLDS = 0xe40, PREVIEW = 0xee4, LOOKS = 0xee8, CHOICES = 0xe28, MANY = 5 };
    static const uint32_t TABLES[][2] = {{0, 0xf6b6f8}, {4, 0xf6b6e0}, {0xdc, 0xf6b7f4}, {0xe4, 0xf6b6dc}, {0xe8, 0xf6b6c8}};
    tables_set(self, TABLES);
    if (in(self, ARE_SHOWN))
        for (uint32_t i = 0; i < MANY; i++) tell(0x746390, self, i);
    in(self, ARE_SHOWN) = 0;
    of(0x7469d0, self);
    void *const held = in<void *>(self, HOLDS);
    if (!--in<int16_t>(held, 4)) ask(held, 4);
    if (in(self, PREVIEW)) of(0x74e290, self);
    in(self, PREVIEW) = 0;
    const auto gone = [self](uint32_t which) {
        if (in(self, which)) freed(in<void *>(self, which));
        in(self, which) = 0;
    };
    gone(LOOKS);
    array_ended(self + 0xe54, 0x1c, MANY, 0x746580);
    gone(CHOICES);
    array_ended(self + 0xd94, 0x10, MANY, 0x746f20);
    array_ended(self + 0x2b0, 8, 0x15c, 0x746500);
    in(self, 0x100) = 0xf284e0;
    of(0x6835a0, self + 0xe8);
    of(0xcd2b50, self + 0xdc);
    of(0x6ac050, self);
}

// ---- 0x8ee760 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ground_shade_made(uint8_t *self) {   // as fine as the settings say
    g_repeats_zzzzh++;
    enum : uint32_t { DETAIL = 0x10ed76c, IS_ON = 0x10ed780, FINE = 0x170, STEP = 0x174, SHADE = 0x178, SHOWN = 0x1c0, LETTERS = 0x10 };
    enum : int32_t { COARSEST = 10, FINEST = 11 };
    const auto shade_gone = [self] {
        if (void *const shade = in<void *>(self, SHADE)) {
            if (in(shade, 4) == 1) ask(shade, 0, 1u);
            else in(shade, 4)--;
        }
        in(self, SHADE) = 0;
    };
    const int32_t wanted = at<int32_t>(DETAIL) + 9, at_least = wanted < COARSEST ? (int32_t)COARSEST : wanted, fine = at_least > FINEST ? (int32_t)FINEST : at_least;
    if (fine != in<int32_t>(self, FINE)) {
        in(self, FINE) = fine;
        in<float>(self, STEP) = fine == FINEST ? 4 : 2;
        shade_gone();
        if (void *const shown = in<void *>(self, SHOWN)) ask(shown, 0xc);
        of(0x85b250, called<void *>(0x85bc70));
    }
    if (!at(IS_ON)) {
        shade_gone();
        return;
    }
    if (!in(self, SHADE)) {
        Text name;
        void *made = memory(0x44);
        if (made) {
            name.block = made_by(0xbcfb10, "TerrainShadowHorizon");
            void *const pictures = at<void *>(PICTURES), *const screen = at<void *>(SCREEN);
            const uint32_t size = in(self, FINE);
            made = tell<void *>(0xbfcf40, made, screen, size, size, (uint32_t)LETTERS, tell(0xbdf160, pictures, &name.block), 0u);
        }
        in<void *>(self, SHADE) = made;
    }
    void *const on = of<void *>(0xbfc470, in<void *>(self, SHADE));
    if (ask<uint8_t>(on, 0x28)) {
        tell(0x8e84d0, called<void *>(0x8ea330), 1u, 1u);
        of(0x8e88e0, called<void *>(0x8ea330));
    }
    of(0x8ed250, self);
}

// ---- 0x7adde0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall adviser_thinks(uint32_t which, void *about) {   // of something in the park, and tells
    g_repeats_zzzzh++;
    enum : uint32_t { PARK_THINGS = 0x1306c68, MESSAGES = 0x12f5798, OBJECT = 0xc };
    enum How : int32_t { AS_IT_IS = -2, ANYWHERE = -1, OF_THE_PARK = 0, OF_A_STALL = 4, OF_A_RIDE = 6 };
    static const struct { const char *name; How how; } THOUGHTS[] = {
        {"Thought_PI_General_NoMaintenanceManNear1", AS_IT_IS}, {nullptr, AS_IT_IS}, {"Thought_PI_Ride_NoExit1", OF_THE_PARK}, {"Thought_PI_Ride_NoEntrance1", OF_THE_PARK},
        {"Thought_PI_Ride_NoPathToEntrance1", AS_IT_IS}, {"Thought_PI_Ride_NoPathToExit1", AS_IT_IS}, {"Thought_PI_Ride_InappropriateMusic1", OF_THE_PARK}, {"Thought_PI_Ride_NoRideAssessment1", OF_THE_PARK},
        {"Thought_PI_Ride_LongQueueTime1", OF_A_RIDE}, {"Thought_PI_Ride_LongRideTime1", OF_A_RIDE}, {"Thought_PI_TrackedRide_Boring1", OF_THE_PARK}, {"Thought_PI_Stall_TooExpensive1", OF_A_STALL},
        {"Thought_PI_Stall_TooCheap1", OF_A_STALL}, {"Thought_PI_Stall_NoPathToGetTo1", AS_IT_IS}, {"Thought_PI_Stall_TooManyForDemand1", OF_A_STALL}, {"Thought_PI_Stall_NoEnoughForDemand1", OF_A_STALL},
        {"Thought_PI_Vista_InappropriateStyle1", AS_IT_IS}, {"Thought_PI_Staff_Lazy1", OF_THE_PARK}, {"Thought_PI_Staff_Unhappy1", OF_THE_PARK}, {"Thought_PI_Staff_NoPathToGetTo1", AS_IT_IS},
        {"Thought_PI_Ride_TooIntense1", AS_IT_IS}, {"Thought_PI_Ride_WayTooIntense1", AS_IT_IS}, {"Thought_PI_Ride_Crashed1", AS_IT_IS}, {"Thought_PI_Ride_Crashed_Injuries1", AS_IT_IS},
        {"Thought_PI_Guests_Hungry1", AS_IT_IS}, {"Thought_PI_Guests_Thirsty1", AS_IT_IS}, {"Thought_PI_Guests_Tired1", AS_IT_IS}, {"Thought_PI_Park_Litter1", AS_IT_IS},
        {"Thought_PI_Park_Breakdowns1", AS_IT_IS}, {"Thought_PI_Park_Vandalism1", AS_IT_IS}, {"Thought_PI_Guests_Toilet1", AS_IT_IS}, {"Thought_PI_StallTooBusy1", AS_IT_IS},
        {"Thought_PI_PoolDirty1", AS_IT_IS}, {"Thought_PI_PoolVeryDirty1", AS_IT_IS}, {"Thought_PI_DangerousFlume1", AS_IT_IS}, {"Thought_PI_DangerousDivingBoard1", AS_IT_IS},
        {"Thought_PI_NoMechanicsCanReachRide1", AS_IT_IS}, {"Thought_PI_MechanicBadZones1", AS_IT_IS}, {"Thought_PI_NoKeepersCanReachShelter1", AS_IT_IS}, {"Thought_PI_AnimalKeepersBadZones1", AS_IT_IS},
        {"Thought_PI_CantEvaluateKeeper1", AS_IT_IS}, {"Thought_PI_NoGalleryOnEnclosure1", AS_IT_IS}, {"Thought_PI_AnimalEscaped1", AS_IT_IS}, {"Thought_PI_AnimalNeedsHouse1", AS_IT_IS},
        {"Thought_PI_AnimalCannotReachHouse1", AS_IT_IS}, {"Thought_PI_AnimalHungryFoodTroughsEmpty1", AS_IT_IS}, {"Thought_PI_HouseFullyOccupied1", AS_IT_IS}, {"Thought_PI_TooMuchDung1", AS_IT_IS},
        {"Thought_PI_EnclosureTooSmall1", AS_IT_IS}, {"Thought_PI_EnclosureOvercrowded1", AS_IT_IS}, {"Thought_PI_AnimalAntiSocial1", AS_IT_IS}, {"Thought_PI_AnimalLonely1", AS_IT_IS},
        {"Thought_PI_AnimalKeeperCantReachHut1", AS_IT_IS}, {"Thought_PI_PersonTrappedInEnclosure1", AS_IT_IS}, {"Thought_PI_FenceUnsuitable1", AS_IT_IS}};
    if (!at<void *>(PARK_THINGS))
        if (void *const room = memory(0x58)) tell(0x7a70a0, room, 0u, 0u, 0u);
    uint8_t *const handle = in<uint8_t *>(about, 4);
    struct { const char *name; int32_t how; uint8_t *handle; } given = {nullptr, ANYWHERE, handle};
    if (of(0x7a66b0, at<void *>(PARK_THINGS)) == in(handle, OBJECT)) given.how = OF_THE_PARK;
    if (which < sizeof(THOUGHTS) / sizeof(*THOUGHTS)) {
        given.name = THOUGHTS[which].name;
        if (THOUGHTS[which].how != AS_IT_IS) given.how = THOUGHTS[which].how;
    }
    void *thought = memory(0xa8);
    if (thought)
        thought = (void *)(uintptr_t)call_in_place(0x7adc90, thought, 0x28, [](uint8_t *area, void *context) {
            const auto &it = *(const decltype(given) *)context;
            in(area, 0) = in(area, 4) = in(area, 8) = 0;
            in<const char *>(area, 0xc) = it.name;
            refers_too(area + 0x10, it.handle);
            in<int32_t>(area, 0x24) = it.how;
        }, &given);
    made_known(thought);
    if (!at<void *>(MESSAGES))
        if (void *const room = memory(0x58)) tell(0x61e450, room, 0u, 0u, 0u);
    made_known(at<void *>(MESSAGES));
    tell(0x61ffe0, at<void *>(MESSAGES), thought);
}

// ---- 0x7e4940 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall claw_made(uint8_t *self) {   // that takes hold of people, with someone in it
    g_repeats_zzzzh++;
    enum : uint32_t { TURN = 0x10, LIBRARY = 0x50, SHAPE = 0x88, MESH = 0x90, MODEL = 0xa4, BONE = 0xa8, BONE_AT = 0xb0, IS_NEW = 0xb8, SPARKS = 0xbc, SPARK = 0xc0, COLOUR = 0x10f05e4 };
    in(self, 0) = 0xf73390;
    void *const library = self + LIBRARY;
    of(0xbdbd90, library);
    tell(0x44e2a0, self + SHAPE, "Claw", library, 1u);
    for (uint32_t i = 0xa4; i <= 0xac; i += 4) in(self, i) = 0;
    in(self, BONE_AT) = in(self, BONE_AT + 4) = ~0u;
    self[IS_NEW] = 1;
    void *const room = memory(0x38);
    in(self, SPARKS) = room ? tell(0x49e530, room, 0u) : 0;
    in(self, SPARK) = ~0u;
    for (uint32_t i = 0; i < 16; i++) in(self, TURN + i * 4) = i % 5 ? 0 : (uint32_t)ONE;
    looks_in(library, "Characters\\Pincer\\Claw");
    void *const model = memory(0x190);
    in<void *>(self, MODEL) = model ? tell<void *>(0x86d3a0, model, in(self, MESH), 0xbu, 0u, 0u, 1u, 0u, 0u) : nullptr;
    uint32_t bones;
    {
        const Text name(wide_text("Peep01"));
        bones = ask(in<uint8_t *>(self, MODEL) + 8, 0, &name.block);
    }
    const auto its = [self] { return in<void *>(self, MODEL); };
    in(self, BONE) = tell(0x8619e0, its(), bones, self + IS_NEW);
    in(self, BONE_AT) = 0;
    in(self, BONE_AT + 4) = 1;
    tell(0x869890, its(), 0u, 1u);
    tell(0x860530, its(), self);
    void *const sparks = in<void *>(self, SPARKS);
    in(sparks, 0xc) = 7;
    in(sparks, 0x14) = 8;
    in<float>(sparks, 0x18) = 4;
    in<float>(sparks, 0x1c) = 0.5f;
    const float nowhere[3] = {};
    in(self, SPARK) = tell(0x49ed70, sparks, nowhere, at(COLOUR));
    return self;
}

// ---- 0xb4fa70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall members_listed(uint8_t *self, uint8_t *all) {   // those of a group by themselves, anything else as it is called
    g_repeats_zzzzh++;
    enum : uint32_t { ROWS = 0xe0, ENDS = 0xc, MEMBER = 0x130654c, MEMBER_REFERENCE = 0xf2cd44, HOLDER = 8, WHAT_ELSE = 0x12fd810 };
    of(0x665e90, in<void *>(self, ROWS));
    Node *const end = (Node *)(all + ENDS);
    for (Node *node = *(Node **)all; node != end; node = node->next) {
        Reference &theirs = reference(node->value, HOLDER);
        Reference one;
        refers_too((uint8_t *)&one, theirs.handle);
        one.kind = MEMBER_REFERENCE;
        one.part = theirs.part;
        one.is_known = theirs.is_known;
        if (one.its<MEMBER>()) {
            struct { void *whose; uint8_t *handle; } given = {node->value, one.handle};
            call_in_place(0x666ae0, in<void *>(self, ROWS), 0x1c, [](uint8_t *area, void *context) {
                const auto &it = *(const decltype(given) *)context;
                in<Block>(area, 0x18) = no_wide_text();
                refers_too(area + 4, it.handle);
                in<void *>(area, 0) = it.whose;
            }, &given);
        } else {
            const Block none = no_wide_text();
            tell(0x666870, in<void *>(self, ROWS), node->value, at(WHAT_ELSE), none);
        }
        forget((uint8_t *)&one);
    }
}

// ---- 0x4d28a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall face_begun(uint8_t *self) {   // as the person looks now; without the person there is none
    g_repeats_zzzzh++;
    enum : uint32_t { WHOSE = 0x58, FACE = 0x70, THEIR_FACE = 0x50, WORDS = 16, FIRST = 0xb0, SECOND = 0xb4, MAY = 0x108 };
    in(self, SECOND) = 2;
    in(self, FIRST) = 2;
    const uint8_t *const person = part_of(self + WHOSE, PERSON);
    for (uint32_t i = 0; i < WORDS; i++) in(self, FACE + i * 4) = *(const uint32_t *)(person + THEIR_FACE + i * 4);
    uint8_t *const them = part_of(self + WHOSE, PERSON);
    if (!them || !ask<uint8_t>(them, MAY, 2u, 0u)) ask(self, 0, 1u);
}

// ---- 0x4c1f70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall group_said(uint8_t *self, Block *to, uint32_t) {   // its name, or what one without a name is called, and what it is under that
    g_repeats_zzzzh++;
    enum : uint32_t { NO_NAME = 0x1304b90, WHAT = 0x50 };
    const auto name = [self] { return *of<const Block *>(0x4c0850, self); };
    Text its;
    if (!name()->length) its.block = wide_or_none(at<const uint16_t *>(NO_NAME));
    else {
        its.block = name();
        its.block->holders++;
    }
    Text what, start;
    const Block &under = *ask<Block *>(self, WHAT, &what.block);
    joined(*joined(its.block, &start.block, "\n"), to, under);
    return to;
}

// ---- 0xc01120 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __stdcall message_read(uint32_t *answer, void *window, uint32_t message, uint32_t what, uint32_t more) {   // from Windows: keys and letters are kept until they are asked for
    g_repeats_zzzzh++;
    enum : uint32_t { APPLICATION = 0x13d0d84, KEEPS = 0x10f2ec3, KEYS = 0x140, WATCHES = 0x144, ALL = 0x220, MANY = 0x320, MOST = 0x3f, OWN = 0x10000 };
    enum Message : uint32_t { FOCUS_COMES = 7, FOCUS_GOES = 8, KEY_DOWN = 0x100, LETTER = 0x102 };
    enum Key : uint8_t { BACK = 8, TAB = 9, ENTER = 0xd, SHIFT = 0x10, CONTROL = 0x11, ALT = 0x12, ESCAPE = 0x1b, PAGE_UP = 0x21, PAGE_DOWN, END, HOME, LEFT, UP, RIGHT, DOWN, INSERT = 0x2d, DELETE_KEY = 0x2e, F1 = 0x70, F12 = 0x7b };
    static const struct { Key key; uint8_t is; } KEYS_KNOWN[] = {{BACK, 0},    {TAB, 0x1c}, {ENTER, 2}, {SHIFT, 0xd}, {CONTROL, 0xc}, {ALT, 0xf}, {ESCAPE, 7},   {PAGE_UP, 0xa},   {PAGE_DOWN, 0xb},
                                                                 {END, 9},     {HOME, 8},   {LEFT, 5},  {UP, 3},      {RIGHT, 6},     {DOWN, 4},  {INSERT, 0xe}, {DELETE_KEY, 1}};
    enum : uint32_t { FIRST_F = 0x10, NOTHING = ~0u };
    const auto application = [] { return at<uint8_t *>(APPLICATION); };
    if (application())
        if (void *const watches = in<void *>(application(), WATCHES)) tell(0xc00680, watches, window, message, what, more);
    uint32_t code = NOTHING;
    switch (message) {
        case FOCUS_COMES: case FOCUS_GOES:
            if (application()) tell(0xc00970, application(), (uint32_t)(message == FOCUS_COMES));
            break;
        case KEY_DOWN:
            for (const auto &known : KEYS_KNOWN)
                if (known.key == what) code = OWN + known.is;
            if (what >= F1 && what <= F12) code = OWN + (what - F1 + FIRST_F);
            break;
        case LETTER:   // (not those that come as keys too)
            if (what != BACK && what != TAB && what != 0xa && what != ENTER && what != ESCAPE) code = what & 0xffff;
            break;
    }
    if (!at<uint8_t>(KEEPS) || code == NOTHING) return 0;
    uint8_t *const keys = in<uint8_t *>(application(), KEYS);
    uint32_t &many = in(keys, MANY);
    if (many < MOST) in(keys, ALL + many * 4) = code, many++;
    *answer = 0;
    return 1;
}

// ---- 0x5e6a40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall ride_pieces_put(uint8_t *self, const void *from, void **to) {   // a ride made of the designs in a list, on the pieces that are there one after the other
    g_repeats_zzzzh++;
    enum : uint32_t { ASKED_FOR = 0x18, FIRST = 0x1c, LAST = 0x20, RIDE_AT = 0x50, PLACE = 0x40, WHERE = 0x64, HEIGHT = 0x68, TURN = 0x6c, IS_EDITOR = 0x14, COLOURS = 0x6f4, COLOUR = 0x34, ALL_SIDES = 0xf };
    const auto word = [from](uint32_t offset) { return *(void *const *)((const uint8_t *)from + offset); };
    if (to) *to = nullptr;
    const Node *node = (const Node *)word(0);
    void *piece = word(FIRST), *found = nullptr;
    if (!node->next) return 1;
    for (;;) {
        void *const design = node->value;
        void *next = piece_before(piece);
        if (piece == word(LAST)) next = nullptr;
        uint8_t *const made = tell<uint8_t *>(0x5dba20, self, design, piece, 1u);
        if (design == word(ASKED_FOR)) found = made;
        uint8_t *const place = made + PLACE;
        uint32_t turned = ask(place, 0x24), turn = in(made, TURN);
        deleted(piece);
        uint32_t colour = ~0u;
        if (!called<uint8_t *>(0x40e0b0)[IS_EDITOR]) {
            uint8_t *const of_ride = of<uint8_t *>(0x59acc0, other<RIDE>(self, RIDE_AT));
            colour = in(of<void *>(0xbb3e70, of<void *>(0xbb4280, in<void *>(of_ride, COLOURS))), COLOUR);
        }
        tell(0x843d60, place, 0u, in(made, WHERE), in(made, HEIGHT), &turn, &turned, 0u, (uint32_t)ALL_SIDES, colour, 0u, 0u, 1u);
        piece = next;
        if (!piece) break;
        node = node->next;
        if (!node->next) break;
    }
    if (found) {
        tell(0x5e63f0, self, found);
        if (to) *to = found;
    }
    return 1;
}

// ---- 0xca49f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall code_followed(uint8_t *self, uint32_t code) {   // a shader's code word by word: how deep its stack gets
    g_repeats_zzzzh++;
    struct Depth { uint8_t *whole, may_be_first, unknown5[3]; int32_t depth; uint32_t unknownc; uint32_t awaits, how; };
    struct Steps { uint8_t many; int8_t change; uint8_t awaits, how; };   // (as many in a row that are alike: what goes on the stack or off it, the words that follow)
    enum : uint32_t { KNOWN = 0x69, PUTS_AWAY = 4, STARTS = 5, WITH_PARTS = 0x64, DEEPEST = 0x24 };
    static const Steps STEPS[] = {
        {1, -1, 1, 0}, {1, -2, 1, 0}, {1, -3, 1, 0}, {1, 0, 2, 2}, {1, -1, 1, 0}, {1, 0, 1, 0}, {1, 0, 0, 0}, {1, 1, 1, 0}, {1, 2, 2, 0}, {1, 3, 3, 0}, {1, 0, 1, 9},
        {1, 1, 1, 0}, {1, 2, 1, 0}, {1, 3, 1, 0}, {1, 0, 2, 1}, {1, -1, 0, 0}, {1, -2, 0, 0}, {1, -3, 0, 0}, {1, 0, 1, 2}, {1, 0, 1, 1}, {1, 1, 0, 0}, {1, 2, 0, 0},
        {1, 3, 0, 0}, {1, 0, 1, 1}, {2, 0, 1, 0}, {2, -1, 0, 0}, {1, -3, 0, 0}, {2, -1, 0, 0}, {1, -3, 0, 0}, {7, -1, 0, 0}, {1, -3, 0, 0}, {1, -5, 0, 0}, {1, 0, 1, 4},
        {16, -1, 0, 0}, {1, -5, 0, 0}, {2, -3, 0, 0}, {1, -1, 0, 0}, {4, -9, 0, 0}, {6, -1, 0, 0}, {1, -3, 0, 0}, {1, -16, 0, 0}, {6, 3, 0, 0}, {2, 0, 0, 0},
        {2, -2, 0, 0}, {8, 0, 0, 0}, {1, 1, 2, 2}, {1, 0, 4, 2}, {1, 0, 2, 2}, {1, 0, 2, 0}, {1, 4, 0, 0}, {1, -16, 0, 0}, {2, 0, 16, 0}, {1, 0, 15, 0}, {1, 0, 5, 0},
        {1, 0, 7, 0}, {1, 0, 9, 0}, {1, 0, 11, 0}};
    Depth &at_now = *(Depth *)self;
    if (at_now.awaits) return;
    tell(0xca4970, self, code);
    const uint32_t which = code & 0xff;
    if (which < KNOWN) {
        const Steps *step = STEPS;
        for (uint32_t past = step->many; past <= which; past += step->many) step++;
        at_now.depth += step->change;
        at_now.awaits = step->awaits;
        if (step->how) at_now.how = step->how;
        if (which == PUTS_AWAY || which == STARTS) at_now.may_be_first = 0;
        if (which == WITH_PARTS)
            for (uint32_t part = 0x10000; part <= 0x40000; part <<= 1)
                if (code & part) at_now.depth--;
    }
    int32_t &deepest = in<int32_t>(at_now.whole, DEEPEST);
    if (at_now.depth >= deepest) deepest = at_now.depth + 1;
}

// ---- 0x7be430 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sound_put_on(uint8_t *self, const char *name) {   // the list, by what comes before the colon in its name
    g_repeats_zzzzh++;
    enum : uint32_t { SOUNDS = 0x13070cc, HOW = 8, LIBRARY = 0xc, WHAT = 8 };
    Text its(name ? wide_text(name) : no_wide_text());
    {
        Text start;
        const int32_t end = tell<int32_t>(0xbced70, &its.block, (uint32_t)':', 0u);
        text_shared(its.block, *part_of_text(its.block, &start.block, 0, end));
    }
    const Bytes in_bytes(its.block);
    Found sound;
    void *const found = in<void *>(tell<void *>(0x7be680, &sound, &in_bytes.block, in(self, LIBRARY), 1u), WHAT);
    const char *const letters = letters_of(its.block);
    if (!at<void *>(SOUNDS))
        if (void *const room = memory(0x6c)) of(0x7be2f0, room);
    tell(0x7be220, at<void *>(SOUNDS), letters, in(self, HOW), found);
}

// ---- 0x5551c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tools_shown(uint8_t *self) {   // those of a park, with the packs that are there; none while something else has the screen
    g_repeats_zzzzh++;
    enum : uint32_t { WINDOW = 0x12f83f0, LEFT = 0x80, RIGHT = 0x88, SCALE = 0x120, GAP = 0x12f5318, STATE = 0x70, IS_BUSY = 9, FIRST_PACK = 0, SECOND_PACK = 1, ALWAYS = 2, AS_THE_LAST = 3 };
    static const float ROOM_FOR_ALL = 700;
    static const struct { uint32_t at, pack; bool is_hidden; } TOOLS[] = {{0x164, ALWAYS, false}, {0x168, ALWAYS, true}, {0x16c, ALWAYS, true}, {0x170, ALWAYS, true}, {0x174, ALWAYS, true}, {0x178, ALWAYS, true},
        {0x17c, FIRST_PACK, true}, {0x180, ALWAYS, true}, {0x184, ALWAYS, false}, {0x188, FIRST_PACK, true}, {0x18c, SECOND_PACK, true}, {0x190, AS_THE_LAST, true}};
    uint8_t *const window = at<uint8_t *>(WINDOW);
    const bool is_tight = (Exact)in<float>(window, RIGHT) - in<float>(window, LEFT) < ROOM_FOR_ALL;
    if (is_tight && has_pack(FIRST_PACK) && has_pack(SECOND_PACK)) in<float>(self, SCALE) = 2;
    else in(self, SCALE) = at(GAP);
    of(0x679450, self);
    const bool is_busy = in(called<void *>(0x440fd0), STATE) == IS_BUSY;
    bool is_there = false;
    for (const auto &tool : TOOLS) {
        if (is_busy) {
            if (tool.is_hidden) of(0x6b0990, in<void *>(self, tool.at));
            continue;
        }
        if (tool.pack != AS_THE_LAST) is_there = tool.pack == ALWAYS || has_pack(tool.pack);
        if (is_there) child_added(in<void *>(self, tool.at), self);
    }
}

// ---- 0x65f830 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall page_turned(uint8_t *self, uint32_t which) {
    g_repeats_zzzzh++;
    enum : uint32_t { TITLE = 0x154, PAGE = 0x158, SHOWN = 0x15c, HOWS = 0x10eec48, TITLES = 0x10eec70, OTHERS = 0x10eecb0, IS_LAID_OUT = 0xec, IS_SHOWN = 0x100, TEXT = 0x114 };
    enum What : uint32_t { WITH_NOTHING, WITH_ONE_MORE, WITH_A_SIZE };
    static const struct { uint32_t size, made; What what; } PAGES[] = {{0x198, 0x70c330, WITH_NOTHING}, {0x11c, 0x6149d0, WITH_A_SIZE}, {0x108, 0x9ddc20, WITH_NOTHING}, {0x10c, 0xa5e480, WITH_NOTHING}, {0x1d0, 0xa5e8a0, WITH_NOTHING},
        {0x108, 0x78a960, WITH_NOTHING}, {0x100, 0x70a6f0, WITH_NOTHING}, {0x130, 0x9dfba0, WITH_NOTHING}, {0x11c, 0x45d090, WITH_ONE_MORE}, {0xf8, 0xaff060, WITH_NOTHING}};
    if (which == in(self, SHOWN)) return;
    void *const before = in<void *>(self, PAGE);
    in(self, SHOWN) = which;
    deleted(before);
    if (which < sizeof(PAGES) / sizeof(*PAGES)) {
        const auto &page = PAGES[which];
        void *made = memory(page.size);
        if (made) switch (page.what) {
            case WITH_NOTHING: made = tell<void *>(page.made, made, 0u, 0u); break;
            case WITH_ONE_MORE: made = tell<void *>(page.made, made, 0u, 0u, 0u); break;
            case WITH_A_SIZE: made = tell<void *>(page.made, made, 0u, 0u, 0x1e382u, 0u, 0u, 460.0f, 300.0f); break;
        }
        in<void *>(self, PAGE) = made;
    }
    ask(self, IS_SHOWN, (&at(HOWS))[which]);
    tell(0xbd14e0, in<uint8_t *>(self, TITLE) + TEXT, (&at(TITLES))[which]);
    child_added(in<void *>(self, PAGE), self);
    ask(self, IS_LAID_OUT, in<void *>(self, PAGE));
    each_value(at<Node *>(OTHERS), [](uint8_t *other) { of(0x6a1e20, other); });
}

// ---- 0xc67cf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall field_drawn(uint8_t *self, const uint32_t *place) {   // in grey, and white with a frame of its own while what is typed goes there
    g_repeats_zzzzh++;
    enum : uint32_t { WINDOW = 0x18, HOW = 0x1c, APPLICATION = 0x13e6d00, DEVICE = 0x108, TYPED_IN = 0x190, IS_CLEAR = 0x80000, SET_STATE = 0xa4, BLENDS_INTO = 0x13, INSIDE = 0x70 };
    enum : uint32_t { LOOK_HOW = 0x1c, LOOK_BLEND = 0xa0, LOOK_COLOUR = 0xb0, GREY = 0xff808080, CHOSEN = 0xff400000 };
    uint32_t inside[4], room[4];
    for (uint32_t i = 0; i < 4; i++) inside[i] = place[i];
    tell(0xbe7450, inside, ask<void *>(self, INSIDE, room, place));
    struct Look {
        uint32_t room[0x31];
        ~Look() { of(0xc66010, this); }
    } look;
    {
        Text none;
        tell(0xbd05b0, &none.block, 0u);
        tell(0xc66d30, &look, &none.block, (uint32_t)GREY, 1.0f);
    }
    void *const window = in<void *>(in<void *>(self, WINDOW), WINDOW);
    uint8_t *const application = at<uint8_t *>(APPLICATION);
    if (void *const typed_in = in<void *>(application, TYPED_IN))
        if (void *const its = in<void *>(typed_in, WINDOW))
            if (window == its || tell<uint8_t>(0xc60f10, its, window)) in(&look, LOOK_COLOUR) = CHOSEN;
    if (!(in(&look, LOOK_HOW) & IS_CLEAR)) {
        void *const device = in<void *>(application, DEVICE);
        ask(device, SET_STATE, (uint32_t)BLENDS_INTO, in(&look, LOOK_BLEND));
        tell(0xc62610, inside, in(&look, LOOK_COLOUR));
        ask(device, SET_STATE, (uint32_t)BLENDS_INTO, 0u);
    }
    const uint32_t frame = 0xfb75b0;
    if (!(in(self, HOW) & IS_CLEAR)) tell(0xc63840, self, place, &frame);
}

// ---- 0xb8f1a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_ended(uint8_t *self) {   // it leaves its enclosure and house, and whom it is after
    g_repeats_zzzzh++;
    enum : uint32_t { ENCLOSURE = 0x78, ENCLOSURES = 0x13d01e8, SOUND = 0x17c, SOUNDS = 0x13d01a0, LINK = 0x170, THOUGHTS = 0xd8, NONE = ~0u };
    static const uint32_t TABLES[][2] = {{0, 0xf9c358}, {4, 0xf9c354}, {0x40, 0xf9c2c8}, {0x50, 0xf9c2a4}, {0x54, 0xf9c298}};
    static const uint32_t AFTER_ITS_NAME[] = {0x150, 0x134, 0x118, 0xfc, 0xe0}, AFTER_ITS_THOUGHTS[] = {0xbc, 0xa0, 0x80};
    static const struct { uint32_t at, gone; } LEFT[] = {{0xe0, 0xb898d0}, {0xfc, 0xb899f0}, {0x118, 0xb899f0}, {0x134, 0xb899f0}, {0x150, 0xb899f0}, {0xbc, 0x4ad740}, {0xa0, 0x4ad740}};
    tables_set(self, TABLES);
    if (void *const enclosure = in<void *>(self, ENCLOSURE)) tell(0xb91280, at<void *>(ENCLOSURES), enclosure);
    if (in(self, SOUND) != NONE) {
        tell(0xcdede0, &at(SOUNDS), in(self, SOUND));
        in(self, SOUND) = NONE;
    }
    for (const auto &one : LEFT) of(one.gone, self + one.at);
    of(0xb8df10, self);
    Node *const link = (Node *)(self + LINK);
    if (link->next && link->prev && link->next->prev == link && link->prev->next == link) unlink(link);
    reference_gone(self, 0x190);
    let_go(in<Block>(self, 0x16c));
    for (const uint32_t one : AFTER_ITS_NAME) reference_gone(self, one);
    if (uint8_t *const thoughts = in<uint8_t *>(self, THOUGHTS)) {
        array_ended(thoughts, sizeof(Reference), in(thoughts - 4, 0), 0x4aa730);
        freed(thoughts - 4);
    }
    in(self, THOUGHTS) = 0;
    for (const uint32_t one : AFTER_ITS_THOUGHTS) reference_gone(self, one);
    let_go(in<Block>(self, 0x5c));
    let_go(in<Block>(self, 0x58));
    in(self, 0x40) = 0xf31e20;
    of(0x800940, self);
}

// ---- 0x70f870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall path_button_pressed(uint8_t *self, const void *button) {   // one of the tools, or whether paths cut into the ground
    g_repeats_zzzzh++;
    enum : uint32_t { TOOLS = 0xf8, CUTS_IN = 0x128, BUTTONS = 0x258, MANY = 10, CUTS = 9, DO_CUT_IN = 0x1306224 };
    if (!button) return;
    uint32_t which = 0;
    while (which < MANY && in<const void *>(self, BUTTONS + which * 4) != button) which++;
    if (which == MANY) return;
    if (which != CUTS) {
        tell(0x717840, in<void *>(self, TOOLS), which, self);
        return;
    }
    uint8_t &do_cut_in = at<uint8_t>(DO_CUT_IN);
    do_cut_in = !do_cut_in;
    const Picture picture(do_cut_in ? "PathEditor_CutIntoTerrain_on" : "PathEditor_CutIntoTerrain_off");
    tell(0x67b3c0, in<void *>(self, CUTS_IN), in(picture.found, 8), 1u);
}

// ---- 0xc6b400 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall slider_made(uint8_t *self, const Block *title, uint32_t told, const uint32_t *from_to, uint32_t value, uint32_t how) {   // with what is moved, and what it is moved along
    g_repeats_zzzzh++;
    enum : uint32_t { SIZE = 0xf0, SLIDER = 0xc4, TRACK = 0xc8, IS_INSIDE = 0x180, BLACK = 0xff000000, PALE = 0xffc0c0c0, DARK = 0xff202020, THIN = 0x3d23d70a };
    tell(0xc65f20, self, title, how);
    in(self, 0xb0) = BLACK;
    in(self, 0xb4) = from_to[0];
    in(self, 0xb8) = from_to[1];
    in(self, 0xbc) = told;
    in(self, 0) = 0xfb8978;
    in(self, 0xc0) = value;
    self[0xcc] = 0;
    {
        Text none, name;
        void *slider = memory(SIZE);
        if (slider) {
            void *look = memory(0xc0);
            if (look) {
                tell(0xbd05b0, &none.block, 0u);
                look = tell<void *>(0xc66d30, look, &none.block, (uint32_t)PALE, 1.0f);
            }
            name.block = wide_text("Slider");
            const uint32_t nowhere[2] = {};
            slider = tell<void *>(0xc699c0, slider, &name.block, look, nowhere, how | IS_INSIDE, 1.0f, 0u, (uint32_t)DARK, 0u);
        }
        in<void *>(self, SLIDER) = slider;
    }
    Text name;
    uint8_t *const track = (uint8_t *)memory(SIZE);
    if (track) {
        name.block = wide_text("Track");
        tell(0xc65f20, track, &name.block, how | IS_INSIDE);
        in(track, 0xb8) = 0;
        in<uint8_t *>(track, 0xb0) = track + 0xbc;   // (a list with nothing in it)
        in(track, 0xb4) = in(track, 0xbc) = in(track, 0xc4) = 0;
        in<uint8_t *>(track, 0xc0) = track + 0xb0;
        in(track, 0xc8) = THIN;
        in(track, 0) = 0xfb7ee0;
        in(track, 0xd0) = in(track, 0xd4) = in(track, 0xdc) = in(track, 0xe4) = 0;
        in(track, 0xd8) = ONE;
        in(track, 0xe0) = DARK;
    }
    in<uint8_t *>(self, TRACK) = track;
    return self;
}

// ---- 0x875630 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall letters_added(uint8_t *self, int32_t from, int32_t to, float size, uint32_t across, uint32_t down, uint8_t is_first, const uint32_t *place, uint32_t colour, uint8_t is_last, uint32_t left, uint32_t top, uint8_t is_shown) {
    g_repeats_zzzzh++;   // a run of them to draw, if it is no longer than what is drawn at once
    enum : int32_t { MOST = 0xe4, MORE = 100 };
    struct Run {
        int32_t from, to;
        float size;
        uint32_t left, top, across, down;
        uint8_t is_shown, is_first, unknown1e[2];
        uint32_t place[3], colour;
        uint8_t is_last, unknown31[3];
    };
    static_assert(sizeof(Run) == 0x34);
    Run *&runs = in<Run *>(self, 0xc8);
    int32_t &many = in<int32_t>(self, 0xcc), &room = in<int32_t>(self, 0xd0);
    if (to - from > MOST) return 0;
    if (many >= room) {
        const int32_t wanted = many + MORE;
        Run *const before = runs, *const all = (Run *)room_for_many(wanted * sizeof(Run));
        if (all) ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0x402b90)(all, sizeof(Run), wanted, 0x875010);
        runs = all;
        for (int32_t i = 0; i < many; i++) runs[i] = before[i];
        freed(before);
        room = wanted;
    }
    Run &run = runs[many];
    run.from = from;
    run.to = to;
    *(volatile float *)&run.size = size;
    run.left = left;
    run.top = top;
    run.across = across;
    run.down = down;
    run.is_shown = is_shown;
    run.is_first = is_first;
    for (uint32_t i = 0; i < 3; i++) run.place[i] = place[i];
    run.colour = colour;
    run.is_last = is_last;
    many++;
    return 1;
}

// ---- 0xbaf5f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl herds_put_together() {   // of what stands in the same enclosure: all are of the first one's from here on
    g_repeats_zzzzh++;
    enum : uint32_t { ALL = 0x13d064c, IS_ANY = 0x13d0650, IS_NONE = 0x13d065c, FIRST = 0x13d0664, END = 0x13d0668, HERD = 0x1d0, MEMBERS = 0x1d4, MANY = 0x1d8, X = 0x64, Y = 0x68 };
    struct Enclosures { uint32_t unknown[0x19]; int32_t wide, high; const struct Tile { int32_t which; uint32_t unknown[5]; } *tiles; uint32_t unknown70[2]; int32_t many; };
    static_assert(sizeof(Enclosures) == 0x7c);
    const auto enclosures = [] { return called<const Enclosures *>(0x491140); };
    const int32_t many = enclosures()->many;
    int32_t *const herds = many ? (int32_t *)room_for_many(many * 4) : nullptr;
    for (int32_t i = 0; i < many; i++) herds[i] = -1;
    if (at(IS_ANY) != at(IS_NONE))
        for (uint8_t **one = at<uint8_t **>(ALL) + at(FIRST); one < at<uint8_t **>(ALL) + at(END); one++) {
            uint8_t *const its = *one;
            if (!its || in<int32_t>(its, MANY) <= 1) continue;
            uint8_t *const first = other<PLACED>(in<void *>(its, MEMBERS), 0);
            if (!first) continue;
            const int32_t x = in<int32_t>(first, X), y = in<int32_t>(first, Y);
            const Enclosures &there = *enclosures();
            if (x < 0 || y < 0 || x >= there.wide || y >= there.high) continue;
            const int32_t which = there.tiles[y * there.wide + x].which;
            if (which < 0) continue;
            if (herds[which] < 0) herds[which] = in<int32_t>(its, HERD);
            else in<int32_t>(its, HERD) = herds[which];
        }
    if (herds) freed(herds);
}

// ---- 0x978000 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shadows_drawn(uint8_t *self, uint8_t *const *all, int32_t many) {   // one after the other, the light changed when the next has another
    g_repeats_zzzzh++;
    enum : uint32_t { SETTINGS = 0x12f018c, CARD = 0x24, HAS_BIAS = 2, FRAME = 0x14002e8, SET_STATE = 0xa4, SET_PLACE = 0xb8, BIAS = 5, OF_WORLD = 0, OF_VIEW = 2, VIEW = 0x1400240, CAMERA = 0x1400160, IS_OLD = 0x1400304, IS_KNOWN = 0x14002fc };
    enum Kind : uint32_t { STILL = 0, MOVING = 1 };
    struct Light { uint32_t which; int32_t from; uint32_t to; };
    const auto device = [] { return at<void *>(SCREEN); };
    const auto biased = [&](uint32_t how) {
        if (in<uint8_t *>(at<void *>(SETTINGS), CARD)[HAS_BIAS]) ask(device(), SET_STATE, (uint32_t)BIAS, how);
    };
    biased(2);
    in(self, 0xc) = at(FRAME);
    alignas(16) float still[16];
    for (uint32_t i = 0; i < 16; i++) still[i] = i % 5 ? 0 : 1;
    ask(device(), SET_PLACE, (uint32_t)OF_WORLD, still);
    Light &lit = in<Light>(self, 0x10);
    lit = {0, -1, 0};
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const one = all[i];
        const uint8_t *const mesh = in<const uint8_t *>(one, 0x20);
        const Light its = {*(const uint32_t *)(mesh + 0x28), *(const int32_t *)(mesh + 0x18), *(const uint32_t *)(mesh + 0x1c)};
        if (its.which != lit.which || its.from != lit.from || its.to != lit.to) {
            tell(0x977f00, self - 4, &lit, &its);
            lit = its;
        }
        const uint32_t kind = in(one, 0x1c);
        if (kind == STILL) of(0x96a630, in<void *>(one, 0x20));
        else if (kind == MOVING) of(0x96a940, in<void *>(one, 0x20));
    }
    void *const drawn_on = device();
    at<uint16_t>(IS_OLD) |= 1;
    at(IS_KNOWN) = 0;
    of(0xcd75c0, &at(CAMERA));
    ask(drawn_on, SET_PLACE, (uint32_t)OF_VIEW, &at(VIEW));
    biased(3);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4abdf0[] = {0x6a, 0xff, 0x68, 0xd1, 0x13, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::BlocksMade", 0x4abdf0, first_0x4abdf0, (&blocks_made), &g_repeats_zzzzh);
static const uint8_t first_0x7485b0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x96, 0xe9, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZH::FamilyShown", 0x7485b0, first_0x7485b0, (&family_shown), &g_repeats_zzzzh);
static const uint8_t first_0xa91a90[] = {0x6a, 0xff, 0x68, 0xea, 0x5a, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::PoolPieceEnded", 0xa91a90, first_0xa91a90, (&pool_piece_ended), &g_repeats_zzzzh);
static const uint8_t first_0xb9ca60[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x8b, 0xe9, 0x8b, 0x85, 0xac, 0x00, 0x00, 0x00};
REWRITE("RepeatsZZZZH::FencePrice", 0xb9ca60, first_0xb9ca60, (&fence_price), &g_repeats_zzzzh);
static const uint8_t first_0xa4aec0[] = {0x6a, 0xff, 0x68, 0x72, 0xfc, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::AmountWindowMade", 0xa4aec0, first_0xa4aec0, (&amount_window_made), &g_repeats_zzzzh);
static const uint8_t first_0x4f1a70[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x16, 0x73, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZH::HeightsButtonShown", 0x4f1a70, first_0x4f1a70, (&heights_button_shown), &g_repeats_zzzzh);
static const uint8_t first_0x6d1260[] = {0x6a, 0xff, 0x68, 0x64, 0x25, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::AmountSaid", 0x6d1260, first_0x6d1260, (&amount_said), &g_repeats_zzzzh);
static const uint8_t first_0x686c70[] = {0x6a, 0xff, 0x68, 0x3a, 0xa5, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::MissingPacksSaid", 0x686c70, first_0x686c70, (&missing_packs_said), &g_repeats_zzzzh);
static const uint8_t first_0xc3d1d0[] = {0x6a, 0xff, 0x68, 0x33, 0x13, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::KindsFound", 0xc3d1d0, first_0xc3d1d0, (&kinds_found), &g_repeats_zzzzh);
static const uint8_t first_0x74e110[] = {0x6a, 0xff, 0x68, 0x15, 0xf4, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::AvatarWindowEnded", 0x74e110, first_0x74e110, (&avatar_window_ended), &g_repeats_zzzzh);
static const uint8_t first_0x8ee760[] = {0x6a, 0xff, 0x68, 0x8f, 0x89, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::GroundShadeMade", 0x8ee760, first_0x8ee760, (&ground_shade_made), &g_repeats_zzzzh);
static const uint8_t first_0x7adde0[] = {0x6a, 0xff, 0x68, 0x41, 0x69, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::AdviserThinks", 0x7adde0, first_0x7adde0, (&adviser_thinks), &g_repeats_zzzzh);
static const uint8_t first_0x7e4940[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xd2, 0x94, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZH::ClawMade", 0x7e4940, first_0x7e4940, (&claw_made), &g_repeats_zzzzh);
static const uint8_t first_0xb4fa70[] = {0x6a, 0xff, 0x68, 0xb8, 0x58, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::MembersListed", 0xb4fa70, first_0xb4fa70, (&members_listed), &g_repeats_zzzzh);
static const uint8_t first_0x4d28a0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x58, 0x57, 0xc7, 0x86, 0xb4, 0x00, 0x00, 0x00, 0x02};
REWRITE("RepeatsZZZZH::FaceBegun", 0x4d28a0, first_0x4d28a0, (&face_begun), &g_repeats_zzzzh);
static const uint8_t first_0x4c1f70[] = {0x6a, 0xff, 0x68, 0x25, 0x2f, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::GroupSaid", 0x4c1f70, first_0x4c1f70, (&group_said), &g_repeats_zzzzh);
static const uint8_t first_0xc01120[] = {0x8b, 0x0d, 0x84, 0x0d, 0x3d, 0x01, 0x85, 0xc9, 0x53, 0x8b, 0x5c, 0x24, 0x10, 0x56};
REWRITE("RepeatsZZZZH::MessageRead", 0xc01120, first_0xc01120, (&message_read), &g_repeats_zzzzh);
static const uint8_t first_0x5e6a40[] = {0x83, 0xec, 0x1c, 0x8b, 0x44, 0x24, 0x24, 0x85, 0xc0, 0x89, 0x0c, 0x24, 0x74, 0x06};
REWRITE("RepeatsZZZZH::RidePiecesPut", 0x5e6a40, first_0x5e6a40, (&ride_pieces_put), &g_repeats_zzzzh);
static const uint8_t first_0xca49f0[] = {0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x10, 0x33, 0xdb, 0x3b, 0xc3, 0x0f, 0x85, 0x9f};
REWRITE("RepeatsZZZZH::CodeFollowed", 0xca49f0, first_0xca49f0, (&code_followed), &g_repeats_zzzzh);
static const uint8_t first_0x7be430[] = {0x6a, 0xff, 0x68, 0x06, 0x78, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::SoundPutOn", 0x7be430, first_0x7be430, (&sound_put_on), &g_repeats_zzzzh);
static const uint8_t first_0x5551c0[] = {0xa1, 0xf0, 0x83, 0x2f, 0x01, 0xd9, 0x80, 0x88, 0x00, 0x00, 0x00, 0x56, 0xd8, 0xa0};
REWRITE("RepeatsZZZZH::ToolsShown", 0x5551c0, first_0x5551c0, (&tools_shown), &g_repeats_zzzzh);
static const uint8_t first_0x65f830[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x1e, 0x61, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZH::PageTurned", 0x65f830, first_0x65f830, (&page_turned), &g_repeats_zzzzh);
static const uint8_t first_0xc67cf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf6, 0x29, 0xea, 0x00, 0x64};
REWRITE("RepeatsZZZZH::FieldDrawn", 0xc67cf0, first_0xc67cf0, (&field_drawn), &g_repeats_zzzzh);
static const uint8_t first_0xb8f1a0[] = {0x6a, 0xff, 0x68, 0xf8, 0x93, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::AnimalEnded", 0xb8f1a0, first_0xb8f1a0, (&animal_ended), &g_repeats_zzzzh);
static const uint8_t first_0x70f870[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x54, 0x24, 0x04, 0x6a, 0xff, 0x68, 0xe8};
REWRITE("RepeatsZZZZH::PathButtonPressed", 0x70f870, first_0x70f870, (&path_button_pressed), &g_repeats_zzzzh);
static const uint8_t first_0xc6b400[] = {0x6a, 0xff, 0x68, 0xb2, 0x30, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::SliderMade", 0xc6b400, first_0xc6b400, (&slider_made), &g_repeats_zzzzh);
static const uint8_t first_0x875630[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8b, 0x54, 0x24, 0x04, 0x6a, 0xff, 0x68, 0x4b};
REWRITE("RepeatsZZZZH::LettersAdded", 0x875630, first_0x875630, (&letters_added), &g_repeats_zzzzh);
static const uint8_t first_0xbaf5f0[] = {0x6a, 0xff, 0x68, 0xb8, 0xbf, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZH::HerdsPutTogether", 0xbaf5f0, first_0xbaf5f0, (&herds_put_together), &g_repeats_zzzzh);
static const uint8_t first_0x978000[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0xa1, 0x8c, 0x01, 0x2f, 0x01};
REWRITE("RepeatsZZZZH::ShadowsDrawn", 0x978000, first_0x978000, (&shadows_drawn), &g_repeats_zzzzh);
