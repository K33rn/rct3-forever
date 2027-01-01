// What a window hears of the mouse between two pictures, its hint and how it lights up; what those who put on an act together do next
// (tested by tools/equiv/tests/repeats_zzzzzzzw.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "game_text.h"
#include "in_place_call.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzw;

// ---- 0x6820f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spot { float x, y; };
class Hearer {   // (the part of a window that the mouse is told to)
    uint8_t *self;

  public:
    enum At : int32_t {
        WINDOW = -0xd4, PAGE_OF = 8, FADED = 0x64, FADED_TOO = 0x11c, NOW_X = 0x1cc, NOW_Y = 0x244, HINT = 0x270, SINCE = 0x278, OFTEN = 0x27c, LIGHTS = 0x280, LIT_FOR = 0x284, LIGHT = 0x288, WAS_AT = 0x28c,
        EVENTS = 0x294, EVENTS_ROOM = 0x298, EVENTS_FIRST = 0x29c, EVENTS_MANY = 0x2a0
    };
    enum Happens : uint32_t { LEFT_DOWN = 1, LEFT_UP, LEFT_TWICE, RIGHT_DOWN, RIGHT_UP, RIGHT_TWICE, WHEEL_UP, WHEEL_DOWN };
    enum Light : uint32_t { NONE, GROWS, STAYS, FADES };
    explicit Hearer(uint8_t *self) : self(self) {}
    template <class T = uint32_t> T &its(At where) const { return *(T *)(self + where); }
    uint8_t *window() const { return self + WINDOW; }
    Spot mouse() const {   // (within the page)
        enum : uint32_t { PAGE_AT = 0xd4 };
        void *const page = its<void *>(PAGE_OF);
        return {kept((Exact)in<float>(page, X0) - in<float>(page, PAGE_AT)), kept((Exact)in<float>(page, Y0) - in<float>(page, PAGE_AT + 4))};
    }
    void moved_to(const void *spot) const { tell(0x681050, window(), spot); }

    void events() const {   // those that wait, the first first
        enum : uint32_t { FLAGS = 0x94, IS_HELD = 0x400000 };
        static const uint32_t TOLD[] = {0x6b0b50, 0x6af080, 0x6af0a0, 0x6b0bd0, 0x6b0c50, 0x6af0c0, 0x6af0e0, 0x6b0cd0};
        struct Event { uint32_t what, x, y; };
        while (its(EVENTS_MANY)) {
            const Event event = its<const Event *>(EVENTS)[its(EVENTS_FIRST)];
            its(EVENTS_MANY)--;
            its(EVENTS_FIRST) = (its(EVENTS_FIRST) + 1) % its(EVENTS_ROOM);
            moved_to(&event.x);
            uint32_t &flags = in(window(), FLAGS);
            if (!(flags & IS_HELD)) {
                if (event.what < LEFT_DOWN || event.what > WHEEL_DOWN) continue;
                const Spot now = mouse();
                tell(TOLD[event.what - LEFT_DOWN], window(), &now);
            } else if (event.what == LEFT_DOWN) {
                const Spot now = mouse();
                tell(0x6af100, window(), &now);
            } else if (event.what == RIGHT_UP) flags &= ~IS_HELD;
        }
    }

