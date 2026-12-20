// Hand-written rewrites, batch 9k: the tools' and cameras' windows made whole, and what is said of a park, a VIP and an animal.
// Tests in tools/equiv/tests/hand9k.inc.
#include "window_layout.h"

namespace {
const uint32_t kTexts = 0x1303cfc;       // (the game's main table of texts)

// texts put together: the second after the first, in a third
const Text &plus(const Text &a, Text &to, const Text &b) { return *call<const Text *, Text *, const Text *>(0x403bb0, (void *)&a, &to, &b); }
const Text &plus(const Text &a, Text &to, const char *b) { return *call<const Text *, Text *, const char *>(0x403be0, (void *)&a, &to, b); }
const Text &plus(const Text &a, Text &to, const uint16_t *b) { return *call<const Text *, Text *, const uint16_t *>(0x4420e0, (void *)&a, &to, b); }
void take(Text &to, const Text &from) {
    if (from.block == to.block) return;
    let_go(to.block);
    to.block = from.shared();
}
// a number written, and put in a text where another is
const Text &written_number(Text &to, int32_t n) { return *((const Text *(__fastcall *)(Text *, int32_t))0xcd23d0)(&to, n); }
void put_in(Text &in, const Text &place, const Text &what) { ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&in, &place, &what); }
// a whole number as the processor rounds
int32_t rounded(Exact v) {
    int64_t n;
    __asm__("fistpll %0" : "=m"(n) : "t"(v) : "st");
    return (int32_t)n;
}

// the processor's own sine, cosine and root
Exact sine(Exact v) { __asm__("fsin" : "+t"(v)); return v; }
Exact cosine(Exact v) { __asm__("fcos" : "+t"(v)); return v; }
Exact root(Exact v) { __asm__("fsqrt" : "+t"(v)); return v; }

// a control named in a scope alone, what its maker takes after the name given
template <class... A> Window *new_in_scope(uint32_t size, uint32_t called, uint32_t scope, uint32_t maker, A... a) {
    void *const p = memory(size);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(called)));
    Text full;
    const Text *const named = call<const Text *, const Text *, uint32_t>(0x4b7940, &full, &text, game(scope));
    return call<Window *, uint32_t, const Text *, A...>(maker, p, 0, named, a...);
}
// What opens a menu or a page from its button: a part of the window, or one in memory of its own. It is three kinds of thing at once.
struct Opener {
    struct Kind {
        uint32_t calls, heard, shown;
    };
    uint32_t calls, heard;               // (the button is given the second)
    uint32_t pad8[6];
    uint32_t shown;                      // +0x20
    uint32_t pad24[10];
    uint32_t opens;                      // +0x4C: the menu, or what the page is about

    void make(void *list, const void *what, const Kind &kind) {
        call<void, uint32_t, void *>(0x63c840, this, 0, list);
        opens = (uint32_t)(uintptr_t)what;
        calls = kind.calls;
        heard = kind.heard;
        shown = kind.shown;
    }
};
Window *new_opener_button(Opener *opener, uint32_t called, uint32_t scope) {
    return new_in_scope(0x164, called, scope, 0x6a2620, opener ? &opener->heard : nullptr, 0x9165u);
}
// the windows' two bars, and something put in a bar's place
void *side_bar() { return field<void>(manager(), 0x28); }
void *tool_bar() { return field<void>(manager(), 0x2c); }
void give_place(void *bar, uint32_t place, Window *w, uint32_t picture) { call<void, uint32_t, Window *, uint32_t>(0x63b3d0, bar, place, w, picture); }
}   // namespace

// ---- Rewards::Give(this, reward) (0x6EF5D0): a reward, told of in a message and given -------------------------------------------------
// thiscall, ret 4: how often each was given is counted.
namespace {
Window *new_message() {
    void *const p = memory(0x98);
    return p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6a5e20, p, 0, 1, 0) : nullptr;
}
// the message's texts are its own to let go
void tell(Window *message, uint32_t kept, void *heard_by) {
    enum { kSeconds = 30 };
    TextBlock *const last = wide_text(name_at(0xf264ad)), *const second = wide_text(name_at(0xf264ad)), *const text = kept_text(kept);
    call<void, TextBlock *, TextBlock *, void *, uint32_t, TextBlock *, uint32_t>(0x6a6ac0, message, text, second, heard_by, 1, last, kSeconds);
}
uint8_t *money() {
    const uint32_t m = game(0x1305dd8);
    return m ? (uint8_t *)(uintptr_t)m : ((uint8_t * (__cdecl *)())0x6c1da0)();
}
void pay(int32_t cost) { call<void, int32_t, uint32_t, uint32_t, uint32_t>(0x6bce00, money(), cost, 0x11, 0, 0); }
struct Player {                          // (of a sound)
    uint32_t pad0[3];
    void *sound;                         // +0x0C
    uint8_t wanted, started, waits, kept;        // +0x10
    uint32_t pad14, ready;               // +0x18
    uint32_t pad1c[5], played;           // +0x30
};
void fanfare() {
    void *const room = memory(0x64);
    Player *const p = room ? call<Player *, uint32_t, uint32_t, uint32_t, uint32_t>(0x47cee0, room, 0, 1, game(0x12fd7bc), 0) : nullptr;
    p->kept = 1;
    p->wanted = 1;
    if (!p->ready) p->waits = 1;
    else if (!p->started) {
        call<void, uint8_t *>(0xce4770, p->sound, (uint8_t *)p->sound + 0x50);
        p->started = 1;
        p->played = 0;
    }
}
// what all the guests are told of, made when it is first asked for
uint8_t *everyone() {
    if (!game(0x1306cd0))
        if (void *const p = memory(0xe4)) call<void, uint32_t>(0x7b6180, p, 0);
    return (uint8_t *)(uintptr_t)game(0x1306cd0);
}
void tell_everyone(uint32_t what) {
    void *const p = memory(0x30);
    void *const news = p ? call<void *, uint32_t, uint32_t, uint32_t>(0x772590, p, what, 0, 0) : nullptr;
    call<void, void *>(0x7b5010, everyone(), news);
}
}   // namespace
static volatile long g_reward;
static void __fastcall reward_give(uint8_t *self, void *, uint32_t reward) {
    g_reward++;
    enum { kNone, kMoney, kLittleMoney, kPraise, kRating, kHalfInterest, kTwiceLoan, kLand, kPrize, kResearch, kRides, kGuests, kAnimals, kRewards };
    static const uint32_t says[kRewards] = {0,         0x1301e9c, 0x13050b4, 0x12fa3a8, 0x13031dc, 0x1300280, 0x1302ecc,
                                            0x1303700, 0x12fd0a0, 0x1302820, 0x1305728, 0x12fedf0, 0x12f9fb8};
    ++*(uint32_t *)(self + 8 + 4 * reward);
    if (void *const hears_of_it = (void *)(uintptr_t)game(0x134292c)) call<void, uint32_t>(0xa55760, hears_of_it, reward);
    if (reward == kNone) return;
    if (reward >= kRewards) {
        tell(new_message(), 0x130458c, nullptr);
        return;
    }
    const bool great = reward >= kRides;
    if (great) fanfare();
    if (reward == kRides || reward == kGuests) self[0x44] = 1;
    Window *&message = *(Window **)(self + (great ? 0x3c : 0x40));
    message = new_message();
    tell(message, says[reward], self + 4);

    switch (reward) {
    case kMoney: pay(-1000000); break;
    case kLittleMoney: pay(-100000); break;
    case kRating:
        *(int32_t *)(uintptr_t)(scenario() + 0x184) += 100;
        call<void>(0x705200, (void *)(uintptr_t)scenario());
        break;
    case kHalfInterest: {
        const float now = kept(*(volatile float *)(money() + 0x64));
        *(float *)(money() + 0x64) = kept((Exact)now * 0.5f);
        break;
    }
    case kTwiceLoan: {
        const uint32_t now = *(uint32_t *)(money() + 0x60);
        *(uint32_t *)(money() + 0x60) = now + now;
        break;
    }
    case kLand: {
        const auto land = [] { return (uint8_t *)(uintptr_t)game(0x1311650); };
        if (!land()) {
            if (void *const p = memory(0x98)) call<void, uint32_t, uint32_t, uint32_t>(0x8d63a0, p, 0, 0, 0);
            if (!(land()[0x2c] & 1)) call<void>(0x800860, land());
            call<void, uint32_t, uint32_t>(0x8d41b0, land(), 0x5a, 0x5a);
        }
        call<void>(0x8d6180, land());
        break;
    }
    case kResearch: *(int32_t *)(((uint8_t * (__cdecl *)())0x4366e0)() + 0x98) += 50000; break;
    case kRides: tell_everyone(0x19); break;
    case kGuests: tell_everyone(0x11); break;
    case kAnimals:
        tell_everyone(0x31);
        call<void>(0xa27580, (void *)(uintptr_t)game(0x1342740));
        break;
    }
}
static const uint8_t reward_original[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xba, 0x74, 0xe4, 0x00, 0x50};
REWRITE("Rewards::Give", 0x6ef5d0, reward_original, &reward_give, &g_reward);

