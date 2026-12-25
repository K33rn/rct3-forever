// Texts put together and files by them: a tutorial's texts written down, the pools' designs listed, music chosen, a design named anew, a picture brought down kept.
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzzc;

template <class T = uint32_t> T &in(const void *of, uint32_t at) { return *(T *)((uint8_t *)of + at); }
const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }
struct Joined : Text {   // one text after another
    Joined(const Block &first, const Block &second) { joined(first, &block, second); }
    Joined(const Block &first, const char *second) { joined(first, &block, second); }
    Joined(const char *first, const Block &second) { joined(first, &block, second); }
};
struct Given : Text {   // what a function gives
    explicit Given(uint32_t function) { of(function, &block); }
    Given(uint32_t function, void *self) { tell(function, self, &block); }
};
struct Numbered : Text {
    explicit Numbered(int32_t number) { numbered(&block, number); }
};
void become(Text &text, const Text &other) { text_shared(text.block, other.block); }
Block wide_or_none_of(const char *from) { return from ? wide_text(from) : no_wide_text(); }
Block game_folder() { return wide_or_none_of(of<const char *>(0xc03a80, nullptr)); }

// ---- 0xa1c290 ----------------------------------------------------------------------------------------------------------------------------------------------
struct Step { Block title, text; };
struct Steps { Steps *next; uint32_t unknown; Step *step; };   // (the last is an empty one)
struct WrittenTo {   // a file added to at its end
    uint32_t room[4];
    WrittenTo(const char *path, uint32_t how) {
        tell(0xbe5b20, room, path, how);
        tell(0xbe4090, room, of(0xbe4030, room));
    }
    void close() { of(0xbe5360, room); }
    ~WrittenTo() { of(0xbe4f30, room); }
};
Block text_and(const Block &first, const Block &second) {   // (for a function that lets it go)
    Block both;
    joined(first, &both, second);
    return both;
}
void __fastcall tutorial_written(uint8_t *self) {
    WrittenTo file(words(0xf88214), 2);
    const auto line = [&](Block text) { tell(0xa1bfe0, self, &file, text); };
    const Block &name = in<Block>(self, 0x78);
    line(wide_text(words(0xf264ad)));
    {
        const Text about(wide_text(words(0xf88208)));
        line(text_and(about.block, name));
    }
    {
        const Text start(wide_text(words(0xf881f8)));
        const Joined named(start.block, name), title(named.block, words(0xf881f0));
        line(text_and(title.block, in<Block>(self, 0x7c)));
    }
    int32_t number = 1;
    for (const Steps *at = in<const Steps *>(self, 0x60); at->next; at = at->next) {
        char which[16];
        print(which, words(0xf881e4), number);
        Text its;
        {
            const Text start(wide_text(words(0xf881f8)));
            const Joined named(start.block, name);
            joined(named.block, &its.block, which);
        }
        {
            const Joined title(its.block, words(0xf881d8));
            line(text_and(title.block, at->step->title));
        }
        {
            const Joined text(its.block, words(0xf881d0));
            line(text_and(text.block, at->step->text));
        }
        number++;
    }
    file.close();
}

