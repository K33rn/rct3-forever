// Hand-written batch 9c (forever/src/rewrite/hand9c.cpp). The texts here hold real characters (up to 60), in the arena; what a
// stand-in is given is noted by its characters, since a C text is the game's for the one and the rewrite's own for the other. (See h9c_note.)
#if EQUIV_PART == 1
struct H9cText { uint32_t holders, length, room; void *chars; };
static H9cText *h9c_fill(H9cText *t, const char *from, uint32_t n, bool wide) {
    t->holders = 1, t->length = n, t->room = 64, t->chars = dev_take(wide ? 0x90 : 0x50);
    for (uint32_t k = 0; k <= n; k++)
        if (wide) ((uint16_t *)t->chars)[k] = k < n ? (uint8_t)from[k] : 0;
        else ((char *)t->chars)[k] = k < n ? from[k] : 0;
    return t;
}
static void h9c_note(uint32_t tag, const char *from) {
    for (; *from; from++) dev_note(tag, (uint8_t)*from);
    dev_note(tag, 0);
}
static void h9c_note(uint32_t tag, const H9cText *t) {   // (a wide text)
    if (!t) { dev_note(tag, 1); return; }
    dev_note(tag, t->holders), dev_note(tag, t->length);
    for (uint32_t k = 0; k < t->length; k++) dev_note(tag, ((const uint16_t *)t->chars)[k]);
}
static H9cText *h9c_new(bool wide) {   // a text of up to 7 letters
    char s[8];
    const uint32_t n = dev_next() % 8;
    for (uint32_t k = 0; k < n; k++) s[k] = (char)('a' + dev_next() % 26);
    return h9c_fill((H9cText *)dev_take(0x10), s, n, wide);
}
static H9cText *__thiscall h9c_widened(H9cText *t, const char *from) { h9c_note(0xbcf850, from); return h9c_fill(t, from, strlen(from), true); }
static H9cText *__thiscall h9c_wide_copy(H9cText *t, const uint16_t *from) {
    char s[64];
    uint32_t n = 0;
    for (; from[n]; n++) dev_note(0xbcf7d0, from[n]), s[n] = (char)from[n];
    return h9c_fill(t, s, n, true);
}
static H9cText *__thiscall h9c_byte_copy(H9cText *t, const char *from, uint32_t n) { dev_note(0xbcfa40, n); return h9c_fill(t, from, n, false); }
static H9cText *__fastcall h9c_none(uint8_t again) {   // the shared empty text, held by others too
    dev_note(0xbd0490, again);
    H9cText *t = h9c_fill((H9cText *)dev_take(0x10), "", 0, true);
    t->holders = 2 + dev_next() % 2;
    return t;
}
static H9cText *__fastcall h9c_no_bytes(uint8_t again) {
    dev_note(0xbd0520, again);
    H9cText *t = h9c_fill((H9cText *)dev_take(0x10), "", 0, false);
    t->holders = 1 + dev_next() % 3;
    return t;
}
// room made (its header moved at times)
template <uint32_t TAG> static void __thiscall h9c_room(H9cText **held, uint32_t n) {
    dev_note(TAG, n);
    if (dev_next() % 3) return;
    H9cText *to = (H9cText *)dev_take(0x10);
    *to = **held, *held = to;
}
template <uint32_t TAG> static H9cText **__fastcall h9c_from(H9cText **out, H9cText **from) { h9c_note(TAG, *from); *out = h9c_new(true); return out; }
static H9cText **__fastcall h9c_replaced(H9cText **out, H9cText **in, H9cText **find, H9cText **with) {
    h9c_note(0xcd25c0, *in), h9c_note(0xcd25c0, *find), h9c_note(0xcd25c0, *with);
    *out = h9c_new(true);
    return out;
}
static H9cText **__thiscall h9c_narrowed(H9cText **out, H9cText **from) { h9c_note(0xbd01c0, *from); *out = h9c_new(false); return out; }
static bool h9c_always;   // (every named text is there)
static void h9c_refer(uint32_t *ref, bool always) {
    ref[2] = !always && dev_next() % 4 == 0 ? 0 : (uint32_t)(uintptr_t)h9c_new(true)->chars;
}
static uint32_t *__thiscall h9c_ref(uint32_t *ref, const char *name, uint32_t table, uint32_t flag) {
    h9c_note(0x4040f0, name), dev_note(0x4040f0, table), dev_note(0x4040f0, flag);
    h9c_refer(ref, false);
    return ref;
}
static uint32_t *__thiscall h9c_ref_text(uint32_t *ref, H9cText **name, uint32_t table, uint32_t flag) {
    dev_note(0x410c90, (*name)->length), dev_note(0x410c90, table), dev_note(0x410c90, flag);
    h9c_note(0x410c90, (const char *)(*name)->chars);
    h9c_refer(ref, h9c_always);
    return ref;
}
static void __thiscall h9c_ref_end(uint32_t *ref) { dev_note(0xbd1880, ref[2]); }
static int __cdecl h9c_print(char *to, const char *format, int32_t n) {
    h9c_note(0xddcdb5, format), dev_note(0xddcdb5, (uint32_t)n);
    const uint32_t digits = dev_next() % 6;
    for (uint32_t k = 0; k < digits; k++) to[k] = (char)(0x30 + dev_next() % 0xc0);
    to[digits] = 0;
    return (int)digits;
}
static void __thiscall h9c_standing(void *self, H9cText **out, uint32_t flag) { dev_note(0x6d6ca0, h6_at(self)), dev_note(0x6d6ca0, flag); *out = h9c_new(true); }
static void __thiscall h9c_language(H9cText **out) { dev_note(0x453630, 0); *out = h9c_new(true); (*out)->holders = 1 + dev_next() % 2; }
static void __thiscall h9c_lowered(H9cText **held) { h9c_note(0xcd2160, *held); }
static int32_t __thiscall h9c_compare(H9cText **a, H9cText **b) { h9c_note(0xbce970, *a), h9c_note(0xbce970, *b); return dev_next() % 3 ? (int32_t)dev_next() | 1 : 0; }
static int32_t __thiscall h9c_look(void *self, H9cText *name) {
    dev_note(0xbb4460, h6_at(self)), h9c_note(0xbb4460, name);
    name->holders--;
    return dev_next() % 10 ? -1 : (int32_t)(dev_next() % 5) - 2;
}
static void __fastcall h9c_take_out(H9cText **from, H9cText **what, H9cText **with) { h9c_note(0xcd23a0, *from), h9c_note(0xcd23a0, *what), h9c_note(0xcd23a0, *with); }
static void __thiscall h9c_box(void *self, H9cText *a, H9cText *d, void *e, U f, H9cText *g, U h) {
    for (H9cText *t : {a, d, g}) h9c_note(0x6a6ac0, t);
    for (U v : {h6_at(self), h6_at(e), f, h}) dev_note(0x6a6ac0, v);
}
static int __cdecl h9c_upper(int c) { dev_note(0xdded5c, (uint32_t)c); return c >= 'a' && c <= 'z' ? c - 32 : c; }
typedef std::pair<uint32_t, void *> H9cStub;
static std::vector<H9cStub> h9c_texts() {
    return {{0xbcdfc0, (void *)h6_alloc}, {0xbce010, (void *)cheat_free_aligned}, {0xbce000, (void *)cheat_free}, {0xbcf850, (void *)h9c_widened},
            {0xbcf7d0, (void *)h9c_wide_copy}, {0xbd0490, (void *)h9c_none}, {0xbcffe0, (void *)&h9c_room<0xbcffe0>}, {0xbd1880, (void *)h9c_ref_end}};
}
static const uint32_t h9c_award_texts[31] = {0x12ffc28, 0x12fddc0, 0x12fa3fc, 0x1305b88, 0x12fadb8, 0x12ff9a4, 0x12fcbb4, 0x12fda40, 0x12fd51c, 0x1302f74, 0x130339c,
                                             0x12ffd08, 0x12ff480, 0x13053fc, 0x1300dfc, 0x12f8f34, 0x12fa9ac, 0x12fe824, 0x12f9e68, 0x12fb368, 0x12fb57c, 0x12fe370,
                                             0x12fa9e4, 0x1302ac0, 0x12fcee0, 0x1303bb4, 0x12f8efc, 0x12ffcb4, 0x12fd20c, 0x1304fd4, 0x1300fd8};
