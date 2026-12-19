// Hand-written rewrites, batch 7: the rest of the engine's zlib 1.1.3 inflate (Inflate::Fast and the Huffman table
// builder are in hand2.cpp), and more. Tests in tools/equiv/tests/hand7.inc.
#include "rewrite.h"

// The inflate state ("blocks"; zlib 1.1.3's inflate_blocks_state), by offset: mode +0, its sub-state +4 (for decoding: the
// codes state), last +0x18, bits on hand: count +0x1C and the bits +0x20, tables +0x24, the window +0x28 to +0x2C, read
// +0x30, write +0x34, the check function +0x38 (fastcall: check, bytes, count) and the check +0x3C. The stream (z_stream):
// next_in +0, avail_in +4, total_in +8, next_out +0xC, avail_out +0x10, total_out +0x14, msg +0x18, the state +0x1C, adler
// +0x30.
namespace {
struct Blocks {
    uint32_t mode, sub[5], last, bitk, bitb;
    void *hufts;
    uint8_t *window, *end, *read, *write;
    uint32_t(__fastcall *checkfn)(uint32_t, const uint8_t *, uint32_t);
    uint32_t check;
};
struct Stream {
    const uint8_t *next_in;
    uint32_t avail_in, total_in;
    uint8_t *next_out;
    uint32_t avail_out, total_out;
    uintptr_t msg;
    void *state;
    uint32_t zalloc, zfree, opaque, data_type, adler, reserved;
};
struct Huft7 {
    uint8_t exop, bits;
    uint16_t pad;
    uint32_t base;
};
const uint32_t *const inflate_mask = (const uint32_t *)0x10f4580;
typedef int32_t(__fastcall *Flush)(Blocks *, Stream *, int32_t);
const Flush game_flush = (Flush)0xcbb970;

// n bytes copied forward four at a time, then the rest one at a time (as the game's copy goes, even over itself)
inline void copy_forward(uint8_t *to, const uint8_t *from, uint32_t n) {
    uint32_t words = n >> 2, bytes = n & 3;
    __asm__ volatile("rep movsl\n\tmovl %3, %%ecx\n\trep movsb" : "+D"(to), "+S"(from), "+c"(words) : "r"(bytes) : "memory");
}
}   // namespace

// ---- Inflate::Flush(s, z, r) (0xCBB970; s in ecx, z in edx): zlib's inflate_flush ------------------------------------------
// The window's bytes from read up to write (or up to the window's end when write is behind) go to the output, as far as
// avail_out allows: avail_out down and total_out up by the count, the check (and z's adler) updated with them when there is a
// check function, and r changed from -5 (Z_BUF_ERROR) to 0 when any were copied. When that reached the window's end, the same
// again from the window's start up to write (write first moved to the start when it was at the end). next_out and read are
// left past what was copied. Gives r.
static volatile long g_inflate_flushes;
static int32_t __fastcall inflate_flush(Blocks *s, Stream *z, int32_t r) {
    g_inflate_flushes++;
    uint8_t *p = z->next_out, *q = s->read;
    auto part = [&](uint8_t *upto) {
        uint32_t n = (uint32_t)(upto - q);
        if (n > z->avail_out) n = z->avail_out;
        if (n && r == -5) r = 0;
        z->avail_out -= n;
        z->total_out += n;
        if (s->checkfn) {
            const uint32_t check = s->checkfn(s->check, q, n);
            s->check = check;
            z->adler = check;
        }
        copy_forward(p, q, n);
        p += n, q += n;
    };
    part(q <= s->write ? s->write : s->end);
    if (q == s->end) {
        q = s->window;
        if (s->write == s->end) s->write = s->window;
        part(s->write);
    }
    z->next_out = p;
    s->read = q;
    return r;
}
static const uint8_t inflate_flush_original[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x56, 0x8b, 0xd9, 0x8b, 0x73, 0x34, 0x57};
REWRITE("Inflate::Flush", 0xcbb970, inflate_flush_original, &inflate_flush, &g_inflate_flushes);

