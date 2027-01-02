// What is tried and may be given up: paths, queues, pools and fences of the player's own found, leaders kept in a file, a file put in an older one's place, the game's own loop.
#include "attempts.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "whereabouts.h"
#include <windows.h>

namespace {
volatile long g_repeats_zzzzzzzzzz;
enum : uint32_t { LIBRARY_SIZE = 0x38, LIBRARY_MADE = 0xbdbd90, SHARED_LIBRARY = 0x1103ad4, NO_SOURCE = 0xbd9ad0 };

void *library_made() {
    void *const room = memory(LIBRARY_SIZE);
    return room ? of<void *>(LIBRARY_MADE, room) : nullptr;
}
void looks_nowhere(void *library, uint32_t place) {
    Source blank;
    looks_in(library, place, of<void *>(NO_SOURCE, &blank));
}
void looks_nowhere(Attempt &trying, void *library, uint32_t place) {
    Source blank;
    void *const from = of<void *>(NO_SOURCE, &blank);
    const WhileAlive alive(trying, blank);
    looks_in(library, place, from);
}
void looks_in_file(Attempt &trying, void *library, uint32_t place, const Text &path) {
    const Bytes name(path.block);
    const WhileAlive name_alive(trying, name);
    Source file;
    void *const from = source_in(file, name, library);
    const WhileAlive file_alive(trying, file);
    looks_in(library, place, from);
}
bool is_file_of_a_library(const Text &path) {
    const Bytes name(path.block);
    return of<uint8_t>(0xbdac20, &name.block) != 0;
}
void path_of(Text &path, const Block &name, const char *folder, const char *kind) {   // folder, name, \, name, kind
    path.block = wide_text(folder);
    const char *const ends[] = {"\\", kind};
    for (const char *const end : ends) {
        Text part;
        added(path.block, *joined(name, &part.block, end));
    }
}

// ---- 0x731970 0x739bc0 0xac3600 0xba5470 ----
// A path, a queue, a pool or a fence of the player's own, by its name: where it is not known yet and there is a file for it, one is made
// of what is found there. Given up on, its library looks nowhere and is deleted.
template <uint32_t KNOWN, uint32_t MADE, class Folder, bool HAS_MORE> void __thiscall own_kind_found(void *self, const Block *name) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { MORE = 0x13412dc, SOURCE_OF = 0x982a10, DELETED = 1 };
    if (tell<void *>(KNOWN, self, name)) return;
    Text path;
    path_of(path, *name, Folder::name, "_Stub");
    if (!is_file_of_a_library(path)) return;
    void *const library = library_made();
    bool is_found;
    {
        const FilesHeld held;
        is_found = goes_well([&](Attempt &trying) {
            looks_in_file(trying, library, 0, path);
            looks_in(library, 1, (void *)SHARED_LIBRARY);
            if (HAS_MORE) {
                Source more;
                void *const from = tell<void *>(SOURCE_OF, at<void *>(MORE), &more);
                const WhileAlive alive(trying, more);
                looks_in(library, 2, from);
            }
        });
    }
    if (is_found) {
        ((void(__fastcall *)(const Block *, void *))MADE)(name, library);
        return;
    }
    {
        const FilesHeld held;
        for (int32_t place = HAS_MORE ? 2 : 1; place >= 0; place--) looks_nowhere(library, place);
    }
    if (library) ask(library, 0, (uint32_t)DELETED);
}
struct Paths { static constexpr char name[] = "Path\\"; };
struct Queues { static constexpr char name[] = "Queue\\"; };
struct Pools { static constexpr char name[] = "Pool\\"; };
struct Fences { static constexpr char name[] = "Enclosures\\Fences\\"; };

