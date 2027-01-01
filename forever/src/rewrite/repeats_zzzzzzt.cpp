// A famous guest who comes to the park, a piece of path put down, a thing on show as its design has it, a station that looks for the track beside
// it, pictures of files drawn a few at a time, what a list has chosen, the water in numbers and at the edges of the land, whether a thing may be
// put somewhere, tiles moved along with the land (tested by tools/equiv/tests/repeats_zzzzzzt.inc).
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzt;

const char NOTHING[] = "";
void *one_kept(uint32_t kept_at, uint32_t size, uint32_t maker) {   // what there is one of, made when first asked for
    if (!at(kept_at)) {
        void *const room = memory(size);
        void *const made = room ? of<void *>(maker, room) : nullptr;
        at<void *>(kept_at) = made;
    }
    return at<void *>(kept_at);
}
void *&object_of(void *reference) { return in<void *>(in<void *>(reference, 4), 0xc); }

// ---- 0x7f95b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall famous_guest_comes(uint8_t kind, uint8_t *who) {   // none when one of the places to be seen is not there
    g_repeats_zzzzzzt++;
    enum : uint32_t { VISITS = 0x130abd8, SIGHTS = 0x13070cc, INSTEAD = 0xfc58b8, SEES = 5, COUNTS = 0x1306194, GUEST_SIZE = 0x5d0 };
    enum : uint32_t { POSE = 0x50, PLACE = 0x80, TURN_MOVED = 0xc0, STEP = 0xc4, OFF_BY = 0x100, FACES = 0x110, IS = 0x120, KIND = 0x121, FIRST_SIGHT = 0x124, WAY = 0x198, NAME = 0x1b0, GATE = 0x1bc, FLIES_IN = 0x444, WHO = 0x5bc, THEN = 0x5c4, NEXT = 0x5c8 };
    enum : uint32_t { HAS_FIRST = 1, HAS_SECOND = 0x10, FAMOUS = 3, COMES_IN = 0xd };
    struct Wanted { uint32_t unknown[3]; int32_t many; const uint32_t *all; };
    struct Way { float (*all)[4]; uint32_t unknown; int16_t now; };
    const uint8_t *const grid = grid_there();
    const Wanted &wanted = *tell<const Wanted *>(0x7fa730, at<void *>(VISITS), (uint32_t)kind);
    if (!at(SIGHTS))
        if (void *const room = memory(0x6c)) of(0x7be2f0, room);   // (it keeps itself)
    void *const sights = at<void *>(SIGHTS);
    void *seen[SEES];
    for (int32_t i = 0; i < (int32_t)SEES; i++) {
        const auto sight = [&](int32_t which) { return tell<void *>(0x7bbde0, sights, which < wanted.many ? wanted.all[which] : 0u); };
        seen[i] = sight(i);
        if (!seen[i]) seen[i] = sight(at<int32_t>(INSTEAD + i * 4));
        if (!seen[i]) return nullptr;
    }
    void *gate = of<void *>(0x6f2740, who);
    if (!gate) gate = called<void *>(0x786ed0);
    void *square;
    if (gate) square = of<void *>(0x786a40, gate);
    else {   // from the air, at the far corner
        const uint8_t z = grid[ALONG], x = grid[ACROSS];
        square = tell<void *>(0x71ef40, map_kept(), 0u, 0u, (uint32_t)(uint8_t)(x - 1), (uint32_t)(uint8_t)(z - 1), 1u);
    }
    if (!square) return nullptr;
    uint8_t *const guest = (uint8_t *)made_new(GUEST_SIZE, 0x7f88e0, 0u, 0u, 0u);
    in<void *>(guest, WHO) = who;
    for (uint32_t i = 0; i < SEES; i++) refers_to(guest + FIRST_SIGHT + i * 0x14, seen[i]);
    guest[IS] = FAMOUS;
    guest[KIND] = kind;
    {
        Text room;
        text_shared(in<Block>(guest, NAME), *tell<const Block *>(0x6f2410, who, &room));
    }
    Place room;
    const Bits *const middle = tell<const Bits *>(0x726930, square, &room);
    Way &way = in<Way>(guest, WAY);
    tell(0x7e5110, &way, 1u);
    *(Bits *)way.all[0] = *middle;
    way.now = 0;
    float *const off = &in<float>(guest, OFF_BY);
    for (uint32_t i = 0; i < 3; i += 2) off[i] = kept(luck() * 2.5f - 1.25f);
    in<Matrix>(guest, POSE) = UNMOVED;
    const float *const from = way.all[way.now];
    for (uint32_t i = 0; i < 3; i++) in<float>(guest, PLACE + i * 4) = kept((Exact)from[i] + off[i]);
    in<float>(guest, FACES) = kept(luck() * 6.28318548f);
    in(guest, TURN_MOVED) = 0;
    in<uint16_t>(guest, STEP) = 0;
    if (gate) {
        refers_to(guest + GATE, gate);
        in<float>(guest, FACES) = kept(of<Exact>(0x7c3050, (void *)(uintptr_t)of<uint8_t>(0x786a90, gate)));
        tell(0x7cd220, guest, (uint32_t)COMES_IN, 0u);
        guest[FLIES_IN] = 0;
    } else {
        uint8_t *const counts = at(COUNTS) ? at<uint8_t *>(COUNTS) : called<uint8_t *>(0x708520);
        float &count = in<float *>(counts, 0x60)[in(counts, 0x64)];
        count = kept((Exact)count + 1.0f);
        guest[FLIES_IN] = 1;
    }
    made_known(guest);
    if (who) {   // what is theirs from the start
        if (who[0xb0] & HAS_FIRST) in(guest, 0x41c) = in(guest, 0x40c) = in(who, 0xb4);
        if (who[0xb0] & HAS_SECOND) in(guest, 0x418) = in(guest, 0x408) = in(who, 0xb8);
        in(guest, 0x440) = in(who, 0xac);
        in(guest, 0x43c) = in(who, 0xa8);
        in<float>(guest, 0x438) = kept((Exact)in<float>(who, 0xa8) + 3.0f);
    }
    in(guest, 0x44c) = 0;
    in(guest, 0x468) = 0;
    static const char TOLD[] = "VIP_ArrivedInPark";
    call_in_place_fast(0x620470, (uint32_t)(uintptr_t)TOLD, 0, 0x14, [](uint8_t *area, void *its) { in_place::reference_to((uint32_t *)area, its); }, guest);
    in(guest, THEN) = 0;
    in(guest, NEXT) = 9;
    return guest;
}

