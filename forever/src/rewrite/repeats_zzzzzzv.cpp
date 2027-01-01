// A guest who comes to the park, somewhere for a guest to look at, the camera seat nearest to where one points, a text put in its box line by
// line, the guest nearest to what is waited for, what a piece of track stands on (tested by tools/equiv/tests/repeats_zzzzzzv.inc).
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzv;

struct Spot { float x, y, z; uint32_t none = NO_NUMBER; };

// ---- 0x76d240 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__fastcall guest_comes(uint8_t age, uint8_t look, void *gate, void *from) {   // none when there is no look for them, or nowhere to come in
    g_repeats_zzzzzzv++;
    enum : uint32_t { COUNTS = 0x1306194, GUEST_SIZE = 0x590, LOOKS = 3, TRICKS = 0x134180c, CROWD = 0x1306a64, NO_BALLOONS = 0x10edc08, NO_HATS = 0x10edc10, CARRIES = 0x130694c };
    enum : uint32_t { POSE = 0x50, PLACE = 0x80, LIKES = 0xc0, OFF_BY = 0x100, FACES = 0x110, AGE = 0x120, LOOK = 0x121, FIRST_LOOK = 0x124, WAY = 0x198, FROM = 0x1bc, CARRIED = 0x31c, IS_NEW = 0x444 };
    enum : uint32_t { ALL = 0x60, BY_KIND = 0x74, GROWN_ONES = 0x88, YOUNG_ONES = 0x9c, CHILDREN = 0xb0, COMERS = 0x100, COMES_IN = 0xd };
    enum : uint8_t { CHILD, YOUNG, GROWN, AGES, ANY_AGE, ANY_LOOK = 2 };
    struct Steps { Bits *all; uint32_t unknown; int16_t now; };
    struct Count { float *all; int32_t now; };
    land_there();
    if (age >= ANY_AGE) age = (uint8_t)(any() % AGES);
    if (look >= ANY_LOOK) look = (uint8_t)whole(kept(below(kept(luck() * 2))));
    void *looks[LOOKS];
    if (!((uint8_t(__fastcall *)(uint8_t, uint8_t, void **))0x7c2ff0)(age, look, looks)) return nullptr;
    if (!gate) gate = of<void *>(0x758b50, &from);
    if (!gate) return nullptr;
    uint8_t *const guest = (uint8_t *)made_new(GUEST_SIZE, 0x76b880, 0u, 0u, 0u);
    for (uint32_t i = 0; i < LOOKS; i++) refers_to(guest + FIRST_LOOK + i * 0x14, looks[i]);
    guest[LOOK] = look;
    guest[AGE] = age;
    of(0x75a800, guest);
    Place room;
    const Bits *const middle = tell<const Bits *>(0x726930, gate, &room);
    Steps &way = in<Steps>(guest, WAY);
    tell(0x7e5110, &way, 1u);
    way.all[0] = *middle;
    way.now = 0;
    float *const off = &in<float>(guest, OFF_BY);
    for (uint32_t i = 0; i < 3; i += 2) off[i] = kept(luck() * 2.5f - 1.25f);
    in<Matrix>(guest, POSE) = UNMOVED;
    const float *const begins = (const float *)&way.all[0] + way.now * 4;
    for (uint32_t i = 0; i < 3; i++) in<float>(guest, PLACE + i * 4) = kept((Exact)begins[i] + off[i]);
    in<float>(guest, FACES) = kept(luck() * 6.28318548f);
    for (uint32_t i = 0; i < 6; i++) guest[LIKES + i] = any() & 0xf;
    uint8_t *const counts = at(COUNTS) ? at<uint8_t *>(COUNTS) : called<uint8_t *>(0x708520);
    const auto counted = [counts](uint32_t which) {
        const Count &its = in<Count>(counts, which);
        its.all[its.now] = kept((Exact)its.all[its.now] + 1.0f);
    };
    if (!from) {
        counted(ALL);
        counted(COMERS);
        if (age < AGES) counted(age == CHILD ? CHILDREN : age == YOUNG ? YOUNG_ONES : GROWN_ONES);
    } else {
        refers_to(guest + FROM, from);
        in<float>(guest, FACES) = ((float(__fastcall *)(uint8_t))0x7c3050)(of<uint8_t>(0x786a90, from));
        tell(0x7cd220, guest, (uint32_t)COMES_IN, 0u);
        counted(BY_KIND);
    }
    guest[IS_NEW] = !from;
    made_known(guest);
    const auto carries = [guest] { return other<CARRIES>(guest, CARRIED); };
    if (age < AGES)
        if (void *const trick = tell<void *>(0x9dad30, at<void *>(TRICKS), (uint32_t)(GROWN - age))) {
            void *const its = carries();
            tell(0x784b20, its, of(0x9d9bc0, trick));
        }
    if (age == YOUNG || age == GROWN) {
        if (!at(NO_BALLOONS) && luck() < 0.200000003f) of(0x786800, carries());
        else if (!at(NO_HATS) && luck() < 0.100000001f) of(0x786830, carries());
    }
    if (at(CROWD)) tell(0x7884b0, at<void *>(CROWD), guest);
    return guest;
}

