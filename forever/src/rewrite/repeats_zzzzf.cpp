// More functions that ask what a thing refers to: things made whole, with their sounds, pictures and libraries; what is looked at next, a pool taken away tile by
// tile, movements and stubs that are missing said, a ride chosen by someone who can get to it.
#include "libraries.h"
#include "referred.h"

namespace {

volatile long g_repeats_zzzzf;

enum : uint32_t { JOINED = 0x130b540, POOL = 0x13ce3f8, POOL_WHOLE = 0x13ce3d8, WALK = 0x13ce41c, ATTRACTION_RIDE = 0x12f51b4, LISTENER_TABLE = 0xf2694c, LISTENS_TO = 0x10ec9e4, LISTENER_KIND = 0x1400128, PICTURES = 0x13d0e04, TEXTS = 0x1303cfc };

void through_fpu(void *to, const void *from) { *(volatile float *)to = *(const volatile float *)from; }
void said(const Text &message, const Text &title) { ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title); }
void nothing_at(void *self, uint32_t first, uint32_t last) {
    for (uint32_t i = first; i <= last; i += 4) in(self, i) = 0;
}
struct Bits { uint32_t x, y, z; };   // (a place, whatever its numbers are)
uint32_t picture_named(void *all, uint32_t how, const char *name) {
    const Text its(made_by(0xbcfb10, name));
    return tell(how, all, &its.block);
}

// ---- 0x7bcf20 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct StubFile {
    uint32_t unknown[5], name;
    void *library;
};
void __thiscall stub_opened(uint8_t *self, StubFile *stub) {   // a library that has a stub beside it: where its things are looked for
    g_repeats_zzzzf++;
    enum : uint32_t { OWN_PLACE = 0x10, NAMES = 0x4c, NAMES_AT = 0x5c, SHARED = 0x130aae0, TOLD = 0xf7195c, SIZE = 0x38 };
    const char *const name = (const char *)(uintptr_t)(in<uint32_t *>(self, NAMES_AT)[stub->name] + in(self, NAMES) + 2);
    const Text start(name ? wide_text(name) : no_wide_text());
    Text whole, its_stub;
    joined(start.block, &whole.block, "_Main");
    joined(start.block, &its_stub.block, "_Stub");
    {
        const Bytes one(its_stub.block);
        if (!of<uint8_t>(0xbdac20, &one.block)) return;
        const Bytes other(whole.block);
        if (!of<uint8_t>(0xbdac20, &other.block)) return;
    }
    void *const room = memory(SIZE);
    stub->library = room ? of<void *>(0xbdbd90, room) : nullptr;
    {
        const FilesHeld held;
        uint32_t place = 0;
        for (const Text *const path : (const Text *const[]){&whole, &its_stub}) {
            const Bytes its(path->block);
            Source made;
            looks_in(stub->library, place++, source_in(made, its, stub->library));
        }
        looks_in(stub->library, 2, (void *)SHARED);
        looks_in(stub->library, 3, in<void *>(self, OWN_PLACE));
        looks_in_games_own(stub->library, 4);
    }
    if (singleton<uint8_t>(0xbda9b0)) {
        struct { uint32_t table; void *library; } told = {TOLD, stub->library};
        tell(0xbd9a90, stub->library, &told);
    } else {
        deleted(stub->library);
        stub->library = nullptr;
    }
}

// ---- 0x8167e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Joint {   // a corner of a thing, and what is joined to it there
    uint32_t reference[7], which;
};
struct Joining {   // (what it refers to is let go of here)
    uint32_t one[7], unknown;
    Joint *all;
    uint32_t other[7], unknown2;
    int32_t corner;
};
static_assert(sizeof(Joining) == 0x48);
void __thiscall joints_counted(uint8_t *self, Joining its) {   // the next corner's, if nothing is in its way
    g_repeats_zzzzf++;
    struct Counted { uint32_t reference[7], many[4]; };
    enum : uint32_t { ALL = 0x70, MANY = 0x74 };
    const int32_t next = (its.corner + 1) % 4;
    Joint *const joint = &its.all[next];
    if (!tell<uint8_t>(0x8211f0, other<JOINED>(joint, 0), joint->which, next, self, 0u, 0u))
        for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
            uint8_t *const to = other<JOINED>(&in<Counted *>(self, ALL)[i], 0);
            if (to == other<JOINED>(joint, 0)) in<Counted *>(self, ALL)[i].many[joint->which]++;
        }
    forget((uint8_t *)its.one);
    forget((uint8_t *)its.other);
}

// ---- 0x986990 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall bubbles_made(uint8_t *self, uint8_t *maker) {   // those under water, three kinds of them, in eight groups
    g_repeats_zzzzf++;
    enum : uint32_t { LISTENS = 4, KINDS = 0x10, GROUPS = 0xb0, GROUP = 0x330, STARTS = 0x3d0, PICTURE = 0x1a38, PICTURE_SIZE = 0x1a3c };
    in(self, 0) = LISTENER_TABLE;
    tell(0xcd2b30, self + LISTENS, at(LISTENS_TO));
    in(self, 0) = 0xf7fc18;
    in(self, LISTENS) = 0xf7fc10;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + KINDS, 0x30, 3, 0x985e90, 0x985eb0);
    in(self, 0xa0) = picture_named(at<void *>(PICTURES), 0xbdf160, "WaterBlobAlpha");
    in(self, 0xa4) = picture_named(at<void *>(PICTURES), 0xbdf160, "WaterBlobAlphaAdditive");
    for (uint32_t i = 0; i < 8; i++) of(0x985fe0, self + GROUPS + i * GROUP);
    in(self, 0x1a30) = 0;
    in<float>(self, 0x1a34) = 32;
    self[0x1a4c] = 0;
    ::made_known(maker, 0x1341318, LISTENER_KIND, LISTENS);
    const Text name(wide_text("Bubble0"));
    Found bubble;
    {
        const Bytes its_name(name.block);
        Source from;
        tell(0x9868d0, &bubble, &its_name.block, tell(0x8fc950, singleton(0x477680), &from), 1u);
    }
    tell(0xbe7450, self + PICTURE_SIZE, *in<uint32_t *>(bubble.its, 4));
    in(self, PICTURE) = in(bubble.its, 8);
    const auto kind = [self](uint32_t which, float size, float grows, float speed, float lasts, uint32_t many) { tell(0x986750, self + KINDS + which * 0x30, size, grows, speed, lasts, many); };
    kind(0, 8, 0.3f, 0.04f, 2, 250);
    kind(1, 16, 0.3f, 4, 0.25f, 50);
    kind(2, 16, 0.4f, 0.035f, 2, 0);
    for (uint32_t i = 0; i < 8; i++) in<float>(self, STARTS + i * GROUP) = (float)(((Exact(__cdecl *)())0x475180)() * *(const float *)0xf275f4);
    return self;
}

