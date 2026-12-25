// The overlay files' addresses put right, an item of theirs loaded as it is read, and a coaster's track made anew for what is drawn of it.
#include "interfaces.h"
#include "repeats.h"
#include "wave.h"

namespace {

volatile long g_repeats_zzzo;

template <class T = uint32_t> T &in(void *of, int32_t offset) { return *(T *)((uint8_t *)of + offset); }
const char *words(uint32_t address) { return (const char *)(uintptr_t)address; }

// ---- what is said of an overlay file that is not as it should be ---------------------------------------------------------------------------------------------------------
bool is_told() { return at<uint8_t>(0x10f3058) != 0; }
template <class... Given> void tell_of(uint32_t what, Given... given) { ((void(__cdecl *)(uint32_t, Given...))0xc34850)(what, given...); }
struct Written : Text {
    Written(uint32_t how, uint32_t number) { ((void(__fastcall *)(Text *, uint32_t))(uintptr_t)how)(this, number); }
};
enum : uint32_t { AS_A_NUMBER = 0xc3c100, AS_AN_ADDRESS = 0xbd9c90 };
void put_after(Text &to, const Text &more) {
    const Block &from = more.block;
    Block &text = to.block;
    const uint32_t length = from->length;
    room_for(text, text->length + length + 1);
    uint16_t *const end = text->wide + text->length;
    uint32_t i = 0;
    for (; i < length && from->wide[i]; i++) end[i] = from->wide[i];
    end[i] = 0;
    text->length += length;
}
void put_number(Text &to, uint32_t number) { put_after(to, Written(AS_A_NUMBER, number)); }
void put(Text &to, uint32_t what, uint32_t number) {
    add_letters(to.block, words(what));
    put_number(to, number);
}

struct Stream {   // where it is read from
    uint8_t unknown[8];
    void *place;
};
struct Kind {   // the items of one kind, all together
    void *made_by;
    uint32_t with;
    uint16_t many, in_streams;
    uint16_t *stream;
    uint32_t is_kept;
};
static_assert(sizeof(Kind) == 0x14);
struct Address { uint32_t of, to; };
struct Kinds {
    uint8_t unknown[0x10];
    uint32_t bytes;
    uint8_t unknown14[4];
    Kind *all;
};
struct Contents {
    uint8_t unknown[0x30];
    uint32_t version;
    uint8_t unknown34[8];
    Kinds *kinds;
};
struct Taken { void *by; uint32_t kind; };
struct Overlay {
    uint8_t unknown[0x24];
    Block name;                          // +0x24 (in bytes)
    Stream *stream;                      // +0x28
    int32_t streams;                     // +0x2c
    uint8_t unknown30[0x10];
    uint32_t *items;                     // +0x40
    int32_t is_streamed;                 // +0x44
    uint8_t unknown48[0x18];
    int32_t version;                     // +0x60
    uint8_t unknown64[8];
    Contents *contents;                  // +0x6c
    uint8_t unknown70[8];
    uint32_t *addresses_in;              // +0x78
    Address **addresses;                 // +0x7c
    uint32_t to_read;                    // +0x80
    uint8_t has_streamed, unknown85[11];
    int32_t kinds_in;                    // +0x90
    Taken *taken;                        // +0x94