    void hint_gone() const {
        if (void *const hint = its<void *>(HINT)) {
            ask(hint, 0, 1u);
            its(HINT) = 0;
        }
    }
    void hint(const Spot &before, float seconds) const {   // shown once the mouse has stayed for half a second
        enum : uint32_t { STILL_FOR = 0x12f8400 };
        if (its<float>(FADED) != 0 || its<float>(FADED_TOO) != 0) {
            hint_gone();
            at(STILL_FOR) = 0;
            return;
        }
        Text text;
        tell(0x6af120, window(), &text);
        if (void *const shown = its<void *>(HINT)) {
            bool is_other;
            {
                Text its_text;
                is_other = tell<int32_t>(0xbce970, &text, tell<const Text *>(0x681330, shown, &its_text)) != 0;
            }
            if (is_other) hint_gone();
            return;
        }
        float &still_for = at<float>(STILL_FOR);
        if (!text.block->length) {
            at(STILL_FOR) = 0;
            return;
        }
        const float NEXT_TO_NOTHING = 1e-4f;
        const Spot &now = its<Spot>(WAS_AT);
        const Exact x = (Exact)now.x - before.x, y = (Exact)now.y - before.y;
        if (x * x + y * y < NEXT_TO_NOTHING) still_for = kept((Exact)seconds + still_for);
        if (still_for > 0.5f) hint_made(text);
    }
    void hint_made(const Text &text) const {   // over the mouse, all of it in the window
        enum : uint32_t { HOW_PUT = 4 };
        const float OVER = -20;
        void *const room = memory(0xd8), *const made = room ? tell<void *>(0x681cc0, room, 0u, 0u, &text) : nullptr;
        its<void *>(HINT) = made;
        const Exact up = OVER - high(made);
        const Spot now = mouse();
        float x = now.x;
        Exact y = kept(now.y + up);
        if (wide(window()) < wide(made) + x) x = kept(wide(window()) - wide(made));
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (high(window()) < high(made) + y) y = high(window()) - high(made);
        const Rect to = {x, kept(y), kept(wide(made) + x), kept(high(made) + y)};
        tell(0x6b1640, made, (uint32_t)HOW_PUT, window(), &to);
    }
    void lit(float seconds) const {
        const float BRIGHTEST = 0.3f;
        float &light = its<float>(LIGHT);
        const auto less = [seconds](float &what) {
            const Exact left = (Exact)what - seconds;
            what = kept(left);
            if (!(left < 0)) return false;
            what = 0;
            return true;
        };
        switch (its(LIGHTS)) {
        case GROWS: {
            const Exact more = (Exact)light + seconds;
            light = kept(more);
            if (more > BRIGHTEST) light = BRIGHTEST, its(LIGHTS) = STAYS;
            return;
        }
        case STAYS:
            if (less(its<float>(LIT_FOR))) its(LIGHTS) = FADES;
            return;
        case FADES:
            if (less(light)) its(LIGHTS) = NONE;
        }
    }
};
void __thiscall mouse_heard_of(uint8_t *self, const float *seconds) {
    g_repeats_zzzzzzzw++;
    using H = Hearer;
    const H hearer(self);
    float &since = hearer.its<float>(H::SINCE);
    const float often = hearer.its<float>(H::OFTEN);
    since = since == 0 && *seconds >= often ? kept((Exact)often * 0.9f) : kept((Exact)*seconds + since);
    Spot before;
    memcpy(&before, &hearer.its<Spot>(H::WAS_AT), sizeof before);
    hearer.events();
    const struct { uint32_t x; float y; } now = {hearer.its(H::NOW_X), hearer.its<float>(H::NOW_Y)};
    hearer.moved_to(&now);
    hearer.hint(before, *seconds);
    hearer.lit(*seconds);
}

// ---- 0x77c090 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Doing {   // what one of them does, and what is heard meanwhile
    int32_t how = -1;
    uint32_t heard = 0;
};
struct Towards {   // whom they do it to
    uint32_t words[5];
    Towards() { in_place::reference_null(words); }
    Towards(const Towards &) = delete;
    ~Towards() { of(0x40f730, words); }
    uint8_t *it() { return (uint8_t *)words; }
};
class Act {
    uint8_t *self;
    bool is_first;   // (it has only begun)
    Doing one, other;
    Towards &ones, &others;
    bool is_once = false;

  public:
    enum At : uint32_t {
        SORT = 0x44, MANY = 0x48, FIRST_OF_ALL = 0x50, ALL = 0x60, ONE = 0x114, OTHER = 0x128, ONE_DOES = 0x158, WAITS_FOR = 0x184, LIKES = 0x1a4, STAGE = 0xe4, PART = 0xe8, HANDLE = 4, ITS = 0xc
    };
    enum Stage : uint32_t { WITH_GUESTS = 1, BOTH, BY_TURNS, LAST, BOW };
    enum Member : uint32_t { DOES = 0xb8, DOES_FOR = 0xbc, KIND = 0x120, SAYS = 0xe0 };
    Act(uint8_t *self, bool is_first, Towards &ones, Towards &others) : self(self), is_first(is_first), ones(ones), others(others) {}
    void looks_at(void *whom) const { tell(0x774620, self, whom); }
    void *performer(At which) const { return in<void *>(in<void *>(self, which + HANDLE), ITS); }

