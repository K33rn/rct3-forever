// Sixty-one more functions that ask what a thing refers to: things that end, rides begun and copied, folders of designs and pictures gone through,
// what animals and people are shown doing, tracks followed for the coasters' trains.
#include "in_place_call.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzx;

struct Turned { float rows[4][4]; };
struct Way { float x, y, z, w; };
constexpr float NO_W = 3.402823466e+38f;
struct Round { Way ways[3]; uint32_t turns; };   // which way something is turned
Way way_in(const float *row) { return {row[0], row[1], row[2], NO_W}; }
void turned_as(Round &to, const float *rows) {   // (rows of four)
    for (uint32_t i = 0; i < 3; i++) to.ways[i] = way_in(rows + i * 4);
    tell(0xbedac0, &to, &to.ways[2], &to.ways[1]);
    to.turns = 0;
}
Reference &one_of(void *self, uint32_t offset, int32_t i) { return in<Reference *>(self, offset)[i]; }
void *room_with_nothing(uint32_t size, uint32_t maker) {   // a thing made with nothing to start from
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, 0u, 0u, 0u) : nullptr;
}
void put_in(Block &in, const Text &place, const Block &what) { ((void(__fastcall *)(Block *, const Text *, const Block *))0xcd23a0)(&in, &place, &what); }
void complain(const Text &title, const Text &message) { ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title); }
struct Wide : Text { explicit Wide(const Block &bytes) { tell(0xbcfef0, &block, &bytes); } };   // a text in bytes as any other
struct Told { uint32_t kind; uint8_t *handle; Node *next, *prev; void *owner; };   // (a reference given for good)
void refers_to(Told &to, uint8_t *handle) {
    to.kind = 0xf26ae0;
    to.owner = &to;
    to.handle = handle;
    Node *const link = (Node *)&to.next, *const head = in<Node *>(handle, 0x20);
    link->next = head->next;
    head->next->prev = link;
    link->prev = head;
    head->next = link;
}
uint8_t *handle_of(void *thing) { return of<uint8_t *>(0x805700, thing); }
Block no_text_in_bytes() { return ((Block(__fastcall *)(uint8_t))0xbd0520)(1); }
Block bytes_or_none(const char *text) { return text ? made_by(0xbcfb10, text) : no_text_in_bytes(); }
void array_ended(void *self, uint32_t offset, uint32_t size, uint32_t ended_by) {   // one made with new[], its count before it
    void *&all = in<void *>(self, offset);
    if (!all) return;
    uint32_t *const head = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *head, ended_by);
    memory_free_aligned(head);
    all = nullptr;
}
void *looks_of(void *thing) { return in<void *>(of<void *>(0x833850, thing), 0x84); }
float chance() { return singleton<float>(0x475180); }

struct Listing {   // the files of a kind in a folder
    uint32_t room[2];
    Listing(const Block &kind, const Block &folder) {
        const Bytes every(kind), in(folder);
        tell(0xbe5570, this, &in, &every);
    }
    Listing(const char *kind, void *whose, uint32_t folder) {   // (the folder as its owner says)
        const Text every(made_by(0xbcfb10, kind));
        Text its;
        const Bytes in(*tell<const Block *>(folder, whose, &its));
        tell(0xbe5570, this, &in, &every);
    }
    Listing(const char *kind, const char *(__cdecl *folder)()) {
        const Text every(made_by(0xbcfb10, kind)), in(bytes_or_none(folder()));
        tell(0xbe5570, this, &in, &every);
    }
    ~Listing() { of(0xbe47b0, this); }
    Files &files() { return (Files &)*this; }
    template <class F> void each(F f) {
        for (; files().more(); files().next())
            if (!files().is_folder()) f(files());
    }
};

// ---- 0xa993d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pool_piece_ended(uint8_t *self) {
    g_repeats_zzzx++;
    enum : uint32_t { IS_KNOWN = 1, AT_THE_EDGE = 6, SHOWS = 1 };
    static const uint32_t TABLES[][2] = {{0, 0xf91cf8}, {4, 0xf91cf0}, {0x58, 0xf91ce8}};
    tables_set(self, TABLES);
    if (in(self, 0x54) & IS_KNOWN) of(0x8338b0, self);
    const auto tile = [self] { return other<POOL_TILE>(self, 0x60); };
    if (tile()) {
        unlink((Node *)(self + 0x94));
        tell(0xab5130, tile(), self);
        of(0xaae290, tile());
        if (in(self, 0x8c) == AT_THE_EDGE && self[0x88] & SHOWS) {
            const uint32_t y = in(tile(), 0x12c), x = in(tile(), 0x128);
            const uint32_t what = in(self, 0x7c);
            tell(0xabcbb0, of<void *>(0xaaf360, tile()), x, y, what);
        }
    }
    array_ended(self, 0x80, sizeof(Reference), 0xa97ee0);
    reference_gone(self, 0x60);
    of(0xcd2b50, self + 0x58);
    of(0x833c50, self);
}

// ---- 0x744a90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *disk() {   // what the game's own files are on
    const Text all(made_by(0xbcfb10, ""));
    return of<void *>(0xc16d10, &all);
}
void __fastcall names_read(uint8_t *self) {   // each text file's name, without what is after its dot
    g_repeats_zzzx++;
    enum : uint32_t { LOOKS_IN = 0x34, FOLDER = 0x742360 };
    if (void *const its = disk()) {
        Text folder;
        const Bytes in_bytes(*tell<const Block *>(FOLDER, self, &folder));
        ask(its, LOOKS_IN, &in_bytes);
    }
    each_value(in<Node *>(self, 4), [](uint8_t *one) { made_known(one); });
    Listing texts("*.txt", self, FOLDER);
    texts.each([](Files &files) {
        const auto name_of = [&files]() -> Block {
            FileName whole(files), same(files);
            Text start;
            const int32_t dot = tell<int32_t>(0xbcf540, &whole, (uint32_t)'.', -1);
            return Wide(*tell<const Block *>(0xbd0e90, &same, &start, 0u, dot)).handed_over();
        };
        const Text name(name_of());
        ((void(__fastcall *)(const Text *, uint8_t))0x744550)(&name, 0);
    });
}

// ---- 0xaaf680 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { WATER = 0x13ce3d8 };
uint8_t *water_tile(uint8_t *tile, int32_t x, int32_t y) { return tell<uint8_t *>(0xabd1c0, other<WATER>(tile, 0x160), x, y); }
const int32_t BESIDE[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
bool stands_as_high(uint8_t *tile, uint8_t *around) { return around && in(around, 0x138) == in(tile, 0x138); }
void __fastcall pool_edges_found(uint8_t *self) {
    g_repeats_zzzx++;
    enum : uint32_t { FIRST = 0x100, SECOND = 0x200, NEAR_FIRST = 0x400, NEAR_SECOND = 0x800, HAS_EDGE = 0x1000, IS_SHOWN = 4 };
    uint32_t &flags = in(self, 0x140);
    if (!(flags & (FIRST | SECOND))) return;
    uint32_t around = 0;
    for (const auto &way : BESIDE) {
        uint8_t *const tile = water_tile(self, in<int32_t>(self, 0x128) + way[0], in<int32_t>(self, 0x12c) + way[1]);
        if (stands_as_high(self, tile)) around |= in(tile, 0x140);
    }
    if (flags & FIRST && !(around & NEAR_FIRST)) flags |= HAS_EDGE;
    if (!(flags & SECOND)) return;
    if (!(flags & HAS_EDGE) && !(around & NEAR_SECOND)) {
        flags |= HAS_EDGE;
        return;
    }
    if (!at<uint8_t *>(0x13cdfe4)[0x2c]) flags &= ~IS_SHOWN;
}

// ---- 0x5114b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_sounds_placed(uint8_t *self, uint32_t) {   // each at its bone, and heard while the car is as fast as it should be
    g_repeats_zzzx++;
    enum : uint32_t { SOUND = 0x13417cc, BONE = 8 };
    struct Heard { int32_t bone; Reference sound; float from, to; };
    static_assert(sizeof(Heard) == 0x28);
    for (int32_t i = 0; i < in<int32_t>(self, 0x960); i++) {
        Heard &one = in<Heard *>(self, 0x95c)[i];
        const auto sound = [&one] { return one.sound.its<SOUND>(); };
        if (!sound() || one.bone < 0) continue;
        alignas(16) Turned bone;
        ask(in<void *>(self, 0x420), BONE, &bone, one.bone);
        alignas(16) float where[4];
        for (uint32_t k = 0; k < 3; k++) where[k] = bone.rows[3][k];
        tell(0x9d4fc0, sound(), where);
        alignas(16) Round round;
        turned_as(round, bone.rows[0]);
        tell(0x9d5040, sound(), &round);
        if (sound()[0xc8]) continue;
        const float speed = *(const float *)inside(self[0x250] ? self : (uint8_t *)-0x1a0, 0x1a0);
        if (speed >= one.from && speed <= one.to) tell(0x9d4e50, sound(), 0u, 0u);
        else of(0x9d4ea0, sound());
    }
}

// ---- 0x7cd380 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *speech() { return at<uint8_t *>(0x13064e8); }
Way above(uint8_t *person) { return {in<float>(person, 0x80), kept((Exact)in<float>(person, 0x84) + 2.2f), in<float>(person, 0x88), 1}; }
void __fastcall person_shown(uint8_t *self) {
    g_repeats_zzzx++;
    enum : uint32_t { NAMED = 0x90, SPEAKS = 0x60, HAS_THINGS = 0xfe000000, IS_IN_A_CAR = 0x102, EATS = 0x11, CARRIES = 0x130694c };
    if (!self[0x2b0]) return;
    if (self[0x2a4] && speech()) {
        Text whole;
        {
            Text name, does, both;
            const Block &its_name = *ask<const Block *>(self, NAMED, &name);
            joined(*joined(*ask<const Block *>(self + 0x48, 0, &does), &both.block, "\n"), &whole.block, its_name);
        }
        alignas(16) const Way where = above(self);
        tell(0x7516e0, speech(), &where, whole.shared(), self, 0u);
    }
    if (self[0x3f0]) of(0x7cb120, self);
    if (!at(0x1306cd0))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    tell(0x7c08e0, in<void *>(at<void *>(0x1306cd0), 0x18), self + 0x50);
    if (!(in(self, 0x3ec) & HAS_THINGS)) return;
    const auto seat = [self] { return other<SEAT>(self, 0x2bc); };
    const bool is_seen = !seat() || ask<uint8_t>(seat(), SPEAKS);
    const uint32_t &state = in(self, 0x190);
    if (state == IS_IN_A_CAR || !is_seen) return;
    if (of(0x4712b0, self) && state == EATS)
        if (void *const what = in<void *>(in<void *>(self, 0x1c0), 0xc))
            if (of(0x6647e0, what)) return;
    of(0x783710, other<CARRIES>(self, 0x31c));
}

// ---- 0x8ffc90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall water_view_made(uint8_t *self) {
    g_repeats_zzzx++;
    enum : uint32_t { SPEEDS = 0x133a010, SQUARES = 0x1339ffc, MANY = 5, SHADERS = 3 };
    const auto nothing_at = [self](uint32_t from, uint32_t to) {
        for (uint32_t i = from; i <= to; i += 4) in(self, i) = 0;
    };
    nothing_at(0, 0xc);
    self[0x10] = 0;
    self[0x11] = 1;
    in(self, 0x14) = 0;
    self[0x18] = self[0x19] = 0;
    in(self, 0x24) = 0;
    static const char *const NAMES[MANY] = {"WaterSimulated", "WaterSimulatedShader", "WaterSimulatedCaustics", "WaterSimulatedRefraction", "PoolStencilMask"};
    for (uint32_t i = 0; i < MANY; i++) {
        const Text name(made_by(0xbcfb10, NAMES[i]));
        in(self, 0x28 + i * 4) = tell(0xbdf160, at<void *>(0x13d0e04), &name);
    }
    in(self, 0x40) = 0;
    nothing_at(0x48, 0x54);
    in<int32_t>(self, 0xa4) = -1;
    nothing_at(0xa8, 0xb4);
    in<int32_t>(self, 0xb8) = -1;
    static const float DEPTHS[MANY] = {10, 20, 60, 120, 400};
    for (uint32_t i = 0; i < MANY; i++) at<float>(SPEEDS + i * 4) = DEPTHS[i];
    for (uint32_t i = 0; i < MANY; i++) at<float>(SQUARES + i * 4) = DEPTHS[i] * DEPTHS[i];
    const uint32_t how = at<int32_t>(0x13d3184) < (int32_t)SHADERS ? 0 : at<uint8_t>(0x1106dc2) ? 2 : 1;
    in(self, 0x20) = how;
    in(self, 0x1c) = how;
    of(0x9de570, at<void *>(0x1341838));
    return self;
}

