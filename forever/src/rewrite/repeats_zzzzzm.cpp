// More of the kind before: things ended with all that they hold, texts asked about and put together, pictures found anew, a place kept in a pool, values
// copied, windows told that they are chosen, colours given in turn, sounds kept once, a path walked, a map made for the land, a grid of another size.
#include "exact_math.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

volatile long g_repeats_zzzzzm;

template <class R = uint32_t> R called(uint32_t function) { return ((R(__cdecl *)())function)(); }
Block wide_letters(const char *from) { return from ? wide_text(from) : no_wide_text(); }
Block byte_letters(const char *from) { return from ? made_by(0xbcfb10, from) : ((Block(__fastcall *)(uint32_t))0xbd0520)(1); }
enum : uint32_t { DEVICE = 0x13d0db8, DRAWN = 0x1408b88, DRAWS_WITH = 0xac, DRAWS = 0x44, TEXTS = 0x1303cfc };
struct Listed { Listed *next, *prev; uint8_t *thing; };
Listed *or_none(Listed *one) { return one && one->next ? one : nullptr; }   // (the last of a list is its end)
void after(Listed *place, Listed *one) {
    one->next = place->next;
    place->next->prev = one;
    one->prev = place;
    place->next = one;
}
void shared_less(void *its) {   // counted in it, sixteen bits; its second function ends it
    if (!--in<uint16_t>(its, 4)) ask(its, 4);
}
void shared_less_by(void *its) {   // (or its first)
    if (!--in<uint16_t>(its, 4)) ask(its, 0, 1u);
}
void many_ended(void *all, uint32_t size, uint32_t ender) {   // how many there are is kept before them
    uint32_t *const start = (uint32_t *)all - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(all, size, *start, ender);
    freed(start);
}
void *many_made(uint32_t many, uint32_t size, uint32_t maker, uint32_t ender) {
    uint32_t *const start = (uint32_t *)room_for_many(many * size + 4);
    if (!start) return nullptr;
    *start = many;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))0xddcf99)(start + 1, size, many, maker, ender);
    return start + 1;
}
void freed_there(void *self, uint32_t which) {
    if (void *const its = in<void *>(self, which)) freed(its);
}
void gives_nothing(void *library, uint32_t place) {   // a place of a library that nothing is found in any more
    Source none;
    looks_in(library, place, of<void *>(0xbd9ad0, &none));
}
const char *ended(Block &bytes) {   // a text in bytes, with a zero after it
    const uint32_t length = bytes->length;
    if (bytes->room <= length || bytes->bytes[length]) {
        tell(0xbd02b0, &bytes, length);
        bytes->bytes[bytes->length] = 0;
    }
    return bytes->bytes;
}
Block shared(Block text) {
    text->holders++;
    return text;
}
uint32_t size_of_sound(uint8_t kind, uint8_t times) {
    enum : uint32_t { SIZES = 0x10f2ba8 };
    if (!times) return at<uint32_t>(SIZES + kind * 4);
    if (times == 1) return 16;
    return times > 0x7f ? (times - 0x7f) * at<uint32_t>(SIZES + kind * 4) + 4 : 0;
}

// ---- 0x9fc4b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall kit_ended(uint8_t *self) {
    g_repeats_zzzzzm++;
    enum : uint32_t { LIBRARY = 0x1c, ENTRIES = 0x54, SECOND = 0x58, MANY = 0x60, THIRD = 0x64, FOURTH = 0x98, SHARED = 0x88, FILE = 0x8c, SIZE = 0x30, NAME = 8 };
    tables_set(self, {{0, 0xf86c6c}, {4, 0xf86c64}, {0xc, 0xf86c60}});
    if (void *const file = in<void *>(self, FILE)) {
        of(0xbe69d0, file);
        destroyed(file);
    }
    if (void *const its = in<void *>(self, SHARED)) {
        if (in(its, 4) == 1) ask(its, 0, 1u);
        else in(its, 4)--;
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++)
        if (void *const name = in<void *>(in<uint8_t *>(self, ENTRIES) + i * SIZE, NAME)) destroyed(name);
    deleted(in<void *>(self, 0x7c));
    deleted(in<void *>(self, 0x70));
    deleted(in<void *>(self, 0x78));
    {
        const FilesHeld held;
        gives_nothing(self + LIBRARY, 1);
        gives_nothing(self + LIBRARY, 0);
    }
    freed_there(self, FOURTH), in(self, FOURTH) = 0;
    freed_there(self, THIRD), in(self, THIRD) = 0;
    freed_there(self, ENTRIES);
    freed_there(self, SECOND);
    of(0xbd99e0, self + LIBRARY);
    of(0x440ed0, self + 0xc);
    of(0xcd2b50, self + 4);
    in(self, 0) = 0xf2694c;
}

// ---- 0x968370 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __stdcall batch_told(uint8_t *const *all, int32_t many) {   // the names of its entries, one after another
    g_repeats_zzzzzm++;
    enum : uint32_t { NAME = 0x1c, LINE = 0xf7e6dc };
    Text names(wide_text(""));
    for (int32_t i = 0; i < many; i++) {
        const Text its(shared(in<Block>(all[i], NAME)));
        added(names.block, its.block);
    }
    ((void(__cdecl *)(uint32_t, uint32_t, const char *, ...))0x496c60)(5, 0x28, words(LINE), letters_of(names.block));
}

