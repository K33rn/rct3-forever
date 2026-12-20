// Hand-written rewrites, batch 9e: the game options' other pages. Tests in tools/equiv/tests/hand9e.inc.
#include "window_build.h"
#include <initializer_list>

namespace {
// what the pages share: a control kept in the dialog, a row's parts
struct Page {
    Window *self;
    Window *&at(uint32_t offset) const { return *(Window **)((uint8_t *)self + offset); }
    void let_go_of(uint32_t offset) const {
        if (Window *const old = at(offset)) old->calls->destroy(old, 1);
    }
};
template <class... A> Window *made(uint32_t size, uint32_t maker, A... a) {
    void *const p = memory(size);
    return p ? call<Window *, uint32_t, uint32_t, A...>(maker, p, 0, 0, a...) : nullptr;
}
Window *new_label(uint32_t look = 0x210) { return made(0x118, 0x6ab2a0, look); }
Window *new_slider() { return made(0x10c, 0x6a8d00, 0x5010u); }
Window *new_bar() { return made(0x110, 0x6a3540, 0u, 1u); }
void set_range(Window *slider, float low, float high, float step) { call<void, float, float, float>(0x6a82d0, slider, low, high, step); }
void set_digits(Window *slider, uint32_t whole, uint32_t after) { call<void, uint32_t, uint32_t>(0x6a7920, slider, whole, after); }
void set_value(Window *slider, uint32_t where) { call<void, uint32_t>(0x6a8300, slider, where); }
void hide(Window *w) { call<void>(0x6b0990, w); }
float height_of(const float *s) { return s[1]; }
// the dialog laid out again where it is, as large as it has come to be
void lay_out(Window *self) {
    float room[4];
    const float *const s = Rows::size(self, room);
    const Rect whole = {self->left, self->top, s[0] + self->left, s[1] + self->top};
    call<void, const Rect *>(0x6afaf0, self, &whole);
}
}   // namespace

