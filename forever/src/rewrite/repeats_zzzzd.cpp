// Fifty-nine more functions that ask what a thing refers to: people who take a seat together, trains that touch what lies along their track and wait before
// a block of it, the view of an animal, pools with people in them, sounds that follow a mesh, a stall without its vendor, tracks looked for in a folder.
#include "in_place_call.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzzd;

enum : uint32_t { VIEW_OF = 0x12f5300, SOUNDS = 0x13ce628, GUARD = 0x13426cc, STAND = 0x13d0218, VISIT = 0x1306154, FENCED = 0x13d01dc, SHOP = 0x12f5494, STATION = 0x12f5338, STREAMS = 0x130aae0 };

Reference &one_of(void *self, uint32_t offset, int32_t i) { return in<Reference *>(self, offset)[i]; }
void *part_or_none(void *object, uint32_t id) { return object ? part_in(object, id) : nullptr; }
void *object_of(void *reference) { return in<void *>(in<void *>(reference, 4), 0xc); }
void refers_to_none(uint8_t *reference) {
    forget(reference);
    refer(reference, singleton<uint8_t *>(0x805750));
}
bool says(uint32_t function, void *thing) { return of<uint8_t>(function, thing) != 0; }
struct Place { float x, y, z; };
struct Bits { uint32_t x, y, z; };   // (a place, whatever its numbers are)
void through_fpu(void *to, const void *from) { *(volatile float *)to = *(const volatile float *)from; }
void nothing_at(void *self, uint32_t first, uint32_t last) {
    for (uint32_t i = first; i <= last; i += 4) in(self, i) = 0;
}
void said(const Text &message, const Text &title) { ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title); }
template <class T = void *> T the_one(uint32_t global, uint32_t maker) {   // made the first time it is asked for
    T const one = at<T>(global);
    return one ? one : singleton<T>(maker);
}
struct Numbered : Text {   // "...%02d" by its number, from one
    Numbered(const char *form, int32_t i) {
        char name[0x20];
        print(name, form, i + 1);
        block = wide_text(name);
    }
};
struct Found {   // one of the game's own things by its name, let go when done with
    uint32_t room[2];
    const uint16_t *words;
    uint32_t more[4];
    Found() {}
    Found(const Found &) = delete;
    ~Found() { of(0xbd1880, this); }
    bool is_there() { return tell<uint8_t>(0xbd1420, this, 0u) != 0; }
};
struct Source {   // where such things come from
    uint32_t room[0xd];
    Source() {}
    Source(const Source &) = delete;
    ~Source() { of(0xbd99e0, this); }
};
void self_given(uint8_t *area, void *what) { in_place::reference_to((uint32_t *)area, what); }   // (a reference made where it is handed on)

// ---- 0x4d50a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall view_ends(uint8_t *self) {   // the train's own, with what the ride is left showing, by the kind of ride
    g_repeats_zzzzd++;
    enum : uint32_t { VIEW = 0x5c, TRAIN_OF = 0x40, RIDE_KIND = 0x6f4, HOW = 0x158, STAND_STILL = 1, LOOK_ALONG = 2, LOOK_BACK = 3, TABLE = 0xf32724 };
    const auto view = [self] { return other<VIEW_OF>(self, VIEW); };
    const auto camera = [&view] { return of<uint8_t *>(0x4d1840, view()); };
    uint8_t *const before = view();
    tell(0x4d4460, camera() + 0x50, before + 0x70);
    (void)view();
    void *const kind = in<void *>(other<TRAIN>(self, TRAIN_OF), RIDE_KIND);
    const uint8_t version = of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, kind))[1];
    const uint32_t how = version >= 2 ? in(kind, HOW) : 0;
    alignas(16) uint32_t stands[0x10];
    const auto standing = [self, &stands] { return tell(0x4d4520, self, stands); };
    if (how == STAND_STILL) {
        void *const its = view();
        const uint32_t where = standing();
        tell(0x7cfbe0, of<void *>(0x4d1840, its), where, 0u, 0u, 0u, 0u);
    } else if (how == LOOK_ALONG) {
        void *const train = other<TRAIN>(self, TRAIN_OF), *const its = view();
        const uint32_t where = standing();
        tell(0x7cfcc0, of<void *>(0x4d1840, its), where, train, 0u, 0u, 0u, 0u);
    } else if (how == LOOK_BACK) of(0x7cfe30, camera());
    else {   // as it was
        ask(view(), 0x44);
        uint8_t *const its = view();
        Bits place;
        place.x = in(its, 0xa0);
        through_fpu(&place.y, its + 0xa4);
        through_fpu(&place.z, its + 0xa8);
        ask(view(), 0x48, &place, &place);
        return;
    }
    void *const its = view();
    kept_anew(self + VIEW, TABLE, nullptr, 0x4c5240);
    deleted(its);
}

// ---- 0x7ce8b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall group_sits(uint8_t *self, uint32_t way, uint8_t *bench) {   // a person comes to where they are to sit, with those they lead
    g_repeats_zzzzd++;
    enum : uint32_t { WHICH = 0x2b8, SEAT_OF = 0x2bc, GOES_WITH = 0x30c, DOES = 0x194, SITS = 4, LEADER = 0x130654c };
    const auto seat = [](void *person) { return other<SEAT>(person, SEAT_OF); };
    {
        struct { uint32_t turn[0xc]; Bits at; uint32_t unknown; } stands;
        tell(0x5351e0, bench, in(self, WHICH), &stands);
        const Bits place = stands.at;
        tell(0x7c6280, self, &place, way, 0u);
    }
    if (seat(self)) {
        if (!seat(self)[0xc0]) return;
        tell(0x7cd220, self, 8u, ~0u);
        ask(self, 0x130, bench);
        ask(seat(self), 0x40);
        of(0x7ce720, self);
        return;
    }
    const Node *const start = in<const Node *>(self, GOES_WITH);
    if (start->prev->prev && start->prev) return;
    if (!tell<uint8_t>(0x52f7f0, bench, in(self, WHICH))) return;
    void *leads = nullptr;
    if (of(0x4712b0, self)) leads = of<void *>(0x758b10, of<void *>(0x4712b0, self));
    for (const Node *node = in<const Node *>(self, GOES_WITH);;) {
        const auto person = [&node] { return other<PERSON>(node->value, 0); };
        const int32_t place = ask<int32_t>(bench, 0x74, in(self, WHICH));
        if (place >= 0) {
            void *const its = person();
            if (!seat(its)) {
                const uint32_t what = ask(bench, 0x5c);
                {
                    uint32_t to[7];
                    tell(0x762270, to, what);
                    tell(0x75cd70, person() + SEAT_OF, to);
                    of(0x40f730, to);
                }
                void *const who = person();
                uint8_t *const sits_in = seat(person());
                tell(0x4d2540, sits_in, who, bench, in(self, WHICH), place);
            }
        }
        node = node->next;
        if (!node->next || !leads) break;
        void *const next = person();
        void *const led = next ? part_in(next, LEADER) : nullptr;
        if (!led || of<void *>(0x758b10, led) != leads || place < 0) break;
    }
    in(self, DOES) = SITS;
    of(0x7ce720, self);
}

// ---- 0x836530 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall style_shown(uint8_t *self, uint32_t, uint32_t) {   // or hidden: when what is chosen has one that may be had
    g_repeats_zzzzd++;
    enum : uint32_t { MAY = 0x21, STYLES = 0x12f57d0, STYLES_MADE = 0x620d30, NAMED_BY = 0xc4, KIND = 0x44 };
    const auto chosen = [self] { return other<DISPLAY>(self, 0x40); };
    const auto may = [] { return tell<uint8_t>(0x43ffb0, singleton(0x440fd0), (uint32_t)MAY) != 0; };
    const auto show = [self](bool is) { of(is ? 0x6afc20 : 0x6b0990, self - 0x13c); };
    const auto styles = [] { return the_one<uint8_t *>(STYLES, STYLES_MADE); };
    if (chosen() && may()) (void)chosen();
    if (!chosen() || !may()) {
        show(!(chosen() && !says(0x981700, chosen() + KIND)));
        return;
    }
    Found style;
    {
        Source source;
        const uint32_t from = tell(0xbd14b0, chosen() + NAMED_BY, &source);
        tell(0x4040f0, &style, "StyleName", from, 1u);
    }
    bool is = true;
    {
        const Text name(wide_or_none(style.words));
        if (tell<uint8_t>(0x620c20, styles(), &name)) {
            uint8_t *const its = chosen(), *const all = styles();
            const bool is_free = says(0x981700, its + KIND);
            is = !all[4] || is_free;
        } else is = false;
    }
    show(is);
}

// ---- 0xa996c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pool_bones_found(uint8_t *self) {   // where people are in it, as many as its model has, and its place in the pool told of
    g_repeats_zzzzd++;
    enum : uint32_t { MODEL_OF = 0x84, BONES = 0x80, NONE = ~0u, KIND = 0x8c, TELLS = 6, POOL_OF = 0x60 };
    made_known(self);
    uint8_t *const model = in<uint8_t *>(of<void *>(0x833850, self), MODEL_OF) + 8;
    const auto bone = [model](int32_t i) {
        const Numbered name("Peep%02d", i);
        return ask(model, 0, &name);
    };
    int32_t many = 0;
    while (bone(many) != NONE) many++;
    tell(0xa98f40, self + BONES, many);
    struct Row { uint32_t unknown[6], bone; };
    for (int32_t i = 0; i < many; i++) {
        Row &row = in<Row *>(self, BONES)[i];
        row.bone = bone(i);
    }
    of(0x833890, self);
    const auto tile = [self] { return other<POOL_TILE>(self, POOL_OF); };
    if (!tile() || in(self, KIND) != TELLS || !(in(self, 0x88) & 1)) return;
    const auto pool = [&tile] { return of<uint8_t *>(0xaaf360, tile()); };
    made_known(pool());
    const uint32_t deep = in(tile(), 0x12c), wide = in(tile(), 0x128);
    void *const its = tile();
    const uint32_t which = in(self, 0x7c);
    tell(0xabca20, of<void *>(0xaaf360, its), wide, deep, which);
}

