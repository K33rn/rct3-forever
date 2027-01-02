// What a guest does at a stall, and what is bought there, and the waters drawn
// (tested by tools/equiv/tests/repeats_zzzzzzzzn.inc).
#include "whereabouts.h"
#include "drawn_alike.h"
#include "game_text.h"
#include "in_place_call.h"

namespace {

volatile long g_repeats_zzzzzzzzn;
void *the(uint32_t which) { return at<void *>(which); }

// ---- 0x764790 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Guest {
    uint8_t unknown000[0xb8];
    uint32_t moves, moves_for;
    uint8_t unknown0c0[0x5c];
    uint32_t walks;
    uint8_t age, is_big;
    uint8_t unknown122[0x6e];
    uint32_t does, step;
    uint8_t unknown198[0x28];
    void *aim;
    uint8_t unknown1c4[0xb4];
    uint8_t news[0x44];
    uint8_t party[0x1c];
    uint8_t unknown2d8[0x10];
    int32_t many_with;
    uint8_t unknown2ec[0x30];
    uint8_t pocket[0x1c];
    uint8_t unknown338[0xc8];
    void *told;
    uint8_t unknown404[0x18];
    float happy, sick, bursts, fed, watered, pays;
    uint8_t unknown434[0x18];
    int32_t money;
    uint8_t unknown450[0x14];
    int32_t spent;
    uint8_t unknown468[0x10];
    uint32_t has_drunk;
    uint8_t unknown47c[0xdc];
    uint8_t is_short, is_sent;
};
static_assert(offsetof(Guest, walks) == 0x11c && offsetof(Guest, does) == 0x190 && offsetof(Guest, aim) == 0x1c0 && offsetof(Guest, party) == 0x2bc && offsetof(Guest, many_with) == 0x2e8 && offsetof(Guest, pocket) == 0x31c && offsetof(Guest, told) == 0x400);
static_assert(offsetof(Guest, happy) == 0x41c && offsetof(Guest, money) == 0x44c && offsetof(Guest, spent) == 0x464 && offsetof(Guest, has_drunk) == 0x478 && offsetof(Guest, is_short) == 0x558);
enum Step : uint32_t { PAID = 3, WAITED = 4, LEFT_OFF = 5, GIVEN_UP = 7 };
enum Remark : uint32_t {
    NOT_HUNGRY = 0xa, NOT_THIRSTY = 0xb, TOO_SICK = 0x14, HAS_ONE = 0x16, HAS_FOOD = 0x17, NO_MONEY = 0x18, TOO_DEAR_FOR_ME = 0x19, CHEAP = 0x1a, WAITED_LONG = 0x2c, PLENTY_LEFT = 0x3b, FEW_LEFT = 0x3c, IS_BUSY = 0x4c, IS_PLEASED = 0x4e, NOT_WORTH_IT = 0xa2, NO_RAIN = 0xc8,
};
struct Kind {   // of ware
    uint8_t unknown00[0x28];
    uint32_t flags;
    uint8_t unknown2c[0x30];
    int32_t sorts;
    enum : uint32_t { FOOD = 1, DRINK = 2, SICKLY = 8, FOR_RAIN = 0x40, FOR_DRY = 0x100, STRONG = 0x200, FOR_NEWS = 0x2000, FOR_CHILDREN = 0x1000, TOILET = 0x10000, BY_SIZE = 0xe0000 };
};
static_assert(offsetof(Kind, sorts) == 0x5c);
struct Opinion {   // what there is to say of each ware, and how much it is wanted
    uint32_t why;
    float wanted, cheap;
};
struct Link { Link *next; };
int32_t many_of(void *stall) {
    enum : uint32_t { WARES = 0x208 };
    int32_t many = 0;
    for (const Link *its = in<const Link *>(stall, WARES); its && its->next; its = its->next) many++;
    return many;
}
uint8_t *ware_at(void *stall, int32_t i) { return tell<uint8_t *>(0x591dd0, stall, i); }
Kind *kind_of(uint8_t *ware) { return in<Kind *>(ware, 0x9c); }
Exact chance() { return called<Exact>(0x475180); }
struct Weather { uint8_t unknown00[0x5c]; float warmth; uint8_t unknown60[0xc]; int32_t rain; enum : int32_t { RAINS = 3 }; };
Weather *weather() { return at(0x1341930) ? at<Weather *>(0x1341930) : called<Weather *>(0x9ead70); }

