// Something tried that one of the game's functions may give up on: for the repeats_*.cpp files from repeats_zzzzzzzzzz.cpp on.
// The game gives up by setting the error of the attempt now going on (0x13d294c) and jumping back to where that attempt was begun
// (its C library's setjmp and longjmp). What was alive in between is ended first, the newest first.
// (Where the game's compiler kept the frame pointer away from the frame's start, in 0x7446d0, 0x745070, 0x731970 and the three like it, and
// 0xca6250, what the game ends is looked for in the wrong place: memory that is something else's. Here it is what was made.)
#pragma once
#include <stdint.h>

namespace {
struct Error {
    uint32_t kind = 0xf270d4;
    int32_t code = -1;   // (none)
};
struct Alive {   // (one thing to be ended when it is given up)
    Alive *before;
    void (*ended)(void *);
    void *its;
};
struct Attempt {
    Attempt *outer;
    Error *error;
    uint32_t back[0x10];   // (where to go back to: the game's jmp_buf)
    Alive *newest;
};
static_assert(__builtin_offsetof(Attempt, back) == 8 && __builtin_offsetof(Attempt, newest) == 0x48);
Attempt *&attempt_now() { return *(Attempt **)0x13d294c; }

// one of an attempt's things, until the end of its scope
template <class T> struct WhileAlive {
    Attempt &in;
    Alive here;
    WhileAlive(Attempt &trying, T &its) : in(trying), here{trying.newest, [](void *thing) { ((T *)thing)->~T(); }, (void *)&its} { in.newest = &here; }
    WhileAlive(const WhileAlive &) = delete;
    ~WhileAlive() { in.newest = here.before; }
};
void __stdcall given_up(uint32_t *back) {   // (called before the jump, while what was made is still there)
    Attempt *const its = (Attempt *)((uint8_t *)back - __builtin_offsetof(Attempt, back));
    for (Alive *one = its->newest; one; one = one->before) one->ended(one->its);
}
// 0 when the place is marked, something else when it is come back to
static __attribute__((naked, noinline, returns_twice)) int __cdecl marked(uint32_t *, int, void(__stdcall *)(uint32_t *)) { __asm__("movl $0xddd28c, %eax\n\tjmp *%eax"); }

// what is changed by `what` has to be taken by reference, so that it is in memory when it is come back to
template <class F> __attribute__((noinline)) bool goes_well(Error &error, F &&what) {
    Attempt trying;
    trying.outer = attempt_now(), trying.error = &error, trying.newest = nullptr;
    attempt_now() = &trying;
    const bool is_given_up = marked(trying.back, 1, given_up) != 0;
    if (!is_given_up) what(trying);
    attempt_now() = trying.outer;
    return !is_given_up;
}
template <class F> bool goes_well(F &&what) {
    Error error;
    return goes_well(error, what);
}
}   // namespace
