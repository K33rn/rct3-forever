// The effect files' language read: what each of the grammar's rules does with what was said (samplers, stages, passes, shaders, texture
// styles, downgrades and the values given for their states), over the tables the grammar was made into. The words come from the scanner
// (0xC11160, repeats_f.cpp).
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzzn;

template <class T = uint32_t> T &in(void *of, int32_t offset) { return *(T *)((uint8_t *)of + offset); }
using Said = uint32_t;   // what a word or a rule came to: a number, a name, an object or a value
enum : uint32_t { WORD_SAID = 0x13e32dc, NO_NAME = 0xf264ad };

// ---- the language's objects -------------------------------------------------------------------------------------------------------------------------------------------
struct Value {
    uint16_t holders, sort;              // (its sort: what it is, and how many of them)
    int32_t where;                       // (0: its own; 1: a global one's; 2: a parameter's)
    void *of;
};
static_assert(sizeof(Value) == 0xc);
void *library() { return at<void *>(0x13e3318); }
void *heap() { return (uint8_t *)library() + 4; }
template <class T = uint8_t> T *taken(uint32_t size) { return tell<T *>(0xca1eb0, heap(), 4u, size); }
void given_back(void *memory) { tell(0xca1f80, heap(), memory); }
void let_go(Value *value) {
    if (!value || --value->holders) return;
    of(0xc09bf0, value);
    given_back(value);
}
char *copied(const char *text) {
    if (!text) text = (const char *)NO_NAME;
    uint32_t size = 0;
    while (text[size++]) {}
    char *const to = taken<char>(size);
    for (uint32_t i = 0; i < size; i++) to[i] = text[i];
    return to;
}
struct Link { Link *next, *before; };
void put_first(void *object, uint32_t link, Link *list) {
    Link *const one = (Link *)(uintptr_t)((uint32_t)(uintptr_t)object + link);
    one->next = list->next;
    list->next->before = one;
    one->before = list;
    list->next = one;
}

// what is being read: the objects not yet at their ends, and the parameters of the last of them
enum Open : uint32_t { SAMPLER = 0x1118, STAGE = 0x111c, PASS = 0x1120, PIXEL_SHADER = 0x1124, SHADER = 0x1128, DOWNGRADE = 0x112c, TEXTURE_STYLE = 0x1130, VERTEX_SHADER = 0x1134 };
struct Reading {
    void *known;                         // what has been read before
    uint8_t unknown[0x100c];
    uint32_t names;                      // +0x1010
    Said parameters[0x20];               // +0x1014
    Value *values[0x20];                 // +0x1094
    int32_t many;                        // +0x1114
    uint8_t *open[8];                    // +0x1118
    uint8_t *with_parameters;            // +0x1138
    uint8_t *&one(Open which) { return in<uint8_t *>(this, which); }
    void has_parameter(Said name, Value *value) {
        parameters[many] = name;
        values[many] = value;
        many++;
    }
    void has_no_parameters() { with_parameters = nullptr, names = 0, many = 0; }
};
static_assert(__builtin_offsetof(Reading, open) == 0x1118);
Reading &reading() { return *at<Reading *>(0x13e32f4); }

