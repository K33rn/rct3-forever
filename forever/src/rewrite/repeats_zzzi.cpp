// Texts put together: money, seats and cash, scenarios' names, a game file's free name; the language's folder and its pictures; a
// film's file looked for in its folder.
#include "game_text.h"
#include "in_place_call.h"
#include "repeats.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzzi;

const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }
template <class T> T &in(void *of, int32_t offset) { return *(T *)((uint8_t *)of + offset); }

struct Joined : Text {
    Joined(const Text &first, const Text &second) { tell(0x403bb0, (void *)&first, this, &second); }
    Joined(const Text &first, const char *second) { tell(0x403be0, (void *)&first, this, second); }
};
struct Narrow : Text {
    explicit Narrow(const Text &from) { tell(0xbd01c0, this, &from); }
};
struct Given : Text {   // made by a function of the game's
    explicit Given(uint32_t function) { of(function, this); }
    Given(uint32_t function, uint32_t about) { ((void(__fastcall *)(Text *, uint32_t))(uintptr_t)function)(this, about); }
};
struct Lowered : Text {   // in small letters
    explicit Lowered(const Text &from) { ((void(__fastcall *)(Text *, const Text *))0xcd27d0)(this, &from); }
};
struct Found {   // a text of the game's by its name in one of its tables
    uint32_t room[16];
    const uint16_t *chars;
    Found(const char *name, uint32_t table) { chars = *(const uint16_t *const *)(tell<const uint8_t *>(0x4040f0, room, name, table, 1u) + 8); }
    Found(const Text &name, uint32_t table) { chars = *(const uint16_t *const *)(tell<const uint8_t *>(0x410c90, room, &name, table, 1u) + 8); }
    Found(const Found &) = delete;
    ~Found() { tell(0xbd1880, room); }
};
void become(Text &text, const uint16_t *to) {
    let_go(text.block);
    text.block = wide_or_none(to);
}
void put_after(Text &to, const Text &more) {
    Block &text = to.block;
    const uint32_t length = more.block->length;
    tell(0xbcffe0, &to, text->length + length + 1);
    const uint16_t *const from = more.block->wide;
    uint16_t *const end = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length && from[i]; i++) end[i] = from[i];
    end[i] = 0;
    text->length += length;
}
void put_after(Text &to, const char *more) {
    Block &text = to.block;
    uint32_t length = 0;
    while (more[length]) length++;
    tell(0xbcffe0, &to, text->length + length + 1);
    uint16_t *const end = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length; i++) end[i] = (uint8_t)more[i];
    end[i] = 0;
    text->length += length;
}
bool same_but_case(const Text &one, const Text &other) {
    const Lowered second(other), first(one);
    return tell<int32_t>(0xbce970, (void *)&first, &second) == 0;
}
int(__cdecl *const print_to)(char *, const char *, ...) = (int(__cdecl *)(char *, const char *, ...))0xddcdb5;
uint32_t names_table() { return of<uint32_t>(0x454800, nullptr); }

// ---- 0x57d170 -------------------------------------------------------------------------------------------------------------------------------------------------------------
struct RideOffer {   // the window's part that tells how many
    uint8_t unknown[0xf0];
    void *ride;       // +0xf0
    uint8_t unknown_two[0x14];
    uint8_t *label;   // +0x108
};
bool can_do(void *ride, const int32_t *id) {
    const uint8_t *const kind = ask<const uint8_t *>(ride, 4);
    if (!kind) return false;
    const int32_t which = *id;
    if (which >= *(const int32_t *)(kind + 0x18)) return false;
    const uint8_t *const entry = (*(const uint8_t *const *const *)(kind + 0x14))[which];
    return entry && *(const uint32_t *)(entry + 0x10) + (uint32_t)(uintptr_t)ride;
}
void __fastcall count_told(RideOffer *it) {
    const uint32_t many = ask<uint32_t>(it->ride, 0x10c);
    const auto label = [&]() -> Block & { return *(Block *)(it->label + 0x114); };
    if (!many) {
        const Found found(words(0xf3bd7c), names_table());
        const Text said(wide_or_none(found.chars));
        text_shared(label(), said.block);
        return;
    }
    Text said(no_wide_text());
    {
        const Found found(words(it->ride && can_do(it->ride, (const int32_t *)0x12f5544) ? 0xf3bd4c : 0xf3bd1c), 0x12f4c04);
        become(said, found.chars);
    }
    {
        const Text mark(wide_text(words(0xf3a014)));
        const Given number(0xcd23d0, many);
        ((void(__fastcall *)(Text *, const Text *, const Text *))0xcd23a0)(&said, &mark, &number);
    }
    text_shared(label(), said.block);
}