// ---- 0xa83e10 ----------------------------------------------------------------------------------------------------------------------------------------------
struct PartOf : Text {
    PartOf(const Text &text, uint32_t from, int32_t count) { part_of_text(text.block, &block, from, count); }
};
struct DesignName : Text {
    explicit DesignName(const Text &of_file) { tell(0x401c30, &block, of_file.shared()); }
};
void __fastcall pool_designs_listed(uint8_t *self) {
    Block *&names = in<Block *>(self, 0xdc);
    int32_t &many = in<int32_t>(self, 0xe0);
    if (names) {
        uint32_t *const start = (uint32_t *)names - 1;
        ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(names, 4, *start, 0x4012e0);
        ((void(__cdecl *)(void *))0xbce010)(start);
        names = nullptr;
    }
    many = 0;
    const auto look_in = [&](const Text &folder) { tell(0xa83bb0, self, &folder.block); };
    {
        const Given product(0x458150), documents(0x458130);
        const Joined under(documents.block, words(0xf265e4)), its(under.block, product.block), pools(its.block, words(0xf33f78));
        look_in(pools);
    }
    {
        const Text folder(game_folder());
        const Joined pools(folder.block, words(0xf33f68));
        look_in(pools);
    }
    void *&list = in<void *>(self, 0xd8);
    tell(0x6a0b20, list, many);
    for (int32_t i = 0; i < many; i++) {   // each by its file's name alone, as a design is called
        Text name(names[i]);
        name.block->holders++;
        const int32_t slash = tell<int32_t>(0xbcef20, &name.block, 0x5cu, -1);
        if (slash != -1) become(name, PartOf(name, slash + 1, -1));
        const int32_t dot = tell<int32_t>(0xbd0ab0, &name.block, words(0xf27994), -1);
        if (dot != -1) become(name, PartOf(name, 0, dot));
        become(name, DesignName(name));
        void *const its = list;
        text_shared(in<Block *>(its, 0x1c8)[i], name.block);
        of(0x6a0560, its);
    }
    tell(0x6a0040, list, 0u);
}

// ---- 0x439c90 ----------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall music_chosen(uint8_t *self, const Block *chosen) {
    Block &music = in<Block>(self, 0x2e0);
    void *&playing = in<void *>(self, 0x35c);
    const auto is_none = [&] {
        const Text none(wide_text(words(0xf264ad)));
        return tell(0xbce970, &music, &none.block) == 0;
    };
    text_shared(music, *chosen);
    of(0x4797e0, nullptr, chosen);
    if (playing) {
        of(0x475d50, playing);
        tell(0x475d00, playing, 1u);
    }
    if (!self[0x54] && playing) of(0x476930, playing);
    playing = nullptr;
    if (!is_none()) {
        playing = nullptr;
        Text folder;
        {
            const Text game(game_folder());
            joined(game.block, &folder.block, words(0xf2867c));
        }
        const auto look = [&] { tell(0x439760, self, folder.shared()); };
        look();
        if (!playing) {   // the player's own
            {
                const Given product(0x458150), mine(0x458170);
                const Joined under(mine.block, words(0xf265e4));
                become(folder, Joined(under.block, product.block));
            }
            look();
            if (!playing) {
                let_go(music);
                music = wide_text(words(0xf264ad));
            }
        }
    }
    if (!is_none() && playing) tell(0x475cb0, playing, 1u);
}

// ---- 0x439760 ----------------------------------------------------------------------------------------------------------------------------------------------
// The music chosen looked for in a folder and those in it, and played when it is there.
uint8_t __thiscall music_looked_for(uint8_t *self, Block folder_for_good) {
    const Text folder(folder_for_good);
    const Block &music = in<Block>(self, 0x2e0);
    const auto is = [](const FileName &file, uint32_t name) {
        const Text it(made_by(0xbcfb10, words(name)));
        return tell(0xbcf040, (void *)&file.block, &it.block) == 0;
    };
    Files files(folder.block, words(0xf27998));
    for (; files.more(); files.next()) {
        if (!files.is_folder()) {
            const auto is_it = [&] {
                const FileName file(files);
                return tell(0xbcf170, (void *)&file.block, &music) == 0;
            };
            if (!is_it()) continue;
            const Joined start(folder.block, words(0xf265e4)), path(start.block, music);
            in(self, 0x35c) = ((uint32_t(__fastcall *)(const Block *, uint8_t, uint32_t))0x476fb0)(&path.block, 0, 1);
            return 1;
        }
        const bool is_another = !is(FileName(files), 0xf27994) && !is(FileName(files), 0xf27840);
        if (!is_another) continue;
        const auto is_in_it = [&] {
            const FileName file(files);
            const Joined start(folder.block, words(0xf265e4));
            Block path;
            joined_bytes(start.block, &path, file.block);
            return tell<uint8_t>(0x439760, self, path) != 0;
        };
        if (is_in_it()) return 1;
    }
    return 0;
}

