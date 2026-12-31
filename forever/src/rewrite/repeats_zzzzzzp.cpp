// A car's cameras, a camera that follows from behind, a list of challenges, a guest at a stall, a figure in its editor, a train that goes on, an animal
// that looks for a way, whether a guest would do a thing, a scenario's page, tabs (tested by tools/equiv/tests/repeats_zzzzzzp.inc).
#include "in_place_call.h"
#include "ways_there.h"

namespace {

volatile long g_repeats_zzzzzzp;

constexpr float HALF = 0.5f;
uint32_t whole_part(Exact v) {   // as the FPU rounds; of a large one what is left in a word
    int64_t its;
    __asm__ volatile("fistpll %0" : "=m"(its) : "t"(v) : "st");
    return (uint32_t)its;
}
struct Given : Text {   // a text made by a function of what it is about
    Given(uint32_t function, uint32_t about) { ((void(__fastcall *)(Text *, uint32_t))function)(this, about); }
};
void placed(void *window, uint32_t how, void *in_window, const Rect &where) { tell(0x6b1640, window, how, in_window, &where); }
void put_at(void *window, const Rect &where) { tell(0x6afaf0, window, &where); }
struct Referring {   // to an object, for a while
    uint32_t words[7];
    Referring(uint32_t maker, void *object) { tell(maker, words, object); }
    Referring(const Referring &) = delete;
    ~Referring() { of(0x40f730, words); }
};
uint32_t facing(const void *way) {   // (the way is given in eax)
    uint32_t quarter;
    const uint32_t function = 0x55fc10;
    __asm__ volatile("call *%2" : "=a"(quarter) : "0"(way), "r"(function) : "ecx", "edx", "memory", "cc", "st", "st(1)", "st(2)", "st(3)", "st(4)", "st(5)", "st(6)", "st(7)");
    return quarter;
}

// ---- 0x5027d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall tabs_made(uint8_t *self, uint32_t anew) {   // as many as there are to choose from, then what stands beside them
    g_repeats_zzzzzzp++;
    enum : uint32_t { FIRST = 0xe0, AFTER = 0xe4, BESIDE = 0xe8, BESIDE_MANY = 6, TABS = 0x100, TABS_MANY = 0x108, ENDS_AT = 0x10c, UNDER = 0x114, CHOICES = 0x11c, PARENT = 0x12f83f0, WIDER = 0x10ee428, HIGH_ALL = 0x10ee434 };
    enum : uint32_t { MANY = 0x70, SAID = 0x74, LOOK = 0x78, SCOPE = 0x12f5048, WHICH = 0xd7775, LOOKS = 0x120, HEARS = 0x12fc12c, SOUND = 0x13038dc, SIZE = 0x20 };
    constexpr float LEFT_MOST = 10, EACH = 40, BIG = 32, SMALL = 16, BELOW = 26, NEXT = 22;
    void *const choices = in<void *>(self, CHOICES);
    const uint32_t many = ask(choices, MANY);
    if ((uint8_t)anew)
        for (int32_t i = 0; i < in<int32_t>(self, TABS_MANY); i++)
            if (void *const old = in<void **>(self, TABS)[i]) ask(old, 0, 1u);
    float x = LEFT_MOST;
    in(self, TABS_MANY) = many;
    tell(0x5020f0, self + TABS, many);
    const auto tab = [self](int32_t i) -> uint8_t *& { return in<uint8_t **>(self, TABS)[i]; };
    for (int32_t i = 0; i < in<int32_t>(self, TABS_MANY); i++) {
        if (void *const room = memory(0x13c)) {
            const Given number(0xcd23d0, (uint32_t)i);
            const Text first(wide_text("CustomButton"));
            struct Named : Text {
                Named(const Text &first, const Text &number) { tell(0x403bb0, (void *)&first, this, &number); }
            } const name(first, number);
            struct Scoped : Text {
                Scoped(const Text &name) { tell(0x4b7940, this, &name, at(SCOPE)); }
            } const full(name);
            tab(i) = tell<uint8_t *>(0x67be80, room, 0u, &full, (uint32_t)i + WHICH, (uint32_t)LOOKS);
        } else tab(i) = nullptr;
        tell(0x67a8c0, tab(i), 0x3fbb13b1u);
        tell(0x67a8a0, tab(i), 0x3f2f286cu);
        tell(0x67a7a0, tab(i), 1u);
        uint8_t **const its = &tab(i);
        const uint32_t look = ask(in<void *>(self, CHOICES), LOOK, i);
        tell(0x67b3c0, *its, look, 1u);
        tell(0x67b4c0, tab(i), (uint32_t)HEARS);
        tell(0x67b800, tab(i), at(SOUND), 1u);
        {
            struct Said : Text {
                const void *its;
                Said(void *choices, int32_t which) { its = ask<const void *>(choices, SAID, (Text *)this, which); }
            } const said(in<void *>(self, CHOICES), i);
            tell(0x6ae070, tab(i), said.its);
        }
        uint8_t *const made = tab(i);
        const Rect where = {x, LEFT_MOST, kept(wide(made) + x), kept(high(made) + LEFT_MOST)};
        placed(made, 6, in<void *>(self, UNDER), where);
        uint8_t *const there = tab(i);
        const Exact left = in<float>(there, X0), top = in<float>(there, Y0);
        put(there, left, top, left + BIG, top + BIG);
        x = kept((Exact)x + EACH);
    }
    in<float>(self, ENDS_AT) = x;
    put_at(in<void *>(self, AFTER), {x, LEFT_MOST, kept((Exact)x + SMALL), BELOW});
    x = kept((Exact)x + NEXT);
    for (uint32_t k = 0; k < BESIDE_MANY; k++) {
        const Exact next = k ? (Exact)x + EACH : (Exact)x;
        x = kept(next);
        put_at(in<void *>(self, BESIDE + k * 4), {x, LEFT_MOST, kept((k == BESIDE_MANY - 1 ? next : (Exact)x) + BIG), LEFT_MOST + BIG});
    }
    struct { float wide, high; } room, small;
    ask(self, SIZE, &room);
    const float half = kept((Exact)at<float>(HIGH_ALL) * HALF);
    put_at(in<void *>(self, UNDER), {0, 0, room.wide, half});
    const float all_wide = *ask<const float *>(self, SIZE, &room);
    put_at(in<void *>(self, FIRST), {10, 50, kept((((Exact)all_wide - 10) - 5) + 10), 70});
    void *const parent = at<void *>(PARENT);
    const float its_wide = kept(wide(parent));
    const float own = *ask<const float *>(self, SIZE, &room);
    const float *const size = ask<const float *>(self, SIZE, &small);
    const Exact down = -(Exact)at<float>(WIDER), left = (Exact)its_wide - own;
    put(self, left, down, left + size[0], down + size[1]);
}

