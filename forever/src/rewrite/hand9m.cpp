// Hand-written rewrites, batch 9m: the keyboard's help, the guests' numbers, the models of the animals about the park, a challenge's
// prize, tick boxes for flags and a pool's pieces. Tests in tools/equiv/tests/hand9m.inc.
#include "park_things.h"
#include "streams.h"
#include "window_pages.h"

namespace {
// a text after some letters, in a third; and one text after another in the first itself
const Text &after(Text &to, const uint16_t *letters, const Text &text) {
    return *((const Text *(__fastcall *)(Text *, const uint16_t *, const Text *))0x442120)(&to, letters, &text);
}
void append(Text &to, const uint16_t *more) {
    uint32_t n = 0;
    while (more[n]) n++;
    call<void, uint32_t>(0xbcffe0, &to, to.block->length + n + 1);
    uint16_t *const at = to.block->wide + to.block->length;
    uint32_t k = 0;
    for (; k < n && more[k]; k++) at[k] = more[k];
    at[k] = 0;
    to.block->length += n;
}
const uint16_t *kept_letters(uint32_t at) { return (const uint16_t *)(uintptr_t)game(at); }
void set_new(Text &to, TextBlock *(*make)(uint32_t), uint32_t from) {   // (the old one let go before the new one is made)
    let_go(to.block);
    to.block = make(from);
}
enum { kShownText = 0x114 };             // (a label's)
}   // namespace

