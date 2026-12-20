// Hand-written rewrites, batch 9g: windows laid out by their size. Each of these is run when its window is made or changes
// size, and only says where its parts go. Tests in tools/equiv/tests/hand9g.inc.
#include "window_layout.h"

namespace {
// what a part shows is one of a skin's pictures
void show_picture(Window *w, const void *of) { call<void, uint32_t>(0x9c2510, w, *(const uint32_t *)(field<uint8_t>(of, 0x1b0) + 0x18)); }
}   // namespace

// ---- Window::Layout6F8360(this) (0x6F8360): a window of 17 lines, each a name, what it is and a value at the right ---------------
// thiscall, no arguments, its return value unused (so with all of these)
static volatile long g_layout_lines;
static void __fastcall layout_lines(Window *self) {
    g_layout_lines++;
    const Layout in = {self};
    enum { kName, kText, kValue, kSecondValue, kAtEdge };   // (a column each; the last as far right as it goes)
    static const struct { uint16_t part; uint8_t column, line; } places[] = {
        {0x12c, kName, 0}, {0x130, kText, 0}, {0x134, kValue, 0},
        {0x138, kName, 1}, {0x13c, kText, 1}, {0x140, kValue, 1},
        {0x144, kName, 2}, {0x148, kText, 2}, {0x14c, kValue, 2},
        {0x150, kName, 3}, {0x154, kText, 3}, {0x158, kValue, 3},
        {0x15c, kName, 4}, {0x160, kText, 4}, {0x164, kSecondValue, 4}, {0x168, kValue, 4},
        {0x170, kName, 5}, {0x174, kText, 5}, {0x178, kValue, 5},
        {0x17c, kName, 6}, {0x180, kText, 6}, {0x184, kSecondValue, 6}, {0x188, kValue, 6},
        {0x18c, kName, 7}, {0x190, kText, 7}, {0x194, kValue, 7},
        {0x19c, kName, 8}, {0x1a0, kText, 8}, {0x1a4, kAtEdge, 8},
        {0x1d0, kName, 9}, {0x1d4, kText, 9},
        {0x1d8, kName, 10}, {0x1dc, kText, 10},
        {0x128, kText, 11}, {0x11c, kAtEdge, 11},
        {0x124, kText, 12}, {0x118, kValue, 12},
        {0x120, kText, 13}, {0x114, kValue, 13},
        {0x100, kName, 14}, {0x108, kText, 14}, {0x110, kValue, 14},
        {0xfc, kName, 15}, {0x104, kText, 15}, {0x10c, kValue, 15},
        {0x1e4, kText, 16}, {0x1e0, kSecondValue, 16}};
    for (const auto &p : places) {
        const Exact wide = in.width();
        const Exact left = p.column == kName ? 0.0f : p.column == kText ? 15.0f : p.column == kValue ? wide - 90.0f
                         : p.column == kSecondValue ? wide - 30.0f - 5.0f - 90.0f : wide - Layout::width(in.part(p.part));
        in.move(p.part, left, 19.0f * p.line);
    }
}
static const uint8_t layout_lines_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x2c, 0x01, 0x00, 0x00, 0xd9, 0x81};
REWRITE("Window::Layout6F8360", 0x6f8360, layout_lines_original, &layout_lines, &g_layout_lines);

// ---- Window::Layout70BAD0(this) (0x70BAD0): names and values down the left, those not shown left out, and buttons down the right ---
static volatile long g_layout_pairs;
static void __fastcall layout_pairs(Window *self) {
    g_layout_pairs++;
    const Layout in = {self};
    const Exact beside = in.width() - 32.0f;             // (the buttons' column)
    const float inner = kept(beside - 5.0f), middle = kept((beside - 5.0f) * 0.5f);
    float y = kept(in.height() - 20.0f);
    const auto down = [&y] { y = kept((Exact)y - 20.0f); };
    const auto name = [&](uint32_t at, Exact top) { in.box(at, 0, top, middle, 15.0f); };
    const auto value = [&](uint32_t at, Exact top) { in.box(at, middle, top, 92.0f, 16.0f); };
    const auto second = [&](uint32_t at) { in.box(at, middle, y, (Exact)inner - middle, 15.0f); };
    name(0x110, y);
    second(0x114);
    down();
    name(0x154, y);
    second(0x158);
    value(0x15c, y);
    Exact next = (Exact)y - 20.0f;                       // (the next line, a float only once there is more on it)
    static const uint16_t optional[4][2] = {{0x168, 0x16c}, {0x160, 0x164}, {0x170, 0x174}, {0x178, 0x17c}};
    for (const auto &pair : optional) {
        if (!is_shown(in.part(pair[0]))) continue;
        y = kept(next);
        name(pair[0], next);
        value(pair[1], y);
        next = (Exact)y - 20.0f;
    }
    if (is_shown(in.part(0x180))) {
        y = kept(next - 20.0f);                          // (with a line left empty over it)
        name(0x180, y);
        const bool turned = ((uint8_t(__cdecl *)())0x4533c0)() != 0;
        value(turned ? 0x18c : 0x184, y);
        down();
        value(0x188, y);
        value(turned ? 0x184 : 0x18c, (Exact)y - 20.0f);
    }

    const float column = kept(beside);
    const auto button = [&](uint32_t at, Exact top) { in.box(at, column, top, 32.0f, 32.0f); };
    const auto below = [&y] { y = kept((Exact)y - 32.0f); };
    y = kept(in.height() - 32.0f);
    button(0x118, y);
    button(0x150, (Exact)y - 32.0f);
    y = in.part(0x150)->top;
    below();
    button(0x120, y);
    button(0x124, (Exact)y - 32.0f);
    y = in.part(0x150)->top;                             // (these in the same places)
    static const uint16_t rest[5] = {0x12c, 0x128, 0x130, 0x134, 0x138};
    for (uint32_t at : rest) {
        below();
        button(at, y);
    }
    button(0x13c, (Exact)y - 32.0f);
}
static const uint8_t layout_pairs_original[] = {0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8d};
REWRITE("Window::Layout70BAD0", 0x70bad0, layout_pairs_original, &layout_pairs, &g_layout_pairs);

