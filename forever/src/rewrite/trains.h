// What a train of a ride's is made of, for the functions that move it.
#pragma once
#include <stdint.h>

namespace {
// the interfaces of a car, of its ride and of a piece of track
constexpr uint32_t THE_CAR = 0x12f50d4, THE_RIDE = 0x12f5544, THE_PIECE = 0x12f5608;
struct Train {
    enum : uint32_t {
        RIDE = 0x48, STATE = 0x60, IN_STATE = 0x64, PLACE = 0x68, LENGTH = 0x6c, SPEED = 0x70, GAINS = 0x74, UNLIMITED = 0x78, STOPS = 0x7c, FRONT = 0x80, BACK = 0x9c, BACKWARDS = 0xb8, CARS = 0xc0,
        CAR_COUNT = 0xc4, STICKS = 0xc8, SLOWS = 0xcc, SETTINGS = 0x29c, SET_STATE = 0x34
    };
    enum State : uint32_t { RUNS = 0xd, STARTS = 0x12, LEAVES = 0x2d, WRECKED = 0x33 };
    static bool goes(uint32_t state) {   // (whether a train in that state is on the move)
        switch (state) {
        case 0x0a: case RUNS: case 0x0f: case 0x13: case 0x16: case 0x1e: case 0x22: case 0x24: case 0x28: case 0x2c: case LEAVES: case 0x34: case 0x37: case 0x3b: case 0x3d: case 0x45: case 0x46: return true;
        }
        return false;
    }
    static bool may_go(uint32_t state) { return goes(state) || (state >= 0x2e && state <= 0x31) || state == 0x44; }
};
}   // namespace