// ---- 0x6f7140 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall window_ended(uint8_t *self) {   // and what it was made for
    g_repeats_zzzzzm++;
    enum : uint32_t { WINDOW = 0x70, REFERENCE_SIZE = 0x14, REFERENCE_ENDED = 0x40f730, TEXT = 0x11c };
    const auto list_ended = [self](uint32_t which) {
        if (void *const all = in<void *>(self, which)) many_ended(all, REFERENCE_SIZE, REFERENCE_ENDED);
        in(self, which) = 0;
    };
    tables_set(self, {{0, 0xf67738}, {4, 0xf67734}, {0x40, 0xf67714}, {0x64, 0xf67794}});
    if (void *const window = in<void *>(in<void *>(self, WINDOW + 4), 0xc)) {
        ask(window, 0, 1u);
        forget(self + WINDOW);
        refer(self + WINDOW, called<uint8_t *>(0x805750));
    }
    of(0x6f5880, self);
    deleted(in<void *>(self, 0xa0));
    deleted(in<void *>(self, 0xa4));
    list_ended(0x128);
    let_go(in<Block>(self, TEXT));
    list_ended(0x114);
    list_ended(0xfc);
    reference_gone(self, 0x84);
    reference_gone(self, WINDOW);
    of(0xcd2b50, self + 0x64);
    of(0x6d5fa0, self);
}

// ---- 0xb83140 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pictures_anew(uint8_t *self) {   // of a model's looks: each made of its own two again, or the plain one
    g_repeats_zzzzzm++;
    enum : uint32_t { MODEL = 0xa4, MANY = 6, NAMES = 0x30, LOOKS = 0x60, FROM = 0x68, COLOURS = 0x54, DRAWN_BY = 0xac, STATES = 0x13d0944, SHAPE = 0x2c };
    struct Look { void **picture; void *state; };
    uint8_t *const model = *in<uint8_t **>(self, MODEL);
    const uint32_t many = in<uint16_t>(model, MANY);
    const auto look = [self](uint32_t i) -> Look & { return in<Look *>(self, LOOKS)[i]; };
    for (uint32_t i = 0; i < many; i++) {
        const uint32_t name = in<const uint32_t *>(model, NAMES)[i];
        const auto found = [=](uint32_t kind) {
            Found its;
            return in<void *>(tell<void *>(kind, &its, name, self + FROM, 1u), 8);
        };
        void **const was = look(i).picture;
        if (was) {
            void *const state = look(i).state;
            if (!--in<uint16_t>(state, 0x12)) ask(state, 0, 1u);
            look(i).state = nullptr;
            look(i).picture = nullptr;
        }
        if (look(i).state) continue;
        if (!look(i).picture) {
            void *const coloured = found(0x703a90), *const plain = found(0x403f30);
            if (coloured && plain) {
                void *const room = memory(4);
                look(i).picture = room ? tell<void **>(0xcc1f30, room, coloured, in(plain, SHAPE), in(self, COLOURS), in(self, COLOURS + 4), in(self, COLOURS + 8), 0u) : nullptr;
            }
        }
        void *picture = look(i).picture ? of<void *>(0xcc1c60, *look(i).picture) : nullptr;
        if (!picture) picture = found(0x403f30);
        if (!at(STATES)) called(0xbc0e70);
        void *const state = of<void *>(0x475440, at<void *>(STATES), picture);
        tell(0xc1aba0, in<void *>(self, DRAWN_BY), i, state);
        look(i).state = state;
        if (was) {
            of(0xcc2090, was);
            destroyed(was);
        }
    }
}

// ---- 0x40fdd0 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall step_shown(uint8_t *self, uint32_t, uint32_t) {   // on the list of what is to be done, with its text if it has one
    g_repeats_zzzzzm++;
    enum : uint32_t { OF = 0x20, SHOWN = 0x24, NAME = 0x28, LIST = 0x1306cd0 };
    void *const room = memory(0x30);
    void *const step = room ? tell<void *>(0x772590, room, in(self, OF), 5u, 0u) : nullptr;
    if (!step) return true;
    if (!at(LIST))
        if (void *const list = memory(0xe4)) tell(0x7b6180, list, 0u);
    tell(0x7b5010, at<void *>(LIST), step);
    const Text &name = in<Text>(self, NAME);
    {
        const Text none(wide_text(""));
        if (is_same(name, none)) return true;
    }
    const uint16_t *its;
    {
        const Bytes bytes(name.block);
        Found found;
        its = in<const uint16_t *>(tell<void *>(0x40f870, &found, &bytes, (uint32_t)TEXTS, 1u), 8);
    }
    if (!its) return true;
    void *const shown = memory(0x64);
    in<void *>(self, SHOWN) = shown ? tell<void *>(0x47cee0, shown, 0u, 2u, its, 0u) : nullptr;
    return true;
}

// ---- 0xcae870 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__thiscall name_in_archive(uint8_t *self, Block *to, uint32_t which) {   // the first or the second, as the game is run; none is an empty one
    g_repeats_zzzzzm++;
    enum : uint32_t { FIRST = 0x5c, SECOND = 0x60 };
    void *const archive = in<void *>(self, called<uint8_t>(0xbda0a0) ? FIRST : SECOND);
    if (archive) {
        Text its;
        *to = shared(*tell<const Block *>(0xc3c610, archive, &its.block, which));
    } else {
        const Text its(byte_letters(""));
        *to = shared(its.block);
    }
    return to;
}

