// Sixty-four more functions that ask what a thing refers to: a coaster's stops and the ways to walk to them, paths and stalls that miss something, words put
// into dialogs, what a photograph shows, tiles put down, a list of things kept by number, marks read from a file, trains and their riders.
#include "in_place_call.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzzc;

enum : uint32_t { QUEUE = 0x130646c, PHOTO = 0x13ce570, FENCE = 0x13d05fc, SELLER = 0x13427cc, CARRIES = 0x130694c, POOL = 0x13ce3d8, SCENERY = 0x130b540, MODEL = 0x1341548, MADE_KNOWN = 0x1106e4c, SHAPE_PART = 0x1306c2c };

Reference &one_of(void *self, uint32_t offset, int32_t i) { return in<Reference *>(self, offset)[i]; }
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
void *part_or_none(void *object, uint32_t id) { return object ? part_in(object, id) : nullptr; }
void *object_of(void *reference) { return in<void *>(in<void *>(reference, 4), 0xc); }
struct Bits { uint32_t x, y, z; };   // (a place, whatever its numbers are)
void through_fpu(void *to, const void *from) { *(volatile float *)to = *(const volatile float *)from; }
void said(const Text &message, const Text &title) { ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title); }
void joined_on(Block &text, const Block &its) {
    const uint32_t length = its->length;
    room_for(text, text->length + length + 1);
    uint16_t *const end = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length && its->wide[i]; i++) end[i] = its->wide[i];
    end[i] = 0;
    text->length += length;
}
void copied(void *to, void *from, uint32_t first, uint32_t last) {
    for (uint32_t i = first; i <= last; i += 4) in(to, i) = in(from, i);
}
struct Named : Text {   // "...%d" by its number, from one
    Named(const char *form, int32_t number) {
        char name[0x20];
        print(name, form, number);
        block = wide_text(name);
    }
};
// what a piece's model has, by a train's place in it
struct Moves {
    uint8_t *its;
    explicit Moves(void *train) : its(of<uint8_t *>(0x846ae0, piece_of(train, 0x3ac) + 0x40)) {}
    uint32_t first() const { return in(its, 0x98) + 4; }
    uint32_t after() const { return first() + in(its, 0xa0); }
};
uint32_t move_now(void *train) { return of(0x4ab750, train); }
enum : uint32_t { TRAIN_FLAGS = 0xe4, IS_CIRCLE = 1 << 14, HAS_MOVES = 1 << 10 };
bool is_still(void *train) { return in(in<void *>(train, 0xa8), 0x30) & 0x10; }

// ---- 0x5912c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall stall_bones_found(uint8_t *self) {   // where people stand at a stall: "Peep01" and on, as many as its model has
    g_repeats_zzzzc++;
    enum : uint32_t { MODEL_OF = 0x84, NONE = ~0u };
    const auto piece = [self] { return other<PLACED>(self, 0x1ec); };
    if (!piece() || !design_of(piece())) return;
    uint8_t *const bones = in<uint8_t *>(design_of(piece()), MODEL_OF) + 8;
    struct Peep : Named { explicit Peep(int32_t i) : Named(i + 1 > 9 ? "Peep%d" : "Peep0%d", i + 1) {} };
    const auto is_one = [bones](int32_t i) {
        const Peep name(i);
        return ask(bones, 0, &name) != NONE;
    };
    int32_t many = 0;
    while (is_one(many)) many++;
    tell(0x5902a0, self + 0x1b8, many);
    for (int32_t i = 0; i < many; i++) {
        const Peep name(i);
        uint32_t &to = in<uint32_t *>(self, 0x1b8)[i];
        to = ask(bones, 0, &name);
    }
    if (in(self, 0x1bc)) return;
    char says[0x400];
    print(says, "No peep bones for stall '%S'", in(of<void *>(0xbb5160, in<void *>(self, 0x1c8)), 4));
    const Text title(wide_text("Missing Peep Bones")), message(wide_text(says));
    said(message, title);
}

// ---- 0x4afa30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_moves(uint8_t *self, int32_t turns, int32_t waits) {   // from one move of its model to the next, and at the end of them on its way
    g_repeats_zzzzc++;
    enum : uint32_t { STEP = 0x3e0, TURNED = 0x3dc, DOES = 0x354, WAITED = 0x360, MODEL_OF = 0x84, STANDS = 2, OPENS = 0x140 };
    const auto shown = [self]() -> uint32_t & { return *in<uint32_t *>(self, 0x38c); };
    const auto show = [self, &shown](uint32_t move) {
        tell(0x869950, in<void *>(design_of(piece_of(self, 0x3ac)), MODEL_OF), shown(), move);
        shown() = move;
    };
    if (in(self, STEP) == 1) {
        const uint32_t after = Moves(self).after(), move = move_now(self) + after;
        if (move != shown()) show(move);
        in(self, STEP) = 0;
    } else if (!in(self, STEP) && turns >= in<int32_t>(self, TURNED) * 2 + 2) {
        void *const queue = *of<void **>(0x557bc0, tell<void *>(0x532e30, self, 0u));
        if (in(queue, 0) || waits > 0) {
            (void)Moves{self};
            show(move_now(self) + 4);
            in(self, TURNED)++;
            in(self, STEP) = 1;
        }
    }
    if (in(self, DOES) == STANDS) return;
    const auto all = [self] { return ask<int32_t>(self, 0x10c); };
    const int32_t open = tell<int32_t>(0x52f860, self, all());
    if (turns < all()) {
        const auto has_waited = [self](int32_t for_so_long) { return for_so_long <= (Exact)in<float>(self, WAITED); };
        if (!has_waited(in<int32_t>(self, 0x284))) return;
        if (turns < open && (in<int32_t>(self, 0x288) < 0 || !has_waited(in<int32_t>(self, 0x288)))) return;
        uint8_t *const doors = self + OPENS;
        if (ask<uint8_t>(doors, 0x3c) || ask<uint8_t>(doors, 0x5c)) return;
    }
    if (in(self, STEP) || in(self, DOES) == STANDS) return;
    in(self, DOES) = STANDS;
    in(self, WAITED) = 0;
}

// ---- 0x738d10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *path_shader() {
    enum : uint32_t { SHADERS = 0x13d0e04 };
    const Text name(made_by(0xbcfb10, "PathGround"));
    return tell<void *>(0xbdf160, at<void *>(SHADERS), &name);
}
void __fastcall queue_ground_begun(uint8_t *self) {   // drawn with its kind's texture, when it has one
    g_repeats_zzzzc++;
    enum : uint32_t { TEXTURE = 0xcc };
    const auto kind = [self] { return other<QUEUE>(self, 0x48); };
    const auto texture = [&kind] { return in<void *>(kind(), TEXTURE); };
    if (!kind()) return;
    if (!in(texture(), 0xc)) {
        char says[0x400];
        {
            Text name;
            print(says, "%s", letters_of(*of<Block *>(0xbdb590, &name, texture())));
        }
        const Text title(wide_text("Missing texture for queue type")), message(wide_text(says));
        said(message, title);
        return;
    }
    void *const how = path_shader(), *const room = memory(4);
    in<void *>(self, 0x70) = room ? tell<void *>(0xcc1f30, room, in(texture(), 0xc), how, in(self, 0x64), in(self, 0x68), in(self, 0x6c), 0u) : nullptr;
}

// ---- 0xae2100 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Corner { float x, y; };
struct Frame { float left, top, right, bottom; };
constexpr float WIDE = 320, HIGH = 250;
Corner *line_drawn(int32_t corners, uint32_t colour, const Frame &in) { return tell<Corner *>(0x695e80, singleton(0x402f70), &in, corners, &colour); }
void __fastcall photo_outline_drawn(uint8_t *self) {   // a frame, two lines over it and around each thing on the photograph
    g_repeats_zzzzc++;
    enum : uint32_t { FRAME = 0xff000066, LINE = 0xff4cb2ff, OUTLINE = 0xff000000 };
    enum : uint32_t { CORNERS = 0x40, IS_ON = 0x48, MANY = 0x50 };
    of(0x6ace50, self);
    const Frame whole = {0, 0, WIDE, HIGH}, nearly = {0, 0, WIDE - 1, HIGH};
    const uint32_t plain[] = {~0u, ~0u, ~0u, ~0u};
    tell(0x694fb0, singleton(0x402f70), &whole, plain);
    Corner *to = line_drawn(5, FRAME, whole);
    to[0] = to[4] = {0, 0};
    to[1] = {WIDE, 0};
    to[2] = {WIDE, HIGH};
    to[3] = {0, HIGH};
    for (const float height : (const float[]){64, 218}) {
        to = line_drawn(2, LINE, nearly);
        to[0] = {0, height};
        to[1] = {WIDE, height};
    }
    const auto photo = [self] { return other<PHOTO>(self, 0xf8); };
    if (!photo()) return;
    for (int32_t from = 0; from < in<int32_t>(photo(), MANY);) {
        int32_t end = from;
        while (end < in<int32_t>(photo(), MANY) && in<const uint8_t *>(photo(), IS_ON)[end]) end++;
        to = line_drawn(end - from, OUTLINE, whole);
        for (int32_t i = from; i < end; i++, to++) {
            const Corner &its = in<const Corner *>(photo(), CORNERS)[i];
            to->x = (float)((Exact)its.x * 10);
            to->y = (float)((Exact)its.y * 10);
        }
        from = end + 1;
    }
}

