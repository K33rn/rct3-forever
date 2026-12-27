// Many kinds again: emitters begun, rides moved on, partners and squares looked for, sounds of turning, deals step by step, folders read, pieces that may go, squares before a thing, texts that fit, sprites added, crosses drawn in the scene, meshes shown, births, the weather heard, labels drawn, one of many chosen.
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "sound_begun.h"
#include "drawn_alike.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzzb;

template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
struct Rect { float left, top, right, bottom; };
struct Place { uint32_t x, y, z; };   // (as it is, not reckoned with)
enum : uint32_t { WRITER = 0x12f84c8, MAP = 0x130625c, WAYS = 0x1309e20, TIMES_TABLE = 0x1341930, PEOPLE = 0x12f4e4c };

void *writer_there() {   // (it keeps itself)
    if (!at(WRITER))
        if (void *const room = memory(0x38)) of(0x699ea0, room);
    return at<void *>(WRITER);
}
void *square_at(const void *place) { return tell<void *>(0x71b370, one_of(MAP, 0xd0, 0x7232c0), place, 0u); }

// the way from one square to another
struct Ends { const void *from, *to; uint8_t a, b, c, unused; uint16_t d, unused12; uint32_t unknown[2]; };
static_assert(sizeof(Ends) == 0x18);
struct Way {
    uint8_t words[0xc];
    Way() { of(0x7e50e0, this); }
    Way(const Way &) = delete;
    ~Way() { of(0x7e5100, this); }
    int32_t length() const { return *(const int16_t *)(words + 6); }
};
void *ways() {
    if (!at(WAYS)) {
        void *const room = memory(0x10);
        at(WAYS) = room ? of(0x7e6ea0, room) : 0;
    }
    return at<void *>(WAYS);
}

struct Referring {   // to an object, for a while
    uint32_t words[5];
    explicit Referring(void *object) { tell(0x40f6e0, words, object); }
    Referring(const Referring &) = delete;
    ~Referring() { of(0x40f730, words); }
};
void refers_to(void *self, uint32_t offset, void *object) {   // from here on
    uint8_t *const reference = (uint8_t *)self + offset;
    forget(reference);
    refer(reference, of<uint8_t *>(0x805700, object));
}
void array_ended(void *all, uint32_t size, uint32_t end) {   // (how many there are is kept before them)
    uint32_t *const before = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *before, end);
    freed(before);
}
void named(Block &text, const char *name) {
    const Text made(wide_text(name));
    text_shared(text, made.block);
}

// a sound where something is, heard from near to far
uint8_t *sound_near(uint32_t which, const Place &place, const char *name, float far_off, uint8_t **kept_at) {
    enum : uint32_t { IS_OWN = 0x13, NAME = 0x44, ITS_NEAR = 0x80, ITS_FAR = 0x84 };
    const Place still = {};
    uint8_t *const sound = (uint8_t *)made_new(SOUND_SIZE, 0x47d160, 0u, 0u, which, &place, &still, 0u);
    if (kept_at) *kept_at = sound;
    named(in<Block>(sound, NAME), name);
    in<float>(in<void *>(sound, SOUND_ITS), ITS_NEAR) = 20;
    in<float>(in<void *>(sound, SOUND_ITS), ITS_FAR) = far_off;
    sound_loud(sound, 0.5f);
    return sound;
}

// ---- 0x9c7fe0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall trail_begun(uint8_t *self) {   // its particles, its phases, its sound and its look by its name
    g_repeats_zzzzzzb++;
    struct Phase { float height, time; uint32_t unknown[0x1c]; int32_t last; uint32_t unknown7C[5]; };
    static_assert(sizeof(Phase) == 0x90 && offsetof(Phase, last) == 0x78);
    enum : uint32_t { EVERY = 0x4c, GIVEN = 0x54, GIVEN_MANY = 0x58, SOUND_NAME = 0x5c, LONG = 4, PHASES = 0x94, PHASES_MANY = 0x9c, NOW = 0xa0, BEFORE = 0xa4, ALL = 0xcc, MANY = 0xd0, SOUND = 0xd4, WHOSE = 0xd8, NAME = 0x120, NUMBER = 0x124, LOOK = 0x1b0, IS_LISTED = 0x1b4, PARTICLES = 0x1341548, REFERENCE = 0x14 };
    constexpr float LEAST_TIME = 0.05f, LOWEST = -100;
    if (in<float>(self, EVERY) < LEAST_TIME) in<float>(self, EVERY) = LEAST_TIME;
    const int32_t many = in<int32_t>(self, GIVEN_MANY);
    if (void *const before = in<void *>(self, ALL)) {
        freed(before);
        in(self, ALL) = 0;
    }
    if (many) in<void *>(self, ALL) = room_for_many(many * 4);
    in<int32_t>(self, MANY) = many;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const its = part_of(&in(in<uint8_t *>(self, GIVEN), i * REFERENCE + 4), PARTICLES);
        const auto one = [=]() -> uint8_t *& { return in<uint8_t **>(self, ALL)[i]; };
        one() = its;
        made_known(one());
        tell(0x9cbc50, one(), in(self, WHOSE));
    }
    in<float>(self, NOW) = in<float>(self, BEFORE) = -1;
    for (int32_t i = 0; i < in<int32_t>(self, PHASES_MANY); i++) {
        Phase &phase = in<Phase *>(self, PHASES)[i];
        phase.last = -1;
        if (phase.time < LEAST_TIME) phase.time = LEAST_TIME;
        if (phase.height < LOWEST) phase.height = 0;
    }
    const auto keeper = [] { return called<void *>(0x477680); };
    in(self, SOUND) = in(in<void *>(self, SOUND_NAME), LONG) ? tell(0x9cea90, keeper(), self + SOUND_NAME) : 0;
    Block &name = in<Block>(self, NAME);
    if (const int32_t number = in<int32_t>(self, NUMBER); number != -1) {
        char words[0x14];
        print(words, number > 9 ? "_%d" : "_0%d", number);
        const Text more(wide_text(words));
        Text whole_name;
        text_shared(name, *joined(name, &whole_name.block, more.block));
        in<int32_t>(self, NUMBER) = -1;
    }
    Found look;
    {
        const Bytes in_bytes(name);
        Source source;
        tell(0x9868d0, &look, &in_bytes, tell(0x8fc950, keeper(), &source), 1u);
    }
    in<void *>(self, LOOK) = look.its;
    if (!self[IS_LISTED]) {
        tell(0x9ceb80, keeper(), self);
        self[IS_LISTED] = 1;
    }
}

// ---- 0x4b1920 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall ride_moved_on(uint8_t *self, uint32_t, uint32_t) {   // from waiting for riders to starting, and from there to running
    g_repeats_zzzzzzb++;
    enum : uint32_t { SHOW_PART = 0x13ce5ec, RIDERS = 0xcc, RIDER_STATE = 0xb0, SEATED_MANY = 0x3e8, SEATS = 0x10c, STATE = 0x354, TIME = 0x360, KIND = 0x70, GATE = 0x140, SHOW = 0x418, FLAGS = 0xe4, LEAST_WAIT = 0x284, MOST_WAIT = 0x288, WATCH = 0x12f523c };
    enum State : uint32_t { WAITS = 0, STARTS = 3, RUNS = 4 };
    enum Kind : uint32_t { FREE = 1, TIMED = 2 };
    enum Rider : uint32_t { COMES = 2, IS_SEATED = 3 };
    enum Gate : uint32_t { WHOSE = 0x18, IS_OPEN = 0x3c, IS_MOVING = 0x5c };
    enum Flag : uint32_t { MAY_BE_WATCHED = 1 << 3, IS_WATCHED = 1 << 7, HAS_LEAST = 1 << 10, STARTS_WITH_SOME = 1 << 12 };
    const auto each = [self](auto does) {
        for (const Node *one = in<const Node *>(self, RIDERS); one && one->next; one = one->next) does((uint8_t *)one->value);
    };
    int32_t seated = 0, coming = 0, others = 0;
    each([&](uint8_t *rider) {
        const uint32_t state = in(rider, RIDER_STATE);
        if (state == IS_SEATED) {
            seated++;
            return;
        }
        others++;
        if (state == COMES) coming++;
    });
    if (coming + seated >= ask<int32_t>(self, SEATS))
        each([](uint8_t *rider) {
            if (in(rider, RIDER_STATE) == COMES) tell(0x4d2800, rider, (uint32_t)IS_SEATED, 0u);
        });
    if (seated != in<int32_t>(self, SEATED_MANY)) in<int32_t>(self, SEATED_MANY) = seated;
    ask(self, SEATS);
    uint8_t *const gate = self + GATE;
    const auto is_shut = [gate] { return !ask<uint8_t>(gate, IS_OPEN) && !ask<uint8_t>(gate, IS_MOVING); };
    const auto show = [self] { return other<SHOW_PART>(self, SHOW); };
    const auto becomes = [self](State state) {
        if (in(self, STATE) == state) return;
        in(self, STATE) = state;
        in(self, TIME) = 0;
    };
    const auto kind = [self] { return in(self, KIND); };
    switch (in(self, STATE)) {
    case RUNS: tell(0x4ace60, self, 0u); return;
    case STARTS:
        if (kind() == TIMED && is_shut() && !of<uint8_t>(0xaf08c0, show())) return;
        of(0x4b0760, self);
        becomes(RUNS);
        return;
    case WAITS: break;
    default: return;
    }
    if (kind() != TIMED || !is_shut()) of(0x4b0760, self);
    if (kind() == TIMED) {
        if (!(in(self, FLAGS) & HAS_LEAST)) {
            const int32_t least = tell<int32_t>(0x52f860, self, ask(self, SEATS));
            const auto waited = [self](uint32_t limit) { return (Exact)in<float>(self, TIME) >= (Exact)in<int32_t>(self, limit); };
            if (!waited(LEAST_WAIT)) return;
            if (seated < least || others)
                if (in<int32_t>(self, MOST_WAIT) < 0 || !waited(MOST_WAIT)) return;
            if (!is_shut()) return;
        } else {
            tell(0x4afa30, self, seated, others);
            return;
        }
    } else if (kind() != FREE) return;
    of(0xaf08b0, show());
    becomes(STARTS);
    if (kind() != FREE) {
        if (others && !(in(self, FLAGS) & STARTS_WITH_SOME)) return;
        if (!is_shut()) return;
    }
    if (!(in(self, FLAGS) & MAY_BE_WATCHED)) return;
    in(self, FLAGS) |= IS_WATCHED;
    const Referring seen(ask<void *>(gate, WHOSE));
    if (!at(WATCH)) made_new(0xf0, 0x54bc30, 0u, 0u, 0u);   // (it keeps itself)
    tell(0x552200, at<void *>(WATCH), seen.words, 1u);
}

