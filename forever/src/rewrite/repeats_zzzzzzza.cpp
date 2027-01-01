// A firework show gone through, a thing picked up by who cleans, a window's rows of what there is, light on the water, faces sorted before they are
// drawn, the sky's lights (tested by tools/equiv/tests/repeats_zzzzzzza.inc).
#include "card_buffers.h"
#include "drawn_alike.h"
#include "exact_math.h"
#include "made_and_ended.h"
#include "referred.h"
#include "titled_head.h"
#include "ways_there.h"
#include "whereabouts.h"

namespace {

volatile long g_repeats_zzzzzzza;

// ---- 0x993fa0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct ShowHeard { uint32_t table, what, unknown8; void *show; };
void everyone_hears(ShowHeard *heard) {
    if (!at(PEOPLE))
        if (void *const room = memory(0xe4)) tell(0x7b6180, room, 0u);
    tell(0x7b5010, at<void *>(PEOPLE), heard);
    deleted(heard);
}
void __thiscall show_goes_on(uint8_t *self, const float *time) {   // begun at its hour on its day, each firework at its moment; over when nothing of it is seen
    g_repeats_zzzzzzza++;
    enum : uint32_t { WHOLE = 0x6c, MUSIC_OF_WHOLE = 0x114, PASSED = 0xc, IS_HEARD_AS = 0xf0 };
    enum Park : uint32_t { MODE = 0x70, SPEED = 0x74, IS_ELSEWHERE = 0x10, STOPS = 0x16 };
    enum Show : uint32_t {
        IS_WAITING = 0x14, WAITS = 0x18, WAITED = 0x1c, SPEED_BEFORE = 0x20, EDITOR = 0x2c, DAYS = 0x8c, IS_PLAYED = 0x90, IS_TOLD = 0x91, IS_SAID = 0x92, NOW = 0x94, ITEMS = 0x98, MANY = 0x9c, HOUR = 0xa0, LASTS = 0xa4, MUSIC = 0xa8,
        MUSIC_BEFORE = 0xac, BEFORE_LASTS = 0xb4, REPEATS = 0xb8, MIDDLE = 0xc4
    };
    enum : uint32_t { EDITOR_KIND = 0x13ce5ec, IS_KEPT_OPEN = 0x95, SOUND = 0x10, SOUND_AT = 0x20, TIME_IS = 0x48, TIME_FROM = 0x54, HOUR_IS = 0x4c };
    struct Item { uint32_t unknown0; uint8_t *what; uint32_t unknown8[6], kind; uint8_t *thing; uint32_t unknown28[2]; float from; uint32_t unknown34[3]; uint8_t is_begun, unknown41[7]; uint8_t *shown, *trail, *sparks; void *show; };
    static_assert(offsetof(Item, thing) == 0x24 - 0 && offsetof(Item, from) == 0x30 && offsetof(Item, is_begun) == 0x40 && offsetof(Item, shown) == 0x48 && sizeof(Item) == 0x58);
    void *const whole_show = self - WHOLE;
    const auto park = [](uint32_t which) { return in<int32_t>(called<void *>(0x440fd0), which); };
    const auto items = [self] { return in<Item *>(self, ITEMS); };
    const auto many = [self] { return in<int32_t>(self, MANY); };
    const auto number = [self](uint32_t which) -> float & { return in<float>(self, which); };
    const auto sound = [self](uint32_t which) { return in<void *>(in<void *>(self, which), SOUND); };
    const auto let_go_of = [&](uint32_t which) {
        tell(0x53dcc0, called<void *>(0x5435a0), in<void *>(self, which));
        in(self, which) = 0;
    };
    if (park(MODE) == IS_ELSEWHERE) return;
    uint8_t *const clock = times();
    const int32_t day = whole(kept(below(kept(((Exact)in<float>(clock, TIME_IS) - in<float>(clock, TIME_FROM)) * 0.0111111114f)))) / 4 % 8;
    const float hour = in<float>(times(), HOUR_IS);
    const int32_t speed = park(SPEED);
    if (speed == STOPS && in<int32_t>(self, SPEED_BEFORE) != speed && in(self, MUSIC) && self[IS_PLAYED]) tell(0x4767d0, sound(MUSIC), in(self, NOW));
    in<int32_t>(self, SPEED_BEFORE) = speed;
    if (!reference(self, EDITOR).its<EDITOR_KIND>()) {
        bool is_any = false;
        for (int32_t i = 0; i < many() && !is_any; i++) is_any = in(items()[i].what, 0xc) != 0;
        const auto is_its_day = [&] { return (in(self, DAYS) >> (day & 0x1f) & 1) != 0; };
        const float begins = number(HOUR);
        const Exact since = hour > begins ? (Exact)hour - 1.0f : (Exact)hour;
        const bool is_near = since + 0.01f > begins && is_its_day();
        if (!self[IS_SAID] && !self[IS_PLAYED] && is_near) {
            if (is_any) of(0x98d6f0, whole_show);
            self[IS_SAID] = 1;
        }
        const bool is_played = self[IS_PLAYED];
        if (is_played) self[IS_SAID] = 0;
        const Exact ends = (Exact)number(HOUR) + 0.5f;
        const bool is_hour = ends >= 1.0f ? hour > number(HOUR) || hour < ends - 1.0f : hour >= number(HOUR) && hour < ends;   // (half a day, maybe over midnight)
        if (self[IS_TOLD]) {
            if (!is_hour) self[IS_TOLD] = 0;
        } else if (!is_played && is_hour && is_its_day()) {
            if (is_any) {
                self[IS_PLAYED] = 1;
                of(0x9891e0, whole_show);
            }
            self[IS_TOLD] = 1;
        }
    }
    int32_t begun = -1;
    if (self[IS_PLAYED]) {
        const float now = kept((Exact)time[PASSED / 4] + number(NOW));
        number(NOW) = now;
        tell(0x993a50, whole_show, now);
    }
    for (int32_t i = 0; i < many(); i++) {
        items()[i].show = whole_show;
        Item &item = items()[i];
        const float now = number(NOW);
        const bool begins = self[IS_PLAYED] && !item.is_begun && item.from <= now;
        if (begins) of(0x988910, &item);
        if (item.trail) tell(0xadf440, item.trail, kept((Exact)now - item.from));
        if (begins) begun = i;
    }
    if (self[IS_PLAYED]) {
        enum : uint32_t { PLACE = 0x60, IS_SEEN = 0xc8, IS_STILL_SEEN = 0xb0 };
        if (begun >= 0)
            if (uint8_t *const shown = items()[begun].shown) {
                struct Seen : ShowHeard { Bits place; uint32_t unknown1c; float from; uint8_t is_loud, unknown25[2]; };
                static_assert(sizeof(Seen) == 0x28);
                const Bits place = in<Bits>(shown, PLACE);
                Seen *const seen = (Seen *)memory(0x30);
                if (seen) {
                    seen->show = whole_show, seen->what = IS_HEARD_AS, seen->unknown8 = 0, seen->table = 0xf7fc84;
                    seen->place = place;
                    seen->from = 70, seen->is_loud = 1, seen->unknown25[0] = seen->unknown25[1] = 0;
                }
                everyone_hears(seen);
            }
        if (number(NOW) >= number(LASTS)) {
            bool is_seen = false;
            for (int32_t i = 0; i < many() && !is_seen; i++) {
                const Item &item = items()[i];
                if (!in((void *)(uintptr_t)item.kind, 0xc)) continue;
                is_seen = (item.shown && item.shown[IS_SEEN]) || (item.trail && item.trail[IS_STILL_SEEN]) || (item.sparks && item.sparks[IS_STILL_SEEN]);
            }
            const auto editor = [self] { return reference(self, EDITOR).its<EDITOR_KIND>(); };
            if (!(editor() && !editor()[IS_KEPT_OPEN]) && !is_seen) {
                self[IS_PLAYED] = 0;
                in(self, NOW) = 0;
                for (int32_t i = 0; i < many(); i++) items()[i].is_begun = 0;
                if (in(self, MUSIC)) {
                    of(0x475ba0, sound(MUSIC));
                    tell(0x53b400, in<void *>(whole_show, MUSIC_OF_WHOLE), 4.0f, 0u);
                }
                ShowHeard *const over = (ShowHeard *)memory(sizeof(ShowHeard));
                if (over) *over = {0xf7fc90, IS_HEARD_AS, 0, whole_show};
                everyone_hears(over);
            }
        }
    }
    Place &middle = in<Place>(self, MIDDLE);
    in<Bits>(self, MIDDLE) = {0, 0, 0};
    int32_t placed = 0;
    for (int32_t i = 0; i < many(); i++) {
        Place its;
        if (!tell<uint8_t>(0x989440, &items()[i], &its)) continue;
        placed++;
        middle.x = kept((Exact)its.x + middle.x), middle.y = kept((Exact)its.y + middle.y), middle.z = kept((Exact)its.z + middle.z);
    }
    if (placed > 0) {
        const Exact each = 1.0f / (Exact)placed;
        middle.x = kept(each * middle.x), middle.y = kept(each * middle.y), middle.z = kept(each * middle.z);
    }
    if (in(self, MUSIC_BEFORE)) {
        if (of<Exact>(0x4756a0, sound(MUSIC_BEFORE)) <= number(BEFORE_LASTS)) {
            of(0x475ba0, sound(MUSIC_BEFORE));
            let_go_of(MUSIC_BEFORE);
        } else tell(0x4767d0, sound(MUSIC_BEFORE), in(self, BEFORE_LASTS));
    }
    if (!in(self, MUSIC)) return;
    if (self[IS_WAITING]) {
        const Exact waited = (Exact)time[PASSED / 4] + number(WAITED);
        number(WAITED) = kept(waited);
        if (waited > number(WAITS)) {
            number(WAITED) = 0;
            tell(0x4767d0, sound(MUSIC), in(self, NOW));
        }
    }
    in<Bits>(in<void *>(self, MUSIC), SOUND_AT) = in<Bits>(self, MIDDLE);
    enum : uint32_t { HAS_ENDED = 3 };
    if (of(0x53b3d0, in<void *>(self, MUSIC)) != HAS_ENDED) return;
    if (in(self, REPEATS) && self[IS_PLAYED] && number(NOW) < number(LASTS)) {
        of(0x9891e0, whole_show);
        return;
    }
    if (in(self, MUSIC)) of(0x475ba0, sound(MUSIC));
    let_go_of(MUSIC);
}

// ---- 0x73da00 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall litter_picked_up(uint8_t *self, float time) {   // the nearest looked for on one's path, gone to, and swept away
    g_repeats_zzzzzzza++;
    enum : uint32_t { LITTER = 0x1bc, LITTER_KIND = 0x1306bf8, ITS_PLACE = 0x50, IS_TAKEN = 0xa8, PLACE = 0x80, MOVE = 0xb8, MOVED_FOR = 0xbc, SPEED = 0x118, STEP = 0x194, GOES_TO = 0x198, WAITS = 0x1a4, LOOKS_FOR = 0x408, TALENT = 0x414, FROM = 0x4e0,
                      HAS_TO_GO = 0x518, WALK = 0x51c, PICKED = 0x528, PATH = 0x52c, SWEPT = 0x608, MOVES_LAST = 0xfc35d8 };
    enum Step : uint32_t { LOOKS = 6, IS_LOST = 7, TURNS_BACK = 8, IS_THERE = 9, SWEEPS = 10 };
    enum Move : uint32_t { REACHES = 0x149, SWEEP, RISES, WALKS = 0x14e, SPITS = 0x150, WALKS_TIRED = 0x158, STANDS = 0x14d, STANDS_TIRED = 0x157 };
    const float FAR_OFF = 100, AHEAD = 1.3f;
    uint8_t *const litter = part_of(self + LITTER + 4, LITTER_KIND);
    uint32_t &step = in(self, STEP), &move = in(self, MOVE);
    float &moved_for = in<float>(self, MOVED_FOR);
    const auto gives_up = [self] { of(0x73c310, self); };
    const auto of_walk = [self](uint32_t one, uint32_t other) -> uint32_t { const uint32_t how = in(self, WALK); return how == 1 ? one : how == 2 ? other : 0; };
    const auto gone = [self, time] { return tell<int32_t>(0x7c4970, self, time); };
    switch (step) {
    case LOOKS: {
        if (litter) {
            move = of_walk(WALKS, WALKS_TIRED);
            const int32_t how = gone();
            if (how == 1) gives_up();
            else if (how == 2) step = IS_THERE;
            return;
        }
        const Way way;
        const auto looked_for = [&] {
            if (!(self[LOOKS_FOR] & 1)) return false;
            const Bits here = in<Bits>(self, PLACE);
            uint8_t *const found = ((uint8_t * (__fastcall *)(const void *, uint32_t, float, uint32_t, const void *, uint32_t))0x79b9f0)(&here, in(self, FROM), FAR_OFF, 0x20, &way, in(self, PATH));
            if (!found) return false;
            const float x = in<float>(found, ITS_PLACE), z = in<float>(found, ITS_PLACE + 8);
            Cell cell;
            tell(0x8bcc90, grid_there(), x, z, &cell.x, &cell.z);
            uint8_t *const park = called<uint8_t *>(0x491140);
            const int32_t across = in<int32_t>(park, 0x64);
            const int32_t path = cell.x >= across || cell.z >= in<int32_t>(park, 0x68) ? -1 : in<int32_t *>(park, 0x6c)[(across * cell.z + cell.x) * 6];
            if (path != in<int32_t>(self, PATH)) return false;
            tell(0x7e5190, self + GOES_TO, &way);
            refers_to(self + LITTER, found);
            in(found, IS_TAKEN) = 1;
            const uint32_t walks = of_walk(WALKS, WALKS_TIRED);
            if (walks != move) move = walks, moved_for = 0;
            return true;
        };
        if (!looked_for()) gives_up();
        return;
    }
    case IS_LOST: return gives_up();
    case TURNS_BACK: {
        const int32_t how = gone();
        if (how <= 0 || how > 2) return;
        step = LOOKS;
        move = of_walk(WALKS, WALKS_TIRED);
        moved_for = 0;
        return;
    }
    case IS_THERE: {
        if (!litter) return gives_up();
        const Place &its = in<Place>(litter, ITS_PLACE), &here = in<Place>(self, PLACE);
        Place way = {kept((Exact)its.x - here.x), kept((Exact)its.y - here.y), 0};
        const Exact deep = (Exact)its.z - here.z, far_off = root((deep * deep + (Exact)way.y * way.y) + (Exact)way.x * way.x);
        if (far_off == 0) way.z = 1;
        else {
            const Exact by = 1.0f / far_off;
            way = {kept(by * way.x), kept(by * way.y), kept(by * deep)};
        }
        const float back = kept((Exact)way.z * AHEAD);
        const Place to = {kept(its.x - (Exact)way.x * AHEAD), kept(its.y - (Exact)way.y * AHEAD), kept((Exact)its.z - back)};
        if (tell<uint8_t>(0x7c2f40, self, &to, &way, kept((Exact)time * in<float>(self, SPEED)))) return;
        step = SWEEPS;
        static const float OFTEN[] = {0.5f, 0.25f, 0.1f, 0.05f};
        const uint32_t talent = in(self, TALENT);
        if (talent < 4) move = luck() < OFTEN[talent] ? SPITS : REACHES;
        moved_for = 0;
        break;
    }
    case SWEEPS:
        if (!litter && move != RISES) return gives_up();
        break;
    default: return;
    }
    if (!(moved_for > at<const float[]>(MOVES_LAST)[move])) return;
    switch (move) {
    case SPITS: move = REACHES; break;
    case REACHES:
        move = SWEEP;
        in(self, SWEPT) = 0;
        break;
    case SWEEP: {
        const int32_t swept = ++in<int32_t>(self, SWEPT);
        if ((in(self, TALENT) < 2 ? 2 : 1) > swept) break;
        move = RISES;
        in(self, SWEPT) = 0;
        forget(self + LITTER);
        refer(self + LITTER, called<uint8_t *>(0x805750));
        deleted(litter);
        in(self, PICKED)++;
        break;
    }
    case RISES:
        if (in<int32_t>(self, HAS_TO_GO) > 0) {
            tell(0x7cd220, self, 0u, 0u);
            in<float>(self, WAITS) = 1;
        } else step = LOOKS;
        move = of_walk(STANDS, STANDS_TIRED);
        break;
    }
    moved_for = 0;
}