// ---- 0x565dc0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *line_of(void *car) { return of<uint8_t *>(0x564420, car); }
bool put_right(void *line, float *place) { return tell<uint8_t>(0x5dbcd0, line, place) != 0; }   // (within it; whether it was)
struct Along {   // a block of a line, one of those along it
    uint32_t unknown;
    float begins;
    uint32_t unknown8[2];
    float ends;
    uint32_t unknown14[3], next;
    uint32_t unknown24[3];
};
static_assert(sizeof(Along) == 0x30);
struct Passed { uint32_t unknown[3]; int32_t not_here; uint32_t what; };   // what is looked for, and the block where it does not count
void __thiscall car_passes(uint8_t *self, const Passed *looked_for) {   // the blocks that a car has come to since the last time: whether it has to stop there
    g_repeats_zzzzd++;
    enum : uint32_t { STATE = 0x60, RUNS = 0xd, TRAIN_OF = 0x44, LINE_OF = 0xd8, WAITED = 0x78, STOPPED = 0x16, HERE = 0xbc, LAST = 0x234, LAPS = 0x10ee8f0 };
    enum : uint32_t { STEP = 2, WHOLE_LINE = 4, AT_EITHER_END = 5, BACKWARDS = 6, BACKWARDS_TOO = 8, STEP_TOO = 0xb, SHUTTLE = 0xe };
    if (in(self, STATE) != RUNS) return;
    const auto line = [self] { return other<LINE>(self, LINE_OF); };
    const auto train = [self] { return other<TRAIN>(self, TRAIN_OF); };
    const auto blocks = [self] { return in<const Along *>(line_of(self), 0x110); };
    float &speed = in<float>(self, 0x70), &place = in<float>(self, 0x68), &gone = in<float>(self, 0x6c);
    const auto has_passed = [&](float Along::*edge, int32_t i) {   // (it is between where the car was and where it is)
        float was = (float)((Exact)place - gone);
        put_right(line_of(self), &was);
        const float where = blocks()[i].*edge;
        return tell<uint8_t>(0x5dbbf0, line_of(self), where, was, place) != 0;
    };
    const auto length_of = [&](int32_t i) {
        const Along *const one = blocks(), *const same = blocks();
        const float ends = one[i].ends, begins = same[i].begins;
        return tell<float>(0x5dbba0, line_of(self), begins, ends);
    };
    const auto may_stop = [&](uint32_t block, int32_t i) {   // (it is one to stop at, or the train has nowhere to be)
        if (of<uint8_t>(0x559b90, tell<void *>(0x532e30, train(), block))) return true;
        if (in(train(), 0x70) == 1) return true;
        return looked_for->what == AT_EITHER_END && (!i || i == in<int32_t>(line_of(self), 0x114) - 1);
    };
    const auto has_waited = [&] {
        const uint32_t what = looked_for->what;
        int32_t most = in<int32_t>(train(), 0x280);
        const bool is_last = in(self, HERE) == in(self, LAST);
        if ((what == STEP || what == STEP_TOO) && is_last) most++;
        if (what == SHUTTLE) most = (most + at<int32_t>(LAPS) * 2) * 2;
        if (what == WHOLE_LINE) return is_last && (train()[0x3ab] || !in(train(), 0x70));
        return ++in<int32_t>(self, WAITED) >= most || !in(train(), 0x70) || ask<uint8_t>(train(), 0x38) || train()[0x390];
    };
    for (int32_t i = 0; i < in<int32_t>(line(), 0x114); i++) {
        void *const its = line();
        const uint32_t first = in(line(), 0x120);
        const uint32_t block = tell(0x5d6e80, its, i) + first;
        if (!(speed > 0 && has_passed(&Along::begins, i)) && !(speed < 0 && has_passed(&Along::ends, i))) continue;
        if (!(length_of(i) > gone) || !may_stop(block, i)) continue;
        const uint32_t what = looked_for->what;
        if (what >= BACKWARDS && what <= BACKWARDS_TOO && speed >= 0) continue;
        in(self, 0x230) = i;
        in(self, HERE) = i;
        in(self, 0x228) = blocks()[i].next;
        if (i == looked_for->not_here) continue;
        if (has_waited()) ask(self, 0x34, (uint32_t)STOPPED);
    }
}

// ---- 0x566e00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Braked { uint32_t unknown; float ahead; uint32_t unknown8[8]; uint8_t is_held; float speed; };
static_assert(sizeof(Braked) == 0x30);
void __thiscall car_held_back(uint8_t *self, Braked *brake) {   // by brakes that it runs over, or let go when it is past them
    g_repeats_zzzzd++;
    enum : uint32_t { STATE = 0x60, TRAIN_OF = 0x44, LINE_OF = 0xd8, PIECE_OF = 0x80, FLAGS = 0xf8, IS_HELD = 8, DOES = 0xf4, HAS_CHANGED = 0x2fc, FRONT = 0x10ee8ec };
    static const uint8_t LEFT_ALONE[] = {0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x42, 0x21, 0x22, 0x23, 0x24, 0x25, 0x45, 0x26, 0x32, 0x2c, 0x27, 0x28, 0x29, 0x2a, 0x2b};
    for (const uint32_t state : LEFT_ALONE)
        if (in(self, STATE) == state) return;
    const auto train = [self] { return other<TRAIN>(self, TRAIN_OF); };
    const auto line = [self] { return other<LINE>(self, LINE_OF); };
    const auto piece = [self] { return other<PIECE>(self, PIECE_OF); };
    float &speed = in<float>(self, 0x70), &place = in<float>(self, 0x68);
    uint32_t &flags = in(self, FLAGS);
    if (!piece()) return;
    float here = (float)((Exact)at<float>(FRONT) + place), there = (float)((Exact)at<float>(FRONT) + brake->ahead);
    if (!put_right(line(), &here) || !put_right(line(), &there)) return;
    void *const from = piece();
    void *const over = tell<void *>(0x5d9e80, line_of(self), here, from, 0u, 0u, 0u);
    if (!over) return;
    const auto along = [over, &here](float *across) { return tell<float>(0x5c6610, over, here, across); };
    const auto is_between = [](float a, float b, float c, float d) { return ((uint8_t(__stdcall *)(float, float, float, float))0x59a1e0)(a, b, c, d) != 0; };
    const auto comes_in = [&] {
        if (in(self, DOES) == 1) return false;
        if (void *const next = tell<void *>(0x5daa80, line_of(self), self, 1u))
            if (in(next, DOES) == 2) return false;
        if (!(speed < in<float>(train(), 0x398))) return false;
        float unused;
        const float where = along(&unused);
        if (!(where >= 0)) return false;
        const float held_to = in<float>(train(), 0x398);
        float slows = (float)(where - (Exact)held_to * in<float>(train(), 0x870) * 1.5f);
        if (!put_right(line_of(self), &slows)) slows = where;
        return is_between(there, here, speed, where) || is_between(slows, where, 1, here);
    };
    if (!(flags & IS_HELD)) {
        if (!comes_in()) return;
        flags |= IS_HELD;
        self[HAS_CHANGED] = 1;
    }
    float across;
    const float where = along(&across);
    if (where >= 0) {
        const float off = (float)__builtin_fabsl((Exact)across);
        if (of<float>(0x5bd740, over) * (Exact)0.5f > off) {
            through_fpu(&brake->speed, train() + 0x398);
            brake->is_held = 1;
            place = (float)((Exact)where - at<float>(FRONT));
            put_right(line(), &place);
            return;
        }
    }
    flags &= ~IS_HELD;
    brake->is_held = 0;
    self[HAS_CHANGED] = 1;
}

// ---- 0xaf5360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { SOUND_PLAYER = 0x133a380, SOUND_OF = 0xbc, SOUND_WHICH = 0xb4, SOUND_NUMBER = 0xe4, SOUND_KIND = 0xe8, SOUND_AT = 0x60, SOUND_WAY = 0x80 };
Place times(const float *way, Exact by) {
    Place all;
    all.x = (float)(way[0] * by);
    all.y = (float)(way[1] * by);
    all.z = (float)(way[2] * by);
    return all;
}
void __fastcall sound_follows(uint8_t *self) {   // what makes it
    g_repeats_zzzzd++;
    void *const player = at<void *>(SOUND_PLAYER);
    tell(0x94ddd0, player, in(self, SOUND_NUMBER), self + SOUND_AT);
    const auto of_it = [self] { return other<SOUNDS>(self, SOUND_OF); };
    const auto how = [self, &of_it](uint32_t function) { return tell<float>(function, of_it(), in(self, SOUND_WHICH)); };
    const float turned = how(0xaf4820);
    float way[3];
    for (uint32_t i = 0; i < 3; i++) in(way, i * 4) = in(self, SOUND_WAY + i * 4);
    if (!(__builtin_fabsl((Exact)turned) < 1e-20f)) tell(0xbfb0b0, way, self + 0x70, turned);
    (void)of_it();
    void *const first = of_it();
    const Place goes = times(way, how(0xaf49c0));
    void *const its = of_it();
    uint32_t what;
    tell(0xaf4aa0, first, &what, in(self, SOUND_WHICH));
    const float loud = (float)((Exact)tell<float>(0xaf48f0, its, in(self, SOUND_WHICH)) * 1.1f);
    tell(0x94dd40, player, in(self, SOUND_NUMBER), loud, &goes, what);
}