// ---- 0x72ba70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall path_put_down(uint8_t *self) {   // with its looks, and its number over it unless it is a queue's
    g_repeats_zzzzzzt++;
    enum : uint32_t { LOOKS = 0x74, X = 0x88, Z = 0x89, KIND = 0x8a, OF = 0x8b, IS_COUNTED = 0x8c, NUMBER = 0x90, SHOWN = 0x94, OF_QUEUES = 2, KINDS = 2, NAMES = 0xf6a5a4, QUEUE_LOOKS = 0x130646c };
    enum : uint32_t { WHAT = 0x30, CORNERS = 0x24, IS_QUEUE = 3, NUMBERS = 0x1106cf8, MANY = 0x1306350, SQUARES = 0x54, CHANGED = 0x91 };
    struct Kinds { uint32_t kept_at, maker, by_name, usual; };
    static const Kinds PATHS = {0x13063d8, 0x7321c0, 0x730aa0, 0x730b30}, QUEUES = {0x1306450, 0x73ab80, 0x738540, 0x7385d0};
    uint8_t *const map = (uint8_t *)map_kept(), *const looks = self + LOOKS;
    const Kinds &kinds = self[OF] == OF_QUEUES ? QUEUES : PATHS;
    const auto all = [&kinds] { return one_kept(kinds.kept_at, 0xc, kinds.maker); };
    if (!object_of(looks) && self[KIND] < KINDS) {
        const char *const name = at<const char *>(NAMES + self[KIND] * 4);
        const Text its(name ? wide_text(name) : no_wide_text());
        refers_to(looks, tell<void *>(kinds.by_name, all(), &its));
    }
    if (!object_of(looks)) refers_to(looks, of<void *>(kinds.usual, all()));
    const auto is_queue = [self] { return ask(self, WHAT) == IS_QUEUE; };
    if (is_queue()) {
        if (part_of(looks + 4, QUEUE_LOOKS)) refers_to(looks, of<void *>(0x73ab50, of<void *>(0x719530, object_of(looks))));
        if (object_of(looks)) tell(0x724050, map, looks);
        in<void *>(self, SHOWN) = made_new(0x40, 0x729640, 0u, self);
    }
    void *const here = tell<void *>(0x72f230, map + SQUARES, (uint32_t)self[X], (uint32_t)self[Z]);
    tell(is_queue() ? 0x72f170 : 0x72f3d0, here, self);
    tell(0x71dc50, map, (uint32_t)self[X], (uint32_t)self[Z], 1u);
    tell(0x724770, map, (uint32_t)self[X], (uint32_t)self[Z]);
    void *const numbers = at<void *>(NUMBERS);
    int32_t &number = in<int32_t>(self, NUMBER);
    const bool has_none = is_queue();
    if (number != -1) tell(0x44a690, numbers, number);
    if (!has_none) {
        number = tell<int32_t>(0x44b170, numbers, 1u, 0u);
        struct Corner { Place place; uint32_t unused; } corners[4];
        for (Corner &corner : corners) corner.unused = NO_NUMBER;
        ask(self, CORNERS, corners, grid_there());
        Exact x = 0, z = 0;
        float highest = -1;
        for (uint32_t i = 0; i < 4; i++) {
            const Place &corner = corners[i].place;
            x += corner.x, z += corner.z;
            if (corner.y > highest || !i) highest = corner.y;
        }
        const Place over = {kept(x * 0.25f), kept((Exact)highest + 0.300000012f), kept(z * 0.25f)};
        tell(0x44b2a0, numbers, number, highest, &over);
        tell(0x4499e0, numbers, number, 0u);
        tell(0x449a00, numbers, number, 1u);
    }
    ((uint8_t *)map_kept())[CHANGED] = 1;
    of(0x7266b0, self);
    if (self[IS_COUNTED]) at(MANY)++;
}