// ---- 0x7aa9c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall partner_found(uint8_t *self) {   // the first of the staff who is not a guest, not busy, and can be walked to; or nobody
    g_repeats_zzzzzzb++;
    enum : uint32_t { ALL = 0x10f0650, GUEST = 0x130ab8c, STATE = 0x190, BUSY = 1, PLACE = 0x80, PARTNER = 0x1bc, FAR_OFF = 0x13 };
    const auto may_not = [self](void *one, uint32_t how) {
        const Referring its(one);
        return tell<uint8_t>(0x7a8f30, self, its.words, how) != 0;
    };
    for (const Node *node = at<const Node *>(ALL); node && node->next; node = node->next) {
        uint8_t *const one = (uint8_t *)node->value;
        if (!one || one == self || part_in(one, GUEST) || in(one, STATE) == BUSY) continue;
        const Place from = in<Place>(self, PLACE);
        const void *const square = square_at(&from);
        if (!square) continue;
        const Place to = in<Place>(one, PLACE);
        if (const void *const its_square = square_at(&to)) {
            const Ends ends = {square, its_square, 0, 0, 0xff, 0, 0xffff, 0, {}};
            Way way;
            if (!tell<uint8_t>(0x7e8ca0, ways(), &ends, &way, 1u, 1.0f, 0.5f)) {
                if (!may_not(one, 0)) return false;
                continue;
            }
        }
        if (may_not(one, FAR_OFF)) continue;
        refers_to(self, PARTNER, one);
        return true;
    }
    return false;
}

// ---- 0x5c9640 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall car_becomes(uint8_t *self, int32_t state) {   // with the sounds of one that begins to turn
    g_repeats_zzzzzzb++;
    enum : uint32_t { STATE = 0x21c, SINCE = 0x22c, TURN_SOUND = 0x398, BODY = 0x40, ITS_KIND = 0x94, RIDE_OF = 0x94, PLACE = 0x120, BEGINS = 0x12fe488, GOES_ON = 0x12fbee8, ENDED = 0x1c };
    enum Kind : uint32_t { NUMBER = 0x10, FLAGS = 0x18, HAS_MANY = 1 << 22, STATES = 0x8c, STATES_MANY = 0x8c, STATES_ALL = 0x90, HOW_MANY = 0xe4, FIRST_TURNING = 0x5d, LAST_TURNING = 0x5f };
    enum : int32_t { TURNS = 4, OWN_STATES = 9 };
    const auto kind = [self] { return ask<uint8_t *>(self + BODY, ITS_KIND); };
    if (state != in<int32_t>(self, STATE)) {
        const auto begins_to_turn = [&] {
            if (in(self, TURN_SOUND) || state != TURNS) return false;
            const uint32_t number = in(kind(), NUMBER);
            if (number < FIRST_TURNING || number > LAST_TURNING) return false;
            uint8_t *const before = of<uint8_t *>(0x5c7000, self);
            return !before || !in(before, TURN_SOUND);
        };
        const bool is_turning = begins_to_turn();
        in(self, SINCE) = 0;
        if (is_turning) {
            const Place place = in<Place>(other<ATTRACTION>(self, RIDE_OF), PLACE);
            uint8_t *const once = sound_near(at(BEGINS), place, "RTCRotateStart", 120, nullptr);
            once[0x13] = 1;
            sound_begun(once);
            sound_near(at(GOES_ON), place, "RTCRotateLoop", 110, &in<uint8_t *>(self, TURN_SOUND));
            tell(0x40f140, in<void *>(self, TURN_SOUND), 1u);
        }
    }
    in<int32_t>(self, STATE) = state;
    uint8_t *const its = kind();
    int32_t lasts = -1;
    if (!(in(its, FLAGS) & HAS_MANY) || in(its, HOW_MANY) == 1) {
        if (state < OWN_STATES) lasts = in<int32_t>(its, STATES + state * 4);
    } else if (state < in<int32_t>(its, STATES_MANY)) lasts = in<const int32_t *>(its, STATES_ALL)[state];
    if (lasts >= 0) return;
    switch (state) {
    case 1: case 3: case 4: case 6: case 8: case 10: ask(self, ENDED); break;
    default: break;
    }
}

// ---- 0x7972a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall deal_goes_on(uint8_t *self, float time) {   // up to the stall, what is sold taken, away again
    g_repeats_zzzzzzb++;
    enum : uint32_t { STALL = 0x1c0, OBJECT = 0xc, IN_STALL = 0x130b454, WAITS_FOR = 0x5c, PLACE = 0x120, STATE = 0x190, STEP = 0x194, WAITED = 0x1a4, MOTION = 0xb8, MOTION_TIME = 0xbc, SPEED = 0x118, STANDS = 0x318, DEALS = 0x508, LASTS = 0xfc35d8 };
    enum : uint32_t { NOTHING = 0, DEALING = 15 };
    enum Step : uint32_t { BEGINS, TURNS, WALKS, NEARS, TAKES, LEAVES, DONE };
    enum : uint32_t { MOVES = 0xdc, STANDS_STILL = 0x13c, TAKING = 0xca, TURNED_AWAY = 1, TURNED_TO = 2 };
    uint8_t *in_stall = nullptr, *stall = nullptr;
    if (void *const object = in<void *>(in<void *>(self, STALL), OBJECT)) {
        in_stall = part_in(object, IN_STALL);
        stall = of<uint8_t *>(0x833850, in_stall);
    } else in(self, STATE) = NOTHING;
    const auto is_at = [self](Step step) { return in(self, STATE) == DEALING && in(self, STEP) == step; };
    const auto looks = [self] { of(0x7c3100, self); };
    const auto place = [&] { return in<Place>(stall, PLACE); };
    const auto given_up = [&] {
        in(self, STATE) = NOTHING;
        in(in_stall, WAITS_FOR) = 0;
    };
    const auto moves_on = [&](Step step) {
        in(self, STEP) = step;
        looks();
        ask(self, MOVES);
    };
    const auto moves_as = [self](uint32_t motion) {
        in(self, MOTION) = motion;
        in(self, MOTION_TIME) = 0;
    };
    if (is_at(BEGINS)) {
        const Place to = place();
        if (tell<uint8_t>(0x7c9e60, self, &to)) {
            in(self, STATE) = DEALING;
            moves_on(TURNS);
        } else given_up();
    }
    if (is_at(TURNS)) {
        looks();
        const uint32_t turned = tell(0x7c4970, self, time);
        if (turned == TURNED_AWAY) given_up();
        else if (turned == TURNED_TO) {
            in(self, STEP) = WALKS;
            ask(self, STANDS_STILL);
            moves_as(in(self, STANDS));
        }
    }
    if (is_at(WALKS)) {
        const Place to = place();
        if (!tell<uint8_t>(0x7c6280, self, &to, time + time, 0u)) moves_on(NEARS);
    }
    if (is_at(NEARS)) {
        looks();
        const Place to = place();
        if (!tell<uint8_t>(0x7c2970, self, &to, kept((Exact)time * in<float>(self, SPEED)), 0.75f)) {
            in(self, STEP) = TAKES;
            moves_as(TAKING);
        }
    }
    if (is_at(TAKES) && in<float>(self, MOTION_TIME) > at<const float>(LASTS + in(self, MOTION) * 4)) {
        of(0x818f50, in_stall);
        in(in_stall, WAITS_FOR) = 0;
        in(self, DEALS)++;
        ask(self, STANDS_STILL);
        moves_as(in(self, STANDS));
        in(self, STEP) = LEAVES;
        tell(0x7cd220, self, 0u, 0u);
    }
    if (is_at(LEAVES)) moves_on(DONE);
    if (is_at(DONE)) {
        looks();
        in(self, STATE) = NOTHING;
    }
    if (in(self, STATE) == NOTHING) in(self, WAITED) = 0;
}