// ---- AnimalInfo::Build(this, scope, name, a, animal) (0xB4D870): what is known of an animal's species -----------------------------------
// thiscall, ret 0x10, gives this: its constructor. Four lines on the left, five on the right, the species' name above.
namespace {
// one of the game's texts by a name made of a species' and what is asked of it
struct SpeciesText {
    Text joined;
    Narrow name;
    uint32_t room[16];
    const uint32_t *found;
    SpeciesText(const Text &species, uint32_t what)
        : name(*call<const Text *, Text *, uint32_t>(0x403bb0, (void *)&species, &joined, what)),
          found(call<const uint32_t *, const Text *, uint32_t, uint32_t>(0x410c90, room, &name, kTexts, 1)) {}
    SpeciesText(const SpeciesText &) = delete;
    ~SpeciesText() { call<void>(0xbd1880, room); }
    const uint16_t *chars() const { return (const uint16_t *)(uintptr_t)found[2]; }
};
const uint32_t kColon = 0xf28e54;        // (": ")
// a game text with a place in it for a number
struct Figure {
    Text text, number;
    template <class Write> Figure(uint32_t name, const char *place, Write write) {
        {
            const NamedText ref(name);
            text.block = wide_or_none(ref.chars());
        }
        write(&number);
        const Text find(wide_text(place));
        Text filled;
        const Text *const now =
            ((const Text *(__fastcall *)(Text *, const Text *, const Text *, const Text *))0xcd25c0)(&filled, &text, &find, &number);
        take(text, *now);
    }
};
}   // namespace
static volatile long g_animal_info;
static Window *__fastcall animal_info_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint8_t *animal) {
    g_animal_info++;
    const uint32_t own_scope = 0x13cea0c, shown_text = 0x114;
    const Parts part = {self};
    make_as(0x63b780, self, own_scope, scope, name, a);
    self->at(0) = 0xf99eb0;
    self->at(4) = 0xf99e9c;
    part(0xd8) = nullptr;
    for (uint32_t at = 0xdc; at <= 0xfc; at += 4) part(at) = new_text(at == 0xe4 || at == 0xe8 ? 8 : 0x210);
    listen_once(scope, own_scope, 0x13ce9fc, 0);

    const auto kind = [animal] { return call<const uint32_t *>(0xb44ef0, animal); };
    const char *const species_name = name_at(kind()[1]);
    const Text species(species_name ? wide_text(species_name) : no_wide_text());
    {
        Window *title = nullptr;
        if (void *const p = memory(0x130)) {
            const SpeciesText called(species, 0x13cea18);
            title = call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x6ab4e0, p, 0, 0, called.found, 0x210);
        }
        part(0xd8) = title;
    }
    struct Labels {
        Text of[4];
        Labels() {
            for (Text &t : of) t.block = no_wide_text();
        }
    } labels;
    static const uint32_t label_names[4] = {0xf9a4b4, 0xf9a49c, 0xf9a484, 0xf9a46c};   // (size, weight, habitat, diet)
    for (int k = 0; k < 4; k++) {
        const NamedText ref(label_names[k]);
        const uint16_t *const chars = ref.chars();
        let_go(labels.of[k].block);
        labels.of[k].block = wide_or_none(chars);
    }
    const auto put = [self, part](uint32_t at, float left, float top, float right, float bottom) { Rows::put(part(at), self, {left, top, right, bottom}); };
    put(0xd8, 5, 105, 300, 120);
    static const struct { uint32_t at, what; float top, bottom; } lines[4] = {
        {0xdc, 0x13cea14, 90, 105}, {0xe0, 0x13ce9ec, 75, 90}, {0xe4, 0x13cea30, 30, 75}, {0xe8, 0x13ce9f8, 90, 120}};
    for (int k = 0; k < 4; k++) {
        const auto &l = lines[k];
        {
            const SpeciesText found(species, l.what);
            Text before, whole;
            change_text(part(l.at), shown_text, plus(plus(labels.of[k], before, name_at(kColon)), whole, found.chars()));
        }
        if (l.at == 0xe8) put(l.at, 300, l.top, 600, l.bottom);   // (the diet, above the figures)
        else put(l.at, 5, l.top, 300, l.bottom);
    }

    const auto written = [](void *number, Text *to, uint32_t how) { call<void, Text *, uint32_t>(0xbbf1d0, number, to, how); };
    const auto breeding = [animal] { return call<void *>(0xb36e30, animal); };
    const auto show = [part](uint32_t at, const Text &text) { change_text(part(at), shown_text, text); };
    const Figure gestation(0xf9a45c, "#GESTATION_MONTHS#", [&](Text *to) { written(breeding(), to, 8); });
    show(0xec, gestation.text);
    put(0xec, 300, 75, 600, 90);
    const Figure maturity(0xf9a430, "#MATURITY_YEARS#", [&](Text *to) { call<void, Text *, uint32_t>(0xbbee40, animal + 0xd8, to, 4); });
    show(0xf0, maturity.text);
    put(0xf0, 300, 60, 600, 75);
    const Figure litter(0xf9a408, "#AV_LITTER#", [&](Text *to) { written(breeding(), to, 7); });
    show(0xf4, litter.text);
    put(0xf4, 300, 45, 600, 60);
    Text rarity;
    {
        const NamedText ref(0xf9a3e8);
        rarity.block = wide_or_none(ref.chars());
    }
    {
        Text how_rare, before, whole;
        const Text *const of = call<const Text *, Text *>(0xb3c110, animal, &how_rare);
        change_text(part(0xf8), shown_text, plus(plus(rarity, before, name_at(kColon)), whole, *of));
    }
    put(0xf8, 300, 30, 600, 45);
    const Figure space(0xf9a3d4, "#MINSPACE#", [&](Text *to) { written((void *)(uintptr_t)kind()[0x2c / 4], to, 3); });
    show(0xfc, space.text);
    put(0xfc, 300, 15, 600, 30);
    Layout::sides(self, self->left, self->top, (Exact)self->left + 600.0f, (Exact)self->top + 120.0f);
    *(uint32_t *)0x10f2900 = 5;
    return self;
}
static const uint8_t animal_info_original[] = {0x6a, 0xff, 0x68, 0x4d, 0x57, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AnimalInfo::Build", 0xb4d870, animal_info_original, &animal_info_build, &g_animal_info);

// ---- WildAnimalPages::Build(this, scope, animal) (0xB504E0): the pages about one of Wild!'s animals, on the side bar ---------------------
// thiscall, ret 8, gives this: its constructor. An animal to be had only by the dart camera has that button alone.
static volatile long g_animal_pages;
static uint8_t *__fastcall animal_pages_build(uint8_t *self, void *, EditorScope *scope, uint8_t *animal) {
    g_animal_pages++;
    const uint32_t own_scope = 0x13cea10, listener = 0x24;
    enum { kPages = 5, kPageSize = 0x54 };
    uint32_t *const at = (uint32_t *)self;
    at[0] = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, side_bar());
    call<void, void *, void *>(0x7fade0, self + 0xc, animal ? animal + 4 : nullptr, self);
    call<void, uint32_t>(0xcd2b30, self + listener, game(0x10ec9e8));
    at[0] = 0xf9a134;
    at[1] = 0xf9a130;
    at[3] = 0xf9a128;
    at[9] = 0xf9a120;
    at[0x2c / 4] = (uint32_t)(uintptr_t)animal;
    Window *&view = *(Window **)(self + 0x30);
    view = new_in_scope(0x2d0, 0xf4c3b4, own_scope, 0xb4f560);
    struct Page {
        Opener opener;
        Window *button;                  // +0x50
    };
    static_assert(sizeof(Page) == kPageSize, "a page's opener and its button");
    Page *const pages = (Page *)(self + 0x34);
    static const struct { uint32_t called; Opener::Kind kind; uint32_t help, picture; } of[kPages] = {
        {0xf34b30, {0xf9a17c, 0xf9a168, 0xf9a13c}, 0xf9a6c4, 0x13005a4}, {0xf3766c, {0xf9a1c8, 0xf9a1b4, 0xf9a188}, 0xf9a6a8, 0x1301e78},
        {0xf485ac, {0xf9a214, 0xf9a200, 0xf9a1d4}, 0xf9a688, 0x1304044}, {0xf9a6e8, {0xf9a260, 0xf9a24c, 0xf9a220}, 0xf9a668, 0x12fa138},
        {0xf74e0c, {0xf9a2ac, 0xf9a298, 0xf9a26c}, 0xf9a64c, 0x12fe234}};
    for (int k = 0; k < kPages; k++) {
        pages[k].opener.make(side_bar(), animal, of[k].kind);
        pages[k].button = new_opener_button(&pages[k].opener, of[k].called, own_scope);
    }
    Window *&camera = *(Window **)(self + 0x1d8);
    camera = new_in_scope(0x140, 0xf9a6e0, own_scope, 0xb4f310, 0x11u, 0x120u, animal);
    listen_once(scope, own_scope, 0x1400128, listener);

    for (int k = 0; k < kPages; k++) set_help(pages[k].button, of[k].help, ask);
    set_help(camera, 0xf9a630, ask);
    // (the fourth twice and the fifth never: so the game has it)
    Window *const greyed[6] = {pages[0].button, pages[1].button, pages[2].button, pages[3].button, pages[3].button, camera};
    for (Window *w : greyed) {
        const NamedPicture picture(0xf5c790);
        call<void, uint32_t>(0x67ab80, w, picture.found[2]);
    }
    can_press(camera);
    call<void>(0xb35330, animal);
    const bool &taken = *(const bool *)(animal + 0xac);
    const bool only_seen = (animal[0xa8] & 4) && !taken;
    self[0x1dc] = only_seen;
    if (!only_seen && !taken) {
        for (int k = 0; k < kPages; k++) give_place(side_bar(), k, pages[k].button, of[k].picture);
        const uint8_t *const game_kind = *(const uint8_t *const *)(uintptr_t)game(0x1342708);
        if (!game_kind || !game_kind[0xa4]) call<void, uint32_t>(0xb4cdc0, self, game(0x10f2904));
    } else {
        give_place(side_bar(), 3, camera, 0x12ffc58);
    }
    call<void, Window *>(0x63a8e0, side_bar(), view);
    return self;
}
static const uint8_t animal_pages_original[] = {0x6a, 0xff, 0x68, 0xeb, 0x5d, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("WildAnimalPages::Build", 0xb504e0, animal_pages_original, &animal_pages_build, &g_animal_pages);

// ---- HeightTool::Build(this, scope, b) (0x8D0BF0): the tool that raises and lowers the land ----------------------------------------------
// thiscall, ret 8, gives this: its constructor. Five menus on the tool bar, each with what opens it and a button; then the ready-made shapes.
namespace {
struct Brush {                           // a shape's way up, or down
    float sign, strength, noise, noise2, width, power, steps, flat;
};
struct ShapeMenu {
    uint8_t pad0[0x13c];
    Window **buttons;                    // +0x13C
    Brush *first, *second;               // +0x140
    uint32_t *has_second;                // +0x148
};
void ready_made(ShapeMenu *menu, int place, uint32_t called, const Brush &first, const Brush *second = nullptr) {
    const Text text(wide_text(name_at(called)));
    ((void(__fastcall *)(Window *, ShapeMenu *, const Text *))0x8dc760)(menu->buttons[place], menu, &text);
    menu->has_second[place] = second != nullptr;
    menu->first[place] = first;
    if (second) menu->second[place] = *second;
}
}   // namespace
static volatile long g_height_tool;
static uint8_t *__fastcall height_tool_build(uint8_t *self, void *, EditorScope *scope, uint32_t b) {
    g_height_tool++;
    const uint32_t own_scope = 0x1311644, radius_shown = 0x10f0ae8;
    uint32_t *const at = (uint32_t *)self;
    const auto part = [self](uint32_t offset) -> Window *& { return *(Window **)(self + offset); };
    at[0] = 0xf2694c;
    call<void, void *>(0x63d060, self + 4, tool_bar());
    at[0] = 0xf7b44c;
    at[1] = 0xf7b448;
    at[3] = b;
    Window *const editor = part(0x10) = new_in_scope(0x1b0, 0xf34420, own_scope, 0x8e2300);
    void *const brush = self + 0x14;
    call<void>(0x8defc0, brush);
    part(0x60) = new_in_scope(0x100, 0xf327d8, own_scope, 0x8cd720);
    static const Opener::Kind opens_mode = {0xf7b6cc, 0xf7b6b8, 0xf7b68c}, opens_shapes = {0xf7b7b0, 0xf7b79c, 0xf7b770},
                              opens_smooth = {0xf7b764, 0xf7b750, 0xf7b724}, opens_vertex = {0xf7b718, 0xf7b704, 0xf7b6d8};
    // (a menu, its opener and its button are kept next to each other)
    const auto opened_by = [&part](uint32_t menu, const Opener::Kind &kind, uint32_t called) {
        Opener *const opener = (Opener *)memory(sizeof(Opener));
        if (opener) opener->make(tool_bar(), part(menu), kind);
        *(Opener **)&part(menu + 4) = opener;
        part(menu + 8) = new_opener_button(opener, called, own_scope);
    };
    part(0x64) = new_in_scope(0x13c, 0xf7c148, own_scope, 0x8d0370, editor);
    opened_by(0x64, opens_mode, 0xf7c13c);
    part(0x70) = new_in_scope(0x150, 0xf7c130, own_scope, 0x8ce120, editor, brush, 1u, 4u, 1u);
    opened_by(0x70, opens_shapes, 0xf7c124);
    part(0x7c) = new_in_scope(0x150, 0xf7c118, own_scope, 0x8ce120, editor, brush, 0u, 3u, 0u);
    opened_by(0x7c, opens_shapes, 0xf7c10c);
    part(0x88) = new_in_scope(0x16c, 0xf7c100, own_scope, 0x8ce810, editor, brush);
    opened_by(0x88, opens_smooth, 0xf7c0f0);
    part(0x94) = new_in_scope(0x154, 0xf7c0e4, own_scope, 0x8cf4c0, radius_shown, part(0x60));
    opened_by(0x94, opens_vertex, 0xf7c0d4);
    if (!scope) registered_now(own_scope);

    Window *const radius = part(0x60);
    call<void, float, float>(0x8cd470, radius, 1.0f, 50.0f);
    call<void, uint32_t>(0x8cd440, radius, radius_shown);
    set_tooltip(radius, 0xf7b2ac);
    call<void, Window *>(0x63a8e0, tool_bar(), part(0x60));
    part(0x10)->at(0x13c) = (uint32_t)(uintptr_t)brush;
    part(0x10)->at(0x12c) = radius_shown;
    static const uint32_t tips[5][2] = {{0x9c, 0xf7c0c4}, {0x6c, 0xf7c0a8}, {0x90, 0xf7c088}, {0x84, 0xf7c06c}, {0x78, 0xf7c050}};
    for (const auto &t : tips) set_tooltip(part(t[0]), t[1]);
    static const struct { uint32_t place, button, picture; } places[5] = {
        {0, 0x6c, 0xf7c038}, {2, 0x9c, 0xf7c02c}, {3, 0x90, 0xf7c010}, {4, 0x78, 0xf7bff8}, {5, 0x84, 0xf7bfe0}};
    for (const auto &p : places) {
        const NamedPicture picture(p.picture);
        give_place(tool_bar(), p.place, part(p.button), (uint32_t)(uintptr_t)picture.found);
    }

    static const Brush crater = {-1.0f, 0.4f, 0.4f, 0.1f, 1.75f, 0.6f, 3.95f, 1.0f}, canyon = {-1.0f, 0.2f, 0, 0, 1.0f, 0, 1.0f, 0},
                       canyon_bed = {1.0f, 0.2f, 0.8f, 0, 1.0f, 0, 1.0f, 0}, ditch = {-1.0f, 0.05f, 0, 0, 0.35f, 1.5f, 0, 0},
                       ridge = {1.0f, 0.5f, 0.6f, 0, 1.0f, -0.2f, 1.0f, 0}, ridge_top = {1.0f, 0.1f, 0.2f, 0, 1.0f, 0, 1.0f, 0},
                       mountain = {1.0f, 0.2f, 0, 0, 0.1f, 3.15f, 0.05f, 1.0f}, mesa = {1.0f, 0.1f, 0.8f, 0, 1.0f, 0, 1.0f, 0},
                       hill = {1.0f, 0.025f, 0, 0, 1.0f, -0.35f, 1.0f, 0};
    ShapeMenu *const lower = (ShapeMenu *)part(0x7c);
    ready_made(lower, 0, 0xf7bfc0, crater);
    ready_made(lower, 1, 0xf7bfa0, canyon, &canyon_bed);
    ready_made(lower, 2, 0xf7bf80, ditch);
    ShapeMenu *const raise = (ShapeMenu *)part(0x70);
    ready_made(raise, 0, 0xf7bf60, ridge, &ridge_top);
    ready_made(raise, 1, 0xf7bf3c, mountain);
    ready_made(raise, 2, 0xf7bf1c, mesa);
    ready_made(raise, 3, 0xf7befc, hill);
    return self;
}
static const uint8_t height_tool_original[] = {0x6a, 0xff, 0x68, 0xd6, 0x76, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("HeightTool::Build", 0x8d0bf0, height_tool_original, &height_tool_build, &g_height_tool);

// ---- TopBar::Build(this, scope, name) (0x655500): the bar along the bottom of the screen -----------------------------------------------
// thiscall, ret 8, gives this: its constructor. The time's buttons, money, guests, the park's rating, the weather and the date.
namespace {
enum { kOverTheScreen = 5, kFromTheLeft = 7 };
void on_press(Window *w, uint32_t what, Window *self) {
    w->at(0x13c) = what;
    w->at(0x140) = (uint32_t)(uintptr_t)self;
}
void set_same_look(Window *w, const NamedPicture &picture) { set_looks(w, picture.room[2], picture.room[2]); }
Window *new_time_button(Window *self, uint32_t own_scope, uint32_t called, uint32_t speed) {
    void *const p = memory(0x148);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(called)));
    Text full;
    const Text *const named = call<const Text *, const Text *, Window *, uint32_t>(0x6a39d0, &full, &text, self, game(own_scope));
    return call<Window *, uint32_t, uint32_t, const Text *, uint32_t>(0x62e550, p, speed, 0, named, 0x27);
}
}   // namespace
static volatile long g_top_bar;
static Window *__fastcall top_bar_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_top_bar++;
    const uint32_t own_scope = 0x12f8080, listener = 0xf4, pressed = 0x655480, not_heard = 0x18;
    const float width = 678.0f, height = 26.0f;
    const Parts part = {self};
    name_window(self, own_scope, scope, name);
    call<void>(0x441030, &self->at(0xd4));
    call<void>(0x4535c0, &self->at(0xe4));
    hears(self, listener);
    self->at(0) = 0xf4ce78;
    self->at(4) = 0xf4ce60;
    self->at(0xd4) = 0xf4ce5c;
    self->at(0xe4) = 0xf4ce54;
    self->at(0xf4) = 0xf4ce4c;
    const auto named = [self](uint32_t size, uint32_t called, uint32_t maker, auto... a) { return new_named_in(self, own_scope, size, called, maker, a...); };
    part(0xfc) = new_picture(0xf4ce34, 0);
    part(0x100) = new_picture(0xf4ce1c, 0);
    part(0x104) = new_picture(0xf4ce04, 0);
    part(0x108) = named(0x19c, 0xf4cdf0, 0x631740, 4.712389f);   // (three quarters of a turn)
    part(0x10c) = named(0x16c, 0xf4cdd8, 0x6ed4f0);
    part(0x110) = new_time_button(self, own_scope, 0xf407f4, 0x17);
    part(0x114) = new_time_button(self, own_scope, 0xf4cdcc, 0x16);
    part(0x118) = new_time_button(self, own_scope, 0xf4cdb8, 0x15);
    part(0x11c) = new_time_button(self, own_scope, 0xf4cda0, 0x14);
    part(0x120) = named(0x158, 0xf4cd98, 0x5f9660, 0u);
    part(0x124) = named(0x158, 0xf4cd88, 0x5f9660, 9u);
    part(0x128) = new_picture(0xf4cd78, 1);
    part(0x12c) = named(0x110, 0xf4cd68, 0x6a3750, 0u);
    part(0x130) = new_picture(0xf4cd58, 1);
    part(0x134) = named(0x158, 0xf4cd4c, 0x5f9660, 10u);
    part(0x138) = new_picture(0xf4cd38, 1);
    part(0x13c) = new_picture(0xf4cd24, 1);
    part(0x140) = new_picture(0xf4cd18, 1);
    part(0x144) = named(0x118, 0xf4cd0c, 0x6ab2a0, 0x210u);
    part(0x148) = named(0x13c, 0xf4ccf8, 0x67be80, 0x34b704u, 0x101u);
    part(0x14c) = named(0x148, 0xf44724, 0x98c4d0);
    part(0x150) = named(0x148, 0xf4cce8, 0xb70cb0);
    *(TextBlock **)&self->at(0x154) = no_wide_text();
    *(Window **)(manager() + 0x24) = self;
    listen_once(scope, own_scope, 0x1400128, listener);

    const float left = kept((Layout::width(screen()) - width) * 0.5f), top = kept((Exact)screen()->bottom - height);
    const NamedPicture pause(0xf4ccdc);
    set_same_look(part(0x110), pause);
    // the frame's left, as much middle as its picture has, and its right for what is left over
    Rows::put(part(0xfc), self, {0, 0, 300.0f, height}, kFromTheLeft);
    const float *const middle = (const float *)field<uint8_t>(field<void>(part(0x100), 0xcc), 0xc) + 2;
    put_box(part(0x100), self, part(0xfc)->right, 0, *middle, height, kFromTheLeft);
    const float last = part(0x100)->right;
    put_box(part(0x104), self, last, 0, (Exact)width - last, height, kFromTheLeft);
    sides_from_corner(part(0x108), 16.0f, 16.0f);
    set_tooltip(part(0x108), 0xf4ccc4);
    sides_from_corner(part(0x10c), 16.0f, 16.0f);
    const auto time_button = [&](uint32_t at, const NamedPicture &picture) {
        set_same_look(part(at), picture);
        on_press(part(at), pressed, self);
    };
    set_tooltip(part(0x110), 0xf4ccb0);
    time_button(0x110, pause);
    set_tooltip(part(0x114), 0xf4cc9c);
    const NamedPicture play(0xf4cc88);
    time_button(0x114, play);
    set_tooltip(part(0x118), 0xf4cc70);
    const NamedPicture fast(0xf4cc60);
    time_button(0x118, fast);
    set_tooltip(part(0x11c), 0xf4cc40);
    const NamedPicture faster(0xf4cc28);
    time_button(0x11c, faster);

    const auto edge = [&part](uint32_t at) { call<void, uint32_t, uint32_t>(0x6a9e50, part(at), 0x40, 0x40); };
    const auto white = [&part](uint32_t at) { part(at)->at(0xe0) = 0xffffffff; };
    edge(0x120);
    white(0x120);
    edge(0x124);
    white(0x124);
    part(0x124)->at(0x94) &= ~not_heard;
    Window *const rating = part(0x12c);
    rating->at(0x10c) = scenario() + 0x128;
    rating->at(0x104) = 0x59ffffff;
    rating->at(0x108) = 0xff00cc33;
    call<void, float, float>(0x6a2b80, rating, 0, 1000.0f);
    number(rating, 0xfc) = 1.0f;
    number(rating, 0x100) = 1.0f;
    edge(0x134);
    white(0x134);
    Window *const date = part(0x144);
    edge(0x144);
    set_c_text(date, 0xf4cc0c);          // (as long a date as there is)
    white(0x144);
    {
        float room[4];
        const float tall = Rows::size(date, room)[1];
        sides_from_corner(date, 210.0f, tall);
    }
    call<void, uint32_t, uint32_t>(0x6a9e50, date, 6, 2);
    date->at(0x94) &= ~not_heard;
    {
        const NamedPicture guests(game(0x1103c7c) ? 0xf4cc00 : 0xf4cbe8);
        call<void, uint32_t, uint32_t>(0x67b800, part(0x148), guests.found[2], 0);
    }
    for (uint32_t at = 0x148; at <= 0x150; at += 4) sides_from_corner(part(at), 16.0f, 16.0f);
    put_box(self, screen(), left, top, width, height, kOverTheScreen);
    return self;
}
static const uint8_t top_bar_original[] = {0x6a, 0xff, 0x68, 0x29, 0x51, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TopBar::Build", 0x655500, top_bar_original, &top_bar_build, &g_top_bar);

// ---- what the ride camera's and the dart camera's windows share --------------------------------------------------------------------------
namespace {
enum { kCameraMode = 0x16, kOtherCameraMode = 0x17, kViewNumbers = 0x60, kViewNumbersKept = 2 };
// the numbers the view is drawn by: as they were, and all but the first two halved
void halve_view(uint32_t *as_they_were) {
    float *const numbers = (float *)0x10f07b8;
    memcpy(as_they_were, numbers, kViewNumbers * 4);
    for (int k = kViewNumbersKept; k < kViewNumbers; k++) numbers[k] = kept((Exact)numbers[k] * 0.5f);
}
void leave_windows() {
    void *const m = manager();
    if (m) call<void, uint32_t>(0x6595d0, m, 3);
    ((void(__fastcall *)(uint8_t))0x642c50)(0);
    ((void(__cdecl *)())0x6a6760)();
}
uint8_t smoothed() { return game(0x10edcf8) != 0; }
void no_smoothing() { ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(0x48, 0); }
struct Modes {
    uint8_t pad0[0x74];
    uint32_t now;
};
Modes *modes() { return (Modes *)(uintptr_t)game(0x1106c48); }
void camera_mode() {
    call<void, uint32_t, uint32_t>(0x440bf0, modes(), kCameraMode, 1);
    const float nudge[3] = {0.1f, 0.1f, 0.1f};
    void *const view = (void *)(uintptr_t)game(0x13429a8);
    call<void, const float *>(0xa62f30, view ? view : ((void *(__cdecl *)())0xa63450)(), nudge);
}
// the panel of buttons, at the screen's top right
struct CameraPanel {
    Window *self, *panel;
    static void look(Window *w) {
        set_larger(w);
        set_smaller(w);
        can_press(w);
    }
    void put(Window *w, float x) const { put_at(w, panel, x, 10.0f); }
    void pin(Window *w, float x) const {
        look(w);
        set_icon(w, 0x1302914, 1);
        set_picture(w, 0x13038dc, 1);
        says(w, 0x12fc928);
        sides_from_corner(w, 16.0f, 16.0f);
        put(w, x);
    }
    static void quit(Window *w) {
        look(w);
        set_icon_named(w, 0xf36af4, 1);
        set_picture(w, 0x13038dc, 1);
    }
    // one that goes to the view before or after: whether there is one, by the camera itself
    static void step(Window *w, void *camera, uint32_t is_there, uint32_t icon) {
        look(w);
        call<void, uint32_t, uint32_t>(0x67b3c0, w, own<uint32_t>(camera, is_there), 1);
        call<void, uint32_t>(0x67b4c0, w, icon);
        set_picture(w, 0x13038dc, 1);
    }
    void put_step(Window *w, float x) const {
        put(w, x);
        sides_from_corner(w, 32.0f, 32.0f);
    }
    void place(float wide, float tall, Exact margin, Exact panel_wide, Exact panel_tall) const {
        put_box(self, screen(), (Exact)wide - panel_wide, -margin, panel_wide, panel_tall, 4);
        const float at[2] = {0, (float)margin};
        call<void, const float *>(0x6acd70, self, at);
    }
    static void whole(Window *filter, float wide, float tall) { Rows::put(filter, screen(), {0, 0, wide, tall}, kOverTheScreen); }
    static void title(Window *w, void *camera) {
        Text text;
        call<void, const Text *>(0x41bea0, w, own<const Text *>(camera, 0x4c, &text));
    }
};
const uint32_t kPressedText = 0x124;     // (what a button says when it can't be pressed)
}   // namespace

// ---- DartCam::Build(this, scope, name, a, camera) (0xB05430): the dart camera's window -------------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. When the camera can't be had it says so and stops there.
static volatile long g_dart_cam;
static Window *__fastcall dart_cam_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, uint8_t *game_view) {
    g_dart_cam++;
    const uint32_t own_scope = 0x13ce698, listener = 0xd4;
    const Parts part = {self};
    uint8_t *const bytes = (uint8_t *)self;
    name_window(self, own_scope, scope, name);
    hears(self, listener);
    self->at(0) = 0xf96fb0;
    self->at(4) = 0xf96f98;
    self->at(0xd4) = 0xf96f90;
    self->at(0xdc) = (uint32_t)(uintptr_t)game_view;
    part(0x120) = new_text();
    static const uint32_t called[4] = {0xf973d0, 0xf973c4, 0xf973b4, 0xf973a4};   // (pin, quit, back, on)
    for (uint32_t k = 0; k < 4; k++) part(0x124 + 4 * k) = new_in_scope(0x13c, called[k], own_scope, 0x67be80, 0xd776eu + k, 0x120u);
    part(0x134) = new_picture(0xf36b18, 0);
    part(0x138) = new_in_scope(0xe0, 0xf97390, own_scope, 0xb01e70);
    self->at(0x13c) = 3;
    self->at(0x140) = 0;
    self->at(0x144) = 0;
    bytes[0x148] = 0;
    uint8_t &refused = bytes[0x2d0], &closing = bytes[0x2d1];
    refused = 0;
    closing = 0;
    bytes[0x2d2] = 0;
    self->at(0x2dc) = 0;
    bytes[0x2e0] = 0;
    bytes[0x2e1] = 1;
    self->at(0x2e4) = kCameraMode;
    bytes[0x2e8] = 1;
    listen_once(scope, own_scope, 0x1400128, listener);

    if (!game_view) {
        closing = 1;
        return self;
    }
    *(Window **)(game_view + 0x40) = self;
    void *const camera = game_view + 0xc;
    refused = own<uint8_t>(camera, 0x1c, a) == 0;
    if (refused) {
        closing = 1;
        return self;
    }
    const float panel_wide = *(const float *)0x10f26fc, panel_tall = *(const float *)0x10f2700, margin = *(const float *)0x10ee428;
    const CameraPanel panel = {self, part(0x134)};
    Rows::put(panel.panel, self, {0, 0, panel_wide, (float)((Exact)panel_tall * 0.5f)});
    add_to(part(0x120), panel.panel);
    const float tall = kept(Layout::height(screen())), wide = kept(Layout::width(screen()));
    panel.place(wide, tall, margin, panel_wide, panel_tall);
    panel.pin(part(0x124), 10.0f);
    panel.quit(part(0x128));
    says(part(0x128), 0x130009c);
    panel.put(part(0x128), 32.0f);

    const Text on(kept_text(0x12ff1e0)), back(kept_text(0x12fcea8));
    const auto step = [&](uint32_t at, uint32_t is_there, uint32_t icon, const Text &help, float x) {
        panel.step(part(at), camera, is_there, icon);
        call<void, const Text *>(0x6ae070, part(at), &help);
        panel.put_step(part(at), x);
        change_text(part(at), kPressedText, Text(kept_text(0x12fc1dc)));
    };
    step(0x12c, 0x38, 0x13009e8, back, 72.0f);
    step(0x130, 0x3c, 0x12f88b8, on, 112.0f);
    panel.whole(part(0x138), wide, tall);
    panel.title(part(0x120), camera);
    leave_windows();
    halve_view(&self->at(0x150));
    bytes[0x2e1] = smoothed();
    no_smoothing();
    call<void, uint32_t>(0xb03c60, self, 1);
    if (modes() && modes()->now != kCameraMode) {
        self->at(0x2e4) = modes()->now;
        camera_mode();
    }
    // the cross hairs, piece by piece
    enum { kPieces = 16 };
    static const uint32_t background = 0xf9737c;
    static const uint32_t pieces[kPieces] = {background, background, background, background, background, 0xf97368,   0xf97350,   background,
                                             background, 0xf9733c,   0xf97328,   background, background, background, background, background};
    for (uint32_t k = 0; k < kPieces; k++) part(0xe0 + 4 * k) = new_picture(pieces[k], 0);
    return self;
}
static const uint8_t dart_cam_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa2, 0xf3, 0xe8, 0x00, 0x64};
REWRITE("DartCam::Build", 0xb05430, dart_cam_original, &dart_cam_build, &g_dart_cam);