// ---- 0x6888d0 ----------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { CHOSEN = 4 };
void __thiscall design_heard(uint8_t *self, const void *from, uint32_t what) {   // (self is the part of a window that listens)
    Block &name = in<Block>(self, 0x40);
    uint8_t *const window = self - 0x154;
    const auto designs = [&] { return in<uint8_t *>(in<uint8_t *>(self, 0x14), 0x178); };
    const auto typed = [&](Block *to) { return ask<Block *>(in<void *>(designs(), 0xe0), 0xf4, to); };
    if (from == self + 0x48) {
        if (what != CHOSEN) return;
        const auto taken_away = [&] {
            Text folder;
            const Block &its_folder = *tell<Block *>(0x688230, in<void *>(self, 0x14), &folder.block);
            const Joined path(its_folder, name);
            const Bytes file(path.block);
            return of<uint8_t>(0xbe4650, &file.block) != 0;
        };
        if (!taken_away()) return;
        ask(window, 0x104);
        self[0x178] = 0;
        return;
    }
    if (from != self + 0xe0) return;
    if (what == CHOSEN) {
        const auto path_of = [&](Text &path, const Block &named) {
            const Given folder(0x6879a0, window);
            joined(folder.block, &path.block, named);
        };
        Text was, now;
        path_of(was, name);
        {
            Text wanted;
            const Block &its = *typed(&wanted.block);
            path_of(now, its);
        }
        const auto named_anew = [&] {
            const Bytes to(now.block), old(was.block);
            return of<uint8_t>(0xbe46c0, &old.block, &to.block) != 0;
        };
        if (named_anew()) {
            Text wanted;
            text_shared(name, *typed(&wanted.block));
            return;
        }
        void *const room = memory(0x98);
        void *const box = room ? tell<void *>(0x6a5e20, room, 0x2e796fc2u, 0u, 0u) : nullptr;
        const Block start = wide_text(words(0xf264ad)), title = wide_text(words(0xf264ad));
        const GameTextRef found(words(0xf52308));
        box_asks(box, words_of(found), title, nullptr, ONE_BUTTON, start);
    }
    text_shared(in<Block>(designs(), 0xe8), name);
    of(0x6b08f0, in<void *>(designs(), 0xe0));
}

// ---- 0x464b30 ----------------------------------------------------------------------------------------------------------------------------------------------
struct Brought {   // a picture brought down
    Block name;
    uint32_t state;
    uint32_t unknown;
    void *way;   // (the one that brought it)
    uint32_t unknown_two[6];
    int32_t wide, high;
    uint32_t unknown_three;
    uint8_t is_here, is_shown;
    uint8_t unknown_four[10];
    uint32_t pictures[2];
    float waited;
    uint8_t unknown_five, is_soon;
    uint8_t unknown_six[6];
    void *data;
    uint32_t data_size;
    uint8_t is_data_whole;
};
static_assert(__builtin_offsetof(Brought, wide) == 0x28 && __builtin_offsetof(Brought, is_here) == 0x34 && __builtin_offsetof(Brought, pictures) == 0x40 && __builtin_offsetof(Brought, waited) == 0x48
    && __builtin_offsetof(Brought, is_soon) == 0x4d && __builtin_offsetof(Brought, data) == 0x54 && __builtin_offsetof(Brought, is_data_whole) == 0x5c);