// ---- 0x59c270 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall trains_put_on(uint8_t *self, uint32_t how, uint8_t is_kept) {   // a new train on each line, as long as all of it
    g_repeats_zzzx++;
    const auto lines = [self](auto f) {
        for (uint8_t *line = other<LINE>(self, 0x6c); line; line = of<uint8_t *>(0x5d49d0, line)) f(line);
    };
    const auto trains = [self] { return other<TRAIN>(self, 0x50); };
    uint32_t blocks = 0, length = 0;
    uint8_t has[6] = {};
    lines([&](uint8_t *line) {
        tell(0x5e92a0, line, &has[0], &has[1], &has[2], &has[3], &has[4], &has[5], (uint32_t)is_kept, blocks, length);
        blocks += in(line, 0x114);
        length += in(line, 0x118);
    });
    void *const was = of<void *>(0x532f10, trains());
    void *const made = room_with_nothing(0x48, 0x55b870);
    tell(0x4aa270, inside((uint8_t *)made, 0x40), length);
    tell(0x536ee0, trains(), made);
    lines([&](uint8_t *line) { tell(0x5dbd70, line, was, made, 0u); });
    deleted(was);
    if (!is_kept) tell(0x59ade0, self, how, (uint32_t)has[2], (uint32_t)has[5]);
    for (int32_t i = 0; i < of<int32_t>(0x532ea0, trains()); i++) of(0x558da0, tell<void *>(0x532e30, trains(), i));
}

// ---- 0x539c40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall track_ride_ended(uint8_t *self) {
    g_repeats_zzzx++;
    static const uint32_t TABLES[][2] = {{0, 0xf386c0},     {4, 0xf386bc},     {0x40, 0xf38630},  {0x50, 0xf3860c},  {0x54, 0xf385e8},
                                         {0x140, 0xf38548}, {0x198, 0xf3853c}, {0x1a8, 0xf38530}, {0x1ac, 0xf38510}, {0x1b0, 0xf3850c}};
    tables_set(self, TABLES);
    const auto hidden = [self](uint32_t which, uint32_t is_shown) {
        if (!other<DISPLAY>(self, which) || !self[is_shown]) return;
        self[is_shown] = 0;
        of(0x880f60, other<DISPLAY>(self, which));
    };
    hidden(0x1cc, 0x2b4);
    hidden(0x1e8, 0x2b5);
    tell(0x4c1740, self, 1u);
    const uint32_t its = in(self, 0x298);
    tell(0x53dcc0, singleton(0x5435a0), its);
    in(self, 0x298) = 0;
    for (Node *one; (one = in<Node *>(self, 0x29c)) && one->next;) {
        unlink(one);
        memory_free(one);
    }
    of(0x533190, self + 0x204);
    of(0x533dc0, self + 0x2c0);
    array_ended(self, 0x2b8, 0x90, 0x533dc0);
    if (void *&room = in<void *>(self, 0x270)) {
        memory_free_aligned(room);
        room = nullptr;
    }
    let_go(in<Block>(self, 0x220));
    for (const uint32_t which : (const uint32_t[]){0x204u, 0x1e8u, 0x1ccu}) reference_gone(self, which);
    of(0x4c48d0, self);
}

// ---- 0x5e40d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall line_moved_on(uint8_t *self, const float *by) {
    g_repeats_zzzx++;
    enum : uint32_t { MOVED = 0x20 };
    struct Mark { uint8_t unknown[0x24]; float where; uint8_t unknown28[8]; };
    const auto lit = [self](int32_t i) { tell(0x5a7300, of<void *>(0x59acc0, other<RIDE>(self, 0x50)), in<uint32_t *>(self, 0xe4)[i]); };
    for (int32_t i = 0; i < in<int32_t>(self, 0xe8) - 1; i++) {
        lit(i);
        lit(i + 1);
    }
    for (const uint32_t cars : (const uint32_t[]){0xecu, 0xf4u, 0xfcu})
        for (int32_t i = 0; i < in<int32_t>(self, cars + 4); i++) {
            void *const car = one_of(self, cars, i).its<CAR>();
            ask(car, MOVED, *(const uint32_t *)by);
        }
    for (int32_t i = 0; i < in<int32_t>(self, 0x114); i++) {
        Mark &mark = in<Mark *>(self, 0x110)[i];
        if (mark.where >= 0) mark.where = (float)((Exact)mark.where + *by);
        tell(0x5da510, &mark, i);
    }
}

// ---- 0x771f90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall members_told(uint8_t *self, bool is_begun) {
    g_repeats_zzzx++;
    for (int32_t i = 0; i < in<int32_t>(self, 0x14); i++) {
        const auto member = [self, i] { return one_of(self, 0xc, i).its<MEMBER>(); };
        if (member()) of(is_begun ? 0x759c50 : 0x7587f0, member());
    }
}

// ---- 0xa2de90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void add_text(Block &text, const uint16_t *more, uint32_t many) {   // (no further than its end)
    room_for(text, text->length + many + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && more[i]; i++) to[i] = more[i];
    to[i] = 0;
    text->length += many;
}
void __fastcall profit_line_shown(uint8_t *self) {
    g_repeats_zzzx++;
    const auto item = [self] { return other<0x134288c>(self, 0x18); };
    Text says(wide_text(""));
    {
        const GameTextRef form("StallItemLine_Profit");
        uint32_t many = 0;
        while (form.chars[many]) many++;
        add_text(says.block, form.chars, many);
    }
    {
        const Text mark(wide_text("%NAME%"));
        Text name;
        put_in(says.block, mark, *tell<const Block *>(0xa30980, item(), &name));
    }
    the_park();
    {
        const Text mark(wide_text("%PROFIT%"));
        Text money;
        void *const its = item();
        const uint32_t costs = of(0xa326a0, item());
        const uint32_t profit = of(0xa301b0, its) - costs;
        put_in(says.block, mark, *((const Block *(__fastcall *)(Text *, uint32_t, uint32_t))0x6be770)(&money, profit, 0));
    }
    tell(0x6ae070, in<void *>(self, 8), &says);
}

// ---- 0xaaf900 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_corners_shown(uint8_t *self, int32_t x, int32_t y) {   // which picture each of its four corners has
    g_repeats_zzzx++;
    enum : uint32_t { EDGE = 5, HAS_EDGE = 0x1000, IS_DEEP = 1, WHOLE = 0x38, PLAIN = 8, PICTURES = 0xf92c80 };
    static const uint8_t SIDES[4] = {4, 1, 2, 8};
    uint32_t &corners = in(self, 0x288);
    if (const uint32_t kind = in(self, 0x120)) {
        if (kind == EDGE) corners = at(PICTURES + tell(0xaa0ce0, at<void *>(0x13cdfe4), x, y, in(self, 0x134), 0u) * 4);
        return;
    }
    const uint32_t were = corners;
    uint8_t beside = 0;
    for (uint32_t i = 0; i < 4; i++) {
        uint8_t *const tile = water_tile(self, x + BESIDE[i][0], y + BESIDE[i][1]);
        if (stands_as_high(self, tile) && in(tile, 0x140) & HAS_EDGE) beside |= SIDES[i];
    }
    uint32_t now = were;
    for (uint32_t i = 0; i < 4; i++) {   // (up to the first that has none)
        const uint8_t corner = (uint8_t)(were >> i * 8);
        if (!corner) break;
        const uint32_t its = ((uint8_t(__fastcall *)(uint8_t, uint8_t))0xaad1b0)(corner, beside);
        const uint32_t flags = in(self, 0x140), picture = flags & HAS_EDGE ? (uint32_t)WHOLE : its;
        now |= (flags & IS_DEEP || picture ? picture : (uint32_t)PLAIN) << i * 8;
    }
    corners = now;
}

// ---- 0x563a30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall car_let_go_of(uint8_t *self, void *car) {
    g_repeats_zzzx++;
    enum : uint32_t { STATE = 0x34, WAITS = 8, HOLDS = 0x11, GOES = 0xa, IS_TESTED = 0x3f };
    if (car != other<CAR>(self, 0x23c)) return false;
    const uint32_t state = in(self, 0x60);
    if (state == WAITS) ask(self, STATE, (uint32_t)(other<TRAIN>(self, 0x44)[0x3a8] ? IS_TESTED : GOES));
    else if (state == HOLDS) ask(self, STATE, (uint32_t)GOES);
    return true;
}

// ---- 0x66c250 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_chosen(uint8_t *self, uint32_t which) {   // a window's ride is given the train chosen in it, and its name; the window is done
    g_repeats_zzzx++;
    enum : uint32_t { RIDE_DESIGN = 0x12f5564, SHAPE = 0x1341dc4 };
    Told loaded;
    void *const object = in<void *>(in<void *>(of<void *>(0x803d30, &loaded, which), 4), 0xc);
    reference_gone(&loaded, 0);
    const auto taken = [self, object] {
        uint8_t *train;
        void *shape = nullptr;
        if (uint8_t *const design = part_in(object, RIDE_DESIGN)) {
            train = other<TRAIN>(design, 0x100);
            const auto its = [design] { return other<SHAPE>(design, 0x15c); };
            if (its()) {
                void *const room = memory(0x4c);
                shape = room ? tell<void *>(0xa067b0, room, its()) : nullptr;
            }
            deleted(design);
            if (!train) return;
        } else if (!(train = part_in(object, TRAIN))) {
            deleted(object);
            return;
        }
        void *const chosen = of<void *>(0x66a770, in<void *>(self, 0x184));
        Text name(no_wide_text());
        if (chosen) {
            {
                Text its;
                text_shared(name.block, *tell<const Block *>(0x66ac40, chosen, &its));
            }
            if (name.block->length) tell(0x4c2100, train, &name);
        }
        tell(0x5b75a0, train, in(in<void *>(self, 0x188), 0x13c));
        if (void *const room = memory(0xa8)) tell(0x4e1ca0, room, 0u, train, shape);
    };
    if (object) taken();
    if (!at(0x12f8084))
        if (void *const room = memory(0x54)) tell(0x659770, room, 0u);
    of(0x659630, at<void *>(0x12f8084));
    deleted(self);
}

// ---- 0x54c290 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall supports_told(uint8_t *self, uint32_t what) {
    g_repeats_zzzx++;
    each_value(in<Node *>(self, 0x78), [what](uint8_t *one) { tell(0x548ea0, ((Reference *)one)->its<0x12f52bc>(), what); });
    each_value(in<Node *>(self, 0xc0), [what](uint8_t *one) { tell(0x549f20, ((Reference *)one)->its<0x12f5284>(), what); });
}

// ---- 0x6a8f90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall file_list_filled(uint8_t *self) {
    g_repeats_zzzx++;
    enum : uint32_t { FILLED = 0xe4 };
    const auto lines = [self] { return in<void *>(self, 0x168); };
    const Block &kind = in<Block>(self, 0x198);
    of(0x687df0, self);
    of(0x685ac0, lines());
    Text folder;
    tell(0x6879a0, self, &folder);
    int32_t many = 0;
    Listing(kind, folder.block).each([&many](Files &) { many++; });
    tell(0x685a20, lines(), many);
    int32_t i = 0;
    Listing(kind, folder.block).each([&](Files &files) {
        const FileName name(files);
        const Wide its(name.block);
        tell(0x68c370, lines(), i, &folder, &its, 1u);
        i++;
    });
    ask(lines(), FILLED);
}

// ---- 0x9ad0f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pictures_added(uint8_t *self, Block folder, Block kind, uint32_t how) {   // (the texts are its own)
    g_repeats_zzzx++;
    const Text every(kind), where(folder);
    int32_t i = in<int32_t>(self, 0x10), many = i;
    Listing(every.block, where.block).each([&many](Files &) { many++; });
    tell(0x9a9f10, self + 0xc, many);
    Listing(every.block, where.block).each([&](Files &files) {
        Text path;
        {
            const FileName name(files);
            joined_bytes(where.block, &path.block, name.block);
        }
        void *const room = memory(0x110);
        in<void **>(self, 0xc)[i++] = room ? tell<void *>(0x9abd00, room, 0u, 0u, in(self, 0x18), path.shared(), how) : nullptr;
    });
    if (void *const shown = in<void *>(self, 0x18)) of(0x9aa0a0, shown);
}

