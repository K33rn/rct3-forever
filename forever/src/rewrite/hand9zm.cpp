// Hand-written rewrites, batch 9zm: more panel layouts. Each from reading what the game's own does.
#include "rewrite.h"
#include "window_pages.h"
#include "streams.h"
#include <initializer_list>
#include <utility>

// ---- ChoicePanel::Lay(this) (0x6D0D60): a part 14 down, one 5 to its right as large as it shows, and, unless +0x104 says so, three below --------
// thiscall, no arguments. Laid out as its kind's base first (0x6D4690). +0xD4 at the left 14 down, keeping its size; +0xF4 5 to its right at its
// top, then made as large as it shows (its call +0x20) where it is. Unless +0x104's byte +0x54 is set: +0xF8 under +0xD4 at its left, +0xFC 2 to
// +0xF8's right and +0x100 10 to +0xFC's, at their tops, each keeping its size.
static volatile long g_choice_panels;
static void __fastcall choice_panel_lay(Window *self) {
    g_choice_panels++;
    call<void>(0x6d4690, self);
    const Layout in = {self};
    Window *const first = in.part(0xd4);
    Layout::sides(first, 0, 14, Layout::width(first), Layout::height(first) + 14.0f);
    in.move(0xf4, first->right + (Exact)5, first->top);
    in.fit(0xf4, in.part(0xf4)->left, in.part(0xf4)->top);
    if (((const uint8_t *)in.part(0x104))[0x54]) return;
    in.move(0xf8, first->left, first->bottom);
    in.move(0xfc, in.part(0xf8)->right + (Exact)2, in.part(0xf8)->top);
    in.move(0x100, in.part(0xfc)->right + (Exact)10, in.part(0xfc)->top);
}
static const uint8_t choice_panel_original[] = {0x83, 0xec, 0x20, 0x56, 0x8b, 0xf1, 0xe8, 0x25, 0x39, 0x00, 0x00, 0x8b, 0x8e};
REWRITE("ChoicePanel::Lay", 0x6d0d60, choice_panel_original, &choice_panel_lay, &g_choice_panels);

// ---- TopAndBelowPanel::Lay(this) (0x66A620): a top part 200 tall, a body below it, one part at the top's bottom and a box inside the top ---------
// thiscall, no arguments. The body +0xD8 across from 200 down to the bottom (the height less 200, and 200 again); the top +0xE4 across, 200 tall;
// +0xE8 at the left resting on the top's bottom edge from inside, keeping its size; +0xEC inside the top, 2 in all round (4 smaller, then 2 on).
static volatile long g_top_and_below_panels;
static void __fastcall top_and_below_panel_lay(Window *self) {
    g_top_and_below_panels++;
    const Layout in = {self};
    Layout::sides(in.part(0xd8), 0, 200, in.width(), (in.height() - 200) + 200);
    Window *const top = in.part(0xe4);
    Layout::sides(top, 0, 0, in.width(), 200);
    in.move(0xe8, 0, Layout::height(top) - Layout::height(in.part(0xe8)));
    Layout::sides(in.part(0xec), 2, 2, (Layout::width(top) - 4) + 2, (Layout::height(top) - 4) + 2);
}
static const uint8_t top_and_below_panel_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("TopAndBelowPanel::Lay", 0x66a620, top_and_below_panel_original, &top_and_below_panel_lay, &g_top_and_below_panels);

// ---- ColumnsFromRight::Lay(this) (0x996140): full-height columns from the right edge leftwards, one 24 wide at the left, and one filling between -
// thiscall, no arguments. Each the panel's height (kept as the game kept it, except the first's): +0x11C the rightmost 24, +0x12C 24 to its left,
// +0x128 60 to that one's left; +0x124 the leftmost 24; +0x120 from +0x124's right to +0x128's left.
static volatile long g_columns_from_right;
static void __fastcall columns_from_right_lay(Window *self) {
    g_columns_from_right++;
    const Layout in = {self};
    const Exact tall = in.height();
    const float high = kept(tall);
    const Exact rightmost = in.width() - 24;
    Layout::sides(in.part(0x11c), rightmost, 0, rightmost + 24, tall);
    const Exact next = in.part(0x11c)->left - (Exact)24;
    Layout::sides(in.part(0x12c), next, 0, next + 24, high);
    const Exact wide = in.part(0x12c)->left - (Exact)60;
    Layout::sides(in.part(0x128), wide, 0, wide + 60, high);
    Layout::sides(in.part(0x124), 0, 0, 24, high);
    const float from = in.part(0x124)->right;
    Layout::sides(in.part(0x120), from, 0, (in.part(0x128)->left - (Exact)from) + from, high);
}
static const uint8_t columns_from_right_original[] = {0x83, 0xec, 0x14, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x88, 0x00, 0x00, 0x00, 0x8b};
REWRITE("ColumnsFromRight::Lay", 0x996140, columns_from_right_original, &columns_from_right_lay, &g_columns_from_right);