// ---- 0x5f0b70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct LateSelf { void *self; uint32_t function; };   // (what is called is known only once what it is given is made)
__attribute__((naked)) void late_called() { __asm__("movl 4(%ecx), %eax\n\tmovl (%ecx), %ecx\n\tjmp *%eax"); }
void __thiscall somewhere_to_look(uint8_t *self, uint32_t how) {   // one of the nearest of those that a car's shape has for it
    g_repeats_zzzzzzv++;
    enum : uint32_t { PIECE_OF = 0x40, DESIGN_SHAPE = 0x84, PLACES = 8, MODEL = 0xc, SEAT = 0x12f565c, SITS_IN = 0x40, SEAT_POSE = 0xe0, LOOKS_AT = 0x6c, FOR_LONG = 0x70, IS_AT = 0x80, IS_TOLD = 0x12f54c0, SEEN = 0x90, UP_COUNTS = 0x10eea00 };
    enum : uint32_t { GETS_MANY = 0xc, GETS = 8, GETS_POSE = 0x1c, GETS_KIND = 0x94, KIND = 0x10, FLAGS = 0x18, VERSION = 0xe4, REACH = 0x178, HAS_MORE = 0x400000, LOOKS_DOWN = 0x49, LOOKS_NEAR = 0x47 };
    struct Named { Block name; uint8_t unknown[0x50], kind, unknown55[0xb]; };
    struct Part { uint32_t kind, unknown[4]; uint8_t *names; };
    struct Parts { uint8_t unknown[0x14]; int32_t many; Part **all; };
    struct Shown { int32_t which; uint32_t unknown[3]; float off[3]; uint32_t unknown1c; };
    struct List { Shown *all; int32_t many; };
    static_assert(sizeof(Named) == 0x60 && sizeof(Shown) == 0x20);
    of(0x5f0600, self);
    uint8_t *const shape = in<uint8_t *>(design_of(of<uint8_t *>(0x5efd60, self)), DESIGN_SHAPE);
    void *const places = shape + PLACES;
    const int32_t many = ask<int32_t>(places, GETS_MANY, 0u);
    if (!many) return;
    const Parts *const parts = in<const Parts *>(shape, MODEL);
    if (!parts || parts->many < 1 || parts->all[0]->kind != 3) return;
    uint8_t *const names = parts->all[0]->names;
    const auto kind = [self] { return ask<uint8_t *>(of<uint8_t *>(0x5efd60, self) + PIECE_OF, GETS_KIND); };
    const Bits seat = ask<const Matrix *>(other<SEAT>(self, SITS_IN) + SEAT_POSE, GETS_POSE)->bits();
    const Place &from = (const Place &)seat;
    int32_t *const chosen = (int32_t *)room_for_many(many * 4), *const which = (int32_t *)room_for_many(many * 4);
    float *const far_off = (float *)room_for_many(many * 4);
    float nearest = 10000000;
    int32_t found = 0;
    for (int32_t i = 0; i < many; i++) {
        const Named &named = in<const Named *>(names, 0x10)[i];
        if (named.kind == 2) continue;
        const auto is_to_look_at = [&] {
            enum : uint32_t { LENGTH = 6 };
            if (named.name->length < LENGTH) return false;
            const uint8_t compares = 0;
            Text begins;
            return !tell(0xcd5370, (void *)&compares, part_of_text(named.name, &begins.block, 0, LENGTH), "LookAt");
        };
        if (!is_to_look_at()) continue;
        if (at(IS_TOLD)) {
            List &seen = in<List>(self, SEEN);
            const int32_t last = seen.many;
            tell(0x5f02b0, &seen, last + 1);
            seen.all[last].which = i;
            for (float &one : seen.all[last].off) one = 0;
        }
        Matrix room;
        const Place its = ask<const Matrix *>(places, GETS, &room, i)->place();
        const float z = kept((Exact)its.z - from.z), y = kept((Exact)its.y - from.y), x = kept((Exact)its.x - from.x);
        if (y < -0.100000001f && in(kind(), KIND) != LOOKS_DOWN) continue;
        if (((Exact)x + z) * 0.0f - (Exact)y * 1.0f > 0.699999988f) continue;   // (too far below)
        const Exact up = (Exact)y * at<float>(UP_COUNTS), far_from = (up * up + (Exact)x * x) + (Exact)z * z;
        which[found] = i;
        far_off[found] = (float)far_from;
        if (far_from < nearest) nearest = (float)far_from;
        found++;
    }
    const auto reach_of = [](uint8_t *its) { return in(its, FLAGS) & HAS_MORE && in<int32_t>(its, VERSION) >= 3 ? in<float>(its, REACH) : -1.0f; };
    float reach = reach_of(kind());
    if (reach < 0) reach = 10000;
    if (in(kind(), KIND) == LOOKS_NEAR) reach = 4;
    const Exact most = reach + root(nearest);
    const float within = kept(most * most);
    int32_t good = 0;
    for (int32_t i = 0; i < found; i++)
        if (far_off[i] <= within) chosen[good++] = which[i];
    if (far_off) freed(far_off);
    if (which) freed(which);
    if (good) {
        in<int32_t>(self, LOOKS_AT) = chosen[any() % good];
        in<float>(self, FOR_LONG) = kept(luck() * 2 + 4.0f);
        LateSelf late = {self, 0x7cf7e0};
        call_in_place((uintptr_t)&late_called, &late, 0x1c, [](uint8_t *area, void *context) {
            void *&late_self = ((LateSelf *)context)->self;
            in(area, 0x14) = 1;
            in<float>(area, 0x18) = -1;
            in_place::reference_to((uint32_t *)area, late_self);
            late_self = of<void *>(0x4d1840, other<SEAT>(late_self, SITS_IN));
        }, &late);
        Matrix room;
        const Place &its = ask<const Matrix *>(places, GETS, &room, in(self, LOOKS_AT))->place();
        in<Place>(self, IS_AT) = its;
        tell(0x5f07b0, self, how);
    }
    if (chosen) freed(chosen);
}