// ---- 0x784320 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : int32_t { HANDS = 7 };
void *held(uint8_t *hand) { return in<void *>(in<void *>(hand, 4), 0xc); }   // (whatever it is)
uint8_t *carried(uint8_t *hand, int32_t i) { return i >= 0 && i < HANDS && held(hand) ? of<uint8_t *>(0x46c0a0, held(hand)) : nullptr; }
uint8_t *hand_of(uint8_t *self, int32_t i) { return self + 0x5c + i * sizeof(Told); }
void hand_changed(uint8_t *self, int32_t i) {
    tell(0x7838d0, self, i);
    of(0x7caf00, other<PERSON>(self, 0x104));
}
bool __thiscall hand_dropped(uint8_t *self, int32_t i) {
    g_repeats_zzzx++;
    enum : uint32_t { SHOWN = 0x10 };
    uint8_t *const hand = hand_of(self, i);
    if (!held(hand)) return true;
    uint8_t *const thing = carried(hand, i);
    if (in<int32_t>(self, 0x40) == i) in<int32_t>(self, 0x40) = -1;
    const auto falls_as = [](uint8_t *its) { return in<int32_t>(in<void *>(its, 0xa0), 0x54); };
    if (thing && falls_as(thing) >= 0) {
        const auto person = [self] { return other<PERSON>(self, 0x104); };
        alignas(16) Round round;
        turned_as(round, &in<float>(person(), 0x50));
        uint8_t *const who = person();
        alignas(16) uint32_t where[4];
        for (uint32_t k = 0; k < 3; k++) where[k] = in(who, 0x80 + k * 4);
        ((void(__fastcall *)(int32_t, const uint32_t *, const Round *))0x79d200)(falls_as(carried(hand, i)), where, &round);
    }
    const auto picture = [self, i] { return in<void *>(self, 0xe8 + i * 4); };
    if (picture() && ask(picture(), SHOWN)) of(0xa28ce0, ask<void *>(picture(), SHOWN));
    ((Reference *)hand)->let_go();
    hand_changed(self, i);
    return true;
}
// ---- 0x783e40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall hand_given(uint8_t *self, int32_t i, void *what) {
    g_repeats_zzzx++;
    Told given;
    refers_to(given, handle_of(what));
    uint8_t *const hand = hand_of(self, i);
    carried(hand, i);
    forget(hand);
    refer(hand, handle_of(what));
    forget((uint8_t *)&given);
    refer((uint8_t *)&given, singleton<uint8_t *>(0x805750));
    if (in<int32_t>(self, 0x40) == i) in<int32_t>(self, 0x40) = -1;
    hand_changed(self, i);
    reference_gone(&given, 0);
}

// ---- 0x8260b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_put_down(uint8_t *self, uint32_t which) {
    g_repeats_zzzx++;
    enum : uint32_t { AS_IT_WAS = 0, CHOSEN = 3 };
    uint8_t *const chosen = tell<uint8_t *>(0x825a00, self, which);
    if (!chosen) return;
    uint8_t *const mine = self + 0x11c;
    const auto its = [mine](uint32_t id) { return part_of(mine + 4, id); };
    const auto line = [self] { return in<void *>(self, 0x144); };
    if (uint8_t *const piece = its(PLACED)) tell(0x82fc00, design_of(piece), (uint32_t)AS_IT_WAS);
    if (uint8_t *const piece = its(PIECE)) {
        Told after;
        tell(0x5c0f80, piece, tell(0x825b20, line(), &after));
        reference_gone(&after, 0);
        of(0x825b60, line());
    }
    forget(mine);
    refer(mine, handle_of(chosen));
    tell(0x82fc00, design_of(chosen), (uint32_t)CHOSEN);
    if (uint8_t *const piece = its(PIECE)) {
        Told after;
        refers_to(after, handle_of(of<void *>(0x833850, line())));
        tell(0x5c0e30, piece, &after, 0u, 1u);
        reference_gone(&after, 0);
        of(0x824670, line());
    }
}

// ---- 0x4aa8e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_footprint_put(uint8_t *self) {   // on the map of what is where, with the squares its ways in and out are at
    g_repeats_zzzx++;
    enum : uint32_t { HAS_NONE = 0x10000, TAKES_UP = 0x1c, MANY_CARS = 0x138 };
    struct Square { uint32_t x, y; };
    struct Taken { uint32_t x, y, unknown[4]; } taken;
    void **const all = in<void **>(self, 0x3a8);
    void *const design = of<uint8_t>(0xbb5120, all) ? *all : all[6];
    if (in(design, 4) & HAS_NONE) return;
    void *const map = singleton(0x47dbd0);
    int32_t &mark = in<int32_t>(self, 0x3d4);
    tell(0x734360, map, mark);
    mark = -1;
    const auto piece = [self] { return piece_of(self, 0x3ac); };
    if (!piece()) return;
    of(0x843900, &taken);
    ask(piece() + 0x40, TAKES_UP, &taken);
    if (ask<int32_t>(self, MANY_CARS) <= 0) return;
    Square from = {taken.x, taken.y};
    const auto square_at = [&](uint32_t offset) {
        const int32_t which = in<int32_t>(tell<void *>(0x532e30, self, 0u), offset);
        if (which < 0) return false;
        Square room;
        from = *tell<const Square *>(0x7338d0, map, &room, in(tell<void *>(0x532e30, self, 0u), offset));
        return true;
    };
    if (!square_at(0x84)) square_at(0x80);
    struct Put { Taken *taken; Square from; void *whose; } put = {&taken, from, design_of(piece())};
    mark = call_in_place(0x735d20, map, 0x2c, [](uint8_t *area, void *context) {
        const Put &its = *(const Put *)context;
        in(area, 0x28) = 0;
        in<int32_t>(area, 0x24) = -1;
        in<void *>(area, 0x20) = its.whose;
        in<Square>(area, 0x18) = its.from;
        tell(0x8439b0, area, its.taken);
    }, &put);
    for (const uint32_t way : (const uint32_t[]){0x5316a0u, 0x531730u}) {   // in, and out
        const auto its = [self, way] { return tell<uint8_t *>(way, self, 0u); };
        if (!its()) continue;
        const uint32_t y = in(its(), 0x68), x = in(its(), 0x64);
        tell(0x7359a0, map, mark, x, y);
    }
}

// ---- 0x5f1250 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall track_light_on(uint8_t *self, float time) {   // (whether it is still to be told of the time)
    g_repeats_zzzx++;
    enum : uint32_t { TRACK = 0x12f565c, IS_DONE = 2, ENDS = 0x2c, FIRST = 4, SECOND = 6, WHERE = 0x1c };
    const auto track = [self] { return other<TRACK>(self, 0x40); };
    const auto &which = in<int32_t>(self, 0x6c);
    const auto ends = [self] { ask(self, ENDS); return false; };
    const auto is_over = [self, time](uint32_t left) {
        const Exact now = (Exact)in<float>(self, left) - time;
        in<float>(self, left) = (float)now;
        return now <= 0;
    };
    if (in(of<void *>(0x4d18c0, track()), 0x70) != IS_DONE) return ends();
    const uint32_t kind = in(track(), 0x134);
    if (kind == SECOND || kind == FIRST) in<float>(self, 0x68) = (float)((Exact)time + in<float>(self, 0x68));
    if (is_over(0x64)) return ends();
    if (is_over(0x70)) tell(0x5f0b70, self, 0u);
    if (which >= 0) tell(0x5f0670, self, time);
    if (!at(0x12f54c0)) return true;
    const auto drawing = [] { return singleton(0x481560); };   // (to see where all is)
    if (which >= 0) {
        uint8_t *const its = track();
        const float *const place = &in<float>(ask<void *>(its + 0xe0, WHERE), 0x30);
        const float x = place[0], y = place[1], z = place[2];
        const auto white = [] {
            uint32_t room;
            return *tell<const uint32_t *>(0x402c40, &room, 1.0f, 1.0f, 1.0f, 1.0f);
        };
        const uint32_t from = white(), to = white();
        alignas(16) float over[4];
        over[0] = x, over[1] = kept((Exact)y + 1.5f), over[2] = z;
        tell(0x481620, drawing(), over, self + 0x80, to, from);
    }
    for (int32_t i = 0; i < in<int32_t>(self, 0x94); i++) {
        alignas(16) Round straight;
        for (uint32_t row = 0; row < 3; row++) {
            float *const its = &straight.ways[row].x;
            for (uint32_t k = 0; k < 3; k++) its[k] = row == k;
        }
        straight.turns = 0;
        tell(0x481ef0, drawing(), in<uint8_t *>(self, 0x90) + i * 0x20 + 0x10, &straight, 1.0f);
    }
    return true;
}

// ---- 0x8b9fe0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall seen_from(uint8_t *self, uint8_t *what, bool is_the_same_view) {   // what is ridden or stood at is looked from
    g_repeats_zzzx++;
    enum : uint32_t { WINDOW = 0x13112f0, BEGINS = 0x14, BONE = 8, LOOKED_FROM = 3, PLACE_SET = 2, IS_NEW = 1 };
    if (!what) return false;
    const auto window = [self] { return other<WINDOW>(self, 0x40); };
    if (is_the_same_view && window()) of(0x8b6e80, window());
    kept_anew(self + 0x40, 0xf7aa4c, what, 0x8b7700);
    of(0x8b70f0, what);
    const auto camera = [] {
        uint8_t *const its = at<uint8_t *>(0x13429a8);
        return its ? its : singleton<uint8_t *>(0xa63450);
    };
    if (!is_the_same_view) {
        uint8_t *const its = camera(), *const view = in<uint8_t *>(its, 0x48);
        in<void *>(self, 0x210) = view ? view : its + 0x200;
        ask(self + 0xc, BEGINS);
    }
    const auto bone = [what](Turned &to, uint32_t which) { ask((uint8_t *)looks_of(what) + 8, BONE, &to, in(what, which)); };
    alignas(16) Turned head, eye;
    bone(head, 0x104);
    bone(eye, 0xf8);
    uint8_t *const view = self + 0x60;
    const auto changed = [view] { view[0x1a4] |= view[0x1a7] ? PLACE_SET | IS_NEW : PLACE_SET; };
    for (uint32_t k = 0; k < 3; k++) in<float>(view, 0x160 + k * 4) = eye.rows[3][k];
    changed();
    alignas(16) Round round;
    turned_as(round, head.rows[0]);
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t *const from = (const uint32_t *)&round.ways[i];
        for (uint32_t k = 0; k < 3; k++) in(view, 0x120 + i * 0x10 + k * 4) = from[k];
    }
    in(view, 0x150) = 0;
    changed();
    const uint32_t a = in(what, 0xa8), b = in(what, 0xac);
    in(self, 0x30) = b;
    in(self, 0x2c) = a;
    if (!is_the_same_view) in<void *>(camera(), 0x48) = view;
    in(what, 0x1f0) = LOOKED_FROM;
    of(0x8b6a80, what);
    in(what, 0x90) = 0;
    return true;
}

// ---- 0x993a50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Frame { float when; uint8_t unknown[0x1c]; };
void frame_kept(uint8_t *self, float time) {   // how everything stands at the time, between the frames before and after
    struct Pose {
        uint32_t room[0x50 / 4];
        Pose() { tell(0x992b60, this, 0u, 0u, 0u); }
        ~Pose() { of(0x992e60, this); }
    } pose;
    struct Bone { uint32_t unknown; void *its; uint8_t unknown8[0x3c]; uint32_t number; uint8_t unknown48[0x10]; };
    const auto mesh = [self] { return other<MESH>(self, 0xb4); };
    const auto frames = [&mesh] { return in<const Frame *>(mesh(), 0x40); };
    int32_t now = tell<int32_t>(0x988f60, mesh(), time);
    if (now == 0 && time < frames()->when) now = -1;
    for (int32_t i = 0; i < in<int32_t>(self, 0x108); i++) {
        const Bone &one = in<const Bone *>(self, 0x104)[i];
        const uint32_t bone = in(one.its, 0xc) ? one.number : 0;
        if (tell<int32_t>(0x98c7f0, &pose, bone) >= 0) continue;
        uint32_t how_before, how_after;
        const int32_t before = tell<int32_t>(0x98e4f0, self, bone, now, -1, &how_before);
        const int32_t after = tell<int32_t>(0x98e4f0, self, bone, now + 1, 1u, &how_after);
        if (before < 0 && after < 0) continue;
        const Frame *from, *to;
        float part = 1;
        if (before < 0) {
            from = to = frames() + after;
            how_before = how_after;
        } else {
            from = frames() + before;
            if (after < 0) {
                to = from;
                how_after = how_before;
            } else {
                to = frames() + after;
                if (from != to) part = (float)(((Exact)time - from->when) / ((Exact)to->when - from->when));
            }
        }
        tell(0x9933f0, &pose, bone, from, how_before, to, how_after, part);
    }
    of(0x98c880, &pose);
}
void __thiscall mesh_posed(uint8_t *self, float time) {
    g_repeats_zzzx++;
    frame_kept(self, time);
}
// ---- 0x993dd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mesh_frame_kept(uint8_t *self, float time) {
    g_repeats_zzzx++;
    tell(0x993a50, self, time);
    void *const made = room_with_nothing(0x50, 0x992b60);
    kept_anew(self + 0xd0, 0xf7ff20, made, 0x98a6e0);
    tell(0x991c30, other<MESH>(self, 0xb4), time, made);
}