struct Kind { uint32_t begun, found, made_from; uint32_t words; };   // (the last: which words the scanner knows within one)
Kind kind_of(Open which) {
    switch (which) {
    case SAMPLER: return {0xc0f850, 0xc0ccf0, 0xc0e1b0, 6};
    case STAGE: return {0xc0f940, 0xc0cd50, 0xc0e4c0, 7};
    case PASS: return {0xc10e30, 0xc0cdb0, 0xc10ca0, 8};
    case PIXEL_SHADER: return {0xc0fa30, 0xc0ce10, 0xc10940, 9};
    case SHADER: return {0xc12400, 0xc0ce70, 0xc110e0, 0xb};
    case DOWNGRADE: return {0xc12680, 0xc0ced0, 0xc12600, 0};
    case TEXTURE_STYLE: return {0xc0fae0, 0, 0, 0};
    case VERTEX_SHADER: break;
    }
    return {0xc0fb50, 0, 0, 0xa};
}
void begun(Open which, Said name) { tell(kind_of(which).begun, &reading(), name); }
void begun_with_name(Open which, Said name) {
    begun(which, name);
    reading().with_parameters = reading().one(which);
}
void words_of(Open which) { tell(0xc0ae30, nullptr, kind_of(which).words); }
void words_within(uint32_t condition) { tell(0xc0ae30, nullptr, condition); }
void words_as_before() {
    int32_t &depth = at<int32_t>(0x13e330c);
    if (--depth < 0) {
        ((int(__cdecl *)(uint32_t, uint32_t, const char *))0xddd594)(0x10fe718, 0xfaf974, "start-condition stack underflow");
        ((void(__cdecl *)(int))0xddf1f9)(2);
        __builtin_unreachable();
    }
    at(0x13e3300) = at<const uint32_t *>(0x13e3314)[depth] * 2 + 1;
}
Said at_its_end(Open which) {
    uint8_t *&one = reading().one(which);
    const Said it = (Said)(uintptr_t)one;
    one = nullptr;
    return it;
}
Said at_its_end_with_parameters(Open which) {
    const Said it = at_its_end(which);
    reading().has_no_parameters();
    return it;
}
void values_let_go(void *values) {
    if (!values) return;
    of(0xc0d460, values);
    given_back(values);
}
// one of a name known already, with the values given for its parameters; or a new one
void made_from(Open which, Said name, Said with) {
    Reading &all = reading();
    const Kind kind = kind_of(which);
    uint8_t *&one = all.one(which);
    one = tell<uint8_t *>(kind.found, all.known, name);
    if (one) one = which == DOWNGRADE ? tell<uint8_t *>(kind.made_from, one, with, 0u) : tell<uint8_t *>(kind.made_from, one, with);
    if (!one) tell(kind.begun, &all, 0u);
    values_let_go((void *)(uintptr_t)with);
}

// a program, held by those that use it
void let_go_program(int32_t *program) {
    if (!program || --*program) return;
    of(0xc0a750, program);
    given_back(program);
}
void uses_program(Open which, uint32_t place, int32_t *program) {
    int32_t *&used = in<int32_t *>(reading().one(which), place);
    let_go_program(used);
    used = program;
    if (program) {
        ++*program;
        let_go_program(program);
    }
}
int32_t *program_written(Said source) {
    void *const made = taken<void>(0x18);
    return made ? tell<int32_t *>(0xc0a7c0, made, NO_NAME, source) : nullptr;
}

// ---- what is said of a state ---------------------------------------------------------------------------------------------------------------------------------------
Value *value_of(const void *said, uint32_t sort) { return tell<Value *>(0xc0aee0, (void *)said, sort); }
enum Setting : uint32_t { SAMPLER_SET = 0xc0d780, STAGE_SET = 0xc0d880, PASS_SET = 0xc0da10, SHADER_SET = 0xc0db10 };
void set(Setting how, Open which, uint32_t state, Said to) { tell(how, reading().one(which) + 0x18, state, to); }
void set_stage(uint32_t state, const Said *said, uint32_t sort) {
    uint8_t *const stage = reading().one(STAGE);
    Value *const value = value_of(said, sort);
    tell(STAGE_SET, stage + 0x18, state, value);
    let_go(value);
}
enum : uint32_t { AN_OPERATION = 0x23, AN_ARGUMENT = 0x20, A_WHOLE_NUMBER = 2 };
// what a stage does with its colours or its transparency, and with which arguments
void operation(const Said *said, int32_t length, uint32_t state) {
    set_stage(state, said + 1 - length, AN_OPERATION);
    if (length == 9) set_stage(state + 1, said - 5, AN_ARGUMENT);
    if (length >= 7) set_stage(state + 2, said - 3, AN_ARGUMENT);
    if (length >= 5) set_stage(length == 5 ? state + 2 : state + 3, said - 1, AN_ARGUMENT);
}
// (a state that a texture has already is left as it is when a parameter is given for it)
bool is_set_already(const Value *value, Open which, uint32_t place) { return value && value->where && in(in<void *>(reading().one(which), (int32_t)place), 4); }
struct WithTransparency { uint32_t state, own; };
const WithTransparency BLENDS[] = {{4, 0x16}, {7, 0x17}, {9, 0x18}, {14, 0x19}};   // (the state for the transparency alone that goes with one)
uint32_t transparency_state(uint32_t state) {
    for (uint32_t i = 0; i < 4; i++)
        if (BLENDS[i].state == state) return BLENDS[i].own;
    return 0;
}

