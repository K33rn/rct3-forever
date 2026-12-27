// Many kinds a last time: lights that wander, lists of pictures, trees of windows, animals let in and taken away, fireworks, water let in, guides on their way, how far along a line, trainers and what they ride, squares
// that let one through, who goes to whom, cameras, shows, days, looks and moods (tested by tools/equiv/tests/repeats_zzzzzze.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "language_text.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzze;

template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
struct Place { float x, y, z; };
struct Bits { uint32_t x, y, z; };   // (a place as it is, not reckoned with)
struct Rect { float left, top, right, bottom; };
struct Matrix { uint32_t all[16]; };
enum : uint32_t { NO_NUMBER = 0x7f7fffff, ONE = 0x3f800000, WRITER = 0x12f84c8, LAND = 0x1311650, PEOPLE = 0x1306cd0, MAP = 0x130625c, TIMES_TABLE = 0x1106c54, LOOKER = 0x12f4634 };
enum : uint32_t { STATE = 0x190, MOTION = 0xb8, MOTION_TIME = 0xbc, GOES_TO = 0x1c0, OBJECT = 0xc, STANDS_STILL = 0x13c, PLACE = 0x80 };
struct Turn {
    uint32_t rows[3][4];
    int32_t times;
    void counted() {   // made square again after a hundred turns
        enum : int32_t { OFTEN = 100 };
        if (++times > OFTEN) {
            tell(0xbedac0, this, rows[2], rows[1]);
            times = 0;
        }
    }
};
constexpr Turn UNTURNED = {{{ONE, 0, 0, NO_NUMBER}, {0, ONE, 0, NO_NUMBER}, {0, 0, ONE, NO_NUMBER}}, 0};
Matrix placed_at(const Turn &turn, const void *place) {
    Matrix its;
    for (uint32_t r = 0; r < 3; r++) {
        memcpy(&its.all[r * 4], turn.rows[r], 3 * sizeof(uint32_t));
        its.all[r * 4 + 3] = 0;
    }
    memcpy(&its.all[12], place, sizeof(Bits));
    its.all[15] = ONE;
    return its;
}

void *writer_there() {   // (it keeps itself)
    if (!at(WRITER))
        if (void *const room = memory(0x38)) of(0x699ea0, room);
    return at<void *>(WRITER);
}
uint8_t *land_there() {   // ninety squares each way, when it was not made before
    enum : uint32_t { SQUARES = 90 };
    if (!at(LAND)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        made_known(at<void *>(LAND));
        tell(0x8d41b0, at<void *>(LAND), (uint32_t)SQUARES, (uint32_t)SQUARES);
    }
    uint8_t *const land = at<uint8_t *>(LAND);
    made_known(land);
    return land;
}
enum Grid : uint32_t { ITS_GRID = 0x54, ACROSS = 4, ALONG = 5, LEFT = 0xc, FRONT = 0x10, WIDE = 0x14, DEEP = 0x18 };
uint8_t *grid_there() { return in<uint8_t *>(land_there(), ITS_GRID); }
uint8_t *grid_known() {
    void *const land = called<void *>(0x40a090);
    made_known(land);
    return in<uint8_t *>(land, ITS_GRID);
}
uint8_t *times() {
    uint8_t *const its = at<uint8_t *>(TIMES_TABLE);
    return its ? its : called<uint8_t *>(0x444090);
}
void *people() {
    if (!at(PEOPLE))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    return at<void *>(PEOPLE);
}
void *looker() {
    if (!at(LOOKER)) {
        void *const room = memory(0x24);
        void *const made = room ? of<void *>(0x48a400, room) : nullptr;
        at<void *>(LOOKER) = made;
    }
    return at<void *>(LOOKER);
}
Exact luck() { return called<Exact>(0x475180); }
int32_t any() { return called<int32_t>(0x4751e0); }
void refers_to(void *reference, void *object) {
    forget((uint8_t *)reference);
    refer((uint8_t *)reference, of<uint8_t *>(0x805700, object));
}
uint32_t square_of_park(void *park, int32_t x, int32_t z) {   // what is on it, none outside
    enum : uint32_t { PARK_WIDE = 0x64, PARK_DEEP = 0x68, SQUARES = 0x6c, SIZE = 0x18 };
    if (x < 0 || z < 0 || x >= in<int32_t>(park, PARK_WIDE) || z >= in<int32_t>(park, PARK_DEEP)) return ~0u;
    return in(in<uint8_t *>(park, SQUARES), (in<int32_t>(park, PARK_WIDE) * z + x) * SIZE);
}

// ---- 0x54e720 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall lights_wander(uint8_t *self, float time) {   // each to another point every two seconds, turned from where all of them are
    g_repeats_zzzzzze++;
    enum : uint32_t { HOLDER = 0x48, HOLDER_KIND = 0x12f4b54, SHAPE = 0x84, POINTS_MANY = 0x108, CENTRE = 0x120, LAMPS = 0x58, LAMPS_MANY = 0x5c, LEFT_OF_IT = 0x60, WHICH = 0x68, LAMP_SIZE = 0x14, LAMP_KIND = 0x13417cc, WAYS = 0x40, MIDDLE = 0x74 };
    enum Way : uint32_t { HAS_MIDDLE = 2, MIDDLE_LIT = 4 };
    constexpr float EVERY = 2;
    uint8_t *const holder = part_of(&in(self, HOLDER), HOLDER_KIND);
    if (!holder) return;
    const auto model = [holder] { return of<uint8_t *>(0x4aa5b0, holder); };
    const int32_t many = in<int32_t>(in<void *>(model(), SHAPE), POINTS_MANY);
    const Bits centre = in<Bits>(model(), CENTRE);
    const auto sounds = [&centre](uint32_t which) {
        const Bits still = {0, 0, 0};
        tell(0x54c8b0, called<void *>(0x4779c0), which, &centre, &still);
    };
    for (int32_t i = 0; i < in<int32_t>(self, LAMPS_MANY); i++) {
        Turn turn = UNTURNED;
        const auto left = [=]() -> float & { return in<float *>(self, LEFT_OF_IT)[i]; };
        const auto which = [=]() -> int32_t & { return in<int32_t *>(self, WHICH)[i]; };
        left() = kept((Exact)left() - time);
        if (left() < 0) {
            left() = kept((Exact)left() + EVERY);
            const int32_t one = whole(below(kept((Exact)(many - 1) * luck())));
            which() = one;
            which() = one < 0 ? 0 : one;
            sounds(0);
        }
        Bits place = centre;
        const Place up = {0, 1, 0};
        if (many) {
            uint8_t room[0x10];
            void *const shape = in<void *>(model(), SHAPE);
            place = *tell<const Bits *>(0x862df0, shape, room, which());
            const Place &to = (const Place &)place, &from = (const Place &)centre;
            const Place way = {kept((Exact)to.x - from.x), kept((Exact)to.y - from.y), kept((Exact)to.z - from.z)};
            tell(0xbed6e0, &turn, &way, &up);
        } else tell(0xbed120, &turn, &up);
        turn.times = 0;
        void *const lamp = part_of(&in(in<uint8_t *>(self, LAMPS), i * LAMP_SIZE + 4), LAMP_KIND);
        tell(0x9d4fc0, lamp, &place);
        tell(0x9d5040, lamp, &turn);
    }
    if (!(in(self, WAYS) & HAS_MIDDLE) || in(self, WAYS) & MIDDLE_LIT) return;
    if (void *const lamp = part_of(&in(self, MIDDLE), LAMP_KIND)) {
        tell(0x9d4fc0, lamp, &centre);
        tell(0x9d4e50, lamp, 0u, 0u);
    }
    sounds(1);
    in(self, WAYS) |= MIDDLE_LIT;
}

