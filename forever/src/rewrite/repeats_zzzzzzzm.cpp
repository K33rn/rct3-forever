// Whether a thing stands on a square, two signs drawn beside a thing, a guest's own step through time, a camera that rides along
// (tested by tools/equiv/tests/repeats_zzzzzzzm.inc).
#include "drawn_alike.h"
#include "exact_math.h"
#include "in_place_call.h"
#include "libraries.h"
#include "made_and_ended.h"
#include "referred.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzzm;

void set_text(Block &to, const Block &what) {
    if (what == to) return;
    let_go(to);
    to = what;
    to->holders++;
}

// ---- 0xb3c420 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool __thiscall stands_on_square(uint8_t *self, int32_t column, int32_t row) {   // by the squares that its corners reach
    g_repeats_zzzzzzzm++;
    enum : uint32_t { ITS = 0x5c, WHAT = 0x13d0168, SHAPE = 0xe4, SHAPE_WIDE = 8, SHAPE_DEEP = 0x10, POSE = 0x50 };
    uint8_t *const grid = grid_known();
    const auto its = [self] { return reference(self, ITS).its<WHAT>(); };
    void *const shape = in<void *>(its(), SHAPE);
    const float wide = in<float>(shape, SHAPE_WIDE), deep = in<float>(shape, SHAPE_DEEP);
    const float right = kept((Exact)wide * 0.5f), back = kept((Exact)deep * 0.5f), left = kept((Exact)wide * -0.5f), front = kept((Exact)deep * -0.5f);
    struct Spot { float x, z; };
    const auto corner = [&](float x, float z) {
        const Matrix &pose = in<Matrix>(its(), POSE);
        const auto along = [&](uint32_t i) { return kept((((Exact)z * pose[8 + i] + (Exact)x * pose[i]) + (Exact)pose[4 + i] * 0.0f) + pose[12 + i]); };
        return Spot{along(0), along(2)};
    };
    const Spot first = corner(right, back);
    const Spot others[] = {corner(left, back), corner(left, front), corner(right, back)};   // (the last is the first once more; the fourth corner isn't looked at)
    Spot least = first, most = first;
    for (const Spot &one : others) {
        if (least.z > one.z) least.z = one.z;
        if (least.x > one.x) least.x = one.x;
        if (!(most.z >= one.z)) most.z = one.z;
        if (!(most.x >= one.x)) most.x = one.x;
    }
    struct Square { uint8_t column, row; } from, to;
    tell(0x8bcc90, grid, least.x, least.z, &from.column, &from.row);
    tell(0x8bcc90, grid, most.x, most.z, &to.column, &to.row);
    return from.column <= column && to.column >= column && from.row <= row && to.row >= row;
}

