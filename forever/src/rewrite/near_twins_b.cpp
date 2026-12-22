// More functions the game has in nearly equal versions, each written once here (see near_twins.cpp): what a thing's line in a list
// says, how large a label's text is, the message about an attraction left without a name.
#include "exact_math.h"
#include "growing_text.h"
#include "interfaces.h"

namespace {

volatile long g_near_twins_b;

// ---- "name (how it is doing)" ---------------------------------------------------------------------------------------------
// bytes added to a wide text, each made 16-bit
void add_bytes(GrowingWide &to, const char *from) {
    uint32_t count = 0;
    while (from[count]) count++;
    ((void(__thiscall *)(TextBlock **, uint32_t))0xbcffe0)(&to.block, to.length() + count + 1);
    uint16_t *const end = to.block->wide + to.length();
    for (uint32_t i = 0; i < count; i++) end[i] = (uint8_t)from[i];
    end[count] = 0;
    to.block->length += count;
}
void add_given(GrowingWide &to, Text &made, TextBlock *const *given) {   // (a text just made in `made`, let go once added)
    to.add((const uint16_t *)(*given)->wide, (*given)->length);
    if (TextBlock *const t = made.handed_over()) let_go(t);
}
TextBlock **own_name(TextBlock **to, uint32_t of) { return ((TextBlock * *(__fastcall *)(TextBlock **, uint32_t, uint32_t)) 0x6be770)(to, of, 0); }
TextBlock **plain_name(TextBlock **to, uint32_t of) { return ((TextBlock * *(__fastcall *)(TextBlock **, uint32_t)) 0xcd23d0)(to, of); }
TextBlock **thing_name(TextBlock **to, uint32_t of) { return tell<TextBlock **>(0x6722d0, singleton(0x8839b0), to, of); }
enum Bracket { WITH_STATE, ALWAYS, ALWAYS_WITH_STATE, NEVER };   // the brackets only when it has a state; always, empty without one; always (it has one)
template <uint32_t START, auto NAME, uint32_t IN_WORDS, uint32_t STATE, Bracket HOW> TextBlock **__thiscall line_of(uint8_t *self, TextBlock **to) {
    g_near_twins_b++;
    GrowingWide line;
    ((void(__fastcall *)(TextBlock **))START)(&line.block);
    add_bytes(line, ": ");
    Text part;
    add_given(line, part, NAME(&part.block, field(self, 0x70)));
    if (HOW != NEVER && (HOW != WITH_STATE || field<int32_t>(self, STATE) >= 0)) {
        add_bytes(line, " (");
        if (HOW != ALWAYS || field<int32_t>(self, STATE) >= 0) add_given(line, part, tell<TextBlock **>(IN_WORDS, self, &part.block, field(self, STATE)));
        add_bytes(line, ")");
    }
    *to = line.shared();
    return to;
}

// ---- the room a label's text takes ----------------------------------------------------------------------------------------
enum Along { GIVEN, SCREEN };   // what the text may fill, across or (for one on its side) down: the length given, or the screen's
struct Lettering { uint32_t word0; float above, below; };
void *measurer() {
    if (!*(void *volatile *)0x12f84c8)
        if (void *const made = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x38)) tell(0x699ea0, made);
    return *(void *volatile *)0x12f84c8;
}
template <Along ACROSS, Along DOWN, bool EDGED> float *label_room(uint8_t *self, float *to, TextBlock *text_given, float given) {
    g_near_twins_b++;
    enum : uint32_t { WRAPS = 8, HAS_EDGE = 0x40, TURNED = 0x100, DIRECTION = 0x180 };
    Text text(text_given);
    const uint32_t looks = field(self, 0xdc);
    const float beside = field<float>(self, 0x108), over = field<float>(self, 0x10c);   // (its margins, at both ends)
    const auto screen = [](uint32_t from, uint32_t end) {
        const uint8_t *const s = *(const uint8_t **)0x12f83f0;
        return (Exact) * (const float *)(s + end) - *(const float *)(s + from);
    };
    float size[2];
    if (text.block->length) {
        float room = 0;
        if (looks & WRAPS) {
            if (looks & TURNED) room = kept((DOWN == GIVEN ? (Exact)given : screen(0x80, 0x88)) - ((Exact)over + over));
            else room = kept((ACROSS == GIVEN ? (Exact)given : screen(0x7c, 0x84)) - ((Exact)beside + beside));
        }
        if (EDGED && (looks & HAS_EDGE)) room = kept((Exact)room - 1.0f);
        void *const lettering = field<void *>(self, 0xf4);
        tell(0x692710, measurer(), (float *)size, &text.block, lettering, field(self, 0xe8), field(self, 0xe4), room);
    } else {
        const Lettering *const l = field<const Lettering *>(self, 0xf4);
        size[0] = 0, size[1] = kept(((Exact)l->below + l->above) * field<float>(self, 0xe8));
    }
    const uint32_t now = field(self, 0xdc);
    const bool turned = now & TURNED;
    float across = kept((Exact)field<float>(self, 0x108) + field<float>(self, 0x108) + size[turned]);
    Exact down = (Exact)size[!turned] + kept((Exact)field<float>(self, 0x10c) + field<float>(self, 0x10c));
    if (now & HAS_EDGE) across = kept((Exact)across + 1.0f), down += 1.0f;
    to[0] = across;
    to[1] = kept(down);
    return to;
}
template <Along ACROSS, Along DOWN> float *__thiscall label_room_in(uint8_t *self, float *to, TextBlock *text, float given) { return label_room<ACROSS, DOWN, true>(self, to, text, given); }
float *__thiscall label_room_on_screen(uint8_t *self, float *to, TextBlock *text) { return label_room<SCREEN, SCREEN, false>(self, to, text, 0); }