// ---- ThreeAtTopRight::Lay(this) (0x6EABF0): three parts along the top at 36, 72 and 108 from the right edge, and a strip along the bottom --------
// thiscall, no arguments. +0xE0 36 from the right, +0xDC 72 and +0xD8 108, at the top, keeping their sizes; +0xE4 21 tall at the bottom, from
// the left to 108 short of the right edge.
static volatile long g_three_at_top_right;
static void __fastcall three_at_top_right_lay(Window *self) {
    g_three_at_top_right++;
    const Layout in = {self};
    in.move(0xe0, in.width() - 36, 0);
    in.move(0xdc, in.width() - 72, 0);
    in.move(0xd8, in.width() - 108, 0);
    const Exact low = in.height() - 21;
    Layout::sides(in.part(0xe4), 0, low, in.width() - 108, low + 21);
}
static const uint8_t three_at_top_right_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("ThreeAtTopRight::Lay", 0x6eabf0, three_at_top_right_original, &three_at_top_right_lay, &g_three_at_top_right);

// ---- IconStrip::Lay(this) (0x588FF0): a part made the panel's size where it is, and two 16 squares and a strip along the top -------------------
// thiscall, no arguments. +0x108 the panel's size where it is; +0x148 16 square at the top left, +0x14C the next 16 square, +0x150 from 32 to the
// right edge (the width less 32, and 32 again), 16 tall.
static volatile long g_icon_strips;
static void __fastcall icon_strip_lay(Window *self) {
    g_icon_strips++;
    const Layout in = {self};
    Window *const whole = in.part(0x108);
    Layout::box(whole, whole->left, whole->top, in.width(), in.height());
    Layout::sides(in.part(0x148), 0, 0, 16, 16);
    Layout::sides(in.part(0x14c), 16, 0, 32, 16);
    Layout::sides(in.part(0x150), 32, 0, (in.width() - 32) + 32, 16);
}
static const uint8_t icon_strip_original[] = {0x83, 0xec, 0x14, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("IconStrip::Lay", 0x588ff0, icon_strip_original, &icon_strip_lay, &g_icon_strips);

// ---- Two pictures centred (0x6ABA60, and 0x67EB20 after its kind's base): a picture part centred down the left, a second picture centred on the
// first, and a part filling the rest to the right ------------------------------------------------------------------------------------------------
// thiscall, no arguments. The panel's own room (+0x12C: left, top, right, bottom) set to nought to its width and height (kept as the game kept
// them). A picture part's picture size is at its picture (+0xCC, then +0xC) +8 (wide) and +0xC (tall). +0xF4 its picture's size at the left,
// centred down the panel (half the height less half the picture's height). +0xE8 its picture's size centred on +0xF4: from half of +0xF4's
// right and left together (kept as the game kept it) less the picture's width, and half of +0xF4's bottom and top together less the picture's
// height (kept as the game kept it; the bottom from that halved and kept again). +0xF0 from +0xF4's right to the panel's, all the way down.
static const float *picture_size(Window *w) { return (const float *)(*(uint8_t **)(*(uint8_t **)((uint8_t *)w + 0xcc) + 0xc) + 8); }
static void two_pictures_lay(Window *self) {
    const Layout in = {self};
    const float wide = kept(in.width()), tall = kept(in.height());
    *(Rect *)((uint8_t *)self + 0x12c) = {0, 0, wide, tall};
    Window *const first = in.part(0xf4);
    const float *const size = picture_size(first);
    const Exact down = tall * (Exact)0.5f - size[1] * (Exact)0.5f;
    Layout::sides(first, 0, down, size[0], size[1] + down);
    const float *const inner = picture_size(in.part(0xe8));
    const float across = kept(first->right + (Exact)first->left);
    const float height_left = kept((first->bottom + (Exact)first->top) - inner[1]);
    const Exact left = (across - (Exact)inner[0]) * 0.5f, top = height_left * (Exact)0.5f;
    Layout::sides(in.part(0xe8), left, top, left + inner[0], inner[1] + kept(top));
    const float from = first->right;
    Layout::sides(in.part(0xf0), from, 0, (wide - (Exact)from) + from, tall);
}
static volatile long g_two_pictures_panels;
static void __fastcall two_pictures_panel_lay(Window *self) {
    g_two_pictures_panels++;
    two_pictures_lay(self);
}
static const uint8_t two_pictures_panel_original[] = {0x83, 0xec, 0x20, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x33};
REWRITE("TwoPicturesPanel::Lay", 0x6aba60, two_pictures_panel_original, &two_pictures_panel_lay, &g_two_pictures_panels);
static volatile long g_based_two_pictures_panels;
static void __fastcall based_two_pictures_panel_lay(Window *self) {
    g_based_two_pictures_panels++;
    call<void>(0x67a960, self);
    two_pictures_lay(self);
}
static const uint8_t based_two_pictures_panel_original[] = {0x83, 0xec, 0x20, 0x56, 0x8b, 0xf1, 0xe8, 0x35, 0xbe, 0xff, 0xff, 0xd9, 0x86};
REWRITE("BasedTwoPicturesPanel::Lay", 0x67eb20, based_two_pictures_panel_original, &based_two_pictures_panel_lay, &g_based_two_pictures_panels);

// ---- TwoPairsBySize::Lay(this) (0x65D1D0): two parts near the top left, and two more measured back from the panel's own width -------------------
// thiscall, no arguments. +0xE4 at 4 across, 80 down and +0xE8 at 4 across, 60 down, keeping their sizes. With the panel's own size (its call
// +0x20): +0xF0 34 short of that width (kept as the game kept it) and +0xEC 34 short of that again, both 1 down, keeping their sizes.
static volatile long g_two_pairs_by_size;
static void __fastcall two_pairs_by_size_lay(Window *self) {
    g_two_pairs_by_size++;
    const Layout in = {self};
    in.move(0xe4, 4, 80);
    in.move(0xe8, 4, 60);
    float room[4];
    const float right = kept(Rows::size(self, room)[0] - (Exact)34);
    in.move(0xf0, right, 1);
    in.move(0xec, right - (Exact)34, 1);
}
static const uint8_t two_pairs_by_size_original[] = {0x83, 0xec, 0x20, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xe4, 0x00, 0x00, 0x00, 0xd9};
REWRITE("TwoPairsBySize::Lay", 0x65d1d0, two_pairs_by_size_original, &two_pairs_by_size_lay, &g_two_pairs_by_size);

// ---- FooterAndCorner::Lay(this) (0x659DE0): a footer 18 tall, a part as large as it is at the bottom right above it, one the panel's size -------
// thiscall, no arguments. +0xDC across the bottom, 18 tall. With the panel's width and height kept as the game kept them, and +0xE8's own size
// (its call +0x20): +0xE8 that size short of them, less 8 across (kept as the game kept it) and 2 down, keeping its size. +0xE0 the panel's size
// where it is.
static volatile long g_footer_and_corner;
static void __fastcall footer_and_corner_lay(Window *self) {
    g_footer_and_corner++;
    const Layout in = {self};
    const Exact low = in.height() - 18;
    Layout::sides(in.part(0xdc), 0, low, in.width(), low + 18);
    const float wide = kept(in.width()), tall = kept(in.height());
    float room[4];
    const float *const size = Rows::size(in.part(0xe8), room);
    in.move(0xe8, kept((wide - (Exact)size[0]) - 8), (tall - (Exact)size[1]) - 2);
    Window *const whole = in.part(0xe0);
    Layout::box(whole, whole->left, whole->top, in.width(), in.height());
}
static const uint8_t footer_and_corner_original[] = {0x83, 0xec, 0x28, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x88, 0x00, 0x00, 0x00, 0x8b};
REWRITE("FooterAndCorner::Lay", 0x659de0, footer_and_corner_original, &footer_and_corner_lay, &g_footer_and_corner);

// ---- ListAndShown::Lay(this) (0x6DB1E0): a list 10 to the right of +0xF4 as large as its list, and a part 10 to its right as large as it shows ---
// thiscall, no arguments. Laid out as its kind's base first (0x6D4870). +0x11C 10 to +0xF4's right, at +0xD4's top, keeping its size; then made
// as large as its list (its call +0xF4) where it is; then +0x120 10 to its right at its top, as large as it shows (its call +0x20).
static volatile long g_list_and_shown;
static void __fastcall list_and_shown_lay(Window *self) {
    g_list_and_shown++;
    call<void>(0x6d4870, self);
    const Layout in = {self};
    in.move(0x11c, in.part(0xf4)->right + (Exact)10, in.part(0xd4)->top);
    Window *const listed = in.part(0x11c);
    float room[4];
    const float *const size = Rows::list_size(listed, room);
    Layout::box(listed, listed->left, listed->top, size[0], size[1]);
    const float top = listed->top, right = listed->right;
    in.fit(0x120, kept(right + (Exact)10), top);
}
static const uint8_t list_and_shown_original[] = {0x83, 0xec, 0x24, 0x56, 0x8b, 0xf1, 0xe8, 0x85, 0x96, 0xff, 0xff, 0x8b, 0x86};
REWRITE("ListAndShown::Lay", 0x6db1e0, list_and_shown_original, &list_and_shown_lay, &g_list_and_shown);

// ---- SquareThenRest::Lay(this) (0x700060): a square the panel's height at the left, one part the panel's size and one the rest beside the square
// thiscall, no arguments. +0xDC square at the top left, as wide as the panel is tall; +0xD8 the panel's size; +0xE0 from the square's edge to the
// panel's right (the width less the height, and the height again), all the way down.
static volatile long g_square_then_rest;
static void __fastcall square_then_rest_lay(Window *self) {
    g_square_then_rest++;
    const Layout in = {self};
    Layout::sides(in.part(0xdc), 0, 0, in.height(), in.height());
    Layout::sides(in.part(0xd8), 0, 0, in.width(), in.height());
    Layout::sides(in.part(0xe0), in.height(), 0, (in.width() - in.height()) + in.height(), in.height());
}
static const uint8_t square_then_rest_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x88, 0x00, 0x00, 0x00, 0x8b};
REWRITE("SquareThenRest::Lay", 0x700060, square_then_rest_original, &square_then_rest_lay, &g_square_then_rest);

