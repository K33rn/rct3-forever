// Named things of the game's shown in windows: the content packs' badges on the first screen, a style's button, a colouring's choices,
// styles found by their names, a park's file and where it lies, and a peep's or a car's folder.
#include "exact_math.h"
#include "game_text.h"
#include "interfaces.h"
#include "repeats.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzzj;

const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }
template <class T> T &in(void *of, int32_t offset) { return *(T *)((uint8_t *)of + offset); }
enum : uint32_t { TEXTS = 0x1303cfc, NOTHING_SAID = 0xf264ad, BACKSLASH = 0xf265e4 };

struct Joined : Text {
    Joined(const Text &first, const Text &second) { tell(0x403bb0, (void *)&first, this, &second); }
    Joined(const Text &first, const char *second) { tell(0x403be0, (void *)&first, this, second); }
    Joined(const Text &first, const uint16_t *second) { tell(0x4420e0, (void *)&first, this, second); }
    Joined(const char *first, const Text &second) { ((void(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(this, first, &second); }
};
struct Narrow : Text {
    explicit Narrow(const Text &from) { tell(0xbd01c0, this, &from); }
};
struct PartOf : Text {
    PartOf(const Text &text, uint32_t from, int32_t count) { tell(0xbd0810, (void *)&text, this, from, count); }
};
struct Given : Text {
    Given(uint32_t function, uint32_t about) { ((void(__fastcall *)(Text *, uint32_t))(uintptr_t)function)(this, about); }
};
struct Ref {   // something of the game's by its name in one of its tables
    uint32_t room[17];
    const uint8_t *given;
    template <class Table> Ref(uint32_t function, const char *name, Table table) { given = tell<const uint8_t *>(function, room, name, table, 1u); }
    template <class Table> Ref(uint32_t function, const Text &name, Table table) { given = tell<const uint8_t *>(function, room, &name, table, 1u); }
    Ref(const Ref &) = delete;
    ~Ref() { tell(0xbd1880, room); }
    template <class T = const uint16_t *> T is() const { return *(const T *)(given + 8); }
    bool is_there() const { return tell<uint8_t>(0xbd1420, (void *)room, 0u) != 0; }
};
enum : uint32_t { A_TEXT = 0x4040f0, A_TEXT_NAMED = 0x410c90, A_PICTURE_NAMED = 0x41cab0 };
void become(Text &text, const Text &to) { text_shared(text.block, to.block); }
bool is_same(const Text &one, const char *other) {
    const Text second(wide_text(other));
    return tell<int32_t>(0xbce970, (void *)&one, &second) == 0;
}
void put_words_after(Text &to, const uint16_t *more, uint32_t length) {
    Block &text = to.block;
    tell(0xbcffe0, &to, text->length + length + 1);
    uint16_t *const end = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length && more[i]; i++) end[i] = more[i];
    end[i] = 0;
    text->length += length;
}
void put_after(Text &to, const Text &more) { put_words_after(to, more.block->wide, more.block->length); }
void put_after(Text &to, const uint16_t *more) {
    uint32_t length = 0;
    while (more[length]) length++;
    put_words_after(to, more, length);
}
void tooltip_becomes(void *button, const Text &said) { tell(0x6ae070, button, &said); }
void tooltip_named(void *const &button, const char *name) {
    const Ref found(A_TEXT, name, TEXTS);
    void *const it = button;
    const Text said(wide_or_none(found.is()));
    tooltip_becomes(it, said);
}
struct Point { float x, y; };

// ---- 0xa4bc80 -------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : int32_t { MANY_PACKS = 2 };
struct Picture {   // (its size where its first part has it)
    uint8_t unknown[0xc];
    struct Part {
        uint32_t unknown[2];
        Point size;
    } *first;
};
bool is_pack_there(int32_t pack) {
    if (!*(const volatile uint8_t *)0x130ac24) of(0x80a7f0, (void *)0x130ac28);
    return pack == -1 || (pack < MANY_PACKS && *(const volatile uint32_t *)0x130ac28 >> (pack & 31) & 1);
}
const Picture *badge_of(int32_t pack) {
    const Given number(0xcd23d0, (uint32_t)pack);
    const Joined name(words(0xf8e598), number);
    const Narrow bytes(name);
    const Ref found(A_PICTURE_NAMED, bytes, TEXTS);
    return found.is<const Picture *>();
}
// the badges of the packs that are there, one a little further round than another
void __fastcall badges_put(uint8_t *self) {
    of(0xa49200, self);
    void *const screen = at<void *>(0x1342900);
    float turned = 0;
    int32_t many = 0;
    for (int32_t pack = MANY_PACKS - 1; pack >= 0; pack--) {
        if (!is_pack_there(pack)) continue;
        uint8_t **&badges = in<uint8_t **>(self, 0xe4);
        tell(0x9bc0c0, &badges, (uint32_t)many + 1);
        const Picture *const picture = badge_of(pack);
        turned = turned + 0.28f;
        const Point size = picture->first->size;
        Point way = {0.7f, -1.0f};
        const Point *const its = tell<const Point *>(0xc21230, &way, turned);
        const Exact x = its->x, y = its->y;
        const Exact one = 1.0f / root(x * x + y * y);
        const Exact down = one * its->y;
        const float across = kept(one * its->x);
        const float by_down = kept(down * 475.0f), by_across = kept((Exact)across * 475.0f);

        Point room, middle;
        const Point designed = {734, 527};
        const auto scale = [&]() -> const Point & { return *tell<const Point *>(0xa452e0, screen, &room); };
        const float scale_across = scale().x;
        tell(0xa455d0, screen, &middle, &designed);
        const float scale_down = scale().y;
        const Exact to_right = (Exact)scale().x * by_across;
        const Point place = {kept((Exact)middle.x + to_right), kept((Exact)scale_down * by_down + middle.y)};
        const Point corner = *((const Point *(__fastcall *)(Point *, const Point *, float))0x617290)(&room, &place, kept(1.0f / (Exact)scale_across));
        const float where[4] = {corner.x, corner.y, kept((Exact)corner.x + size.x), kept((Exact)corner.y + size.y)};

        void *const made = memory(0xd4);
        uint8_t *const badge = made ? tell<uint8_t *>(0x69a4d0, made, 0u, 0u, picture, 0u) : nullptr;
        badges[many] = badge;
        tell(0x6b1640, badges[many], 4u, self, where);
        const auto text_named = [&](uint32_t function, const auto &name) {
            const Ref found(function, name, TEXTS);
            return wide_or_none(found.is());
        };
        const Text installed(text_named(A_TEXT, words(0xf8e57c)));
        const auto name_of_pack = [&] {
            const Given number(0xcd23d0, (uint32_t)pack);
            const Joined name(words(0xf498f4), number);
            const Narrow bytes(name);
            return text_named(A_TEXT_NAMED, bytes);
        };
        const Text its_name(name_of_pack());
        {
            const Text line(wide_text(words(0xf27cb4)));
            const Joined start(installed, line), whole(start, its_name);
            tooltip_becomes(badges[many], whole);
        }
        in<uint32_t>(badges[many], 0x94) &= ~0x18u;
        many++;
    }
}

// ---- 0x870c60 -------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Style {
    Text name;
    uint32_t file[13];     // (its own table of texts)
    struct Chain {
        void **last;
        uint32_t many, unknown;
        void *first;
        Chain *self;
        uint32_t unknown_two;
    } chain;               // +0x38
    uint32_t *folded;      // +0x50: the window that holds the button
    void *button;
    uint32_t unknown[2];
    Style *self;           // +0x60
};
static_assert(__builtin_offsetof(Style, chain) == 0x38 && __builtin_offsetof(Style, folded) == 0x50 && __builtin_offsetof(Style, self) == 0x60);
void table_read(uint32_t *to, const Text &name) { tell(0x496610, ((void *(__cdecl *)())0x496040)(), to, &name); }
Style *__thiscall style_made(Style *it, const Text *name, void *listener) {
    it->name.block = name->shared();
    {
        const Narrow bytes(*name);
        table_read(it->file, bytes);
    }
    it->chain.unknown = 0, it->chain.unknown_two = 0, it->chain.many = 0;
    it->chain.last = &it->chain.first, it->chain.self = &it->chain, it->chain.first = nullptr;
    const auto &scope = at<uint8_t *>(0x1310ee4);
    uint32_t *const folded = (uint32_t *)memory(0x4c);
    if (folded) {
        tell(0x86ef60, folded, scope, &it->chain);
        folded[0] = 0xf7884c, folded[1] = 0xf78838, folded[8] = 0xf7880c;
        scope[4] = 1;
    }
    it->folded = folded;
    void *button = memory(0x164);
    if (button) {
        uint32_t *const inner = it->folded ? it->folded + 1 : nullptr;
        const Ref found(A_TEXT, words(0xf78874), it->file);
        const Text style(wide_or_none(found.is()));
        struct Under : Text {
            Under(const Text &of, void *listener) { tell(0x6a39d0, this, &of, listener, ask<uint32_t>(listener, 4)); }
        } const full(style, listener);
        button = tell<void *>(0x6a2620, button, 0u, &full, inner, 0x8223u);
    }
    it->button = button;
    it->self = it;
    const auto style_word = [&] {
        const Ref found(A_TEXT, words(0xf78874), it->file);
        return wide_or_none(found.is());
    };
    const Text style(style_word());
    tell(0x67a8c0, it->button, 0x3fbb13b1u);
    {
        const Ref icon(A_TEXT, words(0xf78868), it->file);
        const uint16_t *const its = icon.is();
        const auto narrow_of = [&]() -> Block {
            if (!its) return ((Block(__fastcall *)(uint32_t))0xbd0520)(1);
            void *const room = memory(0x10);
            return room ? tell<Block>(0xbcfaa0, room, its) : nullptr;
        };
        const Text bytes(narrow_of());
        const Ref picture(A_PICTURE_NAMED, bytes, TEXTS);
        tell(0x67b4b0, it->button, picture.given, 0u);
    }
    tell(0x67a8a0, it->button, 0x3f2f286cu);
    tell(0x67a7a0, it->button, 1u);
    tell(0x67b800, it->button, at(0x13038dc), 1u);
    {
        const Text start(wide_text(words(0xf7885c)));
        const Joined whole(start, style);
        const Narrow bytes(whole);
        const Ref found(A_TEXT_NAMED, bytes, TEXTS);
        const Text said(wide_or_none(found.is()));
        tooltip_becomes(it->button, said);
    }
    tell(0x6b1330, it->button, 6u, listener);
    return it;
}

// ---- 0x883140 -------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Named {   // a style, and its other names
    Text name, title;
    Text *others;
    int32_t many;
    uint32_t said[7], picture[7];   // +0x10, +0x2c: references
    uint32_t colour;
};
static_assert(sizeof(Named) == 0x4c && __builtin_offsetof(Named, colour) == 0x48);
struct Table {   // a file's own
    uint32_t room[13];
    explicit Table(const Text &name) { table_read(room, name); }
    Table(const Table &) = delete;
    ~Table() { tell(0xbd99e0, room); }
};
struct Styles {
    uint8_t unknown[0x10];
    Named *all;
    int32_t many;
};
uint32_t of_255(const float &part) { return (uint32_t)whole(255.0f * (Exact)part); }
void emptied(Text &text) {
    let_go(text.block);
    text.block = wide_text(words(NOTHING_SAID));
}
int32_t __thiscall style_index(Styles *it, const Text *name) {
    const auto is_it = [&](const Text &one) {
        uint8_t nothing = 0;
        return tell<int32_t>(0xcd5640, &nothing, &one, name) == 0;
    };
    for (int32_t i = 0; i < it->many; i++) {
        if (is_it(it->all[i].name)) return i;
        for (int32_t k = 0; k < it->all[i].many; k++)
            if (is_it(it->all[i].others[k])) return i;
    }
    struct Number {   // (a reference of its own in the file the name leads to)
        uint32_t room[7];
        explicit Number(const Text &name) {
            const Narrow bytes(name);
            const Table table(bytes);
            tell(0x5a3510, room, words(0xf793b8), table.room, 1u);
        }
        ~Number() { tell(0xbd1880, room); }
    } const found(*name);
    if (!tell<uint8_t>(0xbd1420, (void *)found.room, 0u)) return -1;
    const int32_t which = *(const volatile int32_t *)&found.room[2];
    const int32_t before = it->many;
    if (which >= before) {
        tell(0x882e10, &it->all, which + 1);
        for (int32_t k = before; k <= which; k++) {
            emptied(it->all[k].name);
            emptied(it->all[k].title);
        }
    }
    const auto row = [&]() -> Named & { return it->all[which]; };
    struct Title {
        uint32_t room[7];
        explicit Title(const Text &name) {
            const Narrow bytes(name);
            const Table table(bytes);
            tell(0x4040f0, room, words(0xf78874), table.room, 1u);
        }
        ~Title() { tell(0xbd1880, room); }
    } const in_file(*name);
    if (tell<uint8_t>(0xbd1420, (void *)in_file.room, 0u)) {
        const Text title(wide_or_none(*(const uint16_t *const volatile *)&in_file.room[2]));
        become(row().name, *name);
        {
            const Narrow one(*name), two(*name), three(*name);
            const Table first(one);
            const Ref red(0x5a36f0, words(0xf793a8), first.room);
            const Table second(two);
            const Ref green(0x5a36f0, words(0xf79398), second.room);
            const Table third(three);
            const Ref blue(0x5a36f0, words(0xf79388), third.room);
            const float r = *(const float *)(red.given + 8), g = *(const float *)(green.given + 8), b = *(const float *)(blue.given + 8);
            row().colour = ((of_255(b) | 0xffffff00) << 8 | of_255(g)) << 8 | of_255(r);
        }
        {
            const Text start(wide_text(words(0xf7885c)));
            const Joined whole(start, title);
            const Narrow bytes(whole);
            const Ref said(A_TEXT_NAMED, bytes, of<uint32_t>(0x454800, nullptr));
            tell(0xbd14e0, row().said, said.given);
        }
        {
            const Narrow bytes(*name);
            const Table table(bytes);
            const Ref picture(A_TEXT, words(0xf7937c), table.room);
            tell(0xbd14e0, row().picture, picture.given);
        }
        become(row().title, title);
    } else {
        const int32_t last = row().many;
        tell(0x460f20, &row().others, last + 1);
        become(row().others[last], *name);
    }
    return which;
}

