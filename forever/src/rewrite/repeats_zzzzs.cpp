// More of the same kind: things ended with all they hold, windows and their makers begun, what is shown of a person's thoughts, grids gone through,
// what is loaded next.
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>

namespace {

volatile long g_repeats_zzzzs;

enum : uint32_t { SKY = 0x13429a8, CAMERA = 0x1103b6c, NOTHING_LEFT = 0xf2694c, MAKER_PART = 0x130ac18 };
enum Property : uint32_t { OF_NUMBER = 0xf28d2c, OF_REFERENCE = 0xf31ea0, OF_FLOAT = 0xf27b04, OF_TEXT = 0xf29780 };

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
template <class... A> void *made_in(uint32_t size, uint32_t maker, A... a) {
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
uint8_t *the_sky() {
    uint8_t *const sky = at<uint8_t *>(SKY);
    return sky ? sky : called<uint8_t *>(0xa63450);
}
void *view_of_sky() {   // what looks now, or its own
    enum : uint32_t { VIEW = 0x48, OWN = 0x200 };
    uint8_t *const sky = the_sky();
    void *const view = in<void *>(sky, VIEW);
    return view ? view : sky + OWN;
}
void sky_seen_by(void *view) { in<void *>(the_sky(), 0x48) = view; }

// what a thing holds let go when it ends
void room_ended(void *self, uint32_t where) {
    void *&room = in<void *>(self, where);
    if (!room) return;
    freed(room);
    room = nullptr;
}
void each_ended(uint32_t *all, uint32_t size, uint32_t ender) {   // (how many there are stands before them)
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, all[-1], ender);
    freed(all - 1);
}
void things_ended(void *self, uint32_t where, uint32_t size, uint32_t ender) {
    uint32_t *&all = in<uint32_t *>(self, where);
    if (!all) return;
    each_ended(all, size, ender);
    all = nullptr;
}
void array_ended(void *self, uint32_t where) {   // (of a class that ends all of them itself, if there are any)
    enum : uint32_t { ENDS = 4, ALL_OF_THEM = 3 };
    uint32_t *&all = in<uint32_t *>(self, where);
    if (!all) return;
    if (all[-1]) ask(all, ENDS, (uint32_t)ALL_OF_THEM);
    else freed(all - 1);
    all = nullptr;
}
void ended_with(void *thing, uint32_t ender) {
    if (!thing) return;
    of(ender, thing);
    destroyed(thing);
}
void deleted_for_good(void *self, uint32_t where) {
    deleted(in<void *>(self, where));
    in(self, where) = 0;
}

// what a class's objects have, told to their maker once; its class's own (kept at `global`) when none was given
struct Field { const char *name, *kind; uint32_t size, offset; Property is; };
template <uint32_t N> void fields_told(uint8_t *maker, uint32_t global, const Field (&fields)[N]) {
    enum : uint32_t { IS_TOLD = 4, FIELDS = 0x1c };
    uint8_t *const known = maker ? maker : at<uint8_t *>(global);
    if (!known[IS_TOLD])
        if (uint8_t *const told = part_in(known, MAKER_PART))
            for (const Field &its : fields) {
                void *const made = made_in(0x2c, 0x8088c0, its.name, its.kind, its.size, its.offset);
                if (made) in(made, 0) = its.is;
                tell(0x8087e0, told + FIELDS, made);
            }
    if (!maker) at<uint8_t *>(global)[IS_TOLD] = 1;
}
void reference_shared(uint32_t *to, uint8_t *handle) {   // one more that refers to what another does
    to[0] = 0xf26ae0;
    to[4] = (uint32_t)(uintptr_t)to;
    in(handle, 8)++;
    to[1] = (uint32_t)(uintptr_t)handle;
    Node *const link = (Node *)(to + 2), *const head = in<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
}
struct Shared { uint32_t table; uint8_t *handle; uint32_t links[2], owner; };   // (a reference given in place, the callee's to let go)
struct Colour { uint32_t all; };

// ---- 0xbb0aa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall flat_thing_ended(uint8_t *self) {   // its sound, its parts, what it has moved
    g_repeats_zzzzs++;
    enum : uint32_t { PLAYED = 0x218, SOUNDS = 0x13d064c, PARTS = 0x1d4, PARTS_MANY = 0x1d8, PART_SIZE = 0x1c, SLOT = 0x214, SLOTS = 0x1e8, SLOTS_MANY = 0x1ec, MOVED = 0x1f0, MOVES = 0x22c, MOVES_ALSO = 0x224, WHOSE = 0x1b0 };
    static const uint32_t TABLES[][2] = {{0, 0xf9dde8}, {4, 0xf9dde4}, {0x40, 0xf9dd58}, {0x50, 0xf9dd34}, {0x54, 0xf9dd10}, {0x140, 0xf9dc70}, {0x198, 0xf9dc68}, {0x1a8, 0xf9dc48}};
    tables_set(self, TABLES);
    const auto parts_ended = [self] { things_ended(self, PARTS, PART_SIZE, 0xbafa20); };
    tell(0x4c1740, self, 1u);
    if (in<int32_t>(self, PLAYED) != -1) {
        tell(0xcdede0, &at(SOUNDS), in(self, PLAYED));
        in<int32_t>(self, PLAYED) = -1;
    }
    of(0xbad070, self);
    if (in<int32_t>(self, PARTS_MANY) > 0) {
        for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) of(0x4ad740, in<uint8_t *>(self, PARTS) + i * PART_SIZE);
        parts_ended();
        in(self, PARTS_MANY) = 0;
    }
    const int32_t slot = in<int32_t>(self, SLOT);
    if (slot >= 0) {
        tell(0x734360, called<void *>(0x47dbd0), slot);
        in<int32_t>(self, SLOT) = -1;
    }
    room_ended(self, SLOTS);
    in(self, SLOTS_MANY) = 0;
    of(0x762490, self + MOVED);
    room_ended(self, MOVES);
    room_ended(self, MOVES_ALSO);
    reference_ended(&in(self, MOVED));
    room_ended(self, SLOTS);
    parts_ended();
    reference_ended(&in(self, WHOSE));
    of(0x4c48d0, self);
}