// ---- IconAndBar::Lay(this) (0x97C980): a 16 square at the top left, a bar 16 tall from it to the right edge, and a part the panel's size -------
// thiscall, no arguments. +0x100 16 square at the top left; +0xFC from 16 to the right edge (the width less 16, and 16 again), 16 tall; +0x104
// the panel's size where it is.
static volatile long g_icon_and_bars;
static void __fastcall icon_and_bar_lay(Window *self) {
    g_icon_and_bars++;
    const Layout in = {self};
    Layout::sides(in.part(0x100), 0, 0, 16, 16);
    Layout::sides(in.part(0xfc), 16, 0, (in.width() - 16) + 16, 16);
    Window *const whole = in.part(0x104);
    Layout::box(whole, whole->left, whole->top, in.width(), in.height());
}
static const uint8_t icon_and_bar_original[] = {0x83, 0xec, 0x14, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x00, 0x01, 0x00, 0x00, 0x8d};
REWRITE("IconAndBar::Lay", 0x97c980, icon_and_bar_original, &icon_and_bar_lay, &g_icon_and_bars);

// ---- TwoCornersAndBody::Lay(this) (0xA25F10): 90 by 30 at both top corners and the body below them, 5 short of the bottom ---------------------
// thiscall, no arguments. +0xE0 90 by 30 at the top left; +0xDC 90 by 30 at the top right; +0xE4 across from 30 down to 5 short of the bottom
// (the height less 30, less 5, and 30 again).
static volatile long g_two_corners_and_bodies;
static void __fastcall two_corners_and_body_lay(Window *self) {
    g_two_corners_and_bodies++;
    const Layout in = {self};
    Layout::sides(in.part(0xe0), 0, 0, 90, 30);
    const Exact right = in.width() - 90;
    Layout::sides(in.part(0xdc), right, 0, right + 90, 30);
    Layout::sides(in.part(0xe4), 0, 30, in.width(), ((in.height() - 30) - 5) + 30);
}
static const uint8_t two_corners_and_body_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xe0, 0x00, 0x00, 0x00, 0x8d};
REWRITE("TwoCornersAndBody::Lay", 0xa25f10, two_corners_and_body_original, &two_corners_and_body_lay, &g_two_corners_and_bodies);