// a guest's remark about one thing and another (none: about nothing)
struct Remarked { uint32_t what; void *stall, *about; int32_t ware; };
void remarked(Guest *self, Remarked its, void (*fill)(uint8_t *area, void *its)) {
    enum : uint32_t { REMARKS = 0xe0, BYTES = 0x2c };
    call_in_place(in(*(void **)self, REMARKS), self, BYTES, fill, &its);
}
enum : uint32_t { FIRST = 4, SECOND = 0x18, REFERENCE_TO = 0x40f6e0, TO_NOTHING = 0x42e030 };
void remark(Guest *self, uint32_t what, void *about = nullptr) {
    remarked(self, {what, nullptr, about, 0}, [](uint8_t *area, void *context) {
        const Remarked &its = *(const Remarked *)context;
        of(TO_NOTHING, area + SECOND);
        if (its.about) tell(REFERENCE_TO, area + FIRST, its.about);
        else of(TO_NOTHING, area + FIRST);
        *(uint32_t *)area = its.what;
    });
}
void remark_on_ware(Guest *self, uint32_t what, void *stall, int32_t ware) {
    remarked(self, {what, stall, nullptr, ware}, [](uint8_t *area, void *context) {
        const Remarked &its = *(const Remarked *)context;
        tell(REFERENCE_TO, area + SECOND, its.stall);
        tell(REFERENCE_TO, area + FIRST, ware_at(its.stall, its.ware));
        *(uint32_t *)area = its.what;
    });
}
void remark_on_another(Guest *self, uint32_t what, void *stall, int32_t ware) {
    remarked(self, {what, stall, nullptr, ware}, [](uint8_t *area, void *context) {
        const Remarked &its = *(const Remarked *)context;
        in_place::reference_to((uint32_t *)(area + SECOND), its.stall);
        in_place::reference_to((uint32_t *)(area + FIRST), ware_at(its.stall, its.ware));
        *(uint32_t *)area = its.what;
    });
}

struct Looks {   // at a stall's wares
    Guest *self;
    void *stall;
    float worse;     // (how bad a name it has)
    bool is_free, is_wanted;

    uint8_t *pocket() const { return reference(self, offsetof(Guest, pocket)).its<0x130694c>(); }
    bool has(uint32_t kind) const { return tell<uint8_t>(0x7837d0, pocket(), kind, ~0u); }