// ---- 0xaf55a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sound_changes(uint8_t *self, uint32_t which, uint32_t what) {   // the one before it stopped, by its kind
    g_repeats_zzzzd++;
    enum : uint32_t { PLAIN, MADE, NONE };
    in(self, SOUND_WHICH) = which;
    self[0xb0] = 1;
    in(self, 0xb8) = what;
    if (in<int32_t>(self, SOUND_NUMBER) >= 0) {
        void *const player = at<void *>(SOUND_PLAYER);
        if (in(self, SOUND_KIND) == PLAIN) tell(0x94eeb0, player, in(self, SOUND_NUMBER), 1u);
        else if (in(self, SOUND_KIND) == MADE) tell(0x94ef60, player, in(self, SOUND_NUMBER));
        in(self, SOUND_KIND) = NONE;
        in(self, SOUND_NUMBER) = ~0u;
    }
    void *const player = at<void *>(SOUND_PLAYER);
    const auto of_it = [self] { return other<SOUNDS>(self, SOUND_OF); };
    const auto strength = [self, &of_it] { return tell<float>(0xaf49c0, of_it(), in(self, SOUND_WHICH)); };
    const uint32_t kind = in(self, SOUND_KIND) = in(of_it(), 0xb8);
    if (kind == PLAIN) {
        const Place goes = times(&in<float>(self, SOUND_WAY), strength());
        in(self, SOUND_NUMBER) = tell(0x950c50, player, self + SOUND_AT, &goes, 0.1f, 0.002f, 30.0f, what);
    } else if (kind == MADE) {
        const float pitch = (float)((Exact)strength() * (2 / 7.0f));
        const Place goes = times(&in<float>(self, SOUND_WAY), strength());
        const float turn = 0.15707964f;   // (a twentieth of half a turn)
        in(self, SOUND_NUMBER) = tell(0x950e10, player, 3u, 0.013f, pitch, 0.08f, 0.03f, 0.04f, turn, 0.0f, 0.05f, &goes, 0.3f, 0.9f, 0.55f, 0.17f, 10.0f, what, 0u);
        of(0xaf5360, self);
        tell(0x94ddb0, player, in(self, SOUND_NUMBER), 1u);
    }
}

// ---- 0x4f2cb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall loop_closes(uint8_t *self, void *at_pointer, uint8_t *piece) {   // where the pointer is: a piece that has a loop of its own, from here to there
    g_repeats_zzzzd++;
    enum : uint32_t { STATE = 0x18, LAYS = 3, HAS_STEPS = 0x400000, OWN_RIDE = 0x4a0, OWN_TRACK = 0x4a8, GOES_ON = 0x53c, PLACES = 0x4e0, LOOP_AFTER = 0x16c, LOOP_BEFORE = 0x170 };
    if (in(self, STATE) != LAYS) return 0;
    const auto kind = [](uint8_t *of) { return ask<uint8_t *>(of, 0x94); };
    const auto may_loop = [&kind](uint8_t *of, uint32_t loop) {
        uint8_t *const its = kind(of);
        return in(its, 0x18) & HAS_STEPS && in<int32_t>(its, 0xe4) >= 3 && in(its, loop);
    };
    if (!kind(piece) || may_loop(piece, LOOP_BEFORE) || !may_loop(piece, LOOP_AFTER)) return 0;
    void *const shown = in<void *>(in<void *>(at_pointer, 0xbc), 0xc);
    uint8_t *const found = shown ? of<uint8_t *>(0x483ec0, shown) : nullptr;
    if (!found) return 0;
    uint8_t *const its = found + 0x40, *const there = ask<uint8_t *>(its, 0x88);
    if (!there) return 0;
    uint8_t *const shape = there + 0x40;
    if (!kind(shape) || of(0x4ed410, kind(shape)) || !may_loop(shape, LOOP_AFTER)) return 0;
    if (of(0x5d4940, of<void *>(0x5bffe0, there)) != in(self, OWN_RIDE)) return 0;
    const auto next_to = [self](void *of) { return self[GOES_ON] ? piece_after(of) : piece_before(of); };
    const auto end = [self] { return of<uint8_t *>(self[GOES_ON] ? 0x5d5030 : 0x5d4fd0, in<void *>(self, OWN_TRACK)); };
    const auto joined_to = [](void *what) { return of<uint8_t *>(0x5c6e30, what); };
    if (uint8_t *const next = next_to(there)) {
        if (next == end()) return 1;
        uint8_t *const after = joined_to(next);
        if (after && after == end()) return 1;
    }
    for (const uint32_t place : (const uint32_t[]){0x34, 0x3c}) {
        void *const one = in<void *>(of<void *>(0x4efd40, in<void *>(self, PLACES)), place);
        uint8_t *const after = one ? joined_to(one) : nullptr;
        uint8_t *const next = after ? next_to(after) : nullptr;
        if (next && next == there) return 1;
    }
    const auto fits = [its, piece](uint32_t on) { return ((uint8_t(__stdcall *)(uint32_t, void *, void *))0x4ee950)(on, its, piece) != 0; };
    return fits(!self[GOES_ON]) && !fits(self[GOES_ON]);
}

// ---- 0xa13850 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall guard_chases(uint8_t *self, float time) {   // sees them, runs, and has them or gives up
    g_repeats_zzzzd++;
    enum : uint32_t { DOES = 0x68, STEP = 0x6c, CHASES = 0x201, NOTHING = 0x200, BEGINS = 0, LOOKS = 1, RUNS = 2, HAS_THEM = 3, WHOM = 0x100, AT = 0xb0, TO = 0xf0, FOR = 0x158, SINCE = 0x160 };
    const auto step = [self](uint32_t which) { return in(self, DOES) == CHASES && in(self, STEP) == which; };
    const auto stops = [self] {
        in(self, DOES) = NOTHING;
        in(self, STEP) = 0;
        in(self, 0x70) = 0;
    };
    const auto whom = [self] { return other<GUARD>(self, WHOM); };
    const auto is_at_them = [&] { return !whom() || !ask<uint8_t>(whom(), 0x20, self, time); };
    if (step(BEGINS)) stops();
    if (step(LOOKS)) {
        if (!whom()) stops();
        else if (!ask<uint8_t>(whom(), 0x20, self, time)) {
            for (uint32_t i = 0; i < 8; i += 4) through_fpu(self + TO + i, self + AT + i);
            in(self, TO + 8) = in(self, AT + 8);
            in(self, STEP) = RUNS;
            const Bits from = in<Bits>(self, AT);
            tell(0x9466b0, singleton(0x436770), &from, 3.0f, 2.0f);
            in(self, SINCE) = 0;
        }
    }
    if (step(RUNS)) {
        in<float>(self, FOR) = (float)((Exact)time + in<float>(self, FOR));
        const Exact since = (Exact)time + in<float>(self, SINCE);
        in<float>(self, SINCE) = (float)since;
        if (since >= 1) in(self, SINCE) = 0;
        const Bits from = in<Bits>(self, AT);
        tell(0x963fa0, at<void *>(0x133b4cc), in(self, 0x168), &from, 1u);
        if (in(self, 0xc4)) {
            nothing_at(self, 0xc4, 0xc8);
            self[0xcc] = 1;
            in(self, 0xd4) = 0;
        }
        uint8_t *const to = self + TO;
        if (in<float>(self, FOR) > 60 || !tell<uint8_t>(0xa10ab0, self, to, 1.0f)) of(0xa131c0, self);
        else if (!tell<uint8_t>(0xa10bc0, self, to, (float)((Exact)time * 0.5f))) of(0xa10b10, self);
    }
    if (step(HAS_THEM) && is_at_them()) stops();
}

// ---- 0x592600 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall vendor_of(uint8_t *self, uint32_t) {   // the one its design has; a message when there is none
    g_repeats_zzzzd++;
    if (void *const its = of<void *>(0x830210, design_of(other<PLACED>(self, 0x1ec)))) return its;
    char says[0x400];
    {
        Text name;
        print(says, "%s", letters_of(*of<Block *>(0xbdb590, &name, in(self, 0x1c8))));
    }
    const Text title(wide_text("No Vendor for stall")), message(wide_text(says));
    said(message, title);
    return nullptr;
}

// ---- 0x5a3b80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ride_rebuilt(uint8_t *self) {   // its track taken up and laid again
    g_repeats_zzzzd++;
    struct Pieces {
        uint32_t room[4];
        Pieces() { tell(0x5d06c0, this, 1u); }
        Pieces(const Pieces &) = delete;
        ~Pieces() { of(0x5d0700, this); }
    } pieces;
    const auto ride = [self] { return other<RIDE>(self, 0x360); };
    uint8_t unused;
    tell(0x5e8480, of<void *>(0x59b030, ride()), &pieces, 1u, &unused, 0u, 0u, 0u, 2u, 0u, 0u, 0u, 1u, 0u, 0u);
    const struct { int32_t from; uint32_t how, kind; float length; } laid = {-1, 8, 2, -1};
    void *const its = ride();
    const uint32_t what = ask(self, 0xa8, 0u), first = tell(0x5cfb20, &pieces, 0u);
    tell(0x5e7f50, of<void *>(0x59b030, its), 1u, first, what, &laid, 0u, 0u, 1u, 0u, 0u, 0u, 0u, 1u);
    tell(0x59c270, ride(), 1u, 0u);
}

// ---- 0xb87cd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall stand_named(uint8_t *self, Block *to) {   // "... 2", by its number
    g_repeats_zzzzd++;
    enum : uint32_t { ALL = 0x13d01e8 };
    const auto stand = [self] { return other<STAND>(self, 0x80); };
    void *const its = stand();
    char number[0x1c];
    print(number, "%d", tell(0xb91350, at<void *>(ALL), its));
    const Text name(wide_or_none(of<const uint16_t *>(0xb92540, stand())));
    Text start;
    return joined(*joined(name.block, &start.block, " "), to, number);
}

