// More of the larger ones: an archive opened and what it goes by read, a ride's lists looked at for what changed, a stretch of fence or path pulled
// over the land, the displays shown one after another.
#include "growing_text.h"
#include "made_and_ended.h"
#include "whereabouts.h"

namespace {
volatile long g_repeats_zzzzzzzzzzj;

// ---- what some of the below share ----
Exact above(float v) {   // the whole number at or above
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v <= r ? r : r + 1.0f;
}
const char *bytes_of(Block &text) {   // a text in bytes as C text
    if (text->room <= text->length || text->bytes[text->length]) {
        tell(0xbd02b0, &text, text->length);
        text->bytes[text->length] = 0;
    }
    return text->bytes;
}

// ---- 0xc3f330 ----
// An archive opened: that it is one, what version, the archives it builds on, its kinds of things and where the things themselves are.
void __fastcall archive_opened(uint8_t *self) {
    g_repeats_zzzzzzzzzzj++;
    enum At : uint32_t { FILE_NAME = 0x20, NAME = 0x24, READER = 0x28, MANY = 0x2c, HAS_OWN = 0x30, PLACES = 0x34, NAMES = 0x38, FIRST_MANY = 0x50, FIRST_TEXTS = 0x54, SECOND_MANY = 0x58, SECOND_TEXTS = 0x5c, VERSION = 0x60, IS_SMALL = 0x64, IS_OPEN = 0x65, BEGINS = 0x68, OTHERS = 0x78, HEAD_ENDS = 0x80, IS_SET = 0x88, SIZE = 0xa4, KINDS_MANY = 0xa8, KINDS = 0xac, FOUND = 0xb0 };
    enum : uint32_t { IS_READY = 0xc3e840, GONE_TO = 0xc50b70, IS_AT = 0xc51360, BYTE = 0xc3b7d0, SMALL_NUMBER = 0xc3b810, NUMBER = 0xc3b860, TEXT = 0xc3eee0, BITS_FOR = 0xc3b8e0, WARNS = 0x10f3058, OTHER_WAY_ROUND = 0x13d0df2 };
    enum : uint32_t { NO_FILE = 0xfb115c, NO_ARCHIVE = 0xfb10e4, WRONG_VERSION = 0xfb1104, NO_KIND = 0xfb1124, KIND_OF = 0xc2fed0, NUMBERED = 0xc3c100, EACH_MADE = 0xddcf99, TEXT_MADE = 0x448170, TEXT_ENDED = 0x403de0 };
    struct Found { void **kind; uint32_t many, first; };
    const auto warned = [](uint32_t what, auto... names) { ((void(__cdecl *)(const char *, ...))0xc34850)(words(what), names...); };
    const auto file = [self] { return in<void *>(in<void *>(self, READER), 8); };
    const auto byte = [self] { return of<uint8_t>(BYTE, self); };
    const auto number = [self] { return of(NUMBER, self); };
    if (self[IS_OPEN] && tell<uint8_t>(IS_READY, self, -1)) {
        tell(GONE_TO, file(), in(self, BEGINS));
        self[IS_OPEN] = 0;
    }
    if (!in(self, READER)) {
        if (at<uint8_t>(WARNS)) warned(NO_FILE, bytes_of(in<Block>(self, FILE_NAME)));
        return;
    }
    if (byte() != 'F' || byte() != 'G' || byte() != 'R' || byte() != 'K') {
        if (at<uint8_t>(WARNS)) warned(NO_ARCHIVE, bytes_of(in<Block>(self, FILE_NAME)));
        return;
    }
    const uint8_t how = byte();
    self[IS_SMALL] = (how & 2) != 0;
    at<uint8_t>(OTHER_WAY_ROUND) = (how & ~2) != 0;
    for (uint32_t i = 0; i < 3; i++) byte();   // (left out)
    const int32_t version = (int32_t)number();
    in<int32_t>(self, VERSION) = version;
    if (version < 1 || version > 5) {
        if (!at<uint8_t>(WARNS)) return;
        Text its;
        of(NUMBERED, &its.block, version);
        const char *const name = bytes_of(in<Block>(self, NAME));
        warned(WRONG_VERSION, letters_of(its.block), name);
        return;
    }
    if (version >= 4) {
        const uint32_t ends = number(), here = of(IS_AT, file());
        in(self, HEAD_ENDS) = here;
        in(self, SIZE) = ends - here;
        if (ends != here) tell(GONE_TO, file(), ends);
    }
    const auto many = [self]() -> int32_t & { return in<int32_t>(self, MANY); };
    const auto texts_made = [](uint32_t many) -> Block * {
        uint32_t *const room = (uint32_t *)room_for_many(many * 4 + 4);
        if (!room) return nullptr;
        *room = many;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t, uint32_t))EACH_MADE)(room + 1, 4, many, TEXT_MADE, TEXT_ENDED);
        return (Block *)(room + 1);
    };
    many() = 0;
    self[HAS_OWN] = 0;
    if (version > 1 && version < 5) many() = 1;
    else if (version == 5) {
        many() = of<int16_t>(SMALL_NUMBER, self);
        self[HAS_OWN] = of<int16_t>(SMALL_NUMBER, self) != 0;
        if (many()) {
            const uint32_t here = of(IS_AT, file()), size = number();
            in<void *>(self, PLACES) = room_for_many(many() * 4 + 4);
            for (int32_t i = 0; i < many() + 1; i++) {
                const uint32_t its = number();
                in<uint32_t *>(self, PLACES)[i] = its;
            }
            if (self[HAS_OWN]) in(self, SIZE) = in<uint32_t *>(self, PLACES)[many()];
            in<Block *>(self, NAMES) = texts_made(many());
            for (int32_t i = 0; i < many(); i++)
                while (const uint8_t letter = byte()) {
                    Block &name = in<Block *>(self, NAMES)[i];
                    const uint32_t length = name->length;
                    tell(0xbd02b0, &name, length + 2);
                    name->bytes[length] = (char)letter;
                    name->bytes[length + 1] = 0;
                    name->length = length + 1;
                }
            tell(GONE_TO, file(), here + size);
        }
    }
    struct Bits { void *its; int32_t many; };
    if (many()) {
        Bits &set = in<Bits>(self, IS_SET);
        tell(BITS_FOR, &set, many());
        memset(set.its, 0, (uint32_t)((set.many + 31) >> 3) & ~3u);
    }
    if (void *const others = in<void *>(self, OTHERS)) freed(others);
    void *const others = room_for_many(many() * 4 + 4);
    in<void *>(self, OTHERS) = others;
    memset(others, 0, many() * 4 + 4);
    for (uint32_t which = 0; which < 2; which++) {
        const uint32_t kept_many = which ? SECOND_MANY : FIRST_MANY, kept_at = which ? SECOND_TEXTS : FIRST_TEXTS, its_many = number();
        in(self, kept_many) = its_many;
        in<Block *>(self, kept_at) = texts_made(its_many);
        for (uint32_t i = 0; i < in(self, kept_many); i++) {
            Text its;
            TextBlock *const &read = *tell<Block *>(TEXT, self, &its.block);
            text_shared(in<Block *>(self, kept_at)[i], read);
        }
    }
    const uint32_t kinds = number();
    in(self, KINDS_MANY) = kinds;
    void **const all = (void **)room_for_many(kinds * 4);
    if (all) for (int32_t i = 0; i < (int32_t)kinds; i++) all[i] = nullptr;
    in<void **>(self, KINDS) = all;
    for (uint32_t i = 0; i < in(self, KINDS_MANY); i++) {
        Text group, name, more;
        tell(TEXT, self, &group.block);
        tell(TEXT, self, &name.block);
        const uint32_t its = number();
        tell(TEXT, self, &more.block);
        void *kind;
        {
            Text wide_more, wide_name, wide_group;
            const auto widened = [](Text &to, const Text &from) { tell(0xbcfef0, &to.block, &from.block); };
            widened(wide_more, more), widened(wide_name, name), widened(wide_group, group);
            kind = ((void *(__fastcall *)(Block *, Block *, uint32_t, Block *))KIND_OF)(&wide_group.block, &wide_name.block, its, &wide_more.block);
        }
        if (!kind && at<uint8_t>(WARNS)) {
            Text in_letters;
            of(NUMBERED, &in_letters.block, its);
            const Text none(no_wide_text());   // (not said)
            const char *const where = bytes_of(in<Block>(self, NAME)), *const which = letters_of(in_letters.block);
            warned(NO_KIND, bytes_of(name.block), which, where);
        }
        in<void **>(self, KINDS)[i] = kind;
    }
    if (in(self, VERSION) != 5) return;
    in<void *>(self, FOUND) = room_for_many((in(self, KINDS_MANY) + 1) * sizeof(Found));
    for (uint32_t i = 0; i < in(self, KINDS_MANY); i++) {
        const uint32_t which = number();
        const auto one = [self](uint32_t i) -> Found & { return in<Found *>(self, FOUND)[i]; };
        one(i).kind = &in<void **>(self, KINDS)[which];
        const uint32_t its_many = number();
        one(i).many = its_many;
        one(i).first = i ? one(i - 1).many + one(i - 1).first : 0;
    }
}