// ---- 0xae2830 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pictures_shown(uint8_t *self) {   // those with a name side by side over squares of two greys, and which one stands where
    g_repeats_zzzzzze++;
    enum : uint32_t { X0 = 0x7c, Y0 = 0x80, X1 = 0x84, Y1 = 0x88, STANDS = 0xe8, STANDS_MANY = 0xec, ALL = 0x13ce548, SIZE = 0x1c, PICTURE_KIND = 0x13ce570, PICTURE = 0x58, BLACK = 0xff000000, GREY = 0xffb2b2b2 };
    constexpr float SQUARE = 32;
    of(0x6ace50, self);
    const auto wide = [self] { return (Exact)in<float>(self, X1) - in<float>(self, X0); };
    const auto high = [self] { return (Exact)in<float>(self, Y1) - in<float>(self, Y0); };
    const auto square = [](float x, float y) { return Rect{x, y, kept((Exact)x + SQUARE), kept((Exact)y + SQUARE)}; };
    float x = 0, y = 0;
    bool is_dark = false;
    while (high() > y) {
        const uint32_t colour = is_dark ? BLACK : GREY;
        const Rect where = square(x, y);
        tell(0x694e90, writer_there(), &where, &colour);
        x = where.right;
        if (wide() < (Exact)where.right + SQUARE) {
            x = 0, y = where.bottom;
            is_dark = !is_dark;
        }
        is_dark = !is_dark;
    }
    struct List { uint8_t *items; int32_t many; };
    const List &all = *at<const List *>(ALL);
    const int32_t many = all.many;
    if (in(self, STANDS)) {
        freed(in<void *>(self, STANDS));
        in(self, STANDS) = 0;
    }
    if (many) in<void *>(self, STANDS) = room_for_many(many * sizeof(int32_t));
    in(self, STANDS_MANY) = many;
    x = y = 0;
    int32_t shown = 0;
    for (int32_t i = 0; i < all.many; i++) {
        in<int32_t *>(self, STANDS)[i] = -1;
        uint8_t *const one = other<PICTURE_KIND>(all.items, i * SIZE);
        if (!one) continue;
        {
            Text name;
            tell(0xae16a0, (void *)&all, &name.block, one);
            if (same_text(name.block, "")) continue;
        }
        if (const uint32_t picture = of(0x45b400, one + PICTURE)) {
            const Rect where = square(x, y);
            tell(0x6950b0, writer_there(), &where, picture, 0u, 0u, 0u);
        }
        in<int32_t *>(self, STANDS)[shown++] = i;
        const Exact next = (Exact)x + SQUARE;
        x = kept(next);
        if (wide() < next + SQUARE) x = 0, y = kept((Exact)y + SQUARE);
    }
}

// ---- 0x9adc90 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall tree_opened(uint8_t *self, float x, float y) {   // the special ones, no further out than the page they are on
    g_repeats_zzzzzze++;
    enum : uint32_t { PAGE = 0x12f83f0, X0 = 0x7c, Y0 = 0x80, X1 = 0x84, Y1 = 0x88, BEHIND = 0xec, OWNER = 0xe4, SOURCE = 0xf4, ROOTS = 0xf0, ROOTS_MANY = 0xf4, BRANCHES = 0x120, BRANCHES_MANY = 0x124, IS_LARGE = 0x128, HOW_HELD = 4, NAMES = 0x1341410 };
    enum : uint32_t { ROOT_LARGE = 0xe0, ROOT_BOX = 0xd4, ROOT_SHOWN = 0xe4, ENTRIES = 0x54, ENTRIES_MANY = 0x58, ENTRY_SIZE = 0x1c, ENTRY_KIND = 0x13ce600 };
    const auto wide = [](void *its) { return (Exact)in<float>(its, X1) - in<float>(its, X0); };
    const auto high = [](void *its) { return (Exact)in<float>(its, Y1) - in<float>(its, Y0); };
    {
        void *const page = at<void *>(PAGE);
        const Rect all = {0, 0, kept(wide(page)), kept(high(page))};
        tell(0x6b1640, in<void *>(self, BEHIND), (uint32_t)HOW_HELD, page, &all);
    }
    void *const page = at<void *>(PAGE);
    float top = y, left = kept(x - wide(self) * 0.5f);
    if (high(page) < high(self) + y) top = kept(high(page) - high(self));
    if (wide(page) < wide(self) + left) left = kept(wide(page) - wide(self));
    if (top < 0) top = 0;
    if (left < 0) left = 0;
    for (int32_t i = 0; i < in<int32_t>(self, BRANCHES_MANY); i++) deleted(in<void **>(self, BRANCHES)[i]);
    if (in(self, BRANCHES)) {
        freed(in<void *>(self, BRANCHES));
        in(self, BRANCHES) = 0;
    }
    in(self, BRANCHES_MANY) = 0;
    uint8_t *const source = in<uint8_t *>(in<void *>(self, OWNER), SOURCE);
    if (uint8_t *const tree = source ? of<uint8_t *>(0x98a670, source) : nullptr) {
        if (in<int32_t>(self, ROOTS_MANY) == 4) deleted(in<void **>(self, ROOTS)[3]);
        else tell(0x9a9e20, self + ROOTS, 4u);
        void *root = nullptr;
        if (void *const room = memory(0xe8)) {
            const Text kind(wide_text("SpecialTreeRoot"));
            TextBlock *const called_so = (*of<TextBlock **>(0x98da70, source));
            called_so->holders++;
            Text name;
            const uint32_t named = tell(0x6a39d0, &name.block, &kind.block, self, at(NAMES));
            root = tell<void *>(0x9aa8a0, room, 0u, named, self, called_so);
        }
        const auto last = [self]() -> uint8_t *& { return in<uint8_t **>(self, ROOTS)[in<int32_t>(self, ROOTS_MANY) - 1]; };
        last() = (uint8_t *)root;
        uint8_t *const its = last();
        its[ROOT_LARGE] = self[IS_LARGE];
        ask(its, ROOT_SHOWN);
        of(0x9aa0a0, in<void *>(its, ROOT_BOX));
        for (int32_t i = 0; i < in<int32_t>(tree, ENTRIES_MANY); i++) {
            tell(0x9a9f10, self + BRANCHES, i + 1);
            void *branch = nullptr;
            if (void *const room = memory(0x110)) {
                Text number;
                ((void(__fastcall *)(TextBlock **, int32_t))0xcd23d0)(&number.block, i);
                TextBlock *called_so;
                ((void(__fastcall *)(TextBlock **, const char *, TextBlock **))0x403ce0)(&called_so, "_SE_", &number.block);
                branch = tell<void *>(0x9abd00, room, 0u, 0u, self, called_so, (uint32_t)HOW_HELD);
            }
            in<void **>(self, BRANCHES)[i] = branch;
            void *const entry = other<ENTRY_KIND>(in<uint8_t *>(tree, ENTRIES), i * ENTRY_SIZE);
            tell(0x9ac770, in<void **>(self, BRANCHES)[i], entry);
        }
    }
    const Rect where = {left, top, kept(wide(self) + left), kept(high(self) + top)};
    tell(0x6b1640, self, (uint32_t)HOW_HELD, at<void *>(PAGE), &where);
}

// ---- 0xb70450 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __stdcall animals_let_in(int32_t many) {   // any kinds, on squares that are free, looking anywhere
    g_repeats_zzzzzze++;
    enum : uint32_t { ANIMAL_POSE = 0x50 };
    constexpr int32_t TRIES = 10, FAR_ROUND = 100;
    constexpr float HALF_ROUND = 50.5f;
    struct Kinds {
        uint32_t unknown0;
        uint32_t **its;
        int32_t many, unknownC;
        Kinds() { of(0x6c3be0, this); }
        ~Kinds() { if (its) freed(its); }
    } kinds;
    if (kinds.many <= 0) return false;
    uint8_t *const grid = grid_there();
    for (; many > 0; many--) {
        const uint32_t kind = *kinds.its[any() % kinds.many];
        const int32_t which = any() % 4;
        uint8_t *const animal = ((uint8_t *(__fastcall *)(uint32_t, int32_t, uint32_t, uint32_t, uint32_t))0xb415f0)(kind, which, 1, 1, 1);
        made_known(animal);
        of(0xb46080, animal);
        void *const mind = made_new(0xa8, 0xb7d160, 0u, 0u, 0u);
        if (!tell<uint8_t>(0xb47380, animal, mind)) deleted(mind);
        float x, z;
        for (int32_t i = 0; i < TRIES; i++) {
            const auto one_of_them = [grid](uint32_t side) {   // (not at the edge)
                const int32_t squares = grid[side];
                return any() % (squares - 2) + 1;
            };
            const int32_t across = one_of_them(ACROSS), along = one_of_them(ALONG);
            x = kept((Exact)across * in<float>(grid, WIDE) + in<float>(grid, LEFT));
            z = kept((Exact)along * in<float>(grid, DEEP) + in<float>(grid, FRONT));
            if ((int32_t)square_of_park(called<void *>(0x491140), across, along) < 0 && tell<uint8_t>(0xb3ade0, animal, across, along)) break;
        }
        Turn turn = UNTURNED;
        const Place up = {0, 1, 0};
        const auto off = [] { return kept((Exact)(any() % FAR_ROUND) - HALF_ROUND); };
        const float ahead = off(), aside = off();   // (never none: there is a half in both)
        const float scale = kept(1.0f / root((Exact)ahead * ahead + (Exact)aside * aside));
        const Place way = {kept((Exact)scale * aside), kept((Exact)scale * 0.0f), kept((Exact)scale * ahead)};
        tell(0xbedac0, &turn, &way, &up);
        const Place place = {x, 0, z};
        const Matrix pose = placed_at(turn, &place);
        in<Matrix>(of<void *>(0xb44910, animal), ANIMAL_POSE) = pose;
    }
    return true;
}

