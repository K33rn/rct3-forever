// What the repeats_*.cpp files share from repeats_o.cpp on: calls written shortly, texts put together, files looked for, message boxes.
#pragma once
#include "game_text.h"
#include "interfaces.h"

namespace {

using Block = TextBlock *;
template <class T = uint32_t> T &at(uint32_t address) { return *(T *)(uintptr_t)address; }
void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
template <class R = uint32_t> R of(uint32_t function, const void *thing) { return ((R(__fastcall *)(const void *))function)(thing); }
template <class R = uint32_t, class A> R of(uint32_t function, const void *thing, A a) { return ((R(__fastcall *)(const void *, A))function)(thing, a); }
template <class... A> void print(char *to, const char *form, A... a) { ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(to, form, a...); }
Block *joined(const Block &first, Block *to, const Block &second) { return tell<Block *>(0x403bb0, (void *)&first, to, &second); }
Block *joined(const Block &first, Block *to, const char *second) { return tell<Block *>(0x403be0, (void *)&first, to, second); }
Block *joined(const char *first, Block *to, const Block &second) { return ((Block * (__fastcall *)(Block *, const char *, const Block *))0x403ce0)(to, first, &second); }
Block *joined_bytes(const Block &first, Block *to, const Block &second) { return tell<Block *>(0xbd12c0, (void *)&first, to, &second); }   // (the second in bytes)
Block *numbered(Block *to, int32_t number) { return of<Block *>(0xcd23d0, to, number); }
Block *part_of_text(const Block &text, Block *to, uint32_t from, int32_t count) { return tell<Block *>(0xbd0810, (void *)&text, to, from, count); }
uint8_t *the_park() {
    uint8_t *const park = at<uint8_t *>(0x1305dd8);
    return park ? park : singleton<uint8_t *>(0x6c1da0);
}
struct Bytes : Text {   // the same text in bytes
    explicit Bytes(const Block &from) { tell(0xbd01c0, &block, &from); }
};
Block words_of(const GameTextRef &found) { return wide_or_none(found.chars); }
struct LookedAt {   // one of the game's texts, looked at first
    const GameTextRef ref;
    explicit LookedAt(const char *name) : ref(name) {
        const void *looked_at = &ref;
        of(0x49b9f0, &looked_at);
    }
};
Block looked_up(const char *name) {
    const LookedAt found(name);
    return words_of(found.ref);
}
bool is_file(const Block &path) {
    const Bytes name(path);
    return of<uint8_t>(0xbe45e0, &name.block) != 0;
}

struct Files {   // those of a kind in a folder
    uint32_t unknown;
    void *it;
    Files(const Block &folder, const char *kind) {
        const Text every(made_by(0xbcfb10, kind));
        const Bytes in(folder);
        tell(0xbe5570, this, &in.block, &every.block);
    }
    Files(const char *folder, const char *kind) {
        const Text every(made_by(0xbcfb10, kind)), in(made_by(0xbcfb10, folder));
        tell(0xbe5570, this, &in.block, &every.block);
    }
    ~Files() { of(0xbe47b0, this); }
    bool more() { return ask<uint8_t>(it, 4) != 0; }
    void next() { ask(it, 8); }
    bool is_folder() { return ask<uint8_t>(it, 0x10) != 0; }
};
struct FileName : Text {
    explicit FileName(Files &files) { tell(0x4042d0, &files, &block); }
};

void room_for(Block &text, uint32_t length) { tell(0xbcffe0, &text, length); }
const char *letters_of(Block &text) {   // a text's letters as bytes, kept after its own (it is made longer for them)
    if (text->room <= text->length || text->wide[text->length]) {
        room_for(text, text->length);
        text->wide[text->length] = 0;
    }
    room_for(text, (text->length + 1) * 3);
    const uint32_t length = text->length;
    char *const to = (char *)(text->wide + length + 1);
    uint32_t i = 0;
    for (; i < length && text->wide[i]; i++) to[i] = (char)text->wide[i];
    to[i] = 0;
    return to;
}
void add_letters(Block &text, const char *letters) {   // C text, widened as it is added
    uint32_t count = 0;
    while (letters[count]) count++;
    room_for(text, text->length + count + 1);
    uint16_t *const to = text->wide + text->length;
    for (uint32_t i = 0; i < count; i++) to[i] = (uint8_t)letters[i];
    to[count] = 0;
    text->length += count;
}

// message boxes: the texts are given for good
enum Buttons : uint32_t { ONE_BUTTON = 1, YES_OR_NO = 0xc };
void box_asks(void *box, Block message, Block title, void *over, Buttons buttons, Block start) { tell(0x6a6ac0, box, message, title, over, (uint32_t)buttons, start, 0x1eu); }
void *new_box(uint32_t name) {
    void *const room = memory(0x98);
    return room ? tell<void *>(0x6a5e20, room, name, 1u, 0u) : nullptr;
}
void box_says(void *box, const char *message) {   // (with no title)
    const Block start = wide_text(""), title = wide_text("");
    const GameTextRef found(message);
    box_asks(box, words_of(found), title, nullptr, ONE_BUTTON, start);
}
void box_says(void *box, const char *title, const char *message, void *over) {
    const Block start = wide_text("");
    const GameTextRef heading(title);
    const Block its_title = words_of(heading);
    const GameTextRef found(message);
    box_asks(box, words_of(found), its_title, over, ONE_BUTTON, start);
}

char &own_byte(Text &&text, uint32_t at) {   // (as own_letter, of a text in bytes)
    Block &its = text.block;
    if (its->holders > 1) {
        --its->holders;
        void *const room = memory(0x10);
        its = room ? tell<Block>(0xbcfa40, room, its->bytes, its->length) : nullptr;
    }
    if (at >= its->length) {
        tell(0xbd02b0, &its, at + 1);
        its->length = at + 1;
    }
    return its->bytes[at];
}
// The first number after those that the files of a folder have, four digits from `from` on in names of a length.
int32_t next_number(Files &files, uint32_t length, uint32_t from) {
    int32_t last = -1;
    for (; files.more(); files.next()) {
        const auto is_digit = [from](Text &&its, uint32_t i) { return ((int(__cdecl *)(int))0xdde81c)(own_byte((Text &&)its, from + i)) != 0; };
        if (!(!files.is_folder() && FileName(files).block->length == length && is_digit(FileName(files), 0) && is_digit(FileName(files), 1) && is_digit(FileName(files), 2) && is_digit(FileName(files), 3))) continue;
        FileName names[] = {FileName(files), FileName(files), FileName(files), FileName(files)};
        int32_t number = 0;
        for (uint32_t i = 0; i < 4; i++) number = number * 10 + (own_byte((Text &&)names[i], from + i) - '0');
        if (number > last) last = number;
    }
    return last + 1;
}
}   // namespace