// ---- GameOptionsDialog::BuildGraphicsDetails(this) (0x609310): the details' texts, in the language now in use --------------------
// thiscall, no arguments: the controls there are keep their places and are given their labels, helps and tooltips anew.
static volatile long g_detail_texts;
static void __fastcall graphics_details_texts(Window *self) {
    g_detail_texts++;
    const Page page = {self};
    const auto label = [&page](uint32_t at, uint32_t name, Missing missing = let_be) { set_label(page.at(at), name, missing); };
    const auto help = [&page](uint32_t at, uint32_t name, Missing missing = let_be) { set_help(page.at(at), name, missing); };
    const auto tooltip = [&page](uint32_t at, uint32_t name) { set_tooltip(page.at(at), name); };

    tooltip(0x168, 0xf42454);
    label(0x170, 0xf4242c);
    help(0x170, 0xf42400);
    label(0x174, 0xf423dc);
    tooltip(0x174, 0xf423b4);
    label(0x180, 0xf42390);
    help(0x180, 0xf42368);

    Entries smoothing(page.at(0x364));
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
    Entries filter(page.at(0x36c));
    static const uint32_t filters[3] = {0xf422fc, 0xf422d8, 0xf422b0};
    for (int32_t k = 0; k < 3; k++) filter.set(k, filters[k]);

    label(0x370, 0xf42290);
    help(0x370, 0xf4226c);
    label(0x38c, 0xf42248);
    help(0x38c, 0xf42220);
    label(0x390, 0xf42200);
    help(0x390, 0xf421dc);
    label(0x394, 0xf421b8);
    help(0x394, 0xf42190);

    // the water's, where the machine can do them
    call<void>(0x9402f0, (void *)0x133a2bc);
    static const uint32_t water[6][2] = {{0x398, 0xf42168}, {0x3a0, 0xf42140}, {0x3a4, 0xf42118}, {0x3a8, 0xf420f0}, {0x3b0, 0xf420c4}, {0x39c, 0xf420a0}};
    for (const uint32_t(&row)[2] : water)
        if (page.at(row[0])) label(row[0], row[1], ask);

    label(0x3b4, 0xf42080, ask);
    help(0x3b8, 0xf42058, ask);
    label(0x3c0, 0xf4202c, ask);
    label(0x3c4, 0xf42000, ask);
    label(0x3c8, 0xf41fe8);
    tooltip(0x3c8, 0xf41fcc);
    label(0x3d0, 0xf41fac);
    tooltip(0x3d0, 0xf41f8c);
    label(0x3d8, 0xf41f6c);
    tooltip(0x3d8, 0xf41f48);
    label(0x3d4, 0xf41f28);
    tooltip(0x3d4, 0xf41f04);
    ((void(__thiscall *)(Window *))((void *const *)self->calls)[57])(self);
}
static const uint8_t graphics_details_original[] = {0x6a, 0xff, 0x68, 0xc0, 0x9b, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GameOptionsDialog::BuildGraphicsDetails", 0x609310, graphics_details_original, &graphics_details_texts, &g_detail_texts);

// ---- GameOptionsDialog::BuildCamera(this) (0x603660): the camera and photo page ------------------------------------------------
// thiscall, no arguments. Makes every control anew, then places them from the top down: which photos are allowed (and, for the
// game's makers, the sliders that tune what a photo is taken of), how the camera is controlled, and what it ignores.
namespace {
void set_c_text(Window *to, uint32_t text) { call<void, const char *>(0x4d7e70, to, name_at(text)); }
struct CameraRows : Rows {
    // a slider to the right of its label, 50 wide
    void slider_after(Window *label, Window *slider, float height = 12.0f) {
        const long double left = (long double)label->right + 5.0f;
        const float top = y;
        put(slider, page, {(float)left, top, (float)(left + 50.0f), (float)((long double)top + height)});
    }
};
// the other photo boxes, which go on and off with the first (a growing array of them at its +0x148)
void goes_with(Window *first, Window *other) {
    if (first->at(0x150) == first->at(0x14c)) call<void, uint32_t>(0x5fc2e0, &first->at(0x148), first->at(0x150) + 2);
    Window **const others = *(Window ***)&first->at(0x148);
    others[first->at(0x150)++] = other;
}
}   // namespace
static volatile long g_camera_pages;
static void __fastcall camera_page_build(Window *self) {
    g_camera_pages++;
    const Page page = {self};
    static const uint16_t all[] = {0xd8,  0xdc,  0xe0,  0xec,  0xf0,  0xf4,  0xe4,  0xe8,  0xf8,  0xfc,  0x104, 0x108, 0x10c, 0x110, 0x114, 0x118,
                                   0x11c, 0x120, 0x124, 0x128, 0x12c, 0x130, 0x134, 0x138, 0x100, 0x13c, 0x140, 0x144, 0x148, 0x14c, 0x150};
    for (uint32_t at : all) page.let_go_of(at);

    const auto new_photo_box = [] { return made(0x158, 0x5fc4f0); };
    for (uint32_t at : {0xd8, 0xdc, 0xe0}) page.at(at) = new_label();
    for (uint32_t at : {0xec, 0xf0, 0xf4}) page.at(at) = new_slider();
    page.at(0x100) = new_tick_box();
    for (uint32_t at : {0x104, 0x10c, 0x108}) page.at(at) = new_photo_box();
    page.at(0xe4) = new_label();
    page.at(0xf8) = new_slider();
    page.at(0xe8) = new_label();
    page.at(0xfc) = new_slider();
    page.at(0x110) = new_tick_box();
    page.at(0x114) = new_label();
    page.at(0x118) = new_list();
    page.at(0x11c) = new_title(0xf41c38);   // GameOptionsDialog_CamereControls
    page.at(0x120) = new_slider();
    page.at(0x124) = new_tick_box();
    page.at(0x128) = new_tick_box();
    page.at(0x130) = new_slider();
    page.at(0x12c) = new_title(0xf41c18);   // _FlyCamSensi
    page.at(0x134) = new_title(0xf41be8);   // _CamereIsometricRotTolLabel
    page.at(0x138) = new_slider();
    for (uint32_t at = 0x13c; at <= 0x14c; at += 4) page.at(at) = new_label();
    page.at(0x150) = new_label(8);
    for (uint32_t at = 0x13c; at <= 0x150; at += 4) page.at(at)->at(0xe0) = game(0x10eea28);

    CameraRows rows;
    rows.page = self;
    rows.y = 280.0f;
    const auto tuning = [&](uint32_t label, uint32_t text, uint32_t slider, float low, float high, float step, uint32_t value) {
        set_c_text(page.at(label), text);
        rows.at(5.0f, page.at(label));
        set_range(page.at(slider), low, high, step);
        set_digits(page.at(slider), 3, 2);
        rows.slider_after(page.at(label), page.at(slider));
        set_value(page.at(slider), value);
    };
    const bool makers = game(0x1103b9c) != 0;
    if (makers) {
        rows.y = 264.0f;
        tuning(0xd8, 0xf41bd8, 0xec, 0.1f, 50.0f, 0.1f, 0x10f1f10);   // Attract Min:
        rows.y = 248.0f;
        tuning(0xdc, 0xf41bc4, 0xf0, 1.0f, 500.0f, 1.0f, 0x10f1f14);
        rows.y = 232.0f;
        tuning(0xe0, 0xf41bb0, 0xf4, 0.0f, 5.0f, 0.01f, 0x10f1f18);
    }

    // which photos are allowed
    const auto gap = [&rows] { rows.y = rows.y - 5.0f - 16.0f; };
    gap();
    set_action(0x1a, page.at(0x100));
    {
        const Text text(wide_or_none((const uint16_t *)(uintptr_t)game(0x1305ac4)));
        call<void, const Text *>(0x67b4f0, page.at(0x100), &text);
    }
    call<void, uint32_t>(0xbd14e0, (uint8_t *)page.at(0x100) + 0x9c, 0x12fd0d0);
    rows.at(5.0f, page.at(0x100));
    const auto photo_box = [&](uint32_t at, uint32_t label, uint32_t tooltip, float left, uint32_t action) {
        rows.down(16.0f);
        set_label(page.at(at), label);
        set_tooltip(page.at(at), tooltip);
        rows.at(left, page.at(at));
        set_action(action, page.at(at));
    };
    photo_box(0x104, 0xf41b88, 0xf41b64, 5.0f, 0x21);   // _AllowAllPhotos
    photo_box(0x10c, 0xf41b40, 0xf41b18, 10.0f, 0x23);
    photo_box(0x108, 0xf41af0, 0xf41ac8, 10.0f, 0x22);
    goes_with(page.at(0x104), page.at(0x10c));
    goes_with(page.at(0x104), page.at(0x108));
    page.at(0x108)->at(0x144) = (uint32_t)(uintptr_t)page.at(0x104);
    page.at(0x10c)->at(0x144) = (uint32_t)(uintptr_t)page.at(0x104);

    if (game(0x1103b9c)) {
        gap();
        tuning(0xe4, 0xf41ab4, 0xf8, 1.0f, 500.0f, 1.0f, 0x10f079c);   // Sound Shell Min:
        rows.down(16.0f);
        tuning(0xe8, 0xf41aa0, 0xfc, 1.0f, 500.0f, 1.0f, 0x10f07a0);
    }
    gap();
    set_label(page.at(0x110), 0xf41a7c);
    set_tooltip(page.at(0x110), 0xf41a54);
    rows.at(5.0f, page.at(0x110));
    set_action(0x33, page.at(0x110));

    // how the camera is controlled
    gap();
    {
        const NamedText ref(0xf41a38);       // _UCM_Label
        const Text text(wide_or_none(ref.chars()));
        TextBlock *&held = *(TextBlock **)&page.at(0x114)->at(0x114);
        if (text.block != held) {
            let_go(held);
            held = text.shared();
        }
    }
    rows.at(5.0f, page.at(0x114));
    Entries controls(page.at(0x118));
    controls.count(4);
    static const uint32_t ways[4] = {0xf41a18, 0xf419fc, 0xf419dc, 0xf419bc};
    for (int32_t k = 0; k < 4; k++) controls.set(k, ways[k]);
    rows.list_after(page.at(0x114)->right, 5.0f, page.at(0x118));

    // two columns and a slider that all start on one row; what follows goes below the lowest
    float lowest = rows.y;
    gap();
    const float start = rows.y;
    ((void(__fastcall *)(uint32_t, Window *))0x4796b0)(0xa, page.at(0x120));
    rows.at(5.0f, page.at(0x11c));
    call<void, uint32_t, uint32_t, uint32_t>(0x6a8350, page.at(0x120), 0, 2, 1);
    {
        float room[4];
        const float *const s = Rows::size(page.at(0x120), room);
        Window *const title = page.at(0x11c);
        const float top = title->top;
        const long double left = (long double)title->right + 5.0f;
        Rows::put(page.at(0x120), self, {(float)left, top, (float)(left + 25.0f), (float)((long double)top + height_of(s))});
    }
    const auto ignoring = [&](uint32_t at, uint32_t action, uint32_t label, uint32_t tooltip) {
        rows.down(16.0f);
        set_action(action, page.at(at));
        set_label(page.at(at), label);
        set_tooltip(page.at(at), tooltip);
        rows.at(5.0f, page.at(at));
    };
    ignoring(0x124, 0x14, 0xf41994, 0xf41968);   // _CameraIgnoresScenery
    ignoring(0x128, 0x15, 0xf41934, 0xf418fc);
    const auto column_done = [&] {
        if (lowest > rows.y) lowest = rows.y;
    };
    column_done();
    rows.y = start;
    rows.at(5.0f, page.at(0x12c));
    set_range(page.at(0x130), 0.0f, 1.0f, 0.01f);
    set_digits(page.at(0x130), 3, 2);
    rows.slider_after(page.at(0x12c), page.at(0x130));
    set_value(page.at(0x130), 0x10f20e4);
    column_done();
    rows.y = start;
    rows.at(5.0f, page.at(0x134));
    set_value(page.at(0x138), 0x10f20e8);
    set_digits(page.at(0x138), 4, 2);
    set_range(page.at(0x138), 0.05f, 5.0f, 0.05f);
    {
        float room[4];
        const float *const s = Rows::size(page.at(0x138), room);
        Window *const title = page.at(0x134);
        const float top = title->top;
        const long double left = (long double)title->right + 5.0f;
        Rows::put(page.at(0x138), self, {(float)left, top, (float)(left + 50.0f), (float)((long double)top + height_of(s))});
    }
    column_done();

    // the lines of text at the foot, as wide as the dialog
    const auto line = [&](uint32_t at, long double top, float height) {
        Rows::put(page.at(at), self,
                  {5.0f, (float)top, (float)((long double)self->right - self->left - 5.0f + 5.0f), (float)(top + height)});
    };
    rows.y = lowest - 16.0f - 16.0f;
    for (uint32_t at = 0x140; at <= 0x14c; at += 4) {
        if (at > 0x140) rows.down(16.0f);
        line(at, rows.y, 16.0f);
    }
    line(0x150, (long double)rows.y - 32.0f, 32.0f);
    lay_out(self);
}
static const uint8_t camera_page_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x1c, 0x91, 0xe2, 0x00};
REWRITE("GameOptionsDialog::BuildCamera", 0x603660, camera_page_original, &camera_page_build, &g_camera_pages);