// ---- RideCam::Build(this, scope, name, a, camera) (0x503F60): the ride camera's window -------------------------------------------------
// thiscall, ret 0x10, gives this: its constructor. As the dart camera's, with buttons for the rides before and after too.
static volatile long g_ride_cam;
static Window *__fastcall ride_cam_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t a, void *camera) {
    g_ride_cam++;
    const uint32_t own_scope = 0x12f5048, listener = 0xd4;
    const float apart = 40.0f;
    const Parts part = {self};
    uint8_t *const bytes = (uint8_t *)self;
    name_window(self, own_scope, scope, name);
    hears(self, listener);
    self->at(0) = 0xf368e8;
    self->at(4) = 0xf368d4;
    self->at(0xd4) = 0xf368cc;
    bytes[0xdc] = 1;
    part(0xe0) = new_text();
    static const uint32_t called[7] = {0xf36b88, 0xf36b7c, 0xf36b6c, 0xf36b5c, 0xf36b4c, 0xf36b3c, 0xf36b2c};   // (pin, quit, kind, views, rides)
    for (uint32_t k = 0; k < 7; k++) part(0xe4 + 4 * k) = new_in_scope(0x13c, called[k], own_scope, 0x67be80, 0xd776eu + k, 0x120u);
    self->at(0x100) = 0;
    self->at(0x104) = 0;
    number(self, 0x10c) = 10.0f;
    bytes[0x110] = 0;
    part(0x114) = new_picture(0xf36b18, 0);
    part(0x118) = new_in_scope(0xe0, 0xf36b04, own_scope, 0x503d10);
    self->at(0x11c) = (uint32_t)(uintptr_t)camera;
    uint8_t &refused = bytes[0x120], &closing = bytes[0x121];
    refused = 0;
    closing = 0;
    self->at(0x124) = 3;
    self->at(0x128) = 0;
    self->at(0x12c) = 0;
    bytes[0x2b0] = 0;
    self->at(0x2bc) = 0;
    bytes[0x2c0] = 0;
    bytes[0x2c1] = 1;
    bytes[0x2c2] = 0;
    listen_once(scope, own_scope, 0x1400128, listener);

    if (!camera) {
        closing = 1;
        return self;
    }
    *(Window **)((uint8_t *)camera + 0x18) = self;
    refused = own<uint8_t>(camera, 0x1c, a) == 0;
    if (refused) {
        closing = 1;
        return self;
    }
    const float panel_wide = *(const float *)0x10ee430, panel_tall = *(const float *)0x10ee434, margin = *(const float *)0x10ee428;
    const Exact with_more = (Exact)*(const int32_t *)&self->at(0x108) * apart + panel_wide;   // (+0x108: how many buttons more)
    const CameraPanel panel = {self, part(0x114)};
    Rows::put(panel.panel, self, {0, 0, (float)with_more, (float)((Exact)panel_tall * 0.5f)});
    add_to(part(0xe0), panel.panel);
    const float tall = kept(Layout::height(screen())), wide = kept(Layout::width(screen()));
    panel.place(wide, tall, margin, with_more, panel_tall);
    float x = number(self, 0x10c);
    panel.pin(part(0xe4), x);
    x = kept((Exact)x + 22.0f);
    panel.quit(part(0xe8));
    {
        Text help;
        call<void, const Text *>(0x6ae070, part(0xe8), own<const Text *>(camera, 0x58, &help));
    }
    panel.put(part(0xe8), x);
    x = kept((Exact)x + apart);
    panel.look(part(0xec));
    set_picture(part(0xec), 0x13038dc, 1);
    panel.put(part(0xec), x);
    const auto view_step = [&](uint32_t at, uint32_t is_there, uint32_t icon, uint32_t tip) {
        x = kept((Exact)x + apart);
        panel.step(part(at), camera, is_there, icon);
        says(part(at), tip);
        panel.put_step(part(at), x);
        change_text(part(at), kPressedText, Text(kept_text(0x12fc1dc)));
    };
    view_step(0xf0, 0x38, 0x13009e8, 0x1303324);
    view_step(0xf4, 0x3c, 0x12f88b8, 0x12fe774);

    x = kept((Exact)x + apart);
    Text ride;                           // (its name, put in each of three texts)
    own<void>(camera, 0x54, &ride);
    Text after(kept_text(0x12fe744)), before(kept_text(0x12f9b3c)), no_other(kept_text(0x12fc540));
    Text *const texts[3] = {&after, &before, &no_other};
    for (Text *t : texts) {
        const Text place(wide_text(name_at(0xf28e58)));
        put_in(*t, place, ride);
    }
    const auto ride_step = [&](uint32_t at, uint32_t is_there, uint32_t icon, const Text &help) {
        panel.step(part(at), camera, is_there, icon);
        call<void, const Text *>(0x6ae070, part(at), &help);
        panel.put_step(part(at), x);
        change_text(part(at), kPressedText, no_other);
    };
    ride_step(0xf8, 0x40, 0x1304dd4, before);
    x = kept((Exact)x + apart);
    ride_step(0xfc, 0x44, 0x12fc12c, after);
    call<void, uint32_t>(0x5027d0, self, 0);
    panel.whole(part(0x118), wide, tall);
    panel.title(part(0xe0), camera);
    call<void>(0x5036d0, self);
    halve_view(&self->at(0x130));
    leave_windows();
    bytes[0x2c1] = smoothed();
    no_smoothing();
    call<void, uint32_t>(0x501da0, self, 1);
    if (modes() && modes()->now == kOtherCameraMode) {
        bytes[0x2c2] = 1;
        camera_mode();
    }
    return self;
}
static const uint8_t ride_cam_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xb0, 0x94, 0xe1, 0x00, 0x64};
REWRITE("RideCam::Build", 0x503f60, ride_cam_original, &ride_cam_build, &g_ride_cam);

