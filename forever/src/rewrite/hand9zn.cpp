// Hand-written rewrites, batch 9zn: destructors that let go of their files, and more like them. Each from reading what the game's own does.
#include "rewrite.h"
#include "window_pages.h"
#include "streams.h"
#include "in_place_call.h"
#include <initializer_list>
#include <utility>

namespace {
typedef void(__cdecl *Free)(void *);
// while the files are held, a stream's sources (in the order given) each given an empty stream
void sources_emptied_in(uint8_t *stream, std::initializer_list<uint32_t> order) {
    InputStream &in = *(InputStream *)stream;
    hold_files();
    for (uint32_t which : order) in.reads(Stream(), which);
    let_files_go();
}
// a thing owned at a member: when there is one, ended (by the function given) and freed
void owned_ended(uint8_t *self, uint32_t member, uintptr_t ends) {
    if (void *const thing = *(void **)(self + member)) call<void>(ends, thing), ((Free)0xbce000)(thing);
}
// a thing owned at a member: when there is one, deleted (its table's slot 0, given 1)
void owned_deleted(uint8_t *self, uint32_t member) {
    if (void *const thing = *(void **)(self + member)) own<void>(thing, 0, 1u);
}
// an array of things made with new[] at a member: when there is one, each ended (the compiler's 0xDDCF39 over it) and the block freed; none kept
// (the count is kept just before the items, HEADER bytes before them where the block starts)
void array_ended(uint8_t *self, uint32_t member, uint32_t size, uintptr_t ends, uint32_t header = 0x10) {
    uint8_t *const items = *(uint8_t **)(self + member);
    if (!items) return;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uintptr_t))0xddcf39)(items, size, *(uint32_t *)(items - header), ends);
    ((Free)0xbce010)(items - header);
    *(uint32_t *)(self + member) = 0;
}
// what is in a file named by its path (a narrow text), opened as the other stream is (0xBDAA50; the copy of the other is the callee's to end)
struct NamedFileStream {
    uint32_t words[kStreamSize / 4];
    NamedFileStream(const char *path, const Stream &as) {
        __asm__ volatile(
            "subl $0x34, %%esp\n\t"
            "movl %%esp, %%ecx\n\t"
            "pushl %[as]\n\t"
            "movl $0xbd9c10, %%eax\n\t"
            "call *%%eax\n\t"
            "movl %[to], %%ecx\n\t"
            "movl %[path], %%edx\n\t"
            "movl $0xbdaa50, %%eax\n\t"
            "call *%%eax\n\t"
            :
            : [as] "S"(&as), [to] "D"(this), [path] "b"(path)
            : "eax", "ecx", "edx", "memory", "cc");
    }
    NamedFileStream(const NamedFileStream &) = delete;
    ~NamedFileStream() { call<void>(0xbd99e0, this); }
    const Stream &stream() const { return *(const Stream *)this; }
};
}