// ---- 0x7314b0 0x7397d0 ----
// The textures of a path and of a queue.
void __fastcall path_textured(uint8_t *self) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { NAME = 0xc0, NAMED = 0xcc, LIBRARY = 0xd0, TEXTURES = 0xd4, TEXTURE_NAMES = 0x10, TEXTURE_SIZE = 0x1c, TEXTURE_MADE = 0x403f30 };
    void *&library = in<void *>(self, LIBRARY);
    Text path;
    path_of(path, in<Block>(self, NAME), Paths::name, "_Texture");
    if (is_file_of_a_library(path)) {
        library = library_made();
        const FilesHeld held;
        goes_well([&](Attempt &trying) {
            looks_in_file(trying, library, 0, path);
            looks_in(library, 1, (void *)SHARED_LIBRARY);
        });
    }
    if (!library) return;
    for (uint32_t k = 0; k < 8; k += 4) {
        void *const room = memory(TEXTURE_SIZE);
        in<void *>(self, TEXTURES + k) = room ? tell<void *>(TEXTURE_MADE, room, in(in<void *>(self, NAMED), TEXTURE_NAMES + k), library, 1u) : nullptr;
    }
}
void __fastcall queue_textured(uint8_t *self) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { NAME = 0xc0, LIBRARY = 0xc4, IS_DONE = 0x168 };
    Text path;
    path_of(path, in<Block>(self, NAME), Queues::name, "_Texture");
    if (is_file_of_a_library(path)) {
        const FilesHeld held;
        goes_well([&](Attempt &trying) { looks_in_file(trying, in<void *>(self, LIBRARY), 1, path); });
    }
    self[IS_DONE] = 1;
}

// ---- 0x416c00 0x416c90 ----
// The library that all share: told where to look, and to look nowhere. Given up on, it stays as it was.
Error *__fastcall shared_library_told(Error *to) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { ITS_SOURCE = 0x454800 };
    void *const source = ((void *(__cdecl *)())ITS_SOURCE)();
    {
        const FilesHeld held;
        goes_well([&](Attempt &) { looks_in((void *)SHARED_LIBRARY, 0, source); });
    }
    *to = Error();
    return to;
}
void __cdecl shared_library_emptied() {
    g_repeats_zzzzzzzzzz++;
    const FilesHeld held;
    goes_well([&](Attempt &trying) { looks_nowhere(trying, (void *)SHARED_LIBRARY, 0); });
}