// ---- 0x832c30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void reference_beside(uint32_t *to, const uint8_t *from) {   // one more to the same
    uint8_t *const handle = *(uint8_t *const *)(from + 4);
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
void __fastcall shown_as_designed(uint8_t *self) {
    g_repeats_zzzzzzt++;
    enum : uint32_t { FLAGS = 0x58, STATE = 0x7c, WAITS = 0x80, OWNED = 0x84, WHAT = 0x8c, DESIGN = 0x9c, X = 0xa0, Z = 0xa4, HEIGHT = 0xa8, TURN = 0xac, FACES = 0xb0, OVER_LAND = 0xe8, STANDS_ALONE = 0x130, PARTS = 0x138, MANY = 0x13c, SOUNDS = 0x140, MAKER = 0x1ac, WHICH = 0x1b8 };
    enum : uint32_t { DESIGN_FLAGS = 4, VERSION = 8, KIND = 0x48, PART_NAMES = 0x68, SOUNDS_MANY = 0x70, SOUND_NAMES = 0x74, LEAST = 0x84, MORE = 0x88, SOUND_PLACES = 0xd4, HAS_PLACES = 0x10000, ITS_DESIGN = 0xcc };
    enum : uint32_t { WAITS_SET = 1, IS_WAITING = 2, IS_DUE = 4, IS_PLAIN = 0x80, FOUNTAIN = 0x1b, SOUND_SIZE_HERE = 0x44, REFERENCE = 0x14, PART_CLASS = 0x130b5e8, PART_KINDS = 0x130b5d0, NAME = 0x1c };
    struct Asked { const char *name; uint32_t unknown; };
    made_known(object_of(self + WHAT - 4));
    uint8_t *const display = part_of(self + WHAT, DISPLAY);
    if (!in(self, DESIGN) && in(display, ITS_DESIGN)) {
        const bool is_plain = in(self, STATE) & IS_PLAIN;
        in(self, DESIGN) = in(display, ITS_DESIGN);
        if (!is_plain) tell(0x8826f0, display, 1u);
    }
    if (uint8_t *const design = in<uint8_t *>(self, DESIGN)) {
        const uint8_t bit = (uint8_t)(in(design, KIND) + 0xd);
        in<uint64_t>(self, FLAGS) |= bit < 64 ? 1ull << bit : 0;
        const uint32_t looks = in(design, DESIGN_FLAGS);
        {
            Matrix pose;
            tell(0x85db30, &pose, in(self, X), in(self, Z), 0u, in(self, TURN), in(self, FACES));
            const int32_t land = ((int32_t(__stdcall *)(float))0x85cae0)(pose[13]);
            if (self[STANDS_ALONE] || looks >> 5 & 1) in<int32_t>(self, OVER_LAND) = in<int32_t>(self, HEIGHT) - land;
            else in<int32_t>(self, HEIGHT) = in<int32_t>(self, OVER_LAND) + land;
        }
        if (const int32_t many = in<int32_t>(design, SOUNDS_MANY); many > 0) {
            uint32_t *const room = (uint32_t *)room_for_many(many * SOUND_SIZE_HERE + 4);
            if (room) {
                room[0] = many;
                ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(room + 1, SOUND_SIZE_HERE, many, 0x828590, 0x82a670);
            }
            in<void *>(self, SOUNDS) = room ? room + 1 : nullptr;
            for (int32_t i = 0; i < in<int32_t>(design, SOUNDS_MANY); i++) {
                const uint32_t place = (int32_t)(in(design, VERSION) & 0xffff0000) >= (int32_t)HAS_PLACES ? in(design, SOUND_PLACES) + i * 0xc : 0;
                tell(0x82a4e0, in<uint8_t *>(self, SOUNDS) + i * SOUND_SIZE_HERE, in(design, SOUND_NAMES) + i * 0x10, place, in(design, DESIGN_FLAGS) >> 0x16 & 1);
            }
        }
        tell(0x831d20, self, 0u);
        if (in(design, DESIGN_FLAGS) >> 25 & 1) {
            in<void *>(self, MAKER) = made_new(0x10, 0x828640, in(self, WHICH), self);
            tell(0x869890, in<void *>(self, OWNED), 0u, 0u);
        }
        const auto asked_many = [design] { return in<int32_t>(design, PART_NAMES); };
        const auto asked = [design](int32_t i) -> const Asked & { return in<const Asked *>(design, PART_NAMES + 4)[i]; };
        const auto part = [self](int32_t i) { return in<uint8_t *>(self, PARTS) + i * REFERENCE; };
        const auto is_called = [&](int32_t i, const char *name) {
            if (!object_of(part(i))) return false;
            const uint8_t compares = 0;
            Text room;
            const Block *const its = ask<const Block *>(part_of(part(i) + 4, PART_CLASS), NAME, &room);
            return !tell(0xcd5370, (void *)&compares, its, name);
        };
        if (asked_many() > in<int32_t>(self, MANY)) tell(0x5501e0, self + PARTS, asked_many());
        for (int32_t i = 0; i < asked_many(); i++) {   // those that are there already, in the design's order
            int32_t from = i;
            while (from < asked_many() && !is_called(from, asked(i).name)) from++;
            if (from >= asked_many()) continue;
            uint32_t before[5];
            reference_beside(before, part(i));
            refers_as(part(i), part(from));
            refers_as(part(from), (uint8_t *)before);
            reference_ended(before);
        }
        for (int32_t i = 0; i < asked_many(); i++) {
            const char *const name = asked(i).name;
            if (is_called(i, name)) continue;
            deleted(object_of(part(i)));
            const Text its(name ? wide_text(name) : no_wide_text());
            void *const kinds = one_kept(PART_KINDS, 0xc, 0x833960);
            uint8_t *const to = part(i);
            refers_to(to, tell<void *>(0x834120, kinds, self, &its));
        }
        if (asked_many() < in<int32_t>(self, MANY)) {
            for (int32_t i = asked_many(); i < in<int32_t>(self, MANY); i++) deleted(object_of(part(i)));
            tell(0x5501e0, self + PARTS, asked_many());
        }
        uint32_t &state = in(self, STATE);
        if (!(state & WAITS_SET)) {
            if (!in(design, LEAST) && !in(design, MORE)) {
                state &= ~(uint32_t)(IS_WAITING | IS_DUE);
                in(self, WAITS) = 0;
            } else {
                state = (state & ~(uint32_t)IS_DUE) | IS_WAITING;
                const bool is_fountain = in(design, KIND) == FOUNTAIN;
                const float least = is_fountain ? 6000 : kept((Exact)in<int32_t>(design, LEAST)), more = is_fountain ? 8000 : kept((Exact)in<int32_t>(design, MORE));
                in<float>(self, WAITS) = kept(luck() * more + least);
            }
            state |= WAITS_SET;
        }
        if (!(state & IS_WAITING)) state &= ~(uint32_t)IS_DUE;
        const uint32_t each = 0xf76ab0;   // (what is done with each: a class of its own)
        tell(0x8294a0, self, &each);
        of(0x82a890, self);
    }
    tell(0x83fad0, called<void *>(0x841750), self);
}

// ---- 0x83c520 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Pieces {   // those of a track in a box
    uint8_t unknown[0x68];
    int32_t many;
    uint32_t unknown6c;
    Pieces() { of(0x8388d0, this); }
    Pieces(const Pieces &) = delete;
    ~Pieces() { of(0x4882d0, this); }
    const uint8_t *get(int32_t i, uint32_t *room) { return tell<const uint8_t *>(0x5cf980, this, room, i); }
};
bool __thiscall track_beside(uint8_t *self, uint8_t *is_station) {   // the first piece of a track that goes through a station's place
    g_repeats_zzzzzzt++;
    enum : uint32_t { DESIGN = 0x16c, TURN = 0x17c, HEIGHT = 0x1dc, TRACK = 0x2a4, KIND = 0x48, ITS_WIDE = 0x10, ITS_DEEP = 0x14, STATION = 0x1c, SEEN_AS = 3 };
    const uint8_t *const grid = grid_there();
    const uint8_t *const design = in<const uint8_t *>(self, DESIGN);
    if (in((void *)design, KIND) != STATION) {
        *is_station = 0;
        return false;
    }
    const int32_t x = of<int32_t>(0x838ac0, self), z = of<int32_t>(0x838b60, self);
    int32_t far_x = x, far_z = z;
    const uint32_t turn = in(self, TURN);
    if (turn < 4) {
        const bool is_across = turn & 1;
        far_x += in<int32_t>((void *)design, is_across ? ITS_DEEP : ITS_WIDE), far_z += in<int32_t>((void *)design, is_across ? ITS_WIDE : ITS_DEEP);
    }
    const auto edge = [grid](uint32_t from, uint32_t size, int32_t square) { return (Exact)square * in<float>((void *)grid, size) + in<float>((void *)grid, from); };
    const Exact height = in<int32_t>(self, HEIGHT);
    const Place low = {kept(edge(LEFT, WIDE, x - 1) + 0.100000001f), kept(height - 3.0f), kept(edge(FRONT, DEEP, z - 1) + 0.100000001f)};
    const Place high = {kept(edge(LEFT, WIDE, far_x + 1) - 0.100000001f), kept((Exact)kept(height) + 3.0f), kept(edge(FRONT, DEEP, far_z + 1) - 0.100000001f)};
    {
        Pieces found;
        tell(0x48c5d0, looker(), &low, &high, &found);
        of(0x83a7b0, self);
        uint8_t *const track = self + TRACK;
        const auto piece_at = [&found](int32_t i) {
            uint32_t room[5];
            uint8_t *const its = part_of((void *)(found.get(i, room) + 4), PIECE);
            reference_gone(room, 0);
            return its;
        };
        {
            uint32_t room[5];
            const uint8_t *const first = found.get(0, room);
            refers_as(track, (uint8_t *)first);
            reference_gone(room, 0);
        }
        if (found.many != 1) {
            uint8_t *piece = piece_at(0);
            for (int32_t i = 1; !piece && i < found.many; i++) piece = piece_at(i);
            refers_to(track, piece);
            bool goes_on = true;
            for (int32_t times = 0; piece && goes_on && times < found.many; times++) {   // back to where it comes in
                uint8_t *const next = piece_after(piece);
                bool is_here = false;
                if (next)
                    for (int32_t i = 0; i < found.many; i++) {
                        uint32_t room[5];
                        uint8_t *const its = part_of((void *)(found.get(i, room) + 4), PIECE);
                        reference_ended(room);
                        if (its && its == next) is_here = true, piece = its;
                    }
                if (is_here) continue;
                goes_on = false;
                refers_to(track, piece);
            }
        }
        if (uint8_t *const its = part_of(track + 4, PIECE)) tell(0x82fc00, design_of(its), (uint32_t)SEEN_AS);
        *is_station = 1;
    }
    return true;
}