// ---- 0xa297d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Thought { uint8_t unknown0[0x24]; uint8_t *about; uint32_t flags; uint8_t unknown2c[0x2c], colours[4], unknown5c[0x10]; void *who; };
static_assert(offsetof(Thought, colours) == 0x58 && offsetof(Thought, who) == 0x6c);
void __thiscall thought_window_shows(uint8_t *self, Thought *thought, void *whose) {   // a thought, and the one that it is about within it
    g_repeats_zzzzs++;
    enum : uint32_t { WHO = 0x44, WORDS = 0x64, WITHIN = 0x68, WHOSE = 0x84, COLOURS = 0x98, THOUGHT = 0xa0, NUMBER = 0xa8, NUMBER_COLOURS = 0x40000, ITSELF = 0xa297d0, INNER = 0x1342768 };
    const auto refers = [self](uint32_t where, void *object) {
        forget(self + where);
        refer(self + where, of<uint8_t *>(0x805700, object));
    };
    in<Thought *>(self, THOUGHT) = thought;
    refers(WHO, thought->who);
    Block &shown = in<Block>(self, WORDS);
    let_go(shown);
    shown = wide_text("%ME%");
    if (in<Thought *>(self, THOUGHT)->about) {
        kept_anew(self + WITHIN, 0xf2cb68, made_in(0xb0, 0xa29230, 0u, 0u, 0u), 0x46d1b0);
        uint8_t *const about = in<Thought *>(self, THOUGHT)->about;
        tell(ITSELF, other<INNER>(self, WITHIN), about, 0u);
    }
    refers(WHOSE, whose);
    const int32_t &number = in<int32_t>(self, NUMBER);
    for (uint32_t i = 0; i < 4; i++) {
        const Thought &its = *in<Thought *>(self, THOUGHT);
        self[COLOURS + i] = number != -1 && its.flags & NUMBER_COLOURS ? (uint8_t)number : its.colours[i];
    }
    if (number == -1) return;
    char digits[16];
    print(digits, "%d", number);
    const Text more(wide_text(digits));
    added(shown, more.block);
}

// ---- 0x61cbe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall message_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b, uint32_t c, Shared object, uint32_t panel, Block words) {   // a message about something
    g_repeats_zzzzs++;
    enum : uint32_t { OWN_MAKER = 0x12f57c8, OBJECT = 0x70, PANEL = 0x84, WORDS = 0x88, OBJECTS_MANY = 0x8c, OTHER_OBJECT = 0x90 };
    tell(0x61c7f0, self, maker ? maker : at<uint8_t *>(OWN_MAKER), a, b, c);
    in(self, 0) = 0xf43bd0;
    in(self, 4) = 0xf43bcc;
    reference_shared(&in(self, OBJECT), object.handle);
    in(self, PANEL) = panel;
    in<Block>(self, WORDS) = words;
    words->holders++;
    in(self, OBJECTS_MANY) = 1;
    in_place::reference_null(&in(self, OTHER_OBJECT));
    static const Field FIELDS[] = {
        {"Object", "reference", 8, OBJECT, OF_REFERENCE}, {"Panel", "int32", 4, PANEL, OF_NUMBER}, {"ObjectString", "string", 0, WORDS, OF_TEXT},
        {"Object2", "reference", 8, OTHER_OBJECT, OF_REFERENCE}, {"NumObjects", "int32", 4, OBJECTS_MANY, OF_NUMBER},
    };
    fields_told(maker, OWN_MAKER, FIELDS);
    of(0x40f730, &object);
    let_go(words);
    return self;
}

// ---- 0x7e1990 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall person_message_made(uint8_t *self, uint8_t *maker, uint32_t a, uint32_t b, uint32_t thought, uint32_t variant, Shared object, uint32_t when, uint32_t panel) {   // what a person thinks
    g_repeats_zzzzs++;
    enum : uint32_t { OWN_MAKER = 0x1309dd8, PERSON = 0xa8, THOUGHT = 0xbc, VARIANT = 0xc0, WHEN = 0xc4 };
    struct Given {
        uint8_t *maker;
        uint32_t a, b;
        const char *none;
        uint32_t object[5], panel;
        Block words;
    };
    static_assert(sizeof(Given) == 0x2c);
    struct From { uint8_t *maker, *handle; uint32_t a, b, panel; } from = {maker ? maker : at<uint8_t *>(OWN_MAKER), object.handle, a, b, panel};
    call_in_place(0x61cbe0, self, sizeof(Given), [](uint8_t *area, void *context) {
        const From &its = *(const From *)context;
        Given &given = *(Given *)area;
        given.words = no_wide_text();
        given.panel = its.panel;
        reference_shared(given.object, its.handle);
        given.none = words(0xf264ad);
        given.maker = its.maker, given.a = its.a, given.b = its.b;
    }, &from);
    in(self, 0) = 0xf72868;
    in(self, 4) = 0xf72864;
    in_place::reference_null(&in(self, PERSON));
    in(self, THOUGHT) = thought;
    in(self, VARIANT) = variant;
    in(self, WHEN) = when;
    static const Field FIELDS[] = {
        {"Person", "reference", 8, PERSON, OF_REFERENCE}, {"Thought", "int32", 4, THOUGHT, OF_NUMBER}, {"Variant", "int32", 4, VARIANT, OF_NUMBER}, {"PersonMessageTime", "float32", 4, WHEN, OF_FLOAT},
    };
    fields_told(maker, OWN_MAKER, FIELDS);
    of(0x40f730, &object);
    return self;
}

// ---- 0x5db260 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall track_piece_tried(uint8_t *self, uint32_t, uint8_t *way) {   // a piece's way, if it goes from the piece before to the one after
    g_repeats_zzzzs++;
    enum : uint32_t { SHAPE = 8, FINDS = 0xc, PIECE_AT = 0x10, IS_CHAIN = 0x14, START = 0x50, END = 0x90, BEFORE = 0x158, AFTER = 0x174, OF_WAY = 0x40, FITS = 1 };
    struct alignas(16) Place { float all[16]; };
    struct Meeting { uint32_t unknown0[7], how, unknown20[2]; };
    uint8_t *const base = self + 4;
    if (!tell<uint8_t>(0x5cfb10, base + in<uint32_t *>(self, 4)[1], way)) {
        ended_with(way, 0xbd1880);
        return 0;
    }
    uint8_t *const found = (uint8_t *)made_in(0x2c, 0x5d0c50);
    tell(0x5d0d60, found, way, 1u);
    in(found, 0x1c) = in(self, PIECE_AT);
    in(found, 0x20) = in(self, PIECE_AT);
    const auto fits = [&](uint32_t neighbour, uint32_t is_start) {   // (where the neighbour ends, or as they meet)
        uint8_t *const its = other<PIECE>(in<void *>(self, PIECE_AT), neighbour);
        if (!its) return true;
        Place place;
        of(0xbc51e0, &place);
        tell(0x847530, its + OF_WAY, is_start, &place);
        const uint32_t shape = of(0x5d6ee0, in<void *>(self, SHAPE));
        void *const at_start = way + START, *const at_end = way + END;
        if (is_start ? tell<uint8_t>(0xbc78a0, at_start, &place, shape) : tell<uint8_t>(0xbc78a0, &place, at_end, shape)) return true;
        Meeting meeting;
        tell(0x5db4e0, &meeting, in(self, SHAPE), found, is_start, 1u);
        return meeting.how == FITS;
    };
    if (!fits(BEFORE, 1) || !fits(AFTER, 0)) {
        of(0x5d0c80, found);
        destroyed(found);
        return 0;
    }
    in<uint8_t *>(found, 0x18)[0x20] = self[IS_CHAIN];
    void *const finds = in<void *>(self, FINDS);
    return ask(finds, 0, of(0x5d48d0, in<void *>(self, SHAPE)), found);
}

