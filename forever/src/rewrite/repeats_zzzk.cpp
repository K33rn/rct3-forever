// More named things: a file window's button, a golfer's strokes, a stall's kinds and what it sells, a park's story, a new campaign.
#include "exact_math.h"
#include "game_text.h"
#include "interfaces.h"
#include "repeats.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzzk;

const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }
template <class T> T &in(void *of, int32_t offset) { return *(T *)((uint8_t *)of + offset); }
enum : uint32_t { TEXTS = 0x1303cfc, NOTHING_SAID = 0xf264ad, A_TEXT = 0x4040f0 };
int(__cdecl *const print_to)(char *, const char *, ...) = (int(__cdecl *)(char *, const char *, ...))0xddcdb5;

struct Joined : Text {
    Joined(const Text &first, const char *second) { tell(0x403be0, (void *)&first, this, second); }
};
struct Narrow : Text {
    explicit Narrow(const Text &from) { tell(0xbd01c0, this, &from); }
};
struct Asked : Text {   // what an object says of itself
    Asked(void *object, uint32_t slot) { ask<void>(object, slot, this); }
};
struct Ref {
    uint32_t room[17];
    const uint8_t *given;
    explicit Ref(uint32_t name) { given = tell<const uint8_t *>(A_TEXT, room, words(name), TEXTS, 1u); }
    Ref(const Ref &) = delete;
    ~Ref() { tell(0xbd1880, room); }
    Block text() const { return wide_or_none(*(const uint16_t *const *)(given + 8)); }
};
void become(Text &text, const Text &to) { text_shared(text.block, to.block); }
void become(Text &text, const uint16_t *to) {
    let_go(text.block);
    text.block = wide_or_none(to);
}
bool is_same(const Text &one, uint32_t other) {
    const Text second(wide_text(words(other)));
    return tell<int32_t>(0xbce970, (void *)&one, &second) == 0;
}
void put_for(Text &text, const Text &mark, const Text &its) { ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&text, &mark, &its); }

// ---- 0x6884c0 -------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Button {
    uint8_t unknown[0x94];
    uint32_t flags;
    bool is_on() const { return flags >> 5 & 1; }
};
struct FileWindow {
    uint8_t unknown[0x114];
    const Button *main, *cancel, *remove;
    uint8_t is_for_saving;
    void *user;   // +0x124: whose files they are
};
static_assert(__builtin_offsetof(FileWindow, user) == 0x124);
Text *__thiscall pressed_said(FileWindow *it, Text *to) {
    const auto named = [&](uint32_t name) {
        const Ref found(name);
        to->block = found.text();
        return to;
    };
    if (it->main->is_on()) {
        if (it->user) {
            Text said(no_wide_text());
            become(said, Asked(it->user, it->is_for_saving ? 0x108 : 0x10c));
            if (said.block->length > 0) return to->block = said.shared(), to;
        }
        return named(it->is_for_saving ? 0xf522f8 : 0xf522e8);
    }
    if (it->cancel->is_on()) return named(0xf522d8);
    if (it->remove->is_on()) {
        if (it->user) {
            const Asked said(it->user, 0x110);
            if (said.block->length > 0) return to->block = said.shared(), to;
        }
        return named(0xf522c8);
    }
    to->block = wide_text(words(NOTHING_SAID));
    return to;
}

// ---- 0x4e9e50 -------------------------------------------------------------------------------------------------------------------------------------------------------------
// whether a coat has both its walk and its ball for a stroke
uint8_t __thiscall has_stroke(uint8_t *self, int32_t hole, int32_t stroke) {
    if (hole < 1 || stroke < 1) return 0;
    if (!ask<void *>(self, 0x68)) return 0;
    const auto part = [&]() -> void * {   // (looked for once)
        if (!in<uint8_t>(self, 0x118)) {
            in<void *>(self, 0x114) = part_of(&in<uint8_t *>(self, 0x104), 0x12f5608);
            in<uint8_t>(self, 0x118) = 1;
        }
        return in<void *>(self, 0x114);
    };
    if (!part()) return 0;
    const Asked file(ask<void *>(self, 0x68), 0x40);
    struct Table {
        uint32_t room[13];
        explicit Table(const Text &name) {
            const Narrow bytes(name);
            tell(0x496610, ((void *(__cdecl *)())0x496040)(), room, &bytes);
        }
        ~Table() { tell(0xbd99e0, room); }
    } const table(file);
    struct Coat : Text {
        explicit Coat(void *part) { tell(0x4e63e0, part, this); }
    } coat(part());
    const int32_t end = tell<int32_t>(0xbcef20, &coat, (uint32_t)':', -1);
    if (end != -1) {
        struct PartOf : Text {
            PartOf(const Text &text, uint32_t from, int32_t count) { tell(0xbd0810, (void *)&text, this, from, count); }
        };
        become(coat, PartOf(coat, 0, end));
    }
    char name[0x10];
    print_to(name, words(0xf355f8), hole, stroke);
    struct Movement {
        uint32_t room[7];
        Movement(const Text &coat, uint32_t of, const char *name, const Table &table) {
            const Joined start(coat, words(of)), whole(start, name);
            const Narrow bytes(whole);
            tell(0x4e6490, room, &bytes, table.room, 1u);
        }
        ~Movement() { tell(0xbd1880, room); }
        bool is_there() const { return tell<uint8_t>(0xbd1420, (void *)room, 0u) != 0; }
    };
    const Movement walk(coat, 0xf355f0, name, table), ball(coat, 0xf355e8, name, table);
    return walk.is_there() && ball.is_there();
}