// ---- 0x4f4b70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall track_begun_at(uint8_t *self, uint8_t *piece, uint32_t from_its_end) {   // more of it, laid on from an end that is free
    g_repeats_zzzzd++;
    enum : uint32_t { ASKS = 0x65c, LAYS = 0x740, GOES = 0x668, TRACK = 0x5d4, RIDES_TYPE = 0x664, OPTIONS = 0x1342708, STATE = 5 };
    in(self, 0x60c) = 0;
    tell(0x4bb920, in<void *>(self, 0x148), 0u, ~0u);
    deleted(in<void *>(self, ASKS));
    void *const before = in<void *>(self, LAYS);
    in(self, ASKS) = 0;
    if (before) {
        of(0x5a0000, before);
        memory_free(before);
    }
    if (piece_before(piece) && !piece_after(piece)) from_its_end = 1;
    else if (!piece_before(piece) && piece_after(piece)) from_its_end = 0;
    from_its_end &= 0xff;
    tell(0x4edf70, self, piece, 1u);
    uint8_t *const to = self + 0x13c;
    tell(0x5ea110, in<void *>(self, TRACK), (uint32_t)self[GOES], to);
    tell(0x5ea110, of<void *>(0x5bffe0, piece), (uint32_t)!from_its_end, to);
    float most = 120;
    const uint32_t type = in(self, RIDES_TYPE);
    if (const uint8_t *const *const options = at<const uint8_t *const *>(OPTIONS))
        if (*options && (*options)[0xa4]) most = -1;
    void *const room = memory(0xb0);
    in(self, LAYS) = room ? tell(0x59f520, room, in(self, TRACK), (uint32_t)self[GOES], type, from_its_end, self + 0x5e4, most, self + 0x100, 0u, 1u) : 0;
    tell(0x4f3cf0, self, (uint32_t)STATE);
}

// ---- 0xb08e70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall animal_page_told(uint8_t *self, uint32_t event, void *what) {   // to go there, look on from a window, or have it treated or taken away
    g_repeats_zzzzd++;
    enum : uint32_t { PRESSED = 0x11, GO_THERE = 0x128, LOOK_ON = 0x12c, FIRST = 0x130, SECOND = 0x134, TAKE_AWAY = 0x138, KEEPERS = 0x13ceee8, CAMERAS = 0x13429a8, POINTERS = 0x12f8084 };
    if (!what || event != PRESSED) return 0;
    const auto animal = [self] { return other<ANIMAL>(self, 0x108); };
    const auto person = [&animal] { return of<void *>(0x44c990, animal()); };
    const auto is = [self, what](uint32_t button) { return what == in<void *>(self, button); };
    const auto may = [](void *whom) { return says(0xb08c50, whom); };
    const auto is_busy = [] { return of(0xb6b650, at<void *>(KEEPERS)) != 0; };
    if (is(GO_THERE)) {
        alignas(16) uint32_t place[7];
        ask(animal() + 0xb8, 0x14, place, 0u);
        void *const cameras = the_one(CAMERAS, 0xa63450);
        tell(0xa62ef0, cameras, place);
    } else if (is(LOOK_ON)) {
        void *const whom = person();
        if (!whom || is_busy()) return 1;
        if (void *const room = memory(0x2c8)) {
            uint8_t *const keepers = at<uint8_t *>(KEEPERS);
            uint8_t *const owner = keepers ? keepers + 0x18 : nullptr;
            const Text area(wide_text("AnimalCamWindowArea"));
            Block name;
            const uint32_t its = tell(0x6a39d0, &name, &area, self, at(0x13ce6bc));
            tell(0x503f60, room, 0u, its, whom, owner);
            of(0x41cd50, &name);
        }
    } else if (is(FIRST) || is(SECOND)) {
        const uint32_t does = is(FIRST) ? 0xb71bc0 : 0xb71e30;
        void *const whom = person();
        if (whom && may(whom)) tell(does, at<void *>(KEEPERS), whom);
    } else if (is(TAKE_AWAY)) {
        void *const whom = person();
        if (!whom) return 1;
        void *const keepers = at<void *>(KEEPERS);
        if (of(0xb6b650, keepers) || !may(whom)) return 1;
        ask(whom, 0x30, 0u);
        tell(0xb6b5c0, keepers, whom, 0u, 0u);
        if (!at(POINTERS))
            if (void *const room = memory(0x54)) tell(0x659770, room, 0u);
        of(0x6b0990, in<void *>(at<void *>(POINTERS), 0x28));
    }
    return 1;
}

// ---- 0xae9720 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sounds_saved(uint8_t *self, Block path) {   // those that go with it, to a file
    g_repeats_zzzzd++;
    enum : uint32_t { ALL = 0x1341408 };
    const Text file(path);
    void *const with = in<void *>(self, 0x108);
    if (!with) return;
    call_in_place(0x804d50, (void *)&file, 0x14, self_given, other<SOUNDS>(with, 0xbc));
    tell(0x9b0890, at<void *>(ALL), 1u, 0u);
}

// ---- 0x6f1e80 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall visit_ends(uint8_t *self, uint8_t is_pleased) {   // an important visitor's, and what they thought of the park told of
    g_repeats_zzzzd++;
    enum : uint32_t { IS_OVER = 0x130, CLOCK = 0x1106c54, DAYS = 0x140, AGAIN_AT = 0x13c };
    const auto visit = [self] { return other<VISIT>(self, 0x84); };
    if (visit()) of(0x6fd260, visit());
    if (self[IS_OVER]) return;
    if (in(self, 0xd0) & 2 && in<float>(self, 0xdc) < in<float>(self, 0xd8)) is_pleased = 0;
    self[IS_OVER] = self[0x55] = is_pleased;
    call_in_place_fast(0x620470, (uint32_t)(uintptr_t)(is_pleased ? "VIPCondition_Success" : "VIPCondition_Failure"), 0, 0x14, self_given, self);
    if (is_pleased) return;
    const uint8_t *const clock = the_one<uint8_t *>(CLOCK, 0x444090);
    in<float>(self, AGAIN_AT) = (float)((Exact)(in<int32_t>(self, DAYS) * 360) + *(const float *)(clock + 0x48));
}

// ---- 0x66fdf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tracks_added(const Block *folder) {   // every one in it
    g_repeats_zzzzd++;
    for (Files files(*folder, "*.trk"); files.more(); files.next()) {
        if (files.is_folder()) continue;
        const FileName name(files);
        Text wide;
        tell(0xbcfef0, &wide, &name);
        of(0x66ddd0, folder, &wide);
    }
}

// ---- 0x7efb60 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct FilesHeld {   // (while they are read from)
    FilesHeld() { ((void(__cdecl *)())0xbdadc0)(); }
    ~FilesHeld() { ((void(__cdecl *)())0xbd9fa0)(); }
};
void __fastcall uniforms_found(uint8_t *self) {
    g_repeats_zzzzd++;
    const FilesHeld held;
    Text whole;
    const Bytes path(*joined(in<Block>(self, 0x40), &whole.block, "\\Uniforms"));
    Source source;
    const auto streams_given = [](uint8_t *area, void *) -> void { tell(0xbd9c10, area, (uint32_t)STREAMS); };
    const uint32_t made = call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)&source, (uint32_t)(uintptr_t)&path, 0x34, streams_given, nullptr);
    tell(0xbd9d20, tell<void *>(0xbdbe60, (void *)STREAMS, 0u), made);
}

// ---- 0x8499a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall piece_lit(uint8_t *self, uint32_t is, uint32_t how) {   // or no more, and drawn so
    g_repeats_zzzzd++;
    enum : uint32_t { IS_LIT = 0x94, FLAGS = 0x7c };
    if ((uint8_t)is == self[IS_LIT]) return;
    const auto design = [self] { return other<ATTRACTION>(self, 0x54); };
    if (!design()) return;
    ask(self, 0x10, 0u, how);
    uint32_t one = ask(self, 0x24), two = in(self, 0x2c);
    const uint32_t is_seen_through = in(design(), FLAGS) >> 3 & 1;
    tell(0x843d60, self, is, in(self, 0x24), in(self, 0x28), &two, &one, 0u, 0xfu, ~0u, 0u, is_seen_through, 1u);
}

// ---- 0x5ce040 ------------------------------------------------------------------------------------------------------------------------------------------------------------
const uint16_t *__thiscall track_text(uint8_t *self, const Block *name) {   // from its own file
    g_repeats_zzzzd++;
    enum : uint32_t { READS = 0x496040, TOLD = 0x8839b0 };
    Text path;
    tell(0x5a4a90, self, &path);
    Source source;
    {
        const FilesHeld held;
        const Bytes letters(path.block);
        tell(0x496610, singleton(READS), &source, &letters);
    }
    Found found;
    tell(0x5cdf30, &found, name, &source);
    const Block given = path.shared();
    tell(0x881f60, singleton(TOLD), given);
    return found.is_there() ? found.words : nullptr;
}

// ---- 0x5ed820 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tool_at_station(uint8_t *self) {   // how high and how far along it is
    g_repeats_zzzzd++;
    enum : uint32_t { STATE = 0x134, STEP = 0x11c };
    in(self, STEP) = -2;
    in(self, 0x120) = 0;
    const uint32_t which = in(self, 0xb8);
    uint8_t *const design = design_of(tell<uint8_t *>(0x5316a0, ask<void *>(self, 0x68), which));
    Bits place;
    place.x = in(design, 0x120);
    through_fpu(&place.y, design + 0x124);
    through_fpu(&place.z, design + 0x128);
    in<float>(self, 0x124) = in<float>(self, 0x128) = tell<float>(0x5f2560, of<void *>(0x5ec260, self), &place, 0u);
    in(self, STATE) = 9;
}

