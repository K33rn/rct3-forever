// Hand-written rewrites, batch 9d: dialogs, made control by control and laid out from the top down. Tests in
// tools/equiv/tests/hand9d.inc.
#include "game_text.h"
#include <initializer_list>
#include <string.h>

// ---- GameOptionsDialog::Build(this) (0x60AB70): the controls of the game options page, made anew -------------------------------
// thiscall, no arguments. Lets every control there was go, makes each one again (its text, help and tooltip the game's own texts,
// by name), fills the lists in and picks what is set now, then lays them all out from the top down. The rows lie a little
// further apart in Korean. Some rows are there only on machines that can do what they set.
namespace {
struct Window;
struct WindowCalls {
    void(__thiscall *destroy)(Window *, uint32_t);
    void *calls1[7];
    const float *(__thiscall *size)(Window *, float *);             // +0x20: width, height
    void *calls9[52];
    const float *(__thiscall *list_size)(Window *, float *);        // +0xF4: the same, for a list
};
struct Window {
    const WindowCalls *calls;
    uint8_t pad4[0x78];
    float left, top, right, bottom;      // +0x7C
    uint32_t &at(uint32_t offset) { return *(uint32_t *)((uint8_t *)this + offset); }
};
struct Rect {
    float left, top, right, bottom;
};
struct ScreenModes {
    uint32_t pad0, width, height;        // (the one in use)
    int32_t smoothing;                   // +0xC
    uint32_t pad10;
    const uint32_t (*modes)[2];          // +0x14
    uint32_t pad18;
    int32_t count;                       // +0x1C
};
template <class R, class... A> R call(uint32_t at, void *self, A... a) { return ((R(__thiscall *)(void *, A...))(uintptr_t)at)(self, a...); }
inline uint32_t game(uint32_t at) { return *(const uint32_t *)(uintptr_t)at; }
inline const char *name_at(uint32_t at) { return (const char *)(uintptr_t)at; }

// a game text looked up by name; asked for when it is missing (0x49B9F0), if so said
struct NamedText {
    uint32_t room[16];
    const uint32_t *found;
    explicit NamedText(uint32_t name, uint32_t maker = 0x4040f0, uint32_t table = 0x1303cfc)
        : found(call<const uint32_t *, const char *, uint32_t, uint32_t>(maker, room, name_at(name), table, 1)) {}
    NamedText(const NamedText &) = delete;
    ~NamedText() { call<void>(0xbd1880, room); }
    const uint16_t *chars() const { return (const uint16_t *)(uintptr_t)found[2]; }
    void must_be_there() { ((void(__fastcall *)(const uint32_t **))0x49b9f0)(&found); }
};

// making controls
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
Window *new_title(uint32_t name) {
    void *const p = memory(0x130);
    if (!p) return nullptr;
    const NamedText text(name);
    return call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x6ab4e0, p, 0, 0, text.found, 0x210);
}
Window *new_tick_box() {
    void *const p = memory(0x144);
    return p ? call<Window *, uint32_t, uint32_t>(0x6abd90, p, 0, 0) : nullptr;
}
Window *new_list() {
    void *const p = memory(0x578);
    return p ? call<Window *, uint32_t, uint32_t>(0x69f710, p, 0, 0) : nullptr;
}

// what controls are given
enum Missing { let_be, ask };
void give_text(uint32_t how, Window *to, uint32_t name, Missing missing) {
    NamedText ref(name);
    if (missing == ask) ref.must_be_there();
    const Text text(wide_or_none(ref.chars()));
    call<void, const Text *>(how, to, &text);
}
void set_label(Window *to, uint32_t name, Missing missing = let_be) { give_text(0x67b4f0, to, name, missing); }
void set_help(Window *to, uint32_t name, Missing missing = let_be) { give_text(0x6ae070, to, name, missing); }
void set_tooltip(Window *to, uint32_t name) {
    const NamedText ref(name);
    call<void, const uint32_t *>(0xbd14e0, (uint8_t *)to + 0x9c, ref.found);
}
void set_action(uint32_t number, Window *to) { ((void(__fastcall *)(uint32_t, Window *))0x4797c0)(number, to); }
void set_flag(Window *to, void *flags, uint32_t bit) { call<void, void *, uint32_t>(0x6abd60, to, flags, bit); }

// a list's entries (a list keeps them in a window of its own at +0x104)
struct Entries {
    uint8_t *window;
    explicit Entries(Window *list) : window((uint8_t *)list + 0x104) {}
    void count(int32_t n) { call<void, int32_t>(0x6a0b20, window, n); }
    void select(uint32_t n) { call<void, uint32_t>(0x6a0040, window, n); }
    TextBlock *&text(int32_t n) { return (*(TextBlock ***)(window + 0x1c8))[n]; }
    void changed() { call<void>(0x6a0560, window); }
    void set(int32_t n, const Text &to) {
        TextBlock *&held = text(n);
        if (to.block != held) {
            let_go(held);
            held = to.shared();
        }
        changed();
    }
    void set(int32_t n, uint32_t name) {
        const NamedText ref(name);
        set(n, Text(wide_or_none(ref.chars())));
    }
};

// a wide text as bytes, for the C library: written in the text's own memory, after its characters
const char *as_bytes(Text &text) {
    TextBlock *&t = text.block;
    const auto room = [&text](uint32_t n) { call<void, uint32_t>(0xbcffe0, &text, n); };
    if (t->room <= t->length || t->wide[t->length]) {
        room(t->length);
        t->wide[t->length] = 0;
    }
    room((t->length + 1) * 3);
    char *const bytes = (char *)(t->wide + t->length + 1);
    uint32_t k = 0;
    for (; k < t->length && t->wide[k]; k++) bytes[k] = (char)t->wide[k];
    bytes[k] = 0;
    return bytes;
}
void append_bytes(Text &to, const unsigned char *from) {
    const uint32_t n = (uint32_t)strlen((const char *)from);
    call<void, uint32_t>(0xbcffe0, &to, to.block->length + n + 1);
    uint16_t *const at = to.block->wide + to.block->length;
    for (uint32_t k = 0; k < n; k++) at[k] = from[k];
    at[n] = 0;
    to.block->length += n;
}
bool is_named(Text &language, const char *name) {
    const Text other(wide_text(name));
    return !call<int32_t, const Text *>(0xbce970, &language, &other);
}
bool language_is(const char *name) {
    Text current;
    call<void>(0x453630, &current);
    return is_named(current, name);
}