// ---- 0x7446d5 0x745070 ----
// The leaders of a kind kept in a file of their own: a version, a name, each of them, and which of them leads.
struct Leaders {
    uint8_t *all;
    int32_t many;
};
enum : uint32_t { LEADER = 0x50, LEADER_ENDED = 0x743f90 };
enum : uint32_t { LEADERS_NAME = 0x40, VERSION = 0x44, IS_BAD = 0x68 };   // (of the kind)
template <class F> void leaders_file(Attempt &trying, void *self, F with) {   // (the path of it)
    enum : uint32_t { NAME_OF = 0x742dc0, FOLDER_OF = 0x742360, FOLDERS = 0x13064a4 };
    Text name;
    tell(NAME_OF, self, &name);
    const WhileAlive name_alive(trying, name);
    Text folder;
    tell(FOLDER_OF, at<void *>(FOLDERS), &folder);
    const WhileAlive folder_alive(trying, folder);
    Text inside_it;
    joined(folder.block, &inside_it.block, "\\");
    const WhileAlive inside_alive(trying, inside_it);
    Text path;
    joined(inside_it.block, &path.block, name.block);
    const WhileAlive path_alive(trying, path);
    with(path);
}
template <uint32_t ENDED, uint32_t SIZE> struct LeadersFile {
    uint32_t room[SIZE / 4];
    LeadersFile() {}
    LeadersFile(const LeadersFile &) = delete;
    ~LeadersFile() { of(ENDED, this); }
};
uint8_t __thiscall leaders_written(uint8_t *self, const Leaders *leaders, uint32_t leader) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { OPENED = 0x4977e0, WORD = 0x496fe0, NUMBER = 0x496ea0, LINE_ENDED = 0x496f70, QUOTED = 0x4970d0, ONE_WRITTEN = 0x742e50, NEWEST = 0x10ef7ac };
    bool is_written = false;
    goes_well([&](Attempt &trying) {
        LeadersFile<0x496e50, 0x14> file;
        leaders_file(trying, self, [&](const Text &path) { tell(OPENED, &file, &path); });
        const WhileAlive file_alive(trying, file);
        const auto line_ended = [&] { of(LINE_ENDED, &file); };
        const auto word = [&](const char *letters) {
            const Text its(wide_text(letters));
            const WhileAlive alive(trying, its);
            tell(WORD, &file, &its);
        };
        uint32_t &version = in(self, VERSION);
        version = version == at(NEWEST) ? 0 : version + 1;
        word("Version ");
        tell(NUMBER, &file, version);
        line_ended();
        word("Name ");
        tell(QUOTED, &file, self + LEADERS_NAME);
        line_ended();
        line_ended();
        for (int32_t i = 0; i < leaders->many; i++) of(ONE_WRITTEN, &file, leaders->all + i * LEADER);
        word("Leader ");
        tell(NUMBER, &file, leader);
        line_ended();
        is_written = true;
    });
    self[IS_BAD] = !is_written;
    return is_written;
}
__attribute__((naked)) void leaders_written_once_begun() {   // (the game's first five bytes count as a function of their own: what they have put by is taken back)
    __asm__("popl %%ebp\n\tjmp %c0" : : "i"(&leaders_written));
}
struct LeadersRead : Leaders {
    LeadersRead() {}
    LeadersRead(const LeadersRead &) = delete;
    ~LeadersRead() {
        if (!all) return;
        int32_t *const room = (int32_t *)all - 1;   // (how many, then they)
        ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))0xddcf39)(all, LEADER, *room, LEADER_ENDED);
        freed(room);
        all = nullptr;
    }
};
uint8_t __thiscall leaders_read(uint8_t *self, Leaders *leaders, int32_t *leader) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { OPENED = 0x497150, MADE = 0x744e20, SIZED = 0x744f60, ONE_READ = 0x743500, COPIED = 0x742170, FROM_THE_START = 0x496e10, WORD_FOUND = 0x497890, NUMBER = 0x497a20 };
    enum : int32_t { MORE = 16 };
    bool is_read = false;
    goes_well([&](Attempt &trying) {
        LeadersFile<0x496dc0, 0x824> file;
        leaders_file(trying, self, [&](const Text &path) { tell(OPENED, &file, &path); });
        const WhileAlive file_alive(trying, file);
        LeadersRead read;
        tell(MADE, &read, (int32_t)MORE);
        const WhileAlive read_alive(trying, read);
        int32_t many = 0;
        for (;; many++) {
            if (many == read.many) tell(SIZED, &read, many + MORE);
            if (!of<uint8_t>(ONE_READ, &file, read.all + many * LEADER)) break;
        }
        tell(SIZED, leaders, many);
        for (int32_t i = 0; i < many; i++) tell(COPIED, leaders->all + i * LEADER, read.all + i * LEADER);

        *leader = 0;
        of(FROM_THE_START, &file);
        bool is_told;
        {
            const Text word(wide_text("Leader"));
            const WhileAlive alive(trying, word);
            is_told = tell<uint8_t>(WORD_FOUND, &file, &word) != 0;
        }
        if (is_told && tell<uint8_t>(NUMBER, &file, leader) && *leader >= many) *leader = 0;
        is_read = many != 0;
    });
    self[IS_BAD] = !is_read;
    return is_read;
}