// ---- 0x68c930 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall reading_shown(uint8_t *self, const float *time) {   // how many files are read so far; when all are, for a while, then no more
    g_repeats_zzzzzzb++;
    enum : uint32_t { LIST = 0x10, FILES = 0x16c, FILES_MANY = 0x170, LABEL = 0x2c, READ_MANY = 0x17c, IS_READ = 0x180, LEFT = 0x184, THEN = 0x188, LABEL_COLOUR = 0xe0, LABEL_TEXT = 0x114, BLACK = 0xff000000, HOW_MANY = 0x13048f0, ALL_READ = 0x1301844 };
    constexpr float SHOWN_FOR = 3;
    uint16_t words[0x80], format[0x80];
    void *const list = in<void *>(self, LIST);
    const auto label = [self] { return in<uint8_t *>(self, LABEL); };
    const auto written = [](uint16_t *to, const Text &text) { ((void(__fastcall *)(uint16_t *, const Block *))0xcd21a0)(to, &text.block); };
    const auto fades = [&](float how) {
        uint32_t colour;
        tell(0x402bf0, &colour, how, how, how);
        in(label(), LABEL_COLOUR) = colour;
    };
    if (in<int32_t>(self, READ_MANY) < in<int32_t>(list, FILES_MANY)) {
        of(0x68c770, in<void **>(list, FILES)[in(self, READ_MANY)]);
        in(self, READ_MANY)++;
        in(label(), LABEL_COLOUR) = BLACK;
        const Text how(wide_or_none(at<const uint16_t *>(HOW_MANY)));
        written(format, how);
        ((void(__cdecl *)(uint16_t *, const uint16_t *, uint32_t, uint32_t))0xbcfe30)(words, format, in(self, READ_MANY), in(in<void *>(self, LIST), FILES_MANY));
    } else {
        if (!self[IS_READ]) {
            void *const then = in<void *>(self, THEN);
            if (then && in(then, 4)) of(0x456aa0, then);
            self[IS_READ] = 1;
            in<float>(self, LEFT) = SHOWN_FOR;
        }
        if (!in(in<void *>(self, LIST), FILES_MANY)) {
            in(label(), LABEL_COLOUR) = BLACK;
            const auto none = [] {
                const GameTextRef found("FD_NoFiles");
                return words_of(found);
            };
            written(words, Text(none()));
        } else if (in<float>(self, LEFT) >= 0) {
            const Exact left = (Exact)in<float>(self, LEFT) - *time;
            in<float>(self, LEFT) = kept(left);
            const Exact gone = left < 1.0f ? 1.0f - left : 0.0f;
            fades(gone < 1.0f ? kept(gone) : 1);
            const Text how(wide_or_none(at<const uint16_t *>(ALL_READ)));
            written(format, how);
            ((void(__cdecl *)(uint16_t *, const uint16_t *))0xbcfe30)(words, format);
        } else {
            fades(1);
            ((void(__cdecl *)(uint16_t *, const char *))0xbcfe60)(words, "");
        }
    }
    const Text text(wide_text((const uint16_t *)words));
    text_shared(in<Block>(label(), LABEL_TEXT), text.block);
}

// ---- 0x5e0c10 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall piece_may_go(uint8_t *self, int32_t from, uint8_t *piece, bool is_after, bool is_placed) {   // to the place of the train beside that one
    g_repeats_zzzzzzb++;
    struct Row { uint32_t unknown[5]; uint8_t *car; uint32_t kind; int32_t number; uint32_t unknown20; };
    static_assert(sizeof(Row) == 0x24 && offsetof(Row, kind) == 0x18);
    enum : uint32_t { TRACK_MANY = 0x70, IS_FREE = 0x390, ROWS = 0x154, ROWS_MANY = 0x158, PIECES = 0xe4, PIECES_MANY = 0xe8, LONG = 0x114, HIGHS = 0x110, CARS = 0xdc, CAR_SIZE = 0x1c, PIECE_KIND = 0x60, PIECE_HIGH = 0x6c };
    enum RowKind : uint32_t { SHUT = 3, OF_PIECE, OF_CAR };
    enum PieceKind : uint32_t { MAY_BE_TAKEN = 0x26, FIRST_BRAKE = 0x2f, LAST_BRAKE = 0x31, LIFT = 0x44 };
    enum Car : uint32_t { BODY = 0x40, ITS_KIND = 0x94, NUMBER = 0x10, STATE = 0x21c, NEXT_STATE = 0x224, FIRST_TURNING = 0x5d, LAST_TURNING = 0x5f };
    const auto track = [self] { return of<uint8_t *>(0x59acc0, of<void *>(0x5d48d0, self)); };
    const auto is_ring = [self] { return of<uint8_t>(0x5d97a0, self) != 0; };
    const auto piece_at = [self](int32_t i) { return tell<uint8_t *>(0x5d4df0, self, i); };
    const auto is_flat = [](void *its) { return of<uint8_t>(0x5657d0, its) != 0; };
    const auto high = [](void *its) { return kept(of<Exact>(0x5657b0, its)); };
    const auto rises = [](void *its) { return of<Exact>(0x55f580, its); };
    if (!in(track(), TRACK_MANY) && !of(0x4c13c0, track())) return false;
    int32_t i = from + (is_after ? 1 : -1);
    if (i >= in<int32_t>(self, ROWS_MANY)) {
        if (!is_ring()) return !is_placed;
        i = 0;
    } else if (i < 0) {
        if (!is_ring()) return !is_placed;
        i = in<int32_t>(self, ROWS_MANY) - 1;
    }
    Row *const row = in<Row *>(self, ROWS) + i;
    if (row->kind == OF_PIECE && in(tell<void *>(0x5d6860, self, row->number), PIECE_KIND) != MAY_BE_TAKEN) return false;
    if (row->kind == SHUT) return false;
    if (!in<uint8_t>(track(), IS_FREE) && !is_placed && !is_flat(piece)) {
        if (in(piece, PIECE_KIND) == LIFT) {
            if (is_ring() || in<int32_t>(self, LONG) < 1) return false;
            uint8_t *const first = piece_at(0);
            if (!first || !is_flat(first)) return true;
            const float most = high(first);
            return !(rises(first) + in<float>(in<void *>(self, HIGHS), 0x10) > most);
        }
        for (int32_t k = 0; k < in<int32_t>(self, PIECES_MANY); k++) {
            const uint32_t kind = in(piece_at(k), PIECE_KIND);
            if (kind >= FIRST_BRAKE && kind <= LAST_BRAKE) return false;
        }
        uint8_t *const first = piece_at(0);
        if (!is_flat(first)) return true;
        const float low = in<float>(first, PIECE_HIGH), most = high(first);
        return !(rises(first) * 1.5f + low > most);
    }
    if (row->kind == OF_CAR) {
        uint8_t *const car = row->car;
        const uint32_t number = in(ask<void *>(car + BODY, ITS_KIND), NUMBER);
        const auto turns = [](uint32_t state) { return state == 6 || state == 7; };
        if (number >= FIRST_TURNING && number <= LAST_TURNING && (turns(in(car, STATE)) || turns(in(car, NEXT_STATE)))) {
            for (int32_t k = 0; k < in<int32_t>(self, PIECES_MANY); k++) {
                uint8_t *const its_track = track();
                uint8_t *const one = tell<uint8_t *>(0x5a7300, its_track, in<const uint32_t *>(self, PIECES)[k]);
                if (one != piece && one != of<uint8_t *>(0x5c1530, car) && tell<uint8_t>(0x5dea80, row, one)) return false;
            }
            return true;
        }
        if (in(car, STATE) != 2) return false;
        const int32_t next = in<int32_t>(car, NEXT_STATE);
        if (next != -1 && next != 2) return false;
        if (uint8_t *const before = of<uint8_t *>(0x5c7000, car)) {
            const auto is_let = [](uint32_t state) { return state != 4 && state != 8 && state != 10; };
            if (!is_let(in(before, STATE)) || !is_let(in(before, NEXT_STATE))) return false;
        }
    } else if (!in<uint8_t>(track(), IS_FREE) || in<int32_t>(self, PIECES_MANY) <= 1) return true;
    const auto its_car = [&] { return other<CAR>(in<uint8_t *>(self, CARS), i * CAR_SIZE); };
    return !its_car() || its_car() == piece;
}

// ---- 0x68c370 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall file_listed(uint8_t *self, int32_t which, const Block *folder, const Block *name, uint32_t date) {   // a row for it, below those before, not read yet
    g_repeats_zzzzzzb++;
    enum : uint32_t { HAS_ALL = 0x17c, OWNER = 0x180, IS_OLD = 0x2e5, ROWS = 0x16c, HIGH = 0x160, SIZE = 0x100, WIDE = 0x10eed98, ROW_HIGH = 0x10eed9c, HOW_HELD = 6 };
    constexpr float EVERY = 78;
    self[HAS_ALL] = 0;
    Text path;
    {
        Text in_folder;
        joined(*joined(*folder, &in_folder.block, "\\"), &path.block, *name);
    }
    uint32_t row = 0;
    if (void *const room = memory(SIZE)) {
        const char *const NOT_READ = "<Scanning...>";
        const Text first(wide_text(NOT_READ)), second(wide_text(NOT_READ)), third(wide_text(NOT_READ));
        uint8_t *const owner = in<uint8_t *>(self, OWNER);
        row = tell(0x68b800, room, 0u, 0u, owner, name, (uint32_t)(which % 2 == 0), date, (uint32_t)owner[IS_OLD], &third.block, &second.block, &first.block, 0u);
    }
    in<uint32_t *>(self, ROWS)[which] = row;
    const Exact top = (Exact)in<float>(self, HIGH) - (Exact)(which + 1) * EVERY;
    const Rect where = {0, kept(top), at<const float>(WIDE), kept(top + at<const float>(ROW_HIGH))};
    tell(0x6b1640, in<void **>(self, ROWS)[which], (uint32_t)HOW_HELD, self, &where);
}

