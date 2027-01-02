// Specks in the air that bend what is seen through them, drawn each as a sheet that bulges (tested by tools/equiv/tests/repeats_zzzzzzzzze.inc).
#include "in_the_air.h"
#include "matrix_sums.h"
#include "squares_shown.h"

namespace {

volatile long g_repeats_zzzzzzzzze;

// ---- 0x952f50 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum : int32_t { POINTS = 5, SHEET = POINTS * POINTS, SHEET_NUMBERS = (POINTS - 1) * (POINTS - 1) * 6 };
struct BentCorner {
    float x, y, z;
    uint32_t colour;
    float u, v, screen_x, screen_y;
    enum : uint32_t { KIND = 0x2201, COLOUR = 0xff596366 };
};
struct SheetPoint { float across, up, bulges, one; };
struct Sheet {
    SheetPoint points[SHEET];
    Sheet() {
        SheetPoint *to = points;
        for (int32_t row = 0; row < POINTS; row++) {
            const float up = kept(0.5f - (Exact)row * 0.25f), squared = kept((Exact)up * up);
            for (int32_t column = 0; column < POINTS; column++) {
                const Exact across = (Exact)column * 0.25f - 0.5f;
                const float from_middle = kept(root(across * across + squared));
                *to++ = {kept(across), up, kept(raised((Exact)from_middle + from_middle, 2) * 6.0f - 0.75f), 1};
            }
        }
    }
};
// Which way a sheet lies: along one and up the other.
struct Lies { Place along, up; };
Exact length_of(const Place &v) { return root(squared<12>((Exact)v.x, (Exact)v.y, (Exact)v.z)); }
Lies facing(const Place &way) {   // whoever looks that way
    const float nothing = kept((Exact)way.y * 0.0f);
    Exact x = (Exact)way.z - nothing, z = (Exact)nothing - way.x;
    const float y = kept((Exact)way.x * 0.0f - (Exact)way.z * 0.0f), z_kept = kept(z);
    Exact up_x = z * way.y - (Exact)y * way.z, up_y = x * way.z - (Exact)z_kept * way.x;
    float up_z = kept((Exact)y * way.x - x * way.y);
    Exact y_long = y;
    const Exact length = root(squared<201>(x, (Exact)y, (Exact)z_kept));
    if (length == 0) z = 1;
    else {
        const Exact by = 1.0f / length;
        x = x * by, y_long = y_long * by, z = by * z_kept;
    }
    const Exact up_length = root(squared<201>(up_x, up_y, (Exact)up_z));
    if (up_length == 0) up_z = 1;
    else {
        const Exact by = 1.0f / up_length;
        up_x = up_x * by, up_y = up_y * by, up_z = kept(by * up_z);
    }
    return {{kept(x), kept(y_long), kept(z)}, {kept(up_x), kept(up_y), up_z}};
}
Lies lying(const Place &way) {   // flat, along that way
    const Exact length = length_of(way);
    Exact x = 0, y = 0, z = 1;
    if (length != 0) {
        const float by = kept(1.0f / length);
        x = (Exact)by * way.x, y = (Exact)by * way.y, z = (Exact)by * way.z;
    }
    const Exact nothing = y * 0.0f;
    const float nothing_kept = kept(nothing), up_x = kept(nothing - z), up_y = kept(z * 0.0f - x * 0.0f);
    const Exact up_z = x - nothing_kept;
    const float up_z_kept = kept(up_z);
    const Exact up_length = root((up_z * up_z_kept + (Exact)up_y * up_y) + (Exact)up_x * up_x);
    Place up = {0, 0, 1};
    if (up_length != 0) {
        const float by = kept(1.0f / up_length);
        up = {kept((Exact)by * up_x), kept((Exact)by * up_y), kept((Exact)by * up_z_kept)};
    }
    return {{kept(x), kept(y), kept(z)}, up};
}
struct Drawn {   // one speck's sheet
    const Speck &speck;
    const Matrix4 &seen;
    const Rectangle &picture;
    float wide, high;