// ---- the rules that say one of a few things -----------------------------------------------------------------------------------------------------------------------------
struct Means { uint8_t is; uint8_t many; uint16_t rules[19]; };
const Means MEANINGS[] = {
    {0x00, 15, {34, 35, 61, 62, 69, 137, 235, 257, 285, 292, 304, 357, 358, 362, 399}},
    {0x01, 19, {21, 32, 33, 38, 63, 138, 199, 219, 236, 258, 286, 293, 298, 299, 302, 329, 359, 360, 363}},
    {0x02, 14, {22, 39, 60, 64, 83, 139, 200, 232, 259, 300, 308, 330, 334, 361}},
    {0x03, 11, {23, 40, 59, 65, 140, 201, 233, 301, 310, 331, 364}},
    {0x04, 11, {24, 41, 66, 84, 158, 202, 234, 306, 335, 369, 370}},
    {0x05, 10, {25, 42, 68, 141, 197, 220, 237, 312, 336, 365}},
    {0x06, 8, {26, 43, 142, 198, 241, 283, 337, 366}},
    {0x07, 8, {29, 44, 159, 204, 238, 277, 338, 367}},
    {0x08, 8, {30, 45, 85, 143, 205, 239, 278, 339}},
    {0x09, 7, {27, 86, 160, 206, 240, 279, 340}},
    {0x0a, 7, {28, 67, 87, 144, 203, 242, 341}},
    {0x0b, 5, {31, 88, 145, 208, 342}},
    {0x0c, 4, {89, 146, 207, 343}},
    {0x0d, 4, {90, 147, 209, 344}},
    {0x0e, 5, {91, 161, 210, 284, 345}},
    {0x0f, 5, {92, 148, 211, 287, 346}},
    {0x10, 7, {93, 149, 212, 291, 316, 326, 347}},
    {0x11, 7, {94, 150, 213, 288, 314, 327, 332}},
    {0x12, 6, {95, 151, 289, 320, 328, 348}},
    {0x13, 5, {96, 152, 290, 322, 349}},
    {0x14, 4, {97, 153, 318, 350}},
    {0x15, 5, {98, 154, 280, 324, 351}},
    {0x16, 3, {36, 99, 281}},
    {0x17, 3, {37, 100, 282}},
    {0x18, 2, {101, 352}},
    {0x19, 2, {102, 353}},
    {0x1a, 3, {103, 155, 354}},
    {0x1b, 3, {104, 156, 333}},
    {0x1c, 2, {105, 157}},
    {0x1d, 1, {106}},
    {0x1e, 1, {368}},
    {0x1f, 1, {372}},
    {0x20, 2, {305, 373}},
    {0x21, 3, {303, 371, 374}},
    {0x22, 2, {309, 375}},
    {0x23, 1, {311}},
    {0x24, 2, {307, 376}},
    {0x25, 2, {107, 313}},
    {0x30, 1, {317}},
    {0x31, 1, {315}},
    {0x32, 1, {321}},
    {0x33, 1, {323}},
    {0x34, 1, {319}},
    {0x35, 1, {325}},
};
const Means *meaning_of(uint32_t rule) {
    for (const Means *one = MEANINGS; one < MEANINGS + sizeof(MEANINGS) / sizeof(*MEANINGS); one++)
        for (uint32_t i = 0; i < one->many; i++)
            if (one->rules[i] == rule) return one;
    return nullptr;
}
// the rules for a thing read to its end: put with the others, any of its name taken out first
struct Finished { uint32_t taken_out, and_from, list, link, name; bool may_be_none; };
const Finished FINISHED[] = {   // (from rule 3 on)
    {0xc0cf30, 0, 0x14c, 0x34, 4, false}, {0xc0ced0, 0, 0x134, 0x34, 4, false}, {0xc0ce70, 0, 0x11c, 0x48, 4, false}, {0xc0cdb0, 0, 0xec, 0xb0, 4, false},
    {0xc0ce10, 0, 0x104, 0x6c, 4, true}, {0xc0cd50, 0, 0xd4, 0x80, 4, false}, {0xc0ccf0, 0, 0xbc, 0x4c, 4, false}, {0xc0cc30, 0xc0cc90, 0x8c, 4, 0x10, true},
    {0xc0cc30, 0xc0cc90, 0xa4, 4, 0x10, true}, {0xc0cbd0, 0, 0x74, 4, 0x10, true}, {0xc0cf90, 0, 0x164, 0x18, 4, true},
};
void finished(const Finished &how, void *one) {
    void *const all = library();
    if (!one && how.may_be_none) return;
    tell(how.taken_out, all, in(one, (int32_t)how.name));
    if (how.and_from) tell(how.and_from, all, in(one, (int32_t)how.name));
    put_first(one, how.link, in<Link *>(all, (int32_t)how.list));
}