// ---- 0xb33c60 ----
// A thing asked for given to who waits for it, and told of where nobody has it yet; then deleted, unless it was found.
void __fastcall given_to_waiting(uint8_t *self) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { KEEPER = 0x13ce934, TAKEN = 0xb33850, FOUND = 0x4c, IS_FOUND = 0xbd1420, WAITS = 0x54, TIMES = 0x68, TOLD = 0xb333d0, HAS_IT = 0x14, DELETED = 1 };
    const auto is_found = [self] { return tell<uint8_t>(IS_FOUND, self + FOUND, 0u) != 0; };
    goes_well([&](Attempt &) {
        tell(TAKEN, at<void *>(KEEPER), self);
        if (!is_found()) return;
        in(in<void *>(self, WAITS), 0) = (uint32_t)(uintptr_t)self;
        if (in(self, TIMES) || !in(in<void *>(self, WAITS), HAS_IT)) tell(TOLD, self, 1u);
    });
    if (!is_found()) ask(self, 0, (uint32_t)DELETED);
}

// ---- 0xca6250 ----
// A file written beside an older one put in its place, or thrown away where both are the same. What is still to be written is written first.
struct File {
    uint32_t room[4];
    explicit File(const uint8_t *path) { tell(0xbe5b20, this, path, 0u); }
    File(const File &) = delete;
    ~File() { of(0xbe4f30, this); }
    int32_t size() { return of<int32_t>(0xbe4030, this); }
    void read(uint8_t &to) { tell(0xbe5020, this, &to, 1u); }
};
struct Replacing {
    uint32_t table;
    uint32_t unknown[7];
    uint32_t file[4];
    uint8_t is_closed, unknown_two[3];
    void *kept;   // (what is still to be written)
    uint32_t written, unknown_three, until, size;
    uint8_t path[0x400], older[0x400];
};
static_assert(__builtin_offsetof(Replacing, kept) == 0x34 && __builtin_offsetof(Replacing, path) == 0x48);
void __fastcall older_replaced(Replacing *self) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { TABLE = 0xfbf630, GONE_TO = 0xbe4090, WRITTEN = 0xbe4060, CLOSED = 0xbe5360, BASE_ENDED = 0xca6150, REMOVED = 0xde0dfd, RENAMED = 0xde10e0 };
    self->table = TABLE;
    if (!self->is_closed) {
        if (self->until > self->written) {
            tell(GONE_TO, self->file, self->written);
            tell(WRITTEN, self->file, self->kept, self->until - self->written);
            if (self->until > self->size) self->size = self->until;
        }
        of(CLOSED, self->file);
        self->is_closed = 1;
    }
    uint8_t last = 0, older_last = 1;   // (of the bytes read: reading past the end is given up, with both still the same)
    goes_well([&](Attempt &trying) {
        File file(self->path);
        const WhileAlive file_alive(trying, file);
        goes_well([&](Attempt &trying_older) {
            File older(self->older);
            const WhileAlive older_alive(trying_older, older);
            const int32_t size = file.size();
            if (size != older.size() || size <= 0) return;
            do {
                file.read(last);
                older.read(older_last);
            } while (last == older_last);
        });
    });
    const auto removed = [](const uint8_t *path) { ((int(__cdecl *)(const uint8_t *))REMOVED)(path); };
    if (last == older_last) removed(self->path);
    else {
        removed(self->older);
        ((int(__cdecl *)(const uint8_t *, const uint8_t *))RENAMED)(self->path, self->older);
    }
    of(BASE_ENDED, self);
}

