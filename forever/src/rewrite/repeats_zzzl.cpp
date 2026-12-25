// What animals and guests are thinking: the thoughts listed with who thinks them and when, a thought's own words with its names filled
// in, an animal's state in words; and a file window's folders and files, put in order.
#include "exact_math.h"
#include "game_text.h"
#include "in_place_call.h"
#include "interfaces.h"
#include "repeats.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzzl;

const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }
template <class T = uint32_t> T &in(void *of, int32_t offset) { return *(T *)((uint8_t *)of + offset); }

struct Joined : Text {
    Joined(const Text &first, const Text &second) { tell(0x403bb0, (void *)&first, this, &second); }
    Joined(const Text &first, const char *second) { tell(0x403be0, (void *)&first, this, second); }
    Joined(const Text &first, const uint16_t *second) { tell(0x4420e0, (void *)&first, this, second); }
};
struct Asked : Text {
    Asked(void *object, uint32_t slot) { ask<void>(object, slot, this); }
};
void become(Text &text, const Text &to) { text_shared(text.block, to.block); }
void put_after(Text &to, const Text &more) {
    const Block &from = more.block;
    Block &text = to.block;
    const uint32_t length = from->length;
    tell(0xbcffe0, &to, text->length + length + 1);
    uint16_t *const end = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length && from->wide[i]; i++) end[i] = from->wide[i];
    end[i] = 0;
    text->length += length;
}

// ---- references: {their class, the handle, a link in the handle's list of them, themselves} ---------------------------------------------------
struct Reference {
    uint32_t table;
    uint8_t *handle;
    Node *next, *prev;
    Reference *own;
};
static_assert(sizeof(Reference) == 0x14);
uint8_t *bytes(Reference &one) { return (uint8_t *)&one; }
void referring_too(Reference &made, uint8_t *handle) {
    made.table = 0xf26ae0, made.own = &made;
    field<int32_t>(handle, 8)++;
    made.handle = handle;
    Node *const head = field<Node *>(handle, 0x20);
    Node *const link = (Node *)&made.next;
    made.next = head->next;
    head->next->prev = link;
    made.prev = head;
    head->next = link;
}

// ---- 0xb37860 ------------------------------------------------------------------------------------------------------------------------------------------------------------
// what the last of its states that has anything to say says, and whether it has escaped
Text *__thiscall state_said(uint8_t *self, Text *to) {
    g_repeats_zzzl++;
    Text said(wide_text(words(0xf264ad)));
    for (int32_t i = in<int32_t>(self, 0x78); i >= 0; i--) {
        const auto its = [&] { return ref_interface<0x13d0058>(in<uint8_t *>(self, 0x7c) + i * 0x1c); };
        if (!its()) continue;
        const Asked says(its(), 0x24);
        if (!says.block->length) continue;
        become(said, says);
        if (in<uint8_t>(self, 0xa8) & 4 && !in<uint8_t>(self, 0xac)) {
            const Text closed(wide_text(words(0xf26490)));
            const GameTextRef escaped(words(0xf991cc));
            const Text open(wide_text(words(0xf3a648)));
            const Joined first(open, escaped.chars);
            const Joined whole(first, closed);
            put_after(said, whole);
        }
        to->block = said.shared();
        return to;
    }
    to->block = said.shared();
    return to;
}