// ---- 0xabbc00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall pool_tile_sold(uint8_t *self) {   // it, or only what has been made of it; what is around it is drawn anew
    g_repeats_zzzzf++;
    enum : uint32_t { MADE_OF = 0x120, DEPTH = 0x124, X = 0x128, Y = 0x12c, LEVEL = 0x134, ABOVE = 0x138, WHOLE = 0x160, KIND = 0x17c, OWN = 0x284, LISTS = 0x13cdfe4, CHOICE = 0x13cdffc, IS_WHOLE = 0x2c };
    enum What : int32_t { WATER = 1, DEEP = 2, STEPS = 3, SLIDE = 4 };
    const auto level = [](int32_t which) { return tell<void *>(0xa9f090, at<void *>(LISTS), which); };
    const auto around = [](void *all, int32_t x, int32_t y) { tell(0xabf250, all, x - 1, y - 1, x + 1, y + 1); };
    const auto paid_back = [](uint32_t much) { return tell<uint8_t>(0x6bce00, the_park(), much, 0u, 0u, 0u) != 0; };
    const auto shown = [self](uint32_t much) {
        uint32_t where[8];
        of(0x6c34e0, (void *)(uintptr_t)much, tell(0xaae430, self, where));
    };
    const int32_t what = in<int32_t>(self, MADE_OF), depth = in<int32_t>(self, DEPTH);
    if (what >= DEEP && what <= SLIDE) {
        uint8_t *const prices = in<uint8_t *>(other<POOL>(self, KIND), 0xc0);
        uint32_t much = 0;
        if (what == SLIDE) much = in(prices, 0x1a4);
        if (what == DEEP) much = in(prices, 0x1ac) * depth;
        if (what == STEPS) much = depth / 3 * in(prices, 0x1b4) * 3;
        (void)paid_back(much);
        shown(much);
        in(self, MADE_OF) = WATER;
        in(self, 0x130) = 0xf;
        self[0x20c] = 1;
        deleted(in<void *>(self, OWN));
        in(self, OWN) = 0;
        of(0xaaf4e0, self);
        of(0xaaf680, self);
        tell(0xaaf900, self, in(self, X), in(self, Y));
        tell(0xabb3c0, self, 0u, 0u);
        of(0xabaef0, self);
        tell(0xa9ef10, at<void *>(LISTS), in(self, 0x13c));
        in(self, DEPTH) = 0;
        if (what == DEEP && depth > 0)
            if (void *const below = level(in<int32_t>(self, LEVEL) + depth)) around(below, in<int32_t>(self, X), in<int32_t>(self, Y));
        return 0;
    }
    const auto whole = [self] { return other<POOL_WHOLE>(self, WHOLE); };
    if (tell<uint8_t>(0xabc990, whole(), in(self, X), in(self, Y))) return 0;
    const uint32_t much = tell(0xab1020, self, 1u);
    if (!paid_back(much)) {
        of(0x6bdf10, the_park());
        return 0;
    }
    shown(much);
    const int32_t x = in<int32_t>(self, X), y = in<int32_t>(self, Y), its_level = in<int32_t>(self, LEVEL), above = in<int32_t>(self, ABOVE);
    uint8_t *const pool = whole();
    const bool is_chosen = at<void *>(CHOICE) && of<uint8_t *>(0xaa3530, at<void *>(CHOICE)) == self;
    ask(self, 0, 1u);
    uint8_t *const lists = at<uint8_t *>(LISTS);
    lists[IS_WHOLE] = 0;
    around(pool, x, y);
    const auto drawn_anew = [&](int32_t which) {
        if (void *const all = tell<void *>(0xa9f090, lists, which)) around(all, x, y);
    };
    drawn_anew(its_level + 1);
    drawn_anew(its_level + 2);
    if (depth > 2) drawn_anew(its_level + depth);
    for (int32_t i = 1; i <= above; i++) drawn_anew(its_level - i);
    lists[IS_WHOLE] = 1;
    if (is_chosen) of(0xaa52b0, at<void *>(CHOICE));
    return 1;
}

// ---- 0xce24d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Shape {   // one of a model's, by how near it is
    uint32_t unknown[4];
    void *bones, *moves;
    uint32_t unknown18[9];
    int32_t many;
    uint32_t unknown40;
    void ***movements;
};
void __thiscall model_moves(uint8_t *self, int32_t which) {   // made for it once; what is missing is said
    g_repeats_zzzzf++;
    enum : uint32_t { SHAPES = 0x18, IS_WHOLE = 1 << 11 };
    Shape *const shape = in<Shape **>(self, SHAPES)[which];
    if (shape->moves) return;
    const int32_t many = shape->many;
    void **const all = of<void **>(0xcc9050, (void *)(uintptr_t)many);
    const auto complained = [self](const char *form, int32_t number, const char *title) {
        char message[0x400];
        {
            Text name;
            print(message, form, number, letters_of(*of<Block *>(0xbdb590, &name.block, self)));
        }
        const Text its_title(wide_text(title)), words(wide_text(message));
        said(words, its_title);
    };
    for (int32_t i = 0; i < many; i++) {
        all[i] = *shape->movements[i];
        if (!all[i]) complained("Anim %d in '%s'", i, "Missing animation");
    }
    if (!shape->bones) complained("Lod %d in %s", which, "Missing bone shape");
    shape->moves = which && !(in(self, 0) & IS_WHOLE) ? tell<void *>(0xcc96b0, shape->bones, all, many, 0u, 0u) : tell<void *>(0xccb260, shape->bones, all, many);
}

// ---- 0xc1c4b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall glare_made(uint8_t *self, uint32_t) {   // the light around what is bright
    g_repeats_zzzzf++;
    enum : uint32_t { VERTICES = 0x34, CORNERS = 0x38, FACES = 0x30 };
    struct Part { uint8_t what, how, which, unknown; };
    static const Part PARTS[] = {{3, 9, 0, 0}, {1, 5, 0, 0}, {2, 5, 1, 0}, {2, 5, 2, 0}, {2, 5, 3, 0}};
    static const uint32_t COLOURS[] = {0xffff0000, 0xff000000, 0xff00ff00, 0xff000000, 0xff0000ff, 0xff000000};
    static const struct { uint32_t at; const char *name; } EFFECTS[] = {{0x3c, "GE_GlareEffect_ThresholdRamp"}, {0x40, "GE_GlareEffect_ThresholdRampAI"}, {0x44, "GE_GlareEffect_ThresholdMaxRamp_1_1"},
                                                                       {0x4c, "GE_GlareEffect_StreakBlur"}, {0x50, "GE_GlareEffect_KawaseBlur"}, {0x54, "GE_GlareEffect_ApplyGlare"}};
    static const struct { uint32_t at; float is; } AMOUNTS[] = {{0x5c, 0.25f}, {0x60, 0.85f}, {0x6c, 0.5f}, {0x70, 1}, {0x80, 0.9f}, {0x8c, 0.92f}, {0x90, 0.125f}, {0x94, 0.98174775f}};
    static const uint32_t NUMBERS[][2] = {{0, 0xfaffc8}, {4, 1}, {8, 0}, {0xc, 0}, {0x10, 4}, {0x14, 0}, {0x68, 1}, {0x74, 4}, {0x7c, 2}, {0x84, 3}, {0x88, 6}};
    tables_set(self, NUMBERS);
    nothing_at(self, 0x1c, 0x2c);
    for (const uint32_t is_on : (const uint32_t[]){0x58, 0x59, 0x64, 0x78}) self[is_on] = 1;
    for (const auto &one : AMOUNTS) in<float>(self, one.at) = one.is;
    uint32_t parts;
    ((void(__fastcall *)(uint32_t *, const Part *, uint32_t))0xbd95b0)(&parts, PARTS, 5);
    in(self, VERTICES) = ((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec370)(3, 3, parts);
    in(self, CORNERS) = ((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t, float, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, in(self, VERTICES), 0, 2, 0, 0, 0, 0, 0, 0);
    void *const pictures = at<void *>(PICTURES);
    for (const auto &one : EFFECTS) in(self, one.at) = picture_named(pictures, 0xbdf180, one.name);
    in(self, FACES) = ((uint32_t(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t))0xc2f5d0)(2, 1, 1, 0);
    for (uint32_t i = 0; i < 6; i++) {
        struct { uint32_t across, *all; } held;
        ask(in<void *>(self, FACES), 4, &held, i, 0u, 0u, 2u);
        if (!held.all) continue;
        *held.all = COLOURS[i];
        ask(in<void *>(self, FACES), 8);
    }
    return self;
}

// ---- 0x6e3ec0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall sales_said(uint8_t *self, Block *to, uint32_t which) {   // how much the animals have brought in, of how much
    g_repeats_zzzzf++;
    enum : uint32_t { KINDS = 0x7c, KIND = 0x84, ANIMALS = 0x13ceee8, COUNTS = 0xf64c54 };
    if (which > 1) {
        tell(0x6d6ca0, self, to, which - 2);
        return to;
    }
    Text whole;
    {
        const Text gap(wide_text(" "));
        const GameTextRef words(which ? "AnimalSalesProfitCondition_Current2" : "AnimalSalesProfitCondition_Current");
        ((void(__fastcall *)(Block *, const uint16_t *, const Block *))0x442120)(&whole.block, words.chars, &gap.block);
    }
    uint32_t much = (uint32_t)__builtin_llrintl(ask<Exact>(self, 0x68));
    if (which && in<int32_t>(self, KIND) >= 0) {
        struct { uint32_t table, much, kind; } counted = {COUNTS, 0, in<uint32_t *>(self, KINDS)[in<int32_t>(self, KIND)]};
        tell(0xb6c2e0, at<void *>(ANIMALS), &counted);
        much += counted.much;
    }
    Text money;
    ((void(__fastcall *)(Block *, uint32_t, uint32_t))0x6be770)(&money.block, much, 0);
    {
        const Text number(wide_text("#"));
        ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&whole.block, &number.block, &money.block);
    }
    *to = whole.shared();
    return to;
}