// ---- 0x6ee3b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall scenario_page_laid(uint8_t *self) {   // its name, what it is about, then what each of three grades asks for
    g_repeats_zzzzzzp++;
    enum : uint32_t { SIZE = 0x20, HIGH_FOR = 0x24, GRADES = 0xdc, MARKS = 0xe8, MEDALS = 0xf4, OPEN = 0x100, GOALS = 0x104, GOALS_MANY = 0x108, NAME = 0x110, ABOUT = 0x114, LINE = 0x118, GOAL_SIZE = 0x50 };
    enum : uint32_t { SAVED = 0x134292c, OPTIONS = 0x1306194, ITS_NAME = 0x1dc, ITS_ABOUT = 0x1e0, FONT = 0x12fe854, COLOUR = 0x12f9570, WORDS_LOOK = 0x12fd300, DONE = 0x13060fc };
    enum : uint32_t { GOAL_LINE, GOAL_VALUE, GOAL_MARK, GOAL_MORE, GOAL_MORE_MANY = 0x10, GOAL_BUTTON = 0x13, SAYS = 0x41bea0 };
    float size[2];
    const auto size_of = [&](void *window) { return ask<const float *>(window, SIZE, size); };
    const float wide_there = *size_of(self);
    const float all[] = {0, kept(high(self))};
    tell(0x6acd70, self, all);
    const auto name = [self] { return in<uint8_t *>(self, NAME); };
    const auto about = [self] { return in<uint8_t *>(self, ABOUT); };
    const auto options = [] { return at(OPTIONS) ? at<uint8_t *>(OPTIONS) : called<uint8_t *>(0x708520); };
    if (at(SAVED)) {
        struct Told : Text {
            explicit Told(uint32_t function) { of(function, this); }
        };
        {
            const Told said(0xa41540);
            tell(SAYS, name(), &said);
        }
        const Told said(0xa41620);
        tell(SAYS, about(), &said);
    } else {
        uint8_t *const its = options();
        bool is_sandbox;
        {
            const Text sandbox(wide_text("#SANDBOX#"));
            is_sandbox = tell<int32_t>(0xbce970, its + ITS_NAME, &sandbox) == 0;
        }
        const auto says = [](const char *which, uint8_t *(*window)(uint8_t *), uint8_t *self) {
            const GameTextRef found(which);
            const Text said(wide_or_none(found.chars));
            tell(SAYS, window(self), &said);
        };
        if (is_sandbox) {
            says("SandboxScenario_Name", [](uint8_t *self) { return in<uint8_t *>(self, NAME); }, self);
            says("SandboxScenario_Description", [](uint8_t *self) { return in<uint8_t *>(self, ABOUT); }, self);
        } else {
            const uint8_t *const first = options();
            tell(SAYS, name(), first + ITS_NAME);
            const uint8_t *const second = options();
            tell(SAYS, about(), second + ITS_ABOUT);
        }
    }
    tell(0xbd14e0, name() + 0xec, (uint32_t)FONT);
    {
        const uint32_t colour = at(COLOUR);
        in(name(), 0xe8) = colour;
        in(name(), 0xe4) = colour;
    }
    float top = kept(-1.0f - (Exact)size_of(name())[1]);
    {
        const float *const its = size_of(name());
        const Rect where = {2, top, kept((Exact)its[0] + 2), kept((Exact)its[1] + top)};
        placed(name(), 6, self, where);
    }
    const float narrower = kept((Exact)wide_there - 3);
    in<float>(about(), 0x108) = 4;
    in<float>(about(), 0x10c) = 4;
    const float about_high = kept(ask<Exact>(about(), HIGH_FOR, narrower));
    top = kept((Exact)top - about_high);
    tell(0x6b0230, about(), (uint32_t)WORDS_LOOK, 0u);
    placed(about(), 6, self, {2, top, kept((Exact)narrower + 2), kept((Exact)about_high + top)});
    top = kept((Exact)top - 10);
    const float own_wide = kept(wide(self));
    {
        const float its_high = size_of(self)[1];
        const Exact left_over = (high(self) - __builtin_fabsl((Exact)top)) + 1, start = -(Exact)its_high;
        const Rect where = {1, kept(start), kept(((Exact)own_wide - 1) + 1), kept(left_over + start)};
        put_at(in<void *>(self, LINE), where);
    }
    Exact from = top;
    for (int32_t k = 0; k < 3; k++) {
        const auto grade = [self, k] { return in<void *>(self, GRADES + k * 4); };
        const auto medal = [self, k] { return in<void *>(self, MEDALS + k * 4); };
        {
            void *const its = grade();
            top = kept(from - high(its));
            put_at(its, {2, top, kept(wide(its) + 2), kept(high(its) + top)});
        }
        {
            void *const its = grade(), *const mark = in<void *>(self, MARKS + k * 4);
            const Exact middle = (high(its) - high(mark)) * HALF + top;
            put(mark, 9, middle, wide(mark) + 9, high(mark) + middle);
        }
        const auto is_done = [k] {
            if (!at(DONE)) made_new(0x48, 0x6ef4f0, 0u);
            return tell(0x6ef460, at<void *>(DONE), k + 9) != 0;
        };
        if (!k || is_done()) hidden(medal());
        else {
            void *const its = grade(), *const window = medal();
            const Exact middle = (high(its) - high(window)) * HALF + top, left = (Exact)wide_there - 22;
            placed(window, 6, self, {kept(left), kept(middle), kept(wide(window) + left), kept(high(window) + middle)});
        }
        top = kept((Exact)top - 1);
        if (k == in<int32_t>(self, OPEN))
            for (int32_t i = 0; i < in<int32_t>(self, GOALS_MANY); i++) {
                const auto part = [self, i](uint32_t which) { return ((void **)(in<uint8_t *>(self, GOALS) + i * GOAL_SIZE))[which]; };
                if (i > 0) {
                    void *const line = part(GOAL_LINE);
                    top = kept((Exact)top - high(line));
                    put_at(line, {1, top, kept(wide(line) + 1), kept(high(line) + top)});
                }
                void *const mark = part(GOAL_MARK);
                top = kept(((Exact)top - 3) - high(mark));
                put_at(mark, {48, top, kept(wide(mark) + 48), kept(high(mark) + top)});
                {
                    void *const value = part(GOAL_VALUE);
                    const Exact left = (wide(self) - wide(value)) - 6;
                    put_at(value, {kept(left), top, kept(wide(value) + left), kept(high(value) + top)});
                }
                if (void *const button = part(GOAL_BUTTON)) {
                    const Exact middle = ((Exact)top - high(button) * HALF) + 3, left = (wide(self) - wide(button)) - 18;
                    put(button, left, middle, wide(button) + left, high(button) + middle);
                }
                for (uint32_t n = 0; n < GOAL_MORE_MANY; n++)
                    if (void *const more = part(GOAL_MORE + n)) {
                        top = kept((Exact)top - high(more));
                        put_at(more, {48, top, kept(wide(more) + 48), kept(high(more) + top)});
                    }
            }
        from = (Exact)top - 1;
    }
}