// ---- 0xb4c660 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall crate_made(uint8_t *self) {   // the one an animal comes in, or none without the animal
    g_repeats_zzzzzze++;
    enum : uint32_t { NAME = 0x8c, KIND = 0x94, CRATE = 0xa8, INSIDE = 0xb4, CRATE_STATE = 0xc4, IS_NEW = 0xc9, SOUND = 0xd0, AT = 0xf0, TIME = 0x144, HERE = 0x40, POSE_OF = 0x40, SOUNDS = 0x78, SOUND_WAY = 0x13d29c0, IS_LOUD = 0x10ed780 };
    enum CrateState : uint32_t { OPENS = 2, SHAKES = 3, LANDS = 4 };
    enum Moves : uint32_t { STILL = 0, SWINGS = 5 };
    if (!tell<uint8_t>(0xbd1420, self + NAME, 0u)) return deleted(self);
    void *const animal = part_of(&in(self, INSIDE), ANIMAL);
    uint8_t *const body = animal ? of<uint8_t *>(0xb44910, animal) : nullptr;
    if (!body) return deleted(self);
    called(0xb49100);
    const auto crate = [self] { return in<uint8_t *>(self, CRATE); };
    void *const made = made_new(0x190, 0x86d3a0, in(self, KIND), 11u, 0u, 0u, 1u, 0u, 0u);
    in<void *>(self, CRATE) = made;
    tell(0x860530, made, self + HERE);
    {
        enum : uint32_t { MOTIONS = 0xf4, FIRST = 8, IS_ROUND = 0xd };
        void *const *const first = *in<void *const *const *>(crate(), MOTIONS);
        in<uint8_t *>(*first ? (void *)first : nullptr, FIRST)[IS_ROUND] = 0;
    }
    enum : uint32_t { MINUS_ONE = 0xbf800000 };
    const Bits its = in<Bits>(self, AT);
    const Matrix turned = {{MINUS_ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, MINUS_ONE, 0, its.x, its.y, its.z, ONE}};
    tell(0x869400, crate(), &turned);
    of(0xb4bfc0, self);
    if (self[IS_NEW]) {
        self[IS_NEW] = 0;
        in(self, TIME) = 0;
        in(self, CRATE_STATE) = LANDS;
        const auto who = [self] { return of<void *>(0xb47e50, self); };
        Matrix pose = *of<const Matrix *>(0xb448b0, who());
        in<Bits>(self, AT) = *(const Bits *)&pose.all[12];
        const Exact tall = of<Exact>(0xb35e30, who());
        const float *const ahead = (const float *)&pose.all[8];
        const float y = kept((Exact)ahead[1] * tall), z = kept((Exact)ahead[2] * tall);
        Place &place = in<Place>(self, AT);
        place.x = kept((Exact)ahead[0] * tall + place.x);
        place.y = kept((Exact)y + place.y);
        place.z = kept((Exact)z + place.z);
        memcpy(&pose.all[12], &place, sizeof(Place));
        tell(0x869400, crate(), &pose);
        tell(0x86d130, crate(), (uint32_t)SWINGS);
        uint32_t grey;
        tell(0x402c40, &grey, 0.5f, 0.5f, 0.5f, 0u);
        tell(0x860320, crate(), grey);
        tell(0xb45fa0, animal, 1u);
    } else {
        tell(0xb45fa0, animal, 0u);
        tell(0xb81c80, body + POSE_OF, 0u);
        tell(0xb45270, animal, 0u);
    }
    const auto is_in = [self](CrateState state) { return in(self, CRATE_STATE) == state; };
    if (is_in(OPENS) || is_in(SHAKES)) {
        tell(0xb45270, animal, 1u);
        tell(0xb81c80, body + POSE_OF, 1u);
        of(0xb46080, animal);
    }
    tell(0x86d130, crate(), (uint32_t)(is_in(LANDS) || is_in(SHAKES) ? SWINGS : STILL));
    const uint32_t loud = at<int32_t>(IS_LOUD) > 0 ? 3 : 1;
    const auto sounds = [] { return in<void *>(called<void *>(0x425920), SOUNDS); };
    in(self, SOUND) = tell(0x9f9da0, sounds(), 0u, 4u, loud, 1u, 0u);
    tell(0x9fb360, sounds(), in(self, SOUND), &at(SOUND_WAY), &at(SOUND_WAY));
}

// ---- 0x9ff490 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall lamps_strewn(uint8_t *self) {   // ten, anywhere over the park, yellow or red or blue
    g_repeats_zzzzzze++;
    enum : uint32_t { ALL = 0x54, SIZE = 0x30, ITS_LIGHT = 8, SPEED = 0x20, NUMBERS = 0x98, NUMBERS_MANY = 0x9c, NEARS = 0x10f1f34, FADES = 0x10f1f38, FADES_FAR = 0x10f1f3c };
    struct Light {
        uint32_t kind, unknown4;
        float colour[4], glint[4];
        uint32_t shade[4], unknown38[2];
        Place place;
        uint32_t unknown4C[5];
        float reach;
        uint32_t unknown64, near_by;
        float by_way, by_way_twice;
    };
    static_assert(sizeof(Light) == 0x74 && offsetof(Light, place) == 0x40 && offsetof(Light, reach) == 0x60);
    static constexpr float YELLOW[] = {1, 0.9f, 0.5f, 0}, RED[] = {1, 0.2f, 0.2f, 0}, BLUE[] = {0.2f, 0.2f, 1, 0};
    for (uint32_t n = 0; n < 10; n++) {
        const int32_t i = in<int32_t>(self, NUMBERS_MANY);
        tell(0x417c20, self + NUMBERS, i + 1);
        uint8_t *const grid = grid_known();
        const float wide = in<float>(grid, WIDE), deep = in<float>(grid, DEEP);
        const uint32_t across = grid[ACROSS], along = grid[ALONG];
        const uint32_t number = tell(0x9fea10, self, 0u, 4u);
        in<uint32_t *>(self, NUMBERS)[i] = number;
        const auto lamp = [=] { return in<uint8_t *>(self, ALL) + number * SIZE; };
        Light &light = *in<Light *>(lamp(), ITS_LIGHT);
        light.kind = 1;
        const float left = in<float>(grid, LEFT), front = in<float>(grid, FRONT);
        const float z = kept(luck() * ((Exact)(int32_t)along * deep) + front);
        const float y = kept(luck() * 40.0f - 20.0f);
        const Exact over = luck();
        light.place.y = y, light.place.z = z;
        light.place.x = kept(over * ((Exact)(int32_t)across * wide) + left);
        const Exact reach = luck() * 30.0f + 10.0f;
        for (uint32_t &part : light.shade) part = 0;
        light.reach = kept(reach);
        const Exact kind = luck();
        memcpy(light.colour, kind < 0.33f ? YELLOW : kind < 0.66f ? RED : BLUE, sizeof light.colour);
        memcpy(light.glint, light.colour, sizeof light.glint);
        light.near_by = at(NEARS);
        light.by_way = kept((Exact)at<const float>(FADES) / light.reach);
        light.by_way_twice = kept(at<const float>(FADES_FAR) / ((Exact)light.reach * light.reach));
        tell(0x9fc980, self, number);
        const auto speed = [] { return (luck() - 0.5f) * 10.0f; };
        const float ahead = kept(speed());
        const Exact aside = speed();
        Place &its = in<Place>(lamp(), SPEED);
        its = {kept(aside), 0, ahead};
    }
}