// ---- 0x59ad50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lines_go_on(uint8_t *self, const float *time) {
    g_repeats_zzzzd++;
    if (*time == 0) return;
    uint32_t i = 0;
    for (void *line = other<LINE>(self, 0x6c); line; line = of<void *>(0x5d49d0, line)) tell(0x5dc5b0, line, i++);
}

// ---- 0x5d5730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_left(uint8_t *self, const uint8_t *train) {   // the line: those behind it moved up
    g_repeats_zzzzd++;
    enum : uint32_t { ALL = 0xe4, MANY = 0xe8, PLACE = 0x11c };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    for (int32_t i = *(const int32_t *)(train + PLACE); i + 1 < many(); i++) {
        uint32_t *const all = in<uint32_t *>(self, ALL);
        all[i] = all[i + 1];
        void *const trains = of<void *>(0x59acc0, other<RIDE>(self, 0x50));
        in(tell<void *>(0x5a7300, trains, in<uint32_t *>(self, ALL)[i]), PLACE) = i;
    }
    tell(0x417c20, self + ALL, many() - 1);
}

// ---- 0x946730 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__stdcall sound_named(void *to, const Block *called) {
    g_repeats_zzzzd++;
    enum : uint32_t { SOUND_NAMES = 0x133a274, SOUND = 0xf26520 };
    Found found;
    {
        const Bytes name(*called);
        if (!at(SOUND_NAMES)) ((int(__cdecl *)())0x940ea0)();
        tell(0x403e50, &found, &name, at(SOUND_NAMES), 1u);
    }
    tell(0xbd1800, to, &found);
    in(to, 0) = SOUND;
    return to;
}

// ---- 0x73e6b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { FENCED_IN = 0x510, FENCED_MANY = 0x518 };
void *__thiscall next_of_kind(uint8_t *self, uint8_t is_taken) {   // the last of them that is ready; those after it are let go of
    g_repeats_zzzzd++;
    enum : uint32_t { KIND = 0x180, WANTED = 0x52c, IS_READY = 0x70 };
    int32_t &many = in<int32_t>(self, FENCED_MANY);
    while (many > 0) {
        if (uint8_t *const its = one_of(self, FENCED_IN, many - 1).its<FENCED>()) {
            if (in(its, KIND) == in(self, WANTED) && its[IS_READY]) {
                if (is_taken) many--;
                return its;
            }
            tell(0xb885c0, its, self);
        }
        many--;
    }
    return nullptr;
}

// ---- 0x73e600 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall place_among(uint8_t *self, const void *what) {   // -1 when it is none of them
    g_repeats_zzzzd++;
    for (int32_t i = 0; i < in<int32_t>(self, FENCED_MANY); i++)
        if (one_of(self, FENCED_IN, i).its<FENCED>() == what) return i;
    return -1;
}

// ---- 0x54c410 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall keepers_leave(uint8_t *self, uint32_t what) {   // those who were on their way to it
    g_repeats_zzzzd++;
    enum : uint32_t { ID = 0x12f52bc, GOES_TO = 0x44, FLAGS = 0x40, PLACE = 0x74 };
    const Node *node = in<const Node *>(self, 0x78);
    if (!node->next) return;
    do {
        uint8_t *const its = other<ID>(node->value, 0);
        if (its && in(its, GOES_TO) == what) {
            of(0x548c40, its);
            in(its, FLAGS) &= ~3;
            in(its, PLACE) = ~0u;
            in(its, GOES_TO) = 0;
        }
        node = node->next;
    } while (node->next);
}

// ---- 0x59b880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall track_measured(uint8_t *self, uint32_t how) {   // all of its lines, into something new
    g_repeats_zzzzd++;
    void *const room = memory(0x20);
    void *const made = room ? of<void *>(0x80b630, room) : nullptr;
    for (void *line = other<LINE>(self, 0x6c); line; line = of<void *>(0x5d4970, line)) tell(0x5d9a00, line, how, made);
    return made;
}

// ---- 0x4ec920 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall name_shown(uint8_t *self, uint32_t) {   // in its box
    g_repeats_zzzzd++;
    void *const its = in<void *>(self, 0x18);
    if (!its) return;
    Text name;
    tell(0x41bea0, in<void *>(self, 0x2c), of(0x844220, &name, in(its, 0x254)));
}

// ---- 0xa32b20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Bits *place_of(uint8_t *shape, Bits *to) {   // (of any size)
    alignas(16) struct { Bits place; float most; } its;
    its.most = 3.4028235e38f;
    tell(0x843c30, shape + 0x40, &its);
    through_fpu(&to->x, &its.place.x);
    to->y = its.place.y;
    to->z = its.place.z;
    return to;
}
Bits *__thiscall shop_stands_at(uint8_t *self, Bits *to, uint32_t) {
    g_repeats_zzzzd++;
    return place_of(other<SHOP>(self, 0x40), to);
}

// ---- 0xa89180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Bits *__thiscall one_stands_at(uint8_t *self, Bits *to, int32_t which) {
    g_repeats_zzzzd++;
    enum : uint32_t { ID = 0x13cde74 };
    return place_of(one_of(self, 0x8c, which).its<ID>(), to);
}

// ---- 0x45e0e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall library_let_go(uint8_t *self) {   // and what was found in it forgotten
    g_repeats_zzzzd++;
    enum : uint32_t { LIBRARY = 0x888, FREE = 0xf260cc, FOUND = 0x1106de4, FOUND_LAST = 0x50, ROOM = 0x10f2f6c, SIZE = 0x30300 };
    if (void *const its = in<void *>(self, LIBRARY)) {
        at<int(__stdcall *)(void *)>(FREE)(its);
        nothing_at((void *)FOUND, 0, FOUND_LAST);
        in(self, LIBRARY) = 0;
    }
    ((int(__cdecl *)(void *, uint32_t))0xdde54d)(at<void *>(ROOM), SIZE);
}

// ---- 0x5ede30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall track_way_known(uint8_t *self) {   // which way round it goes, from its first corner to its last
    g_repeats_zzzzd++;
    enum : uint32_t { IS_BACKWARDS = 0x190, WAY = 0x12e };
    struct Corner { Bits place; uint32_t unknown[6]; };
    struct Corners { int32_t many; const Corner *all; };
    const uint32_t which = in(self, 0x120), from = of(0x5ebeb0, self);
    const Corners &corners = *tell<const Corners *>(0x5f2460, of<void *>(0x5ec2c0, self), from, which);
    alignas(16) const Bits first = corners.all[0].place;
    alignas(16) const Bits last = corners.all[corners.many - 1].place;
    self[WAY] = tell<uint8_t>(0x5ebf30, self, &last, &first);
    self[WAY] ^= other<PIECE>(self, 0x100)[IS_BACKWARDS];
}

// ---- 0x51b350 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall may_all_leave(uint8_t *self) {   // (the first of a set of cars, and none of them held)
    g_repeats_zzzzd++;
    enum : uint32_t { IS_ONE = 0x250, STATE = 0x384, WAITS = 0x10, KIND = 0x414, TOGETHER = 4 };
    if (!self[IS_ONE] || in(self, STATE) == WAITS) return 0;
    void *const kind = in<void *>(self, KIND);
    if (in<uint8_t>(kind, 9) < 2 || !(in(kind, 0x110) & TOGETHER)) return 1;
    if (in(of<void *>(0x560f80, other<CAR>(self, 0x168)), 0x70) != 1) return 0;
    for (int32_t i = 0; i < in<int32_t>(self, 0x7b4); i++)
        if (tell(0x518390, self, i)) return 0;
    return 1;
}

// ---- 0xa329e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall sold_out(uint8_t *self) {   // how many of the things that it sells
    g_repeats_zzzzd++;
    enum : uint32_t { SELLS = 0x9c, STATE = 0x54, IS_OUT = 5 };
    struct Sells { uint32_t unknown[0x17]; int32_t many; const uint32_t *all; };
    const auto all = [self]() -> const Sells & { return *in<const Sells *>(self, SELLS); };
    int32_t out = 0;
    for (int32_t i = 0; i < all().many; i++) {
        const uint32_t what = all().all[i];
        if (in(tell<void *>(0x591e60, other<SHOP>(self, 0x80), what), STATE) == IS_OUT) out++;
    }
    return out;
}

// ---- 0x98c880 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall colours_given(uint8_t *self) {   // to those that are still there
    g_repeats_zzzzd++;
    struct Row { uint32_t what; float how; uint32_t whose[7], last; };
    static_assert(sizeof(Row) == 0x28);
    for (int32_t i = 0; i < in<int32_t>(self, 0x48); i++) {
        const auto row = [self, i]() -> Row & { return in<Row *>(self, 0x40)[i]; };
        uint8_t *const its = other<ATTRACTION>(row().whose, 0);
        if (!its) continue;
        const Row &from = row();
        through_fpu(its + 0x1a8, &from.how);
        in(its, 0x1a4) = from.what;
    }
}

// ---- 0xb7bf00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall may_be_put_in(uint8_t *self, uint32_t where) {
    g_repeats_zzzzd++;
    enum : uint32_t { ANY = 0x94, YES = 1 };
    void *const animal = of<void *>(0xb7a5a0, self), *const group = other<GROUP>(self, 0x78);
    const uint32_t answer = tell(0xb61420, group, where, of(0xb44910, animal));
    return self[ANY] ? answer != 0 : answer == YES;
}

