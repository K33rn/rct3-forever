// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): the program's start (which makes
// a player's folders one by one) and its end, films of the game begun, an amount of money written, the first pictures shown, what is
// listed for an object, and who a piece of news is about.
#include "known_things.h"
#include "repeats.h"

namespace {

volatile long g_repeats_r;

template <class T = void> T alone(uint32_t function) { return ((T(__cdecl *)())function)(); }
void freed(void *thing) { ((void(__cdecl *)(void *))0xbce000)(thing); }
void *named(Text &to, uint32_t function) { return of<void *>(function, &to.block); }

// ---- the program's end --------------------------------------------------------------------------------------------------------
enum How : uint8_t {
    CALL,          // a function of its own
    TOLD,          // the one there is, if any, told
    DELETED,       // the one there is deleted by its class's first function
    DELETED_LATER, // (or by its second)
    FREED,         // its ending called, then its memory let go
};
struct Step {
    How how;
    uint32_t what, by;   // (the function, or where the one there is is kept; its ending)
    bool stays = false;  // (where it was still says so)
};
void ended(const Step &step) {
    if (step.how == CALL) return alone(step.what);
    void *&one = at<void *>(step.what);
    if (step.how == TOLD) {
        if (one) of(step.by, one);
        return;
    }
    if (one) {
        if (step.how == FREED) {
            void *const thing = one;
            of(step.by, thing);
            freed(thing);
        } else ask(one, step.how == DELETED ? 0 : 4, 1u);
    }
    if (!step.stays) one = nullptr;
}
template <size_t N> void all_ended(const Step (&steps)[N]) {
    for (const Step &step : steps) ended(step);
}
void memory_ended(uint32_t kept) {   // (nothing there but memory: forgotten first)
    void *&one = at<void *>(kept);
    if (void *const thing = one) {
        one = nullptr;
        freed(thing);
    }
    one = nullptr;
}
void __fastcall game_ended(void *) {
    g_repeats_r++;
    alone(0x814b00);
    if (void *const held = at<void *>(0x12f503c))
        if (void *const thing = field<void *>(held, 0x18)) ask(thing, 0, 1u);
    static const Step FIRST[] = {{CALL, 0x988a40}, {DELETED, 0x13417d0}, {FREED, 0x1106c60, 0x4456e0}, {CALL, 0x9eb970}};
    all_ended(FIRST);
    void *&people = at<void *>(0x1306cd0);
    if (!people)
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    of(0x7b50d0, people);
    static const Step SECOND[] = {
        {FREED, 0x1306554, 0x76e000}, {CALL, 0xa0bc10},     {DELETED, 0x12f8084},         {DELETED, 0x13428dc}, {CALL, 0x620d90},     {CALL, 0x79bfd0},     {CALL, 0x42e930},     {CALL, 0x4ded30},
        {TOLD, 0x12f4e4c, 0x4ccdb0},  {TOLD, 0x13d01e8, 0xb91210}, {FREED, 0x1106d8c, 0x4782d0}, {CALL, 0x6926e0},     {CALL, 0xa9ec10},     {CALL, 0x8e3040},     {DELETED, 0x13060b8}, {DELETED, 0x1305e20},
        {DELETED, 0x12f7eb4},         {DELETED, 0x12f523c}, {DELETED, 0x1306c68},         {DELETED, 0x1103c1c}, {DELETED, 0x1106cf8}, {CALL, 0x470e90},     {CALL, 0x512480},     {CALL, 0x8b09b0},
        {DELETED, 0x133a1d8},         {CALL, 0x9c6030},     {DELETED, 0x13429e4},         {CALL, 0x409db0},     {DELETED, 0x133a174}, {DELETED, 0x133a25c}, {CALL, 0x410710},     {CALL, 0x9c51c0},
        {CALL, 0x9f3eb0}};
    all_ended(SECOND);
    {
        uint32_t loose = 0xf285a0;
        of(0x7fafc0, &loose);
    }
    static const Step THIRD[] = {{CALL, 0x9daad0}, {CALL, 0xa90e10}, {DELETED, 0x1306cd0, 0, true}, {CALL, 0xa271d0}, {DELETED, 0x1341408}};
    all_ended(THIRD);
    memory_ended(0x13ce524);
    static const Step FOURTH[] = {{CALL, 0x963e20}, {CALL, 0x93d580}, {CALL, 0xb6b560}, {DELETED, 0x13cead8}, {FREED, 0x130b464, 0x478630}, {FREED, 0x13ce548, 0xae7cf0}, {DELETED, 0x1106cf8}};
    all_ended(FOURTH);
    memory_ended(0x13ce654);
    static const Step FIFTH[] = {{CALL, 0x49df20}, {CALL, 0x4b4880}, {CALL, 0x757b10}, {DELETED, 0x13063f4, 0, true}};
    all_ended(FIFTH);
    at<uint8_t>(0x13063f8) = 1;
    static const Step SIXTH[] = {
        {CALL, 0x4cc400}, {CALL, 0xb90f70}, {CALL, 0x53c4e0}, {CALL, 0x47c200}, {CALL, 0x680890}, {CALL, 0x6b2d90}, {FREED, 0x13070cc, 0x7be130, true}, {CALL, 0x83fa90}, {CALL, 0x874c30}, {CALL, 0x702f80}, {CALL, 0x445ff0},
        {CALL, 0xb967e0}, {CALL, 0x8e6130}, {CALL, 0x85bce0}, {CALL, 0x47eb50}, {CALL, 0x9655a0}, {CALL, 0x8545c0}, {CALL, 0x9de660}, {FREED, 0x130ac58, 0x811a00}, {CALL, 0x87b550}, {CALL, 0x409ec0}, {CALL, 0x40d980},
        {CALL, 0xce92a0}, {CALL, 0xcefda0}, {CALL, 0x49abb0}, {CALL, 0x425b60}, {CALL, 0x4823a0}, {CALL, 0x9df9e0}, {DELETED, 0x1341864, 0, true}, {DELETED, 0x1341930, 0, true}, {DELETED, 0x1341550}, {DELETED, 0x13ce668},
        {DELETED, 0x1341da8}, {DELETED, 0x1341d48}, {CALL, 0x884310}, {CALL, 0x4a0e30}, {CALL, 0xb92560}, {CALL, 0xa2aed0}, {CALL, 0xa2a190}, {CALL, 0xb341e0}, {CALL, 0xb10970}, {CALL, 0x7fa7c0}, {CALL, 0xcee290},
        {CALL, 0x7260e0}, {FREED, 0x13063d8, 0x7321d0}, {FREED, 0x1306450, 0x73ab90}, {FREED, 0x13ce3dc, 0xac3e40}, {FREED, 0x13d05e0, 0xba5e50}, {CALL, 0x744f00}, {CALL, 0xa0ac90}, {CALL, 0x6ef410}, {FREED, 0x1400360, 0xcdcf10},
        {CALL, 0x492330}, {CALL, 0x42dde0}, {CALL, 0x497e70}, {CALL, 0xcc2420}, {FREED, 0x13ce5c0, 0xaf0a10}, {CALL, 0xcc2a70}, {CALL, 0x983700}, {DELETED_LATER, 0x1106e38}};
    all_ended(SIXTH);
    if (uint8_t *const kept = at<uint8_t *>(0x1305be4)) ask(kept + 4, 0, 1u);
    at(0x1305be4) = ~0u;
    static const Step LAST[] = {{FREED, 0x12f5770, 0x618f10}, {CALL, 0xa1f9f0}, {CALL, 0x4965e0}, {FREED, 0x1341dcc, 0xa04380, true}, {FREED, 0x12f4634, 0x48b990}, {CALL, 0x8f9310}, {CALL, 0x806230}, {CALL, 0xbecf30}, {CALL, 0x43ff10},
                                {DELETED_LATER, 0x133a0f4}, {DELETED_LATER, 0x133a380}, {CALL, 0x83fa90}, {FREED, 0x13064e8, 0x752380}};
    all_ended(LAST);
}

// ---- the program's start ------------------------------------------------------------------------------------------------------
int __stdcall game_started(void *program, void *before, char *line, uint32_t shown) {
    g_repeats_r++;
    enum : uint32_t { ERROR_BOX = 0x2010 };   // (what a system message shows: a stop sign, before all else)
    const auto message = [](const char *words) { at<void(__stdcall *)(void *, const char *, const char *, uint32_t)>(0xf263f8)(nullptr, words, "", ERROR_BOX); };
    const char *const PACK = "RCT3.dgf";
    void *&window = at<void *>(0x1106dbc);
    ((void(__stdcall *)(char *))0x4573e0)(line);
    Text programs, documents;   // the folders of all players' things, and of this player's
    named(programs, 0x458820);
    named(documents, 0x458130);
    void *disk;
    {
        const Text none(made_by(0xbcfb10, ""));
        disk = of<void *>(0xc16d10, &none.block);
    }
    const auto folder_made = [disk](const Block &path) {
        const Bytes name(path);
        ask(disk, 0x34, &name.block);
    };
    // each folder is `in`, a word between, the game's own name, and what comes after
    struct Path {
        Text game, other, start, both, whole;
        const Block *its;
        Path(const Block &in, const char *between, const char *after = nullptr) {
            named(game, 0x458150);
            made(in, between, after);
        }
        explicit Path(uint32_t in) {
            named(game, 0x458150);
            made(*(const Block *)named(other, in), "\\", nullptr);
        }
        void made(const Block &in, const char *between, const char *after) {
            its = joined(*joined(in, &start.block, between), &both.block, game.block);
            if (after) its = joined(*its, &whole.block, after);
        }
    };
    {
        Text path;
        folder_made(*joined(programs.block, &path.block, "\\Atari"));
    }
    folder_made(*Path(programs.block, "\\Atari\\").its);
    folder_made(*Path(documents.block, "\\").its);
    static const char *const FOLDERS[] = {"\\Coasters", "\\Campaigns", "\\Pools", "\\Scenarios", "\\Start New Scenarios", "\\Parks", "\\LaserEffects", "\\FireworkEffects", "\\WaterJetEffects", "\\LaserWriting", "\\Fireworks"};
    for (const char *const folder : FOLDERS) folder_made(*Path(documents.block, "\\", folder).its);
    folder_made(*Path(0x458170).its);
    folder_made(*Path(0x4583a0).its);
    folder_made(*Path(0x4585d0).its);
    // two files a player has from the start
    const auto copied = [](const Block &to, const Block &from) { of(0x458840, &to, &from); };
    Text music;
    {
        Path path(programs.block, "\\Atari\\", "\\MusicGenre.txt");
        music.block = path.whole.handed_over();
    }
    if (!is_file(music.block)) copied(music.block, Text(wide_text("Music\\MusicGenre.txt")).block);
    const char *const DISPLAY = "\\Fireworks\\Stratosphere.fwd";
    if (!is_file(*Path(documents.block, "\\", DISPLAY).its)) {
        const Text from(wide_text("FireworkDisplays\\Stratosphere.fwd"));
        copied(*Path(documents.block, "\\", DISPLAY).its, from.block);
    }
    alone(0x47aea0);
    at<uint8_t>(0x13d2a90) = 1;
    at<uint8_t>(0x10f2ec4) = at<uint8_t>(0x10f2ec0) = at<uint8_t>(0x10f2ec1) = 0;
    at<uint8_t>(0x10f2ec3) = 1;
    static const uint32_t KINDS[] = {   // each kind of thing files are made of, known
        0xcc0a40, 0xbca920, 0xbca980, 0xce1b20, 0xcee2f0, 0xbbffa0, 0xce1de0, 0xcd1ef0, 0xbbe1a0, 0xbc0430, 0xcc26c0, 0xbcb660, 0xbc95b0, 0xccdd70, 0xbc3a80, 0xbcc810, 0xbb3b00, 0xbb38b0, 0xbb3650,
        0xbb3400, 0xbb31b0, 0xbb2f60, 0xbb2d10, 0xbb2ac0, 0xbb2810, 0xbcd2a0, 0xbbf5b0, 0xce5e40, 0xcf1770, 0xbcca60, 0xbbdf50, 0xbcd720, 0xbcd4f0, 0xbca120, 0xccdb30, 0xccd900, 0xbbe7f0, 0xbbe810,
        0xbcccb0, 0xbcd950, 0xbc9a50, 0xcc0c90, 0xbc01e0, 0xccb300, 0xccd6c0, 0xce2940, 0xbccf00, 0xbc0680, 0xbb5e00, 0xbc9800};
    for (const uint32_t kind : KINDS) alone(kind);
    ((void(__fastcall *)(uint32_t))0x475170)(((uint32_t(__cdecl *)(uint32_t))0xdde33d)(0));   // (chance begun by the time)
    alone(0x456f60);
    of(0x464960, at<void *>(0x1106e38));
    struct { uint32_t unknown; int32_t wrong; } pictures;
    of(0xbd3bf0, &pictures);
    if (pictures.wrong != -1) {
        char words[0x1000];
        tell(0xbf9a00, &pictures, words, 0x1000u);
        message(words);
        return -1;
    }
    ((void(__fastcall *)(uint32_t))0x4470b0)(0);
    static const struct { uint32_t from, to; } CHOSEN[] = {{0x1106c8c, 0x13d3174}, {0x1106c98, 0x13d3175}, {0x1106c9c, 0x13d3176}, {0x1106ca0, 0x13d3177}, {0x1106ca4, 0x13d3178}, {0x1106ca8, 0x13d3179},
                                                           {0x1106cac, 0x13d317a}, {0x1106cb0, 0x13d317b}, {0x1106cb4, 0x13d3172}};
    for (const auto &one : CHOSEN) at<uint8_t>(one.to) = at(one.from) != 0;
    at(0x13d317c) = at(0x1106cb8);
    at(0x10f2f30) = 0;
    if (!of<uint8_t>(0x438a70, PACK)) {   // (started from elsewhere: where the program is becomes the folder)
        char where[0x104];
        Text path(((Block(__fastcall *)(uint8_t))0xbd0520)(1));
        at<uint32_t(__stdcall *)(void *, char *, uint32_t)>(0xf260dc)(program, where, sizeof where);
        let_go(path.block);
        path.block = made_by(0xbcfb10, where);
        {
            Text folder;
            const int32_t end = tell<int32_t>(0xbcf540, &path.block, (uint32_t)'\\', -1);
            text_shared(path.block, *tell<Block *>(0xbd0e90, &path.block, &folder.block, 0u, end));
        }
        if (path.block->room <= path.block->length || path.block->bytes[path.block->length]) {
            tell(0xbd02b0, &path.block, path.block->length);
            path.block->bytes[path.block->length] = 0;
        }
        at<uint32_t(__stdcall *)(const char *)>(0xf260d8)(path.block->bytes);
    }
    uint32_t looked_in[2];
    of(0xc03a50, looked_in);
    const auto is_whole = [](const char *folder) { return ((uint8_t(__fastcall *)(const char *, uint8_t))0x457fa0)(folder, 0) != 0; };
    const auto is_found = [&is_whole] {   // (where it was started, or where the game is)
        if (is_whole(nullptr)) return true;
        const char *const its = alone<const char *>(0xc03a80);
        Text folder(its ? wide_text(its) : no_wide_text());
        return is_whole(letters_of(folder.block));
    };
    if (!is_found()) {
        // the message its installer left for that
        typedef int32_t(__stdcall * Asked)(void *, const char *, void *, uint32_t *, char *, uint32_t *);
        const char *const WORDS = "SEQUENCE_ERROR_DIALOG";
        void *key;
        if (!at<int32_t(__stdcall *)(uint32_t, const char *, void **)>(0xf26004)(0x80000002, "Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\{907B4640-266B-4A21-92FB-CD1A86CD0F63}\\", &key)) {
            uint32_t size = 0, kind;
            const Asked asked = at<Asked>(0xf26000);
            const int32_t got = asked(key, WORDS, nullptr, &kind, nullptr, &size);
            if (got == 0 || got == 0xea) {   // (there is more than none)
                size += 10;
                char *const words = ((char *(__cdecl *)(uint32_t))0xbcdfd0)(size);
                asked(key, WORDS, nullptr, nullptr, words, &size);
                message(words);
                ((void(__cdecl *)(void *))0xbce010)(words);
            }
            at<int32_t(__stdcall *)(void *)>(0xf26008)(key);
        }
        window = nullptr;
        alone(0xc08110), alone(0xc03a70), alone(0xbd3c10);
        return -1;
    }
    of(0xc07c80, (const void *)0x457c00);
    const uint32_t &full = at(0x10edab8), &wide = at(0x10ed668), &high = at(0x10ed67c), &deep = at(0x10ed7bc);
    const uint32_t buffers = full ? 3 : 2, chosen = at(0x10ed690);
    const uint32_t shown_by = chosen == 1 ? 4 : chosen == 2 ? 3 : 2;
    const auto option = [](uint32_t which, uint32_t value) { ((void(__fastcall *)(uint32_t, uint32_t))0x479630)(which, value); };
    window = ((void *(__fastcall *)(void *, void *, char *, const char *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xc07f80)(program, before, line, "RCT3", 0, 0, wide, high, full != 0, 1);
    if (window) {
        struct { uint32_t wide, high, unknown8, by, deep, unknown14; uint8_t is_in_window; } screen = {wide, high, 0, shown_by, deep, 0, 1};
        void *maker = at<void *>(0x13d3180);
        if (!maker) maker = alone<void *>(0xc04430);
        void *const game = tell<void *>(0xc045a0, maker, &screen, buffers, 0u, 0u, 0u);
        option(0x11, screen.deep);
        if (shown_by == 2) at<uint8_t>(0x1106dc1) = 1;
        if (ask<uint8_t>(ask<void *>(game, 0xcc), 0x18)) at<uint8_t>(0x1106dc2) = 1;
        of(0x9402f0, (const void *)0x133a2bc);
        {
            uint32_t pack[0x274 / 4];
            tell(0xc0bed0, pack, 0x100000u);
            tell(0xc161e0, pack, PACK);
            tell(0xbe3820, at<void *>(0x13d0e04), pack, 0u);
            of(0xc0fdb0, pack);
        }
        ((void(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0x4572e0)(full != 0, shown_by == 2, wide, high, deep, at(0x10eda90));
        ((void(__fastcall *)(uint32_t))0xc08310)(shown);
        uint8_t *&options = at<uint8_t *>(0x12f4618);
        const uint8_t *const its = options;
        ((void(__fastcall *)(uint32_t, uint32_t))0x4797b0)(0, its[0]);
        const auto value = [its](uint32_t at_) { return *(const uint32_t *)(its + at_); };
        option(2, !its[1]);
        option(0, value(4));
        option(1, value(8));
        option(0x11, value(0xc));
        const uint32_t loud = value(0x10);
        ((void(__fastcall *)(uint32_t, uint32_t, uint32_t))0x4796f0)(0x1c, loud, loud);
        if (uint8_t *const done = options) {
            of(0x4837e0, done);
            freed(done);
        }
        ask(game, 0xc, 1u);
        window = nullptr;
        alone(0xc08110);
    }
    alone(0xc03a70), alone(0xbd3c10);
    return 0;
}

// ---- a film of the game ---------------------------------------------------------------------------------------------------------
void films_folder(Text &folder) {
    Text game, documents, start, both;
    const Block &its = *(const Block *)named(game, 0x458150);
    joined(*joined(*joined(*(const Block *)named(documents, 0x4585d0), &start.block, "\\"), &both.block, its), &folder.block, "\\");
}
struct Film {   // what both kinds of film begin with
    uint32_t table;
    uint8_t is_good, unknown5[3];
    uint32_t unknown8;
    int32_t wide, high, rate;   // +0xc
    uint32_t unknown18;
};
struct Header { uint32_t size; int32_t wide, high; uint16_t planes, bits; uint32_t rest[6]; };   // (what a picture is like, as the system says it)
static_assert(sizeof(Header) == 0x28);

struct OldFilm : Film { void *file, *stream, *packed; uint8_t *picture; };   // +0x1c
bool old_film_begun(OldFilm &film, const char *path) {
    enum : uint32_t { VIDEO = 0x73646976, INDEO = 0x30357669 };
    if (((int32_t(__stdcall *)(void **, const char *, uint32_t, void *))0xddc778)(&film.file, path, 0x1000, nullptr) < 0) return false;
    struct { uint32_t kind, by, how, can; uint16_t first, language; uint32_t scale, rate, start, length, before, room, quality, each; int32_t left, top, right, bottom; uint32_t edits, changes; char name[0x40]; } about = {};
    static_assert(sizeof about == 0x8c);
    about.kind = VIDEO;
    about.scale = 1;
    about.rate = film.rate;
    about.quality = 10000;
    about.each = film.wide * film.high * 3;
    about.right = film.wide, about.bottom = film.high;
    if (((int32_t(__stdcall *)(void *, void **, void *))0xddc772)(film.file, &film.stream, &about) < 0) return false;
    struct Packed { uint32_t kind, by, every, quality, rate, how; void *format; uint32_t format_size; void *own; uint32_t own_size, between; } packed = {};
    packed.kind = VIDEO;
    packed.quality = 10000;
    packed.how = 8;
    if (*at<uint8_t *>(0x12f4618)) {
        packed.by = INDEO;
        packed.own = &packed;
        packed.own_size = 0x30;
    } else {   // (the player chooses)
        Packed *all = &packed;
        if (((int32_t(__stdcall *)(void *, uint32_t, uint32_t, void **, Packed **))0xddc76c)(nullptr, 0, 1, &film.stream, &all) != 1) return false;
    }
    if (((int32_t(__stdcall *)(void **, void *, Packed *, void *))0xddc766)(&film.packed, film.stream, &packed, nullptr) < 0) return false;
    Header picture = {sizeof(Header), film.wide, film.high, 1, 24, {}};
    return ((int32_t(__stdcall *)(void *, uint32_t, void *, uint32_t))0xddc760)(film.packed, 0, &picture, sizeof picture) >= 0;
}
OldFilm *__fastcall old_film_made(OldFilm *film) {
    g_repeats_r++;
    of(0x4686d0, film);
    film->table = 0xf2c814;
    film->file = film->stream = film->packed = nullptr, film->picture = nullptr;
    if (!film->is_good) return film;
    char path[0x3f0];
    {
        Text folder;
        films_folder(folder);
        Files files(folder.block, "Movie*.avi");
        const int32_t number = next_number(files, 13, 5);
        print(path, "%sMovie%04d.avi", letters_of(folder.block), number);
    }
    if (!old_film_begun(*film, path)) {
        film->is_good = 0;
        return film;
    }
    film->picture = ((uint8_t * (__cdecl *)(uint32_t))0xbcdfd0)(film->wide * film->high * 3);
    ((uint32_t(__cdecl *)(uint32_t, uint32_t))0xdde54d)(at(0x10f2f6c), 0x30300);
    return film;
}

// The newer kind is written by the system's own objects.
struct NewFilm : Film {
    Header picture;                                 // +0x1c
    void *library, *profiles, *profile, *writer;    // +0x44
    int32_t input;                                  // +0x54
    uint32_t unknown58;
    int32_t each;                                   // +0x5c
};
template <class... A> int32_t com(void *object, uint32_t slot, A... a) { return ((int32_t(__stdcall *)(void *, A...))field(*(void **)object, slot))(object, a...); }
void released(void *&object) {
    if (!object) return;
    com(object, 8);
    object = nullptr;
}
bool is_same_kind(const void *a, uint32_t b) {
    for (uint32_t i = 0; i < 4; i++)
        if (((const uint32_t *)a)[i] != ((const uint32_t *)(uintptr_t)b)[i]) return false;
    return true;
}
bool new_film_begun(NewFilm &film, const uint16_t *path) {
    const auto wide_print = [](uint16_t *to, uint32_t form, auto... a) { ((int(__cdecl *)(uint16_t *, uint32_t, ...))0xdde6c9)(to, form, a...); };
    const auto found = [&film](const char *name) { return at<void *(__stdcall *)(void *, const char *)>(0xf260d4)(film.library, name); };
    enum : uint32_t { INPUTS = 0x18, INPUT = 0x1c, INPUT_PUT = 0x20, WAYS = 0x24, WAY = 0x28, BEGUN = 0x2c };   // (what a writer is asked)
    const int32_t rate = film.wide <= 640 ? 1500000 : film.wide <= 800 ? 4000000 : 6000000;
    film.library = at<void *(__stdcall *)(const char *)>(0xf260d0)("WMVCORE");
    if (!film.library) return false;
    void *const make_profiles = found("WMCreateProfileManager");
    if (!make_profiles || ((int32_t(__stdcall *)(void **))make_profiles)(&film.profiles) < 0) return false;
    uint16_t words[0x2700];
    wide_print(words, 0xf2b980, rate, 30000000, rate, film.each, film.wide, film.high, film.wide, film.high, film.wide, film.high);
    if (com(film.profiles, 0x14, words, &film.profile) < 0) return false;
    void *const make_writer = found("WMCreateWriter");
    if (!make_writer || ((int32_t(__stdcall *)(void *, void **))make_writer)(nullptr, &film.writer) < 0) return false;
    if (com(film.writer, 0x10, film.profile) < 0 || com(film.writer, 0x14, path) < 0) return false;
    void *input = nullptr, *way = nullptr;
    uint32_t count;
    if (com(film.writer, INPUTS, &count) < 0) return false;
    // the input called "Video"
    uint32_t i = 0;
    for (;; i++) {
        if (i >= count) {
            released(input);
            return false;
        }
        released(input);
        if (com(film.writer, INPUT, i, &input) < 0) return false;
        uint32_t length;
        if (com(input, 0x18, 0u, &length) < 0) {
            released(input);
            return false;
        }
        if (!(uint16_t)length) continue;
        void *name;
        tell(0x468900, &name, (uint32_t)(uint16_t)length);
        const bool is_named = com(input, 0x18, name, &length) >= 0;
        const bool is_video = is_named && !((int(__cdecl *)(void *, uint32_t))0xdde697)(name, 0xf2b958);
        if (!is_named) released(input);
        of(0x468920, &name);
        if (!is_named) return false;
        if (is_video) break;
    }
    film.input = (int32_t)i;
    // the way of giving it pictures that is as ours are (only how long its kind is comes from the way: the kind itself is the input's own)
    struct Kind { uint8_t *room; uint32_t size; } kind = {nullptr, 0};
    const auto is_given = [&] {
        uint32_t ways;
        if (com(film.writer, WAYS, i, &ways) < 0) return false;
        for (uint32_t k = 0;; k++) {
            if (k >= ways) return false;
            released(way);
            if (com(film.writer, WAY, film.input, k, &way) < 0) {
                way = nullptr;
                return false;
            }
            uint32_t size = 0;
            if (com(way, 0x10, 0u, &size) < 0) return false;
            tell(0x468960, &kind, size);
            if (com(input, 0x10, kind.room, &size) < 0) return false;
            if (is_same_kind(kind.room, 0xf2b4a8) && is_same_kind(kind.room + 0x10, 0xf2b448)) break;
        }
        uint8_t *const picture = field<uint8_t *>(kind.room, 0x44);
        field<int32_t>(picture, 0x34) = film.wide, field<int32_t>(picture, 0x38) = film.high;
        const uint32_t row = ((uint32_t)(field<uint16_t>(picture, 0x3e) >> 3) * film.wide + 3) & ~3u;
        field(picture, 0x44) = row * film.high;
        return com(input, 0x14, kind.room) >= 0 && com(film.writer, INPUT_PUT, film.input, input) >= 0 && com(film.writer, BEGUN) >= 0;
    };
    const bool is_good = is_given();
    released(way), released(input);
    of(0x468940, &kind);
    return is_good;
}
NewFilm *__fastcall new_film_made(NewFilm *film) {
    g_repeats_r++;
    of(0x4686d0, film);
    film->table = 0xf2c7f0;
    film->library = film->profiles = film->profile = film->writer = nullptr;
    film->input = -1;
    film->each = 0;
    if (!film->is_good) return film;
    uint16_t path[0x400];
    {
        Text folder;
        films_folder(folder);
        Files files(folder.block, "Movie*.wmv");
        const int32_t number = next_number(files, 13, 5);
        ((int(__cdecl *)(uint16_t *, uint32_t, const uint16_t *, int32_t))0xdde6c9)(path, 0xf2c7c4, &own_letter(folder.block, 0), number);
    }
    film->picture = {sizeof(Header), film->wide, film->high, 1, 24, {0, 0, 0, 0, film->picture.rest[4], film->picture.rest[5]}};
    film->each = 10000000 / film->rate;
    if (!new_film_begun(*film, path)) film->is_good = 0;
    return film;
}

// ---- the first pictures shown -------------------------------------------------------------------------------------------------
uint8_t *__fastcall first_pictures_made(uint8_t *self) {
    g_repeats_r++;
    uint8_t *const places = self + 0x28;
    const auto picture = [places](void *to, const char *name) { return tell(0x403f30, to, name, places, 1u); };
    const auto changed = [](void *kept, uint32_t with, uint32_t *made) {
        tell(0xbd14e0, kept, with);
        of(0xbd1880, made);
    };
    tell(0xcd2b30, self, at(0x10ec9e8));
    field(self, 8) = 0xf264b4;
    field(self, 0) = 0xf26500, field(self, 8) = 0xf264f4;
    for (const uint32_t at_ : (const uint32_t[]){0xc, 0x14, 0x18, 0x1c}) field(self, at_) = 0;
    self[0x24] = 0;
    of(0xbdbd90, places);
    enum : uint32_t { LOGOS = 0x60, OWN_LOGO = 0xb4, OTHERS = 0x108 };
    static const char *const NAMES[] = {"AtariLogo", "ATILogo", "FrontierLogo", "RCT3Logo", "ESRBDemoLogo", "SChinese_WarningScreen"};
    for (uint32_t i = 0; i < 6; i++) picture(self + LOGOS + i * 0x1c, NAMES[i]);
    field(self, 0x110) = field(self, 0x114) = 0;
    of(0xbd2740, self + 0x118), of(0xbd2740, self + 0x15c);
    const auto speaks = [](const char *language) {
        Text its;
        const Block *const kept = (const Block *)named(its, 0x453630);
        const Text other(wide_text(language));
        return !tell(0xbce970, (void *)kept, &other.block);
    };
    const char *const other = speaks("Chinese") ? "RCT3Logo_chinese" : speaks("SChinese") ? "RCT3Logo_schinese" : nullptr;
    if (other) {
        uint32_t room[7];
        changed(self + OWN_LOGO, picture(room, other), room);
    }
    of(0x403780, self);
    for (int32_t i = 0; i < 2; i++) {   // (one of the player's language, or else of none)
        uint8_t *&kept = field<uint8_t *>(self, OTHERS + i * 4);
        const auto called = [places](void *to, const Bytes &name) { return tell(0x403e50, to, &name.block, places, 1u); };
        kept = nullptr;
        if (void *const room = memory(0x1c)) {
            Text language, number, start, both, whole;
            const Block &its = *(const Block *)named(language, 0x453630);
            const Bytes name(*joined(*joined(*joined("AOPLogo_", &start.block, *numbered(&number.block, i)), &both.block, "_"), &whole.block, its));
            kept = (uint8_t *)(uintptr_t)called(room, name);
        }
        if (field(kept, 8)) continue;
        Text number, whole;
        const Bytes name(*joined("AOPLogo_", &whole.block, *numbered(&number.block, i)));
        uint32_t room[7];
        const uint32_t made = called(room, name);
        changed(kept, made, room);
    }
    float *shown = nullptr;
    if (void *const room = memory(0x24)) {
        const float from[2] = {0, 0}, to[2] = {1, 1};
        shown = tell<float *>(0x6a3b60, room, from, to, ~0u);
    }
    field<float *>(self, 0x20) = shown;
    shown[4] = shown[5] = 0;
    shown[6] = shown[7] = 1;
    const auto way = [self](uint32_t at_, uint32_t how) {
        uint32_t room[16];
        tell(0xbd34e0, self + at_, tell(0xbd1940, room, how, 0u, 0u, 0u));
    };
    way(0x118, 0x2000001);
    way(0x15c, 0x2000039);
    return self;
}

// ---- an amount of money written -----------------------------------------------------------------------------------------------
void add_text(Block &text, const Block &more) {
    const uint32_t count = more->length;
    room_for(text, text->length + count + 1);
    uint16_t *const to = text->wide + text->length;
    const uint16_t *const from = more->wide;
    uint32_t i = 0;
    for (; i < count && from[i]; i++) to[i] = from[i];
    to[i] = 0;
    text->length += count;
}
Block one_digit(int32_t number) {
    void *const room = memory(0x10);
    const Block its = room ? tell<Block>(0xbcf940, room, 2u) : nullptr;
    its->wide[0] = (uint16_t)('0' + number % 10);
    its->wide[1] = 0;
    its->length = 1;
    return its;
}
Block *__fastcall money_written(Block *to, int32_t amount, uint8_t is_free) {   // (or, when it costs nothing, the word for that)
    g_repeats_r++;
    const uint32_t &money = at(0x10ed6b8);   // (the player's)
    const auto its = [&money](uint32_t function, Text &text) -> const Block & { return *((Block * (__fastcall *)(Block *, uint32_t))function)(&text.block, money); };
    enum : uint32_t { BEFORE = 0x6bd4c0, POINT = 0x6bd830, AFTER = 0x6bdba0, THOUSANDS = 0x6be5a0 };
    Text start(no_wide_text());
    if (amount < 0 && !is_free) {
        add_letters(start.block, "-");
        amount = -amount;
    }
    {
        Text mark;
        add_text(start.block, its(BEFORE, mark));
    }
    if (is_free && start.block->length) add_letters(start.block, " ");
    Text digits(no_wide_text());
    const auto put_before = [&digits](const Block &first) {
        Text both;
        text_shared(digits.block, *joined(first, &both.block, digits.block));
    };
    bool has_point;
    {
        Text point;
        has_point = own_letter(const_cast<Block &>(its(POINT, point)), 0) != 0;
    }
    if (has_point) {   // (the last two are after it)
        {
            const Text last(one_digit(amount));
            amount /= 10;
            text_shared(digits.block, last.block);
        }
        const Text first(one_digit(amount));
        amount /= 10;
        Text point, both, whole;
        text_shared(digits.block, *joined(*joined(its(POINT, point), &both.block, first.block), &whole.block, digits.block));
    }
    for (int32_t count = 0;;) {
        {
            const Text digit(one_digit(amount));
            amount /= 10;
            put_before(digit.block);
        }
        if (amount <= 0) break;
        if (++count < 3) continue;
        count = 0;
        Text mark;
        put_before(*(const Block *)named(mark, THOUSANDS));
    }
    Text mark;
    const Block &after = its(AFTER, mark);
    if (is_free) {
        const GameTextRef word((const char *)0xf3bd7c);
        Text both, spaced;
        joined(*joined(*tell<Block *>(0x4420e0, &start.block, &both.block, word.chars), &spaced.block, " "), to, after);
    } else {
        Text both;
        joined(*joined(start.block, &both.block, digits.block), to, after);
    }
    return to;
}

// ---- an object put in a list of them ------------------------------------------------------------------------------------------
uint8_t *part_in(uint8_t *object, uint32_t id) {   // (the object itself known, not its handle)
    const uint32_t handle[4] = {0, 0, 0, (uint32_t)(uintptr_t)object};
    return (uint8_t *)find_interface((uint8_t *)handle, (const int32_t *)id);
}
void __fastcall object_listed(uint8_t *self, void *, uint8_t *object) {
    g_repeats_r++;
    enum : uint32_t { TAKES = 0x10c, TAKEN = 0x110, AGE = 0x104 };
    uint8_t *const ride = part_in(object, 0x12f4b34), *const thing = part_in(object, 0x1310f90), *const crowd = part_in(object, 0x13ce94c), *const other = part_in(object, 0x13428b8);
    const auto picture = [self](Text &to, const Block &name) { return tell<Block *>(0x6a39d0, &to.block, &name, self, at(0x12f81ac)); };
    uint8_t *item = nullptr;
    const auto a_thing = [&](auto last) {   // (what it is asked for last, once its picture is known)
        uint8_t *const room = (uint8_t *)memory(0x174);
        if (!room) return room;
        Text its;
        const Block *const shown = picture(its, field<Block>(thing, 0xbc));
        return tell<uint8_t *>(0x870210, room, 0u, shown, thing, self, last());
    };
    const auto none = [] { return ~0u; };
    const auto each_like = [self](uint8_t *kind, auto f) {   // (until `f` has done with one)
        for (Node *one = field<Node *>(self, 0xf0); one->next && one; one = one->next)
            if (ask<uint8_t>((void *)one->value, TAKES, kind) && f((uint8_t *)one->value)) return true;
        return false;
    };
    if (ride) {
        if (void *const room = memory(0x16c)) {
            Text its;
            const Block *const shown = picture(its, field<Block>(ride, 0xb8));
            item = tell<uint8_t *>(0x554a30, room, 0u, shown, ride, self);
        }
    } else if (crowd && ask<uint8_t>(crowd, 0x1c)) {
        const uint32_t kind = field(field<void *>(crowd, 0x54), 0x38);
        void *&names = at<void *>(0x13d05e0);
        if (!names) {
            void *const room = memory(0xc);
            names = room ? of<void *>(0xba5e40, room) : nullptr;
        }
        Text its;
        tell(0xba5820, names, &its.block, kind);
        if (void *const room = memory(0x134)) {
            const uint32_t which = field(field<void *>(crowd, 0x54), 0x10);
            Text name, line, shown;
            Block both;
            joined(*joined(*tell<Block *>(0xb33590, crowd, &name.block), &line.block, "\n"), &both, its.block);
            const Block *const looks = picture(shown, field<Block>(crowd, 0x48));
            item = tell<uint8_t *>(0x6755a0, room, 0u, looks, both, which, self, ~0u);
        }
        // each kind of person it has, when they are told apart
        const auto person = [&](const char *called, uint32_t which) {
            uint8_t *const room = (uint8_t *)memory(0x178);
            if (!room) return room;
            Text name, shown;
            const Block *const looks = picture(shown, *joined(field<Block>(crowd, 0x48), &name.block, called));
            return tell<uint8_t *>(0xafe510, room, 0u, looks, crowd, self, which);
        };
        const auto are_told_apart = [](uint32_t which) {
            const uint8_t *const all = at<const uint8_t *>(0x1306194);
            return (all ? all : alone<const uint8_t *>(0x708520))[which] != 0;
        };
        static const struct { uint32_t when; const char *man, *woman; } AGES[] = {{0x189, "_AdultMale", "_AdultFemale"}, {0x188, "_ChildMale", "_ChildFemale"}};
        for (uint32_t i = 0; i < 2; i++) {
            if (!are_told_apart(AGES[i].when)) continue;
            uint8_t *const man = person(AGES[i].man, i * 2), *const woman = person(AGES[i].woman, i * 2 + 1);
            field(man, AGE) = i * 2, field(woman, AGE) = i * 2 + 1;
            ask(item, TAKEN, man), ask(item, TAKEN, woman);
        }
    } else if (thing) {
        uint8_t *const kind = field<uint8_t *>(thing, 0xcc);
        if (self[0x141]) {
            item = a_thing([] {
                uint8_t *const game = at<uint8_t *>(0x1106e38);
                return tell(0x45eea0, game + 0x84c, field(game, 0x844));
            });
        } else if (field(kind, 4) & 1u << 25) {
            for (Node *one = field<Node *>(self, 0xf0); one->next && one; one = one->next) {
                uint8_t *const group = (uint8_t *)one->value;
                if (ask<uint8_t>(group, TAKES, kind)) ask(group, TAKEN, a_thing([one] { return field((void *)one->value, 0x130); }));
            }
            return;
        } else {
            item = a_thing(none);
            if (const uint32_t which = field(kind, 0x5c)) {   // (it goes with others of its group: with them, or in a group begun)
                const auto taken = [item](uint8_t *group) { return ask(group, TAKEN, item), true; };
                if (each_like(kind, taken)) return;
                uint8_t *group = nullptr;
                if (void *const room = memory(0x134)) {
                    const Block words = wide_or_none(field<const uint16_t *>(kind, 0x60));
                    Text name, shown;
                    const Block *const looks = picture(shown, *joined("Group_Containing_", &name.block, field<Block>(thing, 0xbc)));
                    group = tell<uint8_t *>(0x6755a0, room, 0u, looks, words, which, self, ~0u);
                }
                taken(group);
                item = group;
            }
        }
    } else if (other) {
        if (void *const room = memory(0x15c)) item = tell<uint8_t *>(0xa3c680, room, 0u, 0u, other, self);
    } else return;
    if (!item) return;
    tell(0x6728b0, item, self + 0xf0);
    tell(0x6b1330, item, 6u, field(self, 0x10c));
    ask(item, 0xf4);
}

// ---- what a piece of news is about, drawn --------------------------------------------------------------------------------------
struct Colour { float red, green, blue; };
uint8_t *__fastcall about_made(uint8_t *self, void *, Reference whose, uint32_t how, void *maker, Block *name) {
    g_repeats_r++;
    uint8_t *&own = at<uint8_t *>(0x12f4e48);
    enum : uint32_t { FIRST = 0xe8, SECOND = 0xec, THIRD = 0xf0, THIRD_PLACE = 0xf4, SECOND_PLACE = 0xf8, PICTURE = 0xfc };
    {
        Text its;
        const Block *called = name;
        if (name) {
            const char *const kind = field<const char *>(own, 8);
            const Text before(kind ? wide_text(kind) : no_wide_text());
            Text start, whole;
            text_shared(*name, *joined(*joined(before.block, &start.block, ":"), &whole.block, *name));
        } else called = tell<Block *>(0x41c740, &its.block, own);
        tell(0x6af7e0, self, maker ? maker : own, called);
    }
    field(self, 0) = 0xf32dd8, field(self, 4) = 0xf32dc0;
    reference_shared((uint32_t *)(self + 0xd4), whose.handle);
    // a face of the one it is about, by either of two classes
    struct Given { Reference *whose; uint32_t which; };
    const auto face = [&whose](uint32_t which, bool shared = false) -> void * {
        void *const room = memory(0x12c);
        if (!room) return nullptr;
        Given given = {&whose, which};
        return (void *)(uintptr_t)call_in_place(0x4d60a0, room, 0x24, shared ? [](uint8_t *area, void *context) {
            uint32_t *const words = (uint32_t *)area;
            words[8] = 0x10;
            reference_shared(words + 3, ((Given *)context)->whose->handle);
            words[0] = words[1] = words[2] = 0;
        } : [](uint8_t *area, void *context) {
            const Given &it = *(const Given *)context;
            uint32_t *const words = (uint32_t *)area;
            words[8] = 0x10;
            tell(0x4caa70, words + 3, it.whose);
            words[0] = words[1] = 0, words[2] = it.which;
        }, &given);
    };
    const auto sign = [&whose](uint32_t which) -> void * {
        void *const room = memory(0x170);
        if (!room) return nullptr;
        Given given = {&whose, which};
        return (void *)(uintptr_t)call_in_place(0x4d14b0, room, 0x20, [](uint8_t *area, void *context) {
            const Given &it = *(const Given *)context;
            uint32_t *const words = (uint32_t *)area;
            tell(0x4caa70, words + 3, it.whose);
            words[0] = words[1] = 0, words[2] = it.which;
        }, &given);
    };
    field<void *>(self, FIRST) = face(0, true);
    void *const room = memory(0xd4);
    field<void *>(self, PICTURE) = room ? tell<void *>(0x6af7e0, room, 0u, 0u) : nullptr;
    self[0x100] = 0;
    tell(0x6b0230, self, 0x13049e4u, 0u);
    uint8_t *const animal = part_of(&whose.handle, 0x12f4c64), *const worker = part_of(&whose.handle, 0x12f51b4), *const family = part_of(&whose.handle, 0x13cdf10), *const party = part_of(&whose.handle, 0x13ce968);
    const auto needs = [worker](uint32_t which) -> void * {
        void *const its = memory(0x160);
        return its ? tell<void *>(0x543730, its, 0u, 0u, which, worker) : nullptr;
    };
    const auto put = [self](uint32_t at_, void *what, uint32_t place_at, uint32_t place) { field<void *>(self, at_) = what, field(self, place_at) = place; };
    field(self, THIRD) = 0;
    if (party) {
        switch (how) {
        case 12: put(SECOND, face(1), SECOND_PLACE, 0); break;
        case 13: put(SECOND, face(3), SECOND_PLACE, 1); break;
        case 14: put(SECOND, sign(14), SECOND_PLACE, 1); break;
        case 15: put(SECOND, face(4), SECOND_PLACE, 1); break;
        case 16: put(SECOND, sign(15), SECOND_PLACE, 3); break;
        default: break;
        }
    } else {
        switch (how) {
        case 0: put(SECOND, face(1), THIRD_PLACE, 0); break;
        case 1: put(THIRD, sign(6), THIRD_PLACE, 9); break;
        case 2: put(THIRD, sign(7), THIRD_PLACE, 9); break;
        case 3: put(THIRD, sign(0), THIRD_PLACE, 3); break;
        case 4: put(THIRD, sign(5), THIRD_PLACE, 9); break;
        case 5: put(THIRD, sign(3), THIRD_PLACE, 3); break;
        case 6: put(THIRD, needs(1), THIRD_PLACE, 9); break;
        case 7: put(THIRD, needs(0), THIRD_PLACE, 9); break;
        case 8: put(THIRD, needs(2), THIRD_PLACE, 8); break;
        case 9: put(THIRD, needs(3), THIRD_PLACE, 8); break;
        case 10: put(THIRD, needs(4), THIRD_PLACE, 9); break;
        default: field(self, SECOND) = 0; break;
        }
    }
    if (field(self, THIRD)) field(self, SECOND) = field(self, THIRD);
    const auto thinks = [](uint8_t *one, Text &to) -> const Block & { return *tell<Block *>(0x4caab0, one, &to.block); };
    const auto has_name = [](const Block &words) { return tell<int32_t>(0xbd0960, (void *)&words, "%ME%", 0u) != -1; };
    if (at(0x1103b9c) && (animal || family)) {   // (for those who make the game: by its colour, how well its text says who it is)
        Text words(no_wide_text());
        if (animal) {
            Text its;
            text_shared(words.block, thinks(animal, its));
        } else text_shared(words.block, field<Block>(family, 0x68));
        bool is_named = has_name(words.block);
        if (!is_named && words.block->length > 2 && own_letter(words.block, 0) == '#' && own_letter(words.block, words.block->length - 1) == '#') {   // (the name of a text)
            Text inner;
            part_of_text(words.block, &inner.block, 1, words.block->length - 2);
            uint32_t found[16];
            {
                const Bytes key(inner.block);
                tell(0x410c90, found, &key.block, 0x1303cfcu, 1u);
            }
            is_named = tell<uint8_t>(0xbd1420, found, 0u) != 0;
            of(0xbd1880, found);
        }
        const auto all_named = [&] {
            if (animal) {
                void *const its = of<void *>(0x4b8610, animal);
                return !its || of<uint8_t>(0x593370, its);
            }
            for (int32_t i = 0; i < field<int32_t>(family, 0xd0); i++)
                if (uint8_t *const one = tell<uint8_t *>(0xa89450, family, i)) {
                    Text its;
                    if (!has_name(thinks(one, its))) return false;
                }
            return true;
        };
        const Colour colour = !is_named ? Colour{1, 0, 0} : all_named() ? Colour{0, 1, 0} : Colour{1, 0, 1};
        uint32_t mixed;
        tell(0x402bf0, &mixed, colour.red, colour.green, colour.blue);
        field(field<void *>(self, FIRST), 0xe0) = mixed;
    }
    void *const picture = field<void *>(self, PICTURE);
    const auto shows = [&](uint32_t what) { tell(0x6b01e0, picture, what, 0u); };
    if (animal || family || party) {
        bool is_shown = true;
        if (animal) {
            uint8_t *const looks = part_in(animal, 0x12f0020);
            is_shown = looks && ask(looks, 0xc, 0u);
            if (is_shown) shows(ask(looks, 0xc, 0u));
        } else if (family) {
            uint32_t found[16];
            tell(0x6b0230, picture, tell(0x41cb90, found, "Obj_Pools", 0x12f4c04u, 1u), 0u);
            of(0xbd1880, found);
        } else shows(ask(party + 0xb8, 0xc, 0u));
        if (is_shown) tell(0x6b1330, picture, 6u, self);
        field(picture, 0x94) |= 0x18;
    }
    if (!maker) own[4] = 1;
    forget((uint8_t *)&whose);
    return self;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x478a30[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x73, 0xd7, 0xe0, 0x00, 0x50};
REWRITE("RepeatsR::GameEnded", 0x478a30, first_0x478a30, (&game_ended), &g_repeats_r);
static const uint8_t first_0x458a10[] = {0x6a, 0xff, 0x68, 0xca, 0xb2, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsR::GameStarted", 0x458a10, first_0x458a10, (&game_started), &g_repeats_r);
static const uint8_t first_0x469c00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xa7, 0xc7, 0xe0, 0x00, 0x64};
REWRITE("RepeatsR::OldFilmMade", 0x469c00, first_0x469c00, (&old_film_made), &g_repeats_r);
static const uint8_t first_0x4689f0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xbb, 0xc5, 0xe0, 0x00, 0x64};
REWRITE("RepeatsR::NewFilmMade", 0x4689f0, first_0x4689f0, (&new_film_made), &g_repeats_r);
static const uint8_t first_0x4043c0[] = {0x6a, 0xff, 0x68, 0x8a, 0x4d, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsR::FirstPicturesMade", 0x4043c0, first_0x4043c0, (&first_pictures_made), &g_repeats_r);
static const uint8_t first_0x6be770[] = {0x6a, 0xff, 0x68, 0x7d, 0xfd, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsR::MoneyWritten", 0x6be770, first_0x6be770, (&money_written), &g_repeats_r);
static const uint8_t first_0x677110[] = {0x6a, 0xff, 0x68, 0xfa, 0x8f, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsR::ObjectListed", 0x677110, first_0x677110, (&object_listed), &g_repeats_r);
static const uint8_t first_0x4caad0[] = {0x6a, 0xff, 0x68, 0xfe, 0x3b, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsR::AboutMade", 0x4caad0, first_0x4caad0, (&about_made), &g_repeats_r);