// ---- 0x4cf8a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall next_seat_looked_from(uint8_t *self) {   // of the train or the one after, where the seats are as is wanted
    g_repeats_zzzzf++;
    enum : uint32_t { ITS_TRAIN = 0x34, CAR_AT = 0x50, SEAT_AT = 0x54, LOOKS = 0x58, CARS = 0x6b0, KIND = 0x60, SEATS = 0xc4, TRAIN_CLASS = 0xf2cd3c, KEPT = 0x4b52d0 };
    uint8_t *const whole = self - 4;
    if (!of<uint8_t>(0x4cdf90, whole)) return;
    const auto train = [self] { return other<TRAIN>(self, ITS_TRAIN); };
    const auto is_wanted = [self](void *seat) {
        const auto faces = [seat] { return of<int32_t>(0x50e6d0, seat); };
        const int32_t looks = in<int32_t>(self, LOOKS);
        if (!looks) return faces() == 1 || faces() >= 3;
        return looks > 0 && looks <= 2 && faces() >= 2;
    };
    const int32_t first = in<int32_t>(self, CAR_AT);
    uint8_t *const first_train = train();
    for (int32_t i = first;;) {
        if (++i >= in<int32_t>(train(), CARS)) {
            if (void *const next = tell<void *>(0x4cf190, whole, train(), 1u)) kept_anew(self + ITS_TRAIN, TRAIN_CLASS, next, KEPT);
            i = 0;
        }
        if (train() == first_train && i == first) return;
        uint8_t *const car = tell<uint8_t *>(0x5a7300, train(), i);
        if (in(car, KIND) == 0x44 || in(car, KIND) == 0x33) continue;
        if (ask<uint8_t>(train(), 0x13c) && in(car, KIND) == 0x2d) continue;
        for (int32_t seat = 0; seat < in<int32_t>(car, SEATS); seat++) {
            if (!is_wanted(tell<void *>(0x561240, car, seat))) continue;
            void *const now = of<uint8_t>(0x4cdf90, whole) ? tell<void *>(0x561240, of<void *>(0x4ce0e0, whole), in(self, SEAT_AT)) : nullptr;
            ask(now, 0x30, -1, 0u);
            in(self, CAR_AT) = i;
            in(self, SEAT_AT) = seat;
            ask(self, 0x14);
            of(0x503b80, self);
            return;
        }
    }
}

// ---- 0x7bd4a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void *__thiscall stub_thing_found(uint8_t *self, uint32_t *to, uint8_t *asked) {   // in the library that a stub stands for, which is opened now; said when it is not as it was
    g_repeats_zzzzf++;
    enum : uint32_t { STUBS = 0x14, TIMES = 0x48, STUB_AT = 0x54, IS_MISSING = 0x1f, STUB = 0x24, FOUND_CLASS = 0xf719b4 };
    uint8_t *const stub = in<uint8_t *>(self, STUBS) + in(asked, STUB_AT) * STUB;
    const auto name = [asked] { return of<const char *>(0x749b60, asked); };
    if (!in(asked, TIMES) && !stub[IS_MISSING]) tell(0x7bcf20, self, stub);
    void *const library = in<void *>(stub, 0x18);
    Found found;
    tell(0x7bc1b0, &found, name(), library, 1u);
    if (!in(asked, TIMES)) {
        Text why(no_wide_text());
        if (!tell<uint8_t>(0x7bfff0, found.its, &why.block)) {
            char message[0x1000];
            const char *const letters = letters_of(why.block);
            print(message, (const char *)0xf71a60, name(), letters);
            const Text title(wide_text((const char *)0xf71a44)), words(wide_text(message));
            said(words, title);
        }
    }
    in(asked, TIMES)++;
    tell(0xbd1800, to, &found);
    *to = FOUND_CLASS;
    return to;
}

// ---- 0x9d2d40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall weather_made(uint8_t *self, uint8_t *maker) {   // with the rain, if there is none yet
    g_repeats_zzzzf++;
    enum : uint32_t { LISTENS = 4, LIBRARY = 0x1c, TOLD = 0x54, TOLD_TOO = 0x60, CLOUDS = 0xc0, PLACE = 0x21c, THE_ONE = 0x1341550, RAIN = 0x1341850, RAIN_SIZE = 0xf0 };
    static const uint32_t TABLES[][2] = {{0, 0xf84fdc}, {LISTENS, 0xf84fd4}, {0xc, 0xf84fd0}};
    static const uint32_t ANSWERS[][2] = {{0x54, 0xf84f64}, {0x58, 0xf84f7c}, {0x5c, 0}, {0x60, 0xf84f64}, {0x64, 0xf84f74}, {0x68, 1}};
    in(self, 0) = LISTENER_TABLE;
    tell(0xcd2b30, self + LISTENS, at(LISTENS_TO));
    of(0x441030, self + 0xc);
    tables_set(self, TABLES);
    void *const library = self + LIBRARY;
    of(0xbdbd90, library);
    tables_set(self, ANSWERS);
    nothing_at(self, 0x6c, 0x98);
    nothing_at(self, 0xa0, 0xbc);
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(self + CLOUDS, 0x10, 0x14, 0x9cdff0, 0x9d0d90);
    nothing_at(self, 0x204, 0x218);
    in_place::reference_to((uint32_t *)(self + PLACE), nullptr);
    in(self, PLACE) = 0xf84fac;
    in(self, PLACE + 0x14) = 0;
    self[PLACE + 0x18] = 1;
    ::made_known(maker, 0x1341600, LISTENER_KIND, LISTENS);
    looks_in(library, (const char *)0xf84fbc);
    at<void *>(THE_ONE) = self;
    tell(0xbd9a90, library, self + TOLD);
    tell(0xbd9a90, library, self + TOLD_TOO);
    in(self, 0x9c) = 0;
    Found picture;
    tell(0x403f30, &picture, (const char *)0xf84fb0, library, 1u);
    in<void *>(self, 0x200) = picture.its;
    if (!at<void *>(RAIN)) {
        void *const room = memory(RAIN_SIZE);
        at<void *>(RAIN) = room ? tell<void *>(0x9e2070, room, 0u) : nullptr;
    }
    return self;
}