// ---- Inflate::Codes(s, z, r) (0xCBAB50; s in ecx, z in edx): zlib 1.1.3's inflate_codes ------------------------------------
// The codes state (s's sub-state): mode +0 (start, length, length extra, distance, distance extra, copy, literal, wash, end,
// bad: 0-9), the length +4, then a code's table +8 and the bits it needs +0xC (or a literal +8, or a copy's extra bits +8 and
// distance +0xC), the literal/length and distance tables' first bits (+0x10, +0x11) and tables (+0x14, +0x18).
// Works on copies of the input, bits and output places, put back (bits, input with total_in, write) whenever it leaves, which
// is always through Inflate::Flush (the game's, 0xCBB970) with its result:
//   start: with 258 bytes of output room and 10 of input, Inflate::Fast first (its result 1 goes on to wash, any other but 0
//     to bad); then a length code is wanted (the literal table and bits);
//   length: a code's bits taken (leaving when the input runs out; each byte taken makes r 0), looked up with the mask table
//     (0x10F4580): a literal (extra 0), a length with extra bits (16), a further table (64 clear), the end of the block (32),
//     else bad with "invalid literal/length code" and -3;
//   length extra / distance / distance extra alike ("invalid distance code"), then copy: from the distance behind the output
//     (round the window's end), one byte at a time, each needing output room;
//   literal: a byte, needing room. Room: when none, the output wraps to the window's start (unless read is there), else the
//     window is flushed and it wraps again; still none and it leaves. A byte put out makes r 0;
//   wash: a whole byte of bits on hand given back to the input, the window flushed, and unless all of it went out, it leaves;
//   end: 1 (Z_STREAM_END); bad: -3; any other mode -2.
static volatile long g_inflate_codes;
static int32_t __fastcall inflate_codes(Blocks *s, Stream *z, int32_t r) {
    g_inflate_codes++;
    uint8_t *const c = (uint8_t *)(uintptr_t)s->sub[0];
    uint32_t &mode = *(uint32_t *)c, &len = *(uint32_t *)(c + 4), &sub_a = *(uint32_t *)(c + 8), &sub_b = *(uint32_t *)(c + 0xc);
    const uint8_t lbits = c[0x10], dbits = c[0x11];
    const Huft7 *const ltree = *(const Huft7 **)(c + 0x14), *const dtree = *(const Huft7 **)(c + 0x18);
    const uint8_t *p;
    uint32_t n, b, k, m;
    uint8_t *q;
    auto load_in = [&] { p = z->next_in, n = z->avail_in, b = s->bitb, k = s->bitk; };
    auto load_out = [&] { q = s->write, m = (uint32_t)(q < s->read ? s->read - q - 1 : s->end - q); };
    auto update = [&] {
        s->bitb = b, s->bitk = k;
        z->avail_in = n;
        z->total_in += (uint32_t)(p - z->next_in);
        z->next_in = p;
        s->write = q;
    };
    auto flush = [&] {
        s->write = q;
        r = game_flush(s, z, r);
        load_out();
    };
    auto wrap = [&] {
        if (q == s->end && s->read != s->window) {
            q = s->window;
            m = (uint32_t)(q < s->read ? s->read - q - 1 : s->end - q);
        }
    };
    load_in();
    load_out();
    for (;;) {
        // (the bits wanted, taken a byte at a time: false when the input ran out first)
        auto need = [&](uint32_t j) {
            while (k < j) {
                if (!n) return false;
                r = 0;
                n--;
                b |= (uint32_t)*p++ << k;
                k += 8;
            }
            return true;
        };
        auto room = [&] {   // false when there is no room for a byte even after a flush
            if (m == 0) {
                wrap();
                if (m == 0) {
                    flush();
                    wrap();
                    if (m == 0) return false;
                }
            }
            r = 0;
            return true;
        };
        switch (mode) {
        case 0:   // start
            if (m >= 258 && n >= 10) {
                update();
                r = ((int32_t(__fastcall *)(uint32_t, uint32_t, const void *, const void *, void *, void *))0xcc0670)(lbits, dbits, ltree, dtree, s, z);
                load_in();
                load_out();
                if (r != 0) {
                    mode = r == 1 ? 7 : 9;
                    break;
                }
            }
            sub_b = lbits;
            sub_a = (uint32_t)(uintptr_t)ltree;
            mode = 1;
            [[fallthrough]];
        case 1: {   // a length code
            const uint32_t j = sub_b;
            if (!need(j)) goto leave;
            const Huft7 *t = (const Huft7 *)(uintptr_t)sub_a + (b & inflate_mask[j]);
            b >>= t->bits, k -= t->bits;
            const uint32_t e = t->exop;
            if (e == 0) {
                sub_a = t->base;
                mode = 6;
            } else if (e & 16) {
                sub_a = e & 15;
                len = t->base;
                mode = 2;
            } else if (!(e & 64)) {
                sub_b = e;
                sub_a = (uint32_t)(uintptr_t)(t + t->base);
            } else if (e & 32) {
                mode = 7;
            } else {
                mode = 9;
                z->msg = 0xfc1010;   // "invalid literal/length code"
                r = -3;
                goto leave;
            }
            break;
        }
        case 2: {   // a length's extra bits
            const uint32_t j = sub_a;
            if (!need(j)) goto leave;
            len += b & inflate_mask[j];
            b >>= j, k -= j;
            sub_b = dbits;
            sub_a = (uint32_t)(uintptr_t)dtree;
            mode = 3;
        }
            [[fallthrough]];
        case 3: {   // a distance code
            const uint32_t j = sub_b;
            if (!need(j)) goto leave;
            const Huft7 *t = (const Huft7 *)(uintptr_t)sub_a + (b & inflate_mask[j]);
            b >>= t->bits, k -= t->bits;
            const uint32_t e = t->exop;
            if (e & 16) {
                sub_a = e & 15;
                sub_b = t->base;
                mode = 4;
            } else if (!(e & 64)) {
                sub_b = e;
                sub_a = (uint32_t)(uintptr_t)(t + t->base);
            } else {
                mode = 9;
                z->msg = 0xfc0ff8;   // "invalid distance code"
                r = -3;
                goto leave;
            }
            break;
        }
        case 4: {   // a distance's extra bits
            const uint32_t j = sub_a;
            if (!need(j)) goto leave;
            sub_b += b & inflate_mask[j];
            b >>= j, k -= j;
            mode = 5;
        }
            [[fallthrough]];
        case 5: {   // copying
            const uint32_t behind = (uint32_t)(q - s->window);
            const uint8_t *f = behind < sub_b ? s->end - (sub_b - behind) : q - sub_b;
            while (len) {
                if (!room()) goto leave;
                *q++ = *f++, m--;
                if (f == s->end) f = s->window;
                len--;
            }
            mode = 0;
            break;
        }
        case 6:   // a literal
            if (!room()) goto leave;
            *q++ = (uint8_t)sub_a, m--;
            mode = 0;
            break;
        case 7:   // wash
            if (k > 7) {
                k -= 8;
                n++;
                p--;
            }
            flush();
            if (s->read != s->write) goto leave;
            mode = 8;
            [[fallthrough]];
        case 8:   // end
            r = 1;
            goto leave;
        case 9:   // bad
            r = -3;
            goto leave;
        default:
            r = -2;
            goto leave;
        }
    }
leave:
    update();
    return game_flush(s, z, r);
}
static const uint8_t inflate_codes_original[] = {0x83, 0xec, 0x1c, 0x53, 0x55, 0x56, 0x8b, 0xf1, 0x8b, 0x4e, 0x04, 0x8b};
REWRITE("Inflate::Codes", 0xcbab50, inflate_codes_original, &inflate_codes, &g_inflate_codes);

// The stream's memory functions (fastcall): zalloc(opaque, items, size) at +0x20, zfree(opaque, block) at +0x24, opaque +0x28.
namespace {
typedef void *(__fastcall *ZAlloc)(uint32_t, uint32_t, uint32_t);
typedef uint32_t(__fastcall *ZFree)(uint32_t, void *);
inline void *z_alloc(Stream *z, uint32_t items, uint32_t size) { return ((ZAlloc)(uintptr_t)z->zalloc)(z->opaque, items, size); }
inline uint32_t z_free(Stream *z, void *p) { return ((ZFree)(uintptr_t)z->zfree)(z->opaque, p); }
// The inflate state (z's +0x1C): mode +0 (method, flag, dict4-dict0, blocks, check4-check1, done, bad: 0-13), a sub-state
// +4 (the marker inflateSync counts), +8 and +0xC, nowrap +0xC, the window bits +0x10 and the blocks state +0x14.
struct Inflate {
    uint32_t mode, sub, need, nowrap, wbits;
    Blocks *blocks;
};
}   // namespace