// ---- 0xc6eb40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall opening_row_made(uint8_t *self, void *name, void *column, void *tree, uint8_t is_open) {   // a row that opens, with its mark and a column
    g_repeats_zzzzs++;
    enum : uint32_t { ROWS = 0xb0, INDENT = 0xc8, SIZE = 0xd0, UNKNOWN = 0xe0, IS_OPEN = 0xe4, TREE = 0xe8, WITHIN = 0xec, IS_CHANGED = 0x70, WIDE = 0x1010, HOLDERS = 4 };
    struct Counted { uint32_t table; int32_t holders; void *its; };
    struct List { Node *first; uint32_t none, unknown8; Node *last_next; void *last; uint32_t unknown14; };
    static const char MARK[] = "V";
    tell(0xc65f20, self, name, 0x84u);
    List &rows = in<List>(self, ROWS);
    rows.unknown8 = rows.unknown14 = rows.none = 0;
    rows.first = (Node *)&rows.last_next;
    rows.last = &rows;
    rows.last_next = nullptr;
    in<float>(self, INDENT) = 0.04f;
    in<float>(self, SIZE) = 1;
    self[IS_OPEN] = is_open;
    in(self, 0) = 0xfb9430;
    in(self, UNKNOWN) = 0;
    in<void *>(self, TREE) = tree;
    in(tree, HOLDERS)++;
    void *shown = nullptr;
    if (void *const room = memory(0x100)) {
        Counted *const heard = (Counted *)memory(sizeof(Counted));
        if (heard) *heard = {0xfb75d4, 0, self};
        heard->holders++;
        {
            Text name_of_mark;
            void *mark = nullptr;
            if (void *const its_room = memory(0xf0)) {
                name_of_mark.block = wide_text(MARK);
                mark = tell<void *>(0xc661d0, its_room, &name_of_mark, Colour{0xff000000}, 0u);
            }
            const Text none(wide_text(MARK));
            const uint32_t nowhere[2] = {0, 0};
            shown = tell<void *>(0xc69cf0, room, &none, mark, &heard, (uint32_t)WIDE, nowhere, 1.0f, 0u, Colour{0xff202020}, 0u, 1u);
        }
        if (!--heard->holders) deleted(heard);
    }
    tell(0xc69f00, self, column);
    tell(0xc69f00, self, shown);
    uint8_t *const within = (uint8_t *)made_in(0x110, 0xc6be00, self, 0u);
    in<uint8_t *>(self, WITHIN) = within;
    within[IS_CHANGED] = 1;
    return self;
}

// ---- 0x4900f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall camera_mode_made(uint8_t *self, uint8_t *maker) {   // one that flies, with what it hears and sees
    g_repeats_zzzzs++;
    enum : uint32_t { NUMBERS = 0x10ec9e8, OWN_MAKER = 0x12f4684, KIND = 0x1400128, KEYS = 0x20, SINCE = 0x64, NEAREST = 0x7c, NEAREST_ALSO = 0x8c, SPEED = 0x94, VIEW = 0x9c, KEY_DOWN = 0x2000001, KEY_UP = 0x2000039, NOW = 0x12f4658 };
    in(self, 0) = 0xf2694c;
    tell(0xcd2b30, self + 4, at(NUMBERS));
    in(self, 0) = 0xf2e5bc;
    in(self, 4) = 0xf2e5b4;
    in(self, 0x10) = 0;
    in(self, 0x14) = ~0u;
    in<void *>(self, 0x18) = made_in(0x18, 0x48e000, 0u);
    in<void *>(self, 0x1c) = made_in(0xd8, 0x48fd90, 0u, 0u);
    of(0xbd2740, self + KEYS);
    in(self, SINCE) = 0;
    in<float>(self, NEAREST) = in<float>(self, NEAREST_ALSO) = 3.402823466e+38f;
    in<float>(self, SPEED) = 3.5f;
    self[0x98] = 0;
    in<void *>(self, VIEW) = made_in(0x1b0, 0xcd7bb0);
    uint8_t *const hears = (uint8_t *)memory(0x120);
    if (hears) {
        tell(0x5f7c50, hears, 0u, 0u, 0u, 0u, 0u);
        in(hears, 0) = 0xf2e350;
        in(hears, 4) = 0xf2e338;
        in<void *>(hears, 0x11c) = self;
    }
    in<void *>(self, 0xa0) = hears;
    self[0xa4] = 0;
    ::made_known(maker, OWN_MAKER, KIND, 4);
    static const uint32_t HEARD[] = {KEY_DOWN, KEY_UP};
    for (const uint32_t which : HEARD) {
        uint32_t key[4];
        tell(0xbd34e0, self + KEYS, tell(0xbd1940, key, which, 0u, 0u, 0u));
    }
    void *const seen = view_of_sky();
    tell(0xcd6850, in<void *>(self, VIEW), seen);
    sky_seen_by(in<void *>(self, VIEW));
    in(self, SINCE) = at(NOW);
    return self;
}

// ---- 0x869bf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Level { uint32_t kind; const char *name; void *model; void *shape, *bones; };   // of a thing's detail
struct Levels { uint8_t unknown0[4]; uint32_t name; uint8_t unknown8[0xc]; int32_t many; Level **all; };
static_assert(offsetof(Level, shape) == 0xc && offsetof(Levels, all) == 0x18);
struct Drawn { uint8_t unknown0[0xc]; const Levels *levels; uint8_t unknown10[4]; uint32_t flags; int32_t shown[6]; uint8_t place[0x18]; uint32_t colours, unknown4c, last, unknown54[0x16], look; };
static_assert(offsetof(Drawn, place) == 0x30 && offsetof(Drawn, colours) == 0x48 && offsetof(Drawn, last) == 0x50 && offsetof(Drawn, look) == 0xac);
void __fastcall levels_drawn(Drawn *self) {   // each level that isn't yet, those without a shape complained of
    g_repeats_zzzzs++;
    enum : uint32_t { MODELS = 0x10ffa14, IS_FLAT = 8, STILL = 0, SHAPED = 2, BONED = 3, WITH_BONES = 3 };
    const auto missing = [](const char *form, const char *name) {
        char text[0x400];
        print(text, form, name);
        const Text title(wide_text("Broken SVD"));
        const Text said(wide_text((const char *)text));
        ((void(__fastcall *)(const Text *, const Text *))0x468450)(&said, &title);
    };
    for (int32_t i = 0; i < self->levels->many; i++) {
        uint32_t how[0x12];
        tell(0x860790, self, how);
        const Level *const level = self->levels->all[i];
        int32_t &shown = self->shown[i];
        if (shown != -1) continue;
        if (level->kind == SHAPED) {
            if (!level->shape) missing("Missing shp for svd LOD '%s'", level->name);
            shown = tell(0x40d540, at<void *>(MODELS), how, self->levels->all[i], self->place, 0u);
            __builtin_debugtrap();   // (the game stops here: none of its models has such a level)
        } else if (level->kind == BONED) {
            if (!level->bones) missing("Missing BoneShape for svd LOD '%s'", level->name);
            shown = tell(0x40d840, at<void *>(MODELS), how, self->look, self->levels->all[i], self->place, self->colours, self, self->flags >> 3 & 0xffffff01);
            tell(0x865960, self, shown, (uint32_t)WITH_BONES);
        } else if (level->kind == STILL && !(self->flags & IS_FLAT)) {
            const uint32_t name = self->levels->name, last = self->last;
            const uint32_t is_far = of(0x860760, self);
            shown = tell(0xce8b00, called<void *>(0xce7cc0), self->levels->all[i]->model, how, self->look, self->place, self->colours, is_far, name, self, last);
        }
    }
}