// ---- 0x4f3150 -------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { SHOWS_ONE = 4, CAN_CHANGE_COLOUR = 0x100 };
void __fastcall colours_shown(uint8_t *self) {
    const uint32_t shows = in<uint32_t>(self, 0x144);
    uint8_t *thing;
    if (shows == SHOWS_ONE) thing = in<uint8_t *>(self, 0x660);
    else if (shows == 3 || shows == 2 || shows == 5) thing = of<uint8_t *>(in<uint8_t>(self, 0x668) ? 0x5d5030 : 0x5d4fd0, in<void *>(self, 0x5d4));
    else return;
    if (!thing) return;
    const uint8_t *const kind = ask<const uint8_t *>(thing + 0x40, 0x94);
    const auto button = [&](uint32_t at) -> void *const & { return in<void *>(self, (int32_t)at); };
    const auto chosen = [&](uint32_t at, uint32_t place) { tell(0x6a8380, button(at), self + place); };

    in<uint32_t>(self, 0x1f0) = in<uint32_t>(thing, 0x1b8);
    chosen(0x1ec, 0x1f0);
    tooltip_named(button(0x1ec), words(0xf35e24));
    tooltip_named(button(0x1e8), words(0xf35e24));
    tell(0x6a8350, button(0x20c), 1u, 0x1eu, 1u);
    in<uint32_t>(self, 0x210) = of(0x5c0120, thing);
    chosen(0x20c, 0x210);
    if (*(const uint32_t *)(kind + 0x18) & CAN_CHANGE_COLOUR) in<uint32_t>(self, 0x200) = in<uint32_t>(thing, 0x198);
    chosen(0x1fc, 0x200);
    tooltip_named(button(0x1f8), words(0xf35e04));
    tooltip_named(button(0x1fc), words(0xf35e04));
    if (in<uint32_t>(self, 0x7ec)) {
        struct Marks {
            uint32_t unknown;
            void *all;
            uint32_t room;
            Marks() { of(0x581220, this); }
            ~Marks() {
                if (void *const them = *(void *const volatile *)&all) ((void(__cdecl *)(void *))0xbce010)(them);
            }
        } marks;
        tell(0x5bf340, thing, &marks);
        tell(0x580140, in<void *>(self, 0x7ec), &marks);
    }
    tell(0x4ef080, self, thing);
}

