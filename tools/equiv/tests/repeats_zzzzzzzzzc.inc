// A model as the time goes (forever/src/rewrite/repeats_zzzzzzzzzc.cpp).
#if EQUIV_PART == 1
enum : U { GOOSEGRASS_KIND = 0x14000, GOOSEGRASS_RING = 0x14120, GOOSEGRASS_MOTIONS = 0x14200, GOOSEGRASS_BONES = 0x14400, GOOSEGRASS_LAMPS = 0x14800, GOOSEGRASS_SPLASHES = 0x14a00, GOOSEGRASS_SMOKES = 0x14a80, GOOSEGRASS_JETS = 0x14b00, GOOSEGRASS_HOUR = 0x14c00, GOOSEGRASS_WATER = 0x14d00, GOOSEGRASS_POOL = 0x14e00, GOOSEGRASS_VIEW = 0x14f00 };
static U __thiscall goosegrass_room(U *self, U many) { h6_note<0x417c20>((U)(uintptr_t)self, many); return self[1] = many, dev_next(); }
static void goosegrass_spot(Rng &r, U at) { *arena<U>(at) = ic_p(GOOSEGRASS_BONES + (U)r.range(0, 7) * 0x40), apt_byte(r, at + 4, 1); }
static void goosegrass_model(Rng &r) {
    strewn_args(r, 1), comfrey_loud(r);
    *arena<float>(0x60) = tarragon_float(r, 0.5f);
    ic_self(0x14) = r.next(), ic_self(0xc) = ic_p(GOOSEGRASS_KIND), ic_self(0x4c) = r.range(0, 2) ? 0 : r.next(), ic_self(0xf4) = ic_p(0x14100), apt_byte(r, IC_SELF + 0xf9, 1);
    // what it is made of, and how it moves
    *arena<U>(GOOSEGRASS_KIND) = r.next(), *arena<float>(GOOSEGRASS_KIND + 4) = r.real(0, 3), *arena<U>(GOOSEGRASS_KIND + 0x14) = (U)r.range(-1, 4), *arena<U>(GOOSEGRASS_KIND + 0x18) = ic_p(0x14040);
    for (U k = 0; k < 5; k++) *arena<U>(0x14040 + k * 4) = ic_p(0x14060 + k * 4), *arena<U>(0x14060 + k * 4) = (U)r.range(1, 4), ic_self(0x18 + k * 4) = r.range(0, 3) ? r.next() : ~0u;
    const U rings = (U)r.range(0, 4);
    for (U k = 0; k <= rings; k++) {
        U *const ring = arena<U>(GOOSEGRASS_RING + k * 0x20);
        ring[0] = k < rings ? ic_p(GOOSEGRASS_RING + k * 0x20 + 0x20) : 0, ring[1] = k ? ic_p(GOOSEGRASS_RING + k * 0x20 - 0x20) : ic_p(0x14100), ring[2] = ic_p(GOOSEGRASS_MOTIONS + k * 0x20);
        apt_byte(r, GOOSEGRASS_MOTIONS + k * 0x20 + 0xe, 1);
    }
    *arena<U>(0x14100) = ic_p(GOOSEGRASS_RING);
    au_floats(r, IC_SELF + 0x60, IC_SELF + 0xa0, 2), au_floats(r, IC_SELF + 0xd0, IC_SELF + 0xf0, 1), *arena<float>(IC_SELF + 0xf0) = r.real(0, 1);
    rpv_global(0x12f4b0c) = aspen_or_none(r, 0x15000), rpv_global(0x12f018c) = ic_p(0x15100), rpv_global(0x10ffa14) = ic_p(0x15300);
    au_floats(r, GOOSEGRASS_BONES, GOOSEGRASS_BONES + 0x200, 4);
    for (U k = 0; k < 8; k++) *arena<float>(GOOSEGRASS_BONES + k * 0x40 + 0x3c) = r.range(0, 3) ? 1 : r.real(0, 1);
    // lamps
    const float hour = r.real(0, 1), moment = r.real(0, 0.0012f);
    *arena<float>(GOOSEGRASS_HOUR + 0x4c) = hour, rpv_global(0x1106c54) = aspen_or_none(r, GOOSEGRASS_HOUR);
    *arena<float>(IC_SELF + 0x130) = r.range(0, 1) ? r.real(0, 1) : hour - moment, *arena<float>(IC_SELF + 0x134) = r.range(0, 1) ? r.real(0, 1) : hour + moment;
    apt_byte(r, IC_SELF + 0x138, 1);
    if (r.range(0, 1)) *arena<uint8_t>(IC_SELF + 0x138) = (uint8_t)r.range(0, 1);
    *arena<float>(IC_SELF + 0x13c) = r.real(-0.3f, 0.3f), ic_self(0x104) = ic_p(GOOSEGRASS_LAMPS), ic_self(0x108) = (U)r.range(-1, 4);
    rpv_global(0x1310e98) = r.next(), rpv_global(0x1310e94) = 0, *(float *)0x1310e94 = r.real(0, 1);
    for (U k = 0; k < 4; k++) {
        const U lamp = GOOSEGRASS_LAMPS + k * 0x48;
        apt_byte(r, lamp + 0x34, 2), *arena<U>(lamp + 0x3c) = (U)r.range(0, 4), *arena<float>(lamp + 0x40) = r.real(0.5f, 1.2f), *arena<float>(lamp + 0x44) = r.real(0.7f, 1);
    }
    // splashes, smoke and jets
    ic_self(0x110) = ic_p(GOOSEGRASS_SPLASHES), ic_self(0x114) = (U)r.range(-1, 3), rpv_global(0x133a270) = r.range(0, 7) ? ic_p(GOOSEGRASS_WATER) : 0;
    for (U k = 0; k < 3; k++) goosegrass_spot(r, GOOSEGRASS_SPLASHES + k * 0xc), *arena<float>(GOOSEGRASS_SPLASHES + k * 0xc + 8) = r.real(0, 0.5f);
    *arena<float>(GOOSEGRASS_POOL + 0x30) = r.real(-4, 4);
    ic_self(0x12c) = (U)r.range(0, 4), ic_self(0x124) = (U)r.range(0, 4), ic_self(0x120) = ic_p(0x14ac0), ic_self(0x128) = ic_p(GOOSEGRASS_SMOKES), rpv_global(0x133b4cc) = ic_p(0x15400), au_floats(r, GOOSEGRASS_VIEW, GOOSEGRASS_VIEW + 0x40, 2);
    for (U k = 0; k < 4; k++) {
        goosegrass_spot(r, GOOSEGRASS_SMOKES + k * 8), *arena<U>(0x14ac0 + k * 4) = r.range(0, 1) ? ~0u : r.next() >> 1;
        if (r.range(0, 3) == 0) *arena<U>(GOOSEGRASS_SMOKES + k * 8) = 0;
    }
    ic_self(0x118) = ic_p(GOOSEGRASS_JETS), ic_self(0x11c) = (U)r.range(-1, 4), rpv_global(0x133a380) = ic_p(0x15500);
    for (U k = 0; k < 4; k++) {
        const U jet = GOOSEGRASS_JETS + k * 0x20;
        goosegrass_spot(r, jet), goosegrass_spot(r, jet + 8);
        const bool shut = r.range(0, 3) == 0;
        if (shut) *arena<U>(jet + 8) = *arena<U>(jet), *arena<uint8_t>(jet + 0xc) = *arena<uint8_t>(jet + 4);
        *arena<U>(jet + 0x10) = (U)(r.range(0, 9) ? r.range(0, 2) : r.range(-1, 3)), *arena<float>(jet + 0x14) = r.real(0, 9);
        for (U n = 0; n < 2; n++) *arena<U>(jet + 0x18 + n * 4) = r.range(0, 1) ? ~0u : r.next() >> 1;
    }
    *arena<U>(0x2c) = 0x8000;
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
            {0x868000, goosegrass_model, given, wordy_texts({{0xbcdfc0, (void *)peony_alloc}, AU(864a40, AuAny, AuW, AuW, AuW), AU(860430, AuAny, AuW, AuW, AuW), AUC(bce000, AuAny, AuW), AU(40cd60, AuAny, AuW, AuW, AuW, AuB), AU(40c260, AuAny, AuW, AuW, AuW, AuW), AU(40c2b0, AuAny, AuW, AuW),
                AU(4a0280, AuAny, AuW, AuOut<3>, AuIn<3>), AU(89cfe0, AuAny, AuW, AuW, AuIn<3>), AUC(444090, AuAt<GOOSEGRASS_HOUR>), {0x475180, (void *)chicory_chance}, AU(8625d0, AuAny, AuW, AuW), {0x5a3350, (void *)sweetflag_heard}, AU(bd1880, AuAny, AuX), {0x47d160, (void *)osier_sound}, AU(ce4770, AuAny, AuW, AuW),
                {0x947720, (void *)&rpv_new<0x947720, 0x133a270, 0x178, U, U, U>}, known, AU(941d00, AuMaybe<GOOSEGRASS_POOL>, AuW, AuW, AuW), AU(90f6f0, AuAny, AuW, AuIn<3>, AuW, AuW), {0x417c20, (void *)goosegrass_room}, AU(964e40, AuAny, AuW, AuW, AuW), AU(cd78a0, AuAt<GOOSEGRASS_VIEW>, AuW, AuX), AU(963fa0, AuAny, AuW, AuW, AuIn<3>, AuW),
                AU(94ef60, AuAny, AuW, AuW), AU(950e10, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuW, AuIn<3>, AuW, AuW, AuW, AuW, AuW, AuW, AuW), AU(94ddd0, AuAny, AuW, AuW, AuIn<3>), AU(94df40, AuAny, AuW, AuW, AuIn<3>), AU(94df80, AuAny, AuW, AuW, AuW), AU(94df20, AuAny, AuW, AuW, AuW), AU(94dfa0, AuAny, AuW, AuW, AuW), AU(864da0, AuAny, AuW)}),
                {0x12f4b0c, 0x12f018c, 0x10ffa14, 0x1106c54, 0x1310e98, 0x1310e94, 0x133a270, 0x133b4cc, 0x133a380, COMFREY_LOUD}, 60000},
        });
    }
#endif
