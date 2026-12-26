// The game's own things by name, and the libraries that they are looked for in: for the repeats_*.cpp files from repeats_zzzzf.cpp on.
#pragma once
#include "in_place_call.h"
#include "repeats.h"

namespace {

struct Found {   // one of the game's own things by its name, let go when done with
    uint32_t room[2];
    void *its;
    uint32_t more[4];
    Found() {}
    Found(const Found &) = delete;
    ~Found() { of(0xbd1880, this); }
    bool is_there() { return tell<uint8_t>(0xbd1420, this, 0u) != 0; }
};
struct Source {   // a place where such things are
    uint32_t room[0xd];
    Source() {}
    Source(const Source &) = delete;
    ~Source() { of(0xbd99e0, this); }
};
struct FilesHeld {   // (while they are read from)
    FilesHeld() { ((void(__cdecl *)())0xbdadc0)(); }
    ~FilesHeld() { ((void(__cdecl *)())0xbd9fa0)(); }
};
void source_given(uint8_t *area, void *library) { tell(0xbd9c10, area, library); }
void *source_in(Source &made, const Text &path, void *library) {   // a file of a library, by its path in bytes
    return (void *)call_in_place_fast(0xbd9f00, (uint32_t)(uintptr_t)&made, (uint32_t)(uintptr_t)&path, sizeof(Source), source_given, library);
}
void *source_in(Source &made, const char *path, void *library) {
    return (void *)call_in_place_fast(0xbdaa50, (uint32_t)(uintptr_t)&made, (uint32_t)(uintptr_t)path, sizeof(Source), source_given, library);
}

// a library: several places, looked in from the first to the last
const uint32_t GAMES_OWN = 0x13d0e0c;
void *place_in(void *library, uint32_t place) { return tell<void *>(0xbdbe60, library, place); }
void looks_in(void *library, uint32_t place, void *from) { tell(0xbd9d20, place_in(library, place), from); }
void looks_in_games_own(void *library, uint32_t place) {
    Source games_own;
    tell(0xbd9ba0, &games_own, GAMES_OWN);
    looks_in(library, place, &games_own);
}
void looks_in(void *library, const char *path) {   // there, then where the game's own are
    const FilesHeld held;
    {
        Source made;
        looks_in(library, 0, source_in(made, path, library));
    }
    looks_in_games_own(library, 1);
}
}   // namespace