// ---- 0x5e4760 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall carriages_begun(uint8_t *self, uint32_t) {   // all let go, and none of each kind known yet
    g_repeats_zzzzs++;
    enum : uint32_t { WAITING = 0xe4, WAITING_MANY = 0xe8, CARS = 0xdc, CARS_MANY = 0x158, CAR_SIZE = 0x1c, KINDS = 0x114 };
    struct Known { int32_t *first, unknown4, *second, unknownc, many; };
    Known *const known = (Known *)memory(sizeof(Known));
    if (known) known->first = nullptr, known->unknown4 = 0, known->second = nullptr, known->unknownc = 0;
    const auto none_wait = [self] {
        if (!in(self, WAITING_MANY)) return;
        room_ended(self, WAITING);
        in(self, WAITING_MANY) = 0;
    };
    none_wait();
    tell(0x5e1500, self + CARS, in(self, CARS_MANY));
    for (int32_t i = 0; i < in<int32_t>(self, CARS_MANY); i++) {
        struct { uint32_t words[5]; void *object; uint8_t is_known; } nothing;
        in_place::reference_to(nothing.words, nullptr);
        nothing.words[0] = 0xf36f64, nothing.object = nullptr, nothing.is_known = 1;
        tell(0x510800, in<uint8_t *>(self, CARS) + i * CAR_SIZE, &nothing);
        reference_ended(nothing.words);
    }
    const int32_t kinds = in<int32_t>(self, KINDS);
    if (kinds < 1) {
        none_wait();
        return nullptr;
    }
    tell(0x417c20, &known->first, kinds);
    tell(0x417c20, &known->second, kinds);
    for (int32_t i = 0; i < kinds; i++) known->first[i] = known->second[i] = -1;
    known->many = 0;
    return known;
}

// ---- 0x840bc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall attraction_window_ended(uint8_t *self) {   // the attraction that was only tried goes, and the choices made are remembered
    g_repeats_zzzzs++;
    enum : uint32_t { TRIED = 0xfc, SHOWN = 0xe4, KIND = 0x118, COLOUR = 0x11c, STYLE = 0x120, WITHIN = 0x124, COLOURS = 0x10f07c0, STYLES = 0x10f087c, HOLDS = 0x54, HOLDS_MANY = 0x58, ALSO = 0x60 };
    static const uint32_t TABLES[][2] = {{0, 0xf77678}, {8, 0xf77670}, {0x30, 0xf77668}, {0x3c, 0xf7765c}, {0x44, 0xf77658}};
    tables_set(self, TABLES);
    deleted(part_of(self + TRIED, ATTRACTION));
    if (has_object(self + SHOWN)) of(0x880f60, part_of(self + SHOWN, DISPLAY));
    if (in<int32_t>(self, KIND) != -1) {
        at<uint32_t[]>(COLOURS)[in<int32_t>(self, KIND)] = in(self, COLOUR);
        at<uint32_t[]>(STYLES)[in<int32_t>(self, KIND)] = in(self, STYLE);
    }
    deleted(in<void *>(self, WITHIN));
    while (in<int32_t>(self, HOLDS_MANY) > 0) deleted(*in<void **>(self, HOLDS));   // (each takes itself out)
    freed(in<void *>(self, HOLDS));
    freed(in<void *>(self, ALSO));
    of(0x8406b0, self);
    reference_gone(self, 0xf8);
    reference_gone(self, 0xe0);
    room_ended(self, 0xc4);
    of(0x440ed0, self + 0x44);
    of(0x8fb110, self + 0x3c);
    of(0xcd2b50, self + 0x30);
    of(0x4882d0, self + 8);
    in(self, 0) = NOTHING_LEFT;
}

// ---- 0x942700 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall land_shown_ended(uint8_t *self) {   // the land's drawing, with all it is made of
    g_repeats_zzzzs++;
    enum : uint32_t { ENDS = 0x4c, QUEUE = 0x64, LAST = 0x68, FIRST = 0x74, NEXT = 0x7c, PLACES = 0x5c, BUFFER = 0xa0, LAYERS = 0x160, LAYERS_MANY = 0x164, THE_LAND = 0x133a270 };
    struct Layer { uint32_t unknown0[2]; void *its; };
    static const uint32_t TABLES[][2] = {{0, 0xf7e258}, {4, 0xf7e254}, {0x40, 0xf7e248}, {0x4c, 0xf7e240}, {0x54, 0xf7e23c}};
    tables_set(self, TABLES);
    const auto part_ended = [self](uint32_t where, uint32_t ender) { ended_with(in<void *>(self, where), ender); };
    part_ended(0x158, 0x90b3b0);
    part_ended(0x154, 0x905c80);
    part_ended(0x150, 0x8fcfe0);
    static const uint32_t OF_CARD[] = {0xe0, 0xe4};
    for (const uint32_t where : OF_CARD)
        if (void *const it = in<void *>(self, where)) ask(it, ENDS);
    part_ended(0xa8, 0x958a90);
    part_ended(0xac, 0x911bf0);
    while (in(self, LAST) != in(self, FIRST)) ended_with(in<void **>(self, QUEUE)[in(self, NEXT)], 0x90dc10);   // (each takes itself out)
    part_ended(0xb0, 0x95a410);
    if (uint32_t *const places = in<uint32_t *>(self, PLACES)) each_ended(places, 0x18, 0x93cd20);
    freed(in<void *>(self, BUFFER));
    for (int32_t i = 0; i < in<int32_t>(self, LAYERS_MANY); i++) ended_with(in<Layer *>(self, LAYERS)[i].its, 0x9127f0);
    at(THE_LAND) = 0;
    room_ended(self, 0x16c);
    room_ended(self, LAYERS);
    of(0xbd1880, self + 0x134);
    of(0xbd1880, self + 0x118);
    array_ended(self, 0x110);
    room_ended(self, 0xfc);
    array_ended(self, 0xf4);
    room_ended(self, 0xd0);
    array_ended(self, 0xc8);
    of(0xbd1880, self + 0x84);
    of(0x478360, self + QUEUE);
    of(0xcd2b50, self + 0x4c);
    of(0x8fb110, self + 0x40);
    of(0x800940, self);
}