// ---- 0x735d20 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Area { int32_t x, z, to_x, to_z; };
int32_t __thiscall group_begun(uint8_t *self, Area area, uint32_t, uint32_t, uint32_t from, uint32_t until, void *whose, int32_t kind, uint8_t is_whole) {   // its number; in a pool
    g_repeats_zzzzzm++;
    enum : uint32_t { POOL = 0xc, WHOSE = 0x7c, KEPT = 0xf2776c, FIRST_ROOM = 200 };
    struct Group {
        uint8_t is_there, unknown1[3];
        int32_t number;
        uint8_t has_kind, unknown9[3];
        int32_t kind;
        uint8_t unknown10[0x30];
        Area area;
        uint8_t unknown50[8];
        uint32_t from, until;
        uint8_t is_whole, unknown61[3];
        void *parts;
        uint32_t parts_many;
        uint32_t *one;
        int32_t one_many;
        uint32_t *other;
        int32_t other_many;
        uint8_t unknown7c[0x1c];
    };
    static_assert(sizeof(Group) == 0x98 && offsetof(Group, area) == 0x40 && offsetof(Group, one) == 0x6c && offsetof(Group, other) == 0x74);
    struct Pool { Group *all; const int32_t *unused; int32_t many, room; } &pool = in<Pool>(self, POOL);
    if (pool.many >= pool.room) tell(0x735850, &pool, pool.room > 0 ? pool.room * 2u : (uint32_t)FIRST_ROOM);
    const int32_t which = pool.unused[pool.room - pool.many - 1];
    pool.all[which].is_there = 1;
    pool.many++;
    Group &its = pool.all[which];
    its.has_kind = kind >= 0;
    its.number = which;
    its.kind = kind;
    tell(0x843950, &its.area, &area);
    its.from = from, its.until = until, its.is_whole = is_whole;
    if (its.parts) {
        freed(its.parts);
        its.parts = nullptr;
    }
    its.parts_many = 0;
    const auto emptied = [&its](uint32_t *&all, int32_t &many) {   // one for each of its squares
        const int32_t squares = (its.area.to_z - its.area.z + 1) * (its.area.to_x - its.area.x + 1);
        if (all) {
            freed(all);
            all = nullptr;
        }
        if (squares) all = (uint32_t *)room_for_many(squares * 4);
        many = squares;
    };
    emptied(its.one, its.one_many);
    emptied(its.other, its.other_many);
    kept_anew((uint8_t *)&its + WHOSE, KEPT, whose, 0x733a90);
    for (int32_t i = 0; i < its.one_many; i++) its.one[i] = 0, its.other[i] = 0;
    of(0x734400, &its);
    return which;
}

// ---- 0xe00920 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Value { uint16_t kind, unknown[3]; union { uint8_t byte; uint16_t half; uint32_t word; uint64_t both; const uint16_t *text; void *thing; }; };
static_assert(sizeof(Value) == 0x10);
struct Values { Value *all; uint32_t held, many, unknown; };
Values *__thiscall values_copied(Values *self, uint32_t many, const Value *from, uint32_t *result) {   // of a call to another program
    g_repeats_zzzzzm++;
    enum Kind : uint16_t { HALF = 2, WHOLE = 3, REAL = 4, DOUBLE = 5, MONEY = 6, DATE = 7, TEXT = 8, DISPATCH = 9, ERROR_CODE = 10, TRUTH = 11, THING = 13, BYTE = 17 };
    const uint32_t NO_MEMORY = 0x8007000e;
    const auto fails = [=](uint32_t with) {
        self->many = with;
        if (result) *result = NO_MEMORY;
    };
    self->unknown = 0, self->held = 0, self->many = many;
    if (!many) {
        self->all = nullptr;
        return self;
    }
    self->all = (Value *)memory(many * sizeof(Value));
    if (!self->all) {
        fails(0);
        return self;
    }
    for (uint32_t i = 0; i < self->many; i++) {
        Value &to = self->all[i];
        const Value &its = from[i];
        to.kind = its.kind;
        switch (its.kind) {
            case WHOLE: case REAL: case ERROR_CODE: to.word = its.word; break;
            case BYTE: to.byte = its.byte; break;
            case HALF: case TRUTH: to.half = its.half; break;
            case DOUBLE: case MONEY: case DATE: to.both = its.both; break;
            case TEXT:
                if (its.text) {   // (a copy is made, but what is kept is the one that was given)
                    const uint16_t length = its.text[-1];
                    uint16_t *const copy = (uint16_t *)memory(length * 2 + 2);
                    if (copy) {
                        copy[0] = length;
                        memcpy(copy + 1, its.text, length * 2);
                    } else fails(i);
                }
                to.text = its.text;
                break;
            case DISPATCH: case THING:
                to.thing = its.thing;
                ((uint32_t(__stdcall *)(void *))(*(void ***)its.thing)[1])(its.thing);
                break;
        }
    }
    return self;
}

// ---- 0x643b10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall screen_ended(uint8_t *self) {   // with the windows that it has
    g_repeats_zzzzzm++;
    enum : uint32_t { WINDOWS = 0x12c, OWN = 0x110, OWN_END = 0x12c, PLACE = 0x144, IS_ENDED = 0x152 };
    tables_set(self, {{0, 0xf49e40}, {4, 0xf49e28}, {0xd4, 0xf49e24}, {0xe8, 0xf49e10}, {0xf0, 0xf49de4}});
    self[IS_ENDED] = 1;
    while (Listed *const one = or_none(in<Listed *>(self, WINDOWS))) {
        unlink((Node *)one);
        if (void *const window = one->thing) {
            of(0x6af760, window);
            destroyed(window);
        }
        destroyed(one);
    }
    for (uint32_t which = OWN; which < OWN_END; which += 4) {
        deleted(in<void *>(self, which));
        in(self, which) = 0;
    }
    unlink((Node *)(self + PLACE));
    of(0x6b0150, self + 0xf0);
    of(0x6835a0, self + 0xe8);
    of(0x4676d0, self);
}

// ---- 0x463690 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t __thiscall bone_named(uint8_t *self, const Text *name) {   // Rota or Stat, and its number
    g_repeats_zzzzzm++;
    static const char *const KINDS[] = {(const char *)0xf2a874, (const char *)0xf2a86c};
    for (uint32_t kind = 0; kind < 2; kind++) {
        bool is_it;
        {
            Text its;
            is_it = tell(0xbcec90, part_of_text(name->block, &its.block, 0, 4), KINDS[kind]) == 0;
        }
        if (!is_it) continue;
        int32_t number;
        {
            Text its;
            number = ((int(__cdecl *)(const char *))0xdde5eb)(letters_of(*part_of_text(name->block, &its.block, 5, -1)));
        }
        return tell<uint8_t>(0x461a50, self, kind, number, 1u);
    }
    return false;
}

