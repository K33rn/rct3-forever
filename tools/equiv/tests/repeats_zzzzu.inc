// Eighteen more functions: heights put back, lists of what is in a park, a renderer ended, files' paths, edges and gates of fences (forever/src/rewrite/repeats_zzzzu.cpp).
#if EQUIV_PART == 1
static U cedar_or_none(Rng &r, U at) { return r.range(0, 3) ? ic_p(at) : 0; }
template <U SIZE> static void *__cdecl cedar_alloc(U size) { return size == SIZE && dev_next() % 5 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }   // (none only of that size)
static void *__cdecl cedar_rooms(U size) {   // room that is not empty
    U *const made = (U *)re_alloc(size);
    dev_note(0xbcdfd0, size);
    for (U k = 0; k < size / 4; k++) made[k] = 0x5a5a5a5a + k;
    return made;
}
// heights
static void __thiscall cedar_widened(U self, U *a, U *b, U *c, U *d) { dev_note(0x919b20, self); for (U *one : {a, b, c, d}) dev_note(0x919b20, *one), *one += dev_next() % 3; }
static void cedar_heights(Rng &r) {
    brief_fresh(r), rpq_table(AU_B, swift_table(0), {AUV(0xc, 7002691, AuAny, AuW, AuW, AuW, AuW, AuW, AuW)}), apt_byte(r, AU_A + 0x2c, 1), *arena<U>(AU_A + 0x54) = ic_p(AU_B), apt_set(AU_B + 4, (uint8_t)r.range(1, 8)), apt_set(AU_B + 5, (uint8_t)r.range(1, 8)), *arena<U>(AU_B + 0x24) = ic_p(AU_T), apt_byte(r, IC_SELF + 0x40, 9);
    if (r.range(0, 5)) *arena<uint8_t>(IC_SELF + 0x40) |= 1;
    ic_self(0x110) = ic_p(AU_C), ic_self(0x118) = (U)r.range(-1, 6);
    for (U k = 0; k < 6; k++) *arena<U>(AU_C + k * 0x1c + 4) = (U)r.range(0, 7), *arena<U>(AU_C + k * 0x1c + 8) = (U)r.range(0, 7);
}
// rows of things
static U **__thiscall cedar_scope(U **to, U scope) { return dev_note(0x41c740, scope), *to = (U *)(uintptr_t)wordy_any(), to; }
static U *__thiscall cedar_heading(U *self, U scope, U **name) { h6_note<0x6af7e0>((U)(uintptr_t)self, scope), nb_note(0x6af7e0, *name); for (U k = 0; k < 0x10c / 4; k++) self[k] = dev_next(); return self; }
static U __thiscall cedar_row(U self, U none, U **title, U owner, U thing, U heading) { return h6_note<0xa37a50>(self, none, owner, thing, heading), nb_note(0xa37a50, *title), self; }
static void cedar_rows(Rng &r) {
    brief_fresh(r), rpv_global(0x134288c) = 0, ic_self(0x11c) = ic_p(AU_A), broom_list(AU_A + 0x208, AU_T, (U)r.range(0, 5)), rpv_global(0x13428a0) = ic_p(AU_D), rpv_global(0x13428a4) = r.next(), rpq_table(IC_SELF, swift_table(0), {AUV(0xe4, 7002692, AuAny, AuW)}), ic_self(0x15c) = ic_p(AU_T + 0x300), *arena<U>(AU_T + 0x300) = *arena<U>(AU_T + 0x304) = ic_p(AU_T + 0x300);
    for (U at : {0x10f2080u, 0x10f2070u, 0x10f2078u}) rpv_global(at) = r.next();
    for (U k = 0; k < 6; k++) *arena<U>(AU_T + k * 0x10 + 8) = ic_p(AU_B + k * 0x20), swift_ref(r, AU_B + k * 0x20, 0x14, brief_thing(k % 4), 0, k);
    for (U k = 0; k < 4; k++) *arena<U>(BRIEF_THINGS + k * 0x200 + 0x9c) = ic_p(AU_C + k % 3 * 0x80);
    for (U k = 0; k < 3; k++) *arena<U>(AU_C + k * 0x80 + 0x6c) = ic_p(AU_D + 0x40 + k * 4), *arena<U>(AU_D + 0x40 + k * 4 + 0xb4) = wordy_any();
}
// particles
static char *__cdecl cedar_digits(U number, char *to, int base) { return dev_note(0xde07de, number), dev_note(0xde07de, (U)base), snprintf(to, 16, "%d", (int)number), to; }
static void cedar_particles(Rng &r) { rowan_args(r, 1), ic_self(0x58) = ic_p(AU_A), ic_self(0x68) = ic_p(AU_B), ic_self(0x48) = ic_p(AU_C), *arena<U>(AU_A + 0xc) = r.range(0, 4) ? r.next() | 1 : 0, *arena<U>(AU_B + 0xcc) = r.range(0, 4) ? r.next() | 1 : 0, *arena<U>(AU_C + 0x114) = wordy_any(), *(U *)(uintptr_t)*arena<U>(AU_C + 0x114) = (U)r.range(1, 2); }
// a renderer
static void cedar_renderer(Rng &r) {
    brief_fresh(r), rpv_global(0x13d0db8) = r.next();
    for (U at : {0x478u, 0x474u, 0x464u, 0x468u, 0x470u, 0x46cu}) ic_self(at) = r.range(0, 2) ? r.next() | 1 : 0;
    U k = 0;
    for (U at : {0x1f4u, 0x1f8u, 0x454u, 0x458u, 0x45cu, 0x460u}) {
        ic_self(at) = cedar_or_none(r, AU_A + k * 0x10), rpq_table(AU_A + k * 0x10, swift_table(0), {AUV(0, 7002693, AuAny, AuW, AuW)});
        *arena<U>(AU_A + k * 0x10 + 4) = (k < 2 ? r.next() & 0xffff0000 : 0) | (U)r.range(1, 3), k++;
    }
    ic_self(0x224) = (U)r.range(0, 4), ic_self(0x230) = ic_p(AU_B), ic_self(0x24c) = ic_p(AU_D);
    for (U n = 0; n < 4; n++) *arena<U>(AU_B + n * 4) = ic_p(AU_B + 0x40 + n * 0x20), *arena<U>(AU_B + 0x4c + n * 0x20) = ic_p(AU_C + n * 0x10), rpq_table(AU_C + n * 0x10, swift_table(1), {AUV(8, 7002694, AuAny, AuX, AuW)});
    *arena<U>(AU_D) = ic_p(swift_table(1));
}
// sets
static void __stdcall cedar_array(U *all, U size, U many, U make, U unmake) {   // references to nothing, each in a list of its own
    h6_note<0xddcf99>((U)(uintptr_t)all, size, many, make, unmake);
    for (U k = 0; k < many; k++) {
        U *const it = all + k * size / 4, *const head = arena<U>(0x15000 + k * 0x10);
        it[0] = ic_p(swift_table(0)), it[1] = ic_p(0x1c080), it[2] = it[3] = (U)(uintptr_t)head, it[4] = (U)(uintptr_t)it, head[0] = head[1] = (U)(uintptr_t)(it + 2);
    }
}
static U __thiscall cedar_set_added(U *self, U from) {   // (its number begun as something)
    h6_note<0x723c20>((U)(uintptr_t)self, from);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 0x20 + 0x18) = dev_next();
    return dev_next();
}
static void cedar_sets(Rng &r) {
    brief_fresh(r), nt_handles(), rpq_table(AU_D, swift_table(0), {AUV(0, 7002695, AuAny, AuW)}), ic_self(0x70) = (U)r.range(0, 4), ic_self(0x68) = ic_p(AU_A);
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 0x20 + 4) = ic_p(0x1c000 + (U)r.range(0, 1) * 0x40), *arena<U>(AU_A + k * 0x20 + 0x14) = cedar_or_none(r, AU_B + 4 + k * 8), *arena<U>(AU_B + k * 8) = r.next();
}
// a window for a choice
static U *__thiscall cedar_begun(U *self, U a, U b) { h6_note<0x63c840>((U)(uintptr_t)self, a, b); for (U k = 0; k < 0x14; k++) self[k] = dev_next(); return self; }
static void cedar_choice(Rng &r) { brief_fresh(r), whin_object(r, 0x12f8084, AU_D), ic_self(4) = cedar_or_none(r, AU_A), *arena<U>(AU_A + 0xf4) = cedar_or_none(r, AU_B), *arena<U>(AU_B + 0xd8) = r.range(0, 3) ? r.next() | 1 : 0; }
// a path watched
static void cedar_watched(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), broom_kind(0x10e00, 0, (U)r.range(0, 1), 0), a[0] = r.range(0, 1) ? ic_p(AU_A) : 0, a[1] = cedar_or_none(r, AU_B), rpv_global(0x13063ac) = ic_p(AU_C), rpv_global(0x13063a0) = 1, rpq_table(AU_B, swift_table(0), {{4, (void *)&broom_class<0x10e00>}}), apt_byte(r, AU_A + 4, 1), apt_byte(r, AU_C + 4, 1), rpv_global(0x12f468c) = r.range(0, 1) ? ic_p(AU_D) : 0;
    apt_set(AU_B + 0x88, (uint8_t)(r.range(0, 7) ? r.range(0, 7) : 200)), apt_set(AU_B + 0x89, (uint8_t)(r.range(0, 7) ? r.range(0, 7) : 200)), *arena<U>(AU_D + 8) = (U)r.range(0, 9), *arena<U>(AU_D + 0xc) = (U)r.range(0, 9), *arena<U>(AU_D + 0x10) = ic_p(0x14000);
    for (U k = 0; k < 0x40; k++) arena<U>(0x14000)[k] = r.next();
}
// paths from a folder
static const char *const CEDAR_PATHS[] = {"C:\\Game\\Tracks\\Own\\x.trk", "C:\\Game\\y.dat", "D:\\z.dat", "C:\\Gems\\a\\b.c", "Tracks\\x.trk", "", "C:\\Game", "C:\\Game\\Tracks\\Own\\Deep\\w"};
static const char *const CEDAR_FOLDERS[] = {"C:\\Game\\", "C:\\Game\\Tracks\\", "C:\\Game\\Data\\Deep\\", "D:\\", "C:\\Game\\Tracks\\Own\\Other\\"};
static U **__thiscall cedar_folder(U **text, U **to, const char *more) { return nb_note(0x403be0, *text), ra_letters(0x403be0, more), *to = re_text(re_one_of(CEDAR_FOLDERS)), (*to)[0] = 1 + dev_next() % 2, to; }
static int cedar_letter(U **text, U at) { return at < (*text)[1] ? ((const uint16_t *)(uintptr_t)(*text)[3])[at] : -1; }
static int __thiscall cedar_next(U **text, const char *what, U from) {
    nb_note(0xbd0960, *text), ra_letters(0xbd0960, what), dev_note(0xbd0960, from);
    for (U k = from; k < (*text)[1]; k++) if (cedar_letter(text, k) == *what) return (int)k;
    return -1;
}
static int __thiscall cedar_last(U **text, const char *what, U from) {
    nb_note(0xbd0ab0, *text), ra_letters(0xbd0ab0, what), dev_note(0xbd0ab0, from);
    for (int k = (int)from; k >= 0; k--) if (cedar_letter(text, (U)k) == *what) return k;
    return -1;
}
static void cedar_path(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = ic_p(BRIGHT_OUT + 4), *arena<U>(BRIGHT_OUT) = (U)(uintptr_t)re_text(CEDAR_PATHS[r.range(0, 7)]), *arena<U>(BRIGHT_OUT + 4) = wordy_any();
    *(U *)(uintptr_t)*arena<U>(BRIGHT_OUT + 4) = (U)r.range(1, 2);
}
// lights by night
static U __thiscall cedar_look(U *self, U a, U b, U c, U d, U e, U f, U g) { return h6_note<0x86d3a0>((U)(uintptr_t)self, a, b, c, d, e, f, g), self[5] = dev_next(), (U)(uintptr_t)self; }
static U __thiscall cedar_which(U looks, U design, U *which) { return h6_note<0x840070>(looks, design, *which), *which = dev_next() % 3, dev_next(); }
static void cedar_lit(Rng &r) {
    rowan_args(r, 1), broom_kind(0x10e00, 1, 0, 0), broom_kind(0x10e80, 0, 1, 1), rpv_global(0x130b5c8) = 0, rpv_global(0x10edc28) = r.range(0, 1) ? r.next() | 1 : 0, rpv_global(0x10edcf0) = r.range(0, 1) ? r.next() | 1 : 0, ic_self(0) = (U)r.range(0, 4), ic_self(8) = ic_p(AU_A), ic_self(0xc) = (U)r.range(0, 5), apt_set(IC_SELF + 0x14, (uint8_t)r.range(0, 1)), apt_set(IC_SELF + 0x15, (uint8_t)r.range(0, 1));
    for (U k = 0; k < 3; k++) {
        const U thing = AU_T + k * 0x100, design = AU_D + k * 0x60;
        if (k < 2) rpq_table(thing, swift_table(0), {{4, (void *)&broom_class<0x10e00>}});
        else rpq_table(thing, swift_table(1), {{4, (void *)&broom_class<0x10e80>}});
        *arena<U>(thing + 0x9c) = ic_p(design), *arena<U>(design + 0x50) = (U)r.range(0, 2), *arena<U>(design + 0x54) = ic_p(AU_T + 0x400);
    }
    for (U k = 0; k < 4; k++) {
        U *const one = arena<U>(AU_B + k * 0x40);
        *arena<U>(AU_A + k * 4) = ic_p(AU_B + k * 0x40), one[0] &= 0xbfffffff, one[1] &= 0xbfffffff, one[2] &= 0xbfffffff, one[5] = ic_p(AU_C + k * 0x10), one[9] = cedar_or_none(r, AU_C + 0x100 + k * 0x20), *arena<U>(AU_C + k * 0x10 + 0xc) = r.range(0, 4) ? ic_p(AU_T + (U)r.range(0, 2) * 0x100) : 0;
    }
}
// groups
static void cedar_groups(Rng &r) { brief_fresh(r), rpv_global(0x1106e38) = ic_p(AU_T), *arena<U>(AU_T + 0x854) = (U)r.range(-1, 4), rpv_global(0x12f81ac) = r.next(), rpq_table(AU_B, swift_table(0), {AUV(0xf4, 7002696, AuAny, AuW)}); }
// edges of a pool
static void cedar_pool(Rng &r) {
    brief_fresh(r), *arena<U>(0x60) = r.next(), rpv_global(0x13ce3bc) = 0, ic_self(0x4c) = (U)r.range(-3, 5), ic_self(0x50) = (U)r.range(-3, 5), ic_self(0x54) = ic_self(0x4c) + (U)r.range(0, 3), ic_self(0x58) = ic_self(0x50) + (U)r.range(0, 3), ic_self(0x5c) = ic_p(0x14000);
    for (U k = 0; k < 16; k++) swift_ref(r, 0x14000 + k * 0x58, 0x14, r.range(0, 2) ? brief_thing(k % 4) : 0, 0, k);
    for (U k = 0; k < 4; k++) rpq_table(BRIEF_THINGS + k * 0x200 + 0x40, swift_table(0), {AUV(0x1c, 7002697, AuAny, AuW, AuInOut<6>)});
}
// files of an archive
static const char *const CEDAR_KINDS[] = {"*.*", "*.ovl", "*"};
static U __thiscall cedar_is(U **text, U **other) { return re_note_bytes(0xbcf040, *text), re_note_bytes(0xbcf040, *other), dev_next() % 2 ? dev_next() | 1 : 0; }
static U __thiscall cedar_found(U archive, const char *path, U one) { return h6_note<0xcb7b80>(archive, one), ra_letters(0xcb7b80, path), dev_next() % 4 ? ic_p(AU_B) : 0; }
static void cedar_files(Rng &r) {
    static const char *const PATHS[] = {"\\A\\b\\", "", "\\", "Own\\c/d", "x\\", "\\y"};
    U *const a = arena<U>(0x60);
    rowan_args(r, 3), a[0] = ic_p(AU_A), a[1] = ic_p(BRIGHT_OUT), a[2] = ic_p(BRIGHT_OUT + 4), *arena<U>(AU_B) = ic_p(AU_C), apt_set(AU_C + 1, (uint8_t)r.range(1, 3));
    for (U k = 0; k < 2; k++) *arena<U>(BRIGHT_OUT + k * 4) = (U)(uintptr_t)re_text(k ? CEDAR_KINDS[r.range(0, 2)] : PATHS[r.range(0, 5)], true), *(U *)(uintptr_t)*arena<U>(BRIGHT_OUT + k * 4) = (U)r.range(1, 2);
}
// an animal let go
static void cedar_release(Rng &r) { rowan_args(r, 1), nt_handles(), *arena<U>(0x60) = ic_p(AU_A), apt_byte(r, AU_A + 0xfc, 4), *arena<float>(AU_A + 0x130) = r.range(0, 9) ? r.real(0.7f, 1.2f) : 0.95f; }
// a window's own row
static U __thiscall cedar_button(U self, U **name, U column, U **heard, U wide, const U *place, float size, U a, U colour, U b, U one) { return dev_note(0xc69cf0, (*heard)[3]), rowan_cell(self, name, column, heard, wide, place, size, a, colour, b, one); }
static void cedar_titled(Rng &r) { rowan_args(r, 2), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), *arena<U>(BRIGHT_OUT) = wordy_any(), rpv_global(0xfb75e4) = (U)(uintptr_t)&rowan_unheard; }
// edges and gates
static void cedar_edges(Rng &r) {
    U *const a = arena<U>(0x60);
    brief_fresh(r), rpv_global(0x13d05fc) = 0, ic_self(0x64) = (U)r.range(4, 7), ic_self(0x68) = (U)r.range(4, 7), ic_self(0x6c) = ic_p(0x14000), ic_self(0x74) = ic_p(AU_T), a[0] = (U)r.range(0, 3), a[1] = (U)r.range(0, 3), a[2] = (U)r.range((int)a[0] - 1, (int)ic_self(0x64) - 1), a[3] = (U)r.range((int)a[1] - 1, (int)ic_self(0x68) - 1);
    for (U k = 0; k < 49; k++) *arena<U>(0x14000 + k * 0x18) = (U)r.range(-1, 3), apt_set(0x14000 + k * 0x18 + 0x15, (uint8_t)(r.next() & (r.range(0, 1) ? 0xff : 0xfd)));
    for (U k = 0; k < 4; k++) swift_ref(r, AU_T + k * 0xb8 + 4, 0x14, brief_thing(k), 0, k), *arena<U>(BRIEF_THINGS + k * 0x200 + 0x50) = ic_p(AU_D + k * 0x40);
}
static void cedar_gate(Rng &r) {
    U *const a = arena<U>(0x60);
    rowan_args(r, 3), whin_object(r, 0x1313c60, AU_C), apt_byte(r, AU_C + 0x2c, 1), *arena<U>(AU_A + 0x64) = 8, *arena<U>(AU_A + 0x68) = 7, *arena<U>(AU_A + 0x6c) = ic_p(0x14000), rpq_table(AU_B, swift_table(0), {AUV(0xf8, 7002698, AuAny, AuW)}), ic_self(0x12c) = ic_p(AU_B), ic_self(0x130) = cedar_or_none(r, AU_D), ic_self(0x140) = (U)r.range(0, 4);
    a[2] = (U)r.range(0, 4);
    const int by = r.range(0, 1), cut = r.range(1, 6), side = r.range(0, 1);
    a[0] = (U)(by || !r.range(0, 5) ? r.range(-1, 8) : cut - side), a[1] = (U)(!by || !r.range(0, 5) ? r.range(-1, 7) : cut - side);
    for (int z = 0; z < 7; z++) for (int x = 0; x < 8; x++) *arena<U>(0x14000 + (U)(z * 8 + x) * 0x18) = r.range(0, 40) == 0 ? (U)r.range(-2, 3) : ((by ? z : x) < cut) == (side == 1) ? 2 : ~0u;
}
// a proxy's name
static U **__thiscall cedar_shown(U shown, U **to, U how) { return h6_note<0x865c40>(shown, how), *to = (U *)(uintptr_t)wordy_any(), to; }
static void cedar_proxy(Rng &r) { rowan_args(r, 1), ic_self(4) = r.range(0, 3) ? r.next() | 1 : 0; }
// room in a set
static void __thiscall cedar_more(U *sets, U many) { h6_note<0x498210>((U)(uintptr_t)sets, many), sets[1] = many; for (U k = 0; k < 8; k++) arena<U>(AU_A)[(many - 1) * 8 + k] = dev_next(); }
static void cedar_room(Rng &r) {
    brief_fresh(r), arena<U>(0x60)[0] = ic_p(BRIGHT_OUT), arena<U>(0x60)[1] = ic_p(BRIGHT_OUT + 4), ic_self(8) = (U)r.range(1, 4), ic_self(0x10) = ic_p(AU_A), ic_self(0x14) = (U)r.range(0, 4), rpv_global(0x13d0e04) = r.next();
    for (U k = 0; k < 4; k++) *arena<U>(AU_A + k * 0x20 + 0xc) = ic_p(AU_B + k * 0x20), *arena<U>(AU_A + k * 0x20 + 0x10) = r.range(0, 3) ? 0 : (U)r.range(-1, 6);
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
            {0x91e410, cedar_heights, nothing, {known, AUC(40a090, AuAt<AU_A>), {0x919b20, (void *)cedar_widened}, AUF(8fb270, AuAny, AuB, AuB, AuW, AuW), AUC(624440, AuAny), AU(925bc0, AuUpTo<2>, AuW, AuW, AuOutW<1>), AU(927630, AuAny, AuW, AuW, AuW)}, {}, 10000},
            {0xa38ae0, cedar_rows, nothing, wordy_texts({{0xbcdfc0, (void *)&cedar_alloc<0x128>}, AU(a36b40, AuAny, AuW), AU(a364a0, AuUpTo<2>, AuW, AuW), {0x41c740, (void *)cedar_scope}, {0x6af7e0, (void *)cedar_heading}, AU(6b0230, AuAny, AuW, AuW, AuW), AU(6ad0b0, AuAny, AuW, AuW), child, window_title, {0xa37a50, (void *)cedar_row}}), {0x134288c, 0x13428a0, 0x13428a4, 0x10f2080, 0x10f2070, 0x10f2078}, 5000},
            {0x9bc930, cedar_particles, given, wordy_texts({all_there, AU(9c6a20, AuUpTo<2000>, AuW), {0xde07de, (void *)cedar_digits}, room}), {}, 5000},
            {0xc07750, cedar_renderer, nothing, {AUC(bce000, AuAny, AuW), {0xddcf39, (void *)moor_each_gone}, AU(c091b0, AuAny, AuW), AU(c9c110, AuAny, AuW), AU(bfa860, AuAny, AuW), AU(c2f1d0, AuAny, AuW), AU(c5cd60, AuAny, AuW), AU(bfc750, AuAny, AuW), AU(bea1c0, AuAny, AuW), AU(bd1880, AuAny, AuW), AU(bd6fe0, AuAny, AuW), AU(bd41d0, AuAny, AuW)}, {0x13d0db8}, 5000},
            {0x723e50, cedar_sets, nothing, {{0xbcdfd0, (void *)re_alloc}, {0xddcf99, (void *)cedar_array}, {0xddcf39, (void *)moor_each_gone}, AUC(bce010, AuAny, AuW), let_go, {0x723c20, (void *)cedar_set_added}}, {}, 5000},
            {0xa052e0, cedar_choice, answers, {{0xbcdfc0, (void *)&cedar_alloc<0x164>}, {0x659770, (void *)&rpv_new<0x659770, 0x12f8084, 0x54, U>}, AU(63d060, AuAny, AuW, AuW), {0x63c840, (void *)cedar_begun}, AU(6a2620, AuFirst, AuW, AuW, AuW, AuW, AuW), pictured, AU(63b3d0, AuAny, AuW, AuW, AuW, AuIn<7>), ref_gone, AU(63ac10, AuAny, AuW, AuW), hides}, {0x12f8084}, 3000},
            {0x729640, cedar_watched, answers_two, with(makers, {AU(48c9c0, AuAny, AuW, AuW, AuIn<2>), AU(4749d0, AuAny, AuW), AU(7286f0, AuAny, AuW), AUC(494470, AuAt<AU_D>)}), {0x13063ac, 0x13063a0, 0x12f468c}, 10000},
            {0x45fad0, cedar_path, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__stdcall *)(U, U))fn)(a[0], a[1]), 0u; }, wordy_texts({all_there, room, part, {0xbd0960, (void *)cedar_next}, {0xbd0ab0, (void *)cedar_last}, {0x458130, (void *)&re_named<0x458130>}, {0x403be0, (void *)cedar_folder}, {0xbcf710, (void *)larch_copied}}), {}, 10000},
            {0x8da980, cedar_lit, given, {{0xbcdfc0, (void *)re_alloc}, AUC(bce000, AuAny, AuW), AU(8da1b0, AuAny, AuW), AUC(841750, AuAny), AU(86a0d0, AuAny, AuW), {0x840070, (void *)cedar_which}, {0x86d3a0, (void *)cedar_look}, AU(8656e0, AuAny, AuW), AU(869400, AuAny, AuW, AuIn<16>), AU(861050, AuAny, AuW, AuB)}, {0x130b5c8, 0x10edc28, 0x10edcf0}, 10000},
            {0x677d40, cedar_groups, nothing, wordy_texts({{0xbcdfc0, (void *)&cedar_alloc<0x134>}, {0x45ef10, (void *)larch_known}, {0x672380, (void *)h9zb_thing_name}, {0x403ce0, (void *)due_after}, window_title, {0x6755a0, (void *)larch_window}, AU(6728b0, AuAny, AuW, AuW), child}), {0x1106e38, 0x12f81ac}, 5000},
            {0xabe3c0, cedar_pool, given, {{0xbcdfc0, (void *)&cedar_alloc<0x44>}, {0xbcdfd0, (void *)cedar_rooms}, AUC(bce010, AuAny, AuW), AU(aade10, AuUpTo<2>, AuW, AuW), {0x843900, (void *)rpg_place}, AU(80b940, AuFirst, AuW, AuIn<6>, AuW, AuW, AuW, AuW, AuW), AU(80b670, AuAny, AuW, AuW)}, {0x13ce3bc}, 10000},
            {0xca2f10, cedar_files, answers_three, wordy_texts({all_there, bytes_room, {0xbcf040, (void *)cedar_is}, {0xbd0e90, (void *)reed_part}, {0xbcfa40, (void *)h9c_byte_copy}, {0xcb7b80, (void *)cedar_found}, AU(ca2ba0, AuAny, AuW)}), {}, 10000},
            {0xb71e30, cedar_release, given, wordy_texts({all_there, {0x4040f0, (void *)moss_style}, ref_gone, AU(6a65b0, AuAny, AuW), {0x6a6ac0, (void *)rpg_asked}, handle, gone, {0x44e540, (void *)&auc_assigned<0x44e540>}}), {}, 5000},
            {0xc6a720, cedar_titled, answers_two, wordy_texts({{0xbcdfc0, (void *)&cedar_alloc<0xf0>}, AU(c65f20, AuAny, AuW, AuW, AuW), column, {0xc69cf0, (void *)cedar_button}, row}), {0xfb75e4}, 2000},
            {0xb9dee0, cedar_edges, answers_four, {{0xbcdfd0, (void *)cedar_rooms}, AUC(bce010, AuAny, AuW)}, {0x13d05fc}, 10000},
            {0xbab1b0, cedar_gate, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U, U))fn)(AU_SELF, a[0], a[1], a[2]) & 0xff; }, {{0xbcdfc0, (void *)&cedar_alloc<0x120>}, known, AUC(491140, AuAt<AU_A>), AU(b9c990, AuAny, AuW, AuW), AU(bb0d30, AuAny, AuW, AuW, AuW, AuW, AuW, AuW, AuW), {0x8dd190, (void *)&rpv_new<0x8dd190, 0x1313c60, 0x88, U, U, U>}, AU(6c3050, AuFirst, AuW, AuW, AuW, AuW), AU(6c2e80, AuAny, AuW, AuW)}, {0x1313c60}, 20000},
            {0x86e1d0, cedar_proxy, writes_of, wordy_texts({all_there, room, {0x865c40, (void *)cedar_shown}}), {}, 3000},
            {0x498ec0, cedar_room, given_two, wordy_texts({{0xbcdfc0, (void *)&cedar_alloc<0x44>}, room, lookup, {0x498210, (void *)cedar_more}, AUF(bfcd30, AuAny, AuW, AuW, AuW, AuW, AuW), AU(bfc470, AuAny, AuW), AU(be6b70, AuFirst, AuW, AuW, AuW)}), {0x13d0e04}, 5000},
        });
    }
#endif