// ---- 0x9dd050 -------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : int32_t { MANY_CHOICES = 3 };
void __thiscall choices_listed(uint8_t *self, uint32_t kind) {
    in<uint32_t>(self, 0x130) = kind;
    {
        const Ref found(A_TEXT, words(kind == 1 ? 0xf85580 : kind == 2 ? 0xf855a4 : 0xf855d0), TEXTS);
        const Text said(wide_or_none(found.is()));
        tell(0x41bea0, in<void *>(self, 0xec), &said);
    }
    uint8_t *const list = in<uint8_t *>(self, 0xf0) + 0x104;
    uint32_t *const choices = &in<uint32_t>(self, 0xf8);
    int32_t many = 1;   // (the first row is for none)
    for (uint32_t k = 0; k < MANY_CHOICES; k++)
        if (!tell<uint8_t>(0x9dac40, at<void *>(0x134180c), in<uint32_t>(self, 0x130), k)) choices[many++ - 1] = k;
    tell(0x6a0b20, list, many);
    tell(0x6a0040, list, 0u);
    for (int32_t k = 1; k < many; k++) {
        const Given said(0x9da430, choices[k - 1]);
        become(in<Text *>(list, 0x1c8)[k], said);
        of(0x6a0560, list);
    }
    if (in<uint32_t>(self, 0x130) == 2) {
        const Ref found(A_TEXT, words(0xf85314), TEXTS);
        const Text said(wide_or_none(found.is()));
        tell(0x9dca50, self, &said);
    }
    of(0x9db4c0, self);
}