// ---- 0x5f6d70 ------------------------------------------------------------------------------------------------------------------------------------------------------
void *window_of(uint8_t *self) {   // (which these are told as a part of)
    uint8_t *const whole = self - 4;
    return whole ? self + 0x1c : nullptr;
}
void __thiscall leaving_asked(uint8_t *self, uint32_t then) {   // whether to, or back to the map of the career
    g_repeats_zzzzzm++;
    enum : uint32_t { GOES = 0x50, THEN = 0xf4, BOX = 0x5c, SAVES = 0x1342708, CAN_SAVE = 0xa4, NO_SAVING = 0x400 };
    in(self, THEN) = then;
    Block message = no_wide_text();
    {
        const LookedAt found(in(self, GOES) == 1 ? "FSM_ConfirmExitToCareerMap_Message" : "FSM_ConfirmExit_Message");
        let_go(message);
        message = words_of(found.ref);
    }
    uint8_t **const saves = at<uint8_t **>(SAVES);
    const uint32_t buttons = saves && *saves && (*saves)[CAN_SAVE] ? 3 : 3 | NO_SAVING;
    const Block start = wide_text(""), title = no_wide_text();
    box_asks(self + BOX, shared(message), title, window_of(self), (Buttons)buttons, start);
    let_go(message);
}

// ---- 0xa1cf10 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall chosen_known(uint8_t *self, uint8_t *window, uint8_t is_all) {   // by its name's beginning, for it and what it has
    g_repeats_zzzzzm++;
    enum : uint32_t { FLAGS = 0x94, OWNER = 0x3c, NAME = 0x20, OWN = 0x4c, ABOVE = 0x64, NAMES = 0x88 };
    enum : uint32_t { IS_CHOSEN = 0x20000, IS_FIRST = 0x40000, IS_SECOND = 0x80000 };
    struct Name { Text name; uint8_t is_first, is_second; };
    uint32_t &flags = in(window, FLAGS);
    const bool was = flags & IS_FIRST;
    flags &= ~(IS_CHOSEN | IS_FIRST | IS_SECOND);
    if (uint8_t *const owner = in<uint8_t *>(window, OWNER))
        if (in(owner, FLAGS) & IS_FIRST) flags |= IS_CHOSEN | IS_FIRST;
    if (!(flags & IS_CHOSEN))
        for (Listed *one = or_none(in<Listed *>(self, NAMES)); one; one = or_none(one->next)) {
            const Name &its = *(const Name *)one->thing;
            {
                Text beginning;
                if (tell(0xbce970, part_of_text(in<Block>(window, NAME), &beginning.block, 0, its.name.block->length), &its.name)) continue;
            }
            flags |= IS_CHOSEN;
            if (its.is_first) flags |= IS_FIRST;
            if (its.is_second) flags |= IS_SECOND;
        }
    if (!is_all && was == !!(flags & IS_FIRST)) return;
    for (const uint32_t which : (const uint32_t[]){OWN, ABOVE})
        for (Listed *one = or_none(in<Listed *>(window, which)); one; one = or_none(one->next))
            if (one->thing) chosen_known(self, one->thing, is_all);
}

// ---- 0xa3ebe0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall train_coloured(void *object, uint8_t how, const uint8_t (*pairs)[2], const uint8_t *thirds, int32_t many) {   // the engine first, then each car: all alike, in turn, or their parts in turn
    g_repeats_zzzzzm++;
    enum : uint32_t { TRAIN = 0x12f5544, CARS = 0x6b0, PARTS = 0x110 };
    enum How { ALIKE, CARS_IN_TURN, PARTS_IN_TURN };
    uint8_t *const train = object ? part_in(object, TRAIN) : nullptr;
    if (!train) return;
    uint32_t colours[3];
    int32_t which = 0;
    const auto chosen = [&](int32_t now) {
        which = now;
        colours[0] = pairs[which][0], colours[1] = pairs[which][1];
        colours[2] = thirds ? thirds[which] : colours[0];
    };
    const auto next = [&] { chosen((which + 1) % many); };
    chosen(0);
    tell(0x5a51a0, train, 0u, colours);
    const int32_t cars = in<int32_t>(train, CARS), parts = ask<int32_t>(train, PARTS);
    for (int32_t i = 0; i < cars; i++) {
        void *const car = tell<void *>(0x5a7300, train, i);
        for (int32_t j = 0; j < parts; j++) {
            tell(0x511d40, tell<void *>(0x561240, car, j), 0u, colours);
            if ((how & 3) == PARTS_IN_TURN) next();
        }
        if ((how & 3) == CARS_IN_TURN) next();
        else if (which) chosen(0);
    }
}

// ---- 0xbe0190 ------------------------------------------------------------------------------------------------------------------------------------------------------
struct Sound { void *whose; Block name; uint16_t code, at; };
Sound *__thiscall sound_kept(uint8_t *self, const Text *name, uint16_t code, const uint8_t *from) {   // once by its name: none if that is of another kind; all zeros if nothing is given
    g_repeats_zzzzzm++;
    enum : uint32_t { BYTES = 8, NAMES = 0x40 };
    struct Buffer { uint32_t many, unknown[2]; uint8_t *all; } &bytes = in<Buffer>(self, BYTES);
    Sound **const known = tell<Sound **>(0xbdd290, self + NAMES, name);
    if (known && *known) return (*known)->code == code ? *known : nullptr;
    const uint32_t place = bytes.many, size = size_of_sound((uint8_t)code, code >> 8);
    Sound *sound = (Sound *)memory(sizeof(Sound));
    if (sound) *sound = {self, shared(name->block), code, (uint16_t)place};
    {
        const Text key(byte_letters(ended(sound->name)));
        tell(0xbdf2d0, self + NAMES, &key, &sound);
    }
    if (from) {
        tell(0xbdf5f0, &bytes, bytes.many + size);
        for (uint32_t i = 0; i < size; i++) bytes.all[bytes.many++] = from[i];
    } else
        for (uint32_t i = 0; i < size; i++) {
            tell(0xbdf5f0, &bytes, bytes.many + 1);
            bytes.all[bytes.many++] = 0;
        }
    return sound;
}