    // a point of it, this far from the speck's place
    void corner(BentCorner &to, const Place &off, Exact x, Exact y, float z, float bulges, Exact across, float up) const {
        to.x = kept(x), to.y = kept(y), to.z = z, to.colour = BentCorner::COLOUR;
        to.u = kept(across * wide + picture.left), to.v = kept((0.5f - (Exact)up) * high + picture.top);
        // where what is behind it is on the screen: nearer the middle or farther off, as it bulges
        const Exact x_bent = (Exact)off.x * bulges + x, y_bent = (Exact)bulges * off.y + y, z_bent = (Exact)bulges * off.z + z;
        const auto seen_at = [&](int c) { return kept(((x_bent * seen.m[0][c] + z_bent * seen.m[2][c]) + y_bent * seen.m[1][c]) + seen.m[3][c]); };
        const Exact by = 1.0f / (Exact)seen_at(3);
        to.screen_x = kept((Exact)seen_at(0) * by * 0.5f + 0.5f), to.screen_y = kept(1.0f - ((Exact)seen_at(1) * by * 0.5f + 0.5f));
    }
};
BentCorner *turned_sheet(BentCorner *to, const Drawn &drawn, const Sheet &sheet, const Lies &lies) {
    const Speck &speck = drawn.speck;
    const Exact size = speck.size;
    const float cos = kept(cosine(speck.turn) * size);
    const Exact sin_long = sine(speck.turn) * size;
    const float sin = kept(sin_long), less_sin = kept(-sin_long);
    for (const SheetPoint &point : sheet.points) {
        const Exact up = (Exact)sin * point.across + (Exact)cos * point.up, along = (Exact)cos * point.across + (Exact)less_sin * point.up;
        const Exact x = lies.up.x * up + kept(lies.along.x * along), y = (Exact)kept(lies.along.y * along) + kept(up * lies.up.y);
        const float z = kept((Exact)kept(along * lies.along.z) + kept(up * lies.up.z));
        const Place off = {kept(x + x), kept(y + y), kept((Exact)z + z)};
        drawn.corner(*to++, off, (Exact)off.x + speck.at.its.x, (Exact)off.y + speck.at.its.y, kept((Exact)off.z + speck.at.its.z), point.bulges, (Exact)point.across + 0.5f, point.up);
    }
    return to;
}
BentCorner *stretched_sheet(BentCorner *to, const Drawn &drawn, const Sheet &sheet, const Lies &lies, const Place &look) {
    const Speck &speck = drawn.speck;
    const Place &way = speck.way.its;
    Place along = lies.along;
    Exact up_x = lies.up.x, up_y = lies.up.y, up_z = lies.up.z, fast;
    if (speck.lies_its_way) fast = length_of(way);
    else {   // across both the way it goes and the way one looks
        const Place across = {kept((Exact)way.z * look.y - (Exact)way.y * look.z), kept((Exact)look.z * way.x - (Exact)look.x * way.z), kept((Exact)way.y * look.x - (Exact)look.y * way.x)};
        float x = 0, y = 1;
        up_z = 0;
        if (across.x != 0 || across.y != 0 || across.z != 0) {
            const Exact length = root(squared<201>((Exact)across.x, (Exact)across.y, (Exact)across.z));
            x = across.x, y = across.y, up_z = 1;
            if (length != 0) {
                const Exact by = 1.0f / length;
                x = kept(across.x * by), y = kept(across.y * by), up_z = by * across.z;
            }
        }
        up_x = x, up_y = y;
        const Exact along_x = (Exact)y * look.z - up_z * look.y, along_y = up_z * look.x - (Exact)x * look.z, along_z = (Exact)x * look.y - (Exact)y * look.x;
        along = {kept(along_x), kept(along_y), kept(along_z)};
        fast = (along_z * way.z + along_y * way.y) + along_x * way.x;
    }
    const float longer = kept(fast * speck.stretches);
    const Exact size = speck.size;
    const Place up = {kept(up_x * size), kept(up_y * size), kept(up_z * size)};
    for (const SheetPoint &point : sheet.points) {
        const Exact at = speck.stretches < 0 ? (size + size - longer) * ((Exact)point.across - 0.5f) + size : (size + size + longer) * ((Exact)point.across + 0.5f) - size;
        const Exact high = point.up;
        const Place off = {kept(at * along.x + kept(up.x * high)), kept(at * along.y + kept(up.y * high)), kept((Exact)kept(at * along.z) + high * up.z)};
        drawn.corner(*to++, off, (Exact)off.x + speck.at.its.x, (Exact)off.y + speck.at.its.y, kept((Exact)off.z + speck.at.its.z), point.bulges, 0.5f - (Exact)point.across, point.up);
    }
    return to;
}
void put_in_order(Specks &specks, const Place &look) {   // the farthest first
    enum : uint32_t { EYE = 0x14002c0 };
    const Place eye = at<Place>(EYE);
    for (int32_t i = 0; i < specks.count; i++) {
        const Place &its = specks.all[i].at.its;
        specks.order[i] = {i, kept(summed<201>(((Exact)its.x - eye.x) * look.x, ((Exact)its.y - eye.y) * look.y, ((Exact)its.z - eye.z) * look.z))};
    }
    for (int32_t i = 1; i < specks.count; i++) {
        const Ordered its = specks.order[i];
        int32_t to = i;
        for (; to > 0 && specks.order[to - 1].deep < its.deep; to--) specks.order[to] = specks.order[to - 1];
        specks.order[to] = its;
    }
}
struct Behind {   // what the card is told when it bends what is behind
    uint8_t its[0x4c];
    // (the rest say nothing but what kind each is)
    Behind(void *const &wavers, void *const &picture, const Matrix &picture_moved) {
        uint8_t kind;
        tell(0x9506f0, this, &wavers, &picture, &picture_moved, &kind, &kind, &kind, &kind, &kind, &kind, &kind, &kind, &kind, &kind, &kind, &kind, &kind);
    }
};
void __fastcall specks_bending(InTheAir *self, uint32_t, Specks *specks, void *wavers, const Place *look, uint32_t) {
    g_repeats_zzzzzzzzze++;
    if (specks->is_ordered) put_in_order(*specks, *look);
    void *const screen = at<void *>(SCREEN);
    enum : uint32_t { SET = 0xa4, GIVEN = 0xb4, DRAWN_BY = 0xb0, VIEW = 1, PROJECTION = 2 };
    ask(screen, SET, 9u, 0xfu);
    const Matrix4 &view = *ask<const Matrix4 *>(at<void *>(SCREEN), GIVEN, (uint32_t)VIEW), &projection = *ask<const Matrix4 *>(at<void *>(SCREEN), GIVEN, (uint32_t)PROJECTION);
    static constexpr Orders4 ORDERS = {{"3210", "1032", "3210", "3120"}, {"3012", "0321", "3210", "3210"}, {"2103", "3210", "3210", "0321"}, {"3021", "1032", "3210", "3210"}};
    const Matrix4 seen = multiplied(view, projection, ORDERS);
    const Sheet sheet;
    const Lies to_who_looks = facing(*look);
    const int32_t count = specks->count;
    void *const corners = card_vertices((uint32_t)(count * SHEET), BentCorner::KIND);
    BentCorner *const first = card_opened<BentCorner>(corners, (uint32_t)(count * SHEET));
    if (first) {
        BentCorner *to = first;
        for (int32_t i = 0; i < specks->count; i++) {
            const Speck &speck = specks->all[specks->is_ordered ? specks->order[i].which : i];
            const Rectangle &picture = self->pictures[speck.kind];
            const Drawn drawn = {speck, seen, picture, kept((Exact)picture.right - picture.left), kept((Exact)picture.bottom - picture.top)};
            const Lies lies = speck.lies_its_way ? lying(speck.way.its) : to_who_looks;
            const bool is_as_it_is = speck.stretches > -9.99999997e-07f && speck.stretches < 9.99999997e-07f;
            to = is_as_it_is ? turned_sheet(to, drawn, sheet, lies) : stretched_sheet(to, drawn, sheet, lies, *look);
        }
        card_closed(corners);
    }
    void *const numbers = card_numbers((uint32_t)(count * SHEET_NUMBERS));
    uint16_t *const first_number = card_opened<uint16_t>(numbers, (uint32_t)(count * SHEET_NUMBERS));
    if (first_number) {
        uint16_t *to = first_number;
        static constexpr uint8_t TWO_TRIANGLES[] = {0, 1, POINTS, POINTS, 1, POINTS + 1};
        for (int32_t i = 0; i < specks->count; i++)
            for (int32_t row = 0; row < POINTS - 1; row++)
                for (int32_t column = 0; column < POINTS - 1; column++)
                    for (const uint8_t corner : TWO_TRIANGLES) *to++ = (uint16_t)(i * SHEET + row * POINTS + column + corner);
        card_closed(numbers);
    }
    if (first && first_number) {
        enum : uint32_t { GAME = 0x12f018c, WATER = 0xdc, PICTURE_OF = 0x4828b0 };
        Matrix moved = UNMOVED;
        moved.all[15] = 0, moved[9] = -0.25f;
        void *const picture = of<void *>(PICTURE_OF, in<void *>(at<void *>(GAME), WATER));
        void *const bent_by = self->bent_by;
        const Behind behind(wavers, picture, moved);
        ask(at<void *>(SCREEN), DRAWN_BY, bent_by, &behind);
        squares_drawn(corners, numbers);
    }
    card_dropped(corners), card_dropped(numbers);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x952f50[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x04, 0x00, 0x00, 0xa1, 0x34};
REWRITE("RepeatsZZZZZZZZZE::SpecksBending", 0x952f50, first_0x952f50, (&specks_bending), &g_repeats_zzzzzzzzze);