// ---- 0x5b5710 -------------------------------------------------------------------------------------------------------------------------------------------------------------
struct CarNames {
    uint8_t unknown[8];
    uint32_t many;
    const char *const *all;
};
bool car_chosen_by(uint8_t *self, int32_t number) {
    in<int32_t>(self, 0x3cc) = number;
    const char *const chosen = in<const CarNames *>(self, 0x6f4)->all[number];
    Text name(chosen ? wide_text(chosen) : no_wide_text());
    if (is_same(name, words(0xf2e2cc))) return true;
    struct Car {   // a reference to one by its name
        uint32_t room[7];
        const void *given;
        Car(void *self, const Text &name) { given = tell<const void *>(0x5ab230, self, room, &name); }
        ~Car() { tell(0xbd1880, room); }
    };
    const auto own_name = [&]() -> const Text & { return *of<const Text *>(0x4c0850, self); };
    if (at(0x1103b9c)) {
        const auto has_start = [&] {
            const PartOf start(own_name(), 0, 9);
            return is_same(start, words(0xf3ec34));
        };
        if (has_start()) {
            Text rest(no_wide_text());
            become(rest, PartOf(own_name(), 9, -1));
            const auto is_there = [&] {
                const Car car(self, rest);
                return tell<uint8_t>(0xbd1420, (void *)car.given, 0u) != 0;
            };
            if (is_there()) become(name, rest);
        }
    }
    uint32_t *const car = &in<uint32_t>(self, 0x6f8);
    {
        const Car found(self, name);
        tell(0xbd14e0, car, found.given);
    }
    if (!tell<uint8_t>(0xbd1420, car, 0u)) return false;
    const auto it = *(const int32_t *const *)&car[2];
    int32_t &many = in<int32_t>(self, 0x3d8);
    if (many <= 0) many = it[10];
    if (many > it[9]) many = it[9];
    else if (many < it[8]) many = it[8];
    if (in<uint8_t>(self, 0xe4) & 2) {
        of(0x5b0370, self);
        tell(0x5af800, self, 1u);
    }
    return true;
}
uint8_t __thiscall car_chosen(uint8_t *self, int32_t number) {
    if (in<const CarNames *>(self, 0x6f4)->many && !car_chosen_by(self, number)) return 0;
    of(0x5a63b0, self);
    return 1;
}