// ---- 0x5e92a0 ----
// A ride's lists gone through once it has been given others: what each was kept, all of them made again, and which of them are no longer the same said.
// Each thing in a list has a word of its own past its end, found by the table it begins with (as the class it also is has it).
struct Listed { const int32_t *table; float a; uint32_t b; };
template <uint32_t N> struct ListKept {   // what a list was, N bytes each
    uint8_t *all;
    uint32_t many;
    Listed &one(uint32_t i) { return *(Listed *)(all + i * N); }
};
void one_kept(uint8_t *to, const uint8_t *from, uint32_t kind, uint32_t many) {   // its first words after the table
    const auto shared = [](const uint8_t *its) { return (uint32_t *)(its + (*(const int32_t *const *)its)[1]); };
    if (*(uint32_t *)to == kind) *shared(to) = *shared(from);
    for (uint32_t i = 1; i <= many; i++) if (i != 3 || many == 3) ((uint32_t *)to)[i] = ((const uint32_t *)from)[i];
}
template <uint32_t N> void list_made(ListKept<N> &to, uint32_t many, uint32_t kind, uint32_t inner) {
    to.all = nullptr;
    if (many) {
        to.all = (uint8_t *)room_for_many(many * N);
        if (to.all) for (int32_t i = 0; i < (int32_t)many; i++) {
            *(uint32_t *)(to.all + i * N) = kind;
            if (inner) *(uint32_t *)(to.all + i * N + 0xc) = inner;
        }
    }
    to.many = many;
}
void __thiscall lists_looked_at(uint8_t *self, uint32_t given, uint8_t *is_track, uint8_t *is_third, uint8_t *is_fourth, uint8_t *is_fifth, uint8_t *is_sixth, uint32_t is_quiet, uint32_t a, uint32_t b) {
    g_repeats_zzzzzzzzzzj++;
    enum List : uint32_t { FIRST = 0x12c, SECOND = 0x134, THIRD = 0x154, FOURTH = 0x13c, FIFTH = 0x144, SIXTH = 0x110, HELD = 0xfc, CARS = 0xec, MORE_CARS = 0xf4 };
    enum Kind : uint32_t { FIRST_KIND = 0xf3f714, SECOND_KIND = 0xf3f71c, THIRD_KIND = 0xf3afd0, THIRD_INNER = 0xf3afc8, FOURTH_KIND = 0xf3f734, FOURTH_INNER = 0xf3f74c, FIFTH_KIND = 0xf3afc0, FIFTH_INNER = 0xf3afb8, SIXTH_KIND = 0xf3f73c };
    enum : uint32_t { SOUNDS = 0x1341d48, SOUNDS_MADE = 0x9fe5a0, SOUND_ENDED = 0x9fe2a0, EACH_ENDED = 0xddcf39, HELD_LET_GO = 0x5aaa50, HELD_ENDED = 0x510700, SIXTH_ENDED = 0x5d40f0, CAR_LOOKED_AT = 0x569f10 };
    const auto list = [self](uint32_t which) { return in<uint8_t *>(self, which); };
    const auto many_in = [self](uint32_t which) { return in<int32_t>(self, which + 4); };
    in(self, 0x11c) = a;
    in(self, 0x120) = b;
    ListKept<0x14> first = {}, second;
    tell(0x5d4350, &first, many_in(FIRST));
    for (int32_t i = 0; i < many_in(FIRST); i++) one_kept(first.all + i * 0x14, list(FIRST) + i * 0x14, FIRST_KIND, 3);
    list_made(second, many_in(SECOND), SECOND_KIND, 0);
    for (int32_t i = 0; i < many_in(SECOND); i++) one_kept(second.all + i * 0x14, list(SECOND) + i * 0x14, SECOND_KIND, 3);
    ListKept<0x24> third;
    list_made(third, many_in(THIRD), THIRD_KIND, THIRD_INNER);
    for (int32_t i = 0; i < (int32_t)third.many; i++) one_kept(third.all + i * 0x24, list(THIRD) + i * 0x24, THIRD_KIND, 7);
    ListKept<0x20> fourth, fifth;
    list_made(fourth, many_in(FOURTH), FOURTH_KIND, FOURTH_INNER);
    for (int32_t i = 0; i < (int32_t)fourth.many; i++) one_kept(fourth.all + i * 0x20, list(FOURTH) + i * 0x20, FOURTH_KIND, 6);
    list_made(fifth, many_in(FIFTH), FIFTH_KIND, FIFTH_INNER);
    for (int32_t i = 0; i < (int32_t)fifth.many; i++) one_kept(fifth.all + i * 0x20, list(FIFTH) + i * 0x20, FIFTH_KIND, 6);
    ListKept<0x30> sixth = {};
    tell(0x5d71c0, &sixth, many_in(SIXTH));
    for (int32_t i = 0; i < (int32_t)sixth.many; i++) {
        enum : uint32_t { SOUND = 0x28 };
        uint8_t *const from = list(SIXTH) + i * 0x30;
        if (in<int32_t>(from, SOUND) >= 0) {   // (the one kept is not to end it again)
            if (!at<void *>(SOUNDS)) {
                void *const room = memory(0xa0);
                at<void *>(SOUNDS) = room ? tell<void *>(SOUNDS_MADE, room, 0u) : nullptr;
            }
            tell(SOUND_ENDED, at<void *>(SOUNDS), in(from, SOUND));
            in(from, SOUND) = ~0u;
        }
        one_kept(sixth.all + i * 0x30, list(SIXTH) + i * 0x30, SIXTH_KIND, 10);
    }
    of(0x5e8260, self);
    tell(0x5e2b20, self, given);
    of(0x5dfe40, self);
    const auto changed = [&](auto &was, uint32_t which, uint32_t size, const auto &is_other) {
        const int32_t many = many_in(which);
        if ((int32_t)was.many != many) return true;
        for (int32_t i = 0; i < many; i++) if (is_other(was.all + i * size, list(which) + i * size)) return true;
        return false;
    };
    const auto number_differs = [](uint8_t *was, uint8_t *is, uint32_t offset) { return in<float>(is, offset) != in<float>(was, offset); };
    const auto differs = [](uint8_t *was, uint8_t *is, uint32_t offset) { return in(was, offset) != in(is, offset); };
    const auto place_differs = [&](uint8_t *was, uint8_t *is) { return number_differs(was, is, 4) || differs(was, is, 8); };
    const auto stretch_differs = [&](uint8_t *was, uint8_t *is) { return place_differs(was, is) || number_differs(was, is, 0x10) || differs(was, is, 0x14); };
    const bool is_track_other = changed(first, FIRST, 0x14, place_differs) || changed(second, SECOND, 0x14, place_differs);
    const bool is_third_other = changed(third, THIRD, 0x24, [&](uint8_t *was, uint8_t *is) { return differs(was, is, 0x18) || number_differs(was, is, 4) || number_differs(was, is, 0x10); });
    const bool is_fourth_other = changed(fourth, FOURTH, 0x20, stretch_differs), is_fifth_other = changed(fifth, FIFTH, 0x20, stretch_differs), is_sixth_other = changed(sixth, SIXTH, 0x30, stretch_differs);
    if (is_track_other) {
        *is_track = 1;
        if (!(uint8_t)is_quiet) of(0x5dee90, self), of(0x5df360, self), of(0x5deb00, self), of(0x5defd0, self);
    }
    if (is_third_other) *is_third = 1;
    const auto each_ended = [](void *all, uint32_t size, uint32_t ended) {
        uint32_t *const room = (uint32_t *)all - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))EACH_ENDED)(all, size, *room, ended);
        freed(room);
    };
    if (is_fourth_other) {
        *is_fourth = 1;
        if (!(uint8_t)is_quiet) {
            for (int32_t i = 0; i < many_in(HELD); i++) of(HELD_LET_GO, list(HELD) + i * sizeof(Reference));
            if (many_in(HELD)) {
                if (list(HELD)) each_ended(list(HELD), sizeof(Reference), HELD_ENDED);
                in(self, HELD) = in(self, HELD + 4) = 0;
            }
            of(0x5df4a0, self);
        }
    }
    if (is_fifth_other) *is_fifth = 1;
    if (is_sixth_other) *is_sixth = 1;
    for (int32_t i = 0; i < many_in(CARS); i++) of(CAR_LOOKED_AT, other<CAR>(list(CARS), i * sizeof(Reference)));
    for (int32_t i = 0; i < many_in(MORE_CARS); i++) of(CAR_LOOKED_AT, other<CAR>(list(MORE_CARS), i * sizeof(Reference)));
    if (sixth.all) each_ended(sixth.all, 0x30, SIXTH_ENDED);
    void *const rest[] = {fifth.all, fourth.all, third.all, second.all, first.all};
    for (void *all : rest) if (all) freed(all);
}