// ---- 0x7ad360 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __fastcall ride_chosen(uint8_t *self) {   // the first that they want and can walk to
    g_repeats_zzzzf++;
    enum : uint32_t { RIDES = 0x12f4e4c, AT = 0x80, STEP = 0x194, GOES_TO = 0x1bc, ITS_WALK = 0x208, STATION = 0x2b8, WALKS = 3 };
    enum Wants : uint32_t { NO_RIDE = 0, THIS_ONE = 1, NOT_THIS = 2 };
    struct Path {   // over the park's paths, from where someone is
        uint32_t unknown, reference[8];
        explicit Path(const Bits &from) { tell(0xac6870, this, &from); }
        ~Path() { of(0x40f730, reference); }
        bool is_there() { return of(0xac5fa0, this) != 0; }
    };
    struct Walk {
        uint32_t room[7];
        ~Walk() { of(0x40f730, this); }
    };
    const auto walks_far = [self] { return ask<uint8_t>(self, 0x144); };
    void *const rides = at<void *>(RIDES);
    for (void *one = tell<void *>(0x4cce80, rides, nullptr); one; one = tell<void *>(0x4cce80, rides, one)) {
        uint8_t *const ride = part_in(one, ATTRACTION_RIDE);
        if (!ride || !ask<uint8_t>(ride, 0x13c)) continue;
        const uint32_t wants = tell(0x7aad50, self, one);
        if (wants == NO_RIDE) return 0;
        if (wants == NOT_THIS) continue;
        const uint32_t wants_it = tell(0x7ab810, self, ride);
        if (wants_it == NO_RIDE) return 0;
        if (wants_it == NOT_THIS) continue;
        int32_t station = ask<int32_t>(ride, 0x138) - 1;
        while (station >= 0 && !of<uint8_t>(0x559bc0, tell<void *>(0x532e30, ride, station))) station--;
        if (station < 0) continue;
        if (walks_far() && !ask<uint8_t>(ride, 0x140)) continue;
        Bits from;
        from.x = in(self, AT);
        through_fpu(&from.y, self + AT + 4);
        through_fpu(&from.z, self + AT + 8);
        Path path(from);
        if (!path.is_there()) continue;
        in(self, STATION) = station;
        uint32_t looked_for[0xd];
        tell(0xaa9ab0, looked_for, 1000u, 1.5f, ride, station);
        {
            Walk walk;
            const uint32_t how_far = ask(self, 0x144);
            tell(0x7a94f0, &walk, tell(0xaabc60, looked_for, &path, how_far));
            tell(0x7a8670, self + ITS_WALK, &walk);
        }
        if (other<WALK>(self, ITS_WALK) && ask<uint8_t>(ride, 0x70, in(self, STATION), 0u)) {
            forget(self + GOES_TO);
            refer(self + GOES_TO, of<uint8_t *>(0x805700, ride));
            in(self, STEP) = WALKS;
            uint8_t *const its = other<WALK>(self, ITS_WALK);
            in(its, 0x4c) = 0;
            in(its, 0x50) = 1;
            return 1;
        }
        of(0x7a9550, self + ITS_WALK);
    }
    return 0;
}

// ---- 0x9c7b00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall name_looked_up(uint8_t *self, Block *to) {   // in the game's own language, if it has a word for it
    g_repeats_zzzzf++;
    enum : uint32_t { NAME = 0xc8 };
    const Block &name = in<Block>(self, NAME);
    const auto asked = [](Found &words, const Text &key) {
        const Bytes its(key.block);
        tell(0x410c90, &words, &its.block, (uint32_t)TEXTS, 1u);
    };
    const auto is_said = [to](Found &words) {
        if (!words.is_there()) return false;
        *to = wide_or_none((const uint16_t *)words.its);
        return true;
    };
    const auto begins = [&name](Text &start, const char *with) {
        const Block &its = *part_of_text(name, &start.block, 0, 2);
        const Text other(wide_text(with));
        return tell<int32_t>(0xbce970, (void *)&its, &other.block) == 0;
    };
    bool is_key;
    {
        Text start, start_too;
        is_key = name->length > 2 && (begins(start, (const char *)0xf84950) || begins(start_too, (const char *)0xf8494c));
    }
    if (is_key) {
        Found words;
        {
            Text rest;
            part_of_text(name, &rest.block, 2, name->length - 2);
            asked(words, rest);
        }
        if (is_said(words)) return to;
    } else {
        Text key(wide_text((const char *)0xf8493c));
        for (uint32_t i = 0; i < name->length; i++) {
            const uint16_t letter = name->wide[i];
            if (letter == ' ' || letter == '\'') continue;
            const uint32_t end = key.block->length;
            room_for(key.block, end + 2);
            key.block->wide[end] = letter;
            key.block->wide[end + 1] = 0;
            key.block->length = end + 1;
        }
        Found words;
        asked(words, key);
        if (is_said(words)) return to;
    }
    *to = name;
    name->holders++;
    return to;
}

// ---- 0x69d5a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall reading_shown(uint8_t *self, void *shown_in) {   // how what is being typed is read, its last four letters: asked for, or taken from where the older ones of Windows' input methods keep it
    g_repeats_zzzzf++;
    enum : uint32_t { INPUT = 0x14, ASKS = 0x34, THEIR_PART = 0x124, LAST = 4 };
    using Asks = int32_t(__stdcall *)(void *, uint32_t, uint16_t *, uint32_t *, uint32_t *, uint32_t *);
    using Opens = uint8_t *(__stdcall *)(void *);
    void *const input = in<void *>(self, INPUT);
    const auto show = [shown_in](const Text &whole, int32_t from) {
        Text last;
        tell(0x68ee40, shown_in, part_of_text(whole.block, &last.block, from, LAST));
    };
    if (const Asks asks = in<Asks>(self, ASKS)) {
        uint32_t error, vertical, most;
        const int32_t size = asks(input, 0, nullptr, &error, &vertical, &most);
        if (!size) return;
        uint16_t *const letters = ((uint16_t * (__fastcall *)(uint32_t, const char *, uint32_t))0xbce020)(size + 2, ".\\Code\\Common\\Gui\\IMEManager.cpp", 0x490);
        const int32_t got = asks(input, size, letters, &error, &vertical, &most);
        if (got > 0) {
            letters[(uint32_t)got / 2] = 0;
            const Text whole(wide_or_none(letters));
            show(whole, whole.block->length - LAST);
        }
        of(0xbce060, letters);
        return;
    }
    const Opens opens = at<Opens>(0x1305bd4);
    if (!opens || !at(0x1305bdc) || !at(0x1305bd8) || !at(0x1305be0)) return;
    uint8_t *const context = opens(input);
    const auto part = [context] { return at<Opens>(0x1305bdc)(in<void *>(context, THEIR_PART)); };
    const uint8_t *found = nullptr;
    uint32_t many_at = 0x9c, letters_at = 0x38;
    switch (tell(0x69b230, self, 0u)) {   // (which one, and its version)
        case 0x4010804: {
            const bool is_later = tell<int32_t>(0x69b230, self, 1u) >= 2;
            found = in<uint8_t *>(part(), is_later ? 0x20 : 0x1c);
            break;
        }
        case 0x4020804: part(); return;   // (it keeps none)
        case 0x4020404: case 0x4030404: case 0x4040404: found = in<uint8_t *>(part(), 0x18); break;
        case 0x5010404: case 0x5020404: case 0x5030804:
            found = in<uint8_t *>(part(), 4);
            if (found) found = in<uint8_t *>((void *)found, 0x18);
            many_at = 0x60;
            letters_at = 0x40;
            break;
        default: return;
    }
    if (!found) return;
    const int32_t many = in<int32_t>((void *)found, many_at);
    if (!many) return;
    Text whole(wide_text(""));
    for (int32_t i = 0; i < many; i++) {
        own_letter(whole.block, i) = ((const uint16_t *)(found + letters_at))[i];
    }
    const int32_t from = whole.block->length - LAST;
    show(whole, from < 0 ? 0 : from);
}