// ---- CameraHelp::Show(this, as_chosen) (0x605980): what the mouse's buttons do, in the way the camera goes ------------------------------
// thiscall, ret 4. The way is the one chosen in the window's list, or the one the game is set to, put in the list.
namespace {
enum { kNormal, kFreeLook, kAdvanced, kOldWay, kWays };
void show(Window *w) { call<void>(0x6afc20, w); }
void hide(Window *w) { call<void>(0x6b0990, w); }
uint8_t *settings() {
    const uint32_t s = game(0x13429a8);
    return s ? (uint8_t *)(uintptr_t)s : ((uint8_t * (__cdecl *)())0xa63450)();
}
}   // namespace
static volatile long g_camera_help;
static void __fastcall camera_help(Window *self, void *, uint8_t as_set) {
    g_camera_help++;
    const Parts part = {self};
    const auto way = [self] { return *(const uint32_t *)(uintptr_t)(self->at(0x118) + 0x278); };
    if (as_set) call<void, uint32_t>(0x6a0040, (uint8_t *)(uintptr_t)self->at(0x118) + 0x104, *(const uint32_t *)(settings() + 0x3b4));
    else {
        const uint32_t now = way();
        ((void(__fastcall *)(uint32_t, uint32_t))0x479630)(0xb, now);
        call<void, uint32_t>(0xa62eb0, settings(), now);
    }
    for (uint32_t at = 0x11c; at <= 0x138; at += 4) hide(part(at));
    static const struct { uint32_t first, last; } options[3] = {{0x11c, 0x128}, {0x12c, 0x130}, {0x134, 0x138}};
    const uint32_t shown = way();
    if (shown < 3)
        for (uint32_t at = options[shown].first; at <= options[shown].last; at += 4) show(part(at));

    // what each button is called, and what it does
    enum { kScrolls = 0x13018d0, kTurns = 0x13042b4, kTurnsAndTilts = 0x12fde68, kZooms = 0x1303310 };
    const auto button = [](uint32_t called) {
        const Text gap(wide_text(name_at(0xf28e54)));
        Text t;
        after(t, kept_letters(called), gap);
        return t.handed_over();
    };
    Text title(button(0x12fecd8)), left(button(0x12fecf4)), right(button(0x1301304)), both(button(0x12fc16c)), wheel(button(0x12fee44)), also(no_wide_text());
    const auto do_this = [&](uint32_t l, uint32_t r, uint32_t b, uint32_t w) {
        if (l) append(left, kept_letters(l));
        if (r) append(right, kept_letters(r));
        if (b) append(both, kept_letters(b));
        if (w) append(wheel, kept_letters(w));
    };
    switch (way()) {
    case kNormal:
        switch (own<uint32_t>(part(0x120), 0xf4)) {
        case 0: do_this(0x12fac4c, kScrolls, kTurns, 0x1301e64); break;
        case 1: do_this(kScrolls, kTurns, kTurns, kZooms); break;
        case 2: do_this(kTurns, kScrolls, kTurns, kZooms); break;
        }
        break;
    case kFreeLook:
        do_this(kTurnsAndTilts, 0, kScrolls, 0);
        set_new(also, kept_text, 0x12fb9e0);
        break;
    case kAdvanced: do_this(kScrolls, kTurnsAndTilts, 0, kZooms); break;
    case kOldWay: do_this(kScrolls, kScrolls, kTurnsAndTilts, kZooms); break;
    }
    const Text *const texts[6] = {&title, &left, &right, &both, &wheel, &also};
    for (int k = 0; k < 6; k++) change_text(part(0x13c + 4 * k), kShownText, *texts[k]);
}
static const uint8_t camera_help_original[] = {0x6a, 0xff, 0x68, 0x1a, 0x92, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("CameraHelp::Show", 0x605980, camera_help_original, &camera_help, &g_camera_help);

// ---- GuestStats::Show(this) (0x7A4A90): how many guests there are, why they leave, and how many groups of each size -------------------------
// thiscall. The guests are asked: what they tell is added up in the window itself.
namespace {
struct GuestCount : Window {
    uint32_t pad8c[(0x16c - sizeof(Window)) / 4];
    uint32_t question[3];                // +0x16C: what they are asked, and what they tell from here on
    int32_t guests, groups;              // +0x178
    float shares[7];                     // +0x180: each a sum, then the guests' mean
    uint8_t **group_list;                // +0x19C
    int32_t group_room, group_count;
    int32_t why[11];                     // +0x1A8
};
static_assert(__builtin_offsetof(GuestCount, why) == 0x1a8, "the guests' numbers");
}   // namespace
static volatile long g_guest_stats;
static void __fastcall guest_stats_show(GuestCount *self) {
    g_guest_stats++;
    const Parts part = {self};
    enum { kWhys = 11, kGroupSize = 0x48, kNamedSizes = 5, kSizes = 50 };
    for (int32_t &n : self->why) n = 0;
    if (self->group_list) {
        ((void(__cdecl *)(void *))0xbce010)(self->group_list);
        self->group_list = nullptr;
    }
    self->group_room = self->group_count = 0;
    self->guests = self->groups = 0;
    for (float &f : self->shares) f = 0;
    call<void, void *>(0x7b5010, everyone(), self->question);
    if (self->guests > 0) {
        const Exact each = 1.0f / (Exact)self->guests;
        for (float &f : self->shares) f = kept(each * f);
    }

    const auto how_many = [part](uint32_t at, uint32_t called, int32_t n) {
        Text number;
        written_number(number, n);
        const Text gap(wide_text(name_at(0xf28e54)));
        const GameTextRef ref(name_at(called));
        Text named, all;
        change_text(part(at), kShownText, plus(after(named, ref.chars, gap), all, number));
    };
    how_many(0x1d4, 0xf70200, self->guests);
    how_many(0x1d8, 0xf701e8, self->groups);
    static const uint32_t whys[kWhys] = {0x1300980, 0x12f99b4, 0x12fe0ec, 0x12fd634, 0x1300cc8, 0x12fc78c, 0x12fa6d4, 0x12ff49c, 0x12fb6b0, 0x12ff870, 0x1305258};
    for (int k = 0; k < kWhys; k++) {
        Text label(no_wide_text());
        set_new(label, kept_text, whys[k]);
        Text number, spaced, all;
        written_number(number, self->why[k]);
        change_text(part(0x218 + 4 * k), kShownText, plus(plus(label, spaced, name_at(0xf28e54)), all, number));
    }

    // the groups of each size there are, a line each
    Text sizes(no_wide_text());
    static const uint32_t size_names[kNamedSizes] = {0x12fb7b0, 0x12fe290, 0x12fb218, 0x12ff314, 0x1303444};
    for (int32_t size = 1; size < kSizes; size++) {
        int32_t n = 0;
        for (int32_t k = 0; k < self->group_count; k++)
            if (*(const int32_t *)(self->group_list[k] + kGroupSize) == size) n++;
        if (n <= 0) continue;
        const char *const line_end = name_at(0xf27cb4);
        if (!sizes.block->length) {
            const Text end(wide_text(line_end));
            const GameTextRef ref(name_at(0xf701d0));
            Text title;
            take(sizes, after(title, ref.chars, end));
        }
        Text label(no_wide_text());
        set_new(label, kept_text, size < kNamedSizes ? size_names[size] : 0x1304768);
        {
            const Text place(wide_text(name_at(0xf28e58)));
            Text number;
            put_in(label, place, written_number(number, size));
        }
        Text number;
        written_number(number, n);
        const Text colon(wide_text(name_at(0xf5e1bc)));
        Text t[3];
        append(sizes, plus(plus(plus(label, t[0], colon), t[1], number), t[2], line_end));
    }
    change_text(part(0x244), kShownText, sizes);
    own<void>(self, 0xe4);
}
static const uint8_t guest_stats_original[] = {0x6a, 0xff, 0x68, 0xdd, 0x5e, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GuestStats::Show", 0x7a4a90, guest_stats_original, &guest_stats_show, &g_guest_stats);

// ---- ParkAnimals::Load(this) (0xA0B1C0): the models of the animals that come by themselves: ducks, seagulls, fish, rays and sharks ------------
// thiscall. Their five files are read one after another by one stream, and what is in them is found by name after.
static volatile long g_park_animals;
static void __fastcall park_animals_load(uint8_t *self) {
    g_park_animals++;
    enum { kDuck, kSeagull, kRay, kShark, kFish, kKinds };
    const auto in_game_folder = [](uint32_t file) {
        const char *const folder = ((const char *(__cdecl *)())0xc03a80)();
        const Text start(folder ? wide_text(folder) : no_wide_text());
        Text whole;
        plus(start, whole, name_at(file));
        return whole.handed_over();
    };
    const Text duck(in_game_folder(0xf87b48)), seagull(in_game_folder(0xf87b30)), ray(in_game_folder(0xf87b20)), shark(in_game_folder(0xf87b0c)), fish(in_game_folder(0xf87af4));
    InputStream &in = *(InputStream *)(self + 4);
    hold_files();
    const Text *const files[kKinds] = {&duck, &seagull, &fish, &ray, &shark};
    for (uint32_t k = 0; k < kKinds; k++) {
        const Narrow file(*files[k]);
        in.reads(Stream(file, in.stream()), k);
    }
    in.reads(Stream((const void *)0x13d0e0c), kKinds);
    let_files_go();

    // of each kind its shapes, from the best to the least, and its bones
    const auto found = [&in](uint32_t finder, uint32_t name) {
        struct Ref {
            uint32_t room[16];
            uint32_t thing;
            Ref(uint32_t finder, const char *name, InputStream *in) {
                thing = call<const uint32_t *, const char *, InputStream *, uint32_t>(finder, room, name, in, 1)[2];
            }
            ~Ref() { call<void>(0xbd1880, room); }
        } const ref(finder, name_at(name), &in);
        return ref.thing;
    };
    enum { kShape = 0xa0af40, kBones = 0x403f30, kEach = 4 };
    static const uint32_t names[kKinds][kEach] = {{0xf87ae8, 0xf87adc, 0xf87ad0, 0xf87ac8},
                                                  {0xf87ab8, 0xf87aa8, 0xf87a98, 0xf87a90},
                                                  {0xf87a84, 0xf87a84, 0xf87a84, 0xf87a84},
                                                  {0xf87a7c, 0xf87a74, 0xf87a6c, 0xf87a68},
                                                  {0xf87a5c, 0xf87a50, 0xf87a44, 0xf768fc}};
    uint32_t *to = (uint32_t *)(self + 0x3c);
    for (const auto &kind : names)
        for (int k = 0; k < kEach; k++) *to++ = found(k < kEach - 1 ? kShape : kBones, kind[k]);
}
static const uint8_t park_animals_original[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x7f, 0x99, 0xe7, 0x00};
REWRITE("ParkAnimals::Load", 0xa0b1c0, park_animals_original, &park_animals_load, &g_park_animals);

// ---- ChallengePrize::Give(this, a, b) (0x6C5210): what a challenge won gives: money, research, visitors, an animal; and the message -----------
// thiscall, ret 8 (neither is looked at).
namespace {
struct Prize {
    uint32_t pad0[2];
    int32_t money, research, publicity;  // +0x08
    Text animal;                         // +0x14: its name, or nothing
};
// the animals there are to be given
struct AnimalKind {
    const uint32_t *calls;               // +0x1C: whether the player has it
    uint8_t pad4[0x79];
    uint8_t given;                       // +0x7D
};
struct GivenAnimal {
    AnimalKind *kind;
    const char *name;
    const uint16_t *shown;
};
struct GivenAnimals {
    uint32_t pad0;
    GivenAnimal **of;
    int32_t count;
    uint32_t room;
    GivenAnimals() { call<void>(0x6c3be0, this); }
    GivenAnimals(const GivenAnimals &) = delete;
    ~GivenAnimals() {
        if (of) ((void(__cdecl *)(void *))0xbce010)(of);
    }
};
bool same_text(const Text &a, const Text &b) { return !call<int32_t, const Text *>(0xbce970, (void *)&a, &b); }
bool is_empty(const Text &t) { return same_text(t, Text(wide_text(name_at(0xf264ad)))); }
}   // namespace
static volatile long g_prize_give;
static void __fastcall prize_give(const Prize *self, void *, uint32_t, uint32_t) {
    g_prize_give++;
    enum { kPrizeMoney = 0x11, kVisitors = 150, kMostPublicity = 4, kSeconds = 30 };
    int32_t prizes = 0;
    if (self->money > 0) {
        call<void, int32_t, uint32_t, uint32_t, uint32_t>(0x6bce00, money(), -self->money, kPrizeMoney, 0, 0);
        prizes = 1;
    }
    if (self->research > 0) {
        *(int32_t *)(((uint8_t * (__cdecl *)())0x4366e0)() + 0x98) += self->research;
        prizes++;
    }
    if (self->publicity > 0) {
        prizes++;
        *(int32_t *)(uintptr_t)(game(0x1305e20) + 0xd8) += self->publicity <= kMostPublicity ? kVisitors : 0;
    }
    Text animal(wide_text(name_at(0xf264ad)));
    if (!is_empty(self->animal)) {
        const GivenAnimals animals;
        for (int32_t k = 0; k < animals.count; k++) {
            const GivenAnimal *const a = animals.of[k];
            {
                const Text name(a->name ? wide_text(a->name) : no_wide_text());
                if (!same_text(self->animal, name)) continue;
            }
            if (own<uint8_t>(a->kind, 0x1c)) continue;
            animals.of[k]->kind->given = 1;
            const uint16_t *const shown = animals.of[k]->shown;
            let_go(animal.block);
            animal.block = wide_or_none(shown);
            prizes++;
            break;
        }
    }
    if (prizes <= 0) return;

    Window *const message = new_message();
    Text says(no_wide_text());
    {
        const GameTextRef ref(name_at(prizes == 1 ? 0xf6275c : 0xf6273c));
        let_go(says.block);
        says.block = wide_or_none(ref.chars);
    }
    const uint32_t line = 0xf38c84, place = 0xf28e58;
    const auto named = [](uint32_t name) {
        const GameTextRef ref(name_at(name));
        return wide_or_none(ref.chars);
    };
    if (self->money > 0) {
        Text cash(named(0xf62728));
        Text amount, whole;
        ((const Text *(__fastcall *)(Text *, int32_t))0x6bef60)(&amount, self->money);
        put_in(cash, Text(wide_text(name_at(place))), amount);
        append(says, *((const Text *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&whole, name_at(line), &cash));
    }
    const auto add_line = [&](uint32_t name) {
        const GameTextRef ref(name_at(name));
        const Text start(wide_text(name_at(line)));
        Text whole;
        append(says, plus(start, whole, ref.chars));
    };
    if (self->research > 0) add_line(0xf62708);
    if (self->publicity > 0) add_line(0xf626e4);
    if (!is_empty(animal)) {
        Text unlocked(named(0xf626c4));
        put_in(unlocked, Text(wide_text(name_at(place))), animal);
        const Text start(wide_text(name_at(line)));
        Text whole;
        append(says, plus(start, whole, unlocked));
    }
    // (the message's texts are its own to let go)
    TextBlock *const last = wide_text(name_at(0xf264ad)), *const second = wide_text(name_at(0xf264ad));
    call<void, TextBlock *, TextBlock *, void *, uint32_t, TextBlock *, uint32_t>(0x6a6ac0, message, says.shared(), second, nullptr, 1, last, kSeconds);
}
static const uint8_t prize_give_original[] = {0x6a, 0xff, 0x68, 0x93, 0x0c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ChallengePrize::Give", 0x6c5210, prize_give_original, &prize_give, &g_prize_give);

// ---- FlagBoxes::Build(this, scope, name, flags, chosen, a, b, c) (0x6149D0): a tick box for each of the flags there are -----------------------
// thiscall, ret 0x1C, gives this: its constructor. No boxes when there is only one to choose.
static volatile long g_flag_boxes;
static Window *__fastcall flag_boxes_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t flags, uint32_t chosen, uint32_t a, uint32_t b, uint32_t c) {
    g_flag_boxes++;
    const uint32_t own_scope = 0x12f5740;
    enum { kBits = 32, kRows = 5 };
    name_window(self, own_scope, scope, name);
    self->at(0xec) = self->at(0xf0) = ~0u;
    self->at(0) = 0xf42ac0;
    self->at(4) = 0xf42aac;
    self->at(0xd4) = a;
    self->at(0xe0) = chosen;
    uint32_t &first = self->at(0xdc), &count = self->at(0xf4), &ticked = self->at(0xf8);
    first = ticked = self->at(0xfc) = 0;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(&self->at(0x100), 4, kRows, 0x4027f0, 0x4012e0);
    self->at(0x114) = b;
    self->at(0xd8) = flags & (chosen ? 0x0f000000 : 0xf0ffffff);   // (the ways a thing goes, or all else)
    self->at(0x118) = c;
    count = 0;
    for (uint32_t k = 0; k < kBits; k++)
        if (flags & 1u << k) {
            count++;
            if (!first) first = ticked = 1u << k;
        }
    if ((int32_t)count <= 1) return self;

    // (what each is called, as far as they are)
    static const uint32_t names[kBits] = {0x12fde84, 0x12faa54, 0x13011d0, 0x13023c0, 0x12fc230, 0x130386c, 0x1301550, 0x1305a00, 0x13053e0, 0x130037c, 0x12ff800,
                                          0x12f9b58, 0x12faf08, 0x1303a80, 0x12fa9c8, 0x12fb288, 0x1302a6c, 0x12fd6a4, 0x12f8bb4, 0x1300f30, 0x1300670, 0x1302094,
                                          0x1301b8c, 0x1302484, 0x1303c40, 0x12faed0, 0x13045fc, 0x1300558, 0x1300ab4};
    const auto room = [](uint32_t n) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(n * 4); };
    Window **const &boxes = *(Window ***)&self->at(0xe4);
    int32_t *const &drawn = *(int32_t **)&self->at(0xe8);
    self->at(0xe4) = (uint32_t)(uintptr_t)room(count);
    self->at(0xe8) = (uint32_t)(uintptr_t)room(count);
    uint32_t n = 0;
    for (uint32_t k = 0; k < kBits; k++) {
        const uint32_t flag = 1u << k;
        if (!(flags & flag)) continue;
        drawn[n] = -1;
        Window *const box = new_tick_box();
        boxes[n] = box;
        add_to(boxes[n], self, 6);
        Text label(wide_text(name_at(0xf264ad)));
        if (names[k]) set_new(label, kept_text, names[k]);
        label_with(boxes[n], label);
        if (!n) first = ticked = flag;
        set_flag(boxes[n], &ticked, flag);
        n++;
    }
    return self;
}
static const uint8_t flag_boxes_original[] = {0x6a, 0xff, 0x68, 0x29, 0xae, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FlagBoxes::Build", 0x6149d0, flag_boxes_original, &flag_boxes_build, &g_flag_boxes);

// ---- PoolPiece::Read(this, line) (0xA98400): what a piece of a pool is, from the words of a line --------------------------------------------
// thiscall, ret 4.
namespace {
struct Words {                           // (what is left of the line)
    Text left;
    explicit Words(const Text *line) { call<void, const Text *>(0x834180, this, line); }
    bool next(Text &to) { return !call<uint32_t, Text *>(0x834540, this, &to); }
    bool number(float &to) { return !call<uint32_t, float *>(0x834710, this, &to); }
};
struct PoolPiece {
    uint8_t pad0[0x88];
    uint32_t flags, kind;                // +0x88
    float height_step;                   // +0x90
};
bool is_word(const Text &word, uint32_t name) { return same_text(word, Text(wide_text(name_at(name)))); }
}   // namespace
static volatile long g_pool_piece;
static void __fastcall pool_piece_read(PoolPiece *self, void *, const Text *line) {
    g_pool_piece++;
    enum { kOppositeWater = 0x20 };
    static const struct { uint32_t word, kind; } kinds[7] = {{0xf91cc8, 1}, {0xf91cc0, 2}, {0xf91cb8, 3}, {0xf91cac, 4}, {0xf91ca4, 6}, {0xf91c98, 5}, {0xf91c8c, 7}};
    static const struct { uint32_t word, flag; } flags[5] = {{0xf91c7c, 1}, {0xf91c6c, 2}, {0xf91c5c, 4}, {0xf91c54, 8}, {0xf91c48, 0x10}};
    Words words(line);
    Text word(no_wide_text());
    self->flags = 0;
    const auto known = [&] {
        for (const auto &k : kinds)
            if (is_word(word, k.word)) {
                self->kind = k.kind;
                return;
            }
        for (const auto &f : flags)
            if (is_word(word, f.word)) {
                self->flags |= f.flag;
                return;
            }
    };
    while (words.next(word)) {
        known();
        if (is_word(word, 0xf91c38)) self->flags |= kOppositeWater;
        else if (is_word(word, 0xf91c2c) && !words.number(self->height_step)) self->height_step = 0;
    }
}
static const uint8_t pool_piece_original[] = {0x6a, 0xff, 0x68, 0x3a, 0x62, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("PoolPiece::Read", 0xa98400, pool_piece_original, &pool_piece_read, &g_pool_piece);