// ---- 0xa97930 ------------------------------------------------------------------------------------------------------------------------------------------------------
Exact sine(Exact v) { __asm__("fsin" : "+t"(v)); return v; }
Exact left_over(Exact v, float by) {   // of whole times
    uint32_t a, c, d;
    __asm__ volatile("flds %4\n\tmovl $0xddd39a, %%eax\n\tcalll *%%eax" : "+t"(v), "=a"(a), "=c"(c), "=d"(d) : "m"(by) : "memory", "cc", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return v;
}
void __thiscall water_goes_on(uint8_t *self, const uint8_t *time) {   // who was wet long enough is forgotten, and a stream sends out its waves now and then
    g_repeats_zzzzzze++;
    enum : uint32_t { WET = 0x28, WET_MANY = 0x2c, SIZE = 0x1c, WHO = 4, WET_TIME = 0x14, WATER_STATE = 0x34, IS_STREAM = 7, TILE = 8, SIDE = 0x24, ELAPSED = 0xc, NOW = 0x48, WHOLE = 0x58, DRAWN = 0x84 };
    enum : uint32_t { TILE_X = 0x128, TILE_Z = 0x12c, TILE_WATER = 0x134, TILE_WAY = 0x13c, WAYS = 0x13cdfe4, WATERS = 0x154 };
    struct Waves { uint8_t unknown0[0x58]; float high, fast, lasts, every; };
    for (int32_t i = 0; i < in<int32_t>(self, WET_MANY); i++) {
        const auto one = [=] { return in<uint8_t *>(self, WET) + i * SIZE; };
        if (!in(in<void *>(one(), WHO), OBJECT)) continue;
        float &left = in<float>(one(), WET_TIME);
        left = kept((Exact)left - in<const float>((void *)time, ELAPSED));
        if (!(in<float>(one(), WET_TIME) < 0)) continue;
        uint8_t *const who = one();
        forget(who);
        refer(who, called<uint8_t *>(0x805750));
    }
    if (in(self, WATER_STATE) != IS_STREAM) return;
    uint8_t *const tile = other<POOL_TILE>(self, TILE);
    if (!tile) return;
    const Waves *const its = tell<const Waves *>(0xaa0250, at<void *>(WAYS), in(tile, TILE_WAY));
    if (!its) return;
    const Waves waves = *its;
    const auto drawn = [self] { return in<void *>(of<void *>(0x833850, self - WHOLE), DRAWN); };
    if (!(left_over(in<float>(times(), NOW), waves.every) < waves.lasts)) {
        if (tell<uint8_t>(0x8656a0, drawn(), 0u)) tell(0x865580, drawn(), 0u, 0u);
        return;
    }
    const uint32_t water = in(tile, TILE_WATER);
    const float high = kept(sine((Exact)waves.fast * in<float>(times(), NOW)) * in<const float>((void *)time, ELAPSED) * waves.high);
    uint8_t *const grid = grid_known();
    constexpr float INSIDE = 0.001f, OUT_OF_IT = 1.2f;
    const Exact x = (Exact)in<int32_t>(tile, TILE_X) * in<float>(grid, WIDE) + in<float>(grid, LEFT), z = (Exact)in<int32_t>(tile, TILE_Z) * in<float>(grid, DEEP) + in<float>(grid, FRONT);
    const float to_x = kept(x + in<float>(grid, WIDE)), to_z = kept(z + in<float>(grid, DEEP));
    const Rect inside = {kept(x + INSIDE), kept(z + INSIDE), kept((Exact)to_x - INSIDE), kept((Exact)to_z - INSIDE)};
    const auto along_x = [&](Exact at_z) { tell(0x9024f0, in<void *>(called<void *>(0x436770), WATERS), water, inside.left, inside.right, kept(at_z), high); };
    const auto along_z = [&](Exact at_x) { tell(0x902530, in<void *>(called<void *>(0x436770), WATERS), water, inside.top, inside.bottom, kept(at_x), high); };
    enum Side : uint32_t { AT_LEFT = 1, AT_BACK = 2, AT_RIGHT = 4, AT_FRONT = 8 };
    switch (in(self, SIDE)) {
        case AT_LEFT: along_z((Exact)inside.left + OUT_OF_IT); break;
        case AT_RIGHT: along_z((Exact)inside.right - OUT_OF_IT); break;
        case AT_FRONT: along_x((Exact)inside.top + OUT_OF_IT); break;
        case AT_BACK: along_x((Exact)inside.bottom - OUT_OF_IT); break;
    }
    if (!tell<uint8_t>(0x8656a0, drawn(), 0u)) tell(0x869890, drawn(), 0u, 1u);
}

// ---- 0xb169d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall crossing_goes_on(uint8_t *self, uint32_t) {   // an animal to a door, through it and away from it
    g_repeats_zzzzzze++;
    enum : uint32_t { STEP = 0x78, WHERE = 0x7c, GUIDES = 0x1306c68, ANIMAL_HAS = 0xa8, HAS_CROSSED = 4, SAYS = 0xe0, THROUGH_DOOR = 0xe9 };
    enum Step : uint32_t { TO_DOOR = 1, AT_DOOR = 2, THROUGH = 3, IS_THROUGH = 4, OVER = 5 };
    constexpr float NEAR_IT = 4;
    struct Goal {   // where to, and which way round
        uint32_t words[8];
        Matrix pose;
        uint8_t unknown60, is_turned, unknown62[2];
        Goal() { of(0x73d7f0, this); }
        Goal(const Goal &) = delete;
        ~Goal() { of(0x40f730, this); }
    };
    static_assert(sizeof(Goal) == 0x64);
    const uint32_t *const where = &in(self, WHERE);
    void *const park = called<void *>(0x491140);
    const auto ends = [self] { tell(0xb7aad0, self, 0u); };
    if (!tell<uint8_t>(0xb9ac20, park, where[0], where[1], where[2])) return ends();
    const auto animal = [self] { return of<void *>(0xb7a5a0, self); };
    const auto door = [self](Matrix &pose, bool is_far) { tell(0xb16010, self, &pose, (uint32_t)is_far); };
    const auto does = [&](void *what) { tell(0xb47380, animal(), what); };
    const auto walks = [&](const Goal &goal) {
        void *const walk = made_new(0x130, 0xb1f040, 0u, 0u, 0u);
        tell(0xb169a0, walk, &goal, 0u, 1u);
        does(walk);
    };
    switch (in(self, STEP)) {
        case 0:
        case OVER: return ends();
        case TO_DOOR: {
            Matrix pose;
            door(pose, false);
            const Bits place = *(const Bits *)&pose.all[12];
            does(tell<void *>(0xb7e8a0, (void *)&place, 1.0f));
            in(self, STEP) = AT_DOOR;
            break;
        }
        case AT_DOOR: {
            Goal goal;
            door(goal.pose, false);
            const Place &to = *(const Place *)&goal.pose.all[12], &now = *(const Place *)(of<uint8_t *>(0xb448b0, animal()) + 0x30);
            const float dz = kept((Exact)to.z - now.z);
            const Exact dx = (Exact)to.x - now.x;
            if (dx * dx + (Exact)dz * dz < NEAR_IT) {
                goal.is_turned = 1;
                walks(goal);
                in(self, STEP) = THROUGH;
            } else in(self, STEP) = OVER;
            break;
        }
        case THROUGH: {
            Goal goal;
            door(goal.pose, true);
            goal.is_turned = 1;
            walks(goal);
            in(self, STEP) = IS_THROUGH;
            break;
        }
        case IS_THROUGH: {
            in(animal(), ANIMAL_HAS) |= HAS_CROSSED;
            if (!at(GUIDES))
                if (void *const room = memory(0x58)) tell(0x7a70a0, room, 0u, 0u, 0u);
            if (void *const guide = of<void *>(0x7a66b0, at<void *>(GUIDES))) {
                enum : uint32_t { REFERENCE = 0x14 };
                call_in_place(in(*(void **)guide, SAYS), guide, 4 + 2 * REFERENCE, [](uint8_t *area, void *crossing) {
                    of(0x42e030, area + 4 + REFERENCE);
                    tell(0x40f6e0, area + 4, of<void *>(0xb7a5a0, crossing));
                    *(uint32_t *)area = THROUGH_DOOR;
                }, self);
            }
            in(self, STEP) = OVER;
            break;
        }
    }
}

// ---- 0x5e11e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Points {   // of a piece's line, and whether there are any
    uint8_t is_there, unknown1[3];
    void *its;
    uint32_t unknown8[2];
    Points() { of(0x581220, this); }
    Points(const Points &) = delete;
    ~Points() { if (its) freed(its); }
};
bool __thiscall points_along(uint8_t *self, float along, uint32_t near_it, uint8_t *to) {   // those of the piece there and of the next one on that side, joined
    g_repeats_zzzzzze++;
    enum : uint32_t { IS_OTHER_WAY = 0x234 };
    uint8_t *const piece = tell<uint8_t *>(0x5d9e80, self, along, near_it, 0u, 0u, 0u);
    if (!piece) return false;
    Points here;
    tell(0x5bf3c0, piece, &here);
    if (!here.is_there) return false;
    const auto length_of = [](void *its) { return kept(tell<Exact>(0x5bd760, its, 1u)); };
    const float length = length_of(piece);
    const bool is_past = along >= length;
    uint8_t *const next = is_past ? piece_before(piece) : piece_after(piece);
    const auto only_here = [&] {
        to[0] = here.is_there;
        tell(0x423fb0, to + 4, &here.its);
        return true;
    };
    if (!next) return only_here();
    Points there;
    tell(0x5bf3c0, next, &there);
    if (!there.is_there) return only_here();
    const float next_length = length_of(next);
    const bool is_turned = piece[IS_OTHER_WAY] != 0, next_turned = next[IS_OTHER_WAY] != 0;
    if (is_past) tell(0x5e10c0, self, &here, length, &there, next_length, along, (uint32_t)is_turned, (uint32_t)next_turned, to);
    else tell(0x5e10c0, self, &there, next_length, &here, length, along, (uint32_t)next_turned, (uint32_t)is_turned, to);
    return true;
}