// ---- 0xc2c7b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall shader_values_made(uint8_t *self) {   // all that a shader is given, a place for each: two of its own, where it stands, then the rest as they are at first
    g_repeats_zzzzzm++;
    struct Held { uint32_t unknown; float *values; uint32_t holders; };
    struct From { uint32_t unknown, own, unknown8[2], shape; int32_t many; const uint32_t *sizes; const void *const *first; uint32_t unknown20, names, others; };
    static_assert(offsetof(From, others) == 0x28);
    struct Shader { uint32_t unknown; float **values; const From *from; Held own, others; uint8_t *stands; void *names; Held *rest; } &its = *(Shader *)self;
    static_assert(offsetof(Shader, stands) == 0x24 && offsetof(Shader, rest) == 0x2c);
    const auto held = [](Held &one) {
        one.holders++;
        return one.values;
    };
    if (!its.from) return;
    tell(0xca4420, &its.own, its.from->own);
    tell(0xca4420, &its.others, its.from->others);
    void *const room = memory(0x4c);
    its.stands = room ? tell<uint8_t *>(0xca0700, room, its.from->shape) : nullptr;
    its.names = room_for_many(its.from->names * 4);
    const int32_t many = its.from->many;
    its.values = (float **)room_for_many(many * 4 + 0xc);
    its.values[0] = held(its.own);
    its.values[1] = held(its.others);
    its.values[2] = held(in<Held>(its.stands, 4));
    for (uint32_t i = 0; i < 16; i++) its.values[2][16 + i] = i % 5 ? 0.0f : 1.0f;
    if (many <= 0) {
        its.rest = nullptr;
        return;
    }
    its.rest = (Held *)many_made(many, sizeof(Held), 0xca43a0, 0xca43c0);
    for (int32_t i = 0; i < many; i++) {
        tell(0xca4420, &its.rest[i], its.from->sizes[i]);
        its.values[3 + i] = held(its.rest[i]);
        memcpy(its.values[3 + i], its.from->first[i], its.from->sizes[i] * 4);
    }
}

// ---- 0x7374b0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall pieces_ordered(uint8_t *self) {   // from the one that is at its beginning, each followed by the one that it leads to; ended if there is no first
    g_repeats_zzzzzm++;
    enum : uint32_t { PIECES = 0x44, LAST = 0x54, MANY = 0x5c, FIRST_AT = 0x68, WAITING = 0x10ef72c, PLACE = 0x20, X = 0x88, Z = 0x89, WAY = 0xd0 };
    static const struct { int8_t x, z; uint8_t back; } WAYS[] = {{-1, 0, 1}, {1, 0, 0}, {0, -1, 3}, {0, 1, 2}};
    const uint8_t NO_WAY = 4;
    Listed **const all = (Listed **)room_for_many(in(self, MANY) * 4);
    Listed *one = nullptr;
    uint32_t taken = 0;
    for (Listed *its = or_none(in<Listed *>(self, PIECES)); its;) {
        Listed *const next = or_none(its->next);
        all[taken++] = its;
        if (!one && !memcmp(its->thing + PLACE, in<const void *>(self, FIRST_AT), 8)) one = its;
        unlink((Node *)its);
        after(at<Listed *>(WAITING), its);
        its = next;
    }
    int32_t left = in<int32_t>(self, MANY);
    while (left) {
        if (!one) {
            if (left == in<int32_t>(self, MANY)) ask(self, 0, 1u);
            return;
        }
        unlink((Node *)one);
        after(in<Listed *>(self, LAST), one);
        for (int32_t i = 0; i < left; i++)
            if (all[i] == one) {
                all[i] = all[left - 1];
                break;
            }
        left--;
        uint8_t *const piece = one->thing;
        const uint8_t way = piece[WAY];
        uint8_t x = piece[X], z = piece[Z], back = NO_WAY;
        if (way < 4) x += WAYS[way].x, z += WAYS[way].z, back = WAYS[way].back;
        const uint32_t end = tell(0x728d70, piece, (uint32_t)way);
        one = nullptr;
        for (int32_t i = 0; i < left && !one; i++) {
            uint8_t *const its = all[i]->thing;
            if (its[X] == x && its[Z] == z && tell<uint8_t>(0x7291e0, its, (uint32_t)back, end)) one = all[i];
        }
    }
    freed(all);
}