// the laying out: where the next row goes, and its rows' heights
struct Rows {
    Window *page;
    volatile float y;                    // (volatile: kept as a float, as the game keeps it, not as the processor's longer number)
    static void put(Window *w, Window *on, const Rect &where, uint32_t how = 6) {
        call<void, uint32_t, Window *, const Rect *>(0x6b1640, w, how, on, &where);
    }
    static const float *size(Window *w, float *to) { return w->calls->size(w, to); }
    static const float *list_size(Window *w, float *to) { return w->calls->list_size(w, to); }
    void at(float left, Window *w) {
        float room[4];
        const float *const s = size(w, room);
        const float top = y;
        put(w, page, {left, top, s[0] + left, s[1] + top});
    }
    void list_at(float left, Window *w) {
        float room[4];
        const float *const s = list_size(w, room);
        const float top = y;
        put(w, page, {left, top, s[0] + left, s[1] + top});
    }
    void list_after(float edge, float gap, Window *w, bool list = true) {
        float room[4];
        const float *const s = list ? list_size(w, room) : size(w, room);
        const long double left = (long double)edge + gap;
        const float top = y;
        put(w, page, {(float)left, top, (float)(s[0] + left), (float)((long double)s[1] + top)});
    }
    void down(float by) { y = y - by; }
};
struct SliderRow {
    uint32_t controls, name, low, high;  // (where its three controls are kept, its game text's name, its two actions)
};
void slider_row(Window *self, float y, const SliderRow &row, bool middle, float step) {
    call<void, float, Window **, Window **, Window **, const char *, uint32_t, uint32_t, float, float, float, float, float>(
        0x601710, self, y, (Window **)&self->at(row.controls), (Window **)&self->at(row.controls + 4), middle ? (Window **)&self->at(row.controls + 8) : nullptr,
        name_at(row.name), row.low, row.high, 120.0f, 260.0f, 100.0f, 0.0f, step);
}
}   // namespace
static volatile long g_option_pages;
static void __fastcall game_options_build(Window *self) {
    g_option_pages++;
    const auto control = [self](uint32_t at) -> Window *& { return *(Window **)((uint8_t *)self + at); };
    static const uint16_t all[] = {
        0xe8, 0xec, 0x170, 0x168, 0x16c, 0xf0, 0xf4, 0xf8, 0xfc, 0x100, 0x104, 0x108, 0x10c, 0x110, 0x114, 0x118, 0x11c, 0x120, 0x124, 0x128, 0x12c,
        0x130, 0x134, 0x138, 0x13c, 0x140, 0x144, 0x148, 0x14c, 0x150, 0x154, 0x158, 0x15c, 0x160, 0x164, 0x174, 0x180, 0x178, 0x17c, 0x18c, 0x190,
        0x184, 0x188, 0x360, 0x364, 0x368, 0x36c, 0x370, 0x388, 0x384, 0x38c, 0x390, 0x394, 0x3c0, 0x3b4, 0x3bc, 0x3b8, 0x398, 0x39c, 0x3a0, 0x3a4,
        0x3a8, 0x3ac, 0x3b0, 0x3c4, 0x3c8, 0x3d0, 0x3d4, 0x3d8};
    for (uint32_t at : all) {
        if (Window *const old = control(at)) old->calls->destroy(old, 1);
        control(at) = nullptr;
    }
    Window *const page = control(0xe0);
    call<void>(0x6af540, page);

    // ---- the controls
    control(0xe8) = new_title(0xf429c8);    // GameOptionsDialog_LODTitle
    control(0xec) = new_title(0xf429a4);    // _DrawDistanceTitle
    control(0x168) = new_title(0xf42978);   // _GeometryImposterDistance
    set_tooltip(control(0x168), 0xf42454);
    void *const slider = memory(0x10c);
    control(0x16c) = slider ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6a8d00, slider, 0, 0, 0x5010) : nullptr;
    for (uint32_t at : {0x170, 0x174, 0x180}) control(at) = new_tick_box();

    // the screen's modes, each twice: in 16 and in 32 bit colour (the shape told too when it is wider than 12 to 9)
    control(0x184) = new_title(0xf42954);   // _ScreenResolution
    control(0x188) = new_list();
    const ScreenModes *screen = *(const ScreenModes **)0x12f4618;
    Entries modes(control(0x188));
    modes.count(screen->count * 2);
    for (int32_t i = 0; i < screen->count; i++) {
        const uint32_t *const mode = screen->modes[i];
        const int32_t shape = (int32_t)(mode[0] * 9 / mode[1]);
        Text format(no_wide_text());
        let_go(format.block);
        format.block = wide_text(shape > 12 ? "%d x %d x %d  (~%d:9)" : "%d x %d x %d");
        for (int32_t deep = 0; deep < 2; deep++) {
            char line[0x80];
            const char *const how = as_bytes(format);
            ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(line, how, mode[0], mode[1], deep ? 32 : 16, shape);
            TextBlock *&text = modes.text(2 * i + deep);
            let_go(text);
            text = wide_text(line);
            modes.changed();
        }
    }
    control(0x18c) = new_title(0xf42910);   // QualityVsPerformanceLabel
    control(0x190) = new_list();
    {
        Entries quality(control(0x190));
        quality.count(6);
        static const uint32_t names[6] = {0xf428e8, 0xf428c4, 0xf428a4, 0xf42884, 0xf42860, 0xf42844};
        for (int32_t k = 0; k < 6; k++) quality.set(k, names[k]);
        quality.select(game(0x10ed820));
        self->at(0x3e4) = game(0x10ed820);
    }
    control(0x360) = new_title(0xf42828);   // _AntiAlias
    control(0x364) = new_list();
    control(0x368) = new_title(0xf4280c);
    control(0x36c) = new_list();
    control(0x370) = new_tick_box();
    void *const button = memory(0x13c);
    control(0x388) = button ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x67be80, button, 0, 0, 0xa95f8, 1) : nullptr;
    {
        const NamedText picture(0xf427e8, 0x41cb90);
        call<void, const uint16_t *, uint32_t>(0x67b800, control(0x388), picture.chars(), 1);
    }
    set_tooltip(control(0x388), 0xf427c0);
    control(0x384) = new_title(0xf427b0);
    control(0x384)->at(0xe0) = game(0x10eea28);

    // what is set now
    screen = *(const ScreenModes **)0x12f4618;
    int32_t now = 0;
    while (now < screen->count && (screen->modes[now][0] != screen->width || screen->modes[now][1] != screen->height)) now++;
    if (now < screen->count) {
        const uint32_t entry = 2 * now + (self->at(0x374) & 1);
        Entries(control(0x188)).select(entry);
        self->at(0x3e0) = entry;
        screen = *(const ScreenModes **)0x12f4618;
    }
    {
        Entries smoothing(control(0x364));
        smoothing.count(call<int32_t>(0x483810, const_cast<ScreenModes *>(screen)) + 1);
        smoothing.select((uint32_t)screen->smoothing);
        smoothing.set(0, 0xf42348);
        for (int32_t k = 1; k < *(const int32_t *)(smoothing.window + 0x170); k++) {
            unsigned char number[16];
            ((int(__cdecl *)(void *, const char *, ...))0xddcdb5)(number, " %d", k);
            Text text;
            {
                const NamedText ref(0xf42320);
                text.block = wide_or_none(ref.chars());
            }
            append_bytes(text, number);
            smoothing.set(k, text);
        }
        Entries filter(control(0x36c));
        filter.count(3);
        filter.select(game(0x10ed780));
        static const uint32_t names[3] = {0xf422fc, 0xf422d8, 0xf422b0};
        for (int32_t k = 0; k < 3; k++) filter.set(k, names[k]);
    }

    // the tick boxes: each a label, a help text and the action it stands for
    const auto tick_box = [&control](uint32_t at, uint32_t label, uint32_t help, uint32_t action, Missing missing = let_be) {
        control(at) = new_tick_box();
        set_label(control(at), label, missing);
        if (help) set_help(control(at), help, missing);
        if (action) set_action(action, control(at));
    };
    tick_box(0x38c, 0xf42248, 0xf42220, 0x2e);   // _3DTreesAndPlants
    tick_box(0x390, 0xf42200, 0xf421dc, 0x47);
    tick_box(0x394, 0xf421b8, 0xf42190, 0x34);
    call<void>(0x9402f0, (void *)0x133a2bc);
    if (game(0x133a2c0)) tick_box(0x398, 0xf42168, 0xf42784, 7, ask);   // _WaterReflect_Enabled
    if (game(0x10edaf0)) {
        tick_box(0x3a0, 0xf42140, 0xf42758, 0, ask);   // _WaterReflect_Terrain and what else is seen in water
        tick_box(0x3a4, 0xf42118, 0xf4272c, 0, ask);
        tick_box(0x3a8, 0xf420f0, 0xf42700, 0, ask);
        tick_box(0x3ac, 0xf426d8, 0xf426ac, 0, ask);
        tick_box(0x3b0, 0xf420c4, 0xf4267c, 0, ask);
        static const uint8_t actions[5] = {0xa, 0xb, 0xc, 0x4e, 0xd};
        for (uint32_t k = 0; k < 5; k++) set_action(actions[k], control(0x3a0 + 4 * k));
    } else if (game(0x133a2c4)) {
        tick_box(0x39c, 0xf420a0, 0, 8, ask);
    }
    tick_box(0x3c4, 0xf42000, 0, 0x13, ask);
    tick_box(0x3b4, 0xf42080, 0, 0x10, ask);
    control(0x3bc) = new_title(0xf42658);
    set_help(control(0x3bc), 0xf42058, ask);
    control(0x3b8) = new_list();
    set_help(control(0x3b8), 0xf42058, ask);
    Entries(control(0x3b8)).count(3);
    static const uint32_t shadow_names[3] = {0xf42638, 0xf4261c, 0xf42600};
    for (int32_t k = 0; k < 3; k++) Entries(control(0x3b8)).set(k, shadow_names[k]);
    Entries(control(0x3b8)).select(game(0x10ed848));
    tick_box(0x3c0, 0xf4202c, 0, 0x12, ask);

    const auto has_extra = [] {
        const uint8_t *const extra = *(const uint8_t **)0x12f018c;
        return extra && extra[0xc0];
    };
    control(0x3c8) = new_tick_box();
    if (has_extra()) {
        set_label(control(0x3c8), 0xf41fe8);
        set_tooltip(control(0x3c8), 0xf41fcc);
        set_flag(control(0x3c8), &self->at(0x3cc), 1);
    }
    control(0x3d0) = new_tick_box();
    control(0x3d4) = new_tick_box();
    const auto finish = [&control](uint32_t at, uint32_t label, uint32_t tooltip, uint32_t action) {
        set_label(control(at), label);
        set_tooltip(control(at), tooltip);
        set_action(action, control(at));
    };
    if (game(0x12f460c)) {
        finish(0x3d0, 0xf41fac, 0xf41f8c, 0x1d);
        if (game(0x10edba0)) finish(0x3d4, 0xf41f28, 0xf41f04, 0x4a);
    }
    control(0x3d8) = new_tick_box();
    finish(0x3d8, 0xf41f6c, 0xf41f48, 0x1e);

    // ---- where they go: first those on the dialog itself, then the page's
    const bool best = game(0x10ed820) == 5;
    Rows rows = {self, 0.0f};
    rows.y = (language_is("Korean") ? 60.0f : 0.0f) + (best ? 340.0f : 60.0f);
    const float wide_row = language_is("Korean") ? 28.0f : 25.0f;
    const float row = language_is("Korean") ? 20.0f : 17.0f;
    const float low_row = language_is("Korean") ? 15.0f : 12.0f;
    const auto hide = [](Window *w) { call<void>(0x6b0990, w); };

    rows.at(5.0f, control(0x184));
    rows.list_at(170.0f, control(0x188));
    rows.down(row);
    rows.at(5.0f, control(0x18c));
    rows.list_at(170.0f, control(0x190));
    {   // the button, to the right, its foot level with the modes' title's, and over it the title it has
        Window *const b = control(0x388);
        const volatile float height = b->bottom - b->top, width = b->right - b->left;
        Text current;
        call<void>(0x453630, &current);
        const float edge = is_named(current, "German") ? 500.0f : 460.0f;
        const long double left = (long double)edge - 40.0f - width, top = (long double)control(0x184)->bottom - height;
        Rows::put(control(0x388), self, {(float)left, (float)top, (float)(left + width), (float)(top + height)});
    }
    {
        Window *const t = control(0x384);
        Text current;
        call<void>(0x453630, &current);
        const float edge = is_named(current, "German") ? 500.0f : 460.0f;
        float room[4];
        const float above = control(0x388)->top;
        const volatile float height = Rows::size(t, room)[1];
        const volatile float width = Rows::size(t, room)[0];
        const float *const s = Rows::size(t, room);
        const long double top = (long double)above - 4.0f - height, left = (long double)edge - 16.0f - width;
        Rows::put(t, self, {(float)left, (float)top, (float)(s[0] + left), (float)(s[1] + top)});
    }

    rows.page = page;
    rows.y = -25.0f;
    rows.at(5.0f, control(0x360));
    rows.list_after(control(0x360)->right, 5.0f, control(0x364));
    rows.y = -25.0f - row;
    rows.at(5.0f, control(0x368));
    rows.list_after(control(0x368)->right, 5.0f, control(0x36c));
    rows.down(wide_row);
    set_label(control(0x370), 0xf42290);
    set_help(control(0x370), 0xf4226c);
    set_flag(control(0x370), &self->at(0x374), 2);
    rows.at(5.0f, control(0x370));
    rows.down(row);
    if (self->at(0x374) >> 1 & 1) {   // the details, set one by one
        rows.at(120.0f, control(0xe8));
        rows.at(260.0f, control(0xec));
        static const SliderRow sliders[10] = {
            {0xf0, 0xf425d8, 3, 4},       {0xfc, 0xf425bc, 5, 6},       {0x108, 0xf4259c, 7, 8},       {0x114, 0xf42580, 9, 0xa},
            {0x120, 0xf42560, 0xb, 0xc},  {0x12c, 0xf42544, 0xd, 0xe},  {0x138, 0xf42524, 0xf, 0x10},  {0x144, 0xf42504, 0x11, 0x12},
            {0x150, 0xf424e8, 0x13, 0x14}, {0x15c, 0xf424cc, 0x15, 0x16}};
        for (uint32_t k = 0; k < 10; k++) {
            rows.down(k ? low_row : row);
            slider_row(self, rows.y, sliders[k], true, 3.0f);
        }
        rows.down(row);
        rows.at(5.0f, control(0x168));
        call<void, float, float, float>(0x6a82d0, control(0x16c), 0.0f, 1500.0f, 5.0f);
        call<void, uint32_t, uint32_t>(0x6a7920, control(0x16c), 4, 0);
        {
            float room[4];
            const float *const s = Rows::size(control(0x16c), room);
            const float left = control(0xec)->left, top = rows.y;
            Rows::put(control(0x16c), page, {left, top, left + 70.0f, s[1] + top});
        }
        ((void(__fastcall *)(uint32_t, Window *))0x479770)(0x19, control(0x16c));
        rows.down(row);
    } else {
        hide(control(0xe8));
        hide(control(0xec));
        for (uint32_t at = 0xf0; at < 0x168; at += 4)
            if (control(at)) hide(control(at));
        hide(control(0x168));
        hide(control(0x16c));
    }
    set_action(0x19, control(0x170));
    set_label(control(0x170), 0xf4242c);
    set_help(control(0x170), 0xf42400);
    rows.at(5.0f, control(0x170));
    set_label(control(0x174), 0xf423dc);
    set_tooltip(control(0x174), 0xf423b4);
    set_flag(control(0x174), (void *)0x10f45d4, 1);
    rows.list_after(control(0x170)->right, 10.0f, control(0x174), false);
    rows.down(row);
    set_label(control(0x180), 0xf42390);
    set_help(control(0x180), 0xf42368);
    set_flag(control(0x180), (void *)0x1400150, 1);
    rows.at(5.0f, control(0x180));
    rows.down(row);
    slider_row(self, rows.y, {0x178, 0xf424a8, 0x17, 0x1e}, false, 1.0f);   // _TextureLOD
    set_help(control(0x178), 0xf42484);
    rows.down(row);

    const auto next = [&rows, &control, row](float left, uint32_t at) {
        rows.at(left, control(at));
        rows.down(row);
    };
    next(5.0f, 0x38c);
    next(5.0f, 0x390);
    next(5.0f, 0x394);
    if (game(0x133a2c0)) next(5.0f, 0x398);
    if (game(0x10edaf0))
        for (uint32_t at = 0x3a0; at <= 0x3b0; at += 4) next(10.0f, at);
    else if (game(0x133a2c4))
        next(5.0f, 0x39c);
    next(5.0f, 0x3c4);
    next(5.0f, 0x3b4);
    next(5.0f, 0x3c0);
    rows.at(5.0f, control(0x3bc));
    {
        float room[4];
        const float width = Rows::size(control(0x3bc), room)[0];
        rows.list_after(width, 15.0f, control(0x3b8));
    }
    rows.down(row);
    if (has_extra()) next(5.0f, 0x3c8);
    else hide(control(0x3c8));
    if (game(0x12f460c)) {
        next(5.0f, 0x3d0);
        if (game(0x10edba0)) next(10.0f, 0x3d4);
        else hide(control(0x3d4));
    } else {
        hide(control(0x3d0));
        hide(control(0x3d4));
    }
    next(5.0f, 0x3d8);

    // the page as long as its rows, the dialog laid out where it is
    const Rect extent = {0.0f, rows.y, 0.0f, 0.0f};
    Window *const on = control(0xe0);
    call<void, const Rect *>(0xbe7450, (uint8_t *)on + 0x154, &extent);
    call<void>(0x6a3e90, on);
    float room[4];
    const float *const s = Rows::size(self, room);
    const Rect whole = {self->left, self->top, s[0] + self->left, s[1] + self->top};
    call<void, const Rect *>(0x6afaf0, self, &whole);
}
static const uint8_t game_options_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xab, 0xa7, 0xe2, 0x00};
REWRITE("GameOptionsDialog::Build", 0x60ab70, game_options_original, &game_options_build, &g_option_pages);