// ---- 0xba05d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall sides_begun(uint8_t *self, uint8_t *owner, uint8_t *maker, int32_t x, int32_t z, uint32_t how, uint32_t what) {   // what is on both sides of a square's edge, when it is a wall
    g_repeats_zzzzzzb++;
    enum : uint32_t { MAKER = 0x13d0264, IS_KNOWN = 4, LAST = 0x20, FULL = 0x24, IS_ON = 0x40, NODE = 0x48, OWNER = 0x54, OPENED = 0x58, NOW = 0x5c, IS_WALL = 0x60, NEAR_SIDE = 0x64, FAR_SIDE = 0x7c, PLACE = 0x90, SIDE = 3, KINDS = 0x1c, WALL = 0x18 };
    static const uint32_t TABLES[][2] = {{0x48, 0xf36cdc}, {0, 0xf9cf50}, {8, 0xf9cf44}, {0x2c, 0xf9cf28}, {0x48, 0xf9cf1c}};
    struct Side { uint32_t table; float level; uint8_t is_set, unused[3]; uint32_t unknownC[2]; Side *owner; };
    static_assert(sizeof(Side) == 0x18);
    struct Seen {   // what is at one side of a square
        uint32_t words[0x75];
        void *its;
        uint32_t more[2];
        Seen(int32_t x, int32_t z, uint32_t what, uint32_t side) { tell(0xb98420, this, x, z, what, side); }
        Seen(const Seen &) = delete;
        ~Seen() { of(0x4882d0, this); }
    };
    static_assert(offsetof(Seen, its) == 0x1d4);
    tell(0x86df00, self, owner, maker ? maker : at<uint8_t *>(MAKER), 1u);
    tables_set(self, TABLES);
    in<void *>(self, OWNER) = self;
    in(self, OPENED) = in(self, NOW) = 0;
    self[IS_WALL] = (how & KINDS) == WALL;
    Side &near_side = in<Side>(self, NEAR_SIDE), &far_side = in<Side>(self, FAR_SIDE);
    for (Side *side = &near_side; side <= &far_side; side++) {
        side->table = 0xf6ac88, side->level = 0, side->is_set = 1, side->owner = side;
        side->unknownC[0] = side->unknownC[1] = 0;
    }
    if (!maker) at<uint8_t *>(MAKER)[IS_KNOWN] = 1;
    self[IS_ON] = 1;
    of(0x865500, owner);
    tell(0x860530, owner, self + NODE);
    in(self, LAST) = 0;
    in(self, FULL) = 0x4000000;
    if (self[IS_WALL]) {
        const uint32_t side = how & SIDE;
        const int32_t across = side == 0 ? -1 : side == 2 ? 1 : 0, along = side == 1 ? 1 : side == 3 ? -1 : 0;
        const auto seen_at = [&](Side &to, Seen &seen, int32_t at_x, int32_t at_z) {
            tell(0x48c620, called<void *>(0x44cc40), at_x, at_z, &seen);
            if (!seen.its) return;
            const Place place = in<Place>(owner, PLACE);
            to.level = kept(tell<Exact>(0x5bf510, seen.its, &place));
            tell(0x73ee30, seen.its, &to);
        };
        Seen here(x, z, what, side);
        seen_at(near_side, here, x, z);
        Seen there(x + across, z + along, what, side ^ 2);
        seen_at(far_side, there, x + across, z + along);
        in(self, NOW) = 0;
        near_side.is_set = far_side.is_set = 1;
    }
    in(self, 0x4c) = in(self, 0x50) = 0;
    return self;
}

// ---- 0x79b5d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall nearest_thing(const float *place, void *who, float reach, uint32_t kinds, Way *way_there) {   // the one with the shortest way to it
    g_repeats_zzzzzzb++;
    enum : uint32_t { LAND = 0x1311650, SQUARES = 0x54, OF_LAND = 90, THINGS = 0x1306bc8, FIRST = 0x1306be0, LAST = 0x1306be4, COUNTED = 0x1306bcc, NOT_COUNTED = 0x1306bd8 };
    enum Thing : uint32_t { PLACE = 0x50, IS_TAKEN = 0xa8, KINDS = 0xb4, X = 0xb8, Z = 0xb9 };
    enum : int32_t { FARTHEST = 99999999 };
    const auto land = [] { return at<void *>(LAND); };
    if (!at(LAND)) {
        made_new(0x98, 0x8d63a0, 0u, 0u, 0u);
        made_known(land());
        tell(0x8d41b0, land(), (uint32_t)OF_LAND, (uint32_t)OF_LAND);
    }
    void *const its_land = land();
    made_known(its_land);
    void *const squares = in<void *>(its_land, SQUARES);
    one_of(MAP, 0xd0, 0x7232c0);
    void *const map = at<void *>(MAP);
    const auto square_of = [squares](float x, float z, uint8_t *to_x, uint8_t *to_z) { tell(0x8bcc90, squares, x, z, to_x, to_z); };
    const void *const from = tell<const void *>(0x71b370, map, place, 0u);
    uint8_t from_x = 0, from_z = 0;
    if (!from) square_of(place[0], place[2], &from_x, &from_z);
    uint8_t least_x, least_z, most_x, most_z;
    square_of(kept((Exact)place[0] - reach), kept((Exact)place[2] - reach), &least_x, &least_z);
    square_of(kept((Exact)place[0] + reach), kept((Exact)place[2] + reach), &most_x, &most_z);
    uint8_t *nearest = nullptr;
    int32_t shortest = FARTHEST;
    if (at(COUNTED) == at(NOT_COUNTED)) return nearest;
    const auto things = [] { return at<uint8_t **>(THINGS); };
    for (uint8_t **one = things() + at(FIRST); one < things() + at(LAST); one++) {
        if (!*one || in(*one, IS_TAKEN) || (kinds && !(in(*one, KINDS) & kinds))) continue;
        const void *const to = tell<const void *>(0x71b370, map, *one + PLACE, 0u);
        uint8_t *const thing = *one;
        const uint8_t x = thing[X], z = thing[Z];
        const bool is_within = x >= least_x && x <= most_x && z >= least_z && z <= most_z;
        if (who && !tell<uint8_t>(0x7ae680, who, (uint32_t)x, (uint32_t)z)) continue;
        if (!is_within || !to) continue;
        Way way;
        Ends ends = {from, to, 0, 0, 0xff, 0, 0xffff, 0, {}};
        if (!from) {
            Ends made;
            ends = *tell<const Ends *>(0x79adf0, &made, (uint32_t)from_x, (uint32_t)from_z, to, 0u, 0xffffu);
        }
        int32_t length = FARTHEST + 1;
        if (tell<uint8_t>(0x7e8ca0, ways(), &ends, &way, 1u, 1.0f, 0.0f)) length = way.length();
        if (length < shortest) {
            nearest = *one;
            shortest = length;
            if (way_there) tell(0x7e5190, way_there, &way);
        }
        if (!shortest) break;
    }
    return nearest;
}

// ---- 0xa4b4d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __stdcall text_fits(const Block *given, float most, void *look, const float *size) {   // broken wherever it may be, no line wider than that
    g_repeats_zzzzzzb++;
    enum : uint32_t { FONT = 8 };
    struct Size { float wide, high; };
    Text ends(wide_text("- \n"));   // (a line may end with these)
    (*given)->holders++;
    Text text(*given);
    Text line(wide_text(""));
    float widest = 0;
    for (uint32_t i = 0;; i++) {
        bool is_end = i >= text.block->length;
        for (uint32_t k = 0; !is_end && k < ends.block->length; k++) {
            const uint16_t &end = own_letter(ends.block, k);
            is_end = end == own_letter(text.block, i);
        }
        if (!is_end) {
            const uint16_t letter = own_letter(text.block, i);
            const uint32_t length = line.block->length;
            room_for(line.block, length + 2);
            line.block->wide[length] = letter;
            line.block->wide[length + 1] = 0;
            line.block->length = length + 1;
        } else {
            const float wide = size[0], high = size[1];
            void *const font = in<void *>(look, FONT);
            Size its;
            tell(0x692710, writer_there(), &its, &line.block, font, wide, high, 0u);
            if (its.wide > widest) widest = its.wide;
            let_go(line.handed_over());
            line.block = wide_text("");
        }
        if (i >= text.block->length) break;
    }
    return widest <= most;
}

// ---- 0x9da640 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall height_told(uint8_t *self, Block *to, void *writes) {   // "what : kind (height unit"
    g_repeats_zzzzzzb++;
    enum : uint32_t { LEVELS = 0x1106c54, GROUND = 0x48, HIGH = 0x50, UNIT = 0x12fa894, WRITTEN = 4 };
    constexpr float UNITS = 0.011111111f;
    Text text(no_wide_text());
    {
        Text what;
        text_shared(text.block, *tell<Block *>(0x9da5e0, self, &what.block));
    }
    add_letters(text.block, " : ");
    {
        Text kind;
        added(text.block, *tell<Block *>(0x9da600, self, &kind.block));
    }
    add_letters(text.block, " (");
    {
        void *levels = at<void *>(LEVELS);
        if (!levels) levels = called<void *>(0x444090);
        Text number;
        added(text.block, *ask<Block *>(writes, WRITTEN, &number.block, kept(((Exact)in<float>(self, HIGH) - in<float>(levels, GROUND)) * UNITS)));
    }
    const Text unit(wide_or_none(at<const uint16_t *>(UNIT)));
    if (unit.block->length && unit.block->wide[0] != ' ') add_letters(text.block, " ");
    added(text.block, unit.block);
    *to = text.shared();
    return to;
}