    const char *called() {   // (with a zero at the end)
        if (name->room <= name->length || name->bytes[name->length]) {
            tell(0xbd02b0, &name, name->length);
            name->bytes[name->length] = 0;
        }
        return (const char *)name->bytes;
    }
    uint32_t place_read() { return ((uint32_t(__fastcall *)(void *))0xc51360)(stream->place); }
    uint32_t next_place() { return tell(0xc3b860, this); }
    uint32_t *found(uint32_t address) { return tell<uint32_t *>(0xc3b130, this, address); }
};
static_assert(__builtin_offsetof(Overlay, taken) == 0x94);
enum : int32_t { NO_STREAM = -1, WITH_RUNS = 5 };

// ---- 0xc3c850 ------------------------------------------------------------------------------------------------------------------------------------------------------------
bool is_in_file(const void *found) { return !((uint32_t)(uintptr_t)found & 0xffff0000); }   // (not an address: what says that there is none)
uint32_t as_here(uint32_t number) { return at<uint8_t>(0x13d0df2) ? __builtin_bswap32(number) : number; }
enum : uint32_t { OUT_OF = 0xf287f0, NOT_AN_ENTRY = 0xfb0e10, GOES_NOWHERE = 0xfb0dcc };
void __thiscall addresses_put_right(Overlay *self, Overlay *other, int32_t stream) {
    g_repeats_zzzo++;
    const uint32_t many = self->addresses_in[stream + 1];
    for (uint32_t i = 0; i < many; i++) {
        uint32_t place = 0, of;
        if (stream == NO_STREAM) place = self->place_read(), of = self->next_place();
        else of = as_here(self->addresses[stream][i].of);
        uint32_t *const to = self->found(of);
        const auto which = [&](Text &text) { put(text, OUT_OF, many); };
        if (stream == NO_STREAM && is_in_file(to)) {
            Written its(AS_AN_ADDRESS, of), number(AS_A_NUMBER, i);
            which(number);
            Written there(AS_AN_ADDRESS, place);
            if (is_told()) {
                const char *const last = letters_of(there.block), *const name = self->called(), *const middle = letters_of(number.block);
                tell_of(NOT_AN_ENTRY, letters_of(its.block), middle, name, last);
            }
        }
        if (!to) continue;
        const uint32_t now = as_here(stream == NO_STREAM ? *to : self->addresses[stream][i].to);
        uint32_t *goes = self->found(now);
        if (is_in_file(goes)) {
            if (other) goes = other->found(now);   // (what another file has)
            if (is_in_file(goes)) {
                Written its(AS_AN_ADDRESS, of), number(AS_A_NUMBER, i);
                which(number);
                if (is_told()) {
                    const char *const name = self->called(), *const middle = letters_of(number.block);
                    tell_of(GOES_NOWHERE, letters_of(its.block), middle, name);
                }
            }
        }
        *to = (uint32_t)(uintptr_t)goes;
    }
}

// ---- 0xc3d890 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Runs {   // which of a kind's items are alike, for a stream
    uint8_t unknown[6];
    uint16_t many, runs;
    uint16_t *lengths, *what;
};
static_assert(__builtin_offsetof(Runs, lengths) == 0xc);
struct Item { uint8_t unknown[0x1c]; uint32_t size; };
struct Reader {
    uint32_t room[5];
    explicit Reader(Stream *stream) { tell(0xbe4530, room, stream); }
    ~Reader() { tell(0xbe4f30, room); }
};
enum LoaderSlot : uint32_t { READ = 0, READ_STREAMED = 8, MADE = 0xc, KEPT = 0x14, GONE = 0x1c, ALL_READ = 0x28 };
enum : uint32_t { STREAMED_ALREADY = 0xfb1040, KIND = 0xfb101c, OF_STREAM = 0xfb100c, NOT_MADE = 0xfb0e64, NOT_STREAMED = 0xfb0fcc, IN_FILE = 0xfb0fa8, ITS_END = 0xfb0f9c, OF_KIND = 0xfb0f8c, ITEM = 0xfb0f80, OF_SIZE = 0xfb0f48, FROM = 0xfb0f3c, SHOULD_END = 0xfb0f20, ENDS = 0xfb0f08, JUST_WORDS = 0xf310a0 };
void __thiscall items_loaded(Overlay *self, Item *item, uint32_t with, int32_t stream, uint32_t) {
    g_repeats_zzzo++;
    if (self->contents->version < 2 || stream < NO_STREAM || stream >= self->streams) return;
    const bool all = stream == NO_STREAM;
    if (self->is_streamed != -1 && !all) {
        if (is_told()) tell_of(STREAMED_ALREADY, self->called());
        return;
    }
    Kind *kind = self->contents->kinds->all;
    const uint32_t kinds = self->contents->kinds->bytes / sizeof(Kind);
    if (!all) {
        if (self->taken) {
            for (int32_t i = 0; i < self->kinds_in; i++)
                if (self->taken[i].by) ask(self->taken[i].by, GONE, 1u);
            ((void(__cdecl *)(void *))0xbce010)(self->taken);
            self->taken = nullptr;
        }
        self->taken = ((Taken * (__cdecl *)(uint32_t))0xbcdfd0)((uint32_t)self->kinds_in * sizeof(Taken));
    }
    uint32_t taken = 0, of_all = 0;
    const Runs *runs = nullptr;
    for (uint32_t i = 0; i < kinds; i++, kind++) {
        if (self->version == WITH_RUNS && !all && kind->stream && in<uint16_t>(kind->stream, 0xa) != (uint16_t)stream) continue;
        if (!kind->made_by) continue;
        void *const loader = ask<void *>(kind->made_by, MADE, kind->with, with);
        if (!loader && is_told()) {
            Text said(wide_text(words(KIND)));
            put_number(said, i);
            if (!all) put(said, OF_STREAM, (uint32_t)stream);
            const char *const name = self->called();
            tell_of(NOT_MADE, letters_of(said.block), name);
        }
        bool is_done = true;
        if (self->version == WITH_RUNS) runs = tell<const Runs *>(0xc3b2c0, self, i, stream);
        uint32_t many;
        if (all) {
            many = kind->many;
            if (kind->in_streams) self->has_streamed = 1;
        } else {
            many = self->version != WITH_RUNS ? kind->in_streams : runs ? runs->many : 0;
            if (many) {
                self->taken[taken].by = loader;
                self->taken[taken++].kind = i;
                is_done = false;
            }
        }
        for (uint32_t k = 0; k < many; k++, of_all++) {
            uint32_t from, size, what = 0;
            if (all) from = self->next_place(), size = self->place_read();
            else from = self->items[of_all], size = item->size;
            if (self->version == WITH_RUNS && runs)
                for (uint32_t run = 0, before = 0; run < runs->runs; run++)
                    if (k < (before += runs->lengths[run])) {
                        what = runs->what[run];
                        break;
                    }
            uint32_t end;
            if (all) {
                {
                    Reader reader(self->stream);
                    ask<void>(loader, READ, reader.room, from, what);
                }
                end = self->place_read();
            } else {
                if (!ask<uint8_t>(loader, READ_STREAMED, item, from, what) && is_told()) tell_of(NOT_STREAMED, letters_of(in<Block>(kind->made_by, 8)));
                end = item->size;
            }
            if (end == from + size || !is_told()) continue;
            Text said(wide_text(words(IN_FILE)));
            tell(0xbd0160, &said, &self->name);
            add_letters(said.block, words(ITS_END));
            put(said, OF_KIND, i);
            put(said, ITEM, k);
            put(said, OF_SIZE, size);
            put(said, FROM, from);
            put(said, SHOULD_END, from + size);
            put(said, ENDS, end);
            tell_of(JUST_WORDS, letters_of(said.block));
        }
        if (is_done && loader) ask(loader, GONE, 1u);
        if (!kind->is_kept) ask(kind->made_by, KEPT, kind->with);
        ask(kind->made_by, ALL_READ, kind->with);
    }
    if (!all) return;
    switch (self->version) {
    case 1: self->to_read = (uint32_t)-1; break;
    case 3: self->to_read = (self->place_read() + 3) & ~3u; break;
    case 4: case 5: break;
    default: self->to_read = self->place_read(); break;
    }
}