uint32_t in_255ths(Said number) { return (uint32_t)whole((Exact)__builtin_bit_cast(float, number) * 255.0f); }
Said several(const Said *said) {   // (of a sort, as many as were said, up to 128)
    const uint32_t many = said[-1] < 0x80 ? said[-1] : 0x80;
    return (many + 0x7f) << 8 | said[-3];
}
Value *as_sort(Value *value, Said sort) { return tell<Value *>(0xc0cff0, value, sort); }
// `use` with the value as one of that sort: as it is, or made one first; it is let go then
template <class Use> void with_sort(Value *value, Said sort, Use use) {
    if (!value) return;
    if ((uint16_t)sort == value->sort) use(value);
    else if (Value *const other = as_sort(value, sort)) use(other), let_go(other);
    let_go(value);
}
void parameter_added(Value *value) {
    struct List { Value **all; int32_t many; } &list = in<List>(reading().with_parameters, 8);
    const int32_t many = list.many++;
    Value **const all = taken<Value *>((uint32_t)(many + 1) * 4);
    if (Value **const before = list.all) {
        for (int32_t i = 0; i < many; i++) all[i] = before[i];
        given_back(before);
    }
    list.all = all;
    all[many] = value;
    if (value) value->holders++;
    let_go(value);
}

// ---- what each rule does: `said` is the last of its words, `length` how many it has --------------------------------------------------------------------------------------
Said ruled(uint32_t rule, const Said *said, int32_t length) {
    const auto thing = [&](int32_t which) { return (uint8_t *)(uintptr_t)said[which]; };
    const auto value = [&](int32_t which) { return (Value *)(uintptr_t)said[which]; };
    const auto is = [](const void *it) { return (Said)(uintptr_t)it; };
    const Said first = said[1 - length];
    if (rule >= 3 && rule <= 13) return finished(FINISHED[rule - 3], thing(0)), first;
    if (rule >= 174 && rule <= 189) return tell(0xc0fcc0, reading().one(PIXEL_SHADER), rule - 174, said[0]), first;
    if (const Means *const it = meaning_of(rule)) return it->is;
    switch (rule) {
    case 14: case 16: case 18: case 20:
        operation(said, length, 2);
        if (length > 3) words_as_before();
        return first;
    case 50: case 51: case 53: case 55: case 57:
        operation(said, length, 0xa);
        if (length > 3) words_as_before();
        return first;
    case 15: case 17: case 19: case 52: case 54: case 56: words_within(4); return first;

    // colours
    case 46: case 48: return ((in_255ths(said[-5]) | 0xffffff00) << 8 | in_255ths(said[-3])) << 8 | in_255ths(said[-1]);
    case 47: case 49: return ((in_255ths(said[-1]) << 8 | in_255ths(said[-7])) << 8 | in_255ths(said[-5])) << 8 | in_255ths(said[-3]);

    // constants, globals, files included
    case 58: {
        if (!said[0]) return 0;
        uint8_t *made = nullptr;
        if (Value *const its = as_sort(value(0), (said[-3] & 0xffff0000) | (uint8_t)said[-3])) {
            made = taken(0x1c);
            if (made) {
                in(made, 0) = 0xfaf9c0;
                in<void *>(made, 0xc) = made;
                tell(0xc0a620, made + 0x10, said[-2]);
                made[0x18] = 0;
                in(made, 4) = in(made, 8) = 0;
                in<Value *>(made, 0x14) = its;
                its->holders++;
            }
            let_go(its);
        }
        let_go(value(0));
        return is(made);
    }
    case 79: return __builtin_bit_cast(Said, (float)(int32_t)said[0]);
    case 81: {
        uint8_t *const made = taken(0x1c);
        if (!made) return 0;
        const uint16_t sort = (uint16_t)said[-1];
        in(made, 0) = 0xfafaac;
        in<void *>(made, 0xc) = made;
        in<char *>(made, 0x10) = copied((const char *)(uintptr_t)said[0]);
        in(made, 4) = in(made, 8) = 0;
        Value *const its = taken<Value>(0xc);
        its->holders = 1, its->sort = sort, its->where = 1, its->of = made;
        in<Value *>(made, 0x14) = its;
        in(made, 0x18) = 0;
        return is(made);
    }
    case 82: {
        void *const made = taken(0x1c);
        const Said it = made ? tell(0xc0ba00, made, said[-3], said[-2], said[0]) : 0;
        let_go(value(0));
        return it;
    }
    case 111: {
        uint8_t *const made = taken(0x18);
        if (!made) return 0;
        in(made, 0) = 1;
        in<void *>(made, 0xc) = made;
        in<char *>(made, 0x10) = copied((const char *)(uintptr_t)said[-1]);
        in<char *>(made, 0x14) = copied((const char *)(uintptr_t)said[0]);
        return is(made);
    }

    // parameters
    case 109: case 379: return said[-2] | 0x100;
    case 110: case 380: return several(said);
    case 112: {
        Value *const its = taken<Value>(0xc);
        its->holders = 1, its->sort = (uint16_t)said[-1], its->where = 2, its->of = nullptr;
        reading().has_parameter(said[0], its);
        return is(its);
    }
    case 113: {   // (with what it is when none is given)
        const uint16_t sort = (uint16_t)said[-3];
        Value *otherwise = value(0);
        if (otherwise) {
            if (!otherwise->where) otherwise = as_sort(otherwise, said[-3]);
            else if (otherwise->where < 0 || otherwise->where > 2 || otherwise->sort != sort) otherwise = nullptr;
        }
        Value *const its = taken<Value>(0xc);
        its->sort = sort, its->of = otherwise, its->holders = 1, its->where = 2;
        reading().has_parameter(said[-2], its);
        let_go(value(0));
        return is(its);
    }
    case 116: case 117: parameter_added(value(0)); return first;

    // downgrades and texture styles
    case 70: begun_with_name(DOWNGRADE, said[0]); return first;
    case 71: return at_its_end_with_parameters(DOWNGRADE);
    case 72: made_from(DOWNGRADE, said[-3], said[-1]); return at_its_end(DOWNGRADE);
    case 73: made_from(DOWNGRADE, said[-3], said[-1]); return first;
    case 74: case 76: return at_its_end(DOWNGRADE);
    case 75: begun(DOWNGRADE, 0); return first;
    case 78:
        if (uint8_t *const one = thing(-2)) {
            Value *const its = value(0);
            let_go(in<Value *>(one, 0x40));
            in<Value *>(one, 0x40) = its;
            if (its) its->holders++;
            put_first(thing(-2), 0x34, in<Link *>(reading().one(TEXTURE_STYLE), 0x2c));
        }
        let_go(value(0));
        return first;
    case 254:
        if (said[0]) put_first(thing(0), 0x48, in<Link *>(reading().one(DOWNGRADE), 0x2c));
        return first;
    case 296: case 297:
        tell(0xc09d40, reading().one(TEXTURE_STYLE) + 0x10, said[0]);
        let_go(value(0));
        return first;
    case 355: begun_with_name(TEXTURE_STYLE, said[0]); return first;
    case 356: {
        const Said style = at_its_end(TEXTURE_STYLE);
        put_first(thing(-1), 0x34, in<Link *>((void *)(uintptr_t)style, 0x2c));
        reading().has_no_parameters();
        return style;
    }

    // passes
    case 118: begun_with_name(PASS, said[0]); return first;
    case 119: words_of(PASS); return first;
    case 120: words_as_before(); return at_its_end_with_parameters(PASS);
    case 122: case 123: case 124: case 125: {   // (its two shaders, in either order)
        const auto shaded_by = [&](uint32_t place, int32_t which) {
            void *&its = in<void *>(reading().one(PASS), (int32_t)place);
            uint8_t *const by = thing(which);
            if (its) ask(its, 0, 1u);
            its = by;
        };
        if (rule >= 124) shaded_by(rule == 124 ? 0xc0 : 0xbc, -1);
        shaded_by(rule == 122 || rule == 125 ? 0xc0 : 0xbc, 0);
        return first;
    }
    case 127: put_first(thing(-1), 0x80, in<Link *>(reading().one(PASS), 0xa8)); return first;
    case 128: made_from(PASS, said[-3], said[-1]); return at_its_end(PASS);
    case 129: made_from(PASS, said[-3], said[-1]); words_of(PASS); return first;
    case 130: case 132: words_as_before(); return at_its_end(PASS);
    case 131: begun(PASS, 0); words_of(PASS); return first;
    case 134:
        set(PASS_SET, PASS, said[-2], said[0]);
        let_go(value(0));
        return first;
    case 135:
        set(PASS_SET, PASS, said[-2], said[0]);
        if (const uint32_t own = transparency_state(said[-2])) {
            const uint32_t none = 0;
            const struct { uint16_t sort; const uint32_t *what; } off = {A_WHOLE_NUMBER, &none};
            tell(0xc10650, reading().one(PASS) + 0x18, own, &off);
        }
        let_go(value(0));
        return first;
    case 136:
        set(PASS_SET, PASS, said[-4], said[0]);
        if (const uint32_t own = transparency_state(said[-4])) set(PASS_SET, PASS, own, said[-2]);
        let_go(value(-2));
        let_go(value(0));
        return first;

    // pixel shaders
    case 162: begun_with_name(PIXEL_SHADER, said[0]); return first;
    case 163: words_of(PIXEL_SHADER); return first;
    case 164: words_as_before(); return at_its_end_with_parameters(PIXEL_SHADER);
    case 166: made_from(PIXEL_SHADER, said[-3], said[-1]); return at_its_end(PIXEL_SHADER);
    case 167: begun(PIXEL_SHADER, 0); words_of(PIXEL_SHADER); return first;
    case 168: words_as_before(); return at_its_end(PIXEL_SHADER);
    case 169:
        if (int32_t *const program = tell<int32_t *>(0xc0cbd0, reading().known, said[0])) uses_program(PIXEL_SHADER, 0x78, program);
        return first;
    case 170: uses_program(PIXEL_SHADER, 0x78, program_written(said[0])); return first;
    case 171:
        tell(0xc0a6e0, inside(thing(0), 4), said[-2]);
        put_first(thing(0), 0x4c, in<Link *>(reading().one(PIXEL_SHADER), 0x2c));
        return first;
    case 192: {
        uint8_t *const made = taken(0x20);
        if (made) {
            in(made, 0) = 0xfaf9c4;
            in<void *>(made, 0xc) = made;
            tell(0xc0a620, made + 0x10, said[-3]);
            in(made, 0x18) = said[-1], in(made, 0x14) = said[-4], in(made, 0x1c) = said[0];
            in(made, 4) = in(made, 8) = 0;
        }
        put_first(made, 4, in<Link *>(reading().one(PIXEL_SHADER), 0x64));
        return first;
    }
    case 214:
        with_sort(value(0), said[-3], [&](Value *its) {
            void *made = taken(0x1c);
            if (made) made = tell<void *>(0xc0a8d0, made, said[-2], its, (uint32_t)(said[-4] != 0));
            put_first(made, 4, in<Link *>(reading().one(PIXEL_SHADER), 0x48));
        });
        return first;
    case 218: {
        uint8_t *const shader = reading().one(PIXEL_SHADER);
        in(shader, 0x7c) = of(0xc47120, thing(0));
        return first;
    }

    // samplers
    case 221: begun_with_name(SAMPLER, said[0]); return first;
    case 222: words_of(SAMPLER); return first;
    case 223: words_as_before(); return at_its_end_with_parameters(SAMPLER);
    case 224: made_from(SAMPLER, said[-3], said[-1]); return at_its_end(SAMPLER);
    case 225: made_from(SAMPLER, said[-3], said[-1]); words_of(SAMPLER); return first;
    case 226: case 228: words_as_before(); return at_its_end(SAMPLER);
    case 227: begun(SAMPLER, 0); words_of(SAMPLER); return first;
    case 230:
        set(SAMPLER_SET, SAMPLER, 0, said[0]);
        set(SAMPLER_SET, SAMPLER, 1, said[0]);
        let_go(value(0));
        return first;
    case 231:
        if (!(said[-2] == 3 && is_set_already(value(0), SAMPLER, 0x30)) && !(said[-2] == 4 && is_set_already(value(0), SAMPLER, 0x2c))) set(SAMPLER_SET, SAMPLER, said[-2], said[0]);
        let_go(value(0));
        return first;

    // shaders
    case 243: begun_with_name(SHADER, said[0]); return first;
    case 244: words_of(SHADER); return first;
    case 245: words_as_before(); return at_its_end_with_parameters(SHADER);
    case 247: put_first(thing(-1), 0xb0, in<Link *>(reading().one(SHADER), 0x40)); return first;
    case 248: made_from(SHADER, said[-3], said[-1]); return at_its_end(SHADER);
    case 249: made_from(SHADER, said[-3], said[-1]); words_of(SHADER); return first;
    case 250: case 252: words_as_before(); return at_its_end(SHADER);
    case 251: begun(SHADER, 0); words_of(SHADER); return first;
    case 256:
        set(SHADER_SET, SHADER, said[-2], said[0]);
        let_go(value(0));
        return first;

    // stages
    case 260: begun_with_name(STAGE, said[0]); return first;
    case 261: words_of(STAGE); return first;
    case 262: words_as_before(); return at_its_end_with_parameters(STAGE);
    case 263: made_from(STAGE, said[-3], said[-1]); return at_its_end(STAGE);
    case 264: made_from(STAGE, said[-3], said[-1]); words_of(STAGE); return first;
    case 265: case 267: words_as_before(); return at_its_end(STAGE);
    case 266: begun(STAGE, 0); words_of(STAGE); return first;
    case 269: case 271: words_within(3); return first;
    case 270: case 272: words_as_before(); return first;
    case 273:
        set(STAGE_SET, STAGE, 0, said[0]);
        set(STAGE_SET, STAGE, 1, said[0]);
        let_go(value(0));
        return first;
    case 274: words_within(5); return first;
    case 275:
        words_as_before();
        set(STAGE_SET, STAGE, 0x14, said[0]);
        let_go(value(0));
        return first;
    case 276:
        if (!(said[-2] == 6 && is_set_already(value(0), STAGE, 0x58)) && !(said[-2] == 14 && is_set_already(value(0), STAGE, 0x38))) set(STAGE_SET, STAGE, said[-2], said[0]);
        let_go(value(0));
        return first;

    // values
    case 381: { const uint32_t none = 0; return is(value_of(&none, 2)); }
    case 382: return is(value_of(said, 0x1d));
    case 383: return is(value_of(said, 8));
    case 384: return is(value_of(said, 2));
    case 385: return is(value_of(said, 1));
    case 386: return is(value_of(said, 3));
    case 387: return is(value_of(said, 6));
    case 388: return is(value_of(said, 0x1e));
    case 389: return is(value_of(said, 0x20));
    case 390: return is(value_of(said, 0x21));
    case 391: return is(value_of(said, 0x1f));
    case 392: return is(value_of(said, 0x22));
    case 393: return is(value_of(said, 0x24));
    case 394: return is(value_of(said, 4));
    case 396: {   // (a parameter's or a global one's, by its name)
        Value *const named = tell<Value *>(0xc0fc50, &reading(), said[0]);
        if (named) named->holders++;
        return is(named);
    }
    case 397: case 398: {
        const Said both = of(rule == 397 ? 0xc0aff0 : 0xc0b0e0, value(-3), value(-1));
        let_go(value(-3));
        let_go(value(-1));
        return both;
    }
    case 108: case 377: case 378: case 395: case 400: return said[0];
    case 401: {
        uint32_t *const list = taken<uint32_t>(8);
        if (list) list[0] = list[1] = 0;
        tell(0xc09d40, list, said[0]);
        let_go(value(0));
        return is(list);
    }
    case 402: {
        const Said list = said[-2];
        tell(0xc09d40, thing(-2), said[0]);
        let_go(value(0));
        return list;
    }

    // vertex shaders
    case 403: begun_with_name(VERTEX_SHADER, said[0]); return first;
    case 404: words_of(VERTEX_SHADER); return first;
    case 405: words_as_before(); return at_its_end_with_parameters(VERTEX_SHADER);
    case 407:
        tell(0xc0fc00, &reading(), said[-3], said[-1]);
        values_let_go(thing(-1));
        return at_its_end(VERTEX_SHADER);
    case 408: begun(VERTEX_SHADER, 0); words_of(VERTEX_SHADER); return first;
    case 409: words_as_before(); return at_its_end(VERTEX_SHADER);
    case 410:
        if (int32_t *const program = tell<int32_t *>(0xc0cbd0, reading().known, said[0])) uses_program(VERTEX_SHADER, 0x24, program);
        return first;
    case 411: uses_program(VERTEX_SHADER, 0x24, program_written(said[0])); return first;
    case 412:
        with_sort(value(0), said[-3], [&](Value *its) { tell(0xc0bc90, reading().one(VERTEX_SHADER), said[-2], its, (uint32_t)(said[-4] != 0)); });
        return first;
    case 416: {
        uint8_t *const shader = reading().one(VERTEX_SHADER);
        in(shader, 0x40) = of(0xc47160, thing(0));
        return first;
    }
    }
    return first;
}