// ---- 0x57afb0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall camera_seat_pointed_at(uint8_t *self, const float *pointer) {   // with its name and that of what it is on
    g_repeats_zzzzzzv++;
    enum : uint32_t { THINGS = 0x12f4e4c, LIST = 0x64, CARS = 0x6b0, SEATS = 0xc4, CAMERAS = 0x420, SHOWN_IN = 0x11c, POSE = 0x120, ITS_NAME = 0x15c, CAMERA_NAME = 0x160 };
    enum : uint32_t { GETS_NAME = 4, GETS = 8, GETS_MANY = 0xc, IS_CHANGED = 0xe4 };
    uint8_t *const camera = camera_now();
    void *const page = at<void *>(PAGE);
    const auto across = [](float its, Exact size) { return kept((((Exact)its + its) - size) / size); };
    Spot from, way;
    const float down = across(pointer[1], high(page));
    tell(0xcd79c0, camera, across(pointer[0], wide(page)), down, &from, &way);
    Text its_name(wide_text("")), camera_name(wide_text(""));
    float nearest = 100;
    const Row *const first = in<const Row *>(at<void *>(THINGS), LIST);
    for (void *thing = first->next ? first->its : nullptr; thing; thing = of<void *>(0x4bf970, thing)) {
        uint8_t *const train = part_in(thing, TRAIN);
        if (!train) continue;
        for (int32_t i = 0; i < in<int32_t>(train, CARS); i++) {
            void *const car = tell<void *>(0x5a7300, train, i);
            if (!car) continue;
            for (int32_t k = 0; k < in<int32_t>(car, SEATS); k++) {
                void *const seat = tell<void *>(0x561240, car, k);
                if (!seat) continue;
                Text name;
                tell(0x510910, seat, &name.block);
                void *const cameras = in<void *>(seat, CAMERAS);
                if (!cameras) continue;
                for (int32_t which = 0; which < ask<int32_t>(cameras, GETS_MANY, 0u); which++) {
                    Matrix pose;
                    ask(cameras, GETS, &pose, which);
                    const Exact z = (Exact)pose[14] - from.z, y = (Exact)pose[13] - from.y, x = (Exact)pose[12] - from.x;
                    const float off_z = kept(x * way.y - y * way.x), off_y = kept(z * way.x - x * way.z);
                    const Exact off_x = y * way.z - z * way.y, far_off = root((off_x * off_x + (Exact)off_y * off_y) + (Exact)off_z * off_z);
                    if (!(far_off < nearest)) continue;
                    nearest = (float)far_off;
                    Text called_so;
                    ask(cameras, GETS_NAME, &called_so.block, which, 0u);
                    in<Matrix>(self, POSE) = pose;
                    text_shared(its_name.block, name.block);
                    text_shared(camera_name.block, called_so.block);
                }
            }
        }
    }
    const auto named = [self](uint32_t which, const Text &with) {
        void *const shown_in = in<void *>(self, SHOWN_IN);
        text_shared(in<Block>(shown_in, which), with.block);
        ask(shown_in, IS_CHANGED);
    };
    named(ITS_NAME, its_name);
    named(CAMERA_NAME, camera_name);
}

