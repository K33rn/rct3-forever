// What is seen while a park loads, ground joined to what lies around it, steps from square to square (tested by tools/equiv/tests/repeats_zzzzzzzzf.inc).
#include "whereabouts.h"
#include "game_text.h"

namespace {

volatile long g_repeats_zzzzzzzzf;

// ---- 0x618340 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Spot2 { float x, y; };
void __thiscall loading_drawn(uint8_t *self) {   // a band across, the game's name over it, how far it has come, and what it is called, all as large as the screen has room for
    g_repeats_zzzzzzzzf++;
    enum : uint32_t { LOADS = 0xd4, NAME = 8, SO_FAR = 0x10, UNKNOWN38 = 0x38, PICTURES = 0x3c, IN_CHINESE = 0x60, IN_SIMPLE_CHINESE = 0x7c, IN_OTHERS = 0x44 };
    enum : uint32_t { SCREEN_LEFT = 0x7c, SCREEN_TOP = 0x80, SCREEN_RIGHT = 0x84, SCREEN_BOTTOM = 0x88, FILLED_WITH = 0x694e90, PICTURE_WHOLE = 0x6957f0, WRITTEN = 0x695220, COPIED = 0xbe7450 };
    enum : uint32_t { NAME_SIZE = 0x1302bd8, NAME_FONT = 0x13037e0, CALLED_SIZE = 0x1303914, CALLED_FONT = 0x1301cf8, IS_CALLED = 0x12ffee4 };
    const auto screen = [](uint32_t side) { return (Exact)in<float>(at<void *>(PAGE), side); };
    const auto screen_wide = [&] { return screen(SCREEN_RIGHT) - screen(SCREEN_LEFT); };
    const float wider = kept(1280.0f / screen_wide()), higher = kept(1024.0f / (screen(SCREEN_BOTTOM) - screen(SCREEN_TOP)));
    const float more = higher > wider ? wider : higher;
    const uint32_t light = 0xff56abe5, dark = 0xff2a79af, black = 0xff000000;
    const Exact as_is = (Exact)1.0f / more;
    const float scale = kept(as_is);
    const auto sized = [scale](Exact many) { return kept(below(kept(many * scale))); };   // in whole dots
    const Rect all = {0, 0, kept(screen_wide()), kept(screen(SCREEN_BOTTOM) - screen(SCREEN_TOP))};
    const Rect over = {0, 0, kept(screen_wide()), kept(below(kept(as_is * 535.0f)))}, line = {0, sized(540), kept(screen_wide()), sized(542)};
    void *const writer = writer_there();
    tell(FILLED_WITH, writer, &all, &dark);
    tell(FILLED_WITH, writer, &line, &light);
    tell(FILLED_WITH, writer, &over, &light);
    const auto loads = [self] { return in<uint8_t *>(self, LOADS); };
    void *const pictures = in<void *>(loads(), PICTURES);
    const auto is_in = [](const char *language) {
        Text now;
        TextBlock *const *const its = of<TextBlock *const *>(0x453630, &now.block);
        const Text name(wide_text(language));
        return tell<int32_t>(0xbce970, (void *)its, &name.block) == 0;
    };
    const void *const picture = in<const void *>(pictures, is_in("Chinese") ? IN_CHINESE : is_in("SChinese") ? IN_SIMPLE_CHINESE : IN_OTHERS);
    if (picture) {
        const float *const size = in<const float *>((void *)picture, 0xc) + 2;
        const Rect where = {sized(341), sized(452), sized((Exact)size[0] + 341.0f), sized((Exact)size[1] + 452.0f)};
        tell(PICTURE_WHOLE, writer_there(), &where, picture, 0u, 0u);
    }
    const Spot2 bar = {sized(300), 24}, bar_at = {sized(524), sized(460)};
    tell(0x617a00, self, in(loads(), SO_FAR), in(loads(), UNKNOWN38), 1u, &bar_at, &bar);
    const auto written = [&](const Rect &where, TextBlock *const &text, uint32_t font, float size) { tell(WRITTEN, writer, &where, &text, &black, font, size, size, 0u, 0u, 1u, 0u); };
    {
        const float size = at<float>(NAME_SIZE);
        char so_far[12];
        ((int(__cdecl *)(char *, const char *, ...))0xddcdb5)(so_far, " (%d%%)", whole((Exact)in<float>(loads(), SO_FAR) * 100.0f + 0.5f));
        const float middle = sized(491);
        const Rect where = {sized(530), kept((Exact)middle - size), sized(910), kept((Exact)middle + size)};
        const Text after(wide_text(so_far));
        Text both;
        written(where, *tell<TextBlock *const *>(0x403bb0, loads() + NAME, &both.block, &after.block), at(NAME_FONT), size);
    }
    const float size = at<float>(CALLED_SIZE), middle = sized(548);
    const Rect where = {sized(526), kept((Exact)middle - size), sized(1026), kept((Exact)middle + size)};
    Rect drawn;
    tell(COPIED, &drawn, &where);
    const Text name(wide_or_none(at<const uint16_t *>(IS_CALLED)));
    written(drawn, name.block, at(CALLED_FONT), size);
}

// ---- 0x8e0db0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Corners { float is[4]; };   // of a square: left and right in front, left and right at the back
struct Ground {
    uint8_t unknown000[0x194], left, front, right, back, unknown198[0x14];
    Corners *all;
    Corners &on(uint32_t x, uint32_t z) const { return all[(z - front) * (right - left + 1u) + (x - left)]; }
};
static_assert(offsetof(Ground, left) == 0x194 && offsetof(Ground, all) == 0x1ac);
// heights that nearly meet made the same
void joined_to(float &its, float with) {
    constexpr float NEARLY = 0.00100000005f;
    if (__builtin_fabsl((Exact)with - its) < NEARLY) its = with;
}
void __fastcall ground_joined(const Ground *self) {
    g_repeats_zzzzzzzzf++;
    enum : uint32_t { TILES = 0x24, LOWEST = 0x84, HIGHEST = 0x88 };
    struct Tile { Corners land; uint32_t unknown[2]; };
    uint8_t *const land = called<uint8_t *>(0x40a090);
    made_known(land);
    uint8_t *const grid = in<uint8_t *>(land, ITS_GRID);
    const auto tile = [grid](uint32_t x, uint32_t z) -> const Corners & { return in<const Tile *>(grid, TILES)[grid[ACROSS] * z + x].land; };
    const uint32_t left = self->left, right = self->right, front = self->front, back = self->back;
    for (uint32_t z = front; z < back; z++)
        for (uint32_t x = left;; x++) {
            const Corners &its = self->on(x, z);
            Corners &behind = self->on(x, z + 1);
            if (x < right) {
                Corners &beside = self->on(x + 1, z);
                joined_to(beside.is[0], its.is[1]);
                joined_to(beside.is[2], its.is[3]);
            }
            joined_to(behind.is[0], its.is[2]);
            joined_to(behind.is[1], its.is[3]);
            if (x >= right) break;
        }
    // and to the land around it
    const auto edge = [](Corners &its, uint32_t one, uint32_t other, const Corners &around, uint32_t its_one, uint32_t its_other) {
        joined_to(its.is[one], around.is[its_one]);
        joined_to(its.is[other], around.is[its_other]);
    };
    if (left)
        for (uint32_t z = front; z <= back; z++) edge(self->on(left, z), 0, 2, tile(left - 1, z), 1, 3);
    if (right < grid[ACROSS] - 1)
        for (uint32_t z = front; z <= back; z++) edge(self->on(right, z), 1, 3, tile(right + 1, z), 0, 2);
    if (front)
        for (uint32_t x = left; x <= right; x++) edge(self->on(x, front), 0, 1, tile(x, front - 1), 2, 3);
    if (back < grid[ALONG] - 1)
        for (uint32_t x = left; x <= right; x++) edge(self->on(x, back), 2, 3, tile(x, back + 1), 0, 1);
    const float lowest = in<float>(land, LOWEST), highest = in<float>(land, HIGHEST);
    for (uint32_t z = front; z <= back; z++)
        for (uint32_t x = left; x <= right; x++)
            for (float &height : self->on(x, z).is) {
                const float its = height < lowest ? lowest : height;
                height = its > highest ? highest : its;
            }
}

// ---- 0x493200 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct InTheWay {   // walls and the like on a square
    uint32_t words[0x10a];
    uint8_t sides, unknown[7];
    InTheWay(int32_t x, int32_t z) {
        const uint32_t kinds[] = {0x101c00c, 4}, none[] = {0, 0};
        tell(0x491730, this, kinds, none, x, z);
    }
    InTheWay(const InTheWay &) = delete;
    ~InTheWay() { of(0x4882d0, this); }
};
static_assert(offsetof(InTheWay, sides) == 0x428);
bool __stdcall can_step_to(int32_t x, int32_t z, int32_t to_x, int32_t to_z) {   // the next square: nothing between, and the ground goes on
    g_repeats_zzzzzzzzf++;
    uint8_t *const grid = grid_there();
    if (to_x == x && to_z == z) return true;
    const int32_t across = grid[ACROSS], along = grid[ALONG];
    if (x < 0 || z < 0 || x >= across || z >= along || to_x < 0 || to_z < 0 || to_x >= across || to_z >= along) return false;
    InTheWay way(x, z);
    constexpr float ABOVE = 6.5f, STEP = 0.100000001f;
    float low, high;
    tell(0x8bcf80, grid, x, z, &low, &high);
    const auto place_x = [grid](int32_t at) { return kept((Exact)at * in<float>(grid, WIDE) + in<float>(grid, LEFT)); };
    const auto place_z = [grid](int32_t at) { return kept((Exact)at * in<float>(grid, DEEP) + in<float>(grid, FRONT)); };
    const Place least = {place_x(x), low, place_z(z)}, most = {place_x(x + 1), kept((Exact)high + ABOVE), place_z(z + 1)};
    tell(0x48c5d0, looker(), &least, &most, &way);
    const auto does_go_on = [&](uint32_t corner, uint32_t its) {
        struct Corner { Place is; uint32_t w = NO_NUMBER; } own, other;
        tell(0x8c0100, grid, &own, x, z, corner);
        tell(0x8c0100, grid, &other, to_x, to_z, its);
        return !(__builtin_fabsl((Exact)own.is.y - other.is.y) > STEP);
    };
    // the corners that meet: both of an edge, or the one where squares touch
    static const struct { int8_t x, z; uint8_t wall, corner, its, second, its_second; } STEPS[] = {
        {-1, -1, 0x20, 0, 3, 0, 0}, {-1, 0, 8, 0, 1, 2, 3}, {-1, 1, 2, 2, 1, 0, 0}, {0, 1, 1, 2, 0, 3, 1}, {1, 1, 4, 3, 0, 0, 0}, {1, 0, 0x10, 3, 2, 1, 0}, {1, -1, 0x80, 1, 2, 0, 0}, {0, -1, 0x40, 1, 3, 0, 2}};
    for (const auto &step : STEPS) {
        if (to_x != x + step.x || to_z != z + step.z) continue;
        if (!does_go_on(step.corner, step.its) || way.sides & step.wall) return false;
        return (step.x && step.z) || does_go_on(step.second, step.its_second);
    }
    return true;
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x618340[] = {0x6a, 0xff, 0x68, 0xc1, 0xb4, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZZF::LoadingDrawn", 0x618340, first_0x618340, (&loading_drawn), &g_repeats_zzzzzzzzf);
static const uint8_t first_0x8e0db0[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x57, 0x8b, 0xf1, 0xe8, 0xd2, 0x92, 0xb2, 0xff};
REWRITE("RepeatsZZZZZZZZF::GroundJoined", 0x8e0db0, first_0x8e0db0, (&ground_joined), &g_repeats_zzzzzzzzf);
static const uint8_t first_0x493200[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x07, 0xf2, 0xe0, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZZF::CanStepTo", 0x493200, first_0x493200, (&can_step_to), &g_repeats_zzzzzzzzf);