// ---- 0xa41870 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall career_pressed(uint8_t *self, uint32_t what) {   // on the page of a player's career
    g_repeats_zzzzf++;
    enum What : uint32_t { SHOW_LIST = 1, SHOW_OTHER = 2, LOAD_OWN = 3, GO_BACK = 4, LOAD = 5, LEAVE = 6 };
    enum : uint32_t { OTHER = 0x238, FILES = 0x23c, CHOSEN = 0x248, LOADED = 0x24c, PLACE = 0x12f83f0, ALL = 0x134292c, FOLDER = 0x14, OWN = 0x28, NAMES = 0x1306cd0, ANIMALS = 0x13ceee8 };
    struct Listener {   // (told what is loaded, only its class's table)
        uint32_t table = 0xf285a0;
        ~Listener() { *(volatile uint32_t *)&table = 0xf28534; }
    };
    const auto the_game = [] { return singleton(0x440fd0); };
    const auto goes_to = [the_game](uint32_t which, uint32_t how) { tell(0x440bf0, the_game(), which, how); };
    const auto loads = [self, the_game](Listener &listener, const Text &path) {
        in(self, LOADED) = in(self, CHOSEN);
        of(0x440e70, the_game());
        tell(0x7faf90, &listener, &path.block);
    };
    uint8_t *const all = at<uint8_t *>(ALL);
    switch (what) {
        case SHOW_LIST: tell(0x6b1330, in<void *>(self, FILES), 4u, at(PLACE)); break;
        case SHOW_OTHER: tell(0x6b1330, in<void *>(self, OTHER), 4u, at(PLACE)); break;
        case GO_BACK:
            goes_to(1, 0);
            goes_to(0x16, 0);
            break;
        case LEAVE: goes_to(0xf, 0); break;
        case LOAD_OWN: {
            Text path;
            ((void(__fastcall *)(Block *, void *, uint32_t))0xa51f80)(&path.block, in<void *>(all, OWN), in(self, CHOSEN));
            Listener listener;
            loads(listener, path);
            tell(0x57ac20, in<void *>(self, FILES), wide_text("MyGame.dat"));
            for (const uint32_t which : (const uint32_t[]){0x11, 0x12, 6, 0x13}) goes_to(which, 1);
            if (!at<void *>(NAMES))
                if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
            of(0x7b5190, at<void *>(NAMES));
            of(0xb6f920, at<void *>(ANIMALS));
            void *const people = at<void *>(0x1306194);
            of(0x705200, people ? people : singleton<void *>(0x708520));
            break;
        }
        case LOAD: {
            const auto file = [self, all](Block *to) { return tell<Block *>(0xa53580, all + FOLDER, to, in(self, CHOSEN)); };
            Text path;
            {
                Text name, folder, with_end;
                const Block &its_name = *file(&name.block);
                const Block &its_folder = *tell<Block *>(0xa53a90, all, &folder.block, in(self, CHOSEN));
                joined(*joined(its_folder, &with_end.block, "\\"), &path.block, its_name);
            }
            Listener listener;
            loads(listener, path);
            Text given;
            file(&given.block);
            tell(0x57ac20, in<void *>(self, FILES), given.handed_over());
            for (const uint32_t which : (const uint32_t[]){0x11, 6, 0x13}) goes_to(which, 1);
            break;
        }
    }
}

// ---- 0xb84390 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint32_t name_hashed(const char *name) {   // whatever the case of its letters
    uint32_t hash = 0x1505;
    for (; *name; name++) {
        const uint32_t letter = (uint32_t)(int32_t)*name;
        hash = hash * 33 + (letter >= 'A' && letter <= 'Z' ? letter + 0x20 : letter);
    }
    return hash;
}
void __thiscall animal_shown_as(uint8_t *self, uint8_t ***model, uint8_t is_young, const Block *path) {   // its bones and how they move, the head turned apart; said if it has none
    g_repeats_zzzzf++;
    enum : uint32_t { MOVED = 0x60, LIBRARY = 0x68, MODEL = 0xa4, SKELETON = 0xa8, POSE = 0xac, BONES = 0xb0, HEAD = 0xb4, IS_YOUNG = 0xbc, NAMES = 0x13e6998 };
    self[IS_YOUNG] = is_young;
    {
        const Bytes its(*path);
        Source made;
        tell(0xbd9d20, self + LIBRARY, tell(0x496610, singleton<void *>(0x496040), &made, &its.block));
    }
    of(0xb83380, self);
    if (!model || !*model) {
        char message[0x400];
        if (model) print(message, "missing model data for %S", model[7]);
        else print(message, "NULL desc supplied to WildAnimalVisualBase");
        const Text title(wide_text("Missing Wild Animal Resources")), words(wide_text(message));
        said(words, title);
        return;
    }
    in<void *>(self, MODEL) = model;
    uint8_t *const bones = (uint8_t *)*model;
    void *room = memory(0x30);
    in(self, SKELETON) = room ? tell(0xb82fd0, room, 0u, bones) : 0;
    const uint32_t many = in<uint16_t>(bones, 6);
    struct Moved { uint32_t from, to; };
    Moved *&moved = in<Moved *>(self, MOVED);
    tell(0xb82650, &moved, many);
    for (uint32_t i = 0; i < many; i++) moved[i] = {0, 0};
    room = memory(8);
    in(self, POSE) = room ? tell(0xc1ab10, room, many) : 0;
    of(0xb83140, self);
    in(self, BONES) = of(0xbbcac0, in<void *>(bones, 0x34));
    const uint32_t *const turns = (const uint32_t *)model[1];
    const uint32_t head_turns = turns[0], neck_turns = turns[1];
    room = memory(0x50);
    if (room) {
        void *const names = at<void *>(NAMES);
        const auto bone = [names](const char *name) { return (uint32_t)(uint16_t)tell(0xc2fa90, names, name, name_hashed(name)); };
        const uint32_t neck = bone("Bip01 Neck"), head = bone("Bip01 Head");
        room = tell<void *>(0xbbde40, room, in(self, BONES), neck, head_turns, head, neck_turns, 0.1f, 0.1f);
    }
    in<void *>(self, HEAD) = room;
}

// ---- 0x4a7380 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall shape_bars_made(uint8_t *self, uint8_t *thing) {   // those that a shape has besides its first ones: what was kept for a thing like it, or new ones
    g_repeats_zzzzf++;
    enum : uint32_t { KEPT = 0xc, KEY = 0xb4, SHAPE = 0xc8, ALL = 0x1c4, MANY = 0x1c8, ARE_MADE = 0x1cc, BAR = 0x13ce600 };
    struct Bar { uint32_t reference[7]; };
    struct Named { uint32_t what; const char *name; };
    const auto bar = [](uint8_t *of, int32_t i) { return other<BAR>(&in<Bar *>(of, ALL)[i], 0); };
    const auto is_named = [](const char *name) { return name ? wide_text(name) : no_wide_text(); };
    const auto becomes = [thing](int32_t i, void *what) {
        Bar one;
        tell(0x4a5620, &one, what);
        tell(0x4a47b0, &in<Bar *>(thing, ALL)[i], &one);
        of(0x40f730, &one);
    };
    void *const kept = self + KEPT, *const key = thing + KEY;
    uint8_t *const before = tell<uint8_t *>(0xbe82b0, kept, key);
    if (before) {
        of(0x8057d0, before, thing);
        uint8_t *shape = in<uint8_t *>(thing, SHAPE);
        if (shape && of<uint8_t>(0xbb5120, shape)) {   // (it is where the data is that it is part of)
            shape += singleton<uint32_t>(0xbb3d70);
            shape += singleton<uint32_t>(0xbb51b0);
        }
        if (shape && before[ARE_MADE]) {
            const auto many = [shape] {
                const uint8_t version = of<uint8_t *>(0xbb3e70, of<void *>(0xbb5130, shape))[1];
                return version > 1 ? in<int32_t>(shape, 0x24) : 0;
            };
            tell(0x4a6150, thing + ALL, many());
            for (int32_t i = 0; i < many(); i++) {
                const Named &its = in<Named *>(shape, 0x28)[i];
                if (i < in<int32_t>(before, MANY)) {
                    becomes(i, bar(before, i));
                    if (!bar(thing, i)) continue;
                    const Text name(is_named(its.name));
                    tell(0xaf09b0, bar(thing, i), &name.block, its.what);
                } else {
                    void *made = memory(0xd0);
                    if (made) {
                        const Text title(wide_text("SpecialSoakedIdentbar")), name(is_named(its.name));
                        made = tell<void *>(0xaf19c0, made, 0u, 0u, 0u, &name.block, 0u, its.what, &title.block);
                    }
                    becomes(i, made);
                }
            }
            if (uint8_t *const all = in<uint8_t *>(before, ALL)) {
                ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, sizeof(Bar), in(all, (uint32_t)-4), 0x4a47a0);
                ((void(__cdecl *)(void *))0xbce010)(all - 4);
                in(before, ALL) = 0;
            }
            in(before, MANY) = 0;
            thing[ARE_MADE] = 1;
        }
        ask(before, 0, 1u);
    }
    tell(0xbe8230, kept, key, thing);
}