// ---- FrontScreen::HoverText(this, out, how) (0xA49AB0): what the game's menu says of the button under the mouse -------------------------
// thiscall, ret 8, gives out: its name (0) or what it does (1); nothing for any other, but for a saved game in the list.
namespace {
enum HoverKind { kItsName, kWhatItDoes };
bool under_the_mouse(Window *w) { return w->at(0x94) >> 5 & 1; }
}   // namespace
static volatile long g_hover_text;
static Text *__fastcall hover_text(uint8_t *self, void *, Text *out, uint32_t how) {
    g_hover_text++;
    const uint32_t empty = 0xf264ad, tutorial = 0x31c;
    const auto part = [self](uint32_t at) { return *(Window **)(self + at); };
    static const struct { uint32_t at, name, does; } buttons[18] = {
        {0x2b8, 0x1303834, 0x12fec30}, {0x310, 0x12fe178, 0x1304730}, {0x254, 0x12fb100, 0x1302174}, {0x2ac, 0x1302708, 0x12fb5b4}, {0x320, 0x12f9554, 0x12fca80},
        {0x328, 0x13034b4, 0x1302270}, {0x318, 0x12f8930, 0x12fb970}, {tutorial, 0x12fa904, 0},     {0x324, 0x12fce00, 0x12fdfd4}, {0x330, 0x12f9ce0, 0x12f9a94},
        {0x334, 0x130029c, 0x12fa31c}, {0x344, 0x13015a4, 0x12fe1e8}, {0x348, 0x12fac84, 0x12fe3e0}, {0x350, 0x130419c, 0x12fbc80}, {0x354, 0x12fbdec, 0x12fc850},
        {0x358, 0x13055d8, 0x1305220}, {0x338, 0x12fadd4, 0x12fff1c}, {0x33c, 0x12fba6c, 0x12fb640}};
    if (how <= kWhatItDoes)
        for (const auto &b : buttons)
            if (under_the_mouse(part(b.at))) {
                out->block = how == kWhatItDoes && b.at == tutorial ? wide_text(name_at(empty)) : kept_text(how == kItsName ? b.name : b.does);
                return out;
            }
    // the rows of a list, each with a button of its own
    const int32_t &rows = *(const int32_t *)(self + 0x22c);
    for (int32_t k = 0; k < rows; k++) {
        const auto row = [self, k] { return (*(Window ***)(self + 0x228))[k]; };
        if (under_the_mouse(*(Window **)&row()->at(0x178))) {
            out->block = kept_text(how == kItsName ? 0x1304864 : 0x12fe5d8);
            return out;
        }
        const Text text(no_wide_text());
        if (call<uint8_t, const Text *>(0xa58af0, row(), &text)) {
            out->block = how == kItsName ? text.shared() : wide_text(name_at(empty));
            return out;
        }
    }
    if (how != kItsName) {
        out->block = wide_text(name_at(empty));
        return out;
    }
    // nothing is under the mouse: the page that is open
    const uint32_t open = game(0x13428fc);
    const auto is = [&](uint32_t at) { return open == *(const uint32_t *)(self + at); };
    if (is(0x314)) out->block = kept_text(0x12fc7c4);
    else if (is(0x32c)) out->block = kept_text(0x1302db4);
    else if (is(0x250)) out->block = kept_text(0x1301d30);
    else if (is(0x230)) out->block = kept_text(0x1303d90);
    else if (is(0x244)) {
        const NamedText choose(0xf8e434);
        out->block = wide_or_none(choose.chars());
    } else out->block = kept_text(0x12fa744);
    return out;
}
static const uint8_t hover_text_original[] = {0x6a, 0xff, 0x68, 0xca, 0xfa, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FrontScreen::HoverText", 0xa49ab0, hover_text_original, &hover_text, &g_hover_text);

// ---- Platform::Piece(this, piece; ends) (0x5CE1D0): the model for a piece of a station's platform -------------------------------------------
// fastcall, ret 4: looked for by its name and what it is at the end of, with less and less asked; none gives 0, told to the developers.
namespace {
enum PieceEnds { kStart = 1, kEnd = 2, kStairLeft = 4, kStairRight = 8, kTrackStart = 0x10, kTrackEnd = 0x20 };
struct PlatformPiece {
    uint8_t pad0[0x10];
    int32_t kind;                        // +0x10
    uint32_t pad14, flags;               // +0x18
    uint8_t pad1c[0xe0 - 0x1c];
    const char *called;                  // +0xE0
    int32_t version;                     // +0xE4
    uint8_t pade8[0x16c - 0xe8];
    int32_t overlay;                     // +0x16C
};
struct NamePart : Text {                 // (nothing, till it is said)
    NamePart() : Text(no_wide_text()) {}
    void is(const char *name) {
        let_go(block);
        block = wide_text(name);
    }
};
}   // namespace
static volatile long g_platform_piece;
static void *__fastcall platform_piece(void *self, const PlatformPiece *piece, uint32_t ends) {
    g_platform_piece++;
    enum { kPlatform = 3, kAlsoPlatform = 0x40, kHasOverlay = 0x400000 };
    if (piece->kind != kPlatform && !(piece->flags & kAlsoPlatform)) return nullptr;
    Text base;
    call<void, Text *>(0x5ce020, self, &base);
    if (!base.block->length) return nullptr;
    NamePart kind;
    if (piece->called) kind.is(piece->called);
    else if ((ends & kStart) && (ends & kEnd)) kind.is("StartEnd");
    else if (ends & kStart) kind.is("Start");
    else if (ends & kEnd) kind.is("End");
    else kind.is("Middle");
    NamePart stairs;
    if ((ends & kStairLeft) && (ends & kStairRight)) stairs.is("2stair");
    else if (ends & kStairLeft) stairs.is("1stairLeft");
    else if (ends & kStairRight) stairs.is("1stairRight");
    NamePart track;
    if ((ends & kTrackStart) && (ends & kTrackEnd)) track.is("trackStartEnd");
    else if (ends & kTrackStart) track.is("trackStart");
    else if (ends & kTrackEnd) track.is("trackEnd");
    NamePart overlay;
    const int32_t over = (piece->flags & kHasOverlay) && piece->version >= 3 ? piece->overlay : 0;
    if (over == 1) overlay.is(name_at(0xf3f50c));
    else if (over == 2) overlay.is(name_at(0xf3f510));

    const auto look_for = [self](const Text &name) { return call<void *, const Text *>(0x5ce040, self, &name); };
    Text whole;
    {
        Text a, b, c;
        plus(plus(plus(plus(base, a, kind), b, stairs), c, track), whole, overlay);
    }
    if (void *const found = look_for(whole)) return found;
    Text no_track;
    {
        Text a, b;
        plus(plus(plus(base, a, kind), b, stairs), no_track, overlay);
    }
    if (void *const found = look_for(no_track)) return found;
    Text no_kind;
    {
        Text a, b;
        plus(plus(plus(base, a, stairs), b, track), no_kind, overlay);
    }
    if (void *const found = look_for(no_kind)) return found;
    Text least;
    {
        Text a;
        plus(plus(base, a, stairs), least, overlay);
    }
    if (void *const found = look_for(least)) return found;
    if (*(const uint8_t *)0x12f560c) {
        Text message;
        {
            const char *const close = name_at(0xf3cb10), *const also = name_at(0xf3f4c8);
            Text own_name;
            const Text &named = *call<const Text *, Text *>(0x5a4a90, self, &own_name);
            Text t[11];
            const Text *so_far = ((const Text *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&t[0], name_at(0xf3f4e8), &whole);
            so_far = &plus(*so_far, t[1], name_at(0xf3f4d8));
            so_far = &plus(*so_far, t[2], named);
            so_far = &plus(*so_far, t[3], also);
            so_far = &plus(*so_far, t[4], no_track);
            so_far = &plus(*so_far, t[5], close);
            so_far = &plus(*so_far, t[6], also);
            so_far = &plus(*so_far, t[7], no_kind);
            so_far = &plus(*so_far, t[8], close);
            so_far = &plus(*so_far, t[9], also);
            so_far = &plus(*so_far, t[10], least);
            plus(*so_far, message, close);
        }
        const Text title(wide_text("missing sid for platform"));
        ((void(__fastcall *)(const Text *, const Text *))0x468450)(&message, &title);
    }
    return nullptr;
}
static const uint8_t platform_piece_original[] = {0x6a, 0xff, 0x68, 0x7b, 0x55, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Platform::Piece", 0x5ce1d0, platform_piece_original, &platform_piece, &g_platform_piece);

// ---- VIP::Condition(this, out, kind) (0x6F3750): one of the things a VIP asks for, in words ----------------------------------------------
// thiscall, ret 8, gives out. Of the conditions of a kind (kind 0: when the VIP comes) only the first there is.
namespace {
struct Vip {                             // (as this reads one)
    uint8_t pad0[0xd4];
    float litter, happiness;             // +0xD4
    uint8_t paddc[0xe8 - 0xdc];
    uint32_t theme;                      // +0xE8
    uint8_t padec[8];
    int32_t coasters;                    // +0xF4
    float coasters_excitement;
    uint8_t padfc[8];
    float breakdowns, autographs;        // +0x104
    uint32_t pad10c;
    float dung;                          // +0x110
    uint32_t pad114;
    int32_t animals;                     // +0x118
    Text species;                        // +0x11C
    int32_t galleries;                   // +0x120
    float galleries_excitement;
    uint8_t pad128[0x13c - 0x128];
    uint32_t arrives;                    // +0x13C
};
enum Wish {
    kLitter = 1, kHappiness = 2, kFireworks = 4, kTheme = 8, kCoasters = 0x10, kBreakdowns = 0x20, kAutographs = 0x40, kPool = 0x80, kDung = 0x100, kAnimals = 0x200, kGalleries = 0x400
};
struct NamedWords : Text {               // one of the game's texts, a copy
    explicit NamedWords(uint32_t name) {
        const NamedText ref(name);
        block = wide_or_none(ref.chars());
    }
};
// how many of something: words of their own for one, two and three
void how_many(Text *out, int32_t n, const uint32_t (&words)[4]) {
    if (n >= 1 && n <= 3) {
        const NamedText ref(words[n - 1]);
        out->block = wide_or_none(ref.chars());
        return;
    }
    enum { kMost = 128 };
    uint16_t format[kMost], whole[kMost];
    const NamedWords words_for_more(words[3]);
    ((void(__fastcall *)(uint16_t *, const Text *))0xcd21a0)(format, &words_for_more);
    ((void(__cdecl *)(uint16_t *, const uint16_t *, int32_t))0xbcfe30)(whole, format, n);
    out->block = wide_text(whole);
}
void how_exciting(Text *out, float rating) {
    char number[0x1c];
    ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(number, "%.2f", (double)rating);
    ((void(__fastcall *)(char *))0x49d480)(number);
    const NamedText ref(0xf67324);
    const Text label(wide_or_none(ref.chars()));
    Text start;
    call<void, Text *, const char *>(0x403be0, (void *)&plus(label, start, name_at(kColon)), out, number);
}
// how much is put up with: little, most, much or some
void how_tolerant(Text *out, float v, float little, float most, float much, uint32_t name) {
    NamePart words;
    const auto is = [&words](uint32_t kept) {
        let_go(words.block);
        words.block = kept_text(kept);
    };
    if (v < little) is(0x1303460);
    else if (v > most) is(0x12fa798);
    else if (v > much) is(0x1304ea0);
    else is(0x12fd12c);
    const NamedText ref(name);
    const Text label(wide_or_none(ref.chars()));
    Text start;
    call<void, Text *, const Text *>(0x403bb0, (void *)&plus(label, start, name_at(0xf5e1bc)), out, &words);
}
struct AnimalCount {                     // (of a species, filled in by the game)
    uint32_t pad0;
    int32_t now;
    uint32_t rest[15];
    explicit AnimalCount(const Text &species) { call<void, const Text *>(0x6f2160, this, &species); }
    AnimalCount(const AnimalCount &) = delete;
    ~AnimalCount() { call<void>(0x6f21f0, this); }
};
void how_many_animals(Text *out, int32_t n, const Text &species) {
    Text name(wide_text(name_at(0xf264ad)));
    bool any;
    {
        const Text none(wide_text(name_at(0xf264ad)));
        any = !call<int32_t, const Text *>(0xbce970, (void *)&species, &none);
    }
    if (!any) {
        const char *const which = name_at(n > 1 ? 0xf67268 : 0xf2a894);      // ("NamePlural", "Name")
        const Text middle(wide_text("_WildAnimalSpecies_"));
        Text a, b;
        const Text &start = *((const Text *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&a, which, &middle);
        const Narrow whole(plus(start, b, species));
        const GameTextRef ref(whole);
        const Text colon(wide_text(name_at(kColon)));
        Text named;
        take(name, plus(colon, named, ref.chars));
    }
    AnimalCount count(species);
    call<void, AnimalCount *>(0xb6c2e0, (void *)(uintptr_t)game(0x13ceee8), &count);
    Text whole;
    {
        const NamedText current_ref(0xf6723c);
        const Text current(wide_or_none(current_ref.chars()));
        Text number;
        const Text &asked = written_number(number, n);
        const NamedText ref(0xf6722c);
        const Text label(wide_or_none(ref.chars()));
        Text a, b, c, d;
        plus(plus(plus(plus(plus(label, a, name_at(0xf5e1bc)), b, asked), c, name), d, name_at(kColon)), whole, current);
    }
    {
        const Text place(wide_text("%LEVELCURRENT%"));
        Text number;
        put_in(whole, place, written_number(number, count.now));
    }
    out->block = whole.shared();
}
}   // namespace
static volatile long g_vip_condition;
static Text *__fastcall vip_condition(Vip *self, void *, Text *out, uint32_t kind) {
    g_vip_condition++;
    if (!kind) {
        Text date;
        const Text &when = *((const Text *(__fastcall *)(Text *, uint8_t, uint32_t))0x444780)(&date, 0, self->arrives);
        const NamedText ref(0xf6745c);
        const Text label(wide_or_none(ref.chars()));
        Text start;
        call<void, Text *, const Text *>(0x403bb0, (void *)&plus(label, start, name_at(kColon)), out, &when);
        return out;
    }
    const auto wants = [self, kind](uint32_t wish) { return call<int32_t, uint32_t, uint32_t>(0x6f0d80, self, wish, kind); };
    const auto say = [out](uint32_t name) {
        const NamedText ref(name);
        out->block = wide_or_none(ref.chars());
        return out;
    };
    if (wants(kPool)) return say(0xf6743c);
    if (wants(kFireworks)) return say(0xf67418);
    if (wants(kTheme)) {
        NamePart theme;
        {
            Text found;
            void *const themes = ((void *(__cdecl *)())0x8839b0)();
            take(theme, *call<const Text *, Text *, uint32_t>(0x6722d0, themes, &found, self->theme));
        }
        const NamedText ref(0xf673f4);
        const Text label(wide_or_none(ref.chars()));
        Text start;
        call<void, Text *, const Text *>(0x403bb0, (void *)&plus(label, start, name_at(kColon)), out, &theme);
        return out;
    }
    const int32_t coasters = wants(kCoasters);
    if (coasters == 1) {
        static const uint32_t words[4] = {0xf67348, 0xf67370, 0xf6739c, 0xf673c8};
        how_many(out, self->coasters, words);
        return out;
    }
    if (coasters == 2) {
        how_exciting(out, self->coasters_excitement);
        return out;
    }
    const int32_t galleries = wants(kGalleries);
    if (galleries == 1) {
        static const uint32_t words[4] = {0xf67274, 0xf672a0, 0xf672cc, 0xf672f8};
        how_many(out, self->galleries, words);
        return out;
    }
    if (galleries == 2) {
        how_exciting(out, self->galleries_excitement);
        return out;
    }
    if (wants(kLitter)) how_tolerant(out, self->litter, 12.0f, 36.0f, 28.0f, 0xf58cc4);
    else if (wants(kDung)) how_tolerant(out, self->dung, 12.0f, 36.0f, 28.0f, 0xf58cd8);
    else if (wants(kAnimals)) how_many_animals(out, self->animals, self->species);
    else if (wants(kBreakdowns)) how_tolerant(out, self->breakdowns, 3.0f, 9.0f, 7.0f, 0xf58cec);
    else if (wants(kAutographs)) how_tolerant(out, self->autographs, 200.0f, 600.0f, 450.0f, 0xf58cac);
    else if (wants(kHappiness)) how_tolerant(out, self->happiness, 0.3f, 0.8f, 0.6f, 0xf58c98);
    else out->block = wide_text(name_at(0xf264ad));
    return out;
}
static const uint8_t vip_condition_original[] = {0x6a, 0xff, 0x68, 0x75, 0x7e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("VIP::Condition", 0x6f3750, vip_condition_original, &vip_condition, &g_vip_condition);

// ---- Scenario::RatePark(this) (0x705200): the park's rating, and how it comes about -----------------------------------------------------------
// thiscall: the rating goes with the others kept, and what makes it up in a text of a line each.
namespace {
struct Ride {                            // (a ride, as it is rated here)
    uint8_t pad0[0x48];
    uint8_t closed;                      // +0x48
    uint8_t pad49[0x230 - 0x49];
    float excitement, intensity;         // +0x230
    uint8_t pad238[0x24c - 0x238];
    uint8_t is_rated;                    // +0x24C
    uint8_t pad24d[0x26c - 0x24d];
    float up_time;                       // +0x26C: in hundredths
};
template <class Each> void each_open_ride(Each each) {
    const auto after = [](void *last) { return call<void *, void *>(0x4cce80, (void *)(uintptr_t)game(0x12f4e4c), last); };
    for (void *object = after(nullptr); object; object = after(object)) {
        const Ride *const ride = (const Ride *)part_of_kind(object, 0x12f51b4);
        if (ride && !ride->closed) each(*ride);
    }
}
struct Question {                        // put to all the guests, who each add their answer
    struct Calls {
        void(__thiscall *destroy)(Question *, uint32_t);
    };
    const Calls *calls;
    uint32_t what;
    int32_t pad8, happy, lost, guests;
};
enum { kMostForGuests = 150, kMostForHappiness = 500, kHappyWithNoGuests = 250, kMostForRatings = 100, kMostForLitter = 600, kMostRating = 1000 };
int32_t at_most(int32_t v, int32_t most) { return v > most ? most : v; }
// how near a park's rides are, on the whole, to what is best: 50 and less
int32_t near_to(Exact v, float best) {
    const Exact off = v - best;
    const int32_t n = rounded(50.0f - (off < 0 ? -off : off) * 50.0f * 0.125f);
    return n < 0 ? 0 : n;
}
const uint32_t kPlus = 0xf68c98, kMinus = 0xf68cdc, kNewLine = 0xf27cb4;
void append(Text &to, const Text &more) {
    call<void, uint32_t>(0xbcffe0, &to, to.block->length + more.block->length + 1);
    uint16_t *const at = to.block->wide + to.block->length;
    const uint16_t *const from = more.block->wide;
    uint32_t k = 0;
    for (; k < more.block->length && from[k]; k++) at[k] = from[k];
    at[k] = 0;
    to.block->length += more.block->length;
}
struct Breakdown {
    Text &whole;
    Text label;
    explicit Breakdown(Text &t) : whole(t), label(no_wide_text()) {}
    void line(uint32_t name, int32_t n, uint32_t sign) {
        {
            const NamedText ref(name);
            const uint16_t *const chars = ref.chars();
            let_go(label.block);
            label.block = wide_or_none(chars);
        }
        Text number;
        const Text &so_many = written_number(number, n);
        const Text before(wide_text(name_at(sign))), start(wide_text(name_at(kNewLine)));
        Text a, b, c;
        append(whole, plus(plus(plus(start, a, label), b, before), c, so_many));
    }
};
}   // namespace
static volatile long g_rate_park;
static void __fastcall rate_park(uint8_t *self) {
    g_rate_park++;
    enum { kHardToPlease = 0x20, kHandicap = -100, kPaysPenaltyFast = 1 };
    Text &whole = *(Text *)(self + 0x1e8);
    let_go(whole.block);
    whole.block = wide_text(name_at(0xf264ad));
    Breakdown made_of(whole);
    int32_t total = 0;
    if (self[0x5c] & kHardToPlease) {
        total = kHandicap;
        Text number;
        const Text &so_many = written_number(number, total);
        const Text before(wide_text(name_at(kMinus)));
        const NamedText ref(0xf68cc0);
        const Text start(wide_text(name_at(kNewLine)));
        Text a, b, c;
        append(whole, plus(plus(plus(start, a, ref.chars()), b, before), c, so_many));
    }

    // the guests: how many, how many are happy, how many are lost
    const float guests = (*(const float *const *)(self + 0x60))[*(const int32_t *)(self + 0x64)];
    const int32_t for_guests = at_most(rounded((Exact)guests * 150.0f * 0.0005f), kMostForGuests);
    total += for_guests;
    made_of.line(0xf68c9c, for_guests, kPlus);
    Question *const question = (Question *)memory(sizeof(Question));
    if (question) {
        question->calls = (const Question::Calls *)0xf68b60;
        question->what = 0xf0;
        question->pad8 = question->happy = question->lost = question->guests = 0;
    }
    call<void, Question *>(0x7b5010, everyone(), question);
    const int32_t for_happy =
        (*(const float *const *)(self + 0x60))[*(const int32_t *)(self + 0x64)] > 0 ? at_most(question->happy * 600 / question->guests, kMostForHappiness) : kHappyWithNoGuests;
    total += for_happy;
    made_of.line(0xf68c78, for_happy, kPlus);
    const int32_t for_lost = (question->lost - 25) * 7;
    if (for_lost > 0) {
        total -= for_lost;
        made_of.line(0xf68c58, for_lost, kMinus);
    }
    question->calls->destroy(question, 1);

    // the rides: how long they are kept going (all the more so for ten of them), and how good they are
    int32_t going = 0, kept_up = 0;
    each_open_ride([&](const Ride &r) {
        kept_up -= rounded((Exact)r.up_time - 100.0f);
        going++;
    });
    int32_t for_up_time = 0;
    if (going > 0) {
        const float n = (float)going;
        Exact v = ((Exact)kept_up + kept_up) / n;
        if (going < 10) v = v * ((Exact)n * 0.1f);
        for_up_time = rounded(v);
    } else for_up_time = rounded(0);
    total += for_up_time;
    made_of.line(0xf68c38, for_up_time, kPlus);
    int32_t rated = 0;
    float excitement = 0, intensity = 0;
    each_open_ride([&](const Ride &r) {
        if (!r.is_rated) return;
        rated++;
        excitement = kept((Exact)r.excitement + excitement);
        intensity = kept((Exact)r.intensity + intensity);
    });
    int32_t for_rides = at_most(rounded((Exact)excitement * 10.0f * 0.125f), kMostForRatings) + at_most(rounded((Exact)intensity * 10.0f * 0.125f), kMostForRatings);
    if (rated > 0) {
        const Exact each = 1.0f / (Exact)rated;
        for_rides += near_to(excitement * each, 3.7f) + near_to(intensity * each, 5.2f);
    }
    total += for_rides;
    made_of.line(0xf68c08, for_rides, kPlus);

    // what lies about, and what the park is given or made to pay for a while
    const uint32_t clock = game(0x1106c54);
    const float since = kept((Exact)*(const float *)((clock ? clock : ((uint32_t(__cdecl *)())0x444090)()) + 0x48) - 240.0f);
    const int32_t for_litter = at_most(((int32_t(__fastcall *)(uint32_t, uint32_t, float))0x79c1a0)(1, 0, since) << 2, kMostForLitter);
    total -= for_litter;
    if (for_litter > 0) made_of.line(0xf68be8, for_litter, kMinus);
    int32_t &penalty = *(int32_t *)(self + 0x180), &bonus = *(int32_t *)(self + 0x184);
    if (penalty > 0) {
        total -= penalty;
        made_of.line(0xf68bcc, penalty, kMinus);
    }
    penalty -= money()[0x68] & kPaysPenaltyFast ? 280 : 49;
    if (penalty < 0) penalty = 0;
    if (bonus > 0) {
        total += bonus;
        made_of.line(0xf68bb0, bonus, kColon);
    }
    bonus -= 3;
    if (bonus < 0) bonus = 0;
    made_of.line(0xf68b94, total, kColon);
    total = total < 0 ? 0 : at_most(total, kMostRating);
    (*(float **)(self + 0x128))[*(const int32_t *)(self + 0x12c)] = (float)total;
}
static const uint8_t rate_park_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x8d, 0x98, 0xe4, 0x00, 0x64};
REWRITE("Scenario::RatePark", 0x705200, rate_park_original, &rate_park, &g_rate_park);

// ---- ListSource::Load(this) (0x7FDB30): one of the kinds of lists a file holds, read from it ------------------------------------------------
// thiscall, gives whether it could be read: a kind not read from files is always well.
namespace {
enum { kStreamSize = 0x34 };             // (of the game's streams, which know where they are)
struct Stream {
    uint32_t words[kStreamSize / 4];
    Stream() { call<void>(0xbd9ad0, this); }
    // what is in a file, opened as the other stream is
    Stream(const Text &file, const Stream &as) {
        // the copy given is made where it is given, as it keeps its own address; it is the callee's to end
        __asm__ volatile(
            "subl $0x34, %%esp\n\t"
            "movl %%esp, %%ecx\n\t"
            "pushl %[as]\n\t"
            "movl $0xbd9c10, %%eax\n\t"
            "call *%%eax\n\t"
            "movl %[to], %%ecx\n\t"
            "movl %[file], %%edx\n\t"
            "movl $0xbd9f00, %%eax\n\t"
            "call *%%eax\n\t"
            :
            : [as] "S"(&as), [to] "D"(this), [file] "b"(&file)
            : "eax", "ecx", "edx", "memory", "cc");
    }
    Stream(const Stream &) = delete;
    ~Stream() { call<void>(0xbd99e0, this); }
};
struct InputStream {
    uint32_t words[kStreamSize / 4 + 1];
    InputStream() { call<void>(0xbdbd90, this); }
    InputStream(const InputStream &) = delete;
    ~InputStream() { call<void>(0xbd99e0, this); }
    const Stream &stream() const { return *(const Stream *)this; }
    void reads(const Stream &from) { call<void, const Stream *>(0xbd9d20, call<void *, uint32_t>(0xbdbe60, this, 0), &from); }
};
// the game's files are used by one at a time
void hold_files() { ((void(__cdecl *)())0xbdadc0)(); }
void let_files_go() { ((void(__cdecl *)())0xbd9fa0)(); }
}   // namespace
static volatile long g_load_list;
static uint8_t __fastcall load_list(uint8_t *self) {
    g_load_list++;
    static const uint32_t makers[10] = {0, 0x4a1df0, 0, 0x4a2db0, 0x4a25d0, 0x4a2b10, 0, 0, 0x4a3050, 0x4a32f0};
    const uint32_t kind = *(const uint32_t *)(self + 0x10);
    const uint32_t maker = kind < 10 ? makers[kind] : 0;
    if (!maker) return 1;
    const Narrow name(*(const Text *)(self + 0xc)), file(*(const Text *)(self + 8));
    if (!call<uint8_t>(0xbdac20, (void *)&file)) return 0;
    InputStream in;
    hold_files();
    in.reads(Stream(file, in.stream()));
    let_files_go();
    uint8_t is_well;
    {
        uint32_t list[16];
        is_well = call<uint8_t, uint32_t>(0xbd1420, call<void *, const Text *, InputStream *, uint32_t>(maker, list, &name, &in, 1), 0);
        call<void>(0xbd1880, list);
    }
    hold_files();
    in.reads(Stream());
    let_files_go();
    return is_well;
}
static const uint8_t load_list_original[] = {0x6a, 0xff, 0x68, 0x08, 0xb7, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ListSource::Load", 0x7fdb30, load_list_original, &load_list, &g_load_list);

// ---- SoftBody::Build(this, at, shape, size, density) (0xA77740): a body of points held together by springs -----------------------------------
// thiscall, ret 0x10, gives this: its constructor. Its surface is triangles of the points' numbers; some shapes have faces too.
namespace {
struct Point {
    float weight;
    uint32_t pad4[3];
    float at[3];                         // +0x10
    uint32_t pad1c;
    float before[3];                     // +0x20
    uint32_t pad2c;
    float slows, bounces;                // +0x30
    uint32_t pad38[2], push[3];          // +0x40
    uint32_t pad4c;
};
static_assert(sizeof(Point) == 0x50, "a body's point");
enum BodyShape { kBox = 1, kPyramid, kWheel, kBall, kCylinder };
struct Face {
    int32_t first;                       // (where its triangles start in the surface)
    int32_t corners[4];
};
struct SoftBody {
    uint32_t shape;
    float density, radius;
    Point **points;                      // +0x0C
    int32_t point_count;
    uint32_t **springs;                  // +0x14
    int32_t spring_count;
    uint32_t zero1c[4];                  // +0x1C
    float one, slows, slows2;            // +0x2C
    uint32_t zero38[4];                  // +0x38
    int32_t *surface;                    // +0x48
    int32_t surface_count, triangles;
    int32_t *edges;                      // +0x54
    int32_t edge_count;
    Face *faces;                         // +0x5C
    int32_t face_count;
    uint32_t pad64[6];
    float far7c;                         // +0x7C
    uint32_t pad80[3];
    float far8c;
    uint32_t pad90[3];
    float far9c;
    uint8_t flaga0, flaga1, flaga2;      // +0xA0

    Point *new_point(float weight, float x, float y, float z) const {
        Point *const p = (Point *)memory(sizeof(Point));
        if (!p) return nullptr;
        p->weight = weight;
        p->at[0] = p->before[0] = x;
        p->at[1] = p->before[1] = y;
        p->at[2] = p->before[2] = z;
        p->slows = 0.99f;
        p->bounces = 1.0f;
        p->push[0] = p->push[1] = p->push[2] = 0;
        return p;
    }
    uint32_t *new_spring(int32_t a, int32_t b, uint32_t kind) const {
        void *const p = memory(0x20);
        return p ? call<uint32_t *, Point *, Point *, float, uint32_t, uint32_t>(0xa6b310, p, points[a], points[b], 1.0f, 0, kind) : nullptr;
    }
    void room_for_points(int32_t n) {
        points = (Point **)room(n);
        point_count = n;
    }
    void room_for_springs(int32_t n) {
        springs = (uint32_t **)room(n);
        spring_count = n;
    }
    static void *room(uint32_t words) { return ((void *(__cdecl *)(uint32_t))0xbcdfd0)(words * 4); }
    template <int N> void surface_is(const uint8_t (&of)[N]) {
        surface = (int32_t *)room(N);
        surface_count = N;
        for (int k = 0; k < N; k++) surface[k] = of[k];
    }
    template <int N> void faces_are(const uint8_t (&corners)[N][4]) {   // (two triangles to each)
        faces = (Face *)room(N * 5);
        face_count = N;
        for (int k = 0; k < N; k++) {
            faces[k].first = 6 * k;
            for (int i = 0; i < 4; i++) faces[k].corners[i] = corners[k][i];
        }
    }
    void find_edges() { call<void>(0xa75800, this); }
    // every point held to every other
    void hold_all(uint32_t kind) {
        int32_t n = 0;
        for (int32_t a = 0; a < point_count - 1; a++)
            for (int32_t b = a + 1; b < point_count; b++) {
                uint32_t *const made = new_spring(a, b, kind);
                springs[n++] = made;
            }
    }

    void make_box(const float *size, float weight);
    void make_pyramid(const float *size, float weight);
    void make_round(const float *size, float weight);
    void make_ball(const float *size, float weight);
};
float length_of(const float *v) { return kept(root((Exact)v[0] * v[0] + (Exact)v[1] * v[1] + (Exact)v[2] * v[2])); }

void SoftBody::make_box(const float *size, float weight) {
    room_for_springs(28);
    const float x = size[0], y = size[1], z = size[2];
    for (int k = 0; k < 8; k++) points[k] = new_point(weight, k & 1 ? x : -x, k & 2 ? y : -y, k & 4 ? z : -z);
    radius = length_of(size);
    static const uint8_t triangles_of[36] = {0, 2, 1, 1, 2, 3, 5, 7, 4, 4, 7, 6, 4, 6, 0, 0, 6, 2, 1, 3, 5, 5, 3, 7, 2, 6, 3, 3, 6, 7, 1, 5, 0, 0, 5, 4};
    surface_is(triangles_of);
    find_edges();
    hold_all(12);
    static const uint8_t sides[6][4] = {{0, 2, 3, 1}, {5, 7, 6, 4}, {4, 6, 2, 0}, {1, 3, 7, 5}, {2, 6, 7, 3}, {1, 5, 4, 0}};
    faces_are(sides);
}

void SoftBody::make_pyramid(const float *size, float weight) {
    room_for_springs(6);
    const float height = size[1];
    const Exact turn = *(const double *)0xf8f9a0;
    const float side = kept(sine(turn) * size[0]), back = kept(cosine(turn) * size[0]);
    points[0] = new_point(weight, 0, 0, size[0]);
    points[1] = new_point(weight, side, 0, -back);
    points[2] = new_point(weight, -side, 0, -back);
    points[3] = new_point(weight, 0, height, 0);
    radius = size[0] > size[1] ? size[0] : size[1];
    static const uint8_t triangles_of[12] = {0, 1, 3, 1, 2, 3, 2, 0, 3, 0, 2, 1}, edges_of[12] = {1, 2, 3, 2, 0, 3, 0, 1, 3, 1, 0, 2};
    surface_is(triangles_of);
    call<void, int32_t>(0x45e880, &edges, surface_count);
    for (int k = 0; k < 12; k++) edges[k] = edges_of[k];
    hold_all(1);
}

// a wheel or a cylinder: eight points around below, eight above, and one in the middle of each end
void SoftBody::make_round(const float *size, float weight) {
    enum { kAround = 8, kRim = 2 * kAround, kBelow = kRim, kAbove = kRim + 1 };
    for (int k = 0; k < kAround; k++) {
        const Exact turn = (Exact)k * 0.125f * 6.2831855f;
        const float x = kept(cosine(turn) * size[0]), z = kept(-(sine(turn) * size[2]));
        points[2 * k] = new_point(weight, x, -size[1], z);
        points[2 * k + 1] = new_point(weight, x, size[1], z);
    }
    const float middle = shape == kCylinder ? size[1] : kept((Exact)size[1] * 1.25f);   // (a wheel's stand out)
    points[kBelow] = new_point(weight, 0, -middle, 0);
    points[kAbove] = new_point(weight, 0, middle, 0);
    radius = size[0] > size[2] ? size[0] : size[2];
    radius = kept(root((Exact)radius * radius + (Exact)size[1] * size[1]));

    surface = (int32_t *)room(96);
    surface_count = 96;
    int32_t *next = surface;
    const auto triangle = [&next](int32_t a, int32_t b, int32_t c) {
        next[0] = a;
        next[1] = b;
        next[2] = c;
        next += 3;
    };
    for (int32_t now = 0, last = kRim - 2; now < kRim; last = now, now += 2) {
        triangle(last, now, last + 1);
        triangle(last + 1, now, now + 1);
    }
    for (int32_t now = 0, last = kRim - 2; now < kRim; last = now, now += 2) {
        triangle(kBelow, now, last);
        triangle(kAbove, last + 1, now + 1);
    }
    find_edges();
    uint8_t sides[kAround][4];
    for (int k = 0; k < kAround; k++) {
        const uint8_t last = (2 * k + kRim - 2) % kRim, now = 2 * k;
        sides[k][0] = last;
        sides[k][1] = now;
        sides[k][2] = now + 1;
        sides[k][3] = last + 1;
    }
    faces_are(sides);

    room_for_springs(73);
    int32_t n = 0;
    const auto hold = [&](int32_t a, int32_t b) {
        uint32_t *const made = new_spring(a, b, 12);
        springs[n++] = made;
    };
    for (int32_t now = 0, last = kRim - 2; now < kRim; last = now, now += 2) {
        hold(last, now);
        hold(last + 1, now + 1);
        hold(now, now + 1);
        hold(kBelow, now);
        hold(kBelow, now + 1);
        hold(kAbove, now);
        hold(kAbove, now + 1);
        // across to the other side: only the first two from below to below
        const int32_t across = (now + 9) % kRim;
        hold(now, across);
        if (now < 4) hold(now, (now + 8) % kRim);
        else hold(now + 1, across);
    }
    hold(kBelow, kAbove);
}

void SoftBody::make_ball(const float *size, float weight) {
    // the ends of its axes, then between every two of them
    static const int8_t places[18][3] = {{1, 0, 0},  {0, 0, -1}, {-1, 0, 0}, {0, 0, 1},  {0, 1, 0},   {0, -1, 0}, {1, 0, -1},  {-1, 0, -1}, {-1, 0, 1},
                                         {1, 0, 1},  {1, 1, 0},  {0, 1, -1}, {-1, 1, 0}, {0, 1, 1},   {1, -1, 0}, {0, -1, -1}, {-1, -1, 0}, {0, -1, 1}};
    enum { kEnds = 6 };
    const float between = kept(cosine((Exact)*(const double *)0xf8f9a8));
    for (int k = 0; k < 18; k++) {
        void *const p = memory(sizeof(Point));
        if (!p) {
            points[k] = nullptr;
            continue;
        }
        float at[3];
        for (int i = 0; i < 3; i++) {
            const int way = places[k][i];
            const Exact off = way ? (k < kEnds ? (Exact)1 : (Exact)between) * size[i] : (Exact)0 * size[i];
            at[i] = kept(way < 0 ? -off : off);
        }
        points[k] = call<Point *, const float *, float>(0xa6b140, p, at, weight);
    }
    static const uint8_t held[57][2] = {
        {0, 6},   {6, 1},   {1, 7},   {7, 2},   {2, 8},   {8, 3},   {3, 9},   {9, 0},   {0, 10},  {10, 4},  {1, 11},  {11, 4},  {2, 12},  {12, 4}, {3, 13},
        {13, 4},  {0, 14},  {14, 5},  {1, 15},  {15, 5},  {2, 16},  {16, 5},  {3, 17},  {17, 5},  {6, 10},  {10, 11}, {11, 6},  {7, 11},  {11, 12}, {12, 7},
        {8, 12},  {12, 13}, {13, 8},  {9, 13},  {13, 10}, {10, 9},  {6, 15},  {15, 14}, {14, 6},  {7, 16},  {16, 15}, {15, 7},  {8, 17},  {17, 16}, {16, 8},
        {9, 14},  {14, 17}, {17, 9},  {4, 5},   {0, 2},   {1, 3},   {6, 8},   {7, 9},   {10, 16}, {11, 17}, {12, 14}, {13, 15}};
    call<void, int32_t>(0xa6bb10, &springs, 57);
    for (int k = 0; k < 57; k++) {
        uint32_t *const made = new_spring(held[k][0], held[k][1], 0x30);
        springs[k] = made;
    }
    static const uint8_t triangles_of[96] = {4, 10, 11, 4, 11, 12, 4, 12, 13, 4, 13, 10, 5, 15, 14, 5, 16, 15, 5, 17, 16, 5, 14, 17, 6, 11, 10, 7,  12, 11, 8, 13,
                                             12, 9, 10, 13, 6, 14, 15, 7, 15, 16, 8, 16, 17, 9, 17, 14, 0, 6,  10, 6, 1,  11, 1, 7,  11, 7, 2,  12, 2, 8,  12, 8,
                                             3, 13, 3, 9, 13, 9, 0, 10, 0, 14, 6, 6, 15, 1, 1, 15, 7, 7, 16, 2, 2, 16, 8, 8, 17, 3, 3, 17, 9, 9, 14, 0};
    surface_is(triangles_of);
    find_edges();
    radius = length_of(size);
}
}   // namespace
static volatile long g_soft_body;
static SoftBody *__fastcall soft_body_build(SoftBody *self, void *, const float *at, uint32_t shape, const float *size, float density) {
    g_soft_body++;
    const float far_off = 3.4028235e38f;
    self->shape = shape;
    self->density = density;
    self->points = nullptr;
    self->point_count = 0;
    self->springs = nullptr;
    self->spring_count = 0;
    for (uint32_t &v : self->zero1c) v = 0;
    self->one = 1.0f;
    self->slows = self->slows2 = 0.99f;
    for (uint32_t &v : self->zero38) v = 0;
    self->surface = nullptr;
    self->surface_count = 0;
    self->edges = nullptr;
    self->edge_count = 0;
    self->faces = nullptr;
    self->face_count = 0;
    self->far7c = self->far8c = self->far9c = far_off;
    self->flaga0 = 1;
    self->flaga1 = self->flaga2 = 0;

    static const uint8_t points[6] = {0, 8, 4, 18, 18, 18};
    if (shape >= kBox && shape <= kCylinder) {
        self->room_for_points(points[shape]);
        const float weight = kept((Exact)self->point_count * density);
        if (shape == kBox) self->make_box(size, weight);
        else if (shape == kPyramid) self->make_pyramid(size, weight);
        else if (shape == kBall) self->make_ball(size, weight);
        else self->make_round(size, weight);
    }
    // put where it is to be
    for (int32_t k = 0; k < self->point_count; k++) {
        float *const p = self->points[k]->at;
        const Exact x = p[0], y = p[1], z = p[2];
        const float across = kept(y * at[4] + x * at[0] + z * at[8] + at[12]), up = kept(y * at[5] + x * at[1] + z * at[9] + at[13]),
                    along = kept(z * at[10] + x * at[2] + y * at[6] + at[14]);
        p[2] = along;
        p[0] = across;
        p[1] = up;
        for (int i = 0; i < 3; i++) self->points[k]->before[i] = self->points[k]->at[i];
    }
    self->triangles = self->surface_count / 3;
    return self;
}
static const uint8_t soft_body_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x77, 0x37, 0xe8, 0x00, 0x64};
REWRITE("SoftBody::Build", 0xa77740, soft_body_original, &soft_body_build, &g_soft_body);

// ---- Animal::DrawWorkings(this) (0xB8A970): for the developers, where an animal thinks things are ---------------------------------------------
// thiscall: a point and a line to each thing it knows of, each kind in its own colour, then the places it moves by.
namespace {
struct KeptPart {                        // a part of another object, looked for when it is first asked for
    uint32_t pad0;
    struct {
        uint8_t pad0[0xc];
        void *object;
    } const *owner;                      // +0x04
    uint32_t pad8[3];
    uint8_t *part;                       // +0x14
    uint8_t looked;                      // +0x18
    uint8_t *get(uint32_t kind) {
        if (!looked) {
            part = owner->object ? (uint8_t *)part_of_kind(owner->object, kind) : nullptr;
            looked = 1;
        }
        return part;
    }
};
struct KnownThing {
    uint32_t pad0;
    const float *at;                     // +0x04
};
void *drawing() { return ((void *(__cdecl *)())0x481560)(); }
struct Workings {
    uint8_t *animal;
    uint8_t *knows() const { return *(uint8_t **)(animal + 0x74); }
    KeptPart &kept_at(uint32_t offset) const { return *(KeptPart *)(animal + offset); }
    // where the animal is: a matrix
    const float *place() const {
        uint8_t *const body = kept_at(0xa0).get(0x130bbec);
        return (const float *)(((KeptPart *)(body + 0x94))->get(0x130b5c8) + 0xf0);
    }
    // (the game adds the same sums up in one order for some kinds and another for the rest)
    template <bool ACROSS_FIRST, class Which> void thing(Which which, uint32_t colour) const {
        const uint32_t white = ~0u;
        const float *const m = place();
        const float *const of = which()->at;
        const Exact x = of[0], y = of[1], z = of[2];
        const float at[3] = {kept(z * m[8] + y * m[4] + x * m[0] + m[12]), kept(ACROSS_FIRST ? x * m[1] + z * m[9] + y * m[5] + m[13] : z * m[9] + y * m[5] + x * m[1] + m[13]),
                             kept(ACROSS_FIRST ? x * m[2] + z * m[10] + y * m[6] + m[14] : z * m[10] + y * m[6] + x * m[2] + m[14])};
        call<void, const float *, float, const uint32_t *>(0x482160, drawing(), at, 1.0f, &white);
        const float *const to = place();
        const KnownThing *const known = which();
        call<void, const KnownThing *, uint32_t, uint32_t, const float *>(0x482260, drawing(), known, colour, 100, to);
    }
    template <bool ACROSS_FIRST> void list(uint32_t count_at, uint32_t colour) const {
        for (int32_t k = 0; k < *(const int32_t *)(knows() + count_at); k++)
            thing<ACROSS_FIRST>([&] { return (*(const KnownThing *const *const *)(knows() + count_at + 4))[k]; }, colour);
    }
    template <bool ACROSS_FIRST> void one(uint32_t at, uint32_t colour) const {
        const auto which = [&] { return *(const KnownThing *const *)(knows() + at); };
        if (which()) thing<ACROSS_FIRST>(which, colour);
    }
    // one of the places in a set of them, drawn as a matrix is
    void frame(uint32_t set, uint32_t which) const {
        struct Places;
        struct Calls {
            void *call0, *call4;
            void(__thiscall *get)(Places *, float *, uint32_t);
        };
        struct Places {
            const Calls *calls;
        };
        Places *const places = (Places *)(call<uint8_t *>(set, animal) + 8);
        alignas(16) float matrix[16];
        places->calls->get(places, matrix, which);
        call<void, const float *, float>(0x481d40, drawing(), matrix, 1.0f);
    }
};
struct Numbers {                         // (the places' numbers, kept in a part)
    uint8_t pad0[0x40];
    const uint32_t *of;                  // +0x40
    int32_t count;
};
}   // namespace
static volatile long g_draw_workings;
static void __fastcall draw_workings(uint8_t *self) {
    g_draw_workings++;
    enum : uint32_t { kYellow = 0xffffff00, kCyan = 0xff00ffff, kPink = 0xffff00ff, kGreen = 0xff00ff00, kBlue = 0xff0000ff, kRed = 0xffff0000, kNowhere = ~0u };
    const uint32_t own_places = 0xb87f70, body_places = 0xb87eb0, numbers_kind = 0x13d0188, other_numbers_kind = 0x13d0198;
    if (!game(0x12f54c0)) return;
    const Workings of = {self};
    of.list<true>(0x24, kYellow);
    of.list<false>(0x2c, kCyan);
    of.list<true>(0x34, kPink);
    of.one<false>(0x3c, kGreen);
    of.one<true>(0x4c, kBlue);
    of.one<false>(0x50, kRed);
    const uint32_t *const between = (const uint32_t *)(self + 0x188);
    for (int k = 0; k < 2; k++)
        if (between[k] != kNowhere) of.frame(own_places, between[k]);
    const auto numbers = [&of](uint32_t at, uint32_t kind) { return (const Numbers *)of.kept_at(at).get(kind); };
    for (int32_t k = 0; k < numbers(0xe0, numbers_kind)->count; k++) of.frame(body_places, numbers(0xe0, numbers_kind)->of[k]);
    for (int32_t k = 0; k < numbers(0xfc, other_numbers_kind)->count; k++) of.frame(body_places, numbers(0xfc, other_numbers_kind)->of[k]);
    of.frame(body_places, numbers(0x134, other_numbers_kind)->of[0]);
    of.frame(body_places, numbers(0x150, other_numbers_kind)->of[0]);
}
static const uint8_t draw_workings_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x74, 0xa1, 0xc0, 0x54, 0x2f, 0x01};
REWRITE("Animal::DrawWorkings", 0xb8a970, draw_workings_original, &draw_workings, &g_draw_workings);