// ---- 0xaac130 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall way_drawn(uint8_t *self) {   // from where to where one goes, the way that was found, and what it cost
    g_repeats_zzzzzm++;
    enum : uint32_t { IS_LIT = 0x1400304, LIGHT = 0x1400160, STANDS = 0xb8, PICTURE = 0x13d0e34, SHOWN = 0x124, FROM = 0x138, TO = 0x15c, WAY = 0x184, VISITED = 0x188 };
    enum : uint32_t { LOCKS = 8, UNLOCKS = 0xc, MANY_CORNERS = 0x40000000, GREEN = 0xff00b200, RED = 0xffff0000, NODE_SIZE = 0x24 };
    struct Way { uint8_t unknown[0x40]; uint8_t *nodes; int32_t many; float cost; };
    static_assert(offsetof(Way, cost) == 0x48);
    void *const device = at<void *>(DEVICE);
    if (at<uint8_t>(IS_LIT) & 1) of(0xcd75c0, (void *)LIGHT);
    ask(device, STANDS, 2u, 0x1400240u);
    ask(device, DRAWS_WITH, in(self, SHOWN), at(PICTURE));
    void *const corners = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(8, 0x1201, 3);
    void *const corner = ask<void *>(corners, LOCKS, 0u, 8u, 0u);
    void *const triangles = of<void *>(0xbffb60, (void *)12, 3);
    void *const index = ask<void *>(triangles, LOCKS, 0u, 12u, 0u);
    tell(0xaabdf0, self, 0u, corner, index, self + FROM, (uint32_t)GREEN);
    tell(0xaabdf0, self, 1u, corner, index, self + TO, (uint32_t)RED);
    ask(corners, UNLOCKS);
    ask(triangles, UNLOCKS);
    void *const drawn = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(3, corners, triangles, MANY_CORNERS, 0, 0, 0, 0, 0, 0);
    ask(device, DRAWS, drawn);
    shared_less_by(corners);
    shared_less_by(triangles);
    shared_less(drawn);
    const auto way = [self] { return in<const Way *>(self, WAY); };
    if (!way()) return;
    void *const lines = called<void *>(0x481560);
    for (int32_t i = 1; i < way()->many; i++) {
        uint8_t *const node = way()->nodes + (i - 1) * NODE_SIZE;
        float from[4], to[4];
        tell(0xac6000, node, from);
        tell(0xac6000, node + NODE_SIZE, to);
        tell(0x481620, lines, from, to, (uint32_t)GREEN, (uint32_t)RED);
    }
    const auto print = (void(__cdecl *)(uint32_t, uint32_t, const char *, ...))0x496c60;
    print(10, 10, words(0xf92aec), (double)way()->cost);
    print(11, 10, words(0xf92ad8), in(self, VISITED));
}

// ---- 0x6be5a0 ------------------------------------------------------------------------------------------------------------------------------------------------------
Block *__fastcall other_mark(Block *to) {   // none if the language's own begins with a comma, else a comma
    g_repeats_zzzzzm++;
    Text its;
    of(0x6bd830, &its, at(0x10ed6b8));
    const bool is_comma = own_letter(its.block, 0) && own_letter(its.block, 0) == ',';
    *to = wide_text(is_comma ? "" : ",");
    return to;
}

// ---- 0x5f9220 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall loading_asked(uint8_t *self, uint32_t which) {   // whether to save before it
    g_repeats_zzzzzm++;
    enum : uint32_t { TOLD = 0x40, IS_CHANGED = 0x44, BOX = 0x48, WHICH = 0x4c };
    in(self, WHICH) = which;
    ask(in<uint8_t *>(self, TOLD) + 4, 4, which);
    if (!in(self, IS_CHANGED)) return;
    const Text message(looked_up("FSM_SaveBeforeLoad_Message")), title(looked_up("FSM_SaveBeforeLoad_Title"));
    const Block start = wide_text(""), its_title = shared(title.block), its_message = shared(message.block);
    box_asks(in<void *>(self, BOX), its_message, its_title, window_of(self), YES_OR_NO, start);
}

// ---- 0x876fa0 ------------------------------------------------------------------------------------------------------------------------------------------------------
uint8_t *the_land() {   // made if there is none
    const auto land = [] { return at<uint8_t *>(0x1311650); };
    if (!land()) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        made_known(land());
        tell(0x8d41b0, land(), 0x5au, 0x5au);
    }
    uint8_t *const its = land();
    made_known(its);
    return its;
}
void __fastcall map_made(uint8_t *self) {   // of the land's size, every square to be done; then what is there already
    g_repeats_zzzzzm++;
    enum : uint32_t { SHAPE = 0x54, SIZE = 0x34, MAKER = 0x876210, ENDER = 0x876c60, THINGS = 0x58 };
    struct Map { uint8_t unknown[0x48]; int32_t wide, high; uint8_t *all; Area changed; } &map = *(Map *)self;
    static_assert(offsetof(Map, changed) == 0x54);
    const uint8_t *const shape = in<const uint8_t *>(the_land(), SHAPE);
    const int32_t high = shape[5], wide = shape[4], many = high * wide;
    if (many != map.high * map.wide) {
        if (map.all) many_ended(map.all, SIZE, ENDER);
        map.all = many > 0 ? (uint8_t *)many_made(many, SIZE, MAKER, ENDER) : nullptr;
    }
    for (int32_t i = 0; i < many; i++) {
        map.all[i * SIZE] = 0;
        of(0x876250, map.all + i * SIZE);
    }
    map.wide = wide, map.high = high;
    map.changed = {wide, high, 0, 0};
    if (wide > 0 && high > 0) {
        for (int32_t z = 0; z < high; z++)
            for (int32_t x = 0; x < wide; x++) map.all[(map.wide * z + x) * SIZE] = 1;
        map.changed = {0, 0, wide, high};
    }
    uint8_t *const things = called<uint8_t *>(0x841750);
    for (int32_t i = 0; i < in<int32_t>(things, THINGS); i++) tell(0x876660, self, tell(0x83fd30, things, i));
}