// ---- 0x7b0790 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall trainer_goes_on(uint8_t *self, float time) {   // with what is ridden; one that comes no further goes on foot
    g_repeats_zzzzzze++;
    enum : uint32_t { WHERE = 0x120, MOUNT = 0x130, RIDER_OF = 0x138, HOW = 0x148, FAST = 0x14c, PLACE_LAST = 0x154, PLACE_NOW = 0x164, TIME_IN_ALL = 0x16c, TIME_HERE = 0x170, IS_STUCK = 0x174, SHOWN = 0x12f56d4, ENDS = 0xfc };
    enum : uint32_t { MOUNT_POSE = 0x10, MOUNT_STATE = 0xac, WALKS = 1, STANDS = 2, SHOWS = 0x13429a8, SHOW_CAMERA = 0x48, OWN_CAMERA = 0x200 };
    enum : uint32_t { SITS = 0x48, HOW_LONG = 0x3d4, POSE = 0x50, KIND = 0x120, KIND_OF_KIND = 0x121, IS_CHILD = 8, WAY = 0x198 };
    struct Flat { float x, z; };
    const auto mount = [self] { return in<uint8_t *>(self, MOUNT); };
    const auto person = [self] { return of<uint8_t *>(0x7b0750, self); };
    if (mount()) {
        const Exact here = (Exact)time + in<float>(self, TIME_HERE);
        in<float>(self, TIME_HERE) = kept(here);
        if (!self[IS_STUCK] && here >= 0.3f && in<float>(self, TIME_IN_ALL) >= 30) {
            const Flat &last = in<Flat>(self, PLACE_LAST), &now = in<Flat>(self, PLACE_NOW);
            const Exact dx = (Exact)last.x - now.x, dz = (Exact)last.z - now.z;
            if (root(dz * dz + dx * dx) / in<float>(self, TIME_IN_ALL) < 0.35f) {
                self[IS_STUCK] = 1;
                if (uint8_t *const who = person()) {
                    in(who, MOTION) = SITS;
                    in(who, MOTION_TIME) = 0;
                    tell(0x7cd220, who, 1u, 1u);
                    in(who, HOW_LONG) = 2;
                }
            }
            memcpy(self + PLACE_LAST, self + PLACE_NOW, sizeof(Flat));
            in(self, TIME_IN_ALL) = in(self, TIME_HERE) = 0;
        }
        tell(0x7e4030, mount(), self + WHERE, in(self, FAST), (uint32_t)self[HOW]);
        tell(0x7e45c0, mount(), time);
        if (in(mount(), MOUNT_STATE) == WALKS) {
            uint8_t *const show = at(SHOWS) ? at<uint8_t *>(SHOWS) : called<uint8_t *>(0xa63450);
            uint8_t *const camera = in<uint8_t *>(show, SHOW_CAMERA);
            tell(0x7e4360, mount(), camera ? camera : show + OWN_CAMERA);
        }
        const int32_t state = in<int32_t>(mount(), MOUNT_STATE);
        uint8_t *const who = state > 0 && state <= (int32_t)STANDS ? person() : nullptr;
        if (who) {
            in<Matrix>(who, POSE) = in<Matrix>(mount(), MOUNT_POSE);
            Place &place = in<Place>(who, PLACE);
            if (who[KIND] == IS_CHILD) {   // (a bit lower)
                const Place up = in<Place>(who, POSE + 0x10);
                const Exact low = ((Exact(__fastcall *)(uint32_t, uint32_t, uint32_t))0x7b05e0)(IS_CHILD, who[KIND_OF_KIND], 0);
                const float x = kept(up.x * low), y = kept(up.y * low);
                const Exact z = up.z * low;
                in(who, PLACE + 0xc) = ONE;
                place = {kept((Exact)place.x - x), kept((Exact)place.y - y), kept((Exact)place.z - z)};
            }
            const Bits its = *(const Bits *)&place;
            uint8_t *const way = who + WAY;
            tell(0x7e5110, way, 1u);
            *in<Bits *>(way, 0) = its;
            in<uint16_t>(way, 8) = 0;
        }
    }
    if (at<uint8_t *>(SHOWN) == self && !in(in<void *>(self, RIDER_OF), OBJECT)) {
        if (mount()) of(0x7e4180, mount());
        ask(self, ENDS);
    }
}

// ---- 0x492730 ------------------------------------------------------------------------------------------------------------------------------------------------------
template <uint32_t ROOM, uint32_t MADE_BY> struct Standing {   // what stands on a square
    alignas(4) uint8_t its[ROOM + 0xc];
    template <class... A> explicit Standing(A... a) { tell(MADE_BY, this, a...); }
    Standing(const Standing &) = delete;
    ~Standing() { of(0x4882d0, this); }
    bool is_met() const { return its[ROOM] != 0; }
};
bool __stdcall square_lets_through(int32_t x, int32_t z) {   // too low for something to be in the way, or neither scenery nor another thing is, and no path of that kind
    g_repeats_zzzzzze++;
    enum : uint32_t { PATH_KIND = 0x8b, PATH_CLOSED = 2 };
    constexpr float STEEP = 1.5f, OVER_IT = 6.5f, INSIDE = 0.5f;
    uint8_t *const grid = grid_there();
    if (x < 0 || z < 0 || x >= grid[ACROSS] || z >= grid[ALONG]) return false;
    float low, high;
    tell(0x8bcf80, grid, x, z, &low, &high);
    if ((Exact)high - low > STEEP) return false;
    const auto edge = [grid](int32_t which, uint32_t size, uint32_t start) { return (Exact)which * in<float>(grid, size) + in<float>(grid, start); };
    const Place from = {kept(edge(x, WIDE, LEFT) + INSIDE), low, kept(edge(z, DEEP, FRONT) + INSIDE)};
    const Place to = {kept(edge(x + 1, WIDE, LEFT) - INSIDE), kept((Exact)high + OVER_IT), kept(edge(z + 1, DEEP, FRONT) - INSIDE)};
    const uint32_t kinds[] = {0x101c00c, 0x4000004}, least[] = {0, 0};
    const Standing<0x428, 0x4913e0> first(kinds, least, x, z);
    tell(0x48c5d0, looker(), &from, &to, &first);
    if (first.is_met()) {   // (once more, a bit further out)
        const Standing<0x228, 0x492290> second(x, z, kinds, least);
        const Place wider_from = {kept((Exact)from.x - INSIDE), low, kept((Exact)from.z - INSIDE)};
        const Place wider_to = {kept((Exact)to.x + INSIDE), kept((Exact)high + OVER_IT), kept((Exact)to.z + INSIDE)};
        tell(0x48c5d0, looker(), &wider_from, &wider_to, &second);
        if (second.is_met()) return false;
    }
    if (!at(MAP)) {
        void *const made = made_new(0xd0, 0x7232c0, 0u, 0u, 0u);
        at<void *>(MAP) = made;
        made_known(made);
    }
    const uint8_t *const path = tell<const uint8_t *>(0x71b4a0, at<void *>(MAP), x, z);
    return !path || path[PATH_KIND] != PATH_CLOSED;
}