// ---- 0x5a93f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Bits *__thiscall stop_place(uint8_t *self, Bits *to, int32_t which) {   // of a train: its own, one of its seats', or where its ride is inspected
    g_repeats_zzzzc++;
    enum : uint32_t { DOES = 0x338, IS_EVACUATED = 0xa, MANY = 0x380, SEATS = 0x37c, MODEL_OF = 0x84, MISSING = ~0u };
    struct Seat { uint32_t car, seat, place, unknown[7]; };
    struct Stands { uint32_t ways[12]; Bits place; uint32_t unknown; } stands;
    uint8_t *const train = self - 0x54;
    if (in(self, DOES) == IS_EVACUATED) {
        if (which < of<int32_t>(0x4d45c0, train)) {
            ((void(__fastcall *)(Bits *, void *, int32_t))0x4d44f0)(to, train, which);
            return to;
        }
        which -= of<int32_t>(0x4d45c0, train);
    } else {
        const int32_t many = in<int32_t>(self, MANY);
        if (which < many) {
            const Seat seat = in<const Seat *>(self, SEATS)[which];
            tell(0x50e6a0, tell<void *>(0x561240, tell<void *>(0x5a7300, train, seat.car), seat.seat), &stands, seat.place);
            *to = stands.place;
            through_fpu(to, &stands.place);
            return to;
        }
        which -= many;
    }
    const auto ride = [self] { return other<RIDE>(self, 0x30c); };
    if (which < 0 || which >= of<int32_t>(0x59c8a0, ride())) {
        *to = {};
        return to;
    }
    uint8_t *const piece = in<uint8_t *>(tell<void *>(0x59c8d0, ride(), which), 8);
    const auto model = [piece] { return in<uint8_t *>(design_of(piece), MODEL_OF) + 8; };
    uint32_t bone;
    {
        const Named name("InspectionPoint%02d", 1);
        bone = ask(model(), 0, &name);
    }
    if (bone == MISSING) {
        const Text message(wide_text("Missing inspection point"));
        Text title;
        said(message, *of<const Text *>(0xbdb590, &title, of(0x846ae0, piece + 0x40)));
    }
    const Stands &its = *ask<const Stands *>(model(), 8, &stands, bone);
    *to = its.place;
    through_fpu(&to->y, &its.place.y);
    through_fpu(&to->z, &its.place.z);
    return to;
}

// ---- 0x4cfc30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall next_seat_looked_at(uint8_t *self, uint8_t stays) {   // the one before it that may be looked from, on this train or the next; none if there is no other
    g_repeats_zzzzc++;
    enum : uint32_t { KEEPS = 0xf2cd3c, CARS = 0x6b0, KIND = 0x60, SEATS = 0xc4, WAY = 0x5c, TAIL = 0x44, ENGINE = 0x33, TENDER = 0x2d };
    if (!of<uint8_t>(0x4cdf90, self)) return;
    const int32_t first = in<int32_t>(self, 0x54);
    const auto train = [self] { return other<TRAIN>(self, 0x38); };
    const auto may_be = [self](void *car, int32_t seat) {
        const int32_t way = in<int32_t>(self, WAY);
        void *const its = tell<void *>(0x561240, car, seat);
        const auto kind = [its] { return of<int32_t>(0x50e6d0, its); };
        if (!way) return kind() == 1 || kind() >= 3;
        return way > 0 && way <= 2 && kind() >= 2;
    };
    uint8_t *const first_train = train();
    int32_t car = first, seat = 0;
    for (bool is_found = false; !is_found;) {
        if (--car < 0) {
            if (!stays) kept_anew(self + 0x38, KEEPS, tell<void *>(0x4cf2a0, self, train(), 1u), 0x4b52d0);
            car = in<int32_t>(train(), CARS) - 1;
        }
        if (train() == first_train && car == first) return;
        void *const its = tell<void *>(0x5a7300, train(), car);
        const uint32_t kind = in(its, KIND);
        if (kind == TAIL || kind == ENGINE) continue;
        if (ask<uint8_t>(train(), 0x13c) && in(its, KIND) == TENDER) continue;
        for (seat = 0; seat < in<int32_t>(its, SEATS); seat++)
            if (may_be(its, seat)) {
                is_found = true;
                break;
            }
    }
    void *const now = of<uint8_t>(0x4cdf90, self) ? tell<void *>(0x561240, of<void *>(0x4ce0e0, self), in(self, 0x58)) : nullptr;
    ask(now, 0x30, -1, 0u);
    in<int32_t>(self, 0x54) = car;
    in<int32_t>(self, 0x58) = seat;
    ask(self + 4, 0x14);
    of(0x503ab0, self + 4);
}

// ---- 0x7884b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Item {   // one of those thought of
    uint32_t what, way;
    uint8_t about[0x2c];
};
static_assert(sizeof(Item) == 0x34);
struct ThoughtOf : Text {
    explicit ThoughtOf(const Item &item) {
        call_in_place_fast(0x49bd10, (uint32_t)(uintptr_t)this, item.what, 0x30, [](uint8_t *area, void *context) {
            const Item &its = *(const Item *)context;
            in(area, 0x2c) = 0;
            in_place::reference_null(&in(area, 0x18));
            uint8_t *const to = area + 4, *const handle = in<uint8_t *>((void *)its.about, 8);
            in(to, 0) = 0xf26ae0;
            in<void *>(to, 0x10) = to;
            ++in(handle, 8);
            in<void *>(to, 4) = handle;
            Node *const link = (Node *)(to + 8), *const head = in<Node *>(handle, 0x20);
            link->next = head->next;
            head->next->prev = link;
            link->prev = head;
            head->next = link;
            in(area, 0) = its.way;
        }, (void *)&item);
    }
};
void __thiscall list_told_of(uint8_t *self, uint8_t *who) {   // a row for them, or what they say: their name, or each thing they think in quotes
    g_repeats_zzzzc++;
    enum : uint32_t { HOW = 0xf8, ROWS = 0, WORDS = 1, BY = 0x198, NAMES = 0, THOUGHTS = 1, MORE = 0x80 };
    const uint32_t how = in(in<void *>(self, 0x19c), HOW);
    if (how == ROWS) {
        void *const room = memory(0xfc);
        void *const row = room ? tell<void *>(0x789e20, room, who, in(self, BY), 0u, 0u) : nullptr;
        int32_t &many = in<int32_t>(self, 0x188);
        if (in<int32_t>(self, 0x184) < many + 1) tell(0x787dc0, self + 0x180, many + MORE);
        const int32_t last = many;
        void **const rows = in<void **>(self, 0x180);
        many = last + 1;
        rows[last] = row;
    } else if (how == WORDS) {
        Text says(no_wide_text());
        const auto say = [self, who, &says] { tell(0x788270, self, &says, who); };
        if (in(self, BY) == NAMES) {
            {
                Text name;
                text_shared(says.block, *ask<const Block *>(who, 0x90, &name));
            }
            say();
        } else if (in(self, BY) == THOUGHTS) {
            for (int32_t i = 0; i < in<int32_t>(who, 0x27c); i++) {
                const auto item = [who, i]() -> const Item & { return in<const Item *>(who, 0x278)[i]; };
                if (of<uint8_t>(0x49b2b0, (const void *)(uintptr_t)item().what)) continue;
                {
                    const ThoughtOf thought(item());
                    text_shared(says.block, thought.block);
                }
                if (!says.block->length) continue;
                {
                    const Text quote(wide_text("\""));
                    Text opened, closed;
                    text_shared(says.block, *joined(*joined(quote.block, &opened.block, says.block), &closed.block, "\""));
                }
                say();
            }
        }
    }
}

// ---- 0x816cb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Beside {   // a piece of scenery and which way it is turned
    enum : uint32_t { TABLE = 0xf75b08 };
    Reference it;
    int32_t way = -1;
    explicit Beside(void *thing) {
        in_place::reference_to((uint32_t *)&it, thing);
        it.kind = TABLE;
        it.part = (uint8_t *)thing;
        it.is_known = 1;
    }
    Beside(const Beside &) = delete;
    ~Beside() {
        it.kind = 0xf26ae0;
        forget((uint8_t *)&it);
    }
    uint32_t put(void *what, int32_t side) { return tell(0x8211f0, it.its<SCENERY>(), way, side, what, 0u, 1u); }
};
void __thiscall put_around(uint8_t *self, void *where) {   // on two sides of a thing, and on the next two or on what is beside it there
    g_repeats_zzzzc++;
    enum : uint32_t { LEFT = 0x70 };
    tell(0x816100, self, where);
    void *const thing = of<void *>(0x81f4d0, where);
    Beside its(nullptr);
    kept_anew((uint8_t *)&its.it, Beside::TABLE, thing, 0x8156c0);
    its.way = singleton<int32_t>(0x4751e0) % 4;
    int32_t side = its.way;
    const auto put = [self, &side](Beside &one) {
        if ((uint8_t)one.put(self, side)) in(self, LEFT)--;
        side = (side + 1) % 4;
    };
    for (uint32_t i = 0; i < 2; i++) put(its);
    for (uint32_t i = 0; i < 2; i++) {
        Beside next(nullptr);
        const bool is_there = tell<uint8_t>(0x821020, its.it.its<SCENERY>(), its.way, side, &next, 0u) != 0;
        put(is_there ? next : its);
    }
}

// ---- 0x8b0f00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall mark_added(uint8_t *self) {   // named by its number when it has no name, and drawn
    g_repeats_zzzzc++;
    enum : uint32_t { MARKS = 0x1311234, CHANGES = 0x1a4, IS_BYTE = 0x1a7, QUITE = 0x3dcccccd };
    of(0x833890, self);
    in(self, 0x60) = tell(0xcdee80, (void *)MARKS, self);
    Text &name = in<Text>(self, 0x84);
    bool is_nameless;
    {
        const Text none(wide_text(""));
        is_nameless = is_same(name, none);
    }
    if (is_nameless) {
        {
            const Text space(wide_text(" "));
            Text its;
            text_shared(name.block, *joined("%ME%", &its.block, space.block));
        }
        Text number;
        joined_on(name.block, *numbered(&number.block, at<int32_t>(MARKS + 4) - at<int32_t>(MARKS + 0x10)));
    }
    if (!self[0x14c]) return;
    void *const room = memory(0x1b0);
    uint8_t *view = in<uint8_t *>(self, 0x158) = room ? of<uint8_t *>(0xcd7bb0, room) : nullptr;
    const auto changed = [&view] { in<uint16_t>(view, CHANGES) |= view[IS_BYTE] ? 3 : 2; };
    const auto changed_all = [&view] { in<uint16_t>(view, CHANGES) |= 3; };
    const auto again = [self, &view] { view = in<uint8_t *>(self, 0x158); };
    for (uint32_t i = 0; i < 0xc; i += 4) in(view, 0x160 + i) = in(self, 0xe0 + i);
    changed();
    again();
    for (uint32_t way = 0; way < 0x30; way += 0x10)
        for (uint32_t i = 0; i < 0xc; i += 4) in(view, 0x120 + way + i) = in(self, 0x100 + way + i);
    in(view, 0x150) = in(self, 0x130);
    changed();
    again();
    changed_all();
    view[0x1a6] = 0;
    again();
    changed_all();
    in(view, 0x190) = in(self, 0x148);
    again();
    changed_all();
    in(view, 0x188) = QUITE;
    of(0x8b07b0, self);
    self[0x14c] = 1;
}