// ---- ScaledTitles::Lay(this) (0xA463A0): two titles placed as if the panel were 1024 by 768 ---------------------------------------------------
// thiscall, no arguments. Each title says its text (0xBD14E0 into its +0xEC) and takes its two colours (+0xE4 and +0xE8) from a setting, then is
// placed in a 1024 by 768 picture of the panel (its width over 1024, its height over 768, each times so much): a quarter across and half the
// width wide; +0x168 (text 0x12FE854, colour 0x12F9570) 32 down and 24 tall, +0x16C (text 0x12FC490, colour 0x1302388) 16 down and 16 tall. The
// bottom from the top kept as the game kept it.
static void scaled_title(const Layout &in, uint32_t at, uint32_t text, uint32_t colour, float down, float tall) {
    Window *const title = in.part(at);
    call<void, uint32_t>(0xbd14e0, (uint8_t *)title + 0xec, text);
    const uint32_t shade = game(colour);
    title->at(0xe4) = shade, title->at(0xe8) = shade;
    const Exact across = in.width() * (Exact)0.0009765625f, high = in.height() * (Exact)0.00130208337f;
    const Exact top = high * down;
    Layout::sides(title, across * 256, top, across * 256 + across * 512, high * tall + kept(top));
}
static volatile long g_scaled_titles;
static void __fastcall scaled_titles_lay(Window *self) {
    g_scaled_titles++;
    const Layout in = {self};
    scaled_title(in, 0x168, 0x12fe854, 0x12f9570, 32, 24);
    scaled_title(in, 0x16c, 0x12fc490, 0x1302388, 16, 16);
}
static const uint8_t scaled_titles_original[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0x68, 0x01, 0x00, 0x00, 0x68};
REWRITE("ScaledTitles::Lay", 0xa463a0, scaled_titles_original, &scaled_titles_lay, &g_scaled_titles);