// ---- 0xa37610 -------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Goods {   // what a stall sells
    uint32_t unknown;
    int32_t many;
    struct Ware **const *all;   // (two words to each)
};
struct StallWindow {
    uint8_t unknown[0xe4];
    uint32_t told[4];        // +0xe4: what is told when a ware goes
    uint8_t stalls[0x28];    // +0xf4
    uint8_t *stall;          // +0x11c
    uint8_t unknown_two[0x18];
    struct Shown *shown;     // +0x138
    int32_t many_shown;
    uint8_t unknown_three[0x24];
    uint8_t **kinds;         // +0x164
    uint32_t unknown_four;
    int32_t many_kinds;      // +0x16c
    uint32_t unknown_five;
    uint8_t *chooser;        // +0x174
    Goods *goods() const { return *(Goods **)(stall + 0x1cc); }
};
static_assert(__builtin_offsetof(StallWindow, stall) == 0x11c && __builtin_offsetof(StallWindow, shown) == 0x138 && __builtin_offsetof(StallWindow, kinds) == 0x164 && __builtin_offsetof(StallWindow, chooser) == 0x174);
void __fastcall kinds_listed(StallWindow *it) {
    if (!it->chooser) return;
    const Goods *now = it->goods();
    if (now && !now->many) now = nullptr;
    uint8_t *const list = it->chooser + 0x104;
    it->many_kinds = 0;
    tell(0x4a1950, at<void *>(0x12f4b1c), it->stalls);
    for (int32_t last = it->many_kinds - 1; last >= 0; last--)   // (by their names)
        for (int32_t i = 0; i < last; i++) {
            uint8_t *const first = it->kinds[i];
            const auto is_after = [&] {
                const Asked second_name(it->kinds[i + 1] + 0x40, 8), first_name(first + 0x40, 8);
                uint8_t nothing;
                return tell<int32_t>(0xcd5640, &nothing, &first_name, &second_name) > 0;
            };
            if (is_after()) {
                uint8_t *const other = it->kinds[i];
                it->kinds[i] = it->kinds[i + 1];
                it->kinds[i + 1] = other;
            }
        }
    tell(0x6a0b20, list, it->many_kinds + 1);
    const auto row_becomes = [&](int32_t row, const Text &to) {
        become(in<Text *>(list, 0x1c8)[row], to);
        of(0x6a0560, list);
    };
    {
        const Ref found(0xf89cc4);
        row_becomes(0, Text(found.text()));
    }
    int32_t chosen = 0;
    for (int32_t i = 0; i < it->many_kinds; i++) {
        uint8_t *const kind = it->kinds[i];
        if (!kind) continue;
        Asked name(kind + 0x40, 8);
        if (is_same(name, 0xf65930)) become(name, of<const uint16_t *>(0x4a0d30, kind));
        row_becomes(i + 1, name);
        if (of<const Goods *>(0x4a1880, kind) == now) chosen = i + 1;
    }
    tell(0x6a0040, list, chosen);
}

