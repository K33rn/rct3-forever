// What stands along the edges of the park's paths (forever/src/rewrite/repeats_zzzzzzzzzf.cpp).
#if EQUIV_PART == 1
enum : U { CLEAVERS_SQUARES = 0x14000, CLEAVERS_KINDS = 0x14200, CLEAVERS_LAND = 0x14600, CLEAVERS_GRID = 0x14700, CLEAVERS_FENCE = 0x14800, CLEAVERS_DESIGN = 0x14a00, CLEAVERS_MODELS = 0x14b00, CLEAVERS_MADE_OF = 0x15400, CLEAVERS_HEIGHTS = 0x16000 };
static U cleavers_mixed(U a) { a ^= a >> 15, a *= 0x2c1b3c6d, a ^= a >> 12, a *= 0x297a2d39; return a ^ a >> 15; }
// (asked for the same twice it says the same)
static U __thiscall cleavers_ways(U self, U column, U row, U *finder) {
    h6_note<0x48c620>(self, column, row, finder[0], finder[0x74] & 0xff, finder[0x75]);
    const U all = cleavers_mixed(column * 8 + row + *arena<U>(0x80));
    return *(uint8_t *)&finder[0x74] = all % 3 ? 0 : (uint8_t)(all >> 8), dev_next();
}
static U __thiscall cleavers_model(U self, U which) { h6_note<0xba4b90>(self, which); return cleavers_mixed(which + *arena<U>(0x84)) % 9 ? ic_p(CLEAVERS_MODELS + which % 6 * 0x100) : 0; }
static U __fastcall cleavers_placed(float *to, U of, U column, U row, U a, U turn, U b) {
    h6_note<0x85db30>(of, column, row, a, turn, b);
    U all = cleavers_mixed(column * 64 + row * 8 + turn + *arena<U>(0x88));
    for (int k = 0; k < 16; k++) all = cleavers_mixed(all + 1), to[k] = (k & 7) == 1 ? all % 3 ? 0 : (float)((int)(all >> 8 & 15) - 8) * 0.0251f : (float)(all % 1000) / 90;
    return dev_next();
}
static U *__thiscall cleavers_thing(U *self, U look, U a, const U *matrix, U turn, const U *one, const U *other, U b, U c, U d, U e, U f) {
    h6_note<0x86d5e0>((U)(uintptr_t)self, look, a, turn, one[0], one[1], one[2], other[0], other[1], other[2], b, c, d, e, f);
    for (int k = 0; k < 16; k++) self[0x18 + k] = matrix[k];
    const U n = dev_next();
    if (n % 3 == 0) *(float *)&self[0x18 + (n >> 4) % 16] += 0.5f;
    return self;
}
static U *__thiscall cleavers_piece(U *self, U thing, U a, U column, U row, U code, U high) { h6_note<0xba05d0>((U)(uintptr_t)self, thing, a, column, row, code, high); return self[0xc] = thing, self; }
static void *__cdecl cleavers_many(U size) { return dev_note(0xbcdfd0, size), re_alloc(size); }
static void cleavers_paths(Rng &r) {
    strewn_args(r, 4), *arena<U>(0x2c) = 0x8000;
    const int wide = r.range(1, 4), deep = r.range(1, 4), kinds = r.range(1, 4), mostly = r.range(1, 12);   // (some with squares that have the same path all around)
    for (U k = 0; k < 2; k++) *arena<U>(0x60 + k * 4) = (U)(r.range(0, 2) ? 0 : r.range(-2, 1)), *arena<U>(0x68 + k * 4) = (U)r.range(0, 4);
    for (U k = 0; k < 3; k++) *arena<U>(0x80 + k * 4) = r.next();
    ic_self(0x64) = (U)wide, ic_self(0x68) = (U)deep, ic_self(0x6c) = ic_p(CLEAVERS_SQUARES), ic_self(0x74) = ic_p(CLEAVERS_KINDS), ic_self(0x78) = (U)kinds, ic_self(0xac) = (U)(r.range(0, 1) ? -1 : r.range(0, kinds - 1));
    const int main = r.range(0, kinds - 1);
    for (int k = 0; k < wide * deep; k++) {
        U *const its = arena<U>(CLEAVERS_SQUARES + (U)k * 0x18);
        its[0] = (U)(r.range(0, mostly) ? main : r.range(-1, kinds - (r.range(0, 5) != 0))), its[1] = (U)r.range(0, 3), its[2] = r.range(0, 1) ? 0 : r.next(), its[3] = its[4] = 0, its[5] = r.range(0, 1) ? r.next() & ~0xfu : r.next();
    }
    rpv_global(0x13d05fc) = (U)r.range(0, 2);
    for (U k = 0; k < 5; k++) {
        const U its = CLEAVERS_KINDS + k * 0xb8;
        swift_ref(r, its, 0x18, ic_p(CLEAVERS_FENCE), rpv_global(0x13d05fc), k), apt_byte(r, its, 9), apt_byte(r, its + 0x78, 1);
        if (r.range(0, 3)) *arena<uint8_t>(its + 0x78) = 0;
        for (U n = 0; n < 2; n++) *arena<U>(0x12000 + k * 0x40 + n * 4) = (U)(r.range(0, 3) == 0);
    }
    *arena<U>(CLEAVERS_FENCE + 0x50) = ic_p(CLEAVERS_DESIGN);
    for (U k = 0; k < 6; k++) {
        const U its = CLEAVERS_MADE_OF + k * 0x80;
        *arena<U>(CLEAVERS_MODELS + k * 0x100 + 0xcc) = ic_p(its), *arena<U>(its + 0x50) = (U)r.range(0, 4), *arena<U>(its + 0x54) = ic_p(its + 0x60);
    }
    rpv_global(0x1311650) = ic_p(CLEAVERS_LAND), *arena<U>(CLEAVERS_LAND + 0x2c) = r.next() | 1, *arena<U>(CLEAVERS_LAND + 0x54) = ic_p(CLEAVERS_GRID);
    *arena<uint8_t>(CLEAVERS_GRID + 4) = (uint8_t)wide, *arena<uint8_t>(CLEAVERS_GRID + 5) = (uint8_t)deep, *arena<U>(CLEAVERS_GRID + 0x24) = ic_p(CLEAVERS_HEIGHTS);
    for (U at = CLEAVERS_HEIGHTS; at < 0x1c000; at += 4) *arena<float>(at) = r.range(0, 3) ? 1 : (float)r.range(0, 30) / 20;
    rpv_global(0x12f4634) = ic_p(0x15800), rpv_global(0x1310ef8) = ic_p(0x15900);
    for (U k = 0; k < 5; k++) rpv_global(0x13d0230 + k * 4) = r.range(0, 4) ? ic_p(0x15a00 + k * 0x40) : 0;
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
            {0xba0b40, cleavers_paths, [](void *fn) {   // (the second time most stand there already)
                 const U *const a = arena<U>(0x60);
                 for (int k = 0; k < 2; k++) ((void(__thiscall *)(void *, U, U, U, U))fn)(AU_SELF, a[0], a[1], a[2], a[3]), dev_note(7004276, 1);
                 return 0u;
             }, {{0xbcdfc0, (void *)re_alloc}, {0xbcdfd0, (void *)cleavers_many}, AUC(bce010, AuAny, AuW), {0x48c620, (void *)cleavers_ways}, {0xba4b90, (void *)cleavers_model}, {0x85db30, (void *)cleavers_placed}, {0x86d5e0, (void *)cleavers_thing}, {0xba05d0, (void *)cleavers_piece},
                 AU(b982d0, AuFirst, AuW, AuW, AuW, AuW), AUC(4882d0, AuAny), AU(86d370, AuAny, AuW, AuW, AuW), AU(86d130, AuAny, AuW, AuB), AU(869400, AuAny, AuW, AuIn<16>), AU(86d880, AuAny, AuW), AU(b9be60, AuAny, AuW, AuW), AU(8826f0, AuAny, AuW, AuW), AU(874cf0, AuAny, AuW, AuW, AuW, AuW, AuW)},
             {0x13d05fc, 0x1311650, 0x12f4634, 0x1310ef8, 0x13d0230, 0x13d0234, 0x13d0238, 0x13d023c, 0x13d0240}, 60000},
        });
    }
#endif