// ---- 0x8eb3e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
int32_t __thiscall sprite_added(uint8_t *self, const Place *place, float turned, float tilted, uint32_t kind, uint8_t is_lit, uint8_t how, uint32_t whose) {   // to the first free row; which it is
    g_repeats_zzzzzzb++;
    struct Point { float x, y, z; };
    struct Box { Point least; uint32_t unusedC; Point most; uint32_t unused1C; };
    struct Row {
        uint8_t is_used, is_lit, how, unknown3;
        uint32_t unknown4;
        float size;
        uint32_t unknownC;
        float speed;
        uint32_t unknown14[3];
        Place place;
        uint32_t unknown2C[5];
        float turned, tilted;
        uint32_t unknown48[2];
        uint32_t turn[0xc], least[4], most[4];
        void *kind;
        uint32_t unknownA4[2];
        uint8_t is_counted, is_far, unknownAE[2];
        Box own, in_scene, seen;
        Point last;
        uint32_t unknown11C, whose, unknown124[3];
    };
    static_assert(sizeof(Row) == 0x130 && offsetof(Row, turned) == 0x40 && offsetof(Row, turn) == 0x50 && offsetof(Row, kind) == 0xa0 && offsetof(Row, own) == 0xb0 && offsetof(Row, last) == 0x110 && offsetof(Row, whose) == 0x120);
    struct Rows { Row *all; int32_t *free, many, room; } &rows = in<Rows>(self, 0x118);
    enum : uint32_t { SPEED = 0x110, LIT_SPEED = 0x114, LIT_MANY = 0x128, ORDER = 0x12c, IS_CHANGED = 0x134, KINDS = 0x138, OTHERS_MANY = 0x18c };
    enum : int32_t { FIRST_ROOM = 200 };
    if (is_lit) in(self, LIT_MANY)++;
    const int32_t before = rows.room;
    if (rows.many >= rows.room) tell(0x8e9330, &rows, rows.room > 0 ? rows.room * 2 : (int32_t)FIRST_ROOM);
    const int32_t which = rows.free[rows.room - rows.many - 1];
    const auto row = [&]() -> Row & { return rows.all[which]; };
    row().is_used = 1;
    rows.many++;
    if (rows.room > before) {
        int32_t *const old = in<int32_t *>(self, ORDER);
        in<void *>(self, ORDER) = room_for_many(rows.room * 4);
        for (int32_t i = 0; i < before; i++) in<int32_t *>(self, ORDER)[i] = old[i];
        for (int32_t i = before; i < rows.room; i++) in<int32_t *>(self, ORDER)[i] = i;
        freed(old);
    }
    void *const its = in<void **>(self, KINDS)[tell<int32_t>(0x8e90e0, self, kind)];
    Row &one = row();
    one.is_lit = is_lit, one.how = how, one.unknown3 = 0;
    one.size = 1, one.unknownC = 0;
    one.speed = in<float>(self, is_lit ? LIT_SPEED : SPEED);
    one.place = *place;
    one.turned = turned, one.tilted = tilted;
    tell(0x8e6c10, self, place, turned, tilted, row().turn, (uint32_t)!is_lit);
    tell(0x8e6d20, self, row().turn, row().speed, row().least, row().most);
    Row &made = row();
    made.kind = its;
    made.is_far = 0;
    made.is_counted = !is_lit;
    if (!is_lit) in(self, OTHERS_MANY)++;
    constexpr float FAR_OFF = 1e9f;
    const Box nowhere = {{FAR_OFF, FAR_OFF, FAR_OFF}, 0, {-FAR_OFF, -FAR_OFF, -FAR_OFF}, 0};
    const auto emptied = [&](Box &box) { box.least = nowhere.least, box.most = nowhere.most; };
    emptied(made.own), emptied(made.in_scene), emptied(made.seen);
    made.last = {0, -1, 0};
    made.whose = whose;
    tell(0x8ea430, its, which);
    self[IS_CHANGED] = 1;
    return which;
}

// ---- 0x7acca0 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __fastcall seller_found(uint8_t *self) {   // the first of the people here who sells something worth it, what is said of each thing's price; false when it need not look on
    g_repeats_zzzzzzb++;
    enum : uint32_t { SELLS = 0x12f5494, SERVES = 0x12f53f0, GOODS = 0x208, HOUR = 0x5c, TOLD = 0xe0, TOO_DEAR = 0x8f, CHEAP = 0x90, CHOSEN = 0x1bc, PLACE = 0x80, GOES_BY = 0x2b8, WAITED = 0x2dc, GOES = 11 };
    enum Answer : uint32_t { STOPS = 0, NOT_THIS = 2 };
    void *const people = at<void *>(PEOPLE);
    for (uint8_t *one = tell<uint8_t *>(0x4cce80, people, 0u); one; one = tell<uint8_t *>(0x4cce80, people, one)) {
        uint8_t *const sells = part_in(one, SELLS), *const serves = part_in(one, SERVES);
        if (!sells && !serves) continue;
        uint32_t answer = tell(0x7aad50, self, one);
        if (answer == STOPS) return false;
        if (answer == NOT_THIS) continue;
        answer = tell(0x7abef0, self, sells ? sells : serves);
        if (answer == STOPS) return false;
        if (answer == NOT_THIS || !sells) continue;
        for (int32_t i = 0;; i++) {
            int32_t many = 0;
            for (const Node *item = in<const Node *>(sells, GOODS); item && item->next; item = item->next) many++;
            if (i >= many) break;
            void *const item = tell<void *>(0x591dd0, sells, i);
            if (!item) continue;
            const auto is_so = [item](float times, bool is_less) {   // (what it is worth at this hour, against its price)
                void *hours = at<void *>(TIMES_TABLE);
                if (!hours) hours = called<void *>(0x9ead70);
                const uint32_t hour = in(hours, HOUR);
                const float price = kept((Exact)of<int32_t>(0xa301b0, item));
                const Exact worth = (Exact)tell<int32_t>(0xa339e0, item, hour) * times;
                return is_less ? worth < price : worth > price;
            };
            const uint32_t says = is_so(1.5f, true) ? TOO_DEAR : is_so(0.5f, false) ? CHEAP : 0;
            if (!says) continue;
            struct Told { uint32_t what; void *whom; } told = {says, one};
            call_in_place(in(*(void **)self, TOLD), self, 4 + 2 * 0x14, [](uint8_t *area, void *context) {
                const Told &its = *(const Told *)context;
                in_place::reference_null((uint32_t *)(area + 4 + 0x14));
                in_place::reference_to((uint32_t *)(area + 4), its.whom);
                in(area, 0) = its.what;
            }, &told);
        }
        refers_to(self, CHOSEN, one);
        const Place place = in<Place>(self, PLACE);
        in(self, GOES_BY) = tell(0x4bf1f0, one, &place, 1u);
        in(self, WAITED) = 0;
        tell(0x7cd220, self, (uint32_t)GOES, 0u);
        return true;
    }
    return true;
}

// ---- 0x76aee0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall guest_ended(uint8_t *self) {   // out of the family, the ride or the line, no longer counted
    g_repeats_zzzzzzb++;
    static const uint32_t TABLES[][2] = {{0, 0xf6c948}, {4, 0xf6c940}, {0x40, 0xf6c924}, {0x48, 0xf6c904}, {0x400, 0xf6c888}};
    enum : uint32_t { OBJECT = 0xc, FAMILY_OF = 0x4f0, FAMILY = 0x1306920, IS_LEADER = 0x544, IN_WHAT = 0x1c0, RIDE_PART = 0x1311260, LINE_PART = 0x13112f0, OWN = 0x4ac, IS_COUNTED = 0x444, AGE = 0x120, STATE = 0x190, IN_PARK = 13, PARK = 0x1306194, HOLDS = 0x480, HELD = 0x12f51b4, HELD_MANY = 0x278 };
    enum : uint32_t { FACES = 0x538, LAST_TEXT = 0x57c, FIRST_TEXT = 0x578 };
    enum Count : uint32_t { ALL_LEFT = 0x60, IN_FAMILIES = 0x74, OLD = 0x88, YOUNG = 0x9c, CHILDREN = 0xb0 };
    tables_set(self, TABLES);
    const auto object_of = [self](uint32_t handle) { return in<void *>(in<void *>(self, handle), OBJECT); };
    const auto part = [&](uint32_t handle, uint32_t id) {
        void *const object = object_of(handle);
        return object ? part_in(object, id) : nullptr;
    };
    uint8_t *const family = part(FAMILY_OF, FAMILY);
    if (self[IS_LEADER] && (!family || of<uint8_t *>(0x772b50, family) == self)) of(0x8b43e0, self);
    uint8_t *const ride = part(IN_WHAT, RIDE_PART), *const line = part(IN_WHAT, LINE_PART);
    if (ride) tell(0x8b24f0, ride, self);
    else if (line) of(0x8b6fb0, line);
    if (family) tell(0x77a9e0, family, self);
    deleted(in<void *>(self, OWN));
    const auto park = [] {
        uint8_t *const its = at<uint8_t *>(PARK);
        return its ? its : called<uint8_t *>(0x708520);
    };
    const auto one_less = [](uint8_t *its, Count which) {   // (as counted now)
        float &many = in<float *>(its, which)[in(its, which + 4)];
        many = kept((Exact)many - 1.0f);
    };
    if (self[IS_COUNTED]) {
        uint8_t *const its = park();
        one_less(its, ALL_LEFT);
        switch (self[AGE]) {
        case 0: one_less(its, CHILDREN); break;
        case 1: one_less(its, YOUNG); break;
        case 2: one_less(its, OLD); break;
        default: break;
        }
    } else if (in(self, STATE) == IN_PARK || (object_of(FAMILY_OF) && tell<uint8_t>(0x7731c0, of<void *>(0x758b10, self), self))) one_less(park(), IN_FAMILIES);
    if (uint8_t *const held = part_of(self + HOLDS, HELD)) in(held, HELD_MANY)--;
    of(0x762490, self + 0x518);
    let_go(in<Block>(self, LAST_TEXT));
    let_go(in<Block>(self, FIRST_TEXT));
    reference_gone(self, 0x55c);
    if (void *const faces = in<void *>(self, FACES)) {
        array_ended(faces, 0x20, 0x762970);
        in(self, FACES) = 0;
    }
    static const uint32_t REFERENCES[] = {0x518, 0x4ec, 0x4b8, 0x47c};
    for (const uint32_t offset : REFERENCES) reference_gone(self, offset);
    of(0x7dc940, self);
}