// ---- 0xb963f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct FenceRow {
    void *drawn;
    Reference fence;
};
static_assert(sizeof(FenceRow) == 0x20);
void __thiscall fence_row_added(uint8_t *self, uint8_t *fence) {   // among the others by what they cost, the cheapest first
    g_repeats_zzzzc++;
    enum : uint32_t { KEEPS = 0xf9c950, KIND = 0x50, COST = 0x50, ASSIGNED = 0xb956f0, ALL = 0xe8, MANY = 0xec, BUTTON = 0x20dbb40, WHITE = 0x12fdef4, LIT = 0x12fc0c4 };
    const auto rows = [self] { return in<FenceRow *>(self, ALL); };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    int32_t place = 0;
    for (; place < many(); place++) {
        const float its = in<float>(in<void *>(fence, KIND), COST);
        if (!(its > in<float>(in<void *>(rows()[place].fence.its<FENCE>(), KIND), COST))) break;
    }
    tell(0xb959c0, self + ALL, many() + 1);
    for (int32_t i = many() - 1; i > place; i--) {
        FenceRow *const to = &rows()[i];
        to->drawn = to[-1].drawn;
        tell(ASSIGNED, &to->fence, &to[-1].fence);
    }
    void *row = nullptr;
    if (void *const room = memory(0x13c)) {
        Text name;
        row = tell<void *>(0x67be80, room, 0u, tell(0x6a39d0, &name, fence + 0x44, self, at(0x13d022c)), (uint32_t)BUTTON, 0xbu);
    }
    {
        Text cost, name, start, whole;
        const Block *const much = of<const Block *>(0x6bef60, &cost, in(in<void *>(fence, KIND), 0x30));
        tell(0x6ae070, row, joined(*joined(*tell<const Block *>(0xba52d0, fence, &name), &start.block, " : "), &whole.block, *much));
    }
    void *const kind = in<void *>(fence, KIND);
    tell(0x67b3c0, row, kind ? in(kind, 8) : 0u, 0u);
    tell(0x67a7a0, row, 1u);
    const uint32_t white = at(WHITE), lit = at(LIT);
    tell(0x67b710, row, white, white, lit, lit, lit, white, 1u);
    kept_anew<true>((uint8_t *)&rows()[place].fence, KEEPS, fence, ASSIGNED);
    rows()[place].drawn = row;
}

// ---- 0xa8e130 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall animal_saved(uint8_t *self, uint8_t *animal) {   // what it is, whom it knows and what it uses
    g_repeats_zzzzc++;
    enum : uint32_t { KIND = 0x13ce3f8, USED = 0x13cde74, REFERENCE_MADE = 0x42e030, REFERENCE_GONE = 0x40f730, USES = 4 };
    in<Block>(self, 0x24) = no_wide_text();
    in(self, 0x2c) = in(self, 0x30) = 0;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + 0x3c, 0x14, USES, REFERENCE_MADE, REFERENCE_GONE);
    in(self, 0) = in(animal, 0x114);
    in(self, 4) = in(animal, 0x118);
    self[8] = animal[0x11c];
    in(self, 0xc) = in(animal, 0x120);
    in(self, 0x10) = in(animal, 0x124);
    for (uint32_t i = 0; i < 0xc; i += 4) in(self, 0x14 + i) = in(animal, 0x130 + i);
    in(self, 0x20) = in(animal, 0x140);
    text_shared(in<Block>(self, 0x24), in<Block>(other<KIND>(animal, 0x17c), 0xb4));
    for (uint32_t i = 0; i < 3; i++) self[0x28 + i] = animal[0x1b4 + i * 4];
    const auto known = [animal] { return in<const Node *>(animal, 0x1c4); };
    int32_t many = 0;
    for (const Node *node = known(); node && node->next; node = node->next) many++;
    tell(0xa8dfe0, self + 0x2c, many);
    uint32_t at_byte = 0;
    for (const Node *node = known(); node && node->next; node = node->next, at_byte += 0x18) {
        in(in<uint8_t *>(self, 0x2c), at_byte + 0x14) = in(node->value, 0x7c);
        uint8_t *const to = in<uint8_t *>(self, 0x2c) + at_byte;
        refers_to(to, of<void *>(0x827eb0, of<void *>(0x833850, node->value)));
    }
    in(self, 0x34) = in(animal, 0x128);
    in(self, 0x38) = in(animal, 0x12c);
    for (uint32_t i = 0; i < USES; i++) {
        const auto used = [animal, i] { return other<USED>(animal, 0x214 + i * sizeof(Reference)); };
        uint8_t *const to = self + 0x3c + i * 0x14;
        if (used()) refers_to(to, of<void *>(0x4c02f0, used()));
        else refers_to_none(to);
    }
    return self;
}

// ---- 0x4627a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall steps_begun(uint8_t *self) {   // seven of them: eight times as much down to an eighth
    g_repeats_zzzzc++;
    enum : uint32_t { KEEPS = 0xf2a7d0, STEPS = 7, HALF = 3, MANY = 0x54 };
    tell(0x460de0, at<void *>(0x1106e38), self);
    for (int32_t i = 0; i < in<int32_t>(self, 0x4c); i++) {
        const auto its = [self, i] { return one_of(self, 0x48, i).its<MADE_KNOWN>(); };
        if (its()) made_known(its());
    }
    int32_t made = in<int32_t>(self, MANY);
    tell(0x461260, self + 0x50, (uint32_t)STEPS);
    for (; made < in<int32_t>(self, MANY); made++) {
        void *const room = memory(0x110);
        void *const step = room ? tell<void *>(0x45efb0, room, 0u, 0u, 0u) : nullptr;
        kept_anew<true>((uint8_t *)&one_of(self, 0x50, made), KEEPS, step, 0x4603c0);
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const auto its = [self, i] { return one_of(self, 0x50, i).its<MADE_KNOWN>(); };
        made_known(its());
        if (i < HALF) in<float>(its(), 0x50) = (float)(1 << (HALF - i));
        else in<float>(its(), 0x64) = (float)(1 << ((i - HALF) & 31));
    }
}

// ---- 0x497300 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// Words read from a file, one at a time: parted by spaces and lines, in quotes with whatever is in them; { and } count how deep it is. What
// follows // up to the line's end is left out, as what follows a /* is (no */ ends that).
struct WordReader {
    enum : int32_t { ROOM = 0x400 };
    enum State : uint32_t { BEFORE, OPENED, CLOSED, SLASH, IN_LINE, IN_NOTE, STAR, QUOTED };
    enum Kind : uint32_t { OPENS, CLOSES, A_SLASH, A_STAR, QUOTE, SPACE, LINE, OTHER };
    uint8_t unknown0[0x10];
    uint16_t letters[ROOM];
    int32_t size, next;
    State state;
    int32_t depth;
    uint8_t is_narrow;

    static Kind kind_of(uint16_t letter) {
        switch (letter) {
        case '{': return OPENS;
        case '}': return CLOSES;
        case '/': return A_SLASH;
        case '*': return A_STAR;
        case '"': return QUOTE;
        case ' ':
        case '\t': return SPACE;
        case '\n':
        case '\r': return LINE;
        }
        return OTHER;
    }
    bool more_read() {   // (none left: false)
        const int32_t from = of<int32_t>(0xbe40b0, this), left = of<int32_t>(0xbe4030, this) - from;
        size = left;
        next = 0;
        if (left > ROOM) size = ROOM;
        else if (!left) return false;
        if (!is_narrow) {
            tell(0xbe5020, this, letters, size * 2);
            return true;
        }
        int8_t bytes[ROOM];
        tell(0xbe5020, this, bytes, size);
        for (int32_t i = 0; i < size; i++) letters[i] = (uint16_t)bytes[i];
        return true;
    }
};
static_assert(sizeof(WordReader) == 0x824);
struct WordTold {   // put into a text of the game's, so many letters at a time
    enum : int32_t { ROOM = 0x400 };
    void *to;
    uint32_t told = 0;
    int32_t many = 0;
    uint16_t letters[ROOM];
    void put(uint16_t letter) { letters[many++] = letter; }
    void tell_them() {
        tell(0xbd0080, to, told + many);
        for (int32_t i = 0; i < many; i++) *tell<uint16_t *>(0x401110, to, told + i) = letters[i];
        told += many;
        many = 0;
    }
};
uint32_t __thiscall next_word(WordReader *self, void *to) {   // how long it is
    g_repeats_zzzzc++;
    using R = WordReader;
    WordTold word;
    word.to = to;
    for (bool is_done = false; !is_done;) {
        if (self->next >= self->size && !self->more_read()) {
            self->state = R::CLOSED;
            break;
        }
        const R::State state = self->state;
        if (state == R::CLOSED) break;
        const uint16_t letter = self->letters[self->next];
        const R::Kind kind = R::kind_of(letter);
        const auto becomes = [self](R::State then) { self->state = then; };
        const auto goes_deeper = [self] {
            self->depth++;
            self->next++;
            of(0x497240, self);
        };
        bool goes_on = true;   // (to the next letter)
        switch (state) {
        case R::BEFORE:
            if (kind == R::OPENS) {
                goes_on = false;
                if (word.many) is_done = true;
                else {
                    goes_deeper();
                    continue;
                }
            } else if (kind == R::CLOSES) {
                becomes(R::CLOSED);
                is_done = true, goes_on = false;
            } else if (kind == R::A_SLASH) becomes(R::SLASH);
            else if (kind == R::QUOTE) {
                if (word.many) is_done = true;
                becomes(R::QUOTED);
            } else if (kind == R::SPACE || kind == R::LINE) is_done = word.many != 0;
            else word.put(letter);
            break;
        case R::OPENED:
            if (kind == R::OPENS) {
                self->depth++;
                becomes(R::BEFORE);
                is_done = true;
            } else if (kind != R::SPACE && kind != R::LINE) {
                becomes(R::BEFORE);
                is_done = true, goes_on = false;
            }
            break;
        case R::SLASH:
            if (kind == R::A_SLASH || kind == R::A_STAR) {
                becomes(kind == R::A_SLASH ? R::IN_LINE : R::IN_NOTE);
                is_done = word.many != 0;
                break;
            }
            word.put('/');
            if (kind == R::OTHER) {
                becomes(R::BEFORE);
                if (word.many < WordTold::ROOM) word.put(letter);
                else goes_on = false;
                break;
            }
            is_done = true;
            if (kind == R::QUOTE) becomes(R::QUOTED);
            else {
                goes_on = false;
                if (kind == R::OPENS) goes_deeper();
                else if (kind == R::CLOSES) becomes(R::CLOSED);
            }
            break;
        case R::IN_LINE:
            if (kind == R::LINE) becomes(R::BEFORE);
            break;
        case R::IN_NOTE:
            if (kind == R::A_STAR) becomes(R::STAR);
            break;
        case R::STAR:
            if (kind != R::A_STAR) becomes(R::IN_NOTE);
            break;
        case R::QUOTED:
            if (kind == R::QUOTE) {
                becomes(R::BEFORE);
                is_done = true;
            } else word.put(letter);
            break;
        default: goes_on = false;
        }
        if (goes_on) self->next++;
        if (word.many == WordTold::ROOM) word.tell_them();
    }
    if (word.many) word.tell_them();
    return word.told;
}