// ---- 0xa9cca0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Segments { const int32_t *all; int32_t many; };
uint8_t *__thiscall choices_made(uint8_t *self, uint8_t *scope, Block *name, uint8_t *heard_by, const Row *const *things, const Segments *segments) {   // two in a row: what there is to have, then the kinds of a pool's parts
    g_repeats_zzzzzzza++;
    enum : uint32_t { OWN_SCOPE = 0x13cdfd4, LOOKS = 0x12f8084, LOOK = 0x2c, HEARS = 0xc, THINGS_KIND = 0x44, THINGS_NAME = 0xbc, HIGH_DIVE = 3, JACUZZI = 4, BY_ITS_SIZE = 6 };
    const float EACH = 50, HALF = 25, EDGE = 8;
    {
        int32_t *volatile copy;
        void *const title = titled::title_for(OWN_SCOPE, (int32_t **)name, &copy);
        uint8_t *const in_scope = titled::description_or_default(scope, OWN_SCOPE);
        if (!at(LOOKS))
            if (void *const room = memory(0x54)) tell(0x659770, room, 0u);
        tell(0x63b780, self, in_scope, title, in(at<void *>(LOOKS), LOOK));
        titled::title_done((int32_t **)name, &copy);
    }
    in(self, 0) = 0xf91eb8, in(self, 4) = 0xf91ea0;
    if (!scope) at<uint8_t *>(OWN_SCOPE)[4] = 1;
    ask(heard_by + HEARS, 0, 0u);
    int32_t made = -1;
    float widest = 0;
    const auto named = [self](const void *from, Text &to) { return tell<const Block *>(0x6a39d0, &to.block, from, self, at(OWN_SCOPE)); };
    const auto put_in = [&](uint8_t *choice) {
        const Exact top = EACH - (Exact)(made % 2) * EACH, left = (Exact)(made / 2) * EACH + HALF;
        const float tall = kept(high(choice));
        const Rect to = {kept(left), kept(top), kept(wide(choice) + left), kept((Exact)tall + top)};
        tell(0x6b1640, choice, (uint32_t)BY_ITS_SIZE, self, &to);
        if (in<float>(choice, X1) > widest) widest = in<float>(choice, X1);
    };
    for (const Row *row = *things; row && row->next; row = row->next) {
        uint8_t *const thing = part_of((uint8_t *)row->its + 4, DISPLAY);
        if (!thing || !of<uint8_t>(0x981700, thing + THINGS_KIND)) continue;
        made++;
        uint8_t *choice = nullptr;
        if (void *const room = memory(0x1a4)) {
            Text full;
            const Block *const its_name = named(thing + THINGS_NAME, full);
            choice = tell<uint8_t *>(0x837060, room, 0u, its_name, thing, 0u);
        }
        tell(0x8362d0, choice, heard_by + HEARS);
        put_in(choice);
    }
    for (int32_t i = 0; i < segments->many; i++) {
        Text kind(no_wide_text());
        const auto called_as = [&kind](const char *what) {
            let_go(kind.handed_over());
            kind.block = wide_text(what);
        };
        if (segments->all[i] == HIGH_DIVE) called_as("SegmentTypeHighDive");
        else if (segments->all[i] == JACUZZI) called_as("SegmentTypeJacuzzi");
        made++;
        uint8_t *choice = nullptr;
        if (void *const room = memory(0x160)) {
            Text full;
            const Block *const its_name = named(&kind, full);
            void *const hears = of<void *>(0xa85490, heard_by);
            choice = tell<uint8_t *>(0xa86820, room, 0u, its_name, segments->all[i], hears, heard_by + HEARS);
        }
        put_in(choice);
    }
    const float left = in<float>(self, X0), top = in<float>(self, Y0);
    put(self, left, top, ((Exact)left + widest) + EDGE, high(self) + top);
    return self;
}