// ---- 0xb0c1b0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void letters_added(Block &text, const uint16_t *from, uint32_t many) {
    room_for(text, text->length + many + 1);
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < many && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += many;
}
Block *__thiscall animal_state_said(uint8_t *self, Block *to) {   // that it was rescued, and that it expects young, in how many months
    g_repeats_zzzzf++;
    enum : uint32_t { ITS_ANIMAL = 0xf0, IS_RESCUED = 0xfe, HAS_BORNE = 0x230, YOUNG = 0x234, A_MONTH = 0xf97ac8 };   // (a month as what is less by one)
    uint8_t *const animal = other<ANIMAL>(self, ITS_ANIMAL);
    if (!animal) {
        *to = wide_text("");
        return to;
    }
    Text text(no_wide_text());
    if (animal[IS_RESCUED]) {
        const GameTextRef words("WildAnimal_Rescued");
        let_go(text.block);
        text.block = wide_or_none(words.chars);
    }
    if (in<int32_t>(animal, YOUNG) > 0) {
        if (text.block->length) add_letters(text.block, ", ");
        {
            const GameTextRef words("WildAnimal_Pregnant");
            uint32_t many = 0;
            while (words.chars[many]) many++;
            letters_added(text.block, words.chars, many);
        }
        const int32_t months = 1 - (int32_t)__builtin_llrintl((Exact)in<float>(animal, HAS_BORNE) * *(const float *)A_MONTH);
        Text line;
        {
            const GameTextRef words("WildAnimal_PregnantDueDate");
            const Text gap(wide_text(" "));
            tell(0x4420e0, (void *)&gap.block, &line.block, words.chars);
        }
        {
            const Text mark(wide_text("%NUMMONTHS%"));
            Text number;
            const Block *const its = ((Block * (__fastcall *)(Block *, int32_t))0x4436b0)(&number.block, months);
            ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&line.block, &mark.block, its);
        }
        letters_added(text.block, line.block->wide, line.block->length);
    }
    *to = text.shared();
    return to;
}

// ---- 0x9fe5a0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *__thiscall lights_made(uint8_t *self, uint8_t *maker) {   // those of the park at night, the ground's under them
    g_repeats_zzzzf++;
    enum : uint32_t { LISTENS = 4, LIBRARY = 0x1c, LAMPS = 0x70, BEAMS = 0x78, LASERS = 0x7c, BRIGHTER = 0x80, DARKER = 0x84, GROUND = 0x88, PICTURE = 0x90, THE_ONE = 0x1341d48, TOLD_OF = 0x10ec9e8, SCREEN = 0x13d0db8 };
    static const uint32_t TABLES[][2] = {{0, 0xf86c6c}, {LISTENS, 0xf86c64}, {0xc, 0xf86c60}};
    const auto made = [](uint32_t maker_of, uint32_t size) {
        void *const room = memory(size);
        return room ? tell(maker_of, room, 0u) : 0;
    };
    in(self, 0) = LISTENER_TABLE;
    tell(0xcd2b30, self + LISTENS, at(TOLD_OF));
    of(0x441030, self + 0xc);
    tables_set(self, TABLES);
    void *const library = self + LIBRARY;
    of(0xbdbd90, library);
    nothing_at(self, 0x54, 0x6c);
    in(self, LAMPS) = made(0x9f7240, 0x18);
    in<float>(self, 0x74) = 1;
    in(self, LASERS) = made(0x9f8130, 0x30);
    in(self, GROUND) = 0;
    in(self, PICTURE) = picture_named(at<void *>(PICTURES), 0xbdf1a0, "Lightmap");
    in<int32_t>(self, 0x94) = -1;
    nothing_at(self, 0x98, 0x9c);
    ::made_known(maker, 0x1341d50, LISTENER_KIND, LISTENS);
    looks_in(library, "Lights\\Lights");
    at<void *>(THE_ONE) = self;
    in(self, BEAMS) = made(0x9fac60, 0x90);
    Found brighter;
    tell(0x403f30, &brighter, "FullscreenModulateX2", library, 1u);
    in<void *>(self, BRIGHTER) = brighter.its;
    Found darker;
    tell(0x403f30, &darker, "FullscreenFadeToBlack", library, 1u);
    in<void *>(self, DARKER) = darker.its;
    of(0x9fe380, self);
    if (void *const room = memory(0x44)) {
        const Text name(made_by(0xbcfb10, "TerrainLightmap"));
        void *const screen = at<void *>(SCREEN);
        const uint32_t picture = tell(0xbdf160, at<void *>(PICTURES), &name.block);
        in(self, GROUND) = tell(0xbfcf40, room, screen, 7u, 7u, 0x10u, picture, 0u);
    } else in(self, GROUND) = 0;
    uint8_t *const shades = in<uint8_t *>(in<void *>(self, GROUND), 0x40);
    const uint32_t *const *const first = in<uint16_t>(shades, 0x30) ? *in<const uint32_t *const **>(shades, 0x34) : nullptr;
    const uint32_t drawn_on = **first;
    struct How { uint8_t what, how; uint16_t unknown; };
    tell(0x4377e0, in<void *>(self, PICTURE), How{0, 0, 0}, &drawn_on);
    return self;
}

// ---- 0x816320 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Fence {   // what is being joined up, and the corner that it was joined at last (what it refers to is let go of here)
    uint32_t one[8];
    Joint *all;
    uint32_t other[8];
    int32_t corner;
};
static_assert(sizeof(Fence) == 0x48);
void __thiscall next_joint_found(uint8_t *self, Fence its) {   // one that it may go on from: onwards or back, not where it came from
    g_repeats_zzzzf++;
    enum : uint32_t { SIDES = 0x70, HALF = 0xf2651c, JOINT_CLASS = 0xf75b08 };
    enum Sides : int32_t { ANY = 0, EITHER = 1 };
    const int32_t from = (its.corner + 2) % 4, sides = in<int32_t>(self, SIDES);
    struct Held {
        uint32_t room[8];
        Held() {
            in_place::reference_to(room, nullptr);
            room[0] = JOINT_CLASS;
            room[5] = 0;
            *(uint8_t *)&room[6] = 1;
            room[7] = 0xffffffff;
        }
        ~Held() { of(0x40f730, room); }
    };
    {
        Held held;
        int32_t corner = its.corner, step = 1;
        if (sides == EITHER) step = ((Exact(__cdecl *)())0x475180)() < (Exact)*(const float *)HALF ? 1 : 3;
        else if (sides == ANY) corner = singleton<int32_t>(0x4751e0) % 4;
        for (;; corner = (corner + step) % 4) {
            Joint *const joint = &its.all[corner];
            if (tell<uint8_t>(0x821020, other<JOINED>(joint, 0), joint->which, corner, &held, 1u) && corner != from) break;
        }
        tell(0x8151c0, &its.all[corner], corner, self, 0u);
    }
    of(0x40f730, its.one);
    of(0x40f730, its.other);
}

// ---- 0xbbf1d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Eaten {   // what an animal lives on, and what it needs
    int32_t many;
    const char **names;
    int32_t second, third;
    float much;
    uint32_t food;
    int32_t others[3];
};
Block *__thiscall eaten_said(Eaten *self, Block *to, uint32_t which) {   // one column of it
    g_repeats_zzzzf++;
    enum Column : uint32_t { MANY = 0, NAMES = 1, SECOND = 2, THIRD = 3, MUCH = 4, FOOD = 5, OTHERS = 6 };
    static const char *const FOODS[] = {"meatNOTLOCALD", "hayNOTLOCALD", "foiliageNOTLOCALD"};
    switch (which) {
        case MANY: return numbered(to, self->many);
        case SECOND: return numbered(to, self->second);
        case THIRD: return numbered(to, self->third);
        case MUCH: tell(0xcd2470, to, self->much); return to;
        case OTHERS: case OTHERS + 1: case OTHERS + 2: return numbered(to, self->others[which - OTHERS]);
        case NAMES: {
            Text all(wide_text(""));
            for (int32_t i = 0; i < self->many; i++) {
                const char *const letters = self->names[i];
                const Text name(letters ? wide_text(letters) : no_wide_text());
                Text more;
                const Block &its = *joined(name.block, &more.block, "; ");
                letters_added(all.block, its->wide, its->length);
            }
            *to = all.shared();
            return to;
        }
        case FOOD:
            if (self->food < 3) {
                *to = wide_text(FOODS[self->food]);
                return to;
            }
    }
    *to = wide_text("");
    return to;
}