// ---- Window::Layout99B6A0(this) (0x99B6A0): four buttons down the left, a line of controls along the bottom, a list with its
// scroll bar in the rest ----------------------------------------------------------------------------------------------------------
static volatile long g_layout_browser;
static void __fastcall layout_browser(Window *self) {
    g_layout_browser++;
    const Layout in = {self};
    in.box(0x144, 0, 0, 30.0f, 30.0f);
    in.box(0x140, 0, in.part(0x144)->bottom, 30.0f, 30.0f);
    in.box(0x13c, 0, in.part(0x140)->bottom, 30.0f, 30.0f);
    in.box(0x148, 0, (Exact)in.part(0x13c)->bottom + 24.0f, 30.0f, 30.0f);

    // longer boxes to write in on a wider screen
    bool wide = false;
    if (void *const screen = *(void **)0x1103c58) {
        if (void *const of = field<void>(screen, 0x50)) wide = own<int32_t>(own<void *>(of, 0xcc), 4) > 1024;
    }
    const float y = kept(in.height() - 21.0f);
    const auto along = [&](uint32_t at, Exact left, Exact length) { in.box(at, left, y, length, 16.0f); };
    along(0x108, 30.0f, wide ? 300.0f : 250.0f);
    along(0x130, (Exact)in.part(0x108)->right + 2.0f, wide ? 100.0f : 80.0f);
    along(0x11c, in.width() - 16.0f, 16.0f);
    static const uint16_t leftward[6] = {0x11c, 0x118, 0x124, 0x120, 0x12c, 0x128};
    for (int k = 1; k < 6; k++) along(leftward[k], (Exact)in.part(leftward[k - 1])->left - 21.0f, 16.0f);
    along(0x110, (Exact)in.part(0x130)->right + 1.0f, 16.0f);
    const Exact rest = (Exact)in.part(0x110)->right + 3.0f;
    along(0x114, rest, (Exact)in.part(0x128)->left - rest - 5.0f);

    const auto thickness = [&in](uint32_t at) { return call<Exact>(0x6a4ab0, in.part(at)); };
    const float within = kept(in.width() - 30.0f);
    const float right = kept((Exact)within - thickness(0x168) + 30.0f);
    Layout::sides(in.part(0x164), 30.0f, 0, right, thickness(0x164));
    const float full = kept(in.width()), top = in.part(0x164)->bottom;
    const float bar = kept(thickness(0x168));
    const Exact at = (Exact)full - thickness(0x168);
    const Exact end = (Exact)y - 5.0f;
    Layout::sides(in.part(0x168), at, top, bar + at, end - top + top);
    const float under = in.part(0x164)->bottom;
    Layout::sides(in.part(0x158), 30.0f, under, right, (Exact)kept(end) - under + under);
    in.box(0x15c, (Exact)in.part(0x158)->right - 30.0f, in.part(0x158)->top, 15.0f, 15.0f);
    in.box(0x160, (Exact)in.part(0x158)->right - 15.0f, in.part(0x158)->top, 15.0f, 15.0f);
}
static const uint8_t layout_browser_original[] = {0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x44, 0x01, 0x00, 0x00, 0x8d, 0x44};
REWRITE("Window::Layout99B6A0", 0x99b6a0, layout_browser_original, &layout_browser, &g_layout_browser);

// ---- Window::LayoutA1FDB0(this) (0xA1FDB0): buttons along the top, two lists one over the other, and a picture at the right with
// its settings under it -----------------------------------------------------------------------------------------------------------
static volatile long g_layout_lists;
static void __fastcall layout_lists(Window *self) {
    g_layout_lists++;
    const Layout in = {self};
    const Exact line = in.height() - 25.0f;
    const auto along = [&](uint32_t at, Exact left, float length) { in.box(at, left, line, length, 25.0f); };
    along(0x108, in.width() - 90.0f, 90.0f);
    static const uint16_t leftward[5] = {0x108, 0x110, 0x118, 0x114, 0x10c};
    for (int k = 1; k < 5; k++) along(leftward[k], (Exact)in.part(leftward[k - 1])->left - 90.0f, 90.0f);
    along(0x144, 0, 25.0f);
    along(0x11c, in.part(0x144)->right, 100.0f);
    along(0x104, in.part(0x11c)->right, 90.0f);
    along(0x120, in.part(0x104)->right, 100.0f);

    const Exact lists = in.width() - 282.0f;             // (the picture's column is that wide)
    const float middle = kept(line * 0.5f), tall = kept((Exact)middle - 25.0f);
    in.box(0x134, 0, 32.0f, lists, (Exact)tall - 32.0f);
    in.box(0x130, 0, middle, lists, tall);
    in.fit(0x194, 0, (Exact)in.part(0x134)->top - 32.0f);
    in.box(0x138, in.part(0x130)->left, in.part(0x130)->bottom, 90.0f, 25.0f);
    in.box(0x13c, in.part(0x134)->left, in.part(0x134)->bottom, 90.0f, 25.0f);
    const Exact after = in.part(0x138)->right;
    in.box(0x100, after, in.part(0x138)->top, in.part(0x130)->right - after, Layout::height(in.part(0x138)));

    Window *const picture = in.part(0x140);
    in.box(0x140, lists, line - 300.0f, 282.0f, 300.0f);
    const float wide = kept(Layout::width(picture)), high = kept(Layout::height(picture));
    in.box(0x124, 63.0f, (Exact)high - 39.0f - 4.0f, (Exact)wide - 9.0f - 63.0f, 24.0f);
    in.box(0x128, 63.0f, (Exact)high - 42.0f - 29.0f, (Exact)wide - 9.0f - 63.0f, 29.0f);
    in.box(0x12c, 4.0f, 9.0f, (Exact)wide - 4.0f - 9.0f, (Exact)high - 9.0f - -1.0f - 29.0f - 42.0f);

    // the settings, upwards from each other
    const auto over = [&in](uint32_t at, uint32_t under, float by) {
        const float full = kept(in.width()), top = in.part(under)->top;
        in.fit(at, (Exact)full - 282.0f, (Exact)top - by);
    };
    const auto after_it = [&in](uint32_t at, uint32_t of, uint32_t level, float up, float length, float tall) {
        in.box(at, (Exact)in.part(of)->right + 5.0f, (Exact)in.part(level)->top - up, length, tall);
    };
    over(0x148, 0x140, 20.0f);
    in.box(0x14c, lists, (Exact)in.part(0x148)->top - 42.0f, Layout::width(in.part(0x140)), 42.0f);
    over(0x170, 0x14c, 20.0f);
    after_it(0x174, 0x170, 0x170, 0, 40.0f, 14.0f);
    over(0x178, 0x170, 16.0f);
    in.fit(0x17c, (Exact)in.part(0x178)->right + 5.0f, in.part(0x178)->top);
    over(0x180, 0x17c, 16.0f);
    after_it(0x184, 0x180, 0x180, 0, 50.0f, 16.0f);
    after_it(0x188, 0x184, 0x180, 0, 50.0f, 16.0f);
    after_it(0x18c, 0x180, 0x180, 16.0f, 50.0f, 16.0f);
    after_it(0x190, 0x184, 0x180, 16.0f, 50.0f, 16.0f);
    over(0x198, 0x18c, 16.0f);
    after_it(0x19c, 0x198, 0x198, 0, 60.0f, 16.0f);
    over(0x1a0, 0x19c, 16.0f);
    in.fit(0x1a4, (Exact)in.part(0x1a0)->right + 5.0f, in.part(0x1a0)->top);
}
static const uint8_t layout_lists_original[] = {0x83, 0xec, 0x2c, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x88, 0x00, 0x00, 0x00, 0x8b, 0x8e};
REWRITE("Window::LayoutA1FDB0", 0xa1fdb0, layout_lists_original, &layout_lists, &g_layout_lists);