// ---- 0x421db0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Film {
    uint32_t words[11];
    Film() { of(0x445fb0, this); }
    Film(const Film &) = delete;
    ~Film() { of(0x421120, this); }
};
struct FileRead {
    uint32_t all, size;
    FileRead() : all(0), size(0) {}
    FileRead(const FileRead &) = delete;
    ~FileRead() { of(0x41bbe0, this); }
};
void __thiscall pictures_go_on(uint8_t *self, uint32_t) {   // one more of the files' pictures is read, those there are stay
    g_repeats_zzzzzzt++;
    enum : int32_t { WINDOW = -0xf0, WINDOW_FLAGS = -0x5c };
    enum : uint32_t { TEXTURES = 0x18, TEXTURES_MANY = 0x1c, SHOWN = 0x20, FILES = 0x28, MANY = 0x2c, CHOSEN = 0x30, WHOSE = 0x3c, IS_FOR_ONE = 0x58, MAY_BE_FILM = 0x59, SAYS = 0x6c };
    enum : uint32_t { HELD = 0x18, HELD_NO_MORE = 0x1c, SET = 0x20, CHANGED = 0xe4, WORDS = 0xf4, FORM = 0x15, SIDE = 0x40, MATERIALS = 0x13d0e04, FONT = 0x1302bd8, OTHER_COLOUR = 0x12fec4c, KIND = 0x13037e0 };
    enum : int32_t { NONE = -1, MOST = 0x100 };
    struct File { Block path; uint32_t wide, high; int32_t place; float corners[4]; uint8_t is_read, was_tried, unknown22, is_film; uint32_t unknown24; void *listed; };
    static_assert(sizeof(File) == 0x2c && offsetof(File, is_read) == 0x20);
    struct Held { uint32_t row; uint8_t *all; };
    if (!(self[WINDOW_FLAGS] & 1)) return;
    uint8_t *const window = self + WINDOW;
    if (!other<ATTRACTION>(self, WHOSE) && self[IS_FOR_ONE]) of(0x6b0990, window);
    const auto files = [self] { return in<File *>(self, FILES); };
    int32_t next = NONE, place = 0;
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        const File &file = files()[i];
        if (file.is_read) {
            if (place < file.place + 1) place = file.place + 1;
        } else if (next == NONE && !file.was_tried && of<uint8_t>(0x6adf50, file.listed)) {
            files()[i].was_tried = 1;
            next = i;
        }
    }
    if (next != NONE && place < MOST) {
        File &file = files()[next];
        file.place = place;
        const float whole_of_it[4] = {0, 0, 1, 1};
        tell(0xbe7450, file.corners, whole_of_it);
        if (place >= in<int32_t>(self, TEXTURES_MANY)) {
            tell(0x41b950, self + TEXTURES, place + 1);
            void **const textures = in<void **>(self, TEXTURES);
            textures[place] = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbfacb0)(2, SIDE, SIDE, 1, 0, 1);
            tell(0x41ba40, self + SHOWN, place + 1);
            void *shown = memory(0x44);
            if (shown) {
                const Text material(made_by(0xbcfb10, "SIOpaque"));
                void *const texture = in<void **>(self, TEXTURES)[place];
                shown = tell<void *>(0xbe6b70, shown, tell(0xbdf160, at<void *>(MATERIALS), &material), texture);
            }
            in<void **>(self, SHOWN)[place] = shown;
        }
        if (void *const texture = in<void **>(self, TEXTURES)[place]) {
            Held held;
            ask(texture, HELD, &held, 0u, 0u, 2u);
            if (held.all) {
                struct Shown { uint32_t classes[2], form, deep, unknown10, unknown14, unknown18, unknown1c, wide, high; uint8_t *bits; uint32_t row; } const to = {{0xf277c8, 0xf27770}, FORM, 1, 0, 3, 0, 0, SIDE, SIDE, held.all, held.row};
                struct { uint32_t wide, high, unknown[5]; } its;
                file.is_film = 0;
                file.unknown22 = 0;
                const auto is_read = [&](uint32_t wide, uint32_t high) {
                    file.wide = wide, file.high = high;
                    file.is_read = 1;
                    ask(window, CHANGED);
                };
                if (!((uint32_t(__stdcall *)(const void *, uint32_t, uint32_t, const char *, uint32_t, uint32_t, uint32_t, void *))0xcf478b)(&to, 0, 0, letters_of(file.path), 0, 4, 0, &its)) is_read(its.wide, its.high);
                else if (self[MAY_BE_FILM]) {
                    Film film;
                    uint32_t other_film;
                    of(0x46aa80, &other_film);
                    FileRead read;
                    ask(texture, HELD_NO_MORE);
                    uint32_t wide, high;
                    const auto is_shown_by = [&](uint32_t opener, void *with) { return tell<uint8_t>(opener, with, &file.path, texture, (uint32_t)SIDE, (uint32_t)SIDE, &read, &wide, &high, 0u, 1u) != 0; };
                    if (is_shown_by(0x445eb0, &film) || is_shown_by(0x46aa90, &other_film)) {
                        file.is_film = 1;
                        is_read(wide, high);
                    }
                    ask(texture, HELD, &held, 0u, 0u, 2u);
                }
            }
            ask(texture, HELD_NO_MORE);
            ask(texture, SET, 0u);
        }
    }
    if (in<int32_t>(self, CHOSEN) == next) tell(0x41e400, window, next);
    struct { float wide, high; } size;
    {
        Text room;
        const Block *const words_there = ask<const Block *>(in<void *>(self, SAYS), WORDS, &room);
        const uint32_t font = at(FONT), kind = at(KIND);
        const float width = kept(wide(in<void *>(self, SAYS)));
        tell(0x692710, writer_there(), &size, words_there, kind, font, font, width);
    }
    const bool has_room = high(in<void *>(self, SAYS)) < size.high;
    tell(0xbd14e0, in<uint8_t *>(self, SAYS) + 0xec, has_room ? 0x1304744u : 0x13037d8u);
    const uint32_t colour = at(has_room ? (uint32_t)OTHER_COLOUR : (uint32_t)FONT);
    in(in<void *>(self, SAYS), 0xe4) = in(in<void *>(self, SAYS), 0xe8) = colour;
}