    void guests_looked_at(int32_t many) {   // one of those around, and something for it
        enum How : int32_t { STANDS = 0xf, WAVES = 0x18, POINTS = 0xd, TALKS = 0xc, TALKS_ON = 0x20 };
        enum Heard : uint32_t { HELLO = 0x42, LAUGHS, CALLS, TALK = 0x4a };
        uint8_t *const guest = of<uint8_t *>(0x774060, self);
        refers_to(self + ONE, guest);
        looks_at(guest);
        if (many > 1) {
            one.how = STANDS;
            if (luck() < 0.5f) {
                const int32_t which = whole(below(kept(luck() * 3.0f)));
                one.heard = which == 1 ? LAUGHS : which == 2 ? CALLS : HELLO;
            }
        }
        if (luck() < 0.25f) {
            if (!at(PEOPLE))
                if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
            if (void *const near_by = tell<void *>(0x7b9aa0, at<void *>(PEOPLE), guest, self, 16.0f, -1.0f)) {
                looks_at(near_by);
                one.how = -1;
            }
        }
        if (luck() < 0.5f) {
            enum : uint32_t { LIKED = 0x12f4c64, RIDES = 0x12f4e4c, PLACE = 0x80, SIGHTS = 0x58 };
            void *ride = reference(self, LIKES).its<LIKED>();
            if (!ride) {
                const Place from = in<Place>(guest, PLACE);
                ride = tell<void *>(0x4cdd10, at<void *>(RIDES), &from, 1u, 16.0f);
            }
            if (ride && ask(ride, SIGHTS)) {
                const int32_t sights = ask<int32_t>(ride, SIGHTS);
                tell(0x774700, self, ride, any() % sights);
            }
        }
        const Exact chance = luck();
        if (!((Exact)at<float>(0x10ef8b8) * 0.1f > chance)) return;
        const Exact what = luck() * 0.4f;
        const float what_kept = kept(what);
        if (what < 0.1f) {
            if (one.how == STANDS) one = {WAVES, HELLO};
        } else if (what_kept < 0.2f) {
            enum : uint32_t { ITS_WORDS = 0x31c, WORDS_KIND = 0x130694c };
            uint8_t *const whom = of<uint8_t *>(0x7743d0, self);
            if (!whom || !is_on_the_map(in<Place>(whom, 0x80))) return;
            const bool is_answered = tell<uint8_t>(0x7837d0, reference(whom, ITS_WORDS).its<WORDS_KIND>(), 0x8000u, ~0u) != 0;
            one = {is_answered ? TALKS_ON : TALKS, TALK};
            turned_to(whom);
        } else if (what_kept < 0.3f) {
            uint8_t *const whom = of<uint8_t *>(0x774440, self);
            if (!whom) return;
            one = {luck() < 0.75f ? STANDS : POINTS, TALK};
            turned_to(whom);
        } else if (what_kept < 0.4f) {
            if (void *const whom = of<void *>(0x7744b0, self)) {
                one.how = POINTS;
                looks_at(whom);
            }
        }
    }
    static bool is_on_the_map(const Place &place) {
        const float EDGE = 9999.9f;
        for (const float v : (const float[]){place.x, place.y, place.z})
            if (!(v > -EDGE && v < EDGE)) return false;
        return true;
    }
    void turned_to(uint8_t *whom) const {
        refers_to(ones.words, whom);
        looks_at(whom);
    }
    void both() {   // each to the other
        enum : uint32_t { THIRD_SORT = 3, SONG = 0x4b };
        one.how = in(self, SORT) == THIRD_SORT ? 0xbb : luck() < 0.5f ? 0xb2 : 0xb3;
        one.heard = SONG;
        other = one;
        refers_as(ones.it(), self + OTHER);
        refers_as(others.it(), self + ONE);
    }
    void by_turns() {
        enum Part : uint32_t { NOT_YET, ONES = 4, OTHERS };
        const uint32_t part = in(self, PART);
        if (part == NOT_YET || part == OTHERS) {
            in(self, PART) = ONES;
            one = {0xaa, 0x40}, other = {0x23, 0x41};
            looks_at(of<void *>(0x4712b0, performer(ONE)));
        } else {
            in(self, PART) = OTHERS;
            one.how = 0xab;
            other.how = luck() < 0.5f ? 0xb9 : 0xba;
            looks_at(of<void *>(0x4712b0, performer(OTHER)));
        }
    }
    void last() {
        enum Part : uint32_t { IS_DONE, IS_LAST = 6 };
        if (is_first) {
            in<float>(self, WAITS_FOR) = kept(luck() * 0.6f);
            one = {0x23, 0x59};
            is_once = true;
            in(self, PART) = IS_LAST;
        } else {
            one = {0x1f, 0x58};
            in(self, PART) = IS_DONE;
        }
    }

