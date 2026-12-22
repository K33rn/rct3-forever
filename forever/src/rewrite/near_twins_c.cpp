// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp): paths' marked ends, entrance
// and exit styles, names read from files, meshes copied to the card, bars' colours, tables grown, squares under a point, and others.
#include "exact_math.h"
#include "game_text.h"
#include "in_place_call.h"
#include "interfaces.h"
#include <initializer_list>

namespace {

volatile long g_near_twins_c;

void *memory(uint32_t size) { return ((void *(__cdecl *)(uint32_t))0xbcdfc0)(size); }
TextBlock *held(TextBlock *text) {
    text->holders++;
    return text;
}
void give_back(void *p) { ((void(__cdecl *)(void *))0xbce010)(p); }
void made_ready(void *object) {
    if (!(field<uint8_t>(object, 0x2c) & 1)) tell(0x800860, object);
}

// ---- the marked thing at the end of a chain -------------------------------------------------------------------------------
// itself when marked, else the last marked one ahead, else the last one behind (each has a reference to the next either way)
template <uint32_t ID, uint32_t AHEAD, uint32_t BEHIND, uint32_t MARK> uint8_t *__thiscall last_marked(uint8_t *self) {
    g_near_twins_c++;
    if (self[MARK]) return self;
    for (const uint32_t way : {AHEAD, BEHIND}) {
        uint8_t *found = nullptr;
        for (uint8_t *at = kept_part<ID>(self + way); at; at = kept_part<ID>(at + way))
            if (at[MARK]) found = at;
        if (found) return found;
    }
    return nullptr;
}

// ---- entrances and exits: each has a style --------------------------------------------------------------------------------
struct StyleKey { TextBlock *file, *name; };
void *styles() { return ((void *(__fastcall *)(uint32_t, uint32_t))0x8749e0)(0, 0); }
void *style_of(void *building) { return *tell<void **>(0x846ae0, inside((uint8_t *)building, 0x40)); }
// a ride's: that of the first such building it has, else the one that goes with its other buildings', else the usual one of its kind, else the plain one
template <uint32_t OWN, uint32_t OTHER, uint32_t MATCHING, uint32_t KIND, uint32_t PLAIN> void *__thiscall building_style(uint8_t *self) {
    g_near_twins_c++;
    const auto count = [self] { return ask<int32_t>(self, 0x138); };
    for (int32_t i = 0; i < count(); i++)
        if (tell(OWN, self, i)) return style_of(tell<void *>(OWN, self, i));
    for (int32_t i = 0; i < count(); i++) {
        if (!tell(OTHER, self, i)) continue;
        void *const other = style_of(tell<void *>(OTHER, self, i));
        if (void *const matching = tell<void *>(MATCHING, styles(), other)) return matching;
    }
    const uint32_t theme = ask(self, 0xa4);
    if (void *const usual = tell<void *>(0x8726a0, styles(), KIND, theme)) return usual;
    const Text name(wide_text((const char *)PLAIN)), file(wide_text("Style\\Vanilla"));
    uint8_t *const all = singleton<uint8_t *>(0x8839b0);
    StyleKey key = {file.shared(), name.shared()};
    void *const plain = tell<void *>(0xbe82b0, all + 4, &key);
    tell(0x6615d0, &key);
    return plain;
}
// the exit that goes with an entrance (or the other way about): the one of the same name but for that word
template <uint32_t THIS_WORD, uint32_t LETTERS, uint32_t OTHER_WORD> void *__thiscall matching_style(void *, uint8_t *style) {
    g_near_twins_c++;
    Text name(held(field<TextBlock *>(style, 0xbc)));
    const uint32_t at = tell(0xbd0960, &name, THIS_WORD, 0u);
    Text whole;
    {
        Text after, before, with_word;
        TextBlock *const *const rest = tell<TextBlock *const *>(0xbd0810, &name, &after, at + LETTERS, -1);
        void *const start = tell<void *>(0xbd0810, &name, &before, 0u, at);
        tell(0x403bb0, tell<void *>(0x403be0, start, &with_word, OTHER_WORD), &whole, rest);
    }
    return tell<void *>(0x661660, singleton(0x8839b0), style + 0xb8, &whole);
}

// ---- things by file and name ----------------------------------------------------------------------------------------------
struct NameList { uint32_t words[2]; TextBlock *file; uint32_t word0c; const char *names; int32_t length; };   // (one after the other, each with its zero)
// those of a file's names not known yet, made: SIZE bytes each, their file and name at FILE and after it
template <uint32_t KEY_GONE, uint32_t SIZE, uint32_t MAKE, uint32_t FILE> void __thiscall names_met(uint8_t *self, const NameList *list) {
    g_near_twins_c++;
    for (int32_t at = 0; at < list->length;) {
        const auto name = [&] { return (const char *)((uint32_t)(uintptr_t)list->names + at); };
        const auto text = [&] { return name() ? wide_text(name()) : no_wide_text(); };
        bool known;
        {
            const Text named(text());
            list->file->holders++;
            StyleKey key = {list->file, named.shared()};
            known = tell(0xbe82b0, self + 4, &key) != 0;
            tell(KEY_GONE, &key);
        }
        if (!known) {
            void *const room = memory(SIZE);
            uint8_t *const made = room ? tell<uint8_t *>(MAKE, room, 0u, 0u, 0u) : nullptr;
            TextBlock *&file = field<TextBlock *>(made, FILE), *&own = field<TextBlock *>(made, FILE + 4);
            if (list->file != file) {
                let_go(file);
                file = list->file;
                file->holders++;
            }
            let_go(own);
            own = text();
            made_ready(made);
        }
        const char *end = name();
        while (*end) end++;
        at += (int32_t)(end - name()) + 1;
    }
}
// one put in place of the last of the same file and name, if any: its users moved over and counted, its file read again when it has some
template <uint32_t FILE, uint32_t USERS, uint32_t SOURCE, uint32_t PATH> uint32_t __thiscall put_in_place(uint8_t *self, uint8_t *made) {
    g_near_twins_c++;
    uint8_t *const key = made + FILE;
    if (uint8_t *const last = tell<uint8_t *>(0xbe82b0, self + 4, key)) {
        ((void(__fastcall *)(void *, void *))0x8057d0)(last, made);
        if ((field<int32_t>(made, USERS) += field<int32_t>(last, USERS)) > 0) {
            Text file(held(field<TextBlock *>(last, FILE)));
            if (const char *const path = field<const char *>(field<void *>(last, SOURCE), PATH)) {
                Text wide(wide_text(path));
                Text path_given, file_given;
                tell(0xbd01c0, &path_given, &wide);
                tell(0xbd01c0, &file_given, &file);
                tell(0x496a40, singleton(0x496040), &file_given, &path_given);
            }
        }
        ask(last, 0, 1u);
    }
    return tell(0xbe8230, self + 4, key, made);
}

// ---- a mesh copied into the card's memory and shown -----------------------------------------------------------------------
struct CardVertex { float x, y; uint32_t words[7]; };
struct Mesh { uint32_t words[6]; int32_t vertices, indices; const uint8_t *vertex; const uint16_t *index; };
void dropped(void *buffer) {
    if (!--field<uint16_t>(buffer, 4)) ask(buffer, 0, 1u);
}
// (one kind has 8 bytes more in each vertex, before the last three words, and the other two in each index, after it)
template <uint32_t EXTRA, uint32_t INDEX_STEP> void __thiscall mesh_shown(const Mesh *mesh) {
    g_near_twins_c++;
    void *const vertices = ((void *(__fastcall *)(uint32_t, uint32_t, uint32_t))0xbec340)(mesh->vertices, 0x1205, 3);
    CardVertex *const to = ask<CardVertex *>(vertices, 8, 0u, mesh->vertices, 0u);
    if (to) {
        for (int32_t i = 0; i < mesh->vertices; i++) {
            const uint32_t *const from = (const uint32_t *)(mesh->vertex + i * (sizeof(CardVertex) + EXTRA));
            to[i].x = kept((Exact) * (const float *)&from[0]), to[i].y = kept((Exact) * (const float *)&from[1]);
            for (uint32_t k = 0; k < 7; k++) to[i].words[k] = from[2 + k + (k < 4 ? 0 : EXTRA / 4)];
        }
        ask(vertices, 0xc);
    }
    void *const indices = ((void *(__fastcall *)(uint32_t, uint32_t))0xbffb60)(mesh->indices, 3);
    uint16_t *const numbers = ask<uint16_t *>(indices, 8, 0u, mesh->indices, 0u);
    if (numbers) {
        for (int32_t i = 0; i < mesh->indices; i++) numbers[i] = mesh->index[i * INDEX_STEP];
        ask(indices, 0xc);
    }
    if (to && numbers) {
        void *const shown = ((void *(__fastcall *)(uint32_t, void *, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(
            3, vertices, indices, mesh->indices, 0, 0, 0, 0, 0, 0);
        ask(*(void **)0x13d0db8, 0x44, shown);
        tell(0xcd63a0, (void *)0x1400318, shown, 1u);
        if (!--field<uint16_t>(shown, 4)) ask(shown, 4);
    }
    dropped(vertices);
    dropped(indices);
}

// ---- a picture placed from its left or its right end ----------------------------------------------------------------------
template <bool FROM_RIGHT> uint32_t __thiscall picture_placed(uint8_t *self, void *object, uint32_t top, uint32_t size, int32_t at, uint32_t b, uint32_t c, const uint32_t *colour, uint32_t d) {
    g_near_twins_c++;
    uint32_t reference[7];
    in_place::reference_to(reference, object);
    forget(self + 0x88);
    uint8_t *const handle = (uint8_t *)(uintptr_t)reference[1];
    ++field(handle, 8);
    refer(self + 0x88, handle);
    tell(0x40f730, reference);
    made_ready(object);
    field(self, 0x9c) = field(object, 0xcc);
    field(self, 0xa0) = top, field(self, 0xa4) = size, field(self, 0xac) = b, field(self, 0xb0) = c, field(self, 0xb4) = d;
    field<int32_t>(self, FROM_RIGHT ? 0xe8 : 0xa8) = at;
    uint32_t box[17];
    ((void(__fastcall *)(uint32_t *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0x85db30)(box, field(self, 0x9c), top, size, 0, b, c);
    const int32_t length = ((int32_t(__stdcall *)(uint32_t))0x85cae0)(box[13]);
    if (FROM_RIGHT) field<int32_t>(self, 0xa8) = field<int32_t>(self, 0xe8) + length;
    else field<int32_t>(self, 0xe8) = field<int32_t>(self, 0xa8) - length;
    for (uint32_t i = 0; i < 3; i++) field(self, 0xcc + i * 4) = colour[i];
    for (uint32_t i = 0; i < 3; i++) field(self, 0xd8 + i * 4) = colour[i];
    tell(0x87eee0, *field<void **>(self, 0x9c), self + 0xcc);
    return tell(0x829b70, self);
}

// ---- a window's size: wider in German -------------------------------------------------------------------------------------
template <uint32_t LAST, uint32_t BOTTOM, bool MARGIN> float *__thiscall size_wanted(uint8_t *self, float *to) {
    g_near_twins_c++;
    Text language;
    TextBlock **const now = ((TextBlock * *(__fastcall *)(TextBlock **))0x453630)(&language.block);
    bool german;
    {
        Text name(wide_text("German"));
        german = !tell(0xbce970, now, &name);
    }
    const Exact bottom = field<float>(field<void *>(self, LAST), BOTTOM);
    to[0] = german ? 500.0f : 460.0f;
    to[1] = kept(MARGIN ? bottom + 20.0f : bottom);
    return to;
}

// ---- the thing on the ground's triangle under a point, when the ground is no higher there than it reaches -----------------
struct Ground { uint32_t word0; uint8_t width, height, pad[6]; float left, top, across, down, words[2]; const float (*heights)[6]; };   // (four of a square's six are its corners')
Exact below(float v) {   // the whole number at or below
    Exact r = v;
    __asm__("frndint" : "+t"(r));
    return (Exact)v >= r ? r : r - 1.0f;
}
void *thing_under(uint8_t *self, float x, float y, bool cut) {
    g_near_twins_c++;
    if (field<void *>(self, 0xb0) && cut) {
        uint32_t where;
        const uint32_t cuts = tell(0x95aa10, field<void *>(self, 0xb0), x, y, &where, 0u);
        if (cuts == 1 || cuts == 2) return nullptr;
    }
    void *const world = singleton(0x40a090);
    made_ready(world);
    const Ground &ground = *field<const Ground *>(world, 0x54);
    const float across = kept(((Exact)x - ground.left) / ground.across), down = kept(((Exact)y - ground.top) / ground.down);
    const float column = kept(below(across)), row = kept(below(down));
    if (column < 0.0f || row < 0.0f || ground.width <= column || ground.height <= row) return nullptr;
    const Exact right = (Exact)across - column, under = (Exact)down - row;   // (how far into the square)
    const bool far_half = !(under + right < 1.0f);
    const float both = kept(under + right);
    const uint32_t i = (uint8_t)whole(column), j = (uint8_t)whole(row);
    uint8_t *const thing = *(uint8_t **)(field<uint8_t *>(self, 0x5c) + ((j * self[0x58] + i) * 2 + far_half) * 24 + 4);
    if (!thing) return nullptr;
    const float *const h = ground.heights[j * ground.width + i];
    const Exact level = far_half ? (((Exact)both - 1.0f) * h[3] + (1.0f - under) * h[1]) + (1.0f - right) * h[2]
                                 : ((1.0f - right - under) * h[0] + under * h[2]) + right * h[1];
    return level <= field<float>(thing, 0x30) ? thing : nullptr;
}
void *__thiscall thing_under_unless_cut(uint8_t *self, float x, float y, uint8_t cut) { return thing_under(self, x, y, cut != 0); }
void *__thiscall thing_under_cut(uint8_t *self, float x, float y) { return thing_under(self, x, y, true); }

// ---- the members of a group that wait, sent to something ------------------------------------------------------------------
template <uint32_t STATE, bool AT_ONCE> void members_sent(uint8_t *self, void *to, const uint8_t *how) {
    g_near_twins_c++;
    each_part(members(self), MEMBER, [&](uint8_t *member) {
        if (state(member) != 4 && !(field(self, 0x7c) == 0x10 && state(member) == 0x10 && step(member) == 2)) return;
        forget(member + 0x1bc);
        refer(member + 0x1bc, ((uint8_t * (__fastcall *)(void *))0x805700)(to));
        tell(0x7cd220, member, STATE, 0u);
        if (AT_ONCE) field(member, 0x1a4) = 0;
        if (how) member[0x4a4] = *how;
    });
}
void __thiscall members_sent_how(uint8_t *self, void *to, uint8_t how) { members_sent<0x14, true>(self, to, &how); }
template <uint32_t STATE, bool AT_ONCE> void __thiscall members_sent_to(uint8_t *self, void *to) { members_sent<STATE, AT_ONCE>(self, to, nullptr); }

// ---- a bar's colour by how full it is -------------------------------------------------------------------------------------
// under a third, under two thirds, or more: green, yellow and red, or for what is better low the other way. Each version keeps the
// colours and the two thirds as its own, set the first time: {two thirds, red, green, yellow, which are set}
template <uint32_t OWN, bool EITHER_WAY> void __stdcall bar_coloured(uint8_t *bar, uint8_t low_is_good) {
    g_near_twins_c++;
    volatile uint32_t *const own = (volatile uint32_t *)OWN;
    const uint32_t first[4] = {0x3f2aaaab, 0xffff4449, 0xff5eed56, 0xff44c6ff};
    for (int i = 3; i >= 0; i--) {
        const uint32_t set = 8u >> i;
        if (!(own[4] & set)) own[4] = own[4] | set, own[i] = first[i];
    }
    float least, most;
    tell(0x6a2be0, bar, &least, &most);
    float range = kept((Exact)most - least);
    Exact value = ((float(__thiscall *)(void *))field(*(void **)bar, 0x100))(bar);
    if (EITHER_WAY && range < 0.0f) value = least - value, range = kept((Exact)most - range);   // (it runs the other way)
    const uint32_t colour = value < (Exact)range * (1.0f / 3.0f)               ? (low_is_good ? 2 : 1)
                            : value < (Exact) * (volatile float *)own * range ? 3
                                                                               : (low_is_good ? 1 : 2);
    field(bar, 0x108) = own[colour];
}

// ---- a table by text made larger when it is full --------------------------------------------------------------------------
struct TextTable { uint32_t word0, room, count; void *places; TextBlock **keys; uint32_t *values; };
void texts_gone(void *texts) {   // (made with new[], how many in front of them)
    if (!texts) return;
    uint32_t *const block = (uint32_t *)texts - 1;
    ((void(__stdcall *)(void *, uint32_t, uint32_t, uint32_t))0xddcf39)(texts, 4, block[0], 0x403de0);
    give_back(block);
}
template <uint32_t LARGER, uint32_t MAKE, uint32_t ADD, bool TEXTS> void __thiscall table_grown(TextTable *self) {
    g_near_twins_c++;
    if (self->count != self->room) return;
    TextTable other;
    tell(MAKE, &other, ((uint32_t(__fastcall *)(uint32_t))LARGER)(self->room));
    for (uint32_t i = 0; i < self->count; i++) tell(ADD, &other, &self->keys[i], &self->values[i]);
    for (uint32_t i = 1; i < 6; i++) {
        uint32_t &a = field(self, i * 4), &b = field(&other, i * 4), was = a;
        a = b, b = was;
    }
    give_back(other.places);
    texts_gone(other.keys);
    if (TEXTS) texts_gone(other.values);   // (its values are texts too)
    else give_back(other.values);
}

// ---- one of the park's things in a place, any -----------------------------------------------------------------------------
struct Queue { void **items; uint32_t head, pad[2], tail, pad14, first, end; };   // (nothing in it when head and tail are the same)
// the last that suits `by`, when one does, else any of them
template <uint32_t ALL, bool REFUSES> void *__fastcall any_there(void *place, void *by) {
    g_near_twins_c++;
    void *volatile &places = *(void *volatile *)0x130625c;
    if (!places) {
        void *const room = memory(0xd0);
        void *const made = room ? tell<void *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
        places = made;
        made_ready(made);
    }
    void *const map = places;
    void **const there = ((void **(__cdecl *)(uint32_t))0xbcdfd0)(0x10);
    const volatile Queue &all = *(const volatile Queue *)ALL;
    int32_t count = 0, chosen = -1;
    if (all.head != all.tail)
        for (void *const *item = all.items + all.first; item < all.items + all.end; item++) {
            if (!*item) continue;
            const uint8_t *const at = tell<const uint8_t *>(0x833850, *item) + 0x120;
            const float where[3] = {*(const float *)at, kept(*(const float *)(at + 4)), kept(*(const float *)(at + 8))};
            if (tell<void *>(0x71b370, map, (const float *)where, 0u) != place) continue;
            if (by && !(REFUSES && tell(0x8b2170, *item, by))) chosen = count;
            there[count++] = *item;
        }
    void *found = nullptr;
    if (count) {
        if (chosen == -1) chosen = whole((Exact)((float(__cdecl *)())0x475180)() * (count - 1));
        found = there[chosen];
    }
    if (there) give_back(there);
    return found;
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0xa11950[] = {0x55, 0x8b, 0xe9, 0x8a, 0x85, 0x5c, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x74, 0x04, 0x8b};
REWRITE("NearTwinsC::LastMarkedA11950", 0xa11950, first_0xa11950, (&last_marked<0x1342680, 0x124, 0x140, 0x15c>), &g_near_twins_c);
static const uint8_t first_0xa151f0[] = {0x55, 0x8b, 0xe9, 0x8a, 0x85, 0x4c, 0x01, 0x00, 0x00, 0x84, 0xc0, 0x74, 0x04, 0x8b};
REWRITE("NearTwinsC::LastMarkedA151F0", 0xa151f0, first_0xa151f0, (&last_marked<0x134269c, 0x114, 0x130, 0x14c>), &g_near_twins_c);
static const uint8_t first_0x6616d0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0xde, 0x64, 0xe3, 0x00, 0x50};
REWRITE("NearTwinsC::BuildingStyle6616D0", 0x6616d0, first_0x6616d0, (&building_style<0x5316a0, 0x531730, 0x874840, 0x18, 0xf4e36c>), &g_near_twins_c);
static const uint8_t first_0x6618c0[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x1e, 0x65, 0xe3, 0x00, 0x50};
REWRITE("NearTwinsC::BuildingStyle6618C0", 0x6618c0, first_0x6618c0, (&building_style<0x531730, 0x5316a0, 0x8746a0, 0x19, 0xf4e380>), &g_near_twins_c);
static const uint8_t first_0x8746a0[] = {0x6a, 0xff, 0x68, 0x48, 0x32, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsC::MatchingStyle8746A0", 0x8746a0, first_0x8746a0, (&matching_style<0xf3067c, 8, 0xf30674>), &g_near_twins_c);
static const uint8_t first_0x874840[] = {0x6a, 0xff, 0x68, 0x88, 0x32, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsC::MatchingStyle874840", 0x874840, first_0x874840, (&matching_style<0xf30674, 4, 0xf3067c>), &g_near_twins_c);
static const uint8_t first_0x8828a0[] = {0x6a, 0xff, 0x68, 0xa1, 0x3f, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsC::NamesMet8828A0", 0x8828a0, first_0x8828a0, (&names_met<0x6615d0, 0x108, 0x87f950, 0xb8>), &g_near_twins_c);
static const uint8_t first_0xb33f40[] = {0x6a, 0xff, 0x68, 0xf1, 0x32, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsC::NamesMetB33F40", 0xb33f40, first_0xb33f40, (&names_met<0xb32d90, 0x80, 0xb32fc0, 0x44>), &g_near_twins_c);
static const uint8_t first_0x881fd0[] = {0x6a, 0xff, 0x68, 0x6b, 0x3e, 0xe6, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsC::PutInPlace881FD0", 0x881fd0, first_0x881fd0, (&put_in_place<0xb8, 0xe0, 0xcc, 0x64>), &g_near_twins_c);
static const uint8_t first_0xb33850[] = {0x6a, 0xff, 0x68, 0xcb, 0x31, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsC::PutInPlaceB33850", 0xb33850, first_0xb33850, (&put_in_place<0x44, 0x68, 0x54, 0x14>), &g_near_twins_c);
static const uint8_t first_0xccbbf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("NearTwinsC::MeshShownCCBBF0", 0xccbbf0, first_0xccbbf0, (&mesh_shown<0, 2>), &g_near_twins_c);
static const uint8_t first_0xccc250[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x83, 0xec, 0x34, 0x53, 0x56, 0x57, 0x8b, 0xf9};
REWRITE("NearTwinsC::MeshShownCCC250", 0xccc250, first_0xccc250, (&mesh_shown<8, 1>), &g_near_twins_c);
static const uint8_t first_0x82abf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x68, 0xf2, 0xe5, 0x00, 0x64};
REWRITE("NearTwinsC::PicturePlaced82ABF0", 0x82abf0, first_0x82abf0, (&picture_placed<false>), &g_near_twins_c);
static const uint8_t first_0x82ada0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x88, 0xf2, 0xe5, 0x00, 0x64};
REWRITE("NearTwinsC::PicturePlaced82ADA0", 0x82ada0, first_0x82ada0, (&picture_placed<true>), &g_near_twins_c);
static const uint8_t first_0x6019f0[] = {0x6a, 0xff, 0x68, 0x1b, 0x8a, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsC::SizeWanted6019F0", 0x6019f0, first_0x6019f0, (&size_wanted<0x184, 0x80, true>), &g_near_twins_c);
static const uint8_t first_0x5fd4b0[] = {0x6a, 0xff, 0x68, 0x9b, 0x7f, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsC::SizeWanted5FD4B0", 0x5fd4b0, first_0x5fd4b0, (&size_wanted<0xe0, 0x88, false>), &g_near_twins_c);
static const uint8_t first_0x5fe280[] = {0x6a, 0xff, 0x68, 0x1b, 0x82, 0xe2, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsC::SizeWanted5FE280", 0x5fe280, first_0x5fe280, (&size_wanted<0x154, 0x88, false>), &g_near_twins_c);
static const uint8_t first_0x93e5e0[] = {0x83, 0xec, 0x10, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xb0, 0x00, 0x00, 0x00, 0x85};
REWRITE("NearTwinsC::ThingUnderUnlessCut", 0x93e5e0, first_0x93e5e0, (&thing_under_unless_cut), &g_near_twins_c);
static const uint8_t first_0x941d00[] = {0x83, 0xec, 0x18, 0x53, 0x56, 0x8b, 0xf1, 0x8b, 0x8e, 0xb0, 0x00, 0x00, 0x00, 0x85};
REWRITE("NearTwinsC::ThingUnderCut", 0x941d00, first_0x941d00, (&thing_under_cut), &g_near_twins_c);
static const uint8_t first_0x779a20[] = {0x83, 0xec, 0x0c, 0x53, 0x55, 0x8b, 0xe9, 0x8b, 0x45, 0x48, 0x33, 0xdb, 0x3b, 0xc3};
REWRITE("NearTwinsC::MembersSentHow", 0x779a20, first_0x779a20, (&members_sent_how), &g_near_twins_c);
static const uint8_t first_0x7798f0[] = {0x83, 0xec, 0x0c, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xed, 0x3b, 0xc5};
REWRITE("NearTwinsC::MembersSentTo7798F0", 0x7798f0, first_0x7798f0, (&members_sent_to<0x13, true>), &g_near_twins_c);
static const uint8_t first_0x7797d0[] = {0x83, 0xec, 0x0c, 0x55, 0x57, 0x8b, 0xf9, 0x8b, 0x47, 0x48, 0x33, 0xed, 0x3b, 0xc5};
REWRITE("NearTwinsC::MembersSentTo7797D0", 0x7797d0, first_0x7797d0, (&members_sent_to<0x12, false>), &g_near_twins_c);
static const uint8_t first_0xb0aa90[] = {0xa1, 0xd0, 0xe6, 0x3c, 0x01, 0x83, 0xec, 0x08, 0xa8, 0x01, 0x75, 0x12, 0x83, 0xc8};
REWRITE("NearTwinsC::BarColouredB0AA90", 0xb0aa90, first_0xb0aa90, (&bar_coloured<0x13ce6c0, true>), &g_near_twins_c);
static const uint8_t first_0x645eb0[] = {0xa1, 0xa8, 0x7f, 0x2f, 0x01, 0x83, 0xec, 0x08, 0xa8, 0x01, 0x75, 0x12, 0x83, 0xc8};
REWRITE("NearTwinsC::BarColoured645EB0", 0x645eb0, first_0x645eb0, (&bar_coloured<0x12f7f98, false>), &g_near_twins_c);
static const uint8_t first_0x7a3f30[] = {0xa1, 0x5c, 0x6c, 0x30, 0x01, 0x83, 0xec, 0x08, 0xa8, 0x01, 0x75, 0x12, 0x83, 0xc8};
REWRITE("NearTwinsC::BarColoured7A3F30", 0x7a3f30, first_0x7a3f30, (&bar_coloured<0x1306c4c, false>), &g_near_twins_c);
static const uint8_t first_0xcbe010[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x48, 0x64, 0xea, 0x00, 0x50};
REWRITE("NearTwinsC::TableGrownCBE010", 0xcbe010, first_0xcbe010, (&table_grown<0xcbc4f0, 0xcbd4e0, 0xcbcc10, true>), &g_near_twins_c);
static const uint8_t first_0xbe0730[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x68, 0xde, 0xe9, 0x00, 0x50};
REWRITE("NearTwinsC::TableGrownBE0730", 0xbe0730, first_0xbe0730, (&table_grown<0xbdd460, 0xbdfae0, 0xbdf1c0, false>), &g_near_twins_c);
static const uint8_t first_0xbe0840[] = {0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x6a, 0xff, 0x68, 0x88, 0xde, 0xe9, 0x00, 0x50};
REWRITE("NearTwinsC::TableGrownBE0840", 0xbe0840, first_0xbe0840, (&table_grown<0xbdd4b0, 0xbdfbb0, 0xbdf2d0, false>), &g_near_twins_c);
static const uint8_t first_0x8b3af0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xa3, 0x56, 0xe6, 0x00, 0x64};
REWRITE("NearTwinsC::AnyThere8B3AF0", 0x8b3af0, first_0x8b3af0, (&any_there<0x1311234, true>), &g_near_twins_c);
static const uint8_t first_0x8b71b0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x83, 0x5a, 0xe6, 0x00, 0x64};
REWRITE("NearTwinsC::AnyThere8B71B0", 0x8b71b0, first_0x8b71b0, (&any_there<0x13112fc, false>), &g_near_twins_c);
