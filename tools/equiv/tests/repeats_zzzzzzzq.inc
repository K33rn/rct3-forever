// The park's money laid out, one who uses a thing by steps, a guest in a queue and on a ride, an animal that wanders (forever/src/rewrite/repeats_zzzzzzzq.cpp).
#if EQUIV_PART == 1
struct BugleText { template <U AT> static void in(U v) { nb_note(AT, *(U **)(uintptr_t)v); } };   // (where a text is kept)
struct BugleRows { template <U AT> static void in(U v) { for (U k = 0; k < 12; k++) if (k % 4 < 3) dev_note(AT, ((U *)(uintptr_t)v)[k]); } };   // (three numbers in each row of four)
template <U N> struct BugleNear { template <U AT> static void in(U v) { au_note<AT>(v); for (U k = 0; k < N; k++) ((float *)(uintptr_t)v)[k] = *arena<float>(IC_SELF + 0x80 + k * 4) + rpx_float() / 300; } };   // (somewhere close to it)
// the money
static float *__thiscall bugle_size(U self, float *to) {
    h6_note<0x70040d5>(self);
    float *const its = dev_next() & 1 ? to : arena<float>(0x1d200);
    for (U k = 0; k < 4; k++) its[k] = rpx_float();
    return its;
}
static void *__cdecl bugle_room(U size) { return dev_note(0xbcdfd0, size), (size == 0x15c || size == 0x118) && dev_next() % 6 == 0 ? nullptr : bistort_whole(size); }
static void bugle_window(Rng &r, U at) { rpq_table(at, swift_table(0), {AUV(0, 70040d6, AuAny, AuW, AuW), {0x20, (void *)bugle_size}}), au_floats(r, at + 0x7c, at + 0x8c, 300); }
static void bugle_money(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 0);
    for (U at = 0xf0, k = 0; at <= 0x144; at += 4, k++) ic_self(at) = ic_p(0x14000 + k * 0x100), bugle_window(r, 0x14000 + k * 0x100);
    for (U k = 0; k < 125; k++) ic_self(0x14c + k * 4) = r.range(0, 3) ? 0 : ic_p(0x14000 + (U)r.range(0, 21) * 0x100);
    ic_self(0x354) = aspen_or_none(r, 0x15700), bugle_window(r, 0x15700), bugle_window(r, 0x15a00), *arena<U>(0x15ad4) = ic_p(0x15c00);
    for (U k = 0; k < 25; k++) *arena<U>(0x15c00 + k * 4) = r.range(0, 8) ? 0 : r.next();
    rpv_global(0x1103c58) = aspen_or_none(r, 0x15d00), *arena<U>(0x15d50) = aspen_or_none(r, 0x15e00), rpq_table(0x15e00, swift_table(1), {AUV(0xcc, 70040d7, AuAt<0x15e40>, AuW)}), rpq_table(0x15e40, swift_table(2), {AUV(4, 70040d8, AuUpTo<1281>, AuW)});
    rpv_global(0x1305dd8) = aspen_or_none(r, 0x15f00), *arena<U>(0x15f84) = r.range(0, 1) ? r.next() : 0, *(float *)&rpv_global(0x1302bd8) = r.real(0.5f, 20), au_floats(r, self + 0x7c, self + 0x8c, 300);
    for (U at : {0x12fc444u, 0x13041b8u, 0x12fb560u, 0x12fc188u}) rpv_global(at) = r.range(0, 3) ? r.next() | 1 : 0;
}
// one who uses a thing
static void bugle_object(Rng &r, U handle, U object, U table, U id, U offset, bool is_there) {   // with one part, or none
    *arena<U>(handle + 0xc) = is_there ? ic_p(object) : 0, rpq_table(object, swift_table(table), {{4, (void *)rsr_class}});
    *arena<U>(object + 4 + 0x14) = ic_p(object + 0x40), *arena<U>(object + 4 + 0x18) = (U)r.range(r.range(0, 9) ? 5 : 0, 6);
    for (U k = 0; k < 6; k++) *arena<U>(object + 0x40 + k * 4) = k == id ? ic_p(object + 0x60) : 0;
    *arena<U>(object + 0x70) = offset;
}
template <U AT> static U __thiscall bugle_pose(U self, float *to) { dev_note(AT, self); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return dev_next(); }
static U __thiscall bugle_next(U self, U what, U from) { return h6_note<0x7cd220>(self, what, from), (dev_next() % 2 || !*arena<U>(0x1400c) || (int)*arena<U>(0x1421c) < 2) ? *(U *)(uintptr_t)(self + 0x190) = what : 0u, dev_next(); }
static float bugle_since(Rng &r, U move) { return r.range(0, 5) ? r.range(0, 3) ? r.real(0, 5) : ((const float *)0xfc35d8)[move] : 0; }
static void bugle_steps(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = r.real(0, 2), au_floats(r, self + 0x50, self + 0x90, 20), rpv_global(0x13d01dc) = 1, quick_link(0x1bc, 0);
    rpq_table(self, swift_table(3), {AUV(0xdc, 70040d9, AuAny, AuW)}), ic_self(0x194) = (U)(r.range(0, 9) ? r.range(0, 5) : r.range(-1, 8)), ic_self(0x190) = (U)r.range(0xc, 0xf), ic_self(0x51c) = (U)r.range(0, 3);
    ic_self(0x1c0) = ic_p(0x14000), bugle_object(r, 0x14000, 0x14200, 0, 1, 0x100, r.range(0, 7) && (ic_self(0x194) || r.range(0, 2) == 0));
    const U move = r.range(0, 1) ? (U[]){0x14d, 0x14e, 0x157, 0x158}[r.range(0, 3)] : (U)r.range(0, 0x15b);
    ic_self(0xb8) = move, *arena<float>(self + 0xbc) = bugle_since(r, move), *arena<float>(self + 0x118) = r.real(0, 3);
    ic_self(0x510) = ic_p(0x15000), ic_self(0x518) = (U)r.range(-1, 3), bugle_object(r, 0x14040, 0x14400, 1, 1, 0x100, r.range(0, 5));
    for (U k = 0; k < 3; k++) *arena<U>(0x15004 + k * 0x1c) = ic_p(0x14040), *arena<U>(0x15014 + k * 0x1c) = aspen_or_none(r, 0x15100), apt_set(0x15018 + k * 0x1c, (uint8_t)r.range(0, 1));
    rpv_global(0x1306c68) = aspen_or_none(r, 0x15200), rpq_table(0x15240, swift_table(2), {AUV(0xe0, 70040e2, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW)});
    rpv_global(0x1311650) = aspen_or_none(r, 0x15300), *arena<U>(0x15354) = r.next(), *arena<U>(0x15f64) = (U)r.range(3, 5), *arena<U>(0x15f68) = (U)r.range(3, 5), *arena<U>(0x15f6c) = ic_p(0x16000);
    for (U k = 0; k < 25; k++) if (r.range(0, 4) == 0) *arena<U>(0x16000 + k * 0x18) = ~0u;
}
// a guest in a queue
static U bugle_part(U n) { return n ? ic_p((U[]){0x15000, 0x15200, 0x15400}[(n - 1) % 3]) : 0; }
static U __thiscall bugle_square(U self, const U *place, float *height) {
    h6_note<0x71b370>(self, place[0], place[1], place[2], height != nullptr);
    if (height) *height = rpx_float();
    return dev_next() % 7 ? bugle_part(dev_next() % 3 ? 1 : 3) : 0;
}
template <U AT, U ODDS> static U __fastcall bugle_path(U of) { return dev_note(AT, of), dev_next() % ODDS ? bugle_part(1 + dev_next() % 3) : 0; }
static float *__thiscall bugle_middle(U self, float *to, U side, U how_far) {
    h6_note<0x726a10>(self, side & 0xff, how_far);
    float *const its = dev_next() & 1 ? to : arena<float>(0x1d200);
    for (U k = 0; k < 3; k++) its[k] = rpx_float();
    return its;
}
static U __thiscall bugle_joins(U self, U guest, U entrance, uint8_t *is_there) { return h6_note<0x535cc0>(self, guest, entrance, *is_there), *is_there = (uint8_t)(dev_next() & 1), (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static float __fastcall bugle_height(const U *place, U paths, U grid) { return h6_note<0x7c22e0>(paths, grid, place[0], place[1], place[2]), *arena<float>(IC_SELF + 0x84) + rpx_float() / 300; }
static U __thiscall bugle_way_out(U self, U entrance) { return h6_note<0x5316a0>(self, entrance), *arena<U>(0x70); }
static U __fastcall bugle_queue(U path) { return dev_note(0x7291a0, path), dev_next() % 6 ? ic_p(0x15800) : dev_next(); }
static void bugle_ref(Rng &r, U at, U object, bool is_there) {   // (its part known already, or found: the one object's part of that kind)
    *arena<U>(at + 4) = ic_p(0x14040), *arena<U>(at + 0x14) = is_there ? ic_p(object) : 0, apt_set(at + 0x18, (uint8_t)(r.range(0, 3) ? 1 : 0));
}
static void bugle_guest(Rng &r) {
    const U self = IC_SELF, step = (U)(r.range(0, 2) ? r.range(0, 2) : r.range(0, 8));
    strewn_args(r, 1), nt_handles(), *arena<float>(0x60) = r.real(0, 1), au_floats(r, self + 0x50, self + 0x90, 20), rpv_global(0x12f51b4) = 1, rpv_global(0x1309020) = 2, rpv_global(0x12f4e84) = 2, rpv_global(0x130b5c8) = 2;
    rpq_table(self, swift_table(3), {AUV(0x13c, 70040da, AuAny, AuW), AUV(0x130, 70040db, AuAny, AuW, AuW)}), ic_self(0x190) = (U)(r.range(0, 11) ? 7 : r.range(0, 8)), ic_self(0x194) = step;
    ic_self(0x1c0) = ic_p(0x14000), bugle_object(r, 0x14000, 0x14200, 0, 1, 0x100, r.range(0, 19));
    *arena<U>(0x14370) = r.range(0, 9) ? 2 : (U)r.range(0, 3), rpq_table(0x14300, swift_table(4), {{0x68, (void *)&au_this<0x70040dc, AuMaybe<0x15000>, AuW, AuW>}, AUV(0xe0, 70040dd, AuMaybe<0x17000>, AuW, AuW)});
    rpq_table(0x14440, swift_table(5), {{0x3c, (void *)&rsr_says<0x70040de, 20>}, {0x5c, (void *)&rsr_says<0x70040df, 20>}});
    bugle_object(r, 0x14040, 0x14600, 1, 2, 0x200, r.range(0, 9)), *arena<U>(0x1461c) = 6, *arena<U>(0x14648) = ic_p(0x14660);   // (0x14800: what the other references are to, when they have to find it)
    *arena<U>(0x1404c) = ic_p(0x14600);
    // friends
    ic_self(0x30c) = !step || r.range(0, 7) ? ic_p(0x14e00) : 0, *arena<U>(0x14e00) = ic_p(0x14e10), *arena<U>(0x14e04) = ic_p(0x14e20);
    for (U k = 0; k < 2; k++) {
        *arena<U>(0x14e10 + k * 0x14) = r.range(0, 2) ? r.next() | 1 : 0, *arena<U>(0x14e14 + k * 0x10) = r.range(0, 2) ? r.next() | 1 : 0, *arena<U>(0x14e18 + k * 0x10) = ic_p(0x14e40 + k * 0x20);
        bugle_ref(r, 0x14e40 + k * 0x20, 0x16000 + k * 0x400, true), *arena<float>(0x162d8 + k * 0x400) = r.range(0, 5) ? r.real(-1, 1) : 0.5f;
    }
    *arena<U>(0x14e10) = r.range(0, 2) ? r.next() | 1 : 0, *arena<U>(0x14e24) = r.range(0, 2) ? r.next() | 1 : 0, *arena<float>(0x14ad8) = r.real(-1, 1);
    bugle_ref(r, self + 0x2bc, 0x14800, r.range(0, 2)), rpq_table(0x14800, swift_table(6), {AUV(0x40, 70040e0, AuAny, AuW)});
    // the queue, and the squares by it
    *arena<U>(0x15844) = ic_p(0x15860), *arena<U>(0x15854) = ic_p(0x15870), *arena<U>(0x15860) = r.range(0, 9) ? r.next() | 1 : 0, *arena<U>(0x15874) = r.next() | 1;
    *arena<U>(0x15868) = r.range(0, 14) ? bugle_part(2) : 0, *arena<U>(0x15878) = r.range(0, 14) ? bugle_part(3) : 0;
    for (U its : {0x15000u, 0x15200u, 0x15400u}) {
        rpq_table(its, swift_table(7), {AUV(0x20, 70040e1, AuFloat, AuW)}), apt_set(its + 0xd0, (uint8_t)r.range(0, 5)), apt_set(its + 0xd1, (uint8_t)r.range(0, 5));
        for (U k = 0; k < 6; k++) *arena<U>(its + 0x64 + k * 4) = r.range(0, 5) ? bugle_part(1 + (r.range(0, 2) ? 0 : 2)) : 0;
    }
    au_floats(r, 0x16880, 0x1688c, 20), *arena<U>(0x14b54) = r.next(), *arena<U>(0x15f54) = r.next();
    const U move = (U)r.range(0, 0x40);
    ic_self(0xb8) = move, ic_self(0x318) = r.range(0, 1) ? move : (U)r.range(0, 0x40), ic_self(0x11c) = r.range(0, 1) ? (r.range(0, 1) ? 10 : move) : (U)r.range(0, 0x40);
    *arena<float>(self + 0xbc) = bugle_since(r, move), *arena<float>(self + 0x118) = r.real(0, 3), *arena<float>(self + 0x2d8) = r.real(-1, 1), *arena<float>(self + 0x2dc) = r.real(0, 50), *arena<float>(self + 0x2e0) = r.real(0, 50), ic_self(0x274) = (U)r.range(0, 1);
    // its car, and the way out
    *arena<U>(0x17540) = ic_p(0x17600), *arena<U>(0x17600) = ic_self(0x20) + (r.range(0, 5) ? 0 : 1), *arena<U>(0x17604) = ic_self(0x24) + (r.range(0, 5) ? 0 : 1), *arena<U>(0x17190) = r.range(0, 5) ? 0xe : 0xd;
    *arena<U>(0x70) = aspen_or_none(r, 0x17800), bugle_ref(r, 0x17894, 0x17a00, true), au_floats(r, 0x17af0, 0x17b30, 20), au_floats(r, 0x148f0, 0x14930, 20);
}
// an animal
static U __thiscall bugle_pushed(U self, U thing, U how) { h6_note<0xb63260>(self, thing, how); for (U k = 0; k < 4; k++) *(float *)(uintptr_t)(self + 0x7c + k * 4) = rpx_float(); return dev_next() % 7; }
static void bugle_animal(Rng &r) {
    const U self = IC_SELF;
    strewn_args(r, 1), *arena<float>(0x60) = r.real(0, 1), *arena<U>(0x64) = ic_p(0x14000), au_floats(r, 0x14050, 0x14090, 50), *arena<U>(0x140e4) = ic_p(0x14200);
    for (U at : {0xb0u, 0xbdu, 0xc8u, 0xfdu}) apt_set(self + at, (uint8_t)r.range(0, 1));
    au_floats(r, self + 0x90, self + 0x9c, r.range(0, 5) ? 30 : 0), au_floats(r, self + 0xa0, self + 0xac, 1), *arena<float>(self + 0x74) = r.real(0, 5), *arena<float>(self + 0xb4) = r.range(0, 2) ? r.real(0, 3) : 2.3561945f - 0.005f, *arena<float>(self + 0x100) = r.range(0, 5) ? r.real(0, 2) : 1;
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
            {0x6bacc0, bugle_money, nothing, wordy_texts({{0xbcdfc0, (void *)bugle_room}, AU(6ba6e0, AuAt<0x15a00>, AuX, AuW, AuW), AU(6b1640, AuAny, AuW, AuW, AuW, AuIn<4>), AU(6a9e50, AuAny, AuW, AuW, AuW), AU(6a7910, AuAny, AuW, AuW, AuW), AUC(6c1da0, AuAt<0x15f00>), AU(6abd60, AuAny, AuW, AuW, AuW), AU(67b4f0, AuAny, AuW, BugleText),
              {0xbcf7d0, (void *)nb_text_from_wide}, {0xbd0490, (void *)nb_empty}, AU(6a18b0, AuFirst, AuW, AuW, AuW, AuW), AU(6aae60, AuFirst, AuW, AuW, AuW, AuW), {0x4040f0, (void *)nb_found}, {0xbd1880, (void *)nb_found_gone}, AU(bd14e0, AuAny, AuW, AuW), AUC(440fd0, AuAt<0x15f80>), AU(6ba290, AuAny, AuW, AuW)}),
             {0x1103c58, 0x1305dd8, 0x1302bd8, 0x12fc444, 0x13041b8, 0x12fb560, 0x12fc188}, 20000},
            {0x73ee90, bugle_steps, says_of, {{0xbcdfc0, (void *)bistort_room}, known, handle, let_go, no_handle, along, turned, AU(8d41b0, AuAny, AuW, AuW, AuW), {0x8d63a0, (void *)&rpv_new<0x8d63a0, 0x1311650, 0x98, U, U, U>}, {0x7cd220, (void *)bugle_next}, {0x7e50e0, (void *)scabiosa_way}, {0x7e5100, (void *)&re_struct_gone<0x7e5100>}, AU(73e6b0, AuAny, AuW, AuW), AU(73e180, AuMaybe<0x15100>, AuW, AuIn<1>, AuW),
              {0xb88270, (void *)&bugle_pose<0xb88270>}, {0xb88300, (void *)&bugle_pose<0xb88300>}, AU(7e5190, AuAny, AuW, AuIn<1>), {0x7a70a0, (void *)&rpv_new<0x7a70a0, 0x1306c68, 0x58, U, U, U>}, AU(7a66b0, AuMaybe<0x15240>, AuW), {0x42e030, (void *)&pignut_reference<0x42e030>}, {0x40f6e0, (void *)pignut_reference_to}, AU(b885c0, AuAny, AuW, AuW), AU(7c4970, AuUpTo<4>, AuW, AuW),
              AU(7c2f40, AuNo, AuW, AuIn<3>, AuIn<3>, AuW), AU(b88390, AuAny, AuW), AU(7c2950, AuAny, AuW), {0x8bcc90, (void *)scabiosa_square}, AUC(491140, AuAt<0x15f00>)},
             {0x13d01dc, 0x1306c68, 0x1311650}, 200000},
            {0x7dd270, bugle_guest, given, {known, odds, {0x7cd220, (void *)bugle_next}, AU(7ce720, AuAny, AuW), AU(7622d0, AuAny, AuW), {0x535cc0, (void *)bugle_joins}, AUC(40a010, AuAt<0x14b80>), AUC(40a090, AuAt<0x15f00>), {0x71b370, (void *)bugle_square}, AU(532930, AuMaybe<0x15800>, AuW, AuW), {0x71a900, (void *)&bugle_path<0x71a900, 5>}, {0x52f2f0, (void *)&bugle_path<0x52f2f0, 8>}, {0x7291a0, (void *)bugle_queue},
              AU(7ca7b0, AuMaybe<0x16800>, AuW), {0x726a10, (void *)bugle_middle}, AU(727050, AuAny, AuW, BugleNear<3>, AuW, AuW, AuW), {0x7c22e0, (void *)bugle_height}, AU(7c6280, AuAny, AuW, AuIn<3>, AuW, AuW), AU(7c2970, AuYes, AuW, AuIn<3>, AuW, AuW), AU(7ce8b0, AuAny, AuW, AuW, AuW), AU(7c3100, AuAny, AuW), AU(7c2f90, AuAny, AuW), AU(6b5920, AuUpTo<2>, AuW), AU(536400, AuYes, AuW, AuW, BugleNear<3>, AuB),
              AU(5351e0, AuYes, AuW, AuW, AuOut<16>), AU(5355b0, AuAny, AuW, AuW), AU(7c2f40, AuNo, AuW, AuIn<3>, AuIn<3>, AuW), AU(535450, AuAny, AuW, AuW, AuW, AuW), {0x5316a0, (void *)bugle_way_out}, AU(7dc790, AuAny, AuW, AuW)},
             {0x12f51b4, 0x1309020, 0x12f4e84, 0x130b5c8}, 120000},
            {0xb65d60, bugle_animal, given_two, {known, AUC(40a090, AuAt<0x15f00>), {0xb63260, (void *)bugle_pushed}, AU(bfb0b0, AuAny, AuInOut<3>, AuW, AuW), AUC(4751e0, AuAny), AU(b61800, AuAny, AuW, AuInOut<3>, AuW, BugleRows, AuW), AU(b651d0, AuAny, AuW, AuIn<3>, AuIn<3>, BugleRows, AuIn<3>, AuIn<3>, AuW, AuW, AuW)}, {}, 150000},
        });
    }
#endif