// ---- 0xc72410 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall renderer_made(uint8_t *self, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    g_repeats_zzzx++;
    enum : uint32_t { MOST_LIGHTS = 4 };
    tell(0xc07350, self, a, b, c, d);
    in(self, 0) = 0xfb9530;
    in(self, 0x210) = 0xfb9524;
    of(0xc71b30, self + 0x790);
    in(self, 0xa80) = 0;   // a list with nothing in it
    in(self, 0xa8c) = 0;
    in(self, 0xa7c) = 0;
    in<void *>(self, 0xa78) = self + 0xa84;
    in<void *>(self, 0xa88) = self + 0xa78;
    in(self, 0xa84) = 0;
    in(self, 0xa90) = in(self, 0xa94) = 0;
    const uint32_t lights = in(self, 0x2f0);
    void *const drawn = in<void *>(self, 0x478);
    in(self, 0x49c) = lights < MOST_LIGHTS ? lights : (uint32_t)MOST_LIGHTS;
    tell(0xc09090, drawn, 10.0f, 10.0f, 0.1f, 0.1f);
    for (const uint32_t which : (const uint32_t[]){0x9f0u, 0x6d0u, 0x710u, 0x750u})
        for (uint32_t i = 0; i < 16; i++) in<float>(self, which + i * 4) = i % 5 == 0;
    struct Set { uint32_t where, what; };
    constexpr uint32_t ONE = 0x3f800000, NONE = 0xffffffff;   // (1.0)
    for (const Set &one : (const Set[]){{0x690, ONE}, {0x698, ONE}, {0x6a8, 1}, {0x6b0, 1}, {0x6b4, 1}, {0x6b8, 1}, {0x6c4, NONE}, {0x6c8, NONE}, {0x688, 0}, {0x694, 3}, {0x6a0, 0}, {0x6a4, 0xf}, {0x6ac, 0}, {0x6bc, 8}, {0x6c0, 0}})
        in(self, one.where) = one.what;
    for (uint32_t i = 0; i < 0x250; i += 4) in(self, 0x790 + i) = 0;
    for (uint32_t i = 0; i < 0x40; i += 4) in(self, 0xa30 + i) = 0;
    tell(0xc6fd50, self, 0u);
    in(self, 0x44c) = 0;
    void *const room = memory(0x58);
    in(self, 0x448) = room ? tell(0xbe2030, room, self) : 0;
    of(0xc061d0, self);
    return self;
}

// ---- 0x5c42b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_as_another(uint8_t *self, void *ride, uint8_t *from) {
    g_repeats_zzzx++;
    enum : uint32_t { TUNNEL = 0x12f561c };
    const auto same = [self, from](const auto &...where) { ((in(self, where) = in(from, where)), ...); };
    tell(0x84bb60, self, ride, from);
    text_shared(in<Block>(self, 0x138), in<Block>(from, 0x138));
    kept_anew(self + 0x13c, 0xf3b08c, ride, 0x560f00);
    self[0x190] = from[0x190];
    same(0x194, 0x198);
    const auto tunnel = [](uint8_t *piece) { return other<TUNNEL>(piece, 0x19c); };
    if (tunnel(from)) {
        void *const made = room_with_nothing(0x160, 0x5cf390);
        kept_anew(self + 0x19c, 0xf3f0dc, made, 0x5bff60);
        uint8_t *const its = tunnel(from);
        tell(0x5cdec0, tunnel(self), self, its);
    }
    same(0x1b8, 0x1bc, 0x1c0, 0x1c4);
    self[0x240] = from[0x240];
    tell(0x423fb0, self + 0x244, from + 0x244);
    self[0x234] = from[0x234];
    tell(0x423fb0, self + 0x238, from + 0x238);
}

// ---- 0x5ab770 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_begun_as(uint8_t *self, void *design) {
    g_repeats_zzzx++;
    enum : uint32_t { DESIGN = 0x12f4b34, IS_BUILT = 2, HAS_STATIONS = 3, BEGINS = 0x28 };
    in(self, 0x104) = IS_BUILT;
    kept_anew(self + 0xe8, 0xf30b38, design, 0x4aa760);
    const auto its = [self] { return other<DESIGN>(self, 0xe8); };
    text_shared(in<Block>(self, 0x37c), in<Block>(its(), 0xb4));
    {
        Text path;
        text_shared(in<Block>(self, 0x380), *joined(in<Block>(its(), 0xb8), &path.block, ":trr"));
    }
    kept_anew(self + 0x360, 0xf3e11c, room_with_nothing(0xe0, 0x59ca00), 0x5a3a30);
    tell(0x59e270, other<RIDE>(self, 0x360), self);
    void *const track = in<void *>(self, 0x6f4);
    in(self, 0x38c) = in(track, 0x48);
    const uint8_t version = of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, track))[1];
    self[0x3a8] = version >= HAS_STATIONS && in(track, 0x1b4);
    if (in<int32_t>(self, 0x3dc) < 0) of(0x5a1ad0, self);
    made_known(self);
    tell(0x4aa270, of<uint8_t *>(0x532f10, self) + 0x40, 0u);
    ask(self, BEGINS);
}

// ---- 0xa048f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void **__fastcall structures_made(void **self) {   // those the player has saved
    g_repeats_zzzx++;
    enum : uint32_t { LOOKS_IN = 0x34 };
    Block &folder = *(Block *)self;
    folder = no_wide_text();
    for (uint32_t i = 1; i < 4; i++) self[i] = nullptr;
    self[6] = nullptr;   // a list with nothing in it
    self[9] = nullptr;
    self[4] = &self[7];
    self[7] = nullptr;
    self[5] = nullptr;
    self[8] = &self[4];
    at<void *>(0x1341dcc) = self;
    {
        Text game, documents, most, more, whole;
        const Block &its = *of<const Block *>(0x458150, &game);
        const Block &start = *of<const Block *>(0x458130, &documents);
        text_shared(folder, *joined(*joined(*joined(start, &most.block, "\\"), &more.block, its), &whole.block, "\\Structures"));
    }
    if (void *const its = disk()) {
        const Bytes name(folder);
        ask(its, LOOKS_IN, &name);
    }
    add_letters(folder, "\\");
    of(0xa045c0, self);
    return self;
}

// ---- 0xa565d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall saved_ride_shown(uint8_t *self, void *file) {   // what a saved ride's file says of it, in its window (gone when there is none)
    g_repeats_zzzx++;
    enum : uint32_t { NUMBER = 0x158, SHARE = 0x154, FIRST = 3, WORDS = 0x12f7ecc };
    const auto read = [self] { return in<uint8_t *>(self, 0xe8); };
    if (!read()) {
        Text name(in<Block>(self, 0xe4));
        name.shared();
        in(self, 0xe8) = tell(0xa54e10, file, name.handed_over());
    }
    if (!read()) {
        deleted(self);
        return false;
    }
    uint32_t many[3];
    for (uint32_t i = 0; i < 3; i++) many[i] = tell(0xa517a0, read() + 0x14, FIRST + i);
    in(in<void *>(self, 0xfc), NUMBER) = many[0] + many[1] + many[2];
    in(in<void *>(self, 0x100), NUMBER) = many[1] + many[2];
    in(in<void *>(self, 0x104), NUMBER) = many[2];
    {
        Text its;
        text_shared(in<Block>(self, 0x10c), *tell<const Block *>(0xa561b0, read() + 0x14, &its));
    }
    const float share = of<float>(0xa51870, read() + 0x14);
    in<float>(in<void *>(self, 0x110), SHARE) = share;
    Text path;
    {
        const uint32_t which = in(read(), 0x1c);
        Text name, folder, both;
        const Block &its = *tell<const Block *>(0xa53580, read() + 0x14, &name, which);
        joined(*joined(*tell<const Block *>(0xa53a90, read(), &folder, which), &both.block, "\\"), &path.block, its);
    }
    void *shown;
    {
        const Text name(made_by(0xbcfb10, "GUI2_DatDesc"));
        shown = of<void *>(0x803040, &path, (const Text *)&name);
    }
    if (shown) {
        tell(0x63e310, in<void *>(self, 0x114), in(part_in(shown, WORDS), 0x5c));
        deleted(shown);
    }
    return true;
}

// ---- 0x9a3f10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall firework_picked(uint8_t *self, void *line) {
    g_repeats_zzzx++;
    enum : uint32_t { IS_LIT = 0xf8 };
    const auto lit = [](void *its, uint32_t is) { ask(in<void *>(in<void *>(its, 4), 0x18c), IS_LIT, is); };
    void *&picked = in<void *>(self, 0xf0);
    if (picked) lit(picked, 0);
    picked = line;
    if (!line) return;
    const int32_t which = in<int32_t>(in<void *>(line, 4), 0x194);
    lit(line, 1);
    if (which < 0 || !in(self, 0xf4)) return;
    tell(0x9a0af0, self, 1u);
    const auto its = [self, which] { return tell<uint8_t *>(0x989090, in<void *>(self, 0xf4), which); };
    uint8_t *const one = its();
    if (!one) return;
    const uint32_t shown = tell(0x9888f0, one, in(one, 0x14));
    tell(0x99a080, in<void *>(self, 0xe4), shown);
    if (!in(its(), 0x48) || !in(in<void *>(its(), 0x48), 0xcc)) return;
    Text name;   // (which nothing is done with)
    tell(0x99cc10, its(), &name);
    const auto found = [&name](const Text &mark) { return tell<int32_t>(0xbcee60, &name, &mark, 0u); };
    {
        const Text mark(wide_text("Fireworks/"));
        const int32_t where = found(mark);
        if (where != -1) {
            Text rest;
            text_shared(name.block, *part_of_text(name.block, &rest.block, mark.block->length + where, -1));
        }
    }
    const Text mark(wide_text(".frw"));
    const int32_t where = found(mark);
    if (where != -1) {
        Text rest;
        text_shared(name.block, *part_of_text(name.block, &rest.block, 0, where));
    }
}

// ---- 0xa045c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall structures_listed(uint8_t *self) {   // the names of those not known yet, and all who show them told
    g_repeats_zzzx++;
    enum : uint32_t { MORE = 0x20, ENDING = 4, CHANGED = 4 };
    int32_t &many = in<int32_t>(self, 0xc);
    bool is_any = false;
    Files files(*(const Block *)self, "*.dat");
    for (; files.more(); files.next()) {
        const auto is_new = [&files, self] {
            const FileName name(files);
            const Wide its(name.block);
            return tell<int32_t>(0xa03df0, self, &its) < 0;
        };
        if (!is_new()) continue;
        if (many >= in<int32_t>(self, 8)) tell(0x460f20, self + 4, many + (int32_t)MORE);
        const FileName whole(files), same(files);
        Text start;
        const Block &its = *tell<const Block *>(0xbd0e90, (void *)&same, &start, 0u, whole.block->length - ENDING);
        const int32_t i = many;
        many = i + 1;
        Block &to = in<Block *>(self, 4)[i];
        const Wide name(its);
        text_shared(to, name.block);
        is_any = true;
    }
    if (is_any) each_value(in<Node *>(self, 0x10), [](uint8_t *one) { ask(one, CHANGED); });
}

// ---- 0x5dfba0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Levels {   // how the rows of people stand at a piece
    uint32_t unknown;
    void *all;
    uint32_t unknown8;
    Levels() { of(0x581220, this); }
    ~Levels() {
        if (all) memory_free_aligned(all);
    }
};
void __thiscall levels_between(uint8_t *self, uint8_t *last, uint8_t *first) {   // each piece from one to the other as far on as it is
    g_repeats_zzzx++;
    if (last == first || piece_before(last) == first) return;
    const auto along = [](uint8_t *piece) { return tell<Exact>(0x5bd760, piece, 1u); };
    const float from = kept(along(last)), to = kept(along(first));
    const float each = kept(1 / ((Exact(__thiscall *)(void *, float, float))0x5dbba0)(self, from, to));
    Levels at_last, at_first;
    tell(0x5bf340, last, &at_last);
    tell(0x5bf340, first, &at_first);
    for (uint8_t *piece = piece_before(last); piece && piece != first; piece = piece_before(piece)) {
        const Exact exact = along(piece) - from;
        const float gone = kept(exact);
        Exact on;
        if (exact >= 0) on = gone;
        else if (of<uint8_t>(0x5d97a0, self)) on = (Exact)in<float>(self, 0x108) + gone;   // (round the circuit)
        else on = -1;
        const float part = kept(on * each);
        Levels its;
        ((void(__fastcall *)(const Levels *, const Levels *, float, Levels *))0x581490)(&at_last, &at_first, part, &its);
        tell(0x5bf3e0, piece, &its);
    }
}

