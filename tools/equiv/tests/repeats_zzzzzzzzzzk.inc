// More of the larger ones (forever/src/rewrite/repeats_zzzzzzzzzzk.cpp).
#if EQUIV_PART == 1
// a shape looked at
static U *__thiscall b242_colour(U *to, U a, U b, U c, U d) { for (U its : {a, b, c, d}) dev_note(0x402c40, its); *to = dev_next(); return to; }
static void b242_place(U tag, const U *place) { for (U k = 0; k < 3; k++) dev_note(tag, place[k]); }
static void __thiscall b242_dot(U self, const U *place, U size, const U *colour) { h6_note<0x482160>(self, size, *colour), b242_place(0x482160, place); }
static void __thiscall b242_line(U self, const U *from, const U *to, U colour, U other) { h6_note<0x481620>(self, colour, other), b242_place(0x481620, from), b242_place(0x481620, to); }
static void __thiscall b242_number(U, U number, const U *place) { dev_note(0x44a200, number), b242_place(0x44a200, place); }
static void b242_shape(Rng &r) {
    b233_begin(r, 0), rpv_global(0x1103b9c) = (U)(r.range(0, 20) != 0), *arena<uint8_t>(IC_SELF + 0x315) = (uint8_t)(r.range(0, 20) != 0), ic_self(0x310) = (U)r.range(0, 9), au_floats(r, IC_SELF + 0x380, IC_SELF + 0x3f0, 9);
    for (U k = 0; k < 2; k++) {
        const U shape = B235_A + k * 0x200, outline = shape + 0x80;
        ic_self(0x328 + k * 4) = ic_p(shape), au_floats(r, shape + 0x10, shape + 0x1c, 9), *arena<U>(shape + 0x20) = ic_p(outline), au_floats(r, shape + 0x100, shape + 0x200, 9);
        *arena<U>(outline) = ic_p(shape + 0x100), *arena<U>(outline + 8) = (U)r.range(-1, 4), *arena<U>(outline + 0xc) = ic_p(shape + 0x120), *arena<U>(outline + 0x14) = (U)r.range(-1, 3), *arena<U>(outline + 0x18) = ic_p(shape + 0x150), *arena<U>(outline + 0x20) = (U)r.range(-1, 3);
    }
}
// someone else followed
struct B242Ref { U words[5]; };
static void __thiscall b242_does(U self, U what, B242Ref b, B242Ref a) { h6_note<7004640>(self, what), nt_plain_gone(a.words), nt_plain_gone(b.words); }
static U __thiscall b242_middle(U self, U area, uint8_t *x, uint8_t *z) { h6_note<0xb99db0>(self, area), *x = (uint8_t)(dev_next() % 9), *z = (uint8_t)(dev_next() % 9); return (dev_next() & ~0xffu) | (dev_next() % 4 != 0); }
static U __thiscall b242_at(U self, float *to) { dev_note(0x726930, self); for (U k = 0; k < 3; k++) to[k] = rpx_float(); return (U)(uintptr_t)to; }
static float __fastcall b242_eyes(U x, U z, U a) { dev_note(0x7b05e0, x), dev_note(0x7b05e0, z), dev_note(0x7b05e0, a); return rpx_float(); }
static U __fastcall b242_gate(U i) { dev_note(0x708970, i); return ic_p(B235_C + i % 4 * 0x200); }
static U __cdecl b242_gates() { dev_note(0x708960, 1); return *arena<U>(0x80); }
static U __fastcall b242_looks(U gate) { dev_note(0x833850, gate); return gate + 0x100; }
static void b242_followed(Rng &r) {
    b233_begin(r, 1), b235_land(r), nt_handles(), rpv_global(0x1309020) = 1, rpv_global(0x13064a0) = 2, rpv_global(0x12f83f0) = ic_p(B235_B), *arena<U>(B235_B + 0xdc) = ic_p(B235_B + 0x200), au_floats(r, B235_B + 0x200, B235_B + 0x300, 99), *arena<U>(0x80) = (U)r.range(0, 4);
    for (U k = 0; k < 2; k++) {   // who was there and who is now: each says itself what it is
        const U who = B235_A + k * 0x600, block = 0x200 + k * 0x40;
        rsr_ref(r, k ? 0x300 : IC_SELF + 0x138, 0, 0, block);
        *arena<U>(block + 0xc) = ic_p(who), *arena<U>(who + 0x14) = 0;
        rpq_table(who, B235_T + k * 0x100, {{4, (void *)rsr_class}, AUV(0, 7004641, AuAny, AuW, AuW), {0xe0, (void *)b242_does}, AUV(0xc8, 7004642, AuAny, AuW)});
        *arena<U>(who + 0x18) = ic_p(who + 0x500), *arena<U>(who + 0x1c) = 3;
        for (U n = 0; n < 3; n++) *arena<U>(who + 0x500 + n * 4) = r.range(0, 3) ? ic_p(who + 0x520) : 0;
        *arena<U>(who + 0x530) = 0, au_floats(r, who + 0x80, who + 0x8c, 9), *arena<U>(who + 0x190) = (U)r.range(2, 4);
    }
    if (r.range(0, 4) == 0) *arena<U>(0x20c) = 0;
    const U ref = IC_SELF + 0x134;
    rpq_table(ref, B235_T + 0x40, {AUV(0, 7004643, AuAny, AuW)}), ic_self(0x138) = ic_p(0x200), *arena<U>(ref + 8) = ic_p(0x340), *arena<U>(ref + 0xc) = ic_p(0x350), *arena<U>(0x344) = ic_p(ref + 8), *arena<U>(0x350) = ic_p(ref + 8);
    *arena<U>(0x60) = r.range(0, 5) ? ic_p(B235_A + (r.range(0, 9) ? 0x600 : 0)) : 0;
    ic_self(0x130) = aspen_or_none(r, B235_D), *arena<uint8_t>(IC_SELF + 0x176) = (uint8_t)r.range(0, 1), *arena<uint8_t>(IC_SELF + 0x148) = (uint8_t)(r.range(0, 3) == 0);
    for (U k = 0; k < 4; k++) { const U at = B235_C + k * 0x200; *arena<U>(at + 0x1ac) = (U)r.range(0, 5); for (U n = 0; n < 4; n++) *arena<U>(at + 0x64 + n * 4) = r.range(0, 1) ? ic_p(at + n) : 0; }
}
// marks on squares
static U __thiscall b242_named(U self, U **name) { dev_note(0xbdf160, self), re_note_bytes(0xbdf160, *name); return dev_next(); }
static U __thiscall b242_mark(U self, U what) { h6_note<0x409e00>(self, what); return dev_next() % 9 ? dev_next() : ~0u; }
static void b242_marks(Rng &r) {
    b233_begin(r, 0), b237_land(r), *arena<uint8_t>(B235_L + 0x84) = *arena<uint8_t>(B235_L + 0x85) = (uint8_t)r.range(4, 8), rpv_global(0x13d0e04) = r.next(), rpv_global(0x1306194) = aspen_or_none(r, B235_B), rpv_global(0x10ff9c4) = r.next();
    for (U k = 0; k < 4; k++) rpv_global(0x10ef624 + k * 4) = r.next(), ic_self(0x98 + k * 4) = aspen_or_none(r, B235_C + k);
    for (U k = 0; k < 64; k++) *arena<uint8_t>(B235_L + 0x100 + k * 0x18 + 0x12) = (uint8_t)(r.range(0, 1) ? r.range(0, 7) : r.range(0, 1) * 4 + 1);
    ic_self(0x60) = aspen_or_none(r, B235_D), *arena<uint16_t>(IC_SELF + 0x66) = (uint16_t)r.next(), ic_self(0x6c) = 6, ic_self(0x70) = 5, ic_self(0x94) = ic_p(B235_A);
    for (U k = 0; k < 2; k++) for (U n = 0; n < 2; n++) { const int from = r.range(0, 3); ic_self(0x74 + k * 0x10 + n * 4) = (U)from, ic_self(0x7c + k * 0x10 + n * 4) = (U)r.range(from - 1, from + 2 > 4 ? 4 : from + 2); }
    for (U k = 0; k < 40; k++) *arena<U>(B235_A + k * 4) = r.range(0, 1) ? ~0u : r.next() >> 1;
}
// track tried by a car
static U __thiscall b242_bone(U self, U **name) { dev_note(7004644, self), nb_note(7004644, *name); return dev_next() % 5 - 1; }
static U __thiscall b242_pose(U self, float *to, U bone) { h6_note<7004645>(self, bone); for (U k = 0; k < 16; k++) to[k] = rpx_float(); return (U)(uintptr_t)to; }
static void __thiscall b242_square(float *turn, const U *ahead, const U *up) { b242_place(0xbedac0, ahead), b242_place(0xbedac0, up), b242_place(0xbedac0, (U *)turn), b242_place(0xbedac0, (U *)turn + 4), b242_place(0xbedac0, (U *)turn + 8); for (U k = 0; k < 11; k++) if (k % 4 != 3) turn[k] = rpx_float() / 9; }
static U __fastcall b242_speed(U self) { dev_note(0x5c0120, self); return dev_next() % 3; }
static void __thiscall b242_cleared(U self) { dev_note(0x939950, self); }
static U __thiscall b242_tried(U self, U car, U a) { h6_note<0x939ee0>(self, car, a); *(U *)(uintptr_t)(car + 0x60) = dev_next() % 9 ? 0xd : 3; ic_self(0x14) = dev_next() % 3; return (dev_next() & ~0xffu) | (dev_next() % 9 != 0); }
static U __thiscall b242_car(U room, U a) { h6_note<0x577ac0>(room, a), *(U *)(uintptr_t)room = ic_p(B235_T + 0x100), *(U *)(uintptr_t)(room + 0x60) = dev_next() % 5 ? 0xd : 2; return room; }
static U *__cdecl b242_memory(U size) { return (U *)re_alloc(size); }
static void b242_track(Rng &r) {
    b233_begin(r, 1), rpv_global(0x12f5608) = 1, rpv_global(0x130b5c8) = 2;
    const U piece = B235_A;
    rsr_ref(r, 0x300, ic_p(piece), 1, 0x200), ic_self(0x3c) = ic_p(0x200), rpq_table(0x210, B235_T, {{4, (void *)rsr_class}});
    rpq_table(piece + 0x40, B235_T + 0x200, {AUV(0x94, 7004646, AuAt<B235_B>, AuW)}), *arena<U>(B235_B + 0x20) = ic_p(B235_B + 0x40), *arena<U>(B235_B + 0x24) = ic_p(B235_B + 0x50);
    for (U k = 0; k < 2; k++) *arena<U>(B235_B + 0x40 + k * 0x10) = (U)r.range(1, 4), *arena<U>(B235_B + 0x44 + k * 0x10) = ic_p(B235_B + 0x100 + k * 0x100);
    au_floats(r, B235_B + 0x100, B235_B + 0x300, 9);
    *arena<uint8_t>(piece + 0x190) = (uint8_t)r.range(0, 1), rsr_ref(r, piece + 0x98, ic_p(B235_C), 2, 0x240), rpq_table(0x250, B235_T, {{4, (void *)rsr_class}});
    *arena<U>(B235_C + 0x84) = ic_p(B235_C + 0x200), rpq_table(B235_C + 0x208, B235_T + 0x300, {{0, (void *)b242_bone}, {8, (void *)b242_pose}}), au_floats(r, B235_C + 0xf0, B235_C + 0x12c, 9);
    rpq_table(0x380, B235_T + 0x100, {AUV(0, 7004647, AuAny, AuW, AuW), AUV(0x44, 7004648, AuAny, AuW, AuW)});
    *arena<float>(IC_SELF + 0x64) = (float)r.range(0, 2), *arena<U>(0x60) = (r.next() & ~0xffu) | (U)r.range(0, 1), ic_self(0xc) = ic_p(B235_D + 0x100), ic_self(0x14) = (U)r.range(0, 2);
    for (U k = 0; k < 12; k++) *arena<U>(B235_D + 0xf0 + k * 4) = (U)r.range(0, 3);
    *(float *)&rpv_global(0x10f0c60) = r.real(0, 2), *(float *)&rpv_global(0x10f0c64) = r.real(2, 9), *(float *)&rpv_global(0x10f0c50) = r.range(0, 5) ? r.real(0, 1) : 0, *(float *)&rpv_global(0x10f0c54) = r.real(0.1f, 0.5f);
}
// what is shot
static U b242_hit(U tag, U self, const U *place, const U *way, float *to) { dev_note(tag, self), b242_place(tag, place), b242_place(tag, way), *to = (float)(dev_next() % 12) / 3; return dev_next() % 2 ? ic_p(B235_B + dev_next() % 2 * 0x40) : 0; }
static U __thiscall b242_thing(U self, const U *place, const U *way, float *to, U a) { dev_note(0xb75570, a); return b242_hit(0xb75570, self, place, way, to); }
static U __thiscall b242_person(U self, const U *place, const U *way, float *to, U a) { dev_note(0x7b9bb0, a); return b242_hit(0x7b9bb0, self, place, way, to); }
static U __thiscall b242_tree(U self, const U *place, const U *way, float *to, U *a, U *b) { for (U k = 0; k < 2; k++) dev_note(0x48c300, a[k]), dev_note(0x48c300, b[k]), a[k] = dev_next(), b[k] = dev_next(); return b242_hit(0x48c300, self, place, way, to); }
static U __thiscall b242_ground(U self, const U *place, const U *way, float *to, U *where, uint8_t *a, uint8_t *b, uint8_t *c, U d) {
    dev_note(0x8c5360, where[3]), dev_note(0x8c5360, d);
    for (U k = 0; k < 3; k++) where[k] = dev_next();
    *a = *b = *c = 1;
    return (dev_next() & ~0xffu) | (b242_hit(0x8c5360, self, place, way, to) != 0);
}
static U __thiscall b242_sound(U *room, U a, U b, U c, U d) {
    h6_note<0x47cee0>((U)(uintptr_t)room, a, b, c, d);
    for (U k = 0; k < 16; k++) room[k] = dev_next() % 2;
    room[3] = dev_next(), room[17] = (U)(uintptr_t)re_text("before");
    return (U)(uintptr_t)room;
}
static void b242_people(U self, U a) { h6_note<0x7b6180>(self, a), rpv_global(0x1306cd0) = ic_p(B235_C); }
static void __thiscall b242_people_made(U self, U a) { b242_people(self, a); }
static void b242_shot(Rng &r) {
    b233_begin(r, 1), b235_land(r), rpq_table(IC_SELF, B235_T, {AUV(0, 7004649, AuAny, AuW, AuW)}), *arena<float>(0x60) = r.range(0, 9) ? r.real(0, 2) : 0, rpv_global(0x13ceee8) = r.next(), rpv_global(0x1306cd0) = aspen_or_none(r, B235_C), rpv_global(0x12f4634) = aspen_or_none(r, B235_D), rpv_global(0x12f9a5c) = r.next();
    au_floats(r, IC_SELF + 0x10, IC_SELF + 0x1c, 9), au_floats(r, IC_SELF + 0x20, IC_SELF + 0x2c, 5), *arena<float>(IC_SELF + 0x30) = r.real(0, 12), *arena<uint8_t>(IC_SELF + 0x34) = (uint8_t)(r.range(0, 3) == 0), ic_self(0x8c) = r.next();
    if (r.range(0, 5) == 0) for (U k = 0; k < 3; k++) *arena<float>(IC_SELF + 0x20 + k * 4) = 0;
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
            {0x926780, b242_shape, b233_alone, {{0x402c40, (void *)b242_colour}, AUC(481560, AuAt<B235_E>), {0x482160, (void *)b242_dot}, {0x481620, (void *)b242_line}, AU(449580, AuAny, AuX), {0x44a200, (void *)b242_number}, AU(44ac40, AuAny, AuX), AU(44b890, AuAny, AuX), AU(474580, AuAny, AuW)}, {0x1103b9c}, 40000},
            {0x7b1ba0, b242_followed, b233_one, {B235_TEXTS, B235_LAND, AU(7e4940, AuFirst, AuW), AUC(491140, AuAny), AU(b99d60, AuAny, AuW), {0xb99db0, (void *)b242_middle}, AU(7b0750, AuAt<B235_E>, AuW), {0x708960, (void *)b242_gates}, {0x708970, (void *)b242_gate}, AU(7089e0, AuFirst, AuW), {0x833850, (void *)b242_looks}, {0x726930, (void *)b242_at}, AU(7b1750, AuAny, AuW), {0x805700, (void *)nt_handle}, {0x805750, (void *)ra_no_handle}, AU(8055c0, AuAny, AuW, AuW), AU(7e4180, AuAny, AuW), {0x475180, (void *)b238_chance}, AU(7cd220, AuAny, AuW, AuW, AuW), {0x7b05e0, (void *)b242_eyes}, AU(7e4140, AuAny, AuW), AU(7e4030, AuAny, AuW, AuIn<3>, AuW, AuW)}, {0x1309020, 0x13064a0, 0x12f83f0, 0x1311650}, 80000},
            {0x704160, b242_marks, b233_alone, {B235_TEXTS, B235_LAND, AU(bd1420, AuYes, AuW, AuW), {0xbcfb10, (void *)b239_from}, {0xbdf160, (void *)b242_named}, AU(cc1f30, AuFirst, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AUC(708520, AuAt<B235_B>), AU(7096e0, AuAny, AuW, AuW, AuW, AuW, AuW), {0x409e00, (void *)b242_mark}, AU(409c80, AuAny, AuW, AuW), AU(408630, AuAny, AuW, AuW, AuIn<3>), AU(408750, AuAny, AuW, AuW, AuW, AuW), AU(4087c0, AuAny, AuW, AuW, AuW), AU(4473c0, AuAny, AuW)}, {0x13d0e04, 0x1306194, 0x10ff9c4, 0x10ef624, 0x10ef628, 0x10ef62c, 0x10ef630, 0x1311650}, 60000},
            {0x93b5f0, b242_track, b233_one, {B235_TEXTS, {0xbcf850, (void *)nb_text_from}, {0x5c0120, (void *)b242_speed}, {0x939950, (void *)b242_cleared}, AU(5bffe0, AuAny, AuW), AU(5d4870, AuAny, AuW), AU(59acc0, AuAny, AuW), AU(5c20a0, AuAny, AuW, AuW), {0xbedac0, (void *)b242_square}, {0x577ac0, (void *)b242_car}, AU(577bd0, AuAny, AuW, AuW, AuW, AuW), {0x939ee0, (void *)b242_tried}, AU(9399a0, AuAny, AuW)}, {0x12f5608, 0x130b5c8, 0x10f0c60, 0x10f0c64, 0x10f0c50, 0x10f0c54}, 60000},
            {0xb03590, b242_shot, [](void *fn) { return ((void(__thiscall *)(void *, float))fn)(AU_SELF, *arena<float>(0x60)), 0u; }, {B235_TEXTS, B235_LAND, {0xbcf850, (void *)nb_text_from}, {0xb75570, (void *)b242_thing}, {0x7b6180, (void *)b242_people_made}, {0x7b9bb0, (void *)b242_person}, AU(48a400, AuFirst, AuW), {0x48c300, (void *)b242_tree}, {0x8c5360, (void *)b242_ground}, AU(44c990, AuMaybe<B235_B>, AuW), AU(b34dd0, AuAny, AuW), AU(40da20, AuMaybe<B235_B>, AuW), AU(7c44a0, AuAny, AuW), {0x47cee0, (void *)b242_sound}, AU(ce4770, AuAny, AuW, AuW), {0xbedac0, (void *)b242_square}, AU(869400, AuAny, AuW, AuIn<16>)}, {0x13ceee8, 0x1306cd0, 0x12f4634, 0x12f9a5c, 0x1311650}, 80000},
        });
    }
#endif