// ---- 0xc181c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall file_in_folder(const Block *path, uint32_t folder) {   // what is within a packed file, by a path that ends in .zap
    g_repeats_zzzzs++;
    enum : uint32_t { FOLDERS = 0x13e33ac, IS_READ = 0x10, READS = 8, GIVES = 4, FLAGS = 0x10, IS_LOOSE = 2, ENDING = 4 };
    struct How { uint32_t words[0xe]; void *its; };
    static_assert(offsetof(How, its) == 0x38);
    const uint32_t length = (*path)->length;
    const auto part = [path](Text &to, uint32_t from, uint32_t to_end) { return tell<const Text *>(0xbd0e90, (void *)path, &to, from, to_end); };
    Text whole;
    {
        const Text slash(made_by(0xbcfb10, "\\"));
        Text before;
        tell(0x7fbff0, (void *)part(before, 0, length - ENDING), &whole, &slash);
    }
    Text ending;
    part(ending, length - ENDING, length);
    How how;
    tell(0xc51580, &how, path, folder, 1u);
    uint8_t *const found = tell<uint8_t *>(0xc17070, at<void *>(FOLDERS), path, &how);
    of(0xc55050, found);
    const auto none = [found] {
        tell(0xc501d0, found, 0u);
        return nullptr;
    };
    const bool is_packed = !(in(found, FLAGS) & IS_LOOSE);
    void *const its = is_packed ? how.its : nullptr;
    of(0xc51600, &how);
    if (!is_packed) return none();
    Block &end = ending.block;
    if (end->room <= end->length || end->bytes[end->length]) tell(0xbd02b0, &end, end->length);
    end->bytes[end->length] = 0;
    if (((int32_t(__cdecl *)(const char *, const char *))0xde22df)(end->bytes, ".zap")) return none();
    uint8_t *const file = ((uint8_t * (__fastcall *)(void *, const Text *, void *))0xca2c50)(its, &whole, found);
    if (!file) return none();
    while (!file[IS_READ]) ask(file, READS);
    return ask<void *>(file, GIVES);
}

// ---- 0xac2570 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pool_made_smaller(uint8_t *self) {   // no larger than what is still in it
    g_repeats_zzzzs++;
    struct Tiles { uint32_t unknown0[0x13]; int32_t from_x, from_z, to_x, to_z; uint8_t *all; };
    static_assert(offsetof(Tiles, from_x) == 0x4c && offsetof(Tiles, all) == 0x5c);
    enum : uint32_t { TILE_SIZE = 0x58, ALSO = 0x1c, HANDLE = 0x3c };
    const Tiles &tiles = *(const Tiles *)self;
    const auto tile_at = [&tiles](int32_t x, int32_t z) -> uint8_t * {
        if (x < tiles.from_x || x > tiles.to_x || z < tiles.from_z || z > tiles.to_z) return nullptr;
        return tiles.all + ((tiles.to_x - tiles.from_x + 1) * (z - tiles.from_z) + x - tiles.from_x) * TILE_SIZE;
    };
    struct { int32_t from_x, to_x, from_z, to_z; } left = {tiles.to_x + 1, tiles.from_x - 1, tiles.to_z + 1, tiles.from_z - 1};
    for (int32_t x = tiles.from_x; x <= tiles.to_x; x++)
        for (int32_t z = tiles.from_z; z <= tiles.to_z; z++) {
            uint8_t *const tile = tile_at(x, z);
            if (other<POOL_TILE>(tile, ALSO)) of(0xabeac0, tile + ALSO);
            if (!other<POOL_TILE>(tile, 0) && !has_object(tile + HANDLE)) continue;
            if (left.from_x > x) left.from_x = x;
            if (left.to_x < x) left.to_x = x;
            if (left.from_z > z) left.from_z = z;
            if (left.to_z < z) left.to_z = z;
        }
    if (left.from_x > left.to_x || left.from_z > left.to_z) left = {0, -1, 0, -1};
    tell(0xac1a00, self, left.from_x, left.from_z, left.to_x, left.to_z);
}

// ---- 0x9ae1a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall details_shown(uint8_t *self, void *thing) {   // of what was chosen, by what it is
    g_repeats_zzzzs++;
    enum : uint32_t { SHOWN = 0xe8, IS_CHANGED = 0xdc, CHOSEN = 0xfc, STAFF = 0x1341524 };
    static const struct Kind { uint32_t part, size, maker, shows; } KINDS[] = {{STAFF, 0x12c, 0x9c1af0, 0x9c1e10}, {0x13ce508, 0x114, 0xad7460, 0xad7780}, {0x13ce628, 0x114, 0xaf04a0, 0xaf07c0}};
    if (thing)
        for (const Kind &kind : KINDS) {
            uint8_t *const its = part_in(thing, kind.part);
            if (!its) continue;
            void *const window = made_in(kind.size, kind.maker, 0u, 0u);
            tell(kind.shows, window, its);
            if (kind.part == STAFF) {
                Text name, more;
                tell(0x9c6330, its, &more);
                tell(0x9c62d0, its, &name);
                tell(0x9c1230, window, name.handed_over(), more.handed_over());
            }
            deleted(in<void *>(self, SHOWN));
            in<void *>(self, SHOWN) = window;
            self[IS_CHANGED] = 1;
        }
    of(0x9ac3b0, self);
    forget(self + CHOSEN);
    refer(self + CHOSEN, of<uint8_t *>(0x805700, thing));
}