    static void says(uint8_t *member, uint32_t what, Towards &whom) {   // to whom, and of nothing
        struct Said { uint32_t what; Towards *whom; } said = {what, &whom};
        call_in_place(in(in<void *>(member, 0), SAYS), member, 0x2c, [](uint8_t *area, void *context) {
            const Said &said = *(const Said *)context;
            uint32_t *const words = (uint32_t *)area;
            in_place::reference_null(words + 6);
            words[0] = said.what;
            reference_copied(words + 1, said.whom->words);
        }, &said);
    }
    static void reference_copied(uint32_t *to, const uint32_t *from) {
        to[0] = 0xf26ae0;
        to[4] = (uint32_t)(uintptr_t)to;
        uint8_t *const handle = (uint8_t *)(uintptr_t)from[1];
        in(handle, 8)++;
        to[1] = from[1];
        uint32_t *const head = in<uint32_t *>(handle, 0x20);
        to[2] = head[0];
        ((uint32_t *)(uintptr_t)head[0])[1] = (uint32_t)(uintptr_t)&to[2];
        to[3] = (uint32_t)(uintptr_t)head;
        head[0] = (uint32_t)(uintptr_t)&to[2];
    }
    void usual(uint8_t *member) const { tell(0x772fb0, self, member); }   // (what it would do by itself)
    void does(At which, const Doing &doing, Towards &whom, bool is_for_one_kind) const {
        enum : uint8_t { THAT_KIND = 2 };
        void *const object = performer(which);
        if (!object) return;
        uint8_t *const member = part_in(object, MEMBER);
        if (doing.how < 0) return usual(member);
        if (is_first) in(member, DOES_FOR) = 0;
        in<int32_t>(member, DOES) = doing.how;
        if (doing.heard && !(is_for_one_kind && member[KIND] != THAT_KIND)) says(member, doing.heard, whom);
    }
    void rest_told() const {   // all but the first
        for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) {
            struct Each { uint32_t unknown00; void *handle; uint32_t unknown08[3]; };
            void *const object = in<void *>(in<const Each *>(self, ALL)[i].handle, ITS);
            uint8_t *const member = object ? part_in(object, MEMBER) : nullptr;
            void *const first = in(self, MANY) ? in<void *>(in<void *>(self, FIRST_OF_ALL), ITS) : nullptr;
            if (member == (first ? part_in(first, MEMBER) : nullptr)) continue;
            if (one.heard) says(member, one.heard, ones);
            const bool is_seldom = luck() < 0.3f;
            in(member, DOES_FOR) = 0;
            in(member, DOES) = is_seldom ? 0xe : 0xc;
        }
    }

    void goes_on() {
        const uint32_t stage = in(self, STAGE);
        switch (stage) {
        case WITH_GUESTS: {
            const int32_t many = of<int32_t>(0x7742b0, self);
            if (many == in<int32_t>(self, MANY)) return (void)tell(0x778fc0, self, 1u);
            guests_looked_at(many);
            if (one.how < 0) {   // (the usual, but only kept in mind)
                void *const object = performer(ONE);
                uint8_t *const member = object ? part_in(object, MEMBER) : nullptr;
                const int32_t now = in<int32_t>(member, DOES);
                usual(member);
                one.how = in<int32_t>(member, DOES);
                in<int32_t>(member, DOES) = now;
            }
            in<int32_t>(self, ONE_DOES) = one.how;
            return;
        }
        case BOTH: both(); break;
        case BY_TURNS: by_turns(); break;
        case LAST: last(); break;
        case BOW: one = other = {0xb4, 0x45};
        }
        does(ONE, one, ones, is_once);
        does(OTHER, other, others, false);
        if (stage == LAST && is_first) rest_told();
    }
};
void __thiscall act_goes_on(uint8_t *self, bool is_first) {
    g_repeats_zzzzzzzw++;
    if (is_first) in(self, Act::PART) = 0;
    Towards ones, others;
    Act(self, is_first, ones, others).goes_on();
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6820f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x4b, 0x9e, 0xe3, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZW::MouseHeardOf", 0x6820f0, first_0x6820f0, (&mouse_heard_of), &g_repeats_zzzzzzzw);
static const uint8_t first_0x77c090[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x2b, 0x1a, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZW::ActGoesOn", 0x77c090, first_0x77c090, (&act_goes_on), &g_repeats_zzzzzzzw);