// ---- GameOptionsDialog::BuildSound(this) (0x5FE8A0): the sound and regional page -------------------------------------------------
// thiscall, no arguments. Makes every control anew: the background music and whether it cycles, the volumes, the brightness, the
// units, the currency, and the language where there is more than one (each *.common.ovl file of the GUI folder is one the game
// can be in). Then the dialog as large as it has come to be.
namespace {
bool language_now_is(const char *name) { return language_is(name); }
// the language a found file is for: its name without ".common.ovl"
struct LanguageName : Text {
    explicit LanguageName(Finder &files) {
        Text whole, again, short_name;
        const Text *const full = call<const Text *, Text *>(0x4042d0, &files, &whole);
        const Text *const same = call<const Text *, Text *>(0x4042d0, &files, &again);
        const Text *const cut = call<const Text *, Text *, uint32_t, uint32_t>(0xbd0e90, (void *)same, &short_name, 0, full->block->length - 11);
        call<void, const Text *>(0xbcfef0, this, cut);
        let_go(short_name.handed_over());
        let_go(again.handed_over());
    }
    bool known() { return call<uint8_t>(0x453430, this) != 0; }
};
void find_languages(Finder &files) {
    const Text pattern(made_by(0xbcfb10, name_at(0xf29704))), in(made_by(0xbcfb10, name_at(0xf29700)));
    call<void, const Text *, const Text *>(0xbe5570, &files, &in, &pattern);
}
void no_more(Finder &files) { call<void>(0xbe47b0, &files); }
// a game text named by a text of ours
struct TextNamed {
    uint32_t room[16];
    explicit TextNamed(const Text &name) { call<void, const Text *, uint32_t, uint32_t>(0x410c90, room, &name, 0x1303cfc, 1); }
    TextNamed(const TextNamed &) = delete;
    ~TextNamed() { call<void>(0xbd1880, room); }
    bool there() { return call<uint32_t, uint32_t>(0xbd1420, room, 0) & 0xff; }
    const uint16_t *chars() const { return (const uint16_t *)(uintptr_t)room[2]; }
};
const Text *join(const Text &a, const Text &b, Text &whole) { return call<const Text *, Text *, const Text *>(0x403bb0, (void *)&a, &whole, &b); }
// Language_<name>, and Language_<name>_Alternate
TextNamed named_after(const Text &name) {
    const Text before(wide_text(name_at(0xf4152c)));
    Text whole, key;
    call<void, const Text *>(0xbd01c0, &key, join(before, name, whole));
    return TextNamed(key);
}
TextNamed named_after_too(const Text &name) {
    const Text after(wide_text(name_at(0xf41520))), before(wide_text(name_at(0xf4152c)));
    Text half, whole, key;
    call<void, const Text *>(0xbd01c0, &key, join(*join(before, name, half), after, whole));
    return TextNamed(key);
}
}   // namespace
static volatile long g_sound_pages;
static void __fastcall sound_page_build(Window *self) {
    g_sound_pages++;
    const Page page = {self};
    page.let_go_of(0x13c);
    page.let_go_of(0x138);
    {
        void *const p = memory(0x5a8);       // (the list of music, with the choice kept in the dialog)
        page.at(0x13c) = p ? call<Window *, uint32_t, uint32_t, void *>(0x53bf80, p, 0, 0, &self->at(0xdc)) : nullptr;
    }
    page.at(0x138) = new_title(0xf41840);
    page.let_go_of(0x134);
    {
        Window *const box = new_tick_box();  // (one of a kind of its own)
        if (box) {
            box->at(0) = 0xf411b0;
            box->at(4) = 0xf4119c;
            box->at(0xd4) = 0xf41188;
            box->at(0xdc) = 0xf41184;
        }
        page.at(0x134) = box;
        set_action(0x2d, box);
    }
    page.let_go_of(0x140);
    page.at(0x140) = new_tick_box();
    set_label(page.at(0x140), 0xf41820);
    set_help(page.at(0x140), 0xf41800);
    set_flag(page.at(0x140), &self->at(0x144), 1);

    const struct { uint32_t title, control, name; bool bar; } pairs[] = {
        {0x108, 0x10c, 0xf417e0, true},  {0x110, 0x114, 0xf417bc, true},  {0x118, 0x11c, 0xf4179c, true}, {0x100, 0x104, 0xf4177c, false},
        {0xf8, 0xfc, 0xf41758, false},   {0xf0, 0xf4, 0xf4173c, false},   {0x120, 0x124, 0xf41720, false}};
    for (const auto &pair : pairs) {
        page.let_go_of(pair.title);
        page.let_go_of(pair.control);
        page.at(pair.title) = new_title(pair.name);
        page.at(pair.control) = pair.bar ? new_bar() : new_list();
    }
    page.let_go_of(0x128);
    page.at(0x128) = new_tick_box();
    page.let_go_of(0x130);
    page.at(0x130) = new_tick_box();
    page.let_go_of(0x12c);
    page.at(0x12c) = made(0x584, 0x68f1c0);
    page.let_go_of(0x148);
    page.at(0x148) = nullptr;
    page.let_go_of(0x14c);
    page.at(0x14c) = nullptr;
    page.at(0x148) = new_title(0xf41700);
    page.at(0x14c) = new_bar();
    const auto unmarked = [](Window *bar) {  // (no mark, its colour the usual)
        bar->at(0x104) = 0xff7f7f7f;
        bar->at(0x108) = game(0x10eea24);
    };
    unmarked(page.at(0x14c));
    page.let_go_of(0x154);
    page.at(0x154) = nullptr;
    page.at(0x154) = new_tick_box();
    *(volatile float *)&self->at(0x150) = *(const float *)(uintptr_t)(game(0x12f4618) + 0x10);

    // ---- where they go: titles at the left, what they are for from 200 to the right edge
    const float width = language_now_is("Korean") ? 180.0f : 160.0f;
    const float right = width + 200.0f;
    Rows rows = {self, 0.0f};
    const auto tall = [&page](uint32_t at) { return (long double)page.at(at)->bottom - page.at(at)->top; };
    rows.at(5.0f, page.at(0x138));
    {
        Window *const music = page.at(0x13c);
        const NamedText ref(0xf416dc);
        call<void, const uint32_t *>(0xbd14e0, &music->at(0x588), ref.found);
        ((uint8_t *)music)[0x5a4] = 1;
        call<void, const uint32_t *>(0xbd14e0, &music->at(0x9c), ref.found);
    }
    const float music_width = (language_now_is("German") ? 500.0f : 460.0f) - 200.0f - 10.0f;
    const long double music_height = tall(0x138);
    Rows::put(page.at(0x13c), self, {200.0f, 0.0f, (float)((long double)music_width + 200.0f), (float)music_height});
    rows.y = (float)(tall(0x138) + 6.0f);
    rows.at(5.0f, page.at(0x140));
    rows.y = (float)(tall(0x140) + rows.y + 6.0f);
    set_label(page.at(0x134), 0xf416bc);
    set_tooltip(page.at(0x134), 0xf4169c);
    rows.at(5.0f, page.at(0x134));
    rows.y = (float)(tall(0x134) + rows.y + 6.0f);

    // the volumes, a bar each, and the brightness after the next tick box
    const auto place_bar = [&](uint32_t title, uint32_t bar) {
        const long double top = (long double)rows.y + 2.0f;
        Rows::put(page.at(bar), self, {200.0f, (float)top, right, (float)(tall(title) - 4.0f + top)});
    };
    const auto bar_range = [&page](uint32_t bar) { call<void, float, float>(0x6a2b80, page.at(bar), 0.0f, 1.0f); };
    const auto bar_value = [&page](uint32_t bar, void *value) { call<void, void *>(0x6a3120, page.at(bar), value); };
    static const uint16_t volumes[3][3] = {{0x108, 0x10c, 0xe0}, {0x110, 0x114, 0xe8}, {0x118, 0x11c, 0xe4}};
    for (const uint16_t(&volume)[3] : volumes) {
        rows.at(5.0f, page.at(volume[0]));
        unmarked(page.at(volume[1]));
        place_bar(volume[0], volume[1]);
        bar_range(volume[1]);
        bar_value(volume[1], &self->at(volume[2]));
        rows.y = (float)(tall(volume[0]) + rows.y + (volume[0] == 0x118 ? 6.0f : 2.0f));
    }
    set_label(page.at(0x130), 0xf41678);
    set_help(page.at(0x130), 0xf41650);
    rows.at(5.0f, page.at(0x130));
    set_action(0x4f, page.at(0x130));
    rows.y = (float)(tall(0x130) + rows.y + 2.0f + 6.0f);
    rows.at(5.0f, page.at(0x148));
    bar_range(0x14c);
    bar_value(0x14c, &self->at(0x150));
    place_bar(0x148, 0x14c);
    rows.y = (float)(tall(0x148) + rows.y + 6.0f);

    // the lists: each beside its title, as high
    const auto place_list = [&](uint32_t title, uint32_t list) {
        rows.at(5.0f, page.at(title));
        const float top = page.at(title)->top;
        Rows::put(page.at(list), self, {200.0f, top, right, (float)(tall(title) + top)});
    };
    const auto below = [&](uint32_t title) { rows.y = (float)(tall(title) + rows.y + 2.0f); };
    place_list(0x100, 0x104);
    {
        Entries degrees(page.at(0x104));
        degrees.count(2);
        degrees.set(0, 0xf41618);
        degrees.set(1, 0xf415f8);
        degrees.select(game(0x10ed6e0));
    }
    below(0x100);
    place_list(0xf8, 0xfc);
    {
        Entries units(page.at(0xfc));
        units.count(3);
        units.set(0, 0xf415dc);
        units.set(1, 0xf415c0);
        units.set(2, 0xf415a8);
        units.select(((uint32_t(__cdecl *)())0x49c9e0)());
    }
    below(0xf8);
    place_list(0xf0, 0xf4);
    {   // the currencies, each shown as 100 of it looks: the one in use changed for a moment
        const auto how_many = [] { return ((int32_t(__cdecl *)())0x6bd2a0)(); };
        const auto use_currency = [](int32_t n) { ((void(__fastcall *)(uint32_t, int32_t))0x479630)(4, n); };
        Entries currencies(page.at(0xf4));
        currencies.count(how_many());
        const int32_t mine = (int32_t)game(0x10ed6b8);
        for (int32_t k = 0; k < how_many(); k++) {
            use_currency(k);
            Text amount;
            const Text *const shown = ((const Text *(__fastcall *)(Text *, int32_t, uint32_t))0x6be770)(&amount, 100, 0);
            currencies.set(k, *shown);
        }
        use_currency(mine);
        Entries(page.at(0xf4)).select(game(0x10ed6b8));
    }
    below(0xf0);

    // the part some machines have (+0x20 of the shared one at 0x1305BE4)
    uint32_t extra = game(0x1305be4);
    if (extra == 0xffffffff) extra = 0;
    else if (!extra) {
        ((void(__cdecl *)())0x436190)();
        extra = game(0x1305be4);
    }
    if (*(const volatile uint8_t *)(uintptr_t)(extra + 0x20)) {
        set_label(page.at(0x128), 0xf41634);
        rows.at(5.0f, page.at(0x128));
        set_action(0x1f, page.at(0x128));
        const float top = rows.y;
        Rows::put(page.at(0x12c), self, {200.0f, top, right, (float)(tall(0x128) + top)});
        below(0x128);
    } else {
        hide(page.at(0x128));
        hide(page.at(0x12c));
    }

    if (((uint8_t(__cdecl *)())0x452d70)()) {   // more than one language
        place_list(0x120, 0x124);
        int32_t count = 0;
        {
            Finder files;
            find_languages(files);
            while (files.found->calls->there_is(files.found)) {
                LanguageName name(files);
                if (name.known()) count++;
                files.found->calls->next(files.found);
            }
            no_more(files);
        }
        Entries(page.at(0x124)).count(count);
        Finder files;
        find_languages(files);
        int32_t n = 0;
        while (files.found->calls->there_is(files.found)) {
            LanguageName name(files);
            if (!name.known()) {
                files.found->calls->next(files.found);
                continue;
            }
            TextNamed shown = named_after(name), shown_elsewhere = named_after_too(name);
            // an Asian language is shown another way while the game is in one that isn't it
            const bool asian = is_named(name, "Japanese") || is_named(name, "SChinese") || is_named(name, "Chinese") || is_named(name, "Korean");
            bool elsewhere = false;
            if (asian) {
                Text now;
                call<void>(0x453630, &now);
                elsewhere = call<int32_t, const Text *>(0xbce970, &name, &now) != 0;
            }
            TextNamed &as = elsewhere ? shown_elsewhere : shown;
            Entries languages(page.at(0x124));
            if (as.there()) languages.set(n, Text(wide_or_none(as.chars())));
            else languages.set(n, name);
            bool in_use;
            {
                Text now;
                call<void>(0x453630, &now);
                in_use = call<int32_t, const Text *>(0xbce970, &name, &now) == 0;
            }
            if (in_use) Entries(page.at(0x124)).select((uint32_t)n);
            n++;
            files.found->calls->next(files.found);
        }
        no_more(files);
    }

    rows.y = (float)((long double)rows.y + 18.0f);
    set_label(page.at(0x154), 0xf41588);
    rows.at(5.0f, page.at(0x154));
    set_action(0, page.at(0x154));
    lay_out(self);
}
static const uint8_t sound_page_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x7a, 0x89, 0xe2, 0x00};
REWRITE("GameOptionsDialog::BuildSound", 0x5fe8a0, sound_page_original, &sound_page_build, &g_sound_pages);