// ---- ScrollBar::PlaceThumb(this) (0x6A4820): where the scroll bar's moving part sits, for the value it shows -----------------------------------
// thiscall, no arguments. The value is at the pointer +0xDC, from +0xE0, over a span of +0xE4 less the page +0xE8. With f one less the value's
// part of the span plus the span, over the span (kept as the game kept it), and the room between the two buttons (each as long as the bar is
// across): the moving part as long as the page's share of that room, f of the way along what room is left, past the first button. Its sides
// (+0xF0) are set and it (+0x10C) is placed there. Upright (+0x94 bit 0x400000): across the bar, the length kept as the game kept it and the
// bottom from the top kept so; else down the bar, the height kept as the game kept it.
static volatile long g_scroll_thumbs;
static void __fastcall scroll_bar_place_thumb(Window *self) {
    g_scroll_thumbs++;
    const Exact wide = Layout::width(self);
    const float tall = kept(Layout::height(self));
    const float *const values = (const float *)((uint8_t *)self + 0xe0);
    const Exact span = values[1] - (Exact)values[2];
    const float f = kept(1.0f - ((*(const float *)(uintptr_t)self->at(0xdc) - (Exact)values[0]) + span) / span);
    Rect *const thumb = (Rect *)((uint8_t *)self + 0xf0);
    if (self->at(0x94) & 0x400000) {
        thumb->left = 0;
        const Exact room = tall - (wide + wide);
        const float length = kept(values[2] / (Exact)values[1] * room);
        const Exact top = (room - length) * f + wide;
        thumb->top = (float)top, thumb->right = (float)wide;
        thumb->bottom = (float)(kept(top) + (Exact)length);
    } else {
        thumb->top = 0, thumb->bottom = tall;
        const Exact room = wide - ((Exact)tall + tall);
        const Exact length = values[2] / (Exact)values[1] * room;
        const Exact left = (room - length) * f + tall;
        thumb->left = (float)left, thumb->right = (float)(left + length);
    }
    call<void, const Rect *>(0x6afaf0, *(Window **)((uint8_t *)self + 0x10c), thumb);
}
static const uint8_t scroll_bar_place_thumb_original[] = {0x83, 0xec, 0x0c, 0xd9, 0x81, 0x84, 0x00, 0x00, 0x00, 0x8b, 0x81, 0xdc, 0x00};
REWRITE("ScrollBar::PlaceThumb", 0x6a4820, scroll_bar_place_thumb_original, &scroll_bar_place_thumb, &g_scroll_thumbs);