// ---- 0xae4ac0 -------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Parks {
    uint32_t unknown;
    int32_t many;
};
void __thiscall park_shown(uint8_t *self, int32_t number) {
    const auto &parks = at<Parks *>(0x13ce548);
    if (number >= parks->many) return;
    if (!in<uint8_t>(self, 0x110)) {
        in<void *>(self, 0x10c) = part_of(&in<uint8_t *>(self, 0xfc), 0x13ce570);
        in<uint8_t>(self, 0x110) = 1;
    }
    void *const shown_by = in<void *>(self, 0x10c);
    tell(0xae32f0, shown_by, tell<void *>(0xae1090, parks, number));
    struct Path : Text {
        explicit Path(int32_t number) { tell(0xae1100, at<void *>(0x13ce548), this, number); }
    } path(number);
    Text &name = in<Text>(self, 0x140);
    emptied(name);
    for (int32_t i = (int32_t)path.block->length - 4; i > 0;) {   // (what is between the last backslash and the ending)
        i--;
        if (own_letter(path.block, (uint32_t)i) == '\\') break;
        const PartOf letter(path, (uint32_t)i, 1);
        const Joined longer(letter, name);
        become(name, longer);
    }
    {
        struct DesignName : Text {
            explicit DesignName(const Text &of_file) { tell(0x401c30, this, of_file.shared()); }
        } const plain(name);
        become(name, plain);
    }
    if (is_same(name, words(NOTHING_SAID))) {
        const Ref found(A_TEXT, words(0xf957ac), TEXTS);
        const uint16_t *const said = found.is();
        let_go(name.block);
        name.block = wide_or_none(said);
    }
}