// ---- 0xaa1210 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_kept_at(uint8_t *self, void *pool, int32_t place) {   // in a list from one number to another, made longer at the end the place is past
    g_repeats_zzzzc++;
    enum : uint32_t { KEEPS = 0xf91d50, ASSIGNED = 0xa9a440, ROOM_FOR = 0xaa10a0, ALL = 0x24 };
    const auto first = [self]() -> int32_t & { return in<int32_t>(self, 0x1c); };
    const auto last = [self]() -> int32_t & { return in<int32_t>(self, 0x20); };
    const auto slot = [self](int32_t i) { return (uint8_t *)&one_of(self, ALL, i); };
    if (place > last()) {
        tell(ROOM_FOR, self + ALL, place - first() + 1);
        for (int32_t i = place; i > last(); i--) refers_to_none(slot(i - first()));
        last() = place;
    } else if (place < first()) {
        tell(ROOM_FOR, self + ALL, last() - place + 1);
        for (int32_t i = last(); i >= first(); i--) kept_anew<true>(slot(i - place), KEEPS, one_of(self, ALL, i - first()).its<POOL>(), ASSIGNED);
        for (int32_t i = place; i < first(); i++) refers_to_none(slot(i - place));
        first() = place;
    }
    kept_anew<true>(slot(place - first()), KEEPS, pool, ASSIGNED);
}

// ---- 0x9ca400 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall shown_copied(uint8_t *self, uint8_t *to) {   // with models of its own
    g_repeats_zzzzc++;
    enum : uint32_t { MODELS = 0x54, MANY = 0x58, PARTS = 0xcc, PART_COUNT = 0xd0 };
    static const uint32_t REST[][2] = {{0xd4, 0xd4}, {0xe0, 0xe8}, {0xf0, 0xf8}, {0x100, 0x108}, {0x110, 0x110}};
    copied(to, self, 0x4c, 0x50);
    tell(0x5501e0, to + MODELS, in(self, MANY));
    const auto model_in = [](void *of, int32_t i) { return in<uint8_t *>(of, MODELS) + i * 0x14; };
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        void *const its = part_or_none(object_of(model_in(self, i)), MODEL);
        uint8_t *const place = model_in(to, i);
        refers_to(place, of<void *>(0x9cd440, its));
    }
    text_shared(in<Block>(to, 0x5c), in<Block>(self, 0x5c));
    copied(to, self, 0x60, 0x90);
    copied(to, self, 0xa8, 0xc0);
    text_shared(in<Block>(to, 0xc8), in<Block>(self, 0xc8));
    in(to, 0xc4) = in(self, 0xc4);
    tell(0x9c6490, to + PARTS, in(self, PART_COUNT));
    in<float>(to, 0xa0) = in<float>(to, 0xa4) = -1;
    const auto parts = [to] { return in<void **>(to, PARTS); };
    for (int32_t i = 0; i < in<int32_t>(self, PART_COUNT); i++) {
        void *const its = part_or_none(object_of(model_in(to, i)), MODEL);
        parts()[i] = its;
        of(0x9cbb30, parts()[i]);
    }
    for (const auto &some : REST) copied(to, self, some[0], some[1]);
    to[0x114] = self[0x114];
    in<void *>(to, 0xd8) = to;
    for (int32_t i = 0; i < in<int32_t>(to, PART_COUNT); i++) tell(0x9cbc50, parts()[i], in<void *>(to, 0xd8));
    return to;
}

// ---- 0x683ce0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall page_ended(uint8_t *self) {
    g_repeats_zzzzc++;
    enum : uint32_t { IS_COUNTED = 4, MANY = 0x12f841c, THE_ONE = 0x12f8420, PICTURE = 0xf264b0 };
    static const uint32_t TABLES[][2] = {{0, 0xf51710}, {4, 0xf516fc}, {0x114, 0xf516f4}, {0x11c, 0xf516e0}};
    tables_set(self, TABLES);
    if (in(self, 0x94) & IS_COUNTED) {
        at(MANY)--;
        if (at<void *>(THE_ONE) == self) at(THE_ONE) = 0;
    }
    deleted(in<void *>(self, 0x144));
    for (const uint32_t picture : (const uint32_t[]){0x1d4, 0x190, 0x14c}) {
        in(self, picture) = PICTURE;
        of(0xbd36c0, self + picture);
    }
    let_go(in<Block>(self, 0x130));
    of(0x6835a0, self + 0x11c);
    of(0xcd2b50, self + 0x114);
    of(0x45cc90, self);
}

// ---- 0xb12070 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall line_taken(uint8_t *self, uint8_t *line) {   // out of its list, and by its name
    g_repeats_zzzzc++;
    if (uint32_t *const listed = in<uint32_t *>(line, 0x48)) {
        *listed = 0;
        in(line, 0x48) = 0;
    }
    Text name;
    const Bytes letters(*tell<const Block *>(0xb10f80, line, &name));
    tell(0xb11c70, self + 0x4c, &letters);
}

// ---- 0xa9ff20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pool_changed(uint8_t *self) {
    g_repeats_zzzzc++;
    const auto pool = [self] { return other<POOL>(self, 0x1c); };
    if (!pool()) return;
    const uint32_t x = in(self, 0x38), y = in(self, 0x3c), wide = in(self, 0x40), deep = in(self, 0x44);
    tell(0xabe8f0, pool(), x, y, wide, deep, in(self, 0x5c));
}

// ---- 0xdf7d80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall counts_begun(uint8_t *self) {   // nothing counted yet, from now on
    g_repeats_zzzzc++;
    enum : uint32_t { NOW = 0xf26420 };
    static const uint32_t NOTHING[][2] = {{0xe8, 0xe8}, {0xf0, 0x100}, {0x108, 0x108}, {0x110, 0x110}, {0x118, 0x134}, {0x140, 0x154}};
    in(self, 0x138) = -1000;
    in(self, 0x13c) = ~0u;
    in(self, 0x158) = at<uint32_t(__stdcall *)()>(NOW)();
    for (const auto &some : NOTHING) nothing_at(self, some[0], some[1]);
    in(self, 0x10c) = ~0u;
    in(self, 0x104) = -300000;
}

// ---- 0xb891a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall one_deleted(uint8_t *self, int32_t which) {   // with what refers to it
    g_repeats_zzzzc++;
    enum : uint32_t { ID = 0x13ce704 };
    void *const its = one_of(self, 0x60, which).its<ID>();
    if (!its) return;
    ask(its, 0, 1u);
    refers_to_none((uint8_t *)&one_of(self, 0x60, which));
}

// ---- 0x591e60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall seller_of(uint8_t *self, uint32_t what) {
    g_repeats_zzzzc++;
    for (const Node *node = in<const Node *>(self, 0x220); node->next; node = node->next) {
        const auto its = [node] { return other<SELLER>(node->value, 0); };
        if (in(its(), 0x58) == what) return its();
    }
    return nullptr;
}

// ---- 0xb36820 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall costs_read(uint8_t *self) {
    g_repeats_zzzzc++;
    enum : uint32_t { ID = 0x13ce94c, NUMBER = 0xb34740, FLAG = 0xb346b0 };
    uint8_t *const words = in<uint8_t *>(in<void *>(other<ID>(self, 0x40), 0x54), 0x28);
    in(self, 0xec) = of(NUMBER, in<void *>(words, 0x14));
    for (uint32_t i = 0; i < 0x10; i += 4) in(self, 0xd8 + i) = of(NUMBER, in<void *>(words, i));
    in(self, 0xe8) = of(FLAG, in<void *>(words, 0x10));
}

// ---- 0xc66100 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall dialog_rests(uint8_t *self) {   // among those at rest, and those not shown unless what shows them says not to
    g_repeats_zzzzc++;
    enum : uint32_t { AT_REST = 0x10f3310, NOT_SHOWN = 0x10f32f8, SHOWS = 0x13e6d00 };
    const auto moved_to = [self](uint32_t list) {
        Node *const link = (Node *)(self + 0x74);
        unlink(link);
        Node *const head = at<Node *>(list);
        link->next = head->next;
        head->next->prev = link;
        link->prev = head;
        head->next = link;
    };
    moved_to(AT_REST);
    in(self, 0x18) = 0;
    if (void *const shows = at<void *>(SHOWS)) ask(shows, 0xec, self);
    const uint32_t shows = at(SHOWS);
    if (self[0x70] && !at<uint8_t>(shows + 0x134)) return;
    moved_to(NOT_SHOWN);
    self[0x13] = 1;
}

// ---- 0xb87370 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall name_put_in(uint8_t *self, Block *text) {
    g_repeats_zzzzc++;
    const Text place(wide_text("%NAME%"));
    Text name;
    const Block *const its = ask<const Block *>(self + 0x50, 0, &name);
    ((void(__fastcall *)(Block *, const Text *, const Block *))0xcd23a0)(text, &place, its);
}