// ---- 0x529bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall may_stop_on(uint8_t *self, uint8_t *piece) {   // a piece of a kind to stop on
    g_repeats_zzzzd++;
    enum : uint32_t { STOPS = 2, HAS_STEPS = 0x400000, PASSES = 0x10 };
    void *const kind = in<void *>(other<RIDER>(self, 0xc0), 0x414);
    const auto shape = [piece] { return ask<uint8_t *>(piece + 0x40, 0x94); };
    if (in(shape(), 0x18) & STOPS && (in<uint8_t>(kind, 9) < 2 ? in(kind, 0x3c) : in(kind, 0x110) & PASSES)) return 0;
    uint8_t *const its = shape();
    return !(in(its, 0x18) & HAS_STEPS && in<int32_t>(its, 0xe4) >= 2 && its[0x128] & 1);
}

// ---- 0x5adf90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall train_goes_on(uint8_t *self, uint32_t time) {   // every car, then all of it
    g_repeats_zzzzd++;
    for (int32_t i = 0; i < in<int32_t>(self, 0x6b0); i++) {
        void *const car = tell<void *>(0x5a7300, self, i);
        ask(car, 0x20, time);
        tell(0x5d57f0, of<void *>(0x564420, car), car);
    }
    ask(self, 0x1a4, time);
    tell(0x59b0f0, other<RIDE>(self, 0x360), &time);
}

// ---- 0x475260 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall names_read(uint32_t from, uint32_t to) {   // and every kind of name told of it
    g_repeats_zzzzd++;
    enum : uint32_t { ALL = 0x12f00b4 };
    tell(0xcdb7b0, (void *)ALL, from, to);
    for (const uint32_t kind : (const uint32_t[]){0x10eca00, 0x10ec9fc, 0x10ec9f0, 0x10ec9ec, 0x10ec9f4, 0x10ec9f8, 0x10ec9e4, 0x10eca04, 0x10ec9e8}) tell(0xcdb970, at<void *>(kind), (uint32_t)ALL);
}

// ---- 0xb3a0b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__stdcall two_words(Block *to, Block one, Block other) {
    g_repeats_zzzzd++;
    const Text second(other), first(one);
    Text start;
    return joined(*joined(first.block, &start.block, " "), to, second.block);
}

// ---- 0x561420 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_lifts(uint8_t *self, uint32_t) {   // let go of, all that lie from its first to its last
    g_repeats_zzzzd++;
    enum : uint32_t { KIND = 0x15 };
    void *const ride = in<void *>(of<void *>(0x560f80, self), 0x6f4);
    const auto version = [ride] { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, ride)); };
    if (version()[1] < 3 || version()[0] != KIND) return;
    void *const last = of<void *>(0x5610c0, self);
    uint8_t *piece = of<uint8_t *>(0x561120, self);
    if (!last) return;
    for (; piece; piece = piece_before(piece)) {
        tell(0x5be100, piece, 0u);
        if (piece == last) return;
    }
}

// ---- 0x5c0120 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall piece_goes_at(uint8_t *self) {   // its own speed, or its ride's when it is a lift or a brake
    g_repeats_zzzzd++;
    enum : uint32_t { LIFT = 1, BRAKE = 2, LIFT_SPEED = 0x6c, BRAKE_SPEED = 0x74 };
    void *const ride = in<void *>(of<void *>(0x59acc0, of<void *>(0x5d48d0, other<LINE>(self, 0x13c))), 0x6f4);
    const auto is = [self](uint32_t what) { return in(ask<void *>(self + 0x40, 0x94), 0x10) == what; };
    const int32_t &own = in<int32_t>(self, 0x194);
    if (is(BRAKE)) return own > 0 ? own : whole(in<float>(ride, BRAKE_SPEED));
    if (is(LIFT) && own <= 0) return whole(in<float>(ride, LIFT_SPEED));
    return own;
}

// ---- 0x5cf2c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall move_shown(uint8_t *self, uint8_t is_first, int32_t which) {   // of its model's, when it has as many
    g_repeats_zzzzd++;
    void *const design = design_of(self), *const model = design ? in<void *>(design, 0x84) : nullptr;
    if (!model) return;
    const int32_t many = in<int32_t>(*in<void **>(in<void *>(model, 0xc), 0x18), 0x3c);
    if (which >= many) return;
    int32_t &shown = in<int32_t>(self, is_first ? 0x154 : 0x158);
    if (shown == which) return;
    if (shown <= 0) tell(0x869890, model, which, 1u);
    else tell(0x869950, model, shown, which);
    shown = which;
}

// ---- 0x63a9c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall page_goes_back(uint8_t *self) {   // to what was shown before it, as it ends
    g_repeats_zzzzd++;
    enum : uint32_t { SHOW = 0x6afc20, HIDE = 0x6b0990 };
    static const uint32_t TABLES[][2] = {{0, 0xf49008}, {4, 0xf48ff0}};
    tables_set(self, TABLES);
    const auto part = [self](uint32_t which) -> void *& { return in<void *>(in<void *>(self, 0xd4), which); };
    part(0xdc) = nullptr;
    if (part(0xe4)) {
        of(SHOW, part(0xe4));
        of(SHOW, part(0xe8));
        of(HIDE, part(0xec));
        of(HIDE, part(0xf0));
    }
    if (part(0xf4)) of(HIDE, part(0xf4));
    of(0x6b0ea0, self);
}

// ---- 0x532b00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <uint32_t AT, uint32_t TOLD> void platform_place(uint8_t *self, const Bits *place) {   // its own, and that of each of its parts
    in<Bits>(self, AT) = *place;
    const auto part = [self](int32_t i) { return tell<void *>(0x532930, self, i); };
    for (int32_t i = 0; i < in<int32_t>(other<STATION>(self, 0x204), 0x44); i++)
        if (part(i)) tell(TOLD, part(i), place);
}
void __thiscall platform_put(uint8_t *self, const Bits *place) {
    g_repeats_zzzzd++;
    platform_place<0x1c0, 0x737240>(self, place);
    ask(self, 0x144);
}

// ---- 0x532ca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall platform_turned(uint8_t *self, const Bits *way) {
    g_repeats_zzzzd++;
    platform_place<0x1b4, 0x737270>(self, way);
}

// ---- 0x98aec0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall oldest_firework(uint8_t is_any) {   // of those that may be ended, or of those that nothing has set off
    g_repeats_zzzzd++;
    enum : uint32_t { ALL = 0x10f0ce8, ID = 0x13ce5ec, MAY_END = 0xfc, AGE = 0x100 };
    uint8_t *best = nullptr;
    for (const Node *node = at<const Node *>(ALL); node->next; node = node->next) {
        uint8_t *const its = (uint8_t *)node->value;
        if (!its[MAY_END] || (!is_any && other<ID>(its, 0x98))) continue;
        if (!best || in<float>(its, AGE) < in<float>(best, AGE)) best = its;
    }
    return best;
}

// ---- 0x58b9d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __fastcall station_places(void *self) {   // how many along all of it, its last one counted; none when it has none
    g_repeats_zzzzd++;
    enum : uint32_t { HAS_STEPS = 0x400000 };
    void *const *const ride = &in<void *>(self, 4);
    int32_t many = 0;
    for (uint8_t *piece = of<uint8_t *>(0x5d4f10, *ride); piece; piece = piece_before(piece)) {
        void *const kind = ask<void *>(piece + 0x40, 0x94);
        if (!(in(kind, 0x18) & HAS_STEPS) || in<int32_t>(kind, 0xe4) < 2) break;
        void *const its = in<void *>(kind, 0xe8);
        if (!its) break;
        many += in<int32_t>(its, 0) - (in<uint8_t>(its, 8) ? 0 : 1);
        if (piece == of<uint8_t *>(0x5d4f70, *ride)) break;
    }
    return many > 0 ? many + 1 : 0;
}

// ---- 0x763380 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall person_waits_no_more(uint8_t *self) {
    g_repeats_zzzzd++;
    enum : uint32_t { DOES = 0x190, WAITS = 0x11, FOR = 0x1bc };
    if (in(self, DOES) != WAITS) return;
    refers_to_none(self + FOR);
    tell(0x7cd220, self, 0u, 0u);
    in(self, 0x1a4) = 0;
    ask(self, 0x13c);
    in(self, 0xb8) = in(self, 0x318);
    in(self, 0xbc) = 0;
    of(0x760810, self);
}

// ---- 0x6f22f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall visitor_leaves(uint8_t *self) {   // and is no longer among those who visit
    g_repeats_zzzzd++;
    enum : uint32_t { PERSON_PART = 0x130abd4 };
    if (void *const list = in<void *>(self, 0xa0)) tell(0x6fef60, in<void *>(list, 0x154), other<VISIT>(self, 0x84));
    if (void *const its = in<void *>(in<void *>(self, 0x74), 0xc)) of(0x7f8530, part_in(its, PERSON_PART));
}

// ---- 0xb6f5e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_unlisted(uint8_t *self, uint8_t *animal) {   // its row free for another
    g_repeats_zzzzd++;
    enum : uint32_t { SHOWN = 0xb8, ROW = 0xa0, ROWS = 0x54, FREE = 0x58, USED = 0x5c, ROOM = 0x60, GROUPS = 0x64 };
    struct Row { uint8_t is_used; uint32_t unknown; uint16_t place, group; };
    if (animal == other<ANIMAL>(self, SHOWN)) ask(self + 0x18, 0x20);
    int32_t &row = in<int32_t>(animal, ROW);
    if (row < 0) return;
    const auto rows = [self] { return in<Row *>(self, ROWS); };
    if (void *const groups = in<void *>(self, GROUPS)) {
        const Row &its = rows()[row];
        const uint32_t group = its.group;
        tell(0xb6b900, in<uint8_t *>(groups, 8) + group * 0x1c, (uint32_t)its.place);
        tell(0xb6b880, groups, group);
    }
    if (rows()[row].is_used) {
        rows()[row].is_used = 0;
        in<int32_t *>(self, FREE)[in(self, ROOM) - in(self, USED)] = row;
        in(self, USED)--;
    }
    row = -1;
}