// ---- 0x935a30 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Counted { uint32_t table; uint16_t holders; };
struct Matrix { float rows[4][4]; };
struct Pieces { uint32_t unknown[2]; uint32_t many[3]; };   // (those of one kind to draw)
struct Track {
    uint32_t has;                        // (1: supports of its own; 2)
    Pieces *lists[7];                    // +4
    uint8_t unknown20[4];
    Counted *drawn[7];                   // +0x24
    uint8_t unknown40[4];
    uint8_t *ride;                       // +0x44 (its handle)
    uint8_t unknown48[0xc];
    float along;                         // +0x54
    uint8_t unknown58[0xc];
    uint32_t unknown64[2];
    uint8_t unknown6c[4];
    Matrix places[6];                    // +0x70
    uint8_t unknown1f0[0x44];
    uint32_t unknown234;
};
static_assert(__builtin_offsetof(Track, unknown234) == 0x234);
using Piece = uint8_t;
enum : uint32_t { DESIGN = 0x130b5c8, PIECE = 0x12f5608, RIDE = 0x12f54e0 };
uint8_t *ride_kind(uint32_t ride) { return of<uint8_t *>(0xbb3e70, of<void *>(0xbb4280, in<void *>((void *)(uintptr_t)ride, 0x6f4))); }
uint8_t *shape(Piece *piece) { return ask<uint8_t *>(piece + 0x40, 0x94); }
bool is_split(Piece *piece) { return in(shape(piece), 0x18) & 0x8000; }
Piece *part_before(Piece *piece) { return (Piece *)ref_interface<PIECE>(piece + 0x158); }
Piece *part_after(Piece *piece) { return (Piece *)ref_interface<PIECE>(piece + 0x174); }
Piece *first_of(void *train) { return of<Piece *>(0x5d4fd0, train); }
Piece *last_of(void *train) { return of<Piece *>(0x5d5030, train); }
enum Slope : int32_t { UNKNOWN = -1, LEVEL, UP, DOWN };
enum Side : uint32_t { WHOLE = 0, FROM_LEVEL = 1, TO_DOWN = 2, ENDS_BOTH = 3, AT_THE_FRONT = 4, AT_THE_BACK = 5 };