// ---- 0xa02a00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
template <uint32_t ID, class... A> uint8_t *part_given(uint32_t function, void *of, A... a) {   // of what the function gives a reference to
    uint32_t room[8];
    void *const object = in<void *>(in<void *>(tell<void *>(function, of, room, a...), 4), 0xc);
    uint8_t *const part = object ? part_in(object, ID) : nullptr;
    forget((uint8_t *)room);
    return part;
}
struct Kept {   // how something in a design is, from the design's own corner
    uint32_t reference[5];
    int32_t x, y;
    uint32_t others[6];
    int32_t piece;
};
static_assert(sizeof(Kept) == 0x38);
int32_t piece_number(uint8_t *train, void *piece) {   // which of the ride's it is, one after the other through its lines; 0 if it is not among them
    enum : uint32_t { ITS_RIDE = 0x360 };
    int32_t number = 0;
    for (void *line = of<void *>(0x59b030, other<RIDE>(train, ITS_RIDE)); line; line = of<void *>(0x5d49d0, line)) {
        uint8_t *one = of<uint8_t *>(0x5d4fd0, line);
        do {
            number++;
            if (one == piece) return number;
            if (of<void *>(0x5d5030, line) == one) break;
            one = piece_before(one);
        } while (one);
        if (of<void *>(0x59b090, other<RIDE>(train, ITS_RIDE)) == line) return 0;
    }
    return 0;
}
void __thiscall design_kept(uint8_t *self, void **to, uint8_t *train) {   // where each of its things is
    g_repeats_zzzzf++;
    enum : uint32_t { X = 0x50, Y = 0x54, MANY = 0x64, THINGS = 0x68, KIND = 0x9c, ITS_X = 0xa0, ITS_Y = 0xa4, HOLDS = 0x13c, OF_PIECE = 0x1c, HOLDER = 0x130b588 };
    static const uint32_t OTHERS[] = {0xa8, 0xac, 0xb0, 0xcc, 0xd0, 0xd4};
    tell(0xa028f0, to, in(self, MANY));
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
        uint8_t *const thing = in<uint8_t **>(self, THINGS)[i];
        Kept &kept = (*(Kept **)to)[i];
        void *const its = of<void *>(0x827eb0, thing);
        forget((uint8_t *)kept.reference);
        refer((uint8_t *)kept.reference, of<uint8_t *>(0x805700, its));
        kept.x = in<int32_t>(thing, ITS_X) - in<int32_t>(self, X);
        kept.y = in<int32_t>(thing, ITS_Y) - in<int32_t>(self, Y);
        for (uint32_t k = 0; k < 6; k++) kept.others[k] = in(thing, OTHERS[k]);
        if (in(in<void *>(thing, KIND), 0x48) != OF_PIECE) continue;
        void *piece = nullptr;
        for (int32_t k = 0; k < in<int32_t>(thing, HOLDS); k++)
            if (uint8_t *const holder = part_given<HOLDER>(0x664810, thing, k)) {
                piece = part_given<PIECE>(0x825b20, holder);
                break;
            }
        kept.piece = piece && train ? piece_number(train, piece) : 0;
    }
}

// ---- 0xb38a30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Waiting { uint32_t reference[7]; };
uint8_t __thiscall may_be_done(uint8_t *self, uint32_t what, uint8_t *person) {   // by the last of those there that can; those after it are gone when it is; with none, a new one
    g_repeats_zzzzf++;
    enum : uint32_t { INSIDE = 0xd4, MANY = 0x78, ALL = 0x7c, OWN = 0x84, HOW = 0xa8, IS_ENDING = 0x1d0, THING = 0x13d0058, CAN = 0x13ce760, KEEPS = 0x13d0084, NEW = 0x98 };
    enum Answer : uint32_t { NOT_ASKED = 0, YES = 1, NO = 2 };
    uint8_t *const whole = self - INSIDE;
    if (whole[IS_ENDING] || in(whole, HOW) >> 3 & 1) return 0;
    int32_t &many = in<int32_t>(whole, MANY);
    const auto thing = [whole](int32_t i) { return other<THING>(&in<Waiting *>(whole, ALL)[i], 0); };
    const auto can = [thing](int32_t i) -> uint8_t * {
        uint8_t *const its = thing(i);
        return its ? part_in(its, CAN) : nullptr;
    };
    const auto may = [what, person](void *one) { return tell<uint8_t>(0xb13700, one, what, person ? person + INSIDE : nullptr) != 0; };
    void *one = can(many);
    if (!one) one = of<void *>(0xb344e0, other<THING>(whole, OWN));
    if (one) return may(one);
    Answer answer = NOT_ASKED;
    for (int32_t i = many - 1; i > 0; i--) {
        one = can(i);
        if (!one) continue;
        answer = may(one) ? YES : NO;
        break;
    }
    if (answer == YES) {
        for (int32_t i = many - 1; i > 0; i--) {
            one = can(i);
            if (one) break;
            deleted(thing(i));
            tell(0xb37d60, &in<Waiting *>(whole, ALL)[i], &in<Waiting *>(whole, ALL)[many]);
            many = i;
        }
        if (uint8_t *const last = thing(many))
            if (uint8_t *const its = part_in(last, THING)) ask(its, 0x28);
    }
    if (!one) {
        void *const keeper = of<void *>(0xb44da0, whole);
        if (keeper && part_in(keeper, KEEPS)) return answer != NOT_ASKED;
        void *const room = memory(NEW);
        one = room ? tell<void *>(0xb12e10, room, 0u, 0u, 0u) : nullptr;
        if (!tell<uint8_t>(0xb47380, whole, one)) {
            deleted(one);
            return answer != NOT_ASKED;
        }
        if (!one) return answer != NOT_ASKED;
    }
    return answer == NOT_ASKED ? may(one) : answer == YES;
}