// ---- 0x9d7b00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall firework_show_made(uint8_t *self, void ***kinds) {
    g_repeats_zzzx++;
    enum : uint32_t { FRAME = 0x13ce47c, SOUND = 0x1341344 };
    struct Row { uint32_t kind; int32_t when; Block name; uint32_t unknown; void *colour; uint8_t unknown14[0xc]; uint32_t place, looks; };
    static_assert(sizeof(Row) == 0x28);
    uint8_t *const made = (uint8_t *)room_with_nothing(0x150, 0x9905e0);
    tell(0x98d860, made, self);
    tell(0x991000, made, self + 4);
    tell(0x9887a0, made, in(self, 8));
    in(made, 0xf8) = in(self, 0xc);
    int32_t n = 0;
    for (int32_t i = 0; i < in<int32_t>(self, 0x30); i++) {
        const Row &row = in<const Row *>(self, 0x2c)[i];
        void *const kind = (*kinds)[row.kind];
        if (!kind || row.when >= in<int32_t>(kind, 0x1a0)) continue;
        of(0x9911e0, made);
        void *const one = tell<void *>(0x989090, made, n);
        const uint32_t colour = in(row.colour, 0xc);
        ++row.name->holders;   // (given for good)
        if (!(colour ? tell<uint8_t>(0x98b4c0, one, row.name, colour) : tell<uint8_t>(0x98e690, one, row.name))) {
            tell(0x991430, made, n);
            continue;
        }
        tell(0x991680, made, n, row.place);
        tell(0x9888e0, one, row.looks);
        tell(0x98b9f0, one, kind, row.when);
        n++;
    }
    if (in<int32_t>(self, 0x30) > 0) tell(0x98deb0, made, 0u);
    const auto mesh = [self] { return other<MESH>(self, 0x10); };
    if (mesh()) {
        for (int32_t i = 0; i < in<int32_t>(mesh(), 0x4c); i++) {
            uint8_t *const its = in<Reference>(in<uint8_t *>(mesh(), 0x40) + i * 0x20, 4).its<FRAME>();
            if (uint8_t *const sound = its ? part_in(its, SOUND) : nullptr) tell(0x98fd00, sound, kinds);
        }
        tell(0x9d7a50, made, mesh());
    }
    made_known(made);
    return made;
}

// ---- 0x81f120 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t apart(int32_t a, int32_t b) { return a > b ? a - b : b - a; }
void __thiscall middle_found(uint8_t *self, bool is_changed, int32_t instead) {   // the square nearest the middle of all, or another as near
    g_repeats_zzzx++;
    enum : uint32_t { SQUARE = 0x130b540 };
    const auto square = [self](int32_t i) { return one_of(self, 0x48, i).its<SQUARE>(); };
    const auto many = [self] { return in<int32_t>(self, 0x6c); };
    float x = 0, y = 0;
    for (int32_t i = 0; i < many(); i++) {
        x = kept((Exact)square(i)[0xf8] + x);
        y = kept((Exact)square(i)[0xf9] + y);
    }
    const int32_t middle_x = whole(x) / many(), middle_y = whole(y) / many();
    const auto off = [middle_x, middle_y](const uint8_t *its) { return (int32_t)(apart(middle_y, its[0xf9]) + apart(middle_x, its[0xf8])); };
    int32_t &middle = in<int32_t>(self, 0x88);
    int32_t best = -1, least = 0;
    for (int32_t i = 0; i < many(); i++) {
        const int32_t its = off(square(i));
        if (best != -1 && least <= its) continue;
        best = i;
        least = its;
    }
    if (best != -1) middle = best;
    if (!is_changed || instead == -1) return;
    const int32_t its = off(square(middle));
    if (its > off(square(instead))) middle = instead;
}

// ---- 0x5e7240 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Course {   // the pieces that are to come one after another
    struct Row { uint8_t unknown[8]; struct Piece { uint8_t unknown, flags, unknown2[6]; } piece; };
    int32_t many;
    Row *rows;
};
uint8_t *__thiscall course_laid(uint8_t *self, const Course *course, uint8_t *from) {   // the first of the new pieces, or the last there when it cannot be
    g_repeats_zzzx++;
    enum : uint32_t { IS_TURNED = 4 };
    if (course->many <= 0) return from;
    struct Kinds {
        void **all = nullptr;
        uint32_t room = 0;
        explicit Kinds(int32_t many) { tell(0x5d3c50, this, many); }
        ~Kinds() {
            if (all) memory_free_aligned(all);
        }
    } kinds(course->many);
    const auto ride = [self] { return other<RIDE>(self, 0x50); };
    for (int32_t i = 0; i < course->many; i++)
        for (int32_t k = 0;; k++) {
            if (k >= of<int32_t>(0x59b200, ride())) return from;
            void *const kind = tell<void *>(0x59a550, ride(), k);
            if (!of<uint8_t>(0x5bf240, kind, &course->rows[i].piece)) continue;
            kinds.all[i] = kind;
            break;
        }
    uint8_t *first = nullptr, *piece = from;
    for (int32_t i = 0; i < course->many && piece; i++) {
        const Course::Row::Piece &wanted = course->rows[i].piece;
        const bool is_first = piece == from;
        if (!tell<uint8_t>(0x5c1dd0, piece, &wanted)) {
            struct { uint32_t a, b, c, d; } as;
            const bool is_other = (wanted.flags & IS_TURNED ? 1 : 0) ^ piece[0x190];
            as.a = in(piece, 0x1b8);
            as.b = of(0x5c0120, piece);
            as.c = in(piece, 0x198);
            as.d = in(piece, 0x1bc);
            piece = tell<uint8_t *>(0x5e6910, self, kinds.all[i], piece, &as);
            if (is_other) of(0x5c6160, piece);
        }
        if (is_first) first = piece;
        piece = piece_before(piece);
    }
    return first;
}

// ---- 0xb3e540 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_ended(uint8_t *self) {
    g_repeats_zzzx++;
    static const uint32_t TABLES[][2] = {{0, 0xf9940c}, {4, 0xf99408}, {0xb0, 0xf993ec}, {0xb8, 0xf993cc}, {0xc0, 0xf993c8}, {0xc4, 0xf993c4}, {0xd4, 0xf993a8}};
    tables_set(self, TABLES);
    tell(0xb6f5e0, at<void *>(0x13ceee8), self);
    const auto house = [self] { return other<0x13cea98>(self, 0x114); };
    if (house()) of(0xb54910, house());
    deleted(in<void *>(self, 0x1fc));
    in(self, 0x1fc) = 0;
    for (Node *one = in<Node *>(self, 0x1d4), *next; one && one->next; one = next) {   // what it is to do by name: {name, 8 a reference}
        next = one->next;
        unlink(one);
        if (uint8_t *const its = (uint8_t *)one->value) {
            in(its, 8) = 0xf26ae0;
            forget(its + 8);
            let_go(in<Block>(its, 0));
            memory_free(its);
        }
        memory_free(one);
    }
    of(0xb45bb0, self);
    reference_gone(self, 0x238);
    of(0x4c2370, self + 0x200);
    for (const uint32_t which : (const uint32_t[]){0x1b0u, 0x194u, 0x170u, 0x114u}) reference_gone(self, which);
    for (const uint32_t which : (const uint32_t[]){0x10cu, 0x108u, 0x104u}) let_go(in<Block>(self, which));
    in(self, 0xd4) = 0xf99150;
    of(0x443fe0, self + 0xc4);
    of(0x4749e0, self + 0xb0);
    of(0xb46ef0, self);
}

// ---- 0x762f60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spray { uint32_t many; float spread, high, below, speed; };
void is_sick(uint8_t *self, const Spray &its) {   // (what comes out goes with the mouth)
    alignas(16) const float from[4] = {0, its.high, 0};
    void *const effect = tell<void *>(0x950e10, at<void *>(0x133a380), its.many, 0.15f, 0.5f, its.spread, 0.1f, 1.0f, 1.0f, 0u, 0.5f, from, its.speed, its.below, 0u, 0.15f, 2e30f, 0u, 0u);
    void *const room = memory(0x40);
    void *const made = room ? tell<void *>(0x9d5de0, room, self, 1.0f, 0u, effect, at(0xfc36a8)) : nullptr;
    tell(0x9d5cb0, at<void *>(0x13417d0), made);
}
void __thiscall feels_sicker(uint8_t *self, int32_t how) {
    g_repeats_zzzx++;
    enum : int32_t { DONE = 3, MOST = 4 };
    enum : uint32_t { CAN = 0xcc, DOES = 0xe0, IS_SICK = 0x34, SICK_FACE = 0xbf, CARRIES = 0x130694c, AROUND = 0x60 };
    int32_t &now = in<int32_t>(self, 0x504);
    tell(0x7cc440, self, 1.0f);
    if (how == now || now >= DONE) return;
    const auto hands = [self] { return other<CARRIES>(self, 0x31c); };
    if (tell<uint8_t>(0x783780, hands(), 1u, (uint32_t)AROUND, (uint32_t)AROUND)) return;
    const int32_t was = now;
    now = was > how ? was : how < MOST ? how : MOST;
    if (how != MOST || !ask<uint8_t>(self, CAN, (uint32_t)IS_SICK)) return;
    if (chance() < 0.4f) {
        is_sick(self, {0xf, 0.2f, 3, 1.4f, 6});
        is_sick(self, {5, 0.4f, 2, 0.5f, 4});
        now = DONE;
        call_in_place(in(*(void **)self, DOES), self, 0x2c, [](uint8_t *area, void *) {
            of(0x42e030, area + 0x18);
            of(0x42e030, area + 4);
            in(area, 0) = SICK_FACE;
        }, nullptr);
        return;
    }
    if (chance() < 0.3f && of<uint8_t>(0x786340, hands())) {
        now = was;
        return;
    }
    of(0x75e0d0, self);
    now = MOST;
}

// ---- 0x438f70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall startup_read(uint8_t *self) {   // what was asked for by the file, or the usual
    g_repeats_zzzx++;
    enum : uint32_t { MENU = 1, INTRO = 0x11, PARK = 0x13, SOUNDS = 0x16, NO_SOUNDS = 0x17, DEMO = 6 };
    const auto folder = (const char *(__cdecl *)())0xc03a80;
    const auto steps = [] { return singleton(0x440fd0); };
    const auto step = [&steps](uint32_t which, uint32_t is) { tell(0x440bf0, steps(), which, is); };
    const auto is_demo = [] { return at(0x10edac0) != 0; };
    uint32_t reader = 0xf285a0;
    Listing found("startup.dat", folder);
    Files &files = found.files();
    bool is_there;
    while ((is_there = files.more()) && files.is_folder()) files.next();
    if (is_there) {
        of(0x440e70, steps());
        {
            const FileName name(files);
            Text path;
            const Wide its(*((const Block *(__fastcall *)(Text *, const char *, const Text *))0x438960)(&path, folder(), &name));
            tell(0x7faf90, &reader, &its);
        }
        step(INTRO, 1);
        uint32_t &first = in(self, 0x58);
        first = is_demo() ? DEMO : MENU;
        step(first, 1);
        step(PARK, 1);
        step(SOUNDS, 0);
        return;
    }
    of(0x7fafb0, &reader);
    step(INTRO, 1);
    if (!is_demo()) {
        step(MENU, 1);
        step(NO_SOUNDS, 0);
        return;
    }
    step(DEMO, 1);
    step(SOUNDS, 0);
    void *const research = at<void *>(0x134297c);
    of(0xa5c1a0, research ? research : singleton(0xa5de40));
    of(0x985050, singleton(0x4366e0));
}

// ---- 0xcaf330 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall path_of_file(uint8_t *self, Block *to, const Text *file) {   // the archive it is in, and where that is; else nothing
    g_repeats_zzzx++;
    Text path(no_text_in_bytes());
    for (const uint32_t which : (const uint32_t[]){0x60u, 0x5cu}) {
        void *const all = in<void *>(self, which);
        if (!all) continue;
        {
            Text its;
            text_shared(path.block, *tell<const Block *>(0xc3d0e0, all, &its, file));
        }
        if (!path.block->length) continue;
        Text start;
        tell(0x7fbff0, tell<void *>(0x403e10, &path, &start, " in "), to, self + 0x24);
        return to;
    }
    *to = path.shared();
    return to;
}

// ---- 0xab4f90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall tile_given_over(uint8_t *self, uint8_t *to) {
    g_repeats_zzzx++;
    enum : uint32_t { WALL = 0x13cde74, WALLS = 4 };
    for (const Node *one; (one = in<const Node *>(self, 0x1c4)) && one->next;) tell(0xa97f70, one->value, to);   // (each leaves the list)
    in(to, 0x210) = in(self, 0x210);
    in(self, 0x210) = 0;
    for (uint32_t i = 0; i < WALLS; i++) {
        const uint32_t offset = 0x214 + i * sizeof(Reference);
        Reference &mine = reference(self, offset);
        tell(0xa7b900, to + offset, &mine);
        if (!mine.its<WALL>()) continue;
        tell(0xa7e700, mine.its<WALL>(), to);
        mine.let_go();
    }
}

