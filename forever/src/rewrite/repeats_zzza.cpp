// People made for the park, of five parts each: put together, numbered, named after their number and set down where a path begins.
#include "exact_math.h"
#include "interfaces.h"
#include "repeats.h"

namespace {

volatile long g_repeats_zzza;

enum { PARTS = 5 };
struct Point { float x, y, z; };
struct PathPoint { Point at; uint32_t unknown; };
struct Person {
    uint8_t unknown[0x50];
    float stands[4][4];
    uint8_t unknown_two[0x30];
    uint8_t turned_in[6];   // (how it is drawn)
    uint8_t unknown_three[0x3a];
    float off_x, off_y, off_z;   // from the middle of the path
    uint32_t unknown_four;
    float looks;   // which way
    uint8_t unknown_five[0xc];
    uint8_t kind, family;
    uint8_t unknown_six[2];
    struct Part { uint8_t reference[0x14]; } parts[PARTS];
    uint8_t unknown_seven[0x10];
    struct Path { PathPoint *points; uint32_t unknown; int16_t now; uint16_t unknown_two; } path;
    uint8_t unknown_eight[0x10];
    uint32_t came_at;
    uint8_t unknown_nine[0x320];
    float tastes[2];
    uint8_t unknown_ten[0x1c];
    uint32_t number;
};
static_assert(__builtin_offsetof(Person, turned_in) == 0xc0 && __builtin_offsetof(Person, off_x) == 0x100 && __builtin_offsetof(Person, kind) == 0x120);
static_assert(__builtin_offsetof(Person, parts) == 0x124 && __builtin_offsetof(Person, path) == 0x198 && __builtin_offsetof(Person, came_at) == 0x1b4);
static_assert(__builtin_offsetof(Person, tastes) == 0x4d8 && __builtin_offsetof(Person, number) == 0x4fc);

uint8_t *activated(uint8_t *object) {
    if (!(object[0x2c] & 1)) of(0x800860, object);
    return object;
}
const uint8_t *the_ground() {   // (made the first time)
    uint8_t *volatile &ground = *(uint8_t *volatile *)0x1311650;
    if (!ground) {
        if (void *const room = memory(0x98)) tell(0x8d63a0, room, 0u, 0u, 0u);
        activated(ground);
        tell(0x8d41b0, ground, 0x5au, 0x5au);
    }
    uint8_t *const it = ground;
    activated(it);
    return field<const uint8_t *>(it, 0x54);
}
void *path_in(const uint8_t *squares) {   // one of those in all of the park
    const uint32_t wide = squares[4], high = squares[5];
    uint8_t *volatile &paths = *(uint8_t *volatile *)0x130625c;
    if (!paths) {
        void *const room = memory(0xd0);
        uint8_t *const made = room ? tell<uint8_t *>(0x7232c0, room, 0u, 0u, 0u) : nullptr;
        paths = made;
        activated(made);
    }
    return tell<void *>(0x71ef40, paths, 0u, 0u, (uint32_t)(uint8_t)(wide - 1), (uint32_t)(uint8_t)(high - 1), 1u);
}
Exact chance() { return singleton<Exact>(0x475180); }

struct Made {   // what the kinds of person differ in
    uint32_t size, make, last_number;
    uint8_t kind, is_seen;
    float wide, off;   // how far from the middle of the path: this many times by chance, less this
};
Person *made(const Made &how, void *const *looks, int32_t family, void *path) {
    void *const room = memory(how.size);
    Person *const it = room ? tell<Person *>(how.make, room, 0u, 0u, 0u) : nullptr;
    for (int i = 0; i < PARTS; i++) {
        uint8_t *const reference = it->parts[i].reference;
        forget(reference);
        refer(reference, of<uint8_t *>(0x805700, looks[i]));
    }
    it->kind = how.kind, it->family = (uint8_t)family;
    void *time = at<void *>(0x1106c54);
    if (!time) time = singleton(0x444090);
    it->came_at = field(time, 0x48);
    int32_t &last = at<int32_t>(how.last_number);
    const int32_t before = last;
    last = before + 1;
    it->number = before;
    char letters[24];
    print(letters, (const char *)0xf42344, before + 1);
    {
        const Block number = wide_text(letters), first = wide_text((const char *)0xf31f48);
        Block name = {};
        joined(first, &name, number);
        tell(0x7cd6e0, it, name);
        let_go(first);
        let_go(number);
    }
    if (path) {
        uint32_t from[3];
        const Point *const start = tell<const Point *>(0x726930, path, from);
        tell(0x7e5110, &it->path, 1u);
        it->path.points[0].at = *start;
        it->path.now = 0;
    }
    it->off_x = kept(chance() * how.wide - how.off);
    it->off_z = kept(chance() * how.wide - how.off);
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) it->stands[r][c] = r == c;
    if (path) {
        const Point &on = it->path.points[it->path.now].at;
        it->stands[3][0] = kept((Exact)on.x + it->off_x), it->stands[3][1] = kept((Exact)it->off_y + on.y), it->stands[3][2] = kept((Exact)it->off_z + on.z);
    }
    it->looks = kept(chance() * 6.28318548f);
    it->turned_in[1] = 0, it->turned_in[2] = how.is_seen;
    it->turned_in[0] = (uint8_t)singleton<uint32_t>(0x4751e0) & 0xf;
    it->turned_in[3] = 0, it->turned_in[4] = how.is_seen, it->turned_in[5] = 0;
    it->tastes[1] = kept(chance() * 0.800000012f + 0.100000001f);
    it->tastes[0] = kept(chance() * 0.800000012f + 0.100000001f);
    activated((uint8_t *)it);
    return it;
}

