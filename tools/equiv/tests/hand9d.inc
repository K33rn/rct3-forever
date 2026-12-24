// Hand-written batch 9d (forever/src/rewrite/hand9d.cpp). The controls the stand-ins make are whole ones in the arena: sizes and
// places at random, lists with texts in them. Uses hand9c.inc's texts (some here filling their room).
#if EQUIV_PART == 1
static float h9d_number() { return (float)(int32_t)(dev_next() % 20000) / 16.0f - 300.0f; }
static void __thiscall h9d_destroy(void *self, U a) { dev_note(0xd0, h6_at(self)), dev_note(0xd0, a); }
template <uint32_t TAG> static float *__thiscall h9d_size(void *self, float *to) {
    dev_note(TAG, h6_at(self));
    to[0] = h9d_number(), to[1] = h9d_number();
    return to;
}
static void *g_h9d_calls[64];
static void h9d_window(U *w) {
    for (void *&c : g_h9d_calls) c = nullptr;
    g_h9d_calls[0] = (void *)h9d_destroy, g_h9d_calls[8] = (void *)&h9d_size<0xd8>, g_h9d_calls[61] = (void *)&h9d_size<0xdf>;
    w[0] = (U)(uintptr_t)g_h9d_calls;
    for (int k = 0; k < 4; k++) ((float *)w)[0x7c / 4 + k] = h9d_number();
}
static void *__cdecl h9d_alloc(uint32_t size) {   // all of it, whatever its size
    dev_note(0xbcdfc0, size);
    uint32_t &next = *arena<uint32_t>(0x2c);
    void *p = arena<void>(next);
    next += (size + 15) & ~15u;
    return p;
}
template <uint32_t TAG, class... A> static void *__thiscall h9d_made(U *self, A... a) {
    h6_note<TAG>((U)(uintptr_t)self, a...);
    h9d_window(self);
    self[0x94 / 4] = dev_next();
    if (TAG == 0x69f710) {   // (a list: room for 20 entries)
        U *texts = (U *)dev_take(0x50);
        for (int k = 0; k < 20; k++) {
            H9cText *t = h9c_new(true);
            t->holders = 1 + dev_next() % 2, texts[k] = (U)(uintptr_t)t;
        }
        self[0x2cc / 4] = (U)(uintptr_t)texts;
    }
    return self;
}
static void *__thiscall h9d_title(U *self, U a, U b, const U *found, U c) {
    for (U v : {h6_at(self), a, b, (U)(found[2] != 0), c}) dev_note(0x6ab4e0, v);
    h9d_window(self);
    return self;
}
static H9cText **__thiscall h9d_language(H9cText **out) { h9c_language(out); return out; }
static void __thiscall h9d_count(U *list, U n) { dev_note(0x6a0b20, h6_at(list)), dev_note(0x6a0b20, n); list[0x170 / 4] = n; }
static U __thiscall h9d_smoothing(void *self) { dev_note(0x483810, h6_at(self)); return dev_next() % 5; }
static H9cText *__thiscall h9d_widened(H9cText *t, const char *from) {   // (sometimes with no room for its end, which isn't there then)
    h9c_widened(t, from);
    if (dev_next() % 3 == 0) t->room = t->length;
    else if (dev_next() % 4 == 0) ((uint16_t *)t->chars)[t->length] = 7;
    return t;
}
static int __cdecl h9d_print(char *to, const char *format, U a, U b, U c, U d) {
    h9c_note(0xddcdb5, format);
    int n = 0;
    for (const char *f = format; *f; f++) n += *f == '%';
    const U given[4] = {a, b, c, d};
    for (int k = 0; k < n && k < 4; k++) dev_note(0xddcdb5, given[k]);
    const uint32_t digits = dev_next() % 6;
    for (uint32_t k = 0; k < digits; k++) to[k] = (char)(0x30 + dev_next() % 0xc0);
    to[digits] = 0;
    return (int)digits;
}
template <uint32_t TAG> static void __thiscall h9d_text(void *self, H9cText **t) { dev_note(TAG, h6_at(self)), h9c_note(TAG, *t); }
static void __thiscall h9d_tooltip(void *self, const U *found) { dev_note(0xbd14e0, h6_at(self)), dev_note(0xbd14e0, found[2]); }
static void __fastcall h9d_missing(const U **found) { dev_note(0x49b9f0, (*found)[2]); }
// a flag's tick box: the dialog's own flags (its +0x374) change, and the rows' controls come to be there
static void __thiscall h9d_flag(void *self, U *flags, U bit) {
    const bool own = (U)(uintptr_t)flags == (U)(uintptr_t)arena<void>(0x100 + 0x374);
    for (U v : {h6_at(self), (U)(uintptr_t)flags, bit}) dev_note(0x6abd60, v);
    if (!own) return;
    *flags = dev_next();
    for (U at = 0xf0; at < 0x168; at += 4) *arena<U>(0x100 + at) = dev_next() % 2 ? (U)(uintptr_t)arena<void>(0x1800 + at) : 0;
}
static void __thiscall h9d_put(void *self, U how, void *on, const U *where) {
    for (U v : {h6_at(self), how, h6_at(on), where[0], where[1], where[2], where[3]}) dev_note(0x6b1640, v);
}
template <uint32_t TAG> static void __thiscall h9d_rect(void *self, const U *where) {
    for (U v : {h6_at(self), where[0], where[1], where[2], where[3]}) dev_note(TAG, v);
}
static void __thiscall h9d_slider(void *self, U y, U **a, U **b, U **c, const char *name, U low, U high, U w, U x, U l, U z, U step) {
    h9c_note(0x601710, name);
    for (U v : {h6_at(self), y, (U)(uintptr_t)a, (U)(uintptr_t)b, (U)(uintptr_t)c, low, high, w, x, l, z, step}) dev_note(0x601710, v);
    for (U **to : {a, b, c})
        if (to) *to = (U *)h9d_alloc(0x90), h9d_window(*to);
}
static const U h9d_globals[] = {0x12f4618, 0x10ed820, 0x10eea28, 0x10ed780, 0x133a2c0, 0x10edaf0, 0x133a2c4, 0x10ed848, 0x12f018c, 0x12f460c, 0x10edba0};
// TrackEditor::Build's: a picture reference, names joined, and the parts that fill in what it reads back
static U *h9d_pictured(U *ref) {
    U *const of = (U *)dev_take(0x10), *const picture = (U *)dev_take(0x10);
    ((float *)picture)[2] = h9d_number(), ((float *)picture)[3] = h9d_number();
    of[3] = (U)(uintptr_t)picture, ref[2] = (U)(uintptr_t)of;
    return ref;
}
static U *__thiscall h9d_art(U *entry, U *ref) { dev_note(0x4f06b0, (U)(uintptr_t)entry); return h9d_pictured(ref); }
static U *__thiscall h9d_picture(U *ref, const char *name, U table, U flag) {
    h9c_note(0x41cb90, name), dev_note(0x41cb90, table), dev_note(0x41cb90, flag);
    return h9d_pictured(ref);
}
static H9cText **__thiscall h9d_with_mark(H9cText **a, H9cText **out, const char *mark) { h9c_note(0x403be0, *a), h9c_note(0x403be0, mark); *out = h9c_new(true); return out; }
static H9cText **__thiscall h9d_joined(H9cText **a, H9cText **out, H9cText **b) {   // (at times the second itself)
    h9c_note(0x403bb0, *a), h9c_note(0x403bb0, *b);
    if (dev_next() % 4) *out = h9c_new(true);
    else *out = *b, (*b)->holders++;
    return out;
}
static H9cText **__thiscall h9d_scope_name(H9cText **out, void *scope) { dev_note(0x41c740, h6_at(scope)); *out = h9c_new(true); return out; }
static H9cText **__thiscall h9d_full_name(H9cText **out, H9cText **name, void *on, void *scope) {
    h9c_note(0x6a39d0, *name), dev_note(0x6a39d0, h6_at(on)), dev_note(0x6a39d0, h6_at(scope));
    *out = h9c_new(true);
    return out;
}
template <uint32_t TAG, class... A> static void *__thiscall h9d_named(U *self, U a, H9cText **name, A... more) {
    h6_note<TAG>((U)(uintptr_t)self, a, more...), h9c_note(TAG, *name);
    h9d_window(self);
    return self;
}
static void h9d_random_bits(uint8_t *can_have) { for (int k = 0; k < 6; k++) can_have[0x20 + k] = dev_next() & 1; }
static void *__thiscall h9d_pieces(uint8_t *self, U n) { h6_note<0x5d1e60>((U)(uintptr_t)self, n), h9d_random_bits(self); return self; }
static void __thiscall h9d_allowed(void *self, uint8_t *can_have) { dev_note(0x59d940, (U)(uintptr_t)self); if (dev_next() & 1) h9d_random_bits(can_have); }
static void *__thiscall h9d_ride(void *park) { dev_note(0x448200, h6_at(park)); return arena<void>(0x1000); }
static void __thiscall h9d_start(U *self, void *park, U n) {
    dev_note(0x4f8100, h6_at(self)), dev_note(0x4f8100, h6_at(park)), dev_note(0x4f8100, n);
    self[0x5cc / 4] = dev_next() % 4 ? (U)(uintptr_t)arena<void>(0x1000) : 0;
}
static uint8_t *__thiscall h9d_piece(void *self) {
    dev_note(0xbb3e70, h6_at(self));
    uint8_t *p = (uint8_t *)dev_take(0x10);
    p[0] = dev_next() % 3 ? 0x15 : (uint8_t)dev_next(), p[1] = dev_next() % 3 ? 3 + dev_next() % 2 : dev_next() % 4 ? dev_next() % 3 : 0xff;
    return p;
}
static void *__thiscall h9d_event(U *out, U event, U part) { dev_note(0xbeca40, event), dev_note(0xbeca40, part); return out; }
static void __thiscall h9d_advisor(U *self, U n) { dev_note(0x659770, h6_at(self)), dev_note(0x659770, n); self[0x2c / 4] = dev_next(), *(U **)0x12f8084 = self; }
static std::vector<uint32_t> h9d_editor_globals() {
    std::vector<uint32_t> g = {0x12f4ff0, 0x10ec9e8, 0x1106cf8, 0x1103c58, 0x12f4fe0, 0x12f83f0, 0x12f8084, 0x1103b6c, 0x1313c88, 0x12f4fe4};
    for (uint32_t k = 0; k < 64; k++) g.push_back(0x10ee328 + 4 * k);
    return g;
}
// MusicChooser::Build's: folders with up to three files, and the genres' room
static uint32_t g_h9d_files;
static bool __thiscall h9d_there_is(void *) { dev_note(0xe1, g_h9d_files); return g_h9d_files; }
static void __thiscall h9d_next(void *) { dev_note(0xe2, g_h9d_files); g_h9d_files--; }
static bool __thiscall h9d_is_folder(void *) { dev_note(0xe4, g_h9d_files); return dev_next() % 3 == 0; }
static void *g_h9d_file_calls[5] = {nullptr, (void *)h9d_there_is, (void *)h9d_next, nullptr, (void *)h9d_is_folder};
static void *g_h9d_file[1] = {g_h9d_file_calls};
static void h9d_note_bytes(uint32_t tag, H9cText **t) { dev_note(tag, (*t)->holders), h9c_note(tag, (const char *)(*t)->chars); }
static U __thiscall h9d_opened(void *) { dev_note(0xbe40d0, 0); return dev_next() & ((dev_next() & 1) ? ~0xffu : ~0u); }   // (a flag in its low byte)
static U *__thiscall h9d_find(U *self, H9cText **in, H9cText **pattern) {
    h9d_note_bytes(0xbe5570, in), h9d_note_bytes(0xbe5570, pattern);
    g_h9d_files = dev_next() % 4, self[1] = (U)(uintptr_t)g_h9d_file;
    return self;
}
static H9cText *__thiscall h9d_bytes(H9cText *t, const char *from) { h9c_note(0xbcfb10, from); return h9c_fill(t, from, strlen(from), false); }
static H9cText **__thiscall h9d_file_name(void *, H9cText **out) { dev_note(0x4042d0, g_h9d_files); *out = h9c_new(false); return out; }
static H9cText **__thiscall h9d_wide(H9cText **out, H9cText **from) { h9d_note_bytes(0xbcfef0, from); *out = h9c_new(true); return out; }
static void __thiscall h9d_add_music(void *self, H9cText **name, H9cText **title, H9cText **artist, U own) {
    dev_note(0x53eb40, h6_at(self)), dev_note(0x53eb40, own);
    for (H9cText **t : {name, title, artist}) h9c_note(0x53eb40, *t);
    if (dev_next() % 3 == 0) (*name)->holders++;
}
static void h9d_drop(H9cText *t) { if (!--t->holders) cheat_free_aligned(t->chars), cheat_free(t); }
static void __thiscall h9d_sort_music(void *self, H9cText *t) { dev_note(0x53eea0, h6_at(self)), h9c_note(0x53eea0, t), h9d_drop(t); }
static void *__thiscall h9d_style(U *self, H9cText **shown, H9cText **saved, U strength, U sound) {
    h9c_note(0x53cad0, *shown), h9c_note(0x53cad0, *saved), dev_note(0x53cad0, strength), dev_note(0x53cad0, sound);
    for (H9cText **t : {shown, saved})
        if (dev_next() % 2) (*t)->holders++;
    return self;
}
static void __thiscall h9d_room(U *self, U n) { dev_note(0x53c6e0, n); self[0] = (U)(uintptr_t)h9d_alloc(4 * n), self[1] = n; }
static const char *__cdecl h9d_documents() { dev_note(0xc03a80, 0); return dev_next() % 4 ? "Documents" : nullptr; }
template <uint32_t TAG> static H9cText **__thiscall h9d_some_text(H9cText **out) { dev_note(TAG, 0); *out = h9c_new(true); return out; }
static bool __thiscall h9d_file_there(H9cText **path) { h9d_note_bytes(0xbe45e0, path); return dev_next() % 3; }
static void *__thiscall h9d_open(void *self, H9cText **path, U how) { h9d_note_bytes(0xbe5fd0, path), dev_note(0xbe5fd0, how); return self; }
static const uint32_t h9d_genre_names[23] = {0x1300ea4, 0x12feae0, 0x13022c4, 0x13029fc, 0x13057ec, 0x12f8c5c, 0x12fe514, 0x12fa0d0, 0x130195c, 0x1305124, 0x1302e40, 0x12ff720,
                                             0x13036e4, 0x12ff448, 0x12f94ac, 0x12fe894, 0x12f89a0, 0x1303e54, 0x1300cac, 0x12ff26c, 0x12fe2c8, 0x1304c38, 0x1301fd0};
