// A window that tells of one thing chosen, with an answer to be given to it or not: everything laid out from the top down again.
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzzg;

const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }
struct Sides { float left, top, right, bottom; };
struct Size { float wide, high; };
struct Control {
    uint32_t calls;
    uint8_t unknown[0x78];
    Sides sides;
    uint8_t unknown_two[8];
    uint32_t flags;
    template <class T = uint32_t> T &in(uint32_t at) { return *(T *)((uint8_t *)this + at); }
    Exact wide() const { return (Exact)sides.right - sides.left; }
    Exact high() const { return (Exact)sides.bottom - sides.top; }
    bool is_on() const { return flags >> 5 & 1; }
};
static_assert(__builtin_offsetof(Control, sides) == 0x7c && __builtin_offsetof(Control, flags) == 0x94);

// ---- 0x6ce2c0 ----------------------------------------------------------------------------------------------------------------------------------------------------
struct Row {   // one of what is told: a line over it, its value, its name, more lines of words, and a picture
    Control *line, *value, *name, *more[16], *picture;
};
static_assert(sizeof(Row) == 0x50 && __builtin_offsetof(Row, picture) == 0x4c);
enum Shown : uint32_t { WITH_BOTH = 0, WITH_ANSWER = 1 };
struct Page : Control {
    uint8_t unknown_three[0x44];
    uint32_t shown;      // +0xdc
    Row *rows;
    int32_t many;
    uint32_t unknown_four;
    uint8_t *told;       // +0xec: what is shown
    Control *close, *second_picture, *first_picture;
    Control *first_number, *second_number, *answer_picture;   // +0xfc
    Control *title, *text, *between, *answer, *yes, *no, *neither;   // +0x108
};
static_assert(__builtin_offsetof(Page, shown) == 0xdc && __builtin_offsetof(Page, told) == 0xec && __builtin_offsetof(Page, title) == 0x108 && __builtin_offsetof(Page, neither) == 0x120);

void put(Control *it, Page *on, const Sides &where, uint32_t how = 6) { tell(0x6b1640, it, how, on, &where); }
void resized(Control *it, const Sides &to) { tell(0x6afaf0, it, &to); }
void hidden(Control *it) { of(0x6b0990, it); }
const Size &size_of(Control *it, Size &room) { return *ask<const Size *>(it, 0x20, &room); }
void words_become(Control *it, const Text &to) { text_shared(it->in<Block>(0x114), to.block); }
void put_number(Text &text, int32_t number) {   // (where a # is)
    const Text mark(wide_text(words(0xf28e58)));
    Text said;
    const Block *const its = numbered(&said.block, number);
    ((void(__fastcall *)(Block *, const Block *, const Block *))0xcd23a0)(&text.block, &mark.block, its);
}
Block price_form() { return wide_or_none(at<const uint16_t *>(0x1302334)); }
Sides with_corner(Exact left, Exact top, Exact wide, Exact high) { return {kept(left), kept(top), kept(wide + left), kept(high + top)}; }