// ---- 0x755bf0 ------------------------------------------------------------------------------------------------------------------------------------------------------------
struct Family { uint8_t unknown[0xc]; int32_t many; void **parts; };
struct Families {
    static int32_t next() {   // each in turn
        const int32_t many = **(const int32_t *const *)0x1306530, turn = at<int32_t>(0x1306504);
        at<int32_t>(0x1306504) = turn + 1;
        return turn % many;
    }
    static const Family *by(int32_t which) { return tell<const Family *>(0x7578c0, at<void *>(0x1306530), which); }
};
Person *__fastcall family_person(int32_t which) {   // (of any when there is no such family)
    g_repeats_zzza++;
    const uint8_t *const ground = the_ground();
    if (which < 0 || which >= *at<const int32_t *>(0x1306530)) which = Families::next();
    const Family *family = Families::by(which);
    while (!family) which = Families::next(), family = Families::by(which);
    if (!at(0x13070cc)) if (void *const room = memory(0x6c)) of(0x7be2f0, room);
    void *const all = at<void *>(0x13070cc);
    const auto look = [&](int32_t i) { return tell<void *>(0x7bbde0, all, i < family->many ? family->parts[i] : nullptr); };
    void *looks[PARTS];
    for (int i = 0; i < PARTS; i++) {
        looks[i] = look(i);
        if (!looks[i]) looks[i] = look(((const int32_t *)0xfc58b8)[i]);   // (another part's; the first one's is before them all)
        if (!looks[i]) return nullptr;
    }
    static const Made HOW = {0x540, 0x7557d0, 0x1306508, 7, 1, 1, 0.5f};
    return made(HOW, looks, which, path_in(ground));
}

// ---- 0x797d70 ------------------------------------------------------------------------------------------------------------------------------------------------------------
Person *__cdecl any_person() {
    g_repeats_zzza++;
    const uint8_t *const ground = the_ground();
    void *looks[PARTS];
    if (!((uint8_t(__fastcall *)(uint8_t, uint8_t, void **))0x7c2ff0)(4, 0, looks)) return nullptr;
    static const Made HOW = {0x530, 0x7977f0, 0x1306af8, 4, 0, 1.5f, 0.75f};
    return made(HOW, looks, 0, path_in(ground));
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x755bf0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xc2, 0xfe, 0xe4, 0x00, 0x64};
REWRITE("RepeatsZZZA::FamilyPerson", 0x755bf0, first_0x755bf0, (&family_person), &g_repeats_zzza);
static const uint8_t first_0x797d70[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x67, 0x4e, 0xe5, 0x00, 0x64};
REWRITE("RepeatsZZZA::AnyPerson", 0x797d70, first_0x797d70, (&any_person), &g_repeats_zzza);