static U __thiscall h9c_sides(void *self, U a, U b, U c, U d) { h6_note<0xa9f310>((U)(uintptr_t)self, a, b, c, d); return dev_next() % 3 ? dev_next() & 15 : 0; }
#else
    {
        // DataExport::WriteDefines: as WriteArrays (hand9.inc), each declared and written name a text of up to 9 letters held once
        // or more, some names shared by two; the data's lengths set, the text written to with room for it all
        Test defines{0xc4a710,
                     [](Rng &r) {
                         h6_fresh(r);
                         auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                         arena<uint32_t>(0x2c)[0] = 0x8000;
                         static const uint8_t types[3] = {2, 0x1d, 0x25};
                         uint32_t *self = arena<uint32_t>(0x100);
                         const uint32_t declared = r.range(0, 4), count = r.range(0, 5);
                         self[0] = A(0x300), self[1] = A(0x340), self[2] = A(0x380), self[3] = A(0x3c0), self[4] = count, self[5] = declared;
                         uint8_t *const data = arena<uint8_t>(0x800);
                         for (uint32_t k = 0; k < 12; k++) {
                             const uint32_t text = 0x400 + 0x20 * k, n = r.range(0, 9);
                             arena<uint32_t>(0x380)[k < 6 ? k : 16 + k - 6] = A(0x400 + 0x20 * (r.range(0, 4) ? k : r.range(0, 11)));
                             arena<uint32_t>(text)[0] = r.range(1, 3), arena<uint32_t>(text)[1] = n, arena<uint32_t>(text)[3] = A(text + 0x10);
                             for (uint32_t c = 0; c < n; c++) arena<char>(text + 0x10)[c] = (char)(r.range(0, 30) ? 'A' + r.range(0, 57) : r.range(-128, 127));
                         }
                         for (uint32_t k = 0; k < declared; k++) {
                             const int how = r.range(0, 2);
                             arena<uint16_t>(0x340)[k] = (uint16_t)(r.range(0, 0x24) | (how == 0 ? 0 : how == 1 ? r.range(2, 0x7f) : 1) << 8);
                         }
                         for (uint32_t k = 0; k < count; k++)
                             arena<uint16_t>(0x300)[k] = (uint16_t)(types[r.range(0, 2)] | (r.range(0, 1) ? 0x7f + r.range(1, 5) : r.range(0, 0x7f)) << 8);
                         // the lists' lengths, where the game reads them (setting one can change another: until all are right, or
                         // every byte 0)
                         for (int round = 0, wrong = 1; wrong; round++) {
                             wrong = 0;
                             if (round == 40) memset(data, 0, 0x400);
                             uint32_t bit = 0;
                             for (uint32_t k = 0; k < declared; k++) bit += arena<uint16_t>(0x340)[k] >> 8 == 1 ? 8 : 0;
                             for (uint32_t k = 0; k < count; k++) {
                                 const uint32_t type = arena<uint16_t>(0x300)[k] & 0xff, many = arena<uint16_t>(0x300)[k] >> 8;
                                 const uint32_t size = type == 2 ? 1 : type == 0x1d ? 32 : 8, to = many > 0x7f && size == 1 ? 8 : size;
                                 bit = (bit + to - 1) & ~(to - 1);
                                 if (many > 0x7f) {
                                     uint8_t &n = data[bit / to];
                                     if (n > many - 0x7f) n = (uint8_t)r.range(0, (int)(many - 0x7f)), wrong = 1;
                                     bit += to + (many - 0x7f) * size;
                                 } else {
                                     bit += size;
                                 }
                             }
                         }
                         arena<uint32_t>(0x60)[0] = A(0x200), arena<uint32_t>(0x200)[1] = r.range(0, 9), arena<uint32_t>(0x200)[3] = A(0x2000);
                     },
                     [](void *fn) {
                         ((void(__thiscall *)(void *, void *, const void *))fn)(arena<void>(0x100), arena<void>(0x60), arena<void>(0x800));
                         return Result{0};
                     }};
        h6_with(defines, h6_plus(h9c_texts(), H9cStub{0xbd02b0, (void *)&h9c_room<0xbd02b0>}, H9cStub{0xbd0350, (void *)&h9c_room<0xbd0350>},
                                 H9cStub{0xbd0520, (void *)h9c_no_bytes}, H9cStub{0xbcfa40, (void *)h9c_byte_copy}, H9cStub{0xdded5c, (void *)h9c_upper}));
        quick(defines);

        // CoasterCondition::Describe: parts 0 to 2 and others, 0 to 5 wanted, flagged or not, coasters or flumes
        Test condition{0x6d1540,
                       [](Rng &r) {
                           h6_fresh(r);
                           arena<uint32_t>(0x60)[0] = r.range(0, 8) ? r.range(0, 2) : r.range(-1, 4);
                           arena<uint32_t>(0x170)[0] = (r.next() & ~0x1e0u) | r.range(0, 1) << 5 | (r.range(0, 1) ? 0x40 : r.next() & 0x1c0);
                           arena<uint32_t>(0x174)[0] = r.range(0, 9) ? r.range(0, 5) : r.next();
                       },
                       [](void *fn) {
                           h9c_always = arena<uint32_t>(0x174)[0] - 1 > 2;   // (the text added at the end has to be there)
                           void *got = ((void *(__thiscall *)(void *, void *, U))fn)(arena<void>(0x100), arena<void>(0x80), arena<uint32_t>(0x60)[0]);
                           return Result{h6_at(got)};
                       }};
        h6_with(condition, h6_plus(h9c_texts(), H9cStub{0xcd25c0, (void *)h9c_replaced}, H9cStub{0xbd01c0, (void *)h9c_narrowed},
                                   H9cStub{0x410c90, (void *)h9c_ref_text}, H9cStub{0xddcdb5, (void *)h9c_print}, H9cStub{0x6d6ca0, (void *)h9c_standing}));
        quick(condition);

        // Language::FromName: every language number and some others, the code asked for (a text held once or twice) or not
        Test language{0x69ba20,
                      [](Rng &r) {
                          h6_fresh(r);
                          arena<uint32_t>(0x60)[0] = (r.next() & ~0x3ffu) | (r.range(0, 9) ? r.range(3, 0x1e) : r.range(0, 0x3ff));
                          arena<uint32_t>(0x60)[1] = r.range(0, 4) != 0;
                          arena<uint32_t>(0x80)[0] = (uint32_t)(uintptr_t)arena<void>(0x100), arena<uint32_t>(0x100)[0] = r.range(1, 2);
                      },
                      [](void *fn) {
                          const U *v = arena<U>(0x60);
                          return Result{(U)((bool(__stdcall *)(U, void *))fn)(v[0], v[1] ? arena<void>(0x80) : nullptr)};
                      }};
        h6_with(language, h6_plus(h9c_texts(), H9cStub{0x453630, (void *)h9c_language}, H9cStub{0xcd2160, (void *)h9c_lowered},
                                  H9cStub{0xcd27d0, (void *)&h9c_from<0xcd27d0>}, H9cStub{0xbce970, (void *)h9c_compare}));
        quick(language);

        // Waterfall::CreationFailureText: every reason and a few past them, the window at 0x400 mostly free
        Test waterfall{0x923f60,
                       [](Rng &r) {
                           h6_fresh(r);
                           arena<uint32_t>(0x60)[0] = r.range(0, 19);
                           arena<uint32_t>(0x250)[0] = (uint32_t)(uintptr_t)arena<void>(0x400);
                           if (r.range(0, 9)) arena<uint32_t>(0x428)[0] = 0;
                       },
                       [](void *fn) {
                           ((void(__thiscall *)(void *, U, U))fn)(arena<void>(0x100), arena<U>(0x60)[0], arena<U>(0x60)[1]);
                           return Result{0};
                       }};
        h6_with(waterfall, h6_plus(h9c_texts(), H9cStub{0x4040f0, (void *)h9c_ref}, H9cStub{0x6a6ac0, (void *)h9c_box}));
        quick(waterfall);

        // TrackPiece::ParseFlags: found at any of the ten looks or not at all, the name held once or twice
        Test track{0xbb47d0,
                   [](Rng &r) {
                       h6_fresh(r);
                       arena<uint32_t>(0x100)[0] = r.range(1, 2), arena<uint32_t>(0x100)[1] = r.range(0, 6);
                       arena<uint32_t>(0x100)[3] = (uint32_t)(uintptr_t)arena<void>(0x140);
                   },
                   [](void *fn) { return Result{(U)((int32_t(__thiscall *)(void *, void *))fn)(arena<void>(0x200), arena<void>(0x100))}; }};
        h6_with(track, h6_plus(h9c_texts(), H9cStub{0xcd27d0, (void *)&h9c_from<0xcd27d0>}, H9cStub{0xbb4460, (void *)h9c_look}, H9cStub{0xcd23a0, (void *)h9c_take_out}));
        quick(track);

        // Texts::LookupA5C260: every award and a few past the last, each text loaded or not (its number as its one letter)
        Test award{0xa5c260,
                   [](Rng &r) {
                       h6_fresh(r);
                       arena<uint32_t>(0x60)[0] = r.range(0, 19) ? r.range(0, 32) : r.next();
                       arena<uint32_t>(0x60)[1] = r.next();
                       for (int k = 0; k < 32; k++) arena<uint16_t>(0x400)[2 * k] = (uint16_t)(0x100 + k), arena<uint16_t>(0x400)[2 * k + 1] = 0;
                   },
                   [](void *fn) {
                       U kept[31];
                       for (int k = 0; k < 31; k++) {
                           U &at = *(U *)(uintptr_t)h9c_award_texts[k];
                           kept[k] = at, at = arena<U>(0x60)[1] >> k & 1 ? (U)(uintptr_t)arena<void>(0x400 + 4 * k) : 0;
                       }
                       void *got = ((void *(__fastcall *)(void *, U))fn)(arena<void>(0x80), arena<U>(0x60)[0]);
                       for (int k = 0; k < 31; k++) *(U *)(uintptr_t)h9c_award_texts[k] = kept[k];
                       return Result{h6_at(got)};
                   }};
        h6_with(award, h9c_texts());
        quick(award);

        // PoolComplex::ColoursAB6050: every shape (and a few that are none), its parts of every kind and size, up to 3 things on
        // the square, the directions mostly real ones
        Test pool{0xab6050,
                  [](Rng &r) {
                      h6_fresh(r);
                      auto A = [](uint32_t at) { return (uint32_t)(uintptr_t)arena<void>(at); };
                      static const uint32_t ways[] = {0, 0x40, 0x80, 0xc0, 0, 0x40, 0x80, 0xc0, 1, 2, 4, 8, 3};
                      uint8_t *self = arena<uint8_t>(0x100);
                      *(int32_t *)(self + 0x120) = r.range(0, 2) ? r.range(-1, 11) : 0;
                      *(uint32_t *)(self + 0x130) = ways[r.range(0, 12)];
                      uint32_t &parts = *(uint32_t *)(self + 0x118);
                      parts = r.next();
                      if (r.range(0, 1)) parts = (parts & ~15u) | r.range(10, 15);
                      if (r.range(0, 1)) parts &= 0xffffffffu >> 8 * r.range(0, 3);
                      const uint32_t things = r.range(0, 3);
                      *(uint32_t *)(self + 0x1c4) = A(0x400);
                      for (uint32_t k = 0; k <= things; k++) {
                          arena<uint32_t>(0x400 + 0x10 * k)[0] = k == things ? 0 : A(0x410 + 0x10 * k);
                          arena<uint32_t>(0x400 + 0x10 * k)[2] = A(0x500 + 0x100 * k);
                          uint32_t *what = arena<uint32_t>(0x500 + 0x100 * k);
                          what[0x7c / 4] = ways[r.range(0, 12)], what[0x8c / 4] = r.range(0, 2) ? r.range(0, 8) : 7;
                          what[0x88 / 4] = r.range(0, 1) ? r.next() & ~0x12u : r.next(), what[0x90 / 4] = r.range(0, 3);
                      }
                  },
                  [](void *fn) {
                      ((void(__thiscall *)(void *))fn)(arena<void>(0x100));
                      return Result{0};
                  }};
        h6_with(pool, {{0xa9f310, (void *)h9c_sides}, {0xab5e10, (void *)&h6t<0xab5e10, U>}});
        quick(pool);
    }
#endif