// ---- 0x7c8870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void own_name_put(Block &says, const uint16_t *name) {
    const Text mark(wide_text("%ME%")), its(wide_or_none(name));
    put_in(says, its, mark.block);   // (the mark is put where the name was)
}
void __fastcall person_thought_named(uint8_t *self) {
    g_repeats_zzzx++;
    if (void *const who = in<void *>(self, 0x200)) own_name_put(in<Block>(self, 0x1b0), in<const uint16_t *>(who, 8));
}
// ---- 0x4c0c90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_thought_named(uint8_t *self) {
    g_repeats_zzzx++;
    if (void *const what = in<void *>(self, 0xa8)) own_name_put(in<Block>(self, 0x6c), in<const uint16_t *>(what, 4));
}

// ---- 0xabb3c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pool_tile_shown(uint8_t *self, uint8_t how, uint8_t is_lit) {
    g_repeats_zzzx++;
    enum : uint32_t { TILE = 0x13ce028, TAKES_UP = 0x1c, SHOWN = 0x18, SET = 0x10, AS_IT_WAS = 0, SEEN_THROUGH = 2, SIDES = 0xf };
    const auto looks = [](void *its, uint32_t as) { tell(0x82fc00, its, as); };
    self[0xe8] = 1;
    tell(0xab5e10, self + 0x108, 0u);
    tell(0xaafc00, self, in(self, 0x128), in(self, 0x12c));
    bool is_moved = false;
    if (self[0x20c]) {
        of(0xaba180, self);
        self[0x20d] = 1;
        is_moved = true;
    }
    each_value(in<Node *>(self, 0x1c4), [self, looks](uint8_t *one) {
        const auto its = [one] { return of<void *>(0x833850, one); };
        if (tell<uint8_t>(0xa972c0, one, self, in(one, 0x7c))) looks(its(), AS_IT_WAS);
        else if (at<uint8_t *>(0x13cdfe4)[0x2c]) looks(its(), SEEN_THROUGH);
        else of(0x82bdd0, its());
    });
    if (how != self[0x48]) self[0x20d] = 1;
    if (self[0x20d]) {
        uint8_t *const square = self + 0x40;
        ask(square, SHOWN);
        ask(square, SET, 0u, self + 0x1b4);
        const int32_t nothing = 0, high = in<int32_t>(self, 0x134) - in<int32_t>(self, 0x138);
        int32_t taken[6];
        of(0x843900, taken);
        ask(square, TAKES_UP, taken);
        int32_t x = taken[0], y = taken[1];
        if (is_moved) {
            x += in<int32_t>(self, 0x128);
            y += in<int32_t>(self, 0x12c);
        }
        const uint32_t picture = of(0xaad7f0, self);
        tell(0x843d60, square, how, x, y, &high, &nothing, 0u, (uint32_t)SIDES, picture, 0u, 0u, 0u);
        const bool is_known = self[0x144];
        self[0x20d] = 0;
        if (!is_known) {   // how high the ground was
            struct Ground { float corners[4]; uint8_t unknown10[4]; const float *own; };
            void *const land = singleton(0x40a090);
            made_known(land);
            uint8_t *const all = in<uint8_t *>(land, 0x54);
            const Ground &ground = in<const Ground *>(all, 0x24)[all[4] * self[0x12c] + in(self, 0x128)];
            for (int32_t i = 0; i < 4; i++) in<float>(self, 0x148 + i * 4) = (ground.own ? ground.own : ground.corners)[i];
            self[0x144] = 1;
        }
    }
    if (is_lit == self[0x20f]) return;
    self[0x20f] = is_lit;
    for (uint8_t *tile = other<TILE>(self, 0x198); tile; tile = other<TILE>(tile, 0x150)) looks(design_of(tile), is_lit ? SEEN_THROUGH : AS_IT_WAS);
}

// ---- 0x752130 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall group_named(void *self, void *who) {   // everyone in the group has their name over them
    g_repeats_zzzx++;
    enum : uint32_t { NAMED = 0x90 };
    uint8_t *const group = of<uint8_t *>(0x741fb0, who);
    if (!group) return;
    for (int32_t i = 0; i < in<int32_t>(group, 0x48); i++) {
        uint8_t *const one = tell<uint8_t *>(0x773710, group, i);
        alignas(16) const Way where = above(one);
        Text says;
        tell(0x7c8700, one, &says);
        {
            Text name;
            const Block &its = *ask<const Block *>(one, NAMED, &name);
            const Text start(wide_text("\n"));
            Text line;
            const Block &whole_line = *joined(start.block, &line.block, its);
            add_text(says.block, whole_line->wide, whole_line->length);
        }
        tell(0x751db0, self, &where, says.shared());
    }
}

// ---- 0xcef460 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall name_found(uint8_t *self, const Block *name, int32_t which) {   // the one that has it in its name, after `which` others
    g_repeats_zzzx++;
    struct Plain : Text { explicit Plain(const Block *of_it) { ((void *(__stdcall *)(Text *, const Block *))0xcef120)(this, of_it); } };   // (as it is compared)
    const Plain wanted(name);
    for (int32_t i = 0; i < in<int32_t>(self, 0x2c); i++) {
        const auto plain = [self, i]() -> Block {
            const char *const letters = in<const char **>(self, 0x34)[i];
            const Text its(letters ? wide_text(letters) : no_wide_text());
            return Plain(&its.block).handed_over();
        };
        const Text its(plain());
        if (tell<int32_t>(0xbcee60, (void *)&its, &wanted, 0u) == -1) continue;
        if (which <= 0) return i;
        which--;
    }
    return -1;
}

// ---- 0x9c5a80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall particles_with(uint8_t *self, void *group) {
    g_repeats_zzzx++;
    void *const was = other<0x1341524>(self, 0x18);
    kept_anew(self + 0x18, 0xf83f00, group, 0x9bd8f0);
    of(0x9c60a0, group);
    if (was) of(0x9c7310, was);
}

// ---- 0xae6780 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall photos_loaded(uint8_t *self) {
    g_repeats_zzzx++;
    enum : uint32_t { PHOTO = 0x13ce570 };
    const auto all = [] { return at<void *>(0x13ce548); };
    tell(0xae4fe0, self + 0x40, in(self, 0x4c));
    for (int32_t i = 0; i < in<int32_t>(self, 0x44); i++) {
        const auto photo = [self, i] { return one_of(self, 0x40, i).its<PHOTO>(); };
        const auto name = [self, i] { return in<Block *>(self, 0x48) + i; };
        if (!photo()) {
            void *const made = tell<void *>(0xae5400, all(), name());
            kept_anew<true>((uint8_t *)&one_of(self, 0x40, i), 0xf956f4, made, 0xae1620);
        }
        if (!photo()) continue;
        ++in(photo(), 0x78);
        tell(0xae50f0, all(), photo(), name());
    }
}

// ---- 0x43e790 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall pictures_found(uint8_t *self, Block folder, bool is_anew) {   // (the text is its own)
    g_repeats_zzzx++;
    enum : uint32_t { KINDS = 4, MIXED = 2, TEXT_ENDED = 0x4012e0 };
    const Text where(folder);
    Block kinds[KINDS];
    static const char *const NAMES[KINDS] = {"*.BMP", "*.JPG", "*.PNG", "*.TGA"};
    for (uint32_t i = 0; i < KINDS; i++) kinds[i] = wide_text(NAMES[i]);
    if (is_anew) of(0x43b030, self);
    for (const Block &kind : kinds)
        Listing(kind, where.block).each([self, &where](Files &files) {
            const FileName name(files);
            Text start;
            Block path;
            joined_bytes(*joined(where.block, &start.block, "\\"), &path, name.block);
            tell(0x438e90, self, path);
        });
    const int32_t &many = in<int32_t>(self, 0x28);
    if (in(self, 0x3c) == MIXED)
        for (int32_t i = 0; i < many; i++) {
            const int32_t with = singleton<int32_t>(0x4751e0) % many;
            uint32_t *const its = in<uint32_t *>(self, 0x24);
            const uint32_t one = its[i];
            its[i] = its[with];
            its[with] = one;
        }
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(kinds, sizeof(Block), KINDS, TEXT_ENDED);
}

// ---- 0x4b00a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t __thiscall track_waits(uint8_t *self, uint32_t which) {   // how long until it can go on
    g_repeats_zzzx++;
    enum : uint32_t { NEVER_WAITS = 0x10, HAS_THINGS = 0x4000, GOES_ON = 0x400, STANDS = 0x19, SOON = 3 };
    if (in(in<void *>(self, 0xa8), 0x30) & NEVER_WAITS) return 0;
    const uint32_t flags = in(self, 0xe4);
    if (flags & HAS_THINGS) {
        if (in(in<void *>(self, 0x294), 4) == STANDS) tell(0x4acf80, self, which, (uint32_t)STANDS);
        return tell(0x4afdd0, self, which, (uint32_t)SOON);
    }
    if (!(flags & GOES_ON)) return SOON;
    uint8_t *const moves = of<uint8_t *>(0x846ae0, piece_of(self, 0x3ac) + 0x40);
    return in(moves, 0x98) + 4 + in(moves, 0xa0) + in(moves, 0xb0) + in(self, 0x3d8);
}

// ---- 0x57ce30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_buttons_shown(uint8_t *self, bool is_anew) {
    g_repeats_zzzx++;
    enum : uint32_t { IS_HIDDEN = 0x400000, SHOWS = 0x108, HIDES = 0x10c };
    const auto ride = [self] { return in<void *>(self, 0xf8); };
    if (ride() && !of(0x5a1a10, ride())) {
        for (const uint32_t which : (const uint32_t[]){0x12cu, 0x118u, 0x114u, 0x110u, 0x10cu}) of(0x6b0990, in<void *>(self, which));
        return;
    }
    const auto each = [&](uint32_t offset, uint32_t asked, auto change) {   // (`asked`: whether it can be, and what it says)
        const auto button = [self, offset] { return in<uint8_t *>(self, offset); };
        if (!button() || !ride()) return;
        Text says(no_wide_text());
        const uint8_t is = ask<uint8_t>(ride(), asked, &says);
        const uint8_t was = !(in(button(), 0x94) & IS_HIDDEN);
        if (was != is || is_anew) change(button, is, says);
    };
    each(0x12c, 0x17c, [](auto button, bool is, Text &says) {
        uint32_t &flags = in(button(), 0x94);
        if (is) flags &= ~IS_HIDDEN;
        else flags |= IS_HIDDEN;
        in<float>(button(), 0xc4) = is ? 1 : 0.5f;
        tell(0x67a8c0, button(), is ? 1.5f : 1.0f);
        if (!is) text_shared(in<Block>(button(), 0x124), says.block);   // (why it cannot be)
    });
    const auto shown = [](auto button, bool is, Text &says) {
        ask(button(), is ? SHOWS : HIDES);
        if (!is) tell(0x6ae070, button(), &says);
    };
    each(0x110, 0x180, shown);
    each(0x118, 0x184, shown);
}

// ---- 0x5f1fd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall is_way_clear(uint8_t *self, uint8_t *train, float to, float need) {   // for as far as it needs, before the train ahead or on the lines after
    g_repeats_zzzx++;
    enum : int32_t { SAME_LINE = -2, FROM_THE_LAST = 0, ANY_LINE = 1, FIRST_AFTER = 2 };
    const float where = in<float>(train, 0x128);
    const int32_t kind = in<int32_t>(train, 0x11c);
    if (void *const ahead = of<void *>(0x5eb8f0, train)) return (Exact)in<float>(ahead, 0x128) - in<float>(train, 0x128) >= need;
    const Exact left = (Exact)to - where;
    if (left >= need) return true;
    const float rest = kept((Exact)need - left);
    const auto is_clear = [rest](void *line, int32_t which) { return tell<uint8_t>(0x5f19c0, line, which, rest) != 0; };
    if (kind == SAME_LINE) return is_clear(self, 1);
    if (kind == FROM_THE_LAST) {
        uint8_t *const before = piece_before(other<PIECE>(self, 0x80));
        return !before || is_clear(of<void *>(0x5c6c80, before), 1);
    }
    const int32_t &lines = in<int32_t>(self, 0xa0);
    if (kind != ANY_LINE || lines <= FIRST_AFTER) return is_clear(self, 0);
    for (int32_t i = FIRST_AFTER; i < lines; i++)
        if (!is_clear(self, i)) return false;
    return true;
}