// ---- the windows of two pairs of names and values a line: where their columns are, by how large the values are -------------------
namespace {
struct Columns {
    float value, second, last;           // (a name is at 0)
    Columns(const Layout &in, const Window *a_value) {
        const Exact wide = Layout::width(a_value), half = in.width() * 0.5f;
        value = kept(half - 5.0f - wide);
        second = kept(half + 5.0f);
        last = kept(in.width() - wide);
    }
};
}   // namespace

// ---- Window::Layout9B5140(this) (0x9B5140) ---------------------------------------------------------------------------------------
static volatile long g_layout_four_columns;
static void __fastcall layout_four_columns(Window *self) {
    g_layout_four_columns++;
    const Layout in = {self};
    const Columns x(in, in.part(0xd8));
    const Exact tall = Layout::height(in.part(0xd8));
    const float lines[3] = {kept((Exact)kept(tall) * 3.0f), kept(tall + tall), kept(tall)};   // (from the top)
    const struct { uint32_t first; float left; } columns[4] = {{0xf0, 0}, {0xfc, x.second}, {0xd8, x.value}, {0xe4, x.last}};
    for (const auto &c : columns)
        for (int k = 0; k < 3; k++) in.move(c.first + 4 * k, c.left, lines[k]);
    in.move(0x108, 0, 0);
}
static const uint8_t layout_four_columns_original[] = {0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x86, 0xd8};
REWRITE("Window::Layout9B5140", 0x9b5140, layout_four_columns_original, &layout_four_columns, &g_layout_four_columns);

// ---- Window::Layout9B4720(this) (0x9B4720): with a graph over them, and where on it the range of what is shown begins and ends ---
static volatile long g_layout_range;
static void __fastcall layout_range(Window *self) {
    g_layout_range++;
    const Layout in = {self};
    const Columns x(in, in.part(0xf4));
    const Exact tall = Layout::height(in.part(0xf4));
    const float one = kept(tall), two = kept(tall + tall), three = kept((Exact)one * 3.0f);
    in.move(0x104, 0, 0);
    in.move(0xf4, x.value, 0);
    in.move(0x108, x.second, 0);
    in.move(0x100, 0, one);
    in.move(0xf0, x.value, one);
    in.move(0xf8, 0, two);
    in.move(0xe8, x.value, two);
    in.move(0xfc, x.second, two);
    in.move(0xec, x.last, two);
    const auto over = [&](uint32_t at, Exact left, Exact wide) { in.box(at, left, three, wide, in.height() - three); };
    over(0xd8, 0, in.width());
    void *const range = field<void>(self, 0xd4);
    if (!range) {
        over(0xdc, 0, in.width());
        return;
    }
    const float &low = number(range, 0x58), &high = number(range, 0x5c), &mark = number(range, 0x60);   // (parts of it all)
    over(0xdc, in.width() * low, ((Exact)high - low) * in.width());
    over(0xe0, (low - (Exact)mark * 0.5f) * in.width(), in.width() * mark);
    over(0xe4, (high - (Exact)mark * 0.5f) * in.width(), in.width() * mark);
}
static const uint8_t layout_range_original[] = {0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x86, 0xf4};
REWRITE("Window::Layout9B4720", 0x9b4720, layout_range_original, &layout_range, &g_layout_range);

// ---- Dial::Layout9B4BC0(this) (0x9B4BC0): six lines of names and values, and a hundred pairs of dots on the dial beside them --------
static volatile long g_layout_dots;
static void __fastcall layout_dots(Window *self) {
    g_layout_dots++;
    const Layout in = {self};
    const float names = kept(in.width() * 0.5f + 5.0f), values = kept(in.width() - Layout::width(in.part(0x3fc)));
    const Exact tall = Layout::height(in.part(0x3fc));
    const float line = kept(tall);
    const float ys[6] = {kept((Exact)line * 5.0f), kept((Exact)line * 4.0f), kept((Exact)line * 3.0f), kept(tall + tall), line, 0};
    for (int k = 0; k < 6; k++) {
        in.move(0x414 + 4 * k, names, ys[k]);
        in.move(0x3fc + 4 * k, values, ys[k]);
    }
    in.box(0xd8, 0, 0, names, in.height());
    const float middle = kept((Layout::width(in.part(0xd8)) - 10.0f) * 0.5f);

    if (!field<void>(self, 0xd4)) return;
    const auto cosine = [](Exact v) { __asm__("fcos" : "+t"(v)); return v; };
    const auto sine = [](Exact v) { __asm__("fsin" : "+t"(v)); return v; };
    for (int n = 0; n < 100; n++) {
        // each on the great circle, and on a small one of three sizes round where that is
        const Exact great = n / 10 + n % 10 * 10, small = n;
        const float gx = kept(cosine(great)), gy = kept(sine(great) * 0.3f);
        const Exact size = (Exact)(n % 10 % 3 + 1) * (1.0f / 3);
        const float sx = kept(cosine(small) * size), sy = kept(sine(small) * size);
        for (int k = 1; k >= 0; k--) {
            Window *const dot = in.part(0xdc + 4 * (2 * n + 1 - k));
            if (const void *const skin = field<void>(field<void>(self, 0xd4), 0xa0)) show_picture(dot, skin);
            void *const dial = field<void>(self, 0xd4);
            const float &radius = number(dial, 0x7c), &spread = number(dial, 0x78), &up = number(dial, 0x74);
            Layout::box(dot, ((Exact)sx * spread + (Exact)gx * radius) * k + middle, ((Exact)gy * radius + (Exact)sy * spread + up) * k, 10.0f, 10.0f);
        }
    }
}
static const uint8_t layout_dots_original[] = {0x83, 0xec, 0x38, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x86};
REWRITE("Dial::Layout9B4BC0", 0x9b4bc0, layout_dots_original, &layout_dots, &g_layout_dots);