// ---- 0xbe1bd0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Value {   // in a shader: a number, a name, what comes in, or one worked out of two others
    uint16_t unknown;
    union {
        uint16_t type;
        struct { uint8_t base, shape; };
    };
    enum : uint32_t { NUMBER = 0, NAME = 1, INPUT_OF = 2, TIMES = 3, ACROSS = 4 } kind;
    void *its;
};
uint32_t size_of(const Value &value) {
    enum : uint32_t { SIZES = 0x10f2ba8, ONE = 0, WHOLE = 1, SEVERAL = 0x7f };
    if (value.shape == ONE) return (&at(SIZES))[value.base];
    if (value.shape == WHOLE) return 16;
    return value.shape > SEVERAL ? (&at(SIZES))[value.base] * (value.shape - SEVERAL) + 4 : 0;
}
uint16_t value_of(uint8_t *self, const Value *value) {   // where it is once the shader runs, what works it out written first if it is new
    enum : uint32_t { INPUTS = 8, CODE = 0x210, LENGTH = 0xa10, USED_AT = 0xa14, KNOWN_AT = 0xb14, DEPTH = 0xc14, USED = 0xc18, MOST_USED = 0xc1c, VALUES = 0xc20, PLACES = 0x1c20, MANY = 0x2420, HAS_NAMES = 0x2424, SIZES = 0x10f2ba8 };
    enum Place : uint16_t { NOWHERE = 0xffff, WORKED_OUT = 0x4000, NAMED = 0x8000, COMES_IN = 0xc000 };
    enum Code : uint16_t { DOT = 0xa, SCALED = 0xb, TURNED = 0xc };
    const Value **const values = &in<const Value *>(self, VALUES);
    uint16_t *const places = &in<uint16_t>(self, PLACES);
    uint32_t &many = in(self, MANY);
    for (uint32_t i = many; i > 0; i--)
        if (values[i - 1] == value) return places[i - 1];
    uint16_t place = NOWHERE;
    switch (value->kind) {
        case Value::NUMBER: place = (uint16_t)tell(0xbe03a0, in<void *>(self, 0), (uint32_t)value->type, value->its); break;
        case Value::NAME: {
            void *const begins = in<void *>(value->its, 0x18);
            const uint32_t is_at_first = begins ? in(begins, 8) : 0;
            const char *const letters = in<const char *>(value->its, 0x10);
            const Text name(letters ? made_by(0xbcfb10, letters) : ((Block(__fastcall *)(uint32_t))0xbd0520)(1));
            place = in<uint16_t>(tell<void *>(0xbe0190, in<void *>(self, 0), &name.block, (uint32_t)value->type, is_at_first), 0xa) | NAMED;
            self[HAS_NAMES] = 1;
            break;
        }
        case Value::INPUT_OF: {
            struct Inputs { const Value **all; uint32_t many; };
            const Inputs *const lists = (const Inputs *)(in<uint8_t *>(self, INPUTS) + 8);
            for (int32_t which = 1; which >= 0 && place == NOWHERE; which--) {
                uint32_t offset = 4;
                for (uint32_t i = 0; i < lists[which].many; i++) {
                    const Value *const one = lists[which].all[i];
                    if (one == value) {
                        place = (uint16_t)(COMES_IN | which << 13 | offset);
                        break;
                    }
                    offset += size_of(*one);
                }
            }
            break;
        }
        case Value::TIMES: case Value::ACROSS: {
            const bool is_dot = value->kind == Value::ACROSS;
            uint32_t &used = in(self, USED), &depth = in(self, DEPTH), &most = in(self, MOST_USED), &length = in(self, LENGTH);
            uint32_t *const used_at = &in(self, USED_AT), *const known_at = &in(self, KNOWN_AT);
            uint16_t *const code = &in<uint16_t>(self, CODE);
            place = (uint16_t)used | WORKED_OUT;
            used += (&at(SIZES))[is_dot ? 2 : 0];
            if (used > most) most = used;
            used_at[depth] = used;   // (what is worked out on the way is done with after it)
            known_at[depth] = many;
            depth++;
            const Value *const *const two = (const Value *const *)value->its;
            const Value *const second = two[1];
            const uint16_t first_at = value_of(self, two[0]), second_at = value_of(self, second);
            enum : uint16_t { A_NUMBER = 8, A_TURN = 0x1d };
            const Code how = is_dot ? DOT : second->type == A_NUMBER ? SCALED : TURNED;
            if (is_dot || second->type == A_NUMBER || second->type == A_TURN) code[length++] = how;
            code[length++] = place;
            code[length++] = first_at;
            code[length++] = second_at;
            depth--;
            used = used_at[depth];
            many = known_at[depth];
            break;
        }
    }
    values[many] = value;
    places[many] = place;
    many++;
    return place;
}
uint16_t __thiscall shader_value(uint8_t *self, const Value *value) {
    g_repeats_zzzzf++;
    return value_of(self, value);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x7bcf20[] = {0x6a, 0xff, 0x68, 0x40, 0x75, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::StubOpened", 0x7bcf20, first_0x7bcf20, (&stub_opened), &g_repeats_zzzzf);
static const uint8_t first_0x8167e0[] = {0x6a, 0xff, 0x68, 0xb0, 0xd4, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::JointsCounted", 0x8167e0, first_0x8167e0, (&joints_counted), &g_repeats_zzzzf);
static const uint8_t first_0x986990[] = {0x6a, 0xff, 0x68, 0xdb, 0xdb, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::BubblesMade", 0x986990, first_0x986990, (&bubbles_made), &g_repeats_zzzzf);
static const uint8_t first_0xabbc00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x8b, 0xf1, 0x8b};
REWRITE("RepeatsZZZZF::PoolTileSold", 0xabbc00, first_0xabbc00, (&pool_tile_sold), &g_repeats_zzzzf);
static const uint8_t first_0xce24d0[] = {0x6a, 0xff, 0x68, 0x8a, 0x73, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::ModelMoves", 0xce24d0, first_0xce24d0, (&model_moves), &g_repeats_zzzzf);
static const uint8_t first_0xc1c4b0[] = {0x6a, 0xff, 0x68, 0x1a, 0xfe, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::GlareMade", 0xc1c4b0, first_0xc1c4b0, (&glare_made), &g_repeats_zzzzf);
static const uint8_t first_0x6e3ec0[] = {0x6a, 0xff, 0x68, 0x24, 0x53, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::SalesSaid", 0x6e3ec0, first_0x6e3ec0, (&sales_said), &g_repeats_zzzzf);
static const uint8_t first_0x4cf8a0[] = {0x6a, 0xff, 0x68, 0xe8, 0x3e, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::NextSeatLookedFrom", 0x4cf8a0, first_0x4cf8a0, (&next_seat_looked_from), &g_repeats_zzzzf);
static const uint8_t first_0x7bd4a0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xd7, 0x75, 0xe5, 0x00, 0x50};
REWRITE("RepeatsZZZZF::StubThingFound", 0x7bd4a0, first_0x7bd4a0, (&stub_thing_found), &g_repeats_zzzzf);
static const uint8_t first_0x9d2d40[] = {0x6a, 0xff, 0x68, 0xa8, 0x4b, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::WeatherMade", 0x9d2d40, first_0x9d2d40, (&weather_made), &g_repeats_zzzzf);
static const uint8_t first_0x7ad360[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x8b, 0x68, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZF::RideChosen", 0x7ad360, first_0x7ad360, (&ride_chosen), &g_repeats_zzzzf);
static const uint8_t first_0x9c7b00[] = {0x6a, 0xff, 0x68, 0x19, 0x41, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::NameLookedUp", 0x9c7b00, first_0x9c7b00, (&name_looked_up), &g_repeats_zzzzf);
static const uint8_t first_0x69d5a0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xe1, 0xc6, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZZF::ReadingShown", 0x69d5a0, first_0x69d5a0, (&reading_shown), &g_repeats_zzzzf);
static const uint8_t first_0xa41870[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x2e, 0xeb, 0xe7, 0x00, 0x50};
REWRITE("RepeatsZZZZF::CareerPressed", 0xa41870, first_0xa41870, (&career_pressed), &g_repeats_zzzzf);
static const uint8_t first_0xb84390[] = {0x6a, 0xff, 0x68, 0xc4, 0x89, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::AnimalShownAs", 0xb84390, first_0xb84390, (&animal_shown_as), &g_repeats_zzzzf);
static const uint8_t first_0x4a7380[] = {0x6a, 0xff, 0x68, 0x16, 0x11, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::ShapeBarsMade", 0x4a7380, first_0x4a7380, (&shape_bars_made), &g_repeats_zzzzf);
static const uint8_t first_0xb0c1b0[] = {0x6a, 0xff, 0x68, 0x55, 0x01, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::AnimalStateSaid", 0xb0c1b0, first_0xb0c1b0, (&animal_state_said), &g_repeats_zzzzf);
static const uint8_t first_0x9fe5a0[] = {0x6a, 0xff, 0x68, 0x2e, 0x83, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::LightsMade", 0x9fe5a0, first_0x9fe5a0, (&lights_made), &g_repeats_zzzzf);
static const uint8_t first_0x816320[] = {0x6a, 0xff, 0x68, 0x68, 0xd4, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::NextJointFound", 0x816320, first_0x816320, (&next_joint_found), &g_repeats_zzzzf);
static const uint8_t first_0xbbf1d0[] = {0x6a, 0xff, 0x68, 0x9a, 0xcb, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::EatenSaid", 0xbbf1d0, first_0xbbf1d0, (&eaten_said), &g_repeats_zzzzf);
static const uint8_t first_0xa02a00[] = {0x6a, 0xff, 0x68, 0xe0, 0x85, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::DesignKept", 0xa02a00, first_0xa02a00, (&design_kept), &g_repeats_zzzzf);
static const uint8_t first_0xb38a30[] = {0x6a, 0xff, 0x68, 0xdb, 0x36, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZF::MayBeDone", 0xb38a30, first_0xb38a30, (&may_be_done), &g_repeats_zzzzf);
static const uint8_t first_0xbe1bd0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb3, 0xde, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZF::ShaderValue", 0xbe1bd0, first_0xbe1bd0, (&shader_value), &g_repeats_zzzzf);