// ---- 0x999310 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Seen { Place is; uint32_t colour; float u, v; };   // a corner of what is drawn
Place crossed(const Exact (&a)[3], const Exact (&b)[3]) { return {kept(a[1] * b[2] - a[2] * b[1]), kept(a[2] * b[0] - b[2] * a[0]), kept(b[1] * a[0] - a[1] * b[0])}; }
Exact arccosine(Exact v) {   // (by the game's library)
    uint32_t function = 0xddebc0;
    __asm__ volatile("call *%1" : "+t"(v), "+a"(function) : : "ecx", "edx", "memory", "cc");
    return v;
}
void __fastcall signs_drawn(uint8_t *self) {   // one along the way up from it, one that turns as that way slants
    g_repeats_zzzzzzzm++;
    enum : uint32_t { OF = 0x1bc, HOW = 0x224, WHERE = 0x1cc, PICTURE = 0x208, DRAWER = 0x1106c60, COLOUR = 0x10f0d38, OTHER_COLOUR = 0x10f0d3c, POSED = 0x82ddb0, BEGINS = 0x445270, DRAWN = 0x445d40, ENDS = 0x445750, SPUN = 0xc21230 };
    enum : uint32_t { SHOWN = 1 };
    const float LARGER = 1.10000002f;
    uint8_t *const handle = in<uint8_t *>(self, OF), *const thing = in<uint8_t *>(handle, 0xc);
    uint8_t *const its = thing ? part_in(thing, ATTRACTION) : nullptr;
    if (!its || in(self, HOW) != SHOWN) return;
    Matrix far_end, near_end;
    tell(POSED, its, &far_end, in(self, WHERE), 1u);
    const Place from = far_end.place(), above = far_end.row(1);
    const Place top = {kept((Exact)above.x + from.x), kept((Exact)above.y + from.y), kept((Exact)above.z + from.z)};
    tell(POSED, its, &near_end, in(self, WHERE), 0u);
    const Place &up = near_end.row(1);
    const Exact dz = (Exact)top.z - from.z;
    const float dx = kept((Exact)top.x - from.x), dy = kept((Exact)top.y - from.y);
    const Place side = crossed({dx, dy, dz}, {(Exact)up.x * 1.20000005f, (Exact)up.y * 1.20000005f, (Exact)up.z * 1.20000005f});
    const Exact ahead_x = (Exact)side.y * up.z - (Exact)side.z * up.y, ahead_y = (Exact)side.z * up.x - (Exact)up.z * side.x;
    const float ahead_z = kept((Exact)up.y * side.x - (Exact)side.y * up.x);
    const Place ahead = {kept(ahead_x + ahead_x), kept(ahead_y + ahead_y), kept((Exact)ahead_z + ahead_z)};
    void *const drawer = at<void *>(DRAWER);
    of(BEGINS, drawer);
    {
        const uint32_t colour = at(COLOUR);
        const Exact right = (Exact)side.x + top.x, left = (Exact)top.x - side.x;
        const float right_y = kept((Exact)side.y + top.y), right_z = kept((Exact)side.z + top.z), left_y = kept((Exact)top.y - side.y), left_z = kept((Exact)top.z - side.z);
        const Seen one = {{kept(right), right_y, right_z}, colour, 0, 1}, other = {{kept(left), left_y, left_z}, colour, 1, 1};
        const Seen past_other = {{kept(left + ahead.x), kept((Exact)left_y + ahead.y), kept((Exact)left_z + ahead.z)}, colour, 1, 0};
        const Seen past_one = {{kept(right + ahead.x), kept((Exact)right_y + ahead.y), kept((Exact)right_z + ahead.z)}, colour, 0, 0};
        tell(DRAWN, drawer, &one, &past_one, &other, &past_other, in(self, PICTURE));
    }
    // straight out from the slant, level with the ground
    const Exact slant_x = dx, slant_z = kept(dz), none_y = (Exact)dy * 0.0f;
    const float flat_x = kept(none_y - slant_z), flat_z = kept(slant_x - kept(none_y));
    const Exact flat_y = slant_z * 0.0f - slant_x * 0.0f, y_gone = flat_y * 0.0f;
    Exact out_x = y_gone - flat_z, out_y = (Exact)flat_z * 0.0f - (Exact)flat_x * 0.0f, out_z = (Exact)flat_x - kept(y_gone);
    const Exact length = root((out_z * out_z + out_y * out_y) + out_x * out_x);
    float tall_z = 1;
    if (length != 0) {
        const Exact once = 1.0f / length;
        out_x *= once, out_y *= once, tall_z = kept(out_z * once);
    }
    const float out = kept(out_x * LARGER);
    const Exact beside_y = out_y * LARGER, beside_z = (Exact)tall_z * LARGER;
    const Place beside = {kept((Exact)from.x - out), kept((Exact)from.y - beside_y), kept((Exact)from.z - beside_z)};
    const float over = kept((Exact)from.y + LARGER);
    const Exact slants = root((slant_z * slant_z + (Exact)dy * dy) + slant_x * slant_x);
    float upright = dy;
    if (slants != 0) upright = kept(1.0f / slants * upright);
    const float angle = kept(arccosine(upright) - 1.57079601f);
    const uint32_t colour = at(OTHER_COLOUR);
    struct Spot { float u, v; };
    const auto spun = [angle](float u, float v) {
        Spot where = {u, v};
        const Spot &its = *tell<const Spot *>(SPUN, &where, angle);
        return Spot{kept((Exact)its.u + 0.5f), kept((Exact)its.v + 0.5f)};
    };
    const Spot high = spun(0.5f, 0), high_beside = spun(0.5f, 0.5f), low_beside = spun(0, 0.5f);
    const Seen middle = {from, colour, 0.5f, 0.5f}, above_it = {{from.x, over, from.z}, colour, high.u, high.v};
    const Seen above_beside = {{beside.x, over, beside.z}, colour, high_beside.u, high_beside.v}, at_side = {beside, colour, low_beside.u, low_beside.v};
    tell(DRAWN, drawer, &middle, &at_side, &above_it, &above_beside, in(self, PICTURE));
    of(ENDS, drawer);
}

