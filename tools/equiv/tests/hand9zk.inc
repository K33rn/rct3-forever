// Hand-written batch 9zk (forever/src/rewrite/hand9zk.cpp): more windows, set up as hand9zj.inc's are.
#if EQUIV_PART == 1
static std::vector<uint32_t> h9zk_globals() {
    std::vector<uint32_t> v = h9zj_all;
    for (U g : {0x12f8170u, 0x12f8150u, 0x12f83f0u, 0x13e3318u, 0x1305dd8u, 0x1103a88u, 0x12f4b1cu, 0x12f5770u, 0x13412dcu, 0x13422b0u, 0x134276cu, 0x1342788u, 0x13ce71cu, 0x13ce934u, 0x13d0200u})
        if (std::find(v.begin(), v.end(), g) == v.end()) v.push_back(g);
    return v;
}
static const std::vector<uint32_t> h9zk_all = h9zk_globals();
// a thing's picture (0x66B7F0: the picture to fill in esi, the thing in ecx; gives esi back): filled as hand9zh's pictures are
static void __cdecl h9zk_thing_picture(U *out, void *thing) { dev_note(0x66b7f0, h6_at(thing)); h9zh_picture(out, (const char *)0xf3a24c, 0x1303cfc, 1); }
__attribute__((naked)) static void h9zk_thing_picture_esi() {
    __asm__("pushl %%ecx\n\tpushl %%esi\n\tcall %P0\n\taddl $8, %%esp\n\tmovl %%esi, %%eax\n\tretl" : : "i"(&h9zk_thing_picture));
}
// a key added to a lighting curve (0x426790) or to three from a colour (0x428450): noted by what they are given
static void __thiscall h9zk_key(void *curve, U time, U value) { dev_note(0x426790, h6_at(curve)), dev_note(0x426790, time), dev_note(0x426790, value); }
static void __thiscall h9zk_colour_key(void *self, U time, U n, U colour) { for (U v : {h6_at(self), time, n, colour}) dev_note(0x428450, v); }
// the shared states' pool (0xCA2030, 0xCA2060), its aligned block (0xBCDFD0, at times none) and each default state made (0xC0AEE0): what each is
// given is noted (of a default's value, only the bytes its kind copies; the table's by where it is), and what they give back is made up
static void __thiscall h9zk_pool_start(void *pool, U flag) { dev_note(0xca2030, h6_at(pool)), dev_note(0xca2030, flag & 0xff); }
static void __thiscall h9zk_pool_give(void *pool, void *block, U room) { dev_note(0xca2060, h6_at(pool)), dev_note(0xca2060, h6_at(block)), dev_note(0xca2060, room); }
static void *__cdecl h9zk_aligned(U room) { dev_note(0xbcdfd0, room); return dev_next() % 4 ? arena<void>(0x1e000) : nullptr; }
static U __thiscall h9zk_default(const U *from, U word) {
    dev_note(0xc0aee0, word);
    const U kind = word & 0xff;
    if (kind == 28) dev_note(0xc0aee0, (U)(uintptr_t)from);
    else for (U k = 0; k < (kind == 18 ? 4u : 1u); k++) dev_note(0xc0aee0, from[k]);
    return dev_next();
}
// the start-up's steps: each function on its own, or called on an object (which is noted as it is: the globals hold made-up values), noted as called
template <uint32_t AT> static U __cdecl h9zk_free() { dev_note(AT, 0); return dev_next(); }
template <uint32_t AT> static U __thiscall h9zk_method(void *self) { dev_note(AT, (U)(uintptr_t)self); return dev_next(); }
static void __thiscall h9zk_progress(void *screen, U a, U along) { dev_note(0x617600, (U)(uintptr_t)screen), dev_note(0x617600, a), dev_note(0x617600, along); }
static const std::vector<std::pair<uint32_t, void *>> h9zk_start_steps = {
    std::pair<uint32_t, void *>{0x4097e0, (void *)&h9zk_free<0x4097e0>},
    std::pair<uint32_t, void *>{0x40d4c0, (void *)&h9zk_free<0x40d4c0>},
    std::pair<uint32_t, void *>{0x42d860, (void *)&h9zk_free<0x42d860>},
    std::pair<uint32_t, void *>{0x436190, (void *)&h9zk_free<0x436190>},
    std::pair<uint32_t, void *>{0x477100, (void *)&h9zk_free<0x477100>},
    std::pair<uint32_t, void *>{0x4771b0, (void *)&h9zk_free<0x4771b0>},
    std::pair<uint32_t, void *>{0x477240, (void *)&h9zk_free<0x477240>},
    std::pair<uint32_t, void *>{0x4772f0, (void *)&h9zk_free<0x4772f0>},
    std::pair<uint32_t, void *>{0x477410, (void *)&h9zk_free<0x477410>},
    std::pair<uint32_t, void *>{0x4774d0, (void *)&h9zk_free<0x4774d0>},
    std::pair<uint32_t, void *>{0x4775a0, (void *)&h9zk_free<0x4775a0>},
    std::pair<uint32_t, void *>{0x477680, (void *)&h9zk_free<0x477680>},
    std::pair<uint32_t, void *>{0x477710, (void *)&h9zk_free<0x477710>},
    std::pair<uint32_t, void *>{0x4777e0, (void *)&h9zk_free<0x4777e0>},
    std::pair<uint32_t, void *>{0x477870, (void *)&h9zk_free<0x477870>},
    std::pair<uint32_t, void *>{0x477900, (void *)&h9zk_free<0x477900>},
    std::pair<uint32_t, void *>{0x4779c0, (void *)&h9zk_free<0x4779c0>},
    std::pair<uint32_t, void *>{0x477a90, (void *)&h9zk_free<0x477a90>},
    std::pair<uint32_t, void *>{0x477b20, (void *)&h9zk_free<0x477b20>},
    std::pair<uint32_t, void *>{0x477bd0, (void *)&h9zk_free<0x477bd0>},
    std::pair<uint32_t, void *>{0x477cc0, (void *)&h9zk_free<0x477cc0>},
    std::pair<uint32_t, void *>{0x477d50, (void *)&h9zk_free<0x477d50>},
    std::pair<uint32_t, void *>{0x477e10, (void *)&h9zk_free<0x477e10>},
    std::pair<uint32_t, void *>{0x478540, (void *)&h9zk_free<0x478540>},
    std::pair<uint32_t, void *>{0x478600, (void *)&h9zk_free<0x478600>},
    std::pair<uint32_t, void *>{0x478760, (void *)&h9zk_free<0x478760>},
    std::pair<uint32_t, void *>{0x47eae0, (void *)&h9zk_free<0x47eae0>},
    std::pair<uint32_t, void *>{0x499e90, (void *)&h9zk_free<0x499e90>},
    std::pair<uint32_t, void *>{0x49a910, (void *)&h9zk_free<0x49a910>},
    std::pair<uint32_t, void *>{0x49e0f0, (void *)&h9zk_free<0x49e0f0>},
    std::pair<uint32_t, void *>{0x4a7190, (void *)&h9zk_free<0x4a7190>},
    std::pair<uint32_t, void *>{0x4b7000, (void *)&h9zk_free<0x4b7000>},
    std::pair<uint32_t, void *>{0x4d0ed0, (void *)&h9zk_free<0x4d0ed0>},
    std::pair<uint32_t, void *>{0x4e0eb0, (void *)&h9zk_free<0x4e0eb0>},
    std::pair<uint32_t, void *>{0x5435a0, (void *)&h9zk_free<0x5435a0>},
    std::pair<uint32_t, void *>{0x726060, (void *)&h9zk_free<0x726060>},
    std::pair<uint32_t, void *>{0x744a10, (void *)&h9zk_free<0x744a10>},
    std::pair<uint32_t, void *>{0x757d10, (void *)&h9zk_free<0x757d10>},
    std::pair<uint32_t, void *>{0x7fa9c0, (void *)&h9zk_free<0x7fa9c0>},
    std::pair<uint32_t, void *>{0x815470, (void *)&h9zk_free<0x815470>},
    std::pair<uint32_t, void *>{0x853630, (void *)&h9zk_free<0x853630>},
    std::pair<uint32_t, void *>{0x876530, (void *)&h9zk_free<0x876530>},
    std::pair<uint32_t, void *>{0x8839b0, (void *)&h9zk_free<0x8839b0>},
    std::pair<uint32_t, void *>{0x8e3620, (void *)&h9zk_free<0x8e3620>},
    std::pair<uint32_t, void *>{0x8f92b0, (void *)&h9zk_free<0x8f92b0>},
    std::pair<uint32_t, void *>{0x964eb0, (void *)&h9zk_free<0x964eb0>},
    std::pair<uint32_t, void *>{0x9836a0, (void *)&h9zk_free<0x9836a0>},
    std::pair<uint32_t, void *>{0x9db400, (void *)&h9zk_free<0x9db400>},
    std::pair<uint32_t, void *>{0x9df0e0, (void *)&h9zk_free<0x9df0e0>},
    std::pair<uint32_t, void *>{0x9ec270, (void *)&h9zk_free<0x9ec270>},
    std::pair<uint32_t, void *>{0x9f4210, (void *)&h9zk_free<0x9f4210>},
    std::pair<uint32_t, void *>{0xa0b120, (void *)&h9zk_free<0xa0b120>},
    std::pair<uint32_t, void *>{0xa0e1b0, (void *)&h9zk_free<0xa0e1b0>},
    std::pair<uint32_t, void *>{0xa1f980, (void *)&h9zk_free<0xa1f980>},
    std::pair<uint32_t, void *>{0xa28a40, (void *)&h9zk_free<0xa28a40>},
    std::pair<uint32_t, void *>{0xa2a9d0, (void *)&h9zk_free<0xa2a9d0>},
    std::pair<uint32_t, void *>{0xa2d290, (void *)&h9zk_free<0xa2d290>},
    std::pair<uint32_t, void *>{0xaa1b10, (void *)&h9zk_free<0xaa1b10>},
    std::pair<uint32_t, void *>{0xb129d0, (void *)&h9zk_free<0xb129d0>},
    std::pair<uint32_t, void *>{0xb34180, (void *)&h9zk_free<0xb34180>},
    std::pair<uint32_t, void *>{0xb74a70, (void *)&h9zk_free<0xb74a70>},
    std::pair<uint32_t, void *>{0xb916a0, (void *)&h9zk_free<0xb916a0>},
    std::pair<uint32_t, void *>{0xb94390, (void *)&h9zk_free<0xb94390>},
    std::pair<uint32_t, void *>{0xb96ef0, (void *)&h9zk_free<0xb96ef0>},
    std::pair<uint32_t, void *>{0x410750, (void *)&h9zk_method<0x410750>},
    std::pair<uint32_t, void *>{0x4a4950, (void *)&h9zk_method<0x4a4950>},
    std::pair<uint32_t, void *>{0x731e10, (void *)&h9zk_method<0x731e10>},
    std::pair<uint32_t, void *>{0x73a660, (void *)&h9zk_method<0x73a660>},
    std::pair<uint32_t, void *>{0x87f2b0, (void *)&h9zk_method<0x87f2b0>},
    std::pair<uint32_t, void *>{0x9831c0, (void *)&h9zk_method<0x9831c0>},
    std::pair<uint32_t, void *>{0xa0b1c0, (void *)&h9zk_method<0xa0b1c0>},
    std::pair<uint32_t, void *>{0xa2a200, (void *)&h9zk_method<0xa2a200>},
    std::pair<uint32_t, void *>{0xa2aef0, (void *)&h9zk_method<0xa2aef0>},
    std::pair<uint32_t, void *>{0xac3a80, (void *)&h9zk_method<0xac3a80>},
    std::pair<uint32_t, void *>{0xb11320, (void *)&h9zk_method<0xb11320>},
    std::pair<uint32_t, void *>{0xb329c0, (void *)&h9zk_method<0xb329c0>},
    std::pair<uint32_t, void *>{0xb935a0, (void *)&h9zk_method<0xb935a0>},
    std::pair<uint32_t, void *>{0xba5a90, (void *)&h9zk_method<0xba5a90>},
    std::pair<uint32_t, void *>{0x617600, (void *)h9zk_progress}};