// ---- Inflate::FreeCodes(c, z) (0xCBB240): zlib's inflate_codes_free: c given to z's zfree (its result given back) ----------
static volatile long g_codes_frees;
static uint32_t __fastcall inflate_codes_free(void *c, Stream *z) {
    g_codes_frees++;
    return z_free(z, c);
}
static const uint8_t codes_free_original[] = {0x8b, 0xc2, 0x8b, 0xd1, 0x8b, 0x48, 0x28, 0xff, 0x60, 0x24};
REWRITE("Inflate::FreeCodes", 0xcbb240, codes_free_original, &inflate_codes_free, &g_codes_frees);

// ---- Inflate::NewCodes(bl, bd, tl, td, z) (0xCBAB10): zlib's inflate_codes_new -------------------------------------------
// A codes state of 0x1C bytes from z's zalloc, set to start with the literal/length and distance tables and their bits;
// gives it (0 without memory).
static volatile long g_codes_news;
static void *__fastcall inflate_codes_new(uint32_t bl, uint32_t bd, const void *tl, const void *td, Stream *z) {
    g_codes_news++;
    uint8_t *c = (uint8_t *)z_alloc(z, 1, 0x1c);
    if (c) {
        *(uint32_t *)c = 0;
        c[0x10] = (uint8_t)bl, c[0x11] = (uint8_t)bd;
        *(const void **)(c + 0x14) = tl, *(const void **)(c + 0x18) = td;
    }
    return c;
}
static const uint8_t codes_new_original[] = {0x51, 0x8b, 0x44, 0x24, 0x10, 0x53, 0x8b, 0xda};
REWRITE("Inflate::NewCodes", 0xcbab10, codes_new_original, &inflate_codes_new, &g_codes_news);

// ---- Inflate::FixedTrees(bl, bd, tl, td, z) (0xCBB940): zlib's inflate_trees_fixed: the game's fixed tables -----------------
// Their bits (0x10F3478, 0x10F347C) and tables (0x10F3480, 0x10F4480) given back; 0.
static volatile long g_fixed_trees;
static int32_t __fastcall inflate_trees_fixed(uint32_t *bl, uint32_t *bd, uint32_t *tl, uint32_t *td, Stream *) {
    g_fixed_trees++;
    *bl = *(const uint32_t *)0x10f3478;
    *bd = *(const uint32_t *)0x10f347c;
    *tl = 0x10f3480;
    *td = 0x10f4480;
    return 0;
}
static const uint8_t fixed_trees_original[] = {0xa1, 0x78, 0x34, 0x0f, 0x01, 0x89, 0x01, 0x8b, 0x0d};
REWRITE("Inflate::FixedTrees", 0xcbb940, fixed_trees_original, &inflate_trees_fixed, &g_fixed_trees);

// ---- Inflate::BuildBitLengthTree(c, bb, tb, hp, z) (0xCBB740): zlib's inflate_trees_bits -----------------------------------
// A work list of 19 values from zalloc (-4 without one), then the bit-length code's table built from the 19 lengths c with at
// most *bb bits (Inflate::BuildHuffmanTable, the game's: no bases or extra bits). Over-full: "oversubscribed dynamic bit
// lengths tree" and -3; incomplete, or no bits: "incomplete dynamic bit lengths tree" and -3; else its result. The list freed.
static volatile long g_trees_bits;
static int32_t game_huft_build(const uint32_t *b, uint32_t *m, uint32_t n, uint32_t s, const void *d, const void *e, void *t, void *hp, uint32_t *hn,
                               uint32_t *v) {
    int32_t r;
    uint32_t args[8] = {n, s, (uint32_t)(uintptr_t)d, (uint32_t)(uintptr_t)e, (uint32_t)(uintptr_t)t, (uint32_t)(uintptr_t)hp,
                        (uint32_t)(uintptr_t)hn, (uint32_t)(uintptr_t)v};
    const uint32_t *a = args;
    uint32_t eax = (uint32_t)(uintptr_t)m;
    __asm__ volatile("pushl 28(%%esi)\n\tpushl 24(%%esi)\n\tpushl 20(%%esi)\n\tpushl 16(%%esi)\n\tpushl 12(%%esi)\n\tpushl 8(%%esi)\n\t"
                     "pushl 4(%%esi)\n\tpushl (%%esi)\n\tmovl $0xcbb250, %%edx\n\tcall *%%edx"
                     : "+a"(eax), "+c"(b), "+S"(a)
                     :
                     : "edx", "memory", "cc");
    r = (int32_t)eax;
    return r;
}
static int32_t __fastcall inflate_trees_bits(const uint32_t *c, uint32_t *bb, void *tb, void *hp, Stream *z) {
    g_trees_bits++;
    uint32_t hn = 0;
    uint32_t *v = (uint32_t *)z_alloc(z, 19, 4);
    if (!v) return -4;
    int32_t r = game_huft_build(c, bb, 19, 19, nullptr, nullptr, tb, hp, &hn, v);
    if (r == -3) {
        z->msg = 0xfc1274;   // "oversubscribed dynamic bit lengths tree"
    } else if (r == -5 || *bb == 0) {
        z->msg = 0xfc1250;   // "incomplete dynamic bit lengths tree"
        r = -3;
    }
    z_free(z, v);
    return r;
}
static const uint8_t trees_bits_original[] = {0x51, 0x53, 0x8b, 0x5c, 0x24, 0x14, 0x55, 0x56, 0x57, 0x8b, 0xea};
REWRITE("Inflate::BuildBitLengthTree", 0xcbb740, trees_bits_original, &inflate_trees_bits, &g_trees_bits);