// ---- 0xbd78a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
float __thiscall text_put_in(uint8_t *self, float down, const Block *text, int32_t many, uint32_t colour, float apart, float lines_apart, uint32_t how) {   // where its last line is
    g_repeats_zzzzzzv++;
    enum : uint32_t { AT = 0x50, FONT = 0x74, TALL = 0x90, SIZE = 0x94, ALIGNED = 0x98, FROM = 0x9c, UNTIL = 0xa0, DEVICE = 0x13d0db8, GETS_LETTER = 0x78, PUTS = 0x68 };
    enum Ends : uint32_t { ANYWHERE, AT_A_SPACE, AT_A_LINE, ALL_OF_IT };
    enum : uint32_t { TO_LEFT, TO_RIGHT, TO_MIDDLE };
    struct Font { uint32_t unknown; float above, below; };
    struct Letter { float wide, after; };
    if (!tell<uint8_t>(0xbd1420, self + FONT, 0u)) return down;
    const Font &font = *in<const Font *>(self, FONT + 8);
    const float tall = in<float>(self, TALL), size = in<float>(self, SIZE) == 0 ? tall : in<float>(self, SIZE);
    const float gap = kept((Exact)size * apart), line = kept((Exact)tall * lines_apart);
    in<float>(self, AT + 4) = down;
    for (int32_t start = 0, next; start < many; start = next) {
        uint32_t ends = ANYWHERE;
        int32_t end = start + 1, spaces = -1, i = start;
        float rest = 0, x = in<float>(self, FROM), after = 0;
        next = start + 1;
        const auto rests = [&] { rest = kept((Exact)in<float>(self, UNTIL) - x); };
        for (; i < many; i++) {
            const uint32_t letter = (uint32_t)i < (*text)->length ? (*text)->wide[i] : 0;
            if (letter == '\n' || letter == ' ') {
                rests();
                ends = letter == ' ' ? AT_A_SPACE : AT_A_LINE;
                end = i, next = i + 1;
                if (letter == '\n') break;
                spaces++;
            }
            const Letter *its = nullptr;
            if (letter == '{') {   // something by its name, or a brace when there are two
                Text bytes;
                {
                    Text from_here;
                    of(0xbd77c0, &bytes.block, part_of_text(*text, &from_here.block, i, -1));
                }
                const char *const name = letters_of(bytes.block);
                if (!strcmp(name, "{")) i++;
                else {
                    const uint32_t length = strlen(name);
                    if (!length) continue;
                    i += length + 1;
                    if (length == 2 && name[0] == 'C' && name[1] >= '0' && name[1] <= '9') continue;   // (a colour)
                    its = tell<const Letter *>(0xbd5110, self, name);
                }
            }
            if (!its) its = ask<const Letter *>(at<void *>(DEVICE), GETS_LETTER, letter, &font, 1u);
            if (!its) {
                if (next == i) next = i + 1;
                continue;
            }
            const Exact to = (((Exact)after + x) + (Exact)size * its->wide) + gap;
            x = (float)to;
            if (to > in<float>(self, UNTIL)) break;
            after = kept((Exact)size * its->after);
            if (ends == ANYWHERE) {
                end = next = i + 1;
                rests();
            }
        }
        if (i >= many) {
            rests();
            ends = ALL_OF_IT;
            end = next = many;
        } else if (ends == AT_A_SPACE && spaces < 1) ends = ANYWHERE;
        const uint32_t aligned = in(self, ALIGNED);
        if (aligned == TO_RIGHT) in<float>(self, AT) = kept((Exact)rest + in<float>(self, FROM));
        else if (aligned == TO_MIDDLE) in<float>(self, AT) = kept((Exact)rest * 0.5f + in<float>(self, FROM));
        else in(self, AT) = in(self, FROM);
        if (aligned <= TO_MIDDLE) rest = 0;
        const float by_letter = ends != ANYWHERE ? 0 : i > start ? kept((Exact)rest / (i - start)) : 0, by_space = ends == AT_A_SPACE ? kept((Exact)rest / spaces) : 0;
        {
            Text part;
            const Block *const its = part_of_text(*text, &part.block, start, -1);
            ask(self, PUTS, self + AT, its, end - start, colour, ends == ANYWHERE ? kept((Exact)by_letter + gap) : gap, by_space, how);
        }
        if (ends != ALL_OF_IT) in<float>(self, AT + 4) = down = kept(in<float>(self, AT + 4) - ((Exact)font.below + font.above) * line);
    }
    return down;
}