// ---- 0x9592d0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
enum Device : uint32_t { SET_HOW = 0xa4, SHOWS_WITH = 0xac, PAINTS_WITH = 0xb0, IS_PLACED = 0xb4, AREA = 0xc0 };
void *device() { return at<void *>(SCREEN); }
void set_how(uint32_t which, uint32_t to) { ask(device(), SET_HOW, which, to); }
void effect_given(uint32_t which, const void *matrix) {   // (a matrix of the card's settings)
    enum : uint32_t { EFFECTS = 0x1103c58, MATRIX = 0x1c };
    tell(0x4377e0, in<void *>(at<void *>(EFFECTS), which), (uint32_t)MATRIX, matrix);
}
struct LightWay { uint32_t x, y, z; float deep; };
LightWay lit_along(const Exact &x, float y, const Exact &z) {   // (none when next to nothing)
    LightWay way = {};
    if (z > 0.001f) {
        const Exact by = 1.0f / z;
        const float its[3] = {kept(by * x), kept(by * y), kept(z * by)};
        memcpy(&way, its, sizeof(its));
    }
    return way;
}
template <class... S> void *paint_from(uint32_t maker, void *room, const S &...settings) {   // as many as it has, then nothing
    struct Settings { const void *each[16]; } all;
    const uint8_t nothing = 0;
    const void *const given[] = {&settings...};
    for (uint32_t i = 0; i < 16; i++) all.each[i] = i < sizeof...(S) ? given[i] : &nothing;
    return tell<void *>(maker, room, all);
}
struct WaterLook { uint32_t unknown0; void **pictures; int32_t many; void *shader; uint8_t is_old, unknown11[0xf]; Matrix turned; };
void __fastcall water_lit(int32_t many, WaterLook *own, uint8_t *look) {   // (by what it looks like, its own or with none)
    g_repeats_zzzzzzza++;
    enum : uint32_t { WATERS = 0x133a278, VIEW = 0x1400160, VIEW_IS_OLD = 0x1400304, VIEW_DEEP = 0x1400268, VIEW_FROM = 0x1400278, TURNED = 0x310, TURNED_TOO = 0x314, ANGLE = 0x14002f0, ASPECT = 0x14002f4, WAVES = 0x10f0c84, BIAS = 0x10f0c88, LIT = 0x133b42c };
    enum : uint32_t { LIGHT = 0x1103b6c, LIGHT_COLOUR = 0x1ac, LIGHT_PICTURE = 0x1bc, WITH_LOOK = 0xc4, WITHOUT = 0xc0 };
    const uint32_t DARK = 0xe5000000, SHINE = 0x3a607a;
    const int32_t which = many > 10 ? 10 : many;
    void *const card = device();
    uint32_t room[0x10];
    const auto waters = [] { return called<void *>(0x436770); };
    const auto mirrored = [&waters] {
        const uint32_t all = at(WATERS);
        waters();
        return tell<uint32_t>(0x940fb0, waters(), all);
    };
    if (!own) {
        made_known(called<void *>(0x40a090));
        Matrix small = UNMOVED;
        small[0] = small[5] = 0.35f;
        effect_given(TURNED, &small);
        if (!look) {
            const uint32_t dark = DARK, shine = SHINE, mirror = mirrored();
            void *const shader = in<void *>(waters(), WITHOUT);
            ask(card, PAINTS_WITH, shader, paint_from(0x959020, room, mirror, shine, dark));
            return;
        }
        Exact one, tangent = (Exact)at<float>(ANGLE) * 0.5f;
        __asm__("fptan" : "=t"(one), "=u"(tangent) : "0"(tangent));
        Matrix waves = {};
        waves[14] = at<float>(WAVES);
        waves[0] = kept(0.5f / tangent);
        waves[5] = kept((Exact)waves[0] * at<float>(ASPECT));
        waves[2] = kept((Exact)at<float>(WAVES) * 0.1f);
        waves[8] = waves[9] = 0.5f;
        effect_given(TURNED_TOO, &waves);
        effect_given(TURNED, &waves);
        const Matrix &view = *ask<const Matrix *>(card, IS_PLACED, 1u), &shape = *ask<const Matrix *>(card, IS_PLACED, 2u);
        const Exact aside = view[2], ahead = view[10];
        const auto level = [&view](uint32_t axis) { return ((Exact)view[12 + axis] + view[4 + axis]) * 0.0f; };
        const Exact x = kept((level(0) + ahead * view[8]) + aside * view[0]);
        const float y = kept((level(1) + aside * view[1]) + ahead * view[9]);
        const Exact z = (level(2) + aside * view[2]) + ahead * view[10];
        LightWay way = lit_along(x, y, z);
        const float from = shape[14], deep = shape[10];
        const uint32_t mirror = mirrored();
        way.deep = kept(-1.0f / (Exact)deep * from * 0.5f);
        const uint32_t dark = DARK, shine = SHINE, picture = of(0xbfc470, in<void *>(look, 4));
        void *const shader = in<void *>(waters(), WITH_LOOK);
        ask(card, PAINTS_WITH, shader, paint_from(0x958ec0, room, mirror, picture, shine, dark, way));
    } else {
        effect_given(TURNED_TOO, &own->turned);
        effect_given(TURNED, &own->turned);
        Matrix view;
        tell(0xcd78a0, &at(VIEW), &view);
        if (at<uint8_t>(VIEW_IS_OLD) & 1) of(0xcd75c0, &at(VIEW));
        const float deep = at<float>(VIEW_DEEP), from = at<float>(VIEW_FROM);
        const auto level = [&view](uint32_t row) { return ((Exact)view[12 + row] + view[4 + row]) * 0.0f; };
        const Exact x = (level(0) + (Exact)view[8] * view[10]) + (Exact)view[2] * view[0];
        const float y = kept((level(1) + (Exact)view[9] * view[10]) + (Exact)view[1] * view[2]);
        const Exact z = (((Exact)view[2] * view[2] + (Exact)view[10] * view[10]) + (Exact)view[14] * 0.0f) + (Exact)view[6] * 0.0f;
        LightWay way = lit_along(x, y, z);
        const float back = kept(-1.0f / (Exact)deep * from);
        uint8_t *const light = at<uint8_t *>(LIGHT);
        const uint32_t light_picture = in(light, LIGHT_PICTURE);
        if (which >= own->many) {
            tell(0x958a00, &own->pictures, which + 1);
            own->pictures[which] = nullptr;
            of(0x958b40, own);
        }
        struct { Bits colour; float strong; } shines = {in<Bits>(light, LIGHT_COLOUR), 0.975f};
        way.deep = kept((Exact)back * 0.5f);
        const uint32_t its_picture = of(0xbfc470, own->pictures[which]), picture = of(0xbfc470, in<void *>(look, 4));
        void *const paint = paint_from(0x959160, room, picture, its_picture, way, shines, light_picture);
        ask(card, SHOWS_WITH, own->shader, paint);
        own->is_old = 0;
    }
    if (at(LIT)) ask(card, SET_HOW, 5u, 2u);
    static const uint32_t ALL[][2] = {{0xb, 1}, {0xc, 1}, {0xd, 1}, {0xe, 1}, {0xf, 3}, {0x10, 1}, {0x11, 1}, {0x12, 0}};
    for (const auto &one : ALL) ask(card, SET_HOW, one[0], one[1]);
    ask(card, SET_HOW, 0x24u, at(BIAS));
}