// ---- 0x49bd10 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : int32_t { THOUGHTS = 0x100 };
struct ManyWays {   // how many ways each thought is put
    static int32_t *all() { return &at<int32_t>(0x12f46e8); }
    static const char *name(int32_t thought) { return at<const char *>(0x10ede48 + (uint32_t)thought * 4); }
    static void counted() {
        for (int32_t thought = 0; thought < THOUGHTS; thought++)
            for (int32_t n = 1;; n++) {
                char said[0x100];
                print(said, words(0xf30530), name(thought), n);
                struct Found {
                    uint32_t room[16];
                    explicit Found(const char *called) { tell(0x4040f0, room, called, 0x1303cfcu, 1u); }
                    ~Found() { tell(0xbd1880, room); }
                } const found(said);
                if (!found.room[2]) break;
                all()[thought] = n;
            }
    }
};
void put_anew(Text &text, const uint16_t *with) {
    let_go(text.block);
    text.block = wide_or_none(with);
}
void put_for(Text &text, uint32_t mark, const Text &its) {
    const Text what(wide_text(words(mark)));
    ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&text, &what, &its);
}
uint8_t *another_of_group(uint8_t *who, float amount) {
    uint8_t *const group = of<uint8_t *>(0x758b10, who);
    if (!group) return nullptr;
    const int32_t many = in<int32_t>(group, 0x48);
    if (many == 1) return who;
    // (the same one every time for the same thought: the chance starts from it, and is put back after)
    const auto chance_from = [](uint32_t seed) { of<void>(0x475170, (const void *)(uintptr_t)seed); };
    const uint32_t chance = singleton<uint32_t>(0x475220);
    chance_from((uint32_t)whole((Exact)amount * 100.0f));
    int32_t which = singleton<int32_t>(0x4751e0) % many;
    const auto one = [&] { return tell<uint8_t *>(0x773710, group, which); };
    uint8_t *other = one();
    if (other == who) {
        which += which == 0 ? 1 : -1;
        other = one();
    }
    chance_from(chance);
    return other;
}
Text *__fastcall thought_said(Text *to, int32_t thought, int32_t way, Reference about, Reference who, float amount) {
    g_repeats_zzzl++;
    __asm__ volatile("" : : "r"(&about), "r"(&who) : "memory");
    if (!*ManyWays::all()) ManyWays::counted();
    uint8_t *const own = part_of(&who.handle, 0x12f0020);
    const uint16_t *const its_own = own ? ask<const uint16_t *>(own, 4, thought, way) : nullptr;
    {
        Text said(no_wide_text());
        if (its_own) {
            put_anew(said, its_own);
        } else if (thought >= 0 && thought < THOUGHTS) {
            char name[0x100];
            print(name, words(0xf30530), ManyWays::name(thought), way % ManyWays::all()[thought] + 1);
            const LookedAt found(name);
            put_anew(said, found.ref.chars);
        } else {
            const LookedAt found(words(0xf30520));
            put_anew(said, found.ref.chars);
        }
        Text name(no_wide_text());
        if (field(about.handle, 0xc)) {
            uint8_t *const ride = part_of(&about.handle, 0x13cde74);
            if (ride && of<uint8_t>(0x49b3c0, (const void *)(uintptr_t)(uint32_t)thought)) {
                if (void *const design = of<void *>(0xa7c440, ride)) become(name, *of<const Text *>(0xa89bf0, design));
            } else if (uint8_t *const thing = part_of(&about.handle, 0x12f0020)) {
                const Asked its(thing, 0);
                become(name, its);
            }
        }
        put_for(said, 0xf2e02c, name);
        if (tell<int32_t>(0xbd0960, &said, words(0xf30508), 0u) != -1)
            if (uint8_t *const guest = part_of(&who.handle, 0x130654c))
                if (uint8_t *const other = another_of_group(guest, amount)) {
                    const Text mark(wide_text(words(0xf30508)));
                    Text room;
                    const Text *const its = tell<const Text *>(0x7c8700, other, &room);
                    ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&said, &mark, its);
                }
        to->block = said.shared();
    }
    forget(bytes(about));
    forget(bytes(who));
    return to;
}