// ---- 0x75fa30 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall would_do(uint8_t *self, void *place, void *who_with, uint8_t *thing, uint8_t *told) {   // and why not
    g_repeats_zzzzzzp++;
    enum Why : uint32_t { HAD_ENOUGH_FOOD = 0xa, HAD_ENOUGH_DRINK, FULL = 0x14, NOT_THAT_KIND = 0x16, HAS_ONE, POOR, TOO_DEAR, GOOD_VALUE, SOME_LEFT = 0x3b, FEW_LEFT, NOT_WORTH_IT = 0xa2 };
    enum How : uint32_t { FIRST_SORT, AS_GAME, AS_IT_IS, OTHERWISE = 4, FIFTH, SIXTH };
    enum : uint32_t { AGE = 0x121, CARRIES = 0x278, HOLDS = 0x31c, HOLDER = 0x130694c, HAPPY = 0x41c, SICK = 0x420, FED = 0x428, WATERED = 0x42c, MONEY = 0x44c, SOLD = 0x9c, IS_FOR = 0x28, IS_KIND = 0x30, PIECES = 0x5c };
    enum : uint32_t { NOW = 0x1341930, HOUR = 0x5c, WEATHER = 0x6c, RAINS = 3, RULES = 0x1305dd8, NO_EXTRAS = 0x68 };
    enum For : uint32_t { FOOD = 1, DRINK = 2, IS_GAME = 0x20, FOR_RAIN = 0x40, FOR_SUN = 0x100, ONLY_ONE = 0x2000, BY_AGE = 0xe0000 };
    struct Told { uint8_t is_free; uint32_t why; float more; uint32_t how; } own;
    Told &says = told ? *(Told *)told : own;
    says.is_free = 0, says.why = 0, in(&says, 8) = 0, says.how = ~0u;
    const auto holder = [self] { return other<HOLDER>(self, HOLDS); };
    const auto sold = [thing] { return in<uint8_t *>(thing, SOLD); };
    const auto is_for = [&](uint32_t what) { return (in(sold(), IS_FOR) & what) != 0; };
    const auto because = [&](uint32_t why) { return says.why = why, (uint8_t)0; };
    const auto now = [] { return at(NOW) ? at<uint8_t *>(NOW) : called<uint8_t *>(0x9ead70); };
    says.is_free = tell<uint8_t>(0x784840, holder(), who_with);
    {
        void *const kind = sold();
        if (tell<uint8_t>(0x783b30, holder(), kind)) return because(NOT_THAT_KIND);
    }
    uint8_t *const kind = sold();
    if (!tell<uint8_t>(0x758880, self, kind)) return 0;
    if (in(kind, IS_FOR) & BY_AGE && tell<int32_t>(0xa30550, thing, (uint32_t)self[AGE]) <= 0) return 0;
    const float worse = kept(of<Exact>(0x7f4940, place));
    const auto had_enough = [&](uint32_t what, uint32_t of_that, uint32_t why) {
        if (!is_for(what)) return false;
        if (tell<uint8_t>(0x7837d0, holder(), what, ~0u)) return because(HAS_ONE), true;
        if (of<Exact>(0xa32440, thing) >= 0 && (Exact)worse + 0.627451003f < in<float>(self, SICK)) return because(FULL), true;
        if ((Exact)worse + 0.600000024f < in<float>(self, of_that)) return because(why), true;
        return false;
    };
    if (had_enough(FOOD, FED, HAD_ENOUGH_FOOD) || had_enough(DRINK, WATERED, HAD_ENOUGH_DRINK)) return 0;
    if (is_for(FOR_SUN) && in<int32_t>(now(), WEATHER) >= RAINS) return 0;
    if (is_for(ONLY_ONE) && !tell<uint8_t>(0x49b610, self + CARRIES, 0x23u, 0u)) return 0;
    const auto cost = [thing] { return of<int32_t>(0xa301b0, thing); };
    const int32_t has = in<int32_t>(self, MONEY);
    if (has < cost() && !says.is_free) return because(in<int32_t>(self, MONEY) >= 500 ? TOO_DEAR : POOR);
    int32_t gain = tell<int32_t>(0xa339e0, thing, in(now(), HOUR));
    gain -= cost();
    if (!says.is_free) {
        constexpr int32_t MOST = 80;
        if (gain >= 0) {
            if (gain > MOST) gain = MOST;
            const Exact chance = luck() * MOST;
            if (gain > chance) {
                uint8_t *const rules = at(RULES) ? at<uint8_t *>(RULES) : called<uint8_t *>(0x6c1da0);
                if (!(rules[NO_EXTRAS] & 1)) {
                    says.why = GOOD_VALUE;
                    says.more = kept((Exact)(gain * 4) * 0.100000001f * 0.00392156886f + says.more);
                }
            }
        } else {
            if (in<float>(self, HAPPY) > 0.699999988f) gain /= 2;
            if (is_for(FOR_RAIN) && in<int32_t>(now(), WEATHER) >= RAINS) gain /= 2;
            const Exact chance = luck() * MOST;
            const int32_t loss = whole_part((1.0f - (Exact)worse) * gain);
            if (chance + loss < 0) return because(NOT_WORTH_IT);
        }
    }
    const uint32_t its_kind = in(sold(), IS_KIND);
    says.how = its_kind & 8 ? FIRST_SORT : its_kind & 0x10 ? FIFTH : its_kind & 0x20 ? SIXTH : its_kind & 2 ? AS_IT_IS : OTHERWISE;
    if (is_for(IS_GAME)) says.how = AS_GAME;
    const int32_t pieces = in<int32_t>(sold(), PIECES);
    if (pieces > 2 && luck() < 0.100000001f) {
        const int32_t some = of<int32_t>(0xa32910, thing), given = of<int32_t>(0xa329e0, thing) + some, third = (pieces + 1) / 3;
        if (given < third) says.why = SOME_LEFT;
        else if (pieces - given < third) says.why = FEW_LEFT;
    }
    return 1;
}

// ---- 0x763f80 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall at_the_stall(uint8_t *self, float seconds) {   // a guest: to its place, then eats, drinks or washes, then away
    g_repeats_zzzzzzp++;
    enum : uint32_t { POSE = 0x50, SHOWS = 0xb8, SHOWN_FOR = 0xbc, STATE = 0x190, STEP = 0x194, WAITED = 0x1a4, STALL = 0x1c0, CARRIES = 0x278, ITS_PLACE = 0x2b8, STANDS = 0x2bc, USUAL = 0x318, HAPPY = 0x40c, DIRTY = 0x410, NEEDS = 0x420, FEELS = 0x430, SPENT_ALL = 0x44c, MONEY = 0x468, SPENT = 0x46c };
    enum : uint32_t { USED = 0x12f4c64, WASHES = 0x12f53f0, STOCK = 0x12f5494, STANDING = 0x12f4e84, NEVER = 0x10edbd8, LENGTHS = 0xfc35d8, ITS_POSE = 0x70, ITS_OWNER = 0x140 };
    enum : uint32_t { AT_STALL = 0xa };
    enum Step : uint32_t { COMES, STANDS_THERE, IS_SERVED, SITS, PAYS, WASHING, IS_DONE, GOES };
    constexpr float FASTER = 0.140000001f, FAST = 0.200000003f;
    void *const holder = self + STALL;
    const auto part = [holder](uint32_t id) { return has_object(holder) ? part_of(holder, id) : nullptr; };
    uint8_t *const used = part(USED), *const washes = part(WASHES), *const stock = part(STOCK);
    uint32_t &step = in(self, STEP), &state = in(self, STATE);
    const auto leaves = [self] { tell(0x7cd220, self, 0u, 0u); };
    if (!used) leaves();
    else if (in(used, 0x70) != 2) {
        if (step == COMES) leaves();
        else if (step != IS_DONE && step != GOES) step = GOES;
    }
    if (!stock && step == IS_SERVED) leaves();
    if (!washes && (step == SITS || step == PAYS || step == WASHING)) leaves();
    const auto stands = [self] { return other<STANDING>(self, STANDS); };
    if (state == AT_STALL && step == COMES) {
        const int32_t where = ask<int32_t>(used, 0x74, in(self, ITS_PLACE));
        if (where >= 0) {
            {
                const Referring its(0x762270, ask<void *>(used, 0x5c));
                tell(0x75cd70, self + STANDS, its.words);
            }
            uint8_t *const place = stands();
            tell(0x4d2540, place, self, used, in(self, ITS_PLACE), where);
            ask(stands(), 0x40);
            step = STANDS_THERE;
        } else {
            leaves();
            enum : uint32_t { SAYS = 0xe0, NO_ROOM = 0xad };
            call_in_place(in(*(void **)self, SAYS), self, 0x2c, [](uint8_t *area, void *context) {
                of(0x42e030, area + 0x18);
                tell(0x40f6e0, area + 4, context);
                in(area, 0) = NO_ROOM;
            }, used);
        }
    }
    const auto put_there = [&] { in<Matrix>(self, POSE) = in<Matrix>(stands(), ITS_POSE); };
    if (state == AT_STALL && step == STANDS_THERE) put_there();
    const auto forgets = [self](uint32_t what) {
        call_in_place(0x49c740, self + CARRIES, 0x18, [](uint8_t *area, void *context) {
            of(0x42e030, area + 4);
            in(area, 0) = *(const uint32_t *)context;
        }, &what);
    };
    const auto is_over = [&](uint32_t need, float fast) {   // a need goes down, then the guest is happier
        float &its = in<float>(self, need);
        const Exact left = (Exact)its - (Exact)seconds * fast;
        its = kept(left);
        if (!(left <= 0)) return false;
        float &happy = in<float>(self, HAPPY);
        const Exact happier = (Exact)happy + FAST;
        in(self, need) = 0;
        happy = kept(happier);
        if (happier > 1.0f) happy = 1;
        return true;
    };
    const auto is_free = [&] {
        step = GOES;
        tell(0x4bf150, used, 1u);
        tell(0x4bf110, used, 0x64u);
    };
    if (state == AT_STALL && step == SITS && is_over(FEELS, FASTER)) {
        forgets(0xd), forgets(0xc);
        is_free();
        of(0x585a60, washes);
    }
    if (state == AT_STALL && step == WASHING) {
        in(self, DIRTY) = 0;
        if (!at(NEVER) && is_over(NEEDS, FAST)) {
            forgets(0xd), forgets(0x14), forgets(0x15);
            is_free();
            of(0x585a90, washes);
        }
    }
    const auto is_shown = [self] { return in<float>(self, SHOWN_FOR) > at<float>(LENGTHS + in(self, SHOWS) * 4); };
    if (state == AT_STALL && step == PAYS && is_shown()) {
        int32_t price = (any() % 4 + 3) * 500;
        if (ask<uint8_t>(washes + ITS_OWNER, 0x3c)) price = 0;
        else {
            int32_t &has = in<int32_t>(self, MONEY);
            if (price > has) price = has;
            has -= price;
            in<int32_t>(self, SPENT) += price;
            in<int32_t>(self, SPENT_ALL) += price;
        }
        tell(0x585aa0, washes, price);
        is_free();
    }
    if (state == AT_STALL) {
        if (step == IS_SERVED && is_shown()) step = GOES;
        if (step == GOES) {
            ask(stands(), 0x44);
            step = IS_DONE;
        }
    }
    if (state == AT_STALL && step == IS_DONE) put_there();
    if (state == 0) {
        in(self, WAITED) = 0;
        ask(self, 0x13c);
        in(self, SHOWS) = in(self, USUAL);
        in(self, SHOWN_FOR) = 0;
    }
}

