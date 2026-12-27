// Where things are and how they are turned: places, turns kept square, poses; what a window's sides are; things looked at. For the
// repeats_*.cpp files from repeats_zzzzzzf.cpp on.
#pragma once
#include "drawn_alike.h"
#include "exact_math.h"
#include "language_text.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include <stddef.h>
#include <string.h>

namespace {

struct Place { float x, y, z; };
struct Bits { uint32_t x, y, z; };   // (a place as it is, not reckoned with)
struct Rect { float left, top, right, bottom; };
enum : uint32_t { NO_NUMBER = 0x7f7fffff, ONE = 0x3f800000, WRITER = 0x12f84c8, LAND = 0x1311650, PEOPLE = 0x1306cd0, MAP = 0x130625c, TIMES_TABLE = 0x1106c54, LOOKER = 0x12f4634, SHOWS = 0x13429a8, PAGE = 0x12f83f0 };
struct Matrix {
    uint32_t all[16];
    float &operator[](uint32_t i) { return ((float *)all)[i]; }
    const float &operator[](uint32_t i) const { return ((const float *)all)[i]; }
    Bits &bits() { return *(Bits *)&all[12]; }
    const Bits &bits() const { return *(const Bits *)&all[12]; }
    const Place &place() const { return *(const Place *)&all[12]; }
    const Place &row(uint32_t r) const { return *(const Place *)&all[r * 4]; }
};
constexpr Matrix UNMOVED = {{ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, ONE, 0, 0, 0, 0, ONE}};
struct Turn {
    uint32_t rows[3][4];
    int32_t times;
    const Place &row(uint32_t r) const { return *(const Place *)rows[r]; }
    void square(const void *ahead, const void *up) { tell(0xbedac0, this, ahead, up); }
    void counted() {   // made square again after a hundred turns
        enum : int32_t { OFTEN = 100 };
        if (++times > OFTEN) {
            square(rows[2], rows[1]);
            times = 0;
        }
    }
};
constexpr Turn UNTURNED = {{{ONE, 0, 0, NO_NUMBER}, {0, ONE, 0, NO_NUMBER}, {0, 0, ONE, NO_NUMBER}}, 0};
Matrix placed_at(const Turn &turn, const void *place) {
    Matrix its;
    for (uint32_t r = 0; r < 3; r++) {
        memcpy(&its.all[r * 4], turn.rows[r], 3 * sizeof(uint32_t));
        its.all[r * 4 + 3] = 0;
    }
    memcpy(&its.all[12], place, sizeof(Bits));
    its.all[15] = ONE;
    return its;
}
Turn turn_in(const Matrix &pose) {   // made square
    Turn turn = UNTURNED;
    for (uint32_t r = 0; r < 3; r++) memcpy(turn.rows[r], &pose.all[r * 4], 3 * sizeof(uint32_t));
    turn.square(turn.rows[2], turn.rows[1]);
    turn.times = 0;
    return turn;
}

// ---- windows ----
enum Sides : uint32_t { X0 = 0x7c, Y0 = 0x80, X1 = 0x84, Y1 = 0x88 };
Exact wide(void *window) { return (Exact)in<float>(window, X1) - in<float>(window, X0); }
Exact high(void *window) { return (Exact)in<float>(window, Y1) - in<float>(window, Y0); }
void put(void *window, Exact left, Exact top, Exact right, Exact bottom) {
    const Rect to = {kept(left), kept(top), kept(right), kept(bottom)};
    tell(0x6afaf0, window, &to);
}
void put_and_shown(void *window, Exact left, Exact top, Exact right, Exact bottom) {
    const Rect to = {kept(left), kept(top), kept(right), kept(bottom)};
    tell(0x6afd40, window, &to);
}
void shown(void *window) { of(0x6afc20, window); }
void hidden(void *window) { of(0x6b0990, window); }
void *child(void *window, uint32_t at) { return in<void *>(window, at); }

enum : uint32_t { TEXTS = 0x1303cfc };
struct Picture : Found {   // one of the game's pictures by its name
    explicit Picture(uint32_t name) { tell(0x41cb90, this, words(name), (uint32_t)TEXTS, 1u); }
};
struct Row { Row *next, *before; void *its; };
enum : uint32_t { ROWS_ROOM = 0x154 };
void rows_room(uint8_t *list, float top, float right) {   // how far a list may be moved
    const Rect all = {0, top, right, 0};
    tell(0xbe7450, list + ROWS_ROOM, &all);
    of(0x6a3e90, list);
}

// ---- a camera ----
enum Camera : uint32_t { CAMERA_TURN = 0x120, CAMERA_TIMES = 0x150, CAMERA_PLACE = 0x160, CAMERA_CHANGED = 0x1a4, CAMERA_HAS_MORE = 0x1a7 };
void camera_changed(uint8_t *camera) { in<uint16_t>(camera, CAMERA_CHANGED) |= camera[CAMERA_HAS_MORE] ? 3 : 2; }
void camera_put(uint8_t *camera, const Bits &place) {
    in<Bits>(camera, CAMERA_PLACE) = place;
    camera_changed(camera);
}
void camera_turned(uint8_t *camera, const Turn &turn) {
    for (uint32_t r = 0; r < 3; r++) in<Bits>(camera, CAMERA_TURN + r * 0x10) = *(const Bits *)turn.rows[r];
    in<int32_t>(camera, CAMERA_TIMES) = turn.times;
    camera_changed(camera);
}

// ---- what there is one of ----
template <class... A> void *made_new(uint32_t size, uint32_t maker, A... a) {   // (none when there is no memory)
    void *const room = memory(size);
    return room ? tell<void *>(maker, room, a...) : nullptr;
}
void *writer_there() {   // (it keeps itself)
    if (!at(WRITER))
        if (void *const room = memory(0x38)) of(0x699ea0, room);
    return at<void *>(WRITER);
}
uint8_t *land_there() {   // ninety squares each way, when it was not made before
    enum : uint32_t { SQUARES = 90 };
    if (!at(LAND)) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        made_known(at<void *>(LAND));
        tell(0x8d41b0, at<void *>(LAND), (uint32_t)SQUARES, (uint32_t)SQUARES);
    }
    uint8_t *const land = at<uint8_t *>(LAND);
    made_known(land);
    return land;
}
enum Grid : uint32_t { ITS_GRID = 0x54, ACROSS = 4, ALONG = 5, LEFT = 0xc, FRONT = 0x10, WIDE = 0x14, DEEP = 0x18 };
uint8_t *grid_there() { return in<uint8_t *>(land_there(), ITS_GRID); }
uint8_t *grid_known() {
    void *const land = called<void *>(0x40a090);
    made_known(land);
    return in<uint8_t *>(land, ITS_GRID);
}
uint8_t *times() {
    uint8_t *const its = at<uint8_t *>(TIMES_TABLE);
    return its ? its : called<uint8_t *>(0x444090);
}
uint8_t *camera_now() {   // the show's, its own one when there is no other
    enum : uint32_t { SHOW_CAMERA = 0x48, OWN_CAMERA = 0x200 };
    uint8_t *const show = at(SHOWS) ? at<uint8_t *>(SHOWS) : called<uint8_t *>(0xa63450);
    uint8_t *const camera = in<uint8_t *>(show, SHOW_CAMERA);
    return camera ? camera : show + OWN_CAMERA;
}
void *looker() {
    if (!at(LOOKER)) {
        void *const room = memory(0x24);
        void *const made = room ? of<void *>(0x48a400, room) : nullptr;
        at<void *>(LOOKER) = made;
    }
    return at<void *>(LOOKER);
}
Exact luck() { return called<Exact>(0x475180); }
int32_t any() { return called<int32_t>(0x4751e0); }
void refers_to(void *reference, void *object) {
    forget((uint8_t *)reference);
    refer((uint8_t *)reference, of<uint8_t *>(0x805700, object));
}

// ---- numbers ----
Exact sine(Exact v) { __asm__("fsin" : "+t"(v)); return v; }
Exact cosine(Exact v) { __asm__("fcos" : "+t"(v)); return v; }
Exact turned_from(Exact y, Exact x) {   // which way (x, y) is
    Exact angle;
    __asm__("fpatan" : "=t"(angle) : "0"(x), "u"(y) : "st(1)");
    return angle;
}
Exact e_to(Exact power) {
    Exact its;
    __asm__("fldl2e; fmulp; fld %%st(0); frndint; fxch; fsub %%st(1), %%st; f2xm1; fld1; faddp; fscale; fstp %%st(1)" : "=t"(its) : "0"(power) : "st(1)", "st(2)");
    return its;
}
Exact raised(Exact value, Exact power) {   // (by the game's library)
    Exact given;
    uint32_t function = 0xddd040;
    __asm__ volatile("call *%1" : "=t"(given), "+a"(function) : "0"(power), "u"(value) : "st(1)", "ecx", "edx", "memory", "cc");
    return given;
}
}   // namespace