// ---- 0x4aa4f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall move_of(void *self, uint32_t which) {   // the model's own numbers for it
    g_repeats_zzzzc++;
    enum : uint32_t { STILL, OPENS, STAYS, CLOSES };
    const Moves moves(self);
    switch (which) {
    case STILL: return 4;
    case OPENS: return moves.first();
    case STAYS: return moves.after();
    case CLOSES: return in(moves.its, 0xb0) + moves.after();
    }
    return 0;
}

// ---- 0xcdf110 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __stdcall known_word(Block given) {   // which of the thirty-one it is, -1 for none
    g_repeats_zzzzc++;
    enum : uint32_t { WORDS = 0x1400778, MANY = 31, COMPARED = 0xcd5640 };
    const Text word(given);
    uint8_t compares = 0;
    for (uint32_t i = 0; i < MANY; i++)
        if (!tell(COMPARED, &compares, WORDS + i * 4, &word)) return i;
    return -1;
}

// ---- 0x5cdf30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall track_reader_begun(void *self, const Block *name, uint32_t how) {
    g_repeats_zzzzc++;
    enum : uint32_t { READER = 0xf3f494, TRACK_READER = 0xf3f49c };
    Text whole;
    const Bytes path(*joined(*name, &whole.block, ":sid"));
    tell(0xbd15a0, self, &path, how);
    in(self, 0) = READER;
    in(self, 0) = TRACK_READER;
    return self;
}

// ---- 0x58b3b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <class F> void each_station_piece(void *self, F f) {   // back from where it ends, as far as they have what goes with a station
    enum : uint32_t { IS_STATION = 0x400000 };
    uint8_t *const *const ride = &in<uint8_t *>(self, 4);
    for (uint8_t *piece = of<uint8_t *>(0x5d4f10, *ride); piece;) {
        uint8_t *const kind = ask<uint8_t *>(piece + 0x40, 0x94);
        if (!(in(kind, 0x18) & IS_STATION) || in<int32_t>(kind, 0xe4) < 2) return;
        void *const its = in<void *>(kind, 0xe8);
        if (!its) return;
        f(its);
        if (piece == of<uint8_t *>(0x5d4f70, *ride)) return;
        piece = piece_before(piece);
    }
}
float __fastcall station_length(void *self) {
    g_repeats_zzzzc++;
    float all = 0;
    each_station_piece(self, [&all](void *its) { all = (float)((Exact)all + in<float>(its, 0xc)); });
    return all;
}

// ---- 0x58b2e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall station_steps(void *self) {   // (the last of a piece is left out unless it is closed)
    g_repeats_zzzzc++;
    int32_t all = 0;
    each_station_piece(self, [&all](void *its) { all += in<int32_t>(its, 0) - (in<uint8_t>(its, 8) ? 0 : 1); });
    return all;
}

// ---- 0xaf4aa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Query {   // what is asked of a mesh
    uint32_t words[0x12];
    Query() { tell(0xac7150, words, 0u, 0u, 0u, ~0u); }
    Query(const Query &) = delete;
    ~Query() {
        words[0] = 0xf7fc60;
        words[1] = 0xf7fc5c;
        of(0x800940, words);
    }
    uint32_t answered(void *mesh, uint32_t what) {
        tell(0xad7b80, mesh, what, words);
        return words[0x10];
    }
};
uint32_t *__thiscall mesh_asked(uint8_t *self, uint32_t *to, uint32_t what) {
    g_repeats_zzzzc++;
    Query query;
    *to = query.answered(other<MESH>(self, 0x80), what);
    return to;
}

// ---- 0xad8aa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t *__thiscall mesh_asked_of_tile(uint8_t *self, uint32_t *to, uint32_t what) {
    g_repeats_zzzzc++;
    Query query;
    *to = query.answered(other<MESH>(self, 0x78), what);
    return to;
}

// ---- 0x57bb10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall effect_file_chosen(uint8_t *self, const Block *path) {   // by its path from the effects' folder on
    g_repeats_zzzzc++;
    uint8_t *const own = self - 0x154;
    Text from, whole;
    const uint32_t where = tell(0xbd0960, (void *)path, "ParticleEffects", 0u);
    tell(0x57bbf0, own, joined(".\\", &whole.block, *part_of_text(*path, &from.block, where, -1)));
    let_go(whole.handed_over());
    let_go(from.handed_over());
    ask(own, 0xe4);
}

// ---- 0x52c7c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall may_leave_from(uint8_t *self, uint8_t *piece) {
    g_repeats_zzzzc++;
    enum : uint32_t { ENDS = 0x53, ENDS_TOO = 0x54 };
    void *const its = in<void *>(of<void *>(0x560f80, of<void *>(0x510d30, other<RIDER>(self, 0xc0))), 0x6f4);
    if (in<int32_t>(its, 0xb0) > 0) return 1;
    const auto kind = [piece] { return in(ask<void *>(piece + 0x40, 0x94), 0x10); };
    return kind() == ENDS || kind() == ENDS_TOO;
}

// ---- 0x4afef0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall move_to_leave(uint8_t *self, uint32_t from) {
    g_repeats_zzzzc++;
    if (is_still(self)) return 0;
    const uint32_t flags = in(self, TRAIN_FLAGS);
    if (flags & IS_CIRCLE) return tell(0x4afdd0, self, from, 0u);
    if (!(flags & HAS_MOVES)) return 0;
    const uint32_t after = Moves(self).after();
    return after + move_now(self);
}

// ---- 0x4affc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall move_to_arrive(uint8_t *self, uint32_t from) {
    g_repeats_zzzzc++;
    enum : uint32_t { TURNS = 0x19 };
    if (is_still(self)) return 0;
    const uint32_t flags = in(self, TRAIN_FLAGS);
    if (flags & IS_CIRCLE) {
        if (in(in<void *>(self, 0x294), 4) == TURNS) tell(0x4acf80, self, from, (uint32_t)TURNS);
        return tell(0x4afdd0, self, from, 1u);
    }
    if (!(flags & HAS_MOVES)) return 1;
    const uint32_t first = Moves(self).first();
    return first + move_now(self);
}

// ---- 0xb21d30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { ANIMAL_DOES = 0x78 };
void *task_made(uint32_t which) { return of<void *>(0xb7e830, (void *)(uintptr_t)which, (uint8_t)0); }
void task_given(void *animal, void *task) { tell(0xb47380, of<void *>(0xb7a5a0, animal), task); }
void __thiscall animal_eats_next(uint8_t *self, uint32_t) {   // when what it goes to has been filled
    g_repeats_zzzzc++;
    enum : uint32_t { ID = 0x13ce834, WAITS = 7, EATS = 0x16 };
    if (other<ID>(self, 0x98)[0xe1]) {
        if (!self[0xe0]) in(self, ANIMAL_DOES) = WAITS;
        return;
    }
    void *const task = task_made(EATS);
    ask(task, 0x50, 1u);
    task_given(self, task);
}

// ---- 0xb21de0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_leaves_it(uint8_t *self, uint32_t) {
    g_repeats_zzzzc++;
    enum : uint32_t { ID = 0x13d00a4, LEAVES = 0x17, HAS_LEFT = 8 };
    if (void *const its = part_or_none(of<void *>(0xb44da0, other<ANIMAL>(self, 0x7c)), ID)) of(0xb7bc40, its);
    task_given(self, task_made(LEAVES));
    in(self, ANIMAL_DOES) = HAS_LEFT;
}

// ---- 0x64b580 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall is_put_back(uint8_t *self, uint32_t event, void *what) {   // to where its list starts
    g_repeats_zzzzc++;
    enum : uint32_t { CHOSEN = 0x31a955, ID = 0x1306920 };
    if (event != CHOSEN) return 0;
    if (what == in<void *>(self, 0x100)) {
        const uint32_t which = in(what, 0x188);
        uint8_t *const its = tell<uint8_t *>(0x773710, other<ID>(self, 0xd8), which);
        Bits none = {};
        ask(its + 0x40, 0xc, &none);
    }
    return 1;
}

// ---- 0x7f11a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <uint32_t AT, uint32_t SLOT> uint32_t by_name(uint8_t *one, uint8_t *other) {   // which comes first
    Text second, first;
    const Block *const its = ask<const Block *>(other + AT, SLOT, &second);
    return tell(0xbce970, ask<void *>(one + AT, SLOT, &first), its);
}
uint32_t __fastcall guests_by_name(uint8_t *one, uint8_t *other) {
    g_repeats_zzzzc++;
    return by_name<0, 0x90>(one, other);
}

// ---- 0x7f10e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __fastcall things_by_name(uint8_t *one, uint8_t *other) {
    g_repeats_zzzzc++;
    return by_name<0x48, 0>(one, other);
}

// ---- 0x5c1410 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall bone_marked(uint8_t *self, uint32_t) {   // (to look for faults with)
    g_repeats_zzzzc++;
    enum : uint32_t { MARKS = 0x12f55f0, BONE = 0x26c };
    if (!at<uint8_t>(MARKS) || in<int32_t>(self, BONE) < 0) return;
    void *const design = design_of(self);
    if (!design) return;
    alignas(16) uint32_t stands[16];
    ask(in<uint8_t *>(design, 0x84) + 8, 8, stands, in(self, BONE));
    tell(0x481d40, singleton(0x481560), stands, 4.0f);
}

// ---- 0xb8de50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall vet_paid(uint8_t *self, uint32_t, uint32_t whom) {   // when there is enough to pay with
    g_repeats_zzzzc++;
    enum : uint32_t { ID = 0x13d0188, COST = 2500, WHAT_FOR = 0x16 };
    if (!tell<uint8_t>(0x6bce00, the_park(), (uint32_t)COST, (uint32_t)WHAT_FOR, 1u, 0u)) return;
    void *const vet = of<void *>(0xb10430, in<void *>(in<void *>(self, 0x74), 0x40), 3u);
    void *const pays = other<ID>(self, 0xe0);
    tell(0xb8c730, pays, of(0xb87eb0, self), vet, whom, (uint32_t)COST);
}