// ---- 0xac11d0 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall grid_resized(uint8_t **grid, int32_t x, int32_t z, int32_t to_x, int32_t to_z, int32_t new_x, int32_t new_z, int32_t new_to_x, int32_t new_to_z) {   // what is in both is kept
    g_repeats_zzzzzm++;
    enum : uint32_t { SIZE = 0x58, ENDER = 0xabed50 };
    const auto copied = [](uint8_t *to, const uint8_t *from) { tell(0xabedb0, to, from); };
    const int32_t wide = to_x - x + 1, new_wide = new_to_x - new_x + 1, many = (to_z - z + 1) * wide;
    struct { uint8_t *all; uint32_t many; } was = {};
    tell(0xac10c0, &was, many);
    for (int32_t i = 0; i < many; i++) copied(was.all + i * SIZE, *grid + i * SIZE);
    tell(0xabfec0, grid, (new_to_z - new_z + 1) * new_wide);
    const int32_t first_x = new_x > x ? new_x : x, last_x = new_to_x < to_x ? new_to_x : to_x, first_z = new_z > z ? new_z : z, last_z = new_to_z < to_z ? new_to_z : to_z;
    for (int32_t i = first_x; i <= last_x; i++)
        for (int32_t j = first_z; j <= last_z; j++) copied(*grid + ((j - new_z) * new_wide + i - new_x) * (int32_t)SIZE, was.all + ((j - z) * wide + i - x) * (int32_t)SIZE);
    if (was.all) many_ended(was.all, SIZE, ENDER);
}

// ---- 0xcae530 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall archives_ended(uint8_t *self) {   // whatever is of them is forgotten, and nothing is found in them any more
    g_repeats_zzzzzm++;
    enum : uint32_t { FIRST = 0x5c, SECOND = 0x60, NAMED = 0x24, LIBRARY = 0x64, OTHER = 0xa8, PLACE = 0xec, ENDS = 8 };
    tables_set(self, {{0, 0xfc0798}, {0x20, 0xfc0790}});
    void *const first = in<void *>(self, FIRST);
    const int32_t many = first ? of<int32_t>(0xc3abf0, first) : 0;
    for (int32_t i = 0; i < many; i++) tell(0xc36f50, called<void *>(0xc374c0), self, 1u, i);
    for (int32_t i = 0; i < many; i++) tell(0xcadb10, self, i);
    tell(0xbe8230, called<uint8_t *>(0xc374c0) + 0x1c, self + NAMED, 0u);
    unlink((Node *)(self + PLACE));
    ask(self + LIBRARY, ENDS, self + 0x9c);
    ask(self + OTHER, ENDS, self + 0xe0);
    void *const archive = in<void *>(self, called<uint8_t>(0xbda0a0) ? FIRST : SECOND);
    const uint32_t place = archive ? of(0xc3abe0, archive) : 0;
    gives_nothing(self + LIBRARY, place);
    gives_nothing(self + LIBRARY, place + 1);
    deleted(in<void *>(self, SECOND));
    deleted(in<void *>(self, FIRST));
    freed_there(self, 0x100);
    freed_there(self, 0xfc);
    of(0xbd99e0, self + OTHER);
    of(0xbd99e0, self + LIBRARY);
    of(0xbd99e0, self + NAMED + 4);
    let_go(in<Block>(self, NAMED));
    in(self, 0x20) = 0xf2ea14;
    of(0xc21040, self);
}

// ---- 0xa58130 ------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall design_told(uint8_t *self, uint32_t what, uint32_t) {   // true if it is one of its own
    g_repeats_zzzzzm++;
    enum What : uint32_t { FORGET = 0xc4765a, ASK, DONE };
    enum : uint32_t { WINDOW = 0xdc, DESIGN = 0x100, BOX = 0x104, FROM = 0x1d4, SHOWN = 0xe4, TITLE = 0x13051cc, MESSAGE = 0x12ff8e0 };
    if (what == DONE) {
        tell(0xa55900, self, of(0xa57210, self, in(self, FROM)));
        ask(self, SHOWN);
    } else if (what == ASK) {
        if (!in(self, DESIGN)) return true;
        const Text title(wide_or_none(at<const uint16_t *>(TITLE))), message(wide_or_none(at<const uint16_t *>(MESSAGE)));
        const Block start = wide_text(""), its_title = shared(title.block), its_message = shared(message.block);
        box_asks(self + BOX, its_message, its_title, self + WINDOW, YES_OR_NO, start);
    } else if (what == FORGET) {
        if (void *const design = in<void *>(self, DESIGN)) of(0xa56900, design);
    } else return false;
    return true;
}