// ---- 0x4b5ce0 -------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { FIRST_KIND = 0, NUMBERED_KIND = 1 };
Text *__thiscall folder_said(uint8_t *self, Text *to) {
    const auto part = [&]() -> void * {   // (looked for once)
        if (!in<uint8_t>(self, 0x50)) {
            in<void *>(self, 0x4c) = part_of(&in<uint8_t *>(self, 0x3c), 0x12f5544);
            in<uint8_t>(self, 0x50) = 1;
        }
        return in<void *>(self, 0x4c);
    };
    const auto nothing = [&] { to->block = wide_text(words(NOTHING_SAID)); };
    if (!part()) return nothing(), to;
    const auto is_shared = [&] {
        struct Name : Text {
            explicit Name(void *part) { tell(0x4b5040, part, this); }
        } const name(part());
        return is_same(name, words(0xf3124c));
    };
    const auto its_name = [&]() -> const Text & { return *of<const Text *>(0x4c0850, part()); };
    const bool is_numbered = is_shared();
    Text said(no_wide_text());
    if (is_numbered) {
        const Given number(0xcd23d0, in<uint32_t>(self, 0x54) + 1);
        const Joined folder(its_name(), words(BACKSLASH)), car(folder, at<const uint16_t *>(0x12fbb84)), numbered(car, number), whole(numbered, words(BACKSLASH));
        become(said, whole);
    } else become(said, Joined(its_name(), words(BACKSLASH)));
    const uint32_t kind = in<uint32_t>(self, 0x22c);
    if (kind == FIRST_KIND) put_after(said, at<const uint16_t *>(0x12fb858));
    else if (kind == NUMBERED_KIND) {
        put_after(said, at<const uint16_t *>(0x1304ed8));
        put_words_after(said, (const uint16_t[]){'\\', 0}, 1);
        put_after(said, Given(0xcd23d0, in<uint32_t>(self, 0x64) + 1));
    } else return nothing(), to;
    to->block = said.shared();
    return to;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa4bc80[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x71, 0xfe, 0xe7, 0x00, 0x64};
REWRITE("RepeatsZZZJ::BadgesPut", 0xa4bc80, first_0xa4bc80, (&badges_put), &g_repeats_zzzj);
static const uint8_t first_0x870c60[] = {0x6a, 0xff, 0x68, 0xb3, 0x29, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZJ::StyleMade", 0x870c60, first_0x870c60, (&style_made), &g_repeats_zzzj);
static const uint8_t first_0x883140[] = {0x6a, 0xff, 0x68, 0x24, 0x42, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZJ::StyleIndex", 0x883140, first_0x883140, (&style_index), &g_repeats_zzzj);
static const uint8_t first_0x4f3150[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb4, 0x74, 0xe1, 0x00, 0x50};
REWRITE("RepeatsZZZJ::ColoursShown", 0x4f3150, first_0x4f3150, (&colours_shown), &g_repeats_zzzj);
static const uint8_t first_0x9dd050[] = {0x6a, 0xff, 0x68, 0xcf, 0x5b, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZJ::ChoicesListed", 0x9dd050, first_0x9dd050, (&choices_listed), &g_repeats_zzzj);
static const uint8_t first_0x5b5710[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xb1, 0x42, 0xe2, 0x00, 0x50};
REWRITE("RepeatsZZZJ::CarChosen", 0x5b5710, first_0x5b5710, (&car_chosen), &g_repeats_zzzj);
static const uint8_t first_0xae4ac0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x4c, 0xbf, 0xe8, 0x00, 0x50};
REWRITE("RepeatsZZZJ::ParkShown", 0xae4ac0, first_0xae4ac0, (&park_shown), &g_repeats_zzzj);
static const uint8_t first_0x4b5ce0[] = {0x6a, 0xff, 0x68, 0x3a, 0x1c, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZJ::FolderSaid", 0x4b5ce0, first_0x4b5ce0, (&folder_said), &g_repeats_zzzj);