enum : uint32_t { NOT_BROUGHT = 8, KEPT = 10 };
void __thiscall picture_brought(uint8_t *self, Brought *it) {
    uint32_t size = 0;
    const void *data = nullptr;
    if (at<int(__cdecl *)(void *, const void **, uint32_t *)>(0x1106e14)(it->way, &data, &size)) {
        it->state = NOT_BROUGHT;
        it->way = nullptr;
        return;
    }
    it->state = KEPT;
    Text path(no_wide_text());
    const char *const said = at<const char *(__cdecl *)(void *)>(0x1106e28)(it->way);
    let_go(path.block);
    path.block = wide_or_none_of(said);
    if (!path.block->length) return;
    Text folder;
    {
        const Given product(0x458150), documents(0x458130);
        const Joined under(documents.block, words(0xf265e4)), its(under.block, product.block);
        joined(its.block, &folder.block, words(0xf2a7dc));
    }
    const auto files = [] {
        const Text kind(made_by(0xbcfb10, words(0xf264ad)));
        return of<void *>(0xc16d10, &kind.block);
    };
    void *const its_files = files();
    {
        const Bytes its(folder.block);
        ask(its_files, 0x34, &its.block);
    }
    int32_t about[7];
    const bool known = !((int32_t(__stdcall *)(const void *, uint32_t, int32_t *))0xcf1be6)(data, size, about);
    it->high = known ? about[1] : 0;
    it->wide = known ? about[0] : 0;
    Text measures;   // (never used)
    {
        const Numbered high(it->high), wide(it->wide);
        const Joined first(words(0xf26540), wide.block), by(first.block, words(0xf276cc));
        joined(by.block, &measures.block, high.block);
    }
    {
        const Joined its(folder.block, it->name);
        become(path, Joined(its.block, words(0xf2a7d4)));
    }
    void *const file = ((void *(__cdecl *)(const char *, const char *))0xddd64e)(letters_of(path.block), words(0xf29ca8));
    if (!file) return;
    ((uint32_t(__cdecl *)(const void *, uint32_t, uint32_t, void *))0xdde2f1)(data, 1, size, file);
    ((int(__cdecl *)(void *))0xdddedc)(file);
    ((int(__cdecl *)(void *))0xddd40e)(file);
    if (!it->pictures[1]) tell(0x460e80, it->pictures, 1u);
    if (it->data) {
        ((void(__cdecl *)(void *))0xbce010)(it->data);
        it->data = nullptr;
    }
    it->data_size = 0;
    it->is_data_whole = 0;
    it->is_here = 1;
    tell(0x45fad0, self, &path.block, it->pictures[0]);
    it->is_shown = 1;
    tell(0x463a00, self + 0x84c, tell(0x45eab0, self, it));
    it->is_soon = in(singleton<void *>(0x440fd0), 0x74) == 0x17 && it->waited < 1.5f;
    it->waited = 0;
    tell(0x45ee70, it, 0u);
    tell(0x45ee70, in<void *>(self, 0x1c), 1u);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa1c290[] = {0x6a, 0xff, 0x68, 0x9c, 0xa6, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZC::TutorialWritten", 0xa1c290, first_0xa1c290, (&tutorial_written), &g_repeats_zzzc);
static const uint8_t first_0xa83e10[] = {0x6a, 0xff, 0x68, 0xb3, 0x45, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZC::PoolDesignsListed", 0xa83e10, first_0xa83e10, (&pool_designs_listed), &g_repeats_zzzc);
static const uint8_t first_0x439c90[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0xec, 0x86, 0xe0, 0x00, 0x50};
REWRITE("RepeatsZZZC::MusicChosen", 0x439c90, first_0x439c90, (&music_chosen), &g_repeats_zzzc);
static const uint8_t first_0x439760[] = {0x6a, 0xff, 0x68, 0x6b, 0x86, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZC::MusicLookedFor", 0x439760, first_0x439760, (&music_looked_for), &g_repeats_zzzc);
static const uint8_t first_0x6888d0[] = {0x6a, 0xff, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x68, 0x6c, 0xa9, 0xe3, 0x00, 0x50};
REWRITE("RepeatsZZZC::DesignHeard", 0x6888d0, first_0x6888d0, (&design_heard), &g_repeats_zzzc);
static const uint8_t first_0x464b30[] = {0x6a, 0xff, 0x68, 0xde, 0xc0, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZC::PictureBrought", 0x464b30, first_0x464b30, (&picture_brought), &g_repeats_zzzc);