// ---- SourcesKeeper::LetGo(this) (0xA0ACB0): its stream's six sources (+4) each given an empty stream, the last first ------------------------
// thiscall, no arguments.
static volatile long g_sources_let_go;
static void __fastcall sources_keeper_let_go(Window *self) {
    g_sources_let_go++;
    sources_emptied_in((uint8_t *)self + 4, {5, 4, 3, 2, 1, 0});
}
static const uint8_t sources_keeper_let_go_original[] = {0x6a, 0xff, 0x68, 0xb0, 0x97, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SourcesKeeper::LetGo", 0xa0acb0, sources_keeper_let_go_original, &sources_keeper_let_go, &g_sources_let_go);

// ---- GameFiles::LetGo() (0x452BD0): the three buffers kept at 0x1106D20, 0x1106D34 and 0x1106D38 freed, and the stream kept at 0x1106D50 given
// an empty stream for each of its five sources ---------------------------------------------------------------------------------------------
// cdecl, no arguments.
static volatile long g_game_files_let_go;
static void __cdecl game_files_let_go() {
    g_game_files_let_go++;
    for (uint32_t kept : {0x1106d20u, 0x1106d34u, 0x1106d38u}) ((Free)0xbce010)((void *)(uintptr_t)game(kept));
    sources_emptied_in((uint8_t *)0x1106d50, {0, 1, 2, 3, 4});
}
static const uint8_t game_files_let_go_original[] = {0x6a, 0xff, 0x68, 0x58, 0xa6, 0xe0, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("GameFiles::LetGo", 0x452bd0, game_files_let_go_original, &game_files_let_go, &g_game_files_let_go);

// ---- TrackPieces::Destruct(this) (0x702FA0): what 0x703C70 makes, undone ----------------------------------------------------------------------
// thiscall, no arguments. Its vtables back (+0, +4); each of its rows by columns (+0x70 by +0x6C) of handles (+0x94) let go (0x409C80 on what
// 0x10FF9C4 holds) unless none (-1), and the handles freed; the thing at +0x60 ended (0xCC2090) and freed; the four at +0x98 to +0xA4 deleted;
// both of its stream's sources (+0xC) given an empty stream, the second first. Then its four names, its stream and its first part (+4: 0x8FB110)
// undone, and its own vtable that of the base (0xF2694C).
static volatile long g_track_pieces_undone;
static uint32_t __fastcall track_pieces_destruct(Window *self) {
    g_track_pieces_undone++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf68ad8, self->at(4) = 0xf68acc;
    for (int32_t k = 0; k < (int32_t)(self->at(0x70) * self->at(0x6c)); k++) {
        const uint32_t handle = (*(uint32_t **)(at + 0x94))[k];
        if (handle != 0xffffffff) call<void, uint32_t>(0x409c80, (void *)(uintptr_t)game(0x10ff9c4), handle);
    }
    ((Free)0xbce010)(*(void **)(at + 0x94));
    owned_ended(at, 0x60, 0xcc2090);
    for (uint32_t member : {0x98u, 0x9cu, 0xa0u, 0xa4u}) owned_deleted(at, member);
    sources_emptied_in(at + 0xc, {1, 0});
    for (uint32_t name : {0xe0u, 0xc4u, 0xa8u, 0x44u}) call<void>(0xbd1880, at + name);
    call<void>(0xbd99e0, at + 0xc);
    const uint32_t given = call<uint32_t>(0x8fb110, at + 4);
    self->at(0) = 0xf2694c;
    return given;
}
static const uint8_t track_pieces_destruct_original[] = {0x6a, 0xff, 0x68, 0xaf, 0x91, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TrackPieces::Destruct", 0x702fa0, track_pieces_destruct_original, &track_pieces_destruct, &g_track_pieces_undone);

// ---- FountainShow::Destruct(this) (0xB046C0): what 0xB04200 makes, undone -------------------------------------------------------------------
// thiscall, no arguments. Its vtables back (+0, +4, +0xC, +0x14); its part at +0xC stopped (0xB02320); every thing in its list (+0x22C) deleted
// until the list is empty (each deleting takes itself off); +0x40 and 0x13CE688 cleared; the thing at +0x2D4 ended (0x86A0D0), freed and
// forgotten; both of its stream's sources (+0x280) given an empty stream, the second first. Then its parts undone from the last: +0x2E4, its
// name +0x2B8, its stream, +0x20C, its part at +0xC (its +0x50 given the base table 0xF284E0 first: 0x4B48A0) and +4; its own vtable that of
// the base (0xF2694C).
static volatile long g_fountain_shows_undone;
static uint32_t __fastcall fountain_show_destruct(Window *self) {
    g_fountain_shows_undone++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf972f8, self->at(4) = 0xf972f0, self->at(0xc) = 0xf97270, self->at(0x14) = 0xf97268;
    call<void>(0xb02320, at + 0xc);
    for (;;) {
        uint32_t *const first = *(uint32_t **)(at + 0x22c);
        if (!*first || !first) break;
        uint8_t *const node = *first ? (uint8_t *)first : nullptr;
        if (void *const thing = *(void **)(node + 8)) own<void>(thing, 0, 1u);
    }
    self->at(0x40) = 0;
    *(volatile uint32_t *)0x13ce688 = 0;
    owned_ended(at, 0x2d4, 0x86a0d0);
    self->at(0x2d4) = 0;
    sources_emptied_in(at + 0x280, {1, 0});
    call<void>(0x40f730, at + 0x2e4);
    call<void>(0xbd1880, at + 0x2b8);
    call<void>(0xbd99e0, at + 0x280);
    call<void>(0x40f730, at + 0x20c);
    self->at(0x50) = 0xf284e0;
    call<void>(0x4b48a0, at + 0xc);
    const uint32_t given = call<uint32_t>(0xcd2b50, at + 4);
    self->at(0) = 0xf2694c;
    return given;
}
static const uint8_t fountain_show_destruct_original[] = {0x6a, 0xff, 0x68, 0xf9, 0xed, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FountainShow::Destruct", 0xb046c0, fountain_show_destruct_original, &fountain_show_destruct, &g_fountain_shows_undone);

// ---- WeatherSettings::Destruct(this) (0x9E24B0): what 0x9E2070 makes, undone ----------------------------------------------------------------
// thiscall, no arguments. Its vtables back (+0, +4); both of its stream's sources (+0x60) given an empty stream; if it is the one kept at
// 0x1341850, none is kept there. Then its name (+0x98) and stream undone; its buffer (+0x4C) freed and forgotten; its arrays of 0x20-byte
// (+0x2C, ended by 0x9E1310) and 0x30-byte things (+0x20, by 0x9E12F0) ended and freed; its first part (+4) undone and its own vtable that of
// the base (0xF2694C).
static volatile long g_weather_settings_undone;
static uint32_t __fastcall weather_settings_destruct(Window *self) {
    g_weather_settings_undone++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf85b54, self->at(4) = 0xf85b4c;
    sources_emptied_in(at + 0x60, {0, 1});
    if ((uintptr_t)self == game(0x1341850)) *(volatile uint32_t *)0x1341850 = 0;
    call<void>(0xbd1880, at + 0x98);
    call<void>(0xbd99e0, at + 0x60);
    if (void *const buffer = *(void **)(at + 0x4c)) ((Free)0xbce010)(buffer), self->at(0x4c) = 0;
    array_ended(at, 0x2c, 0x20, 0x9e1310);
    array_ended(at, 0x20, 0x30, 0x9e12f0);
    const uint32_t given = call<uint32_t>(0xcd2b50, at + 4);
    self->at(0) = 0xf2694c;
    return given;
}
static const uint8_t weather_settings_destruct_original[] = {0x6a, 0xff, 0x68, 0xa9, 0x64, 0xe7, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("WeatherSettings::Destruct", 0x9e24b0, weather_settings_destruct_original, &weather_settings_destruct, &g_weather_settings_undone);

// ---- StreamHolder::LetGo(holder) (0x7BB970): a holder's stream (+0x18), when it has one: its five sources each given an empty stream, the last
// first, and the stream deleted and forgotten ---------------------------------------------------------------------------------------------------
// One argument (ret 4; ecx not used). Gives back what it happens to hold: none, the deleting's answer, or letting the files go's.
static volatile long g_stream_holders_let_go;
static uint32_t __fastcall stream_holder_let_go(void *, void *, uint8_t *holder) {
    g_stream_holders_let_go++;
    if (!*(void **)(holder + 0x18)) return 0;
    InputStream &in = **(InputStream **)(holder + 0x18);
    hold_files();
    for (uint32_t which : {4, 3, 2, 1, 0}) in.reads(Stream(), which);
    uint32_t given = ((uint32_t(__cdecl *)())0xbd9fa0)();
    if (void *const stream = *(void **)(holder + 0x18)) given = own<uint32_t>(stream, 0, 1u);
    *(uint32_t *)(holder + 0x18) = 0;
    return given;
}
static const uint8_t stream_holder_let_go_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x48, 0x72, 0xe5, 0x00};
REWRITE("StreamHolder::LetGo", 0x7bb970, stream_holder_let_go_original, &stream_holder_let_go, &g_stream_holders_let_go);

// ---- ScenarioParts::Destruct(this) (0xB11F20): its parts deleted, its stream let go and its array ended ---------------------------------------
// thiscall, no arguments. Its vtable back; each of its +0x60 parts (+0x54) deleted when there; its stream's three sources (+8) given an empty
// stream; its +0x4C ended (0xB11EA0); its array of 0x1C-byte things (+0x40, the count kept 4 bytes before them; ended by 0xB10C10) ended, freed
// and forgotten; its stream undone and its vtable that of its base (0xF306B8).
static volatile long g_scenario_parts_undone;
static uint32_t __fastcall scenario_parts_destruct(Window *self) {
    g_scenario_parts_undone++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf97ef4;
    for (int32_t k = 0; k < (int32_t)self->at(0x60); k++)
        if (void *const part = (*(void ***)(at + 0x54))[k]) own<void>(part, 0, 1u);
    sources_emptied_in(at + 8, {0, 1, 2});
    call<void>(0xb11ea0, at + 0x4c);
    array_ended(at, 0x40, 0x1c, 0xb10c10, 4);
    const uint32_t given = call<uint32_t>(0xbd99e0, at + 8);
    self->at(0) = 0xf306b8;
    return given;
}
static const uint8_t scenario_parts_destruct_original[] = {0x6a, 0xff, 0x68, 0xb1, 0x0a, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("ScenarioParts::Destruct", 0xb11f20, scenario_parts_destruct_original, &scenario_parts_destruct, &g_scenario_parts_undone);

// ---- LoadingScreen::Hold(this, held) (0x617440): the loading screen's picture file held open, or let go ----------------------------------------
// thiscall, ret 4. Nothing when it is already so (+0's byte). Else that is kept and, while the files are held: held, its stream's (+4) first
// source the loading screen's file (opened as its stream is) and its second the default stream (0x13D0E0C); let go, its second and then its first
// source given an empty stream. Gives back what it happens to hold: the head of the exception chain when nothing is done, else what letting the
// files go gave.
static volatile long g_loading_screens_held;
static uint32_t __fastcall loading_screen_hold(uint8_t *self, void *, uint32_t held) {
    g_loading_screens_held++;
    uint32_t chain;
    __asm__ volatile("movl %%fs:0, %0" : "=r"(chain));
    if ((uint8_t)held == self[0]) return chain;
    self[0] = (uint8_t)held;
    InputStream &in = *(InputStream *)(self + 4);
    hold_files();
    if ((uint8_t)held) {
        in.reads(NamedFileStream((const char *)0xf43014, in.stream()).stream(), 0);
        in.reads(Stream((const void *)0x13d0e0c), 1);
    } else {
        in.reads(Stream(), 1);
        in.reads(Stream(), 0);
    }
    return ((uint32_t(__cdecl *)())0xbd9fa0)();
}
static const uint8_t loading_screen_hold_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xd0, 0xb2, 0xe2, 0x00};
REWRITE("LoadingScreen::Hold", 0x617440, loading_screen_hold_original, &loading_screen_hold, &g_loading_screens_held);

// ---- RideCamera::Destruct(this) (0x7E4230): its view let go, its things deleted and its stream emptied ------------------------------------------
// thiscall, no arguments. Its vtable back; its view's slot (+0xC0) let go in the thing at +0xBC (0x49EBD0) unless there is none (negative), then
// none; the thing at +0xBC deleted and, with +0xA8, forgotten; the thing at +0xA4 ended (0x86A0D0), freed and forgotten; its stream's two
// sources (+0x50) given an empty stream, the second first. Then its name (+0x88) and stream undone.
static volatile long g_ride_cameras_undone;
static uint32_t __fastcall ride_camera_destruct(Window *self) {
    g_ride_cameras_undone++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf73390;
    if ((int32_t)self->at(0xc0) >= 0) call<void, uint32_t>(0x49ebd0, *(void **)(at + 0xbc), self->at(0xc0)), self->at(0xc0) = 0xffffffff;
    owned_deleted(at, 0xbc);
    self->at(0xbc) = 0, self->at(0xa8) = 0;
    owned_ended(at, 0xa4, 0x86a0d0);
    self->at(0xa4) = 0;
    sources_emptied_in(at + 0x50, {1, 0});
    call<void>(0xbd1880, at + 0x88);
    return call<uint32_t>(0xbd99e0, at + 0x50);
}
static const uint8_t ride_camera_destruct_original[] = {0x6a, 0xff, 0x68, 0x69, 0x94, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("RideCamera::Destruct", 0x7e4230, ride_camera_destruct_original, &ride_camera_destruct, &g_ride_cameras_undone);

// ---- FountainNozzle::Destruct(this) (0xB03470): what 0xB03220 makes, undone ------------------------------------------------------------------
// thiscall, no arguments. Its vtable back; its link (+0x90) taken out of its list, when it is soundly linked (both neighbours pointing back at it;
// else the debugger's break); the thing at +0x8C ended (0x86A0D0), freed and forgotten; its stream's two sources (+0x38) given an empty stream,
// the second first. Then its name (+0x70) and stream undone.
static volatile long g_fountain_nozzles_undone;
static uint32_t __fastcall fountain_nozzle_destruct(Window *self) {
    g_fountain_nozzles_undone++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf9723c;
    uint32_t *const link = (uint32_t *)(at + 0x90);
    uint32_t *const next = (uint32_t *)(uintptr_t)link[0], *const before = (uint32_t *)(uintptr_t)link[1];
    if (link && before && next && next[1] == (uint32_t)(uintptr_t)link && before[0] == (uint32_t)(uintptr_t)link) {
        next[1] = link[1];
        ((uint32_t *)(uintptr_t)link[1])[0] = link[0];
        link[0] = 0, link[1] = 0;
    } else
        __asm__ volatile("int3");
    owned_ended(at, 0x8c, 0x86a0d0);
    self->at(0x8c) = 0;
    sources_emptied_in(at + 0x38, {1, 0});
    call<void>(0xbd1880, at + 0x70);
    return call<uint32_t>(0xbd99e0, at + 0x38);
}
static const uint8_t fountain_nozzle_destruct_original[] = {0x6a, 0xff, 0x68, 0xe6, 0xeb, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FountainNozzle::Destruct", 0xb03470, fountain_nozzle_destruct_original, &fountain_nozzle_destruct, &g_fountain_nozzles_undone);

// ---- MusicPlayer::Destruct(this) (0x7EFA20): the music's stream emptied and its text let go --------------------------------------------------
// thiscall, no arguments. Its vtables back (+0, +4); 0x130AAD8 cleared; the stream kept at 0x130AAE0 given an empty stream for each of its three
// sources; its text (+0x40) let go (its count down, and its words and itself freed when that is nought). Then what it is made from (0x800940).
static volatile long g_music_players_undone;
static uint32_t __fastcall music_player_destruct(Window *self) {
    g_music_players_undone++;
    self->at(0) = 0xf742ac, self->at(4) = 0xf742a8;
    *(volatile uint32_t *)0x130aad8 = 0;
    sources_emptied_in((uint8_t *)0x130aae0, {0, 1, 2});
    --**(int32_t **)((uint8_t *)self + 0x40);
    uint32_t *const text = *(uint32_t **)((uint8_t *)self + 0x40);
    if (!text[0] && text) ((Free)0xbce010)((void *)(uintptr_t)text[3]), ((Free)0xbce000)(text);
    return call<uint32_t>(0x800940, self);
}
static const uint8_t music_player_destruct_original[] = {0x6a, 0xff, 0x68, 0xdb, 0xa1, 0xe5, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("MusicPlayer::Destruct", 0x7efa20, music_player_destruct_original, &music_player_destruct, &g_music_players_undone);

// ---- SoundHolder::LetGo(this) (0x730800): when it holds a stream (+0xD0): its two sounds (+0xD4, +0xD8) let go (their call +4, given 1) and
// forgotten, the stream's two sources given an empty stream (the second first), and the stream deleted and forgotten --------------------------
// thiscall, no arguments. Gives back what it happens to hold: none, the deleting's answer, or letting the files go's.
static volatile long g_sound_holders_let_go;
static uint32_t __fastcall sound_holder_let_go(Window *self) {
    g_sound_holders_let_go++;
    uint8_t *const at = (uint8_t *)self;
    if (!self->at(0xd0)) return 0;
    for (uint32_t sound : {0xd4u, 0xd8u}) {
        if (void *const held = *(void **)(at + sound)) own<void>(held, 4, 1u);
        self->at(sound) = 0;
    }
    InputStream &in = **(InputStream **)(at + 0xd0);
    hold_files();
    in.reads(Stream(), 1);
    in.reads(Stream(), 0);
    uint32_t given = ((uint32_t(__cdecl *)())0xbd9fa0)();
    if (void *const stream = *(void **)(at + 0xd0)) given = own<uint32_t>(stream, 0, 1u);
    self->at(0xd0) = 0;
    return given;
}
static const uint8_t sound_holder_let_go_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x70, 0xc9, 0xe4, 0x00};
REWRITE("SoundHolder::LetGo", 0x730800, sound_holder_let_go_original, &sound_holder_let_go, &g_sound_holders_let_go);

// ---- SoundBank::Destruct(this) (0x982DC0): its sounds let go, its stream emptied, its list freed --------------------------------------------
// thiscall, no arguments. Each of its +0x40 sounds (+0x38) let go (their call +4, given 1) when there; its own stream's two sources (it starts
// with its stream) given an empty stream; its +0x44 ended (0x982D50); its list freed and forgotten; its stream undone.
static volatile long g_sound_banks_undone;
static uint32_t __fastcall sound_bank_destruct(Window *self) {
    g_sound_banks_undone++;
    uint8_t *const at = (uint8_t *)self;
    for (int32_t k = 0; k < (int32_t)self->at(0x40); k++)
        if (void *const sound = (*(void ***)(at + 0x38))[k]) own<void>(sound, 4, 1u);
    sources_emptied_in(at, {0, 1});
    call<void>(0x982d50, at + 0x44);
    if (void *const list = *(void **)(at + 0x38)) ((Free)0xbce010)(list), self->at(0x38) = 0;
    return call<uint32_t>(0xbd99e0, at);
}
static const uint8_t sound_bank_destruct_original[] = {0x6a, 0xff, 0x68, 0x2e, 0xd6, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SoundBank::Destruct", 0x982dc0, sound_bank_destruct_original, &sound_bank_destruct, &g_sound_banks_undone);

// ---- KeptStream::LetGo() (0x93D580): the stream kept at 0x133A274, when there is one: its two sources given an empty stream, then it deleted and
// forgotten --------------------------------------------------------------------------------------------------------------------------------
// cdecl, no arguments. Gives back what it happens to hold: none, the deleting's answer, or letting the files go's.
static volatile long g_kept_streams_let_go;
static uint32_t __cdecl kept_stream_let_go() {
    g_kept_streams_let_go++;
    if (!game(0x133a274)) return 0;
    InputStream &in = *(InputStream *)(uintptr_t)game(0x133a274);
    hold_files();
    in.reads(Stream(), 0);
    in.reads(Stream(), 1);
    uint32_t given = ((uint32_t(__cdecl *)())0xbd9fa0)();
    if (void *const stream = (void *)(uintptr_t)game(0x133a274)) given = own<uint32_t>(stream, 0, 1u);
    *(volatile uint32_t *)0x133a274 = 0;
    return given;
}
static const uint8_t kept_stream_let_go_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x00, 0xab, 0xe6, 0x00};
REWRITE("KeptStream::LetGo", 0x93d580, kept_stream_let_go_original, &kept_stream_let_go, &g_kept_streams_let_go);

// ---- An open stream let go (0x403210: flag +0x1C, stream +0x20; 0x403020: flag +0x24, stream +0x28): when it is open, its two sources given an
// empty stream and it marked closed ----------------------------------------------------------------------------------------------------------
// thiscall, no arguments. Gives back what it happens to hold: when closed, the head of the exception chain with its low byte the flag's (nought);
// else what letting the files go gave.
static uint32_t open_stream_let_go(uint8_t *self, uint32_t flag, uint32_t stream) {
    uint32_t chain;
    __asm__ volatile("movl %%fs:0, %0" : "=r"(chain));
    if (!self[flag]) return chain & ~0xffu;
    InputStream &in = *(InputStream *)(self + stream);
    hold_files();
    in.reads(Stream(), 0);
    in.reads(Stream(), 1);
    const uint32_t given = ((uint32_t(__cdecl *)())0xbd9fa0)();
    self[flag] = 0;
    return given;
}
static volatile long g_open_streams_let_go;
static uint32_t __fastcall open_stream_let_go_1c(uint8_t *self) {
    g_open_streams_let_go++;
    return open_stream_let_go(self, 0x1c, 0x20);
}
static uint32_t __fastcall open_stream_let_go_24(uint8_t *self) {
    g_open_streams_let_go++;
    return open_stream_let_go(self, 0x24, 0x28);
}
static const uint8_t open_stream_let_go_1c_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x10, 0x49, 0xe0, 0x00};
REWRITE("OpenStream::LetGo403210", 0x403210, open_stream_let_go_1c_original, &open_stream_let_go_1c, &g_open_streams_let_go);
static const uint8_t open_stream_let_go_24_original[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xd0, 0x48, 0xe0, 0x00};
REWRITE("OpenStream::LetGo403020", 0x403020, open_stream_let_go_24_original, &open_stream_let_go_24, &g_open_streams_let_go);

// ---- FountainNozzle::Construct(this, where, facing, list) (0xB03220): a nozzle placed, linked, named and given its model ----------------------
// thiscall, ret 0xC; gives back this. Its vtable; where (three words, +0x10) with its height (+0x14) half a unit lower, and facing (three words,
// +0x20); +0x30 none and +0x34's byte clear; its stream (+0x38) and name (+0x70, a text with its own vtable 0xF2951C) made; no model (+0x8C); its
// link (+0x90, owner +0x98) put at the end of the list (the head given). Then, as the game is themed (the setting's byte +0x14 of what
// 0x40EF90 gives) its name, looked up in its stream, is the darts' or the safari T-rex's, and its stream's first source the darts' or the
// T-rex's file (opened as its stream is) and its second the default stream. Last its model: 0x190 bytes made as one of kind 0xB showing its
// name's (+0x78) picture (0x86D3A0), when they could be had.
static volatile long g_fountain_nozzles_made;
static void *__fastcall fountain_nozzle_construct(Window *self, void *, const uint32_t *where, const uint32_t *facing, uint32_t **list) {
    g_fountain_nozzles_made++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf9723c;
    for (uint32_t k = 0; k < 3; k++) self->at(0x10 + 4 * k) = where[k];
    for (uint32_t k = 0; k < 3; k++) self->at(0x20 + 4 * k) = facing[k];
    self->at(0x30) = 0, at[0x34] = 0;
    call<void>(0xbdbd90, at + 0x38);
    InputStream &in = *(InputStream *)(at + 0x38);
    call<void>(0xbd1550, at + 0x70);
    self->at(0x70) = 0xf2951c;
    self->at(0x8c) = 0;
    self->at(0x98) = (uint32_t)(uintptr_t)self;
    uint32_t *const head = *list, *const link = (uint32_t *)(at + 0x90);
    link[1] = head[1];
    *(uint32_t *)(uintptr_t)head[1] = (uint32_t)(uintptr_t)link;
    link[0] = (uint32_t)(uintptr_t)head;
    head[1] = (uint32_t)(uintptr_t)link;
    float &height = *(float *)(at + 0x14);
    height = (float)((long double)height - (long double)*(const float *)0xf2651c);
    const bool themed = ((uint8_t *(__cdecl *)())0x40ef90)()[0x14] != 0;
    {
        const NamedText name(themed ? 0xf97210 : 0xf97234, 0x44e2a0, (uint32_t)(uintptr_t)&in);
        call<void, const uint32_t *>(0xbd14e0, at + 0x70, name.found);
    }
    hold_files();
    in.reads(NamedFileStream((const char *)(uintptr_t)(themed ? 0xf971d0 : 0xf9721c), in.stream()).stream(), 0);
    in.reads(Stream((const void *)0x13d0e0c), 1);
    let_files_go();
    void *const model = memory(0x190);
    self->at(0x8c) = model ? call<uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>(0x86d3a0, model, self->at(0x78), 0xb, 0, 0, 1, 0, 0) : 0;
    return self;
}
static const uint8_t fountain_nozzle_construct_original[] = {0x6a, 0xff, 0x68, 0xb1, 0xeb, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("FountainNozzle::Construct", 0xb03220, fountain_nozzle_construct_original, &fountain_nozzle_construct, &g_fountain_nozzles_made);

// ---- TerrainGrids::Construct(this, scope) (0x703C70): the terrain's grids' textures named, its main file opened --------------------------------
// thiscall, ret 4; gives back this. What it is made from (0x8FB150, at +4) and its vtables; its stream (+0xC) made; its texts named in that
// stream: the billboards' (+0x44, 0x703A90), the owned, under-construction-owned and selected grids' (+0xA8, +0xC4, +0xE0); its bounds
// (+0x6C..+0x88) empty (the lows 0, the highs 9999999) and +0x60 and +0x8C..+0xA4 none. Its event (0x1339FC4, from +4) heard in the scope given (its
// kind's own, 0x1306190, when none is), once; its stream's first source the main file (opened as the game's texts are, 0x1303CFC) and its second
// the default stream; +0x64, +0x68's half-word and +0x6A's byte cleared.
static volatile long g_terrain_grids_made;
static void *__fastcall terrain_grids_construct(Window *self, void *, EditorScope *scope) {
    g_terrain_grids_made++;
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf2694c;
    call<void>(0x8fb150, at + 4);
    self->at(0) = 0xf68ad8, self->at(4) = 0xf68acc;
    call<void>(0xbdbd90, at + 0xc);
    InputStream &in = *(InputStream *)(at + 0xc);
    const uint32_t stream = (uint32_t)(uintptr_t)&in;
    call<void, uint32_t, uint32_t, uint32_t>(0x703a90, at + 0x44, 0xf266a0, stream, 1);
    self->at(0x60) = 0;
    for (uint32_t bound : {0x6cu, 0x7cu}) self->at(bound) = 0, self->at(bound + 4) = 0, self->at(bound + 8) = 9999999, self->at(bound + 0xc) = 9999999;
    for (uint32_t k = 0x8c; k <= 0xa4; k += 4) self->at(k) = 0;
    call<void, uint32_t, uint32_t, uint32_t>(0x403f30, at + 0xa8, 0xf68b2c, stream, 1);
    call<void, uint32_t, uint32_t, uint32_t>(0x403f30, at + 0xc4, 0xf68b0c, stream, 1);
    call<void, uint32_t, uint32_t, uint32_t>(0x403f30, at + 0xe0, 0xf68af8, stream, 1);
    listen_once(scope, 0x1306190, 0x1339fc4, 4);
    hold_files();
    in.reads(NamedFileStream((const char *)0xf28a34, *(const Stream *)0x1303cfc).stream(), 0);
    in.reads(Stream((const void *)0x13d0e0c), 1);
    let_files_go();
    self->at(0x64) = 0, *(uint16_t *)(at + 0x68) = 0, at[0x6a] = 0;
    return self;
}
static const uint8_t terrain_grids_construct_original[] = {0x6a, 0xff, 0x68, 0xab, 0x92, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("TerrainGrids::Construct", 0x703c70, terrain_grids_construct_original, &terrain_grids_construct, &g_terrain_grids_made);

// ---- Four scenery effects made (0x4B6890, 0x4DF960, 0xA644A0, 0x98E760) -------------------------------------------------------------------
// thiscall, ret 4 (the scope its event is heard in, its kind's own when none); each gives back this. Each is made from the same parts: what it is
// (0xCD2B30 at +4 given 0x10EC9F8's value, and 0x4B4740 at +0xC) with its own vtables (+0, +4, +0xC, +0x14); most hold a reference to nothing of
// their own kind; each has its picture (0xCD7BB0) which, once its event (0x1400128, from +4) is heard, is set to spin (+0x1A4's half-word given
// 3, +0x1A6's byte cleared), turning 2π/5 (+0x190) and stepping 0.05 (+0x188).
namespace {
void effect_made(Window *self, uint32_t own0, uint32_t own4, uint32_t own_c, uint32_t own14) {
    uint8_t *const at = (uint8_t *)self;
    self->at(0) = 0xf2694c;
    call<void, uint32_t>(0xcd2b30, at + 4, game(0x10ec9f8));
    call<void>(0x4b4740, at + 0xc);
    self->at(0xc) = own_c, self->at(0) = own0, self->at(4) = own4, self->at(0x14) = own14;
}
// a reference to nothing, of a kind (its vtable), not yet looked at
void reference_to_nothing(uint8_t *at, uint32_t kind) {
    in_place::reference_to((uint32_t *)at, nullptr);
    *(uint32_t *)at = kind, *(uint32_t *)(at + 0x14) = 0, at[0x18] = 1;
}
void picture_spins(uint8_t *picture) {
    picture[0x1a6] = 0;
    *(uint16_t *)(picture + 0x1a4) |= 3;
    *(uint32_t *)(picture + 0x190) = 0x3fa0d97c;
    *(uint32_t *)(picture + 0x188) = 0x3d4ccccd;
}
}   // namespace

static volatile long g_effects_made;
// 0x4B6890: its second part's vtable (+0x40); its reference at +0x44; +0x60 none (-1), +0x64..+0x70 and +0x230 none; its picture at +0x80
static void *__fastcall effect_4b6890_construct(Window *self, void *, EditorScope *scope) {
    g_effects_made++;
    uint8_t *const at = (uint8_t *)self;
    effect_made(self, 0xf31278, 0xf31270, 0xf31280, 0xf3126c);
    self->at(0x40) = 0xf3125c;
    reference_to_nothing(at + 0x44, 0xf2cd3c);
    self->at(0x60) = 0xffffffff;
    for (uint32_t k = 0x64; k <= 0x70; k += 4) self->at(k) = 0;
    call<void>(0xcd7bb0, at + 0x80);
    self->at(0x230) = 0;
    listen_once(scope, 0x12f4b78, 0x1400128, 4);
    picture_spins(at + 0x80);
    return self;
}
// 0x4DF960: its reference at +0x40; its picture at +0x60; +0x210 and +0x250 none, its three far bounds (+0x22C, +0x23C, +0x24C) the largest float
static void *__fastcall effect_4df960_construct(Window *self, void *, EditorScope *scope) {
    g_effects_made++;
    uint8_t *const at = (uint8_t *)self;
    effect_made(self, 0xf348b0, 0xf348a8, 0xf34828, 0xf34820);
    reference_to_nothing(at + 0x40, 0xf348b8);
    call<void>(0xcd7bb0, at + 0x60);
    self->at(0x210) = 0;
    self->at(0x22c) = 0x7f7fffff, self->at(0x23c) = 0x7f7fffff, self->at(0x24c) = 0x7f7fffff;
    self->at(0x250) = 0;
    listen_once(scope, 0x12f4f50, 0x1400128, 4);
    picture_spins(at + 0x60);
    return self;
}
// 0xA644A0: no reference; its picture at +0x40; +0x1F0, +0x1F4, +0x1FC none, its flags (+0x1F8, +0x240, +0x24C) set and its two scales (+0x244,
// +0x248) one; it is the one kept at 0x13429B8
static void *__fastcall effect_a644a0_construct(Window *self, void *, EditorScope *scope) {
    g_effects_made++;
    uint8_t *const at = (uint8_t *)self;
    effect_made(self, 0xf8f808, 0xf8f800, 0xf8f810, 0xf8f7fc);
    call<void>(0xcd7bb0, at + 0x40);
    self->at(0x1f0) = 0, self->at(0x1f4) = 0, self->at(0x1fc) = 0;
    at[0x1f8] = 1, at[0x240] = 1;
    *(float *)(at + 0x244) = 1.0f, *(float *)(at + 0x248) = 1.0f;
    at[0x24c] = 1;
    listen_once(scope, 0x13429d4, 0x1400128, 4);
    *(volatile uint32_t *)0x13429b8 = (uint32_t)(uintptr_t)self;
    picture_spins(at + 0x40);
    return self;
}
// 0x98E760: its reference at +0x40; its picture at +0x60; +0x210 and +0x230 none, its four flags (+0x214..+0x217) off, on, off, on, its far
// bounds (+0x22C, +0x24C, +0x25C) the largest float; it is the one kept at 0x134131C
static void *__fastcall effect_98e760_construct(Window *self, void *, EditorScope *scope) {
    g_effects_made++;
    uint8_t *const at = (uint8_t *)self;
    effect_made(self, 0xf7ffac, 0xf7ffa4, 0xf7ffb8, 0xf7ffa0);
    reference_to_nothing(at + 0x40, 0xf7ff18);
    call<void>(0xcd7bb0, at + 0x60);
    self->at(0x210) = 0;
    at[0x214] = 0, at[0x215] = 1, at[0x216] = 0, at[0x217] = 1;
    self->at(0x22c) = 0x7f7fffff, self->at(0x230) = 0, self->at(0x24c) = 0x7f7fffff, self->at(0x25c) = 0x7f7fffff;
    listen_once(scope, 0x1341324, 0x1400128, 4);
    *(volatile uint32_t *)0x134131c = (uint32_t)(uintptr_t)self;
    picture_spins(at + 0x60);
    return self;
}
static const uint8_t effect_4b6890_original[] = {0x6a, 0xff, 0x68, 0x3a, 0x1d, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t effect_4df960_original[] = {0x6a, 0xff, 0x68, 0xec, 0x5a, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t effect_a644a0_original[] = {0x6a, 0xff, 0x68, 0xf1, 0x2e, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
static const uint8_t effect_98e760_original[] = {0x6a, 0xff, 0x68, 0xac, 0xe1, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00};
REWRITE("SceneryEffect::Construct4B6890", 0x4b6890, effect_4b6890_original, &effect_4b6890_construct, &g_effects_made);
REWRITE("SceneryEffect::Construct4DF960", 0x4df960, effect_4df960_original, &effect_4df960_construct, &g_effects_made);
REWRITE("SceneryEffect::ConstructA644A0", 0xa644a0, effect_a644a0_original, &effect_a644a0_construct, &g_effects_made);
REWRITE("SceneryEffect::Construct98E760", 0x98e760, effect_98e760_original, &effect_98e760_construct, &g_effects_made);