void __fastcall track_made(Track *self) {
    g_repeats_zzzo++;
    tell(0x92ea60, self);
    self->unknown234 = 0;
    for (Counted *&one : self->drawn) {
        if (one && !--one->holders) ask(one, 4);
        one = nullptr;
    }
    self->unknown64[0] = self->unknown64[1] = 0;
    for (Matrix &place : self->places)
        for (int32_t k = 0; k < 16; k++) place.rows[k / 4][k % 4] = k % 5 ? 0.0f : 1.0f;
    for (int32_t k = 4; k < 6; k++) tell(0xc207a0, &self->places[k], 1.5707964f);
    for (Pieces *list : self->lists) list->many[0] = list->many[1] = list->many[2] = 0;
    self->along = 0;
    const uint32_t ride = (uint32_t)(uintptr_t)part_of(&self->ride, RIDE);
    if (ride_kind(of(0x59acc0, (void *)(uintptr_t)ride))[0x30] & 4) self->has |= 1;
    if (ride_kind(of(0x59acc0, (void *)(uintptr_t)ride))[0x30] & 8) self->has |= 2;
    const uint32_t wide = at(self->has & 1 ? 0x10f0c20 : 0x10f0c10);
    Slope slope = UNKNOWN;
    int32_t steps = 0;
    bool is_joined = true;
    for (void *train = of<void *>(0x59b030, (void *)(uintptr_t)ride); train; train = of<void *>(0x5d49d0, train)) {
        const auto next = [&](Piece *piece, int32_t many) { return tell<Piece *>(0x92ee40, self, piece, &steps, many); };
        Piece *piece = first_of(train);
        while (piece) {
            uint32_t side = WHOLE, list = 0;
            uint8_t is_alone = 0;
            int32_t many = 0;
            const auto gone_on = [&] {   // whether there is more of this train
                piece = next(piece, many);
                return piece != first_of(train);
            };
            if (!ref_interface<DESIGN>(piece + 0x94) || piece[0xd4]) {
                if (gone_on()) continue;
                break;
            }
            int32_t *const left = in<int32_t *>(shape(piece), 0xd8), *const right = in<int32_t *>(shape(piece), 0xdc);
            if (!left || !right) {
                self->along += 1.0f;
                if (gone_on()) continue;
                break;
            }
            many = *left;
            if (many != *right) {
                Text name(nullptr);
                tell(0x4e63e0, piece, &name);
                const Text its(wide_text(letters_of(name.block))), title(wide_text(words(0xf7ddb8)));
                ((void(__fastcall *)(const Text *, const Text *))0x468450)(&title, &its);
                many = *left < *right ? *left : *right;
            }
            if (piece == last_of(train) && !part_before(piece)) tell(0x9344d0, self, piece);
            uint8_t is_turned = piece[0x190];
            if (!tell<uint8_t>(0x92e1d0, self, piece)) is_turned = !of<uint8_t>(0xbc4200, in<void *>(shape(piece), is_turned ? 0xc : 8));
            uint32_t room[4];
            const float rises = tell<const float *>(0x5bef10, piece, room, 1u)[1];
            const bool was_up = slope == UP;
            if (rises > 0.01f) {
                if (piece == last_of(train)) is_joined = false;
                if (was_up) {
                    piece = next(piece, many);
                    if (piece && piece != first_of(train)) continue;
                    break;
                }
                side = FROM_LEVEL;
                if (piece == first_of(train)) {
                    uint32_t box[16];
                    of(0xbc51e0, box);
                    tell(0x847530, piece + 0x40, 1u, box);
                    const uint32_t how = of(0xbc54b0, box);
                    if (!how) side = ENDS_BOTH;
                    if (how == 1 || how == 3 || how == 5) {
                        piece = next(piece, many);
                        is_joined = false;
                        slope = UP;
                        if (!piece) break;
                        self->along = tell<float>(0x92e870, self, many, (uint32_t)is_turned, wide);
                        continue;
                    }
                }
                list = 1;
                slope = UP;
            } else {
                slope = rises < -0.01f ? DOWN : LEVEL;
                if (was_up) side = TO_DOWN, list = 1;
            }
            const auto is_open = [](Piece *part) { return part && !part[0xd4]; };
            if (!list) {
                const bool before = is_open(part_before(piece)), after = is_open(part_after(piece));
                if (before != after) side = before ? AT_THE_BACK : AT_THE_FRONT, list = 1;
                else if (piece == first_of(train) && !is_split(piece)) side = AT_THE_BACK, list = 1;
                else if (!before) side = ENDS_BOTH, list = 1;
            } else if (!part_before(piece) && part_after(piece) && (side == TO_DOWN || side == ENDS_BOTH)) {
                side = ENDS_BOTH;
            }
            if (piece == last_of(train) && !part_before(piece) && in(ride_kind(of(0x5d4940, of<void *>(0x5bffe0, piece))), 0x30) & 0x8000) {
                if (side == FROM_LEVEL || side == AT_THE_FRONT) side = WHOLE;
                else if (side == ENDS_BOTH) side = AT_THE_BACK;
                is_alone = 1, list = 1, slope = LEVEL;
            }
            if (is_split(piece)) {
                slope = LEVEL;
                list = (is_turned ? 2 : 3) + (steps % 2 ? 0 : 2);
                tell(0x930f30, self, piece, train, left, right, side, wide, steps);
            } else {
                tell(0x92eef0, self, piece, left, right, side, wide, (uint32_t)is_alone);
            }
            tell(0x934360, self, self->lists[list ? list : 1], piece);
            if (!gone_on()) break;
        }
        if (!is_joined || !piece || !last_of(train)) continue;
        if (!part_before(last_of(train))) continue;
        Piece *const joined = part_before(last_of(train));
        if (first_of(train) != joined || is_split(first_of(train))) continue;
        int32_t *const left = in<int32_t *>(shape(piece), 0xd8), *const right = in<int32_t *>(shape(piece), 0xdc);
        if (!left || !right) continue;
        tell(0x92eef0, self, first_of(train), left, right, (uint32_t)AT_THE_FRONT, wide, 0u);
        tell(0x934360, self, self->lists[1], piece);
    }
    for (int32_t k = 0; k < 7; k++) self->drawn[k] = tell<Counted *>(0x933a20, self, self->lists[k], (uint32_t)(k != 0));
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xc3c850[] = {0x6a, 0xff, 0x68, 0xd8, 0x12, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZO::AddressesPutRight", 0xc3c850, first_0xc3c850, (&addresses_put_right), &g_repeats_zzzo);
static const uint8_t first_0xc3d890[] = {0x6a, 0xff, 0x68, 0xce, 0x13, 0xea, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZO::ItemsLoaded", 0xc3d890, first_0xc3d890, (&items_loaded), &g_repeats_zzzo);
static const uint8_t first_0x935a30[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x54, 0xa7, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZO::TrackMade", 0x935a30, first_0x935a30, (&track_made), &g_repeats_zzzo);