// ---- 0x668de0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Thought {
    int32_t what;
    int32_t way;
    float when;
    Reference about, who;
};
static_assert(sizeof(Thought) == 0x34);
struct Thoughts {
    Thought *items;
    int32_t many;
};
struct ThoughtTold : Text {
    ThoughtTold(const Thought &one, const Reference &guest) {
        struct Told { const Thought &one; const Reference &guest; } told{one, guest};
        call_in_place_fast(0x49bd10, (uint32_t)(uintptr_t)this, (uint32_t)one.what, 0x30, [](uint8_t *area, void *context) {
            const Told &t = *(const Told *)context;
            field<float>(area, 0x2c) = t.one.when;
            referring_too(field<Reference>(area, 0x18), t.guest.handle);
            referring_too(field<Reference>(area, 4), t.one.about.handle);
            field<int32_t>(area, 0) = t.one.way;
        }, &told);
    }
};
struct DaySaid : Text {
    explicit DaySaid(float day) { ((void(__fastcall *)(Text *, uint8_t, float))0x444f10)(this, 0, day); }
};
// the thoughts listed, the last first: who has each when they are not all one's, what is thought and when; with where it is to be seen
void __thiscall thoughts_listed(uint8_t *self, Thoughts *thoughts) {
    g_repeats_zzzl++;
    of(0x49b930, thoughts);
    of(0x665e90, in<void *>(self, 0x24));
    for (int32_t i = thoughts->many - 1; i >= 0; i--) {
        const auto one = [&]() -> Thought & { return thoughts->items[i]; };
        if (!one().what) continue;
        uint32_t face = at(0x1302fac);
        switch (of<int32_t>(0x49b050, (const void *)(uintptr_t)(uint32_t)one().what)) {
        case 0: face = at(0x12fd810); break;
        case 1: face = at(0x1301dd8); break;
        }
        Text said(no_wide_text());
        Reference guest;
        referring_too(guest, in<uint8_t *>(self, 0x2c));
        if (field(in<uint8_t *>(self, 0x2c), 0xc)) {
            const auto named = [&](uint8_t *who, uint32_t at) {
                {
                    const Asked name(who + at, 0);
                    const Joined first(name, words(0xf2738c));
                    become(said, first);
                }
                forget(bytes(guest));
                refer(bytes(guest), of<uint8_t *>(0x805700, who));
            };
            if (uint8_t *const person = part_of(&one().who.handle, 0x1309020)) named(person, 0x48);
            else if (uint8_t *const animal = part_of(&one().who.handle, 0x12f4c64)) named(animal, 0x50);
        }
        {
            const ThoughtTold thought(one(), guest);
            const Text open(wide_text(words(0xf3cb10)));
            const Joined first(open, thought);
            const Joined whole(first, words(0xf3cb10));
            put_after(said, whole);
        }
        if (!at(0x1106c54)) singleton<void>(0x444090);
        {
            const DaySaid day(one().when);
            void *const list = in<void *>(self, 0x24);
            const auto shown_with = [&](const Reference &with) {
                struct Shown { const Text *said; Block day; uint8_t *handle; } shown{&said, day.shared(), with.handle};
                call_in_place(0x666ae0, list, 0x1c, [](uint8_t *area, void *context) {
                    const Shown &s = *(const Shown *)context;
                    field<Block>(area, 0x18) = s.day;
                    referring_too(field<Reference>(area, 4), s.handle);
                    field<const Text *>(area, 0) = s.said;
                }, &shown);
            };
            if (field(one().who.handle, 0xc)) shown_with(one().who);
            else if (field(one().about.handle, 0xc)) shown_with(one().about);
            else tell(0x666870, list, &said, face, day.shared());
        }
        forget(bytes(guest));
    }
}

