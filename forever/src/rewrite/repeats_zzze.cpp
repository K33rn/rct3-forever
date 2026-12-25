// What a thing for sale is called and costs, the content packs named, and a big picture's memory all given back.
#include "exact_math.h"
#include "in_place_call.h"
#include "interfaces.h"
#include "repeats.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzze;

template <class T = uint32_t> T &in(const void *of, uint32_t at) { return *(T *)((uint8_t *)of + at); }
const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }
struct Joined : Text {   // one text after another
    Joined(const Block &first, const Block &second) { joined(first, &block, second); }
    Joined(const Block &first, const char *second) { joined(first, &block, second); }
    Joined(const char *first, const Block &second) { joined(first, &block, second); }
};
struct JoinedWide : Text {   // (the second as it is kept in the game's own texts)
    JoinedWide(const Block &first, const uint16_t *second) { tell(0x4420e0, (void *)&first, &block, second); }
};
void put_after(Block &text, const Block &more) {
    const uint32_t length = more->length;
    tell(0xbcffe0, &text, text->length + length + 1);
    const uint16_t *const from = more->wide;
    uint16_t *const to = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += length;
}

// ---- 0x554130 --------------------------------------------------------------------------------------------------------------------------------------------------
enum Ware : uint32_t { STAND = 1, OTHER_WARE = 2, SCENERY = 3, RIDE = 4, FLAT_RIDE = 5 };
struct Cost : Text {
    explicit Cost(int32_t much) { of(0x6bef60, &block, much); }
};
bool is_korean() {
    const auto language = [](Text &its) { return *of<const Block *>(0x453630, &its.block); };
    Text its;
    const Block now = language(its);
    const Text one(wide_text(words(0xf26694)));
    return tell(0xbce970, (void *)&now, &one.block) == 0;
}
const uint32_t *costs_of(uint8_t *ware) {   // where what one costs is, by its kind
    const auto one = [](uint32_t *all, bool is_first, uint32_t other) { return in<uint32_t *>(all, is_first ? 0 : other); };
    switch (in(ware, 0xbc)) {
    case STAND: {
        uint32_t *const all = of<uint32_t *>(0x4a1800, ware);
        return one(all, of<uint8_t>(0xbb5120, all) != 0, 0x18);
    }
    case RIDE: {
        uint32_t *const all = of<uint32_t *>(0x4a1880, ware);
        return one(all, of<const uint8_t *>(0xbb5160, all)[1] <= 1, 0x28);
    }
    case FLAT_RIDE: {
        uint32_t *const all = of<uint32_t *>(0x4a18b0, ware);
        return one(all, of<uint8_t>(0xbb5180, all) != 0, 8);
    }
    }
    return nullptr;
}
void __fastcall ware_said(uint8_t *self) {   // (self is the part of its window that listens)
    void *const thing = in<void *>(in<void *>(self, -0x28), 0xc);
    uint8_t *const ware = thing ? (uint8_t *)find_interface(in<uint8_t *>(self, -0x28), (const int32_t *)0x12f4b34) : nullptr;
    int32_t price = 0, each = -1;
    if (in(ware, 0xbc) == SCENERY) {
        const uint8_t *const its = of<const uint8_t *>(0x4a1840, ware);
        const int32_t many = in<int32_t>(its, 0xc4), one = in<int32_t>(its, 0xc8);
        const Exact all = many > 1 ? ((Exact(__stdcall *)(float, float))0x6bc690)(kept((Exact)(many * one) * 1.5f), 100.0f) : (Exact)one;
        const Exact half = all * 0.5f;
        if (half > 0) each = whole(half) * 100;
    } else if (const uint32_t *const costs = costs_of(ware)) price = (int32_t)costs[0x3c / 4];
    Text title(wide_text(words(0xf39fd4)));
    const auto name = [&] { return of<const uint16_t *>(0x4a0d30, ware); };
    if (name()) {
        const Text its(wide_or_none(name()));
        text_shared(title.block, its.block);
    }
    if (price > 0) {
        const Cost cost(price);
        put_after(title.block, Joined(words(0xf2cba4), cost.block).block);
    } else if (each > 0) {
        if (is_korean()) {
            const GameTextRef for_each(words(0xf39fb4));
            const Cost cost(each);
            const Text between(wide_text(words(0xf2cba4)));
            const Joined start(between.block, cost.block);
            put_after(title.block, JoinedWide(start.block, for_each.chars).block);
        } else {
            const Cost cost(each);
            const GameTextRef for_each(words(0xf39fb4));
            const Text between(wide_text(words(0xf2cba4)));
            const JoinedWide start(between.block, for_each.chars);
            const Joined colon(start.block, words(0xf28e54));
            put_after(title.block, Joined(colon.block, cost.block).block);
        }
    }
    const auto more = [&] { return of<const uint16_t *>(0x4a0d50, ware); };
    if (more()) {
        const Text line(wide_text(words(0xf27cb4)));
        put_after(title.block, JoinedWide(line.block, more()).block);
    }
    tell(0x6ae070, self - 0x158, &title.block);
    if (price > 0 || each > 0) {
        const Cost cost(price > 0 ? price : each);
        tell(0x41bea0, in<void *>(self, -0x14), &cost.block);
    }
}