// ---- 0xa51a80 -------------------------------------------------------------------------------------------------------------------------------------------------------------
Text *__fastcall scenario_text(Text *to, int32_t pack, uint32_t scenario) {
    char name[0x80];
    print_to(name, words(0xf8e9f4), scenario);
    Text start(wide_text(words(0xf264ad)));
    if (pack > -1) {
        const Given number(0xcd23d0, (uint32_t)pack);
        struct After : Text {
            explicit After(const Text &more) { ((void(__fastcall *)(Text *, const char *, const Text *))0x403ce0)(this, words(0xf8e9f0), &more); }
        } const pack_said(number);
        const Joined whole(pack_said, words(0xf26540));
        text_shared(start.block, whole.block);
    }
    const Joined whole(start, name);
    const Narrow bytes(whole);
    const Found found(bytes, 0x1303cfc);
    to->block = wide_or_none(found.chars);
    return to;
}

// ---- 0x62b290 -------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : int32_t { MOST_GAMES = 9999999 };
void __thiscall free_name_found(uint8_t *self, const Text *folder) {
    char name[0x100];
    const auto is_free = [&] {
        const Joined path(*folder, name);
        const Narrow bytes(path);
        return !tell<uint8_t>(0xbe45e0, (void *)&bytes);
    };
    print_to(name, words(0xf464b4));
    if (!is_free())
        for (int32_t number = 1; number < MOST_GAMES; number++) {
            print_to(name, words(0xf464a4), number);
            if (is_free()) break;
        }
    {
        const Joined path(*folder, name);
        text_shared(in<Block>(self, 0x2f8), path.block);
    }
    let_go(in<Block>(self, 0x194));
    in<Block>(self, 0x194) = wide_text(name);
}

// ---- 0x744090 -------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Search {   // for files in a folder
    uint32_t unknown;
    void *at;     // the one it has come to
    uint32_t more;
    Search(const Text &folder, const Text &every) { tell(0xbe5570, this, &folder, &every); }
    Search(const Search &) = delete;
    ~Search() { tell(0xbe47b0, this); }
    bool is_there() const { return ask<uint8_t>(at, 4) != 0; }
    bool is_folder() const { return ask<uint8_t>(at, 0x10) != 0; }
    void next() { ask<void>(at, 8); }
};
struct FileNamed : Text {
    explicit FileNamed(Search &of) { tell(0x4042d0, &of, this); }
};
struct Film {
    uint32_t calls;
    uint8_t unknown[0x3c];
    Text name;         // +0x40
    uint32_t version;
    uint32_t unknown_two;
    uint8_t *shown_by;   // +0x4c
};
struct Settings {   // a file of them, read a line at a time
    uint8_t room[0x81c];
    explicit Settings(const Text &path) { tell(0x497150, this, &path); }
    Settings(const Settings &) = delete;
    ~Settings() { tell(0x496dc0, this); }
    bool goes_to(uint32_t name) {
        const Text said(wide_text(words(name)));
        return tell<uint8_t>(0x497890, this, &said) != 0;
    }
};
struct FilmsFolder : Text {
    FilmsFolder() { tell(0x742360, at<void *>(0x13064a4), this); }
};
void __fastcall film_looked_for(Film *film) {
    struct Path : Text {
        explicit Path(Film *of) { tell(0x742dc0, of, this); }
    } const path(film);
    if (film->version == at(0x10ef7ac)) return;
    bool is_there = false;
    {
        struct Both {
            Narrow path;
            FilmsFolder wide;
            Narrow folder;
            explicit Both(const Text &of) : path(of), folder(wide) {}
        };
        struct FilmSearch : Search {
            explicit FilmSearch(const Text &path, Both &&both) : Search(both.folder, both.path) { (void)path; }
        } search(path, Both(path));
        if (search.is_there() && !search.is_folder()) {
            const auto is_it = [&] {
                const FileNamed name(search);
                return tell<int32_t>(0xbcf120, (void *)&name, &path) == 0;
            };
            if (is_it()) {
                is_there = true;
                uint32_t version = film->version;
                {
                    struct Whole {
                        FilmsFolder folder;
                        Joined start, path;
                        explicit Whole(const Text &name) : start(folder, words(0xf265e4)), path(start, name) {}
                    };
                    struct FilmSettings : Settings {
                        explicit FilmSettings(const Whole &from) : Settings(from.path) {}
                    } settings((Whole(path)));
                    if (settings.goes_to(0xf297c0) && !tell<uint8_t>(0x497a20, &settings, &version)) version = film->version;
                    if (settings.goes_to(0xf2a894)) {
                        Text line(no_wide_text());
                        if (tell<uint32_t>(0x497d60, &settings, &line)) text_shared(film->name.block, line.block);
                    }
                }
                if (*(const uint32_t *)(film->shown_by + 0xc) && version != film->version) of(0x741ff0, film);
                film->version = version;
            }
        }
    }
    if (!is_there) {
        of(0x741ff0, film);
        ask<void>(film, 0, 1u);
    }
}