// ---- 0xa7c510 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall pool_written(void *self, Block name) {   // (the text is its own)
    g_repeats_zzzx++;
    const Text path(name);
    const auto which = [self] { return in(of<void *>(0xa7c3e0, self), 0x13c); };
    const auto pools = [] { return at<void *>(0x13cdfe4); };
    {
        const uint32_t its = which();
        tell(0xa9ef10, pools(), its);
    }
    of(0xaa1ec0, pools());
    struct Saved {
        uint32_t room[0xa8 / 4];
        Saved() { tell(0xa8f6f0, this, 0u, 0u, 0u); }
        ~Saved() {
            of(0xa902a0, this);
            of(0xa902e0, this);
        }
    } saved;
    const uint32_t its = which();
    tell(0xa8fcb0, &saved, tell(0xaa0250, pools(), its));
    return (uint8_t)call_in_place(0x804d50, (void *)&path, 0x14, [](uint8_t *area, void *what) { in_place::reference_to((uint32_t *)area, what); }, &saved);
}

// ---- 0x472000 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall photo_named(uint8_t *self, Block *to) {   // who is in it, and where it was taken
    g_repeats_zzzx++;
    const auto is_nothing = [](Text &text) { return ((uint8_t(__stdcall *)(Block))0x401310)(text.shared()) != 0; };
    const auto now = [](Text &text, const char *other) {
        let_go(text.block);
        text.block = wide_text(other);
    };
    Text who(in<Block>(of<void *>(0x772c00, in<void *>(self, 0x1d0)), 0x40));
    who.shared();
    if (is_nothing(who)) now(who, "Custom group");
    void *const spot = in<void *>(self, 0x1d4);
    if (!spot) {
        *to = who.shared();
        return to;
    }
    Text where;
    tell(0x8b1330, spot, &where);
    if (is_nothing(where)) now(who, "photo spot");
    Text both;
    joined(*joined(who.block, &both.block, " at "), to, where.block);
    return to;
}

// ---- 0x77dec0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall group_pays(uint8_t *self) {   // everyone in or nobody: who has less has it from the rest
    g_repeats_zzzx++;
    enum : uint32_t { CARRIES = 0x130694c, FOR_THE_PARK = 4 };
    void *const now = at<void *>(0x1306194);
    void *const ticket = now ? now : singleton(0x708520);
    uint8_t *const park = the_park();
    const int32_t &many = in<int32_t>(self, 0x48);
    const int32_t costs = in<int32_t>(park, 0x114);
    const Holders all = members(self);
    const auto hands = [](uint8_t *member) { return other<CARRIES>(member, 0x31c); };
    const auto has_one = [&](uint8_t *member) { return tell<uint8_t>(0x784840, hands(member), ticket) != 0; };
    int32_t needed = 0, money = 0, lent = 0;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const member = part_of(all[i], MEMBER);
        const int32_t its = in<int32_t>(member, 0x44c);
        money += its;
        if (has_one(member)) continue;
        needed += costs;
        lent += costs - its > 0 ? costs - its : 0;
    }
    if (needed > money) return false;
    for (int32_t i = 0; i < many; i++) {
        uint8_t *const member = part_of(all[i], MEMBER);
        if (has_one(member)) {
            tell(0x784970, hands(member), ticket);
            continue;
        }
        tell(0x6bce00, park, -in<int32_t>(park, 0x114), (uint32_t)FOR_THE_PARK, 0u, 0u);
        const int32_t its = in<int32_t>(member, 0x44c);
        tell(0x758590, member + 0x44c, costs > its ? its : costs, 0u);
    }
    if (lent) tell(0x774f30, self, lent, 0u);
    return true;
}

// ---- 0xb94080 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall shelters_made(uint8_t *self) {
    g_repeats_zzzx++;
    enum : uint32_t { ENDED_BY = 0xb92c80 };
    static const uint32_t TABLES[][2] = {{0, 0xf9c7dc}, {4, 0xf9c7ec}, {8, 0xf9c7d8}};
    tables_set(self, TABLES);
    tell(0xbe79b0, self + 0xc, (uint32_t)ENDED_BY, 0u);
    in<Block>(self, 0x18) = no_wide_text();
    tell(0xbe79b0, self + 0x1c, (uint32_t)ENDED_BY, 0u);
    const char *const folder = singleton<const char *>(0xc03a80);
    const Text start(folder ? wide_text(folder) : no_wide_text());
    Text path;
    tell(0xb936d0, self, joined(start.block, &path.block, "Enclosures\\Shelters"));
    return self;
}

// ---- 0x535610 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_looks_changed(uint8_t *self, void *looks, uint32_t how) {   // (a part of the train, 0x1a8 in)
    g_repeats_zzzx++;
    enum : uint32_t { MANY = 0x138, CARS = 0x12f5338, CAR_SIZE = 0xe0, CHANGES = 4 };
    struct Change { uint8_t is, from, to; };
    static const Change WHILE_IT_GOES[4] = {{1, 0, 1}, {1, 1, 2}, {}, {1, 3, 1}}, OTHERWISE[4] = {{}, {1, 1, 3}, {1, 2, 3}, {1, 3, 0}};
    const auto changed = [looks, how](uint32_t shown_by, uint8_t *car, float left) {
        const auto its = [shown_by, car] { return of<uint8_t *>(shown_by, car); };
        if (!its() || in<void *>(design_of(its()), 0x84) != looks) return;
        ask(design_of(its()) + 0x68, CHANGES, looks, how);
        if (how > 3) return;
        const Change &change = (left > 0 ? WHILE_IT_GOES : OTHERWISE)[how];
        if (change.is) tell(0x869950, looks, (uint32_t)change.from, (uint32_t)change.to);
    };
    for (int32_t i = 0; i < ask<int32_t>(self - 0x1a8, MANY); i++) {
        uint8_t *const car = in<uint8_t *>(other<CARS>(self, 0x5c), 0x40) + i * CAR_SIZE;
        changed(0x558f80, car, in<float>(car, 0x68));
        changed(0x559040, car, in<float>(car, 0x6c));
    }
}

// ---- 0x519b30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_begun(uint8_t *self, uint8_t *design, uint32_t a, void *whose, uint32_t b, uint32_t c) {
    g_repeats_zzzx++;
    enum : uint32_t { HAS_MORE = 3 };
    tell(0x508280, self, self, -1);
    in(self, 0x164) = a;
    in<void *>(self, 0x414) = design;
    kept_anew(self + 0x168, 0xf36f64, whose, 0x510800);
    in(self, 0x184) = b;
    in(self, 0x188) = c;
    const bool is_second = in(of<void *>(0x510d30, self), 0x290) != 0;
    const auto kind = [self] { return in<uint8_t *>(self, 0x414); };
    const auto shape = [&] {
        uint8_t *const its = kind();
        if (const uint32_t one = in(its, is_second ? 0x128 : 0xc)) return one;
        return its[9] >= HAS_MORE ? in(its, 0x13c) : 0;
    };
    if (!shape()) {
        Text message;
        {
            const Text start(wide_text("missing .shp for car "));
            joined(start.block, &message.block, *(const char **)kind());
        }
        const Text title(wide_text("no .shp for car"));
        complain(title, message);
    }
    of(0x519540, self);
    made_known(self);
    of(0x5173d0, self);
    const auto moves_as = [&](uint32_t now_at, uint32_t was_at) {   // (the same for all, when that is asked for)
        const auto looks = [self] { return in<void *>(self, 0x42c); };
        if (!looks()) return;
        const auto begun = [&](int32_t how) {
            tell(0x869890, looks(), how, 1u);
            tell(0x860530, looks(), self + 0x160);
        };
        if (const int32_t all = at<int32_t>(0x10ee438); all >= 0) {
            begun(all);
            return;
        }
        const int32_t now = in<int32_t>(kind(), now_at), was = in<int32_t>(self, was_at);
        if (now < 0) {
            if (was >= 0) tell(0x865610, looks(), was);
        } else if (was < 0) begun(now);
        else tell(0x869950, looks(), was, now);
        in<int32_t>(self, was_at) = now;
    };
    moves_as(0x78, 0x394);
    moves_as(0x68, 0x390);
    const auto animal = [self] { return in<void *>(self, 0x404); };
    if (!animal()) return;
    const float some = chance();
    if (!animal()) return;
    tell(0x510f90, self, some);
    tell(0x50d2b0, self, some);
    tell(0x50c290, self + 0x3e0, some);
    of(0xb83510, animal());
}

// ---- 0xb30090 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall animal_looked_for_done(uint8_t *self) {
    g_repeats_zzzx++;
    enum : uint32_t { FENCE = 0x13d01dc, WALKS = 3 };
    uint8_t *const animal = of<uint8_t *>(0xb7a5a0, self);
    const auto place = [animal](uint32_t which) { return in(of<void *>(0xb448b0, animal), which); };
    const uint32_t y = place(0x38), x = place(0x30);
    void *const land = singleton(0x40a090);
    made_known(land);
    uint8_t is_water, is_steep;
    tell(0x8bcc90, in<void *>(land, 0x54), x, y, &is_steep, &is_water);
    singleton(0x491140);
    animal[0xae] = 0;
    uint32_t &state = in(self, 0x7c);
    if (state == WALKS)
        if (uint8_t *const way = of<uint8_t *>(0xb7a600, self)) way[0x1c] = 0;
    const auto fence = [self] { return other<FENCE>(self, 0x80); };
    if (fence()) tell(0xb8be80, fence(), animal);
    reference(self, 0x80).let_go();
    state = 0;
    reference(self, 0x110).let_go();
}

// ---- 0x83c290 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall firework_ended(uint8_t *self) {
    g_repeats_zzzx++;
    static const uint32_t TABLES[][2] = {{0, 0xf77258}, {4, 0xf77244}, {0x120, 0xf77368}, {0x148, 0xf77370}, {0x150, 0xf7723c}};
    tables_set(self, TABLES);
    of(0x83a7b0, self);
    const int32_t sound = in<int32_t>(self, 0x180);
    if (sound != -1) tell(0x87c330, singleton(0x87c930), sound);
    if (has_object(self + 0x15c)) {
        in(self, 0x16c) = 0;
        of(0x880f60, part_of(self + 0x15c, DISPLAY));
        reference(self, 0x158).let_go();
    }
    at(0x130b62c) = 0;
    deleted(in<void *>(self, 0x2cc));
    const auto all = [] { return at<void *>(0x1313c60); };
    if (!all()) {
        room_with_nothing(0x88, 0x8dd190);
        made_known(all());
    }
    of(0x8dd710, all());
    reference_gone(self, 0x2b8);
    reference_gone(self, 0x2a4);
    for (const uint32_t which : (const uint32_t[]){0x260u, 0x21cu}) {
        in(self, which) = 0xf264b0;
        of(0xbd36c0, self + which);
    }
    reference_gone(self, 0x1ec);
    reference_gone(self, 0x158);
    of(0xcd2b50, self + 0x148);
    of(0x4882d0, self + 0x120);
    of(0x5f7b70, self);
}