// ---- 0x4f1050 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Models {   // to be shown together
    struct Model { void *its; uint32_t unknown; } *all;
    int32_t many;
    Models() : all(nullptr), many(0) {}
    Models(const Models &) = delete;
    ~Models() { if (all) freed(all); }
    void add(void *model) {
        tell(0x4eed70, this, many + 1);
        all[many - 1] = {model, 0};
    }
};
void __fastcall chosen_shown(uint8_t *self) {   // turning, with what it is called and what it costs
    g_repeats_zzzzzzt++;
    enum : uint32_t { PAGE_OF = 0x144, SHOW = 0x14c, SAYS = 0x1cc, SHOWN_TOO = 0x5c4, SHOP = 0x5cc, COLOURS_SHOWN = 0x5d0, LIST_CHOSE = 0x60c, WAS = 0x618, WAS_BACK = 0x61c, NOW = 0x620, NOW_BACK = 0x624, COLOURS = 0x660 };
    enum : uint32_t { SHOW_SAYS = 0x1a0, PRICES = 0x6f4, ONLY_NAMES = 0x10edc90, TEXTS_TABLE = 0x1303cfc, LOOK = 0xa8 };
    enum : uint32_t { MODEL = 4, KIND_FLAGS = 0x18, HAS_MORE = 0x400000, LEVEL = 0xe4, OTHER = 0x170, FIRST_PAGE = 1, NO_PAGE, THIRD_PAGE, LAST_PAGE };
    static constexpr float WHOLE_TURN = 6.28318548f, SWING = 0.188495561f;
    const auto show = [self] { return in<void *>(in<void *>(self, SHOW), 0xc); };
    {
        Block &says = in<Block>(show(), SHOW_SAYS);
        let_go(says);
        says = wide_text(NOTHING);
    }
    uint8_t *kind = in<uint8_t *>(self, NOW);
    uint8_t is_back = self[NOW_BACK];
    if (!kind)
        if (void *const chose = in<void *>(self, LIST_CHOSE)) {
            uint8_t *const its = in<uint8_t *>(chose, 0x18);
            kind = in<uint8_t *>(its, 8);
            is_back = its[0x30];
        }
    const uint32_t page = in(self, PAGE_OF);
    const bool is_shown = page >= FIRST_PAGE && page <= LAST_PAGE;
    if (is_shown && (page == NO_PAGE || !kind)) {
        tell(0x83f800, show(), 0u, 0u);
        tell(0x4d7e70, in<void *>(self, SAYS), NOTHING);
        in(self, WAS) = 0;
        return;
    }
    if (is_shown && !(kind == in<uint8_t *>(self, WAS) && is_back == self[WAS_BACK])) {
        Models models;
        const auto also = [&](void *of_kind) {
            if (void *const more = ((void *(__fastcall *)(void *, void *, uint32_t))0x5ce1d0)(in<void *>(self, SHOP), of_kind, 0)) models.add(more);
        };
        models.add(in<void *>(kind, MODEL));
        also(kind);
        if (in(kind, KIND_FLAGS) & HAS_MORE && in<int32_t>(kind, LEVEL) >= 3 && in(kind, OTHER))
            if (void *const more = in<void *>(of<void *>(0x4ed410, kind), MODEL)) {
                models.add(more);
                also(of<void *>(0x4ed410, kind));
            }
        tell(0x83f900, show(), &models);
        if (in(self, PAGE_OF) == LAST_PAGE) {
            const auto colours = [self] { return tell<const uint32_t *>(0x846a90, in<uint8_t *>(self, COLOURS) + 0x40, 0u); };
            if (in(self, COLOURS_SHOWN)) {
                static const uint32_t SETS[] = {0x59a110, 0x59a130, 0x59a150};
                for (uint32_t i = 0; i < 3; i++) {
                    const uint32_t colour = colours()[i];
                    tell(SETS[i], in<void *>(self, COLOURS_SHOWN), 0u, colour);
                }
            }
            const uint32_t *const first = colours();
            const uint32_t third = colours()[2], second = colours()[1];
            tell(0x83dbc0, show(), first[0], second, third);
        } else {
            void *const its = in<void *>(self, SHOWN_TOO);
            const auto colours = [its] { return ask<const uint32_t *>(its, LOOK, 0u); };
            const uint32_t *const first = colours();
            const uint32_t third = colours()[2], second = colours()[1];
            tell(0x83dbc0, show(), first[0], second, third);
        }
        const Exact faces = 1.57079637f - tell<Exact>(0xbc6aa0, kind, (uint32_t)!is_back);
        float angle = kept(faces);
        if (faces < 0) angle = kept((Exact)angle + WHOLE_TURN);
        if (!(angle < WHOLE_TURN)) angle = kept((Exact)angle - WHOLE_TURN);
        tell(0x839120, show(), angle);
        tell(0x839170, show(), kept((Exact)angle - SWING), kept((Exact)angle + SWING));
        tell(0x839190, show(), 0.1f);
    }
    if (!kind) tell(0x4d7e70, in<void *>(self, SAYS), NOTHING);
    else {
        struct ByKey : Found {
            const void *found;
            explicit ByKey(uint8_t *kind) {
                Text room;
                const Bytes key(*tell<const Block *>(0x4efb90, kind, &room));
                found = tell<const void *>(0x410c90, this, &key, (uint32_t)TEXTS_TABLE, 1u);
            }
        } its(kind);
        Text says(wide_text(NOTHING));
        const auto own_name = [kind] {
            const char *const name = in<const char *>(kind, 0);
            return name ? wide_text(name) : no_wide_text();
        };
        const bool is_found = its.is_there() && !at(ONLY_NAMES);
        let_go(says.handed_over());
        says.block = is_found ? wide_or_none((const uint16_t *)its.its) : own_name();
        if (const int32_t price = tell<int32_t>(0xbb47d0, in<void *>(in<void *>(self, SHOP), PRICES), own_name())) {
            struct Amount : Text {
                explicit Amount(int32_t much) { ((void(__fastcall *)(Text *, int32_t))0x6bef60)(this, much); }
            } const amount(price);
            text_shared(in<Block>(show(), SHOW_SAYS), amount.block);
        }
        tell(0x41bea0, in<void *>(self, SAYS), &says);
    }
    in<uint8_t *>(self, WAS) = kind;
    self[WAS_BACK] = is_back;
}
// ---- 0x427950 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall water_numbers_shown(uint8_t *self) {   // on the screen, for those who set the water up
    g_repeats_zzzzzzt++;
    enum : uint32_t { NIGHT_SHOWN = 0x670, SHOWN = 0x72c, TIME = 0x114, CURVES = 0x520, CHOSEN = 0x688, TIMES = 0x68c, NIGHT = 0x1103b78, NIGHT_SAYS = 0xf27f34, NAMES = 0xf27ee8, FORM = 0xf27cbc, NAME_ROOM = 0x1c, NIGHT_ROOM = 0x18, MANY = 20 };
    static constexpr float SHOWN_FOR = 9.99999975e-05f;
    const auto line = [](uint32_t which, const char *form, auto... numbers) { ((void(__cdecl *)(uint32_t, uint32_t, const char *, ...))0x496c60)(which, 0, form, (double)numbers...); };
    if (in<float>(self, NIGHT_SHOWN) > SHOWN_FOR)
        for (uint32_t i = 0; i < 3; i++) line(5 + i, words(NIGHT_SAYS - i * NIGHT_ROOM), at<float>(NIGHT + i * 4));
    if (!(in<float>(self, SHOWN) > SHOWN_FOR)) return;
    Block names[MANY];
    for (uint32_t i = 0; i < MANY; i++) names[i] = wide_text(words(NAMES - i * NAME_ROOM));
    float now[MANY];
    const uint32_t time = in(self, TIME);
    for (uint32_t i = 0; i < MANY; i++) now[i] = kept(tell<Exact>(0x426950, self + CURVES + i * 0x10, time, 1u));
    for (uint32_t i = 0; i < MANY; i++) {
        Text says;
        joined(names[i], &says.block, words(FORM));
        if (i == in(self, CHOSEN)) add_letters(says.block, " *");
        add_letters(says.block, "\n");
        const float times = in<float>(self, TIMES + i * 4);
        line(3 + i, letters_of(says.block), times, now[i], (Exact)now[i] * times);
    }
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(names, sizeof(Block), MANY, 0x4012e0);
}