// ---- Inflate::ResetBlocks(s, z, c) (0xCB9300): zlib's inflate_blocks_reset -------------------------------------------------
// The check given to c (when given); the trees' lengths freed when building trees (modes 4, 5), the codes state when
// decoding (6, Inflate::FreeCodes, the game's); then back to the first mode with no bits, read and write at the window's start,
// and the check started again (the check function given no bytes: also z's adler). Gives the new check, or 0 with no check
// function.
static volatile long g_blocks_resets;
static uint32_t __fastcall inflate_blocks_reset(Blocks *s, Stream *z, uint32_t *c) {
    g_blocks_resets++;
    if (c) *c = s->check;
    if (s->mode == 4 || s->mode == 5) z_free(z, (void *)(uintptr_t)s->sub[2]);
    if (s->mode == 6) ((uint32_t(__fastcall *)(void *, Stream *))0xcbb240)((void *)(uintptr_t)s->sub[0], z);
    s->write = s->read = s->window;
    s->mode = 0;
    s->bitk = 0, s->bitb = 0;
    if (!s->checkfn) return 0;
    const uint32_t check = s->checkfn(0, nullptr, 0);
    s->check = check;
    z->adler = check;
    return check;
}
static const uint8_t blocks_reset_original[] = {0x8b, 0x44, 0x24, 0x04, 0x85, 0xc0, 0x56, 0x57, 0x8b, 0xfa};
REWRITE("Inflate::ResetBlocks", 0xcb9300, blocks_reset_original, &inflate_blocks_reset, &g_blocks_resets);

// ---- Inflate::NewBlocks(z, checkfn, w) (0xCB9370): zlib's inflate_blocks_new -----------------------------------------------
// From z's zalloc: the state (0x40 bytes), its tables' room (1440 entries of 8) and a window of w bytes; when any is short,
// those had freed and 0. Else the window's end, the check function and the first mode set, then reset (Inflate::ResetBlocks,
// the game's); gives the state.
static volatile long g_blocks_news;
static Blocks *__fastcall inflate_blocks_new(Stream *z, void *checkfn, uint32_t w) {
    g_blocks_news++;
    Blocks *s = (Blocks *)z_alloc(z, 1, 0x40);
    if (!s) return nullptr;
    s->hufts = z_alloc(z, 8, 0x5a0);
    if (!s->hufts) {
        z_free(z, s);
        return nullptr;
    }
    s->window = (uint8_t *)z_alloc(z, 1, w);
    if (!s->window) {
        z_free(z, s->hufts);
        z_free(z, s);
        return nullptr;
    }
    s->end = s->window + w;
    s->checkfn = (decltype(s->checkfn))checkfn;
    s->mode = 0;
    ((uint32_t(__fastcall *)(Blocks *, Stream *, uint32_t *))0xcb9300)(s, z, nullptr);
    return s;
}
static const uint8_t blocks_new_original[] = {0x55, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x4f, 0x28, 0x8b, 0xea};
REWRITE("Inflate::NewBlocks", 0xcb9370, blocks_new_original, &inflate_blocks_new, &g_blocks_news);

// ---- Inflate::FreeBlocks(s, z) (0xCB9F50): zlib's inflate_blocks_free: reset as Inflate::ResetBlocks does (no check given
// back), then the window, the tables' room and the state freed; 0.
static volatile long g_blocks_frees;
static int32_t __fastcall inflate_blocks_free(Blocks *s, Stream *z) {
    g_blocks_frees++;
    if (s->mode == 4 || s->mode == 5) z_free(z, (void *)(uintptr_t)s->sub[2]);
    if (s->mode == 6) ((uint32_t(__fastcall *)(void *, Stream *))0xcbb240)((void *)(uintptr_t)s->sub[0], z);
    s->write = s->read = s->window;
    s->mode = 0;
    s->bitk = 0, s->bitb = 0;
    if (s->checkfn) {
        const uint32_t check = s->checkfn(0, nullptr, 0);
        s->check = check;
        z->adler = check;
    }
    z_free(z, s->window);
    z_free(z, s->hufts);
    z_free(z, s);
    return 0;
}
static const uint8_t blocks_free_original[] = {0x56, 0x8b, 0xf1, 0x8b, 0x06, 0x83, 0xf8, 0x04, 0x57, 0x8b, 0xfa};
REWRITE("Inflate::FreeBlocks", 0xcb9f50, blocks_free_original, &inflate_blocks_free, &g_blocks_frees);

// ---- Inflate::SetBlocksDictionary(s, d, n) (0xCB9FC0): zlib's inflate_set_dictionary --------------------------------------
// n bytes of d copied to the window's start; read and write just after them. Gives s.
static volatile long g_blocks_dicts;
static Blocks *__fastcall inflate_set_dictionary(Blocks *s, const uint8_t *d, uint32_t n) {
    g_blocks_dicts++;
    copy_forward(s->window, d, n);
    s->write = s->read = s->window + n;
    return s;
}
static const uint8_t blocks_dict_original[] = {0x8b, 0xc1, 0x53, 0x8b, 0x5c, 0x24, 0x08, 0x56, 0x57};
REWRITE("Inflate::SetBlocksDictionary", 0xcb9fc0, blocks_dict_original, &inflate_set_dictionary, &g_blocks_dicts);

// ---- Zlib::InflateReset(z) (0xCAFD80): zlib's inflateReset --------------------------------------------------------------
// -2 without a stream or state. Else the totals and message cleared, the mode set to method (or blocks when there is no
// zlib wrapper) and the blocks state reset (Inflate::ResetBlocks, the game's; no check given back); 0.
static volatile long g_inflate_resets;
static int32_t __fastcall inflate_reset(Stream *z) {
    g_inflate_resets++;
    if (!z || !z->state) return -2;
    Inflate *st = (Inflate *)z->state;
    z->total_out = 0, z->total_in = 0, z->msg = 0;
    st->mode = st->nowrap ? 7 : 0;
    ((uint32_t(__fastcall *)(Blocks *, Stream *, uint32_t *))0xcb9300)(st->blocks, z, nullptr);
    return 0;
}
static const uint8_t inflate_reset_original[] = {0x33, 0xd2, 0x3b, 0xca, 0x74, 0x2f, 0x8b, 0x41, 0x1c};
REWRITE("Zlib::InflateReset", 0xcafd80, inflate_reset_original, &inflate_reset, &g_inflate_resets);

// ---- Zlib::InflateEnd(z) (0xCAFDC0): zlib's inflateEnd ------------------------------------------------------------------
// -2 without a stream, state or zfree. Else the blocks state freed (when there is one: Inflate::FreeBlocks, the game's),
// then the state, and z's state cleared; 0.
static volatile long g_inflate_ends;
static int32_t __fastcall inflate_end(Stream *z) {
    g_inflate_ends++;
    if (!z || !z->state || !z->zfree) return -2;
    Inflate *st = (Inflate *)z->state;
    if (st->blocks) ((int32_t(__fastcall *)(Blocks *, Stream *))0xcb9f50)(st->blocks, z);
    z_free(z, z->state);
    z->state = nullptr;
    return 0;
}
static const uint8_t inflate_end_original[] = {0x56, 0x8b, 0xf1, 0x85, 0xf6, 0x74, 0x30, 0x8b, 0x46, 0x1c};
REWRITE("Zlib::InflateEnd", 0xcafdc0, inflate_end_original, &inflate_end, &g_inflate_ends);