// ---- 0x9ad530 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall challenges_laid(uint8_t *self) {   // three heads, what is under each that is open, then what the one chosen has, and the bars
    g_repeats_zzzzzzp++;
    enum : uint32_t { CHOSEN = 0xe4, LIST = 0xe8, HEADS = 0xf0, HEADS_MANY = 0xf4, NONE_THERE = 0xf8, HIGH_ALL = 0x100, BAR = 0x104, FIRST_BUTTON = 0x108, BUTTON = 0x10c, PARTS = 0x120, PARTS_MANY = 0x124, IS_OPEN_NOW = 0x128 };
    enum : uint32_t { ALL = 0x1341408, ITEMS = 0xc, PARENT = 0xe8, SORT = 0xf0, IS_OPEN = 0xe0, SHUTS = 0xe4, SHOWN_IN = 0xd4, OPENS = 0xc4, WHAT = 0xf4, WHAT_PART = 0x98, PART = 0x13ce5ec };
    enum : uint32_t { SETTING = 0x130ac28, SETTING_IS_READ = 0x130ac24, IS_SHOWN = 0x1103b9c };
    constexpr float ROW = 16, INDENT = 30, MARGIN = 13;
    struct Items { void **all; int32_t many; };
    const Items &items = in<Items>(at<void *>(ALL), ITEMS);
    float y = kept(high(self) - 21);
    for (int32_t i = 0; i < items.many; i++) hidden(items.all[i]);
    const auto part = [self](int32_t i) { return in<void **>(self, PARTS)[i]; };
    for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) hidden(part(i));
    const auto head = [self](int32_t k) { return in<uint8_t **>(self, HEADS)[k]; };
    const auto list = [self] { return in<uint8_t *>(self, LIST); };
    float top = -1e30f, bottom = 1e30f;
    const auto higher = [&] { top = y >= top ? y : top; };
    const auto lower = [&] { bottom = y > bottom ? bottom : y; };
    const auto head_put = [&](int32_t k) { placed(head(k), 6, list(), {0, y, kept(wide(self) - MARGIN), kept((Exact)y + ROW)}); };
    const auto item_put = [&](void *item) {
        uint8_t *const in_list = list();
        const Exact its_wide = (Exact)in<float>(in_list, 0x15c) - in<float>(in_list, 0x154);
        placed(item, 6, in_list, {INDENT, y, kept((its_wide - MARGIN) + INDENT), kept((Exact)y + ROW)});
        y = kept((Exact)y - ROW);
    };
    for (int32_t k = 0; k < 3; k++) {
        higher();
        head_put(k);
        if (k > 0) {
            if (!at<uint8_t>(SETTING_IS_READ)) of(0x80a7f0, &at(SETTING));
            if (!(at<uint8_t>(SETTING) & 1)) {
                uint8_t *const its = head(k);
                if (its[IS_OPEN]) {
                    its[IS_OPEN] = 0;
                    ask(its, SHUTS);
                    of(0x9aa0a0, in<void *>(its, SHOWN_IN));
                }
                in<float>(head(k), OPENS) = HALF;
                const GameTextRef name("AOP_Name_0");
                const Text line(wide_text("\n"));
                const GameTextRef needs("AOP_RequiredMessage");
                struct First : Text {
                    First(const uint16_t *words, const Text &line) { ((void(__fastcall *)(Text *, const uint16_t *, const Text *))0x442120)(this, words, &line); }
                } const first(needs.chars, line);
                struct Whole : Text {
                    Whole(const Text &first, const uint16_t *words) { tell(0x4420e0, (void *)&first, this, words); }
                } const whole(first, name.chars);
                tell(0x6ae070, head(k), &whole);
            }
        }
        const auto none = [self, k] { return in<void **>(self, NONE_THERE)[k]; };
        if (void *const its = none()) hidden(its);
        y = kept((Exact)y - ROW);
        if (head(k)[IS_OPEN]) {
            if (none() && (k || called<uint8_t *>(0x40dfe0)[0x14] || at(IS_SHOWN))) {
                y = kept((Exact)y - 2);
                placed(none(), 6, list(), {INDENT, y, kept((wide(self) - 43) + INDENT), kept((Exact)y + ROW)});
                y = kept((Exact)y - 18);
            }
            for (int32_t i = 0; i < items.many; i++) {
                uint8_t *const item = (uint8_t *)items.all[i], *const parent = in<uint8_t *>(item, PARENT);
                if (in<int32_t>(parent ? parent : item, SORT) == k) item_put(item);
            }
        }
        lower();
    }
    uint8_t *const chosen = in<uint8_t *>(self, CHOSEN), *const what = chosen ? in<uint8_t *>(chosen, WHAT) : nullptr;
    if (what && other<PART>(what, WHAT_PART)) {
        higher();
        const auto last = [self] { return in<int32_t>(self, HEADS_MANY) - 1; };
        head_put(last());
        y = kept((Exact)y - ROW);
        const uint8_t is_open = head(last())[IS_OPEN];
        self[IS_OPEN_NOW] = is_open;
        if (is_open)
            for (int32_t i = 0; i < in<int32_t>(self, PARTS_MANY); i++) item_put(part(i));
        lower();
    }
    of(0x9ab8b0, self);
    in<float>(self, HIGH_ALL) = kept((Exact)top - bottom);
    {
        void *const its = list();
        const Exact up = (Exact)in<float>(its, Y1) - 230, left = (Exact)in<float>(its, X1) + 20;
        put(in<void *>(self, BAR), left, up, left + 230, up + 230);
    }
    {
        void *const its = in<void *>(self, BUTTON);
        const Exact left = (wide(self) - wide(its)) - 20;
        put(its, left, 15, wide(its) + left, high(its) + 15);
    }
    void *const beside = in<void *>(self, BUTTON), *const its = in<void *>(self, FIRST_BUTTON);
    const Exact its_wide = wide(beside), left = (wide(self) - (its_wide + its_wide)) - 25;
    put(its, left, 15, wide(its) + left, high(its) + 15);
}