// ---- 0x80a7f0 --------------------------------------------------------------------------------------------------------------------------------------------------
struct Packs { uint32_t there; Block names[2]; Block name_of_all; };
enum : uint32_t { ALL_PACKS = 0x130ac28, ARE_LOOKED_FOR = 0x130ac24, MANY_PACKS = 2, HANDED_ON = 0x34 };
struct Source {   // where a table's things come from; it knows its own address
    uint32_t room[14];
    Source() {}
    Source(const Source &) = delete;
    ~Source() { of(0xbd99e0, room); }
};
void table_from(Source &table, const void *source) { tell(0xbd9d20, tell<void *>(0xbdbe60, table.room, 0u), source); }
void pack_named(Packs *packs, uint32_t which, const Block &path) {
    Source table;
    of(0xbdbd90, table.room);
    ((void(__cdecl *)())0xbdadc0)();
    {
        Source its_file;
        const auto now = [](uint8_t *area, void *table_now) -> void { tell(0xbd9c10, area, table_now); };
        const uint32_t made = call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)its_file.room, (uint32_t)(uintptr_t)&path, HANDED_ON, now, table.room);
        table_from(table, (const void *)(uintptr_t)made);
    }
    ((void(__cdecl *)())0xbd9fa0)();
    uint32_t name[7];
    tell(0x4040f0, name, words(0xf2a894), table.room, 1u);
    if (tell<uint8_t>(0xbd1420, name, 0u)) {
        packs->there |= 1u << which;
        const uint16_t *const its = *(const uint16_t *const volatile *)&name[2];
        let_go(packs->names[which]);
        packs->names[which] = wide_or_none(its);
    }
    ((void(__cdecl *)())0xbdadc0)();
    {
        Source none;
        table_from(table, of<const void *>(0xbd9ad0, none.room));
    }
    ((void(__cdecl *)())0xbd9fa0)();
    of(0xbd1880, name);
}
void anew(Block &text, uint32_t said) {
    let_go(text);
    text = wide_text(words(said));
}
struct Looked {   // one of the game's texts by a name put together
    uint32_t room[7];
    const uint16_t *its;
    explicit Looked(const Text &name) { its = *(const uint16_t *const *)(tell<const uint8_t *>(0x410c90, room, &name.block, 0x1303cfcu, 1u) + 8); }
    ~Looked() { of(0xbd1880, room); }
};
void __fastcall packs_looked_for(Packs *packs) {   // each one's name, and a folder of the user's for the campaigns of each that is there
    at<uint8_t>(ARE_LOOKED_FOR) = 1;
    packs->there = 0;
    char folder[0x1000], file[0x1000];
    print(folder, words(0xf754c0), of<const char *>(0xc03a80, nullptr));
    for (uint32_t i = 0; i < MANY_PACKS; i++) {
        anew(packs->names[i], 0xf264ad);
        print(file, words(0xf296a4), folder, i);
        const Text path(made_by(0xbcfb10, file));
        if (of<uint8_t>(0xbdac20, &path.block)) pack_named(packs, i, path.block);
    }
    anew(packs->name_of_all, 0xf754b4);
    const auto its_files = [] {
        const Text kind(made_by(0xbcfb10, words(0xf264ad)));
        return of<void *>(0xc16d10, &kind.block);
    };
    void *const files = its_files();
    for (int32_t i = 0; i < (int32_t)MANY_PACKS; i++) {
        if (!at<volatile uint8_t>(ARE_LOOKED_FOR)) packs_looked_for((Packs *)(uintptr_t)ALL_PACKS);
        if (!(at<volatile uint32_t>(ALL_PACKS) >> i & 1)) continue;
        Text number;
        numbered(&number.block, i);
        const Joined name(words(0xf754a8), number.block);
        const Bytes name_in_bytes(name.block);
        const Looked said(name_in_bytes);
        Text product, documents;
        of(0x458150, &product.block);
        of(0x458130, &documents.block);
        const Joined under(documents.block, words(0xf265e4)), its(under.block, product.block), campaigns(its.block, words(0xf7549c));
        const JoinedWide whole_path(campaigns.block, said.its);
        const Bytes in_bytes(whole_path.block);
        ask(files, 0x34, &in_bytes.block);
    }
}