// ---- 0xa371a0 -------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Link {   // in a ring of all that want to be told
    Link *next, *before;
    void *told;
};
struct Ware {
    uint8_t unknown[0xc];
    const uint16_t *name;
    uint32_t unknown_two;
    void *picture;   // +0x14
    uint8_t unknown_three[0x54];
    uint8_t *model;  // +0x6c: with its text and the ring's first
};
struct Shown {
    float *button;
    Link *link;
};
void ring_left(Link *link) {
    Link *const before = link ? link->before : nullptr, *const next = before ? link->next : nullptr;
    if (!next || next->before != link || before->next != link) {
        __asm__ volatile("int3");
        return;
    }
    next->before = before;
    link->before->next = link->next;
    link->next = nullptr;
    link->before = nullptr;
}
void __fastcall wares_shown(StallWindow *it) {
    for (int32_t i = 0; i < it->many_shown; i++) {
        ring_left(it->shown[i].link);
        if (void *const button = it->shown[i].button) ask<void>(button, 0, 1u);
        ((void(__cdecl *)(void *))0xbce000)(it->shown[i].link);
    }
    if (it->shown) {
        ((void(__cdecl *)(void *))0xbce010)(it->shown);
        it->shown = nullptr;
    }
    it->many_shown = 0;
    const int32_t many = it->goods()->many;
    if (many) it->shown = (Shown *)((void *(__cdecl *)(uint32_t))0xbcdfd0)((uint32_t)many * sizeof(Shown));
    it->many_shown = many;
    for (int32_t i = 0; i < it->many_shown; i++) {
        const Goods *const goods = it->goods();
        Ware *const ware = *(Ware *const *)(i < goods->many ? (const uint8_t *)goods->all + i * 8 : nullptr);
        float *button = (float *)memory(0x13c);
        if (button) {
            struct Under : Text {
                Under(const void *text, void *window, uint32_t which) { tell(0x6a39d0, this, text, window, which); }
            } const name(ware->model + 0xb4, it, at(0x13428a4));
            button = tell<float *>(0x67be80, button, 0u, &name, (uint32_t)i + 0x3e63867, 0xa0u);
        }
        tell(0x67b3c0, button, ware->picture, 0u);
        tell(0x67a8a0, button, 0x3ed20d21u);
        tell(0x67a7a0, button, (uint32_t)(ware->picture != nullptr));
        {
            const Text name(wide_or_none(ware->name)), mark(wide_text(words(0xf89cbc)));
            const Ref found(0xf89ca4);
            const Text form(found.text());
            struct Whole : Text {
                Whole(const Text &form, const Text &mark, const Text &its) { ((void(__fastcall *)(Text *, const Text *, const Text *, const Text *))0xcd25c0)(this, &form, &mark, &its); }
            } const whole(form, mark, name);
            tell(0x6ae070, button, &whole);
        }
        tell(0x6b1330, button, 6u, it);
        const float left = button[0x7c / 4], top = button[0x80 / 4];
        const float where[4] = {left, top, kept((Exact)left + 16), kept((Exact)top + 16)};
        tell(0x6afaf0, button, where);
        it->shown[i].button = button;
        Link *const made = (Link *)memory(sizeof(Link));
        if (made) made->told = it->told;
        it->shown[i].link = made;
        Link *const link = it->shown[i].link, *const first = *(Link **)(ware->model + 0x98);
        link->before = first->before;
        first->before->next = link;
        link->next = first;
        first->before = link;
    }
}

// ---- 0x707230 -------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__thiscall story_said(uint8_t *self, Text *to) {
    Text said(in<Text>(self, 0x1d8).shared());
    const Text &author = in<Text>(self, 0x1dc);
    enum : uint32_t { ME = 0xf31fa8 };   // (the mark for whoever plays)
    if (at(0x134292c)) {
        const Text mark(wide_text(words(ME)));
        struct Player : Text {
            Player() { of(0xa41540, this); }
        } const me;
        put_for(said, mark, me);
    } else if (is_same(author, 0xf66e78)) {
        const Ref found(0xf66e60);
        const Text name(found.text()), mark(wide_text(words(ME)));
        put_for(said, mark, name);
    } else {
        const Text mark(wide_text(words(ME)));
        put_for(said, mark, author);
    }
    to->block = said.shared();
    return to;
}

// ---- 0xa55460 -------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__fastcall campaign_made(Text *to, void *player) {
    char name[0x20], number[0x10];
    Text file(no_wide_text());
    int32_t tried = 0;
    const auto is_taken = [&] {
        struct Path : Text {
            Path(const Text &file, void *player) { ((void(__fastcall *)(Text *, void *, Block))0xa52b40)(this, player, file.shared()); }
        } const path(file, player);
        const Narrow bytes(path);
        return tell<uint8_t>(0xbe45e0, (void *)&bytes) != 0;
    };
    do {
        print_to(name, words(0xf8eafc), tried);
        tried++;
        print_to(number, words(0xf42344), tried);
        let_go(file.block);
        file.block = wide_text(name);
    } while (is_taken());
    void *const room = memory(0x30);
    void *const campaign = room ? tell<void *>(0xa54ba0, room, 0u, player, file.shared()) : nullptr;
    {
        const Ref found(0xf8eae4);
        const Text start(found.text());
        become(in<Text>(campaign, 0x18), Joined(start, number));
    }
    of(0xa55200, campaign);
    if (campaign) ask<void>(campaign, 0, 1u);
    to->block = file.shared();
    return to;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6884c0[] = {0x6a, 0xff, 0x68, 0xc6, 0xa8, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZK::PressedSaid", 0x6884c0, first_0x6884c0, (&pressed_said), &g_repeats_zzzk);
static const uint8_t first_0x4e9e50[] = {0x6a, 0xff, 0x68, 0xe9, 0x69, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZK::HasStroke", 0x4e9e50, first_0x4e9e50, (&has_stroke), &g_repeats_zzzk);
static const uint8_t first_0xa37610[] = {0x6a, 0xff, 0x68, 0x01, 0xd9, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZK::KindsListed", 0xa37610, first_0xa37610, (&kinds_listed), &g_repeats_zzzk);
static const uint8_t first_0xa371a0[] = {0x6a, 0xff, 0x68, 0x9d, 0xd8, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZK::WaresShown", 0xa371a0, first_0xa371a0, (&wares_shown), &g_repeats_zzzk);
static const uint8_t first_0x707230[] = {0x6a, 0xff, 0x68, 0x30, 0x99, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZK::StorySaid", 0x707230, first_0x707230, (&story_said), &g_repeats_zzzk);
static const uint8_t first_0xa55460[] = {0x6a, 0xff, 0x68, 0x6a, 0x1a, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZK::CampaignMade", 0xa55460, first_0xa55460, (&campaign_made), &g_repeats_zzzk);