// ---- 0x7d2f60 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall keeper_goes_to(uint8_t *self, void *animal) {   // one in the same pen that is ill, or nearer or worse than the one gone to now
    g_repeats_zzzzzze++;
    enum : uint32_t { WHO = 0x1bc, KIND = 0x120, GOES_TO_ANIMAL = 0x106, CAN_GO = 0x94, PATH_SHAPE = 0x30, IS_FLAT = 3, HOW_ILL = 0x4c, ILL = 2 };
    enum Kind : uint8_t { VET = 4, FIRST_OTHER = 5, HANDLER = 6, CATCHER = 7, SECOND_OTHER = 8, THIRD_OTHER = 9, LAST_OTHER = 12 };
    const float *const place = &in<const float>(self, PLACE);
    uint8_t x, z;
    tell(0x8bcc90, grid_known(), place[0], place[2], &x, &z);
    const uint32_t pen = square_of_park(called<void *>(0x491140), x, z);
    if (pen != tell(0xb9aae0, called<void *>(0x491140), animal)) return;
    const Bits here = in<Bits>(self, PLACE);
    if (void *const path = tell<void *>(0x71b370, called<void *>(0x40a010), &here, 0u))
        if (ask(path, PATH_SHAPE) != IS_FLAT) return;
    const auto how_ill = [](void *its) { return in<int32_t>(of<void *>(0xb44cd0, its), HOW_ILL); };
    switch (self[KIND]) {
        case VET: case HANDLER: case CATCHER:
            if (how_ill(animal) < (int32_t)ILL) return;
            break;
        case FIRST_OTHER: case SECOND_OTHER: case THIRD_OTHER: case LAST_OTHER: return;
    }
    if (in(self, STATE) == GOES_TO_ANIMAL) {
        void *const goal = in<void *>(in<void *>(self, GOES_TO), OBJECT);
        if (void *const now = goal ? of<void *>(0x44c990, goal) : nullptr) {
            const int32_t its = how_ill(now);
            if (!((uint8_t(__fastcall *)(int32_t, int32_t))0xcdf0f0)(how_ill(animal), its)) {
                const auto to = [](void *which) { return (const float *)(of<uint8_t *>(0xb448b0, which) + 0x30); };
                const Place me = in<Place>(self, PLACE);
                const float *const first = to(now);
                const Place way = {kept((Exact)first[0] - me.x), kept((Exact)first[1] - me.y), kept((Exact)first[2] - me.z)};
                const float *const second = to(animal);
                const float dx = kept((Exact)second[0] - me.x);
                const Exact dy = (Exact)second[1] - me.y, dz = (Exact)second[2] - me.z;
                if (!((dz * dz + dy * dy) + (Exact)dx * dx < squared<210>(way.x, way.y, way.z))) return;
            }
        }
    } else {
        if (!ask<uint8_t>(self, CAN_GO)) return;
        tell(0x7cd220, self, (uint32_t)GOES_TO_ANIMAL, 0u);
    }
    refers_to(self + WHO, animal);
}

// ---- 0xa5f700 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall camera_moved(uint8_t *self, uint32_t, const uint8_t *keys) {   // by what is pressed and how the mouse went, then turned as it is now
    g_repeats_zzzzzze++;
    enum : uint32_t { CAMERA = 4, EYE = 0x10, UP_DOWN = 0x20, ROUND = 0x24, QUICK = 0x10f20e4 };
    enum : uint32_t { CAMERA_ROWS = 0x120, CAMERA_TIMES = 0x150, CAMERA_EYE = 0x160, CAMERA_CHANGED = 0x1a4, IS_MOVING = 0x1a7, HAS_MOVED = 2, MOVES_ON = 1 };
    struct Pressed { uint8_t unknown0[8]; float aside, ahead, turn_x, turn_y, up, unknown1C[3], mouse_x, mouse_y, unknown30[2]; uint32_t button; uint32_t unknown3C[2]; uint8_t is_held; };
    static_assert(offsetof(Pressed, mouse_x) == 0x28 && offsetof(Pressed, button) == 0x38 && offsetof(Pressed, is_held) == 0x44);
    enum Button : uint32_t { FIRST = 1, SECOND = 2 };
    constexpr float FAST = 100;
    const Pressed &now = *(const Pressed *)keys;
    float turn_x = 0, turn_y = 0, aside = 0, ahead = 0;
    if (now.button == FIRST && !now.is_held) turn_x = now.mouse_x, turn_y = now.mouse_y;
    else if (now.button == SECOND) aside = now.mouse_x, ahead = now.mouse_y;
    const Place way = {kept((Exact)kept((Exact)now.aside * FAST) + aside), kept((Exact)now.up * FAST), kept((Exact)now.ahead * FAST + ahead)};
    const Exact by_x = kept((Exact)now.turn_x + turn_x), by_y = kept((Exact)now.turn_y + turn_y);
    const float quick = at<const float>(QUICK);
    const Place moved = {kept((Exact)quick * way.x), kept((Exact)way.y * quick), kept((Exact)way.z * quick)};
    tell(0xa5f400, self, &moved);
    const Exact round = by_x * 0.01f, up_down = by_y * 0.01f;
    if (!(up_down * up_down + round * round < 1e-6f)) {
        in<float>(self, UP_DOWN) = kept(up_down + in<float>(self, UP_DOWN));
        in<float>(self, ROUND) = kept(round + in<float>(self, ROUND));
        of(0xa5f530, self);
    }
    const auto changed = [](uint8_t *camera) { camera[CAMERA_CHANGED] |= camera[IS_MOVING] ? HAS_MOVED | MOVES_ON : HAS_MOVED; };
    uint8_t *camera = in<uint8_t *>(self, CAMERA);
    in<Bits>(camera, CAMERA_EYE) = in<Bits>(self, EYE);
    changed(camera);
    Turn turn = UNTURNED;
    tell(0xbedf70, &turn, -in<float>(self, ROUND));
    turn.counted();
    tell(0xbedd30, &turn, -in<float>(self, UP_DOWN));
    turn.counted();
    camera = in<uint8_t *>(self, CAMERA);
    for (uint32_t r = 0; r < 3; r++) memcpy(camera + CAMERA_ROWS + r * 0x10, turn.rows[r], 3 * sizeof(uint32_t));
    in<int32_t>(camera, CAMERA_TIMES) = turn.times;
    changed(camera);
    of(0xa5ee90, self);
}

// ---- 0x452800 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *__fastcall animal_taken_away(uint8_t *self) {   // when nothing is over it, by a new thing that comes for it; the player is told
    g_repeats_zzzzzze++;
    enum : uint32_t { CRATE_STATE = 0xc4, IS_DONE = 5, NAME = 0xb8, PLACE_IN_POSE = 0x30, CHOSEN = 0x13ceee8, SINCE_LAST = 0x10ec7c8, IS_TAKEN = 0xf29668, TABLE = 0xf2947c, RAYS = 5 };
    constexpr float ROUND = 4, ABOVE = 25, BELOW = 6, SOMETIMES = 30;
    struct Over {
        uint32_t table, words[9];
        uint8_t is_met, unused[3];
        uint32_t rays[RAYS];
        Over() {
            const uint32_t least[] = {0, 0}, most[] = {~0u, ~0u};
            tell(0x488290, this, (uint32_t)RAYS, rays, least, most);
            table = TABLE;
            is_met = 0;
        }
        Over(const Over &) = delete;
        ~Over() { of(0x4882d0, this); }
    };
    static_assert(offsetof(Over, is_met) == 0x28 && offsetof(Over, rays) == 0x2c);
    void *const crate = of<void *>(0xb4aee0, self);
    const bool is_in_crate = crate && in(crate, CRATE_STATE) != IS_DONE;
    land_there();
    Over over;
    const auto place = [self] { return *(const Place *)(of<uint8_t *>(0xb448b0, self) + PLACE_IN_POSE); };
    const auto off = [](const Place &from, float round, float high) { return Place{kept((Exact)from.x + round), kept((Exact)from.y + high), kept((Exact)from.z + round)}; };
    const Place high = off(place(), ROUND, ABOVE), low = off(place(), -ROUND, BELOW);
    tell(0x48c5d0, looker(), &low, &high, &over);
    if (over.is_met || of<uint8_t *>(0xb6b650, at<void *>(CHOSEN)) == self || is_in_crate || !(at<float>(SINCE_LAST) > SOMETIMES)) return nullptr;
    at(SINCE_LAST) = 0;
    void *const taker = made_new(0x1b0, 0x44f240, 0u, 0u, 0u);
    tell(0x44fba0, taker, self);
    made_known(taker);
    enum : uint32_t { REFERENCE = 0x14 };
    call_in_place_fast(0x6205a0, (uint32_t)IS_TAKEN, 0, REFERENCE + 4, [](uint8_t *area, void *animal) {
        ask((uint8_t *)animal + NAME, 0, area + REFERENCE);
        tell(0x40f6e0, area, animal);
    }, self);
    return taker;
}