// ---- 0x519ef0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall cameras_passed(uint8_t *self, uint32_t, uint8_t *track, float from, float to, uint32_t speed) {   // those beside the track, which take a car as it goes by
    g_repeats_zzzzzzp++;
    enum : uint32_t { IS_PLACED = 0x250, TIMES = 0x7b8, TIMES_MANY = 0x7b4, KIND = 0x40, ITS_KIND = 0x94, TAKES = 4, BASE = 0x7e0, AHEAD = 0x7f0, UP = 0x800, ASIDE = 0x810, STARTS = 0x1c0, POINTS = 0x84, IS_ON = 0x10edbc0, IS_ON_TOO = 0x10edbc8 };
    enum : uint32_t { ITS_NAME = 0x48, IS_WORKING = 0x544 };
    constexpr float PART = 0.150000006f, AWAY = 3;
    if (!track) return;
    uint8_t *const kind = ask<uint8_t *>(track + KIND, ITS_KIND);
    if (!kind || in(kind, 0x10) != TAKES || !self[IS_PLACED] || from < 0 || !at(IS_ON) || !at(IS_ON_TOO) || in<int32_t>(self, TIMES_MANY) <= 0) return;
    void *const line = of<void *>(0x5d4930, of<void *>(0x5c0040, track));
    const float middle = kept(of<Exact>(0x5bd740, track) * PART + in<float>(track, STARTS));
    for (int32_t i = 0; i < in<int32_t>(self, TIMES_MANY); i++) {
        void *const seat = tell<void *>(0x518390, self, i), *const rider = seat ? of<void *>(0x4d1840, seat) : nullptr;
        uint8_t *const camera = rider ? of<uint8_t *>(0x4712b0, rider) : nullptr;
        if (!camera) continue;
        struct Named : Text {
            explicit Named(void *of_what) { ask(of_what, 0, (Text *)this); }
        } const name(camera + ITS_NAME);
        if (!camera[IS_WORKING]) continue;
        const float after = in<const float *>(self, TIMES)[i];
        const float till = kept((Exact)to + after), since = kept((Exact)after + from);
        if (!((uint8_t(__stdcall *)(float, float, uint32_t, float))0x59a1e0)(since, till, speed, middle)) continue;
        const auto points = [track] { return in<uint8_t *>(design_of(track), POINTS) + 8; };
        const auto point = [&](const char *its_name) {
            const Text said(wide_text(its_name));
            return ask<int32_t>(points(), 0, &said);
        };
        const int32_t first = point("camera01"), second = point("camera02");
        struct Spot { Place its; uint32_t none; };
        const auto spot = [&](int32_t which, bool is_before) {
            Spot at_there = {{0, 0, 0}, NO_NUMBER};
            if (which >= 0) {
                Matrix room;
                const Matrix &pose = *ask<const Matrix *>(points(), 8, &room, which);
                memcpy(&at_there.its.x, &pose.all[12], sizeof(float));
                at_there.its.y = kept(pose[13]), at_there.its.z = kept(pose[14]);
                return at_there;
            }
            const Place &base = in<Place>(self, BASE), &ahead = in<Place>(self, AHEAD), &up = in<Place>(self, UP), &aside = in<Place>(self, ASIDE);
            const Exact twice_z = (Exact)up.z + up.z;
            const float twice_y = kept((Exact)up.y + up.y), twice_x = kept((Exact)up.x + up.x);
            const Exact ahead_z = (Exact)ahead.z * AWAY, ahead_y = (Exact)ahead.y * AWAY;
            const float ahead_x = kept((Exact)ahead.x * AWAY), aside_x = kept((Exact)aside.x * AWAY);
            const float z = kept((Exact)aside.z * AWAY + base.z), x = kept((Exact)aside_x + base.x);
            const Exact y = (Exact)aside.y * AWAY + base.y;
            const float along_z = kept(is_before ? z - ahead_z : ahead_z + z), along_y = kept(is_before ? y - ahead_y : y + ahead_y), along_x = kept(is_before ? (Exact)x - ahead_x : (Exact)x + ahead_x);
            at_there.its = {kept((Exact)along_x - twice_x), kept((Exact)along_y - twice_y), kept((Exact)along_z - twice_z)};
            return at_there;
        };
        const Spot one = spot(first, true), other_one = spot(second, false);
        void *const taker = called<void *>(0x512410);
        tell(0x5124b0, taker, &one, &other_one, i, self, camera, line);
    }
}

// ---- 0x7af0a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall camera_follows(uint8_t *self, uint32_t) {   // behind what it looks at, as far as it was moved off; never under the ground
    g_repeats_zzzzzzp++;
    enum : uint32_t { ITS = 0x3c, PART = 0x1309020, NOTHING_TO_SEE = 8, MAY_TILT = 0x24, ROUND = 0x28, TILT = 0x2c, AWAY = 0x30, CAMERA = 0x5c, MODE = 0x210, POSE = 0x50, HOLES = 0x13ce668, HEIGHTS = 0x7c };
    constexpr float OVER = 2.5f, FROM_BEHIND = 2.3561945f, FROM_ABOVE = 0.565486729f;
    uint8_t *const its = other<PART>(self, ITS);
    if (!its) {
        ask(self + NOTHING_TO_SEE, 0x18, 1u);
        return;
    }
    const Matrix &pose = in<Matrix>(its, POSE);
    const float x = pose[12], y = kept((Exact)pose[13] + OVER), z = pose[14];
    Turn turn = turn_in(pose);
    const float round = in<float>(self, ROUND), tilt = in<float>(self, TILT), away_by = in<float>(self, AWAY);
    Place eye = {x, y, z};
    const auto stand_off = [&](Exact away) {
        const Place from = eye;
        const Place &ahead = turn.row(2);
        const Exact off_x = (Exact)ahead.x * away;
        const float off_y = kept((Exact)ahead.y * away), off_z = kept((Exact)ahead.z * away);
        eye = {kept((Exact)eye.x - off_x), kept((Exact)eye.y - off_y), kept((Exact)eye.z - off_z)};
        void *const land = called<void *>(0x40a090);
        const float ground = kept(tell<Exact>(0x8f6760, in<void *>(land, HEIGHTS), eye.x, eye.z, 0u) + HALF);
        if (!(eye.y < ground)) return;
        const float twice_y = kept((Exact)ahead.y + ahead.y), twice_z = kept((Exact)ahead.z + ahead.z);
        const Place behind = {kept((Exact)eye.x - ((Exact)ahead.x + ahead.x)), kept(((Exact)eye.y - HALF) - twice_y), kept((Exact)eye.z - twice_z)};
        if (tell<uint8_t>(0xafaed0, at<void *>(HOLES), &eye)) return;
        if (tell<uint8_t>(0xafaed0, at<void *>(HOLES), &behind)) {
            eye = behind;
            return;
        }
        const float to_x = kept((Exact)from.x - eye.x);
        eye.y = ground;
        const Place to = {to_x, kept((Exact)from.y - eye.y), kept((Exact)from.z - eye.z)};
        turn.square(&to, turn.rows[1]);
        turn.times = 0;
    };
    if (in(self, MODE) == 1) {
        eye.y = kept((Exact)y - 1);
        tell(0xbeddc0, &turn, kept((Exact)round + FROM_BEHIND));
        turn.counted();
        tell(0xbedd30, &turn, kept((Exact)tilt + FROM_ABOVE));
        turn.counted();
        stand_off((Exact)away_by * away_by + 2);
    } else {
        if (self[MAY_TILT]) {
            const Place up = turn.row(1);
            tell(0xbedd30, &turn, -tilt);
            turn.counted();
            const Exact share = round / (root(((Exact)up.x * up.x + (Exact)up.z * up.z) + (Exact)up.y * up.y) + 1.17549435e-38f);
            const float round_x = kept(up.x * share), round_y = kept(up.y * share);
            const Exact round_z = share * up.z;
            const Exact exact_angle = root((round_z * round_z + (Exact)round_x * round_x) + (Exact)round_y * round_y);
            const float angle = kept(exact_angle);
            if (exact_angle > 9.99999968e-21f) {
                const Exact one = 1.0f / (Exact)angle;
                const Place axis = {kept(round_x * one), kept(round_y * one), kept(round_z * one)};
                const float its_sine = kept(sine(angle)), its_cosine = kept(cosine(angle));
                for (auto &row : turn.rows) tell(0xbfb1c0, row, &axis, its_sine, its_cosine);
            }
            turn.counted();
        }
        stand_off(kept((Exact)away_by * away_by));
    }
    camera_put(self + CAMERA, (const Bits &)eye);
    camera_turned(self + CAMERA, turn);
}