// a record's writer: made (0xC56D00, kept where asked: at 0x1E800), each field described (0xC51360) and written (0xC53340), finished (0xC50AA0,
// 0xC501D0); a stream readied (0xC55040). Noted with what each is given; what they give back made up
static void __fastcall h9zk_writer(void **out, void *room, U bytes) { dev_note(0xc56d00, h6_at(room)), dev_note(0xc56d00, bytes); *out = arena<void>(0x1e800); }
static U __thiscall h9zk_describe(void *w, void *at, U size, U a, U b, U c) { for (U v : {h6_at(w), h6_at(at), size, a, b, c}) dev_note(0xc51360, v); return dev_next(); }
static void __thiscall h9zk_write(void *w, U what) { dev_note(0xc53340, h6_at(w)), dev_note(0xc53340, what); }
static void __thiscall h9zk_finish(void *w) { dev_note(0xc50aa0, h6_at(w)); }
static U __thiscall h9zk_close(void *w, U a) { dev_note(0xc501d0, h6_at(w)), dev_note(0xc501d0, a); return dev_next(); }
static void __thiscall h9zk_ready(void *stream) { dev_note(0xc55040, h6_at(stream)); }
// a window shown or hidden (0x6AFC20, 0x6B0990); the game's settings made (0x6C1DA0: staged at 0x1F400); the terrain (0x40A090: at 0x1F500)
// and the parts' keeper (0x7048E0: at 0x1F600, set on or off by 0x703E90)
static void __thiscall h9zk_show(void *w) { dev_note(0x6afc20, h6_at(w)); }
static void __thiscall h9zk_hide(void *w) { dev_note(0x6b0990, h6_at(w)); }
static void *__cdecl h9zk_settings() { dev_note(0x6c1da0, 0); return arena<void>(0x1f400); }
static void *__cdecl h9zk_terrain() { dev_note(0x40a090, 0); return arena<void>(0x1f500); }
static void *__cdecl h9zk_parts() { dev_note(0x7048e0, 0); return arena<void>(0x1f600); }
static void __thiscall h9zk_part(void *keeper, U part, U on) { dev_note(0x703e90, h6_at(keeper)), dev_note(0x703e90, part), dev_note(0x703e90, on); }
// the step panel's: its step number (0xA1ADB0: often small, at times anything), formatted (sprintf: noted, and written as the game's would), a
// title set (0x4D7E70: the text noted), a list selection, number and flag fields bound, and two parts refreshed: all noted
static int __thiscall h9zk_step_number(void *w) { dev_note(0xa1adb0, h6_at(w)); return dev_next() % 3 ? (int)(dev_next() % 40) : (int)dev_next(); }
static int __cdecl h9zk_sprintf(char *to, const char *format, int n) { dev_note(0xddcdb5, (U)(uintptr_t)format), dev_note(0xddcdb5, (U)n); return snprintf(to, 0x30, "Step: %d", n); }
static void __thiscall h9zk_title(void *w, const char *text) {
    dev_note(0x4d7e70, h6_at(w));
    for (const char *c = text; *c; c++) dev_note(0x4d7e70, (U)(uint8_t)*c);
}
template <U AT> static void __thiscall h9zk_bound(void *w, void *to) { dev_note(AT, h6_at(w)), dev_note(AT, h6_at(to)); }
static void __thiscall h9zk_flag_field(void *w, void *to, U a) { dev_note(0x6abd60, h6_at(w)), dev_note(0x6abd60, h6_at(to)), dev_note(0x6abd60, a); }
template <U AT> static void __thiscall h9zk_noted(void *w) { dev_note(AT, h6_at(w)); }
// the graphs': the park rated and so on (noted), the 0x40DA80 object (at 0x1F900) told of a place, a graph pushed a value
static void *__cdecl h9zk_rater() { dev_note(0x40da80, 0); return arena<void>(0x1f900); }
static void __thiscall h9zk_told(void *w, void *of) { dev_note(0x7b5010, h6_at(w)), dev_note(0x7b5010, h6_at(of)); }
static void __thiscall h9zk_push(void *graph, U value) { dev_note(0x611af0, h6_at(graph)), dev_note(0x611af0, value); }
static U g_h9zk_window_calls[1];   // (a window before: its call 0 deletes it, noted)
// (the start-up takes nothing and is cdecl: called through this, so that what it gives back is kept)
static void *g_h9zk_fn;
static U g_h9zk_given;
static void __thiscall h9zk_given_by(void *) { g_h9zk_given = ((U(__cdecl *)())g_h9zk_fn)(); }
static void __thiscall h9zk_given_by_self(void *self) { g_h9zk_given = ((U(__thiscall *)(void *))g_h9zk_fn)(self); }
static Result h9zk_run(void *fn, U at, int arguments) {
    g_h9zk_fn = fn, g_h9zk_given = 0;
    const bool keeps = at == 0xcb0be0 || at == 0xcb0510 || at == 0xcb0a20;
    Result got = h9zj_run(at == 0x4787c0 ? (void *)h9zk_given_by : keeps ? (void *)h9zk_given_by_self : fn, at, arguments);
    got.i = got.i * 31 + g_h9zk_given;
    for (U g : h9zk_all) got.i = got.i * 31 + *(U *)(uintptr_t)g;
    return got;
}
static void h9zk_set_up(Rng &r, U at, U scope) {
    auto A = [](uint32_t o) { return (uint32_t)(uintptr_t)arena<void>(o); };
    h9zj_set_up(r, at, scope);
    U *const a = arena<U>(0x60);
    switch (at) {
    case 0x66fa40: {
        // a name given or none; the thing; the handle's list (empty, or one reference in it already); a window before or none
        a[1] = r.range(0, 2) ? A(0x6c00) : 0, arena<U>(0x6c00)[0] = h9i_held(0x6c40, r);
        a[2] = A(0x1e000);
        const U h = 0x1e900;
        arena<U>(h + 0x20)[0] = A(h + 0x80);
        if (r.range(0, 2)) arena<U>(h + 0x80)[0] = A(h + 0x80), arena<U>(h + 0x84)[0] = A(h + 0x80);
        else arena<U>(h + 0x80)[0] = A(h + 0xa0), arena<U>(h + 0x84)[0] = A(h + 0xa0), arena<U>(h + 0xa0)[0] = A(h + 0x80), arena<U>(h + 0xa4)[0] = A(h + 0x80);
        g_h9zk_window_calls[0] = (U)(uintptr_t)h9d_destroy, arena<U>(0x1f800)[0] = (U)(uintptr_t)g_h9zk_window_calls;
        h9h_give(0x12f8150, r.range(0, 2) ? A(0x1f800) : 0), h9h_give(0x12f83f0, r.next());
        g_h9y_made_at = 0;
        break;
    }
    case 0xc0bed0:
        // the room asked for (its upper half goes into every default's word); whatever was in the keeper before
        a[1] = r.next();
        for (U k = 0; k < 0x278 / 4; k++) arena<U>(0x100)[k] = r.next();
        h9h_give(0x13e3318, r.next());
        break;
    case 0xcb0be0:
    case 0xcb0510:
    case 0xcb0a20: {
        // the stream, with an error or not; the record's fields anything
        const U stream = at == 0xcb0be0 ? 0x30 : at == 0xcb0510 ? 0x20 : 0x18;
        for (U k = 0; k < 0x40; k++) arena<U>(0x100)[k] = r.next();
        arena<U>(0x100 + stream)[0] = A(0x1f000), arena<U>(0x1f014)[0] = r.range(0, 3) ? 0 : r.next() | 1;
        break;
    }
    case 0x70b860:
        // mode 7 or another; the settings there or not, their bit 1 set or not
        a[0] = r.range(0, 2) ? 7 : r.next() % 12;
        arena<U>(0x1f400 + 0x68)[0] = r.next();
        h9h_give(0x1305dd8, r.range(0, 2) ? A(0x1f480) : 0), arena<U>(0x1f480 + 0x68)[0] = r.next();
        for (U k = 0; k < 14; k++) arena<U>(0x100 + 0x158)[k] = A(0x1f700 + 0x10 * k);
        break;
    case 0x701f50:
        // the page asked for: the one it is on, one up to 10, or beyond
        arena<U>(0x100 + 0x124)[0] = r.next() % 14, arena<uint8_t>(0x100 + 0x12c)[0] = (uint8_t)r.next();
        a[0] = r.range(0, 4) ? r.next() % 12 : r.range(0, 2) ? arena<U>(0x100 + 0x124)[0] : r.next();
        arena<U>(0x1f500 + 0x60)[0] = r.next();
        break;
    case 0xa23330: {
        // what it watches with a step or none; its parts somewhere (the three lists written to)
        for (U k = 0; k < 0x30; k++) arena<U>(0x100 + 0xfc)[k] = r.next();
        arena<U>(0x100 + 0x128)[0] = A(0x1e000), arena<U>(0x100 + 0x12c)[0] = A(0x1e200), arena<U>(0x100 + 0x120)[0] = A(0x1e400);
        arena<U>(0x100 + 0xfc)[0] = A(0x1e600), arena<U>(0x1e600 + 0x84)[0] = r.range(0, 4) ? A(0x1e700) : 0;
        arena<U>(0x1e700 + 8)[0] = A(0x1e800), arena<U>(0x1e800 + 0x3c)[0] = r.next();   // (a step always has its record: the game reads it)
        break;
    }
    case 0x707070:
        // thirteen graphs, each its values somewhere and an index into them
        for (U k = 0; k < 13; k++) {
            arena<U>(0x100 + 0x60 + 0x14 * k)[0] = A(0x1f000 + 0x40 * k), arena<U>(0x100 + 0x64 + 0x14 * k)[0] = r.next() % 16;
            for (U j = 0; j < 16; j++) arena<U>(0x1f000 + 0x40 * k)[j] = r.next();
        }
        break;
    case 0x4787c0:
        for (U g : {0x1103a88u, 0x12f4b1cu, 0x12f5770u, 0x13412dcu, 0x13422b0u, 0x134276cu, 0x1342788u, 0x13ce71cu, 0x13ce934u, 0x13d0200u}) h9h_give(g, r.next());
        break;
    case 0x4284b0:
    case 0x428fb0:
        // the fixed lighting flag set or not; the curves' counts (and what is between them) anything
        for (U k = 0; k < 0x24 * 4; k++) arena<U>(0x100 + 0x420)[k] = r.next();
        arena<uint8_t>(0x100 + 0x669)[0] = (uint8_t)(r.range(0, 2) ? r.range(1, 256) : 0);
        break;
    }
    (void)A, (void)a;
}
static std::vector<std::pair<uint32_t, void *>> h9zk_stubs() {
    using Stub = std::pair<uint32_t, void *>;
    std::vector<Stub> own = h9zj_stubs();
    for (const Stub &o : std::initializer_list<Stub>{Stub{0x66b7f0, (void *)h9zk_thing_picture_esi}, Stub{0x63a3a0, (void *)&h9d_named<0x63a3a0, U>},
                                                         Stub{0x66ca30, (void *)&h9i_made<0x66ca30, U>}, Stub{0x66d1c0, (void *)&h9i_made<0x66d1c0, U>},
                                                         Stub{0x66e3e0, (void *)&h9i_made<0x66e3e0, U>}, Stub{0x66db80, (void *)&h9j_done<0x66db80>},
                                                         Stub{0x642910, (void *)&h9j_done<0x642910, U, U, U, U, U, U>},
                                                         Stub{0x426790, (void *)h9zk_key}, Stub{0x428450, (void *)h9zk_colour_key},
                                                         Stub{0xca2030, (void *)h9zk_pool_start}, Stub{0xca2060, (void *)h9zk_pool_give},
                                                         Stub{0xbcdfd0, (void *)h9zk_aligned}, Stub{0xc0aee0, (void *)h9zk_default},
                                                         Stub{0xc56d00, (void *)h9zk_writer}, Stub{0xc51360, (void *)h9zk_describe}, Stub{0xc53340, (void *)h9zk_write},
                                                         Stub{0xc50aa0, (void *)h9zk_finish}, Stub{0xc501d0, (void *)h9zk_close}, Stub{0xc55040, (void *)h9zk_ready},
                                                         Stub{0x6afc20, (void *)h9zk_show}, Stub{0x6b0990, (void *)h9zk_hide}, Stub{0x6c1da0, (void *)h9zk_settings},
                                                         Stub{0x40a090, (void *)h9zk_terrain}, Stub{0x7048e0, (void *)h9zk_parts}, Stub{0x703e90, (void *)h9zk_part},
                                                         Stub{0xa1adb0, (void *)h9zk_step_number}, Stub{0xddcdb5, (void *)h9zk_sprintf}, Stub{0x4d7e70, (void *)h9zk_title},
                                                         Stub{0x6a0040, (void *)&h9zk_bound<0x6a0040>}, Stub{0x6a8380, (void *)&h9zk_bound<0x6a8380>},
                                                         Stub{0x6abd60, (void *)h9zk_flag_field}, Stub{0xa21490, (void *)&h9zk_noted<0xa21490>},
                                                         Stub{0xa20aa0, (void *)&h9zk_noted<0xa20aa0>}, Stub{0x705200, (void *)&h9zk_noted<0x705200>},
                                                         Stub{0x704cf0, (void *)&h9zk_noted<0x704cf0>}, Stub{0x40da80, (void *)h9zk_rater}, Stub{0x7b5010, (void *)h9zk_told},
                                                         Stub{0x611af0, (void *)h9zk_push}})
        own.push_back(o);
    for (const Stub &o : h9zk_start_steps) own.push_back(o);
    return own;
}
#else
    {
        using Stub = std::pair<uint32_t, void *>;
        struct Case { uint32_t at; void (*gen)(Rng &); Result (*call)(void *); };
#define H9ZK(AT, SCOPE, ARGUMENTS) Case{AT, [](Rng &r) { h9zk_set_up(r, AT, SCOPE); }, [](void *fn) { return h9zk_run(fn, AT, ARGUMENTS); }}
        const Case cases[] = {H9ZK(0x66fa40, 0x12f8170, 3), H9ZK(0x4284b0, 0, 0), H9ZK(0x428fb0, 0, 0), H9ZK(0xc0bed0, 0, 1), H9ZK(0x4787c0, 0, 0), H9ZK(0xcb0be0, 0, 0), H9ZK(0xcb0510, 0, 0), H9ZK(0xcb0a20, 0, 0), H9ZK(0x70b860, 0, 1), H9ZK(0x701f50, 0, 1), H9ZK(0xa23330, 0, 0), H9ZK(0x707070, 0, 0)};
#undef H9ZK
        const std::vector<Stub> own = h9zk_stubs();
        for (const Case &c : cases) {
            Test t{c.at, c.gen, c.call};
            std::vector<Stub> stubs;   // (never a stand-in for the function tested)
            for (const Stub &o : own)
                if (o.first != c.at) stubs.push_back(o);
            for (const Stub &s : h9f_stubs())
                if (s.first != c.at && std::none_of(stubs.begin(), stubs.end(), [&s](const Stub &o) { return o.first == s.first; })) stubs.push_back(s);
            h6_with(t, stubs, h9zk_all);
            quick(t);
        }
    }
#endif