// ---- 0xc3f060 --------------------------------------------------------------------------------------------------------------------------------------------------
void give_back(void *memory_of) { ((void(__cdecl *)(void *))0xbce010)(memory_of); }
void give_back_any(void *memory_of) { if (memory_of) give_back(memory_of); }
void list_ended(void *list, uint32_t size, uint32_t end) {   // a list that has its count before it, each one ended
    if (!list) return;
    uint32_t *const start = (uint32_t *)list - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(list, size, *start, end);
    give_back(start);
}
struct Written { uint32_t unknown[3]; void *first, *second; };
static_assert(sizeof(Written) == 0x14);
void __fastcall picture_ended(uint8_t *self) {
    in(self, 0) = 0xfb0db0;
    void *&reader = in<void *>(self, 0x28);
    if (void *const its = reader) {
        of(0xc51040, its);
        ((void(__cdecl *)(void *))0xbce000)(its);
        reader = nullptr;
    }
    const int32_t &many = in<int32_t>(self, 0x2c);
    for (int32_t i = 0; i < many; i++) tell(0xc3b3c0, self, i);
    of(0xc3b490, self);
    void **const &rows = in<void **>(self, 0xb8);
    if (rows) {
        for (int32_t i = 0; i < many + 1; i++)
            if (rows[i] != (void *)-1) give_back_any(rows[i]);
        give_back(rows);
    }
    give_back_any(in<void *>(self, 0xb0));
    give_back_any(in<void *>(self, 0xac));
    list_ended(in<void *>(self, 0x54), 4, 0x403de0);
    list_ended(in<void *>(self, 0x5c), 4, 0x403de0);
    list_ended(in<void *>(self, 0x6c), 0x18, 0xc3c210);
    give_back_any(in<void *>(self, 0x78));
    void **const &others = in<void **>(self, 0x7c);
    if (others) {
        for (int32_t i = 0; i < many; i++) give_back_any(others[i]);
        give_back(others);
    }
    give_back_any(in<void *>(self, 0x94));
    give_back_any(in<void *>(self, 0x40));
    Written *const &written = in<Written *>(self, 0x4c);
    if (written) {
        for (uint32_t i = 0; i < in(self, 0x48); i++) give_back_any(written[i].first), give_back_any(written[i].second);
        give_back(written);
    }
    list_ended(in<void *>(self, 0x38), 4, 0x403de0);
    give_back_any(in<void *>(self, 0x34));
    give_back(in<void *>(self, 0x98));
    give_back(in<void *>(self, 0x88));
    let_go(in<Block>(self, 0x24));
    let_go(in<Block>(self, 0x20));
    of(0xc21040, self);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x554130[] = {0x6a, 0xff, 0x68, 0x5a, 0xdf, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZE::WareSaid", 0x554130, first_0x554130, (&ware_said), &g_repeats_zzze);
static const uint8_t first_0x80a7f0[] = {0x6a, 0xff, 0x68, 0x21, 0xcd, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZE::PacksLookedFor", 0x80a7f0, first_0x80a7f0, (&packs_looked_for), &g_repeats_zzze);
static const uint8_t first_0xc3f060[] = {0x6a, 0xff, 0x68, 0xfa, 0x14, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZE::PictureEnded", 0xc3f060, first_0xc3f060, (&picture_ended), &g_repeats_zzze);