// ---- 0x756790 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall act_goes_on(uint8_t *self, uint32_t time) {   // four motions one after another, seen by all who are near; the last ends it
    g_repeats_zzzzzze++;
    enum : uint32_t { ACT_KIND = 0x194, STANDS = 0x318, STRENGTH = 0x4dc, REST = 0x500, MOTIONS = 0x504, IS_BIG = 0x508, IS_ON = 0x509, WATCHED = 0x130654c, LASTS = 0xfc35d8, LAST_MOTION = 0xef, ALL_MOTIONS = 4, WHAT = 0xf0 };
    enum : uint32_t { GOES_ON = 0xf6c128, IS_OVER = 0xf6c134 };
    const auto told = [](const void *news) { tell(0x7b5010, people(), news); };
    {
        struct { uint32_t table, what, unknown8; void *who; Bits place; uint32_t unknown1C; float least, most; uint8_t is_big; } news;
        static_assert(offsetof(decltype(news), least) == 0x20);
        news = {GOES_ON, WHAT, 0, self, in<Bits>(self, PLACE), 0, 1, 4, self[IS_BIG]};
        told(&news);
    }
    const auto moves_as = [self](uint32_t motion) {
        in(self, MOTION) = motion;
        in(self, MOTION_TIME) = 0;
    };
    const auto next_motion = [&](int32_t which) {
        const uint32_t kind = in(self, ACT_KIND);
        moves_as(self[IS_BIG] ? tell(0x754e50, self, which) : tell(0x754ef0, self, kind, which));
    };
    bool is_there = false;
    if (uint8_t *const watched = part_of(&in(self, GOES_TO), WATCHED)) {
        const Bits place = in<Bits>(watched, PLACE);
        is_there = tell<uint8_t>(0x7c6280, self, &place, time, 0u);
        tell(0x75ec70, watched, self, &place, 1.0f, 10.0f, (uint32_t)self[IS_BIG]);
    }
    if (!is_there && !self[IS_ON]) {
        self[IS_ON] = 1;
        next_motion(in<int32_t>(self, MOTIONS));
    }
    if (!self[IS_ON]) return;
    if (!(at<const float>(LASTS + in(self, MOTION) * 4) <= in<float>(self, MOTION_TIME))) return;
    const int32_t done = in<int32_t>(self, MOTIONS);
    if (done < (int32_t)ALL_MOTIONS) {
        in<int32_t>(self, MOTIONS) = done + 1;
        return next_motion(done + 1);
    }
    if (self[IS_BIG] && in(self, MOTION) != LAST_MOTION) return moves_as(LAST_MOTION);
    tell(0x7cd220, self, 0u, 0u);
    ask(self, STANDS_STILL);
    moves_as(in(self, STANDS));
    if (self[IS_BIG]) {
        float &strength = in<float>(self, STRENGTH);
        const Exact by = of<Exact>(0x7e9d90, self) * 0.01f;
        strength = kept(strength - by);
    }
    of(0x7c3100, self);
    const struct { uint32_t table, what, unknown8; void *who; } news = {IS_OVER, WHAT, 0, self};
    told(&news);
    in<float>(self, REST) = 10;
}

// ---- 0xa002d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t colour_packed(const float *from) {   // red, green, blue and how clear, a byte each
    const auto part = [from](uint32_t i) { return (uint32_t)whole((Exact)from[i] * 255.0f); };
    uint32_t all = part(3);
    for (uint32_t i = 0; i < 3; i++) all = all << 8 | part(i);
    return all;
}
void __thiscall glows_drawn(uint8_t *self, uint32_t) {   // each in its colour with one light, its three meshes; what was set before is set again
    g_repeats_zzzzzze++;
    enum : uint32_t { MANY = 0x14, GLOWS = 0xc, GLOWS_MANY = 0x18, SIZE = 0x50, SECOND = 0x1c, THIRD = 0x20, FIRST = 0x24, MESH_OF = 0x28, LOOKS = 0x1103c58, LOOK = 0x330, KIND = 0x13d0e34, EYE = 0x14002c0 };
    enum : uint32_t { GLOW_PLACE = 0x10, GLOW_LARGE = 0x30, GLOW_COLOUR = 0x34 };
    enum : uint32_t { KEPT = 0xa0, SET = 0xa4, CORNERS = 0xac, SHADES = 8, LIGHTS = 9 };
    struct Light {
        uint32_t kind, unknown4;
        float colour[4], glint[4], shade[4];
        uint32_t unknown38[2];
        Bits place;
        uint32_t unknown4C[5];
        float reach;
        uint32_t near_by;
        float by_way;
        uint32_t by_way_twice, unknown70;
    };
    static_assert(offsetof(Light, place) == 0x40 && offsetof(Light, reach) == 0x60);
    if (in<int32_t>(self, MANY) <= 0) return;
    const auto device = [] { return at<void *>(SCREEN); };
    const uint32_t shades = ask(device(), KEPT, (uint32_t)SHADES);
    ask(device(), SET, (uint32_t)SHADES, 1u);
    const uint32_t which = in(at<void *>(LOOKS), LOOK);
    Light &light = *tell<Light *>(0x454b20, called<void *>(0x438c10), which);
    const uint32_t kind = light.kind;
    const auto coloured = [](float *part, uint32_t colour) { tell(0x454850, part, colour); };
    const uint32_t shade = colour_packed(light.shade), colour = colour_packed(light.colour), glint = colour_packed(light.glint);
    light.kind = 1;
    light.place = at<const Bits>(EYE);
    coloured(light.shade, 0), coloured(light.colour, 0), coloured(light.glint, 0);
    light.reach = 1000;
    light.near_by = 0, light.by_way = 1, light.by_way_twice = light.unknown70 = 0;
    for (int32_t i = 0; i < in<int32_t>(self, GLOWS_MANY); i++) {
        const auto glow = [=] { return in<uint8_t *>(self, GLOWS) + i * SIZE; };
        if (!*glow()) continue;
        coloured(light.glint, colour_packed(&in<const float>(glow(), GLOW_COLOUR)));
        alignas(16) Matrix pose = {};
        for (uint32_t k = 0; k < 3; k++) pose.all[k * 5] = in(glow(), GLOW_LARGE);
        memcpy(&pose.all[12], glow() + GLOW_PLACE, sizeof(Bits));
        pose.all[15] = ONE;
        const auto drawn = [&](uint32_t mesh) {
            ask(device(), CORNERS, in(self, mesh), at(KIND));
            tell(0xceff50, in<void *>(self, MESH_OF), &pose, 0u);
        };
        ask(device(), SET, (uint32_t)LIGHTS, 8u);
        drawn(FIRST);
        drawn(THIRD);
        ask(device(), SET, (uint32_t)LIGHTS, 15u);
        drawn(SECOND);
    }
    light.kind = kind;
    coloured(light.shade, shade), coloured(light.colour, colour), coloured(light.glint, glint);
    ask(device(), SET, (uint32_t)SHADES, shades);
}

// ---- 0x592240 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall ride_looked_at(uint8_t *self, uint8_t *who, void *to) {   // at one of its cars, or a bit before all of it
    g_repeats_zzzzzze++;
    enum : uint32_t { CARS = 0x1b8, CARS_MANY = 0x1bc, ITS_PLACE = 0x1ec, ITS_ATTRACTION = 0x94, SHAPE = 0x84, POSE = 0xf0, PART_POSE = 8, WAY = 0xb4, WHICH = 0xbc };
    enum Way : uint32_t { AT_CAR = 1, AT_ALL = 2, AT_ALL_LAST = 4, AT_FIRST = 5 };
    constexpr float BEFORE_IT = 2.1f;
    const uint32_t way = in(who, WAY);
    const auto attraction = [self] { return other<ATTRACTION>(other<PLACED>(self, ITS_PLACE), ITS_ATTRACTION); };
    const auto looks = [&](const void *place) { return tell<uint8_t>(0x4d1c30, who, to, place) != 0; };
    if (way == AT_CAR || way == AT_FIRST) {
        int32_t which = way == AT_FIRST ? 0 : in<int32_t>(who, WHICH);
        const int32_t many = in<int32_t>(self, CARS_MANY);
        if (which >= many) which = many - 1;
        if (which < 0) return true;
        Matrix room;
        uint8_t *const parts = in<uint8_t *>(attraction(), SHAPE) + PART_POSE;
        const Matrix &pose = *ask<const Matrix *>(parts, PART_POSE, &room, in<uint32_t *>(self, CARS)[which]);
        const Bits place = *(const Bits *)&pose.all[12];
        return looks(&place);
    }
    if (way >= AT_ALL && way <= AT_ALL_LAST) {
        const float(&pose)[4][4] = in<const float[4][4]>(attraction(), POSE);
        const auto along = [&pose](uint32_t i) { return kept((((Exact)pose[1][i] + pose[0][i]) * 0.0f + (Exact)pose[2][i] * BEFORE_IT) + pose[3][i]); };
        const Place place = {along(0), along(1), along(2)};
        return looks(&place);
    }
    return true;
}

