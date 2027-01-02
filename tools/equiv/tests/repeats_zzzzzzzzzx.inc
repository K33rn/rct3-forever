// Ways through water, shapes at a time, windows, shadows, outlines, old land, models, trains, room on the card (forever/src/rewrite/repeats_zzzzzzzzzx.cpp).
#if EQUIV_PART == 1
enum : U { GERMANDER_A = 0x14000, GERMANDER_B = 0x15000, GERMANDER_C = 0x16000, GERMANDER_D = 0x17000, GERMANDER_E = 0x18000, GERMANDER_F = 0x19000 };
static void germander_free(U global, U at) { willow_beside(at, at + 0x10), rpv_global(global) = ic_p(at); }
static void germander_class(Rng &r, U its, U ids, U most) {   // (what a class can be asked for)
    *arena<U>(its + 0x14) = ic_p(its + 0x40), *arena<U>(its + 0x18) = (U)r.range(1, 4), rpv_global(ids) = (U)r.range(0, 3);
    for (U k = 0; k < 4; k++) *arena<U>(its + 0x40 + k * 4) = r.range(0, 5) ? ic_p(its + 0x60 + k * 0x20) : 0, *arena<U>(its + 0x70 + k * 0x20) = (U)r.range(0, 1) * most;
}
static void germander_reference(U at, U table, U beside) { *arena<U>(at) = ic_p(table), willow_beside(at + 8, beside); }
static void germander_unlink(U *one) { ((U *)(uintptr_t)one[0])[1] = one[1], ((U *)(uintptr_t)one[1])[0] = one[0], one[0] = one[1] = 0; }
static void germander_gone(U nodes, U many, U thing) { for (U k = 0; k < many; k++) if (U *const one = arena<U>(nodes + k * 0x10); one[2] == thing && one[0]) return germander_unlink(one); }
// a way through water
struct GermanderPlace { U words[9]; };
static U *__thiscall germander_place(U *to, const U *from) { for (U k = 0; k < 9; k++) dev_note(0x7cd120, to[k] = from[k]); return to; }
static U *__thiscall germander_reached(U *self, U costs, GermanderPlace place, U now, U from, U cost) {
    h6_note<0xaaa500>(costs, now, from, cost);
    for (U word : place.words) dev_note(0xaaa500, word);
    for (U k = 0; k < 14; k++) self[k] = dev_next();
    return *(float *)&self[10] = rpx_float(), *(float *)&self[11] = rpx_float(), self;
}
static U __thiscall germander_refers(U *to, const U *from) { dev_note(0x7cbf50, h6_at(to)); for (U k = 0; k < 7; k++) dev_note(0x7cbf50, to[k] = from[k]); return dev_next(); }
template <U AT> static U __thiscall germander_longer(U *list, U many) { return h6_note<AT>((U)(uintptr_t)list, many), list[1] = many, dev_next(); }
static void germander_way(Rng &r) {
    strewn_args(r, 3), au_floats(r, 0x100, 0x104, 3);
    const U many = (U)r.range(1, 6), order = (U)r.range(0, 6);
    ic_self(0) = ic_p(GERMANDER_A), ic_self(4) = ic_p(GERMANDER_D), ic_self(8) = (U)r.range(0, many - 1);
    U *const open = arena<U>(GERMANDER_A);
    open[0] = (U)r.range(0, 4), open[1] = ic_p(GERMANDER_B), open[2] = many + (U)r.range(-1, 2), open[3] = many, open[4] = ic_p(GERMANDER_C), open[5] = order + (U)r.range(0, 2), open[6] = order;
    for (U k = 0; k < 8; k++) au_floats(r, GERMANDER_B + k * 0x38 + 0x28, GERMANDER_B + k * 0x38 + 0x30, 9), *arena<U>(GERMANDER_C + k * 4) = (U)r.range(0, many - 1);
    rpq_table(GERMANDER_D, swift_table(0), {AUV(4, 7004498, AuFloat, AuW, AuW)}), *arena<uint8_t>(GERMANDER_D + 0xc) = (uint8_t)r.range(0, 1);
    rpv_global(0x13ce030) = (U)r.range(0, 1), *arena<U>(GERMANDER_E) = (U)r.range(0, 1), *arena<U>(GERMANDER_E + 4) = (U)r.range(-1, many - 1);
    if (r.range(0, 1)) *arena<U>(0x60) &= ~0x40u, *arena<float>(0x100) = r.real(0, 2);
}
// a shape at its time
static long double __thiscall germander_worth(U, U same) { return h6_note<0xc302c0>(same), (float)(dev_next() % 4) * 0.37f; }
static long double __fastcall germander_most_worth(U) { return dev_note(0xc30cc0, 1), (float)(dev_next() % 4) * 0.37f; }
static void germander_shape(Rng &r) {
    strewn_args(r, 3), *arena<U>(0x2c) = 0x8000;
    const U many = (U)r.range(1, 3);
    *arena<U>(0x100) = (U)r.range(-1, many), ic_self(0x28) = ic_p(GERMANDER_A), *arena<U>(GERMANDER_A + 8) = ic_p(GERMANDER_B), ic_self(0x2c) = many, ic_self(0x34) = ic_p(GERMANDER_C), ic_self(0x60) = (U)r.range(4, 5);
    for (U at : {0x30u, 0x65u}) *arena<uint8_t>(IC_SELF + at) = (uint8_t)(r.range(0, 1) * r.range(1, 255));
    ic_self(0x90) = (U)r.range(0, 3), ic_self(0x94) = ic_p(GERMANDER_D), rpv_global(0x13e69bc) = (U)r.range(1, 9);
    for (U k = 0; k < 3; k++) *arena<U>(GERMANDER_D + k * 8) = ic_p(GERMANDER_E + k * 0x40), rpq_table(GERMANDER_E + k * 0x40, swift_table(0), {AUV(0x10, 7004499, AuAny, AuW), AUV(0x1c, 7004500, AuAny, AuW, AuW)});
    ic_self(0xb8) = r.range(0, 3) ? ic_p(GERMANDER_B + 0x400) : 0;
    for (U k = 0; k < 5; k++) *arena<U>(GERMANDER_B + 0x400 + k * 4) = (const U[]){0, ~0u, ic_p(GERMANDER_B + 0x800), ic_p(GERMANDER_B + 0x900)}[r.range(0, 3)];
}
// what is pressed on
static void germander_pressed(Rng &r) {
    agrimony_pointer(r), nt_handles(), germander_reference(IC_SELF + 0x1c, swift_table(2), 0x90), ic_self(0x58) = (U)r.range(0, 1), rpv_global(0x130b5c8) = (U)r.range(0, 4), rpv_global(0x13cead8) = r.next(), rpv_global(0x1342708) = r.range(0, 1) * r.next();
    rpq_table(IC_SELF + 0x1c, swift_table(2), {AUV(0, 7004501, AuAny, AuW), AUV(4, 7004502, AuMaybe<AGRIMONY_A + 0x100>, AuW)});
    *arena<U>(AGRIMONY_B + 0x200) = ic_p(swift_table(2)), *arena<void *>(swift_table(1) + 0x10) = (void *)&au_this<7004503, AuAny, AuW, AuIn<3>>;
    for (U met : {(U)AGRIMONY_A, AGRIMONY_B + 0x200u})
        for (U k = 0; k < 4; k++) *arena<U>(met + 0x800 + k * 0x20) = ic_p(swift_table(1)), *arena<U>(met + 0x8bc + k * 0x20) = ic_p(AGRIMONY_E + 0x700 + k * 0x10), *arena<U>(AGRIMONY_E + 0x70c + k * 0x10) = r.range(0, 5) ? r.next() : 0;
    for (U its : {AGRIMONY_E + 0x400u, AGRIMONY_E + 0x600u}) rpq_table(its, swift_table(3), {AUV(0xb8, 7004504, AuNo, AuW, AuW), AUV(0x28, 7004505, AuNo, AuW, AuW)}), *arena<uint8_t>(its + 0x48) = (uint8_t)(r.range(0, 2) == 0);
}
template <U AT, U THERE> static U __fastcall germander_half(U self) { return h6_note<AT>(self), dev_next() % 2 ? ic_p(THERE) : 0; }
// a window ended
static U __thiscall germander_goes_out(U parent, U its) { h6_note<7004506>(parent, its), germander_gone(GERMANDER_A + 0x200, 4, its); if (dev_next() % 5 == 0) ((U *)(uintptr_t)its)[15] = 0; return dev_next(); }
static U __fastcall germander_child_ended(U its) { return h6_note<0x6b0e30>(its), germander_gone(GERMANDER_A + 0x100, 4, its), dev_next(); }
static void germander_window(Rng &r) {
    strewn_args(r, 0), rpq_table(GERMANDER_C, swift_table(0), {{0x18, (void *)germander_goes_out}});
    const auto place = [&](U its, U beside) { willow_beside(its + 0x40, beside), *arena<U>(its + 0x3c) = ic_p(GERMANDER_C), au_floats(r, its + 0x7c, its + 0x84, 50); };
    au_floats(r, GERMANDER_C + 0x7c, GERMANDER_C + 0x84, 50), place(IC_SELF, 0xa0);
    if (r.range(0, 3) == 0) ic_self(0x3c) = 0;
    for (U k = 0; k < 3; k++) {
        const U nodes = GERMANDER_A + 0x100 + k * 0x100, things = GERMANDER_B + k * 0x400, many = (U)r.range(0, 4);
        sumac_nodes(IC_SELF + (const U[]){0x4c, 0x64, 0x24}[k], nodes, many, things, 0x100);
        for (U n = 0; n < many; n++) { place(things + n * 0x100, GERMANDER_E + k * 0x40 + n * 0x10); if (r.range(0, 3) == 0) *arena<U>(nodes + n * 0x10 + 8) = 0; }
    }
    if (r.range(0, 1)) willow_beside(IC_SELF + 0xb8, 0xb0); else ic_self(0xb8) = ic_self(0xbc) = 0;
    germander_free(0x10ef274, GERMANDER_A + 0x600), rpv_global(0x10ef244) = ic_p(GERMANDER_A + 0x700), *arena<U>(GERMANDER_A + 0x704) = (U)r.range(0, 1), rpv_global(0x1305cec) = r.range(0, 1) ? ic_p(IC_SELF) : r.next();
    rpv_global(0x12f83f0) = r.range(0, 5) ? ic_p(GERMANDER_D) : 0, *arena<U>(GERMANDER_D + 0xdc) = ic_p(GERMANDER_D + 0x200), au_floats(r, GERMANDER_D + 0x27c, GERMANDER_D + 0x284, 900), au_floats(r, GERMANDER_D + 0x2d4, GERMANDER_D + 0x2dc, 90);
    const U is_made = (U)r.range(0, 1);
    rpv_global(0x1305d34) = (r.next() & ~1u) | is_made;
    for (U at = 0x1305d1c; at < 0x1305d34; at += 4) rpv_global(at) = is_made ? 0 : r.next();
    if (is_made) rpv_global(0x1305d1c) = 0x1305d28, rpv_global(0x1305d2c) = 0x1305d1c;
    for (U at : {0x98u, 0x20u}) ic_self(at) = ic_p(GERMANDER_D + 0x400 + at), *arena<U>(GERMANDER_D + 0x400 + at) = (U)r.range(1, 2);
}
// a shadow's piece put
static U __thiscall germander_rect(U *to, const U *from) { for (U k = 0; k < 4; k++) dev_note(0xbe7450, to[k] = from[k]); return dev_next(); }
template <U AT> static U __thiscall germander_place_of(U self, U where) { return h6_note<AT>(self, where), dev_next() % (ic_self(0x10) + 1); }
static U __thiscall germander_with(U its, const U *piece, U *whole, U *both, float *share) { h6_note<0x80fcc0>(its); for (U k = 0; k < 7; k++) dev_note(0x80fcc0, piece[k]); return *whole = dev_next(), *both = dev_next(), *share = (float)(dev_next() % 9) * 0.125f, dev_next(); }
static void germander_round(Rng &r, U from, U to, int most) { for (U at = from; at < to; at += 4) *arena<float>(at) = (float)r.range(-most, most); }   // (often the same as another)
static void germander_shadows(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x100) = (U)r.range(0, 4), *arena<U>(0x104) = (U)r.range(0, 4), rc_noise(r, 0x8000, 0x8800), germander_round(r, 0x110, 0x120, 5);
    if (r.range(0, 3)) for (U k = 0; k < 2; k++) *arena<float>(0x118 + k * 4) = *arena<float>(0x110 + k * 4) + (float)r.range(0, 3);
    rpv_global(0x130ac58) = ic_p(GERMANDER_C), *arena<U>(GERMANDER_C) = ic_p(GERMANDER_C + 0x100);
    for (U k = 0; k < 5; k++) *arena<U>(GERMANDER_C + 0x108 + k * 0x10) = ic_p(GERMANDER_C + 0x200 + k * 0x40);
    const U many = (U)r.range(r.range(0, 5) ? 1 : -1, 5);
    ic_self(8) = ic_p(GERMANDER_A), ic_self(0xc) = ic_p(GERMANDER_B), ic_self(0x10) = many, ic_self(0x14) = many + (U)r.range(0, 2), rpv_global(0x130ac90) = r.range(0, 3) ? ic_p(GERMANDER_D) : 0, rpv_global(0x130ac94) = rpv_global(0x130ac90) ? (U)r.range(0, 6) : 0;
    for (U k = 0; k < 8; k++) *arena<U>(GERMANDER_A + k * 4) = ic_p(GERMANDER_E + k * 0x60), *arena<U>(GERMANDER_B + k * 4) = (U)r.range(0, 5), germander_round(r, GERMANDER_E + k * 0x60 + 8, GERMANDER_E + k * 0x60 + 0x18, 7);
}
// old land
static uint8_t __thiscall germander_stream(U *from, uint8_t *to, U bytes) { h6_note<0x809210>((U)(uintptr_t)from, bytes); memcpy(to, (uint8_t *)from + 0x14 + from[1] - from[2], bytes); return from[1] += bytes, 1; }
static U __fastcall germander_land_made(U across, U along, const U *start, const U *each, U is_plain) {
    for (U v : {across & 0xff, along & 0xff, start[0], start[1], each[0], each[1], is_plain & 0xff}) dev_note(0x8c8ba0, v);
    return *arena<uint8_t>(GERMANDER_D + 4) = (uint8_t)across, ic_p(GERMANDER_D);
}
static void germander_old_land(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x60) = (U)r.range(0, 3) * 4, ic_self(4) = ic_p(GERMANDER_A), *arena<U>(GERMANDER_A + 0x28) = ic_p(GERMANDER_A + 0x100), rpv_global(0x1339fb4) = ic_p(GERMANDER_C), rpv_global(0x10edc58) = (U)r.range(0, 1);
    *arena<U>(GERMANDER_C + 0x38) = ic_p(GERMANDER_C + 0x100), *arena<U>(GERMANDER_C + 0x44) = ic_p(GERMANDER_C + 0x200), *arena<U>(GERMANDER_C + 0x40) = (U)r.range(-1, 4), *arena<U>(GERMANDER_C + 0x4c) = (U)r.range(-1, 4);
    *arena<U>(GERMANDER_D + 0x24) = ic_p(GERMANDER_E), rpq_table(GERMANDER_D, swift_table(0), {AUV(0xc, 7004507, AuAny, AuW, AuW, AuW, AuB, AuB, AuW)});
    const U across = (U)r.range(0, 5), along = (U)r.range(0, 5), square = r.range(0, 1) ? 20 : 24, size = across * along * square + (r.range(0, 1) ? 0x12 : 0x1a) + (r.range(0, 7) == 0), first = (U)r.range(0, 100);
    U *const from = arena<U>(GERMANDER_B);
    from[1] = from[2] = first, from[3] = first + (r.range(0, 1) ? 0x1000 : (U)r.range(0, 0x80)), memcpy(from + 5, &size, 4), ((uint8_t *)from)[0x18] = (uint8_t)across, ((uint8_t *)from)[0x19] = (uint8_t)along;
    for (U k = 0; k < across * along; k++) for (U n = 16; n < 18; n++) ((uint8_t *)from)[0x14 + 22 + k * square + n] = (uint8_t)r.range(0, 5);
}
// land paid for
static void germander_paid(Rng &r) {
    strewn_args(r, 0), betony_grid(r, 1), *arena<U>(0x14c24) = ic_p(GERMANDER_E), rpq_table(0x14c00, swift_table(3), {AUV(0xc, 7004508, AuAny, AuW, AuB, AuB, AuB, AuB, AuW)}), germander_free(0x10f0ab4, 0x14900), ic_self(0x68) = ic_p(GERMANDER_C), rpv_global(0x1305dd8) = aspen_or_none(r, 0x14a00);
    for (U k = 0; k < 2; k++) { const U first = (U)r.range(0, 3); *arena<uint8_t>(IC_SELF + 0x38 + k) = (uint8_t)first, *arena<uint8_t>(IC_SELF + 0x3a + k) = (uint8_t)(first + (U)r.range(first ? -1 : 0, 2)); }
    ic_self(0x3c) = ic_p(GERMANDER_D), au_floats(r, GERMANDER_D, GERMANDER_D + 0x200, 9), au_floats(r, GERMANDER_E, GERMANDER_E + 0x700, 9);
    for (U k = 0; k < 64; k++) *arena<U>(GERMANDER_E + k * 0x18 + 0x14) = r.range(0, 2) ? ic_p(GERMANDER_F + k * 0x20) : 0;
}
// things in each other's way
static U __thiscall germander_shape_of(U shapes, U model, U looks) { return h6_note<0xcdeb10>(shapes, model, looks), dev_next() % 7 ? ic_p(GERMANDER_E + (model & 1) * 0x40) : 0; }
static U __thiscall germander_square_in(U built, U x, U z, U *column, U *row) { return h6_note<0x827530>(built, x, z), *column = dev_next() % 3, *row = dev_next() % 3, dev_next(); }
static U __fastcall germander_posed(U *to, U plan, U a, U b, U c, U d, U e) { h6_note<0x85cc50>(plan, a, b, c, d, e), dev_note(0x85cc50, (U)(uintptr_t)to & 15); for (U k = 0; k < 16; k++) to[k] = dev_next(); return dev_next(); }
static U __thiscall germander_meets(U shape, const U *pose, U how, U a, U b, U other, const U *other_pose, U other_how, U c, U d) { h6_note<0xcdc480>(shape, how, a, b, other, other_how, c, d); for (U k = 0; k < 16; k++) dev_note(0xcdc480, pose[k]), dev_note(0xcdc480, other_pose[k]); return (dev_next() & ~0xffu) | (dev_next() % 6 == 0); }
static U __fastcall germander_plainly(const U *one, const U *other, U x, U z) { h6_note<0x85eee0>(x, z); for (U k = 0; k < 7; k++) dev_note(0x85eee0, one[k]), dev_note(0x85eee0, other[k]); return dev_next(); }
static void germander_built(Rng &r) {
    strewn_args(r, 3);
    for (U k = 0; k < 2; k++) {
        const U built = GERMANDER_A + k * 0x40, plan = GERMANDER_C + k * 0x40;
        *arena<U>(built) = ic_p(plan), *arena<U>(built + 0xc) = (U)r.range(-3, 3), *arena<U>(plan + 4) = (r.next() & ~0x100000u) | (U)(r.range(0, 4) == 0) << 20, *arena<U>(plan + 0x10) = (U)r.range(1, 4), *arena<U>(plan + 0x18) = ic_p(GERMANDER_D + k * 0x400);
        for (U n = 0; n < 16; n++) { const int low = r.range(-3, 3); *arena<U>(GERMANDER_D + k * 0x400 + n * 0x14 + 4) = (U)low, *arena<U>(GERMANDER_D + k * 0x400 + n * 0x14 + 8) = (U)(low + r.range(0, 6)); }
        rpq_table(GERMANDER_B + k * 0x40, swift_table(k), {AUV(0x9c, 7004509, AuUpTo<9>, AuW), AUV(0x94, 7004510, AuUpTo<9>, AuW)}), *arena<uint8_t>(GERMANDER_E + k * 0x40 + 8) = (uint8_t)(r.range(0, 6) != 0);
    }
    *arena<uint8_t>(0x68) = (uint8_t)(r.range(0, 2) == 0);
}
// a way followed
static U __fastcall germander_off(U piece) { return h6_note<0x72d2d0>(piece), germander_gone(0x14000, 5, piece), dev_next(); }
static U __thiscall germander_begins(U ride, U station, uint8_t *x, uint8_t *z, uint8_t *way, U *height) { return h6_note<0x5362b0>(ride, station), *x = (uint8_t)(dev_next() % 8 ? 5 : dev_next() % 6), *z = 1, *way = (uint8_t)(dev_next() % 5), *height = dev_next() % 9, dev_next(); }
static void germander_followed(Rng &r) {
    sumac_pieces(r), nt_handles(), germander_class(r, GERMANDER_D, 0x12f51b4, 0x40), *arena<U>(0x1a8) = 0;
    if (r.range(0, 5)) *arena<U>(GERMANDER_D + 0x18) = 4;
    ic_self(0x94) = ic_p(GERMANDER_C), *arena<U>(GERMANDER_C + 0xc) = r.range(0, 9) ? ic_p(GERMANDER_E) : 0, rpq_table(GERMANDER_E, swift_table(1), {AUV(4, 7004511, AuMaybe<GERMANDER_D>, AuW)}), rpq_table(0x100, swift_table(2), {AUV(0, 7004512, AuAny, AuW)});
    germander_reference(IC_SELF + 0x64, swift_table(2), 0xb0);
    for (U k = 0; k < 5; k++) germander_reference(0x14100 + k * 0x100 + 0xd4, swift_table(2), GERMANDER_E + 0x200 + k * 0x10);
}
// outlines
enum : U { GERMANDER_COUNT = 0x1f0 };
static bool germander_few() { return ++*arena<U>(GERMANDER_COUNT) < 14; }
static U __thiscall germander_found(U *table, U point) {
    const bool is_edges = (U)(uintptr_t)table == ic_p(GERMANDER_A + 4);
    dev_note(0xbe82b0, is_edges), dev_note(0xbe82b0, point);
    const U which = dev_next() % (is_edges ? 4 : 7);
    if (is_edges) return which == 0 && germander_few();
    return which < 4 && *arena<U>(GERMANDER_B + which * 0x100) ? ic_p(GERMANDER_B + which * 0x100) : 0;
}
static U __fastcall germander_first_edge(U edges) { return h6_note<0xbe8400>(edges), dev_next() % 3 && germander_few() ? ic_p(GERMANDER_C + dev_next() % 8 * 4) : 0; }
static void germander_outlines(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(GERMANDER_COUNT) = 0, willow_beside(GERMANDER_D, GERMANDER_D + 0x10), ic_self(0x48) = ic_p(GERMANDER_D);
    const U many = (U)r.range(0, 4), end = GERMANDER_A + 0x100;
    for (U k = 0; k < 4; k++) *arena<U>(GERMANDER_B + k * 0x100) = 0, *arena<U>(GERMANDER_B + k * 0x100 + 8) = ic_p(GERMANDER_B + k * 0x100), *arena<U>(GERMANDER_B + k * 0x100 + 0xc) = (U)r.range(1, 5), *arena<U>(GERMANDER_B + k * 0x100 + 0x10) = ic_p(GERMANDER_E + k * 0x20);
    U before = GERMANDER_A + 0x10;
    for (U k = 0; k <= many; before = k < many ? GERMANDER_B + k * 0x100 : end, k++) { const U its = k < many ? GERMANDER_B + k * 0x100 : end; *arena<U>(before) = ic_p(its), *arena<U>(its + 4) = ic_p(before); }
    *arena<U>(end) = 0;
}
// a model read
static U __thiscall germander_reads(U file, U *to, U bytes) {
    h6_note<0xbe5020>(file, bytes);
    if (bytes == 4) return *to = 0x400, dev_next();
    if (bytes == 0x400) { for (U k = 0; k < bytes; k++) ((uint8_t *)to)[k] = (uint8_t)(dev_next() % 5 ? 60 + dev_next() % 70 : 0); return dev_next(); }
    for (U k = 0; k < bytes / 4; k++) to[k] = dev_next() % 3 ? dev_next() % 24 : 0;
    return dev_next();
}
static U __fastcall germander_text_room(U bytes, U source, U line) { return h6_note<0xbce020>(bytes, source, line), ic_p(GERMANDER_F); }
static U __thiscall germander_named(U names, const char *name, U number) { return h6_note<0xc2fb10>(names, number), ra_letters(0xc2fb10, name), dev_next(); }
static void germander_model(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, rpq_table(GERMANDER_A, swift_table(0), {AUV(0, 7004513, AuAt<GERMANDER_C + 0x400>, AuW, AuW), AUV(8, 7004514, AuAt<GERMANDER_B>, AuW, AuW, AuW)});
    const bool is_new = r.range(0, 1);
    *arena<U>(0x60) = is_new ? 0x1300 : 0x400, ic_self(0x44) = is_new ? 0 : r.next() | 1, ic_self(0x4c) = (U)r.range(0, 3), *arena<uint8_t>(IC_SELF + 4) = (uint8_t)r.range(0, 4), *arena<uint8_t>(IC_SELF + 5) = (uint8_t)r.range(0, 2), *arena<uint16_t>(IC_SELF + 6) = (uint16_t)r.range(0, 4);
    for (U at : {0x13d0a44u, 0x13d0a48u, 0x13d0a4cu}) rpv_global(at) = (U)r.range(0, 9) * (r.range(0, 7) ? 1 : 0x20000000);
    rpv_global(0x13e6998) = r.next();
    if (is_new) return;
    U *const names = arena<U>(GERMANDER_D);
    ic_self(0x34) = ic_p(GERMANDER_D), names[0] = (U)r.range(0, 4), names[1] = (U)r.range(0, 3), names[2] = (U)r.range(0, 3), names[6] = ic_p(GERMANDER_D + 0x100);
    for (U k = 0; k < 4; k++) names[7 + k] = ic_p(GERMANDER_D + 0x200 + k * 0x100), *arena<uint16_t>(GERMANDER_D + 0x100 + k * 4) = (uint16_t)r.range(0, 4);
    ic_self(0x3c) = ic_p(GERMANDER_E);
    for (U k = 0; k < 4; k++) *arena<U>(GERMANDER_E + k * 4) = r.range(0, 2) ? ic_p(GERMANDER_E + 0x40 + k * 0x20) : 0, *arena<uint16_t>(GERMANDER_E + 0x44 + k * 0x20) = (uint16_t)r.range(0, 3);
    uint16_t &is = *arena<uint16_t>(IC_SELF + 2);
    is = (uint16_t)(is & ~0x1d) | (uint16_t)(r.range(0, 3) ? r.range(0, 1) * 4 | 1 : 0) | (uint16_t)(r.range(0, 1) * 8);
    if (is & 5 && (!names[0] || is & 8) && !(names[1] | names[2])) is &= (uint16_t)~5;
}
// a train's cars
static U *__thiscall germander_car(U *self, U kind, U how, U about) { return h6_note<0x84c160>((U)(uintptr_t)self, kind, how, about), self[0] = ic_p(swift_table(0)), self; }
static U __thiscall germander_numbers(U *list, U many) { return h6_note<0x8446d0>((U)(uintptr_t)list, many), list[0] = ic_p(GERMANDER_E + 0x800), dev_next(); }
static void germander_cars(Rng &r) {
    strewn_args(r, 3), *arena<U>(0x2c) = 0x8000, *arena<uint8_t>(0x68) = (uint8_t)r.range(0, 1), *arena<void *>(swift_table(0)) = (void *)&au_this<7004515, AuAny, AuW, AuW>;
    sumac_nodes(GERMANDER_B, GERMANDER_B + 0x100, (U)r.range(0, 4), GERMANDER_B + 0x400, 0x100), sumac_nodes(GERMANDER_B + 0x80, GERMANDER_B + 0x200, (U)r.range(0, 4), GERMANDER_B + 0x800, 0x100);
    for (U k = 0; k < 8; k++) *arena<U>(GERMANDER_B + 0x408 + k * 0x100) = ic_p(GERMANDER_C + k * 0x40), *arena<U>(GERMANDER_C + k * 0x40 + 0x10) = (U)r.range(2, 4), *arena<uint8_t>(GERMANDER_C + k * 0x40 + 0x18) = (uint8_t)((r.next() & ~0x40u) | (U)(r.range(0, 3) == 0) << 6);
    *arena<uint8_t>(GERMANDER_D + 0x378) = (uint8_t)r.range(0, 1), *arena<U>(GERMANDER_D + 0x364) = ic_p(GERMANDER_D + 0x800), *arena<U>(GERMANDER_D + 0x80c) = r.range(0, 5) ? ic_p(GERMANDER_D + 0x900) : 0;
    rpq_table(GERMANDER_D + 0x900, swift_table(1), {AUV(4, 7004516, AuMaybe<GERMANDER_D + 0xa00>, AuW)}), germander_class(r, GERMANDER_D + 0xa00, 0x12f54e0, 0x40);
}
// a place asked about
static void germander_asked(Rng &r) {
    strewn_args(r, 0), au_floats(r, 0x100, 0x108, 90), rpq_table(GERMANDER_A, swift_table(0), {AUV(0, 7004517, AuAny, AuW, AuW, AuIn<2>), AUV(4, 7004518, AuAny, AuW, AuW, AuIn<2>), AUV(8, 7004519, AuAny, AuW, AuW, AuIn<2>), AUV(0xc, 7004520, AuAny, AuW, AuW, AuIn<2>)});
    rpv_global(0x12f83f0) = ic_p(GERMANDER_A + 0x100);
    const auto window = [&](U its, U nodes, U most, U things) {
        au_floats(r, its + 0x7c, its + 0x84, 40), au_floats(r, its + 0x8c, its + 0x94, 40);
        U &how = *arena<U>(its + 0x94);
        if (r.range(0, 5)) how |= 0x20;
        if (r.range(0, 1)) how |= 0x18;
        for (U k = 0; k < 2; k++) {
            const U many = (U)r.range(0, most);
            sumac_nodes(its + (k ? 0x64 : 0x4c), nodes + k * 0x40, many, things + k * 0x200, 0x100);
            for (U n = 0; n < many; n++) if (r.range(0, 5) == 0) *arena<U>(nodes + k * 0x40 + n * 0x10 + 8) = 0;
        }
    };
    window(IC_SELF, GERMANDER_A + 0x200, 2, GERMANDER_B);
    for (U k = 0; k < 4; k++) window(GERMANDER_B + k * 0x100, GERMANDER_A + 0x300 + k * 0x80, 1, GERMANDER_B + 0x400 + k * 0x400);
    for (U k = 0; k < 8; k++) window(GERMANDER_B + 0x400 + k * 0x200, GERMANDER_A + 0x600 + k * 0x80, 0, GERMANDER_B);
}
// room on the card
static U __thiscall germander_pool_longer(U *pool, U many) { return h6_note<0xbdd640>((U)(uintptr_t)pool, many), pool[1] = many, dev_next(); }
static U __stdcall germander_on_card(U screen, U size, U how, U kind, U pool, U *held, U none) { return h6_note<7004521>(screen, size, how, kind, pool, none), *held = dev_next(), dev_next() % 5 ? 0 : dev_next(); }
static void germander_rooms(Rng &r) {
    strewn_args(r, 0), *arena<U>(0x2c) = 0x8000, *arena<U>(0x60) = (U)r.range(1, 200), *arena<U>(0x64) = (U)r.range(1, 20);
    if (r.range(0, 4) == 0) *arena<U>(0x60) = 1u << r.range(16, 20), *arena<U>(0x64) = 1u << r.range(0, 2);
    if (r.range(0, 9) == 0) *arena<U>(0x60) = (U)r.range(100000, 400000);
    const auto pool = [&](U its, U rooms) { *arena<U>(its) = ic_p(rooms), *arena<U>(its + 4) = (U)r.range(2, 3), *arena<U>(its + 8) = 0x100, *arena<U>(its + 0xc) = (U)r.range(0, 1), *arena<U>(its + 0x10) = (U)r.range(0, 0x100); for (U k = 0; k < 4; k++) *arena<U>(rooms + k * 4) = ic_p(rooms + 0x100 + k * 0x100); };
    pool(IC_SELF + 8, GERMANDER_D), pool(GERMANDER_C, GERMANDER_C + 0x100);
    const U many = (U)r.range(0, 4), end = GERMANDER_A + 0x100;
    U before = IC_SELF + 0x24;
    for (U k = 0; k <= many; k++) {
        const U its = k < many ? GERMANDER_B + k * 0x40 + 0x10 : end;
        *arena<U>(before) = ic_p(its), *arena<U>(its + 4) = ic_p(before), before = its;
        if (k == many) break;
        U *const room = arena<U>(GERMANDER_B + k * 0x40);
        room[2] = (U)r.range(0, 4000), room[6] = ic_p(GERMANDER_B + k * 0x40), room[7] = (U)r.range(0, 4000), room[9] = (U)r.range(0, 1), room[10] = ic_p(GERMANDER_C);
    }
    *arena<U>(end) = 0, willow_beside(GERMANDER_A, GERMANDER_A + 0x10), ic_self(0x34) = ic_p(GERMANDER_A), ic_self(4) = ic_p(GERMANDER_E), *arena<U>(GERMANDER_E + 0x24c) = ic_p(GERMANDER_E + 0x600), rpq_table(GERMANDER_E + 0x600, swift_table(0), {{0x6c, (void *)germander_on_card}});
}
#else
    {
        const auto nothing = [](void *fn) { return ((void(__fastcall *)(void *))fn)(AU_SELF), 0u; };
        const auto given = [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; };
        const auto given_two = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; };
        const auto given_three = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]), 0u; };
        const auto answers_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); };
        const auto row_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U))fn)(a[0], a[1], a[2]); };
        const auto answers = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF); };
        const auto answers_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)); };
        const auto answers_three = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]); };
        const auto says = [](void *fn) { return ((U(__fastcall *)(void *))fn)(AU_SELF) & 0xff; };
        const auto says_of = [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)) & 0xff; };
        const auto says_two = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; };
        const auto says_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]) & 0xff; };
        const auto writes = [](void *fn) { return ((U(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(BRIGHT_OUT)); };
        const auto writes_of = [](void *fn) { return ((U(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(BRIGHT_OUT), *arena<U>(0x60)); };
        const std::pair<U, void *> alloc = {0xbcdfc0, (void *)steady_alloc}, known = AU(800860, AuAny, AuW), gone = {0x40f730, (void *)broom_gone}, unlinked = {0x40f730, (void *)nt_plain_gone}, narrow = {0xbd01c0, (void *)quick_narrowed}, ref_gone = {0xbd1880, (void *)&re_struct_gone<0xbd1880>},
                                      handle = {0x805700, (void *)nt_handle}, let_go = AU(8055c0, AuAny, AuW, AuW), no_handle = {0x805750, (void *)ra_no_handle}, is_there = {0xbd1420, (void *)glad_there}, chance = {0x475180, (void *)rpu_chance}, any = AUC(4751e0, AuUpTo<0x8000>), money = {0x6be770, (void *)quick_money}, same = {0xbce970, (void *)due_compared},
                                      room = {0xbcffe0, (void *)nb_room}, along = {0xbedac0, (void *)bright_along}, turned = {0xbeddc0, (void *)&dawn_turned<0xbeddc0>}, listens = AU(cd2b30, AuAny, AuW, AuW), found = {0x403f30, (void *)&bright_ref<0x403f30>}, unlistened = AU(cd2b50, AuAny, AuW), number = {0xcd23d0, (void *)&re_number<0xcd23d0>},
                                      lookup = {0xbdf160, (void *)&h6_lookup<0xbdf160>}, empty = {0xbd05b0, (void *)&rh_writes<0xbd05b0>}, column = {0xc661d0, (void *)quick_column}, side_kept = {0x8156c0, (void *)&auc_assigned<0x8156c0>}, side_of = {0x815910, (void *)&bright_given<0x815910>}, paths = AUC(40a010, AuAny), loads = {0x803d30, (void *)calm_loads}, row = AU(c69f00, AuAny, AuW, AuW);
        const RprStubs joins = {{0x403bb0, (void *)brief_with}, {0x403be0, (void *)brief_with_letters}, {0x403ce0, (void *)due_after}}, makers = {{0xbeca40, (void *)makers_event}, {0xbecc10, (void *)makers_listens}, {0xbec5e0, (void *)&re_struct_gone<0xbec5e0>}, listens, found},
                       streams = {AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbdaa50, (void *)nh_opened}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)spelt_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), AU(bdbe60, AuAny, AuW, AuW), {0xbd9ba0, (void *)dawn_stream_from}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}};
        const auto with = [](RprStubs all, RprStubs more) { for (const auto &s : more) all.push_back(s); return all; };
        const std::pair<U, void *> gone_any = {0x40f730, (void *)reed_gone}, narrows = {0xbd01c0, (void *)quick_narrowed}, hides = AU(6b0990, AuAny, AuW), shows = AU(6afc20, AuAny, AuW), ends = AU(bd1880, AuAny, AuW), source_gone = {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, prints = {0xddcdb5, (void *)rf_print}, says_so = {0x468450, (void *)swift_said}, file_is = {0xbdac20, (void *)re_is_file},
                                   lights = AUC(a63450, AuAt<AU_A>), search = {0xbe5570, (void *)wordy_search}, searched = {0xbe47b0, (void *)&re_struct_gone<0xbe47b0>}, file_name = {0x4042d0, (void *)re_file_name}, train_leaves = AU(5b0370, AuAny, AuW), called = {0x4040f0, (void *)moss_style};
        const RprStubs libraries = {{0xbdbd90, (void *)reed_library}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), {0xbd9ad0, (void *)spelt_none}, {0xbdaa50, (void *)reed_file}, {0xbd9f00, (void *)spelt_library}, {0xbd9c10, (void *)reed_copied}, AU(bd9d20, AuAny, AuW, AuIn<1>), {0xbdbe60, (void *)reed_place}, {0xbd9ba0, (void *)dawn_stream_from}, source_gone, {0xbd9a90, (void *)reed_told}, narrows, file_is, ref_gone, is_there};
        const auto given_six = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5]) & 0xff; };
        const auto given_eleven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10]), 0u; };
        const auto given_four = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), 0u; };
        const auto answers_four = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]); };
        const auto inside = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)((uint8_t *)AU_SELF + 0xd4, a[0], a[1]) & 0xff; };
        const auto cornered = [](void *fn) { return call_in_place((uintptr_t)fn, AU_SELF, 0x48, flax_corners, nullptr), 0u; };
        const std::pair<U, void *> all_there = {0xbcdfc0, (void *)re_alloc}, some_there = {0xbcdfc0, (void *)flax_alloc}, array = {0xddcf99, (void *)flax_array}, starts = AU(441030, AuAny, AuW);
        const auto sixteen = [](void *fn) { const U a = ic_p(AU_A), n = 0x1234; return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a, a + 4, a + 8, a + 12, n, n, n, n, n, n, n, n, n, n, n, n); };
        const auto read_two = [](void *fn) { return ((U(__fastcall *)(void *, void *))fn)(arena<void>(BRIGHT_OUT), arena<void>(BRIGHT_OUT + 4)); };
        const auto pair_of = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U))fn)(a[0], a[1]); };
        const auto row_with = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]); };
        const auto given_five = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]), 0u; };
        const RprStubs rows = with(joins, {alloc, AUC(ddc870, AuAny, AuW), narrow, {0x410c90, (void *)&keen_ref<0x410c90>}, ref_gone, handle, {0x4d14b0, (void *)rpr_sign}, AU(6159a0, AuAny, AuW, AuIn<1>, AuW, AuW, AuW, AuW, AuW, AuB, AuW, AuW)});
        const std::pair<U, void *> window_title = {0x6a39d0, (void *)moss_titled}, child = AU(6b1330, AuAny, AuW, AuW, AuW), puts = {0xcd23a0, (void *)flax_put}, no_bytes = {0xbd0520, (void *)rf_empty};
        const auto thinks = [](void *fn) { return ((void(__fastcall *)(U, U))fn)(*arena<U>(0x60), ic_p(AU_A)), 0u; };
        const auto message = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U, U))fn)(a[0], a[1], a[2], a[3], a[4]) & 0xff; };
        const auto answers_five = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4]); };
        const auto says_twelve = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U, U, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11]) & 0xff; };
        const auto by_itself = [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; };
        const std::pair<U, void *> tip = {0x6ae070, (void *)rpq_named}, pictured = {0x41cb90, (void *)brief_picture}, icon = AU(67b4b0, AuAny, AuW, AuW, AuW), looked_at = {0x49b9f0, (void *)rd_looked_at}, packs = AU(80a7f0, AuAny, AuW), arrays = {0xddcf39, (void *)keen_each_ended}, part_gone = AU(6835a0, AuAny, AuW), tipped = AU(bd14e0, AuAny, AuW, AuW), part = {0xbd0810, (void *)due_part}, bytes_room = {0xbd02b0, (void *)whin_bytes_room};
        const std::pair<U, void *> odds = {0x475180, (void *)broom_chance}, way = {0x48c620, (void *)broom_way}, finds = {0x488290, (void *)broom_finder}, found_gone = {0x4882d0, (void *)&re_struct_gone<0x4882d0>}, ways_made = AU(48a400, AuFirst, AuW), ground = {0x8d63a0, (void *)gorse_land}, ground_ready = AU(8d41b0, AuAny, AuW, AuW, AuW), over = AU(8bcf80, AuAny, AuW, AuW, AuW, AuOut<1>, AuOut<1>), paths_made = AU(7232c0, AuFirst, AuW, AuW, AuW, AuW), path_free = AU(71be20, AuYes, AuW, AuW, AuW, AuW, AuW),
                                   time = {0x4363d0, (void *)broom_time}, camera = AU(cd75c0, AuAny, AuW), kept_part = {0x4aa7e0, (void *)&auc_assigned<0x4aa7e0>}, number_read = {0xdde5eb, (void *)broom_number}, asked = {0x6a6ac0, (void *)rpg_asked}, box = AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), framed = {0xc699c0, (void *)gorse_framed}, compares = {0xde22df, (void *)broom_compared};
        const auto shown_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x32) = 0; return 0u; };
        const auto boards_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint8_t>(IC_SELF + 0x6f) = 0; return 0u; };
        const auto glows_given = [](void *fn) { const U *a = arena<U>(0x60); ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), *arena<uint16_t>(IC_SELF + 0x1e) = 0; return 0u; };
        const auto given_seven = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U, U, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3], a[4], a[5], a[6]), 0u; };
        const auto from_part = [](void *fn) { return ((void(__fastcall *)(void *))fn)(arena<void>(0x10d78)), 0u; };
        const auto both_fast = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(U, U))fn)(a[0], a[1]); };
        const auto four_said = [](void *fn) { const U *a = arena<U>(0x60); return ((U(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]) & 0xff; };
        const auto four_done = [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U, U, U))fn)(a[0], a[1], a[2], a[3]), 0u; };
        au_tests({
            {0xaab930, germander_way, [](void *fn) { const U *a = arena<U>(0x60); GermanderPlace place; for (U k = 0; k < 9; k++) place.words[k] = arena<U>(0x80)[k]; return ((void(__thiscall *)(void *, GermanderPlace, U, U, float))fn)(AU_SELF, place, a[0], a[1] & 1, *arena<float>(0x100)), 0u; }, {AU(ac5bd0, AuMaybe<GERMANDER_E>, AuX), {0x7cd120, (void *)germander_place}, {0xaaa500, (void *)germander_reached}, {0x7cbf50, (void *)germander_refers}, AU(40f730, AuAny, AuIn<2>), {0xaaabf0, (void *)&germander_longer<0xaaabf0>}, {0x417c20, (void *)&germander_longer<0x417c20>}}, {0x13ce030}, 60000},
            {0xc3ff60, germander_shape, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], *arena<U>(0x100)) & 0xff; }, {AU(c50b70, AuAny, AuW, AuW), AU(c3e840, AuYes, AuW, AuW), AU(c30290, AuAny, AuX, AuW, AuW, AuW), AU(c3ad70, AuAny, AuW, AuX, AuW, AuW, AuW), AU(c3d890, AuAny, AuW, AuX, AuW, AuW, AuW), {0xc302c0, (void *)germander_worth}, AU(c303c0, AuAny, AuX, AuW), {0xc30cc0, (void *)germander_most_worth}, AU(c30ec0, AuAny, AuX, AuW), AU(c30c80, AuAny, AuX), {0xc3b8e0, (void *)&germander_longer<0xc3b8e0>}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {0x13e69bc}, 40000},
            {0x484880, germander_pressed, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(0x100)), 0u; }, {AU(6a65b0, AuAny, AuW), AU(6b0990, AuAny, AuW), AU(8055c0, AuAny, AuW, AuW), {0x805750, (void *)ra_no_handle}, AUC(a63450, AuAt<AGRIMONY_D + 0x400>), {0xcd79c0, (void *)agrimony_ray}, AUC(44cc40, AuAt<AGRIMONY_E>), {0x48c300, (void *)agrimony_hit}, {0xb5f270, (void *)&agrimony_near<0xb5f270, AGRIMONY_B + 0x200>}, AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AUF(8bc480, AuYes, AuW, AuX), {0x8c5360, (void *)agrimony_land_met}, AU(483ec0, AuMaybe<AGRIMONY_E + 0x200>, AuW), AU(849d20, AuMaybe<AGRIMONY_E + 0x300>, AuW), {0x483f00, (void *)&germander_half<0x483f00, AGRIMONY_E + 0x400>}, {0x483fa0, (void *)&germander_half<0x483fa0, AGRIMONY_E + 0x500>}, {0x5d4940, (void *)&germander_half<0x5d4940, AGRIMONY_E + 0x400>}, {0x483fd0, (void *)&germander_half<0x483fd0, AGRIMONY_E + 0x600>}, AU(41b160, AuNo, AuW), AU(4842e0, AuAny, AuW, AuW)}, {0x13429a8, 0x12f83f0, 0x1311650, 0x12f0088, 0x130b5c8, 0x13cead8, 0x1342708}, 60000},
            {0x6b0ea0, germander_window, nothing, {AU(6af2e0, AuAny, AuW), AU(6b0740, AuAny, AuW), {0x6ad560, (void *)&betony_point<0x6ad560, 2>}, AUF(6af460, AuAny, AuW, AuB, AuW, AuW), AU(6ae2f0, AuAny, AuW), {0x6b0e30, (void *)germander_child_ended}, AU(6ae7c0, AuAny, AuW, AuIn<2>), AU(bd1880, AuAny, AuW), AU(6a1df0, AuAny, AuW), AUC(bce010, AuAny, AuW), AUC(bce000, AuAny, AuW)}, {0x12f83f0, 0x10ef244, 0x10ef274, 0x1305cec, 0x1305d34, 0x1305d1c, 0x1305d20, 0x1305d24, 0x1305d28, 0x1305d2c, 0x1305d30}, 40000},
            {0x813910, germander_shadows, [](void *fn) { return ((void(__thiscall *)(void *, U, U, void *))fn)(AU_SELF, *arena<U>(0x100), *arena<U>(0x104), arena<void>(0x110)), 0u; }, {{0xbe7450, (void *)germander_rect}, AU(80e260, AuFirst, AuW), AU(811be0, AuAny, AuW, AuIn<7>, AuW, AuW, AuW), {0x80e1a0, (void *)&germander_place_of<0x80e1a0>}, {0x80e200, (void *)&germander_place_of<0x80e200>}, {0x80fcc0, (void *)germander_with}, AU(813280, AuAny, AuW, AuW, AuW), AU(8133c0, AuAny, AuW, AuW), {0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {0x130ac58, 0x130ac90, 0x130ac94}, 60000},
            {0x8d68e0, germander_old_land, [](void *fn) { return ((void(__thiscall *)(void *, U, void *, U))fn)(AU_SELF, *arena<U>(0x60), arena<void>(GERMANDER_B), 0), 0u; }, {{0x809210, (void *)germander_stream}, {0x8c8ba0, (void *)germander_land_made}}, {0x1339fb4, 0x10edc58}, 30000},
            {0x8f9db0, germander_paid, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, 0), 0u; }, {AUC(40a090, AuAt<0x14b00>), AU(800860, AuAny, AuW), AU(6c2e80, AuAny, AuW, AuW), AUC(6c1da0, AuAt<0x14a40>), AU(6bce00, AuYes, AuW, AuW, AuW, AuW, AuW), AUF(8fb270, AuAny, AuB, AuB, AuW, AuW)}, {0x1311650, 0x10f0ab4, 0x1305dd8}, 30000},
            {0x85f4f0, germander_built, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__fastcall *)(void *, void *, void *, void *, U, U, U))fn)(arena<void>(GERMANDER_A), arena<void>(GERMANDER_B), arena<void>(GERMANDER_A + 0x40), arena<void>(GERMANDER_B + 0x40), a[0], a[1], a[2]) & 0xff; }, {AUC(5bd2f0, AuAt<GERMANDER_E + 0x100>), {0xcdeb10, (void *)germander_shape_of}, {0x827530, (void *)germander_square_in}, {0x85cc50, (void *)germander_posed}, {0xcdc480, (void *)germander_meets}, {0x85eee0, (void *)germander_plainly}}, {}, 40000},
            {0x736d50, germander_followed, nothing, {{0x72d2d0, (void *)germander_off}, AU(800860, AuAny, AuW), AU(5316a0, AuUpTo<9>, AuW, AuW), {0x5362b0, (void *)germander_begins}, AU(7291e0, AuYes, AuW, AuB, AuW), AU(728d70, AuAny, AuW, AuB), AU(8055c0, AuAny, AuW, AuW), {0x805700, (void *)nt_handle}, {0x805750, (void *)ra_no_handle}, AUC(40a010, AuAt<GERMANDER_E + 0x400>), {0xbcdfd0, (void *)re_alloc}, AUC(bce010, AuAny, AuW)}, {0x10ef72c, 0x12f51b4}, 40000},
            {0x419510, germander_outlines, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(GERMANDER_A)), 0u; }, {AU(be79b0, AuAny, AuX, AuW, AuW), AU(be88b0, AuAny, AuX), AU(be8230, AuAny, AuX, AuW, AuW), {0xbe82b0, (void *)germander_found}, {0xbe8400, (void *)germander_first_edge}, AU(418f00, AuAny, AuX, AuW), AU(417d70, AuFirst, AuW, AuW), AU(419070, AuAny, AuW, AuW, AuW, AuW), AU(4180e0, AuAny, AuW, AuW), AU(4188f0, AuAny, AuW), {0xbcdfc0, (void *)re_alloc}, AUC(bce000, AuAny, AuW)}, {}, 40000},
            {0xbc34f0, germander_model, [](void *fn) { return ((void(__thiscall *)(void *, void *, U))fn)(AU_SELF, arena<void>(0x180), *arena<U>(0x60)), 0u; }, {AU(be40b0, AuAny, AuW), AU(be4090, AuAny, AuW, AuW), {0xbe5020, (void *)germander_reads}, AUC(bce1d0, AuAt<GERMANDER_A>), AU(bc2ef0, AuAny, AuW, AuW, AuW, AuW), {0xbce020, (void *)germander_text_room}, AU(bce060, AuAny, AuW), {0xc2fb10, (void *)germander_named}, {0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)re_alloc}}, {0x13d0a44, 0x13d0a48, 0x13d0a4c, 0x13e6998}, 20000},
            {0x844c40, germander_cars, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, void *, U, U, void *, U))fn)(AU_SELF, arena<void>(GERMANDER_B), a[0], a[1], arena<void>(GERMANDER_D), a[2]); }, {AU(845e90, AuAny, AuW), {0x84c160, (void *)germander_car}, AU(84cff0, AuFirst, AuW, AuW, AuW, AuW, AuW), AU(800860, AuAny, AuW), AU(846af0, AuAny, AuW, AuW, AuW, AuW), AUF(5cf7b0, AuMaybe<GERMANDER_E>, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(5d1080, AuMaybe<GERMANDER_B + 0x80>, AuW, AuW), {0x8446d0, (void *)germander_numbers}, {0xbcdfc0, (void *)re_alloc}}, {0x12f54e0}, 40000},
            {0x6aed50, germander_asked, [](void *fn) { return ((U(__thiscall *)(void *, void *, void *))fn)(AU_SELF, arena<void>(GERMANDER_A), arena<void>(0x100)) & 0xff; }, {}, {0x12f83f0}, 60000},
            {0xbfe920, germander_rooms, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]); }, {{0xbdd640, (void *)germander_pool_longer}, {0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)re_alloc}}, {}, 40000},
        });
    }
#endif