// ---- 0xbc0e70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl shapes_begun() {   // once
    g_repeats_zzzzc++;
    enum : uint32_t { SHAPES = 0x13d0960, THE_SHAPES = 0x13d0944, IS_BEGUN = 0x13d0a40, ENDS = 0xf247d0 };
    if (at<uint8_t>(IS_BEGUN) & 1) return;
    at(IS_BEGUN) |= 1;
    of(0xc1adf0, (void *)SHAPES);
    at(SHAPES) = 0xfa0068;
    nothing_at((void *)SHAPES, 0x24, 0x2c);
    at<float>(SHAPES + 0x30) = 1;
    at(THE_SHAPES) = SHAPES;
    ((int(__cdecl *)(uint32_t))0xddc870)(ENDS);
}

// ---- 0x4d1ab0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void stands_as(uint8_t *self, uint32_t handle) {   // where what it refers to does
    uint8_t *const its = (uint8_t *)part_or_none(in<void *>(in<void *>(self, handle), 0xc), SHAPE_PART);
    for (uint32_t i = 0; i < 0x40; i += 4) in(self, 0x70 + i) = in(its, 0x50 + i);
}
void __thiscall camera_follows(uint8_t *self, uint32_t what) {
    g_repeats_zzzzc++;
    in(self, 0xb4) = what;
    in(self, 0xb0) = 5;
    stands_as(self, 0x58);
}

// ---- 0x834a90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall stands_as_its_model(uint8_t *self) {
    g_repeats_zzzzc++;
    stands_as(self, 0x5c);
}

// ---- 0x86ee40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shown_told(uint8_t *self, void *what) {   // to all who look at it
    g_repeats_zzzzc++;
    enum : uint32_t { TELLS = 0x12f83f0 };
    for (const Node *node = in<const Node *>(self, 0x130); node->next; node = node->next)
        if (other<DISPLAY>(node->value, 0x17c) == what) tell(0x6809f0, at<void *>(TELLS), node->value, 3.0f);
}

// ---- 0x81c7f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall renamed_to(uint8_t *self, uint32_t, const Text *name) {
    g_repeats_zzzzc++;
    enum : uint32_t { ID = 0x130b478 };
    const Block its = name->shared();
    tell(0x81bb00, other<ID>(self, 4), its);
}

// ---- 0xb13ea0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_begins(uint8_t *self) {   // with what it was doing, or else what comes to it
    g_repeats_zzzzc++;
    enum : uint32_t { DOES = 0x13ceabc, GOAL = 0x13ce74c, TOLD = 0xb13700, GOES_ON = 2, BEGINS = 9 };
    in(self, 0x94) = 0;
    const auto part = [self](uint32_t id) { return part_or_none(in<void *>(in<void *>(self, 0x84), 0xc), id); };
    if (part(DOES)) tell(TOLD, self, (uint32_t)GOES_ON, part(GOAL));
    else {
        uint32_t next[3];
        tell(0xb12c20, next, of(0xb7a5a0, self), self);
    }
    if (!self[0x7c]) tell(TOLD, self, (uint32_t)BEGINS, 0u);
}

// ---- 0x4ab7e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall may_get_on(uint8_t *self, int32_t seat, uint32_t) {   // now that the train stands as it does
    g_repeats_zzzzc++;
    const uint32_t flags = in(self, TRAIN_FLAGS);
    if (flags & IS_CIRCLE) {
        const int32_t each = in<int32_t>(self, 0x370) / in<int32_t>(self, 0x394);
        return !in<const uint32_t *>(self, 0x358)[seat / each];
    }
    if (in(self, 0x354)) return 0;
    if (!(flags & HAS_MOVES)) return 1;
    const Moves moves(self);
    struct Row { int32_t unknown, seats[2]; };
    const Row &row = in<const Row *>(moves.its, 0xb4)[move_now(self)];
    return row.seats[0] == seat || row.seats[1] == seat;
}

// ---- 0x562eb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <class F> void each_rider(void *self, F f) {
    for (int32_t i = 0; i < in<int32_t>(self, 0xc4); i++) f(one_of(self, 0xc0, i).its<RIDER>());
}
void __thiscall car_brakes(uint8_t *self, uint32_t how) {
    g_repeats_zzzzc++;
    enum : uint32_t { KIND = 0x16, LURCHES = 5 };
    if (how) in(self, 0x70) = 0;
    in(self, 0xf4) = how;
    if (in(self, 0x60) == KIND && how == 1) each_rider(self, [](void *rider) { tell(0x525a50, rider, (uint32_t)LURCHES); });
}

// ---- 0x563870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_turned_round(uint8_t *self) {
    g_repeats_zzzzc++;
    self[0xb8] = !self[0xb8];
    each_rider(self, [](uint8_t *rider) { of(0x50bd80, (void *)((uintptr_t)rider + 0x190)); });
}

// ---- 0x569e50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall car_at_its_stop(uint8_t *self) {   // just short of it
    g_repeats_zzzzc++;
    struct Stop { uint32_t unknown[4]; float at; uint32_t unknown14[4]; };
    static_assert(sizeof(Stop) == 0x24);
    const int32_t which = in<int32_t>(self, 0x228);
    const float place = (float)((Exact)in<const Stop *>(of<void *>(0x564420, self), 0x154)[which].at - 0.001f);
    in(self, 0x70) = 0;
    in<float>(self, 0x68) = in<float>(self, 0xfc) = place;
    each_rider(self, [](void *rider) { of(0x5173d0, rider); });
}

// ---- 0x5637a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall car_goes_where(uint8_t *self) {   // the first of its riders to say, asked once
    g_repeats_zzzzc++;
    enum : int32_t { NOT_ASKED = -2, NOWHERE = -1 };
    int32_t &where = in<int32_t>(self, 0x308);
    if (where != NOT_ASKED) return where;
    const auto many = [self] { return in<int32_t>(self, 0xc4); };
    if (many() < 1) return NOWHERE;
    where = NOWHERE;
    for (int32_t i = 0; i < many(); i++) {
        const int32_t its = of<int32_t>(0x5121d0, one_of(self, 0xc0, i).its<RIDER>());
        if (its < 0) continue;
        where = its;
        break;
    }
    return where;
}

// ---- 0x5d0dc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct PieceId { void *list; uint32_t unknown[6]; uint8_t *first; };
uint8_t *__thiscall piece_of_track(PieceId *self, const uint8_t *what) {   // the one that stands where another does, and is the same
    g_repeats_zzzzc++;
    uint8_t *piece = self->first;
    for (const Node *node = (const Node *)self->list; node->next; node = node->next) {
        if (!piece) return nullptr;
        void *const its = node->value;
        const auto wanted = [what](uint32_t at) { return *(const uint32_t *)(what + at); };
        if (in(its, 0x24) == wanted(0xa0) && in(its, 0x28) == wanted(0xa4) && in(its, 0x2c) == wanted(0xa8) && in(in<void *>(its, 8), 4) == wanted(0x9c)) return piece;
        piece = piece_before(piece);
    }
    return nullptr;
}

// ---- 0x9bd170 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall model_taken_out(uint8_t *self, uint8_t *what) {   // of the list, those after it moved up
    g_repeats_zzzzc++;
    enum : uint32_t { SHOWS = 0x1341524, ALL = 0x4c, MANY = 0x50 };
    uint8_t *const its = other<MODEL>(what, 4);
    tell(0x9ca2d0, other<SHOWS>(self, 0x20), its);
    const auto many = [self] { return in<int32_t>(self, MANY); };
    const auto all = [self] { return in<uint8_t **>(self, ALL); };
    for (int32_t i = 0; i < many(); i++) {
        if (all()[i] != what) continue;
        for (; i < many() - 1; i++) all()[i] = all()[i + 1];
        tell(0x9bc1b0, self + ALL, many() - 1);
        return;
    }
}

// ---- 0x7caf00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall carried_shown(uint8_t *self) {   // a bit for each place that something is carried in
    g_repeats_zzzzc++;
    enum : uint32_t { SHOWN = 0x3ec, FIRST = 1 << 25, IN_HAND = 1, SIZE = 0x60 };
    void *const carries = other<CARRIES>(self, 0x31c);
    in(self, SHOWN) = 0;
    if (!carries) return;
    for (uint32_t i = 0; i < 7; i++) {
        void *const thing = tell<void *>(0x783750, carries, i);
        void *const kind = thing ? in<void *>(thing, 0xa0) : nullptr;
        if (!kind) continue;
        const uint32_t its = in(kind, 0x28);
        in(self, SHOWN) |= its | FIRST << i;
        if (i == IN_HAND) in(self, SHOWN) |= (its & SIZE) << 18;
    }
}

// ---- 0x5b0370 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_emptied(uint8_t *self) {   // of its cars, and each piece of its track of what is on it
    g_repeats_zzzzc++;
    const auto many = [self] { return in<int32_t>(self, 0x6b0); };
    if (many() > 0) tell(0x4c1740, self, 0u);
    for (int32_t i = 0; i < many(); i++) of(0x5aaa50, &one_of(self, 0x6ac, i));
    tell(0x5aec30, self + 0x6ac, 0u);
    tell(0x5aeda0, self + 0x3d0, 0u);
    in(self, 0x3ac) = ~0u;
    for (void *piece = of<void *>(0x59b030, other<RIDE>(self, 0x360)); piece; piece = of<void *>(0x5d49d0, piece)) of(0x5da7d0, piece);
    self[0x6c8] = 1;
}

// ---- 0xbdadc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __cdecl files_begun() {
    g_repeats_zzzzc++;
    enum : uint32_t { ARE_HELD = 0x13d0df0, NAME = 0x13d0df8 };
    at<uint8_t>(ARE_HELD) = 0;
    {
        Text none;
        text_shared(at<Block>(NAME), *tell<const Block *>(0xbd05b0, &none, 0u));
    }
    of(0xc35df0, singleton(0xc374c0));
}

// ---- 0x7f4e60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall guest_ended(uint8_t *self) {
    g_repeats_zzzzc++;
    static const uint32_t TABLES[][2] = {{0, 0xf74bb8}, {4, 0xf74bb0}, {0x40, 0xf74b94}, {0x48, 0xf74b74}, {0x400, 0xf74b60}, {0x404, 0xf74b5c}};
    tables_set(self, TABLES);
    for (const uint32_t kept : (const uint32_t[]){0x53c, 0x528, 0x514, 0x500}) reference_gone(self, kept);
    of(0x7eb450, self);
}