// ---- 0x6f1be0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall show_put_right(uint8_t *self) {   // nothing less than one, the hour of the day alone, a kind there is; then what shows it is told
    g_repeats_zzzzzze++;
    enum : uint32_t { KIND = 0x6c, SHOWN_BY = 0x74, NEWS = 0x84, LARGE = 0xd4, FAST = 0x104, LONG = 0x108, HIGH = 0x110, BEGINS = 0x134, IS_ONCE = 0x138, HOUR = 0x13c, OFTEN = 0x140, NOW = 0x48 };
    enum : uint32_t { SHOWN_KIND = 0x130abd4, KINDS = 0x130abd8, NEWS_KIND = 0x1306154, ITS_SHOW = 0x5bc, ITS_NEWS = 0x5c0, NEWS_ABOUT = 0x48 };
    constexpr float DAY = 2880, PART_OF_DAY = 1 / DAY;
    static const uint32_t AT_LEAST_ONE[] = {LARGE, HIGH, LONG, FAST};
    for (const uint32_t which : AT_LEAST_ONE)
        if (in<float>(self, which) < 1) in<float>(self, which) = 1;
    if (in<int32_t>(self, OFTEN) < 1) in(self, OFTEN) = 1;
    if (!self[IS_ONCE]) {
        in(self, HOUR) = in(self, BEGINS);
        void *const now = times();
        const float days = kept(((Exact)in<float>(self, HOUR) - in<float>(now, NOW)) * PART_OF_DAY);
        in<float>(self, HOUR) = kept(in<float>(self, HOUR) - (Exact)kept(below(days)) * DAY);
    }
    const int32_t kind = self[KIND];
    if (kind >= *at<const int32_t *>(KINDS) || !kind) self[KIND] = 1;
    const auto shown_by = [self] { return part_of(&in(self, SHOWN_BY), SHOWN_KIND); };
    if (in(in<void *>(self, SHOWN_BY), OBJECT)) {
        uint8_t *const its = shown_by();
        in<void *>(its, ITS_SHOW) = self;
        of(0x7f86d0, its);
        of(0x7f8530, its);
        void *const news = other<NEWS_KIND>(self, NEWS);
        uint8_t *const again = shown_by();
        in<void *>(again, ITS_NEWS) = news;
        of(0x7f8530, again);
    }
    if (other<NEWS_KIND>(self, NEWS)) in<void *>(other<NEWS_KIND>(self, NEWS), NEWS_ABOUT) = self;
    of(0x6d60c0, self);
}

// ---- 0x7e4360 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall mount_faces(uint8_t *self, const uint8_t *from) {   // as somebody looks, upright, unless straight up or down
    g_repeats_zzzzzze++;
    enum : uint32_t { AHEAD = 0x140, DRAWN = 0xa4, DRAWN_AT = 0x90 };
    constexpr float NEARLY_ALL = 0.999f;
    const Place ahead = *(const Place *)(from + AHEAD), up = {0, 1, 0};
    if (!(__builtin_fabsl((Exact)ahead.y) < NEARLY_ALL)) return;
    const Exact level = (Exact)ahead.y * 0.0f;
    Place side = {kept(ahead.z - level), kept((Exact)ahead.x * 0.0f - (Exact)ahead.z * 0.0f), 1};
    const Exact z = level - ahead.x;
    const Exact length = root((z * z + (Exact)side.y * side.y) + (Exact)side.x * side.x);
    if (length != 0) {
        const Exact scale = 1.0f / length;
        side = {kept((Exact)side.x * scale), kept((Exact)side.y * scale), kept(z * scale)};
    }
    Turn turn = UNTURNED;
    tell(0xbed440, &turn, &side, &up);
    uint8_t *const drawn = in<uint8_t *>(self, DRAWN);
    alignas(16) const Matrix pose = placed_at(turn, drawn + DRAWN_AT);
    tell(0x869400, drawn, &pose);
}

// ---- 0x75e4c0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall hunger_goes_on(uint8_t *self) {   // two guests by name are not like the others
    g_repeats_zzzzzze++;
    enum : uint32_t { NAME = 0x1b0, IS_FULL = 0x408, HUNGER = 0x428, MUST_GO = 0x430 };
    constexpr float A_BIT = 0.012f;
    float &hunger = in<float>(self, HUNGER), &full = in<float>(self, IS_FULL), &must = in<float>(self, MUST_GO);
    if (!(hunger > A_BIT)) return;
    const auto is_called = [self](const char *name, auto also) {
        Text lower;
        ((void(__fastcall *)(TextBlock **, void *))0xcd27d0)(&lower.block, self + NAME);
        return same_text(lower.block, name) && also();
    };
    const bool is_joe = is_called("hungry joe", [&] { return hunger > 0.2f; });
    hunger = kept((Exact)hunger - (is_joe ? 0.12f : 0.008f));
    if (hunger < 0) hunger = 0;
    const Exact now = (Exact)full + A_BIT;
    full = now > 1.0f ? 1 : kept(now);
    must = kept((Exact)must + (is_called("mustafa p", [] { return true; }) ? 0.08f : 0.004f));
    if (must > 1) must = 1;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x54e720[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZE::LightsWander", 0x54e720, first_0x54e720, (&lights_wander), &g_repeats_zzzzzze);
static const uint8_t first_0xae2830[] = {0x6a, 0xff, 0x68, 0x32, 0xbb, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZE::PicturesShown", 0xae2830, first_0xae2830, (&pictures_shown), &g_repeats_zzzzzze);
static const uint8_t first_0x9adc90[] = {0x6a, 0xff, 0x68, 0x24, 0x1a, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZE::TreeOpened", 0x9adc90, first_0x9adc90, (&tree_opened), &g_repeats_zzzzzze);
static const uint8_t first_0xb70450[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x47, 0x73, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZE::AnimalsLetIn", 0xb70450, first_0xb70450, (&animals_let_in), &g_repeats_zzzzzze);
static const uint8_t first_0xb4c660[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x0e, 0x51, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZE::CrateMade", 0xb4c660, first_0xb4c660, (&crate_made), &g_repeats_zzzzzze);
static const uint8_t first_0x9ff490[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0x53, 0x56, 0x8b, 0xd9, 0x57};
REWRITE("RepeatsZZZZZZE::LampsStrewn", 0x9ff490, first_0x9ff490, (&lamps_strewn), &g_repeats_zzzzzze);
static const uint8_t first_0xa97930[] = {0x83, 0xec, 0x10, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x2c, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("RepeatsZZZZZZE::WaterGoesOn", 0xa97930, first_0xa97930, (&water_goes_on), &g_repeats_zzzzzze);
static const uint8_t first_0xb169d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe8, 0x11, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZZZZE::CrossingGoesOn", 0xb169d0, first_0xb169d0, (&crossing_goes_on), &g_repeats_zzzzzze);
static const uint8_t first_0x5e11e0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x10, 0x5d, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZZZZE::PointsAlong", 0x5e11e0, first_0x5e11e0, (&points_along), &g_repeats_zzzzzze);
static const uint8_t first_0x7b0790[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("RepeatsZZZZZZE::TrainerGoesOn", 0x7b0790, first_0x7b0790, (&trainer_goes_on), &g_repeats_zzzzzze);
static const uint8_t first_0x492730[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x0e, 0xf1, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZE::SquareLetsThrough", 0x492730, first_0x492730, (&square_lets_through), &g_repeats_zzzzzze);
static const uint8_t first_0x7d2f60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x54, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZZZE::KeeperGoesTo", 0x7d2f60, first_0x7d2f60, (&keeper_goes_to), &g_repeats_zzzzzze);
static const uint8_t first_0xa5f700[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x7c, 0x8b, 0x45, 0x0c, 0xd9, 0x05};
REWRITE("RepeatsZZZZZZE::CameraMoved", 0xa5f700, first_0xa5f700, (&camera_moved), &g_repeats_zzzzzze);
static const uint8_t first_0x452800[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xfd, 0xa5, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZE::AnimalTakenAway", 0x452800, first_0x452800, (&animal_taken_away), &g_repeats_zzzzzze);
static const uint8_t first_0x756790[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x46, 0xff, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZE::ActGoesOn", 0x756790, first_0x756790, (&act_goes_on), &g_repeats_zzzzzze);
static const uint8_t first_0xa002d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZE::GlowsDrawn", 0xa002d0, first_0xa002d0, (&glows_drawn), &g_repeats_zzzzzze);
static const uint8_t first_0x592240[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x64, 0x8b, 0x55, 0x08, 0x8b, 0x82};
REWRITE("RepeatsZZZZZZE::RideLookedAt", 0x592240, first_0x592240, (&ride_looked_at), &g_repeats_zzzzzze);
static const uint8_t first_0x6f1be0[] = {0x83, 0xec, 0x08, 0x53, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0xd4, 0x00, 0x00, 0x00, 0x57};
REWRITE("RepeatsZZZZZZE::ShowPutRight", 0x6f1be0, first_0x6f1be0, (&show_put_right), &g_repeats_zzzzzze);
static const uint8_t first_0x7e4360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xbc, 0x00, 0x00, 0x00, 0x8b, 0x45};
REWRITE("RepeatsZZZZZZE::MountFaces", 0x7e4360, first_0x7e4360, (&mount_faces), &g_repeats_zzzzzze);
static const uint8_t first_0x75e4c0[] = {0x6a, 0xff, 0x68, 0xc7, 0x06, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZE::HungerGoesOn", 0x75e4c0, first_0x75e4c0, (&hunger_goes_on), &g_repeats_zzzzzze);