    // for the hungry and the thirsty
    bool tasted(uint8_t *ware, bool is_food, bool is_drink, Opinion &row, float &amount) {
        constexpr float TOO_MUCH = 0.627451003f;
        const auto no = [&row](uint32_t why) { return row.why = why, false; };
        if ((is_food && has(Kind::FOOD)) || (is_drink && has(Kind::DRINK))) return no(HAS_FOOD);
        if (of<Exact>(0xa32440, ware) >= 0 && (Exact)worse + TOO_MUCH < self->sick) return no(TOO_SICK);
        Exact fills = 0;
        float needs = 0;
        if (is_food) fills = of<Exact>(0xa32200, ware), needs = kept(1 - (Exact)self->fed);
        if (is_drink) fills = of<Exact>(0xa32320, ware), needs = kept(1 - (Exact)self->watered);
        const Exact off = fills - needs, fits = 1 - (off < 0 ? -off : off);
        if (fits * 0.300000012f + worse + 0.5f < 1 - (Exact)needs) return no(is_food ? NOT_HUNGRY : NOT_THIRSTY);
        if (needs > 0.600000024f) is_wanted = true;
        amount = kept(fits * fits * fits * amount * needs * 6);
        return true;
    }
    bool suits_weather(uint32_t flags, Opinion &row, float &amount) const {
        constexpr float HOT = 27;
        if (!(flags & Kind::FOR_RAIN)) return true;
        if (!(flags & Kind::FOR_CHILDREN) == !self->age) return false;
        if (!self->is_sent && weather()->rain < Weather::RAINS && !(weather()->warmth > HOT)) return row.why = NO_RAIN, false;
        if (weather()->rain >= Weather::RAINS) amount = kept((Exact)amount * 3);
        if (weather()->warmth > HOT) amount = kept(((Exact)weather()->warmth - HOT) * amount * 0.5f);
        return true;
    }
    bool needed(Opinion &row, float &amount) {
        constexpr float HOT = 27, COOL = 20, COLD = 15, MUCH = 0.200000003f;
        if (has(Kind::TOILET)) return row.why = HAS_ONE, false;
        if (weather()->warmth > HOT) amount = kept((((Exact)weather()->warmth - HOT) * MUCH + 1) * amount);
        else if (weather()->warmth < COLD) amount = 0;
        else if (weather()->warmth < COOL) amount = kept((Exact)amount * 0.100000001f);
        if (self->bursts > MUCH) {
            amount = kept((Exact)amount * self->bursts * 5);
            if (self->bursts > 0.400000006f) is_wanted = true;
        }
        return true;
    }
    void sobered(float &amount) const {
        const auto less = [&amount](float by) { amount = kept((Exact)amount * by); };
        if (self->age == 2) less(0.800000012f);
        if (self->happy < 0.600000024f) less(0.699999988f);
        if (self->many_with < 3) less(0.5f);
        switch (self->has_drunk) {
        case 0: break;
        case 1: less(0.600000024f); break;
        case 2: less(0.400000006f); break;
        case 3: less(0.200000003f); break;
        default: less(0.100000001f);
        }
    }
    bool affords(uint8_t *ware, Opinion &row) const {
        enum : int32_t { LITTLE = 500, ENOUGH = 1500 };
        const int32_t money = self->money;
        if (money >= of<int32_t>(0xa301b0, ware) || is_free) return true;
        row.why = self->money < LITTLE ? NO_MONEY : TOO_DEAR_FOR_ME;
        if (self->money < ENOUGH) self->is_short = 1;
        return false;
    }
    bool is_worth_it(uint8_t *ware, const Kind *kind, Opinion &row) const {
        enum : uint32_t { HELPS = 0x1305dd8, IS_OFF = 0x68 };
        enum : int32_t { MOST = 80 };
        constexpr float CHANCES = 80;
        int32_t over = tell<int32_t>(0xa339e0, ware, weather()->warmth);
        over -= of<int32_t>(0xa301b0, ware);
        if (is_free) return true;
        if (over >= 0) {
            if (over > MOST) over = MOST;
            if (!((Exact)over > chance() * CHANCES)) return true;
            if (in<uint8_t>(at(HELPS) ? the(HELPS) : called<void *>(0x6c1da0), IS_OFF) & 1) return true;
            row.why = CHEAP;
            row.cheap = kept((Exact)(over * 4) * 0.100000001f * 0.00392156886f + row.cheap);
            return true;
        }
        if (self->happy > 0.699999988f) over /= 2;
        if (kind->flags & Kind::FOR_RAIN && weather()->rain >= Weather::RAINS) over /= 2;
        const Exact luck = chance() * CHANCES;
        if (!(luck + whole((1 - (Exact)worse) * over) < 0)) return true;
        return row.why = NOT_WORTH_IT, false;
    }
    // (more of what there is plenty of, when there are sorts to choose from)
    Exact by_sorts(uint8_t *ware, int32_t sorts, Opinion &row, float amount) const {
        if (sorts <= 2) return amount;
        int32_t taken = of<int32_t>(0xa32910, ware);
        taken += of<int32_t>(0xa329e0, ware);
        const int32_t third = (sorts + 1) / 3;
        const auto maybe = [&row](uint32_t why) {
            if (chance() < 0.100000001f) row.why = why;
        };
        if (taken < third) return maybe(PLENTY_LEFT), (Exact)amount * 0.800000012f;
        if (sorts - taken < third) return maybe(FEW_LEFT), (Exact)amount * 1.20000005f;
        return amount;
    }
    void weighed(int32_t i, Opinion *rows, float &all) {
        uint8_t *const ware = ware_at(stall, i);
        Kind *const kind = kind_of(ware);
        Opinion &row = rows[i];
        if (tell<uint8_t>(0x783b30, pocket(), kind)) return void(row.why = HAS_ONE);
        if (!tell<uint8_t>(0x758880, self, kind_of(ware))) return;
        float amount = 1;
        if (kind_of(ware)->flags & Kind::BY_SIZE) {
            if (tell<int32_t>(0xa30550, ware, (uint32_t)self->is_big) <= 0) return;
            amount = 2;
        }
        const bool is_food = kind_of(ware)->flags & Kind::FOOD, is_drink = kind_of(ware)->flags & Kind::DRINK;
        if ((is_food || is_drink) && !tasted(ware, is_food, is_drink, row, amount)) return;
        const auto is = [ware](uint32_t what) { return (kind_of(ware)->flags & what) != 0; };
        enum : uint32_t { ITS_LOOK = 0x1c8, IS_SICKLY = 0xe, GOOD_NEWS = 0x23 };
        if (!suits_weather(kind_of(ware)->flags, row, amount)) return;
        if (is(Kind::SICKLY) && *of<uint8_t *>(0xbb5160, in<void *>(stall, ITS_LOOK)) == IS_SICKLY) amount = kept((Exact)amount * 4);
        if (is(Kind::FOR_DRY) && weather()->rain >= Weather::RAINS) return;
        if (is(Kind::FOR_NEWS) && !tell<uint8_t>(0x49b610, self->news, (uint32_t)GOOD_NEWS, 0u)) return;
        if (is(Kind::TOILET) && !needed(row, amount)) return;
        if (is(Kind::STRONG)) sobered(amount);
        if (!affords(ware, row) || !is_worth_it(ware, kind_of(ware), row)) return;
        const Exact wanted = by_sorts(ware, kind_of(ware)->sorts, row, amount);
        row.wanted = kept(wanted);
        all = kept(wanted + all);
    }
};
int32_t one_of(const Opinion *rows, void *stall, Exact luck) {   // the more it is wanted the more often
    int32_t i = 0;
    for (; i < many_of(stall); i++) {
        if (rows[i].wanted == 0) continue;
        luck -= rows[i].wanted;
        if (luck < 0) break;
    }
    return i;
}
void given_up(Guest *self, void *stall) {
    self->step = GIVEN_UP;
    tell(0x4bf150, stall, 0u);
}
void bought(Guest *self, void *stall, const Opinion *rows, int32_t which) {
    enum : uint32_t { WINDOW = 0x140, IS_OPEN = 0x3c, NOTHING_LEFT = 0x12 };
    if (rows[which].why) remark_on_ware(self, rows[which].why, stall, which);
    ware_at(stall, which);   // (to no purpose)
    uint8_t *with = reference(self, offsetof(Guest, party)).its<0x12f4e84>();
    if (with) with = part_in(with, 0x12f5484);
    if (tell<uint8_t>(0x595600, stall, which, with)) return;
    given_up(self, stall);
    if (!ask<uint8_t>((uint8_t *)stall + WINDOW, IS_OPEN)) return;
    call_in_place(in(self->told, 0), &self->told, 0x18, [](uint8_t *area, void *stall) {
        tell(REFERENCE_TO, area + 4, stall);
        *(uint32_t *)area = NOTHING_LEFT;
    }, stall);
}
void another_remarked(Guest *self, void *stall, const Opinion *rows, int32_t chosen, int32_t many) {
    if (many <= 0) return;
    const int32_t first = whole(kept(below(kept(chance() * many))));
    int32_t i = first;
    do {
        if (i != chosen && rows[i].why) break;
        if (++i >= many) i = 0;
    } while (i != first);
    if (rows[i].why) remark_on_another(self, rows[i].why, stall, i);
}
void chosen_from(Guest *self, void *stall) {
    enum : uint32_t { HOW_BAD = 0xe0, MAKE = 0x758870, GIVES_UP = 0x1e };
    if (void *const waits = of<void *>(0x758b10, self)) tell(0x772ef0, waits, 3u);
    tell(0x7cf180, self, stall);
    if (many_of(stall) <= 0) return;
    const int32_t size = many_of(stall);
    Opinion *const rows = ((Opinion * (__cdecl *)(uint32_t))0xbcdfd0)(size * sizeof(Opinion));
    if (rows) ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0x402b90)(rows, sizeof(Opinion), size, MAKE);
    Looks looks = {self, stall, 0, false, false};
    looks.worse = kept(of<Exact>(0x7f4940, ask<void *>(stall, HOW_BAD, 0u)));
    looks.is_free = looks.is_wanted = tell<uint8_t>(0x784840, looks.pocket(), stall);
    float all = 0;
    for (int32_t i = 0; i < many_of(stall); i++) looks.weighed(i, rows, all);
    int32_t many = many_of(stall), which = -1;
    bool is_chosen = false;
    if (all != 0) {
        if (!looks.is_wanted) all = kept((1 - (Exact)looks.worse * 4.5f) * ((Exact)many_of(stall) * 0.5f + 0.5f) + all);   // (none of them)
        which = one_of(rows, stall, chance() * all);
        is_chosen = which < many_of(stall);
    }
    if (is_chosen) bought(self, stall, rows, which), many--;
    else which = -1, tell(0x7c31e0, self, (uint32_t)GIVES_UP, 1u), given_up(self, stall);
    another_remarked(self, stall, rows, which, many);
    ((void(__cdecl *)(void *))0xbce010)(rows);
    self->is_sent = 0;
}
void paid(Guest *self, void *to) {
    enum : uint32_t { PRICE = 0x84 };
    if ((Exact)ask<int32_t>(to, PRICE) * 0.00499999989f > self->pays) {
        remark(self, WAITED_LONG, to);
        self->step = GIVEN_UP;
        return;
    }
    const int32_t price = ask<int32_t>(to, PRICE), money = self->money;
    if (price > money) {
        self->step = GIVEN_UP;
        return;
    }
    self->money = money - price, self->spent += price;
    if (chance() < 0.00999999978f) remark(self, IS_PLEASED);
    self->step = PAID;
    tell(0x7cf180, self, to);
}
uint8_t __thiscall wares_looked_at(Guest *self, uint32_t what, uint32_t with) {
    g_repeats_zzzzzzzzn++;
    enum What : uint32_t { STARTS = 3, AT_STALL = 9, AT_GATE = 0xa, WAITS = 0xb, LEAVES = 0xc };
    void *const goal = part_of(&self->aim, 0x12f4c64);
    if (void *const thing = in<void *>(self->aim, 0xc)) ask(thing, 4);
    void *const stall = part_of(&self->aim, 0x12f5494);
    switch (what) {
    case STARTS:
        if (self->does == 8) self->step = ~0u;
        self->walks = 0, self->moves = 0xa;
        if (chance() < 0.200000003f) remark(self, IS_BUSY);
        return 1;
    case AT_STALL: return chosen_from(self, stall), 1;
    case AT_GATE: return paid(self, goal), 1;
    case WAITS:
        self->is_short = 0;
        tell(0x7cf180, self, goal);
        self->step = WAITED, self->moves = 0x17, self->moves_for = 0;
        return 1;
    case LEAVES:
        tell(0x7cf180, self, goal);
        self->step = LEFT_OFF;
        return 1;
    }
    return tell<uint8_t>(0x7cfee0, self, what, with);
}