// ---- 0x4214f0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct FileRow {
    Text name;
    uint32_t unknown[3];
    float unknown_too[4];
    uint8_t is_plain, is_folder, unknown_flag, can_be_opened, first;   // +0x20
    uint8_t pad[3];
    void *button;                                                       // +0x28
};
static_assert(sizeof(FileRow) == 0x2c);
struct BytesJoined : Text {
    BytesJoined(const Text &first, const Text &bytes) { tell(0xbd12c0, (void *)&first, this, &bytes); }
};
struct FileNamed : Text {
    explicit FileNamed(Files &of) { tell(0x4042d0, &of, this); }
};
void __fastcall files_listed(uint8_t *self) {
    g_repeats_zzzl++;
    of(0x420da0, self);
    Text &folder = in<Text>(self, 0x19c);
    become(in<Text>(in<void *>(self, 0x15c), 0x114), folder);
    FileRow *&rows = in<FileRow *>(self, 0x118);
    int32_t &many = in<int32_t>(self, 0x11c);
    const auto one_more = [&]() -> int32_t {
        const int32_t n = many;
        tell(0x420c10, &rows, n + 1);
        return n;
    };
    Files files(folder.block, words(0xf27998));
    for (; files.more(); files.next()) {
        const auto called = [&](int32_t row) {
            const FileNamed name(files);
            const BytesJoined whole(folder, name);
            become(rows[row].name, whole);
        };
        if (files.is_folder()) {
            const auto is_itself = [&] {
                const FileNamed name(files);
                const Text dot(made_by(0xbcfb10, words(0xf27994)));
                return tell<int32_t>(0xbcf040, (void *)&name, &dot) == 0;
            };
            if (is_itself()) continue;
            const int32_t row = one_more();
            called(row);
            FileRow &it = rows[row];
            it.is_folder = 1, it.is_plain = 0, it.first = 1, it.can_be_opened = 0, it.unknown_flag = 0;
        } else {
            const auto is_wanted = [&] {
                const FileNamed name(files);
                Text wide;
                tell(0xbcfef0, &wide, &name);
                return tell<uint8_t>(0x41d080, self, &wide) != 0;
            };
            if (!is_wanted()) continue;
            const int32_t row = one_more();
            rows[row].is_plain = 0, rows[row].is_folder = 0, rows[row].first = 0;
            called(row);
            rows[row].can_be_opened = 1, rows[row].unknown_flag = 0;
        }
    }
    // the folders first, each lot by name
    for (int32_t i = 0; i < many; i++)
        for (int32_t j = 0; j < i; j++) {
            const auto one = [&]() -> FileRow & { return rows[i]; };
            const auto other = [&]() -> FileRow & { return rows[j]; };
            const bool is_before = one().first && !other().first ? true : !one().first && other().first ? false : tell<int32_t>(0xbce9d0, &one(), &other()) < 0;
            if (!is_before) continue;
            struct Kept {
                uint32_t room[sizeof(FileRow) / 4];
                explicit Kept(const FileRow &of) {
                    for (uint32_t k = 0; k < sizeof(FileRow) / 4; k++) room[k] = ((const uint32_t *)&of)[k];
                    ((FileRow *)room)->name.block->holders++;
                }
                ~Kept() { let_go(((FileRow *)room)->name.block); }
            } const kept(one());
            tell(0x41c0e0, &one(), &other());
            tell(0x41c0e0, &other(), kept.room);
        }
    for (int32_t i = 0; i < many; i++) {
        void *const made = memory(0xe0);
        if (made) {
            {
                const char *const scope = field<const char *>(at<void *>(0x1103b34), 8);
                const Text name(scope ? wide_text(scope) : no_wide_text());
                tell(0x6af7e0, made, at(0x1103b34), &name);
            }
            in(made, 0) = 0xf273b8, in(made, 4) = 0xf273a0;
            in<void *>(made, 0xd4) = self, in<int32_t>(made, 0xd8) = i, in<uint8_t>(made, 0xdc) = 0;
        }
        const float where[4] = {0, 0, 100, 100};
        tell(0x6b1640, made, 6u, in<void *>(self, 0x100), where);
        rows[i].button = made;
    }
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb37860[] = {0x6a, 0xff, 0x68, 0x32, 0x35, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZL::StateSaid", 0xb37860, first_0xb37860, (&state_said), &g_repeats_zzzl);
static const uint8_t first_0x49bd10[] = {0x6a, 0xff, 0x68, 0xab, 0xfb, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZL::ThoughtSaid", 0x49bd10, first_0x49bd10, (&thought_said), &g_repeats_zzzl);
static const uint8_t first_0x668de0[] = {0x6a, 0xff, 0x68, 0xe3, 0x73, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZL::ThoughtsListed", 0x668de0, first_0x668de0, (&thoughts_listed), &g_repeats_zzzl);
static const uint8_t first_0x4214f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0x08, 0x6f, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZL::FilesListed", 0x4214f0, first_0x4214f0, (&files_listed), &g_repeats_zzzl);
