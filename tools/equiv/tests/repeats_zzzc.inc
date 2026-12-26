// Texts put together and files by them (forever/src/rewrite/repeats_zzzc.cpp).
#if EQUIV_PART == 1
enum : U { WORDY_TABLES = 0x12800, WORDY_LETTERS = 0x12000 };
static void wordy_fresh(Rng &r) { au_fresh(r), *arena<U>(0x2c) = 0x8000, *arena<U>(0x1d208) = 0; }
static U wordy_text(const char *words, bool narrow = false) { return (U)(uintptr_t)re_text(words, narrow); }
static U wordy_any() { return wordy_text(re_one_of(RE_WORDS)); }
static RprStubs wordy_texts(RprStubs more) {   // (a test's own come after: the last one for a function is the one it gets)
    RprStubs all;
    for (const auto &s : RE_TEXTS) all.push_back({s.at, s.stand_in});
    all.insert(all.end(), more.begin(), more.end());
    return all;
}
static const char *__cdecl wordy_folder() {
    static const char *const FOLDERS[] = {"C:\\Game\\", "", "D:\\"};
    dev_note(0xc03a80, 1);
    const char *const words = re_one_of(FOLDERS);
    char *const to = arena<char>(WORDY_LETTERS);
    int n = 0;
    do to[n] = words[n];
    while (words[n++]);
    return to;
}
template <U AT> static U *__thiscall wordy_in(void *self, U *to) { return h6_note<AT>((U)(uintptr_t)self), *to = wordy_any(), to; }
template <U AT> static U __thiscall wordy_takes(U *self, U *text) { return h6_note<AT>((U)(uintptr_t)self), nb_note(AT, text), --text[0], dev_next(); }
// a tutorial
static void __thiscall wordy_opened(U *file, U path, U how) { dev_note(0xbe5b20, path), dev_note(0xbe5b20, how), file[0] = dev_next(); }
template <U AT> static U __thiscall wordy_file(const U *file) { return dev_note(AT, file[0]), dev_next(); }
static U __thiscall wordy_end(const U *file, U to) { return dev_note(0xbe4090, file[0]), dev_note(0xbe4090, to), dev_next(); }
static void __thiscall wordy_line(void *self, const U *file, U *text) { h6_note<0xa1bfe0>((U)(uintptr_t)self, file[0]), nb_note(0xa1bfe0, text), --text[0]; }
static void wordy_tutorial(Rng &r) {
    wordy_fresh(r);
    ic_self(0x78) = wordy_any(), ic_self(0x7c) = wordy_any(), ic_self(0x60) = ic_p(AU_A);
    const int many = r.range(0, 3);
    for (int k = 0; k <= many; k++) {
        U *const at = arena<U>(AU_A + (U)k * 0x10), *const step = arena<U>(AU_B + (U)k * 0x10);
        at[0] = k < many ? ic_p(AU_A + (U)k * 0x10 + 0x10) : 0, at[2] = ic_p(AU_B + (U)k * 0x10), step[0] = wordy_any(), step[1] = wordy_any();
    }
}
// pools
static U __thiscall wordy_pools(U *self, U **folder) {
    static const char *const POOLS[] = {"C:\\Pools\\Big.one.pool", "x", "My\\.x", "Small\\", "A.B\\C", ".dat"};
    nb_note(0xa83bb0, *folder), h6_note<0xa83bb0>((U)(uintptr_t)self, self[0xe0 / 4]);
    if (dev_next() % 4 == 0) return dev_next();
    if (!self[0xe0 / 4]) self[0xdc / 4] = ic_p(AU_A + 4);
    const U many = dev_next() % 3;
    for (U k = 0; k < many; k++) *arena<U>(AU_A + 4 + self[0xe0 / 4]++ * 4) = wordy_text(re_one_of(POOLS));
    return dev_next();
}
static U *__thiscall wordy_design(U *to, U *text) { return nb_note(0x401c30, text), --text[0], *to = wordy_any(), to; }
static U __thiscall wordy_rows(U *list, U many) {
    h6_note<0x6a0b20>((U)(uintptr_t)list, many), list[0x1c8 / 4] = ic_p(AU_D);
    for (U k = 0; k < many; k++) *arena<U>(AU_D + k * 4) = wordy_text("was");
    return dev_next();
}
static void wordy_pool_scene(Rng &r) {
    wordy_fresh(r);
    ic_self(0xd8) = ic_p(AU_B), ic_self(0xdc) = r.range(0, 1) ? ic_p(AU_C + 4) : 0, *arena<U>(AU_C) = (U)r.range(0, 5);
}
// music
static U __thiscall wordy_looks(U *self, U *folder) {
    nb_note(0x439760, folder), --folder[0], h6_note<0x439760>((U)(uintptr_t)self);
    if (dev_next() % 3 == 0) self[0x35c / 4] = dev_next() | 1;
    return dev_next();
}
static U __fastcall wordy_plays(U **path, U how, U one) { return nb_note(0x476fb0, *path), dev_note(0x476fb0, how & 0xff), dev_note(0x476fb0, one), dev_next(); }
static U __fastcall wordy_mood(U none, U **chosen) { return dev_note(0x4797e0, none), nb_note(0x4797e0, *chosen), dev_next(); }
static void __thiscall wordy_search(U *files, U **folder, U **every) { re_note_bytes(0xbe5570, *folder), re_note_bytes(0xbe5570, *every), files[0] = dev_next(), files[1] = ic_p(AU_A); }
static void wordy_music_scene(Rng &r) {
    wordy_fresh(r);
    static const char *const MUSIC[] = {"", "a.wav", "In", "Rock"};
    ic_self(0x2e0) = wordy_text(re_one_of(MUSIC)), ic_self(0x35c) = r.range(0, 1) ? r.next() | 1 : 0, arena<uint8_t>(IC_SELF)[0x54] = (uint8_t)r.range(0, 1);
    *arena<U>(0x60) = ic_p(AU_B), *arena<U>(AU_B) = r.range(0, 5) ? wordy_text(re_one_of(MUSIC)) : ic_self(0x2e0), *arena<U>(0x64) = wordy_any();
    rpq_table(AU_A, WORDY_TABLES, {{4, (void *)re_more}, AUV(8, 70016fb, AuAny, AuW), AUV(0x10, 70016fc, AuNo, AuW)});
}
// a design named anew
static U __thiscall wordy_gone(U **name) { return re_note_bytes(0xbe4650, *name), (dev_next() & ~0xffu) | (dev_next() & 1); }
static U __fastcall wordy_moved(U **from, U **to) { return re_note_bytes(0xbe46c0, *from), re_note_bytes(0xbe46c0, *to), (dev_next() & ~0xffu) | (dev_next() & 1); }
static void wordy_design_scene(Rng &r) {
    wordy_fresh(r);
    ic_self(0x40) = wordy_any(), ic_self(0x14) = ic_p(AU_A), *arena<U>(AU_A + 0x178) = ic_p(AU_B), *arena<U>(AU_B + 0xe0) = ic_p(AU_C), *arena<U>(AU_B + 0xe8) = r.range(0, 3) ? wordy_any() : ic_self(0x40);
    rpq_table(IC_SELF - 0x154, WORDY_TABLES, {AUV(0x104, 70016fd, AuAny, AuW)}), rpq_table(AU_C, WORDY_TABLES + 0x200, {{0xf4, (void *)&wordy_in<0x70016fe>}});
    static const U PARTS[] = {0x48, 0xe0, 0xe0, 0x4c};
    *arena<U>(0x60) = ic_p(IC_SELF + PARTS[r.range(0, 3)]), *arena<U>(0x64) = r.range(0, 3) ? 4 : (U)r.range(0, 6);
}
// a picture
static int __cdecl wordy_got(U way, U *data, U *size) { return dev_note(0x1106e14, way), *data = dev_next(), *size = dev_next(), dev_next() % 6 ? 0 : (int)(dev_next() | 1); }
static const char *__cdecl wordy_said(U way) { return dev_note(0x1106e28, way), dev_next() % 6 ? wordy_folder() : nullptr; }
static U __thiscall wordy_files(U **kind) { return re_note_bytes(0xc16d10, *kind), ic_p(AU_B); }
static U __thiscall wordy_made(void *self, U **folder) { return h6_note<0x70016ff>((U)(uintptr_t)self), re_note_bytes(0x70016ff, *folder), dev_next(); }
static U __stdcall wordy_measured(U data, U size, U *about) { return dev_note(0xcf1be6, data), dev_note(0xcf1be6, size), about[0] = dev_next(), about[1] = dev_next(), dev_next() % 4 ? 0 : dev_next() | 1; }
static U __cdecl wordy_open(const char *path, U how) { return ra_letters(0xddd64e, path), dev_note(0xddd64e, how), dev_next() % 6 ? dev_next() | 1 : 0; }
static U __thiscall wordy_kept(void *self, U **name, U picture) { return h6_note<0x45fad0>((U)(uintptr_t)self, picture), nb_note(0x45fad0, *name), dev_next(); }
static void wordy_picture_scene(Rng &r) {
    wordy_fresh(r);
    rpv_global(0x1106e14) = (U)(uintptr_t)&wordy_got, rpv_global(0x1106e28) = (U)(uintptr_t)&wordy_said;
    rpq_table(AU_B, WORDY_TABLES, {{0x34, (void *)wordy_made}});
    U *const it = arena<U>(AU_A);
    it[0] = wordy_any(), it[0x44 / 4] = r.range(0, 1) * r.next(), it[0x54 / 4] = r.range(0, 1) * r.next();
    arena<float>(AU_A)[0x48 / 4] = r.range(0, 2) ? r.real(0, 3) : 1.5f, *arena<U>(AU_C + 0x74) = r.range(0, 2) ? 0x17 : (U)r.range(0x16, 0x18);
}
#else
    {
        const RprStubs folders = {{0x458150, (void *)&re_named<0x458150>}, {0x458130, (void *)&re_named<0x458130>}, {0x458170, (void *)&re_named<0x458170>}, {0xc03a80, (void *)wordy_folder}};
        const auto with_folders = [&](RprStubs more) {
            for (const auto &s : folders) more.push_back(s);
            return wordy_texts(more);
        };
        au_tests({
            {0xa1c290, wordy_tutorial, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             wordy_texts({{0xbe5b20, (void *)wordy_opened}, {0xbe4030, (void *)&wordy_file<0xbe4030>}, {0xbe4090, (void *)wordy_end}, {0xa1bfe0, (void *)wordy_line}, {0xbe5360, (void *)&wordy_file<0xbe5360>}, {0xbe4f30, (void *)&wordy_file<0xbe4f30>}, {0xddcdb5, (void *)rf_print}}), {}, 1500},
            {0xa83e10, wordy_pool_scene, [](void *fn) { return ((void(__thiscall *)(void *))fn)(AU_SELF), 0u; },
             with_folders({{0xddcf39, (void *)nk_each_gone}, {0xa83bb0, (void *)wordy_pools}, {0x6a0b20, (void *)wordy_rows}, {0x401c30, (void *)wordy_design}, AU(6a0560, AuAny, AuW), AU(6a0040, AuAny, AuW, AuW)}), {}, 3000},
            {0x439c90, wordy_music_scene, [](void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; },
             with_folders({{0x4797e0, (void *)wordy_mood}, AU(475d50, AuAny, AuW), AU(475d00, AuAny, AuW, AuW), AU(476930, AuAny, AuW), AU(475cb0, AuAny, AuW, AuW), {0x439760, (void *)wordy_looks}}), {}, 3000},
            {0x439760, wordy_music_scene, [](void *fn) { return ((U(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x64)) & 0xff; },
             with_folders({{0xbe5570, (void *)wordy_search}, {0xbe47b0, (void *)re_look_gone}, {0x4042d0, (void *)re_file_name}, {0x476fb0, (void *)wordy_plays}}), {}, 3000},
            {0x6888d0, wordy_design_scene, [](void *fn) { const U *a = arena<U>(0x60); return ((void(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]), 0u; },
             wordy_texts({{0x688230, (void *)&wordy_in<0x688230>}, {0x6879a0, (void *)&wordy_in<0x6879a0>}, {0xbe4650, (void *)wordy_gone}, {0xbe46c0, (void *)wordy_moved}, AU(6a5e20, AuFirst, AuW, AuW, AuW, AuW), {0x6a6ac0, (void *)nb_told}, {0x4040f0, (void *)rh_word},
                          {0xbd1880, (void *)&re_struct_gone<0xbd1880>}, AU(6b08f0, AuAny, AuW)}), {}, 3000},
            {0x464b30, wordy_picture_scene, [](void *fn) { return ((void(__thiscall *)(void *, void *))fn)(AU_SELF, arena<void>(AU_A)), 0u; },
             with_folders({{0xc16d10, (void *)wordy_files}, {0xcf1be6, (void *)wordy_measured}, {0xcd23d0, (void *)&re_number<0xcd23d0>}, {0xddd64e, (void *)wordy_open}, AUC(dde2f1, AuAny, AuW, AuW, AuW, AuW), AUC(dddedc, AuAny, AuW), AUC(ddd40e, AuAny, AuW),
                           AU(460e80, AuAny, AuW, AuW), {0x45fad0, (void *)wordy_kept}, AU(45eab0, AuAny, AuW, AuW), AU(463a00, AuAny, AuW, AuW), AUC(440fd0, AuAt<AU_C>), AU(45ee70, AuAny, AuW, AuW)}), {0x1106e14, 0x1106e28}, 3000},
        });
    }
#endif