// lines drawn in the scene, turned to whoever looks at them
struct Matrix { uint32_t all[16]; };
struct Corner { float x, y, z; uint32_t colour; };
enum Device : uint32_t { DRAWN = 0x44, STATE_SET = 0xa4, LOOK_SET = 0xac, GIVEN_AS = 0xb4, SET_AS = 0xb8 };
enum : uint32_t { SCENE = 0, SEEN_BY = 1, LOOK_PLACE = 3, COLOURS = 0x3c, PLAIN_LOOK = 0x13d28a0, PLAIN_HOW = 0x13d0e34, ONE = 0x3f800000 };
void turned_there(void *device, const Matrix &view, const uint32_t *place) {   // (as it is seen, the other way round)
    Matrix made;
    for (uint32_t i = 0; i < 3; i++) {
        for (uint32_t k = 0; k < 3; k++) made.all[i * 4 + k] = view.all[k * 4 + i];
        made.all[i * 4 + 3] = 0;
        made.all[12 + i] = place[i];
    }
    made.all[15] = ONE;
    ask(device, SET_AS, (uint32_t)SCENE, &made);
}
bool is_last(uint8_t *thing) { return --in<uint16_t>(thing, 4) == 0; }
uint8_t *lines_made(uint32_t many, float half, uint32_t colour, const Corner *more) {   // a cross, and what more there is
    enum : uint32_t { FORMAT = 0x201, KEPT = 3, OPENED = 8, CLOSED = 0xc, LINES = 1, HOW = 0x40000000 };
    uint8_t *const corners = ((uint8_t * (__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(many, FORMAT, KEPT);
    Corner *const to = ask<Corner *>(corners, OPENED, 0u, many, 0u);
    to[0] = {-half, 0, 0, colour};
    to[1] = {half, 0, 0, colour};
    to[2] = {0, -half, 0, colour};
    to[3] = {0, half, 0, colour};
    for (uint32_t i = 4; i < many; i++) to[i] = more[i - 4];
    ask(corners, CLOSED);
    uint8_t *const shape = ((uint8_t * (__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(LINES, corners, 0, HOW, 0, 0, 0, 0, 0, 0);
    if (is_last(corners)) ask(corners, 0, 1u);
    return shape;
}
void lines_drawn(void *device, uint8_t *shape, uint32_t colour) {
    const Matrix flat = {{ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
    ask(device, SET_AS, (uint32_t)LOOK_PLACE, &flat);
    ask(device, LOOK_SET, at(PLAIN_LOOK), at(PLAIN_HOW));
    ask(device, STATE_SET, (uint32_t)COLOURS, colour);
    ask(device, DRAWN, shape);
}
void shape_gone(uint8_t *shape) {
    if (is_last(shape)) ask(shape, 4);
}

// ---- 0xbf7cb0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall cross_drawn(void *device, const uint32_t *place, float size, uint32_t colour) {
    g_repeats_zzzzzzb++;
    const Matrix &view = *ask<const Matrix *>(device, GIVEN_AS, (uint32_t)SEEN_BY);
    const Matrix before = *ask<const Matrix *>(device, GIVEN_AS, (uint32_t)SCENE);
    turned_there(device, view, place);
    uint8_t *const shape = lines_made(4, kept((Exact)size * 0.2f), colour, nullptr);
    lines_drawn(device, shape, colour);
    shape_gone(shape);
    ask(device, SET_AS, (uint32_t)SCENE, &before);
}

// ---- 0x487b90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall item_shown(uint8_t *self, uint8_t *item, uint32_t which) {   // its mesh, how it is turned, and up to two pictures on it
    g_repeats_zzzzzzb++;
    enum : uint32_t { SHAPE = 0xe4, SHAPE_ITS = 0xec, TURN = 0x1b0, IS_FLAT = 0x1f0, MESH = 0x1f4, FIRST = 0x20c, SECOND = 0x224, IS_CLEAR = 0x14, NAMES_MANY = 8, NAMES = 0xc, FLAGS = 0x30, FACES_AWAY = 1 << 16, LIES = 1 << 17, SHAPE_NAME = 0xb4, SHAPE_FOLDER = 0xb8 };
    enum Shape : uint32_t { VERSION = 0xbc, OWN_MESH = 0xcc, ANGLES = 0xe8, NO_ANGLES = 0x13d0c7c };
    enum Mesh : uint32_t { MANY = 9, POINTS = 0xc, PICTURE = 0x14, OTHER_PICTURE = 0xd8, OTHER_HOW = 0x100 };
    constexpr float DEGREES = 0.017453292f, HALF_ROUND = 3.1415927f;
    static const uint32_t MESHES[] = {MESH, FIRST, SECOND};
    for (const uint32_t mesh : MESHES) of(0x484ed0, self + mesh);
    const auto design = [item] { return of<uint8_t *>(0x4a1840, item); };
    const auto flags = [&] { return in(of<void *>(0xbb3e70, of<void *>(0xbb4280, design())), FLAGS); };
    self[IS_FLAT] = (flags() & LIES) != 0;
    if (in<int32_t>(design(), NAMES_MANY) > 0) {
        const char *const words = in<const char *const *>(design(), NAMES)[which];
        const Text name(words ? wide_text(words) : no_wide_text());
        const auto is_none = [&name] {
            const Text none(wide_text("None"));
            return is_same(name, none);
        };
        const auto shown = [&] {
            {
                Found found;
                tell(0xbd14e0, self + SHAPE, ((void *(__fastcall *)(Found *, const Text *, void *, void *))0x5a6db0)(&found, &name, item + SHAPE_FOLDER, item + SHAPE_NAME));
            }
            uint8_t *const turn = self + TURN;
            in<Matrix>(turn, 0) = {{ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, ONE}};
            if (flags() & FACES_AWAY) tell(0xc207a0, turn, HALF_ROUND);
            if (!tell<uint8_t>(0xbd1420, self + SHAPE, 0u)) return;
            const auto shape = [self] { return in<uint8_t *>(self, SHAPE_ITS); };
            const auto is_new = [&] { return in<int32_t>(shape(), 0) == -1 && in<int32_t>(shape(), VERSION) >= 3; };
            const float *const angles = is_new() ? &in<const float>(shape(), ANGLES) : &at<const float>(NO_ANGLES);
            const float x = kept((Exact)angles[0] * DEGREES), y = kept((Exact)angles[1] * DEGREES), z = kept((Exact)angles[2] * DEGREES);
            tell(0xc20680, turn, x);
            tell(0xc20710, turn, y);
            tell(0xc207a0, turn, z);
            const auto mesh_of = [&](uint32_t how_far) { return tell<uint8_t *>(0xbcd1f0, shape(), how_far); };
            uint8_t *mesh = is_new() ? in<uint8_t *>(shape(), OWN_MESH) : nullptr;
            if (!mesh) mesh = mesh_of(2);
            if (!mesh || of<int32_t>(0x5601f0, mesh) < 1) mesh = mesh_of(0);
            if (!mesh) return;
            in(self, MESH) = in(mesh, POINTS);
            static const uint32_t PICTURES[] = {FIRST, SECOND};
            const int32_t many = mesh[MANY] == 1 || !mesh[MANY] ? 1 : 2;
            int32_t i = 0;
            for (const uint32_t slot : PICTURES)
                for (bool is_put = false; !is_put && i < many; i++) {
                    const uint32_t picture = in(mesh, i ? OTHER_PICTURE : PICTURE);
                    in(self, slot) = picture;
                    if (!picture) continue;
                    self[slot + IS_CLEAR] = i != 1 || in(mesh, OTHER_HOW) == 1;
                    is_put = true;
                }
        };
        if (!is_none()) shown();
    }
    for (const uint32_t mesh : MESHES) tell(0x485c10, self, self + mesh);
    of(0x487750, self);
    of(0x485fb0, self);
    for (const uint32_t mesh : MESHES) tell(0x486a00, self, self + mesh);
}

// ---- 0x61ea40 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall news_laid_out(uint8_t *self) {   // the newest first, each below the last, as high as its text is
    g_repeats_zzzzzzb++;
    enum : uint32_t { IS_CHANGED = 0xf8, LEFT = 0x7c, RIGHT = 0x84, FROM = 0xd4, NEWS = 0x12f5798, NEWS_ITEM = 0x12f57bc, FONT = 0x13037e0, SAID = 0x1c, ITEM_HIGH = 0x60 };
    struct Handled { uint32_t kind; void *handle; uint32_t unknown[3]; };
    struct News { uint32_t unknown[0x10]; Handled *all; int32_t many, last, unknown4C[2], from_most; };   // (written round and round)
    static_assert(offsetof(News, all) == 0x40 && offsetof(News, from_most) == 0x54);
    struct Row { float left, top, right, bottom; };
    struct Rows { Row *all; int32_t room, many; } &rows = in<Rows>(self, 0xec);
    if (!self[IS_CHANGED]) return;
    self[IS_CHANGED] = 0;
    if (!at(NEWS)) made_new(0x58, 0x61e450, 0u, 0u, 0u);   // (it keeps itself)
    made_known(at<void *>(NEWS));
    const News &news = *at<const News *>(NEWS);
    void *const writer = writer_there();
    rows.many = 0;
    const float wide = kept((Exact)in<float>(self, RIGHT) - in<float>(self, LEFT));
    float top = 26;
    const int32_t from = in<int32_t>(self, FROM);
    for (int32_t i = from < news.from_most ? from : 0; i < news.many; i++) {
        int32_t which = news.last - i - 1;
        while (which < 0) which += news.many;
        void *const object = in<void *>(news.all[which].handle, 0xc);
        uint8_t *const item = object ? part_in(object, NEWS_ITEM) : nullptr;
        float high = 0;
        if (item) {
            struct { float wide, high; } size;
            {
                Text said;
                Block *const text = ask<Block *>(item, SAID, &said.block);
                tell(0x692710, writer, &size, text, at(FONT), 0u, 0u, wide);
            }
            high = size.high;
        }
        if (rows.many >= rows.room) tell(0x61c320, &rows, rows.room + 0x10);
        if (item) in<float>(item, ITEM_HIGH) = high;
        const float bottom = item ? kept((Exact)high + top + 4.0f) : kept((Exact)top + 18.0f);
        rows.all[rows.many++] = {0, top, wide, bottom};
        top = bottom;
    }
}

// ---- 0xb41ee0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall birth_given(uint8_t *self, void *place) {   // a young one of its father's kind, put where the mother is, and the news of it
    g_repeats_zzzzzzb++;
    enum : uint32_t { YOUNG_MANY = 0x234, FATHER = 0x238, FATHER_KIND = 0x13cea98, HEALTH = 0x130, POSE = 0x50, NEWS_SIZE = 0x158, NEWS_ITS = 0x68 };
    struct Given { uint32_t words[5]; };
    if (in<int32_t>(self, YOUNG_MANY) <= 0) return;
    uint8_t *const young = of<uint8_t *>(0xb41870, self, of(0xb53710, other<FATHER_KIND>(self, FATHER)));
    of(0xb46080, young);
    const auto put_there = [&] {
        const Matrix *const pose = of<const Matrix *>(0xb448b0, self);
        in<Matrix>(of<void *>(0xb44910, young), POSE) = *pose;
    };
    if (place) {
        const uint32_t before = of(0xb32420, young);
        put_there();
        tell(0xb47380, young, before);
    } else {
        put_there();
        const float health = in<float>(young, HEALTH) = kept((Exact)in<float>(young, HEALTH) - 0.3f);
        const float least = health <= 0 ? 0 : health;
        in<float>(young, HEALTH) = least < 1 ? least : 1;
    }
    const auto referring = [](uint8_t *area, void *object) { in_place::reference_to((uint32_t *)area, object); };
    static const char TOLD[] = "WildAnimalMessage_GiveBirth";
    uint8_t *const message = (uint8_t *)(uintptr_t)call_in_place_fast(0x620470, (uint32_t)(uintptr_t)TOLD, 0, sizeof(Given), referring, self);
    call_in_place(0xb366e0, message, sizeof(Given), referring, young);
    uint32_t shown = 0;
    if (void *const room = memory(NEWS_SIZE))
        shown = call_in_place(0x6456f0, room, 0xc + sizeof(Given), [](uint8_t *area, void *object) {
            in(area, 0) = in(area, 4) = 0;
            in_place::reference_to((uint32_t *)(area + 8), object);
            in(area, 8 + sizeof(Given)) = 0;
        }, young);
    in(message, NEWS_ITS) = shown;
    if (--in<int32_t>(self, YOUNG_MANY) <= 0) reference(self, FATHER).let_go();
}

// ---- 0x9ea300 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall weather_heard(uint8_t *self) {   // silent to begin with; the sound before fades out
    g_repeats_zzzzzzb++;
    enum : uint32_t { NOW = 0x1341934, BEFORE = 0x1341938, KIND = 0x64, HOW_HARD = 0x60, LEVEL = 0x8c, BEFORE_LEVEL = 0x90, LOUD = 0x94, ALL_LOUD = 0x10f0ec4, RAIN = 0x1341850, NAME = 0x44 };
    enum : uint32_t { WET = 1, WHITE_OVER = 2 };
    enum Heard : uint32_t { DRIZZLE = 0x13419a0, POURING = 0x1341b4c, SNOW = 0x1341b84 };
    in<float>(self, LEVEL) = 0;
    in<float>(self, BEFORE_LEVEL) = 1;
    if (at(NOW)) {
        deleted(at<void *>(BEFORE));
        at(BEFORE) = at(NOW);
        at(NOW) = 0;
    }
    const auto falls = [](Heard heard, uint32_t how) {
        const uint32_t which = at(heard);
        if (!at(RAIN)) at<void *>(RAIN) = made_new(0xf0, 0x9e2070, 0u);
        tell(0x9e4530, at<void *>(RAIN), how);
        return which;
    };
    uint32_t which;
    if (in(self, KIND) == WHITE_OVER) which = falls(SNOW, 3);
    else if (in(self, KIND) != WET) return;
    else if (in(self, HOW_HARD) == 1) which = falls(DRIZZLE, 1);
    else {
        called(0xddedd7);
        which = falls(POURING, 2);
    }
    if (!which) return;
    at<void *>(NOW) = made_new(SOUND_SIZE, 0x47cee0, 0u, 1u, which, 0u);
    named(in<Block>(at<void *>(NOW), NAME), "WeatherLoop");
    sound_loud(at<uint8_t *>(NOW), kept((Exact)at<const float>(ALL_LOUD) * in<float>(self, LOUD) * in<float>(self, LEVEL)));
    sound_begun(at<uint8_t *>(NOW));
}

// ---- 0x7513b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall labels_drawn(uint8_t *self) {   // all that were kept until now, the farthest first; then there are none
    g_repeats_zzzzzzb++;
    struct Label { float deep; Block text; uint32_t unknown8[2]; Rect where, back, in; };
    static_assert(sizeof(Label) == 0x40 && offsetof(Label, back) == 0x20);
    enum : uint32_t { MANY = 0x13064ec, ALL = 0x13064f4, SCREEN_WIDE = 0x50, SCREEN_HIGH = 0x54, EDGE_PICTURE = 0x5c, BACK_PICTURE = 0x60, BACK_COLOUR = 0x64, FONT = 0x68, READY = 0x38 };
    struct Point { float x, y; };
    in(self, 0) = 0xf6c0b4;
    ask(at<void *>(SCREEN), READY);
    const auto all = [] { return at<Label *>(ALL); };
    const auto many = [] { return at<int32_t>(MANY); };
    const auto becomes = [](Label *one, const Label *other_one) { tell(0x7511a0, one, other_one); };
    for (int32_t i = 0; i < many(); i++)
        for (int32_t k = i + 1; k < many(); k++) {
            if (!(all()[k].deep > all()[i].deep)) continue;
            const Label one = all()[i];
            one.text->holders++;
            becomes(&all()[i], &all()[k]);
            becomes(&all()[k], &one);
            let_go(one.text);
        }
    void *const writer = writer_there();
    const auto within = [writer](const Rect &where, Point from, float deep) { return tell<uint8_t>(0x6948f0, writer, &where, &from, 0u, 0u, 0u, deep) != 0; };
    const auto ended = [writer] { of(0x694c10, writer); };
    within({0, 0, in<float>(self, SCREEN_WIDE), in<float>(self, SCREEN_HIGH)}, {0, 0}, -1);
    for (int32_t i = 0; i < many(); i++) {
        Label &one = all()[i];
        if (!within(one.where, {one.where.left, one.where.top}, one.deep)) continue;
        const Rect edge = {0, 0, kept((Exact)one.where.right - one.where.left), kept((Exact)one.where.bottom - one.where.top)};
        tell(0x6957f0, writer, &edge, in(self, EDGE_PICTURE), self + BACK_COLOUR, 0u);
        tell(0x6957f0, writer, &one.back, in(self, BACK_PICTURE), self + BACK_COLOUR, 0u);
        tell(0x695220, writer, &one.in, &one.text, self + FONT, 0u, 0u, 0u, 1u, 1u, 0u, 0u);
        ended();
    }
    at(MANY) = 0;
    ended();
    of(0x697f90, writer);
}

// ---- 0x82a890 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall ground_cut(uint8_t *self) {   // under what stands there, when it is of a kind that goes into the ground
    g_repeats_zzzzzzb++;
    enum : uint32_t { CUT = 0x74, FLAGS = 0x58, STANDS_ALONE = 1, PLAN = 0x9c, X = 0xa0, Z = 0xa4, HIGH = 0xa8, WAY = 0xac, LAND = 0x13ce668 };
    struct Plan { uint32_t unknown0; uint16_t unknown4; uint8_t flags, unknown7; uint32_t unknown8[2]; int32_t wide, deep; uint32_t unknown18[2]; float low; uint32_t unknown24[2]; float high; uint32_t unknown30[6]; uint32_t kind, unknown4C[6]; const char *name; };
    static_assert(offsetof(Plan, kind) == 0x48 && offsetof(Plan, name) == 0x64 && offsetof(Plan, high) == 0x2c);
    enum : uint32_t { ON_WATER = 1, PIECE_OF_WALL = 0x2b, LAST_KIND = 0x2e };
    struct Cut { int32_t which; uint32_t all, many; };
    struct Square { int32_t x, z; };
    const auto land = [] { return at<void *>(LAND); };
    if (void *const before = in<void *>(self, CUT)) {
        tell(0xafd9d0, land(), before);
        destroyed(in<void *>(self, CUT));
        in(self, CUT) = 0;
    }
    const Plan *const plan = in<const Plan *>(self, PLAN);
    if (!plan) return;
    const auto is_cap = [plan] {
        if (plan->kind != PIECE_OF_WALL) return false;
        const Text name(plan->name ? wide_text(plan->name) : no_wide_text());
        return tell<int32_t>(0xbd0960, (void *)&name, "Cap", 0u) != -1;
    };
    const auto goes_in = [](uint32_t kind) { return kind > LAST_KIND || kind == 0x14 || (kind >= 0x17 && kind <= 0x25) || kind == 0x29 || kind == 0x2a || kind == 0x2c; };
    bool is_cut = goes_in(plan->kind);
    if (plan->flags & ON_WATER || in(self, FLAGS) & STANDS_ALONE) is_cut = false;
    if (is_cap()) is_cut = true;
    if (!is_cut) return;
    Square first, last = {plan->wide, plan->deep};
    const auto turned = [&](int32_t x, int32_t z, Square &to) {
        ((void(__fastcall *)(uint32_t, uint32_t, int32_t, int32_t, int32_t *, int32_t *, uint32_t, const Plan *))0x8275d0)(in(self, X), in(self, Z), x, z, &to.x, &to.z, in(self, WAY), plan);
    };
    turned(0, 0, first);
    turned(plan->wide - 1, plan->deep - 1, last);
    if (last.z < first.z || last.x < first.x || first.z < 0 || first.x < 0) return;
    const Exact ground = in<int32_t>(self, HIGH);
    const float low = kept(ground + plan->low);
    float high = kept(ground + plan->high);
    if (is_cap()) high = kept((Exact)high - 1.0f);
    Cut *const cut = (Cut *)memory(sizeof(Cut));
    if (cut) *cut = {-1, 0, 0};
    in<Cut *>(self, CUT) = cut;
    tell(0xafd7f0, land(), first.x, first.z, last.x, last.z, low, high, cut);
    tell(0xafa080, land(), in(self, CUT), 0u, 0u);
}

// ---- 0x9857e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall one_chosen(uint8_t *self) {   // of the kind that luck gives, one of those that are free; what was chosen last is remembered
    g_repeats_zzzzzzb++;
    enum : uint32_t { LAST = 0x68, CHOSEN = 0x7c, HANDLE = 0x80, OBJECT = 0xc, NODE = 0x4c, CHANCES = 0x9c, CHANCES_MANY = 0xa0, ALL = 0x10f0cbc, PART = 0x13412fc, FULL = 0xbc };
    enum Thing : uint32_t { KIND = 0x44, WHOSE = 0x48, IS_ON = 0x4d, IS_TAKEN = 0x54, CHOSEN_BY = 0x58, MANY = 0x10 };
    if (void *const before = in<void *>(in<void *>(self, HANDLE), OBJECT)) refers_to(self, LAST, before);
    reference(self, CHOSEN).let_go();
    int32_t kind = -1;
    float all = 0;
    for (int32_t i = 0; i < in<int32_t>(self, CHANCES_MANY); i++) {
        const float chance = in<const float *>(self, CHANCES)[i];
        all = kept((Exact)chance + all);
        if (called<Exact>(0x475180) * all < chance) kind = i;
    }
    if (kind < 0) return;
    const auto luck = [] { return called<int32_t>(0x4751e0); };
    int32_t many = 0;
    uint8_t *chosen = nullptr;
    for (const Node *node = at<const Node *>(ALL); node && node->next; node = node->next) {
        uint8_t *const one = (uint8_t *)node->value;
        if (in<int32_t>(one, KIND) != kind || !one[IS_ON]) continue;
        void *const whose = in<void *>(one, WHOSE);
        const auto is_busy = [one] { return of<uint8_t>(0x981700, one) != 0; };
        if (uint8_t *const part = whose ? part_in(whose, PART) : nullptr) {   // (counted, but never chosen)
            if (is_busy() && in<float>(part, FULL) < 100.0f) many++, luck();
        } else if (ask<int32_t>(one, MANY) > 0 && !is_busy() && !in(one, IS_TAKEN) && !of(0x981ab0, one)) {
            many++;
            if (luck() % many == 0) chosen = one;
        }
    }
    if (!chosen) return;
    refers_to(self, CHOSEN, in<void *>(chosen, WHOSE));
    Node *const own = (Node *)(self + NODE);
    if (own->prev && own->next && own->next->prev == own && own->prev->next == own) {
        own->next->prev = own->prev;
        own->prev->next = own->next;
        own->next = own->prev = nullptr;
    }
    Node *const list = in<Node *>(chosen, CHOSEN_BY);
    own->prev = list->prev;
    list->prev->next = own;
    own->next = list;
    list->prev = own;
}