// ---- 0x8c0b00 ------------------------------------------------------------------------------------------------------------------------------------------------------
void __fastcall land_drawn_ended(uint8_t *self) {   // the meshes of each of its parts
    g_repeats_zzzzzm++;
    enum : uint32_t { WIDE = 0x3c, HIGH = 0x3d, PARTS = 0x40, FIRST_MANY = 0x44, SECOND_MANY = 0x48 };
    struct Part { uint32_t unknown[3]; void *mesh, **first, **second, *triangles, *more; uint32_t unknown20; void *a, *b, *c; uint32_t unknown30; };
    static_assert(sizeof(Part) == 0x34 && offsetof(Part, c) == 0x2c);
    const auto all_less = [self](void **const &all, uint32_t many) {
        for (int32_t i = 0; i < in<int32_t>(self, many); i++)
            if (all[i]) shared_less(all[i]);
        freed(all);
    };
    in(self, 0) = 0xf7abf8;
    for (const uint32_t which : (const uint32_t[]){0x5c, 0x58, 0x54}) freed(in<void *>(self, which));
    int32_t which = 0;
    for (uint8_t z = 0; z < self[HIGH]; z++)
        for (uint8_t x = 0; x < self[WIDE]; x++) {
            Part &part = in<Part *>(self, PARTS)[which++];
            shared_less(part.mesh);
            shared_less(part.triangles);
            shared_less(part.more);
            freed(part.a);
            freed(part.b);
            all_less(part.first, FIRST_MANY);
            all_less(part.second, SECOND_MANY);
            freed(part.c);
        }
    for (const uint32_t its : (const uint32_t[]){0x64, 0x60, 0x40, 0x50, 0x4c, 0x74, 0x78}) freed(in<void *>(self, its));
    of(0x8c0080, self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x9fc4b0[] = {0x6a, 0xff, 0x68, 0xc5, 0x81, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::KitEnded", 0x9fc4b0, first_0x9fc4b0, (&kit_ended), &g_repeats_zzzzzm);
static const uint8_t first_0x968370[] = {0x6a, 0xff, 0x68, 0xab, 0xb8, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::BatchTold", 0x968370, first_0x968370, (&batch_told), &g_repeats_zzzzzm);
static const uint8_t first_0x6f7140[] = {0x6a, 0xff, 0x68, 0x10, 0x82, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::WindowEnded", 0x6f7140, first_0x6f7140, (&window_ended), &g_repeats_zzzzzm);
static const uint8_t first_0xb83140[] = {0x6a, 0xff, 0x68, 0x4b, 0x88, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::PicturesAnew", 0xb83140, first_0xb83140, (&pictures_anew), &g_repeats_zzzzzm);
static const uint8_t first_0x40fdd0[] = {0x6a, 0xff, 0x68, 0xec, 0x58, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::StepShown", 0x40fdd0, first_0x40fdd0, (&step_shown), &g_repeats_zzzzzm);
static const uint8_t first_0xcae870[] = {0x6a, 0xff, 0x68, 0xc1, 0x5a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::NameInArchive", 0xcae870, first_0xcae870, (&name_in_archive), &g_repeats_zzzzzm);
static const uint8_t first_0x735d20[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xd8, 0xd1, 0xe4, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::GroupBegun", 0x735d20, first_0x735d20, (&group_begun), &g_repeats_zzzzzm);
static const uint8_t first_0xe00920[] = {0x51, 0x8b, 0x44, 0x24, 0x08, 0x56, 0x57, 0x8b, 0xf1, 0x33, 0xff, 0x89, 0x74, 0x24};
REWRITE("RepeatsZZZZZM::ValuesCopied", 0xe00920, first_0xe00920, (&values_copied), &g_repeats_zzzzzm);
static const uint8_t first_0x643b10[] = {0x6a, 0xff, 0x68, 0x1a, 0x1f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::ScreenEnded", 0x643b10, first_0x643b10, (&screen_ended), &g_repeats_zzzzzm);
static const uint8_t first_0x463690[] = {0x6a, 0xff, 0x68, 0xf8, 0xbd, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::BoneNamed", 0x463690, first_0x463690, (&bone_named), &g_repeats_zzzzzm);
static const uint8_t first_0x5f6d70[] = {0x6a, 0xff, 0x68, 0xf1, 0x74, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::LeavingAsked", 0x5f6d70, first_0x5f6d70, (&leaving_asked), &g_repeats_zzzzzm);
static const uint8_t first_0xa1cf10[] = {0x6a, 0xff, 0x68, 0xa8, 0xa7, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::ChosenKnown", 0xa1cf10, first_0xa1cf10, (&chosen_known), &g_repeats_zzzzzm);
static const uint8_t first_0xa3ebe0[] = {0x83, 0xec, 0x24, 0x56, 0x8b, 0xf1, 0x85, 0xf6, 0x88, 0x54, 0x24, 0x04, 0x0f, 0x84};
REWRITE("RepeatsZZZZZM::TrainColoured", 0xa3ebe0, first_0xa3ebe0, (&train_coloured), &g_repeats_zzzzzm);
static const uint8_t first_0xbe0190[] = {0x6a, 0xff, 0x68, 0x13, 0xde, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::SoundKept", 0xbe0190, first_0xbe0190, (&sound_kept), &g_repeats_zzzzzm);
static const uint8_t first_0xc2c7b0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xe6, 0xff, 0xe9, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::ShaderValuesMade", 0xc2c7b0, first_0xc2c7b0, (&shader_values_made), &g_repeats_zzzzzm);
static const uint8_t first_0x7374b0[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x8b, 0xd9, 0x8b, 0x43, 0x5c, 0x56, 0xc1, 0xe0, 0x02};
REWRITE("RepeatsZZZZZM::PiecesOrdered", 0x7374b0, first_0x7374b0, (&pieces_ordered), &g_repeats_zzzzzm);
static const uint8_t first_0xaac130[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0xf6, 0x05, 0x04, 0x03, 0x40};
REWRITE("RepeatsZZZZZM::WayDrawn", 0xaac130, first_0xaac130, (&way_drawn), &g_repeats_zzzzzm);
static const uint8_t first_0x6be5a0[] = {0x6a, 0xff, 0x68, 0x8d, 0xfc, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::OtherMark", 0x6be5a0, first_0x6be5a0, (&other_mark), &g_repeats_zzzzzm);
static const uint8_t first_0x5f9220[] = {0x6a, 0xff, 0x68, 0xd1, 0x7b, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::LoadingAsked", 0x5f9220, first_0x5f9220, (&loading_asked), &g_repeats_zzzzzm);
static const uint8_t first_0x876fa0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x66, 0x34, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::MapMade", 0x876fa0, first_0x876fa0, (&map_made), &g_repeats_zzzzzm);
static const uint8_t first_0xac11d0[] = {0x6a, 0xff, 0x68, 0xe8, 0x85, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::GridResized", 0xac11d0, first_0xac11d0, (&grid_resized), &g_repeats_zzzzzm);
static const uint8_t first_0xcae530[] = {0x6a, 0xff, 0x68, 0x47, 0x5a, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::ArchivesEnded", 0xcae530, first_0xcae530, (&archives_ended), &g_repeats_zzzzzm);
static const uint8_t first_0xa58130[] = {0x6a, 0xff, 0x68, 0x81, 0x20, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::DesignTold", 0xa58130, first_0xa58130, (&design_told), &g_repeats_zzzzzm);
static const uint8_t first_0x8c0b00[] = {0x6a, 0xff, 0x68, 0x98, 0x61, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZM::LandDrawnEnded", 0x8c0b00, first_0x8c0b00, (&land_drawn_ended), &g_repeats_zzzzzm);
