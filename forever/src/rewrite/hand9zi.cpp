// Hand-written rewrites, batch 9zi: more windows. Each from reading what the game's own does: what it makes, in what order, where it puts it.
#include "rewrite.h"
#include "window_pages.h"
#include "in_place_call.h"
#include <cstring>
#include <initializer_list>

// ---- TickOpener::Build(this, scope, name, opens, style) (0x814480): a pop-up opener with a tick box at its corner -------------------------------
// thiscall, ret 0x10, gives this: its constructor. Made as an opener (0x6A2620) with its full name in its scope (its kind's own at
// 0x130B384, known from then on when none is given), opening the window given (its +4) in the style given. Two parts of its own (+0x164,
// 0x441030; +0x174, 0x620DD0), ticked (+0x184 1) and its tick box made in place (+0x188, 0x6ABD90) showing that, 16 square at the top left;
// the box hidden (0x6B0990) unless key 0x21 is held (0x43FFB0 of 0x440FD0's); the window given kept (+0x2CC).
static volatile long g_tick_openers;
static Window *__fastcall tick_opener_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *opens, uint32_t style) {
    g_tick_openers++;
    const uint32_t own_scope = 0x130b384;
    void *const window = opens ? opens + 4 : nullptr;
    make_as(0x6a2620, self, own_scope, scope, name, window, style);
    uint8_t *const bytes = (uint8_t *)self;
    call<void>(0x441030, bytes + 0x164);
    call<void>(0x620dd0, bytes + 0x174);
    self->at(0x164) = 0xf7586c, self->at(0x174) = 0xf75868;
    self->at(0) = 0xf758a0, self->at(4) = 0xf75888, self->at(0xd4) = 0xf75874, self->at(0xdc) = 0xf75870, self->at(0x184) = 1;
    Window *const tick = (Window *)(bytes + 0x188);
    call<Window *, uint32_t, uint32_t>(0x6abd90, tick, 0, 0);
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    call<void, uint32_t *, uint32_t>(0x6abd60, tick, &self->at(0x184), 1);
    float sides[4] = {0.0f, 0.0f, 16.0f, 16.0f};
    call<void, uint32_t, Window *, float *>(0x6b1640, tick, 6, self, sides);
    void *const keys = ((void *(__cdecl *)())0x440fd0)();
    if (!call<uint8_t, uint32_t>(0x43ffb0, keys, 0x21)) call<void>(0x6b0990, tick);
    self->at(0x2cc) = (uint32_t)(uintptr_t)opens;
    return self;
}
static const uint8_t tick_opener_original[] = {0x6a, 0xff, 0x68, 0xee, 0xd2, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TickOpener::Build", 0x814480, tick_opener_original, &tick_opener_build, &g_tick_openers);

// ---- EntryPairs::Build(this, scope, name, owner, what) (0xAC4A60): a page of entries shown two to a column -------------------------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a page (0x63B780, given the owner) with its full name in its scope (its kind's own
// at 0x13CE404, known from then on when none is given); a listener (+0xD8) for what is given (+0xDC) and an empty list of entries (+0xE0).
// The entries' store (the game's 0x13CE3DC, made by 0xAC3E30 when there is none) fills the list (0xAC2CA0, told of the listener); then this
// is 91 tall and 43 wide for each pair of entries, 35 more.
static volatile long g_entry_pairs;
static Window *__fastcall entry_pairs_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t owner, uint32_t what) {
    g_entry_pairs++;
    const uint32_t own_scope = 0x13ce404;
    make_as(0x63b780, self, own_scope, scope, name, owner);
    self->at(0xd8) = 0xf93574, self->at(0xdc) = what;
    self->at(0) = 0xf93590, self->at(4) = 0xf9357c, self->at(0xd8) = 0xf93578;
    uint32_t *const list = &self->at(0xe0);
    list[2] = 0, list[5] = 0, list[1] = 0;
    list[0] = (uint32_t)(uintptr_t)&list[3], list[4] = (uint32_t)(uintptr_t)list, list[3] = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    if (!game(0x13ce3dc)) {
        void *const p = memory(0xc);
        *(uint32_t *)0x13ce3dc = p ? (uint32_t)(uintptr_t)call<void *>(0xac3e30, p) : 0;
    }
    call<void, uint32_t *>(0xac2ca0, (void *)(uintptr_t)game(0x13ce3dc), &self->at(0xd8));
    int32_t entries = 0;
    for (const uint32_t *node = (const uint32_t *)(uintptr_t)list[0]; node[0]; node = (const uint32_t *)(uintptr_t)node[0]) entries++;
    const int32_t wide = (entries + 1) / 2 * 43 + 35;
    const float left = number(self, 0x7c), top = number(self, 0x80);
    float sides[4] = {left, top, kept((Exact)wide + left), kept((Exact)top + 91.0f)};
    call<void, float *>(0x6afaf0, self, sides);
    return self;
}
static const uint8_t entry_pairs_original[] = {0x6a, 0xff, 0x68, 0x0f, 0x8c, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("EntryPairs::Build", 0xac4a60, entry_pairs_original, &entry_pairs_build, &g_entry_pairs);

// ---- FlexicolourChooser::Build(this, scope, name, owner, a, b, c) (0x6452F0): a chooser of the flexible colours ---------------------------------
// thiscall, ret 0x18, gives this: its constructor. Made as a chooser (0x65B010, given the owner) with its full name in its scope (its kind's
// own at 0x12F7F8C, known from then on when none is given); a, b and c kept (+0x1AC, +0x1B0, the byte +0x1B8), +0x1B4 cleared. The first
// time, the game's table of the 32 colour pictures (0x12F7F08) filled: "Flexicolour_0" to "Flexicolour_31", each looked up and its picture kept.
static volatile long g_flexicolour_choosers;
static Window *__fastcall flexicolour_chooser_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t owner, uint32_t a, uint32_t b, uint32_t c) {
    g_flexicolour_choosers++;
    const uint32_t own_scope = 0x12f7f8c;
    make_as(0x65b010, self, own_scope, scope, name, owner);
    self->at(0) = 0xf4a368, self->at(4) = 0xf4a350, self->at(0xd4) = 0xf4a33c, self->at(0xdc) = 0xf4a338;
    self->at(0x1ac) = a, self->at(0x1b0) = b, self->at(0x1b4) = 0;
    *((uint8_t *)self + 0x1b8) = (uint8_t)c;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    if (!game(0x12f7f08))
        for (int32_t k = 0; k < 32; k++) {
            char called[0x100];
            ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(called, (const char *)0xf4a49c, k);   // "Flexicolour_%d"
            const NamedPicture picture((uint32_t)(uintptr_t)called);
            ((uint32_t *)0x12f7f08)[k] = picture.room[2];
        }
    return self;
}
static const uint8_t flexicolour_chooser_original[] = {0x6a, 0xff, 0x68, 0x2c, 0x23, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FlexicolourChooser::Build", 0x6452f0, flexicolour_chooser_original, &flexicolour_chooser_build, &g_flexicolour_choosers);

// ---- GameFileDialog::Build(this, scope, name, saving, folder, how) (0x6804F0): the load and save dialog for a saved game ------------------------
// thiscall, ret 0x14, gives this: its constructor. The load and save dialog (0x688E50) with its full name in its scope (its kind's own at
// 0x12F83EC): saving or not, the folder and how given, the kind "*.dat" (made first) and the file "MyGame.dat" (given by value). Then its
// own calls and +0x2E8 cleared.
static volatile long g_game_file_dialogs;
static Window *__fastcall game_file_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t saving, const Text *folder, uint32_t how) {
    g_game_file_dialogs++;
    {
        const Text kind(wide_text((const char *)0xf5113c));
        with_full_name(0x12f83ec, scope, name, [&](const EditorScope *in, const Text *full) {
            TextBlock *const file = wide_text((const char *)0xf464b4);
            call<Window *, const EditorScope *, const Text *, uint32_t, const Text *, const Text *, uint32_t, TextBlock *>(
                0x688e50, self, in, full, saving, folder, &kind, how, file);
        });
    }
    self->at(0) = 0xf51020, self->at(4) = 0xf51008, self->at(0xd4) = 0xf51004, self->at(0xe8) = 0xf50ff0, self->at(0xf0) = 0xf50fc4;
    self->at(0x154) = 0xf50fc0, self->at(0x158) = 0xf50fb8;
    *((uint8_t *)self + 0x2e8) = 0;
    return self;
}
static const uint8_t game_file_dialog_original[] = {0x6a, 0xff, 0x68, 0x32, 0x9c, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GameFileDialog::Build", 0x6804f0, game_file_dialog_original, &game_file_dialog_build, &g_game_file_dialogs);

// ---- NamingList::Build(this, scope, name) (0x685E30): a list with a name box under it, hidden at first -------------------------------------------
// thiscall, ret 8, gives this: its constructor. Made as a list (0x69F710) with its full name in its scope (its kind's own at 0x12F843C);
// +0x578 and +0x57C cleared. Its name box (+0x580, 0x6846F0 in the game's 0xF516DC style and 0x20) holding its own text (+0x584, empty),
// 186 wide and as tall as the list's rows (0x69F370), hidden; then the list's own part (+0x104) given the game's 0x12FD300.
static volatile long g_naming_lists;
static Window *__fastcall naming_list_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_naming_lists++;
    make_as(0x69f710, self, 0x12f843c, scope, name);
    self->at(0) = 0xf51ae8, self->at(4) = 0xf51ad0, self->at(0xd4) = 0xf51ac8, self->at(0xe0) = 0xf51a9c, self->at(0x100) = 0xf51a90;
    self->at(0x578) = self->at(0x57c) = 0;
    void *const p = memory(0x220);
    Window *const box = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x6846f0, p, 0, 0, game(0xf516dc) | 0x20, 0) : nullptr;
    self->at(0x580) = (uint32_t)(uintptr_t)box;
    self->at(0x584) = (uint32_t)(uintptr_t)no_wide_text();
    box->at(0x124) = (uint32_t)(uintptr_t)&self->at(0x584);
    float room[2];
    const float *const rows = call<const float *, float *>(0x69f370, self, room);
    float sides[4] = {0.0f, 0.0f, 186.0f, rows[1]};
    call<void, uint32_t, Window *, float *>(0x6b1640, box, 6, self, sides);
    call<void>(0x6b0990, box);
    call<void, uint32_t, uint32_t>(0x6b0230, (uint8_t *)self + 0x104, 0x12fd300, 0);
    return self;
}
static const uint8_t naming_list_original[] = {0x6a, 0xff, 0x68, 0x2b, 0xa3, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("NamingList::Build", 0x685e30, naming_list_original, &naming_list_build, &g_naming_lists);

// ---- SettingSlider::Build(this, scope, name, setting) (0x5FACF0): a slider for one of the game's settings ----------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a slider (0x6A8740, 16) with its full name in its scope (its kind's own at 0x12F5704,
// known from then on when none is given); the setting kept (+0xF0), its writers (+0xFC to +0x104) none yet. Its look (0x6A7910, 0x1F800 and
// a style): settings 0 to 3 and 5 to 8 plain (0x1000), 4 0x4800, 9 to 13 0x4000, 14 and 15 0xA000; 16 to 18 each have a writer of their own
// (+0xFC, +0x100, +0x104: a word, its calls 0xF409AC, 0xF409B4, 0xF409BC) given to the slider (0x6A7B70) and the style 0x7000; any other
// setting nothing more.
static volatile long g_setting_sliders;
static Window *__fastcall setting_slider_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t setting) {
    g_setting_sliders++;
    const uint32_t own_scope = 0x12f5704;
    make_as(0x6a8740, self, own_scope, scope, name, 0x10u);
    self->at(0) = 0xf409f0, self->at(4) = 0xf409d8, self->at(0xd4) = 0xf409c4;
    self->at(0xf0) = setting, self->at(0xfc) = self->at(0x100) = self->at(0x104) = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    uint32_t style;
    if (setting <= 15) {
        style = setting == 4 ? 0x4800 : setting >= 14 ? 0xa000 : setting >= 9 ? 0x4000 : 0x1000;
    } else if (setting <= 18) {
        const uint32_t at = 0xfc + 4 * (setting - 16), calls = 0xf409ac + 8 * (setting - 16);
        uint32_t *const writer = (uint32_t *)memory(4);
        if (writer) writer[0] = calls;
        self->at(at) = (uint32_t)(uintptr_t)writer;
        call<void, uint32_t *>(0x6a7b70, self, writer);
        style = 0x7000;
    } else {
        return self;
    }
    call<void, uint32_t, uint32_t>(0x6a7910, self, 0x1f800, style);
    return self;
}
static const uint8_t setting_slider_original[] = {0x6a, 0xff, 0x68, 0xc4, 0x7c, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SettingSlider::Build", 0x5facf0, setting_slider_original, &setting_slider_build, &g_setting_sliders);

// ---- ObjectPictureButton::Build(this, scope, name, reference, which) (0x6456F0): a button showing an object's picture --------------------------
// thiscall, ret 0x20 (the reference given by value, five words), gives this: its constructor. Made as a button (0x67BE80, 0 and 1) with its
// full name in its scope (its kind's own at 0x12F7F94; not marked known). A reference of its own (+0x13C) to what the one given refers to
// (its handle held once more, this one put at the front of the handle's list); which kept (+0x150), +0x154 cleared; the game's plain
// picture (0x12F93B0) shown at first. When which is not below 0 and the object referred to has the part that pictures things (kind
// 0x12F0020) with a picture for which, that picture shown instead. The reference given let go at the end, as its taker must.
struct GivenReference { uint32_t word[5]; };   // (made in the caller's room for the arguments)
static volatile long g_object_picture_buttons;
static Window *__fastcall object_picture_button_build(Window *self, void *, EditorScope *scope, Text *name, GivenReference reference, int32_t which) {
    g_object_picture_buttons++;
    make_as(0x67be80, self, 0x12f7f94, scope, name, 0u, 1u);
    self->at(0) = 0xf4a4f0, self->at(4) = 0xf4a4dc, self->at(0xd4) = 0xf4a4c8, self->at(0xdc) = 0xf4a4c4;
    uint32_t *const own_reference = &self->at(0x13c);
    uint8_t *const handle = (uint8_t *)(uintptr_t)reference.word[1];
    own_reference[0] = 0xf26ae0, own_reference[4] = (uint32_t)(uintptr_t)own_reference;
    ++*(uint32_t *)(handle + 8);
    own_reference[1] = (uint32_t)(uintptr_t)handle;
    uint32_t *const head = *(uint32_t **)(handle + 0x20);
    own_reference[2] = head[0];
    ((uint32_t *)(uintptr_t)head[0])[1] = (uint32_t)(uintptr_t)&own_reference[2];
    own_reference[3] = (uint32_t)(uintptr_t)head;
    head[0] = (uint32_t)(uintptr_t)&own_reference[2];
    self->at(0x150) = (uint32_t)which, self->at(0x154) = 0;
    call<void, uint32_t, uint32_t>(0x67b800, self, game(0x12f93b0), 1);
    if (which >= 0) {
        void *const object = *(void **)((uint8_t *)(uintptr_t)self->at(0x140) + 0xc);
        if (uint8_t *const pictures = object ? part_of_kind(object, 0x12f0020) : nullptr)
            if (own<uint32_t, int32_t>(pictures, 0xc, which))
                call<void, uint32_t, uint32_t>(0x67b800, self, own<uint32_t, int32_t>(pictures, 0xc, which), 1);
    }
    call<void>(0x40f730, &reference);
    return self;
}
static const uint8_t object_picture_button_original[] = {0x6a, 0xff, 0x68, 0xba, 0x23, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ObjectPictureButton::Build", 0x6456f0, object_picture_button_original, &object_picture_button_build, &g_object_picture_buttons);

// ---- FireworksFileDialog::Build(this, scope, name, folder, a, saving, how) (0x9BD9F0): the load and save dialog for a fireworks show -----------
// thiscall, ret 0x18, gives this: its constructor. A file dialog (0x6A9260) with its full name in its scope (its kind's own at 0x1341468, known
// from then on when none is given): whether saving is 1, the folder given, the kind "*.frw" (made first, let go after) and how. Then what it
// keeps (+0x2E8, 0x800250), a and saving kept (+0x2F8, +0x2FC).
static volatile long g_fireworks_file_dialogs;
static Window *__fastcall fireworks_file_dialog_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t folder, uint32_t a, uint32_t saving, uint32_t how) {
    g_fireworks_file_dialogs++;
    const uint32_t own_scope = 0x1341468;
    {
        const Text kind(wide_text((const char *)0xf82c40));
        // (the flag is a byte, set in the register that held the folder: the word passed keeps the folder's upper bytes, and so does this)
        make_as(0x6a9260, self, own_scope, scope, name, (folder & ~0xffu) | (uint32_t)(saving == 1), folder, &kind, how);
    }
    uint8_t *const keeps = (uint8_t *)self + 0x2e8;
    call<void>(0x800250, keeps);
    self->at(0) = 0xf83da0, self->at(4) = 0xf83d8c, self->at(0xd4) = 0xf83d88, self->at(0xe8) = 0xf83d74, self->at(0xf0) = 0xf83d48;
    self->at(0x154) = 0xf83d44, self->at(0x158) = 0xf83d3c, self->at(0x2e8) = 0xf83d34;
    self->at(0x2f8) = a, self->at(0x2fc) = saving;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    return self;
}
static const uint8_t fireworks_file_dialog_original[] = {0x6a, 0xff, 0x68, 0x37, 0x32, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FireworksFileDialog::Build", 0x9bd9f0, fireworks_file_dialog_original, &fireworks_file_dialog_build, &g_fireworks_file_dialogs);

// ---- ThingViewer::Build(this, scope, name, which, thing, held, c) (0x4DDD80): a window looking at one thing in the park ---------------------------
// thiscall, ret 0x18, gives this: its constructor, and the game's latest such window (0x12F4F18) from then on. Made as a viewer (0x583EF0)
// with its full name in its scope (its kind's own at 0x12F4F20, known from then on when none is given), given the place 0x40 into what is
// held (none when nothing is), the thing's look (+0x34 of its +0xA8), 1, and whether the thing has the part of kind 0x12F5544 (a byte set
// in the register that held that part's place, so the word passed keeps its upper bytes). Then which (the byte +0x270), the thing (+0x278),
// what the thing gives for which (its call +0x124: +0x27C), what is held (+0x280) and c (+0x274) kept, and that shown (0x582890, 1).
static volatile long g_thing_viewers;
static Window *__fastcall thing_viewer_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t which, void *thing, uint32_t held, uint32_t c) {
    g_thing_viewers++;
    const uint32_t own_scope = 0x12f4f20;
    const uint32_t inside = held ? held + 0x40 : 0;
    with_full_name(own_scope, scope, name, [&](const EditorScope *in, const Text *full) {
        const uint8_t *const part = thing ? part_of_kind(thing, 0x12f5544) : nullptr;
        const uint32_t has = part ? ((uint32_t)(uintptr_t)part & ~0xffu) | 1 : 0;
        const uint32_t look = *(const uint32_t *)((uint8_t *)(uintptr_t)*(const uint32_t *)((uint8_t *)thing + 0xa8) + 0x34);
        call<Window *, const EditorScope *, const Text *, uint32_t, uint32_t, uint32_t, uint32_t>(0x583ef0, self, in, full, inside, look, 1, has);
    });
    self->at(0x274) = c;
    self->at(0) = 0xf34610, self->at(4) = 0xf345f8, self->at(0x11c) = 0xf345f0, self->at(0x124) = 0xf345e8;
    *((uint8_t *)self + 0x270) = (uint8_t)which;
    self->at(0x278) = (uint32_t)(uintptr_t)thing;
    self->at(0x27c) = own<uint32_t, uint32_t>(thing, 0x124, which);
    self->at(0x280) = held;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    call<void, uint32_t, uint32_t>(0x582890, self, self->at(0x27c), 1);
    *(uint32_t *)0x12f4f18 = (uint32_t)(uintptr_t)self;
    return self;
}
static const uint8_t thing_viewer_original[] = {0x6a, 0xff, 0x68, 0xc4, 0x58, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ThingViewer::Build", 0x4ddd80, thing_viewer_original, &thing_viewer_build, &g_thing_viewers);

// ---- FittedPage::Build(this, scope, name, inner) (0x4E2D80): a page holding one window, as big as that window -----------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a page (0x63B780) with its full name in its scope (its kind's own at 0x12F4F80; not
// marked known), its owner the game's store's (+0x2C of 0x12F8084, the store made by 0x659770 when there is none). The window given put
// in it (6) at its top left, as wide and tall as it is; then this made as wide and tall as that too, where it is (the sizes not rounded
// before they are added; read again after it is put, so each is a float already).
static volatile long g_fitted_pages;
static Window *__fastcall fitted_page_build(Window *self, void *, EditorScope *scope, Text *name, Window *inner) {
    g_fitted_pages++;
    with_full_name(0x12f4f80, scope, name, [&](const EditorScope *in, const Text *full) {
        if (!game(0x12f8084))
            if (void *const p = memory(0x54)) call<void, uint32_t>(0x659770, p, 0);
        const uint32_t owner = *(const uint32_t *)((uint8_t *)(uintptr_t)game(0x12f8084) + 0x2c);
        call<Window *, const EditorScope *, const Text *, uint32_t>(0x63b780, self, in, full, owner);
    });
    self->at(0) = 0xf34c40, self->at(4) = 0xf34c2c;
    {
        float sides[4] = {0.0f, 0.0f, kept((Exact)number(inner, 0x84) - number(inner, 0x7c)), kept((Exact)number(inner, 0x88) - number(inner, 0x80))};
        call<void, uint32_t, Window *, float *>(0x6b1640, inner, 6, self, sides);
    }
    const Exact wide = (Exact)number(inner, 0x84) - number(inner, 0x7c), tall = (Exact)number(inner, 0x88) - number(inner, 0x80);
    const float left = number(self, 0x7c), top = number(self, 0x80);
    float sides[4] = {left, top, kept((Exact)left + wide), kept(tall + top)};
    call<void, float *>(0x6afaf0, self, sides);
    return self;
}
static const uint8_t fitted_page_original[] = {0x6a, 0xff, 0x68, 0x4f, 0x60, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FittedPage::Build", 0x4e2d80, fitted_page_original, &fitted_page_build, &g_fitted_pages);

// ---- SevenSlots::Build(this, scope, name) (0xA5E480): a window of seven slots, each a hidden picture under a part that knows its number ---------
// thiscall, ret 8, gives this: its constructor. Named in its scope (its kind's own at 0x1342994, known from then on when none is given).
// Seven times, in order: a picture (0x69A280 of the game's 0x1304098 and 1; kept from +0xF0) put in this (6) and hidden, then a part over
// it (0x6AAE60, 0x10; its calls 0xF8F4B0, 0xF8F49C, its number at +0x114 and its picture at +0x118; kept from +0xD4) put in this (6).
static volatile long g_seven_slots;
static Window *__fastcall seven_slots_build(Window *self, void *, EditorScope *scope, Text *name) {
    g_seven_slots++;
    const uint32_t own_scope = 0x1342994;
    name_window(self, own_scope, scope, name);
    self->at(0) = 0xf8f3a8, self->at(4) = 0xf8f394;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    for (uint32_t k = 0; k < 7; k++) {
        void *const p = memory(0xd4);
        Window *const picture = p ? call<Window *, uint32_t, uint32_t, uint32_t, uint32_t>(0x69a280, p, 0, 0, 0x1304098, 1) : nullptr;
        self->at(0xf0 + 4 * k) = (uint32_t)(uintptr_t)picture;
        call<void, uint32_t, Window *>(0x6b1330, picture, 6, self);
        call<void>(0x6b0990, picture);
        Window *const slot = (Window *)memory(0x11c);
        if (slot) {
            call<Window *, uint32_t, uint32_t, uint32_t>(0x6aae60, slot, 0, 0, 0x10);
            slot->at(0x118) = (uint32_t)(uintptr_t)picture;
            slot->at(0) = 0xf8f4b0, slot->at(4) = 0xf8f49c, slot->at(0x114) = k;
        }
        self->at(0xd4 + 4 * k) = (uint32_t)(uintptr_t)slot;
        call<void, uint32_t, Window *>(0x6b1330, slot, 6, self);
    }
    return self;
}
static const uint8_t seven_slots_original[] = {0x6a, 0xff, 0x68, 0x4a, 0x2c, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SevenSlots::Build", 0xa5e480, seven_slots_original, &seven_slots_build, &g_seven_slots);

// ---- SizedDragTool::Build(this, scope, name, how, sides) (0x6A5370): a dragging tool that keeps the size of the sides it is given -----------------
// thiscall, ret 0x1C (the sides given by value, four floats), gives this: its constructor. Two colours made first (0xBD1940: none, then
// 0x4000000); made as a dragging tool (0x683060) with its full name in its scope (its kind's own at 0x1305C70), given how, the sides (where
// they were given), 0 and the two colours, the second first. Its width and height kept (+0x268, +0x26C) and it listens once in its scope
// for 0x1305C74.
struct GivenSides { float side[4]; };   // (made in the caller's room for the arguments)
static volatile long g_sized_drag_tools;
static Window *__fastcall sized_drag_tool_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t how, GivenSides sides) {
    g_sized_drag_tools++;
    const uint32_t own_scope = 0x1305c70;
    uint32_t none[5], marked[5];
    call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, none, 0, 0, 0, 0);
    call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, marked, 0x4000000, 0, 0, 0);
    make_as(0x683060, self, own_scope, scope, name, how, &sides, 0u, marked, none);
    self->at(0) = 0xf5f328, self->at(4) = 0xf5f314, self->at(0xd4) = 0xf5f30c;
    number(self, 0x268) = kept((Exact)sides.side[2] - sides.side[0]);
    number(self, 0x26c) = kept((Exact)sides.side[3] - sides.side[1]);
    listen_once(scope, own_scope, 0x1305c74, 0);
    return self;
}
static const uint8_t sized_drag_tool_original[] = {0x6a, 0xff, 0x68, 0xfc, 0xd3, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SizedDragTool::Build", 0x6a5370, sized_drag_tool_original, &sized_drag_tool_build, &g_sized_drag_tools);

// ---- WatchingPanel::Build(this, scope, name, watched, told) (0x9A3920): a panel with a part that watches something for it -----------------------
// thiscall, ret 0x10, gives this: its constructor. Made as a panel (0xAF2560) with its full name in its scope (its kind's own at 0x13413D0).
// Its watching part (+0x114: what is watched at its +0xC, nothing yet at its +4, this at its +8) brought up to date (0x99FF30); the part
// listens once in the scope for 0x13413DC, and is brought up to date again. Then what the part found (+0x18C of its +4) is told what was given.
static volatile long g_watching_panels;
static Window *__fastcall watching_panel_build(Window *self, void *, EditorScope *scope, Text *name, uint32_t watched, uint32_t told) {
    g_watching_panels++;
    const uint32_t own_scope = 0x13413d0;
    make_as(0xaf2560, self, own_scope, scope, name);
    uint32_t *const part = &self->at(0x114);
    part[3] = watched, part[0] = 0xf80c2c, part[1] = 0, part[2] = (uint32_t)(uintptr_t)self;
    call<void>(0x99ff30, part);
    self->at(0) = 0xf81c30, self->at(4) = 0xf81c1c, self->at(0xd4) = 0xf81c10, part[0] = 0xf81c0c;
    listen_once(scope, own_scope, 0x13413dc, 0x114);
    call<void>(0x99ff30, part);
    void *const found = *(void **)((uint8_t *)(uintptr_t)part[1] + 0x18c);
    call<void, uint32_t>(0xaf26f0, found, told);
    return self;
}
static const uint8_t watching_panel_original[] = {0x6a, 0xff, 0x68, 0x7a, 0x05, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("WatchingPanel::Build", 0x9a3920, watching_panel_original, &watching_panel_build, &g_watching_panels);

// ---- KeyBindingHelp::Build(this, scope, name, binding) (0x607E70): the help line under a key binding in the game options ------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a text part (0x6AAE60, 0x210) with its full name in its scope (its kind's own at
// 0x12F5734; not marked known). A part of its own (+0x114, 0xCD2B30 of the game's 0x10EC9E8) and a colour (+0x120, 0xBD1940: none); the
// binding kept (+0x134) and a member made (+0x138, 0xBD3810). Two bits of its flags (0x18 of +0x94) cleared, +0x108 3; its text (+0x9C)
// "GameOptionsDialog_KeyBindingHelp" when the binding's byte +0x3C is set, "GameOptionsDialog_NoKeyBindingHelp" when not.
static volatile long g_key_binding_helps;
static Window *__fastcall key_binding_help_build(Window *self, void *, EditorScope *scope, Text *name, uint8_t *binding) {
    g_key_binding_helps++;
    make_as(0x6aae60, self, 0x12f5734, scope, name, 0x210u);
    uint8_t *const bytes = (uint8_t *)self;
    call<void, uint32_t>(0xcd2b30, bytes + 0x114, game(0x10ec9e8));
    self->at(0) = 0xf41400, self->at(4) = 0xf413ec, self->at(0x114) = 0xf413e4;
    call<void, uint32_t, uint32_t, uint32_t, uint32_t>(0xbd1940, bytes + 0x120, 0, 0, 0, 0);
    self->at(0x134) = (uint32_t)(uintptr_t)binding;
    call<void>(0xbd3810, bytes + 0x138);
    self->at(0x94) &= ~0x18u;
    number(self, 0x108) = 3.0f;
    const NamedText help(binding[0x3c] ? 0xf41d74 : 0xf41d50);
    call<void, const uint32_t *>(0xbd14e0, bytes + 0x9c, help.found);
    return self;
}
static const uint8_t key_binding_help_original[] = {0x6a, 0xff, 0x68, 0x20, 0x96, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("KeyBindingHelp::Build", 0x607e70, key_binding_help_original, &key_binding_help_build, &g_key_binding_helps);

// ---- StoreViewer::Build(this, scope, name, store) (0xA7AFE0): a viewer showing what a store has now --------------------------------------------
// thiscall, ret 0xC, gives this: its constructor. Made as a viewer (0x583EF0: no place, look -1, 1, no part) with its full name in its scope
// (its kind's own at 0x13CDE50, known from then on when none is given); the store kept (+0x270), nothing shown or held yet
// (+0x274, +0x278). What is shown is let go if there is one and the game's latest (0xA9F8C0 of 0x13CDFE4) shown instead (0x582890, 1), with
// nothing beside it (0x582A30); what is held let go if there is one and none held, this told to refresh (its call +0xFC), and what it holds
// then (0x40 into it, or none) put beside (0x582A30). Last the store is told (0xA84D20, 0, 0).
static volatile long g_store_viewers;
static Window *__fastcall store_viewer_build(Window *self, void *, EditorScope *scope, Text *name, void *store) {
    g_store_viewers++;
    const uint32_t own_scope = 0x13cde50;
    make_as(0x583ef0, self, own_scope, scope, name, 0u, 0xffffffffu, 1u, 0u);
    self->at(0) = 0xf8f9e8, self->at(4) = 0xf8f9d4, self->at(0x11c) = 0xf8f9cc, self->at(0x124) = 0xf8f9c4;
    self->at(0x270) = (uint32_t)(uintptr_t)store, self->at(0x274) = 0, self->at(0x278) = 0;
    if (!scope) *((uint8_t *)(uintptr_t)game(own_scope) + 4) = 1;
    if (void *const shown = (void *)(uintptr_t)self->at(0x274)) own<void, uint32_t>(shown, 0, 1);
    const uint32_t latest = call<uint32_t>(0xa9f8c0, (void *)(uintptr_t)game(0x13cdfe4));
    self->at(0x274) = latest;
    call<void, uint32_t, uint32_t>(0x582890, self, latest, 1);
    call<void, uint32_t>(0x582a30, self, 0);
    if (void *const held = (void *)(uintptr_t)self->at(0x278)) own<void, uint32_t>(held, 0, 1);
    self->at(0x278) = 0;
    own<void>(self, 0xfc);
    const uint32_t held = self->at(0x278);
    call<void, uint32_t>(0x582a30, self, held ? held + 0x40 : 0);
    call<void, uint32_t, uint32_t>(0xa84d20, store, 0, 0);
    return self;
}
static const uint8_t store_viewer_original[] = {0x6a, 0xff, 0x68, 0x94, 0x39, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("StoreViewer::Build", 0xa7afe0, store_viewer_original, &store_viewer_build, &g_store_viewers);