// ---- Zlib::InflateSetDictionary(z, d, n) (0xCB0320): zlib's inflateSetDictionary ------------------------------------------
// -2 without a stream or state, or unless a dictionary is wanted (mode 6). -3 when d's Adler-32 (0xCBA000, the game's, from
// 1) is not the one asked for (z's adler). Else adler set to 1, the last window's worth of d (all of it when shorter than
// 1 << wbits; 1 less than that when not) put in the window (Inflate::SetBlocksDictionary, the game's), mode blocks; 0.
static volatile long g_inflate_dicts;
static int32_t __fastcall inflate_set_dict(Stream *z, const uint8_t *d, uint32_t n) {
    g_inflate_dicts++;
    if (!z || !z->state || ((Inflate *)z->state)->mode != 6) return -2;
    if (((uint32_t(__fastcall *)(uint32_t, const uint8_t *, uint32_t))0xcba000)(1, d, n) != z->adler) return -3;
    Inflate *st = (Inflate *)z->state;
    z->adler = 1;
    const uint32_t size = 1u << st->wbits;
    if (n >= size) {
        d += n - (size - 1);
        n = size - 1;
    }
    ((void *(__fastcall *)(Blocks *, const uint8_t *, uint32_t))0xcb9fc0)(st->blocks, d, n);
    ((Inflate *)z->state)->mode = 7;
    return 0;
}
static const uint8_t inflate_dict_original[] = {0x53, 0x56, 0x57, 0x8b, 0x7c, 0x24, 0x10, 0x8b, 0xf1};
REWRITE("Zlib::InflateSetDictionary", 0xcb0320, inflate_dict_original, &inflate_set_dict, &g_inflate_dicts);

// ---- Zlib::InflateSync(z) (0xCB03B0): zlib's inflateSync ------------------------------------------------------------------
// -2 without a stream or state. Unless already bad (mode 13), made so with the marker count 0. -5 with no input. Else the
// input looked through for the four bytes 0 0 FF FF (the game's, 0xFC0928) with the count kept from before: a byte matching
// the next one counts up, any other but 0 starts again at 0 and a 0 leaves 4 less the count; up to the input's end or the
// marker found. The input taken (total_in up), the count kept; -3 unless found. Found: reset (Zlib::InflateReset, the game's)
// keeping both totals, mode blocks; 0.
static volatile long g_inflate_syncs;
static int32_t __fastcall inflate_sync(Stream *z) {
    g_inflate_syncs++;
    if (!z || !z->state) return -2;
    if (((Inflate *)z->state)->mode != 13) {
        ((Inflate *)z->state)->mode = 13;
        ((Inflate *)z->state)->sub = 0;
    }
    uint32_t n = z->avail_in;
    if (!n) return -5;
    Inflate *st = (Inflate *)z->state;
    const uint8_t *const mark = (const uint8_t *)0xfc0928;
    const uint8_t *p = z->next_in;
    uint32_t m = st->sub;
    while (m < 4) {
        if (*p == mark[m])
            m++;
        else if (*p)
            m = 0;
        else
            m = 4 - m;
        p++;
        if (!--n) break;
    }
    z->total_in += (uint32_t)(p - z->next_in);
    z->next_in = p;
    z->avail_in = n;
    st->sub = m;
    if (m != 4) return -3;
    const uint32_t r = z->total_in, w = z->total_out;
    ((int32_t(__fastcall *)(Stream *))0xcafd80)(z);
    z->total_in = r, z->total_out = w;
    ((Inflate *)z->state)->mode = 7;
    return 0;
}
static const uint8_t inflate_sync_original[] = {0x56, 0x8b, 0xf1, 0x85, 0xf6, 0x0f, 0x84, 0xa9, 0x00, 0x00, 0x00};
REWRITE("Zlib::InflateSync", 0xcb03b0, inflate_sync_original, &inflate_sync, &g_inflate_syncs);

// ---- Inflate::BuildTrees(nl, nd, c, bl, bd, tl, td, hp, z) (0xCBB7E0): zlib's inflate_trees_dynamic -----------------------
// A work list of 288 values from zalloc (-4 without one). The literal/length table from the first nl lengths of c (values
// from 257 on are lengths: the game's bases 0xFC1060 and extra bits 0xFC10E0) with at most *bl bits; then the distance
// table from the nd after them (bases 0xFC1160, extra bits 0xFC11D8) with at most *bd. Each one's -3 is "oversubscribed
// ..." and -4 given back as it is; anything else wrong is -3 with "incomplete literal/length tree" (also when it came out
// with no bits), and for distances "incomplete distance tree" for -5 or "empty distance tree with lengths" (also no bits
// with lengths past 257). The list freed; 0 when both were built.
static volatile long g_trees_dynamic;
static int32_t __fastcall inflate_trees_dynamic(uint32_t nl, uint32_t nd, const uint32_t *c, uint32_t *bl, uint32_t *bd, void *tl, void *td, void *hp,
                                                Stream *z) {
    g_trees_dynamic++;
    uint32_t hn = 0;
    uint32_t *v = (uint32_t *)z_alloc(z, 288, 4);
    if (!v) return -4;
    int32_t r = game_huft_build(c, bl, nl, 257, (const void *)0xfc1060, (const void *)0xfc10e0, tl, hp, &hn, v);
    if (r != 0 || *bl == 0) {
        if (r == -3) {
            z->msg = 0xfc12bc;   // "oversubscribed literal/length tree"
        } else if (r != -4) {
            z->msg = 0xfc129c;   // "incomplete literal/length tree"
            r = -3;
        }
    } else {
        r = game_huft_build(c + nl, bd, nd, 0, (const void *)0xfc1160, (const void *)0xfc11d8, td, hp, &hn, v);
        if (r == 0 && (*bd != 0 || nl <= 257)) {
        } else if (r == -3) {
            z->msg = 0xfc1320;   // "oversubscribed distance tree"
        } else if (r == -5) {
            z->msg = 0xfc1304;   // "incomplete distance tree"
            r = -3;
        } else if (r != -4) {
            z->msg = 0xfc12e0;   // "empty distance tree with lengths"
            r = -3;
        }
    }
    z_free(z, v);
    return r;
}
static const uint8_t trees_dynamic_original[] = {0x83, 0xec, 0x08, 0x53, 0x55, 0x8b, 0x6c, 0x24, 0x2c, 0x57};
REWRITE("Inflate::BuildTrees", 0xcbb7e0, trees_dynamic_original, &inflate_trees_dynamic, &g_trees_dynamic);