void rows_laid(Page *page, float &y, float wide) {
    for (int32_t i = 0; i < page->many; i++) {
        const auto row = [&]() -> Row & { return page->rows[i]; };
        if (i > 0) {
            const Control *const line = row().line;
            y = kept(y - line->high());
            resized(row().line, {1, y, kept(line->wide() + 1), kept(line->high() + y)});
        }
        const auto line_of_words = [&](Control *it, float over) {
            y = kept((Exact)y - over - it->high());
            resized(it, {10, y, kept(it->wide() + 10), kept(it->high() + y)});
        };
        const auto at_the_right = [&](Control *it, Exact top, float from_side) {
            const Exact left = wide - it->wide() - from_side;
            const float high = kept(it->high());
            resized(it, with_corner(left, top, it->wide(), high));
        };
        line_of_words(row().name, 3);
        at_the_right(row().value, (Exact)y + 2, 6);
        if (Control *const picture = row().picture) at_the_right(picture, y - picture->high() * 0.5f + 3, 18);
        for (int k = 0; k < 16; k++)
            if (Control *const more = row().more[k]) line_of_words(more, 0);
    }
}
// with an answer to it: three buttons side by side, and what the one pressed says
void answer_laid(Page *page, float &y, float wide) {
    y = kept((Exact)y - 16);
    Size room;
    const Size &picture = size_of(page->answer_picture, room);
    put(page->answer_picture, page, {0, y, picture.wide, kept((Exact)picture.high + y)});
    y = kept((Exact)y - 16 - 24);
    const auto button = [&](Control *it, Exact left) { put(it, page, {kept(left), y, kept(it->wide() + left), kept(it->high() + y)}); };
    button(page->yes, (Exact)wide * 0.75f);
    button(page->no, (Exact)page->yes->sides.right + 5);
    button(page->neither, (Exact)page->no->sides.right + 5);
    if (page->yes->is_on()) {
        const GameTextRef found(words(0xf337e4));
        const Text said(words_of(found));
        words_become(page->answer, said);
    } else if (page->no->is_on()) {
        const GameTextRef found(words(0xf337e0));
        const Text said(words_of(found));
        tell(0x41bea0, page->answer, &said.block);
    } else if (page->neither->is_on()) {
        const Text said(wide_or_none(at<const uint16_t *>(0x13043e8)));
        tell(0x41bea0, page->answer, &said.block);
    } else tell(0x4d7e70, page->answer, words(0xf264ad));
    put(page->answer, page, {0, y, kept((Exact)page->yes->sides.left - 10), kept((Exact)y + 30)});
}
void __fastcall page_laid(Page *page) {
    const float wide = kept(page->wide());
    Size room = {0, kept(page->high())};
    tell(0x6acd70, page, &room);
    const float inner = kept((Exact)wide - 2 + 2);
    put(page->close, page, {2, -16, inner, kept((Exact)size_of(page->close, room).high - 16)});
    if (!page->told) {
        hidden(page->title);
        hidden(page->text);
        return;
    }
    {
        Text title;
        tell(0x41bea0, page->title, tell<const Block *>(0x6c5d50, page->told, &title.block));
    }
    {
        Text text;
        tell(0x41bea0, page->text, tell<const Block *>(0x6cd750, page, &text.block));
    }
    tell(0xbd14e0, &page->title->in(0xec), 0x12fe854u);
    const uint32_t colour = at(0x12f9570);
    page->title->in(0xe8) = colour, page->title->in(0xe4) = colour;
    put(page->title, page, {2, -61, inner, -31});

    const float text_wide = kept((Exact)wide - 3);
    const float text_high = kept(ask<Exact>(page->text, 0x24, text_wide));
    page->text->in<float>(0x108) = 4;
    float y = kept(-66.0f - (Exact)text_high);
    page->text->in<float>(0x10c) = 4;
    tell(0x6b0230, page->text, 0x12fd300u, 0u);
    put(page->text, page, {2, y, kept((Exact)text_wide + 2), kept((Exact)text_high + y)});
    y = kept((Exact)y - 10);
    const Exact between = of<Exact>(0x6cc710, page);
    if (between > 0) {
        const Exact top = y - (between + 1);
        put(page->between, page, {1, kept(top), kept((Exact)wide - 1 + 1), kept(top + between + 1)}, 7);
    } else hidden(page->between);
    y = kept((Exact)y - 1);
    rows_laid(page, y, wide);

    Control *const first = page->first_picture;
    y = kept((Exact)y - 1 - 30);
    const float first_wide = kept(ask<Exact>(first, 0x28, 0u)), second_wide = kept(ask<Exact>(page->second_picture, 0x28, 0u));
    const float widest = first_wide >= second_wide ? first_wide : second_wide, after = kept((Exact)widest + 10);
    const auto picture_put = [&](Control *const &it) {
        const Size &its = size_of(it, room);
        put(it, page, {0, y, its.wide, kept((Exact)its.high + y)});
    };
    const auto number_put = [&](Control *const &it) {
        const Size &its = size_of(it, room);
        put(it, page, {after, y, kept((Exact)its.wide + after), kept((Exact)its.high + y)});
    };
    picture_put(page->second_picture);
    Text one(price_form());
    put_number(one, *(const int32_t *)(page->told + 0x68));
    words_become(page->first_number, one);
    number_put(page->first_number);
    y = kept((Exact)y - 16);
    if (page->shown == WITH_BOTH) {
        const int32_t each = whole((Exact)at<float>(0xf63460) * *(const float *)(page->told + 0x6c));
        Text other(price_form());
        put_number(other, each);
        words_become(page->second_number, other);
        picture_put(page->first_picture);
        number_put(page->second_number);
        y = kept((Exact)y - 16);
    } else {
        hidden(page->first_picture);
        hidden(page->second_number);
    }
    if (page->shown == WITH_ANSWER) answer_laid(page, y, wide);
    else {
        hidden(page->answer_picture);
        hidden(page->yes);
        hidden(page->no);
        hidden(page->neither);
        hidden(page->answer);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6ce2c0[] = {0x6a, 0xff, 0x68, 0x9c, 0x20, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZG::PageLaid", 0x6ce2c0, first_0x6ce2c0, (&page_laid), &g_repeats_zzzg);
