// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the reader of shader source's
// words (one of its rules after another), the drawing states that would change nothing taken out, a park's world set up, a window of
// things for sale, and the trains of a tracked ride.
#include "exact_math.h"
#include "known_things.h"
#include "repeats.h"

namespace {

volatile long g_repeats_s;

template <class T = void> T alone(uint32_t function) { return ((T(__cdecl *)())function)(); }

// ---- the words of shader source -----------------------------------------------------------------------------------------------
// The preprocessor's reader, as the flex program makes them: tables say how the text goes on from one state to another, and the longest
// run of letters that a rule takes is given to that rule. What it keeps is all at fixed places.
struct Source {   // where the letters come from
    void *input;
    uint8_t *letters, *next;
    uint32_t room;
    int32_t count, is_own, is_typed, at_line_start, is_filled, is_read;
};
Source *&source() { return at<Source *>(0x13f7014); }
uint8_t *&word() { return at<uint8_t *>(0x13f6ffc); }
uint8_t *&next_letter() { return at<uint8_t *>(0x13f7018); }
int32_t &word_length() { return at<int32_t>(0x13f7008); }
uint8_t &held() { return at<uint8_t>(0x13e6fe8); }   // (the letter whose place the word's closing zero has)
int32_t &mode() { return at<int32_t>(0x13f701c); }
int32_t *&reached() { return at<int32_t *>(0x13f7000); }
uint8_t *reader() { return at<uint8_t *>(0x13f7010); }

enum Mode : int32_t {   // (each twice its number and one, as flex keeps them)
    PLAIN = 5, REST_OF_LINE = 7, TO_INCLUDE = 0xb, INCLUDED = 0xd, TO_DEFINE = 0xf, NAMED = 0x11, TO_BIND = 0x13, BOUND = 0x15,
    TO_FORGET = 0x17, IF_DEFINED = 0x19, IF_NOT_DEFINED = 0x1b, IF_VALUE = 0x1d, ELSE_VALUE = 0x21
};
uint32_t given_in_eax(uint32_t function, uint32_t value) {   // (these take their argument there)
    uint32_t back;
    asm volatile("call *%%ecx" : "=a"(back), "+c"(function) : "a"(value) : "edx", "memory", "cc");
    return back;
}
int32_t stopped(const char *why) {   // (says so and ends the program)
    given_in_eax(0xcbbdd0, (uint32_t)(uintptr_t)why);
    return 0;
}
int16_t shorts(uint32_t table, int32_t i) { return ((const int16_t *)(uintptr_t)table)[i]; }
int32_t state_after(int32_t state, uint8_t kind) {
    const uint32_t OTHER_KIND = 0xfc1c08, BASE = 0xfc1c98, INSTEAD = 0xfc1ee0, NEXT = 0xfc2128, CHECK = 0xfc2788;
    while (shorts(CHECK, shorts(BASE, state) + kind) != state) {
        state = shorts(INSTEAD, state);
        if (state >= 0xfc) kind = (uint8_t)((const uint32_t *)(uintptr_t)OTHER_KIND)[kind];
    }
    return shorts(NEXT, shorts(BASE, state) + kind);
}
bool is_last_state(int32_t state) { return shorts(0xfc1c98, state) == 0x30c; }
void mode_entered(uint32_t its_number) { ((void(__stdcall *)(uint32_t))0xcbc8e0)(its_number); }
bool mode_left() {   // back to the one before
    int32_t &count = at<int32_t>(0x13f7028);
    if (--count < 0) return false;
    mode() = at<const int32_t *>(0x13f7030)[count] * 2 + 1;
    return true;
}
void word_given_back() {   // all of its letters are read again
    *next_letter() = held();
    uint8_t *const from = word();
    word_length() = 0;
    held() = *from;
    *from = 0;
    next_letter() = from;
}
template <class... A> void wrong(const char *what, A... a) { ((void(__cdecl *)(void *, const char *, ...))0xcbc140)(reader(), what, a...); }
template <class... A> void warned(const char *what, A... a) { ((void(__cdecl *)(void *, const char *, ...))0xcbbe90)(reader(), what, a...); }
int32_t number_in(const uint8_t *digits) { return ((int32_t(__cdecl *)(const uint8_t *))0xdde5eb)(digits); }
bool is_digit(uint8_t c) { return c >= '0' && c <= '9'; }
bool is_in_name(uint8_t c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || is_digit(c) || c == '_'; }
bool is_blank(uint8_t c) { return c == ' ' || c == '\t'; }

// the #ifs that a line is in: whether each one's lines are read
enum Branch : int32_t { NO_BRANCH, NOT_YET, TAKEN, DONE };
struct Branches {
    int32_t count, room, step;
    int32_t *all;
    int32_t &last() { return all[count - 1]; }
    void add(int32_t branch) {
        tell(0xcbce60, this, count + 1);
        all[count] = branch;
        count++;
    }
};
Branches &branches() { return *(Branches *)(reader() + 0x34); }
bool are_read(int32_t branch) { return at<const uint8_t[8]>(0xfc1340)[branch] != 0; }
bool is_defined(const uint8_t *name) { return tell<uint8_t>(0xcbd220, reader(), name) != 0; }
void token(uint32_t kind, int32_t value = 0) { tell(0xcbdd20, reader(), kind, value); }

void value_begun(Mode its) {
    mode() = its;
    mode_entered(0x14);
    mode_entered(4);
    of(0xcbdcc0, reader());
}
void if_begun(Mode its) {   // an #if within lines not read is not looked at
    if (are_read(branches().last())) {
        mode() = its;
        return;
    }
    mode() = PLAIN;
    branches().add(DONE);
}
void looked_for(bool is_met) {
    branches().add(is_met ? TAKEN : NOT_YET);
}
// what an #if or #elif comes to: one whole number, not negative (or -1)
int32_t value_come_to() {
    word_given_back();
    const uint8_t *const its = reader();
    if (field<const int32_t>((void *)its, 0x44) == 1) {
        const int32_t *const one = field<const int32_t *>((void *)its, 0x50);
        if (one[0] == 2 && one[1] >= 0) return one[1];
    }
    wrong("invalid integer constant expression");
    mode() = PLAIN;
    return -1;
}
bool macro_named() {   // "#define NAME": what is left of the line is what it stands for
    if (!mode_left()) return false;
    uint8_t *end = word();
    while (is_in_name(*end)) end++;
    const auto stands_for = [](const char *what) { tell(0xcbd110, reader(), word(), what); };
    const uint8_t after = *end;
    if (!after) return stands_for(""), true;
    if (!is_blank(after) && after != '\r' && after != '\n') {
        const uint8_t shown[2] = {after, 0};
        wrong("unexpected '%s' in macro definition", shown);
    }
    *end = 0;
    uint8_t *const from = end + 1;
    uint8_t *to = from;
    while (*to && *to != '\r' && *to != '\n') to++;
    *to = 0;
    stands_for((const char *)from);
    return true;
}
bool name_bound() {   // "#bind NAME c12", "#bind NAME[4] s?"
    if (!mode_left()) return false;
    const uint8_t *const name = word();
    uint8_t *&now = word();
    while (is_in_name(*now)) now++;
    int32_t how_many = 0;
    if (*now == '[') {
        *now = 0;
        now++;
        const uint8_t *const digits = now;
        while (is_digit(*now)) now++;
        if (*now != ']') return wrong("missing ']' in bind definition"), true;
        how_many = number_in(digits);
        if (!how_many) return wrong("invalid array size in bind definition"), true;
    } else {
        if (!is_blank(*now)) return wrong("#bind expected an identifier"), true;
        *now = 0;
    }
    do now++;
    while (is_blank(*now));
    const uint8_t kind = *now;
    now++;
    const uint8_t which = *now;
    if ((kind != 'c' && kind != 's') || (which != '?' && !is_digit(which))) return wrong("#bind expected a register identifier"), true;
    const int32_t number = which == '?' ? -1 : number_in(now);
    tell(0xcbea90, reader(), name, (uint32_t)kind, number, how_many);
    return true;
}
// what each rule does with its word (false: the program ends)
bool rule_followed(int32_t rule) {
    const auto wrong_word = [](const char *what) { word_given_back(), mode() = PLAIN, wrong(what); };
    const auto if_read = [](Mode its) { mode() = are_read(branches().last()) ? its : PLAIN; };
    switch (rule) {
    case 1: case 7: case 9: case 10: case 13: case 16: case 33: case 38: case 42: case 46: case 49: case 52: case 57: break;
    case 2: mode_entered(1); break;
    case 3: case 4: case 5: tell(0xcbc990, reader(), word()); break;
    case 6: tell(0xcbc990, reader(), tell(0xcbd2e0, reader(), word())); break;
    case 8: mode_entered(0x15); break;
    case 11: case 12: case 14: case 76: return mode_left();
    case 15: mode() = PLAIN, warned("unexpected tokens following preprocessor directive - expected a newline"); break;
    case 17: tell(0xcbbe20, reader(), tell(0xcbd2e0, reader(), word())); break;
    case 18: case 19: tell(0xcbbe20, reader(), word()); break;
    case 20:   // (a line's end)
        word_given_back();
        if (!mode_left()) return false;
        tell(0xcbbe20, reader(), "\n");
        of(0xcbe700, reader());
        break;
    case 21: if_read(TO_INCLUDE); break;
    case 22: if_read(TO_DEFINE); break;
    case 23: mode() = REST_OF_LINE; break;
    case 24: if_read(TO_BIND); break;
    case 25: if_read(TO_FORGET); break;
    case 26: if_begun(IF_DEFINED); break;
    case 27: if_begun(IF_NOT_DEFINED); break;
    case 28:
        if (are_read(branches().last())) value_begun(IF_VALUE);
        else if_begun(IF_VALUE);
        break;
    case 29: {   // #elif
        const int32_t before = branches().last();
        if (before == NOT_YET) return value_begun(ELSE_VALUE), true;
        if (before == NO_BRANCH || before == 4) wrong("unexpected #elif");
        mode() = PLAIN;
        if (branches().last() == TAKEN) branches().last() = DONE;
        break;
    }
    case 30: {   // #else
        const int32_t before = branches().last();
        if (before == NO_BRANCH || before == 4) wrong("unexpected #else");
        mode() = before == NOT_YET ? REST_OF_LINE : PLAIN;
        int32_t &now = branches().last();
        if (now == NOT_YET) now = TAKEN;
        else if (now == TAKEN) now = DONE;
        break;
    }
    case 31: {   // #endif
        const int32_t before = branches().last();
        if (before == NO_BRANCH) wrong("unexpected #endif");
        mode() = before == NOT_YET || before == TAKEN || before == 4 ? REST_OF_LINE : PLAIN;
        Branches &all = branches();
        if (all.last()) {
            all.count--;
            all.all[all.count] = NO_BRANCH;
        }
        break;
    }
    case 32: mode() = PLAIN, wrong("unknown preprocessor directive '%s'", word()); break;
    case 34: word_given_back(), mode() = INCLUDED, mode_entered(4); break;
    case 35: case 36: {   // (a file's name in its marks)
        mode() = REST_OF_LINE;
        uint8_t *const name = word();
        name[__builtin_strlen((const char *)name) - 1] = 0;
        if (!tell<uint8_t>(0xcbe870, reader(), word() + 1)) wrong("cannot open include file: '%s'", word() + 1);
        break;
    }
    case 37: wrong_word("#include expected a filename"); break;
    case 39:
        if (is_defined(word())) {
            warned("'%s' macro redefinition", word());
            tell(0xcbdbb0, reader(), word());
        }
        word_given_back(), mode() = NAMED, mode_entered(4);
        break;
    case 40: wrong_word("#define expected an identifier"); break;
    case 41: return macro_named();
    case 43: word_given_back(), mode() = BOUND, mode_entered(4); break;
    case 44: wrong_word("#bind expected an identifier"); break;
    case 45: return name_bound();
    case 47: mode() = REST_OF_LINE, tell(0xcbdbb0, reader(), word()); break;
    case 48: wrong_word("#undef expected an identifier"); break;
    case 50: mode() = REST_OF_LINE, looked_for(is_defined(word())); break;
    case 51: wrong_word("#ifdef expected an identifier"); break;
    case 53: mode() = REST_OF_LINE, looked_for(!is_defined(word())); break;
    case 54: wrong_word("#ifndef expected an identifier"); break;
    case 55: {   // the end of an #if's value
        const int32_t value = value_come_to();
        if (value < 0) break;
        if (!mode_left()) return false;
        looked_for(value > 0);
        break;
    }
    case 56: {   // and of an #elif's
        const int32_t value = value_come_to();
        if (value < 0) break;
        if (!mode_left()) return false;
        int32_t &now = branches().last();
        if (now == TAKEN) now = DONE;
        else if (now == NOT_YET && value > 0) now = TAKEN;
        break;
    }
    case 58: {   // defined(NAME)
        *((uint8_t *(__cdecl *)(uint8_t *, int))0xddd6b0)(word(), ')') = 0;
        token(2, is_defined(word() + 8));
        break;
    }
    case 59: case 77:
        wrong(rule == 59 ? "expected 'defined(id)'" : "invalid integer constant expression");
        if (--at<int32_t>(0x13f7028) < 0) return false;
        mode() = PLAIN;
        break;
    case 60: case 61: token(2, ((int32_t(__cdecl *)(const uint8_t *, void *, int))0xde065d)(word(), nullptr, 0)); break;
    default: token((uint32_t)rule - 60); break;   // (brackets and signs, each a kind of its own: 62 to 75)
    }
    return true;
}
int32_t __cdecl source_read() {
    g_repeats_s++;
    enum : int32_t { NO_RULE = 0, NOT_A_RULE = 78, ALL_READ = 79, SOURCE_ENDED = 80 };
    uint32_t &is_first = at(0x10f45c4);
    if (is_first) {
        is_first = 0;
        if (!mode()) mode() = 1;
        void *&input = at<void *>(0x13f7020), *&output = at<void *>(0x13f7024);
        if (!input) input = (void *)0x10fe6d8;
        if (!output) output = (void *)0x10fe6f8;
        if (!source()) source() = of<Source *>(0xcbd050, input, 0x4000u);
        at<int32_t>(0x13f7004) = source()->count;
        word() = next_letter() = source()->next;
        input = source()->input;
        held() = *next_letter();
    }
    for (;;) {   // each word
        uint8_t *first = next_letter(), *now = first;
        *now = held();
        int32_t state = source()->at_line_start + mode(), rule;
        int32_t *const states = &at<int32_t>(0x13e6ff0);
        states[0] = state;
        int32_t *to = states + 1;
        for (bool goes_on = true;;) {
            if (goes_on) do {
                state = state_after(state, (uint8_t)at<const uint32_t[256]>(0xfc1808)[*now]);
                *to++ = state;
                now++;
            } while (!is_last_state(state));
            // back to the last state that a rule takes
            int32_t which;
            for (;; now--) {
                state = *--to;
                which = shorts(0xfc1608, state);
                if (which && which < shorts(0xfc1608, state + 1)) break;
            }
            rule = shorts(0xfc1348, which);
            at<int32_t>(0x13f6ff8) = which;
            reached() = to;
            word() = first;
            word_length() = (int32_t)(now - first);
            held() = *now;
            *now = 0;
            at<uint8_t *>(0x13e6fec) = next_letter() = now;
            if (rule != ALL_READ) {
                for (int32_t i = 0; i < word_length(); i++) at<int32_t>(0x10f45c8) += first[i] == '\n';
                break;
            }
            // the end of what has been read so far
            const int32_t length = word_length() - 1;
            *now = held();
            Source *const from = source();
            if (!from->is_read) {
                at<int32_t>(0x13f7004) = from->count;
                from->input = at<void *>(0x13f7020);
                from->is_read = 1;
            }
            const auto state_before = [] { return alone<int32_t>(0xcbbbc0); };
            if (next_letter() <= from->letters + at<int32_t>(0x13f7004)) {   // (a zero within the text)
                now = next_letter() = first + length;
                state = (int32_t)given_in_eax(0xcbbca0, (uint32_t)state_before());
                goes_on = state != 0;
                now += goes_on;
            } else {
                enum : int32_t { MORE = 0, ENDED = 1, LAST_WORD = 2 };
                const int32_t got = alone<int32_t>(0xcbe360);
                if (got == ENDED) {
                    at<int32_t>(0x13f700c) = 0;
                    next_letter() = word();
                    rule = SOURCE_ENDED + (mode() - 1) / 2;
                    break;
                }
                if (got != MORE && got != LAST_WORD) {
                    rule = NO_RULE;
                    break;
                }
                goes_on = got == MORE;
                now = next_letter() = goes_on ? word() + length : source()->letters + at<int32_t>(0x13f7004);
                state = state_before();
            }
            first = word();
            to = reached();
        }
        if (rule == NO_RULE) continue;
        if (rule >= SOURCE_ENDED) {
            if (rule > SOURCE_ENDED + 21) return stopped("fatal flex scanner internal error--no action found");
            if (!of<uint8_t>(0xcbdaf0, reader())) return 0;   // (else on with the file that included it)
            continue;
        }
        if (word_length() > 0) source()->at_line_start = word()[word_length() - 1] == '\n';
        if (rule == NOT_A_RULE) return stopped("flex scanner jammed");
        if (!rule_followed(rule)) return stopped("start-condition stack underflow");
    }
}

// ---- drawing states that change nothing -----------------------------------------------------------------------------------------
// The states a way of drawing sets, each {key, where its value is} in the order of their keys: one of the device's (0xff..) or one of a
// texture stage's (the stage in the high byte).
struct States {
    uint8_t *values;   // (all that there are, of every way of drawing)
    uint32_t unknown[2];
    uint16_t all[0x80][2];
    uint32_t bytes;
    const int32_t *find(uint32_t key) const {
        for (const uint16_t(*one)[2] = all; (const uint8_t *)one < (const uint8_t *)all + bytes; one++) {
            if ((*one)[0] != (uint16_t)key) continue;
            const uint32_t place = (*one)[1];
            if (place & 0xc000) return nullptr;   // (set from elsewhere)
            return (const int32_t *)(uintptr_t)(field(values, 0x24) + (place & 0x3fff));
        }
        return nullptr;
    }
    bool is(uint32_t key, int32_t value) const {
        const int32_t *const its = find(key);
        return its && *its == value;
    }
    void remove(uint32_t key) { tell(0xbdc770, this, key); }
    template <size_t N> void remove_all(uint32_t base, const uint8_t (&keys)[N]) {
        for (const uint8_t key : keys) remove(base | key);
    }
    void put(uint32_t key, uint32_t kind, int32_t value) {
        remove(key);
        tell(0xbdc800, this, key, tell(0xbe03a0, values, kind, &value));
    }
};
static_assert(sizeof(States) == 0x210);
struct Uses {   // what the stages make their colours of
    bool vertex, shine, texture, factor;
};
void __fastcall states_tidied(States *self) {
    g_repeats_s++;
    enum Operation : int32_t { FIRST_ONLY = 2, SECOND_ONLY = 3, BY_VERTEX = 12, BY_TEXTURE, BY_FACTOR, BY_TEXTURE_MADE, BY_LAST, BUMPS = 0x16, BUMPS_LIT, SUM_OF_THREE = 0x19, BETWEEN = 0x1a };
    enum : uint32_t { ALPHA = 2, ALPHA_ZEROTH, ALPHA_FIRST, ALPHA_SECOND, KIND = 6, COLOUR = 10, COLOUR_ZEROTH, COLOUR_FIRST, COLOUR_SECOND, TEXTURE = 14, DEVICE = 0xff00 };
    const uint32_t stages = of(0xbdc880, self);
    Uses uses = {stages == 0, false, false, false};
    for (uint32_t i = 0; i < stages; i++) {
        const uint32_t stage = i << 8;
        const int32_t *const colour = self->find(stage | COLOUR), *const alpha = self->find(stage | ALPHA);
        // what the operation does not take
        const auto needless = [&](const int32_t *operation, uint32_t zeroth) {
            if (*operation == FIRST_ONLY) self->remove(stage | (zeroth + 2));
            if (*operation == SECOND_ONLY) self->remove(stage | (zeroth + 1));
            if (*operation != SUM_OF_THREE && *operation != BETWEEN) self->remove(stage | zeroth);
        };
        const auto blends = [&](int32_t operation) {
            switch (operation) {
            case BY_VERTEX: uses.vertex = true; break;
            case BY_TEXTURE: case BY_TEXTURE_MADE: uses.texture = true; break;
            case BY_FACTOR: uses.factor = true; break;
            case BY_LAST: uses.vertex |= i == 0; break;   // (before the first stage there is only the vertices')
            }
        };
        if (colour) {
            needless(colour, COLOUR_ZEROTH);
            if (*colour != BUMPS && *colour != BUMPS_LIT) self->remove_all(stage, {7, 8, 9});
            blends(*colour);
        }
        if (alpha) {
            needless(alpha, ALPHA_ZEROTH);
            blends(*alpha);
        }
        for (const uint32_t key : (const uint32_t[]){COLOUR_ZEROTH, COLOUR_FIRST, COLOUR_SECOND, ALPHA_ZEROTH, ALPHA_FIRST, ALPHA_SECOND}) {
            const int32_t *const from = self->find(stage | key);
            if (!from) continue;
            switch (*from) {
            case 0: uses.vertex = true; break;
            case 1: uses.vertex |= i == 0; break;
            case 2: uses.texture = true; break;
            case 3: uses.factor = true; break;
            case 4: uses.shine = true; break;
            }
        }
        // how the texture is looked at from near and far
        if (self->is(DEVICE | 0xd, 6)) self->remove(stage | 0x17), self->remove(stage | 0x15);
        if (self->is(stage | 0x15, 0xff)) self->remove(stage | 0x16), self->remove(stage | 0x17);
        if (self->is(stage | 0x17, 0)) self->remove(stage | 0x16);
        if (!uses.texture) self->put(stage | KIND, 0, 0), self->put(stage | TEXTURE, 5, 0);
        const int32_t *const kind = self->find(stage | KIND), *const texture = self->find(stage | TEXTURE);
        if (!kind || *kind) self->remove(stage | TEXTURE);
        else if (!texture || *texture) self->remove(stage | KIND);
        else self->remove_all(stage, {TEXTURE, 0, 1, 0xf, 0x11, 0x12, 0x13, 0x10});
        if (self->is(stage | 0x11, 0)) self->put(stage | 0x11, 0x22, 1);
        if (self->is(stage | 0xf, 0)) self->put(stage | 0xf, 0x22, 1);
    }
    // the shine, the light, the factor
    const int32_t *const shine = self->find(DEVICE | 0xe);
    if (self->is(DEVICE | 0x19, 0) && shine && !(*shine & 0xffffff)) self->remove(DEVICE | 0xf);
    const int32_t *const is_lit = self->find(DEVICE | 0xc);
    const bool is_unlit = is_lit && !*is_lit;
    if (is_unlit || self->is(DEVICE | 0xf, 0)) {
        if (!uses.shine) {
            self->put(DEVICE | 0xe, 4, 0);
            self->put(DEVICE | 0xf, 2, 0);
            self->put(DEVICE | 0x11, 8, 0);
            self->put(DEVICE | 0x19, 2, 0);
        }
    } else uses.shine = true;
    if (!uses.vertex) {
        for (const uint32_t key : (const uint32_t[]){4, 7, 9}) self->put(DEVICE | key, 4, 0);
        for (const uint32_t key : (const uint32_t[]){0x16, 0x17, 0x18}) self->put(DEVICE | key, 2, 0);
    }
    if ((is_lit && !*is_lit) || (!uses.vertex && !uses.shine)) {
        self->put(DEVICE | 0xc, 2, 0);
        self->remove_all(DEVICE, {0xf, 4, 7, 0xe, 9, 0x11, 0x16, 0x17, 0x19, 0x18});
    }
    // see-through things: what is not blended needs no ways of blending
    enum : uint32_t { BLENDED = 0x1a, BLENDED_FROM = 0x1b, BLENDED_TO = 0x1c };
    const int32_t *const is_blended = self->find(DEVICE | BLENDED);
    const auto no_blending = [&] { self->remove(DEVICE | BLENDED_FROM), self->remove(DEVICE | BLENDED_TO); };
    if (is_blended && !*is_blended) no_blending();
    const int32_t *const to = self->find(DEVICE | BLENDED_TO), *const from = self->find(DEVICE | BLENDED_FROM);
    if (is_blended && *is_blended && to && !*to && from && *from == 8) {
        const int32_t none = 0;
        const struct { uint16_t kind; const int32_t *value; } off = {2, &none};
        tell(0xbe0a10, self, (uint32_t)BLENDED, &off);
        no_blending();
    }
    if (self->is(DEVICE | 3, 0)) self->remove(DEVICE | 1), self->remove(DEVICE | 2);
    const int32_t *const compared = self->find(DEVICE | 0x14), *const with = self->find(DEVICE | 8);
    if (compared && *compared == 2 && with && *with == 1) {
        self->put(DEVICE | 0, 2, 0);
        self->remove(DEVICE | 8), self->remove(DEVICE | 0x14);
    }
    self->remove(DEVICE | 0xb), self->remove(DEVICE | 0xd);
    if (!uses.factor) self->remove(DEVICE | 0x15);
    self->remove(DEVICE | 0x12), self->remove(DEVICE | 0x13);
}

// ---- a park's world set up ------------------------------------------------------------------------------------------------------
Block text_or_none(const char *letters) { return letters ? wide_text(letters) : no_wide_text(); }
Block *in_folder(const Block &folder, Block *to, const Block &name) {   // "folder\name"
    Text start;
    return joined(*joined(folder, &start.block, "\\"), to, name);
}
void *tune_loaded(const Block *path) { return ((void *(__fastcall *)(const Block *, uint8_t, uint32_t))0x476fb0)(path, 0, 1); }
void loading_says_nothing(uint32_t is_shown) {
    const Block none = wide_text("");
    tell(0x617f40, at<void *>(0x12f5770), is_shown, none);
}
void loading_part(float from, float to) { tell(0x617600, at<void *>(0x12f5770), from, to); }
template <class F> void *made_in(uint32_t size, F make) {
    void *const room = memory(size);
    return room ? make(room) : nullptr;
}
// The names of the tunes there are (each node's value a kept text): a list with a node at each end.
struct Tunes {
    Node first, last;
    Tunes() {
        first = {&last, nullptr, nullptr};
        last = {nullptr, &first, nullptr};
    }
    void add(const Block &name) {
        Node *const one = (Node *)memory(0xc);
        if (one) {
            Block *const its = (Block *)memory(4);
            if (its) {
                *its = name;
                name->holders++;
            }
            one->value = its;
        }
        Node *const before = last.prev;
        one->next = before->next;
        before->next->prev = one;
        one->prev = before;
        before->next = one;
    }
    int32_t count() const {
        int32_t n = 0;
        for (const Node *one = first.next; one && one->next; one = one->next) n++;
        return n;
    }
};
// the tune of a park's opening screen, by which of them it is (0x10ED834); others in the last night of October
void opening_tune(uint8_t *self, const Block &music) {
    static const char *const ALL[] = {"Tribal Wild.wma", "Bush Baby.wma", "Bubble House.wma", "Summer Air.wma", "Lush Canopy.wma", "Galaxy Trooper.wma", "Mermaid.wma",
                                      "Savannah.wma", "Buccaneer.wma", "Flat Head Four.wma", "JJ's House.wma", "Prairie Rider.wma", "Rock Like A Dude.wma"};
    const char *const USUAL = "Summer Air.wma";
    int32_t which = at<int32_t>(0x10ed834);
    Text name(no_wide_text());
    const auto named_as = [&name](const char *its) {
        let_go(name.block);
        name.block = wide_text(its);
    };
    const auto is_there = [&] {
        Text start, path;
        joined(*joined(music, &start.block, "\\"), &path.block, name.block);
        return is_file(path.block);
    };
    int32_t tries = 10;
    if (which >= 0) {
        struct { uint16_t year, month, weekday, day, others[4]; } today;
        at<void(__stdcall *)(void *)>(0xf26118)(&today);
        const bool is_haunted = today.day == 31 && today.month == 10;
        bool is_found;
        do {
            if (is_haunted) named_as(which % 2 ? "Gothic Moon.wma" : "Haunted House.wma");
            else named_as(which < 13 ? ALL[which] : USUAL);
            which = (which + 1) % 13;
            tries--;
            is_found = is_there();
        } while (!is_found && tries > 0);
    }
    if (which < 0 || !tries) named_as(USUAL);
    of(0x479630, (const void *)0x17, which);
    if (which >= 0) alone(0x47b570);
    if (!is_there()) return;
    Text start, path;
    field<void *>(self, 0x360) = tune_loaded(joined(*joined(music, &start.block, "\\"), &path.block, name.block));
}
void tunes_loaded(uint8_t *self, const Block &music) {
    Tunes tunes;
    const Text usual(wide_text("Summer Air.wma"));
    Text path;
    in_folder(music, &path.block, usual.block);
    if (of<uint8_t>(0x438a70, letters_of(path.block))) tunes.add(usual.block);
    const int32_t count = tunes.count();
    field<int32_t>(self, 0x354) = count;
    field<void *>(self, 0x350) = memory_alloc_aligned(count * 4);
    for (int32_t i = 0; tunes.first.next->next; i++) {
        Node *const one = tunes.first.next;
        const auto its = [self, i]() -> void *& { return field<void **>(self, 0x350)[i]; };
        {
            Text start, its_path;
            void *const made = tune_loaded(joined(*joined(music, &start.block, "/"), &its_path.block, *(const Block *)one->value));
            its() = made;
        }
        tell(0x4756e0, its(), 0u);
        unlink(one);
        if (Block *const name = (Block *)one->value) {
            let_go(*name);
            memory_free(name);
        }
        memory_free(one);
    }
    opening_tune(self, music);
    // (the loading screen's end)
    loading_part(0, 1);
    loading_says_nothing(0);
    void *&loading = at<void *>(0x12f5770);
    if (void *const old = loading) {
        of(0x618f10, old);
        memory_free(old);
    }
    loading = nullptr;
    loading = made_in(0x44, [](void *room) { return of<void *>(0x618c70, room); });
    const auto help = [] { return at<void *>(0x1305be4); };
    const bool is_unwanted = help() == (void *)-1;
    if (!help()) alone(0x436190);
    tell(0x69cac0, is_unwanted ? nullptr : help(), 0u);
    if (at(0x10edac0)) {
        of(0x438f70, self);
        return;
    }
    const auto opened = [](uint32_t what, uint32_t how) { tell(0x440bf0, alone<void *>(0x440fd0), what, how); };
    opened(1, 1);
    opened(0x17, 0);
}
void __fastcall world_set_up(uint8_t *self) {
    g_repeats_s++;
    const auto loading = [] { return at<void *>(0x12f5770); };
    enum : uint32_t { LAND = 0x68, WATER = 0x6c, SCENE = 0x70, SHOWN = 0x1cc, TREES = 0x334, MAP = 0x344, SKY = 0x348, WEATHER = 0x34c };
    of(0x436210, self);
    loading_says_nothing(1);
    of(0x617590, loading());
    {
        const GameTextRef first("LoadingScreen_FirstInit");
        tell(0x6175c0, loading(), &first, 1.0f);
    }
    tell(0x617e40, loading(), 0u, 1u);
    loading_part(0, 0);
    alone(0x4787c0);
    // the land and the water, each knowing where parks are kept
    const auto with_parks = [](uint32_t size, auto make) -> void * {
        void *const room = memory(size);
        if (!room) return nullptr;
        Text ours, documents, start, folder, parks;
        const Block *const its_name = of<Block *>(0x458150, &ours.block);
        const Block *const in = of<Block *>(0x458130, &documents.block);
        return make(room, joined(*joined(*joined(*in, &start.block, "\\"), &folder.block, *its_name), &parks.block, "\\Parks\\"));
    };
    field<void *>(self, LAND) = with_parks(0x398, [](void *room, const Block *parks) { return tell<void *>(0x62b620, room, 0u, 0u, parks, 6u, 0x12fc030u); });
    field<void *>(self, WATER) = with_parks(0x314, [self](void *room, const Block *parks) { return tell<void *>(0x619180, room, 0u, 0u, parks, 6u, 0x13056b0u, field(self, LAND)); });
    field<void *>(self, SCENE) = made_in(0x3a0, [self](void *room) { return tell<void *>(0xa4c810, room, 0u, 0u, field(self, WATER), field(self, LAND)); });
    field<void *>(self, TREES) = made_in(0x4018c, [](void *room) { return tell<void *>(0x6b4c00, room, 0u, 0u); });
    field<void *>(self, SHOWN) = made_in(0x24, [](void *room) {
        const float from[2] = {0, 0}, to[2] = {1, 1};
        return tell<void *>(0x6a3b60, room, from, to, -1);
    });
    for (const uint32_t what : (const uint32_t[]){0x200001d, 0x200006b})
        for (const uint32_t with : (const uint32_t[]){0x200002a, 0x2000036}) {
            uint32_t room[16];
            tell(0xbd34e0, self + 0x16c, tell(0xbd1940, room, 0x2000042u, what, with, 0u));
        }
    of(0x43a0c0, self);
    // the pictures that things mirror
    const auto mirrored = [](const char *name, uint32_t picture) {
        const Text its(made_by(0xbcfb10, name));
        tell(0x4377e0, tell<void *>(0xbdf1a0, at<void *>(0x13d0e04), &its.block), 0u, &picture);
    };
    const auto kept = [](uint32_t function) { return of(function, at<void *>(0x1103b6c)); };
    mirrored("ShinyEnvMap", kept(0x426140));
    mirrored("ChromeEnvMap", kept(0x426170));
    mirrored("WaterEnvMap", kept(0x4261a0));
    void *const shadows = field<void *>(self, 0xb4);
    mirrored("HorizonShadowMap", **(field<uint16_t>(shadows, 0x30) ? **(uint32_t ****)((uint8_t *)shadows + 0x34) : nullptr));
    const auto device = [] { return alone<void *>(0x425920); };
    const uint32_t light = tell(0x9fea10, device(), 0u, 4u);
    at(0x10ec710) = light;
    tell(0x9fca40, device(), light);
    if (!at(0x12f8084)) made_in(0x54, [](void *room) { return tell<void *>(0x659770, room, 0u); });
    tell(0x659510, at<void *>(0x12f8084), field(self, WATER), field(self, LAND), field(self, TREES));
    // the weather, the sky and who looks at them
    field<void *>(self, WEATHER) = made_in(0x15c, [](void *room) { return tell<void *>(0x9bff50, room, 0u, 0u); });
    tell(0x6b1330, field<void *>(self, WEATHER), 4u, at(0x12f83f0));
    of(0x6b0990, field<void *>(self, WEATHER));
    of(0x435dc0, field<void *>(self, WATER), field(self, LAND));
    field<void *>(self, SKY) = made_in(0x1b0, [self](void *room) { return tell<void *>(0x62ca40, room, 0u, 0u, field(self, LAND)); });
    float *const screen = &field<float>(at<void *>(0x12f83f0), 0x7c);
    tell(0x6b1640, field<void *>(self, SCENE), 6u, at(0x12f83f0), screen);
    of(0x4368b0, field<void *>(self, 0x64));
    of(0x43a730, self);
    float *const shown = field<float *>(self, SHOWN);
    shown[4] = shown[5] = 0;
    shown[6] = shown[7] = 1;
    ((int32_t *)shown)[8] = -1;
    const float *const seen = &field<float>(at<void *>(0x12f83f0), 0x7c);
    shown[0] = shown[1] = 0;
    shown[2] = seen[2] - seen[0];
    shown[3] = seen[3] - seen[1];
    // the map, as large as its squares
    const auto squares = [](void *its) {
        if (!(field<uint8_t>(its, 0x2c) & 1)) of(0x800860, its);
        return its;
    };
    if (!at(0x1311650)) {
        made_in(0x98, [](void *room) { return tell<void *>(0x8d63a0, room, 0u, 0u, 0u); });
        squares(at<void *>(0x1311650));
        tell(0x8d41b0, at<void *>(0x1311650), 0x5au, 0x5au);
    }
    const uint8_t *const all = field<const uint8_t *>(squares(at<void *>(0x1311650)), 0x54);
    const float *const sizes = (const float *)(all + 0xc);   // (where it starts; how large a square is)
    const float area[4] = {sizes[0], sizes[1], (float)((Exact)sizes[2] * all[4] + sizes[0]), (float)((Exact)sizes[3] * all[5] + sizes[1])};
    void *const map = made_in(0x570, [&area](void *room) { return tell<void *>(0x4a0470, room, 0u, area); });
    field<void *>(self, MAP) = map;
    at<void *>(0x12f4b0c) = map;
    field<int32_t>(self, 0x358) = -1;
    Text music;
    {
        const Text ours(text_or_none(alone<const char *>(0xc03a80)));
        joined(ours.block, &music.block, "music");
    }
    tunes_loaded(self, music.block);
}

// ---- a window of things for sale ------------------------------------------------------------------------------------------------
struct Chosen {   // a reference to what is chosen, let go at the end
    uint32_t words[5];
    explicit Chosen(uint32_t function, void *thing) { tell(function, thing, words); }
    ~Chosen() {
        words[0] = 0xf26ae0;
        forget((uint8_t *)words);
    }
    uint8_t *part(uint32_t id) { return part_of(&words[1], id); }
};
template <class F> void sorted_by_name(int32_t count, F all) {   // (each thing's own place may move between looks)
    for (int32_t last = count - 1; last >= 0; last--)
        for (int32_t i = 0; i < last; i++) {
            uint8_t *const one = all()[i], *const next = all()[i + 1];
            bool is_after;
            {
                Text next_its, its;
                const uint8_t by_case = 0;
                const Block *const second = ask<Block *>(next + 0x40, 8, &next_its.block);
                const Block *const first = ask<Block *>(one + 0x40, 8, &its.block);
                is_after = tell<int32_t>(0xcd5640, (void *)&by_case, first, second) > 0;
            }
            if (!is_after) continue;
            uint8_t **const pair = all() + i;
            uint8_t *const moved = pair[0];
            pair[0] = pair[1];
            all()[i + 1] = moved;
        }
}
uint8_t *__fastcall sale_window_made(uint8_t *self, void *, uint8_t *maker, Block *name, uint8_t *sale) {
    g_repeats_s++;
    enum : uint32_t { HEARS = 0xf8, OWN = 0x118, ITEMS = 0x120, STALLS = 0x144, WAYS = 0x168, WAY_IS = 0x18c, SALE = 0x190, KEPT = 0x194, ROOM = 0x198, COUNT = 0x19c };
    uint8_t *&own = at<uint8_t *>(0x13060ac);
    const auto begun = [&](const Block *called) { tell(0x6d5380, self, maker ? maker : own, called, sale); };
    if (name) {
        {
            Text start(text_or_none(field<const char *>(own, 8))), then, whole;
            text_shared(*name, *joined(*joined(start.block, &then.block, ":"), &whole.block, *name));
        }
        begun(name);
    } else {
        Text its;
        begun(tell<Block *>(0x41c740, &its.block, own));
    }
    tell(0x6af6c0, self + HEARS, self);
    field(self, 0) = 0xf653d8, field(self, 4) = 0xf653c4, field(self, HEARS) = 0xf65398, field(self, OWN) = 0xf6538c, field(self, OWN + 4) = 0xf65388;
    const auto list_made = [self, &own](uint32_t place, const char *called) {
        uint8_t *list = nullptr;
        if (void *const room = memory(0x578)) {
            Text its(wide_text(called)), found;
            list = tell<uint8_t *>(0x69f710, room, 0u, tell<Block *>(0x6a39d0, &found.block, &its.block, self, own));
            field<uint8_t *>(self, place) = list;
        } else field<uint8_t *>(self, place) = nullptr;
        tell(0x6af710, self + place + 4, inside(field<uint8_t *>(self, place), 0x104), self + HEARS);
    };
    list_made(ITEMS, "ItemsListBox");
    list_made(STALLS, "StallsListBox");
    list_made(WAYS, "ModeListBox");
    field<void *>(self, WAY_IS) = nullptr;
    if (void *const room = memory(0x130)) {
        const GameTextRef way("NumItemsBoughtCondition_Mode");
        field<void *>(self, WAY_IS) = tell<void *>(0x6ab4e0, room, 0u, 0u, &way, 0x210u);
    }
    field<uint8_t *>(self, SALE) = sale;
    field(self, ROOM) = 0x100;
    field<void *>(self, KEPT) = memory_alloc_aligned(0x400);
    field<int32_t>(self, COUNT) = 0;
    made_known(maker, 0x13060ac, 0x1305c0c, OWN);

    // what a row of a list says; and the row of what is chosen, which is the first when nothing was
    const auto filled = [self](uint8_t *list, int32_t count, uint8_t *chosen, uint32_t reference, auto all, auto other_name) {
        uint8_t *const rows = (uint8_t *)inside(list, 0x104);
        tell(0x6a0b20, rows, count);
        int32_t row = 0;
        for (int32_t i = 0; i < count; i++) {
            uint8_t *const one = all()[i];
            if (!one) continue;
            Text its;
            ask(one + 0x40, 8, &its.block);
            bool is_missing;
            {
                const Text missing(wide_text("<missing data>"));
                is_missing = !tell(0xbce970, &its.block, &missing.block);
            }
            if (is_missing) other_name(its, one, i);
            text_shared(field<Block *>(rows, 0x1c8)[i], its.block);
            of(0x6a0560, rows);
            if (one == chosen) row = i;
            else if (!chosen) {
                chosen = one;
                uint8_t *const its_reference = field<uint8_t *>(self, SALE) + reference;
                forget(its_reference);
                refer(its_reference, of<uint8_t *>(0x805700, one));
            }
        }
        tell(0x6a0040, rows, row);
    };
    const auto told = [self](uint32_t list) { tell(0x6b1330, field<void *>(self, list), 6u, self); };
    {
        uint8_t *const goods = at<uint8_t *>(0x1342788);   // (all there are that somebody sells)
        struct { uint8_t **all; int32_t room; } sold = {(uint8_t **)memory_alloc_aligned(200 * 4), 200};
        int32_t count = 0;
        const auto one_of_them = [goods](int32_t i) { return tell<uint8_t *>(0xa2af00, goods, i); };
        for (int32_t i = 0; i < field<int32_t>(goods, 0x1c); i++) {
            if (field<int32_t>(field<void *>(one_of_them(i), 0xbc), 0x40) <= 0) continue;
            if (sold.room < count + 1) tell(0x46c500, &sold, count + 0x40);
            sold.all[count] = one_of_them(i);
            count++;
        }
        const auto all = [&sold] { return sold.all; };
        sorted_by_name(count, all);
        {
            Chosen now(0x6dfad0, field<void *>(self, SALE));
            filled(field<uint8_t *>(self, ITEMS), count, now.part(0x13427a0), 0x7c, all, [goods](Text &to, uint8_t *, int32_t i) {
                Text other;
                text_shared(to.block, *tell<Block *>(0xa2c660, goods, &other.block, i));
            });
            told(ITEMS);
        }
        if (sold.all) memory_free_aligned(sold.all);
    }
    {
        tell(0x4a1950, at<void *>(0x12f4b1c), self + OWN + 4);
        const auto all = [self] { return field<uint8_t **>(self, KEPT); };
        sorted_by_name(field<int32_t>(self, COUNT), all);
        Chosen now(0x6dfb10, field<void *>(self, SALE));
        filled(field<uint8_t *>(self, STALLS), field<int32_t>(self, COUNT), now.part(0x12f4b34), 0x90, all, [](Text &to, uint8_t *stall, int32_t) {
            const uint16_t *const words = of<const uint16_t *>(0x4a0d30, stall);
            let_go(to.block);
            to.block = wide_or_none(words);
        });
        told(STALLS);
    }
    uint8_t *const ways = field<uint8_t *>(self, WAYS) + 0x104;
    tell(0x6a0b20, ways, 3);
    for (int32_t i = 0; i < 3; i++) {
        Text its;
        const Block *const called = of<Block *>(0x6dfb50, &its.block, i);
        text_shared(field<Block *>(ways, 0x1c8)[i], *called);
        of(0x6a0560, ways);
    }
    tell(0x6a0040, ways, field(field<void *>(self, SALE), 0x78));
    told(WAY_IS);
    told(WAYS);
    return self;
}

// ---- a tracked ride's trains ------------------------------------------------------------------------------------------------------
struct Seat {   // which train, which of its cars, which of the car's places; and who is in it
    int32_t train, car, place;
    uint8_t taken_by[0x1c];
};
static_assert(sizeof(Seat) == 0x28);
void __fastcall trains_made(uint8_t *self, void *, uint8_t is_wanted) {
    g_repeats_s++;
    enum : uint32_t { STATION = 0x364, KIND = 0x38c, EVENLY = 0x390, SEATS = 0x3d0, WANTED = 0x3dc, TRAINS = 0x6ac, COUNT = 0x6b0, NUMBER = 0x710, CALLED = 0x380 };
    if ((field<uint8_t>(self, 0xe4) & 1) || field<int32_t>(self, COUNT) > 0) return;
    const auto said = [](const Block &words, const char *title) {
        const Text its(wide_text(title));
        ((void(__fastcall *)(const Block *, const Block *))0x468450)(&words, &its.block);
    };
    of(0x5bad40, self + 0x3f0);
    if (field<int32_t>(field<void *>(self, 0x6f4), 8) <= 0) {
        const int32_t kind = field<int32_t>(self, KIND);
        if (kind == 9 || kind == 10 || kind == 13 || kind == 15) return;
        Text words;
        joined("No RideTrains for ", &words.block, field<Block>(self, CALLED));
        said(words.block, "No RideTrains");
    }
    const auto station = [self] { return kept_part<0x12f54e0>(self + STATION); };
    for (const uint32_t looked_at : (const uint32_t[]){0x59c780, 0x59c7e0, 0x59c840}) of(looked_at, station());
    if (!field(self, 0x70) && !is_wanted) return;
    if (!of(0x59c8a0, station())) return;
    int32_t &wanted = field<int32_t>(self, WANTED);
    const int32_t most = of<int32_t>(0x5a7240, self);
    if (wanted > most) wanted = most;
    if (wanted < 1 && !of<uint8_t>(0x5a0fc0, field<void *>(self, KIND))) of(0x5a1ad0, self);

    void *const trains = self + TRAINS;
    if (wanted > 0) {
        tell(0x5aec30, trains, wanted);
        int32_t left = wanted, made = 0;
        struct { int32_t *all, room; } sizes;   // (how many each stretch of the line takes)
        tell(0x5a24d0, &sizes, 0u);
        const auto first = [&] { return of<void *>(0x59b030, station()); };
        const auto next = [](void *stretch) { return of<void *>(0x5d49d0, stretch); };
        int32_t n = 0;
        for (void *stretch = first(); stretch; stretch = next(stretch)) {
            tell(0x5a2510, &sizes, n + 1);
            const int32_t its = tell<int32_t>(0x5e4760, stretch, wanted);
            sizes.all[n++] = its;
        }
        const bool is_even = field<uint8_t>(self, EVENLY) && wanted > 1;
        const auto put = [&](void *stretch, int32_t how_many, int32_t size) {
            const int32_t done = tell<int32_t>(0x5e4970, stretch, trains, made, how_many, size, (uint32_t)is_even);
            left -= done;
            made += done;
            return done > 0;
        };
        const auto one_by_one = [self] { return of<uint8_t>(0x5a1760, self) != 0; };
        if (one_by_one()) {   // (one to each stretch in turn, for as long as one is taken)
            for (bool any = true; any && left > 0;) {
                any = false;
                const int32_t *size = sizes.all;
                for (void *stretch = first(); stretch && left > 0; stretch = next(stretch)) any |= put(stretch, 1, *size++);
            }
        } else {
            const int32_t *size = sizes.all;
            for (void *stretch = first(); stretch && left > 0; stretch = next(stretch)) {
                put(stretch, left, *size++);
                if (!one_by_one()) break;
            }
        }
        const int32_t *size = sizes.all;
        for (void *stretch = first(); stretch; stretch = next(stretch)) tell(0x5da7a0, stretch, *size++);
        wanted = made;
        tell(0x5aec30, trains, made);
        if (sizes.all) memory_free_aligned(sizes.all);
    } else tell(0x5aec30, trains, 0);

    const auto count = [self] { return field<int32_t>(self, COUNT); };
    const auto train = [self](int32_t i) { return kept_part<0x12f537c>(field<uint8_t *>(self, TRAINS) + i * 0x1c + 4); };
    int32_t seats = 0;
    for (int32_t i = 0; i < count(); i++) {
        const int32_t its = of<int32_t>(0x5636a0, train(i));
        if (its < 1) {
            Text words;
            {
                Text ride, then, numbered_;
                const Block *const start = joined(*joined("TrackedRide: ", &ride.block, field<Block>(self, CALLED)), &then.block, ", RideTrain: ");
                joined(*joined_bytes(*start, &numbered_.block, field<Block>(self, NUMBER)), &words.block, " has no seats");
            }
            said(words.block, "RideTrain with no seats");
        }
        seats += its;
    }
    // each seat, with nobody in it
    tell(0x5aeda0, self + SEATS, seats);
    int32_t n = 0;
    for (int32_t i = 0; i < count(); i++)
        for (int32_t car = 0; car < field<int32_t>(train(i), 0xc4); car++)
            for (int32_t place = 0; place < field<int32_t>(tell<void *>(0x561240, train(i), car), 0x7b4); place++, n++) {
                Seat &seat = field<Seat *>(self, SEATS)[n];
                seat.train = i, seat.car = car, seat.place = place;
                kept_anew<true>(seat.taken_by, 0xf32724, nullptr, 0x4c5240);
            }
    ask(self, 0xd4);
    for (int32_t i = 0; i < count(); i++) {
        ask(train(i), 0x20, 1e-5f);
        ask(train(i), 0x24, 1e-5f);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xcbec90[] = {0xa1, 0xc4, 0x45, 0x0f, 0x01, 0x83, 0xec, 0x10, 0x85, 0xc0, 0x53, 0x55, 0x56, 0x57};
REWRITE("RepeatsS::SourceRead", 0xcbec90, first_0xcbec90, (&source_read), &g_repeats_s);
static const uint8_t first_0xbe0a50[] = {0x83, 0xec, 0x3c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0x22, 0xbe, 0xff, 0xff};
REWRITE("RepeatsS::StatesTidied", 0xbe0a50, first_0xbe0a50, (&states_tidied), &g_repeats_s);
static const uint8_t first_0x43b0b0[] = {0x6a, 0xff, 0x68, 0x89, 0x8c, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsS::WorldSetUp", 0x43b0b0, first_0x43b0b0, (&world_set_up), &g_repeats_s);
static const uint8_t first_0x6e0ab0[] = {0x6a, 0xff, 0x68, 0x69, 0x4c, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsS::SaleWindowMade", 0x6e0ab0, first_0x6e0ab0, (&sale_window_made), &g_repeats_s);
static const uint8_t first_0x5af800[] = {0x6a, 0xff, 0x68, 0xde, 0x33, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsS::TrainsMade", 0x5af800, first_0x5af800, (&trains_made), &g_repeats_s);