// ---- 0x7491e0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall figure_drawn(uint8_t *self) {   // a guest that is being made, as it is turned, and what it has in its hand
    g_repeats_zzzzzzp++;
    enum : uint32_t { IS_LEFT = 0xf0, FIGURE = 0xf8, VIEW = 0x100, MESHES = 0x2b0, MESH = 0xd94, SIZES = 0xda0, MESH_SIZE = 0x1c, ITS_MESH = 0x14, WHICH = 0xde4, TIME = 0xde8, ROUND = 0xdf4, TILT = 0xdf8, COLOURS = 0xdfc, FACE = 0xe10, ALPHA = 0xe40, TEXTURE = 0xe44, IS_WHOLE = 0xe49, WHOLES = 0xe68 };
    enum : uint32_t { HOLDS = 0xee4, PIECES = 0xee8, PIECES_MANY = 0xeec, IS_ALL = 0xef0, SCREEN_LOOK = 0x13d0e34, PARTS_MANY = 5, COLOURS_MANY = 6 };
    constexpr float ALL_ROUND = 6.28318548f;
    if (!in(self, FIGURE)) return;
    void *const device = at<void *>(SCREEN);
    Matrix turned = UNMOVED;
    tell(0xc208c0, &turned, kept((Exact)in<float>(self, ROUND) * ALL_ROUND));
    tell(0xc20680, &turned, kept((Exact)in<float>(self, TILT) * ALL_ROUND));
    const auto figure = [self] { return in<uint8_t *>(self, FIGURE); };
    const auto is_all = [self] { return (uint32_t)self[IS_ALL]; };
    const auto mesh = [self](uint32_t k) { return in<void *>(self, WHOLES + k * MESH_SIZE); };
    const auto part = [self](uint32_t k) {
        uint8_t *const list = self + MESH + k * 0x10;
        return in<void *>(in<uint8_t *>(list, 0) + in(list, SIZES - MESH) * MESH_SIZE, ITS_MESH);
    };
    const auto goes = [self] { return in(self, MESHES + in(self, WHICH) * 8); };
    if (void *const its = self[IS_WHOLE] ? mesh(0) : part(0)) {
        tell(0x7bed80, its, self + FACE);
        tell(0x7bedb0, its, self + FACE, &turned, goes(), in(self, TIME), is_all());
    }
    ask(device, 0x38);
    const Matrix world = UNMOVED;
    ask(device, 0xb8, 0u, &world);
    const auto viewed = [&] {
        Matrix room;
        ask(device, 0xb8, 1u, tell<const void *>(0xcd78a0, self + VIEW, &room));
    };
    viewed();
    struct { uint32_t kind, how; float colour[3][4]; uint32_t unknown38[6]; uint32_t from[3]; uint32_t unknown5c; float farthest; uint32_t unknown64[7]; } light;
    static_assert(offsetof(decltype(light), from) == 0x50 && offsetof(decltype(light), farthest) == 0x60);
    of(0x4548d0, &light);
    light.kind = 3, light.how = 1;
    enum : uint32_t { GREY = 0xff7f7f7f };
    tell(0x454850, light.colour[2], (uint32_t)GREY);
    tell(0x454850, light.colour[0], (uint32_t)GREY);
    light.from[0] = 0, light.from[1] = 0xbf34fdf4, light.from[2] = 0x3f34fdf4;
    light.farthest = 1000000;
    ask(device, 0x88, 0u, &light);
    ask(device, 0x8c, 0u, 1u);
    const uint32_t lights = ask(device, 0x14, 1u);
    for (uint32_t k = 1; k < lights; k++) ask(device, 0x8c, k, 0u);
    ask(device, 0xac, in(self, TEXTURE), at(SCREEN_LOOK));
    ask(device, 0x44, in(self, ALPHA));
    for (uint32_t k = 0; k < COLOURS_MANY; k++) self[COLOURS + k] = figure()[0x34 + k * 4];
    const uint32_t which = self[IS_ALL] ? 0x19 : 7;
    for (uint32_t k = 0; k < PARTS_MANY; k++) {
        if (!(which >> k & 1)) continue;
        const uint8_t none[PARTS_MANY] = {};
        uint8_t *const face = k ? nullptr : self + FACE;
        const bool is_whole = self[IS_WHOLE];
        tell(0x7c0240, is_whole ? mesh(k) : part(k), goes(), in(self, TIME), &turned, in(figure(), 0x20 + k * 4), is_whole ? none : self + COLOURS, 0u, face, is_all());
    }
    ask(device, 0x38);
    uint8_t *const holds = in<uint8_t *>(self, HOLDS);
    if (!holds || self[IS_WHOLE]) return;
    enum Held : uint32_t { IN_ONE = 2, IN_BOTH = 8, ON_IT = 0x10 };
    const uint32_t how = in(in<void *>(holds, 0xbc), 0x30);
    if (!(how & (IN_ONE | IN_BOTH | ON_IT))) return;
    Matrix hand = UNMOVED;
    tell(0x749810, self, &hand, how & IN_BOTH ? 2u : how & IN_ONE ? (uint32_t)(in(self, IS_LEFT) == 0) : 3u, &turned);
    ask(device, 0xb8, 0u, &hand);
    viewed();
    for (int32_t i = 0; i < in<int32_t>(self, PIECES_MANY); i++) {
        void **const piece = in<void ***>(self, PIECES)[i];
        const uint32_t texture = of(0xcc1c60, *(void **)piece[1]);
        ask(device, 0xac, texture, at(SCREEN_LOOK));
        of(0xccbbf0, *in<void ***>(self, PIECES)[i]);
    }
    ask(device, 0x38);
}