// ---- 0x453630 -------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { LANGUAGES_THERE = 0x1106d40, LANGUAGE = 0x1106d48, IS_BY_SYSTEM = 0x1106d3c, HAS_OTHER = 0x1106d44, IS_LOOKED_FOR = 0x1106d88 };
struct Bytes_ : Text {
    explicit Bytes_(const char *said) : Text(nullptr) {
        void *const room = memory(0x10);
        block = room ? tell<Block>(0xbcfb10, room, said) : nullptr;
    }
};
struct LanguageNamed : Text {   // by its file, "English.common.ovl"
    explicit LanguageNamed(Search &files) {
        const FileNamed counted(files), name(files);
        struct PartOf : Text {
            PartOf(const Text &text, uint32_t from, uint32_t count) { tell(0xbd0e90, (void *)&text, this, from, count); }
        } const start(name, 0, counted.block->length - 11);
        tell(0xbcfef0, this, &start);
    }
};
void language_looked_for() {
    Text &language = *(Text *)LANGUAGE;
    bool is_chosen_there = false, is_system_there = false;
    Text last(no_wide_text());
    struct Names {
        const Bytes_ every{words(0xf29704)}, folder{words(0xf29700)};
    };
    struct LanguageSearch : Search {
        explicit LanguageSearch(const Names &by = Names()) : Search(by.folder, by.every) {}
    } files;
    for (; files.is_there(); ) {
        LanguageNamed name(files);
        if (of<uint8_t>(0x453430, &name)) {
            at<volatile int32_t>(LANGUAGES_THERE) = at<volatile int32_t>(LANGUAGES_THERE) + 1;
            text_shared(last.block, name.block);
            if (same_but_case(name, language)) is_chosen_there = true;
            const auto is_system = [&] {
                const Given system(0x453340);
                return same_but_case(name, system);
            };
            if (is_system()) is_system_there = true;
            if (!at<volatile uint8_t>(HAS_OTHER)) {
                name.block->holders++;
                if (((uint8_t(__stdcall *)(Block))0x452ed0)(name.block)) at<volatile uint8_t>(HAS_OTHER) = 1;
            }
        }
        files.next();
    }
    if (!is_chosen_there) {
        if (!is_system_there && last.block->length > 0) text_shared(language.block, last.block);
        else {
            const Given system(0x453340);
            text_shared(language.block, system.block);
        }
    }
    at<volatile uint8_t>(IS_BY_SYSTEM) = is_system_there;
    at<volatile uint8_t>(IS_LOOKED_FOR) = 1;
}
Text *__fastcall language_said(Text *to) {
    if (!at<volatile uint8_t>(IS_LOOKED_FOR)) language_looked_for();
    to->block = ((Text *)LANGUAGE)->shared();
    return to;
}

// ---- 0x453b80 -------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { PICTURES = 0x1106d50 };
struct Library {
    uint32_t room[13];
    ~Library() { of(0xbd99e0, room); }
};
void __cdecl pictures_put(uint8_t *area, void *) { tell(0xbd9c10, area, PICTURES); }
void pictures_become(const void *library) { tell(0xbd9d20, tell<void *>(0xbdbe60, (void *)PICTURES, 1u), library); }
void __fastcall pictures_loaded(const uint32_t *self) {
    ((void(__cdecl *)())0xbdadc0)();
    Text folder(no_wide_text());
    const uint32_t wide = self[1];
    let_go(folder.block);
    folder.block = wide_text(words(wide <= 640 ? 0xf29738 : wide <= 800 ? 0xf2972c : wide <= 1024 ? 0xf29720 : 0xf29714));
    put_after(folder, Given(0x453630));
    const auto is_file = [&] {
        const Narrow bytes(folder);
        return tell<uint8_t>(0xbdac20, (void *)&bytes) != 0;
    };
    if (is_file()) {
        const Narrow bytes(folder);
        Library library;
        pictures_become((const void *)(uintptr_t)call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)&library, (uint32_t)(uintptr_t)&bytes, sizeof library, pictures_put, nullptr));
    } else {
        Library none;
        pictures_become(of<const void *>(0xbd9ad0, &none));
    }
    ((void(__cdecl *)())0xbd9fa0)();
}