// ---- ScrollBar::Lay(this) (0x6A4B40): the scroll bar's two buttons square at its ends, the track between them, then its moving part -------------
// thiscall, no arguments. With its width and height kept as the game kept them: upright (+0x94 bit 0x400000), +0x104 square at the bottom and
// +0x108 at the top, the track +0x110 between; else +0x104 square at the right and +0x108 at the left, and the track from the left button's edge
// two less the height short of the width on (as the game had it). Then its moving part placed (0x6A4820).
static volatile long g_scroll_bar_lays;
static void __fastcall scroll_bar_lay(Window *self) {
    g_scroll_bar_lays++;
    const Layout in = {self};
    const float wide = kept(in.width());
    const Exact tall_exact = in.height();
    const float tall = kept(tall_exact);
    if (self->at(0x94) & 0x400000) {
        const Exact top = tall_exact - wide;
        Layout::sides(in.part(0x104), 0, top, wide, top + wide);
        Layout::sides(in.part(0x108), 0, 0, wide, wide);
        Layout::sides(in.part(0x110), 0, wide, wide, (tall - ((Exact)wide + wide)) + wide);
    } else {
        const Exact left = wide - tall_exact;
        Layout::sides(in.part(0x104), left, 0, left + tall_exact, tall_exact);
        Layout::sides(in.part(0x108), 0, 0, tall, tall);
        Layout::sides(in.part(0x110), tall, 0, (wide - (2.0f - (Exact)tall)) + tall, tall);
    }
    call<void>(0x6a4820, self);
}
static const uint8_t scroll_bar_lay_original[] = {0x83, 0xec, 0x18, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("ScrollBar::Lay", 0x6a4b40, scroll_bar_lay_original, &scroll_bar_lay, &g_scroll_bar_lays);

// ---- ThreeRowsOfThree::Lay(this) (0xA2D3D0): a 16 square, a bar to 288 short of the right, then three rows of three parts in a line after it -----
// thiscall, no arguments. +0xF8 16 square at the top left; +0xFC from 16 to 288 short of the right edge (less 16, and 16 again), 16 tall. Then
// along the top from the bar's right, 16 tall, for each of the three rows in the list at +0xF4: its +8 64 wide, its +0xC and +0x10 16 wide each
// (each next left kept as the game kept it).
static volatile long g_three_rows_of_three;
static void __fastcall three_rows_of_three_lay(Window *self) {
    g_three_rows_of_three++;
    const Layout in = {self};
    Layout::sides(in.part(0xf8), 0, 0, 16, 16);
    Layout::sides(in.part(0xfc), 16, 0, ((in.width() - 288) - 16) + 16, 16);
    float x = in.part(0xfc)->right;
    uint8_t **const rows = *(uint8_t ***)((uint8_t *)self + 0xf4);
    for (int row = 0; row < 3; row++)
        for (const auto &[at, wide] : {std::pair<uint32_t, float>{8, 64}, {0xc, 16}, {0x10, 16}}) {
            Layout::sides(*(Window **)(rows[row] + at), x, 0, x + (Exact)wide, 16);
            x = kept(x + (Exact)wide);
        }
}
static const uint8_t three_rows_of_three_original[] = {0x83, 0xec, 0x34, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x8f, 0xf8, 0x00, 0x00, 0x00};
REWRITE("ThreeRowsOfThree::Lay", 0xa2d3d0, three_rows_of_three_original, &three_rows_of_three_lay, &g_three_rows_of_three);

// ---- ListUnderColumns::Lay(this) (0x770370): a list at the bottom right, a frame, two columns above it and a strip along the top --------------
// thiscall, no arguments. With the panel's width and height kept as the game kept them and the list +0xFC's size (its call +0xF4, asked twice: the
// width from the first, the height from the second): t is the height less 20, 6, the list's height, 4 and 4. The panel's +0x138 and +0x13C are
// 16 (42 when +0xF8 is 1) and 2. The right column's width is the list's, but at least 250; the left column the rest, less 4. The panel's
// columns (+0x140: nought, the left column's width twice, the right column's width) are kept. The list at the right, 4 + 20 below t; the frame
// +0x12C 2 in all round to t; the left column +0x124 and the right one +0x128 6 below t, 20 tall; the strip +0x150 across the top down to t.
// Each kept as the game kept it.
static volatile long g_lists_under_columns;
static void __fastcall list_under_columns_lay(Window *self) {
    g_lists_under_columns++;
    const Layout in = {self};
    const float wide = kept(in.width()), tall = kept(in.height());
    Window *const list = in.part(0xfc);
    float room[4];
    const float list_wide = Rows::list_size(list, room)[0];
    const float list_tall = Rows::list_size(list, room)[1];
    const Exact t = ((((tall - (Exact)20) - 6) - list_tall) - 4) - 4;
    const float frame_bottom = kept(t), list_left = kept(wide - (Exact)list_wide), columns_top = kept(6 + t), list_top = kept((t + 20) + 4);
    float *const looks = (float *)((uint8_t *)self + 0x138);
    looks[0] = 16, looks[1] = 2;
    if (self->at(0xf8) == 1) looks[0] = 42;
    const float right_wide = !(250.0f >= list_wide) ? list_wide : 250.0f;
    const Exact left_wide = (wide - (Exact)right_wide) - 4;
    float *const columns = (float *)((uint8_t *)self + 0x140);
    columns[3] = right_wide, columns[1] = (float)left_wide, columns[2] = (float)left_wide, columns[0] = 0;
    Layout::sides(list, list_left, list_top, list_left + (Exact)list_wide, list_top + (Exact)list_tall);
    Layout::sides(in.part(0x12c), 2, 2, (wide - (Exact)4) + 2, (frame_bottom - (Exact)4) + 2);
    const float columns_bottom = kept(columns_top + (Exact)20);
    Layout::sides(in.part(0x124), columns[0], columns_top, columns[0] + (Exact)kept(left_wide), columns_top + (Exact)20);
    Layout::sides(in.part(0x128), columns[2], columns_top, columns[2] + (Exact)right_wide, columns_bottom);
    Layout::sides(in.part(0x150), 0, 0, wide, frame_bottom);
}
static const uint8_t list_under_columns_original[] = {0x83, 0xec, 0x40, 0x56, 0x8b, 0xf1, 0xd9, 0x86, 0x84, 0x00, 0x00, 0x00, 0x8b};
REWRITE("ListUnderColumns::Lay", 0x770370, list_under_columns_original, &list_under_columns_lay, &g_lists_under_columns);

// ---- RowsInScroller::Lay(this) (0xA2D640): a heading and two 16 squares along the top, a scrolled area below, and its rows stacked upwards -------
// thiscall, no arguments. +0xFC at 20 across, as large as it shows (its call +0x20); +0x108 and +0x10C 16 squares, each 4 past the one before; the scrolled area +0x104 from 16 across and 3 below +0xFC (kept so) to the bottom right (the width less
// 16, and 16 again; the height less +0xFC's bottom and 3, and its top again). Then, across 18 less than the area is wide (kept as the game kept
// it): +0xD4 from 16 above nought down to nought, and each of the +0xDC rows (+0xD8) 16 tall, one above the other going up; and the area scrolls
// over nought across to that, from above the last row down to nought.
static volatile long g_rows_in_scrollers;
static void __fastcall rows_in_scroller_lay(Window *self) {
    g_rows_in_scrollers++;
    const Layout in = {self};
    Window *const heading = in.part(0xfc);
    float room[4];
    const float *const size = Rows::size(heading, room);
    const float heading_tall = size[1];
    Layout::sides(heading, 20, 0, size[0] + (Exact)20, heading_tall);
    Window *before = heading;
    for (uint32_t at : {0x108u, 0x10cu}) {
        const Exact left = before->right + (Exact)4;
        Layout::sides(in.part(at), left, 0, left + 16, 16);
        before = in.part(at);
    }
    Window *const area = in.part(0x104);
    const Exact top = heading->bottom + (Exact)3;
    Layout::sides(area, 16, top, (in.width() - 16) + 16, ((in.height() - heading->bottom) - 3) + top);
    const Exact across = (area->right - (Exact)area->left) - 18;
    const float wide = kept(across);
    float y = -16;
    Layout::sides(in.part(0xd4), 0, -16, across, 0);
    Window **const rows = *(Window ***)((uint8_t *)self + 0xd8);
    for (int32_t row = 0; row < (int32_t)self->at(0xdc); row++) {
        y = kept(y - (Exact)16);
        Layout::sides(rows[row], 0, y, wide, y + (Exact)16);
    }
    scrolls_over(area, 0, y, wide, 0);
}
static const uint8_t rows_in_scroller_original[] = {0x83, 0xec, 0x1c, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xfc, 0x00, 0x00, 0x00, 0x8b};
REWRITE("RowsInScroller::Lay", 0xa2d640, rows_in_scroller_original, &rows_in_scroller_lay, &g_rows_in_scrollers);

// ---- TitledPanel::Lay(this) (0x6D4690): the base of several panels: a title 18 down, then, if +0xF0 says so, four parts along the top -----------
// thiscall, no arguments. +0xD4 at the left 18 down, keeping its size. Only when +0xF0's call +0x60 answers yes: +0xE0 at the top left and +0xDC
// at its right and top; +0xEC at the top right and +0xE4 at its left, each keeping its size; and +0xEC is then shown (0x6AFC20) if +0xE4's flags
// (+0x140) share a bit with what its +0x13C points at, else hidden.
static volatile long g_titled_panels;
static void __fastcall titled_panel_lay(Window *self) {
    g_titled_panels++;
    const Layout in = {self};
    in.move(0xd4, 0, 18);
    if (!own<uint8_t>(in.part(0xf0), 0x60)) return;
    in.move(0xe0, 0, 0);
    in.move(0xdc, in.part(0xe0)->right, in.part(0xe0)->top);
    in.move(0xec, in.width() - Layout::width(in.part(0xec)), 0);
    in.move(0xe4, in.part(0xec)->left - Layout::width(in.part(0xe4)), 0);
    Window *const flags = in.part(0xe4);
    if (flags->at(0x140) & *(const uint32_t *)(uintptr_t)flags->at(0x13c)) call<void>(0x6afc20, in.part(0xec));
    else Layout::hide(in.part(0xec));
}
static const uint8_t titled_panel_original[] = {0x83, 0xec, 0x10, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xd4, 0x00, 0x00, 0x00, 0xd9};
REWRITE("TitledPanel::Lay", 0x6d4690, titled_panel_original, &titled_panel_lay, &g_titled_panels);

// ---- SkyLayers::Destruct(this) (0x9E49F0): the sky's layers (sky sphere, stars, the milky way, clouds, mountains ...) undone -------------------
// thiscall, no arguments; the destructor of what 0x9E51D0 makes. Its own vtables back (+0, +4, +0x40, +0x48); the two things it owns ended and
// freed (+0x158 by 0xCEFF10, +0x3E0 by 0x6A3BF0), and its two buffers (+0x430, +0x410); while the files are held, both of its stream's sources
// (+0x58) given an empty stream; nothing kept at 0x1341864. Then its parts are undone from the last: the member at +0x440 (its +4, and its
// vtable back), its 27 names, its stream, the listener (+0x48), the part at +0x40 and what it is made from (0x800940).
// while the files are held, both of a stream's sources given an empty stream (what a destructor does with the stream it reads from)
static void sources_emptied(uint8_t *stream) {
    InputStream &in = *(InputStream *)stream;
    hold_files();
    in.reads(Stream(), 0);
    in.reads(Stream(), 1);
    let_files_go();
}
static volatile long g_sky_layers_undone;
static uint32_t __fastcall sky_layers_destruct(Window *self) {
    g_sky_layers_undone++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf85c90, self->at(4) = 0xf85c8c, self->at(0x40) = 0xf85c84, self->at(0x48) = 0xf85c80;
    typedef void(__cdecl * Free)(void *);
    for (const auto &[owned, ends] : {std::pair<uint32_t, uint32_t>{0x158, 0xceff10}, {0x3e0, 0x6a3bf0}})
        if (void *const thing = *(void **)(at + owned)) call<void>(ends, thing), ((Free)0xbce000)(thing);
    ((Free)0xbce010)(*(void **)(at + 0x430));
    ((Free)0xbce000)(*(void **)(at + 0x410));
    sources_emptied(at + 0x58);
    *(volatile uint32_t *)0x1341864 = 0;
    uint8_t *const member = at + 0x440;
    call<void>(0xcd2b50, member ? member + 4 : nullptr);
    *(uint32_t *)member = 0xf2694c;
    for (uint32_t name : {0x384u, 0x368u, 0x34cu, 0x330u, 0x314u, 0x2f8u, 0x2dcu, 0x2c0u, 0x2a4u, 0x288u, 0x26cu, 0x250u, 0x234u, 0x218u, 0x1fcu, 0x1e0u,
                          0x1c4u, 0x198u, 0x178u, 0x15cu, 0x13cu, 0x120u, 0x104u, 0xe4u, 0xc8u, 0xacu, 0x90u})
        call<void>(0xbd1880, at + name);
    call<void>(0xbd99e0, at + 0x58);
    call<void>(0x440ed0, at + 0x48);
    call<void>(0xcd2b50, at + 0x40);
    return call<uint32_t>(0x800940, self);
}
static const uint8_t sky_layers_destruct_original[] = {0x6a, 0xff, 0x68, 0x91, 0x67, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SkyLayers::Destruct", 0x9e49f0, sky_layers_destruct_original, &sky_layers_destruct, &g_sky_layers_undone);

// ---- WeatherLayers::Destruct(this) (0x92E240): a smaller cousin of the sky's destructor -----------------------------------------------------
// thiscall, no arguments. Its own vtables back (+0, +4, +0x40, +0x48, +0x4C); both of its stream's sources (+0x74) given an empty stream; if it is
// the one kept at 0x133A1D8, none is kept there. Then its parts are undone from the last: its 8 names, its stream, the listener (+0x4C), the
// part at +0x40 and what it is made from (0x800940).
static volatile long g_weather_layers_undone;
static uint32_t __fastcall weather_layers_destruct(Window *self) {
    g_weather_layers_undone++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf7dca4, self->at(4) = 0xf7dca0, self->at(0x40) = 0xf7dc98, self->at(0x48) = 0xf7dc88, self->at(0x4c) = 0xf7dc74;
    sources_emptied(at + 0x74);
    if ((uintptr_t)self == game(0x133a1d8)) *(volatile uint32_t *)0x133a1d8 = 0;
    for (uint32_t name : {0x170u, 0x154u, 0x138u, 0x11cu, 0x100u, 0xe4u, 0xc8u, 0xacu}) call<void>(0xbd1880, at + name);
    call<void>(0xbd99e0, at + 0x74);
    call<void>(0x946f80, at + 0x4c);
    call<void>(0xcd2b50, at + 0x40);
    return call<uint32_t>(0x800940, self);
}
static const uint8_t weather_layers_destruct_original[] = {0x6a, 0xff, 0x68, 0x41, 0xa4, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("WeatherLayers::Destruct", 0x92e240, weather_layers_destruct_original, &weather_layers_destruct, &g_weather_layers_undone);

// ---- GuestMix::Construct(this, scope, a, b) (0x771670): how the park's guests are made up, read by name from the game's settings ----------------
// thiscall, ret 0xC, gives this. Made as a managed object (0x800A80) in its scope (the kind's own at 0x130656C when none is given), its vtables
// set and its byte +0xB0 set. Its kind is described (its call +4) unless that was done; when no scope was given, it is done from now on. Then
// each of 17 numbers is looked up by name in the settings (0x1303CFC: 0x5A36F0 makes the reference, 0x771570 reports it when missing) and what
// it refers to kept: the shares of children, teenagers, adults ... and the chances of leaders and day trips. It is the one kept at 0x1306568.
static volatile long g_guest_mixes;
static Window *__fastcall guest_mix_construct(Window *self, void *, uint8_t *scope, uint32_t a, uint32_t b) {
    g_guest_mixes++;
    call<void, uint32_t, uint32_t, uint32_t>(0x800a80, self, scope ? (uint32_t)(uintptr_t)scope : game(0x130656c), a, b);
    self->at(0) = 0xf6d150, self->at(4) = 0xf6d14c;
    ((uint8_t *)self)[0xb0] = 1;
    uint8_t *const kind = scope ? scope : (uint8_t *)(uintptr_t)game(0x130656c);
    if (!kind[4]) own<void>(kind, 4);
    if (!scope) ((uint8_t *)(uintptr_t)game(0x130656c))[4] = 1;
    static const uint32_t numbers[17][2] = {{0xf6d2ec, 0x40}, {0xf6d2d4, 0x44}, {0xf6d2bc, 0x48}, {0xf6d2a4, 0x4c}, {0xf6d290, 0x50}, {0xf6d278, 0x54},
                                            {0xf6d260, 0x64}, {0xf6d240, 0x68}, {0xf6d220, 0x6c}, {0xf6d208, 0x70}, {0xf6d1f4, 0x74}, {0xf6d1dc, 0x78},
                                            {0xf6d1c4, 0x7c}, {0xf6d1ac, 0x80}, {0xf6d194, 0x84}, {0xf6d180, 0x88}, {0xf6d16c, 0x8c}};
    for (const auto &number : numbers) {
        alignas(4) uint8_t reference[0x1c];
        uint8_t *made = call<uint8_t *, uint32_t, uint32_t, uint32_t>(0x5a36f0, reference, number[0], 0x1303cfc, 1);
        call<void>(0x771570, &made);
        self->at(number[1]) = *(uint32_t *)(made + 8);
        call<void>(0xbd1880, reference);
    }
    *(volatile uint32_t *)0x1306568 = (uint32_t)(uintptr_t)self;
    return self;
}
static const uint8_t guest_mix_construct_original[] = {0x6a, 0xff, 0x68, 0x10, 0x15, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GuestMix::Construct", 0x771670, guest_mix_construct_original, &guest_mix_construct, &g_guest_mixes);