// ---- 0x526a70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall coaster_moves(uint8_t *self, uint32_t time) {   // all of it that moves, each by the time that has gone by
    g_repeats_zzzzs++;
    enum : uint32_t { STATE = 0x384, IS_ENDING = 0x10, MOVES = 0x24, TRAINS = 0x310, TRAINS_MANY = 0x314, TRAIN_SIZE = 0x1c, TRAIN_PART = 0x12f515c, TRAIN_MOVES = 0x34, SOUNDS = 0x404, SOUND = 0x3e0 };
    enum : uint32_t { START = 0x198, IS_START = 0x250, IS_VIEW = 0x280, VIEW = 0x260, PLACE = 0x1c0 + 0x20, SHORTEST = 0xf264e0, SPEED = 0x880 };
    if (in(self, STATE) == IS_ENDING) {
        tell(0x523790, self, 0u);
        tell(0x523910, self, 0u);
    }
    static const uint32_t FIRST[] = {0x51a6b0, 0x511010, 0x51b430, 0x50d310, 0x513910}, THEN[] = {0x5114b0, 0x515bc0};
    for (const uint32_t moves : FIRST) tell(moves, self, time);
    ask(self, MOVES, of(0x51b350, self));
    for (const uint32_t moves : THEN) tell(moves, self, time);
    for (int32_t i = 0; i < in<int32_t>(self, TRAINS_MANY); i++) ask(other<TRAIN_PART>(in<uint8_t *>(self, TRAINS) + i * TRAIN_SIZE, 0), TRAIN_MOVES, time);
    if (in(self, SOUNDS)) {
        tell(0x510f90, self, time);
        if (!(*(const float *)&time <= at<const float>(SHORTEST)) && self[IS_VIEW] && self[IS_START]) tell(0x50c3d0, self + SOUND, time, self + PLACE, self + VIEW);
        tell(0x50c290, self + SOUND, time);
        of(0xb83510, in<void *>(self, SOUNDS));
    }
    if (self[IS_START]) in(self, SPEED) = in(self, START);
    else in<float>(self, SPEED) = -1;
}

// ---- 0x7ea4e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pattern_filled(uint8_t *self) {   // squares there and not there by turns, so many of each, on the way that goes through all of them
    g_repeats_zzzzs++;
    struct Pattern { uint32_t table; uint8_t high, wide_of, across, down; uint8_t *all; uint32_t unknownc; };
    enum : uint32_t { PATTERN = 0x4e0, WIDE = 0x4e4, ACROSS = 0x4e5, OTHERS = 0x4e6, FIRST = 0x4e8, RUNS = 0x4ec, RUNS_MANY = 0x4f0 };
    if (in<int32_t>(self, RUNS_MANY) <= 0) return;
    Pattern *&pattern = in<Pattern *>(self, PATTERN);
    if (pattern) {
        pattern->table = 0xf71508;
        room_ended(pattern, offsetof(Pattern, all));
        destroyed(pattern);
        pattern = nullptr;
    }
    pattern = (Pattern *)made_in(sizeof(Pattern), 0x7ae300, 0u, 0u);
    pattern->across = self[ACROSS];
    pattern->down = self[WIDE];
    pattern->high = self[OTHERS];
    pattern->wide_of = self[OTHERS + 1];
    tell(0x671ab0, &pattern->all, (uint32_t)self[ACROSS] * self[WIDE]);
    uint8_t across = pattern->across, down = pattern->down, x = 0, y = 0, x_before = 0xff, y_before = 0xff, is_there = self[FIRST];
    uint32_t heading = 0;
    int32_t many = 0;
    const int32_t *run = nullptr;
    uint32_t run_at = 0;
    for (bool is_done = false; !is_done;) {
        if (x != x_before || y != y_before) {
            const int32_t at_x = x, at_y = y, rows = down;
            pattern->all[at_x * rows + at_y] = is_there;
            run = in<const int32_t *>(self, RUNS) + run_at;
            if (++many >= *run) {
                run_at++;
                many = 0;
                is_there = !is_there;
            }
            x_before = x, y_before = y;
            is_done = at_x >= across - 1 && at_y >= rows - 1;
        }
        tell(0x7e9dd0, self, &heading, &y, &x, &down, &across);
    }
}

// ---- 0xb048a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall helicopter_seen(uint8_t *self, void *who, uint8_t is_begun) {   // the view goes with it, and it is heard
    g_repeats_zzzzs++;
    enum : uint32_t { IS_ENDED = 0x2e0, WHO = 0x20c, SEEN_BEFORE = 0x200, MOVEMENT = 0xc, STARTS = 0x14, HOW_FAST = 0x3c, VIEW = 0x50, SHAKES = 0x40, SOUND = 0x340, SOUNDS = 0x1302858 };
    struct Sound { uint32_t unknown0[3]; uint8_t *its; uint8_t is_wanted, is_placed, waits, unknown13[5]; uint32_t is_begun, unknown1c[5]; float since; uint32_t unknown34[4]; Block name; };
    static_assert(offsetof(Sound, is_begun) == 0x18 && offsetof(Sound, since) == 0x30 && offsetof(Sound, name) == 0x44);
    self[IS_ENDED] = 0;
    kept_anew(self + WHO, 0xf29584, who, 0x44e540);
    if (!is_begun) in<void *>(self, SEEN_BEFORE) = view_of_sky();
    in<float>(self, HOW_FAST) = 0.3f;
    ask(self + MOVEMENT, STARTS);
    sky_seen_by(self + VIEW);
    uint32_t still[6];
    of(0xcdb780, still);
    tell(0xcdb7b0, still, 0u, 0u);
    ask(the_sky() + SHAKES, 0, still);
    Sound *&sound = in<Sound *>(self, SOUND);
    if (sound) return;
    sound = (Sound *)made_in(0x64, 0x47cee0, 0u, 1u, at(SOUNDS), 0u);
    {
        const Text name(wide_text("DartHelicopter"));
        text_shared(sound->name, name.block);
    }
    Sound &its = *sound;
    its.is_wanted = 1;
    if (!its.is_begun) its.waits = 1;
    else if (!its.is_placed) {
        tell(0xce4770, its.its, its.its + 0x50);
        its.is_placed = 1;
        its.since = 0;
    }
}

// ---- 0x7235b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall walls_shown_ended(uint8_t *self) {   // each square's, then what they were made from
    g_repeats_zzzzs++;
    enum : uint32_t { LIBRARY = 0x13062a8, GRID = 0x54, SETS = 0x68, SETS_MANY = 0x70, THE_WALLS = 0x130625c, WALL_MAKER = 0x130633c, MOST = 0x100 };
    struct Grid { uint8_t across, down, unknown2[2]; void **all; };
    struct Set { uint32_t unknown0[5]; uint32_t *pieces; uint32_t unknown18[2]; };
    struct Counted { void *table; uint16_t holders; };
    static_assert(sizeof(Set) == 0x20 && offsetof(Set, pieces) == 0x14);
    static const uint32_t TABLES[][2] = {{0, 0xf6a498}, {4, 0xf6a494}, {0x40, 0xf6a488}, {0x4c, 0xf6a480}};
    tables_set(self, TABLES);
    {
        const FilesHeld held;
        for (uint32_t place = 2; place--;) {
            Source nothing;
            void *const from = of<void *>(0xbd9ad0, &nothing);
            looks_in(&at(LIBRARY), place, from);
        }
    }
    Grid &grid = in<Grid>(self, GRID);
    for (uint8_t z = 0; z < grid.down; z++)
        for (uint8_t x = 0; x < grid.across; x++) {
            void *const square = grid.all[grid.across * z + x];
            if (!square) continue;
            void *const *from;
            const int32_t many = tell<int32_t>(0x72f060, square, &from);
            void *all[MOST];
            for (int32_t i = 0; i < many; i++) all[i] = from[i];
            for (int32_t i = 0; i < many; i++) deleted(all[i]);
            tell(0x72f2b0, &grid, (uint32_t)x, (uint32_t)z);
        }
    static const uint32_t LOOKS[] = {0x74, 0x7c, 0x88, 0x8c};
    for (const uint32_t where : LOOKS) {
        Counted *&look = in<Counted *>(self, where);
        if (!look) continue;
        if (!--look->holders) ask(look, 4);
        look = nullptr;
    }
    for (int32_t i = 0; i < in<int32_t>(self, SETS_MANY); i++)
        if (uint32_t *const pieces = in<Set *>(self, SETS)[i].pieces) each_ended(pieces, 0x4c, 0x725a20);
    if (at<void *>(THE_WALLS) == self) at(THE_WALLS) = 0;
    if (void *const maker = at<void *>(WALL_MAKER)) ask(maker, 4, 1u);
    at(WALL_MAKER) = 0;
    things_ended(self, SETS, sizeof(Set), 0x71f4b0);
    of(0x7305e0, &grid);
    of(0xcd2b50, self + 0x4c);
    of(0x8fb110, self + 0x40);
    of(0x800940, self);
}