// ---- 0x9493a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Water {
    struct Edge { uint32_t x, z; };
    uint8_t unknown00[0x20];
    void *picture;
    const Edge *edge;
    int32_t many;
    uint8_t is_changed, unknown2d[3];
    float level;
};
struct Waters {
    uint8_t unknown00[0x64];
    Water **all;
    int32_t many, unknown6c[2], gone, unknown78, first, past;
    uint8_t unknown84[0x24];
    void *mirror, *surface, *falls;
    int32_t largest;
    const Water *largest_one;
    uint8_t unknownbc[0x98];
    void *fountains;
    uint32_t unknown158;
    void *picture;
    template <class F> void each(F f) const {
        if (many == gone) return;
        for (Water **its = all + first; its < all + past; its++)
            if (*its) f(its);
    }
};
static_assert(offsetof(Waters, mirror) == 0xa8 && offsetof(Waters, largest_one) == 0xb8 && offsetof(Waters, fountains) == 0x154 && offsetof(Waters, picture) == 0x15c);
enum Device : uint32_t { CALLED = 0x44, LIGHT = 0x7c, LIGHT_SET = 0x88, LIGHT_ON = 0x8c, PICTURE = 0xb0 };
enum : uint32_t { EYE = 0x1400160, NO_PICTURE = 0x13d0e34, TEXTURES = 0x133b4cc };
void picture_called(void *picture) {
    ask(the(SCREEN), CALLED, picture);
    tell(0xcd63a0, &at(0x133a284), picture, 0u);
}
// where in the picture of the sky each way is that one looks: turned a quarter, then from -1 to 1 made 0 to 1
void sky_set() {
    enum : uint32_t { ITS_TURN = 0x1400280, SHOWN_BY = 0x1103c58, CONSTANTS = 0x31c, WHICH = 0x1c };
    float view[3][3];
    for (uint32_t i = 0; i < 3; i++) memcpy(view[i], &at(ITS_TURN + i * 0x10), sizeof view[i]);
    float turn[4][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    tell(0xc20830, turn, 1.57079637f);
    for (float (&row)[4] : turn) {
        const Exact half = (Exact)row[3] * 0.5f;
        row[0] = kept((Exact)row[0] * 0.5f + half), row[1] = kept((Exact)row[1] * 0.5f + half), row[2] = row[3];
    }
    float all[4][4];
    for (uint32_t i = 0; i < 3; i++)
        for (uint32_t k = 0; k < 4; k++) all[i][k] = kept(summed<12>((Exact)view[i][0] * turn[0][k], (Exact)view[i][1] * turn[1][k], (Exact)view[i][2] * turn[2][k]));
    memcpy(all[3], turn[3], sizeof all[3]);
    tell(0x4377e0, in<void *>(the(SHOWN_BY), CONSTANTS), (uint32_t)WHICH, all);
}
void sun_set(void *device) {   // brighter and lower than it is
    struct Light {
        uint32_t unknown00[5];
        float shines;
        uint32_t unknown18[3], unknown24;
        float red, green, blue;
        uint32_t unknown34[7];
        float x, y, z;
        uint32_t unknown5c[9];
    } light;
    static_assert(offsetof(Light, red) == 0x28 && offsetof(Light, x) == 0x50 && sizeof(Light) == 0x80);
    of(0x4548d0, &light);
    ask(device, LIGHT, &light, 0u);
    light.unknown34[0] = 0, light.shines = 1, light.unknown24 = 0;
    light.red = kept((Exact)light.red * 2), light.green = kept((Exact)light.green * 2), light.blue = kept((Exact)light.blue * 2);
    light.y = kept((Exact)light.y * 0.75f);
    const Exact length = root(squared<21>(light.x, light.y, light.z));
    if (length == 0) light.z = 1;
    else {
        const Exact scale = 1 / length;
        light.x = kept(light.x * scale), light.y = kept(light.y * scale), light.z = kept(light.z * scale);
    }
    ask(device, LIGHT_SET, 0u, &light);
    ask(device, LIGHT_ON, 0u, 0u);
}
struct Drawn {   // the waters, on what they are drawn
    const Waters *self;
    void *mirror, *surface;
    enum : uint32_t { BELOW = 0x9592d0, ABOVE = 0x959ae0, HAS_MANY = 0x10edb00, IS_ONE = 0x133a2c8 };
    void passed(uint32_t pass, int32_t layer, void *in_what) const { ((void(__fastcall *)(int32_t, void *, void *))pass)(layer, in_what, surface); }
    void drawn(int32_t layer, void *in_what, void *picture) const {
        passed(BELOW, layer, in_what);
        if (picture) picture_called(picture);
        passed(ABOVE, layer, in_what);
    }
    void prepared(void *picture) const {
        if (!surface || !of<uint8_t>(0x9103a0, surface)) return;
        if (picture) picture_called(picture);
        of(0x910460, surface);
    }
    int32_t as_high_as(const Water *water, int32_t which, int32_t layer) const {   // the first that is, of those before it
        if (self->many == self->gone) return layer;
        int32_t i = 0;
        for (Water *const *its = self->all + self->first, *const *const past = self->all + self->past; its < past; its++) {
            if (!*its) continue;
            if (i == which) break;
            if ((*its)->level == water->level) return i;
            i++;
        }
        return layer;
    }
    void shown(Water *const *its, int32_t which) const {
        Water *const water = *its;
        if (water->is_changed) of(0x90dea0, water);
        void *const picture = water->picture;
        prepared(picture);
        const uint32_t has_many = at(HAS_MANY), is_one = at(IS_ONE);
        int32_t layer = has_many && !is_one ? which : 0;
        void *in_what = is_one && which != self->largest ? nullptr : mirror;
        if (is_one) {
            if (self->largest_one && self->largest_one->level == (*its)->level) in_what = mirror, layer = 0;
        } else if (in_what) layer = as_high_as(*its, which, layer);
        drawn(layer, in_what, picture);
    }
};
void edge_shown(const Water *water) {   // a line of red and white
    enum : uint32_t { FORMAT = 0x201, KEPT = 3, OPENED = 8, CLOSED = 0xc, LINES = 2, HOW = 0x40000000, PICTURES = 0x13d0e04, ENDS = 4 };
    static const uint32_t COLOURS[] = {0xffff0000, 0xffffffff};
    struct Corner { uint32_t x, y, z, colour; };
    const auto is_last = [](void *thing) { return --in<uint16_t>(thing, 4) == 0; };
    const Water::Edge *its = water->edge, *const past = its + water->many;
    void *const corners = ((void *(__fastcall *)(int32_t, uint32_t, uint32_t))0xbec340)((int32_t)(past - its), FORMAT, KEPT);
    if (Corner *to = ask<Corner *>(corners, OPENED, 0u, (int32_t)(past - its), 0u)) {
        uint32_t is_white = 0;
        for (; its < past; its++) *to++ = {its->x, *(const uint32_t *)&water->level, its->z, COLOURS[is_white ^= 1]};
        ask(corners, CLOSED);
        void *const shape = ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(LINES, corners, 0, HOW, 0, 0, 0, 0, 0, 0);
        {
            const Text name(made_by(0xbcfb10, "DrawSolidColourNoZ"));
            void *const device = the(SCREEN);
            const uint32_t none = at(NO_PICTURE);
            ask(device, PICTURE, tell<void *>(0xbdf180, the(PICTURES), &name.block), none);
        }
        ask(the(SCREEN), CALLED, shape);
        if (is_last(shape)) ask(shape, ENDS);
    }
    if (is_last(corners)) ask(corners, 0, 1u);
}
void plainly_drawn(Waters *self) {
    enum : uint32_t { WHOLE = 0x90c7d0, EDGES = 0x90cae0 };
    const auto pass = [self](uint32_t what) { self->each([what](Water *const *its) { tell(what, *its, &at(EYE), 0.25f, 0u); }); };
    of(0x949090, self);
    pass(WHOLE);
    of(0x949120, self);
    pass(EDGES);
    tell(0x9640f0, the(TEXTURES), 1u);
}
void waters_and_sky(Waters *self, bool is_whole) {
    enum : uint32_t { QUALITY = 0x12f018c, SETTINGS = 0x24, HAS_NONE = 0xc, EDGES_SHOWN = 0x133a26c };
    void *const device = the(SCREEN);
    const Drawn drawn = {self, is_whole ? self->mirror : nullptr, is_whole ? self->surface : nullptr};
    void *const falls = self->falls ? of<void *>(0x95dc50, self->falls) : nullptr;
    not_moved();
    sky_set();
    if ((self->many == self->gone && !falls) || in<uint8_t>(in<void *>(the(QUALITY), SETTINGS), HAS_NONE)) return;
    sun_set(device);
    ask(device, PICTURE, self->picture, at(NO_PICTURE));
    self->each([](Water *const *its) { tell(0x90d510, *its, &at(EYE)); });
    if (falls && is_whole) drawn.prepared(falls), drawn.drawn(0, drawn.mirror, falls);
    int32_t which = 0;
    self->each([&](Water *const *its) { drawn.shown(its, which++); });
    if (drawn.mirror) {
        if (at(EDGES_SHOWN)) self->each([](Water *const *its) { edge_shown(*its); });
    } else if (!self->surface) plainly_drawn(self);
}
void __thiscall waters_drawn(Waters *self, uint8_t is_whole) {
    g_repeats_zzzzzzzzn++;
    enum : uint32_t { SPLASHES = 0x133a174 };
    waters_and_sky(self, is_whole);
    of(0x9fcaf0, called<void *>(0x425920));
    if (!at(SPLASHES)) {
        made_new(0x3f0, 0x9288f0, 0u, 0u, 0u);
        made_known(the(SPLASHES));
    }
    of(0x92c990, the(SPLASHES));
    if (is_whole) of(0x904170, self->fountains);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x764790[] = {0x6a, 0xff, 0x68, 0x33, 0x0a, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZN::WaresLookedAt", 0x764790, first_0x764790, (&wares_looked_at), &g_repeats_zzzzzzzzn);
static const uint8_t first_0x9493a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe7, 0xb0, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZN::WatersDrawn", 0x9493a0, first_0x9493a0, (&waters_drawn), &g_repeats_zzzzzzzzn);