// ---- 0xbf9bb0 0xbf9c80 0xc08310 ----
// What is never given up in any attempt ends the game: the outermost attempt, an error, and the game's own loop with its window.
enum : uint32_t { LEAVES = 0xddf1f9, ERROR_SAID = 0xbf9a00, MESSAGE_BOX = 0xf263f8 };
void leaves() { ((void(__cdecl *)(int))LEAVES)(1); }
void says(const char *what, const char *title, uint32_t how) { ((int(__stdcall *)(void *, const char *, const char *, uint32_t))at(MESSAGE_BOX))(nullptr, what, title, how); }
Error *__fastcall outermost_begun(Error *to) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { ITS = 0x13d2960, ITS_ERROR = 0x13d29a8, ERROR_IS_MADE = 0x13d29b0, OUTERMOST = 0x13d2950, IS_BEGUN = 0x13d2954 };
    if (!(at<uint8_t>(ERROR_IS_MADE) & 1)) {
        at<uint8_t>(ERROR_IS_MADE) |= 1;
        at<Error>(ITS_ERROR) = Error();
    }
    Attempt *const its = (Attempt *)ITS;
    its->error = (Error *)ITS_ERROR;
    its->outer = nullptr;
    attempt_now() = at<Attempt *>(OUTERMOST) = its;
    if (marked(its->back, 0, nullptr)) leaves();
    at<uint8_t>(IS_BEGUN) = 1;
    *to = Error();
    return to;
}
void __cdecl error_thrown(Error error) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { GONE_BACK = 0xddfdec, SAYS_MANY = 0x200, HOW = MB_ICONHAND | MB_SYSTEMMODAL };
    attempt_now()->error->code = error.code;
    if (attempt_now()->outer) ((void(__cdecl *)(uint32_t *, int))GONE_BACK)(attempt_now()->back, 1);
    char what[SAYS_MANY];
    const int32_t many = ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(what, "THROWN ERROR WAS NOT CAUGHT\n- ");
    tell(ERROR_SAID, &error, what + many, SAYS_MANY - many);
    says(what, "FATE-AL", HOW);
    leaves();
}
template <class R, class... A> R windows(uint32_t function, A... a) { return ((R(__stdcall *)(A...))at(function))(a...); }
void __fastcall game_goes_on(int how_shown) {
    g_repeats_zzzzzzzzzz++;
    enum : uint32_t { VERSION_OF = 0xf26148, WINDOW_SHOWN = 0xf263b8, WINDOW_DRAWN = 0xf263b4, SETTING = 0xf263b0, MODULE_OF = 0xf2618c, HOOKED = 0xf263ac, UNHOOKED = 0xf263a8, TAKEN = 0xf26358, TRANSLATED = 0xf2635c, SENT = 0xf26360 };
    enum : uint32_t { WINDOW = 0x13d3248, KEYS_ARE_KEPT = 0x13d3252, HOOK = 0x13d3254, KEY_SEEN = 0xc07f20, IS_OVER = 0x13d323c, WAS_AWAY = 0x13d324d, IS_AWAY = 0x13d324e, GAME = 0x13d2ebc, FRAME = 0xc02540 };
    enum : uint32_t { BEGUN = 0x437620, THROWN = 0xbf9c80, ENDED = 0x437640, NUMBERS_KEPT = 0xdde54d, NUMBERS = 0x10f2f6c, WHICH_NUMBERS = 0x30300, AWAY = 0x10, SAYS_MANY = 0x400 };
    OSVERSIONINFOEXA windows_is;
    windows_is.dwOSVersionInfoSize = sizeof(windows_is);
    bool is_old = true, can_hook = false;   // (before Windows 2000)
    if (windows<BOOL>(VERSION_OF, &windows_is) && windows_is.dwPlatformId == VER_PLATFORM_WIN32_NT && windows_is.dwMajorVersion >= 5) {
        is_old = false;
        can_hook = windows_is.dwMajorVersion == 5;
    }
    windows<BOOL>(WINDOW_SHOWN, at<void *>(WINDOW), how_shown);
    windows<BOOL>(WINDOW_DRAWN, at<void *>(WINDOW));

    // the screen is not saved nor turned off meanwhile, and Windows' own keys do nothing
    const auto setting = [](uint32_t which, uint32_t value, void *its, uint32_t how) { windows<BOOL>(SETTING, which, value, its, how); };
    constexpr struct { uint32_t got, set; } SAVERS[] = {{SPI_GETSCREENSAVEACTIVE, SPI_SETSCREENSAVEACTIVE}, {SPI_GETLOWPOWERACTIVE, SPI_SETLOWPOWERACTIVE}, {SPI_GETPOWEROFFACTIVE, SPI_SETPOWEROFFACTIVE}};
    int before[3] = {0, 0, 0}, unused = 0;
    for (uint32_t k = 0; k < 3; k++) setting(SAVERS[k].got, 0, &before[k], 0);
    for (const auto &one : SAVERS) setting(one.set, 0, nullptr, SPIF_SENDCHANGE);
    if (at<uint8_t>(KEYS_ARE_KEPT)) {
        if (is_old) setting(SPI_SETSCREENSAVERRUNNING, 1, &unused, 0);
        else if (can_hook) at<void *>(HOOK) = windows<void *>(HOOKED, (int)WH_KEYBOARD_LL, (uint32_t)KEY_SEEN, windows<void *>(MODULE_OF, (const char *)nullptr), 0u);
    }

    Error error;
    const bool is_well = goes_well(error, [&](Attempt &) {
        Error at_first;
        of(BEGUN, &at_first);
        if (at_first.code != -1) ((void(__cdecl *)(Error))THROWN)(at_first);
        while (!at<uint8_t>(IS_OVER)) {
            MSG message;
            while (windows<BOOL>(TAKEN, &message, 0u, 0u, 0u, (uint32_t)PM_REMOVE)) {
                windows<BOOL>(TRANSLATED, &message);
                windows<LRESULT>(SENT, &message);
            }
            if (at<uint8_t>(WAS_AWAY) != at<uint8_t>(IS_AWAY)) {
                ask(at<void *>(GAME), AWAY, (uint32_t)(at<uint8_t>(IS_AWAY) == 0));
                at<uint8_t>(WAS_AWAY) = at<uint8_t>(IS_AWAY);
            }
            of(FRAME, at<void *>(GAME));
            ((uint32_t(__cdecl *)(uint32_t, uint32_t))NUMBERS_KEPT)(at(NUMBERS), WHICH_NUMBERS);
        }
        ((void(__cdecl *)())ENDED)();
    });
    if (!is_well) {
        char what[SAYS_MANY];
        tell(ERROR_SAID, &error, what, (uint32_t)SAYS_MANY);
        says(what, "Error from game", 0);
        at<uint8_t>(IS_OVER) = 1;
    }

    for (uint32_t k = 0; k < 3; k++) setting(SAVERS[k].set, before[k], nullptr, SPIF_SENDCHANGE);
    if (is_old && at<uint8_t>(KEYS_ARE_KEPT)) setting(SPI_SETSCREENSAVERRUNNING, 0, &unused, 0);
    else if (at<void *>(HOOK)) windows<BOOL>(UNHOOKED, at<void *>(HOOK));
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x731970[] = {0x55, 0x8d, 0x6c, 0x24, 0x8c, 0x6a, 0xff, 0x68, 0xcf, 0xcb, 0xe4, 0x00, 0x64, 0xa1};
REWRITE("RepeatsZZZZZZZZZZ::OwnPathFound", 0x731970, first_0x731970, (&own_kind_found<0x730aa0, 0x731220, Paths, true>), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0x739bc0[] = {0x55, 0x8d, 0x6c, 0x24, 0x8c, 0x6a, 0xff, 0x68, 0x9f, 0xd7, 0xe4, 0x00, 0x64, 0xa1};
REWRITE("RepeatsZZZZZZZZZZ::OwnQueueFound", 0x739bc0, first_0x739bc0, (&own_kind_found<0x738540, 0x739540, Queues, true>), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0xac3600[] = {0x55, 0x8d, 0x6c, 0x24, 0x8c, 0x6a, 0xff, 0x68, 0x5f, 0x89, 0xe8, 0x00, 0x64, 0xa1};
REWRITE("RepeatsZZZZZZZZZZ::OwnPoolFound", 0xac3600, first_0xac3600, (&own_kind_found<0xac2bc0, 0xac3270, Pools, true>), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0xba5470[] = {0x55, 0x8d, 0x6c, 0x24, 0x8c, 0x6a, 0xff, 0x68, 0x29, 0xaf, 0xe9, 0x00, 0x64, 0xa1};
REWRITE("RepeatsZZZZZZZZZZ::OwnFenceFound", 0xba5470, first_0xba5470, (&own_kind_found<0xba4cf0, 0xba5230, Fences, false>), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0x7314b0[] = {0x55, 0x8b, 0xec, 0x6a, 0xff, 0x68, 0x4f, 0xcb, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZZ::PathTextured", 0x7314b0, first_0x7314b0, (&path_textured), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0x7397d0[] = {0x55, 0x8b, 0xec, 0x6a, 0xff, 0x68, 0x1e, 0xd7, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZZ::QueueTextured", 0x7397d0, first_0x7397d0, (&queue_textured), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0x416c00[] = {0x55, 0x8b, 0xec, 0x83, 0xec, 0x58, 0x89, 0x4d, 0xf8, 0xe8, 0xf2, 0xdb, 0x03, 0x00};
REWRITE("RepeatsZZZZZZZZZZ::SharedLibraryTold", 0x416c00, first_0x416c00, (&shared_library_told), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0x416c90[] = {0x55, 0x8b, 0xec, 0x6a, 0xff, 0x68, 0x1b, 0x63, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZZ::SharedLibraryEmptied", 0x416c90, first_0x416c90, (&shared_library_emptied), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0x7446d5[] = {0x6a, 0xff, 0x68, 0x51, 0xe4, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZZZ::LeadersWritten", 0x7446d5, first_0x7446d5, (&leaders_written_once_begun), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0x745070[] = {0x55, 0x8d, 0xac, 0x24, 0xd4, 0xf7, 0xff, 0xff, 0x6a, 0xff, 0x68, 0x83, 0xe5, 0xe4};
REWRITE("RepeatsZZZZZZZZZZ::LeadersRead", 0x745070, first_0x745070, (&leaders_read), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0xb33c60[] = {0x55, 0x8b, 0xec, 0x83, 0xec, 0x54, 0xa1, 0x4c, 0x29, 0x3d, 0x01, 0x56, 0x89, 0x45};
REWRITE("RepeatsZZZZZZZZZZ::GivenToWaiting", 0xb33c60, first_0xb33c60, (&given_to_waiting), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0xca6250[] = {0x55, 0x8d, 0x6c, 0x24, 0x88, 0x6a, 0xff, 0x68, 0x28, 0x49, 0xea, 0x00, 0x64, 0xa1};
REWRITE("RepeatsZZZZZZZZZZ::OlderReplaced", 0xca6250, first_0xca6250, (&older_replaced), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0xbf9bb0[] = {0x55, 0x8b, 0xec, 0x51, 0xf6, 0x05, 0xb0, 0x29, 0x3d, 0x01, 0x01, 0x89, 0x4d, 0xfc};
REWRITE("RepeatsZZZZZZZZZZ::OutermostBegun", 0xbf9bb0, first_0xbf9bb0, (&outermost_begun), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0xbf9c80[] = {0x81, 0xec, 0x04, 0x02, 0x00, 0x00, 0xa1, 0x34, 0xe6, 0x0f, 0x01, 0x8b, 0x94, 0x24};
REWRITE("RepeatsZZZZZZZZZZ::ErrorThrown", 0xbf9c80, first_0xbf9c80, (&error_thrown), &g_repeats_zzzzzzzzzz);
static const uint8_t first_0xc08310[] = {0x55, 0x8d, 0xac, 0x24, 0x54, 0xfb, 0xff, 0xff, 0x81, 0xec, 0x28, 0x05, 0x00, 0x00};
REWRITE("RepeatsZZZZZZZZZZ::GameGoesOn", 0xc08310, first_0xc08310, (&game_goes_on), &g_repeats_zzzzzzzzzz);