// ---- 0x56fb20 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall cars_go_on(uint8_t *self, const uint32_t *step, uint8_t *sum) {   // each by its own state: on a line, thrown off, or as the train goes
    g_repeats_zzzzzzp++;
    enum : uint32_t { ITS_RIDE = 0x44, STATE = 0x60, WHERE = 0x68, LENGTH = 0x6c, SPEED = 0x70, IS_BACKWARDS = 0xb8, CARS = 0xc0, CARS_MANY = 0xc4, THROWN_FROM = 0x130, THROWN_TURN = 0x140, THROWN_WAY = 0x180, NO_CAR = 0x194, IS_THROWN = 0x198, THROWN_FOR = 0x19c, HAS_CURVE = 0x1c0, HAS_SHARE = 0x20c, SHARE = 0x210 };
    enum : uint32_t { CAR_KIND = 0x164, CAR_LONG = 0x190, CAR_HEAVY = 0x194, CAR_PLACE = 0x1b0, CAR_TURN = 0x1c0, CAR_IS_PLACED = 0x250, CAR_PARTS = 0x314, CAR_DOES = 0x384, CAR_HAS_FRONT = 0x744, CAR_BACK = 0x74c, CAR_FRONT = 0x754, CAR_IS_LAST = 0xe0 };
    enum : uint32_t { RIDE_STATE = 0x70, RIDE_DESIGN = 0x6f4, CAR_PART = 0x12f50d4, COUNTS = 0x134297c, LAUNCHES = 0x80, BECOMES = 0x34, GOES_ON = 0x1c, IS_AWAY = 0x1c1, A_LINK = 5, TRACK_LONG = 5 };
    enum Does : uint32_t { ON_LINE = 6, IS_OFF, IS_LAUNCHED = 0x10 };
    enum State : uint32_t { LAUNCHED = 0x2d, FLIES, FLIES_ON, FALLS, LIES, WAITS = 0x44 };
    const auto car_at = [self](int32_t i) { return tell<uint8_t *>(0x561240, self, i); };
    const auto many = [self] { return in<int32_t>(self, CARS_MANY); };
    const float all_long = *(const float *)&step[TRACK_LONG];
    float place;
    if (self[IS_BACKWARDS]) {
        const Exact ends = (Exact)in<float>(self, WHERE) - in<float>(self, LENGTH);
        uint8_t *const last = car_at(many() - 1);
        Exact off = 0;
        if (last[CAR_HAS_FRONT]) {
            const Exact front = -(Exact)in<float>(last, CAR_FRONT);
            if (front > in<float>(last, CAR_LONG)) off = front - in<float>(last, CAR_LONG);
        }
        place = kept(off + ends);
    } else {
        const Exact starts = in<float>(self, WHERE);
        uint8_t *const first = car_at(0);
        const float back = in<float>(first, CAR_BACK);
        place = kept(starts - (back > 0 ? back : 0.0f));
    }
    if (place < 0) place = kept((Exact)place + all_long);
    for (int32_t i = 0; i < many(); i++) {
        uint8_t *const car = car_at(i);
        const bool is_first = i == 0, is_last = i == many() - 1;
        const uint32_t does = in(car, CAR_DOES);
        if (does == ON_LINE) {
            if (in(self, STATE) != LAUNCHED) {
                enum : uint8_t { QUIET = 0x13 };
                uint8_t *const ride = other<RIDE>(self, ITS_RIDE);
                if (in(ride, RIDE_STATE) == 2 && *of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, in<void *>(ride, RIDE_DESIGN))) != QUIET) in(at(COUNTS) ? at<void *>(COUNTS) : called<void *>(0xa5de40), LAUNCHES)++;
            }
            ask(self, BECOMES, (uint32_t)LAUNCHED);
            ask(car, GOES_ON, step[0]);
            const auto part = [car](int32_t n) { return tell<uint8_t *>(0x510d90, car, n); };
            for (int32_t n = 0; n < in<int32_t>(car, CAR_PARTS); n++)
                if (part(n) && !part(n)[IS_AWAY]) ask(part(n), GOES_ON, step[0]);
            tell(0x513a60, car, step[0], HALF);
            const auto beside = [&](int32_t which) {   // a link goes with it
                const auto its = [self, which] { return other<CAR_PART>(in<uint8_t *>(self, CARS), which * sizeof(Reference)); };
                if (in(its(), CAR_KIND) == A_LINK && in(its(), CAR_DOES) != ON_LINE) tell(0x525a50, its(), (uint32_t)ON_LINE);
            };
            if (i > 0) beside(i - 1);
            if (i + 1 < many()) beside(i + 1);
            tell(0x5240b0, car, step[0], in(self, SPEED), 0u);
        } else if (does == IS_OFF) {
            const uint32_t state = in(self, STATE);
            if (!((state >= FLIES && state <= LIES) || state == WAITS)) {
                Bits &from = in<Bits>(self, THROWN_FROM);
                from = car[CAR_IS_PLACED] ? in<Bits>(car, CAR_PLACE) : Bits{0, 0, 0};
                Turn &turn = in<Turn>(self, THROWN_TURN);
                const auto put_as = [&turn](const Turn &its) {
                    for (uint32_t r = 0; r < 3; r++) *(Bits *)turn.rows[r] = *(const Bits *)its.rows[r];
                    turn.times = its.times;
                };
                if (car[CAR_IS_PLACED]) put_as(in<Turn>(car, CAR_TURN));
                else {
                    Turn upright = UNTURNED;
                    upright.square(upright.rows[2], upright.rows[1]);
                    upright.times = 0;
                    put_as(upright);
                }
                const Place &aside = turn.row(0);   // upright, as it goes aside from there
                const Exact none = (Exact)aside.y * 0.0f;
                const Place up = {0, 1, 0};
                const float ahead_x = kept(none - aside.z), ahead_y = kept((Exact)aside.z * 0.0f - (Exact)aside.x * 0.0f), ahead_z = kept((Exact)aside.x - none);
                const Place ahead = {ahead_x, ahead_y, ahead_z};
                turn.square(&ahead, &up);
                turn.times = 0;
                in<Bits>(self, THROWN_WAY) = {0, 0, 0};
                in<uint16_t>(self, NO_CAR) = 0xffff;
                self[IS_THROWN] = 1;
                in<Bits>(self, THROWN_FOR) = {0, 0, 0};
                ask(self, BECOMES, (uint32_t)FLIES);
                tell(0x526c40, car, step[0], &from, &turn, in(self, SPEED), in(self, THROWN_FOR), in(self, THROWN_FOR + 4));
            }
        } else if (does == IS_LAUNCHED) tell(0x5112f0, car, step[0]);
        else {
            if (self[IS_BACKWARDS]) {
                const Exact exact = (Exact)place + in<float>(car, CAR_LONG);
                place = kept(exact);
                if (exact >= *(const float *)&step[TRACK_LONG]) place = kept((Exact)place - *(const float *)&step[TRACK_LONG]);
            }
            const float share = kept(self[HAS_CURVE] ? of<Exact>(0x576ac0, self + HAS_CURVE) : self[HAS_SHARE] ? (Exact)in<float>(self, SHARE) : (Exact)HALF);
            float pulls, holds;
            uint32_t how = 0;
            tell(0x5274b0, car, step[0], place, (uint32_t)self[IS_BACKWARDS], in(self, SPEED), share, &pulls, &holds, &how);
            enum : uint32_t { PULLS = 0xc, HEAVY = 0x10, HOLDS = 0x14 };
            in<float>(sum, HEAVY) = kept((Exact)in<float>(car, CAR_HEAVY) + in<float>(sum, HEAVY));
            in<float>(sum, PULLS) = kept((Exact)pulls + in<float>(sum, PULLS));
            in<float>(sum, HOLDS) = kept((Exact)holds + in<float>(sum, HOLDS));
            tell(0x568b80, self, step, sum, how, (uint32_t)is_first, (uint32_t)is_last, car);
        }
        if (!self[IS_BACKWARDS]) {
            const Exact exact = (Exact)place - in<float>(car, CAR_LONG);
            place = kept(exact);
            if (exact < 0) place = kept((Exact)place + *(const float *)&step[TRACK_LONG]);
        }
        if (in(car, CAR_DOES) == ON_LINE && in(car, CAR_IS_LAST) == 3) in(sum, 0)++;
        if (in(car, CAR_DOES) == IS_LAUNCHED) ask(self, BECOMES, (uint32_t)WAITS);
    }
}