// ---- 0x848e30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct At { uint32_t unknown; int32_t x, z, height; uint32_t turn; };
bool __thiscall may_be_put(uint8_t *self, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t turn, int32_t most_over, uint32_t, uint32_t *why, uint32_t how, uint32_t also, const At *place) {
    g_repeats_zzzzzzt++;
    enum : uint32_t { DESIGN = 0x20, COLOUR = 0xb4, OTHER_COLOUR = 0xb8, ACROSS_MANY = 0x10, ALONG_MANY = 0x14, CELLS = 0x18, KIND = 0x48, HAS_NO_EDGE = 0x2e, GRID_CELLS = 0x24, WATER = 0x133a270, RIDES = 0x13cdfe4 };
    enum : uint32_t { AREA = 0x1c, ON_WATER = 0x28, OVER_WATER = 0x2c, OF_SCENERY = 0x48, OF_RIDE = 0x88, OF_ATTRACTION = 0x94, OF_PARK = 0x9c, ANYWHERE = 0x10edc60, OVER_OTHERS = 0x10edc68 };
    enum Why : uint32_t { NOT_YOURS = 1, IN_THE_WAY, HITS, TOO_HIGH, NOT_WATER, UNDER_WATER, NO_ROOM_FOR_RIDE };
    struct Cell { uint32_t flags; int32_t low, high; uint32_t unknown[2]; };
    struct Ground { uint8_t unknown[0x12], flags, unknown13[5]; };
    static_assert(sizeof(Cell) == 0x14 && sizeof(Ground) == 0x18);
    struct Hit {   // what stands there
        uint8_t unknown[0x34];
        uint32_t x, z;
        uint8_t is_free, unknown3d[0x3f];
        Hit(uint8_t *self, const At *place, uint32_t how, uint32_t also) { tell(0x8467c0, this, self, place, how, also); }
        Hit(const Hit &) = delete;
        ~Hit() { of(0x4882d0, this); }
    };
    struct Where { uint8_t room[0x20]; Where() { of(0x80b630, this); } Where(const Where &) = delete; ~Where() { of(0x80ba80, this); } };
    const auto fails = [why](uint32_t reason) {
        if (why) *why = reason;
        return false;
    };
    struct { int32_t x0, z0, x1, z1; uint32_t more[2]; } area;
    of(0x843900, &area);
    ask(self, AREA, &area);
    tell(0x843a30, &area, turn);
    uint8_t *const grid = grid_there();
    if (place->x < 0 || place->z < 0 || place->x - area.x0 + area.x1 + 1 > grid[ACROSS] || place->z - area.z0 + area.z1 + 1 > grid[ALONG]) return fails(NOT_YOURS);
    called<void *>(0x440fd0);
    const bool is_yours_only = !tell<uint8_t>(0x43ffb0, called<void *>(0x440fd0), 0x2au);
    Hit hit(self, place, how, also);
    if (ask(self, OF_RIDE)) in(called<void *>(0x491140), 0xcc) = (uint32_t)-2;
    struct Square { uint8_t x, z; };
    const auto design = [self] { return in<uint8_t *>(self, DESIGN); };
    const auto cell_of = [design](int32_t a, int32_t b) -> const Cell & { return in<const Cell *>(design(), CELLS)[in<int32_t>(design(), ACROSS_MANY) * b + a]; };
    const auto square_of = [&](int32_t a, int32_t b) -> Square {
        uint32_t x, z;
        ((void(__fastcall *)(uint32_t, uint32_t, int32_t, int32_t, uint32_t *, uint32_t *, uint32_t, void *))0x8275d0)(0, 0, a, b, &x, &z, place->turn, design());
        return {(uint8_t)(x + place->x), (uint8_t)(z + place->z)};
    };
    const auto is_over = [&](Square its, bool edges) { return ((uint8_t(__fastcall *)(const At *, void *, uint32_t, uint32_t, uint32_t))0x85f820)(place, self, its.x, its.z, edges) != 0; };
    for (int32_t b = 0; b < in<int32_t>(design(), ALONG_MANY); b++)
        for (int32_t a = 0; a < in<int32_t>(design(), ACROSS_MANY); a++) {
            if (!(cell_of(a, b).flags & 1)) continue;
            const Square its = square_of(a, b);
            const uint32_t x = its.x, z = its.z;
            const int32_t height = cell_of(a, b).low + place->height;
            float level;
            uint8_t is_water;
            const auto has_water = [&] { return tell(0x93dbf0, one_of<void>(WATER, 0x178, 0x947720), x, z, &level, &is_water) != 0; };
            if (ask<uint8_t>(self, ON_WATER)) {
                if (!has_water() || !is_water) return fails(NOT_WATER);
                const int32_t surface = ((int32_t(__stdcall *)(float))0x85cae0)(level);
                if (surface + ask<int32_t>(self, OVER_WATER) != place->height) return fails(NOT_WATER);
            } else {
                float least, most;
                tell(0x8bcf80, grid, x, z, &least, &most);
                if (has_water()) {
                    const float under = kept((Exact)level - of<int32_t>(0x846bb0, self));
                    if (((uint8_t(__fastcall *)(const At *, void *, uint32_t, uint32_t, float))0x85f8c0)(place, self, x, z, under) && !is_over(its, false)) return fails(UNDER_WATER);
                    most = level;
                }
                if (most_over >= 0 && most < (Exact)(height - most_over)) return fails(TOO_HIGH);
            }
            if (is_yours_only && !(in<const Ground *>(grid, GRID_CELLS)[grid[ACROSS] * z + x].flags & 2)) return fails(NOT_YOURS);
            hit.x = x, hit.z = z;
            hit.is_free = 1;
            tell(0x48c620, looker(), x, z, &hit);
            if (!hit.is_free) return fails(HITS);
            const int32_t low = cell_of(a, b).low + place->height, high = cell_of(a, b).high + place->height;
            const auto as_high = [](int32_t steps) { return kept(of<Exact>(0x85cb20, (void *)(uintptr_t)steps)); };
            {
                void *const map = map_kept();
                const float to = as_high(high), from = as_high(low);
                if (tell<uint8_t>(0x71be20, map, from, to, x, z)) return fails(HITS);
            }
            uint32_t colour = in(self, COLOUR), other_colour = in(self, OTHER_COLOUR);
            if (ask(self, OF_RIDE)) {
                colour = of(0x5d4950, of<void *>(0x5bffe0, ask<void *>(self, OF_RIDE)));
                other_colour = ask(ask<uint8_t *>(self, OF_RIDE) + 0x40, 0x94);
            }
            uint8_t *const looks = design();
            const float to = as_high(high), from = as_high(low);
            if (!tell<uint8_t>(0xb9e4f0, called<void *>(0x491140), looks, from, to, x, z, colour, other_colour)) return fails(HITS);
        }
    const auto may_be_over = [self] {   // the park's own, new enough, unless the scenery says not
        if (!ask(self, OF_ATTRACTION) || !ask(self, OF_PARK)) return false;
        void *const its = ask<void *>(self, OF_PARK);
        const auto version = [its] { return of<const uint8_t *>(0xbb3e70, of<void *>(0xbb4280, its)); };
        if (version()[1] >= 3 && version()[0] == 0x15) return false;
        return !(ask(self, OF_SCENERY) && of(0x448200, ask<void *>(self, OF_SCENERY)));
    };
    const bool is_free = may_be_over();
    if (!at(ANYWHERE) && !(is_free && at(OVER_OTHERS)))
        for (int32_t b = 0; b < in<int32_t>(design(), ALONG_MANY); b++)
            for (int32_t a = 0; a < in<int32_t>(design(), ACROSS_MANY); a++)
                if (cell_of(a, b).flags & 1 && is_over(square_of(a, b), in(design(), KIND) != HAS_NO_EDGE)) return fails(IN_THE_WAY);
    if (ask(self, OF_ATTRACTION)) {
        Where where;
        tell(0x8475e0, self, &where, place);
        if (!tell<uint8_t>(0xa9fb70, at<void *>(RIDES), &where)) return fails(NO_ROOM_FOR_RIDE);
    }
    return !ask(self, OF_ATTRACTION) || of<uint8_t>(0x847870, self);
}