// ---- 0x7d47d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Guest : uint32_t {
    POSE = 0x50, STANDS = 0x80, MOTION = 0xb8, MOTION_AT = 0xbc, LOOK = 0xc8, FASTER = 0x114, RESTS = 0x11c, IS_CHILD = 0x120, IS_MAN = 0x121, DOES = 0x190, DOES_HOW = 0x194, SHADOW = 0x1a8,
    THINKS_IN = 0x1dc, IS_MOVED = 0x1e0, FIDGETS_IN = 0x1e4, FIDGETS = 0x1e8, IS_NAMED = 0x29e, NAMED = 0x2a0, IS_TRACKED = 0x30c, HOLDING = 0x37c, WAS_SEEN = 0x398
};
enum Motion : int32_t { IS_SICK = 0x2a, SLOW = 0x32, ALSO_SLOW = 0x1a };
enum Doing : int32_t { LEAVES = 6, WAITS = 7, RIDES = 8, GOES_BY_ITSELF = 0x103 };
void called_so(uint8_t *self, bool is_first) {   // its name, kept beside it
    enum : uint32_t { NAME_OF = 0x7c9c60, NAME_CHANGED = 0x6206f0 };
    Block &kept_name = in<Block>(self, NAMED);
    Text name;
    const Block *const its = tell<const Block *>(NAME_OF, self, &name.block);
    if (is_first) {
        set_text(kept_name, *its);
    } else if (tell<int32_t>(0xbce970, &name.block, &kept_name)) {
        set_text(kept_name, name.block);
        of(NAME_CHANGED, self);
    }
}
void lets_go_of_it(uint8_t *self) {   // what it has in its hands
    enum : uint32_t { HELD = 0x13417cc, DROPPED = 0x9d5970 };
    Reference &holding = reference(self, HOLDING);
    if (!holding.its<HELD>()) return;
    of(DROPPED, holding.its<HELD>());
    holding.let_go();
}
void is_sick(uint8_t *self) {
    enum : uint32_t { SPILT = 0x79d200, CHILD = 0x12f96f8, CHILD_TOO = 0x12fc9f4, MAN = 0x12fae60, MAN_TOO = 0x12ffc98, WOMAN = 0x12ff4d4, WOMAN_TOO = 0x12feafc, SOUND = 0x47d160, VOMIT = 0xf72100 };
    enum : uint32_t { VOICE = 0xc, PLAYS = 0x10, IS_READY = 0x11, IS_LATE = 0x12, IS_OWN = 0x13, WAITED = 0x18, LASTS = 0x1c, SINCE = 0x30, CALLED = 0x44, VOICE_AT = 0x50, VOICE_NEAR = 0x80, VOICE_FAR = 0x84 };
    const Matrix &pose = in<Matrix>(self, POSE);
    Turn turn = UNTURNED;
    for (uint32_t i = 0; i < 3; i++) memcpy(turn.rows[i], &pose.row(i), sizeof(Place));
    turn.square(turn.rows[2], turn.rows[1]);
    turn.times = 0;
    const Place &ahead = pose.row(2), &stands = pose.place();
    const Place half = {kept((Exact)ahead.x * 0.5f), kept((Exact)ahead.y * 0.5f), kept((Exact)ahead.z * 0.5f)};
    const Place before_it = {kept((Exact)stands.x + half.x), kept((Exact)stands.y + half.y), kept((Exact)stands.z + half.z)};
    ((void(__fastcall *)(uint32_t, const Place *, const Turn *))SPILT)(0, &before_it, &turn);
    lets_go_of_it(self);
    const auto heard = [self](uint32_t one, uint32_t other) -> uint8_t * {
        void *const room = memory(0x64);
        if (!room) return nullptr;
        const uint32_t which = luck() < 0.5f ? at(one) : at(other);
        const Place where = in<Place>(self, STANDS), still = {0, 0, 0};
        return tell<uint8_t *>(SOUND, room, 0u, 0u, which, &where, &still, 0u);
    };
    uint8_t *const sound = !in<uint8_t>(self, IS_CHILD) ? heard(CHILD, CHILD_TOO) : in<uint8_t>(self, IS_MAN) == 1 ? heard(MAN, MAN_TOO) : heard(WOMAN, WOMAN_TOO);
    {
        void *const room = memory(0x10);
        const Text name(room ? tell<Block>(0xbcf850, room, words(VOMIT)) : nullptr);
        set_text(in<Block>(sound, CALLED), name.block);
    }
    const auto voice = [sound] { return in<uint8_t *>(sound, VOICE); };
    sound[IS_OWN] = 1;
    sound[PLAYS] = 1;
    if (!in(sound, WAITED)) sound[IS_LATE] = 1;
    else if (!sound[IS_READY]) {
        tell(0xce4770, voice(), voice() + VOICE_AT);
        sound[IS_READY] = 1;
        in(sound, SINCE) = 0;
    }
    in<float>(voice(), VOICE_NEAR) = 3;
    in<float>(voice(), VOICE_FAR) = 120;
    in<float>(sound, LASTS) = 140;
}
void *people_there() {
    if (!at(PEOPLE))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    return at<void *>(PEOPLE);
}
void seen_sick(uint8_t *self) {   // by those around it
    enum : uint32_t { WHO_SEES = 0xf71ca4 };
    struct Told { uint32_t table, all[0x40]; int32_t many; void *who; } told;
    static_assert(offsetof(Told, many) == 0x104);
    told.many = 0, told.table = WHO_SEES, told.who = self;
    const Place &stands = in<Place>(self, STANDS);
    const float AROUND = 8, OVER = 4;
    const Place most = {kept((Exact)stands.x + AROUND), kept((Exact)stands.y + OVER), kept((Exact)stands.z + AROUND)}, least = {kept((Exact)stands.x - AROUND), kept((Exact)stands.y - OVER), kept((Exact)stands.z - AROUND)};
    tell(0x7bb4d0, people_there(), &least, &most, &told);
}
void moves_on(uint8_t *self) {   // through the motion it makes, and to the next when that is over
    enum : uint32_t { LASTS = 0xfc35d8, NEXT = 0xfc3ca8 };
    const int32_t motion = in<int32_t>(self, MOTION);
    const float now = in<float>(self, MOTION_AT);
    const Exact times = motion == SLOW || motion == ALSO_SLOW ? 4.0f : 1.0f;
    if ((Exact)now >= at<const float[]>(LASTS)[motion] * times) {
        if (motion == IS_SICK) is_sick(self);
        const int32_t next = at<const int32_t[]>(NEXT)[in<int32_t>(self, MOTION)];
        if (next >= 0) {
            in<int32_t>(self, MOTION) = next;
            in(self, MOTION_AT) = 0;
        } else in<uint8_t>(self, IS_MOVED) = 0;
    } else if (motion == IS_SICK && !in<uint8_t>(self, WAS_SEEN) && now >= 1.0) {
        in<uint8_t>(self, WAS_SEEN) = 1;
        seen_sick(self);
    }
}
bool time_goes_on(uint8_t *self, float seconds) {   // false when it is no more
    enum : uint32_t { THINKS = 0xbc, GOES_ON = 0x9c };
    const bool is_moved = in<uint8_t>(self, IS_MOVED);
    in<float>(self, MOTION_AT) = kept((Exact)seconds * in<float>(self, FASTER) + in<float>(self, MOTION_AT));
    if (is_moved) {
        moves_on(self);
        if (in<uint8_t>(self, IS_MOVED)) return true;
    }
    const Exact left = (Exact)in<float>(self, THINKS_IN) - seconds;
    in<float>(self, THINKS_IN) = kept(left);
    if (left <= 0) {
        in<float>(self, THINKS_IN) = kept(left + 4.0f);
        if (in<int32_t>(self, MOTION) != IS_SICK) lets_go_of_it(self);
        ask(self, THINKS);
        of(0x7c7280, self);
    }
    if (in<uint8_t>(self, IS_MOVED)) return true;
    if (in(self, IS_TRACKED)) {
        enum : int32_t { ON_THE_WAY = 3 };
        const int32_t does = in<int32_t>(self, DOES);
        if (!(does == GOES_BY_ITSELF && in<int32_t>(self, DOES_HOW) == ON_THE_WAY) && does != WAITS) of(0x7ce720, self);
    }
    ask(self, GOES_ON, seconds);
    if (in<int32_t>(self, DOES) == LEAVES) {
        ask(self, 0, 1u);
        return false;
    }
    if (in<uint8_t>(self, IS_MOVED) || !(in<float>(self, FIDGETS_IN) > 0)) return true;
    const int32_t fidgets = in<int32_t>(self, FIDGETS);
    if (in<int32_t>(self, MOTION) != fidgets && in<int32_t>(self, MOTION) != in<int32_t>(self, RESTS)) return true;
    const Exact still_to_go = (Exact)in<float>(self, FIDGETS_IN) - seconds;
    in<float>(self, FIDGETS_IN) = kept(still_to_go);
    if (still_to_go <= 0) in(self, MOTION) = in(self, RESTS);
    else if (fidgets >= 0) in<int32_t>(self, MOTION) = fidgets;
    return true;
}
float shadow_dark(const Place &stands) {   // less the further off the camera is
    enum : uint32_t { CAMERA_AT = 0x1307ef0, HOW_FAR = 0x1307ee4, ALL_AS_FAR = 0x10efc80 };
    if (!(at<float>(HOW_FAR) > 0)) return 1;
    Exact away = at<float>(ALL_AS_FAR);
    if (away < 0) {
        const Place &camera = at<Place>(CAMERA_AT);
        const Exact z = (Exact)stands.z - camera.z, y = (Exact)stands.y - camera.y, x = (Exact)stands.x - camera.x;
        away = root((x * x + y * y) + z * z);
    }
    away *= at<float>(HOW_FAR);
    const Exact square = away * away;
    float dark = kept(1.0f - square * square);
    if (!(dark >= 0)) dark = 0;
    return dark > 1 ? 1.0f : dark;
}
void __thiscall guest_goes_on(uint8_t *self, float seconds) {
    g_repeats_zzzzzzzm++;
    enum : uint32_t { ALSO_GOES_ON = 0xa0, MOVED_TO = 0x7b6760, SHADOWS = 0x8ea330, SHADOW_GONE = 0x8eb6c0, SHADOW_LIKE = 0x8ea090, SHADOW_MADE = 0x8eb0f0, SHADOW_SHOWN = 0x8e8460, SHADOW_MOVED = 0x8e8140, SHADOW_DARK = 0x8e81e0, MODELS = 0x425920, PLACED_IN = 0x78, BLOB = 0xf720ec, TEXTURES = 0x130bb48 };
    enum : int32_t { RIDES_LAST = 0xb };
    if (in<uint8_t>(self, IS_NAMED)) called_so(self, true);
    if (seconds > 0 && !time_goes_on(self, seconds)) return;
    ask(self, ALSO_GOES_ON, seconds);
    const Place stands = in<Place>(self, STANDS);
    const auto box = [&stands](float aside, float below, float over, Place (&to)[2]) {
        to[0] = {kept((Exact)stands.x - aside), below ? kept((Exact)stands.y - below) : stands.y, kept((Exact)stands.z - aside)};
        to[1] = {kept((Exact)stands.x + aside), kept((Exact)stands.y + over), kept((Exact)stands.z + aside)};
    };
    Place around[2], small[2];
    if (in<int32_t>(self, DOES) == RIDES) box(2, 2.5f, 2.5f, around);
    else box(0.5f, 0, 2.5f, around);
    tell(MOVED_TO, people_there(), self, &around[0], &around[1]);
    box(0.349999994f, 0, 1.5f, small);
    void *const shadows = called<void *>(SHADOWS);
    int32_t &shadow = in<int32_t>(self, SHADOW);
    if (in<int32_t>(self, DOES) == RIDES && in<int32_t>(self, DOES_HOW) >= 0 && in<int32_t>(self, DOES_HOW) <= RIDES_LAST) {
        if (shadow >= 0) {
            tell(SHADOW_GONE, shadows, shadow);
            shadow = -1;
        }
    } else {
        if (shadow < 0) {
            Found blob;
            tell(0x403f30, &blob, words(BLOB), (uint32_t)TEXTURES, 1u);
            uint8_t *const like = tell<uint8_t *>(SHADOW_LIKE, shadows, blob.its);
            const int32_t made = tell<int32_t>(SHADOW_MADE, shadows, &small[0], &small[1], like ? like + 4 : nullptr, 1u, 1u, in(self, LOOK), 1u);
            shadow = made;
            tell(SHADOW_SHOWN, shadows, made, 1u);
        } else tell(SHADOW_MOVED, shadows, shadow, &small[0], &small[1]);
        const float dark = shadow_dark(stands);
        tell(SHADOW_DARK, shadows, shadow, dark);
    }
    tell(0x9fb360, in<void *>(called<void *>(MODELS), PLACED_IN), in(self, LOOK), &small[0], &small[1]);
    if (in<uint8_t>(self, IS_NAMED)) called_so(self, false);
}