// ---- 0x99a080 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall followed(uint8_t *self, void *who, uint32_t which) {   // or nobody
    g_repeats_zzzzs++;
    enum : uint32_t { WHO = 0x1b8, WHICH = 0x1cc };
    uint32_t to[5];
    if (who) in_place::reference_to(to, who);
    else in_place::reference_null(to);
    refers_as(self + WHO, (uint8_t *)to);
    of(0x40f730, to);
    in(self, WHICH) = who ? which : ~0u;
}

// ---- 0x661e60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_look_ended(uint8_t *self) {   // the one that only shows how a ride would look, and the music that went with it
    g_repeats_zzzzs++;
    enum : uint32_t { MUSIC = 0x1313c60, MUSIC_FLAGS = 0x1313c64, IS_OURS = 0x10, IS_WAITING = 2, IS_ON = 0x10edc40, RIDE_SHOWN = 0x68, DESIGN = 0x16c, IS_SHOWING = 0x66a, THE_LOOK = 0x12f80fc };
    static const uint32_t TABLES[][2] = {{0, 0xf4e474}, {4, 0xf4e470}, {0xc, 0xf4e468}, {0x10, 0xf4e464}, {0x20, 0xf4e45c}}, SHOWN[] = {0x6c, 0x78, 0x70, 0x74, RIDE_SHOWN};
    tables_set(self, TABLES);
    const auto music = [] { return one_of(MUSIC, 0x88, 0x8dd190); };
    if (tell<uint8_t>(0x8dd060, music(), in(in<void *>(self, RIDE_SHOWN), DESIGN))) {
        music();
        at(MUSIC_FLAGS) &= ~IS_OURS;
        void *const its = music();
        if (at(MUSIC_FLAGS) & IS_WAITING || at(IS_ON)) {
            at(MUSIC_FLAGS) &= ~IS_WAITING;
            ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(0x31, 0);
            of(0x8dd710, its);
            tell(0x8dd380, its, 2u);
        }
    }
    for (const uint32_t where : SHOWN) deleted(in<void *>(self, where));
    at<uint8_t *>(CAMERA)[IS_SHOWING] = 0;
    deleted_for_good(self, 0x7c);
    deleted_for_good(self, 0x80);
    at(THE_LOOK) = 0;
    reference_gone(self, 0x48);
    reference_gone(self, 0x2c);
    of(0x8dd6d0, self + 0x20);
    of(0x440ed0, self + 0x10);
    of(0x63d010, self + 4);
    in(self, 0) = NOTHING_LEFT;
}

// ---- 0xa1f350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lesson_window_goes(uint8_t *self) {   // and the windows that it held back may be used again
    g_repeats_zzzzs++;
    enum : uint32_t { STEP = 0x84, IS_SHOWN = 0xa4, IS_ANOTHER = 0xa5, WINDOW = 0xa8, WAITS = 0xbc, WAITS_ALSO = 0xbd, TOOLS = 0x12f83f0, TOOLS_FLAGS = 0x94, ARE_HELD = 0x800000, HOLDER = 0x35c };
    struct Area {   // one of the screen's, by name
        Block name;
        uint8_t is_shown, is_used;
        uint32_t x, y;
        Area *owner;
        Area(const char *called, bool used) : name(wide_text(called)), is_shown(0), is_used(used), x(0), y(0), owner(this) {}
        Area(const Area &) = delete;
        ~Area() { of(0xa1b2a0, this); }
    };
    if (!self[IS_SHOWN]) return;
    void *const window = in<void *>(self, WINDOW);
    self[IS_SHOWN] = 0;
    in(self, STEP) = 0;
    tell(0xa1ee70, self, window, 1u, 1u);
    {
        const Area dragged("WindowArea:Dragger", false);
        tell(0xa1e9b0, self, &dragged);
    }
    {
        const Area hints("WindowArea:ToolTipDialog", true);
        tell(0xa1e9b0, self, &hints);
    }
    deleted_for_good(self, WINDOW);
    of(0xa1cda0, self);
    const auto tools = [] { return at<uint8_t *>(TOOLS); };
    tell(0xa1cf10, self, tools(), 1u);
    in(tools(), TOOLS_FLAGS) &= ~ARE_HELD;
    in(tools(), HOLDER) = 0;
    const bool is_another = self[IS_ANOTHER] != 0;
    self[WAITS_ALSO] = self[WAITS] = 0;
    if (is_another) {
        self[IS_ANOTHER] = 0;
        return;
    }
    static const uint32_t MODES[] = {0x16, 1};
    for (const uint32_t mode : MODES) tell(0x440bf0, called<void *>(0x440fd0), mode, 0u);
}