// ---- 0x9489a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall edges_joined(uint8_t *self) {   // the water at the edges of the land made as that which it meets
    g_repeats_zzzzzzt++;
    enum : uint32_t { WIDE_OF_IT = 0x58, SIDES = 0x5c, OTHERS = 0xb0, BODIES = 0x160, IS_BUSY = 0x168, CORNERS = 0x24, ALONG_X = 3, ALONG_Z = 5, MOST = 0x400 };
    struct Water { uint8_t unknown[0x30]; float height; uint8_t unknown34[8]; int32_t body; };
    struct Side { uint32_t unknown; Water *water; uint32_t unknown8[3], flags; };
    struct Body { int32_t many; uint8_t has_changed, unknown[3]; void *its; };
    struct Edge { int32_t x, z; uint16_t side, body; float height; };
    static_assert(offsetof(Water, body) == 0x3c && sizeof(Side) == 0x18 && sizeof(Body) == 0xc && sizeof(Edge) == 0x10);
    if (in(self, IS_BUSY)) return;
    uint8_t *const grid = grid_known();
    const int32_t wide = grid[ACROSS], deep = grid[ALONG];
    const auto side_at = [self](uint32_t x, uint32_t z, uint32_t half) -> Side & { return in<Side *>(self, SIDES)[(self[WIDE_OF_IT] * z + x) * 2 + half]; };
    const auto gone = [](Water *water) {
        if (!water) return;
        of(0x90dc10, water);
        destroyed(water);
    };
    const auto left = [self](int32_t which) { tell(0x9423a0, self, which); };
    const auto left_here = [self](int32_t which) {   // (as that does)
        const auto body = [self, which]() -> Body & { return in<Body *>(self, BODIES)[which]; };
        if (--body().many) {
            body().has_changed = 1;
            return;
        }
        if (void *const its = body().its) {
            of(0x9127f0, its);
            destroyed(its);
        }
        body().its = nullptr;
        body().has_changed = 0;
    };
    const auto joined_to = [&](Side &side, uint32_t ways, int32_t x, int32_t z, uint16_t which, auto leaves) {
        if (!side.water || !(side.flags & ways)) return;
        Edge edge;
        edge.x = x, edge.z = z, edge.side = which, edge.height = side.water->height;
        int32_t body = side.water->body;
        const Exact height = tell<Exact>(0x95bc10, in<void *>(self, OTHERS), &edge, &body);
        Water *const water = side.water;
        if (body == water->body) return;
        if (!(height == water->height)) return gone(water);
        if (water->body >= 0) {
            tell(0x946640, self, water->body, body);
            return;
        }
        leaves(water->body);
        side.water->body = body;
        tell(0x942320, self, side.water->body);
    };
    bool is_done;
    do {
        is_done = true;
        for (int32_t x = 0; x < wide; x++) joined_to(side_at((uint8_t)x, 0, 0), ALONG_X, x, 0, 2, left);
        for (int32_t z = 0; z < deep; z++) joined_to(side_at((uint8_t)(wide - 1), (uint8_t)z, 1), ALONG_Z, wide - 1, z, 1, left);
        for (int32_t x = wide - 1; x >= 0; x--) joined_to(side_at((uint8_t)x, (uint8_t)(deep - 1), 1), ALONG_X, x, deep - 1, 3, left_here);
        for (int32_t z = deep - 1; z >= 0; z--) joined_to(side_at(0, (uint8_t)z, 0), ALONG_Z, 0, z, 0, left_here);
        Edge found[MOST];
        const int32_t many = tell<int32_t>(0x95c260, in<void *>(self, OTHERS), found);
        if (many <= 0) return;
        struct Kind { uint8_t half, ways; int8_t one, other; };
        static const Kind KINDS[] = {{0, ALONG_Z, 0, 2}, {1, ALONG_Z, 1, 3}, {0, ALONG_X, 0, 1}, {1, ALONG_X, 2, 3}};
        for (int32_t i = 0; i < many; i++) {   // what is not there yet
            const Edge &edge = found[i];
            const Kind &kind = KINDS[edge.side & 3];
            struct { uint8_t x, z, half, unused; } const place = {(uint8_t)edge.x, (uint8_t)edge.z, kind.half, 0};
            const float *const corners = in<const float *>(grid, CORNERS) + (grid[ACROSS] * place.z + place.x) * 6;
            if (!(corners[kind.one] < edge.height) && !(corners[kind.other] < edge.height)) continue;
            Side &side = side_at(place.x, place.z, place.half);
            if (side.water && side.flags & kind.ways) {
                if (side.water->height == edge.height) continue;
                gone(side.water);
            }
            uint32_t made;
            if (tell(0x948220, self, place, edge.height, &made, (uint32_t)edge.body)) is_done = false;
        }
    } while (!is_done);
}