// ---- an attraction's new name: one left empty is told of and put back -----------------------------------------------------
template <uint32_t NAME, uint32_t OF, uint32_t OLD_NAME, uint32_t RENAMED> void name_given(uint8_t *self) {
    g_near_twins_b++;
    TextBlock **const name = (TextBlock **)(self + NAME);
    if ((*name)->length) {
        tell(RENAMED, field<void *>(self, OF), name);
        return;
    }
    enum { SECONDS = 30 };
    void *const room = ((void *(__cdecl *)(uint32_t))0xbcdfc0)(0x98);
    void *const message = room ? tell<void *>(0x6a5e20, room, 0u, 1u, 0u) : nullptr;
    {
        TextBlock *const last = wide_text((const char *)0xf264ad), *const second = wide_text((const char *)0xf264ad);   // (empty; the message's to let go, like the first)
        const GameTextRef says("NoEmptyAttractionNames");
        tell(0x6a6ac0, message, wide_or_none(says.chars), second, 0u, 1u, last, (uint32_t)SECONDS);
    }
    TextBlock *const *const old = tell<TextBlock *const *>(OLD_NAME, field<void *>(self, OF));
    if (*old == *name) return;
    let_go(*name);
    *name = *old;
    (*name)->holders++;
}
template <uint32_t NAME, uint32_t OF, uint32_t OLD_NAME, uint32_t RENAMED> void __thiscall name_changed(uint8_t *self, uint32_t) { name_given<NAME, OF, OLD_NAME, RENAMED>(self); }
void __thiscall name_changed_and_shown(uint8_t *self, uint32_t) {
    name_given<0x28, 0x34, 0x4c0850, 0x4c2100>(self);
    if (void *const window = field<void *>(self, 0x40)) tell(0xa8ac30, tell<void *>(0xa7c440, window), self + 0x2c);
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x6e3b40[] = {0x6a, 0xff, 0x68, 0x71, 0x52, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::LineOf6E3B40", 0x6e3b40, first_0x6e3b40, (&line_of<0x6e3160, own_name, 0x6e3380, 0x84, WITH_STATE>), &g_near_twins_b);
static const uint8_t first_0x6e68c0[] = {0x6a, 0xff, 0x68, 0x31, 0x5b, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::LineOf6E68C0", 0x6e68c0, first_0x6e68c0, (&line_of<0x6e5e00, plain_name, 0x6e5eb0, 0x90, ALWAYS>), &g_near_twins_b);
static const uint8_t first_0x6e2560[] = {0x6a, 0xff, 0x68, 0x51, 0x4e, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::LineOf6E2560", 0x6e2560, first_0x6e2560, (&line_of<0x6e1da0, plain_name, 0x6e1e40, 0x88, ALWAYS_WITH_STATE>), &g_near_twins_b);
static const uint8_t first_0x6aa6c0[] = {0x6a, 0xff, 0x68, 0x43, 0xdd, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::LabelRoom6AA6C0", 0x6aa6c0, first_0x6aa6c0, (&label_room_in<GIVEN, SCREEN>), &g_near_twins_b);
static const uint8_t first_0x6aa8b0[] = {0x6a, 0xff, 0x68, 0x63, 0xdd, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::LabelRoom6AA8B0", 0x6aa8b0, first_0x6aa8b0, (&label_room_in<SCREEN, GIVEN>), &g_near_twins_b);
static const uint8_t first_0x6aa4d0[] = {0x6a, 0xff, 0x68, 0x23, 0xdd, 0xe3, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::LabelRoomOnScreen", 0x6aa4d0, first_0x6aa4d0, (&label_room_on_screen), &g_near_twins_b);
static const uint8_t first_0x4d9940[] = {0x6a, 0xff, 0x68, 0x14, 0x4e, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::NameChangedAndShown", 0x4d9940, first_0x4d9940, (&name_changed_and_shown), &g_near_twins_b);
static const uint8_t first_0x4ec760[] = {0x6a, 0xff, 0x68, 0x14, 0x6d, 0xe1, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::NameChanged4EC760", 0x4ec760, first_0x4ec760, (&name_changed<0x30, 0x2c, 0x4c0850, 0x4c2100>), &g_near_twins_b);
static const uint8_t first_0xb91980[] = {0x6a, 0xff, 0x68, 0x04, 0x98, 0xe9, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::NameChangedB91980", 0xb91980, first_0xb91980, (&name_changed<0x24, 0x28, 0xb87790, 0xb8ba60>), &g_near_twins_b);
static const uint8_t first_0x6deda0[] = {0x6a, 0xff, 0x68, 0x19, 0x46, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::LineOfName6DEDA0", 0x6deda0, first_0x6deda0, (&line_of<0x6de3d0, thing_name, 0, 0, NEVER>), &g_near_twins_b);
static const uint8_t first_0x6e53d0[] = {0x6a, 0xff, 0x68, 0xd9, 0x56, 0xe4, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("NearTwinsB::LineOfName6E53D0", 0x6e53d0, first_0x6e53d0, (&line_of<0x6e4f40, plain_name, 0, 0, NEVER>), &g_near_twins_b);