// ---- 0xbf9390 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall marker_drawn(void *device, const uint32_t *place, const char *text, float size, uint32_t colour) {   // a cross with a line up from it, and what is said there
    g_repeats_zzzzzzb++;
    enum : uint32_t { IS_SEEN = 0xc, SEEN_FROM = 2, LEANS = 0x2c, NEARER = 0x2b };
    if (!ask<uint8_t>(called<void *>(0xbd6e10), IS_SEEN, place, 2.0f)) return;
    const Matrix &view = *ask<const Matrix *>(device, GIVEN_AS, (uint32_t)SEEN_BY);
    ask(device, GIVEN_AS, (uint32_t)SEEN_FROM);
    turned_there(device, view, place);
    const Corner more[] = {{0, 0, 0, colour}, {size, size, 0, colour}};
    uint8_t *const shape = lines_made(6, kept((Exact)size * 0.2f), colour, more);
    ask(device, STATE_SET, (uint32_t)LEANS, 0.0f);
    ask(device, STATE_SET, (uint32_t)NEARER, kept((Exact)size * 0.5f));
    lines_drawn(device, shape, colour);
    if (text) {
        const float where[] = {size, size};
        tell(0xbf92c0, device, where, text, 1u, 0u, 0u, 0u);
    }
    shape_gone(shape);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9c7fe0[] = {0x6a, 0xff, 0x68, 0x63, 0x41, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::TrailBegun", 0x9c7fe0, first_0x9c7fe0, (&trail_begun), &g_repeats_zzzzzzb);
static const uint8_t first_0x4b1920[] = {0x6a, 0xff, 0x68, 0x33, 0x1a, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::RideMovedOn", 0x4b1920, first_0x4b1920, (&ride_moved_on), &g_repeats_zzzzzzb);
static const uint8_t first_0x7aa9c0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa5, 0x66, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZB::PartnerFound", 0x7aa9c0, first_0x7aa9c0, (&partner_found), &g_repeats_zzzzzzb);
static const uint8_t first_0x5c9640[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x7c, 0x51, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZB::CarBecomes", 0x5c9640, first_0x5c9640, (&car_becomes), &g_repeats_zzzzzzb);
static const uint8_t first_0x7972a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZB::DealGoesOn", 0x7972a0, first_0x7972a0, (&deal_goes_on), &g_repeats_zzzzzzb);
static const uint8_t first_0x68c930[] = {0x6a, 0xff, 0x68, 0x8f, 0xb2, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::ReadingShown", 0x68c930, first_0x68c930, (&reading_shown), &g_repeats_zzzzzzb);
static const uint8_t first_0x5e0c10[] = {0x56, 0x8b, 0xf1, 0xe8, 0xb8, 0x3c, 0xff, 0xff, 0x8b, 0xc8, 0xe8, 0xa1, 0xa0, 0xfb};
REWRITE("RepeatsZZZZZZB::PieceMayGo", 0x5e0c10, first_0x5e0c10, (&piece_may_go), &g_repeats_zzzzzzb);
static const uint8_t first_0x68c370[] = {0x6a, 0xff, 0x68, 0x97, 0xb1, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::FileListed", 0x68c370, first_0x68c370, (&file_listed), &g_repeats_zzzzzzb);
static const uint8_t first_0xba05d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa9, 0xa9, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZB::SidesBegun", 0xba05d0, first_0xba05d0, (&sides_begun), &g_repeats_zzzzzzb);
static const uint8_t first_0x79b5d0[] = {0x6a, 0xff, 0x68, 0x29, 0x54, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::NearestThing", 0x79b5d0, first_0x79b5d0, (&nearest_thing), &g_repeats_zzzzzzb);
static const uint8_t first_0xa4b4d0[] = {0x6a, 0xff, 0x68, 0x45, 0xfd, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::TextFits", 0xa4b4d0, first_0xa4b4d0, (&text_fits), &g_repeats_zzzzzzb);
static const uint8_t first_0x9da640[] = {0x6a, 0xff, 0x68, 0x1c, 0x57, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::HeightTold", 0x9da640, first_0x9da640, (&height_told), &g_repeats_zzzzzzb);
static const uint8_t first_0x8eb3e0[] = {0x8a, 0x44, 0x24, 0x14, 0x83, 0xec, 0x08, 0x84, 0xc0, 0x55, 0x56, 0x57, 0x8b, 0xe9};
REWRITE("RepeatsZZZZZZB::SpriteAdded", 0x8eb3e0, first_0x8eb3e0, (&sprite_added), &g_repeats_zzzzzzb);
static const uint8_t first_0x7acca0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x60, 0x68, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZB::SellerFound", 0x7acca0, first_0x7acca0, (&seller_found), &g_repeats_zzzzzzb);
static const uint8_t first_0x76aee0[] = {0x6a, 0xff, 0x68, 0xb8, 0x0d, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::GuestEnded", 0x76aee0, first_0x76aee0, (&guest_ended), &g_repeats_zzzzzzb);
static const uint8_t first_0xbf7cb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZB::CrossDrawn", 0xbf7cb0, first_0xbf7cb0, (&cross_drawn), &g_repeats_zzzzzzb);
static const uint8_t first_0x487b90[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x9e, 0xe6, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZB::ItemShown", 0x487b90, first_0x487b90, (&item_shown), &g_repeats_zzzzzzb);
static const uint8_t first_0x61ea40[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x5e, 0xc5, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::NewsLaidOut", 0x61ea40, first_0x61ea40, (&news_laid_out), &g_repeats_zzzzzzb);
static const uint8_t first_0xb41ee0[] = {0x6a, 0xff, 0x68, 0xcb, 0x44, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::BirthGiven", 0xb41ee0, first_0xb41ee0, (&birth_given), &g_repeats_zzzzzzb);
static const uint8_t first_0x9ea300[] = {0x6a, 0xff, 0x68, 0x6f, 0x6e, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::WeatherHeard", 0x9ea300, first_0x9ea300, (&weather_heard), &g_repeats_zzzzzzb);
static const uint8_t first_0x7513b0[] = {0x6a, 0xff, 0x68, 0xf3, 0xf9, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::LabelsDrawn", 0x7513b0, first_0x7513b0, (&labels_drawn), &g_repeats_zzzzzzb);
static const uint8_t first_0x82a890[] = {0x6a, 0xff, 0x68, 0x48, 0xf2, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZB::GroundCut", 0x82a890, first_0x82a890, (&ground_cut), &g_repeats_zzzzzzb);
static const uint8_t first_0x9857e0[] = {0x83, 0xec, 0x14, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x85, 0x80, 0x00, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZZZZB::OneChosen", 0x9857e0, first_0x9857e0, (&one_chosen), &g_repeats_zzzzzzb);
static const uint8_t first_0xbf9390[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xda};
REWRITE("RepeatsZZZZZZB::MarkerDrawn", 0xbf9390, first_0xbf9390, (&marker_drawn), &g_repeats_zzzzzzb);