// ---- 0xae7c50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall mesh_nameless(void *self) {
    g_repeats_zzzzd++;
    enum : uint32_t { ALL = 0x13ce548 };
    const Text none(wide_text(""));
    tell(0xae50f0, at<void *>(ALL), self, &none);
}

// ---- 0x887c90 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall list_page_ended(uint8_t *self) {   // with all that it listed
    g_repeats_zzzzd++;
    static const uint32_t TABLES[][2] = {{0, 0xf79b70}, {4, 0xf79b5c}};
    tables_set(self, TABLES);
    const auto first = [self] { return in<Node *>(self, 0x174); };
    for (Node *node = first(); node->next; node = first()) {
        unlink(node);
        deleted(node->value);
        memory_free(node);
    }
    of(0x6a3df0, self);
}

// ---- 0xb52180 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall animal_shown_at_pointer(uint8_t *self, uint32_t) {
    g_repeats_zzzzd++;
    enum : uint32_t { SCREEN = 0x12f83f0 };
    if (!part_or_none(in<void *>(in<void *>(self, 0x138), 0xc), ANIMAL)) {
        ask(self, 0xfc);
        return;
    }
    uint8_t *const pointer = in<uint8_t *>(at<void *>(SCREEN), 0xdc);
    const float place[] = {(float)((Exact)in<float>(pointer, 0x7c) - in<float>(pointer, 0xd4)), (float)((Exact)in<float>(pointer, 0x80) - in<float>(pointer, 0xd8))};
    tell(0xb51ad0, self, place);
    tell(0xb48240, in<void *>(self, 0x130), self + 0x120, (uint32_t)self[0x148]);
}

// ---- 0x982860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall named_from(void *self, Block given) {   // when there is a name
    g_repeats_zzzzd++;
    const Text name(given);
    if (name.block->length) tell(0x981dd0, of<void *>(0x982660, &name), self);
}

// ---- 0x71ded0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall told_to_follow(uint8_t *self, const Reference *whom) {   // the same as another does
    g_repeats_zzzzd++;
    enum : uint32_t { FOLLOWS = 0xa8 };
    of(0x72caf0, self);
    uint8_t *const own = self + FOLLOWS;
    forget(own);
    uint8_t *const handle = in<uint8_t *>((void *)whom, 4);
    in(handle, 8)++;
    refer(own, handle);
}

// ---- 0x5fc4f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall listed_window_begun(uint8_t *self, uint32_t scope, const Block *name) {   // with room for two at first
    g_repeats_zzzzd++;
    enum : uint32_t { ROOM = 2 };
    static const uint32_t TABLES[][2] = {{0, 0xf412e0}, {4, 0xf412cc}, {0xd4, 0xf412b8}, {0xdc, 0xf412b4}};
    tell(0x6abd90, self, scope, name);
    tables_set(self, TABLES);
    in(self, 0x144) = 0;
    in(self, 0x14c) = ROOM;
    in(self, 0x148) = ((uint32_t(__cdecl *)(uint32_t))0xbcdfd0)(ROOM * 4);
    in(self, 0x150) = 0;
    self[0x154] = 1;
    return self;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x4d50a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe8, 0x44, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZD::ViewEnds", 0x4d50a0, first_0x4d50a0, (&view_ends), &g_repeats_zzzzd);