// ---- 0xa92e40 ----
// A stretch pulled over the land as the pointer goes: what it covers now put there and what it covered no longer taken away, one row or column at a time
// when it can be, and what it all costs told.
void __thiscall stretch_pulled(uint8_t *self, const float *event) {
    g_repeats_zzzzzzzzzzj++;
    enum At : uint32_t { MODE = 0x140, LOOKS = 0x144, KIND = 0x14c, ZERO_LEVEL = 0x154, LEVELS = 0x158, FROM_X = 0x15c, FROM_Z = 0x15d, TO_X = 0x15e, TO_Z = 0x15f, TILES = 0x198, SHOWN_X = 0x1f0, SHOWN_Z = 0x1f1, IS_SHOWN = 0x210, PRICE = 0x214, OWNER = 0x218, IS_STILL = 0x21c };
    enum Mode : uint32_t { PAVED = 1, PULLED = 2, RAISED = 3, ALONG_X = 4, ALONG_Z = 5 };
    enum : uint32_t { NOW = 0x13cdf88, PICTURES = 0x13cdfe4, FIRST_KEPT = 0x10f2500, FLAGS = 0x10f24fc, TO_LEVELS = 0x1106d08, SETTINGS = 0x1313c64, SHOWS = 8 };
    enum : uint32_t { TILE_AT = 0xabd1c0, COST_OF = 0xabd910, COST_PAVED = 0xabd620, TAKEN = 0xabff60, PAVING = 0xac0a50, PUT = 0xac2750, UNDER = 0xa91e70, PICTURE_AT = 0xa9f090, LOOKED_AT = 0xabf250, SPAN = 0x843920, PARK = 0x436100, SEEN = 0x8dee80, COST_TOLD = 0x6c2e80 };
    void *const tiles = in<void *>(self, TILES);
    struct Squares { uint32_t x0, z0, x1, z1; };
    const auto between = [](uint8_t x, uint8_t z, uint8_t other_x, uint8_t other_z) { return Squares{x < other_x ? x : other_x, z < other_z ? z : other_z, x > other_x ? x : other_x, z > other_z ? z : other_z}; };
    const auto covered = [&] { return between(self[FROM_X], self[FROM_Z], self[TO_X], self[TO_Z]); };
    const auto mode = [self] { return in(self, MODE); };
    uint32_t place[3], cost = 0;
    ask(in<uint8_t *>(self, OWNER) + 0x10, 4, place, 0u);
    const auto cost_of = [&](const Squares &its) { return tell(COST_OF, tiles, its.x0, its.z0, its.x1, its.z1); };
    const auto taken = [&](const Squares &its) { tell(TAKEN, tiles, its.x0, its.z0, its.x1, its.z1); };
    const auto paved = [&](bool is_put, const Squares &its) { tell(PAVING, tiles, (uint32_t)is_put, its.x0, its.z0, its.x1, its.z1); };
    const auto put_with = [&](const Squares &its, uint32_t flag, uint32_t flag2, uint32_t flag3) { tell(PUT, tiles, in(self, KIND), at(FIRST_KEPT), in(self, LOOKS), its.x0, its.z0, its.x1, its.z1, 1u, flag, flag2, flag3, place); };
    const auto put = [&](const Squares &its) {
        const uint32_t flags = at(FLAGS);
        put_with(its, flags & 1, flags >> 2 & 1, flags >> 3 & 1);
    };
    const auto span_of = [](uint32_t *to, const Squares &its) { tell(SPAN, to, its.x0, its.z0, its.x1, its.z1, at(NOW) - at(FIRST_KEPT), at(NOW)); };
    const auto pulled_anew = [&](uint8_t x, uint8_t z) {
        if (mode() == PAVED) paved(false, covered());
        else taken(covered());
        self[TO_X] = x, self[TO_Z] = z;
        const Squares its = covered();
        if (mode() == PAVED) return paved(true, its);
        uint32_t span[6];
        span_of(span, its);
        put(its);
    };
    // along one way: the rows or columns from what it was to what it is
    const auto pulled = [&](uint8_t from, uint8_t was, uint8_t is, const auto &row) {
        const auto given_up = [&](const Squares &its) { mode() == PAVED ? paved(false, its) : taken(its); };
        const auto covered_too = [&](const Squares &its) { mode() == PAVED ? paved(true, its) : put(its); };
        if (is < was) {
            if (was > from) given_up(row(is + 1, was));
            else if (is < from) covered_too(row(is, was - 1));
        } else if (is > was) {
            if (was < from) given_up(row(was, is - 1));
            else if (is > from) covered_too(row(was + 1, is));
        }
    };
    switch (mode()) {
    case RAISED: {
        const float level = kept(((Exact)event[1] - in<float>(self, ZERO_LEVEL)) * in<float>(self, LEVELS) * at<float>(TO_LEVELS));
        const int32_t is = whole(kept(above(level)));
        const uint32_t x = self[FROM_X], z = self[FROM_Z];
        enum : uint32_t { LEVEL = 0x124, IS_NEW = 0x20c };
        uint8_t *const tile = tell<uint8_t *>(TILE_AT, tiles, x, z);
        if (tile && in<int32_t>(tile, LEVEL) != is) {
            const int32_t was = in<int32_t>(tile, LEVEL);
            in<int32_t>(tile, LEVEL) = is;
            of(0xabaef0, tile);
            tile[IS_NEW] = 1;
            of(0xaaf4e0, tile), of(0xaaf680, tile), of(0xab51b0, tile);
            tell(0xabb3c0, tile, 1u, 0u);
            const auto looked_at = [&](int32_t level) {
                if (void *const picture = tell<void *>(PICTURE_AT, at<void *>(PICTURES), at(NOW) + level)) tell(LOOKED_AT, picture, self[FROM_X] - 1, self[FROM_Z] - 1, self[FROM_X] + 1, self[FROM_Z] + 1);
            };
            looked_at(was), looked_at(is);
        }
        cost = cost_of({self[FROM_X], self[FROM_Z], self[FROM_X], self[FROM_Z]});
        break;
    }
    case ALONG_X:
    case ALONG_Z: {
        taken(covered());
        tell<uint8_t>(UNDER, self, event, self + TO_X, self + TO_Z, (uint32_t)NOW, self + 0x148, self + 0x200, 0u);
        if (self[TO_Z] == self[FROM_Z]) in(self, MODE) = ALONG_X;
        else if (self[TO_X] == self[FROM_X]) in(self, MODE) = ALONG_Z;
        // a corner: one way first, then the other
        const Squares its = covered();
        const bool is_x_first = mode() == ALONG_X;
        const uint32_t x = is_x_first ? self[TO_X] : self[FROM_X], z = is_x_first ? self[FROM_Z] : self[TO_Z];
        put_with({x, its.z0, x, its.z1}, at<uint8_t>(FLAGS) & 1, 0, 0);
        put_with({its.x0, z, its.x1, z}, at<uint8_t>(FLAGS) & 1, 0, 0);
        cost = cost_of(its);
        break;
    }
    case PAVED:
    case PULLED: {
        uint8_t x, z;
        if (!self[IS_STILL] && tell<uint8_t>(UNDER, self, event, &x, &z, (uint32_t)NOW, self + 0x148, self + 0x200, 0u)) {
            const uint8_t was_x = self[TO_X], was_z = self[TO_Z], from_x = self[FROM_X], from_z = self[FROM_Z];
            const bool is_first = mode() == PAVED && from_x == was_x && from_z == was_z;
            if (x != was_x || z != was_z || is_first) {
                bool is_anew = mode() == PAVED || (was_x - from_x) * (x - from_x) < 0 || (was_z - from_z) * (z - from_z) < 0;
                if (mode() != PAVED) {
                    uint32_t span[6];
                    span_of(span, between(from_x, from_z, x, z));
                    const uint32_t since = at(NOW) - at(FIRST_KEPT);
                    tell(SEEN, called<void *>(PARK), span, since, 0u);
                    const auto shows = [] { return (at(SETTINGS) & SHOWS) == SHOWS; };
                    const bool is_shown = shows();
                    called<void *>(PARK);
                    if (self[IS_SHOWN] != is_shown) {
                        const bool is_now = shows();
                        called<void *>(PARK);
                        self[IS_SHOWN] = is_now;
                        is_anew = true;
                    }
                }
                if (is_anew) pulled_anew(x, z);
                else {
                    const Squares before = covered();
                    pulled(self[FROM_X], was_x, x, [&](int32_t from, int32_t to) { return Squares{(uint32_t)from, before.z0, (uint32_t)to, before.z1}; });
                    self[TO_X] = x;
                    const Squares now = covered();
                    pulled(self[FROM_Z], self[TO_Z], z, [&](int32_t from, int32_t to) { return Squares{now.x0, (uint32_t)from, now.x1, (uint32_t)to}; });
                    self[TO_Z] = z;
                }
            }
        }
        const Squares its = covered();
        if (mode() == PAVED) cost = tell(COST_PAVED, tiles, its.x0, its.z0, its.x1, its.z1);
        else {
            const uint32_t more = in(called<void *>(PARK), 0x64);
            cost = cost_of(its) + more;
        }
        break;
    }
    }
    if (void *const price = in<void *>(self, PRICE)) tell(COST_TOLD, price, cost);
    self[SHOWN_X] = self[TO_X], self[SHOWN_Z] = self[TO_Z];
}