// ---- TrackEditor::Build(this, park, extra, scope, name) (0x4F89E0): the window that builds a coaster's track ----------------
// thiscall, ret 0x10, gives this: its constructor. The window's name is the editor's own (0x12F4FF0, the scope when none is
// given) before the one given; its buttons are made by name in it (a row of curves and slopes, what a piece can have, the banks on
// a picture of their own), each with a picture and a tooltip from the table at 0x10EE328, then the angle, time and speed boxes
// and the parts that keep the track being built.
namespace {
struct EditorScope {
    uint32_t pad0;
    uint8_t registered;                  // +4: its event names are in
    uint8_t pad5[3];
    const char *name;                    // +8
};
inline const EditorScope *editor_scope() { return *(const EditorScope **)0x12f4ff0; }
// a window's name: its kind's own scope's and the one given, or the scope's alone
template <class Set> void with_full_name(uint32_t own_scope, const EditorScope *scope, Text *name, Set give) {
    const auto own = [own_scope] { return *(const EditorScope **)(uintptr_t)own_scope; };
    const EditorScope *const base = own();
    const auto set = [&](const Text *to) { give(scope ? scope : own(), to); };
    if (!name) {
        Text made;
        set(call<const Text *, const EditorScope *>(0x41c740, &made, base));
        return;
    }
    {
        const Text first(base->name ? wide_text(base->name) : no_wide_text());
        Text before, whole;
        call<void, Text *, const char *>(0x403be0, (void *)&first, &before, ":");
        call<void, Text *, const Text *>(0x403bb0, &before, &whole, name);
        if (whole.block != name->block) {
            let_go(name->block);
            name->block = whole.shared();
        }
    }
    set(name);
}
void name_window(Window *self, uint32_t own_scope, const EditorScope *scope, Text *name) {
    with_full_name(own_scope, scope, name, [self](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *>(0x6af7e0, self, in, full);
    });
}
// an event heard by one of a window's parts, for a scope
void listen(const EditorScope *scope, uint32_t event, uint32_t part) {
    uint32_t room[16];
    call<void, const void *>(0xbecc10, (void *)scope, call<const void *, uint32_t, uint32_t>(0xbeca40, room, event, part));
    call<void>(0xbec5e0, room);
}
// a control made with a name: the memory for it, then its constructor given the name as the window's scope makes it (0x6A39D0)
template <class Make> Window *new_named(Window *on, uint32_t size, uint32_t name, Make make) {
    void *const p = memory(size);
    if (!p) return nullptr;
    const Text text(wide_text(name_at(name)));
    Text full;
    return make(p, call<Text *, const Text *, Window *, const EditorScope *>(0x6a39d0, &full, &text, on, editor_scope()));
}
Window *new_button(Window *on, uint32_t name) {
    return new_named(on, 0x13c, name, [](void *p, Text *full) {
        return call<Window *, uint32_t, Text *, uint32_t, uint32_t>(0x67be80, p, 0, full, 0x11, 0xa0);
    });
}
Window *new_plain(uint32_t size, uint32_t maker, uint32_t flags) {
    void *const p = memory(size);
    return p ? call<Window *, uint32_t, uint32_t, uint32_t>(maker, p, 0, 0, flags) : nullptr;
}
Window *new_part(uint32_t size, uint32_t maker) {
    void *const p = memory(size);
    return p ? call<Window *, uint32_t, uint32_t>(maker, p, 0, 0) : nullptr;
}
struct Picture {
    uint8_t pad0[8];
    float width, height;
};
// a text reference's picture, for one that names a picture
const Picture *picture_of(const uint32_t *ref) { return *(const Picture **)((const uint8_t *)(uintptr_t)ref[2] + 0xc); }
// the table of button pictures: each a picture's name (0x4F06B0 looks it up) and a tooltip's
struct ButtonArt {
    uint32_t picture;
    const char *tooltip;
};
struct ArtRef {
    uint32_t room[16];
    const uint32_t *found;
    explicit ArtRef(const ButtonArt *art) : found(call<const uint32_t *, uint32_t *>(0x4f06b0, (void *)art, room)) {}
    ArtRef(const ArtRef &) = delete;
    ~ArtRef() { call<void>(0xbd1880, room); }
};
struct EditorButtons {
    Window *self;
    Window *&control(uint32_t at) { return *(Window **)((uint8_t *)self + at); }
    static const ButtonArt *art(uint32_t k) { return (const ButtonArt *)0x10ee328 + k; }
    // the button at that place in the window given its picture, and kept as the kth
    Window *dress(uint32_t at, uint32_t k) {
        control(0x748 + 4 * k) = control(at);
        {
            const ArtRef picture(art(k));
            call<void, const uint32_t *, uint32_t>(0x67b4b0, control(at), picture.found, 0);
        }
        call<void, uint32_t>(0x67a7a0, control(at), 1);
        return control(at);
    }
    void place(uint32_t at, uint32_t k, const Rect &where) {
        Rows::put(dress(at, k), self, where);
        const char *const tooltip = art(k)->tooltip;
        if (!*tooltip) return;
        const NamedText ref((uint32_t)(uintptr_t)tooltip, 0x4040f0, 0x12f4ff8);
        call<void, const uint32_t *>(0xbd14e0, (uint8_t *)control(at) + 0x9c, ref.found);
    }
};
// a box for one of a piece's parameters: the frame on the panel, the label as far in as it is large, and the number's slider
void parameter_box(Window *panel, Window *frame, Window *label) {
    call<void, uint32_t, Window *>(0x6b1330, frame, 6, panel);
    frame->at(0x11c) = 0x40000000;       // (2.0)
    call<void>(0x679450, frame);
    const long double height = (long double)label->bottom - label->top, width = (long double)label->right - label->left;
    Rows::put(label, frame, {(float)width, (float)height, (float)(width + width), (float)(height + (float)height)});
}
const uint8_t *piece_chosen(Window *track) { return call<const uint8_t *>(0xbb3e70, call<void *>(0xbb4280, track)); }   // (its kind, then how many there are)
void advisor_made() {
    if (game(0x12f8084)) return;
    if (void *const p = memory(0x54)) call<void, uint32_t>(0x659770, p, 0);
}
}   // namespace
static volatile long g_track_editors;
static Window *__fastcall track_editor_build(Window *self, void *, void *park, uint32_t extra, EditorScope *scope, Text *name) {
    g_track_editors++;
    const auto word = [self](uint32_t at) -> uint32_t & { return self->at(at); };
    const auto byte = [self](uint32_t at) -> uint8_t & { return *((uint8_t *)self + at); };
    EditorButtons buttons = {self};
    const auto control = [&buttons](uint32_t at) -> Window *& { return buttons.control(at); };

    // its name, and the parts of the object
    name_window(self, 0x12f4ff0, scope, name);
    void *const listener = (uint8_t *)self + 0xd4;
    call<void, Window *>(0x6af6c0, listener, self);
    call<void, uint32_t>(0xcd2b30, (uint8_t *)self + 0xf8, game(0x10ec9e8));
    call<void>(0x441030, (uint8_t *)self + 0x104);
    call<void>(0x441090, (uint8_t *)self + 0x114);
    call<void, void *>(0x4b85a0, (uint8_t *)self + 0x134, park);
    static const uint32_t tables[][2] = {{0, 0xf35f98}, {4, 0xf35f80}, {0xd4, 0xf35f54}, {0xf4, 0xf35f3c}, {0xf8, 0xf35f34}, {0x100, 0xf35f30},
                                         {0x104, 0xf35f2c}, {0x114, 0xf35f24}, {0x124, 0xf35f18}, {0x128, 0xf35f10}, {0x12c, 0xf35f08},
                                         {0x130, 0xf35ef8}, {0x134, 0xf35ef4}, {0x13c, 0xf35ef0}, {0x140, 0xf35ee8}, {0x144, 0}};
    for (const auto &t : tables) word(t[0]) = t[1];

    // ---- the controls
    control(0x148) = new_named(self, 0x3c0, 0xf34420, [](void *p, Text *full) { return call<Window *, uint32_t, Text *>(0x4bd4e0, p, 0, full); });
    word(0x14c) = extra;
    word(0x150) = 0;
    static const uint32_t button_names[30] = {   // +0x154 on: curves, slopes, banks and what else a piece can have
        0xf3623c, 0xf36234, 0xf3622c, 0xf36224, 0xf3621c, 0xf36214, 0xf3620c, 0xf36204, 0xf361fc, 0xf361f4, 0xf361ec, 0xf361e4, 0xf361dc, 0xf361d4, 0xf361cc,
        0xf361c0, 0xf361b8, 0xf361b0, 0xf361a8, 0xf361a0, 0xf36194, 0xf36188, 0xf36180, 0xf36178, 0xf36170, 0xf36168, 0xf36160, 0xf36158, 0xf36150, 0xf36148};
    for (uint32_t k = 0; k < 30; k++)
        control(0x154 + 4 * k) = k != 21 ? new_button(self, button_names[k])   // (the banks' background is no button)
                                         : new_named(self, 0xd4, button_names[k], [](void *p, Text *full) { return call<Window *, uint32_t, Text *>(0x6af7e0, p, 0, full); });
    control(0x1cc) = new_plain(0x118, 0x6ab2a0, 0x210);
    control(0x1d0) = new_plain(0x118, 0x6ab2a0, 0x210);
    byte(0x1d4) = 0;
    control(0x1d8) = new_button(self, 0xf36138);   // AutoComplete
    control(0x1dc) = new_button(self, 0xf3612c);
    control(0x1e0) = new_button(self, 0xf3611c);
    const auto label = [](uint32_t text) -> Window * {
        void *const p = memory(0xd4);
        if (!p) return nullptr;
        const NamedText ref(text, 0x41cb90, 0x12f4ff8);
        return call<Window *, uint32_t, uint32_t, const uint32_t *, uint32_t>(0x69a280, p, 0, 0, ref.found, 1);
    };
    control(0x1e4) = new_plain(0x12c, 0x679fb0, 0x3ed);
    control(0x1e8) = label(0xf34d34);              // TrackPieceParam_Angle
    control(0x1ec) = new_plain(0x10c, 0x6a8d00, 0x5010);
    word(0x1f0) = 0;
    control(0x1f4) = new_plain(0x12c, 0x679fb0, 0x3ed);
    control(0x1f8) = label(0xf36104);              // _Time
    control(0x1fc) = new_plain(0x10c, 0x6a8d00, 0x5010);
    word(0x200) = 3;
    control(0x204) = new_plain(0x12c, 0x679fb0, 0x3ed);
    control(0x208) = label(0xf360ec);              // _Speed
    control(0x20c) = new_plain(0x10c, 0x6a8d00, 0x5010);
    word(0x210) = 4;
    control(0x214) = new_plain(0x12c, 0x679fb0, 0x1ed);
    uint32_t link = 0x218;
    for (uint32_t k = 0; k < 30; k++) {
        if (k == 21) continue;
        call<void, Window *, void *>(0x6af710, (uint8_t *)self + link, control(0x154 + 4 * k), listener);
        link += 0x20;
    }
    control(0x5b8) = new_part(0xd4, 0x4f0390);
    control(0x5bc) = new_part(0xd4, 0x4efdf0);
    control(0x5c0) = new_part(0x188, 0x5eabd0);
    for (uint32_t at = 0x5c4; at <= 0x5d4; at += 4) word(at) = 0;
    void *const pieces = memory(0x60);
    word(0x5d8) = pieces ? call<uint32_t, uint32_t>(0x5d1e60, pieces, 1) : 0;

    // ---- what it keeps
    word(0x5dc) = 0;
    call<void>(0x5d10b0, (uint8_t *)self + 0x5e4);
    word(0x60c) = word(0x614) = word(0x618) = word(0x620) = 0;
    byte(0x610) = byte(0x61c) = byte(0x624) = 0;
    call<void>(0x5d10b0, (uint8_t *)self + 0x628);
    byte(0x658) = 0;
    word(0x65c) = word(0x660) = word(0x664) = 0;
    byte(0x668) = 1;
    word(0x6fc) = 0x7f7fffff;            // (as far as can be)
    for (uint32_t at : {0x704, 0x708, 0x710, 0x718, 0x720, 0x724, 0x730, 0x740, 0x744}) word(at) = 0;
    for (uint32_t at : {0x700, 0x714, 0x728}) word(at) = 0x3f800000;   // (1.0)
    word(0x7c8) = (uint32_t)(uintptr_t)&word(0x7d4);                     // (an empty list)
    word(0x7cc) = word(0x7d0) = word(0x7d4) = word(0x7dc) = 0;
    word(0x7d8) = (uint32_t)(uintptr_t)&word(0x7c8);
    word(0x7ec) = 0;
    byte(0x7f0) = 0;
    byte(0x7f1) = 1;
    word(0x7f8) = 0xffffffff;
    word(0x7fc) = 0;
    call<void, uint32_t, uint32_t, uint32_t>(0x402bf0, (uint8_t *)self + 0x800, 0, 0, 0);
    byte(0x804) = 0;
    word(0x808) = 0;
    byte(0x814) = (*(const uint8_t **)0x1106cf8)[0x30];

    // the events it listens to, once for a scope (the editor's own then marked)
    const EditorScope *const events = scope ? scope : editor_scope();
    if (!events->registered) {
        listen(events, 0x1400128, 0xf8);
        listen(events, 0x1305d04, 0xd4);
    }
    if (!scope) const_cast<EditorScope *>(editor_scope())->registered = 1;
    *(Window **)0x12f4fe4 = self;
    call<void, void *>(0x4bbbb0, control(0x148), (uint8_t *)self + 0xf4);

    // ---- where they go: the track's view and its edge, then the rows of buttons
    Rows::put(control(0x5b8), self, {30.0f, 0.0f, 636.0f, 100.0f}, 7);
    Rows::put(control(0x5bc), self, {636.0f, 0.0f, 652.0f, 100.0f}, 7);
    for (uint32_t k = 0; k < 7; k++) buttons.place(0x154 + 4 * k, k, {40.0f + 30.0f * (float)k, 68.0f, 68.0f + 30.0f * (float)k, 93.0f});
    for (uint32_t k = 0; k < 7; k++) buttons.place(0x170 + 4 * k, 7 + k, {40.0f + 30.0f * (float)k, 37.0f, 69.0f + 30.0f * (float)k, 67.0f});

    // what a piece can have, two rows filled column by column: what the ride's track can't have gives its place to the next
    int32_t &placed = *(int32_t *)&word(0x7e8);
    placed = 0;
    volatile float x;
    Window *track;
    {
        uint8_t can_have[0x60];
        call<void, uint32_t>(0x5d1e60, can_have, 1);
        Window *const ride = call<Window *>(0x448200, park);
        if (ride) {
            if (!*((const uint8_t *)ride + 0x378)) {
                void *const type = *(void **)(uintptr_t)(ride->at(0x364) + 0xc);
                ride->at(0x374) = type ? call<uint32_t>(0x4b4840, type) : 0;
                *((uint8_t *)ride + 0x378) = 1;
            }
            call<void, uint8_t *>(0x59d940, (void *)(uintptr_t)ride->at(0x374), can_have);
        }
        static const uint16_t extras[7][3] = {{0x18c, 14, 0x20}, {0x190, 15, 0x21}, {0x194, 16, 0x22}, {0x19c, 18, 0x24},
                                              {0x198, 17, 0x23}, {0x1a0, 19, 0x25}, {0x1a4, 20, 0}};   // (button, picture, which it needs)
        for (const auto &e : extras) {
            const float top = placed & 1 ? 68.0f : 37.0f;
            x = (float)(placed / 2) * 30.0f + 250.0f;
            const float left = x;
            buttons.place(e[0], e[1], {left, top, left + 28.0f, top + 25.0f});
            if (e[2] && can_have[e[2]]) placed++;
        }
        track = (Window *)(uintptr_t)ride->at(0x6f4);
        if (piece_chosen(track)[1] >= 3 && track->at(0x1a4)) placed++;
        x = (float)((placed + 1) / 2) * 30.0f + 250.0f;
        call<void>(0x5d24b0, can_have);
    }

    // the banks, round their picture
    {
        const NamedText background(0xf360c8, 0x41cb90, 0x12f4ff8);   // AttractionEditor_BankBackground
        const Picture *const size = picture_of(background.found);
        const float width = size->width, height = size->height, left = x;
        Window *const bank = control(0x1a8);
        Rows::put(bank, self, {left, 37.0f, left + width, height + 37.0f});
        call<void, const uint32_t *, uint32_t>(0x6b0230, control(0x1a8), background.found, 0);
        struct BankPlace {
            float up, left, wider;       // (from the picture's foot; its right edge as wide as its own picture and this)
        };
        static const BankPlace places[8] = {{18.0f, 22.0f, 22.0f}, {25.0f, 38.0f, 38.0f}, {38.0f, 44.0f, 44.0f}, {53.0f, 38.0f, 38.0f},
                                            {58.0f, 22.0f, 22.0f}, {53.0f, 6.0f, 6.0f},   {38.0f, 2.0f, 2.0f},   {24.0f, 7.0f, 7.0f}};
        for (uint32_t k = 0; k < 8; k++) {
            Window *const button = buttons.dress(0x1ac + 4 * k, 21 + k);
            const ArtRef art(EditorButtons::art(21 + k));
            const Picture *const own = picture_of(art.found);
            long double top = (long double)height - places[k].up;
            if (k == 5 || k == 6) {              // (the third's and fourth's, kept as floats)
                const volatile float kept = (float)top;
                top = kept;
            }
            Rows::put(button, control(0x1a8), {places[k].left, (float)top, own->width + places[k].wider, (float)(own->height + top)});
        }
        const float after = (float)((long double)left + width + 5.0f - 1.0f);
        *(float *)&word(0x7e0) = after;
        *(float *)&word(0x7e4) = 36.0f;
    }

    // the parameters' panel: a box each, only shown when a piece has it
    call<void, uint32_t, uint32_t>(0x6a9e50, control(0x1cc), 8, 8);
    call<void, uint32_t, uint32_t>(0x6a9e50, control(0x1cc), 0x30, 0x10);
    Rows::put(control(0x1cc), self, {40.0f, 4.0f, 260.0f, 35.0f});
    Window *const &panel = control(0x214);
    Rows::put(panel, self, {75.0f, 4.0f, 275.0f, 35.0f});
    panel->at(0x11c) = 0x40800000;       // (4.0)
    call<void>(0x679450, panel);
    const auto hide = [](Window *w) { call<void>(0x6b0990, w); };
    parameter_box(panel, control(0x1f4), control(0x1f8));
    Rows::put(control(0x1fc), control(0x1f4), {0.0f, 0.0f, 40.0f, 18.0f});
    hide(control(0x1f4));
    parameter_box(panel, control(0x204), control(0x208));
    call<void, uint32_t, uint32_t>(0x6a7910, control(0x20c), 0x1f000, 0xb000);
    Rows::put(control(0x20c), control(0x204), {0.0f, 0.0f, 105.0f, 18.0f});
    hide(control(0x204));
    parameter_box(panel, control(0x1e4), control(0x1e8));
    Rows::put(control(0x1ec), control(0x1e4), {0.0f, 0.0f, 50.0f, 18.0f});
    hide(control(0x1e4));
    buttons.place(0x1d8, 29, {280.0f, 1.0f, 323.0f, 31.0f});
    buttons.place(0x1dc, 30, {325.0f, 1.0f, 363.0f, 27.0f});
    buttons.place(0x1e0, 31, {365.0f, 1.0f, 406.0f, 31.0f});
    call<void>(0x4f1a70, self);
    Rows::put(control(0x5c0), self, {413.0f, 0.0f, 648.0f, 100.0f});
    call<void, void *, uint32_t>(0x4f8100, self, park, 0);
    call<void>(0x827790, (uint8_t *)self + 0x128);
    if (word(0x5cc)) call<void, uint32_t>(0x4c1740, control(0x5cc), 0);

    // the view told, and the window as wide as it needs to be
    uint32_t &view = *(uint32_t *)(uintptr_t)(game(0x1103c58) + 0x2dc);
    view |= 1;
    view = *(const uint8_t *)0x12f4fe0 ? view | 2 : view & ~2u;
    Window *const list = control(0x5c0);
    const float left = self->left, top = self->top;
    if (list->at(0x94) & 1) {
        const Rect whole = {left, top, left + 652.0f, top + 100.0f};
        call<void, const Rect *>(0x6afaf0, self, &whole);
        const Window *const screen = *(const Window **)0x12f83f0;
        if ((long double)screen->right - screen->left < 1000.0f) {
            advisor_made();
            call<void, uint32_t>(0x6595d0, *(void **)0x12f8084, 2);
        }
    } else {
        const long double width = 652.0f - ((long double)list->right - list->left);
        const Rect whole = {left, top, (float)(width + left), top + 100.0f};
        call<void, const Rect *>(0x6afaf0, self, &whole);
    }
    call<void, uint32_t>(0x4bee50, park, 0);
    *((uint8_t *)(uintptr_t)game(0x1103b6c) + 0x66a) = 1;
    if (Window *const ride = control(0x5cc)) {
        track = (Window *)(uintptr_t)ride->at(0x6f4);
        if (piece_chosen(track)[1] >= 3 && piece_chosen(track)[0] == 0x15) {
            uint8_t *const mode = *(uint8_t **)0x1313c88;
            *(uint32_t *)(mode + 0x20) = 2;
            mode[0x24] = 1;
            control(0x150) = new_part(0x13c, 0x4f0080);
            advisor_made();
            call<void, uint32_t, Window *>(0x63b270, *(void **)(uintptr_t)(game(0x12f8084) + 0x2c), 5, control(0x150));
        }
    }
    return self;
}
static const uint8_t track_editor_original[] = {0x6a, 0xff, 0x68, 0x64, 0x8d, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TrackEditor::Build", 0x4f89e0, track_editor_original, &track_editor_build, &g_track_editors);

// ---- MusicChooser::Build(this, unused) (0x5406F0): the music sorted into its genres ----------------------------------------------------
// thiscall, ret 4, gives this: its constructor. Makes the twenty-three genres, each with the name it is saved under, the one shown and
// what its sound is like; reads the player's own choices from MusicGenre.txt when there is one; then adds the sound files of the
// Music folder that weren't in it, a kind of file at a time.
namespace {
struct ListRoot {                        // an empty list: its end is inside it
    void **first;
    uint32_t count, spare;
    void *end;
    void *back;
    uint32_t end_spare;
};
void make_empty(void *at) {
    ListRoot *const list = (ListRoot *)at;
    list->spare = 0;
    list->end_spare = 0;
    list->first = &list->end;
    list->end = nullptr;
    list->count = 0;
    list->back = list;
}
struct Genre {
    void *style;
    uint8_t music[0x18];                 // (a list)
};
struct GenreKind {
    uint32_t saved_as, shown, strength, sound;   // (a text's name; where its shown name, a number and eleven more are)
};
const GenreKind genre_kinds[23] = {
    {0xf38f28, 0x1300ea4, 0x12f51e0, 0x12f51e4}, {0xf38f0c, 0x12feae0, 0x12f51d0, 0x10ee458}, {0xf38ef4, 0x13022c4, 0x10ee484, 0x10ee488},   // Other, Alternative, Blues
    {0xf38ed8, 0x13029fc, 0x10ee4b4, 0x10ee4b8}, {0xf38ebc, 0x13057ec, 0x10ee4e4, 0x10ee4e8}, {0xf38ea4, 0x12f8c5c, 0x10ee514, 0x10ee518},   // Childrens, Classical, Country
    {0xf38e8c, 0x12fe514, 0x10ee544, 0x10ee548}, {0xf38e6c, 0x12fa0d0, 0x10ee574, 0x10ee578}, {0xf38e50, 0x130195c, 0x10ee5a4, 0x10ee5a8},   // Dance, EasyListening, Electronic
    {0xf38e38, 0x1305124, 0x12f51d4, 0x10ee5d4}, {0xf38e20, 0x1302e40, 0x10ee600, 0x10ee604}, {0xf38e04, 0x12ff720, 0x10ee630, 0x10ee634},   // Folk, House, Industrial
    {0xf38dec, 0x13036e4, 0x10ee660, 0x10ee664}, {0xf38dd4, 0x12ff448, 0x10ee690, 0x10ee694}, {0xf38dbc, 0x12f94ac, 0x10ee6c0, 0x10ee6c4},   // Techno, Trance, HipHop
    {0xf38da4, 0x12fe894, 0x12f51d8, 0x10ee6f0}, {0xf38d8c, 0x12f89a0, 0x10ee71c, 0x10ee720}, {0xf38d74, 0x1303e54, 0x10ee74c, 0x10ee750},   // Holiday, Jazz, NewAge
    {0xf38d60, 0x1300cac, 0x12f51dc, 0x10ee77c}, {0xf38d44, 0x12ff26c, 0x10ee7a8, 0x10ee7ac}, {0xf38d2c, 0x12fe2c8, 0x10ee7d8, 0x10ee7dc},
    {0xf38d10, 0x1304c38, 0x10ee808, 0x10ee80c}, {0xf38cf8, 0x1301fd0, 0x10ee838, 0x10ee83c}};   // (the last: World)
Genre *new_genre() {
    Genre *const g = (Genre *)memory(sizeof(Genre));
    if (!g) return nullptr;
    g->style = nullptr;
    make_empty(g->music);
    return g;
}
void *new_style(const GenreKind &kind) {
    void *const p = memory(0x3c);
    if (!p) return nullptr;
    const NamedText saved(kind.saved_as);
    const Text saved_as(wide_or_none(saved.chars()));
    const Text shown(wide_or_none((const uint16_t *)(uintptr_t)game(kind.shown)));
    return call<void *, const Text *, const Text *, float, uint32_t>(0x53cad0, p, &shown, &saved_as, *(const float *)(uintptr_t)kind.strength, kind.sound);
}
void join(const Text &a, const char *b, Text &whole) { call<void, Text *, const char *>(0x403be0, (void *)&a, &whole, b); }
// a wide text's bytes, for the file functions
struct Narrow : Text {
    explicit Narrow(const Text &from) { call<void, const Text *>(0xbd01c0, this, &from); }
};
// the files found in a folder, one at a time
struct Found;
struct FoundCalls {
    void *call0;
    uint8_t(__thiscall *there_is)(Found *);   // (one more)
    void(__thiscall *next)(Found *);
    void *name;
    uint8_t(__thiscall *is_folder)(Found *);
};
struct Found {
    const FoundCalls *calls;
};
struct Finder {
    void *pad0;
    Found *found;                        // +4
    uint32_t pad8[14];
};
}   // namespace
static volatile long g_music_choosers;
static void *__fastcall music_chooser_build(uint8_t *self, void *, uint32_t) {
    g_music_choosers++;
    const auto word = [self](uint32_t at) -> uint32_t & { return *(uint32_t *)(self + at); };
    word(0) = 0xf2694c;
    call<void, uint32_t>(0xcd2b30, self + 4, game(0x10ec9e4));
    word(0) = 0xf38cf0;
    word(4) = 0xf38ce8;
    call<void, uint32_t, uint32_t>(0xcded30, self + 0xc, 0, 0x80);
    TextBlock *&folder = *(TextBlock **)(self + 0x2c);
    folder = no_wide_text();
    Genre **&genres = *(Genre ***)(self + 0x30);
    genres = nullptr;
    word(0x34) = 0;
    make_empty(self + 0x38);
    self[0x50] = 0;
    call<void, uint32_t>(0x53c6e0, self + 0x30, 23);
    for (uint32_t k = 0; k < 23; k++) {
        genres[k] = new_genre();
        void *const style = new_style(genre_kinds[k]);
        genres[k]->style = style;        // (the game too writes it whether or not there was memory for the genre)
    }

    // where the music is
    {
        const char *const documents = ((const char *(__cdecl *)())0xc03a80)();
        const Text in(documents ? wide_text(documents) : no_wide_text());
        Text music;
        join(in, "Music", music);
        if (music.block != folder) {
            let_go(folder);
            folder = music.shared();
        }
    }

    // the player's choices
    Text choices;
    {
        Text user, data, atari, whole;
        const Text *const product = call<const Text *>(0x458150, &user);
        const Text *const root = call<const Text *>(0x458820, &data);
        join(*root, "\\Atari\\", atari);
        call<void, Text *, const Text *>(0x403bb0, &atari, &whole, product);
        join(whole, "\\MusicGenre.txt", choices);
        let_go(whole.handed_over());
        let_go(atari.handed_over());
        let_go(data.handed_over());
    }
    self[0x50] = 1;                      // (to be written, unless it can be read)
    bool there;
    {
        const Narrow path(choices);
        there = call<uint8_t>(0xbe45e0, (void *)&path);
    }
    if (there) {
        uint32_t file[16];
        {
            const Narrow path(choices);
            call<void, const Text *, uint32_t>(0xbe5fd0, file, &path, 0);
        }
        if (call<uint8_t>(0xbe40d0, file)) self[0x50] = call<uint8_t, void *>(0x540610, self, file);
        call<void>(0xbe4f30, file);
    }

    // the music itself: *.wav, *.snd, *.au, *.aif, *.aifc, *.wma, *.mp3
    for (uint32_t k = 0; k < 7; k++) {
        const char *const kind = ((const char *const *)0x10ee868)[k];
        Finder files;
        {
            const Text pattern(kind ? made_by(0xbcfb10, kind) : ((TextBlock * (__fastcall *)(uint8_t))0xbd0520)(1));
            const Narrow in(*(const Text *)&folder);
            call<void, const Text *, const Text *>(0xbe5570, &files, &in, &pattern);
        }
        while (files.found->calls->there_is(files.found)) {
            if (!files.found->calls->is_folder(files.found)) {
                const Text artist(wide_text("")), title(wide_text(""));
                Text name, wide_name;
                const Text *const found = call<const Text *, Text *>(0x4042d0, &files, &name);
                call<void, const Text *>(0xbcfef0, &wide_name, found);
                call<void, const Text *, const Text *, const Text *, uint32_t>(0x53eb40, self, &wide_name, &title, &artist, 1);
                let_go(wide_name.handed_over());
            }
            files.found->calls->next(files.found);
        }
        call<void>(0xbe47b0, &files);
    }
    if (game(0x10edc20)) call<void, TextBlock *>(0x53eea0, self, wide_text(""));   // (which lets the text go)
    return self;
}
static const uint8_t music_chooser_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x3c, 0xcc, 0xe1, 0x00};
REWRITE("MusicChooser::Build", 0x5406f0, music_chooser_original, &music_chooser_build, &g_music_choosers);