static std::vector<uint32_t> h9d_music_globals() {
    std::vector<uint32_t> g(h9d_genre_names, h9d_genre_names + 23);
    for (uint32_t at : {0x10edc20, 0x10ec9e4, 0x12f51e0, 0x12f51d0, 0x12f51d4, 0x12f51d8, 0x12f51dc}) g.push_back(at);
    return g;
}
// AvatarEditor::Build's
static void __stdcall h9d_parts(U *at, U size, U count, U make, U end) {
    for (U v : {(U)(uintptr_t)at, size, count, make, end}) dev_note(0xddcf99, v);
    for (U k = 0; k < size * count / 4; k++) at[k] = dev_next();
}
static void *__thiscall h9d_id(U *self, U a, U b, U c, U d) { h6_note<0xbd1940>(0u, a, b, c, d), self[0] = dev_next(), self[4] = 1; return self; }   // (up to four keys, then how many)
static void *__thiscall h9d_view(U *self, const char *file, U line, U a, U b, const U *id) {
    h9c_note(0x6b3570, file);
    for (U v : {h6_at(self), line, a, b, id[0]}) dev_note(0x6b3570, v);
    return self;
}
static void __fastcall h9d_picture_missing(const U **found) { dev_note(0x431360, (*found)[2]); }
static void *__thiscall h9d_scene(U *self, U a, U b, U c) { h6_note<0x6b3390>((U)(uintptr_t)self, a, b, c); self[0x50 / 4] = dev_next(); return self; }
static void __thiscall h9d_c_text(void *self, const char *t) { dev_note(0x67bb20, h6_at(self)), h9c_note(0x67bb20, t); }
static void __thiscall h9d_icon(void *self, U a, U b, void *button, const U *found, void *on, U c) {
    for (U v : {h6_at(self), a, b, h6_at(button), found[2], h6_at(on), c}) dev_note(0xa47190, v);
}
static H9cText **__thiscall h9d_item(void *self, H9cText **out, U k) { dev_note(0xa2c660, h6_at(self)), dev_note(0xa2c660, k); *out = h9c_new(true); return out; }
static U *__thiscall h9d_person(U *self, H9cText *name, U kind, U which, U size, U special) {
    h9c_note(0x746590, name);
    for (U v : {kind, which, size, special}) dev_note(0x746590, v);
    h9d_drop(name);
    self[0] = (U)(uintptr_t)h9c_new(true), self[1] = kind, self[2] = which, self[3] = size, self[4] = special;
    return self;
}
static void __stdcall h9d_kinds_gone(U *at, U size, U count, U) {   // (what the game's own does, last first)
    for (U k = count; k--;) h9d_drop((H9cText *)(uintptr_t)at[k * size / 4]);
}
static void __thiscall h9d_kinds_room(U *self, U n) {   // (at times with a kind picked)
    dev_note(0x745bd0, n);
    self[0] = (U)(uintptr_t)h9d_alloc(4 * n), self[1] = n;
    if (dev_next() % 3) return;
    U *t = (U *)dev_take(0x10);
    t[0] = (U)(uintptr_t)h9c_new(true);
    self[2] = (U)(uintptr_t)t;
}
// a titled label, with a text of its own already
template <uint32_t TAG, class... A> static void *__thiscall h9d_titled(U *self, A... a) {
    h9d_made<TAG, A...>(self, a...);
    self[0x114 / 4] = (U)(uintptr_t)h9c_new(true);
    return self;
}
static void *__thiscall h9d_turning(U *self, U a, U b) {
    h9d_made<0x7489d0, U, U>(self, a, b);
    self[0xde4 / 4] = dev_next(), self[0xef0 / 4] = dev_next();
    return self;
}
static const std::vector<uint32_t> h9d_avatar_globals = {0x13064d4, 0x10ec9e8, 0xf516dc, 0x12f83f0, 0x1342788};
// LaserDesigner::Build's: the laser at 0x1000 (its calls in it), what it costs, and controls named by texts of their own
static long double __thiscall h9d_cost(void *self) { dev_note(0xe5, h6_at(self)); return (long double)(int32_t)(dev_next() % 100000) / 7.0L; }
static void *g_h9d_laser_calls[10] = {nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, (void *)h9d_cost};
static void *__thiscall h9d_laser(void *self) { dev_note(0xadb340, h6_at(self)); return arena<void>(0x1000); }
template <uint32_t TAG> static void *__thiscall h9d_number_of(void *self) { dev_note(TAG, h6_at(self)); return arena<void>(0x1100); }
static void __thiscall h9d_keep(void *list, U *, U a, U b, U c, void *w) { for (U v : {h6_at(list), a, b, c, h6_at(w)}) dev_note(0xacd810, v); }
static U *__thiscall h9d_drawn(U *self, U a, H9cText **name, void *number, void *drawn, void *listener) {
    h9c_note(0xac8300, *name);
    for (U v : {h6_at(self), a, h6_at(number), h6_at(drawn), h6_at(listener)}) dev_note(0xac8300, v);
    h9d_window(self);
    return self;
}
static U *__thiscall h9d_words(U *self, U a, H9cText **name, void *number) {
    h9c_note(0xacc900, *name);
    for (U v : {h6_at(self), a, h6_at(number)}) dev_note(0xacc900, v);
    h9d_window(self);
    U *of = (U *)dev_take(0x60);
    of[0x4c / 4] = dev_next() % 40, self[0xf0 / 4] = (U)(uintptr_t)of;
    return self;
}
static long double __thiscall h9d_so_far(void *self) { dev_note(0xae17b0, h6_at(self)); return (long double)(int32_t)(dev_next() % 5000) / 13.0L; }
static H9cText **__fastcall h9d_money(H9cText **out, U n, U how) { dev_note(0x6be770, n), dev_note(0x6be770, how); *out = h9c_new(true); return out; }
static U *__thiscall h9d_colour(U *self, U a, U b, U c, U d) { for (U v : {a, b, c, d}) dev_note(0x402c40, v); self[0] = dev_next(); return self; }
static H9cText *h9d_listed(U *self) {   // (a list: room for 20 entries)
    U *texts = (U *)dev_take(0x50);
    for (int k = 0; k < 20; k++) texts[k] = (U)(uintptr_t)h9c_new(true);
    self[0x2cc / 4] = (U)(uintptr_t)texts;
    for (int k = 0; k < 4; k++) ((float *)self)[0x180 / 4 + k] = h9d_number();
    return nullptr;
}
static void *__thiscall h9d_named_list(U *self, U a, H9cText **name) { h9d_named<0x69f710>(self, a, name), h9d_listed(self); return self; }
static const std::vector<uint32_t> h9d_laser_globals = {0x13ce4cc, 0xf516dc, 0x1305dd8};
// FrontScreen::Build's: lists with a part to show, places as floats, and which expansions there are
static void __thiscall h9d_shown(void *self, U a) {   // (at times another menu comes to be the one shown)
    dev_note(0xe6, h6_at(self)), dev_note(0xe6, a);
    if (dev_next() % 3 == 0) *(U *)0x13428fc = (U)(uintptr_t)self;
}
static void *g_h9d_shown_calls[3] = {nullptr, nullptr, (void *)h9d_shown};
template <uint32_t TAG> static void *__thiscall h9d_parks(U *self, U a, U b, U n) {
    h9d_made<TAG, U, U, U>(self, a, b, n);
    self[1] = (U)(uintptr_t)g_h9d_shown_calls;
    return self;
}
template <uint32_t TAG, class... A> static long double __thiscall h9d_length(void *self, A... a) {
    h6_note<TAG>((U)(uintptr_t)self, a...);
    return (long double)(int32_t)(dev_next() % 100000) / 97.0L;
}
template <uint32_t TAG, class... A> static void __thiscall h9d_two(void *self, float *to, A... a) {
    h6_note<TAG>((U)(uintptr_t)self, a...);
    to[0] = h9d_number(), to[1] = h9d_number();
}
static void __thiscall h9d_files(void *self, U a, U files, U choices, H9cText **path, U kind) {
    h9c_note(0xa4c6c0, *path);
    for (U v : {h6_at(self), a, files, choices, kind}) dev_note(0xa4c6c0, v);
}
static void *__thiscall h9d_scenarios(U *self, U a, U b, H9cText **fresh, U n, U names, U files, U choices, H9cText **old) {
    h9c_note(0xa49240, *fresh), h9c_note(0xa49240, *old);
    for (U v : {a, b, n, names, files, choices}) dev_note(0xa49240, v);
    h9d_window(self);
    return self;
}
static void *__thiscall h9d_button(U *self, U a, H9cText **name, U id, U look) {   // (two have no name)
    for (U v : {h6_at(self), a, id, look}) dev_note(0x67be80, v);
    h9c_note(0x67be80, name ? *name : nullptr);
    h9d_window(self);
    return self;
}
static H9cText **__fastcall h9d_digits(H9cText **out, U n) { dev_note(0xcd23d0, n); *out = h9c_new(true); return out; }
static H9cText **__fastcall h9d_numbered(H9cText **out, const char *before, H9cText **number) {
    h9c_note(0x403ce0, before), h9c_note(0x403ce0, *number);
    *out = h9c_new(true);
    return out;
}
static U *__thiscall h9d_picture_text(U *ref, H9cText **name, U table, U flag) {
    h9d_note_bytes(0x41cab0, name), dev_note(0x41cab0, table), dev_note(0x41cab0, flag);
    return h9d_pictured(ref);
}
static void __thiscall h9d_menu_icon(void *self, U a, U b, void *button, const U *found, void *on, U c) {   // (the game's own by where they are)
    const U at = (U)(uintptr_t)found;
    for (U v : {h6_at(self), a, b, h6_at(button), at > 0x12f0000 && at < 0x1400000 ? at : found[2], h6_at(on), c}) dev_note(0xa47190, v);
}
static void __thiscall h9d_expansions(U *self) { dev_note(0x80a7f0, (U)(uintptr_t)self); *self = dev_next(); *(uint8_t *)0x130ac24 = 1; }
static const std::vector<uint32_t> h9d_front_globals = {0x1342920, 0x10f20b0, 0x10f20b4, 0x10f20b8, 0x130ac24, 0x130ac28, 0x1342900, 0x13428fc};
#else
    {
        // GameOptionsDialog::Build: the dialog at 0x100 with some controls of before, its page at 0x600, up to 5 modes of the screen
        // (the one in use mostly among them), every row that can be left out there or not
        Test options{0x60ab70,
                     [](Rng &r) {
                         h6_fresh(r);
                         auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                         U *self = arena<U>(0x100);
                         h9d_window(self);
                         for (U at = 0xe8; at < 0x3dc; at += 4) self[at / 4] = r.range(0, 1) ? A(0x700) : 0;
                         self[0x374 / 4] = r.next();
                         h9d_window(arena<U>(0x700));
                         h9d_window(arena<U>(0x600));
                         self[0xe0 / 4] = A(0x600);
                         U *screen = arena<U>(0x500);
                         screen[5] = A(0x540), screen[7] = r.range(0, 5);
                         for (int k = 0; k < 5; k++) arena<U>(0x540)[2 * k] = r.range(6, 25) * 100, arena<U>(0x540)[2 * k + 1] = r.range(4, 16) * 100;
                         const int now = r.range(0, 6);
                         if (now < 5) screen[1] = arena<U>(0x540)[2 * now], screen[2] = arena<U>(0x540)[2 * now + 1];
                         U *g = arena<U>(0x60);   // the globals
                         g[0] = A(0x500), g[1] = r.range(3, 6);
                         for (int k = 4; k < 11; k++) g[k] = k == 7 || !r.range(0, 2) ? r.next() & 1 : 0x100;
                         if (!r.range(0, 2)) g[5] = 0;
                         g[8] = r.range(0, 2) ? A(0x580) : 0;
                         if (r.range(0, 1)) arena<uint8_t>(0x580 + 0xc0)[0] = 0;
                     },
                     [](void *fn) {
                         for (int k = 0; k < 11; k++) *(U *)(uintptr_t)h9d_globals[k] = arena<U>(0x60)[k];
                         ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                         return Result{0};
                     }};
        h6_with(options,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9d_widened},
                 {0xbcf7d0, (void *)h9c_wide_copy}, {0xbd0490, (void *)h9c_none}, {0xbcffe0, (void *)&h9c_room<0xbcffe0>}, {0xbd1880, (void *)h9c_ref_end},
                 {0x4040f0, (void *)h9c_ref}, {0x41cb90, (void *)h9c_ref}, {0x453630, (void *)h9d_language}, {0xbce970, (void *)h9c_compare},
                 {0xddcdb5, (void *)h9d_print}, {0x6af540, (void *)&h6t<0x6af540>}, {0x6ab4e0, (void *)h9d_title},
                 {0x6abd90, (void *)&h9d_made<0x6abd90, U, U>}, {0x69f710, (void *)&h9d_made<0x69f710, U, U>}, {0x6a8d00, (void *)&h9d_made<0x6a8d00, U, U, U>},
                 {0x67be80, (void *)&h9d_made<0x67be80, U, U, U, U>}, {0xbd14e0, (void *)h9d_tooltip}, {0x49b9f0, (void *)h9d_missing},
                 {0x6a0b20, (void *)h9d_count}, {0x6a0040, (void *)&h6t<0x6a0040, U>}, {0x6a0560, (void *)&h6t<0x6a0560>}, {0x67b800, (void *)&h6t<0x67b800, U, U>},
                 {0x483810, (void *)h9d_smoothing}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, {0x6ae070, (void *)&h9d_text<0x6ae070>},
                 {0x4797c0, (void *)&h6f<0x4797c0>}, {0x479770, (void *)&h6f<0x479770>}, {0x9402f0, (void *)&h6t<0x9402f0>}, {0x6abd60, (void *)h9d_flag},
                 {0x6b1640, (void *)h9d_put}, {0x6b0990, (void *)&h6t<0x6b0990>}, {0x601710, (void *)h9d_slider}, {0x6a82d0, (void *)&h6t<0x6a82d0, U, U, U>},
                 {0x6a7920, (void *)&h6t<0x6a7920, U, U>}, {0xbe7450, (void *)&h9d_rect<0xbe7450>}, {0x6a3e90, (void *)&h6t<0x6a3e90>},
                 {0x6afaf0, (void *)&h9d_rect<0x6afaf0>}},
                std::vector<uint32_t>(h9d_globals, h9d_globals + 11));
        quick(options);

        // TrackEditor::Build: the editor at 0x100, named or not, in a scope of its own or the editor's (its events in or not); a ride
        // at 0x1000 with its track at 0x1800; some of the tooltips empty; the advisor there or not
        Test editor{0x4f89e0,
                    [](Rng &r) {
                        h6_fresh(r);
                        auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                        U *a = arena<U>(0x60);
                        a[0] = A(0x940), a[1] = r.next(), a[2] = r.range(0, 1) ? A(0x1d00) : 0, a[3] = r.range(0, 2) ? A(0x80) : 0;
                        arena<U>(0x80)[0] = A(0x1c00), arena<U>(0x1c00)[0] = r.range(1, 2), arena<U>(0x1c00)[1] = r.range(0, 6), arena<U>(0x1c00)[3] = A(0x1c20);
                        for (U scope : {0x1d00, 0x1d40}) {
                            arena<U>(scope)[1] = r.range(0, 1);
                            arena<U>(scope)[2] = r.range(0, 2) ? A(0x1d80) : 0;
                        }
                        strcpy(arena<char>(0x1d80), "Scope"), strcpy(arena<char>(0x1d90), "Tip"), arena<char>(0x1da0)[0] = 0;
                        arena<U>(0x1000)[0x364 / 4] = A(0x1a00), arena<U>(0x1a00)[3] = r.range(0, 1) ? A(0x1a40) : 0;
                        arena<uint8_t>(0x1000)[0x378] = (uint8_t)r.range(0, 1);
                        arena<U>(0x1000)[0x6f4 / 4] = A(0x1800);
                        if (!r.range(0, 3)) arena<U>(0x1800)[0x1a4 / 4] = 0;
                        h9d_window(arena<U>(0xd00));
                        const U g[10] = {A(0x1d40), r.next(), A(0x960), A(0x980), (U)r.range(0, 1), A(0xd00), r.range(0, 1) ? A(0x1b00) : 0, A(0x900), A(0xcc0), 0};
                        memcpy(arena<U>(0x1f80), g, sizeof g);
                        for (int k = 0; k < 32; k++) arena<U>(0x1e00)[2 * k] = r.next(), arena<U>(0x1e00)[2 * k + 1] = r.range(0, 3) ? A(0x1d90) : A(0x1da0);
                    },
                    [](void *fn) {
                        const auto at = h9d_editor_globals();
                        for (int k = 0; k < 10; k++) *(U *)(uintptr_t)at[k] = arena<U>(0x1f80)[k];
                        for (int k = 0; k < 64; k++) *(U *)(uintptr_t)at[10 + k] = arena<U>(0x1e00)[k];
                        const U *a = arena<U>(0x60);
                        void *got = ((void *(__thiscall *)(void *, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3]);
                        arena<U>(0x70)[0] = *(U *)0x12f4fe4, arena<U>(0x70)[1] = *(U *)0x12f8084;
                        return Result{h6_at(got)};
                    }};
        h6_with(editor,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbd0490, (void *)h9c_none}, {0xbd1880, (void *)h9c_ref_end}, {0x4040f0, (void *)h9c_ref}, {0x41cb90, (void *)h9d_picture},
                 {0x4f06b0, (void *)h9d_art}, {0x403be0, (void *)h9d_with_mark}, {0x403bb0, (void *)h9d_joined}, {0x41c740, (void *)h9d_scope_name},
                 {0x6a39d0, (void *)h9d_full_name}, {0x6af7e0, (void *)&h9d_named<0x6af7e0>}, {0x67be80, (void *)&h9d_named<0x67be80, U, U>},
                 {0x4bd4e0, (void *)&h9d_named<0x4bd4e0>}, {0x6ab2a0, (void *)&h9d_made<0x6ab2a0, U, U, U>}, {0x679fb0, (void *)&h9d_made<0x679fb0, U, U, U>},
                 {0x6a8d00, (void *)&h9d_made<0x6a8d00, U, U, U>}, {0x69a280, (void *)h9d_title}, {0x4f0390, (void *)&h9d_made<0x4f0390, U, U>},
                 {0x4efdf0, (void *)&h9d_made<0x4efdf0, U, U>}, {0x5eabd0, (void *)&h9d_made<0x5eabd0, U, U>}, {0x4f0080, (void *)&h9d_made<0x4f0080, U, U>},
                 {0x6af6c0, (void *)&h6t<0x6af6c0, U>}, {0xcd2b30, (void *)&h6t<0xcd2b30, U>}, {0x441030, (void *)&h6t<0x441030>}, {0x441090, (void *)&h6t<0x441090>},
                 {0x4b85a0, (void *)&h6t<0x4b85a0, U>}, {0x6af710, (void *)&h6t<0x6af710, U, U>}, {0x5d1e60, (void *)h9d_pieces}, {0x5d10b0, (void *)&h6t<0x5d10b0>},
                 {0x402bf0, (void *)&h6t<0x402bf0, U, U, U>}, {0xbeca40, (void *)h9d_event}, {0xbecc10, (void *)&h6t<0xbecc10, U>}, {0xbec5e0, (void *)&h6t<0xbec5e0>},
                 {0x4bbbb0, (void *)&h6t<0x4bbbb0, U>}, {0x67b4b0, (void *)&h6t<0x67b4b0, U, U>}, {0x67a7a0, (void *)&h6t<0x67a7a0, U>}, {0xbd14e0, (void *)h9d_tooltip},
                 {0x6b1640, (void *)h9d_put}, {0x448200, (void *)h9d_ride}, {0x4b4840, (void *)&h6tv<0x4b4840>}, {0x59d940, (void *)h9d_allowed},
                 {0xbb4280, (void *)&h6t<0xbb4280>}, {0xbb3e70, (void *)h9d_piece}, {0x5d24b0, (void *)&h6t<0x5d24b0>}, {0x6b0230, (void *)&h6t<0x6b0230, U, U>},
                 {0x6a9e50, (void *)&h6t<0x6a9e50, U, U>}, {0x679450, (void *)&h6t<0x679450>}, {0x6b1330, (void *)&h6t<0x6b1330, U, U>}, {0x6b0990, (void *)&h6t<0x6b0990>},
                 {0x6a7910, (void *)&h6t<0x6a7910, U, U>}, {0x4f1a70, (void *)&h6t<0x4f1a70>}, {0x4f8100, (void *)h9d_start}, {0x827790, (void *)&h6t<0x827790>},
                 {0x4c1740, (void *)&h6t<0x4c1740, U>}, {0x6afaf0, (void *)&h9d_rect<0x6afaf0>}, {0x659770, (void *)h9d_advisor}, {0x6595d0, (void *)&h6t<0x6595d0, U>},
                 {0x4bee50, (void *)&h6t<0x4bee50, U>}, {0x63b270, (void *)&h6t<0x63b270, U, U>}},
                h9d_editor_globals());
        quick(editor);

        // MusicChooser::Build: the chooser at 0x100; some of the genres' shown names missing
        Test chooser{0x5406f0,
                     [](Rng &r) {
                         h6_fresh(r);
                         U *g = arena<U>(0x1f00);
                         const uint16_t shown[] = {'R', 'o', 'c', 'k', 0};
                         memcpy(arena<void>(0x1e00), shown, sizeof shown);
                         for (int k = 0; k < 23; k++) g[k] = r.range(0, 4) ? (U)(uintptr_t)arena<void>(0x1e00 + 2 * r.range(0, 3)) : 0;
                         g[23] = r.range(0, 1), g[24] = r.next();
                         for (int k = 25; k < 30; k++) ((float *)g)[k] = (float)r.range(0, 1000) / 16.0f;
                     },
                     [](void *fn) {
                         const auto at = h9d_music_globals();
                         for (size_t k = 0; k < at.size(); k++) *(U *)(uintptr_t)at[k] = arena<U>(0x1f00)[k];
                         return Result{h6_at(((void *(__thiscall *)(void *, U))fn)(arena<void>(0x100), 0))};
                     }};
        h6_with(chooser,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbcf7d0, (void *)h9c_wide_copy}, {0xbd0490, (void *)h9c_none}, {0xbd1880, (void *)h9c_ref_end}, {0x4040f0, (void *)h9c_ref},
                 {0xcd2b30, (void *)&h6t<0xcd2b30, U>}, {0xcded30, (void *)&h6t<0xcded30, U, U>}, {0x53c6e0, (void *)h9d_room}, {0x53cad0, (void *)h9d_style},
                 {0xc03a80, (void *)h9d_documents}, {0x403be0, (void *)h9d_with_mark}, {0x403bb0, (void *)h9d_joined}, {0x458150, (void *)&h9d_some_text<0x458150>},
                 {0x458820, (void *)&h9d_some_text<0x458820>}, {0xbd01c0, (void *)h9c_narrowed}, {0xbe45e0, (void *)h9d_file_there}, {0xbe5fd0, (void *)h9d_open},
                 {0xbe40d0, (void *)h9d_opened}, {0x540610, (void *)&h6t<0x540610, U>}, {0xbe4f30, (void *)&h6t<0xbe4f30>}, {0xbcfb10, (void *)h9d_bytes},
                 {0xbe5570, (void *)h9d_find}, {0x4042d0, (void *)h9d_file_name}, {0xbcfef0, (void *)h9d_wide}, {0x53eb40, (void *)h9d_add_music},
                 {0xbe47b0, (void *)&h6t<0xbe47b0>}, {0x53eea0, (void *)h9d_sort_music}},
                h9d_music_globals());
        quick(chooser);

        // AvatarEditor::Build: the designer at 0x100, named or not, in a scope of its own or its own one's; up to 15 things to hold
        Test avatar{0x749dc0,
                    [](Rng &r) {
                        h6_fresh(r);
                        auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                        U *a = arena<U>(0x60);
                        a[0] = r.range(0, 1) ? A(0x1d00) : 0, a[1] = r.range(0, 2) ? A(0x80) : 0, a[2] = A(0x900);
                        arena<U>(0x80)[0] = A(0x1c00), arena<U>(0x1c00)[0] = r.range(1, 2), arena<U>(0x1c00)[1] = r.range(0, 6), arena<U>(0x1c00)[3] = A(0x1c20);
                        for (U scope : {0x1d00, 0x1d40}) {
                            arena<U>(scope)[1] = r.range(0, 1);
                            arena<U>(scope)[2] = r.range(0, 2) ? A(0x1d80) : 0;
                        }
                        strcpy(arena<char>(0x1d80), "Scope");
                        arena<U>(0x1e00)[0x1c / 4] = r.range(0, 15);
                        const U g[5] = {A(0x1d40), r.next(), r.next(), r.next(), A(0x1e00)};
                        memcpy(arena<U>(0x1f00), g, sizeof g);
                    },
                    [](void *fn) {
                        DWORD old;
                        VirtualProtect((void *)0xf516dc, 4, PAGE_READWRITE, &old);
                        for (size_t k = 0; k < 5; k++) *(U *)(uintptr_t)h9d_avatar_globals[k] = arena<U>(0x1f00)[k];
                        const U *a = arena<U>(0x60);
                        return Result{h6_at(((void *(__thiscall *)(void *, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2]))};
                    }};
        h6_with(avatar,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbcf7d0, (void *)h9c_wide_copy}, {0xbd0490, (void *)h9c_none}, {0xbd1880, (void *)h9c_ref_end}, {0x4040f0, (void *)h9c_ref},
                 {0x41cb90, (void *)h9d_picture}, {0x403be0, (void *)h9d_with_mark}, {0x403bb0, (void *)h9d_joined}, {0x41c740, (void *)h9d_scope_name},
                 {0x6af7e0, (void *)&h9d_named<0x6af7e0>}, {0xcd2b30, (void *)&h6t<0xcd2b30, U>}, {0x6ab2a0, (void *)&h9d_titled<0x6ab2a0, U, U, U>},
                 {0x6846f0, (void *)&h9d_made<0x6846f0, U, U, U, U>}, {0x69f710, (void *)&h9d_made<0x69f710, U, U>}, {0x67be80, (void *)&h9d_made<0x67be80, U, U, U, U>},
                 {0x746f50, (void *)&h9d_made<0x746f50, U, U, U>}, {0xddcf99, (void *)h9d_parts}, {0xbd1940, (void *)h9d_id}, {0x6b3570, (void *)h9d_view},
                 {0x6abd90, (void *)&h9d_made<0x6abd90, U, U>}, {0x7489d0, (void *)h9d_turning}, {0x431360, (void *)h9d_picture_missing}, {0x6b3390, (void *)h9d_scene},
                 {0xbeca40, (void *)h9d_event}, {0xbecc10, (void *)&h6t<0xbecc10, U>}, {0xbec5e0, (void *)&h6t<0xbec5e0>}, {0x6abd60, (void *)&h6t<0x6abd60, U, U>},
                 {0x6b1330, (void *)&h6t<0x6b1330, U, U>}, {0x67bb20, (void *)h9d_c_text}, {0x69ebf0, (void *)&h9d_made<0x69ebf0, U, U>}, {0x49b9f0, (void *)h9d_missing},
                 {0x6ae070, (void *)&h9d_text<0x6ae070>}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, {0xa47190, (void *)h9d_icon}, {0x69e990, (void *)&h6t<0x69e990, U>},
                 {0x69e940, (void *)&h6t<0x69e940, U>}, {0x69ebb0, (void *)&h6t<0x69ebb0, U, U>}, {0x69e950, (void *)&h6t<0x69e950, U, U>}, {0x6a0560, (void *)&h6t<0x6a0560>},
                 {0x6a0b20, (void *)h9d_count}, {0xa2c660, (void *)h9d_item}, {0x6a0040, (void *)&h6t<0x6a0040, U>}, {0x6a9e50, (void *)&h6t<0x6a9e50, U, U>},
                 {0x746590, (void *)h9d_person}, {0x745bd0, (void *)h9d_kinds_room},
                 {0xddcf39, (void *)h9d_kinds_gone}},
                h9d_avatar_globals);
        quick(avatar);

        // LaserDesigner::Build: the page at 0x100, its laser of each kind
        Test lasers{0xad1850,
                    [](Rng &r) {
                        h6_fresh(r);
                        U *self = arena<U>(0x100), *laser = arena<U>(0x1000);
                        laser[0] = (U)(uintptr_t)g_h9d_laser_calls;
                        ((float *)laser)[0x44 / 4] = (float)r.range(1, 9600) / 16.0f;
                        laser[0x50 / 4] = r.range(0, 1) ? 2 : r.range(0, 3);
                        self[0x10c / 4] = (U)(uintptr_t)arena<void>(0x900);
                        U *t = arena<U>(0x1e00);
                        t[0] = r.range(1, 2), t[1] = 1, t[2] = 4, t[3] = (U)(uintptr_t)arena<void>(0x1e20);
                        self[0x134 / 4] = (U)(uintptr_t)t;
                        const U g[3] = {(U)(uintptr_t)arena<void>(0x940), r.next(), (U)r.range(0, 1)};
                        memcpy(arena<U>(0x1f00), g, sizeof g);
                    },
                    [](void *fn) {
                        DWORD old;
                        VirtualProtect((void *)0xf516dc, 4, PAGE_READWRITE, &old);
                        for (size_t k = 0; k < 3; k++) *(U *)(uintptr_t)h9d_laser_globals[k] = arena<U>(0x1f00)[k];
                        ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                        return Result{0};
                    }};
        h6_with(lasers,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
                 {0xbcf7d0, (void *)h9c_wide_copy}, {0xbd0490, (void *)h9c_none}, {0xbd1880, (void *)h9c_ref_end}, {0x4040f0, (void *)h9c_ref},
                 {0x6a39d0, (void *)h9d_full_name}, {0xad12e0, (void *)&h6t<0xad12e0>}, {0xadb340, (void *)h9d_laser}, {0x6af7e0, (void *)&h9d_made<0x6af7e0, U, U>},
                 {0x6b1640, (void *)h9d_put}, {0xacd810, (void *)h9d_keep}, {0x6ab2a0, (void *)&h9d_titled<0x6ab2a0, U, U, U>}, {0xac9a00, (void *)&h9d_named<0xac9a00, U>},
                 {0xac94f0, (void *)&h9d_made<0xac94f0, U, U, U>}, {0xaccd00, (void *)&h9d_number_of<0xaccd00>}, {0xaccc40, (void *)&h9d_number_of<0xaccc40>},
                 {0xaccca0, (void *)&h9d_number_of<0xaccca0>}, {0xaccd60, (void *)&h9d_number_of<0xaccd60>}, {0xaccdc0, (void *)&h9d_number_of<0xaccdc0>},
                 {0xac8300, (void *)h9d_drawn}, {0xacc6a0, (void *)h9d_drawn}, {0xac8900, (void *)&h6t<0xac8900>}, {0xacc900, (void *)h9d_words},
                 {0x6a43e0, (void *)&h9d_named<0x6a43e0, U>}, {0xae17b0, (void *)h9d_so_far}, {0xbe7450, (void *)&h6t<0xbe7450, U>}, {0x6a3e90, (void *)&h6t<0x6a3e90>},
                 {0x6abd90, (void *)&h9d_named<0x6abd90>}, {0x67b4f0, (void *)&h9d_text<0x67b4f0>}, {0x6abd60, (void *)&h6t<0x6abd60, U, U>},
                 {0x6a8d00, (void *)&h9d_named<0x6a8d00, U>}, {0x6a8350, (void *)&h6t<0x6a8350, U, U, U>}, {0x6a8380, (void *)&h6t<0x6a8380, U>},
                 {0x6a7920, (void *)&h6t<0x6a7920, U, U>}, {0x6a7910, (void *)&h6t<0x6a7910, U, U>}, {0x6a82d0, (void *)&h6t<0x6a82d0, U, U, U>},
                 {0x6a8300, (void *)&h6t<0x6a8300, U>}, {0x6c1da0, (void *)&h6c<0x6c1da0>}, {0x6be770, (void *)h9d_money}, {0x6ab730, (void *)&h9d_made<0x6ab730, U, U, U>},
                 {0x41bea0, (void *)&h9d_text<0x41bea0>}, {0x69f710, (void *)h9d_named_list}, {0x6a0b20, (void *)h9d_count}, {0x6a0560, (void *)&h6t<0x6a0560>},
                 {0x6a0040, (void *)&h6t<0x6a0040, U>}, {0x6afaf0, (void *)&h9d_rect<0x6afaf0>}, {0x6846f0, (void *)&h9d_named<0x6846f0, U, U>},
                 {0x9ae410, (void *)&h9d_made<0x9ae410, U, U, U>}, {0x9aeed0, (void *)&h6t<0x9aeed0, U>}, {0x402c40, (void *)h9d_colour}, {0x6ad0b0, (void *)&h6t<0x6ad0b0, U>}},
                h9d_laser_globals);
        quick(lasers);

        // FrontScreen::Build: the screen at 0x100, named or not, in a scope of its own or its own one's; with expansions or not
        Test front{0xa4c810,
                   [](Rng &r) {
                       h6_fresh(r);
                       auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                       U *a = arena<U>(0x60);
                       a[0] = r.range(0, 1) ? A(0x1d00) : 0, a[1] = r.range(0, 2) ? A(0x80) : 0, a[2] = A(0x900), a[3] = A(0x920);
                       arena<U>(0x80)[0] = A(0x1c00), arena<U>(0x1c00)[0] = r.range(1, 2), arena<U>(0x1c00)[1] = r.range(0, 6), arena<U>(0x1c00)[3] = A(0x1c20);
                       for (U scope : {0x1d00, 0x1d40}) {
                           arena<U>(scope)[1] = r.range(0, 1);
                           arena<U>(scope)[2] = r.range(0, 2) ? A(0x1d80) : 0;
                       }
                       strcpy(arena<char>(0x1d80), "Scope");
                       const U g[6] = {A(0x1d40), r.next(), r.next(), r.next(), (U)r.range(0, 1), r.next()};
                       memcpy(arena<U>(0x1f00), g, sizeof g);
                   },
                   [](void *fn) {
                       for (size_t k = 0; k < 6; k++) *(U *)(uintptr_t)h9d_front_globals[k] = arena<U>(0x1f00)[k];
                       const U *a = arena<U>(0x60);
                       void *got = ((void *(__thiscall *)(void *, U, U, U, U))fn)(arena<void>(0x100), a[0], a[1], a[2], a[3]);
                       arena<U>(0x70)[0] = *(U *)0x1342900, arena<U>(0x70)[1] = *(U *)0x13428fc;
                       return Result{h6_at(got)};
                   }};
        h6_with(front,
                {{0xbcdfc0, (void *)h9d_alloc}, {0xbcdfd0, (void *)h9d_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free},
                 {0xbcf850, (void *)h9c_widened}, {0xbd0490, (void *)h9c_none}, {0xbd1880, (void *)h9c_ref_end}, {0x41cb90, (void *)h9d_picture},
                 {0x403be0, (void *)h9d_with_mark}, {0x403bb0, (void *)h9d_joined}, {0x41c740, (void *)h9d_scope_name}, {0x6a39d0, (void *)h9d_full_name},
                 {0xa46870, (void *)&h9d_named<0xa46870, U>}, {0x441030, (void *)&h6t<0x441030>}, {0x7468b0, (void *)&h9d_made<0x7468b0, U, U>},
                 {0x6a5e20, (void *)&h6t<0x6a5e20, U, U, U>}, {0x6af7e0, (void *)&h9d_named<0x6af7e0>}, {0x67be80, (void *)h9d_button},
                 {0x458150, (void *)&h9d_some_text<0x458150>}, {0x458130, (void *)&h9d_some_text<0x458130>}, {0xa4c6c0, (void *)h9d_files},
                 {0x6a2620, (void *)&h9d_named<0x6a2620, U, U>}, {0xa49240, (void *)h9d_scenarios}, {0xa476b0, (void *)&h9d_named<0xa476b0, U, U>},
                 {0x63a5b0, (void *)&h6t<0x63a5b0, U>}, {0xbdbd90, (void *)&h6t<0xbdbd90>}, {0xbeca40, (void *)h9d_event}, {0xbecc10, (void *)&h6t<0xbecc10, U>},
                 {0xbec5e0, (void *)&h6t<0xbec5e0>}, {0xa45310, (void *)&h9d_two<0xa45310, U, U>}, {0xa4aec0, (void *)&h9d_named<0xa4aec0, U>},
                 {0xa45570, (void *)&h9d_length<0xa45570, U>}, {0xa45110, (void *)&h9d_length<0xa45110, U>}, {0xa451d0, (void *)&h9d_length<0xa451d0, U, U>},
                 {0xa45670, (void *)&h9d_two<0xa45670, U, U, U>}, {0x6b1640, (void *)h9d_put}, {0xa586c0, (void *)&h9d_parks<0xa586c0>},
                 {0xa5a0e0, (void *)&h9d_parks<0xa5a0e0>}, {0xa47190, (void *)h9d_menu_icon}, {0xcd23d0, (void *)h9d_digits}, {0x403ce0, (void *)h9d_numbered},
                 {0xbd01c0, (void *)h9c_narrowed}, {0x41cab0, (void *)h9d_picture_text}, {0x80a7f0, (void *)h9d_expansions}, {0x67a8c0, (void *)&h6t<0x67a8c0, U>},
                 {0x6afaf0, (void *)&h9d_rect<0x6afaf0>}, {0x6b0990, (void *)&h6t<0x6b0990>}, {0x6b1330, (void *)&h6t<0x6b1330, U, U>},
                 {0xa4c320, (void *)&h9d_made<0xa4c320, U, U>}},
                h9d_front_globals);
        quick(front);
    }
#endif