// ---- 0xc36880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Wanted { void *file; float how_soon; int32_t how; void none() { file = nullptr, how_soon = -1, how = -1; } };
void __fastcall files_loaded(uint8_t *self) {   // what is no longer used goes, then the one wanted soonest is read
    g_repeats_zzzzs++;
    enum : uint32_t { IS_FOUND = 8, IS_STARTED = 9, IS_TELLING = 0xa, TOLD = 0x64, USED = 0x7c, ROOMS = 0x9c, WAITING = 0xa0, NOW = 0xa4, WAITING_MANY = 0xb4, SCREEN = 0x13d0db8, FRAME = 0x10, IS_THERE = 2, IS_READ = 3 };
    struct Used { void *room; uint32_t until; Node link; };
    self[IS_STARTED] = 1;
    const uint32_t frame = ask(at<void *>(SCREEN), FRAME);
    for (;;) {
        const Node *const first = in<const Node *>(self, USED);
        if (!first->next) break;
        Used *const used = (Used *)first->value;
        if (used->until > frame) break;
        tell(0xc30890, in<void *>(self, ROOMS), used->room);
        unlink(&used->link);
        destroyed(used);
    }
    Wanted &now = in<Wanted>(self, NOW);
    uint32_t &many = in(self, WAITING_MANY);
    const auto state = [&now] { return tell<int32_t>(0xcadc50, now.file, now.how); };
    const auto next_taken = [&] {   // the one wanted soonest, no longer waiting then
        const Wanted *const soonest = of<const Wanted *>(0xc35e50, self);
        if (soonest) now = *soonest;
        else now.none();
        if (!now.file) return;
        Wanted *const all = in<Wanted *>(self, WAITING);
        for (uint32_t i = 0; i < many; i++) {
            if (&all[i] != soonest) continue;
            for (; i < many - 1; i++) all[i] = all[i + 1];
            all[--many].none();
            break;
        }
        if (state() >= IS_THERE) now.none();
        self[IS_FOUND] = 0;
    };
    do {
        while (!now.file && many) next_taken();
        if (!now.file) break;
        tell(0xcaf090, now.file, now.how);
        if (state() != IS_READ) continue;
        void *const file = now.file;
        now.none();
        if (self[IS_FOUND]) tell(0xcadb10, file, now.how);
        self[IS_FOUND] = 0;
    } while (many && !now.file);
    if (self[IS_TELLING])
        for (const Node *node = in<const Node *>(self, TOLD); node && node->next; node = node->next) of(0xcad970, node->value);
    self[IS_TELLING] = self[IS_STARTED] = 0;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xbb0aa0[] = {0x6a, 0xff, 0x68, 0x7c, 0xc1, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::FlatThingEnded", 0xbb0aa0, first_0xbb0aa0, (&flat_thing_ended), &g_repeats_zzzzs);
static const uint8_t first_0xa297d0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xb1, 0xbf, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZS::ThoughtWindowShows", 0xa297d0, first_0xa297d0, (&thought_window_shows), &g_repeats_zzzzs);
static const uint8_t first_0x61cbe0[] = {0x6a, 0xff, 0x68, 0xb6, 0xc0, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::MessageMade", 0x61cbe0, first_0x61cbe0, (&message_made), &g_repeats_zzzzs);
static const uint8_t first_0x7e1990[] = {0x6a, 0xff, 0x68, 0xfa, 0x8f, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::PersonMessageMade", 0x7e1990, first_0x7e1990, (&person_message_made), &g_repeats_zzzzs);
static const uint8_t first_0x5db260[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xae, 0x59, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZS::TrackPieceTried", 0x5db260, first_0x5db260, (&track_piece_tried), &g_repeats_zzzzs);
static const uint8_t first_0xc6eb40[] = {0x6a, 0xff, 0x68, 0xf0, 0x3a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::OpeningRowMade", 0xc6eb40, first_0xc6eb40, (&opening_row_made), &g_repeats_zzzzs);
static const uint8_t first_0x4900f0[] = {0x6a, 0xff, 0x68, 0x72, 0xed, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::CameraModeMade", 0x4900f0, first_0x4900f0, (&camera_mode_made), &g_repeats_zzzzs);
static const uint8_t first_0x869bf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x74, 0x1e, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZS::LevelsDrawn", 0x869bf0, first_0x869bf0, (&levels_drawn), &g_repeats_zzzzs);
static const uint8_t first_0x5e4760[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xc8, 0x60, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZS::CarriagesBegun", 0x5e4760, first_0x5e4760, (&carriages_begun), &g_repeats_zzzzs);
static const uint8_t first_0x840bc0[] = {0x6a, 0xff, 0x68, 0xae, 0x09, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::AttractionWindowEnded", 0x840bc0, first_0x840bc0, (&attraction_window_ended), &g_repeats_zzzzs);
static const uint8_t first_0x942700[] = {0x6a, 0xff, 0x68, 0x8d, 0xac, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::LandShownEnded", 0x942700, first_0x942700, (&land_shown_ended), &g_repeats_zzzzs);
static const uint8_t first_0xc181c0[] = {0x6a, 0xff, 0x68, 0x03, 0xfa, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::FileInFolder", 0xc181c0, first_0xc181c0, (&file_in_folder), &g_repeats_zzzzs);
static const uint8_t first_0xac2570[] = {0x83, 0xec, 0x18, 0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x54, 0x8b, 0x53, 0x4c, 0x8d, 0x48};
REWRITE("RepeatsZZZZS::PoolMadeSmaller", 0xac2570, first_0xac2570, (&pool_made_smaller), &g_repeats_zzzzs);
static const uint8_t first_0x9ae1a0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x51, 0x1a, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZS::DetailsShown", 0x9ae1a0, first_0x9ae1a0, (&details_shown), &g_repeats_zzzzs);
static const uint8_t first_0x526a70[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x83, 0xbe, 0x84, 0x03, 0x00, 0x00, 0x10, 0x75};
REWRITE("RepeatsZZZZS::CoasterMoves", 0x526a70, first_0x526a70, (&coaster_moves), &g_repeats_zzzzs);
static const uint8_t first_0x7ea4e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xfb, 0x97, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZS::PatternFilled", 0x7ea4e0, first_0x7ea4e0, (&pattern_filled), &g_repeats_zzzzs);
static const uint8_t first_0xb048a0[] = {0x6a, 0xff, 0x68, 0x56, 0xee, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::HelicopterSeen", 0xb048a0, first_0xb048a0, (&helicopter_seen), &g_repeats_zzzzs);
static const uint8_t first_0x7235b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x29, 0xc0, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZS::WallsShownEnded", 0x7235b0, first_0x7235b0, (&walls_shown_ended), &g_repeats_zzzzs);
static const uint8_t first_0x99a080[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x90, 0xf3, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZS::Followed", 0x99a080, first_0x99a080, (&followed), &g_repeats_zzzzs);
static const uint8_t first_0x661e60[] = {0x6a, 0xff, 0x68, 0x84, 0x66, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZS::RideLookEnded", 0x661e60, first_0x661e60, (&ride_look_ended), &g_repeats_zzzzs);
static const uint8_t first_0xa1f350[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x96, 0xaa, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZS::LessonWindowGoes", 0xa1f350, first_0xa1f350, (&lesson_window_goes), &g_repeats_zzzzs);
static const uint8_t first_0xc36880[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0xc6, 0x46, 0x09, 0x01, 0x8b, 0x0d, 0xb8, 0x0d, 0x3d};
REWRITE("RepeatsZZZZS::FilesLoaded", 0xc36880, first_0xc36880, (&files_loaded), &g_repeats_zzzzs);