// ---- 0x9723e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct CardSetting {   // a number a shader has by name: its kind, and where it is kept
    uint8_t *it;
    explicit CardSetting(const char *name) {
        const Text its_name(made_by(0xbcfb10, name));
        it = tell<uint8_t *>(0xbdf1a0, at<void *>(0x13d0e04), &its_name.block);
    }
    uint32_t size() const {
        const uint8_t kind = it[8], many = it[9];
        const uint32_t each = at(0x10f2ba8 + kind * 4);
        return !many ? each : many == 1 ? 0x10 : many > 0x7f ? (many - 0x7f) * each + 4 : 0;
    }
    void becomes(const uint32_t *value) const { memcpy(in<uint8_t *>(*(void **)it, 0x14) + in<uint16_t>(it, 0xa), value, size()); }
};
int32_t whole_part(Exact v) { return whole(kept(below(kept(v)))); }
void __thiscall sorted_and_drawn(uint8_t *self, float opacity) {   // lit as the sun does now, the farthest first
    g_repeats_zzzzzzza++;
    enum : uint32_t { ITEMS = 0, ROOM = 4, MANY = 8, OPACITY = 0xc, AHEAD = 0x10, LIT = 0x20, RED = 0x30, ALPHA = 0x3c, SKY = 0x40, LAND_TURN = 0x50, ORDER = 0x90, ORDER_ROOM = 0x94, EACH = 0xd0, FAR_OFF = 0xc4 };
    enum : uint32_t { LIGHT = 0x1103b6c, AMBIENT = 0x130, DIFFUSE = 0x140 };
    struct Colour { float red, green, blue; uint32_t alpha; };
    struct Ordered { int32_t which; uint32_t far_off; };
    in<float>(self, OPACITY) = opacity;
    in(self, SKY) = of(0x9fbf10, called<void *>(0x425920));
    const Matrix &view = *ask<const Matrix *>(device(), IS_PLACED, 1u);
    in<Bits>(self, AHEAD) = {view.all[2], view.all[6], view.all[10]};
    float sun[3];
    tell(0x4261f0, at<void *>(LIGHT), sun);
    const Exact height = (-(Exact)sun[2] + -sun[0]) * 0.0f + -sun[1], lit = height < 0 ? 0 : height;
    const uint8_t *const light = at<const uint8_t *>(LIGHT);
    Colour ambient = *(const Colour *)(light + AMBIENT), all = *(const Colour *)(light + DIFFUSE);
    const float red = kept(lit * all.red), green = kept(lit * all.green);
    all.blue = kept((Exact)all.blue * lit + ambient.blue);
    all.red = kept((Exact)ambient.red + red), all.green = kept((Exact)ambient.green + green);
    Colour &now = in<Colour>(self, LIT);
    now = *tell<const Colour *>(0x9fbd30, called<void *>(0x425920), &ambient, &all);
    float *const colours = &now.red;
    for (uint32_t i = 0; i < 3; i++)
        if (colours[i] > 1.0f) colours[i] = 1;
    for (uint32_t i = 0; i < 3; i++) in<int32_t>(self, RED + i * 4) = whole_part((Exact)colours[i] * 255.0f);
    in(self, ALPHA) = (uint32_t)whole_part((Exact)in<float>(self, OPACITY) * 255.0f) << 24;
    Matrix room;
    in<Matrix>(self, LAND_TURN) = *tell<const Matrix *>(0x8bdf80, grid_there(), &room);
    const int32_t most = in<int32_t>(self, ROOM);
    Ordered *&order = in<Ordered *>(self, ORDER);
    if (in<int32_t>(self, ORDER_ROOM) < most) {
        if (order) {
            freed(order);
            order = nullptr;
        }
        if (most) order = (Ordered *)room_for_many(most * sizeof(Ordered));
        in<int32_t>(self, ORDER_ROOM) = most;
    }
    for (int32_t i = 0; i < in<int32_t>(self, MANY); i++) order[i] = {i, in(in<uint8_t *>(self, ITEMS), i * EACH + FAR_OFF)};
    tell(0x971000, self, in<int32_t>(self, MANY));
    const CardSetting all_settings[] = {CardSetting("AlphaRefSI"), CardSetting("AlphaRefSILow"), CardSetting("AlphaRefBillboard")};
    static const uint32_t USUAL[] = {208, 100, 128};
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t faded[6] = {(uint32_t)whole((Exact)in<float>(self, OPACITY) * (float)USUAL[i])};
        all_settings[i].becomes(faded);
    }
    of(0x9722b0, self);
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t usual[6] = {USUAL[i]};
        all_settings[i].becomes(usual);
    }
    in(self, MANY) = 0;
}