// ---- 0x56a660 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall way_looked_for(uint8_t *self, uint32_t, void *places) {   // to the end of its track, or to one of four places at random
    g_repeats_zzzzzzp++;
    enum : uint32_t { RIDE_OF = 0x44, STATE = 0x60, SINCE = 0x64, SPEED = 0x6c, PLACE = 0x130, OVER = 0x140, SLOWER = 0x180, AHEAD = 0x160, ITS_WAY = 0x18c, WAY_LONG = 0x192, ALONG = 0x194, IS_NEW = 0x198, FOUND = 0x1b0, TRIED = 0x228, LIMITS = 0x29c };
    enum : uint32_t { RIDE_KIND = 0x38c, BY_BOAT = 0xc, BECOMES = 0x34, WAYS = 0x1309e20, ENDS_AT = 0x748 };
    enum State : uint32_t { GOES = 0x2e, COMES_BACK };
    constexpr float EACH = 0.100000001f, TILES = 8;
    uint8_t *const grid = grid_there();
    in(self, SLOWER) = 0;
    const auto ride = [self] { return other<RIDE>(self, RIDE_OF); };
    const auto by_boat = [&] { return in(ride(), RIDE_KIND) == BY_BOAT; };
    if (!by_boat() && in<float>(self, SINCE) > 40) {
        in(self, TRIED) = ~0u;
        if (of<uint8_t>(0x56a530, self)) ask(self, BECOMES, (uint32_t)COMES_BACK);
    }
    const auto cell_at = [grid](float x, float z) {
        Cell its;
        tell(0x8bcc90, grid, x, z, &its.x, &its.z);
        return its;
    };
    const Place &here = in<Place>(self, PLACE), &way = in<Place>(self, AHEAD);
    Cell from = cell_at(here.x, here.z);
    const uint8_t faces = facing(&way);
    uint8_t faces_there = 0xff;
    const auto track = [self] { return of<void *>(0x564420, self); };
    const auto pose_of = [](void *of_what, Matrix &room, uint32_t end) -> const Matrix & { return *tell<const Matrix *>(0x5c07f0, of_what, &room, end); };
    Matrix room;
    Place goal = {0, 0, 0}, middle = {0, 0, 0}, beside = {0, 0, 0};
    float spot[4];
    if (in(self, STATE) == COMES_BACK) {
        void *const station = of<void *>(0x5d4fd0, track());
        const Exact exact_along = (Exact)in<float>(tell<void *>(0x561240, self, 0u), ENDS_AT) + in<float>(self, SPEED);
        float along = kept(exact_along);
        if (exact_along < 0) along = 0;
        tell(0x5da220, track(), along, 0u, self + FOUND, 0u, 0u, HALF, 0u, 0u, 0u, 0u, 0u);
        *(Bits *)&goal = *tell<const Bits *>(0x5beb30, station, spot, 0u);
        if (by_boat()) {
            const Matrix &its = pose_of(of<void *>(0x5d5030, track()), room, 0);
            const float back_x = kept(-(Exact)its[8]), back_y = kept(-(Exact)its[9]), back_z = kept(-(Exact)its[10]);
            const Place back = {back_x, back_y, back_z};
            faces_there = facing(&back);
        }
        {
            const Matrix &its = pose_of(station, room, 0);
            goal = {kept(((Exact)its[8] + its[8]) + goal.x), kept((Exact)goal.y + ((Exact)its[9] + its[9])), kept((Exact)goal.z + ((Exact)its[10] + its[10]))};
        }
        if (by_boat()) {
            const Matrix &its = pose_of(station, room, 0);
            const Exact aside_x = its[0], aside_z = its[2];
            middle = goal;
            beside.x = kept(goal.x - aside_x), beside.z = kept(goal.z - aside_z);
            goal.x = kept(aside_x + goal.x), goal.z = kept(aside_z + goal.z);
            const float to_z = kept((Exact)middle.z - here.z);
            const Exact to_x = (Exact)middle.x - here.x;
            const float length = kept(root(to_x * to_x + (Exact)to_z * to_z));
            Exact x = to_x, y = 0, z = 1;
            if (length != 0) {
                const Exact exact_inverse = 1.0f / (Exact)length;
                const float inverse = kept(exact_inverse);
                x = to_x * exact_inverse, y = (Exact)inverse * 0.0f, z = (Exact)inverse * to_z;
            }
            const Place &over = in<Place>(self, OVER);
            const Exact share = (z * over.z + y * over.y) + x * over.x;
            const float aside_by = kept(share * over.x);
            const float off_z = kept(share * over.z * EACH + here.z);
            const Exact off_x = (Exact)aside_by * EACH + here.x, speed = in<float>(self, SPEED);
            const float ahead_z = kept(speed * way.z), from_x = kept(speed * way.x + off_x);
            from = cell_at(from_x, kept((Exact)ahead_z + off_z));
        }
    } else if (self[IS_NEW]) {
        self[IS_NEW] = 0;
        void *const its_track = of<void *>(0x5d5030, track());
        const Matrix &its = pose_of(its_track, room, 1);
        const float off_z = kept((Exact)its[10] * TILES), off_x = kept((Exact)its[8] * TILES);
        const Place &end = *tell<const Place *>(0x5beb30, its_track, spot, 1u);
        const Exact z = (Exact)off_z + end.z;
        goal.x = kept((Exact)off_x + end.x);
        goal.z = kept(z);
    } else {
        for (uint32_t tries = 0; tries < 4; tries++) {
            enum : uint32_t { HEIGHT = 0x30 };
            const uint8_t *const found = of<const uint8_t *>(0x90f5a0, places);
            if (!found) return;
            const float height = in<float>(places, HEIGHT);
            goal.x = kept((Exact)found[0] * in<float>(grid, WIDE) + in<float>(grid, LEFT));
            goal.z = kept((Exact)found[1] * in<float>(grid, DEEP) + in<float>(grid, FRONT));
            const Exact to_z = (Exact)goal.z - here.z, to_x = (Exact)goal.x - here.x;
            const float to_y = kept((Exact)height - here.y);
            const Exact length = root((to_x * to_x + (Exact)to_y * to_y) + to_z * to_z);
            Exact x = 0, y = 0, z = 1;
            if (length != 0) {
                const Exact inverse = 1.0f / length;
                z = kept(inverse * to_z), y = kept(to_y * inverse), x = inverse * to_x;
            }
            if ((z * way.z + y * way.y) + x * way.x > -0.100000001f) break;
        }
    }
    const auto limit = [self] {
        const int32_t *const limits = in<const int32_t *>(self, LIMITS);
        return kept(limits[0] == -1 && limits[0xbc / 4] >= 3 ? *(const float *)&limits[0xe4 / 4] : 1.0f);
    };
    struct Asked {
        Cell from; uint16_t unused02;
        Cell to; uint16_t unused06;
        uint8_t kind, faces, faces_there, unused0b;
        uint16_t any_of, unused0e;
        void *places;
        float limit;
    };
    static_assert(sizeof(Asked) == 0x18);
    const auto asked_to = [&](Cell to) { return Asked{from, 0, to, 0, 4, faces, faces_there, 0, 0xffff, 0, places, limit()}; };
    const Asked asked = asked_to(cell_at(goal.x, goal.z));
    const float much = by_boat() ? 1.0f : EACH;
    const auto finder = [] {
        if (!at(WAYS)) {
            void *const room = memory(0x10);
            void *const made = room ? of<void *>(0x7e6ea0, room) : nullptr;
            at<void *>(WAYS) = made;
        }
        return at<void *>(WAYS);
    };
    const auto found = [&](const Asked &its, void *to) { return tell<uint8_t>(0x7e8ca0, finder(), &its, to, 1u, much, HALF) != 0; };
    if (!found(asked, self + ITS_WAY)) {
        if (in(self, STATE) == COMES_BACK) of(0x5a92f0, ride());
        in<uint16_t>(self, ALONG) = 0xffff;
        ask(self, BECOMES, (uint32_t)GOES);
        return;
    }
    in<uint16_t>(self, ALONG) = 0;
    if (!by_boat()) return;
    const Asked otherwise = asked_to(cell_at(beside.x, beside.z));   // from the other side it may be nearer
    const Way its;
    if (found(otherwise, (void *)&its) && (int16_t)its.length() < in<int16_t>(self, WAY_LONG)) tell(0x7e5190, self + ITS_WAY, &its);
    uint8_t *const last = in<uint8_t *>(self, ITS_WAY) + in<int16_t>(self, WAY_LONG) * 0x10 - 0x10;
    *(Bits *)last = (const Bits &)middle;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x5027d0[] = {0x6a, 0xff, 0x68, 0x82, 0x8f, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZP::TabsMade", 0x5027d0, first_0x5027d0, (&tabs_made), &g_repeats_zzzzzzp);
static const uint8_t first_0x6ee3b0[] = {0x6a, 0xff, 0x68, 0x25, 0x70, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZP::ScenarioPageLaid", 0x6ee3b0, first_0x6ee3b0, (&scenario_page_laid), &g_repeats_zzzzzzp);
static const uint8_t first_0x75fa30[] = {0x8b, 0x44, 0x24, 0x10, 0x83, 0xec, 0x10, 0x53, 0x55, 0x56, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("RepeatsZZZZZZP::WouldDo", 0x75fa30, first_0x75fa30, (&would_do), &g_repeats_zzzzzzp);
static const uint8_t first_0x763f80[] = {0x6a, 0xff, 0x68, 0xf0, 0x09, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZP::AtTheStall", 0x763f80, first_0x763f80, (&at_the_stall), &g_repeats_zzzzzzp);
static const uint8_t first_0x9ad530[] = {0x6a, 0xff, 0x68, 0x9c, 0x19, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZP::ChallengesLaid", 0x9ad530, first_0x9ad530, (&challenges_laid), &g_repeats_zzzzzzp);
static const uint8_t first_0x519ef0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x9d, 0x9d, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZP::CamerasPassed", 0x519ef0, first_0x519ef0, (&cameras_passed), &g_repeats_zzzzzzp);
static const uint8_t first_0x7af0a0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZP::CameraFollows", 0x7af0a0, first_0x7af0a0, (&camera_follows), &g_repeats_zzzzzzp);
static const uint8_t first_0x7491e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x94, 0x01, 0x00, 0x00, 0xa1, 0x34};
REWRITE("RepeatsZZZZZZP::FigureDrawn", 0x7491e0, first_0x7491e0, (&figure_drawn), &g_repeats_zzzzzzp);
static const uint8_t first_0x56fb20[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x84, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZP::CarsGoOn", 0x56fb20, first_0x56fb20, (&cars_go_on), &g_repeats_zzzzzzp);
static const uint8_t first_0x56a660[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x95, 0xf2, 0xe1, 0x00, 0x64};
REWRITE("RepeatsZZZZZZP::WayLookedFor", 0x56a660, first_0x56a660, (&way_looked_for), &g_repeats_zzzzzzp);