// ---- 0x842870 ----
// The displays shown one after another: each scene of one, each part of a scene, and then the next display that can be shown.
struct Scene { uint32_t unknown[5]; int32_t many; int32_t **parts; };
struct Display { uint32_t unknown[4]; int32_t wide, deep; uint32_t unknown18[12], sound; uint32_t unknown4c; int32_t many; Scene **scenes; };
static_assert(offsetof(Scene, parts) == 0x18 && offsetof(Display, sound) == 0x48 && offsetof(Display, scenes) == 0x54);
void __thiscall next_shown(uint8_t *self, float since) {
    g_repeats_zzzzzzzzzzj++;
    enum At : uint32_t { MODE = 0xd0, IS_ASKED = 0xd4, LEFT_OF_IT = 0xd8, WHICH = 0xdc, SHOWN = 0xe0, HAS_THING = 0xf4, THING = 0xf8, SCENE = 0x10c, PART = 0x110, STEP = 0x114, SOUND = 0x118, LOUDNESS = 0x11c, CAMERA = 0x124 };
    enum Mode : int32_t { ONE = 1, TIMED = 2, STEPPED = 3 };
    enum : int32_t { HAS_STEPS = 3, NO_SOUND = -1 };
    enum : uint32_t { ALL = 0x8839b0, FOUND = 0x87f320, FINDER = 0xf77654, IS_ITS_KIND = 0x8427c0, CAN_SHOW = 0x8410f0, SHOWN_AS = 0x8826f0, TAKEN_AWAY = 0x880f60, THING_MADE = 0x840d90, THING_BEGUN = 0x827990, THING_PUT = 0x82ed70, SCENE_SET = 0x8335e0, ALL_SHOWN = 0x8424d0, OVER = 0x626b90, GAME = 0x12f83f0 };
    enum : uint32_t { OPTIONS = 0x10f0940, LOUD = 0x10ed860, OPTION_SIZE = 0x14, OPTION_SET = 0x4796f0, LOUDNESS_OF = 0x83ff70, CAMERA_SIZE = 0x270, CAMERA_MADE = 0x8417f0, LONGEST = 0x26c, NAME_OF = 0xbdb590, PLACE = 0x84, CANNOT = 0xf5e1bc };
    const auto mode = [self] { return in<int32_t>(self, MODE); };
    if (mode() <= 0) return;
    const auto referred = [self](uint32_t where, uint32_t id) { return (uint8_t *)find_interface(in<uint8_t *>(self, where + 4), (const int32_t *)id); };
    const auto refers_to = [self](uint32_t where, void *what) {
        uint8_t *const reference = self + where;
        forget(reference);
        refer(reference, of<uint8_t *>(0x805700, what));
    };
    const auto begun = [self] { in(self, SCENE) = in(self, PART) = in(self, STEP) = 0; };
    const auto info_of = [](uint8_t *display) { return in<Display *>(display, 0xcc); };
    const auto scene_of = [self](Display *info) { return info->scenes[in<int32_t>(self, SCENE) < info->many ? in<int32_t>(self, SCENE) : 0]; };
    const auto next_found = [self]() -> uint8_t * {
        struct { uint32_t kind, unknown4; uint32_t which; uint8_t *its; uint32_t unknown10; } finder = {FINDER, 0, in(self, WHICH), nullptr, 0};
        tell(FOUND, called<void *>(ALL), &finder);
        return finder.its;
    };
    const auto can_show = [](Display *info, Text &why) { return of<uint8_t>(CAN_SHOW, info, &why.block); };
    const auto why_not = [](Display *info, const Text &why) {   // (put together and not said)
        GrowingWide its;
        of(NAME_OF, &its.block, info);
        its.add_made(CANNOT);
        its.add(why);
    };
    uint8_t *shown = referred(SHOWN, DISPLAY), *thing = referred(THING, ATTRACTION);
    bool is_other = false, is_scene_other = false, is_part_other = false;
    if (!shown) {
        in(self, WHICH) = 0;
        for (bool is_done = false; !is_done && (shown = next_found());) {
            Display *const info = info_of(shown);
            if (!tell<uint8_t>(IS_ITS_KIND, self, info)) {
                in(self, WHICH)++;
                shown = nullptr;
                continue;
            }
            tell(SHOWN_AS, shown, 0u);
            Text why(no_wide_text());
            const bool can = can_show(info, why);
            if (can) {
                begun();
                is_other = is_scene_other = is_part_other = is_done = true;
                tell(SHOWN_AS, shown, 1u);
                refers_to(SHOWN, shown);
            } else {
                why_not(info, why);
                in(self, WHICH)++;
            }
            of(TAKEN_AWAY, shown);
            if (!can) shown = nullptr;
        }
    } else {
        Display *const info = info_of(shown);
        Scene *const scene = scene_of(info);
        bool is_next = false;
        if (mode() >= TIMED) {
            const Exact left = (Exact)in<float>(self, LEFT_OF_IT) - since;
            in<float>(self, LEFT_OF_IT) = kept(left);
            if (left <= 0.0f) {
                is_next = true;
                if (mode() == STEPPED) tell(OVER, at<void *>(GAME), 0u);
            }
        }
        if (self[IS_ASKED]) is_next = true;
        self[IS_ASKED] = 0;
        bool is_past = false;
        if (is_next) {
            const int32_t scenes = info->many;
            int32_t &at_scene = in<int32_t>(self, SCENE), &at_part = in<int32_t>(self, PART), &step = in<int32_t>(self, STEP);
            if (mode() == STEPPED) {
                is_scene_other = true;
                is_past = ++at_scene >= scenes;
                if (is_past) is_part_other = true, begun();
            } else {
                const int32_t *const part = scene->parts[at_part];
                const int32_t parts = scene->many;
                is_part_other = true;
                if (part[0] != HAS_STEPS || ++step >= part[0x3c / 4]) {
                    step = 0;
                    if (++at_part >= parts) {
                        ++at_scene;
                        is_scene_other = true;
                        at_part = 0;
                        is_past = at_scene >= scenes;
                        if (is_past) at_scene = 0;
                    }
                }
            }
        }
        if (is_past) {
            is_other = true;
            deleted(thing);
            thing = nullptr;
            refers_to(THING, nullptr);
            of(TAKEN_AWAY, shown);
            in(self, WHICH)++;
            shown = nullptr;
            refers_to(SHOWN, nullptr);
            bool is_all_round = false, is_again = true;
            while (is_again) {
                is_again = false;
                shown = nullptr;
                uint8_t *const next = next_found();
                if (!next) {
                    if (is_all_round) break;
                    if (mode() == STEPPED) tell(ALL_SHOWN, self, 0u);
                    else {
                        in(self, WHICH) = 0;
                        is_again = true;
                    }
                    is_all_round = true;
                    continue;
                }
                Display *const its = info_of(next);
                if (!tell<uint8_t>(IS_ITS_KIND, self, its)) {
                    in(self, WHICH)++;
                    is_again = true;
                    continue;
                }
                tell(SHOWN_AS, next, 0u);
                Text why(no_wide_text());
                const bool can = can_show(its, why);
                if (!can) {
                    why_not(its, why);
                    in(self, WHICH)++;
                    is_again = true;
                }
                of(TAKEN_AWAY, next);
                if (can) shown = next;
            }
            if (!shown) return;
            tell(SHOWN_AS, shown, 1u);
            refers_to(SHOWN, shown);
        }
    }
    if (!shown) return;
    Display *const info = info_of(shown);
    Scene *const scene = scene_of(info);
    const int32_t *const part = scene->parts[in<int32_t>(self, PART)];
    if (is_other) {
        deleted(thing);
        thing = nullptr;
        Text why(no_wide_text());
        const uint8_t can = can_show(info, why);
        self[HAS_THING] = can;
        if (can) {
            thing = tell<uint8_t *>(THING_MADE, self, shown, 0u, 0u, 0u);
            tell(THING_BEGUN, thing, 1u);
            uint8_t *const grid = grid_there();
            tell(THING_PUT, thing, grid[ACROSS] / 2 - (info->wide >> 1), grid[ALONG] / 2 - (info->deep >> 1));
        } else why_not(info, why);
        refers_to(THING, thing);
        begun();
        is_scene_other = is_part_other = true;
    }
    if (!thing) return;
    if (is_scene_other && scene_of(info) != in<Scene *>(in<void *>(thing, PLACE), 0xc)) {
        tell(SCENE_SET, thing, in(self, SCENE));
        in(self, PART) = in(self, STEP) = 0;
        is_part_other = true;
    }
    const auto option = [](uint32_t sound) -> uint32_t { return at(OPTIONS + sound * 4); };
    const auto set = [](uint32_t which, uint32_t to) { ((void(__fastcall *)(uint32_t, uint32_t, uint32_t))OPTION_SET)(which, 0, to); };
    const auto both_set = [&](uint32_t one, uint32_t other) {
        set(option(in(self, SOUND)), one);
        set(option(in(self, SOUND)) + 1, other);
    };
    if (in<int32_t>(self, SOUND) != NO_SOUND) {
        set(option(in(self, SOUND)), in(self, LOUDNESS));
        set(option(in(self, SOUND)) + 1, in(self, LOUDNESS + 4));
    }
    const uint32_t sound = info->sound;
    in(self, SOUND) = sound;
    for (uint32_t i = 0; i < 2; i++) in<float>(self, LOUDNESS + i * 4) = at<float>(LOUD + (option(sound) + i) * OPTION_SIZE);
    uint32_t loudness[2];
    tell(LOUDNESS_OF, self, thing, scene, in(self, PART), sound, &loudness[0], &loudness[1]);
    both_set(loudness[0], loudness[1]);
    if (!is_part_other) return;
    float &left = in<float>(self, LEFT_OF_IT);
    if (mode() == STEPPED) {
        left = 1.0f;
        return;
    }
    if (!in(self, CAMERA)) {
        void *const camera = made_new(CAMERA_SIZE, CAMERA_MADE, 0u, 0u);
        in<void *>(self, CAMERA) = camera;
        tell(0x6b1330, camera, 6u, at(GAME));
        of(0x6b0990, in<void *>(self, CAMERA));
    }
    const float longest = in<float>(in<void *>(self, CAMERA), LONGEST);
    if (part[0] == HAS_STEPS) {
        tell(0x869890, in<void *>(thing, PLACE), in(self, STEP), 0u);
        const float its = (*(const float *const *const *const *)&part[0x44 / 4])[in<int32_t>(self, STEP)][0][2];
        left = its < longest ? longest : its;
    } else left = longest;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc3f330[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x89, 0x15, 0xea, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZJ::ArchiveOpened", 0xc3f330, first_0xc3f330, (&archive_opened), &g_repeats_zzzzzzzzzzj);
static const uint8_t first_0x5e92a0[] = {0x6a, 0xff, 0x68, 0x1b, 0x63, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZJ::ListsLookedAt", 0x5e92a0, first_0x5e92a0, (&lists_looked_at), &g_repeats_zzzzzzzzzzj);
static const uint8_t first_0xa92e40[] = {0x83, 0xec, 0x34, 0x56, 0x57, 0x8b, 0xf1, 0x8b, 0x8e, 0x18, 0x02, 0x00, 0x00, 0x8b};
REWRITE("RepeatsZZZZZZZZZZJ::StretchPulled", 0xa92e40, first_0xa92e40, (&stretch_pulled), &g_repeats_zzzzzzzzzzj);
static const uint8_t first_0x842870[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x9f, 0x0c, 0xe6, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZJ::NextShown", 0x842870, first_0x842870, (&next_shown), &g_repeats_zzzzzzzzzzj);