// ---- 0x4dfe40 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Rider : uint32_t {   // (of a camera's maker, from its second part on)
    TO_LOOK = 8, LOOKS_WITH = 0x20, IS_TURNED = 0x24, UP_DOWN = 0x28, ASIDE = 0x2c, FAR_BEHIND = 0x30, ON = 0x3c, RIDDEN = 0x12f4b54, CAMERA = 0x5c, WENT = 0x21c, WAS_AT = 0x22c, PUSHED = 0x23c, KNOWS = 0x24c, UNUSED = 0x250, SITS_AT = 0x254,
    OTHER_SIDE = 0x258
};
Exact length_of(Exact x, Exact y, Exact z) { return root((z * z + y * y) + x * x); }
struct Ride {
    uint8_t *self;
    Turn turn;
    Place at, went, pushed;   // (where the camera is; how fast it goes; what it is pushed by)
};
void turned_by_hand(Ride &ride) {   // aside, then up or down about what was its way up
    const float tilt = in<float>(ride.self, UP_DOWN);
    const Place up = ride.turn.row(1);
    tell(0xbedd30, &ride.turn, kept(-(Exact)in<float>(ride.self, ASIDE)));
    ride.turn.counted();
    const Exact share = tilt / (root(((Exact)up.z * up.z + (Exact)up.y * up.y) + (Exact)up.x * up.x) + 1.17549435e-38f);
    const Exact about_z = (Exact)up.z * share;
    ride.pushed = {kept((Exact)up.x * share), kept((Exact)up.y * share), up.z};
    const Exact angle = root((about_z * about_z + (Exact)ride.pushed.y * ride.pushed.y) + (Exact)ride.pushed.x * ride.pushed.x);
    const float much = kept(angle);
    if (angle > 9.99999968e-21f) {
        const Exact once = 1.0f / (Exact)much;
        ride.went = {kept((Exact)ride.pushed.x * once), kept((Exact)ride.pushed.y * once), kept(about_z * once)};
        const float up_down = kept(sine(much)), along = kept(cosine(much));
        for (auto &row : ride.turn.rows) tell(0xbfb1c0, row, &ride.went, up_down, along);
    }
    ride.turn.counted();
}
void from_behind(Ride &ride, const Place &there) {   // not under the ground
    const Exact far_off = (Exact)in<float>(ride.self, FAR_BEHIND) * in<float>(ride.self, FAR_BEHIND);
    const Place &ahead = ride.turn.row(2);
    const Exact x = (Exact)ahead.x * far_off * 0.75f;
    ride.went.y = kept((Exact)ahead.y * far_off), ride.went.z = kept((Exact)ahead.z * far_off);
    const Exact y = (Exact)ride.went.y * 0.75f;
    const float z = kept((Exact)ride.went.z * 0.75f);
    ride.at = {kept((Exact)there.x - x), kept((Exact)there.y - y), kept((Exact)there.z - z)};
    enum : uint32_t { GROUND = 0x7c };
    const Exact ground = tell<Exact>(0x8f6760, in<void *>(called<void *>(0x40a090), GROUND), ride.at.x, ride.at.z, 0u) + 0.5f;
    if (!(ride.at.y < ground)) return;
    ride.at.y = kept(ground);
    ride.went = {kept((Exact)there.x - ride.at.x), kept((Exact)there.y - ride.at.y), kept((Exact)there.z - ride.at.z)};
    ride.turn.square(&ride.went, ride.turn.rows[1]);
    ride.turn.times = 0;
}
void shaken(Ride &ride, const Place &there, float seconds) {   // the faster it goes the more
    const float QUIET = 20;
    const Place &was = in<Place>(ride.self, WAS_AT);
    const Exact dx = (Exact)was.x - there.x, dy = (Exact)was.y - there.y, dz = (Exact)was.z - there.z;
    const Exact fast = root((dx * dx + dz * dz) + dy * dy) / seconds;
    const Place &right = ride.turn.row(0), &up = ride.turn.row(1), &ahead = ride.turn.row(2);
    ride.went = {kept((Exact)ahead.x * fast), kept((Exact)ahead.y * fast), kept((Exact)ahead.z * fast)};
    if (!(fast > QUIET)) return;
    const float over = kept(fast - QUIET);
    const auto by_chance = [] { const Exact its = luck(); return its + its - 1.0f; };
    const float aside = kept(by_chance());
    const Exact upward = by_chance();
    const Exact aside_x = (Exact)right.x * aside;
    const float aside_y = kept((Exact)right.y * aside), aside_z = kept((Exact)right.z * aside);
    ride.pushed.z = kept((Exact)up.z * upward);
    const Exact x = (Exact)up.x * upward + aside_x, z = (Exact)ride.pushed.z + aside_z;
    const float y = kept((Exact)kept((Exact)up.y * upward) + aside_y);
    ride.pushed.x = kept(x), ride.pushed.y = y;
    const Exact length = root((x * x + z * z) + (Exact)y * y);
    Exact way_z = 1;
    if (length != 0) {
        const Exact once = 1.0f / length;
        ride.pushed.x = kept(once * x), ride.pushed.y = kept((Exact)y * once), way_z = z * once;
    }
    const Exact much = over > 35.0f ? (Exact)0.0149999997f : (Exact)over * 0.000428571424f;
    ride.pushed.x = kept((Exact)ride.pushed.x * much), ride.pushed.y = kept((Exact)ride.pushed.y * much);
    way_z *= much;
    ride.at = {kept((Exact)there.x + ride.pushed.x), kept((Exact)ride.pushed.y + there.y), kept(way_z + there.z)};
}
void pressed(Ride &ride, float seconds, bool is_smooth) {   // away from where it is pushed to
    const Place &before = in<Place>(ride.self, WENT);
    const Exact dx = (Exact)ride.went.x - before.x, dy = (Exact)ride.went.y - before.y;
    const float dz = kept((Exact)ride.went.z - before.z);
    const Exact once = 1.0f / (Exact)seconds;
    const float per_second = kept(once), x = kept(once * dx);
    const Exact y = dy * per_second;
    const float z = kept((Exact)dz * per_second);
    ride.pushed = {x, kept(y), z};
    if (is_smooth) {   // (a part of it only, when enough is known)
        const float KEPT = 19, SHARE = 0.0500000007f;
        const Place &last = in<Place>(ride.self, PUSHED);
        const float last_z = kept((Exact)last.z * KEPT);
        const float all_x = kept((Exact)last.x * KEPT + x), all_y = kept((Exact)last.y * KEPT + y);
        ride.pushed = {kept((Exact)all_x * SHARE), kept((Exact)all_y * SHARE), kept(((Exact)last_z + z) * SHARE)};
    }
    const Place &push = ride.pushed;
    const Exact strong = root(((Exact)push.x * push.x + (Exact)push.z * push.z) + (Exact)push.y * push.y);
    const float strength = kept(strong);
    if (!(strong > 0)) return;
    Place back = {-push.x, -push.y, 0};
    Exact back_z = -(Exact)push.z;
    const Exact length = length_of(back.x, back.y, back_z);
    if (length != 0) {
        const Exact unit = 1.0f / length;
        back.x = kept((Exact)back.x * unit), back.y = kept((Exact)back.y * unit), back_z *= unit;
    } else back_z = 1;
    const Exact much = strength > 20.0f ? (Exact)0.0500000007f : (Exact)strength * 0.00249999994f;
    back.x = kept((Exact)back.x * much), back.y = kept((Exact)back.y * much), back_z *= much;
    ride.at = {kept((Exact)back.x + ride.at.x), kept((Exact)back.y + ride.at.y), kept(back_z + ride.at.z)};
}
void __thiscall ridden_with(uint8_t *self, const float *step) {
    g_repeats_zzzzzzzm++;
    enum : uint32_t { SECONDS = 3, VIEWS = 0x43c, VIEWS_AT = 8, ONE_SIDE = 0x37c, BACK_SIDE = 0x384, POSE_OF = 8, WHERE_NEXT = 0x12f4e4c };
    enum : int32_t { MOVED_ONCE = 1, MOVED_TWICE = 2, MOVED_OFTEN = 3, ALL_KNOWN = 4 };
    int32_t &knows = in<int32_t>(self, KNOWS);
    const auto its = [self] { return reference(self, ON).its<RIDDEN>(); };
    if (!its()) {   // it is gone: on to another, or no more
        if (!knows) return;
        ask(self + TO_LOOK, 0x20);
        if (void *const next = of<void *>(0x4ccf00, at<void *>(WHERE_NEXT))) {
            tell(0x4dfb10, self - 4, next, 1u);
            return;
        }
        deleted(in<void *>(self, LOOKS_WITH));
        deleted(self - 4);
        return;
    }
    const bool is_back = in(self, OTHER_SIDE) != 0;
    if (is_back) in(self, OTHER_SIDE) = 1;
    void *const views = in<uint8_t *>(its(), VIEWS) + VIEWS_AT;
    const uint32_t seat = in<const uint32_t *>(its(), is_back ? BACK_SIDE : ONE_SIDE)[in(self, SITS_AT)];
    Matrix room;
    const Matrix &pose = *ask<const Matrix *>(views, POSE_OF, &room, seat);
    const Place there = pose.place();
    Ride ride = {self, turn_in(pose), there, {0, 0, 0}, {0, 0, 0}};
    const bool is_behind = in<float>(self, FAR_BEHIND) > 0, is_turned = !is_behind && in<uint8_t>(self, IS_TURNED);
    const float seconds = step[SECONDS];
    if (is_behind) {
        turned_by_hand(ride);
        from_behind(ride, there);
    } else if (is_turned) turned_by_hand(ride);
    else if (seconds > 0) {
        if (knows >= MOVED_TWICE) shaken(ride, there, seconds);
        if (knows >= MOVED_OFTEN) pressed(ride, seconds, knows >= ALL_KNOWN);
    }
    camera_put(self + CAMERA, *(const Bits *)&ride.at);
    camera_turned(self + CAMERA, ride.turn);
    in(self, UNUSED) = 0;
    in<Place>(self, WAS_AT) = there;
    in<Place>(self, WENT) = ride.went;
    in<Place>(self, PUSHED) = ride.pushed;
    if (!is_turned && !is_behind && knows >= MOVED_ONCE && knows <= MOVED_OFTEN) knows++;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xb3c420[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xc4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZM::StandsOnSquare", 0xb3c420, first_0xb3c420, (&stands_on_square), &g_repeats_zzzzzzzm);
static const uint8_t first_0x999310[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x74, 0x01, 0x00, 0x00, 0x53, 0x8b};
REWRITE("RepeatsZZZZZZZM::SignsDrawn", 0x999310, first_0x999310, (&signs_drawn), &g_repeats_zzzzzzzm);
static const uint8_t first_0x7d47d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x80, 0x84, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZM::GuestGoesOn", 0x7d47d0, first_0x7d47d0, (&guest_goes_on), &g_repeats_zzzzzzzm);
static const uint8_t first_0x4dfe40[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0x44, 0x01, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZM::RiddenWith", 0x4dfe40, first_0x4dfe40, (&ridden_with), &g_repeats_zzzzzzzm);