// ---- 0x9e79e0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
void __thiscall sky_drawn(uint8_t *self, uint8_t *light, uint8_t is_mirrored) {   // the sun's and the moon's lights, a veil over them, the far hills of the land's kind
    g_repeats_zzzzzzza++;
    enum : uint32_t { LIGHT = 0x1103b6c, ITS_LIGHT = 0x110, AHEAD = 0x10, COLOUR = 0x20, SECOND = 0x30, VEIL = 0x70, VIEW = 0x1400160, VIEW_TURNED = 0xe0, VIEW_FAR = 0x18c, VEIL_IS_OVER = 0x1106dc1 };
    enum : uint32_t { TURNED = 0x3a0, HILLS = 0x1cc, HILLS_KIND = 0x404, SHOWS_HILLS = 0x10edb48, LAND_KIND = 0x1341868, PLAIN = 0x13004b0, PLAIN_HOW = 0x13d0e34, CORNERS = 4, FLAT = 0x202, DEPTH = 9, OF_VIEW_NOW = 2 };
    void *const card = device();
    uint8_t *const view = &at<uint8_t>(VIEW);
    uint16_t &view_is_old = in<uint16_t>(view, CAMERA_CHANGED);
    if (!light) light = at<uint8_t *>(LIGHT) + ITS_LIGHT;
    Matrix about = UNMOVED;
    float size = 1, far_before = 0;
    uint8_t had_more = 0;
    if (is_mirrored) size = 2;
    else {   // as far as the sky is
        had_more = view[CAMERA_HAS_MORE];
        if (had_more) {
            view[CAMERA_CHANGED] |= 3;
            view[CAMERA_HAS_MORE] = 0;
        }
        set_how(DEPTH, 0xf);
        view[CAMERA_CHANGED] |= 3;
        about.bits() = in<Bits>(view, CAMERA_PLACE);
        far_before = in<float>(view, VIEW_FAR);
        in<float>(view, VIEW_FAR) = kept((Exact)far_before * 10.0f);
        if (view[CAMERA_CHANGED] & 1) of(0xcd75c0, view);
        placed_as(card, OF_VIEW_NOW, view + VIEW_TURNED);
    }
    struct Colour { float red, green, blue; uint32_t alpha; };
    const Colour first = in<Colour>(light, COLOUR), second = in<Colour>(light, SECOND);
    const auto bright = [](const Colour &its) { return kept((((Exact)its.blue + its.green) + its.red) * 0.33333f); };
    const float first_bright = bright(first), second_bright = bright(second);
    const Place ahead = in<Place>(light, AHEAD);
    const uint8_t *const grid = grid_known();
    Matrix &turned = in<Matrix>(self, TURNED);
    turned = UNMOVED;
    const auto its = [grid](uint32_t which) { return in<float>((void *)grid, which); };
    turned[5] = kept((Exact)size * 4.0f);
    turned[0] = turned[10] = 4;
    turned[12] = kept((Exact)grid[ACROSS] * its(WIDE) * 0.5f + its(LEFT));
    turned[13] = 0;
    turned[14] = kept((Exact)grid[ALONG] * its(DEEP) * 0.5f + its(FRONT));
    const auto lights = [&] { tell(0x9e66b0, self, &about, first_bright, second_bright, light); };
    const auto stars = [&] { tell(0x9e6d60, self, &about, first_bright, 0.77f, light); };
    if (at<uint8_t>(VEIL_IS_OVER)) lights(), stars();
    else stars(), lights();
    if (at<uint8_t>(VEIL_IS_OVER)) {
        set_how(DEPTH, 8);
        ask(card, SHOWS_WITH, at(PLAIN), at(PLAIN_HOW));
        const uint32_t colour = (uint32_t)whole((1.0f - (Exact)in<float>(light, VEIL)) * 255.0f) << 24 | 0xffffff;
        void *const corners = card_vertices(CORNERS, FLAT);
        struct Corner { float x, y, z, w; uint32_t colour; };
        if (Corner *const to = card_opened<Corner>(corners, CORNERS)) {
            struct { int32_t x, y, wide, high; float unknown[2]; } area;
            ask(card, AREA, &area);
            const Exact left = (Exact)area.x - 0.5f, top = (Exact)area.y - 0.5f;
            const float x0 = kept(left), y0 = kept(top), x1 = kept(area.wide + left), y1 = kept(area.high + top), NEAR_BY = 0.01f;
            to[0] = {x0, y0, NEAR_BY, 1, colour}, to[1] = {x0, y1, NEAR_BY, 1, colour}, to[2] = {x1, y0, NEAR_BY, 1, colour}, to[3] = {x1, y1, NEAR_BY, 1, colour};
        }
        card_closed(corners);
        void *const veil = ((void *(__fastcall *)(uint32_t, void *, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))0xbe8fe0)(4, corners, 0, 0x40000000, 0, 0, 0, 0, 0, 0);
        ask(card, 0x44, veil);
        if (!--in<uint16_t>(veil, 4)) ask(veil, 4);
        card_dropped(corners);
        set_how(DEPTH, 7);
    }
    const Exact up = ((Exact)ahead.z + ahead.x) * 0.0f - (Exact)ahead.y * 1.0f;
    const Colour lit = {kept((Exact)second.red * up + first.red), kept((Exact)second.green * up + first.green), kept(up * second.blue + first.blue), ONE};
    tell(0x9fba50, called<void *>(0x425920), &lit);
    if (at(SHOWS_HILLS)) {
        static const struct { uint32_t one, other; float lower; } KINDS[] = {{0x1e8, 0x204, 10}, {0x220, 0x23c, 80}, {0x258, 0x274, 0}, {0x290, 0x2ac, 10}, {0x2c8, 0x2e4, 0}, {0x300, 0x31c, 0}, {0x338, 0x354, 30}, {0x370, 0x38c, 30}};
        void *const hills = tell<void *>(0xcec560, called<void *>(0xcec500), in(self, HILLS), 0u, 0x10f2fa0u);
        if (in(self, HILLS_KIND) != at(LAND_KIND)) in(self, HILLS_KIND) = at(LAND_KIND);
        const uint32_t kind = in(self, HILLS_KIND);
        if (kind < 8) {
            const auto &is = KINDS[kind];
            if (is.lower) turned[13] = kept((Exact)turned[13] - is.lower);
            tell(0xcf0c00, hills, &turned, 0u, in(self, is.one), 0u, 1.0f);
            tell(0xcf0c00, hills, &turned, 1u, in(self, is.other), 0u, 1.0f);
            if (is.lower) turned[13] = kept((Exact)turned[13] + is.lower);
        }
    }
    of(0x9fcaf0, called<void *>(0x425920));
    if (is_mirrored) return;
    view[CAMERA_CHANGED] |= 3;
    in<float>(view, VIEW_FAR) = far_before;
    if (had_more != view[CAMERA_HAS_MORE]) {
        view[CAMERA_HAS_MORE] = had_more;
        view_is_old |= 3;
    }
    if (view[CAMERA_CHANGED] & 1) of(0xcd75c0, view);
    placed_as(card, OF_VIEW_NOW, view + VIEW_TURNED);
}
}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x993fa0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xe6, 0xe9, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZA::ShowGoesOn", 0x993fa0, first_0x993fa0, (&show_goes_on), &g_repeats_zzzzzzza);
static const uint8_t first_0x73da00[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x13, 0xdc, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZA::LitterPickedUp", 0x73da00, first_0x73da00, (&litter_picked_up), &g_repeats_zzzzzzza);
static const uint8_t first_0xa9cca0[] = {0x6a, 0xff, 0x68, 0x35, 0x67, 0xe8, 0x00, 0x64, 0xa1, 0x00, 0x00, 0x00, 0x00, 0x50};
REWRITE("RepeatsZZZZZZZA::ChoicesMade", 0xa9cca0, first_0xa9cca0, (&choices_made), &g_repeats_zzzzzzza);
static const uint8_t first_0x9592d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xe4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZA::WaterLit", 0x9592d0, first_0x9592d0, (&water_lit), &g_repeats_zzzzzzza);
static const uint8_t first_0x9723e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xfa, 0xbf, 0xe6, 0x00, 0x64};
REWRITE("RepeatsZZZZZZZA::SortedAndDrawn", 0x9723e0, first_0x9723e0, (&sorted_and_drawn), &g_repeats_zzzzzzza);
static const uint8_t first_0x9e79e0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x81, 0xec, 0xd4, 0x00, 0x00, 0x00, 0x53, 0x56};
REWRITE("RepeatsZZZZZZZA::SkyDrawn", 0x9e79e0, first_0x9e79e0, (&sky_drawn), &g_repeats_zzzzzzza);