// ---- Dial::Layout9B5EB0(this) (0x9B5EB0): two lines of names and values, and over them up to 20 pictures in a row, each a little
// left of the one before --------------------------------------------------------------------------------------------------------------
static volatile long g_layout_trail;
static void __fastcall layout_trail(Window *self) {
    g_layout_trail++;
    const Layout in = {self};
    const Columns x(in, in.part(0x12c));
    const Exact tall = Layout::height(in.part(0x12c));
    const float one = kept(tall), two = kept(tall + tall);
    for (int line = 0; line < 2; line++) {
        const float y = line ? one : 0;
        in.move(0x13c + 8 * line, 0, y);
        in.move(0x12c + 8 * line, x.value, y);
        in.move(0x140 + 8 * line, x.second, y);
        in.move(0x130 + 8 * line, x.last, y);
    }
    in.box(0x128, 0, two, in.width(), in.height() - two);
    const float step = kept((Layout::width(in.part(0x128)) - 60.0f) * 0.05f);
    for (int k = 0; k < 20; k++) {
        Window *const picture = in.part(0xd8 + 4 * k);
        void *const of = field<void>(self, 0xd4);
        const auto usual = [of] { return (Exact)number(of, 0x134) * 0.5f + (Exact)number(of, 0x130) * 0.5f; };   // (its usual size)
        if (!of || k > *(const int32_t *)((uint8_t *)of + 0x140) || !(usual() > 0.0f)) {
            Layout::hide(picture);
            continue;
        }
        show_picture(picture, of);
        Exact wide = ((Exact)number(of, 0x13c) + 1.0f) * 60.0f;
        float high = 60.0f;
        if (k) {
            const Exact smaller = number(of, 0x144) / usual();
            wide = wide * smaller;
            high = kept(smaller * 60.0f);
        }
        const Exact left = Layout::width(in.part(0x128)) - (Exact)k * step - 60.0f + (60.0f - wide) * 0.5f, top = (60.0f - (Exact)high) * 0.5f;
        const Rect to = {(float)left, (float)top, (float)(left + wide), (float)(top + high)};
        call<void, const Rect *>(0x6afd40, picture, &to);
    }
}
static const uint8_t layout_trail_original[] = {0x83, 0xec, 0x24, 0x53, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("Dial::Layout9B5EB0", 0x9b5eb0, layout_trail_original, &layout_trail, &g_layout_trail);

// ---- Dial::Build9B5A00(this) (0x9B5A00): the same, with five pictures from the first size to the last, made when there are none yet ---
static volatile long g_layout_stages;
static void __fastcall layout_stages(Window *self) {
    g_layout_stages++;
    const Layout in = {self};
    const float cell = kept(in.width() * 0.2f);
    const Columns x(in, in.part(0x10c));
    const Exact tall = Layout::height(in.part(0x10c));
    const float one = kept(tall), two = kept(tall + tall), over = kept(tall + tall + cell);
    in.move(0x118, 0, one);
    in.move(0x10c, x.value, one);
    in.move(0x11c, x.second, one);
    in.move(0x110, x.last, one);
    in.move(0x120, 0, 0);
    in.move(0x114, x.value, 0);
    const Exact edge = in.width() - Layout::width(in.part(0x128));
    in.move(0x128, edge, over);
    Layout::sides(in.part(0x124), 0, over, in.width() - Layout::width(in.part(0x128)), in.height() - over + over);
    in.move(0x12c, 0, over);
    Layout::sides(in.part(0x108), 0, two, in.width(), over);

    if (!field<void>(self, 0xf0)) return;
    for (int k = 0; k < 5; k++) {
        Window *&picture = *(Window **)((uint8_t *)self + 0xf4 + 4 * k);
        const float stage = kept((Exact)k * 0.25f);
        if (!picture) {
            void *const p = memory(0xdc);
            picture = p ? call<Window *, uint32_t, uint32_t>(0x9c2d40, p, 0, 0) : nullptr;
            call<void, uint32_t, Window *>(0x6b1330, picture, 6u, in.part(0x108));
        }
        show_picture(picture, field<void>(self, 0xf0));
        const uint32_t shade = call<uint32_t, float>(0x9c8e10, field<void>(self, 0xf0), stage);
        picture->at(0xd8) = shade;
        void *const of = field<void>(self, 0xf0);
        const Exact size = ((1.0f - (Exact)stage) * number(of, 0x130) + (Exact)stage * number(of, 0x134)) * cell;
        const Exact gap = (cell - size) * 0.5f;
        Layout::box(picture, (Exact)k * cell + gap, gap, size, size);
    }
}
static const uint8_t layout_stages_original[] = {0x6a, 0xff, 0x68, 0xcb, 0x25, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("Dial::Build9B5A00", 0x9b5a00, layout_stages_original, &layout_stages, &g_layout_stages);

// ---- Window::Layout63ADA0(this) (0x63ADA0): a panel in a corner of the screen, at the left or (when not said so, +0xD4) the right ------
static volatile long g_layout_corner;
static void __fastcall layout_corner(Window *self) {
    g_layout_corner++;
    const Layout in = {self};
    const bool at_left = *((const uint8_t *)self + 0xd4) != 0;
    float x = 15.0f;
    if (at_left) {
        in.move(0xf8, 6.0f, 9.0f);
        in.move(0xf4, Layout::width(in.part(0xec)) + 15.0f - 10.0f, 6.0f);
    } else {
        x = kept(in.width() - 15.0f - 3.0f - Layout::width(in.part(0xe4)));
        in.move(0xf8, in.width() - 23.0f, 9.0f);
        in.move(0xf4, x - Layout::width(in.part(0xf4)) + 13.0f, 6.0f);
    }
    const Window *const panel = in.part(0xec), *const title = in.part(0xfc);
    in.move(0xfc, at_left ? Layout::width(panel) - Layout::width(title) : 0, Layout::height(panel) - Layout::height(title));
    static const uint16_t panels[3] = {0xe0, 0xe4, 0xec}, within[2] = {0xf0, 0xe8};
    for (uint32_t at : panels) in.move(at, x, 18.0f);
    for (uint32_t at : within) in.move(at, kept((Exact)x + 3.0f), 15.0f);
    if (void *const shown = in.part(0xdc)) own<void>(shown, 0xe4);
}
static const uint8_t layout_corner_original[] = {0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0xd4, 0x00, 0x00, 0x00, 0x84, 0xc0};
REWRITE("Window::Layout63ADA0", 0x63ada0, layout_corner_original, &layout_corner, &g_layout_corner);

// ---- Window::Layout7A4380(this) (0x7A4380): a page read from the top down, longer than its window: lines of names and values, the
// counts there are any of, then a text as tall as it needs -----------------------------------------------------------------------------
static volatile long g_layout_report;
static void __fastcall layout_report(Window *self) {
    g_layout_report++;
    const Layout in = {self};
    const float wide = kept(in.width()), bottom = kept(-in.height());
    Layout::sides(in.part(0x248), 0, 0, wide, bottom);
    in.fit(0x1d4, 8.0f, -18.0f);
    in.fit(0x1d8, 8.0f, -32.0f);
    static const uint16_t lines[7][2] = {{0x1dc, 0x1e0}, {0x1ec, 0x1f0}, {0x1e4, 0x1e8}, {0x1f4, 0x1f8}, {0x1fc, 0x200}, {0x204, 0x208}, {0x20c, 0x210}};
    for (int k = 0; k < 7; k++) {
        const float y = -67.0f - 14.0f * k;
        in.box(lines[k][0], 8.0f, y, 150.0f, 14.0f);
        in.box(lines[k][1], 168.0f, y, 100.0f, 13.0f);
    }
    float y = -151.0f;
    const auto there_are = [self](uint32_t at) { return (int32_t)self->at(at) > 0; };
    if (there_are(0x17c)) {
        y = -193.0f;
        in.show(0x214);
        in.fit(0x214, 8.0f, y);
    } else {
        in.hide(0x214);
    }
    for (int k = 0; k < 11; k++) {
        if (there_are(0x1a8 + 4 * k)) {
            y = kept((Exact)y - 14.0f);
            in.show(0x218 + 4 * k);
            in.fit(0x218 + 4 * k, 8.0f, y);
        } else {
            in.hide(0x218 + 4 * k);
        }
    }
    const float after = kept((Exact)y - 28.0f);
    y = kept((Exact)after - own<Exact, float>(in.part(0x244), 0x24, wide));
    in.fit(0x244, 8.0f, y);
    static const struct { uint16_t at; uint8_t how; } written[7] = {{0x1e0, 0}, {0x208, 1}, {0x210, 1}, {0x1f0, 0}, {0x1e8, 1}, {0x1f8, 1}, {0x200, 1}};
    for (const auto &w : written) call<void, Window *, uint32_t>(0x7a3f30, self, in.part(w.at), w.how);

    y = kept((Exact)y - 4.0f);
    const float end = bottom > y ? y : bottom;           // (at least as far down as the window goes)
    Layout::sides(in.part(0x248), 0, end, wide, 0);
    const Rect scrolled = {0, end, (float)((Exact)wide - 20.0f), 0};
    call<void, const Rect *>(0xbe7450, (uint8_t *)self + 0x154, &scrolled);
    call<void>(0x6a3e90, self);
}
static const uint8_t layout_report_original[] = {0x83, 0xec, 0x2c, 0x53, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("Window::Layout7A4380", 0x7a4380, layout_report_original, &layout_report, &g_layout_report);

// ---- Window::Layout5F4060(this) (0x5F4060): the toolbar down the side, its buttons closer together on a lower screen, with those the
// game's mode (9 and 10 are two editors) has no use for left out ----------------------------------------------------------------------------
static volatile long g_layout_toolbar;
static void __fastcall layout_toolbar(Window *self) {
    g_layout_toolbar++;
    const Layout in = {self};
    Layout::sides(self, 4.0f, 182.0f, 52.0f, 662.0f);
    float step = 40.0f;
    if (void *const screen = *(void **)0x13d0db8) {
        const int32_t tall = own<int32_t>(own<void *>(screen, 0xcc), 8);
        if (tall < 700) {
            Exact closer = (Exact)tall * (1.0f / 690) * 40.0f;
            if (tall < 500) closer = closer * 0.9f;
            step = closer < 25.0f ? 25.0f : kept(closer);
        }
    }
    const auto mode = [] { return *(const uint32_t *)(((uint8_t *(__cdecl *)())0x440fd0)() + 0x70); };
    const bool ten = mode() == 10, nine = mode() == 9;

    float y = 8.0f;
    const auto next = [&] { y = kept((Exact)step + y); };
    const auto place = [&](uint32_t at) { in.move(at, 8.0f, y); };
    const auto button = [&](uint32_t at, bool used) {
        if (used) {
            in.show(at);
            place(at);
            next();
        } else {
            in.hide(at);
        }
    };
    button(0x10c, ten || !nine);
    button(0xf4, true);
    button(0x12c, !ten && !nine);
    button(0x124, ten || !nine);
    button(0x11c, !ten && !nine);
    button(0x114, nine || !ten);
    Exact under = y;
    if (!ten && !nine) {
        in.show(0xfc);
        place(0xfc);
        under = (Exact)step + y;
    } else {
        in.hide(0xfc);
    }
    y = kept((Exact)step * 0.5f + under);
    place(0x138);                                        // (one of these two at a time)
    place(0x134);
    next();
    button(0x104, true);
    button(0xe8, true);
    in.show(0xec);
    place(0xec);
    call<void>(0x5551c0, in.part(0x110));
    call<void>(0x62e790, in.part(0xe4));
}
static const uint8_t layout_toolbar_original[] = {0x83, 0xec, 0x20, 0x53, 0x56, 0x8d, 0x44, 0x24, 0x18, 0x50, 0x8b, 0xf1, 0xc7, 0x44};
REWRITE("Window::Layout5F4060", 0x5f4060, layout_toolbar_original, &layout_toolbar, &g_layout_toolbar);

// ---- Window::LayoutA95240(this) (0xA95240): three rows, each control after the one before ------------------------------------------------
static volatile long g_layout_rows;
static void __fastcall layout_rows(Window *self) {
    g_layout_rows++;
    const Layout in = {self};
    call<void>(0x63aab0, self);
    const float full = kept(in.width() - 5.0f);
    const auto row = [&in](float y, const uint16_t *parts, int count) {
        in.move(parts[0], 20.0f, y);
        for (int k = 1; k < count; k++) in.move(parts[k], in.part(parts[k - 1])->right, y);
    };
    static const uint16_t first[4] = {0xfc, 0x100, 0x104, 0xe8}, second[3] = {0xf0, 0xf4, 0x118}, third[4] = {0x108, 0x10c, 0x110, 0x114};
    row(50.0f, first, 4);
    in.move(0xec, in.part(0xe8)->right, 60.0f);
    Window *const rest = in.part(0xec);                  // (to the end of the row)
    in.box(0xec, rest->left, rest->top, (Exact)full - in.part(0xe8)->right, Layout::height(rest));
    row(0, second, 3);
    in.move(0xf8, full - Layout::width(in.part(0xf8)), 0);
    row(35.0f, third, 4);
    in.box(0x11c, 20.0f, in.height() - 32.0f, (Exact)full - 20.0f, 32.0f);
}
static const uint8_t layout_rows_original[] = {0x83, 0xec, 0x14, 0x56, 0x8b, 0xf1, 0xe8, 0x65, 0x58, 0xba, 0xff, 0xd9, 0x86, 0x84};
REWRITE("Window::LayoutA95240", 0xa95240, layout_rows_original, &layout_rows, &g_layout_rows);

// ---- Window::Layout9BE000(this) (0x9BE000): the editor's view with buttons down its left and along its top, and a panel 256 wide
// beside it unless that is folded away (+0x148) --------------------------------------------------------------------------------------------
static volatile long g_layout_view;
static void __fastcall layout_view(Window *self) {
    g_layout_view++;
    const Layout in = {self};
    const volatile uint8_t &folded = *((const uint8_t *)self + 0x148);
    const float wide = kept(folded ? in.width() : in.width() - 256.0f);
    static const uint16_t buttons[5] = {0xf0, 0xf4, 0xf8, 0xfc, 0x100};
    in.box(0xf0, 0, in.height() - 40.0f, 40.0f, 40.0f);
    for (int k = 1; k < 5; k++) in.box(buttons[k], 0, (Exact)in.part(buttons[k - 1])->top - 40.0f, 40.0f, 40.0f);
    in.box(0xec, 40.0f, in.height() - 16.0f, (Exact)wide - 40.0f, 16.0f);
    const auto before = [&in](uint32_t at, float edge) { in.move(at, edge - Layout::width(in.part(at)), 0); };
    before(0x118, wide);
    before(0x114, in.part(0x118)->left);
    in.box(0x110, in.part(0xf8)->right, in.part(0x118)->bottom, (Exact)wide - Layout::width(in.part(0xf8)),
           in.height() - Layout::height(in.part(0xec)) - Layout::height(in.part(0x118)));
    const Window *const view = in.part(0x110);           // (and what is drawn in it, inside its edge)
    in.box(0x108, (Exact)view->left + 2.0f, (Exact)view->top + 2.0f, Layout::width(view) - 4.0f, Layout::height(view) - 4.0f);
    call<void>(0x9bc890, self);
    if (folded) {
        in.hide(0x10c);
    } else {
        call<void>(0x6afc20, in.part(0x10c));
        in.box(0x10c, wide, 0, 256.0f, 256.0f);
        call<void, uint32_t>(0x9af1b0, in.part(0x10c), self->at(0x13c));
        call<void>(0x9ac930, in.part(0x10c));
    }
    before(0x11c, in.part(0x114)->left);
    before(0x124, in.part(0x11c)->left);
    Layout::sides(in.part(0x120), 0, 0, in.part(0x124)->left, 16.0f);
}
static const uint8_t layout_view_original[] = {0x83, 0xec, 0x14, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x48, 0x01, 0x00, 0x00, 0xd9, 0x86};
REWRITE("Window::Layout9BE000", 0x9be000, layout_view_original, &layout_view, &g_layout_view);

// ---- Window::Layout45C780(this) (0x45C780): the window that changes the park's size: the land drawn 140 along its longer side, two
// buttons by each side of it, and its width and length inside its edges -------------------------------------------------------------------------
static volatile long g_layout_land;
static void __fastcall layout_land(Window *self) {
    g_layout_land++;
    const Layout in = {self};
    const float x = kept(in.width() * 0.5f), y = kept(in.height() * 0.5f);
    const auto land = [] {                                // (worked out again first, when it is out of date)
        uint8_t *const of = ((uint8_t *(__cdecl *)())0x40a090)();
        if (!(of[0x2c] & 1)) call<void>(0x800860, of);
        return of;
    };
    const uint8_t *const a = land();
    const uint8_t squares_down = field<uint8_t>(a, 0x54)[5];
    const uint8_t *const b = land();
    const Exact along = field<uint8_t>(b, 0x54)[4], down = squares_down;
    float wide = 140.0f;
    Exact tall = 140.0f;
    if (along > down) tall = down / along * 140.0f;
    else if (along < down) wide = kept(along / down * 140.0f);
    const Exact half_wide = (Exact)wide * 0.5f, half_tall = tall * 0.5f;
    const float half_x = kept(half_wide), half_y = kept(half_tall);
    const float left = kept(x - half_wide);
    const Exact top = y - half_tall;
    in.box(0x118, left, top, wide, tall);

    const Window *const button = in.part(0xec);
    const float bx = kept((Exact)x - kept(Layout::width(button) * 0.5f)), by = kept(y - Layout::height(button) * 0.5f);
    const float far_x = kept((Exact)half_x + 15.0f), far_y = kept((Exact)half_y + 15.0f);
    in.fit(0xd8, 5.0f, 170.0f);
    // two by the left side, two by the right, two under it and two over it; the later ones where those before were put
    const auto two = [&in](uint32_t first, Exact x1, Exact y1, Exact x2, Exact y2) {
        in.move(first, x1, y1);
        in.move(first + 4, x2, y2);
    };
    const Exact near_left = (Exact)bx - far_x, near_right = (Exact)far_x + bx, up = (Exact)by + 9.0f, under = (Exact)by - 9.0f;
    two(0xec, near_left, up, kept(near_left), under);
    two(0xf4, near_right, kept(up), kept(near_right), kept(under));
    const Exact below = (Exact)by - far_y, over = (Exact)far_y + by, before = (Exact)bx - 9.0f, after = (Exact)bx + 9.0f;
    two(0xfc, before, below, after, kept(below));
    two(0x104, kept(before), over, kept(after), kept(over));
    in.box(0xe4, (Exact)x - half_x + 5.0f, (Exact)y - 8.0f, 50.0f, 16.0f);
    in.box(0xe8, (Exact)x - 25.0f, (Exact)half_y + y - 5.0f - 16.0f, 50.0f, 16.0f);
}
static const uint8_t layout_land_original[] = {0x83, 0xec, 0x48, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x57, 0xd8};
REWRITE("Window::Layout45C780", 0x45c780, layout_land_original, &layout_land, &g_layout_land);

// ---- Window::Layout643030(this) (0x643030): a dialog's frame: its title, what it shows at the left, and its pages' tabs (one of them as
// wide as it needs, or all in a row) ------------------------------------------------------------------------------------------------------------
namespace {
struct Part {                            // (in a list that ends with one that has no next)
    Part *next;
    Part *before;
    Window *window;
};
}   // namespace
static volatile long g_layout_frame;
static void __fastcall layout_frame(Window *self) {
    g_layout_frame++;
    if (*((const uint8_t *)self + 0x152)) return;
    const Layout in = {self};
    {
        const Exact top = in.height() - 18.0f;
        const Rect bar = {0, (float)top, (float)in.width(), (float)(top + 18.0f)};
        call<void, const Rect *>(0x6afd40, in.part(0x110), &bar);
    }
    in.move(0x128, in.width() - 22.0f, in.height() - 16.0f);
    in.move(0x124, in.width() - 38.0f, in.height() - 16.0f);
    const Window *const icon = in.part(0x120);
    in.move(0x120, (46.0f - Layout::width(icon)) * 0.5f + 6.0f, (46.0f - Layout::height(icon)) * 0.5f + (in.height() - 62.0f));

    // the first of its parts shown, unless that is the button
    Window *shown = nullptr;
    float wide = 0, tall = 21.0f;
    for (const Part *p = field<Part>(self, 0x4c); p && p->next; p = p->next) {
        if (p->window == in.part(0x124)) break;
        if (!is_shown(p->window)) continue;
        shown = p->window;
        float room[4];
        const float *const s = Rows::size(shown, room);
        wide = s[0], tall = s[1];
        if (tall < 21.0f) tall = 21.0f;
        break;
    }
    const auto in_a_row = [self] { return self->at(0x94) >> 22 & 1; };
    float x = 8.0f;
    bool first = true;
    for (const Part *p = field<Part>(self, 0x64); p && p->next; p = p->next) {
        if (!p->window || !is_shown(p->window)) continue;
        Exact length = in.width() - 8.0f - 13.0f;
        if (in_a_row()) {
            float room[4];
            length = Rows::size(p->window, room)[0];
            const float &least = *(const float *)0x12f7efc;
            if (length < least) length = least;
            if (first) {
                const Exact with_shown = (Exact)wide + 80.0f;
                if (with_shown > length + 21.0f) length = (Exact)kept(with_shown) - 8.0f - 13.0f;
            }
        }
        if (first) wide = kept(length + 21.0f - 67.0f - 13.0f);
        const float down = first ? kept(in.height() - 13.0f - 3.0f - tall - 46.0f) : kept(in.height() - 13.0f - 23.0f);
        const float right = kept(length + x);
        Layout::sides(p->window, x, 13.0f, right, (Exact)down + 13.0f);
        x = kept((Exact)right + 5.0f);
        if (!in_a_row()) break;
        first = false;
    }
    const Exact under = in.height() - 39.0f - 3.0f;
    const float edge = kept((Exact)wide + 67.0f);
    Layout::sides(in.part(0x114), 67.0f, under, edge, under + *(const float *)0x1303914 + 3.0f);
    if (shown) {
        const Exact top = in.height() - 46.0f - tall;
        Layout::sides(shown, 67.0f, top, edge, tall + top);
    }
    Layout::sides(in.part(0x118), 0, 0, edge, in.height());
    Layout::sides(in.part(0x11c), edge, 0, in.width() - edge + edge, in.height());
}
static const uint8_t layout_frame_original[] = {0x83, 0xec, 0x34, 0x56, 0x8b, 0xf1, 0x8a, 0x86, 0x52, 0x01, 0x00, 0x00, 0x84, 0xc0};
REWRITE("Window::Layout643030", 0x643030, layout_frame_original, &layout_frame, &g_layout_frame);

// ---- Window::Layout9DB4C0(this) (0x9DB4C0): a page for saving something: its button, pale until there is a name to save under, and then
// lines of texts and boxes -------------------------------------------------------------------------------------------------------------------------
static volatile long g_layout_save;
static void __fastcall layout_save(Window *self) {
    g_layout_save++;
    const Layout in = {self};
    const auto put = [&in](uint32_t at, Exact left, Exact top, Exact wide, Exact tall) {
        Rows::put(in.part(at), in.part(0xe4), {(float)left, (float)top, (float)(wide + left), (float)(tall + top)});
    };
    const auto move = [&](uint32_t at, Exact left, Exact top) { put(at, left, top, Layout::width(in.part(at)), Layout::height(in.part(at))); };
    move(0x12c, 344.0f - Layout::width(in.part(0x12c)), 8.0f);
    move(0x128, (Exact)in.part(0x12c)->left - 8.0f - Layout::width(in.part(0x128)), 8.0f);
    put(0x134, 8.0f, 8.0f, (Exact)in.part(0x128)->left - 8.0f, 16.0f);

    const bool second_too = self->at(0x130) == 2;
    const auto written = [&in](uint32_t box) { return in.part(box)->at(0x278) != 0; };
    const bool ready = written(0xf0) && (!second_too || written(0x104));
    Window *const button = in.part(0x128);
    if (ready) button->at(0x94) &= ~0x400000u;
    else button->at(0x94) |= 0x400000;
    number(in.part(0x128), 0xc4) = ready ? 1.0f : 0.3f;

    float y = kept((Exact)in.part(0x128)->bottom + 2.0f);
    const auto down = [&y] { y = kept((Exact)y + 17.0f); };
    const auto wide_as = [&in](uint32_t at) { float room[4]; return Rows::size(in.part(at), room)[0]; };
    const auto box = [&](uint32_t at) { put(at, 8.0f, y, 344.0f, 15.0f); };
    put(0x120, 8.0f, y, (Exact)wide_as(0x120) * 1.3f, 15.0f);
    down();
    put(0x124, 8.0f, y, wide_as(0x124), 15.0f);
    put(0x110, (Exact)in.part(0x124)->right + 10.0f, y, 100.0f, 15.0f);
    down();
    put(0x11c, 8.0f, y, wide_as(0x11c), 15.0f);
    down();
    if (second_too) {
        box(0x104);
        down();
    } else {
        in.hide(0x104);
    }
    box(0xf0);
    y = kept((Exact)y + 17.0f + 8.0f);
    float room[4];
    const float *const s = Rows::size(in.part(0xec), room);
    put(0xec, 8.0f, y, s[0], s[1]);
    own<void, float>(self, 0xf0, 8.0f);
}
static const uint8_t layout_save_original[] = {0x83, 0xec, 0x2c, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x2c, 0x01, 0x00, 0x00, 0xd9, 0x81};
REWRITE("Window::Layout9DB4C0", 0x9db4c0, layout_save_original, &layout_save, &g_layout_save);

// ---- Graph::LayoutA47D30(this) (0xA47D30): a graph: its headings, everything drawn on it the size of the window, then each label where
// its branch and place in it say -------------------------------------------------------------------------------------------------------------------
namespace {
struct Point {
    float x, y;
};
struct Chart {
    Layout in;
    void label(uint32_t *held, uint32_t branch, uint32_t place, uint32_t how) const {
        Window *const self = in.self;
        Point room, at, size;
        const float scale = *call<const float *, Point *>(0xa452e0, self, &room);
        const float by = kept(call<Exact, uint32_t>(0xa45180, self, branch) * scale);
        call<void, float>(0x67a8a0, *(Window **)held, by);
        call<void, Point *, uint32_t, uint32_t, uint32_t>(0xa457a0, self, &at, branch, place, how);
        call<void, Point *, uint32_t, uint32_t>(0xa45700, self, &size, branch, how);
        Layout::box(*(Window **)held, at.x, at.y, size.x, size.y);
    }
    void label(uint32_t at, uint32_t place, uint32_t branch = 0, uint32_t how = 0) const { label(&in.self->at(at), branch, place, how); }
};
}   // namespace
static volatile long g_layout_chart;
static void __fastcall layout_chart(Window *self) {
    g_layout_chart++;
    const Layout in = {self};
    const Chart chart = {in};
    call<void>(0xa463a0, self);
    Point heading;
    call<void, Point *, float, float>(0xa45310, self, &heading, 400.0f, 100.0f);
    for (uint32_t k = 0; k < 5; k++) {
        const float gap = kept(call<Exact, uint32_t>(0xa45570, self, 0) * 1.15f);
        const float line = kept(call<Exact, uint32_t>(0xa45110, self, 0));
        const float column = kept(call<Exact, uint32_t, uint32_t>(0xa451d0, self, 0, k));
        Point at;
        call<void, Point *, float, float, float>(0xa45670, self, &at, column, line, gap);
        in.box(0x100 + 4 * k, at.x, at.y, heading.x, heading.y);
    }
    static const uint16_t drawn[7] = {0x340, 0x250, 0x314, 0x32c, 0x2b4, 0x230, 0x244};
    for (uint32_t at : drawn) in.whole(at);
    for (int32_t k = 0; k < (int32_t)self->at(0x22c); k++) Layout::sides(field<Window *>(self, 0x228)[k], 0, 0, in.width(), in.height());
    in.whole(0x35c);

    chart.label(0x254, 0);
    chart.label(0x2ac, 1);
    for (int32_t k = 0; k < (int32_t)self->at(0x240); k++) {
        chart.label(field<uint32_t>(self, 0x23c) + k, 0, k, 0);
        chart.label(field<uint32_t>(self, 0x248) + k, 0, k, 0);
    }
    static const struct { uint16_t at; uint8_t place; } labels[] = {
        {0x2b8, 0}, {0x310, 1}, {0x324, 0}, {0x318, 1}, {0x31c, 1}, {0x320, 2}, {0x328, 3}, {0x334, 0},
        {0x330, 1}, {0x338, 2}, {0x33c, 3}, {0x344, 0}, {0x348, 1}, {0x350, 2}};
    for (const auto &l : labels) chart.label(l.at, l.place);
    chart.label(0x358, 4, 4, 1);
    chart.label(0x354, 5, 4, 1);

    const bool covered = game(0x13428fc) == self->at(0x340);
    if (covered) in.hide(0x358);
    else in.show(0x358);
    *((uint8_t *)self + 0xfc) = covered;
    // the first two one over the other, where the first was
    const float top = in.part(0x254)->top;
    const Exact left = (Exact)in.part(0x254)->left + 60.0f;
    in.move(0x254, left, (Exact)top + 30.0f);
    in.move(0x2ac, kept(left), (Exact)top - 30.0f);
}
static const uint8_t layout_chart_original[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x83, 0xec, 0x70, 0x53, 0x55, 0x56, 0x57, 0x8b};
REWRITE("Graph::LayoutA47D30", 0xa47d30, layout_chart_original, &layout_chart, &g_layout_chart);