// ---- Zlib::InflateInit(z, w, version, size) (0xCAFE00): zlib's inflateInit2_ ----------------------------------------------
// -6 unless the version text starts with '1' and the stream's size is 0x38; -2 without a stream. The message cleared; the
// game's own zalloc (0xCBA130, with opaque 0) and zfree (0xCBA140) put in where missing. The state (0x18 bytes; -4 without
// it), no zlib wrapper when w is negative (w then its size), -2 unless 8 to 15 window bits (the state ended: Zlib::InflateEnd,
// the game's). The blocks state with a window of 1 << w and the Adler-32 check (0xCBA000) unless without a wrapper
// (Inflate::NewBlocks, the game's); without it ended and -4. Else reset (Zlib::InflateReset, the game's) and 0.
static volatile long g_inflate_inits;
static int32_t __fastcall inflate_init(Stream *z, int32_t w, const char *version, int32_t size) {
    g_inflate_inits++;
    if (!version || version[0] != '1' || size != 0x38) return -6;
    if (!z) return -2;
    z->msg = 0;
    if (!z->zalloc) {
        z->zalloc = 0xcba130;
        z->opaque = 0;
    }
    if (!z->zfree) z->zfree = 0xcba140;
    z->state = z_alloc(z, 1, 0x18);
    if (!z->state) return -4;
    ((Inflate *)z->state)->blocks = nullptr;
    ((Inflate *)z->state)->nowrap = 0;
    if (w < 0) {
        w = -w;
        ((Inflate *)z->state)->nowrap = 1;
    }
    const auto end = (int32_t(__fastcall *)(Stream *))0xcafdc0;
    if (w < 8 || w > 15) {
        end(z);
        return -2;
    }
    ((Inflate *)z->state)->wbits = (uint32_t)w;
    void *check = ((Inflate *)z->state)->nowrap ? nullptr : (void *)0xcba000;
    Blocks *b = ((Blocks * (__fastcall *)(Stream *, void *, uint32_t))0xcb9370)(z, check, 1u << w);
    ((Inflate *)z->state)->blocks = b;
    if (!((Inflate *)z->state)->blocks) {
        end(z);
        return -4;
    }
    ((int32_t(__fastcall *)(Stream *))0xcafd80)(z);
    return 0;
}
static const uint8_t inflate_init_original[] = {0x8b, 0x44, 0x24, 0x04, 0x53, 0x56, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("Zlib::InflateInit", 0xcafe00, inflate_init_original, &inflate_init, &g_inflate_inits);

// ---- Inflate::Blocks(s, z, r) (0xCB9410; s in ecx, z in edx): zlib 1.1.3's inflate_blocks -----------------------------------
// The blocks state's modes: type, lens, stored, table, btree, dtree, codes, dry, done, bad (0-9); its sub-state for a
// stored block: what is left +4; while building trees: the table word +4, an index +8, the lengths +0xC, the bit-length
// code's bits +0x10 and table +0x14; while decoding: the codes state +4. Bits are taken a byte at a time as in Inflate::Codes
// (each byte making r 0), leaving through Inflate::Flush (the game's, 0xCBB970) whenever the input runs out:
//   type: 3 bits: the last-block flag, then stored (the bits to the byte's end dropped: lens), fixed (Inflate::FixedTrees and
//     Inflate::NewCodes, the game's: -4 without memory; codes), dynamic (table) or "invalid block type" (bad, -3);
//   lens: 32 bits, the length and its complement ("invalid stored block lengths" when they differ); no bits kept; stored, or
//     with no length the next block (dry after the last);
//   stored: as many bytes as the input, the output room (made as Inflate::Codes makes it) and the length allow, copied;
//   table: 14 bits: the counts ("too many length or distance symbols" past 29 lengths or distances), the lengths' room from
//     zalloc (-4 without it); then btree: the bit-length code's lengths, 3 bits each in the order the game keeps (0xFC0EC0),
//     the rest 0, and its table (Inflate::BuildBitLengthTree; on failure the lengths freed, bad on -3, and that given back);
//   dtree: the lengths decoded with that table (16 repeats the last 3-6 times, 17 and 18 give 3-10 and 11-138 zeros; a
//     repeat past the end or 16 with none before is "invalid bit length repeat", the lengths freed, bad), then both tables
//     (Inflate::BuildTrees, first bits 9 and 6), the lengths freed (on failure: bad on -3, and that given back) and a codes
//     state (-4 without it);
//   codes: Inflate::Codes (the game's) with everything put back; unless it gives 1, Inflate::Flush with its result is given
//     back; else r 0, the codes state freed (Inflate::FreeCodes) and the next block, or after the last, dry;
//   dry: the window flushed, leaving unless all of it went out; done: 1; bad: -3; any other mode -2.
static volatile long g_inflate_blocks;
static int32_t __fastcall inflate_blocks(Blocks *s, Stream *z, int32_t r) {
    g_inflate_blocks++;
    uint32_t *const sub = s->sub;
    const uint32_t *const border = (const uint32_t *)0xfc0ec0;
    const uint8_t *p;
    uint32_t n, b, k, m;
    uint8_t *q;
    auto load = [&] {
        p = z->next_in, n = z->avail_in, b = s->bitb, k = s->bitk;
        q = s->write, m = (uint32_t)(q < s->read ? s->read - q - 1 : s->end - q);
    };
    auto update = [&] {
        s->bitb = b, s->bitk = k;
        z->avail_in = n;
        z->total_in += (uint32_t)(p - z->next_in);
        z->next_in = p;
        s->write = q;
    };
    auto wrap = [&] {
        if (q == s->end && s->read != s->window) {
            q = s->window;
            m = (uint32_t)(q < s->read ? s->read - q - 1 : s->end - q);
        }
    };
    auto flush = [&] {
        s->write = q;
        r = game_flush(s, z, r);
        q = s->write, m = (uint32_t)(q < s->read ? s->read - q - 1 : s->end - q);
    };
    auto need = [&](uint32_t j) {
        while (k < j) {
            if (!n) return false;
            r = 0;
            n--;
            b |= (uint32_t)*p++ << (k & 31);
            k += 8;
        }
        return true;
    };
    auto dump = [&](uint32_t j) {
        b >>= j;
        k -= j;
    };
    auto counts = [&] { return 258 + (sub[0] & 0x1f) + ((sub[0] >> 5) & 0x1f); };
    uint32_t *&blens = *(uint32_t **)&sub[2];
    load();
    for (;;) {
        switch (s->mode) {
        case 0: {   // a block's type
            if (!need(3)) goto leave;
            const uint32_t t = b & 7;
            s->last = t & 1;
            switch (t >> 1) {
            case 0:
                dump(3);
                dump(k & 7);
                s->mode = 1;
                break;
            case 1: {
                uint32_t bl, bd, tl, td;
                ((int32_t(__fastcall *)(uint32_t *, uint32_t *, uint32_t *, uint32_t *, Stream *))0xcbb940)(&bl, &bd, &tl, &td, z);
                sub[0] = (uint32_t)(uintptr_t)((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, Stream *))0xcbab10)(bl, bd, tl, td, z);
                if (!sub[0]) {
                    r = -4;
                    goto leave;
                }
                dump(3);
                s->mode = 6;
                break;
            }
            case 2:
                dump(3);
                s->mode = 3;
                break;
            case 3:
                dump(3);
                s->mode = 9;
                z->msg = 0xfc0f6c;   // "invalid block type"
                r = -3;
                goto leave;
            }
            break;
        }
        case 1:   // a stored block's lengths
            if (!need(32)) goto leave;
            if (((~b >> 16) & 0xffff) != (b & 0xffff)) {
                s->mode = 9;
                z->msg = 0xfc0f4c;   // "invalid stored block lengths"
                r = -3;
                goto leave;
            }
            sub[0] = b & 0xffff;
            b = k = 0;
            s->mode = sub[0] ? 2 : s->last ? 7 : 0;
            break;
        case 2: {   // a stored block's bytes
            if (!n) goto leave;
            if (m == 0) {
                wrap();
                if (m == 0) {
                    flush();
                    wrap();
                    if (m == 0) goto leave;
                }
            }
            r = 0;
            uint32_t t = sub[0];
            if (t > n) t = n;
            if (t > m) t = m;
            copy_forward(q, p, t);
            p += t, n -= t, q += t, m -= t;
            if ((sub[0] -= t) != 0) break;
            s->mode = s->last ? 7 : 0;
            break;
        }
        case 3: {   // the dynamic block's counts
            if (!need(14)) goto leave;
            const uint32_t t = b & 0x3fff;
            sub[0] = t;
            if ((t & 0x1f) > 29 || ((t >> 5) & 0x1f) > 29) {
                s->mode = 9;
                z->msg = 0xfc0f28;   // "too many length or distance symbols"
                r = -3;
                goto leave;
            }
            blens = (uint32_t *)z_alloc(z, 258 + (t & 0x1f) + ((t >> 5) & 0x1f), 4);
            if (!blens) {
                r = -4;
                goto leave;
            }
            dump(14);
            sub[1] = 0;
            s->mode = 4;
        }
            [[fallthrough]];
        case 4: {   // the bit-length code's lengths
            while (sub[1] < 4 + (sub[0] >> 10)) {
                if (!need(3)) goto leave;
                blens[border[sub[1]++]] = b & 7;
                dump(3);
            }
            while (sub[1] < 19) blens[border[sub[1]++]] = 0;
            sub[3] = 7;
            const int32_t t = ((int32_t(__fastcall *)(uint32_t *, uint32_t *, uint32_t *, void *, Stream *))0xcbb740)(blens, &sub[3], &sub[4], s->hufts, z);
            if (t != 0) {
                z_free(z, blens);
                if (t == -3) s->mode = 9;
                r = t;
                goto leave;
            }
            sub[1] = 0;
            s->mode = 5;
        }
            [[fallthrough]];
        case 5: {   // the lengths
            while (sub[1] < counts()) {
                uint32_t t = sub[3];
                if (!need(t)) goto leave;
                const Huft7 *h = (const Huft7 *)(uintptr_t)sub[4] + (b & inflate_mask[t]);
                t = h->bits;
                uint32_t c = h->base;
                if (c < 16) {
                    dump(t);
                    blens[sub[1]++] = c;
                    continue;
                }
                uint32_t i = c == 18 ? 7 : c - 14, j = c == 18 ? 11 : 3;
                if (!need(t + i)) goto leave;
                dump(t);
                j += b & inflate_mask[i];
                dump(i);
                i = sub[1];
                if (i + j > counts() || (c == 16 && i < 1)) {
                    z_free(z, blens);
                    s->mode = 9;
                    z->msg = 0xfc0f0c;   // "invalid bit length repeat"
                    r = -3;
                    goto leave;
                }
                c = c == 16 ? blens[i - 1] : 0;
                do blens[i++] = c;
                while (--j);
                sub[1] = i;
            }
            sub[4] = 0;
            uint32_t bl = 9, bd = 6, tl, td;
            const uint32_t t = sub[0];
            const int32_t got = ((int32_t(__fastcall *)(uint32_t, uint32_t, uint32_t *, uint32_t *, uint32_t *, uint32_t *, uint32_t *, void *, Stream *))0xcbb7e0)(
                257 + (t & 0x1f), 1 + ((t >> 5) & 0x1f), blens, &bl, &bd, &tl, &td, s->hufts, z);
            z_free(z, blens);
            if (got != 0) {
                if (got == -3) s->mode = 9;
                r = got;
                goto leave;
            }
            void *c = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t, uint32_t, Stream *))0xcbab10)(bl, bd, tl, td, z);
            if (!c) {
                r = -4;
                goto leave;
            }
            sub[0] = (uint32_t)(uintptr_t)c;
            s->mode = 6;
        }
            [[fallthrough]];
        case 6:   // a block's codes
            update();
            r = ((int32_t(__fastcall *)(Blocks *, Stream *, int32_t))0xcbab50)(s, z, r);
            if (r != 1) return game_flush(s, z, r);
            r = 0;
            ((uint32_t(__fastcall *)(void *, Stream *))0xcbb240)((void *)(uintptr_t)sub[0], z);
            load();
            if (!s->last) {
                s->mode = 0;
                break;
            }
            s->mode = 7;
            [[fallthrough]];
        case 7:   // dry: the window flushed
            flush();
            if (s->read != s->write) goto leave;
            s->mode = 8;
            [[fallthrough]];
        case 8:
            r = 1;
            goto leave;
        case 9:
            r = -3;
            goto leave;
        default:
            r = -2;
            goto leave;
        }
    }