// ---- 0x7a2710 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall nearest_asked(uint8_t *self, void *one) {   // whether this one is nearer to what calls for somebody than the one there is
    g_repeats_zzzzzzv++;
    enum : uint32_t { PLACES = 0x10, GOAL = 0x20, CHOSEN = 0x30, WHICH = 0x34, BUSY = 0x38, FAR_OFF = 0x3c, IS_INSIDE = 0x40, IS_OUTSIDE = 0x44, ASKS = 0x48, GETS_MANY = 0x64, WAYS = 0x1309e20 };
    enum : uint32_t { CAN = 0x408, AREA = 0x4e0, TASKS = 0x540, X = 0x88, Z = 0x89 };
    void *const person = of<void *>(0x4c4110, one);
    if (!person) return;
    const auto can = [](void *who, uint32_t what) { return (in(who, CAN) & what) != 0; };
    static const uint32_t ABLE[] = {2, 1};
    for (const uint32_t what : ABLE)
        if (in(self, ASKS) & what && !can(person, what)) return;
    int32_t busy = 1;
    for (const Row *task = in<const Row *>(person, TASKS); task->next; task = task->next) busy++;
    bool is_inside = false;
    float far_off = 0;
    int32_t which = -1;
    Spot from, to;
    tell(0x7a06d0, person, &from);
    const auto square_at = [](const void *place) {
        void *const map = map_kept();
        return tell<uint8_t *>(0x71b370, map, place, 0u);
    };
    const void *const square = square_at(&from);
    if (!square) return;
    void *const area = in<void *>(person, AREA);
    const auto with_way = [&](uint8_t *goal, int32_t number, auto is_good) {
        Ends ends;
        ends.square = square, ends.to = goal, ends.is_cell = ends.none = 0, ends.all = 0xff, ends.any_of = 0xffff;
        const Way way;
        if (!at(WAYS)) {
            void *const room = memory(0x10);
            void *const made = room ? of<void *>(0x7e6ea0, room) : nullptr;
            at<void *>(WAYS) = made;
        }
        if (!tell<uint8_t>(0x7e8ca0, at<void *>(WAYS), &ends, &way, 1u, 1.0f, 0.5f) || !is_good(way.length())) return;
        far_off = (float)way.length(), which = number;
        is_inside = area && tell<uint8_t>(0x7ae680, area, (uint32_t)goal[X], (uint32_t)goal[Z]);
    };
    const auto places = [self] { return in<void *>(self, PLACES); };
    if (!places()) {
        uint8_t *const goal = square_at(self + GOAL);
        if (!goal) return;
        with_way(goal, in<int32_t>(self, WHICH), [](int32_t) { return true; });
    } else
        for (int32_t i = 0; i < ask<int32_t>(places(), GETS_MANY); i++) {
            if (!tell<uint8_t>(0x536400, places(), i, &to, 1u)) continue;
            uint8_t *const goal = square_at(&to);
            if (goal) with_way(goal, i, [&](int32_t length) { return length < (Exact)far_off || which == -1; });
        }
    if (which == -1) return;
    const Exact counts = (Exact)busy * far_off;
    void *const best = in<void *>(self, CHOSEN);
    const auto is_abler = [&](uint32_t what) { return in(self, ASKS) & what && !can(best, what) && can(person, what); };
    const bool is_better = !best || (!self[IS_INSIDE] && is_inside) || is_abler(2) || is_abler(1) || counts < in<float>(self, FAR_OFF);
    if (area && !is_inside) {
        int32_t &is_outside = in<int32_t>(self, IS_OUTSIDE);
        is_outside = is_outside != 0;
        return;
    }
    in(self, IS_OUTSIDE) = 0;
    if (!is_better) return;
    in<float>(self, FAR_OFF) = (float)counts;
    in<void *>(self, CHOSEN) = person;
    in<int32_t>(self, WHICH) = which;
    in<int32_t>(self, BUSY) = busy;
    self[IS_INSIDE] = is_inside;
}