// ---- AvatarEditor::Build(this, scope, name, owner) (0x749DC0): the people designer -------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Named as the coaster editor is (its own scope at 0x13064D4), then its controls:
// the person's name, their kind, the five parts of how they look with a palette each, what they do in the picture that turns,
// and how wild a ride they like; and the twenty kinds of person that can be made.
namespace {
struct PersonKind {                      // 20 bytes
    TextBlock *name;
    uint32_t kind, which;
    float size;
    uint8_t special;                     // +0x10: someone in particular
};
const struct {
    uint32_t name, kind, which, special;
} person_kinds[20] = {{0xf6b920, 7, 0, 0}, {0xf6b900, 7, 1, 0}, {0xf6b8e0, 7, 2, 0}, {0xf6b8c4, 7, 3, 0}, {0xf6b8a8, 7, 4, 0},   // the entertainers
                      {0xf6b88c, 7, 5, 0}, {0xf6b870, 7, 6, 0},
                      {0xf56eac, 4, 0, 0}, {0xf56ebc, 5, 0, 0}, {0xf56ecc, 6, 0, 0}, {0xf56ef0, 8, 0, 0}, {0xf56efc, 11, 0, 1},   // the staff, and the inspector
                      {0xf56e9c, 12, 0, 0}, {0xf56f10, 9, 0, 0},
                      {0xf6b860, 3, 1, 1}, {0xf6b854, 3, 2, 1}, {0xf6b844, 3, 3, 1}, {0xf6b834, 3, 4, 1}, {0xf6b824, 3, 5, 1}, {0xf6b818, 3, 6, 1}};   // the famous
void copy_kind(PersonKind *to, const PersonKind &from) {
    to->name = from.name;
    to->name->holders++;
    to->kind = from.kind;
    to->which = from.which;
    to->size = from.size;
    to->special = from.special;
}
struct PersonKinds {
    PersonKind kinds[20];
    PersonKinds() {
        for (uint32_t k = 0; k < 20; k++) {
            PersonKind made;
            const PersonKind *const got = call<const PersonKind *, TextBlock *, uint32_t, uint32_t, float, uint32_t>(
                0x746590, &made, wide_text(name_at(person_kinds[k].name)), person_kinds[k].kind, person_kinds[k].which, 2.0f, person_kinds[k].special);
            copy_kind(&kinds[k], *got);
            let_go(made.name);
        }
    }
    PersonKinds(const PersonKinds &) = delete;
    ~PersonKinds() {
        for (uint32_t k = 20; k--;) let_go(kinds[k].name);
    }
};
// a game picture's, by name
struct NamedPicture : NamedText {
    explicit NamedPicture(uint32_t name) : NamedText(name, 0x41cb90) {}
    uint32_t checked() {
        ((void(__fastcall *)(const uint32_t **))0x431360)(&found);
        return found[2];
    }
};
uint32_t picture_named(uint32_t name) { return NamedPicture(name).checked(); }
template <class... A> Window *new_control(uint32_t size, uint32_t maker, A... more) {
    void *const p = memory(size);
    return p ? call<Window *, uint32_t, uint32_t, A...>(maker, p, 0, 0, more...) : nullptr;
}
void set_title(Window *to, uint32_t name) {
    {
        NamedText ref(name);
        ref.must_be_there();
        const Text text(wide_or_none(ref.chars()));
        TextBlock *&held = *(TextBlock **)((uint8_t *)to + 0x114);
        if (text.block != held) {
            let_go(held);
            held = text.shared();
        }
    }
    to->at(0xe0) = 0xff2384bf;           // (its colour)
}
void set_item_size(Entries &list) {
    *(float *)(list.window + 0x1b8) = 512.0f;
    *(float *)(list.window + 0x1bc) = 256.0f;
    list.changed();
}
void set_item(Entries &list, int32_t n, uint32_t name) {
    NamedText ref(name);
    ref.must_be_there();
    list.set(n, Text(wide_or_none(ref.chars())));
}
}   // namespace
static volatile long g_avatar_editors;
static Window *__fastcall avatar_editor_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t owner) {
    g_avatar_editors++;
    const auto word = [self](uint32_t at) -> uint32_t & { return self->at(at); };
    const auto control = [self](uint32_t at) -> Window *& { return *(Window **)((uint8_t *)self + at); };
    const auto add = [self](Window *w) { call<void, uint32_t, Window *>(0x6b1330, w, 6, self); };
    name_window(self, 0x13064d4, scope, name);
    call<void, uint32_t>(0xcd2b30, (uint8_t *)self + 0xd4, game(0x10ec9e8));
    word(0) = 0xf6bc38;
    word(4) = 0xf6bc20;
    word(0xd4) = 0xf6bc18;
    word(0xdc) = word(0xe0) = word(0xe4) = word(0xec) = word(0xf0) = 0;
    word(0xe8) = owner;

    // ---- the controls
    const auto new_label = [] { return new_control(0x118, 0x6ab2a0, (uint32_t)0x210); };
    const auto new_button = [](uint32_t id) { return new_control(0x13c, 0x67be80, id, (uint32_t)0x100); };
    control(0xf4) = new_label();
    control(0xf8) = new_control(0x220, 0x6846f0, game(0xf516dc), (uint32_t)0);   // (the name is typed in here)
    control(0xfc) = new_list();
    control(0x100) = new_button(0xb0a53);
    control(0x104) = new_button(0xb0a54);
    control(0x108) = new_label();
    control(0x10c) = new_control(0xe0, 0x746f50, &word(0xec));
    control(0x110) = new_label();
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(&word(0x114), 0x4c, 5, 0x746050, 0x746060);   // (the parts)
    control(0x290) = new_label();
    control(0x294) = new_list();
    static const uint32_t views[2][3] = {{0x298, 0x200007c, 0x55d}, {0x33c, 0x200007b, 0x55e}};   // (where, its id, its line in the game's source)
    for (const auto &v : views) {
        uint32_t id[7];
        call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, id, v[1], 0, 0, 0);
        call<void, const char *, uint32_t, uint32_t, uint32_t, const void *>(0x6b3570, &word(v[0]), name_at(0xf6bbf8), v[2], 0, game(0x12f83f0), id);
    }
    control(0x3e0) = new_list();
    control(0x3e4) = new_tick_box();
    control(0x3e8) = new_tick_box();
    control(0x3ec) = new_control(0xf00, 0x7489d0);   // (the person, turning)
    control(0x3f0) = new_label();
    control(0x3f4) = new_list();
    word(0x3f8) = picture_named(0xf6bbdc);
    word(0x3fc) = picture_named(0xf6bbbc);
    TextBlock *&chosen = *(TextBlock **)&word(0x400);
    chosen = no_wide_text();
    call<void, uint32_t, Window *, uint32_t>(0x6b3390, &word(0x404), 0, self, 0x4000006);
    word(0x47c) = word(0x454);
    word(0x480) = word(0x484) = 0x3fcccccd;   // (1.6)
    control(0x488) = new_tick_box();
    word(0x48c) = 0;
    if (const EditorScope *const events = scope ? scope : *(const EditorScope **)0x13064d4; !events->registered) listen(events, 0x1400128, 0xd4);
    if (!scope) (*(EditorScope **)0x13064d4)->registered = 1;
    word(0x94) |= 0x18;

    uint8_t *const person = (uint8_t *)control(0x3ec);
    set_flag(control(0x3e4), person + 0xf0, 1);
    add(control(0x3e4));
    call<void, const char *>(0x67bb20, control(0x3e4), "hold item in right hand");
    set_flag(control(0x3e8), (uint8_t *)control(0x3ec) + 0xf4, 1);
    add(control(0x3e8));
    call<void, const char *>(0x67bb20, control(0x3e8), "spin preview");
    const auto part = [&control](uint32_t k, uint32_t at) -> Window *& { return control(0x114 + 0x4c * k + at); };
    for (uint32_t k = 0; k < 5; k++) {
        part(k, 0x38) = nullptr;
        part(k, 0x3c) = new_control(0xe8, 0x69ebf0);
        part(k, 0x40) = new_control(0xe8, 0x69ebf0);
    }

    // ---- what they say
    set_title(control(0xf4), 0xf6bb80);      // PersonEditor_Name
    add(control(0xf4));
    set_help(control(0xf8), 0xf6bb68, ask);
    add(control(0xf8));
    add(control(0xfc));
    set_help(control(0x100), 0xf6bb50, ask);   // _TT_Random
    set_help(control(0x104), 0xf6bb38, ask);   // _TT_Return
    const auto add_icon = [self, &control](uint32_t picture, int32_t place, uint32_t button) {
        const NamedPicture icon(picture);
        call<void, uint32_t, int32_t, Window *, const uint32_t *, Window *, uint32_t>(0xa47190, control(0xe8), 5, place, control(button), icon.found, self, 0);
    };
    add_icon(0xf6bb20, 0, 0x104);
    add_icon(0xf6bb08, -1, 0x100);
    set_title(control(0x108), 0xf6baf4);     // _Type
    add(control(0x108));
    set_help(control(0x10c), 0xf6badc, ask);
    add(control(0x10c));
    set_title(control(0x110), 0xf6bac4);     // _Appearance
    add(control(0x110));
    static const uint32_t part_names[5] = {0xf6baac, 0xf6ba94, 0xf6ba7c, 0xf6ba94, 0xf6ba7c};   // head, body, legs; and what is worn on
    static const uint32_t palette_names[5] = {0xf6ba64, 0xf6ba44, 0xf6ba24, 0xf6ba44, 0xf6ba24};   // the last two
    uint32_t part_icons[5], palette_icons[5];
    for (uint32_t k = 0; k < 5; k++) part_icons[k] = picture_named(part_names[k]);
    for (uint32_t k = 0; k < 5; k++) palette_icons[k] = picture_named(palette_names[k]);
    for (uint32_t k = 0; k < 5; k++) {
        *(uint32_t *)&part(k, 0x34) = palette_icons[k];
        *(uint32_t *)&part(k, 0x30) = part_icons[k];
        Window *const *const choice = &part(k, 0x3c), *const *const palette = &part(k, 0x40);
        call<void, uint32_t>(0x69e990, *choice, 1);
        call<void, void *>(0x69e940, *choice, &part(k, 0x38));
        call<void, uint32_t, uint32_t>(0x69ebb0, *choice, 0x12fd4c0, 0x13021a4);
        set_help(*choice, 0xf6ba0c, ask);    // _TT_Part
        add(*choice);
        call<void, uint32_t>(0x69e990, *palette, 1);
        call<void, uint32_t, uint32_t>(0x69e950, *palette, 0, 15);
        call<void, uint32_t, uint32_t>(0x69ebb0, *palette, 0x12fd4c0, 0x13021a4);
        set_help(*palette, 0xf6b9f4, ask);   // _TT_Palette
        add(*palette);
    }
    set_title(control(0x290), 0xf6b9e0);     // _Anim
    add(control(0x290));
    Entries doing(control(0x294));
    set_item_size(doing);
    set_help(control(0x294), 0xf6b9c8, ask);
    add(control(0x294));

    // what they can hold, then nothing
    {
        Entries items(control(0x3e0));
        set_item_size(items);
        const auto held_items = [] { return *(Window **)0x1342788; };
        items.count((int32_t)held_items()->at(0x1c) + 1);
        for (int32_t k = 0; k < (int32_t)held_items()->at(0x1c); k++) {
            Text item;
            const Text *const got = call<const Text *, Text *, int32_t>(0xa2c660, held_items(), &item, k);
            items.set(k, *got);
        }
        TextBlock *&nothing = items.text((int32_t)held_items()->at(0x1c));
        let_go(nothing);
        nothing = wide_text("");
        items.changed();
        items.select(control(0x3ec)->at(0xde4));
    }
    add(control(0x3e0));
    add(control(0x3ec));
    call<void, uint32_t, uint32_t>(0x6a9e50, control(0x3f0), 0x30, 0x20);
    call<void, uint32_t, uint32_t>(0x6a9e50, control(0x3f0), 8, 8);
    set_title(control(0x3f0), 0xf6b9ac);     // _RideIntensity
    add(control(0x3f0));
    {
        Entries rides(control(0x3f4));
        set_item_size(rides);
        rides.count(4);
        static const uint32_t names[4] = {0xf6b998, 0xf6b984, 0xf6b970, 0xf6b95c};   // gentle, normal, wild, crazy
        for (int32_t k = 0; k < 4; k++) set_item(rides, k, names[k]);
    }
    set_help(control(0x3f4), 0xf6b93c, ask);
    add(control(0x3f4));

    // ---- the kinds of person
    {
        const PersonKinds all;
        call<void, uint32_t>(0x745bd0, &word(0xdc), 20);
        Entries kinds(control(0xfc));
        kinds.count(20);
        for (int32_t k = 0; k < 20; k++) {
            PersonKind *const own = (PersonKind *)memory(sizeof(PersonKind));
            if (own) copy_kind(own, all.kinds[k]);
            (*(PersonKind ***)&word(0xdc))[k] = own;
            Entries(control(0xfc)).set(k, *(const Text *)&own->name);
        }
        if (Text *const picked = *(Text **)&word(0xe4)) {
            if (picked->block != chosen) {
                let_go(chosen);
                chosen = picked->shared();
            }
        }
        word(0x48c) = *((const uint8_t *)control(0x3ec) + 0xef0);
        set_flag(control(0x488), &word(0x48c), 1);
        set_label(control(0x488), 0xf6b7fc, ask);   // _ShowSwimSuit
        add(control(0x488));
    }
    return self;
}
static const uint8_t avatar_editor_original[] = {0x6a, 0xff, 0x68, 0x4e, 0xf2, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("AvatarEditor::Build", 0x749dc0, avatar_editor_original, &avatar_editor_build, &g_avatar_editors);

// ---- LaserDesigner::Build(this) (0xAD1850): the page that sets up a laser -----------------------------------------------------
// thiscall, no arguments. A label on the left and its control on the right for everything the laser has, from the top down: the
// kind of beam (the laser's +0x50) settles which. Each control goes into the page's list of them (+0xEC) too. The controls read
// the laser's own numbers where they are kept.
namespace {
struct LaserPage {
    Window *self;
    volatile float y, foot;              // (where the next row goes, and where this one's label ends; floats, as the game keeps them)
    uint32_t &word(uint32_t at) { return self->at(at); }
    uint8_t *laser() { return call<uint8_t *>(0xadb340, (void *)(uintptr_t)word(0x10c)); }
    void keep(Window *w) {               // (at the list's end)
        struct Place {
            void *list, *at, *end;
        };
        uint8_t *const list = (uint8_t *)self + 0xec;
        uint32_t made[8];
        call<void, void *, Place, Window *>(0xacd810, list, made, Place{list, list + 0xc, list + 0xc}, w);
    }
    void put(Window *w, const Rect &where) {
        Rows::put(w, self, where);
        keep(w);
    }
    void below(const Window *w, float gap) { y = (float)((long double)w->bottom - w->top + y + gap); }
    void full_name(Text &full, const Text &name) {
        call<void, const Text *, Window *, uint32_t>(0x6a39d0, &full, &name, self, game(0x13ce4cc));
    }
    // a control made with a name of this page's
    template <class Make> Window *named(uint32_t size, uint32_t name, Make make) {
        void *const p = memory(size);
        if (!p) return nullptr;
        const Text text(wide_text(name_at(name)));
        Text full;
        full_name(full, text);
        return make(p, &full);
    }
    // a row's label, its words given to it directly or by its own function
    Window *label(uint32_t name, float tall, bool directly = true, float lower = 0.0f, bool sets_foot = true) {
        void *const p = memory(0x118);
        Window *const w = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab2a0, p, 0, 0, 0x210) : nullptr;
        {
            const NamedText ref(name);
            const Text text(wide_or_none(ref.chars()));
            if (directly) {
                TextBlock *&held = *(TextBlock **)((uint8_t *)w + 0x114);
                if (text.block != held) {
                    let_go(held);
                    held = text.shared();
                }
            } else {
                call<void, const Text *>(0x41bea0, w, &text);
            }
        }
        const long double top = (long double)y + lower;
        const float bottom = (float)(top + tall);
        if (sets_foot) foot = bottom;
        put(w, {15.0f, (float)top, 195.0f, bottom});
        return w;
    }
    // a control that takes one of the laser's numbers, which can change with time: the part that draws it, and what holds both
    template <class Draw> Window *changing(uint32_t holder_size, uint32_t name, uint32_t number, uint32_t maker, Draw draw) {
        void *const p = memory(holder_size);
        if (!p) return nullptr;
        Text first, first_full;
        Window *const drawn = draw(first, first_full);
        const Text text(wide_text(name_at(name)));
        Text full;
        full_name(full, text);
        void *const value = call<void *>(number, laser());
        return call<Window *, uint32_t, const Text *, void *, Window *, void *>(maker, p, 0, &full, value, drawn, (uint8_t *)self + 0xd4);
    }
    void graph_row(uint32_t label_name, uint32_t name, uint32_t number) {
        label(label_name, 16.0f);
        Window *const w = changing(0x108, name, number, 0xac8300, [this, name](Text &text, Text &full) -> Window * {
            void *const q = memory(0x124);
            if (!q) return nullptr;
            text.block = wide_text(name_at(name));
            full_name(full, text);
            return call<Window *, uint32_t, const Text *, int32_t>(0xac9a00, q, 0, &full, -1);
        });
        wide_row(w);
        below(w, 3.0f);
    }
    void wide_row(Window *w) {
        Rows::put(w, self, {200.0f, y, 456.0f, foot});
        call<void>(0xac8900, w);
        keep(w);
    }
    // a slider: how far it goes and how it is written, then the laser's number it sets
    template <class Set> Window *slider_row(uint32_t label_name, uint32_t name, uint32_t number, Set set, uint32_t reads = 0x6a8300) {
        label(label_name, 14.0f);
        Window *const w = named(0x10c, name, [](void *p, const Text *full) { return call<Window *, uint32_t, const Text *, uint32_t>(0x6a8d00, p, 0, full, 0x5010); });
        set(w);
        Rows::put(w, self, {200.0f, y, 340.0f, foot});
        call<void, void *>(reads, w, laser() + number);
        keep(w);
        return w;
    }
    static void range(Window *w, float from, float to, float step) { call<void, float, float, float>(0x6a82d0, w, from, to, step); }
    static void digits(Window *w, uint32_t whole, uint32_t after) { call<void, uint32_t, uint32_t>(0x6a7920, w, whole, after); }
    Window *tick_box(uint32_t name) {
        return named(0x144, name, [](void *p, const Text *full) { return call<Window *, uint32_t, const Text *>(0x6abd90, p, 0, full); });
    }
};
int32_t rounded_as_set(long double value) {   // (the processor's own rounding, to 64 bits, the low half kept)
    int64_t whole;
    __asm__("fistpll %0" : "=m"(whole) : "t"(value) : "st");
    return (int32_t)whole;
}
}   // namespace
static volatile long g_laser_designers;
static void __fastcall laser_designer_build(Window *self) {
    g_laser_designers++;
    LaserPage page = {self, 0.0f, 0.0f};
    const auto word = [self](uint32_t at) -> uint32_t & { return self->at(at); };
    call<void>(0xad12e0, self);
    const uint32_t kind = *(const uint32_t *)(page.laser() + 0x50);   // (2: one beam that draws)

    // the picture of it
    Window *const view = (Window *)memory(0xdc);
    if (view) {
        call<void, uint32_t, uint32_t>(0x6af7e0, view, 0, 0);
        view->at(0) = 0xf94208;
        view->at(4) = 0xf941f4;
        view->at(0xd8) = 0;
    }
    Rows::put(view, self, {200.0f, 45.0f, 456.0f, 53.0f});
    view->at(0xd4) = *(const uint32_t *)(page.laser() + 0x44);
    page.keep(view);
    word(0x12c) = (uint32_t)(uintptr_t)view;
    page.y = (float)((long double)view->bottom - view->top + 48.0f);

    if (kind != 2) {
        page.graph_row(0xf950e4, 0xf950d8, 0xaccd00);   // BeamWidth
        page.graph_row(0xf950c0, 0xf76cd4, 0xaccc40);   // Elevation
        page.graph_row(0xf950a4, 0xf95094, 0xaccca0);   // RotationSpeed
    }
    page.label(0xf9507c, 16.0f);         // Colour
    Window *const colour = page.changing(0x108, 0xf34b20, 0xaccd60, 0xacc6a0, [](Text &, Text &) -> Window * {
        void *const q = memory(0x124);
        return q ? call<Window *, uint32_t, uint32_t, int32_t>(0xac94f0, q, 0, 0, -1) : nullptr;
    });
    page.wide_row(colour);
    page.below(colour, 10.0f);

    // the pictures it can draw, side by side in a window that scrolls
    if (kind == 2) {
        page.label(0xf95060, 16.0f, true, 30.0f, false);   // SelectSymbols
        Window *&scroll = *(Window **)&word(0xe8);
        scroll = page.named(0x16c, 0xf95054, [](void *p, const Text *full) { return call<Window *, uint32_t, const Text *, uint32_t>(0x6a43e0, p, 0, full, 0); });
        const long double top = (long double)page.y - 8.0f;
        page.put(scroll, {150.0f, (float)top, 406.0f, (float)(top + 54.0f)});
        Window *const words = page.named(0xf4, 0xf9503c, [&page](void *p, const Text *full) {
            return call<Window *, uint32_t, const Text *, void *>(0xacc900, p, 0, full, call<void *>(0xaccdc0, page.laser()));
        });
        const int32_t pictures = *(const int32_t *)((const uint8_t *)(uintptr_t)words->at(0xf0) + 0x4c);
        const float lasts = *(const float *)(page.laser() + 0x44);
        const long double left_over = lasts - call<long double>(0xae17b0, (void *)(uintptr_t)words->at(0xf0));
        const float per_second = *(const float *)0xf95038;   // (0.77: a picture for every 1.3 seconds)
        const Rect strip = {0.0f, 0.0f, (float)(left_over * per_second * 36.0f + (long double)pictures * 36.0f), 36.0f};
        Rows::put(words, scroll, strip);
        call<void, const float *>(0xbe7450, (uint8_t *)scroll + 0x154, &words->left);
        call<void>(0x6a3e90, scroll);
        page.keep(words);
        page.below(scroll, 3.0f);
    }

    const float box_top = page.y;
    {
        Window *const scale = page.tick_box(0xf95028);   // ScaleDuration
        set_label(scale, 0xf9500c);
        const float top = page.y;
        Rows::put(scale, self, {15.0f, top, 340.0f, (float)((long double)top + 18.0f)});
        word(0x11c) = *(call<const uint8_t *>(0xaccd60, page.laser()) + 0x50);
        set_flag(scale, &word(0x11c), 1);
        word(0x118) = (uint32_t)(uintptr_t)scale;
        page.keep(scale);
        page.below(scale, 3.0f);
    }
    if (kind == 2) {
        Window *const centre = page.tick_box(0xf95000);   // CentreImage
        set_label(centre, 0xf94fe0);
        const float top = page.y;
        Rows::put(centre, self, {15.0f, top, 340.0f, (float)((long double)top + 18.0f)});
        set_flag(centre, page.laser() + 0x58, 1);
        page.keep(centre);
        page.below(centre, 3.0f);
        page.below(page.slider_row(0xf94f74, 0xf94f68, 0xcc, [](Window *w) {   // BeamSpread
            LaserPage::range(w, 0.0f, 45.0f, 1.0f);
            LaserPage::digits(w, 2, 0);
        }), 3.0f);
    } else {
        page.below(page.slider_row(0xf94fc4, 0xf94fb8, 0x40, [](Window *w) {   // NumBeams
            call<void, int32_t, int32_t, int32_t>(0x6a8350, w, 1, 500, 1);
            LaserPage::digits(w, 2, 2);
        }, 0x6a8380), 3.0f);
        page.below(page.slider_row(0xf94f9c, 0xf94f8c, 0x48, [](Window *w) {   // TrailPersist
            LaserPage::range(w, 0.0f, 2.0f, 0.01f);
            LaserPage::digits(w, 3, 2);
        }), 3.0f);
    }
    page.below(page.slider_row(0xf94f54, 0xf94f4c, 0x4c, [](Window *w) {   // Power
        LaserPage::range(w, 5.0f, 20000.0f, 5.0f);
        LaserPage::digits(w, 2, 0);
    }), 3.0f);
    Window *const duration = page.slider_row(0xf94f34, 0xf2e73c, 0x44, [](Window *w) {
        LaserPage::range(w, 1.0f, 600.0f, 1.0f);
        LaserPage::digits(w, 2, 1);
        call<void, uint32_t, uint32_t>(0x6a7910, w, 0x1f000, 0x10000);
    });
    word(0x114) = (uint32_t)(uintptr_t)duration;
    page.below(duration, 3.0f);

    // what it costs: by the second, as long as it lasts
    {
        Window *const cost_label = page.label(0xf94f20, 14.0f, true, 0.0f, false);
        if (!game(0x1305dd8)) ((void(__cdecl *)())0x6c1da0)();
        uint8_t *const laser = page.laser();
        const float lasts = *(const float *)(page.laser() + 0x44);
        struct Calls {
            void *calls0[9];
            long double(__thiscall *cost)(void *);   // +0x24
        };
        const int32_t whole = rounded_as_set((*(const Calls **)laser)->cost(laser) * lasts);
        TextBlock *&cost = *(TextBlock **)&word(0x134);
        {
            Text money;
            const Text *const got = ((const Text *(__fastcall *)(Text *, int32_t, uint32_t))0x6be770)(&money, whole, 0);
            if (got->block != cost) {
                let_go(cost);
                cost = got->shared();
            }
        }
        void *const p = memory(0x118);
        Window *const shown = p ? call<Window *, uint32_t, uint32_t, uint32_t>(0x6ab730, p, 0, 0, 0x210) : nullptr;
        shown->at(0x114) = (uint32_t)(uintptr_t)&cost;   // (it shows whatever is written there)
        const float top = page.y;
        page.put(shown, {200.0f, top, 340.0f, (float)((long double)top + 18.0f)});
        page.below(cost_label, 3.0f);
    }

    // what kind of beam
    page.label(0xf94f0c, 14.0f, false);
    Window *const kinds = page.named(0x578, 0xf94f04, [](void *p, const Text *full) { return call<Window *, uint32_t, const Text *>(0x69f710, p, 0, full); });
    {
        Entries entries(kinds);
        entries.count(3);
        entries.set(0, 0xf94ee4);        // ConeOfLight
        entries.set(1, 0xf94ec4);        // PlaneOfLight
        entries.set(2, 0xf94ea0);        // SingleBeamImage
        Rows::put(kinds, self, {200.0f, page.y, 340.0f, page.foot});
        const Window *const inner = (const Window *)entries.window;
        const long double wide = (long double)inner->right - inner->left;
        const float left = inner->left, top = inner->top;
        const Rect shorter = {left, top, (float)(left + wide), (float)((long double)top + 48.0f)};
        call<void, const Rect *>(0x6afaf0, entries.window, &shorter);
        entries.select(*(const uint32_t *)(page.laser() + 0x50));
    }
    word(0x110) = (uint32_t)(uintptr_t)kinds;
    page.keep(kinds);
    page.below(kinds, 3.0f);

    // its name, typed in
    {
        Window *const name_label = page.label(0xf94e8c, 14.0f, false, 3.0f, false);
        Window *const name = page.named(0x220, 0xf2a894, [](void *p, const Text *full) {
            return call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x6846f0, p, 0, full, game(0xf516dc), 0);
        });
        const float top = page.y;
        Rows::put(name, self, {200.0f, top, 340.0f, (float)((long double)top + 18.0f)});
        name->at(0x124) = (uint32_t)(uintptr_t)(page.laser() + 0x54);
        page.keep(name);
        page.below(name_label, 3.0f);
    }

    // the laser itself, shown beside the sliders
    {
        void *const p = memory(0x198);
        Window *const shown = p ? call<Window *, uint32_t, uint32_t, int32_t>(0x9ae410, p, 0, 0, rounded_as_set((long double)page.y - box_top)) : nullptr;
        Rows::put(shown, self, {345.0f, box_top, 465.0f, (float)((long double)box_top + 120.0f)});
        call<void, uint32_t>(0x9aeed0, shown, word(0x10c));
        *((uint8_t *)shown + 0x140) = 1;
        uint32_t black;
        call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0x402c40, &black, 0, 0, 0, 0);
        call<void, uint32_t>(0x6ad0b0, shown, black);
        ((Window *)(uintptr_t)word(0x12c))->at(0xd8) = (uint32_t)(uintptr_t)&shown->at(0x150);
        page.keep(shown);
    }
}
static const uint8_t laser_designer_original[] = {0x6a, 0xff, 0x68, 0x8b, 0xab, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("LaserDesigner::Build", 0xad1850, laser_designer_original, &laser_designer_build, &g_laser_designers);

// ---- FrontScreen::Build(this, scope, name, files, choices) (0xA4C810): the menus the game starts with ------------------------
// thiscall, ret 0x10, gives this: its constructor. Seven menus the size of the screen (the main one, play, tools, the sandbox,
// custom scenarios, and the career's and the tutorial's three parks, the last two of each from the expansions), the buttons in
// them, most opening another menu or a list of files, and a picture for each. An expansion that isn't there has its buttons dimmed.
namespace {
// a file's place in the player's documents: <root>\<the game's folder><folder>
struct UserPath {
    Text product, root, slash, whole, path;
    explicit UserPath(const char *folder) {
        const Text *const game_folder = call<const Text *>(0x458150, &product);
        join(*call<const Text *>(0x458130, &root), "\\", slash);
        call<void, Text *, const Text *>(0x403bb0, &slash, &whole, game_folder);
        join(whole, folder, path);
    }
};
// a name with a number after it
struct NumberedName {
    Text number, name;
    NumberedName(const char *before, int32_t n) {
        const Text *const digits = ((const Text *(__fastcall *)(Text *, int32_t))0xcd23d0)(&number, n);
        ((const Text *(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(&name, before, digits);
    }
};
struct FrontScreenParts {
    Window *self;
    uint32_t &word(uint32_t at) { return self->at(at); }
    Window *&control(uint32_t at) { return *(Window **)((uint8_t *)self + at); }
    // what a button opens: the part of a window that can be opened, four bytes in
    static void *opened(Window *w) { return w ? (uint8_t *)w + 4 : nullptr; }
    void full_name(Text &full, const Text &name) {
        call<void, const Text *, Window *, uint32_t>(0x6a39d0, &full, &name, self, game(0x1342920));
    }
    template <class Make> Window *named(uint32_t size, uint32_t name, Make make) {
        void *const p = memory(size);
        if (!p) return nullptr;
        const Text text(wide_text(name_at(name)));
        Text full;
        full_name(full, text);
        return make(p, &full);
    }
    Window *menu(uint32_t name) {
        return named(0xdc, name, [](void *p, const Text *full) {
            call<void, uint32_t, const Text *>(0x6af7e0, p, 0, full);
            Window *const w = (Window *)p;
            w->at(0) = 0xf8de50;
            w->at(4) = 0xf8de3c;
            w->at(0xd4) = w->at(0xd8) = 0;
            return w;
        });
    }
    Window *button(uint32_t name, uint32_t id) {
        return named(0x13c, name, [id](void *p, const Text *full) {
            return call<Window *, uint32_t, const Text *, uint32_t, uint32_t>(0x67be80, p, 0, full, id, game(0x10f20b0));
        });
    }
    // a button that opens something: a menu in its place (0xA476B0), or a window by itself (0x6A2620)
    static Window *opener(void *p, uint32_t maker, const Text *full, void *what, uint32_t look) {
        return call<Window *, uint32_t, const Text *, void *, uint32_t>(maker, p, 0, full, what, game(look));
    }
    Window *menu_button(uint32_t name, Window *menu) {
        return named(0x140, name, [menu](void *p, const Text *full) { return opener(p, 0xa476b0, full, opened(menu), 0x10f20b4); });
    }
    Window *window_button(uint32_t name, void *what, uint32_t look = 0x10f20b8) {
        return named(0x164, name, [what, look](void *p, const Text *full) { return opener(p, 0x6a2620, full, what, look); });
    }
    Window *park_button(const char *name, int32_t n, Window *list, uint32_t look) {
        void *const p = memory(0x164);
        if (!p) return nullptr;
        const NumberedName numbered(name, n);
        Text full;
        full_name(full, numbered.name);
        return opener(p, 0x6a2620, &full, opened(list), look);
    }
    // a button's picture in a menu, and its place there
    void icon(uint32_t side, int32_t place, Window *button, const uint32_t *picture, Window *menu) {
        call<void, uint32_t, int32_t, Window *, const uint32_t *, Window *, uint32_t>(0xa47190, self, side, place, button, picture, menu, 0);
    }
    void expansion_icon(int32_t n, Window *button, Window *menu) {
        const NumberedName numbered("FrontScreen_Icon_AOP", n);
        const Narrow name(numbered.name);
        uint32_t ref[16];
        icon(0, n + 1, button, call<const uint32_t *, const Text *, uint32_t, uint32_t>(0x41cab0, ref, &name, 0x1303cfc, 1), menu);
        call<void>(0xbd1880, ref);
    }
    void fill(Window *w) {               // (as large as the screen is)
        Rows::put(w, self, {0.0f, 0.0f, (float)((long double)self->right - self->left), (float)((long double)self->bottom - self->top)});
    }
    Window **room_for_three(uint32_t at) {
        if (word(at)) {
            ((void(__cdecl *)(uint32_t))0xbce010)(word(at));
            word(at) = 0;
        }
        Window **const room = ((Window * *(__cdecl *)(uint32_t))0xbcdfd0)(3 * sizeof(Window *));
        *(Window ***)&word(at) = room;
        word(at + 4) = 3;
        return room;
    }
    Window *&one_of(uint32_t at, int32_t k) { return (*(Window ***)&word(at))[k]; }
    // a window as large as it was, its corner there
    static void move(Window *w, long double left, long double top) {
        const float height = (float)((long double)w->bottom - w->top);
        const Rect where = {(float)left, (float)top, (float)((long double)w->right - w->left + left), (float)(height + top)};
        call<void, const Rect *>(0x6afaf0, w, &where);
    }
    static void dim(Window *w) {
        w->at(0x94) |= 0x400000;
        call<void, float>(0x67a8c0, w, 1.0f);
        w->at(0xc4) = 0x3f19999a;        // (0.6)
    }
};
bool has_expansion(int32_t n) {
    if (!*(const uint8_t *)0x130ac24) call<void>(0x80a7f0, (void *)0x130ac28);   // (found out once)
    return 1u << n & game(0x130ac28);
}
}   // namespace
static volatile long g_front_screens;
static Window *__fastcall front_screen_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t files, uint32_t choices) {
    g_front_screens++;
    FrontScreenParts parts = {self};
    const auto word = [self](uint32_t at) -> uint32_t & { return self->at(at); };
    const auto control = [self](uint32_t at) -> Window *& { return *(Window **)((uint8_t *)self + at); };
    with_full_name(0x1342920, scope, name, [self](const EditorScope *in, const Text *full) {
        call<void, const EditorScope *, const Text *, uint32_t>(0xa46870, self, in, full, 0);
    });
    call<void>(0x441030, &word(0x174));
    static const uint32_t tables[][2] = {{0, 0xf8e338}, {4, 0xf8e320}, {0xd4, 0xf8e2f4}, {0xf4, 0xf8e2ec}, {0x170, 0xf8e2e8}, {0x174, 0xf8e2e4}};
    for (const auto &t : tables) word(t[0]) = t[1];
    word(0x184) = files;
    word(0x188) = choices;

    // ---- the menus, and their buttons
    void *const designer = memory(0x4c);
    control(0x18c) = designer ? call<Window *, uint32_t, Window *>(0x7468b0, designer, 0, self) : nullptr;
    call<void, uint32_t, uint32_t, uint32_t>(0x6a5e20, &word(0x190), 0, 1, 1);
    word(0x228) = word(0x22c) = 0;
    Window *&career = control(0x230), *&tutorial = control(0x244), *&sandbox = control(0x250), *&custom = control(0x2b4);
    Window *&play = control(0x314), *&tools = control(0x32c), *&main_menu = control(0x340);
    career = parts.menu(0xf8e89c);       // AOPSelectionMenuProfile
    word(0x234) = word(0x238) = word(0x23c) = word(0x240) = 0;
    tutorial = parts.menu(0xf8e880);     // AOPSelectionMenuTutorial
    word(0x248) = word(0x24c) = 0;
    sandbox = parts.menu(0xf8e874);      // SandBoxMenu
    control(0x254) = parts.button(0xf8e868, 0x3afb4c74);   // NewButton
    const auto file_list = [&](uint32_t at, const char *folder, uint32_t kind) {
        const UserPath in(folder);
        call<void, uint32_t, uint32_t, uint32_t, const Text *, uint32_t>(0xa4c6c0, &word(at), 0, files, choices, &in.path, kind);
    };
    file_list(0x258, "\\Parks\\", 1);
    control(0x2ac) = parts.window_button(0xf8e85c, &word(0x25c));   // LoadButton
    {
        void *const p = memory(0x320);
        control(0x2b0) = nullptr;
        if (p) {
            const UserPath scenarios("\\Scenarios\\"), fresh("\\Start New Scenarios\\");
            control(0x2b0) = call<Window *, uint32_t, uint32_t, const Text *, uint32_t, uint32_t, uint32_t, uint32_t, const Text *>(
                0xa49240, p, 0, 0, &fresh.path, 6, 0x13056b0, files, choices, &scenarios.path);
        }
    }
    custom = parts.menu(0xf8e824);       // CustomScenarioMenu
    control(0x2b8) = parts.window_button(0xf8e868, parts.opened(control(0x2b0)));   // NewButton
    file_list(0x2bc, "\\Scenarios\\", 3);
    control(0x310) = parts.window_button(0xf8e810, &word(0x2c0));   // LoadScenarioButton
    play = parts.menu(0xf8e804);
    control(0x318) = parts.menu_button(0xf8e7f4, career);     // ProfileButton
    control(0x31c) = parts.button(0xf8e7e4, 0x3afb4c77);      // StartDemoButton
    control(0x320) = parts.menu_button(0xf8e7d4, sandbox);    // SandboxButton
    control(0x324) = parts.menu_button(0xf8e7c4, tutorial);   // TutorialButton
    control(0x328) = parts.menu_button(0xf8e7ac, custom);     // CustomScenarioButton
    tools = parts.menu(0xf8e7a0);
    control(0x330) = parts.button(0xf8e788, 0x3afb4c73);      // ScenarioEditorButton
    control(0x334) = parts.window_button(0xf8e770, parts.opened(control(0x18c)), 0x10f20b4);   // PeopleDesignerButton
    control(0x338) = new_control(0x13c, 0x67be80, (uint32_t)0x3afb4c78, game(0x10f20b0));
    control(0x33c) = new_control(0x13c, 0x67be80, (uint32_t)0x3afb4c79, game(0x10f20b0));
    main_menu = parts.menu(0xf8e764);
    control(0x344) = parts.menu_button(0xf4cdcc, play);       // PlayButton
    control(0x348) = parts.menu_button(0xf8e758, tools);      // ToolButton
    Window *const options = (Window *)memory(0x48);
    if (options) {
        call<void, uint32_t>(0x63a5b0, options, 0);
        options->at(0) = 0xf40728;
        options->at(4) = 0xf40714;
        options->at(0x20) = 0xf406e8;
    }
    *(void **)&word(0x34c) = parts.opened(options);
    control(0x350) = parts.window_button(0xf8e748, *(void **)&word(0x34c));   // OptionsButton
    control(0x354) = parts.button(0xf8e73c, 0x3afb4c75);      // ExitButton
    control(0x358) = parts.button(0xf8e730, 0x3afb4c76);      // BackButton
    word(0x360) = 0;
    call<void>(0xbdbd90, &word(0x364));
    *(uint8_t *)&word(0x39c) = 0;
    if (const EditorScope *const events = scope ? scope : *(const EditorScope **)0x1342920; !events->registered) listen(events, 0x1305d04, 0xd4);
    if (!scope) (*(EditorScope **)0x1342920)->registered = 1;
    *(Window **)0x1342900 = self;
    Window *const menus[7] = {main_menu, sandbox, play, tools, custom, career, tutorial};
    for (Window *m : menus) m->at(0x94) |= 0x18;

    // ---- the game's logo, the boxes behind the buttons, and where it all goes
    void *const logo = memory(0x1c);
    word(0x114) = logo ? call<uint32_t, const char *, uint32_t, uint32_t>(0x41cb90, logo, name_at(0xf8e714), 0x1303cfc, 1) : 0;
    *((uint8_t *)self + 0xfe) = 1;
    float box_size[2];
    call<void, float *, float, float>(0xa45310, self, box_size, 400.0f, 100.0f);
    for (uint32_t k = 0; k < 5; k++) {
        Window *const box = parts.named(0xfc, 0xf8e708, [k](void *p, const Text *full) { return call<Window *, uint32_t, const Text *, uint32_t>(0xa4aec0, p, 0, full, k); });
        control(0x100 + 4 * k) = box;
        const float apart = (float)(call<long double, uint32_t>(0xa45570, self, 0) * 1.15f);
        const float first = (float)call<long double, uint32_t>(0xa45110, self, 0);
        const float along = (float)call<long double, uint32_t, uint32_t>(0xa451d0, self, 0, k);
        float at[2];
        call<void, float *, float, float, float>(0xa45670, self, at, along, first, apart);
        Rows::put(box, self, {at[0], at[1], (float)((long double)at[0] + box_size[0]), (float)((long double)at[1] + box_size[1])});
        box->at(0x94) |= 0x18;
    }
    for (Window *m : menus) parts.fill(m);
    main_menu->at(0xd8) = 1;             // (the one shown first)
    *(Window **)0x13428fc = main_menu;

    // ---- the career's and the tutorial's: the game's own parks (-1), then the two expansions' (0 and 1)
    for (uint32_t at : {0x23c, 0x234, 0x248, 0x228}) parts.room_for_three(at);
    for (int32_t k = 0; k < 3; k++) {
        parts.one_of(0x234, k) = new_control(0x15c, 0xa586c0, k - 1);
        parts.one_of(0x228, k) = new_control(0x18c, 0xa5a0e0, k - 1);
        parts.fill(parts.one_of(0x228, k));
    }
    {
        struct Calls {
            void *calls0[2];
            void(__thiscall *show)(void *, uint32_t);   // +8
        };
        void *const last = (uint8_t *)parts.one_of(0x228, 2) + 4;
        (*(const Calls **)last)->show(last, 0);
    }
    const auto own_icon = [&](Window *button, Window *menu) {
        const NamedPicture picture(0xf8e6f0);   // FrontScreen_Icon_RCT3
        parts.icon(0, 0, button, picture.found, menu);
    };
    parts.one_of(0x23c, 0) = parts.window_button(0xf8e6f0, parts.opened(parts.one_of(0x234, 0)));
    own_icon(parts.one_of(0x23c, 0), career);
    parts.one_of(0x248, 0) = parts.window_button(0xf8e6f0, parts.opened(parts.one_of(0x228, 0)), 0x10f20b4);
    own_icon(parts.one_of(0x248, 0), tutorial);
    for (int32_t n = 0; n < 2; n++) {
        parts.one_of(0x23c, n + 1) = parts.park_button("ProfileButtonAOP", n, parts.one_of(0x234, n + 1), 0x10f20b8);
        parts.expansion_icon(n, parts.one_of(0x23c, n + 1), career);
        parts.one_of(0x248, n + 1) = parts.park_button("TutorialButton", n, parts.one_of(0x228, n + 1), 0x10f20b4);
        parts.expansion_icon(n, parts.one_of(0x248, n + 1), tutorial);
        if (!has_expansion(n) && parts.one_of(0x23c, n + 1)) {
            parts.dim(parts.one_of(0x23c, n + 1));
            parts.dim(parts.one_of(0x248, n + 1));
        }
    }

    // ---- the pictures: each button's, its place, the picture and the menu it is in
    struct IconPlace {
        uint16_t button, place;
        uint32_t picture;
        uint16_t menu;
    };
    static const IconPlace icons[15] = {{0x2b8, 0, 0x13027a8, 0x2b4}, {0x310, 1, 0x1303e30, 0x2b4}, {0x254, 0, 0x13027a8, 0x250}, {0x2ac, 1, 0x1303e30, 0x250},
                                        {0x324, 0, 0x1303dc0, 0x314}, {0x318, 1, 0x13030d8, 0x314}, {0x320, 2, 0x1300bc4, 0x314}, {0x328, 3, 0x12fa65c, 0x314},
                                        {0x334, 0, 0x12fdb50, 0x32c}, {0x330, 1, 0x1305bb8, 0x32c}, {0x338, 2, 0x13045a0, 0x32c}, {0x33c, 3, 0x12fcce0, 0x32c},
                                        {0x344, 0, 0x12fc474, 0x340}, {0x348, 1, 0x12f9e0c, 0x340}, {0x350, 2, 0x12faf54, 0x340}};
    for (uint32_t k = 0; k < 15; k++) {
        const IconPlace &i = icons[k];
        parts.icon(0, i.place, control(i.button), (const uint32_t *)(uintptr_t)i.picture, control(i.menu));
        if (k != 3) continue;
        // the sandbox's two, brought closer together
        const Window *const fresh = control(0x254);
        const float top = fresh->top;
        const long double left = (long double)fresh->left + 60.0f;
        const volatile float kept = (float)left;
        parts.move(control(0x254), left, (long double)top + 30.0f);
        parts.move(control(0x2ac), kept, (long double)top - 30.0f);
    }
    {
        const NamedPicture map(0xf400f8);    // File_CareerMap
        parts.icon(4, 4, control(0x358), map.found, self);
    }
    {
        const NamedPicture quit(0xf40108);   // File_Quit
        parts.icon(4, 5, control(0x354), quit.found, self);
    }
    const bool first_menu = *(Window **)0x13428fc == main_menu;   // (nowhere to go back to)
    if (first_menu) call<void>(0x6b0990, control(0x358));
    else call<void, uint32_t, Window *>(0x6b1330, control(0x358), 6, self);
    *((uint8_t *)self + 0xfc) = first_menu;
    Window *const over = control(0x35c) = new_control(0xec, 0xa4c320);
    parts.fill(over);
    control(0x35c)->at(0x94) |= 0x18;
    return self;
}
static const uint8_t front_screen_original[] = {0x6a, 0xff, 0x68, 0xfc, 0x0d, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FrontScreen::Build", 0xa4c810, front_screen_original, &front_screen_build, &g_front_screens);