// ---- 0xc12770 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// the tables: for a state and the next word, the state after it or (below zero) the rule that ends here
enum : int32_t { NO_WAY = -572, AN_ERROR = -265, LAST_WAY = 0x45d, AT_THE_END = 2, NOT_READ = -2, NOT_A_WORD = 2, LAST_WORD = 0x1e3, FIRST_ROOM = 200, MOST_ROOM = 10000 };
int32_t table(uint32_t which, int32_t i) { return ((const int16_t *)(uintptr_t)which)[i]; }
bool is_way(int32_t way, int32_t word) { return way >= 0 && way <= LAST_WAY && table(0xfad858, way) == word; }
int32_t way_on(int32_t way) { return table(0xfacf98, way); }
int32_t first_way(int32_t state) { return table(0xfac940, state); }

int __cdecl effects_read() {
    g_repeats_zzzn++;
    int16_t own_states[FIRST_ROOM];
    Said own_said[FIRST_ROOM];
    int16_t *states = own_states;
    Said *said = own_said;
    int32_t room = FIRST_ROOM, last = 0, state = 0;
    int32_t &next = at<int32_t>(0x13e32d0), &mistakes = at<int32_t>(0x13e32ec);
    mistakes = 0;
    next = NOT_READ;
    const auto ended = [&](int came_to) {
        if (states != own_states) ((void(__cdecl *)(void *))0xdddc77)(states);
        return came_to;
    };
    for (;; last++) {
        states[last] = (int16_t)state;
        if (last >= room - 1) {
            const uint32_t many = (uint32_t)last + 1;
            if ((uint32_t)room >= MOST_ROOM) return ended(2);
            room = room * 2 < MOST_ROOM ? room * 2 : MOST_ROOM;
            int16_t *const more = ((int16_t * (__cdecl *)(uint32_t))0xdde1d8)((uint32_t)room * 6 + 3);
            if (!more) return ended(2);
            Said *const more_said = (Said *)((uint8_t *)more + ((uint32_t)room * 2 + 3) / 4 * 4);
            for (uint32_t i = 0; i < many; i++) more[i] = states[i];
            for (uint32_t i = 0; i < many; i++) more_said[i] = said[i];
            ended(0);
            states = more, said = more_said;
            if (last >= room - 1) return ended(1);
        }

        // what to do: on to another state with the next word, or a rule whose words are all there
        int32_t rule = 0;
        if (first_way(state) != NO_WAY) {
            if (next == NOT_READ) next = ((int32_t(__cdecl *)())0xc11160)();
            if (next < 0) next = 0;
            const int32_t word = !next ? 0 : next <= LAST_WORD ? ((const uint8_t *)0xfab668)[next] : NOT_A_WORD;
            const int32_t way = first_way(state) + word;
            if (is_way(way, word)) {
                const int32_t to = way_on(way);
                if (to > 0) {
                    if (to == AT_THE_END) return ended(0);
                    if (next) next = NOT_READ;
                    said[last + 1] = at(WORD_SAID);
                    state = to;
                    continue;
                }
                rule = to == AN_ERROR ? 0 : -to;
            } else {
                rule = ((const uint16_t *)0xfac2e8)[state];
            }
        } else {
            rule = ((const uint16_t *)0xfac2e8)[state];
        }
        if (rule) {
            const int32_t length = ((const uint8_t *)0xfac140)[rule];
            const Said it = ruled((uint32_t)rule, said + last, length);
            last -= length;
            said[last + 1] = it;
            const int32_t made = ((const uint16_t *)0xfabdf8)[rule];
            const int32_t before = states[last];
            const int32_t way = table(0xfaccc4, made) + before;
            state = is_way(way, before) ? way_on(way) : table(0xfac66c, made);
            continue;
        }

        // a mistake: nothing in the language goes on after one. (The game puts together what it would say of it, and says nothing.)
        mistakes++;
        return ended(1);
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc12770[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xef, 0xf7, 0xe9, 0x00, 0x64};
REWRITE("RepeatsZZZN::EffectsRead", 0xc12770, first_0xc12770, (&effects_read), &g_repeats_zzzn);