// ---- 0x5ca360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall places_taken(uint8_t *self, uint8_t is_built, void *to) {   // by a piece of track: its own, or those that its kind has
    g_repeats_zzzzzzv++;
    enum : uint32_t { PIECE_OF = 0x40, DESIGN = 0x94, LINE_OF = 0x13c, WAY = 0x190, UP = 0x1c0, LINE_MANY = 0x114, LINE_ALL = 0x110, LINE_FIRST = 0x120, TRACK_KIND = 0xac };
    enum : uint32_t { GETS_AREA = 0x1c, GETS_PLACE = 0x24, GETS_KIND = 0x94, KIND = 0x10, FLAGS = 0x18, SHAPE = 0x64, LEFT_BY = 0xb0, TALL = 0xb4, DOWN_BY = 0xb8, VERSION = 0xe4, TAKES_MANY = 0xf4, TAKES = 0xf8, HAS_MORE = 0x400000, STANDS = 0x40, MADE_SIZE = 0x44 };
    enum : uint8_t { WHEN_BUILT = 0x10, WHEN_NOT = 0x20 };
    struct Stretch { uint32_t unknown, ends, unknown8[2], begins, unknown14[7]; };
    struct Taken { uint32_t x, z; int32_t up; uint32_t way; };
    struct Area { int32_t left, top, right, bottom, up, high; };
    static_assert(sizeof(Stretch) == 0x30);
    uint8_t *const piece = self + PIECE_OF;
    const auto kind = [piece] { return ask<uint8_t *>(piece, GETS_KIND); };
    const auto line = [self] { return of<uint8_t *>(0x5c0040, self); };
    if (!kind()) return;
    {
        uint8_t *const its = kind();
        if (in(its, KIND) != 3 && !(its[FLAGS] & STANDS)) return;
        if (in(its, SHAPE) == 7) return;
    }
    uint8_t *const design = other<ATTRACTION>(self, DESIGN);
    const float middle = kept(of<Exact>(0xbc78f0, kind()) * 0.5f + in<float>(self, UP));
    int32_t which = 0;
    for (; which < in<int32_t>(line(), LINE_MANY); which++) {
        const auto stretch = [which](uint8_t *of_line) -> const Stretch & { return in<const Stretch *>(of_line, LINE_ALL)[which]; };
        uint8_t *const one = line(), *const same = line();
        const uint32_t begins = stretch(one).begins, ends = stretch(same).ends;
        if (tell<uint8_t>(0x5dbbf0, line(), middle, ends, begins)) break;
    }
    if (which >= in<int32_t>(other<LINE>(self, LINE_OF), LINE_MANY)) return;
    const uint32_t first = in(line(), LINE_FIRST), number = tell(0x5d6e80, line(), which) + first;
    const auto takes_many = [&] {
        uint8_t *const its = kind();
        return in(its, FLAGS) & HAS_MORE && in<int32_t>(its, VERSION) >= 2 ? in<int32_t>(its, TAKES_MANY) : 0;
    };
    const auto made = [&](const Area &area, uint32_t sides, const Taken *of_what) { return made_new(MADE_SIZE, 0x80b940, &area, sides, 0u, 1u, number, of_what); };
    Area area;
    if (!takes_many()) {
        of(0x843900, &area);
        ask(piece, GETS_AREA, &area);
        area.up += in<int32_t>(in<void *>(of<void *>(0x59acc0, of<void *>(0x5d48d0, line())), 0x6f4), 0x3c);
        const float up = kept(below(in<float>(kind(), TALL)));
        const float along = kept(below(kept((Exact)in<float>(kind(), DOWN_BY) * 0.25f)));
        const float across = kept(below(kept((Exact)in<float>(kind(), LEFT_BY) * 0.25f)));
        area.left += whole(across), area.right += whole(across), area.top += whole(along), area.bottom += whole(along), area.up += whole(up);
        uint32_t ways[2][0x10];
        for (auto &way : ways) of(0xbc51e0, way);
        void *const track = in<void *>(design, TRACK_KIND);
        for (uint32_t i = 0; i < 2; i++) {
            const uint32_t is = of(0x59a2d0, track);
            tell(0xbc9430, kind(), is, 1u - i, (uint32_t)self[WAY], ways[i], 0u);
        }
        uint32_t taken = 0;
        if (!of<uint8_t>(0xbc9280, kind())) {
            static const uint8_t SIDE_OF[] = {1, 0, 8, 0, 4, 0, 2};
            for (const auto &way : ways) {
                const uint32_t side = of(0xbc53b0, way);
                if (side < sizeof SIDE_OF) taken |= SIDE_OF[side];
            }
        }
        tell(0x80b670, to, made(area, ~taken & 0xf, nullptr));
        return;
    }
    for (int32_t i = 0; i < takes_many(); i++) {
        const Taken &taken = in<const Taken *>(kind(), TAKES)[i];
        if (!((uint8_t)taken.way & (is_built ? WHEN_BUILT : WHEN_NOT))) continue;
        of(0x843900, &area);
        tell(0x846ff0, piece, &area, taken.x, taken.z);
        area.up += taken.up;
        const uint32_t way = taken.way & 0xf, turned = of(0x59a2d0, ask<void *>(piece, GETS_PLACE));
        void *const its = made(area, of(0x8438e0, (void *)(uintptr_t)way, turned), &taken);
        const auto is_of = [its](uint8_t *what) { tell(0x80ba20, its, what ? what + PIECE_OF : nullptr); };
        is_of(self);
        is_of(of<uint8_t *>(0x5c00c0, self));
        if (uint8_t *const beside = of<uint8_t *>(0x5c6e30, self)) {
            is_of(beside);
            is_of(of<uint8_t *>(0x5c00c0, beside));
        }
        tell(0x80b670, to, its);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x76d240[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x96, 0x11, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZV::GuestComes", 0x76d240, first_0x76d240, (&guest_comes), &g_repeats_zzzzzzv);
static const uint8_t first_0x5f0b70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x6e, 0x68, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZV::SomewhereToLook", 0x5f0b70, first_0x5f0b70, (&somewhere_to_look), &g_repeats_zzzzzzv);
static const uint8_t first_0x57afb0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe8, 0xfd, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZV::CameraSeatPointedAt", 0x57afb0, first_0x57afb0, (&camera_seat_pointed_at), &g_repeats_zzzzzzv);
static const uint8_t first_0xbd78a0[] = {0x6a, 0xff, 0x68, 0x10, 0xda, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZV::TextPutIn", 0xbd78a0, first_0xbd78a0, (&text_put_in), &g_repeats_zzzzzzv);
static const uint8_t first_0x7a2710[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x29, 0x5b, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZV::NearestAsked", 0x7a2710, first_0x7a2710, (&nearest_asked), &g_repeats_zzzzzzv);
static const uint8_t first_0x5ca360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xdc, 0x51, 0xe2, 0x00, 0x64};
REWRITE("RepeatsZZZZZZV::PlacesTaken", 0x5ca360, first_0x5ca360, (&places_taken), &g_repeats_zzzzzzv);