static const uint8_t first_0x7ce8b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xf8, 0x82, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZD::GroupSits", 0x7ce8b0, first_0x7ce8b0, (&group_sits), &g_repeats_zzzzd);
static const uint8_t first_0x836530[] = {0x6a, 0xff, 0x68, 0x04, 0x00, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::StyleShown", 0x836530, first_0x836530, (&style_shown), &g_repeats_zzzzd);
static const uint8_t first_0xa996c0[] = {0x6a, 0xff, 0x68, 0x90, 0x63, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::PoolBonesFound", 0xa996c0, first_0xa996c0, (&pool_bones_found), &g_repeats_zzzzd);
static const uint8_t first_0x565dc0[] = {0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x83, 0x7e, 0x60, 0x0d, 0x0f, 0x85, 0xb4, 0x05};
REWRITE("RepeatsZZZZD::CarPasses", 0x565dc0, first_0x565dc0, (&car_passes), &g_repeats_zzzzd);
static const uint8_t first_0x566e00[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8b, 0x46, 0x60, 0x83, 0xf8, 0x3a, 0x0f, 0x84};
REWRITE("RepeatsZZZZD::CarHeldBack", 0x566e00, first_0x566e00, (&car_held_back), &g_repeats_zzzzd);
static const uint8_t first_0xaf5360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZD::SoundFollows", 0xaf5360, first_0xaf5360, (&sound_follows), &g_repeats_zzzzd);
static const uint8_t first_0xaf55a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x8b, 0x45, 0x08, 0x53, 0x56};
REWRITE("RepeatsZZZZD::SoundChanges", 0xaf55a0, first_0xaf55a0, (&sound_changes), &g_repeats_zzzzd);
static const uint8_t first_0x4f2cb0[] = {0x53, 0x8b, 0xd9, 0x8b, 0x43, 0x18, 0x55, 0xbd, 0x03, 0x00, 0x00, 0x00, 0x3b, 0xc5};
REWRITE("RepeatsZZZZD::LoopCloses", 0x4f2cb0, first_0x4f2cb0, (&loop_closes), &g_repeats_zzzzd);
static const uint8_t first_0xa13850[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZD::GuardChases", 0xa13850, first_0xa13850, (&guard_chases), &g_repeats_zzzzd);
static const uint8_t first_0x592600[] = {0x6a, 0xff, 0x68, 0xed, 0x16, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::VendorOf", 0x592600, first_0x592600, (&vendor_of), &g_repeats_zzzzd);
static const uint8_t first_0x5a3b80[] = {0x6a, 0xff, 0x68, 0x48, 0x2a, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::RideRebuilt", 0x5a3b80, first_0x5a3b80, (&ride_rebuilt), &g_repeats_zzzzd);
static const uint8_t first_0xb87cd0[] = {0x6a, 0xff, 0x68, 0xb4, 0x8d, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::StandNamed", 0xb87cd0, first_0xb87cd0, (&stand_named), &g_repeats_zzzzd);
static const uint8_t first_0x4f4b70[] = {0x6a, 0xff, 0x68, 0x1b, 0x75, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::TrackBegunAt", 0x4f4b70, first_0x4f4b70, (&track_begun_at), &g_repeats_zzzzd);
static const uint8_t first_0xb08e70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x93, 0xfa, 0xe8, 0x00, 0x64};
REWRITE("RepeatsZZZZD::AnimalPageTold", 0xb08e70, first_0xb08e70, (&animal_page_told), &g_repeats_zzzzd);
static const uint8_t first_0xae9720[] = {0x6a, 0xff, 0x68, 0xc8, 0xc9, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::SoundsSaved", 0xae9720, first_0xae9720, (&sounds_saved), &g_repeats_zzzzd);
static const uint8_t first_0x6f1e80[] = {0x53, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x9c, 0x00, 0x00, 0x00, 0x84, 0xc0, 0xb3};
REWRITE("RepeatsZZZZD::VisitEnds", 0x6f1e80, first_0x6f1e80, (&visit_ends), &g_repeats_zzzzd);
static const uint8_t first_0x66fdf0[] = {0x6a, 0xff, 0x68, 0xd3, 0x7f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::TracksAdded", 0x66fdf0, first_0x66fdf0, (&tracks_added), &g_repeats_zzzzd);
static const uint8_t first_0x7efb60[] = {0x6a, 0xff, 0x68, 0x08, 0xa2, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::UniformsFound", 0x7efb60, first_0x7efb60, (&uniforms_found), &g_repeats_zzzzd);
static const uint8_t first_0x8499a0[] = {0x8a, 0x44, 0x24, 0x04, 0x83, 0xec, 0x08, 0x56, 0x8b, 0xf1, 0x3a, 0x86, 0x94, 0x00};
REWRITE("RepeatsZZZZD::PieceLit", 0x8499a0, first_0x8499a0, (&piece_lit), &g_repeats_zzzzd);
static const uint8_t first_0x5ce040[] = {0x6a, 0xff, 0x68, 0xc8, 0x53, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::TrackText", 0x5ce040, first_0x5ce040, (&track_text), &g_repeats_zzzzd);
static const uint8_t first_0x5ed820[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZD::ToolAtStation", 0x5ed820, first_0x5ed820, (&tool_at_station), &g_repeats_zzzzd);
static const uint8_t first_0x59ad50[] = {0x8b, 0x44, 0x24, 0x04, 0xd9, 0x05, 0xe0, 0x64, 0xf2, 0x00, 0xd9, 0x00, 0x53, 0xda};
REWRITE("RepeatsZZZZD::LinesGoOn", 0x59ad50, first_0x59ad50, (&lines_go_on), &g_repeats_zzzzd);
static const uint8_t first_0x5d5730[] = {0x8b, 0x44, 0x24, 0x04, 0x55, 0x8b, 0xa8, 0x1c, 0x01, 0x00, 0x00, 0x56, 0x8b, 0xf1};
REWRITE("RepeatsZZZZD::TrainLeft", 0x5d5730, first_0x5d5730, (&train_left), &g_repeats_zzzzd);
static const uint8_t first_0x946730[] = {0x6a, 0xff, 0x68, 0x89, 0xad, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::SoundNamed", 0x946730, first_0x946730, (&sound_named), &g_repeats_zzzzd);
static const uint8_t first_0x73e6b0[] = {0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x18, 0x05, 0x00, 0x00, 0x85, 0xc0, 0x56, 0x57, 0x0f};
REWRITE("RepeatsZZZZD::NextOfKind", 0x73e6b0, first_0x73e6b0, (&next_of_kind), &g_repeats_zzzzd);
static const uint8_t first_0x73e600[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x8d, 0x18, 0x05, 0x00, 0x00, 0x83};
REWRITE("RepeatsZZZZD::PlaceAmong", 0x73e600, first_0x73e600, (&place_among), &g_repeats_zzzzd);
static const uint8_t first_0x54c410[] = {0x8b, 0x41, 0x78, 0x83, 0x38, 0x00, 0x0f, 0x84, 0x87, 0x00, 0x00, 0x00, 0x55, 0x8b};
REWRITE("RepeatsZZZZD::KeepersLeave", 0x54c410, first_0x54c410, (&keepers_leave), &g_repeats_zzzzd);
static const uint8_t first_0x59b880[] = {0x6a, 0xff, 0x68, 0x3b, 0x23, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::TrackMeasured", 0x59b880, first_0x59b880, (&track_measured), &g_repeats_zzzzd);
static const uint8_t first_0x4ec920[] = {0x6a, 0xff, 0x68, 0x28, 0x6d, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::NameShown", 0x4ec920, first_0x4ec920, (&name_shown), &g_repeats_zzzzd);
static const uint8_t first_0xa32b20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x56, 0x57, 0x8b, 0xf9, 0x8a};
REWRITE("RepeatsZZZZD::ShopStandsAt", 0xa32b20, first_0xa32b20, (&shop_stands_at), &g_repeats_zzzzd);
static const uint8_t first_0xa89180[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x18, 0x8b, 0x91, 0x8c, 0x00, 0x00};
REWRITE("RepeatsZZZZD::OneStandsAt", 0xa89180, first_0xa89180, (&one_stands_at), &g_repeats_zzzzd);
static const uint8_t first_0x45e0e0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x88, 0x08, 0x00, 0x00, 0x33, 0xf6, 0x3b, 0xc6};
REWRITE("RepeatsZZZZD::LibraryLetGo", 0x45e0e0, first_0x45e0e0, (&library_let_go), &g_repeats_zzzzd);
static const uint8_t first_0x5ede30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0x8b, 0x86};
REWRITE("RepeatsZZZZD::TrackWayKnown", 0x5ede30, first_0x5ede30, (&track_way_known), &g_repeats_zzzzd);
static const uint8_t first_0x51b350[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x50, 0x02, 0x00, 0x00, 0x84, 0xc0, 0x74, 0x13, 0x8d};
REWRITE("RepeatsZZZZD::MayAllLeave", 0x51b350, first_0x51b350, (&may_all_leave), &g_repeats_zzzzd);
static const uint8_t first_0xa329e0[] = {0x51, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x9c, 0x00, 0x00, 0x00, 0x8b, 0x50, 0x5c};
REWRITE("RepeatsZZZZD::SoldOut", 0xa329e0, first_0xa329e0, (&sold_out), &g_repeats_zzzzd);
static const uint8_t first_0x98c880[] = {0x51, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x48, 0x85, 0xc0, 0xc7, 0x44, 0x24, 0x04, 0x00};
REWRITE("RepeatsZZZZD::ColoursGiven", 0x98c880, first_0x98c880, (&colours_given), &g_repeats_zzzzd);
static const uint8_t first_0xb7bf00[] = {0x53, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x96, 0xe6, 0xff, 0xff, 0x8b, 0xd8, 0x8a, 0x86};
REWRITE("RepeatsZZZZD::MayBePutIn", 0xb7bf00, first_0xb7bf00, (&may_be_put_in), &g_repeats_zzzzd);
static const uint8_t first_0x529bd0[] = {0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xd8, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75, 0x43};
REWRITE("RepeatsZZZZD::MayStopOn", 0x529bd0, first_0x529bd0, (&may_stop_on), &g_repeats_zzzzd);
static const uint8_t first_0x5adf90[] = {0x53, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0xb0, 0x06, 0x00, 0x00, 0x33, 0xdb, 0x85};
REWRITE("RepeatsZZZZD::TrainGoesOn", 0x5adf90, first_0x5adf90, (&train_goes_on), &g_repeats_zzzzd);
static const uint8_t first_0x475260[] = {0x8b, 0x44, 0x24, 0x08, 0x8b, 0x4c, 0x24, 0x04, 0x50, 0x51, 0xb9, 0xb4, 0x00, 0x2f};
REWRITE("RepeatsZZZZD::NamesRead", 0x475260, first_0x475260, (&names_read), &g_repeats_zzzzd);
static const uint8_t first_0xb3a0b0[] = {0x6a, 0xff, 0x68, 0xa1, 0x39, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::TwoWords", 0xb3a0b0, first_0xb3a0b0, (&two_words), &g_repeats_zzzzd);
static const uint8_t first_0x561420[] = {0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x57, 0xfb, 0xff, 0xff, 0x8b, 0xb8, 0xf4, 0x06, 0x00};
REWRITE("RepeatsZZZZD::CarLifts", 0x561420, first_0x561420, (&car_lifts), &g_repeats_zzzzd);
static const uint8_t first_0x5c0120[] = {0x83, 0xec, 0x08, 0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0x54, 0x01, 0x00, 0x00};
REWRITE("RepeatsZZZZD::PieceGoesAt", 0x5c0120, first_0x5c0120, (&piece_goes_at), &g_repeats_zzzzd);
static const uint8_t first_0x5cf2c0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8a, 0x87, 0xac, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x75, 0x43};
REWRITE("RepeatsZZZZD::MoveShown", 0x5cf2c0, first_0x5cf2c0, (&move_shown), &g_repeats_zzzzd);
static const uint8_t first_0x63a9c0[] = {0x6a, 0xff, 0x68, 0xd8, 0x0e, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::PageGoesBack", 0x63a9c0, first_0x63a9c0, (&page_goes_back), &g_repeats_zzzzd);
static const uint8_t first_0x532b00[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0xcb, 0x8b, 0x11, 0x8d};
REWRITE("RepeatsZZZZD::PlatformPut", 0x532b00, first_0x532b00, (&platform_put), &g_repeats_zzzzd);
static const uint8_t first_0x532ca0[] = {0x53, 0x8b, 0x5c, 0x24, 0x08, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0xcb, 0x8b, 0x11, 0x8d};
REWRITE("RepeatsZZZZD::PlatformTurned", 0x532ca0, first_0x532ca0, (&platform_turned), &g_repeats_zzzzd);
static const uint8_t first_0x98aec0[] = {0x51, 0x53, 0x55, 0x8b, 0x2d, 0xe8, 0x0c, 0x0f, 0x01, 0x8b, 0x45, 0x00, 0x33, 0xdb};
REWRITE("RepeatsZZZZD::OldestFirework", 0x98aec0, first_0x98aec0, (&oldest_firework), &g_repeats_zzzzd);
static const uint8_t first_0x58b9d0[] = {0x53, 0x55, 0x8b, 0xd9, 0x8b, 0x4b, 0x04, 0x56, 0x33, 0xed, 0xe8, 0x31, 0x95, 0x04};
REWRITE("RepeatsZZZZD::StationPlaces", 0x58b9d0, first_0x58b9d0, (&station_places), &g_repeats_zzzzd);
static const uint8_t first_0x763380[] = {0x57, 0x8b, 0xf9, 0x83, 0xbf, 0x90, 0x01, 0x00, 0x00, 0x11, 0x0f, 0x85, 0xa7, 0x00};
REWRITE("RepeatsZZZZD::PersonWaitsNoMore", 0x763380, first_0x763380, (&person_waits_no_more), &g_repeats_zzzzd);
static const uint8_t first_0x6f22f0[] = {0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0xa0, 0x00, 0x00, 0x00, 0x85, 0xc0, 0x74, 0x65};
REWRITE("RepeatsZZZZD::VisitorLeaves", 0x6f22f0, first_0x6f22f0, (&visitor_leaves), &g_repeats_zzzzd);
static const uint8_t first_0xb6f5e0[] = {0x55, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xd0, 0x00, 0x00, 0x00, 0x84, 0xc0, 0x57, 0x75};
REWRITE("RepeatsZZZZD::AnimalUnlisted", 0xb6f5e0, first_0xb6f5e0, (&animal_unlisted), &g_repeats_zzzzd);
static const uint8_t first_0xae7c50[] = {0x6a, 0xff, 0x68, 0x63, 0xc4, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::MeshNameless", 0xae7c50, first_0xae7c50, (&mesh_nameless), &g_repeats_zzzzd);
static const uint8_t first_0x887c90[] = {0x6a, 0xff, 0x68, 0xd8, 0x46, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::ListPageEnded", 0x887c90, first_0x887c90, (&list_page_ended), &g_repeats_zzzzd);
static const uint8_t first_0xb52180[] = {0x83, 0xec, 0x08, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x87, 0x38, 0x01, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZZD::AnimalShownAtPointer", 0xb52180, first_0xb52180, (&animal_shown_at_pointer), &g_repeats_zzzzd);
static const uint8_t first_0x982860[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x68, 0xd5, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZD::NamedFrom", 0x982860, first_0x982860, (&named_from), &g_repeats_zzzzd);
static const uint8_t first_0x71ded0[] = {0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x17, 0xec, 0x00, 0x00, 0x8d, 0xbe, 0xa8, 0x00, 0x00};
REWRITE("RepeatsZZZZD::ToldToFollow", 0x71ded0, first_0x71ded0, (&told_to_follow), &g_repeats_zzzzd);
static const uint8_t first_0x5fc4f0[] = {0x6a, 0xff, 0x68, 0x48, 0x7e, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZD::ListedWindowBegun", 0x5fc4f0, first_0x5fc4f0, (&listed_window_begun), &g_repeats_zzzzd);
