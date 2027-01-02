// What is tried and may be given up (forever/src/rewrite/repeats_zzzzzzzzzz.cpp): the stand-ins give up by themselves, as the game's own functions do.
#if EQUIV_PART == 1
enum : U { B231_A = 0x14000, B231_B = 0x15000, B231_C = 0x16000, B231_D = 0x17000, B231_T = 0x17800, B231_NONE = 0x17f00, B231_TO = 0x100 };
static U b231_thread[0x80];
static U *__cdecl b231_of_thread() { return b231_thread; }
static U __stdcall b231_readable(U) { return 1; }
static void b231_gives_up(U odds = 14) {
    U *const now = (U *)(uintptr_t)rpv_global(0x13d294c);
    if (now == arena<U>(B231_NONE) || dev_next() % odds) return;
    dev_note(0xddfdec, 1), ((U *)(uintptr_t)now[1])[1] = dev_next(), ((void(__cdecl *)(U *, int))0xddfdec)(now + 2, 1);
}
template <class R, U ODDS = 14> struct B231Up { typedef typename R::T T; static T out(U first) { return b231_gives_up(ODDS), R::out(first); } };
// What the game's compiler wrote to end a frame's things reckons from its frame pointer, and it is called with the frame's start: not the same in
// some of these (the word at 0x70 says how far off), which then end whatever is there. Here they are given the right one.
static void __stdcall b231_ended(U what, U frame, U) {
    U its = frame + 0xc - *arena<U>(0x70);
    __asm__ volatile("pushl %%ebp\n\tmovl %%ecx, %%ebp\n\tcall *%%eax\n\tpopl %%ebp" : "+a"(what), "+c"(its) : : "ebx", "edx", "esi", "edi", "memory", "cc");
}
#define B231_ATTEMPT {0xde3610, (void *)b231_ended}, {0xde32a9, (void *)b231_of_thread}, {0xded1a6, (void *)b231_readable}
static void b231_begin(Rng &r, U args, U off = 0) {
    strewn_args(r, args), *arena<U>(0x70) = off, *arena<U>(0x2c) = 0x8000, rpv_global(0x13d294c) = ic_p(B231_NONE);
    for (U k = 0; k < 0x80; k++) b231_thread[k] = 0;
}
// texts: the game's own at work
static void *__cdecl b231_room(U size) { return size == 0x1c && dev_next() % 6 == 0 ? (dev_note(0xbcdfc0, size), nullptr) : re_alloc(size); }
#define B231_TEXTS {0xbcdfc0, (void *)b231_room}, {0xbcdfd0, (void *)re_alloc}, {0xbce010, (void *)&h6cv<0xbce010, U>}, {0xbce000, (void *)&h6cv<0xbce000, U>}
static const char *const B231_WORDS[] = {"", "Rock", "A\\B", "My Wood", "x"};
static void b231_name(Rng &r, U at, U room) { re_text_at(r, room, B231_WORDS[r.range(0, 4)]), *arena<U>(at) = ic_p(room); }
// libraries
static U __thiscall b231_is_file(U **text) { re_note_bytes(0xbdac20, *text); return (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
static U *__thiscall b231_library(U *to) { return dev_note(0xbdbd90, h6_at(to)), to[0] = ic_p(B231_T), to; }
static NhStream *__fastcall b231_opened(NhStream *to, U **path, NhStream as) { return re_note_bytes(0xbd9f00, *path), dev_note(0xbd9f00, as.w[0]), b231_gives_up(), to->w[0] = dev_next(), to; }
template <U AT> static NhStream *__thiscall b231_blank(NhStream *to) { return dev_note(AT, 1), b231_gives_up(), to->w[0] = dev_next(), to; }
static NhStream *__thiscall b231_more(U from, NhStream *to) { return dev_note(0x982a10, from), b231_gives_up(), to->w[0] = dev_next(), to; }
static void __thiscall b231_looks(U place, const U *from) { dev_note(0xbd9d20, place), dev_note(0xbd9d20, from[0]), b231_gives_up(); }
#define B231_LIBRARIES B231_ATTEMPT, B231_TEXTS, {0xbdac20, (void *)b231_is_file}, {0xbdbd90, (void *)b231_library}, {0xbd9f00, (void *)b231_opened}, {0xbd9ad0, (void *)&b231_blank<0xbd9ad0>}, {0x982a10, (void *)b231_more}, {0xbd9d20, (void *)b231_looks}, \
    {0xbd9c10, (void *)nh_copied}, {0xbd99e0, (void *)&re_struct_gone<0xbd99e0>}, AUC(bdadc0, AuAny), AUC(bd9fa0, AuAny), AU(bdbe60, B231Up<AuAny>, AuW, AuW)
struct B231Seldom { typedef U T; static U out(U) { return dev_next() % 6 ? 0 : dev_next() | 1; } };
template <U OFF> static void b231_kind(Rng &r) {
    b231_begin(r, 1, OFF), b231_name(r, B231_A, B231_A + 0x100), *arena<U>(0x60) = ic_p(B231_A), rpv_global(0x13412dc) = ic_p(B231_D), rpv_global(0x1103ad4) = r.next();
    rpq_table(B231_A + 0x80, B231_T, {AUV(0, 7004530, AuAny, AuW, AuW)});
}
static U b231_found(void *fn) { return ((void(__thiscall *)(void *, U))fn)(AU_SELF, *arena<U>(0x60)), 0u; }
#define B231_KINDS AU(730aa0, B231Seldom, AuW, AuW), AU(738540, B231Seldom, AuW, AuW), AU(ac2bc0, B231Seldom, AuW, AuW), AU(ba4cf0, B231Seldom, AuW, AuW), AUF(731220, AuAny, AuW, AuW), AUF(739540, AuAny, AuW, AuW), AUF(ac3270, AuAny, AuW, AuW), AUF(ba5230, AuAny, AuW, AuW)
static void b231_textures(Rng &r) {
    b231_kind<0>(r), b231_name(r, IC_SELF + 0xc0, B231_A + 0x200), ic_self(0xc4) = ic_p(B231_B), ic_self(0xcc) = ic_p(B231_C), ic_self(0xd0) = r.range(0, 1) ? ic_p(B231_B) : 0;
}
// leaders
template <U AT> static U **__thiscall b231_text(U self, U **to) { return h6_note<AT>(self), b231_gives_up(), *to = re_text(re_one_of(B231_WORDS)), to; }
static U __thiscall b231_file(U *to, U **path) { return dev_note(0x4977e0, au_on_stack(h6_at(to))), nb_note(0x4977e0, *path), b231_gives_up(), dev_next(); }
static U __thiscall b231_word(U *to, U **word) { return nb_note(0x496fe0, *word), b231_gives_up(), dev_next(); }
#define B231_LEADERS B231_ATTEMPT, B231_TEXTS, {0xbd0490, (void *)re_empty}, {0x742dc0, (void *)&b231_text<0x742dc0>}, {0x742360, (void *)&b231_text<0x742360>}
template <U OFF> static void b231_leaders(Rng &r) {
    b231_begin(r, 0, OFF), rpv_global(0x13064a4) = ic_p(B231_D), ic_self(0x44) = (U)r.range(0, 4), rpv_global(0x10ef7ac) = (U)r.range(0, 4);
    *arena<U>(0x60) = ic_p(B231_A), *arena<U>(0x64) = (U)r.range(0, 9), *arena<U>(B231_A) = ic_p(B231_B), *arena<U>(B231_A + 4) = (U)r.range(-1, 4);
}
static U b231_written(void *fn) {   // (as the function before it leaves things: the five bytes that the game counts as one)
    // (what the tester calls a rewrite through takes what is on the stack for where to go back to: it is called by itself here)
    U its = fn == (void *)kept_call ? (U)(uintptr_t)g_kept_target : (U)(uintptr_t)fn, self = ic_p(IC_SELF), args = ic_p(0x60);
    __asm__ volatile("pushl 4(%%edx)\n\tpushl (%%edx)\n\tcall 1f\n\tjmp 2f\n1:\tpushl %%ebp\n\tleal -0x70(%%esp), %%ebp\n\tjmp *%%eax\n2:" : "+a"(its), "+d"(args), "+c"(self) : : "memory", "cc");
    return its & 0xff;
}
static U *__thiscall b231_list(U *to, U many) { return dev_note(0x744e20, many), to[0] = dev_next() % 8 ? ic_p(B231_B + 4) : 0, to[1] = many, *arena<U>(B231_B) = many, to; }
static void __thiscall b231_sized(U *to, U many) { dev_note(0x744f60, au_on_stack(h6_at(to))), dev_note(0x744f60, many), b231_gives_up(40), to[1] = many; if (au_on_stack(h6_at(to))) *arena<U>(B231_B) = many; }
struct B231More { typedef U T; static U out(U) { return b231_gives_up(40), (dev_next() & ~0xffu) | (dev_next() % (*arena<U>(0x6c) ? 5 : 30) != 0); } };
static U __thiscall b231_number(U, U *to) { return dev_note(0x497a20, h6_at(to)), *to = dev_next() % 8 - 1, b231_gives_up(), (dev_next() & ~0xffu) | (dev_next() % 5 != 0); }
// what waits
static void b231_waits(Rng &r) {
    b231_begin(r, 0), rpv_global(0x13ce934) = ic_p(B231_D), ic_self(0x54) = ic_p(B231_B), *arena<U>(B231_B + 0x14) = (U)r.range(0, 1) * r.next(), ic_self(0x68) = (U)r.range(0, 1) * r.next(), rpq_table(IC_SELF, B231_T, {AUV(0, 7004531, AuAny, AuW, AuW)});
}
// one file in the place of another
struct B231Size { typedef U T; static U out(U) { return b231_gives_up(), dev_next() % 7 ? 2 : dev_next() % 3 - 1; } };
static U __thiscall b231_byte(U, uint8_t *to, U many) { return dev_note(0xbe5020, many), b231_gives_up(12), *to = dev_next() % 6 == 0, dev_next(); }
static void b231_files(Rng &r) { b231_begin(r, 0, 0x78), *arena<uint8_t>(IC_SELF + 0x30) = (uint8_t)(r.range(0, 1) * r.range(1, 255)); for (U at : {0x38u, 0x40u, 0x44u}) ic_self(at) = (U)r.range(-1, 4); }
// the outermost attempt, an error, the game's loop
static const std::vector<U> B231_OUTERMOST = {0x13d294c, 0x13d2950, 0x13d2954, 0x13d2960, 0x13d2964, 0x13d29a8, 0x13d29ac, 0x13d29b0};
static void b231_outermost(Rng &r) { b231_begin(r, 0), rpv_global(0x13d29b0) = r.next(); for (U at : {0x13d2950u, 0x13d2954u, 0x13d2960u, 0x13d2964u, 0x13d29a8u, 0x13d29acu}) rpv_global(at) = r.next(); }
static U __cdecl b231_marked(U *back, U more) { return dev_note(0xddd28c, h6_at(back)), dev_note(0xddd28c, more), dev_next() % 3 == 0; }
static void *b231_back[5];
static U __cdecl b231_jumps(U *back, U with) { dev_note(0xddfdec, h6_at(back)), dev_note(0xddfdec, with), __builtin_longjmp(b231_back, 1); }
static U __cdecl b231_leaves(U with) { dev_note(0xddf1f9, with), __builtin_longjmp(b231_back, 1); }
static int __cdecl b231_printed(char *to, const char *form) { return ra_letters(0xddcdb5, form), to[0] = 'n', to[1] = (char)('a' + dev_next() % 26), to[2] = 0, 2; }
static __attribute__((noinline)) U b231_throws(void *fn) {
    void *volatile its = fn;
    if (__builtin_setjmp(b231_back) == 0) ((void(__cdecl *)(U, U))its)(arena<U>(0x60)[0], arena<U>(0x60)[1]);
    return 0;
}
static void b231_error(Rng &r) {
    b231_begin(r, 2), rpv_global(0x13d294c) = ic_p(B231_A), *arena<U>(B231_A) = aspen_or_none(r, B231_B), *arena<U>(B231_A + 4) = ic_p(B231_C), *(void **)0xf263f8 = (void *)rpr_message;
}
static U __stdcall b231_version(U *to) { return dev_note(0xf26148, to[0]), to[1] = dev_next() % 5 + 3, to[2] = dev_next(), to[4] = dev_next() % 5 ? 2 : dev_next() % 4, dev_next() % 7; }
static U __stdcall b231_setting(U which, U value, U *its, U how) { for (U v : {which, value, (U)(its != nullptr), how}) dev_note(0xf263b0, v); if (its && which != 0x61) *its = dev_next(); return dev_next(); }
static U __stdcall b231_taken(U *to, U a, U b, U c, U how) { for (U v : {a, b, c, how}) dev_note(0xf26358, v); return b231_gives_up(40), to[0] = dev_next(), dev_next() % 3; }
template <U AT> static U __stdcall b231_message(U *its) { return dev_note(AT, its[0]), b231_gives_up(40), dev_next(); }
static U __fastcall b231_frame(U its) { dev_note(0xc02540, its), b231_gives_up(); if (dev_next() % 3 == 0) *(uint8_t *)0x13d323c = (uint8_t)dev_next(); if (dev_next() % 2) *(uint8_t *)0x13d324e ^= (uint8_t)(dev_next() % 3); return dev_next(); }
static U *__fastcall b231_first(U *to) { return dev_note(0x437620, 1), b231_gives_up(), to[0] = 0xf270d4, to[1] = dev_next() % 6 ? ~0u : dev_next(), to; }
static void __cdecl b231_thrown(U kind, U code) { dev_note(0xbf9c80, kind), dev_note(0xbf9c80, code), b231_gives_up(1); }
static void b231_game(Rng &r) {
    b231_begin(r, 0);
    for (U at : {0x13d3248u, 0x13d3254u, 0x10f2f6cu, 0x13d324cu, 0x13d3250u, 0x13d323cu}) rpv_global(at) = r.next();
    for (U at : {0x13d3252u, 0x13d324du, 0x13d324eu, 0x13d323cu}) *(uint8_t *)(uintptr_t)at = (uint8_t)(r.range(0, at == 0x13d323c ? 7 : 1) == 1 ? r.range(1, 3) : 0);
    if (r.range(0, 1)) rpv_global(0x13d3254) = 0;
    rpv_global(0x13d2ebc) = ic_p(B231_A), rpq_table(B231_A, B231_T, {AUV(0x10, 7004532, AuAny, AuW, AuW)});
    *(void **)0xf26148 = (void *)b231_version, *(void **)0xf263b8 = (void *)&knapweed_com<0xf263b8, U>, *(void **)0xf263b4 = (void *)&knapweed_com<0xf263b4>, *(void **)0xf263b0 = (void *)b231_setting, *(void **)0xf2618c = (void *)&knapweed_com<0xf2618c>;
    *(void **)0xf263ac = (void *)&knapweed_com<0xf263ac, U, U, U>, *(void **)0xf263a8 = (void *)&knapweed_com<0xf263a8>, *(void **)0xf26358 = (void *)b231_taken, *(void **)0xf2635c = (void *)&b231_message<0xf2635c>, *(void **)0xf26360 = (void *)&b231_message<0xf26360>, *(void **)0xf263f8 = (void *)rpr_message;
}
static const std::vector<U> B231_GAME = {0x13d294c, 0x13d323c, 0x13d324c, 0x13d3250, 0x13d3254, 0xf26148, 0xf263b8, 0xf263b4, 0xf263b0, 0xf2618c, 0xf263ac, 0xf263a8, 0xf26358, 0xf2635c, 0xf26360, 0xf263f8};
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
            {0x731970, b231_kind<0x74>, b231_found, {B231_LIBRARIES, B231_KINDS}, {0x13d294c}, 20000},
            {0x739bc0, b231_kind<0x74>, b231_found, {B231_LIBRARIES, B231_KINDS}, {0x13d294c}, 20000},
            {0xac3600, b231_kind<0x74>, b231_found, {B231_LIBRARIES, B231_KINDS}, {0x13d294c}, 20000},
            {0xba5470, b231_kind<0x74>, b231_found, {B231_LIBRARIES, B231_KINDS}, {0x13d294c}, 20000},
            {0x7314b0, b231_textures, nothing, {B231_LIBRARIES, AU(403f30, AuAny, AuW, AuW, AuW, AuB)}, {0x13d294c}, 20000},
            {0x7397d0, b231_textures, nothing, {B231_LIBRARIES}, {0x13d294c}, 20000},
            {0x416c00, b231_kind<0>, [](void *fn) { return ((U(__fastcall *)(void *))fn)(arena<void>(B231_TO)); }, {B231_LIBRARIES, AUC(454800, AuAt<B231_C>)}, {0x13d294c}, 5000},
            {0x416c90, b231_kind<0>, [](void *fn) { return ((void(__cdecl *)())fn)(), 0u; }, {B231_LIBRARIES}, {0x13d294c}, 5000},
            {0x7446d5, b231_leaders<0x70>, b231_written, {B231_LEADERS, {0x4977e0, (void *)b231_file}, {0x496fe0, (void *)b231_word}, AU(496ea0, B231Up<AuAny>, AuW, AuW), AU(496f70, B231Up<AuAny>, AuW), AU(4970d0, B231Up<AuAny>, AuW, AuW), AUF(742e50, B231Up<AuAny>, AuW, AuW), AU(496e50, AuAny, AuW)}, {0x13d294c}, 30000},
            {0x745070, [](Rng &r) { b231_leaders<0x82c>(r), *arena<U>(0x64) = ic_p(B231_A + 0x40), *arena<U>(0x6c) = (U)r.range(0, 1); }, [](void *fn) { const U *a = arena<U>(0x60); return ((U(__thiscall *)(void *, U, U))fn)(AU_SELF, a[0], a[1]) & 0xff; },
             {B231_LEADERS, {0x497150, (void *)b231_file}, {0x744e20, (void *)b231_list}, {0x744f60, (void *)b231_sized}, AUF(743500, B231More, AuW, AuW), AU(742170, B231Up<AuAny, 40>, AuW, AuW), AU(496e10, B231Up<AuAny>, AuW), {0x497890, (void *)b231_word}, {0x497a20, (void *)b231_number}, AU(496dc0, AuAny, AuW), {0xddcf39, (void *)&knapweed_com<0xddcf39, U, U, U>}}, {0x13d294c}, 30000},
            {0xb33c60, b231_waits, nothing, {B231_ATTEMPT, AU(b33850, B231Up<AuAny, 5>, AuW, AuW), AU(bd1420, B231Up<AuYes>, AuW, AuW), AU(b333d0, B231Up<AuAny, 5>, AuW, AuW)}, {0x13d294c}, 10000},
            {0xca6250, b231_files, nothing, {B231_ATTEMPT, AU(be4090, AuAny, AuW, AuW), AU(be4060, AuAny, AuW, AuW, AuW), AU(be5360, AuAny, AuW), AU(be5b20, B231Up<AuAny>, AuW, AuW, AuW), AU(be4030, B231Size, AuW), {0xbe5020, (void *)b231_byte}, AU(be4f30, AuAny, AuW), AUC(de0dfd, AuAny, AuW), AUC(de10e0, AuAny, AuW, AuW), AU(ca6150, AuAny, AuW)}, {0x13d294c}, 30000},
            {0xbf9bb0, b231_outermost, [](void *fn) { return ((U(__fastcall *)(void *))fn)(arena<void>(B231_TO)); }, {{0xddd28c, (void *)b231_marked}, AUC(ddf1f9, AuAny, AuW)}, B231_OUTERMOST, 5000},
            {0xbf9c80, b231_error, b231_throws, {{0xddfdec, (void *)b231_jumps}, {0xddf1f9, (void *)b231_leaves}, {0xddcdb5, (void *)b231_printed}, {0xbf9a00, (void *)rpr_wrong}}, {0x13d294c, 0xf263f8}, 5000},
            {0xc08310, b231_game, [](void *fn) { return ((void(__fastcall *)(U))fn)(arena<U>(0x60)[0]), 0u; }, {B231_ATTEMPT, {0x437620, (void *)b231_first}, {0xbf9c80, (void *)b231_thrown}, {0xc02540, (void *)b231_frame}, AUC(dde54d, B231Up<AuAny>, AuW, AuW), AUC(437640, AuAny), {0xbf9a00, (void *)rpr_wrong}}, B231_GAME, 30000},
        });
    }
#endif