// ---- 0x48cbc0 -------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : int32_t { NAMED_NUMBERS = 5 };   // (0 to 4 each have a form of their own, all others share one)
Text *__thiscall number_with_word(uint8_t *self, Text *to, int32_t number) {
    char digits[0x2c];
    const int32_t which = number > 4 || number < 0 ? NAMED_NUMBERS : number;
    print_to(digits, words(0xf28e5c), number);
    const uint16_t *const &form = in<const uint16_t *>(self, 0xc + which * 0x1c);
    const auto has_mark = [&] {
        const Text said(wide_or_none(form));
        return tell<int32_t>(0xbd0960, (void *)&said, words(0xf28e58), 0u) != -1;
    };
    if (has_mark()) {
        const Text said(wide_text(digits)), mark(wide_text(words(0xf28e58))), whole(wide_or_none(form));
        ((void(__fastcall *)(Text *, const Text *, const Text *, const Text *))0xcd25c0)(to, &whole, &mark, &said);
    } else {
        const Text word(wide_or_none(form)), said(wide_text(digits));
        const Joined start(said, words(0xf28e54));
        tell(0x403bb0, (void *)&start, to, &word);
    }
    return to;
}

// ---- 0x6bef60 -------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : uint32_t { CURRENCY = 0x10ed6b8 };
Text *__fastcall money_said(Text *to, int32_t value) {
    const auto has_cents = [&] {
        Given shown(0x6bd830, at(CURRENCY));   // (what a currency that can leave them out has)
        return own_letter(shown.block, 0) == 0 || value % 100 != 0;
    };
    if (has_cents()) {
        ((void(__fastcall *)(Text *, int32_t, uint32_t))0x6be770)(to, value, 0);
        return to;
    }
    Text start(no_wide_text());
    if (value < 0) {
        put_after(start, words(0xf286f4));
        value = (int32_t)(0u - (uint32_t)value);
    }
    put_after(start, Given(0x6bd4c0, at(CURRENCY)));
    Text number(no_wide_text());
    int32_t left = value / 100;
    for (int digits = 0;;) {
        {
            void *const room = memory(0x10);
            const Text digit(room ? tell<Block>(0xbcf940, room, 2u) : nullptr);
            digit.block->wide[0] = (uint16_t)('0' + left % 10);
            left /= 10;
            digit.block->wide[1] = 0;
            digit.block->length = 1;
            const Joined longer(digit, number);
            text_shared(number.block, longer.block);
        }
        digits++;
        if (left <= 0) break;
        if (digits < 3) continue;
        const Given between(0x6be5a0);
        const Joined longer(between, number);
        text_shared(number.block, longer.block);
        digits = 0;
    }
    const Given end(0x6bdba0, at(CURRENCY));
    const Joined whole(start, number);
    tell(0x403bb0, (void *)&whole, to, &end);
    return to;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x57d170[] = {0x6a, 0xff, 0x68, 0x34, 0x01, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZI::CountTold", 0x57d170, first_0x57d170, (&count_told), &g_repeats_zzzi);
static const uint8_t first_0xa51a80[] = {0x6a, 0xff, 0x68, 0x4b, 0x11, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZI::ScenarioText", 0xa51a80, first_0xa51a80, (&scenario_text), &g_repeats_zzzi);
static const uint8_t first_0x62b290[] = {0x6a, 0xff, 0x68, 0x8e, 0xe8, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZI::FreeNameFound", 0x62b290, first_0x62b290, (&free_name_found), &g_repeats_zzzi);
static const uint8_t first_0x744090[] = {0x6a, 0xff, 0x68, 0xab, 0xe3, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZI::FilmLookedFor", 0x744090, first_0x744090, (&film_looked_for), &g_repeats_zzzi);
static const uint8_t first_0x453630[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x6a, 0xff, 0x68, 0xbe, 0xa7, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZI::LanguageSaid", 0x453630, first_0x453630, (&language_said), &g_repeats_zzzi);
static const uint8_t first_0x453b80[] = {0x6a, 0xff, 0x68, 0x2c, 0xa8, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZI::PicturesLoaded", 0x453b80, first_0x453b80, (&pictures_loaded), &g_repeats_zzzi);
static const uint8_t first_0x48cbc0[] = {0x6a, 0xff, 0x68, 0x63, 0xe8, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZI::NumberWithWord", 0x48cbc0, first_0x48cbc0, (&number_with_word), &g_repeats_zzzi);
static const uint8_t first_0x6bef60[] = {0x6a, 0xff, 0x68, 0x20, 0xfe, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZI::MoneySaid", 0x6bef60, first_0x6bef60, (&money_said), &g_repeats_zzzi);