// ---- 0xa2e810 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shop_named(uint8_t *self, uint32_t) {
    g_repeats_zzzzc++;
    enum : uint32_t { SHOP = 0x134288c };
    const Block name = in<const Text>(self, 0x2c).shared();
    tell(0x591190, other<SHOP>(*in<void **>(self, 0x20), 0x18), name);
}

// ---- 0x5a4d10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall riders_on_train(uint8_t *self) {
    g_repeats_zzzzc++;
    int32_t all = 0;
    for (int32_t i = 0; i < in<int32_t>(self, 0x6b0); i++) all += of<int32_t>(0x563000, one_of(self, 0x6ac, i).its<CAR>());
    return all;
}

// ---- 0x5eebe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall track_tool_restarts(uint8_t *self) {
    g_repeats_zzzzc++;
    enum : uint32_t { LISTENS = 0x5ec260 };
    in(self, 0xbc) = 1;
    tell(0x5f22f0, singleton(LISTENS), self);
    if (!other<PIECE>(self, 0x100)) return;
    if (void *const its = of<void *>(0x4d1840, self)) nothing_at(its, 0xb8, 0xbc);
    in(self, 0x134) = 3;
    in(self, 0x11c) = 1;
    nothing_at(self, 0x120, 0x128);
    of(0x5ede30, self);
    tell(0x5f21a0, singleton(LISTENS), self);
}

// ---- 0x9da180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall effect_ended(uint8_t *self) {
    g_repeats_zzzzc++;
    enum : uint32_t { EFFECTS = 0x134180c };
    static const uint32_t TABLES[][2] = {{0, 0xf851f8}, {4, 0xf851f4}};
    tables_set(self, TABLES);
    tell(0x9dabe0, at<void *>(EFFECTS), self);
    refers_to_none(self + 0x5c);
    reference_gone(self, 0x5c);
    of(0x800940, self);
}