leave:
    update();
    return game_flush(s, z, r);
}
static const uint8_t inflate_blocks_original[] = {0x83, 0xec, 0x3c, 0x53, 0x55, 0x8b, 0xd9, 0x8b, 0x4b, 0x20};
REWRITE("Inflate::Blocks", 0xcb9410, inflate_blocks_original, &inflate_blocks, &g_inflate_blocks);

// ---- Zlib::Inflate(z, f) (0xCAFF20): zlib 1.1.3's inflate -----------------------------------------------------------------
// -2 without a stream, state or input. f is 4 (finish) or not: what a step that took input then makes r (-5 or 0); r starts
// -5. The inflate state's modes: method, flag, dict4-dict1, dict0, blocks, check4-check1, done, bad (0-13); its sub-state
// holds the method byte (+4), the bad marker (+4) or the check found (+4) and wanted (+8). Each byte wanted gives r back
// when there is no input:
//   method: compression 8 or "unknown compression method", and a window no bigger than the state's or "invalid window
//     size" (bad, marker 5); flag: the header's check by 31 ("incorrect header check") and, with a preset dictionary
//     (bit 0x20), dict4-dict1: its Adler-32, high byte first, put in z's adler; then dict0 and 2 (Z_NEED_DICT);
//   dict0 (a dictionary was wanted and not given): bad, "need dictionary", marker 0, -2;
//   blocks: Inflate::Blocks (the game's): -3 is bad (marker 0); 0 becomes f; anything but 1 given back; then r f, the blocks
//     reset keeping their check (Inflate::ResetBlocks, the game's), done without a wrapper, else check4-check1: the data's
//     Adler-32 from the input, "incorrect data check" (bad, marker 5) unless it matches;
//   done: 1; bad: -3; any other mode -2.
static volatile long g_inflates;
static int32_t __fastcall inflate(Stream *z, int32_t f) {
    g_inflates++;
    if (!z || !z->state || !z->next_in) return -2;
    f = f == 4 ? -5 : 0;
    int32_t r = -5;
    uint32_t *const st = (uint32_t *)z->state;
    auto next = [&] {
        z->avail_in--;
        z->total_in++;
        return (uint32_t)*z->next_in++;
    };
    auto bad = [&](uintptr_t msg, uint32_t marker) {
        st[0] = 13;
        z->msg = msg;
        st[1] = marker;
    };
    for (;;) {
        switch (st[0]) {
        case 0:   // the method
            if (!z->avail_in) return r;
            r = f;
            st[1] = next();
            if ((st[1] & 0xf) != 8) {
                bad(0xfc0980, 5);   // "unknown compression method"
                break;
            }
            if ((st[1] >> 4) + 8 > st[4]) {
                bad(0xfc096c, 5);   // "invalid window size"
                break;
            }
            st[0] = 1;
            [[fallthrough]];
        case 1: {   // the flags
            if (!z->avail_in) return r;
            r = f;
            const uint32_t b = next();
            if (((st[1] << 8) + b) % 31) {
                bad(0xfc0954, 5);   // "incorrect header check"
                break;
            }
            if (!(b & 0x20)) {
                st[0] = 7;
                break;
            }
            st[0] = 2;
        }
            [[fallthrough]];
        case 2:
            if (!z->avail_in) return r;
            r = f;
            st[2] = next() << 24;
            st[0] = 3;
            [[fallthrough]];
        case 3:
            if (!z->avail_in) return r;
            r = f;
            st[2] += next() << 16;
            st[0] = 4;
            [[fallthrough]];
        case 4:
            if (!z->avail_in) return r;
            r = f;
            st[2] += next() << 8;
            st[0] = 5;
            [[fallthrough]];
        case 5:
            if (!z->avail_in) return r;
            r = f;
            st[2] += next();
            z->adler = st[2];
            st[0] = 6;
            return 2;
        case 6:
            bad(0xfc092c, 0);   // "need dictionary"
            return -2;
        case 7:
            r = ((int32_t(__fastcall *)(Blocks *, Stream *, int32_t))0xcb9410)((Blocks *)(uintptr_t)st[5], z, r);
            if (r == -3) {
                st[0] = 13;
                st[1] = 0;
                break;
            }
            if (r == 0) r = f;
            if (r != 1) return r;
            r = f;
            ((uint32_t(__fastcall *)(Blocks *, Stream *, uint32_t *))0xcb9300)((Blocks *)(uintptr_t)st[5], z, &st[1]);
            if (st[3]) {
                st[0] = 12;
                break;
            }
            st[0] = 8;
            [[fallthrough]];
        case 8:
            if (!z->avail_in) return r;
            r = f;
            st[2] = next() << 24;
            st[0] = 9;
            [[fallthrough]];
        case 9:
            if (!z->avail_in) return r;
            r = f;
            st[2] += next() << 16;
            st[0] = 10;
            [[fallthrough]];
        case 10:
            if (!z->avail_in) return r;
            r = f;
            st[2] += next() << 8;
            st[0] = 11;
            [[fallthrough]];
        case 11:
            if (!z->avail_in) return r;
            r = f;
            st[2] += next();
            if (st[1] != st[2]) {
                bad(0xfc093c, 5);   // "incorrect data check"
                break;
            }
            st[0] = 12;
            [[fallthrough]];
        case 12:
            return 1;
        case 13:
            return -3;
        default:
            return -2;
        }
    }
}
static const uint8_t inflate_original[] = {0x51, 0x56, 0x8b, 0xf1, 0x85, 0xf6, 0x0f, 0x84};
REWRITE("Zlib::Inflate", 0xcaff20, inflate_original, &inflate, &g_inflates);