// ---- 0x61b970 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall named_button_made(uint8_t *button, uint32_t does, const Block *name) {   // (it says what its name is the name of)
    g_repeats_zzzx++;
    ((void(__fastcall *)(void *, uint32_t, const Block *))0x61b7a0)(button, does, name);
    const Bytes its(*name);
    const GameTextRef found((const Text &)its);
    const Text says(words_of(found));
    tell(0x67b4f0, button, &says);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa993d0[] = {0x6a, 0xff, 0x68, 0x68, 0x63, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::PoolPieceEnded", 0xa993d0, first_0xa993d0, (&pool_piece_ended), &g_repeats_zzzx);
static const uint8_t first_0x744a90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xee, 0xe4, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZX::NamesRead", 0x744a90, first_0x744a90, (&names_read), &g_repeats_zzzx);
static const uint8_t first_0xaaf680[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x40, 0x01, 0x00, 0x00, 0xf6, 0xc4, 0x03, 0x0f, 0x84};
REWRITE("RepeatsZZZX::PoolEdgesFound", 0xaaf680, first_0xaaf680, (&pool_edges_found), &g_repeats_zzzx);
static const uint8_t first_0x5114b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xa4, 0x00, 0x00, 0x00, 0x8b, 0x81};
REWRITE("RepeatsZZZX::CarSoundsPlaced", 0x5114b0, first_0x5114b0, (&car_sounds_placed), &g_repeats_zzzx);
static const uint8_t first_0x7cd380[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xab, 0x81, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZX::PersonShown", 0x7cd380, first_0x7cd380, (&person_shown), &g_repeats_zzzx);
static const uint8_t first_0x8ffc90[] = {0x6a, 0xff, 0x68, 0x73, 0x8e, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::WaterViewMade", 0x8ffc90, first_0x8ffc90, (&water_view_made), &g_repeats_zzzx);
static const uint8_t first_0x59c270[] = {0x6a, 0xff, 0x68, 0x5b, 0x23, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::TrainsPutOn", 0x59c270, first_0x59c270, (&trains_put_on), &g_repeats_zzzx);
static const uint8_t first_0x539c40[] = {0x6a, 0xff, 0x68, 0x9a, 0xb7, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::TrackRideEnded", 0x539c40, first_0x539c40, (&track_ride_ended), &g_repeats_zzzx);
static const uint8_t first_0x5e40d0[] = {0x51, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xe8, 0x00, 0x00, 0x00, 0x33, 0xdb};
REWRITE("RepeatsZZZX::LineMovedOn", 0x5e40d0, first_0x5e40d0, (&line_moved_on), &g_repeats_zzzx);
static const uint8_t first_0x771f90[] = {0x51, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x14, 0x33, 0xdb, 0x3b, 0xc3, 0x89, 0x5c};
REWRITE("RepeatsZZZX::MembersTold", 0x771f90, first_0x771f90, (&members_told), &g_repeats_zzzx);
static const uint8_t first_0xa2de90[] = {0x6a, 0xff, 0x68, 0x31, 0xc9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::ProfitLineShown", 0xa2de90, first_0xa2de90, (&profit_line_shown), &g_repeats_zzzx);
static const uint8_t first_0xaaf900[] = {0x83, 0xec, 0x14, 0x56, 0x8b, 0xf1, 0x8b, 0x86, 0x20, 0x01, 0x00, 0x00, 0x85, 0xc0};
REWRITE("RepeatsZZZX::PoolCornersShown", 0xaaf900, first_0xaaf900, (&pool_corners_shown), &g_repeats_zzzx);
static const uint8_t first_0x563a30[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x54, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZX::CarLetGoOf", 0x563a30, first_0x563a30, (&car_let_go_of), &g_repeats_zzzx);
static const uint8_t first_0x66c250[] = {0x6a, 0xff, 0x68, 0x61, 0x78, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::TrainChosen", 0x66c250, first_0x66c250, (&train_chosen), &g_repeats_zzzx);
static const uint8_t first_0x54c290[] = {0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x78, 0x83, 0x38, 0x00, 0x55, 0x56, 0x57, 0x74, 0x65};
REWRITE("RepeatsZZZX::SupportsTold", 0x54c290, first_0x54c290, (&supports_told), &g_repeats_zzzx);
static const uint8_t first_0x6a8f90[] = {0x6a, 0xff, 0x68, 0x28, 0xdb, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::FileListFilled", 0x6a8f90, first_0x6a8f90, (&file_list_filled), &g_repeats_zzzx);
static const uint8_t first_0x9ad0f0[] = {0x6a, 0xff, 0x68, 0x4b, 0x19, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::PicturesAdded", 0x9ad0f0, first_0x9ad0f0, (&pictures_added), &g_repeats_zzzx);
static const uint8_t first_0x784320[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZX::HandDropped", 0x784320, first_0x784320, (&hand_dropped), &g_repeats_zzzx);
static const uint8_t first_0x783e40[] = {0x6a, 0xff, 0x68, 0x68, 0x21, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::HandGiven", 0x783e40, first_0x783e40, (&hand_given), &g_repeats_zzzx);
static const uint8_t first_0x8260b0[] = {0x6a, 0xff, 0x68, 0x20, 0xef, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::PiecePutDown", 0x8260b0, first_0x8260b0, (&piece_put_down), &g_repeats_zzzx);
static const uint8_t first_0x4aa8e0[] = {0x83, 0xec, 0x2c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x57, 0x8b, 0xbe, 0xa8, 0x03, 0x00};
REWRITE("RepeatsZZZX::RideFootprintPut", 0x4aa8e0, first_0x4aa8e0, (&ride_footprint_put), &g_repeats_zzzx);
static const uint8_t first_0x5f1250[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x8b, 0xf1, 0x8a};
REWRITE("RepeatsZZZX::TrackLightOn", 0x5f1250, first_0x5f1250, (&track_light_on), &g_repeats_zzzx);
static const uint8_t first_0x8b9fe0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x5b, 0x5e, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZX::SeenFrom", 0x8b9fe0, first_0x8b9fe0, (&seen_from), &g_repeats_zzzx);
static const uint8_t first_0x993a50[] = {0x6a, 0xff, 0x68, 0x98, 0xe9, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::MeshPosed", 0x993a50, first_0x993a50, (&mesh_posed), &g_repeats_zzzx);
static const uint8_t first_0x993dd0[] = {0x6a, 0xff, 0x68, 0xc3, 0xe9, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::MeshFrameKept", 0x993dd0, first_0x993dd0, (&mesh_frame_kept), &g_repeats_zzzx);
static const uint8_t first_0xc72410[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa1, 0x3b, 0xea, 0x00, 0x64};
REWRITE("RepeatsZZZX::RendererMade", 0xc72410, first_0xc72410, (&renderer_made), &g_repeats_zzzx);
static const uint8_t first_0x5c42b0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xeb, 0x4f, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZX::PieceAsAnother", 0x5c42b0, first_0x5c42b0, (&piece_as_another), &g_repeats_zzzx);
static const uint8_t first_0x5ab770[] = {0x6a, 0xff, 0x68, 0x73, 0x31, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::RideBegunAs", 0x5ab770, first_0x5ab770, (&ride_begun_as), &g_repeats_zzzx);
static const uint8_t first_0xa048f0[] = {0x6a, 0xff, 0x68, 0x66, 0x89, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::StructuresMade", 0xa048f0, first_0xa048f0, (&structures_made), &g_repeats_zzzx);
static const uint8_t first_0xa565d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xdb, 0x1b, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZX::SavedRideShown", 0xa565d0, first_0xa565d0, (&saved_ride_shown), &g_repeats_zzzx);
static const uint8_t first_0x9a3f10[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x06, 0x06, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZX::FireworkPicked", 0x9a3f10, first_0x9a3f10, (&firework_picked), &g_repeats_zzzx);
static const uint8_t first_0xa045c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x03, 0x89, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZX::StructuresListed", 0xa045c0, first_0xa045c0, (&structures_listed), &g_repeats_zzzx);
static const uint8_t first_0x5dfba0[] = {0x6a, 0xff, 0x68, 0xc8, 0x5c, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::LevelsBetween", 0x5dfba0, first_0x5dfba0, (&levels_between), &g_repeats_zzzx);
static const uint8_t first_0x9d7b00[] = {0x6a, 0xff, 0x68, 0x0b, 0x52, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::FireworkShowMade", 0x9d7b00, first_0x9d7b00, (&firework_show_made), &g_repeats_zzzx);
static const uint8_t first_0x81f120[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x6c, 0x33, 0xed};
REWRITE("RepeatsZZZX::MiddleFound", 0x81f120, first_0x81f120, (&middle_found), &g_repeats_zzzx);
static const uint8_t first_0x5e7240[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe8, 0x61, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZX::CourseLaid", 0x5e7240, first_0x5e7240, (&course_laid), &g_repeats_zzzx);
static const uint8_t first_0xb3e540[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x89, 0x3f, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZX::AnimalEnded", 0xb3e540, first_0xb3e540, (&animal_ended), &g_repeats_zzzx);
static const uint8_t first_0x762f60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xee, 0x08, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZX::FeelsSicker", 0x762f60, first_0x762f60, (&feels_sicker), &g_repeats_zzzx);
static const uint8_t first_0x438f70[] = {0x6a, 0xff, 0x68, 0x7e, 0x85, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::StartupRead", 0x438f70, first_0x438f70, (&startup_read), &g_repeats_zzzx);
static const uint8_t first_0xcaf330[] = {0x6a, 0xff, 0x68, 0xd1, 0x5b, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::PathOfFile", 0xcaf330, first_0xcaf330, (&path_of_file), &g_repeats_zzzx);
static const uint8_t first_0xab4f90[] = {0x83, 0xec, 0x08, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xeb, 0x06, 0x8d, 0x9b, 0x00, 0x00};
REWRITE("RepeatsZZZX::TileGivenOver", 0xab4f90, first_0xab4f90, (&tile_given_over), &g_repeats_zzzx);
static const uint8_t first_0x7c8870[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x76, 0x7c, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZX::PersonThoughtNamed", 0x7c8870, first_0x7c8870, (&person_thought_named), &g_repeats_zzzx);
static const uint8_t first_0x4c0c90[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x46, 0x2d, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZX::RideThoughtNamed", 0x4c0c90, first_0x4c0c90, (&ride_thought_named), &g_repeats_zzzx);
static const uint8_t first_0xabb3c0[] = {0x83, 0xec, 0x20, 0x53, 0x56, 0x8b, 0xf1, 0x57, 0x6a, 0x00, 0x8d, 0x8e, 0x08, 0x01};
REWRITE("RepeatsZZZX::PoolTileShown", 0xabb3c0, first_0xabb3c0, (&pool_tile_shown), &g_repeats_zzzx);
static const uint8_t first_0x752130[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xab, 0xfa, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZX::GroupNamed", 0x752130, first_0x752130, (&group_named), &g_repeats_zzzx);
static const uint8_t first_0xcef460[] = {0x6a, 0xff, 0x68, 0x63, 0x78, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::NameFound", 0xcef460, first_0xcef460, (&name_found), &g_repeats_zzzx);
static const uint8_t first_0x9c5a80[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x08, 0x3f, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZX::ParticlesWith", 0x9c5a80, first_0x9c5a80, (&particles_with), &g_repeats_zzzx);
static const uint8_t first_0xae6780[] = {0x6a, 0xff, 0x68, 0x58, 0xc1, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::PhotosLoaded", 0xae6780, first_0xae6780, (&photos_loaded), &g_repeats_zzzx);
static const uint8_t first_0x43e790[] = {0x6a, 0xff, 0x68, 0xa7, 0x8e, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::PicturesFound", 0x43e790, first_0x43e790, (&pictures_found), &g_repeats_zzzx);
static const uint8_t first_0x4b00a0[] = {0x56, 0x8b, 0xf1, 0x8b, 0x86, 0xa8, 0x00, 0x00, 0x00, 0x8b, 0x48, 0x30, 0xc1, 0xe9};
REWRITE("RepeatsZZZX::TrackWaits", 0x4b00a0, first_0x4b00a0, (&track_waits), &g_repeats_zzzx);
static const uint8_t first_0x57ce30[] = {0x6a, 0xff, 0x68, 0xb8, 0x00, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::RideButtonsShown", 0x57ce30, first_0x57ce30, (&ride_buttons_shown), &g_repeats_zzzx);
static const uint8_t first_0x5f1fd0[] = {0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x10, 0x8b, 0x87, 0x28, 0x01, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZX::IsWayClear", 0x5f1fd0, first_0x5f1fd0, (&is_way_clear), &g_repeats_zzzx);
static const uint8_t first_0xa7c510[] = {0x6a, 0xff, 0x68, 0x33, 0x3a, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::PoolWritten", 0xa7c510, first_0xa7c510, (&pool_written), &g_repeats_zzzx);
static const uint8_t first_0x472000[] = {0x6a, 0xff, 0x68, 0x07, 0xcf, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::PhotoNamed", 0x472000, first_0x472000, (&photo_named), &g_repeats_zzzx);
static const uint8_t first_0x77dec0[] = {0x83, 0xec, 0x28, 0xa1, 0x94, 0x61, 0x30, 0x01, 0x53, 0x55, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("RepeatsZZZX::GroupPays", 0x77dec0, first_0x77dec0, (&group_pays), &g_repeats_zzzx);
static const uint8_t first_0xb94080[] = {0x6a, 0xff, 0x68, 0xc4, 0x9d, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::SheltersMade", 0xb94080, first_0xb94080, (&shelters_made), &g_repeats_zzzx);
static const uint8_t first_0x535610[] = {0x83, 0xec, 0x0c, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x58, 0xfe, 0xff, 0xff, 0x8d};
REWRITE("RepeatsZZZX::CarLooksChanged", 0x535610, first_0x535610, (&car_looks_changed), &g_repeats_zzzx);
static const uint8_t first_0x519b30[] = {0x6a, 0xff, 0x68, 0x56, 0x9d, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::CarBegun", 0x519b30, first_0x519b30, (&car_begun), &g_repeats_zzzx);
static const uint8_t first_0xb30090[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x24, 0x53, 0x56, 0x57, 0x8b, 0xd9};
REWRITE("RepeatsZZZX::AnimalLookedForDone", 0xb30090, first_0xb30090, (&animal_looked_for_done), &g_repeats_zzzx);
static const uint8_t first_0x83c290[] = {0x6a, 0xff, 0x68, 0x39, 0x05, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::FireworkEnded", 0x83c290, first_0x83c290, (&firework_ended), &g_repeats_zzzx);
static const uint8_t first_0x61b970[] = {0x6a, 0xff, 0x68, 0xe3, 0xbd, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZX::NamedButtonMade", 0x61b970, first_0x61b970, (&named_button_made), &g_repeats_zzzx);
