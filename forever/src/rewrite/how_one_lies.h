// How one lies by what one did: for repeats_zza.cpp and repeats_zzzzzzzzq.cpp.
#pragma once
#include "matrix_sums.h"
#include "repeats.h"

namespace {
struct Point { float x, y, z; };
struct Turned {   // three rows, and how often it has been used
    float rows[3][4];
    uint32_t uses;
};
struct Dropped {
    uint8_t unknown[0x50];
    Matrix4 stands;
    uint8_t unknown_two[0x28];
    int32_t doing;
    uint8_t unknown_three[0x64];
    uint8_t who, is_small;
};
static_assert(__builtin_offsetof(Dropped, doing) == 0xb8 && __builtin_offsetof(Dropped, who) == 0x120);
Matrix4 lies_when(const Dropped *self, int32_t doing) {
    enum Lies : uint8_t { ON_FACE, SITTING, LYING, STANDING };
    static constexpr uint8_t WAYS[45] = {ON_FACE,  STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, SITTING, STANDING,
                                         STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING,
                                         STANDING, STANDING, LYING,    LYING,    LYING,    STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, STANDING, LYING,    LYING,   LYING};
    const uint8_t who = self->who, is_small = self->is_small;
    const float size = who == 0 ? 0.45f : who == 1 ? (is_small ? 0.83f : 0.73f) : (is_small ? 1.02f : 1.06f);
    const Point &up = at<Point>(0x10f2ea0), &ahead = at<Point>(0x10f2eb0);
    Matrix4 lies = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
    const auto row_is = [&](int r, float x, float y, float z) { lies.m[r][0] = x, lies.m[r][1] = y, lies.m[r][2] = z; };
    const auto put_up = [&] { row_is(3, kept((Exact)size * up.x), kept((Exact)size * up.y), kept((Exact)size * up.z)); };
    const uint32_t did = doing - 0x112;
    switch (did < sizeof WAYS ? WAYS[did] : (uint8_t)STANDING) {
        case ON_FACE:
            row_is(1, ahead.x, ahead.y, ahead.z), row_is(2, -up.x, -up.y, -up.z);
            put_up();
            break;
        case SITTING:
            if (who == 0) row_is(3, 0, 1.5f, -0.1f);
            else if (who == 1 && !is_small) row_is(3, 0, 0.5f, -1);
            else {
                row_is(1, -up.x, -up.y, -up.z), row_is(2, -ahead.x, -ahead.y, -ahead.z);
                row_is(3, 0, is_small == 1 ? 1 : 0.5f, 1);
            }
            break;
        case LYING: {
            const Point &its = at<Point>(0x10f2e90), angles = {kept((Exact)its.x * 0.6f), kept((Exact)its.y * 0.6f), kept((Exact)its.z * 0.6f)};
            Turned round;
            tell(0xbee460, &round, &angles);
            for (int r = 0; r < 3; r++) row_is(r, round.rows[r][0], round.rows[r][1], round.rows[r][2]);
            put_up();
            break;
        }
        default: break;
    }
    return lies;
}
}   // namespace