// ---- 0x761a80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall group_told(uint8_t *self, uint32_t what) {   // and those it leads
    g_repeats_zzzzc++;
    enum : uint32_t { LEADS = 0x1306c44, TOLD = 0x1306920 };
    tell(0x7a39a0, other<LEADS>(self, 0x518) + 0x40, what);
    tell(0x773340, part_or_none(in<void *>(in<void *>(self, 0x4f0), 0xc), TOLD), what);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5912c0[] = {0x6a, 0xff, 0x68, 0x98, 0x16, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::StallBonesFound", 0x5912c0, first_0x5912c0, (&stall_bones_found), &g_repeats_zzzzc);
static const uint8_t first_0x4afa30[] = {0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xe0, 0x03, 0x00, 0x00, 0x83, 0xe8, 0x00};
REWRITE("RepeatsZZZZC::TrainMoves", 0x4afa30, first_0x4afa30, (&train_moves), &g_repeats_zzzzc);
static const uint8_t first_0x738d10[] = {0x6a, 0xff, 0x68, 0xb4, 0xd5, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::QueueGroundBegun", 0x738d10, first_0x738d10, (&queue_ground_begun), &g_repeats_zzzzc);
static const uint8_t first_0xae2100[] = {0x83, 0xec, 0x2c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x42, 0xad, 0xbc, 0xff};
REWRITE("RepeatsZZZZC::PhotoOutlineDrawn", 0xae2100, first_0xae2100, (&photo_outline_drawn), &g_repeats_zzzzc);
static const uint8_t first_0x5a93f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x0f, 0x30, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZC::StopPlace", 0x5a93f0, first_0x5a93f0, (&stop_place), &g_repeats_zzzzc);
static const uint8_t first_0x4cfc30[] = {0x6a, 0xff, 0x68, 0x08, 0x3f, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::NextSeatLookedAt", 0x4cfc30, first_0x4cfc30, (&next_seat_looked_at), &g_repeats_zzzzc);
static const uint8_t first_0x7884b0[] = {0x6a, 0xff, 0x68, 0x56, 0x27, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::ListToldOf", 0x7884b0, first_0x7884b0, (&list_told_of), &g_repeats_zzzzc);
static const uint8_t first_0x816cb0[] = {0x6a, 0xff, 0x68, 0x28, 0xd5, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::PutAround", 0x816cb0, first_0x816cb0, (&put_around), &g_repeats_zzzzc);
static const uint8_t first_0x8b0f00[] = {0x6a, 0xff, 0x68, 0xb1, 0x52, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::MarkAdded", 0x8b0f00, first_0x8b0f00, (&mark_added), &g_repeats_zzzzc);
static const uint8_t first_0xb963f0[] = {0x6a, 0xff, 0x68, 0xcc, 0xa1, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::FenceRowAdded", 0xb963f0, first_0xb963f0, (&fence_row_added), &g_repeats_zzzzc);
static const uint8_t first_0xa8e130[] = {0x6a, 0xff, 0x68, 0xac, 0x56, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::AnimalSaved", 0xa8e130, first_0xa8e130, (&animal_saved), &g_repeats_zzzzc);
static const uint8_t first_0x4627a0[] = {0x6a, 0xff, 0x68, 0x13, 0xbd, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::StepsBegun", 0x4627a0, first_0x4627a0, (&steps_begun), &g_repeats_zzzzc);
static const uint8_t first_0x497300[] = {0x81, 0xec, 0x08, 0x0c, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x53, 0x55, 0x56};
REWRITE("RepeatsZZZZC::NextWord", 0x497300, first_0x497300, (&next_word), &g_repeats_zzzzc);
static const uint8_t first_0xaa1210[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x70, 0x6c, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZZC::PoolKeptAt", 0xaa1210, first_0xaa1210, (&pool_kept_at), &g_repeats_zzzzc);
static const uint8_t first_0x9ca400[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x14, 0x56, 0x57, 0x8b, 0xf9, 0x8b};
REWRITE("RepeatsZZZZC::ShownCopied", 0x9ca400, first_0x9ca400, (&shown_copied), &g_repeats_zzzzc);
static const uint8_t first_0x683ce0[] = {0x6a, 0xff, 0x68, 0x92, 0xa0, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::PageEnded", 0x683ce0, first_0x683ce0, (&page_ended), &g_repeats_zzzzc);
static const uint8_t first_0xb12070[] = {0x6a, 0xff, 0x68, 0xd0, 0x0a, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::LineTaken", 0xb12070, first_0xb12070, (&line_taken), &g_repeats_zzzzc);
static const uint8_t first_0xa9ff20[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x34, 0x84, 0xc0, 0x57, 0x75, 0x3a};
REWRITE("RepeatsZZZZC::PoolChanged", 0xa9ff20, first_0xa9ff20, (&pool_changed), &g_repeats_zzzzc);
static const uint8_t first_0xdf7d80[] = {0x56, 0x8b, 0xf1, 0xc7, 0x86, 0x38, 0x01, 0x00, 0x00, 0x18, 0xfc, 0xff, 0xff, 0xc7};
REWRITE("RepeatsZZZZC::CountsBegun", 0xdf7d80, first_0xdf7d80, (&counts_begun), &g_repeats_zzzzc);
static const uint8_t first_0xb891a0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x6b, 0xdb, 0x1c, 0x55, 0x56, 0x8b, 0xe9, 0x8b, 0x75};
REWRITE("RepeatsZZZZC::OneDeleted", 0xb891a0, first_0xb891a0, (&one_deleted), &g_repeats_zzzzc);
static const uint8_t first_0x591e60[] = {0x8b, 0x81, 0x20, 0x02, 0x00, 0x00, 0x83, 0x38, 0x00, 0x53, 0x55, 0x56, 0x57, 0x74};
REWRITE("RepeatsZZZZC::SellerOf", 0x591e60, first_0x591e60, (&seller_of), &g_repeats_zzzzc);
static const uint8_t first_0xb36820[] = {0x56, 0x8b, 0xf1, 0x8a, 0x46, 0x58, 0x84, 0xc0, 0x57, 0x75, 0x3a, 0x8b, 0x46, 0x44};
REWRITE("RepeatsZZZZC::CostsRead", 0xb36820, first_0xb36820, (&costs_read), &g_repeats_zzzzc);
static const uint8_t first_0xc66100[] = {0x56, 0x57, 0x8b, 0xf9, 0x8d, 0x77, 0x74, 0x85, 0xf6, 0x74, 0x2f, 0x8b, 0x4e, 0x04};
REWRITE("RepeatsZZZZC::DialogRests", 0xc66100, first_0xc66100, (&dialog_rests), &g_repeats_zzzzc);
static const uint8_t first_0xb87370[] = {0x6a, 0xff, 0x68, 0xab, 0x8c, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::NamePutIn", 0xb87370, first_0xb87370, (&name_put_in), &g_repeats_zzzzc);
static const uint8_t first_0x4aa4f0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xc4, 0x03, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x43};
REWRITE("RepeatsZZZZC::MoveOf", 0x4aa4f0, first_0x4aa4f0, (&move_of), &g_repeats_zzzzc);
static const uint8_t first_0xcdf110[] = {0x6a, 0xff, 0x68, 0x58, 0x6f, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::KnownWord", 0xcdf110, first_0xcdf110, (&known_word), &g_repeats_zzzzc);
static const uint8_t first_0x5cdf30[] = {0x6a, 0xff, 0x68, 0x88, 0x53, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::TrackReaderBegun", 0x5cdf30, first_0x5cdf30, (&track_reader_begun), &g_repeats_zzzzc);
static const uint8_t first_0x58b3b0[] = {0x51, 0x55, 0x8b, 0xe9, 0x8b, 0x4d, 0x04, 0x56, 0xc7, 0x44, 0x24, 0x08, 0x00, 0x00};
REWRITE("RepeatsZZZZC::StationLength", 0x58b3b0, first_0x58b3b0, (&station_length), &g_repeats_zzzzc);
static const uint8_t first_0x58b2e0[] = {0x53, 0x55, 0x8b, 0xd9, 0x8b, 0x4b, 0x04, 0x56, 0x33, 0xed, 0xe8, 0x21, 0x9c, 0x04};
REWRITE("RepeatsZZZZC::StationSteps", 0x58b2e0, first_0x58b2e0, (&station_steps), &g_repeats_zzzzc);
static const uint8_t first_0xaf4aa0[] = {0x6a, 0xff, 0x68, 0x68, 0xde, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::MeshAsked", 0xaf4aa0, first_0xaf4aa0, (&mesh_asked), &g_repeats_zzzzc);
static const uint8_t first_0xad8aa0[] = {0x6a, 0xff, 0x68, 0xc8, 0xb2, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::MeshAskedOfTile", 0xad8aa0, first_0xad8aa0, (&mesh_asked_of_tile), &g_repeats_zzzzc);
static const uint8_t first_0x57bb10[] = {0x6a, 0xff, 0x68, 0x90, 0xfe, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::EffectFileChosen", 0x57bb10, first_0x57bb10, (&effect_file_chosen), &g_repeats_zzzzc);
static const uint8_t first_0x52c7c0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xd8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x43};
REWRITE("RepeatsZZZZC::MayLeaveFrom", 0x52c7c0, first_0x52c7c0, (&may_leave_from), &g_repeats_zzzzc);
static const uint8_t first_0x4afef0[] = {0x57, 0x8b, 0xf9, 0x8b, 0x87, 0xa8, 0x00, 0x00, 0x00, 0x8b, 0x48, 0x30, 0xc1, 0xe9};
REWRITE("RepeatsZZZZC::MoveToLeave", 0x4afef0, first_0x4afef0, (&move_to_leave), &g_repeats_zzzzc);
static const uint8_t first_0x4affc0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xa8, 0x00, 0x00, 0x00, 0x8b, 0x48, 0x30, 0xc1, 0xe9};
REWRITE("RepeatsZZZZC::MoveToArrive", 0x4affc0, first_0x4affc0, (&move_to_arrive), &g_repeats_zzzzc);
static const uint8_t first_0xb21d30[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xb0, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZZC::AnimalEatsNext", 0xb21d30, first_0xb21d30, (&animal_eats_next), &g_repeats_zzzzc);
static const uint8_t first_0xb21de0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x94, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x43};
REWRITE("RepeatsZZZZC::AnimalLeavesIt", 0xb21de0, first_0xb21de0, (&animal_leaves_it), &g_repeats_zzzzc);
static const uint8_t first_0x64b580[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x81, 0x7d, 0x08, 0x55, 0xa9};
REWRITE("RepeatsZZZZC::IsPutBack", 0x64b580, first_0x64b580, (&is_put_back), &g_repeats_zzzzc);
static const uint8_t first_0x7f11a0[] = {0x6a, 0xff, 0x68, 0xa0, 0xa3, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::GuestsByName", 0x7f11a0, first_0x7f11a0, (&guests_by_name), &g_repeats_zzzzc);
static const uint8_t first_0x7f10e0[] = {0x6a, 0xff, 0x68, 0x80, 0xa3, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::ThingsByName", 0x7f10e0, first_0x7f10e0, (&things_by_name), &g_repeats_zzzzc);
static const uint8_t first_0x5c1410[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x48, 0xa0, 0xf0, 0x55, 0x2f, 0x01};
REWRITE("RepeatsZZZZC::BoneMarked", 0x5c1410, first_0x5c1410, (&bone_marked), &g_repeats_zzzzc);
static const uint8_t first_0xb8de50[] = {0xa1, 0xd8, 0x5d, 0x30, 0x01, 0x85, 0xc0, 0x56, 0x8b, 0xf1, 0x75, 0x05, 0xe8, 0x3f};
REWRITE("RepeatsZZZZC::VetPaid", 0xb8de50, first_0xb8de50, (&vet_paid), &g_repeats_zzzzc);
static const uint8_t first_0xbc0e70[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x8a, 0x0d, 0x40, 0x0a, 0x3d, 0x01, 0x6a, 0xff};
REWRITE("RepeatsZZZZC::ShapesBegun", 0xbc0e70, first_0xbc0e70, (&shapes_begun), &g_repeats_zzzzc);
static const uint8_t first_0x4d1ab0[] = {0x8b, 0x44, 0x24, 0x04, 0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x58, 0x57, 0x89, 0x86, 0xb4};
REWRITE("RepeatsZZZZC::CameraFollows", 0x4d1ab0, first_0x4d1ab0, (&camera_follows), &g_repeats_zzzzc);
static const uint8_t first_0x834a90[] = {0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x5c, 0x57, 0x8b, 0x78, 0x0c, 0x85, 0xff, 0x74, 0x27};
REWRITE("RepeatsZZZZC::StandsAsItsModel", 0x834a90, first_0x834a90, (&stands_as_its_model), &g_repeats_zzzzc);
static const uint8_t first_0x86ee40[] = {0x55, 0x8b, 0xa9, 0x30, 0x01, 0x00, 0x00, 0x83, 0x7d, 0x00, 0x00, 0x0f, 0x84, 0x86};
REWRITE("RepeatsZZZZC::ShownTold", 0x86ee40, first_0x86ee40, (&shown_told), &g_repeats_zzzzc);
static const uint8_t first_0x81c7f0[] = {0x6a, 0xff, 0x68, 0x28, 0xe1, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::RenamedTo", 0x81c7f0, first_0x81c7f0, (&renamed_to), &g_repeats_zzzzc);
static const uint8_t first_0xb13ea0[] = {0x83, 0xec, 0x0c, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x84, 0x00, 0x00, 0x00, 0xc7};
REWRITE("RepeatsZZZZC::AnimalBegins", 0xb13ea0, first_0xb13ea0, (&animal_begins), &g_repeats_zzzzc);
static const uint8_t first_0x4ab7e0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xe4, 0x00, 0x00, 0x00, 0x8b, 0xc8, 0xc1, 0xe9, 0x0e};
REWRITE("RepeatsZZZZC::MayGetOn", 0x4ab7e0, first_0x4ab7e0, (&may_get_on), &g_repeats_zzzzc);
static const uint8_t first_0x562eb0[] = {0x8b, 0x44, 0x24, 0x04, 0x53, 0x33, 0xdb, 0x3b, 0xc3, 0x55, 0x8b, 0xe9, 0x74, 0x03};
REWRITE("RepeatsZZZZC::CarBrakes", 0x562eb0, first_0x562eb0, (&car_brakes), &g_repeats_zzzzc);
static const uint8_t first_0x563870[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8a, 0x8d, 0xb8, 0x00, 0x00, 0x00, 0x84, 0xc9, 0x0f};
REWRITE("RepeatsZZZZC::CarTurnedRound", 0x563870, first_0x563870, (&car_turned_round), &g_repeats_zzzzc);
static const uint8_t first_0x569e50[] = {0x51, 0x53, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0xb7, 0x28, 0x02, 0x00, 0x00, 0xe8, 0xbf};
REWRITE("RepeatsZZZZC::CarAtItsStop", 0x569e50, first_0x569e50, (&car_at_its_stop), &g_repeats_zzzzc);
static const uint8_t first_0x5637a0[] = {0x51, 0x55, 0x8b, 0xe9, 0x83, 0xbd, 0x08, 0x03, 0x00, 0x00, 0xfe, 0x0f, 0x85, 0xb0};
REWRITE("RepeatsZZZZC::CarGoesWhere", 0x5637a0, first_0x5637a0, (&car_goes_where), &g_repeats_zzzzc);
static const uint8_t first_0x5d0dc0[] = {0x53, 0x55, 0x56, 0x57, 0x8b, 0x79, 0x1c, 0x8b, 0x09, 0x83, 0x39, 0x00, 0x0f, 0x84};
REWRITE("RepeatsZZZZC::PieceOfTrack", 0x5d0dc0, first_0x5d0dc0, (&piece_of_track), &g_repeats_zzzzc);
static const uint8_t first_0x9bd170[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x8a, 0x43, 0x1c, 0x84, 0xc0, 0x55, 0x56, 0x57, 0x8b};
REWRITE("RepeatsZZZZC::ModelTakenOut", 0x9bd170, first_0x9bd170, (&model_taken_out), &g_repeats_zzzzc);
static const uint8_t first_0x7caf00[] = {0x53, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x34, 0x03, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZZZZC::CarriedShown", 0x7caf00, first_0x7caf00, (&carried_shown), &g_repeats_zzzzc);
static const uint8_t first_0x5b0370[] = {0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xb0, 0x06, 0x00, 0x00, 0x85, 0xc0, 0x57, 0x7e};
REWRITE("RepeatsZZZZC::RideEmptied", 0x5b0370, first_0x5b0370, (&ride_emptied), &g_repeats_zzzzc);
static const uint8_t first_0xbdadc0[] = {0x6a, 0xff, 0x68, 0x18, 0xdc, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::FilesBegun", 0xbdadc0, first_0xbdadc0, (&files_begun), &g_repeats_zzzzc);
static const uint8_t first_0x7f4e60[] = {0x6a, 0xff, 0x68, 0x72, 0xab, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::GuestEnded", 0x7f4e60, first_0x7f4e60, (&guest_ended), &g_repeats_zzzzc);
static const uint8_t first_0xa2e810[] = {0x6a, 0xff, 0x68, 0xb8, 0xc9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::ShopNamed", 0xa2e810, first_0xa2e810, (&shop_named), &g_repeats_zzzzc);
static const uint8_t first_0x5a4d10[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x8d, 0xb0, 0x06, 0x00, 0x00, 0x33};
REWRITE("RepeatsZZZZC::RidersOnTrain", 0x5a4d10, first_0x5a4d10, (&riders_on_train), &g_repeats_zzzzc);
static const uint8_t first_0x5eebe0[] = {0x53, 0x56, 0x8b, 0xf1, 0x56, 0xc7, 0x86, 0xbc, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZC::TrackToolRestarts", 0x5eebe0, first_0x5eebe0, (&track_tool_restarts), &g_repeats_zzzzc);
static const uint8_t first_0x9da180[] = {0x6a, 0xff, 0x68, 0x23, 0x56, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZC::EffectEnded", 0x9da180, first_0x9da180, (&effect_ended), &g_repeats_zzzzc);
static const uint8_t first_0x761a80[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x30, 0x05, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZZC::GroupTold", 0x761a80, first_0x761a80, (&group_told), &g_repeats_zzzzc);