// ---- 0xafa7c0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall tiles_moved_along(uint8_t *self) {   // as far as the land has grown, and drawn for where they are now
    g_repeats_zzzzzzt++;
    enum : uint32_t { WHERE = 8, TILES = 0x14, ROWS = 0x2c, COLUMNS = 0x30, IS_STALE = 0x34, FROM_ROW = 0x1070, FROM_COLUMN = 0x1074, HAS_MOVED = 0x1078, DRAWN = 0x13ce65c, PATCHES = 0x28, IS_THERE = 1, NONE = 0xffffffff };
    struct Tile { uint32_t x, z, before, next, flags, patches[4], unknown24, number; };
    static_assert(sizeof(Tile) == 0x2c);
    if (!self[HAS_MOVED]) return;
    self[HAS_MOVED] = 0;
    float *const grid = (float *)grid_there();
    const auto squares = [grid](uint32_t from, uint32_t size) { return whole((Exact)grid[from / 4] / grid[size / 4] + 0.5f); };
    const int32_t rows_on = squares(FRONT, DEEP) - in<int32_t>(self, FROM_ROW), columns_on = squares(LEFT, WIDE) - in<int32_t>(self, FROM_COLUMN);
    const auto rows = [self] { return in<int32_t>(self, ROWS); };
    const auto columns = [self] { return in<int32_t>(self, COLUMNS); };
    const auto tiles = [self] { return in<Tile *>(self, TILES); };
    const auto number_of = [&](int32_t row, int32_t column) { return (uint32_t)(row * columns() + column); };
    const auto copied = [&](bool are_made) {
        const uint32_t many = rows() * columns();
        void *const room = room_for_many(many * sizeof(Tile));
        if (room && are_made) ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0x402b90)(room, sizeof(Tile), many, 0xaf8cf0);
        memcpy(room, tiles(), many * sizeof(Tile));
        return (Tile *)room;
    };
    const auto put = [&](uint32_t to, const Tile &from) {
        Tile &tile = tiles()[to];
        tile = from;
        if (!(tile.flags & IS_THERE)) return;
        if (tile.next != NONE) tiles()[tile.next].before = to;
        in<uint32_t *>(self, WHERE)[tiles()[to].number] = to;
    };
    const auto each_on = [](int32_t many, int32_t on, auto f) {   // f(to, from), those first that are not needed any more
        if (on > 0)
            for (int32_t i = 0; i < many; i++) f(i, (i + on) % many);
        else
            for (int32_t i = many - 1; i >= 0; i--) f(i, (i + many * 4 + on) % many);
    };
    if (rows_on) {
        Tile *const before = copied(true);
        each_on(rows(), rows_on, [&](int32_t to, int32_t from) {
            for (int32_t column = 0; column < columns(); column++) put(number_of(to, column), before[number_of(from, column)]);
        });
        destroyed(before);
    }
    if (columns_on) {
        Tile *const before = copied(false);
        each_on(columns(), columns_on, [&](int32_t to, int32_t from) {
            for (int32_t row = 0; row < rows(); row++) put(number_of(row, to), before[number_of(row, from)]);
        });
        destroyed(before);
    }
    for (int32_t row = 0; row < rows(); row++)
        for (int32_t column = 0; column < columns(); column++)
            for (uint32_t number = number_of(row, column); number != NONE;) {
                Tile &tile = tiles()[number];
                if (!(tile.flags & IS_THERE)) break;
                for (uint32_t i = 0; i < 4; i++) {
                    uint8_t *const patches = grid_there() + PATCHES;
                    tile.patches[i] = tell(0x8c51f0, patches, in<uint32_t *>(patches, 0xc) + (i << 8) + (uint8_t)column, column, row, i, tile.x, tile.z);
                }
                number = tile.next;
            }
    at<uint8_t *>(DRAWN)[IS_STALE] = 1;
    self[IS_STALE] = 1;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7f95b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe4, 0xaf, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZT::FamousGuestComes", 0x7f95b0, first_0x7f95b0, (&famous_guest_comes), &g_repeats_zzzzzzt);
static const uint8_t first_0x72ba70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x7e, 0xc4, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZT::PathPutDown", 0x72ba70, first_0x72ba70, (&path_put_down), &g_repeats_zzzzzzt);
static const uint8_t first_0x832c30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xfe, 0xfa, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZT::ShownAsDesigned", 0x832c30, first_0x832c30, (&shown_as_designed), &g_repeats_zzzzzzt);
static const uint8_t first_0x83c520[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa8, 0x05, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZT::TrackBeside", 0x83c520, first_0x83c520, (&track_beside), &g_repeats_zzzzzzt);
static const uint8_t first_0x421db0[] = {0x6a, 0xff, 0x68, 0x8a, 0x6f, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZT::PicturesGoOn", 0x421db0, first_0x421db0, (&pictures_go_on), &g_repeats_zzzzzzt);
static const uint8_t first_0x4f1050[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xcf, 0x72, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZZZZT::ChosenShown", 0x4f1050, first_0x4f1050, (&chosen_shown), &g_repeats_zzzzzzt);
static const uint8_t first_0x427950[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x15, 0x79, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZT::WaterNumbersShown", 0x427950, first_0x427950, (&water_numbers_shown), &g_repeats_zzzzzzt);
static const uint8_t first_0x848e30[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xfc, 0x0f, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZZT::MayBePut", 0x848e30, first_0x848e30, (&may_be_put), &g_repeats_zzzzzzt);
static const uint8_t first_0x9489a0[] = {0xb8, 0x88, 0x40, 0x00, 0x00, 0xe8, 0xc6, 0x4d, 0x49, 0x00, 0x57, 0x8b, 0xf9, 0x8b};
REWRITE("RepeatsZZZZZZT::EdgesJoined", 0x9489a0, first_0x9489a0, (&edges_joined), &g_repeats_zzzzzzt);
static const uint8_t first_0xafa7c0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe1, 0xe3, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZZZZT::TilesMovedAlong", 0xafa7c0, first_0xafa7c0, (&tiles_moved_along), &g_repeats_zzzzzzt);
