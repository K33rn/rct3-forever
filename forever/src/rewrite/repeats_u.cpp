// More functions that are long in the game for saying the same thing again and again (see repeats_a.cpp): a ride's car set up from its
// model, bone by bone, and what every key does in a park.
#include "exact_math.h"
#include "in_place_call.h"
#include "repeats.h"
#include <stddef.h>

namespace {

volatile long g_repeats_u;

Block text_or_none(const char *from) { return from ? wide_text(from) : no_wide_text(); }
void said(const Block &message, const Block &title) { ((void(__fastcall *)(const Block *, const Block *))0x468450)(&message, &title); }

// ---- a ride's car ------------------------------------------------------------------------------------------------------------------
// The car's model is searched for the bones that say where its couplings, axles, wheels, cameras, tanks and seats are; each is kept by
// its number (negative when there is none), then measured along the way the car points. What a model may not do is said in a box.
struct Vec { float x, y, z; };
struct CarKind {   // what a car is made of, from the ride's file: the shapes of its parts, and its animations' numbers
    enum : uint32_t { BODY = 0xc, SWING = 0x14, OTHER_SWING = 0xd8, FRONT_AXLE = 0xc4, REAR_AXLE = 0xc8, WHEELS = 0xa4, TANK = 0x10c, BODY_DARK = 0x128, SWING_DARK = 0x12c, OTHER_SWING_DARK = 0x130, PERSON = 0x13c };
};
struct Car {
    enum : uint32_t {
        KIND = 0x414, MODEL = 0x418, SWUNG = 0x41c, BONES = 0x420, SWUNG_BONES = 0x424, ANIMATED = 0x42c, PLACE = 0x164, FLAGS = 0x39c, PARTS = 0x310, PART_COUNT = 0x314,
        WHEELS = 0x430, WHEEL_SIZE = 0x90, AXLES = 0x670, AXLE_SIZE = 0x50, FRONT = 0x710, REAR = 0x714, LINK = 0x718, LINKED_TO = 0x720, MID_CAMERA = 0x728, FRONT_CAMERA = 0x72c, REAR_CAMERA = 0x730,
        REAR_IS_OF_BODY = 0x734, NOSE_CAMERA = 0x738, NOSE_IS_OF_BODY = 0x73c, PIVOT = 0x740, HAS_REAR_AXLE = 0x744, FRONT_AT = 0x790, REAR_AT = 0x7a0, FRONT_AXLE_AT = 0x770, REAR_AXLE_AT = 0x780,
        SEATS = 0x7b0, SEATS_ALONG = 0x7b8, TANK_COUNT = 0x8c0, TANKS = 0x8c4, SPRUNG = 0x8ac
    };
    static const int32_t LINK_CAR = 5;
    uint8_t *self;
    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    uint8_t *train() const { return kept_part<0x12f537c>(self + 0x16c); }
    uint8_t *kind() const { return its<uint8_t *>(KIND); }
    uint8_t *part(int32_t i) const { return kept_part<0x12f515c>(its<uint8_t *>(PARTS) + i * 0x1c + 4); }
    bool is_person() const { return kind()[9] >= 3 && field(kind(), CarKind::PERSON); }
    bool is_dark() const { return field(train(), 0x290) != 0; }

    // a bone by its name
    int32_t bone(uint32_t of_what, const char *name) const {
        const Text its_name(wide_text(name));
        return ask<int32_t>(its<void *>(of_what), 0, &its_name.block);
    }
    int32_t needed_bone(uint32_t of_what, const Block &name) const { return tell<int32_t>(0x5117e0, self, its(of_what), &name); }
    int32_t needed_bone(uint32_t of_what, const char *name) const {
        const Text its_name(wide_text(name));
        return needed_bone(of_what, its_name.block);
    }
    const float *placed(void *bones, int32_t which, float (&room)[16]) const { return ask<const float *>(bones, 8, room, which) + 12; }
    Vec place_of(void *bones, int32_t which) const {
        float room[16];
        const float *const at = placed(bones, which, room);
        return {at[0], at[1], at[2]};
    }
    Vec place_of(uint32_t of_what, int32_t which) const { return place_of(its<void *>(of_what), which); }

    // the models: one for the body, and one for each axle and wheel that has a shape of its own
    void shown(uint32_t model) const {
        tell(0x560fe0, train(), its(model));
    }
    static void set_straight(float *m) {
        for (int32_t i = 0; i < 16; i++) m[i] = i % 5 ? 0 : 1;
    }
    void stands_straight(uint32_t model) const {
        float straight[16];
        set_straight(straight);
        tell(0x869400, its<void *>(model), straight);
        tell(0x868000, its<void *>(model), 0.1f);
    }
    void own_model(uint32_t to, const uint32_t &shape) const {
        void *const room = memory(0x190);
        uint32_t made = 0;
        if (room) {
            uint8_t *const theirs = train();
            made = tell(0x86d3a0, room, shape, 0x17u, 0u, 0u, 1u, 1u, inside(theirs, 0x310));
        }
        its(to) = made;
        shown(to);
        stands_straight(to);
    }
    // what is wrong with it
    void missing_bone(const char *what, const char *title) const {
        Text whole;
        {
            const Text name(text_or_none(field<const char *>(kind(), 0)));
            joined(what, &whole.block, name.block);
        }
        const Text its_title(wide_text(title));
        said(whole.block, its_title.block);
    }
    void not_of_a_link(const char *what) const {
        Text whole;
        {
            const Text start(wide_text(what));
            joined(start.block, &whole.block, field<const char *>(kind(), 0));
        }
        const Text title(wide_text("illegal ride car part"));
        said(whole.block, title.block);
    }
    void shape_checked(void *shape, const char *(*name_of)(int32_t), int32_t which, const char *not_of_link) const {   // (one with nothing to show at some distance)
        const int32_t distance = of<int32_t>(0xce21f0, shape);
        if (distance >= 0) {
            Text number;
            numbered(&number.block, distance);
            const Text name(text_or_none(name_of(which)));
            Text whole;
            {
                const Text start(wide_text("missing .shp/.shs for LOD "));
                Text with_number, on;
                joined(*joined(*joined(start.block, &with_number.block, number.block), &on.block, " on "), &whole.block, name.block);
            }
            Text title;
            {
                const Text start(wide_text("car "));
                joined(start.block, &title.block, field<const char *>(kind(), 0));
            }
            said(whole.block, title.block);
        }
        if (its<int32_t>(PLACE) == LINK_CAR) not_of_a_link(not_of_link);
    }
    void wrong_animations(const char *what) const {
        const Text name(text_or_none(field<const char *>(kind(), 0))), message(wide_text(what));
        said(message.block, name.block);
    }

    void body_made() const;
    void person_made() const;
    void parts_joined() const;
    void tanks_found() const;
    void links_found() const;
    void axles_made() const;
    void wheels_made() const;
    void sprung_wheels_found() const;
    int32_t seats_found() const;
    void measured(int32_t seats, float &front_link, float &rear_link) const;
    void animations_found() const;
    void animations_begun() const;
    void effects_found() const;
};
void Car::body_made() const {
    void *const room = memory(0x190);
    uint32_t made = 0;
    if (room) {
        uint8_t *const theirs = train();
        const uint32_t shape = field(kind(), is_dark() ? CarKind::BODY_DARK : CarKind::BODY), seen = its(0x188);
        made = tell(0x86d3a0, room, shape, 0x17u, 0u, 0u, 1u, (seen & ~0xffu) | (seen != 0), inside(theirs, 0x310));
    }
    its(MODEL) = made;
    shown(MODEL);
    const uint32_t model = its(MODEL);
    its(BONES) = model ? model + 8 : 0;
    tell(0x507950, self, model);
    stands_straight(MODEL);
}
void Car::person_made() const {
    singleton(0xbdadc0);
    singleton(0xbd9fa0);
    enum : uint32_t { PERSON = 0x404 };
    void *const room = memory(0xc0);
    its(PERSON) = room ? of(0xb82750, room) : 0;
    {
        Text name;
        const Block *const called = tell<const Block *>(0x510500, train(), &name.block);
        void *const shape = kind()[9] >= 3 ? field<void *>(kind(), CarKind::PERSON) : nullptr;
        tell(0xb84390, its<void *>(PERSON), field(shape, 0x18), 0u, called);
    }
    ask(its<void *>(PERSON), 0x18);
    uint8_t *const person = its<uint8_t *>(PERSON);
    its<uint8_t *>(BONES) = person;
    set_straight((float *)(person + 0x10));
    of(0xb83510, its<void *>(PERSON));
}
void Car::parts_joined() const {   // (those that swing below one another, each on the model of the one before)
    for (int32_t i = 0; i < its<int32_t>(PART_COUNT); i++) tell(0x506360, part(i), self);
    of(0x508330, self);
    for (int32_t i = 0; i < its<int32_t>(PART_COUNT); i++) {
        uint8_t *const one = part(i);
        if (!(one[0x2c] & 1)) of(0x800860, one);
        if (!part(i)[0x1c1]) continue;
        const uint32_t from = i ? field(part(i - 1), 0xf4) : its(MODEL);
        ask(part(i), 0x28, from);
    }
    if (its<int32_t>(PART_COUNT) > 0) {
        its<int32_t>(PIVOT) = bone(BONES, "Pivot");
        if (its<int32_t>(PIVOT) < 0) missing_bone("missing bone Pivot for car ", "Missing Pivot Bone");
    } else its<int32_t>(PIVOT) = -1;
    its(SWUNG_BONES) = its(BONES);
    const int32_t count = its<int32_t>(PART_COUNT);
    its(SWUNG) = 0;
    if (count > 0) its(SWUNG) = field(part(count - 1), 0xf4);
    if (!its(SWUNG)) its(SWUNG) = its(MODEL);
    if (its(SWUNG)) its(SWUNG_BONES) = its(SWUNG) + 8;
}
void Car::tanks_found() const {   // "Tank01" and so on: as many as there are, unless it is known how many
    struct Tank { uint32_t unknown[3]; int32_t bone; uint32_t holds; };
    static_assert(sizeof(Tank) == 0x14);
    struct TankName : Text {
        explicit TankName(int32_t n) {
            Text number;
            const Block *const its_number = numbered(&number.block, n);
            const Text start(wide_text("Tank"));
            Text zero;
            joined(*joined(start.block, &zero.block, n > 9 ? "" : "0"), &block, *its_number);
        }
    };
    const auto tank = [this](int32_t n) -> Tank & { return its<Tank *>(TANKS)[n - 1]; };
    const auto bone_of = [this](int32_t n) {
        const TankName name(n);
        return ask<int32_t>(its<void *>(SWUNG_BONES), 0, &name.block);
    };
    const auto room_for_tanks = [this](int32_t count) { tell(0x513490, self + TANKS, count); };
    int32_t &count = its<int32_t>(TANK_COUNT);
    if (count == -1) {
        int32_t n = 1;
        for (bool is_last = false; !is_last;) {
            const TankName name(n);
            const int32_t found = ask<int32_t>(its<void *>(SWUNG_BONES), 0, &name.block);
            if (found == -1) {
                is_last = true;
                continue;
            }
            if (n > its<int32_t>(TANKS + 4)) room_for_tanks(n + 3);
            tank(n).bone = found;
            tank(n).holds = kind()[9] <= 1 ? 0 : field(kind(), CarKind::TANK);
            n++;
        }
        count = n - 1;
        room_for_tanks(n - 1);
    } else
        for (int32_t n = 1; n <= count; n++) {
            const int32_t found = bone_of(n);
            tank(n).bone = found;
        }
}
void Car::links_found() const {   // (on what swings, or else on the body)
    const char *const NAMES[] = {"LinkFront", "LinkRear"};
    const auto look = [&](uint32_t bones, uint32_t end) {
        its<int32_t>(LINK + end * 4) = bone(bones, NAMES[end]);
        if (its<int32_t>(LINK + end * 4) >= 0) its(LINKED_TO + end * 4) = its(bones);
    };
    its<int32_t>(LINK) = its<int32_t>(LINK + 4) = -1;
    for (uint32_t end = 0; end < 2 && its(SWUNG_BONES); end++) look(SWUNG_BONES, end);
    for (uint32_t end = 0; end < 2; end++)
        if (its<int32_t>(LINK + end * 4) < 0) look(BONES, end);
}
void Car::axles_made() const {
    const uint32_t REAR_ONE = AXLES + AXLE_SIZE;
    its<int32_t>(AXLES) = bone(BONES, "AxleF");
    its<int32_t>(REAR_ONE) = bone(BONES, "AxleR");
    if (its<int32_t>(AXLES) < 0) its<int32_t>(AXLES) = bone(BONES, "AxelF");
    if (its<int32_t>(REAR_ONE) < 0) its<int32_t>(REAR_ONE) = bone(BONES, "AxelR");
    for (int32_t i = 0; i < 2; i++) {
        const uint32_t axle = AXLES + i * AXLE_SIZE, shape = field(kind(), i ? CarKind::REAR_AXLE : CarKind::FRONT_AXLE);
        if (!shape || its<int32_t>(axle) < 0) {
            its(axle + 4) = 0;
            continue;
        }
        shape_checked((void *)(uintptr_t)shape, [](int32_t which) { return which ? "AxleR" : "AxleF"; }, i, "Axles not allowed for link car: ");
        own_model(axle + 4, shape);
    }
}
void Car::wheels_made() const {
    enum : uint32_t { FOUND_IN = 4, OWN_MODEL = 8 };
    for (int32_t i = 0; i < 4; i++) {
        const uint32_t wheel = WHEELS + i * WHEEL_SIZE;
        its<int32_t>(wheel) = -1;
        its(wheel + OWN_MODEL) = its(wheel + FOUND_IN) = 0;
    }
    // by their names on each axle's own model (left or right, then with the end too), or else on the body
    const auto look = [this](uint32_t wheel, const char *name, uint32_t bones) { tell(0x510c50, self, wheel, name, bones); };
    const auto of_axle = [this](uint32_t wheel) {
        const uint32_t model = its(AXLES + wheel / 2 * AXLE_SIZE + 4);
        return model ? model + 8 : 0;
    };
    const char *const SIDES[] = {"WheelR", "WheelL", "WheelR", "WheelL"}, *const NAMES[] = {"WheelFR", "WheelFL", "WheelRR", "WheelRL"};
    for (uint32_t i = 0; i < 4; i++) look(i, SIDES[i], of_axle(i));
    for (uint32_t i = 0; i < 4; i++) look(i, NAMES[i], of_axle(i));
    for (uint32_t i = 0; i < 4; i++) look(i, NAMES[i], its(BONES));
    for (int32_t i = 0; i < 4; i++) {
        const uint32_t wheel = WHEELS + i * WHEEL_SIZE;
        const uint32_t &shape = field(kind(), CarKind::WHEELS + i * 8);
        if (!shape || its<int32_t>(wheel) < 0) {
            its(wheel + OWN_MODEL) = 0;
            continue;
        }
        shape_checked((void *)(uintptr_t)shape, [](int32_t which) { return of<const char *>(0xbbf9f0, (void *)which); }, i, "Seperate wheels not allowed for link car: ");
        own_model(wheel + OWN_MODEL, shape);
    }
    if (!its(AXLES + 4)) {
        if (its<int32_t>(WHEELS) < 0) missing_bone("missing bone WheelFR for car ", "missing bone");
        if (its<int32_t>(WHEELS + WHEEL_SIZE) < 0) missing_bone("missing bone WheelFL for car ", "missing bone");
    }
}
// The body's bones called "ik_wheel_1rt25" (or with l, b): a leg that steps with the wheel, so many hundredths.
void Car::sprung_wheels_found() const {
    struct Sprung { int32_t bone; float share, turned; uint8_t is_on; };
    const auto bones = [this] { return its<uint8_t *>(MODEL) + 8; };
    const int32_t count = ask<int32_t>(bones(), 0xc, 0u);
    for (int32_t i = 0; i < count; i++) {
        Text name;
        ask(bones(), 4, &name.block, i, 0u);
        const uint32_t DIGITS = 12;
        if (name.block->length <= DIGITS) continue;
        const auto letter = [&name](uint32_t at) -> uint16_t { return name.block->length > at ? name.block->wide[at] : 0; };
        const auto small_letter = [&letter](uint32_t at) { return ((int(__cdecl *)(uint32_t))0xdde005)(letter(at)); };
        uint32_t same = 0;
        while (same < 8 && small_letter(same) == "ik_wheel"[same]) same++;
        if (same < 8) continue;
        const int side = small_letter(10), end = small_letter(11);
        int32_t number = 0;
        for (uint32_t at = DIGITS; at < name.block->length; at++) {
            const int32_t digit = letter(at) - '0';
            if (digit < 0 || digit > 9) break;
            number = number * 10 + digit;
        }
        if (!(side == 'l' || side == 'r') || !(end == 't' || end == 'b') || !number) continue;
        int32_t &used = its<int32_t>(SPRUNG + 8);
        if (!tell<uint8_t>(0x867c80, its<void *>(MODEL), i, 0u, 0x50ed30u, used, self)) continue;
        if (used >= its<int32_t>(SPRUNG + 4)) tell(0x50c9f0, self + SPRUNG, its<int32_t>(SPRUNG + 4) + 4);
        Sprung &one = its<Sprung *>(SPRUNG)[used++];
        one.share = (float)((Exact)number * 0.01f);
        one.bone = i;
        const Exact chance = ((Exact(__cdecl *)())0x475180)();
        one.is_on = 0;
        one.turned = (float)(chance * 6.2831855f);
    }
}
int32_t Car::seats_found() const {   // "Peep01" and so on, on what swings
    struct SeatName : Text {
        explicit SeatName(int32_t i) {
            char name[0x20];
            print(name, i + 1 > 9 ? "Peep%d" : "Peep0%d", i + 1);
            block = wide_text(name);
        }
    };
    int32_t count = 0;
    for (;; count++) {
        const SeatName name(count);
        if (ask<int32_t>(its<void *>(SWUNG_BONES), 0, &name.block) == -1) break;
    }
    tell(0x417c20, self + SEATS, count);
    tell(0x423de0, self + SEATS_ALONG, count);
    for (int32_t i = 0; i < count; i++) {
        const SeatName name(i);
        int32_t *const to = its<int32_t *>(SEATS) + i;
        *to = needed_bone(SWUNG_BONES, name.block);
    }
    return count;
}
void Car::measured(int32_t seats, float &front_link, float &rear_link) const {
    const Vec &front = its<Vec>(FRONT_AT), &rear = its<Vec>(REAR_AT);
    its<Vec>(FRONT_AT) = place_of(BONES, its<int32_t>(FRONT));
    its<Vec>(REAR_AT) = place_of(BONES, its<int32_t>(REAR));
    // the way it points
    const Exact all_x = (Exact)front.x - rear.x, all_y = (Exact)front.y - rear.y, all_z = (Exact)front.z - rear.z;
    its<float>(0x190) = (float)root(all_x * all_x + all_y * all_y + all_z * all_z);
    Vec way = {kept(all_x), kept(all_y), 0};
    const Exact length = root((Exact)way.x * way.x + (Exact)way.y * way.y + all_z * all_z);
    if (length == 0) way.z = 1;
    else {
        const Exact by = 1.0f / length;
        way.x = kept(way.x * by), way.y = kept(way.y * by), way.z = kept(all_z * by);
    }
    const auto along = [&way](Exact x, Exact y, Exact z) { return (float)summed<201>(x * way.x, y * way.y, z * way.z); };
    const auto along_too = [&way](Exact x, Exact y, Exact z) { return (float)summed<210>(x * way.x, y * way.y, z * way.z); };   // (the same, added the other way)

    // the middle of an axle: between its wheels' bones, or its own bone moved by where the wheels are on its model
    const float HALF = 0.5f;
    const auto wheels_middle = [&](uint32_t shape) {
        Vec sum = {0, 0, 0};
        int32_t n = 0;
        for (uint32_t i = 0; i < 4; i++) {
            const uint32_t wheel = WHEELS + i * WHEEL_SIZE;
            const auto found_in = [&] { return its<void *>(wheel + 4); };
            if (!found_in() || !ask(found_in(), 0x10)) continue;
            if (field(ask<void *>(found_in(), 0x10), 0xc) != field(kind(), shape)) continue;
            const Vec at = place_of(found_in(), its<int32_t>(wheel));
            n++;
            sum = {kept((Exact)at.x + sum.x), kept((Exact)at.y + sum.y), kept((Exact)at.z + sum.z)};
        }
        if (n > 1) {
            const Exact by = 1.0f / (Exact)n;
            sum = {kept(by * sum.x), kept(by * sum.y), kept(by * sum.z)};
        }
        return sum;
    };
    const auto wheel_place = [&](uint32_t i) { return place_of(BONES, its<int32_t>(WHEELS + i * WHEEL_SIZE)); };
    Vec &front_axle = its<Vec>(FRONT_AXLE_AT), &rear_axle = its<Vec>(REAR_AXLE_AT);
    if (!its(AXLES + 4)) {
        const Vec left = wheel_place(1), right = wheel_place(0);
        front_axle = {(float)((Exact)kept((Exact)right.x + left.x) * HALF), (float)((Exact)kept((Exact)right.y + left.y) * HALF), (float)((Exact)kept((Exact)right.z + left.z) * HALF)};
    } else {
        const Vec middle = wheels_middle(CarKind::FRONT_AXLE), at = place_of(BONES, its<int32_t>(AXLES));
        front_axle = {(float)((Exact)at.x + middle.x), (float)((Exact)at.y + middle.y), (float)((Exact)at.z + middle.z)};
    }
    rear_axle = front_axle;
    const uint32_t REAR_ONE = AXLES + AXLE_SIZE;
    const bool has_rear = (its<int32_t>(WHEELS + 2 * WHEEL_SIZE) != -1 && its<int32_t>(WHEELS + 3 * WHEEL_SIZE) != -1) || its(REAR_ONE + 4);
    its<uint8_t>(HAS_REAR_AXLE) = has_rear;
    if (has_rear) {
        Exact x;
        float y, z;
        if (!its(REAR_ONE + 4)) {
            const Vec left = wheel_place(3), right = wheel_place(2);
            z = kept((Exact)kept((Exact)right.z + left.z) * HALF);
            y = kept(((Exact)right.y + left.y) * HALF);
            x = (Exact)kept((Exact)right.x + left.x) * HALF;
        } else {
            const Vec middle = wheels_middle(CarKind::REAR_AXLE), at = place_of(BONES, its<int32_t>(REAR_ONE));
            z = kept((Exact)at.z + middle.z), y = kept((Exact)at.y + middle.y), x = (Exact)at.x + middle.x;
        }
        its<float>(0x754) = along(x - front_axle.x, (Exact)y - front_axle.y, (Exact)z - front_axle.z);
        const float both_z = kept((Exact)z + rear_axle.z), both_y = kept((Exact)y + rear_axle.y), both_x = kept(x + rear_axle.x);
        rear_axle = {(float)((Exact)both_x * HALF), (float)((Exact)both_y * HALF), (float)((Exact)both_z * HALF)};   // (the middle of the two)
    }
    its<float>(0x748) = along(-(Exact)front.x, -(Exact)front.y, -(Exact)front.z);
    its<float>(0x74c) = along((Exact)front_axle.x - front.x, (Exact)front_axle.y - front.y, (Exact)front_axle.z - front.z);
    its<float>(0x750) = along((Exact)front_axle.x - rear.x, (Exact)front_axle.y - rear.y, (Exact)front_axle.z - rear.z);
    const auto behind_front = [&](const Vec &at) { return along((Exact)at.x - front.x, (Exact)at.y - front.y, kept((Exact)at.z - front.z)); };
    if (its<int32_t>(PIVOT) >= 0) its<float>(0x768) = behind_front(place_of(BONES, its<int32_t>(PIVOT)));
    for (int32_t i = 0; i < seats; i++) {
        const Vec at = place_of(SWUNG_BONES, its<int32_t *>(SEATS)[i]);
        its<float *>(SEATS_ALONG)[i] = behind_front(at);
    }

    // the cameras
    Vec first = {0, 0, 0};
    if (its<int32_t>(FRONT_CAMERA) >= 0) first = place_of(SWUNG_BONES, its<int32_t>(FRONT_CAMERA));
    float last_at[16];
    placed(its<void *>(its<uint8_t>(REAR_IS_OF_BODY) ? BONES : SWUNG_BONES), its<int32_t>(REAR_CAMERA), last_at);
    const Vec last = {last_at[12], last_at[13], last_at[14]};
    Vec nose = first;
    if (its<int32_t>(NOSE_CAMERA) != -1) nose = place_of(its<uint8_t>(NOSE_IS_OF_BODY) ? BONES : SWUNG_BONES, its<int32_t>(NOSE_CAMERA));
    Vec middle = {0, 0, 0};   // (with no such bone the game measures from what was left on the stack; nothing reads that)
    if (its<int32_t>(MID_CAMERA) != -1) middle = place_of(SWUNG_BONES, its<int32_t>(MID_CAMERA));
    const auto camera_along = [&](const Vec &at) { return along_too((Exact)at.x - front.x, (Exact)at.y - front.y, (Exact)at.z - front.z); };
    its<float>(0x758) = camera_along(first);
    its<float>(0x75c) = camera_along(last);
    its<float>(0x760) = camera_along(nose);
    its<float>(0x764) = camera_along(middle);

    // how far its couplings stand out
    front_link = rear_link = -1000;
    if (its<int32_t>(LINK) >= 0) {
        const Vec at = place_of(LINKED_TO, its<int32_t>(LINK));
        front_link = along_too((Exact)front.x - at.x, (Exact)front.y - at.y, kept((Exact)front.z - at.z));
    }
    if (its<int32_t>(LINK + 4) >= 0) {
        const Vec at = place_of(LINKED_TO + 4, its<int32_t>(LINK + 4));
        rear_link = along_too((Exact)at.x - rear.x, (Exact)at.y - rear.y, kept((Exact)at.z - rear.z));
    }
}
void Car::animations_found() const {
    const auto animations = [](void *shape) { return field<int32_t>(*field<void **>(shape, 0x18), 0x3c); };
    int32_t of_body = 0;
    bool of_swings = false;
    if (!is_person()) {
        of_body = animations(field<void *>(kind(), is_dark() ? CarKind::BODY_DARK : CarKind::BODY));
        const auto shape = [this](int32_t i) {
            const bool dark = is_dark();
            return field<void *>(kind(), i ? dark ? CarKind::OTHER_SWING_DARK : CarKind::OTHER_SWING : dark ? CarKind::SWING_DARK : CarKind::SWING);
        };
        for (int32_t i = 0; !of_swings; i++) {
            if (i >= (kind()[9] > 1 ? 2 : 1)) break;
            if (shape(i)) of_swings = animations(shape(i)) > 0;
        }
        if (of_body) its(FLAGS) |= 1;
    }
    if (of_swings) its(FLAGS) |= 2;
    its(ANIMATED) = its(of_swings ? SWUNG : MODEL);
    if (of_body && of_swings) wrong_animations("No support for bogie anims and swinging anims. Tell AS");

    // how many the kind has for each of what may move (each has its number, or a negative one)
    enum : uint32_t { ALL = 0x7c0, RESTRAINTS = 0x7c4, DOORS = 0x7c8, CARS_OWN = 0x7cc, SIDES = 0x7d0, CANOE = 0x7d4 };
    for (uint32_t which = CANOE; which >= RESTRAINTS; which -= 4) its(which) = 0;
    const auto counted = [this](uint32_t which, uint32_t from, uint32_t to) {
        for (uint32_t at = from; at <= to; at += 4)
            if (field<int32_t>(kind(), at) >= 0) its(which)++;
    };
    counted(CARS_OWN, 0x4c, 0x58);
    counted(RESTRAINTS, 0x5c, 0x64);
    counted(DOORS, 0x6c, 0x74);
    counted(SIDES, 0x7c, 0x84);
    counted(CANOE, 0x88, 0x98);
    its(ALL) = its(RESTRAINTS) + its(DOORS) + its(CARS_OWN) + its(SIDES) + its(CANOE);
    const auto all_or_none = [this](uint32_t which, uint32_t all, const char *or_else) {
        if (its(which) && its(which) != all) wrong_animations(or_else);
    };
    all_or_none(RESTRAINTS, 3, "Unexpected number of restraint anims. Should have 0 or 3.");
    all_or_none(DOORS, 3, "Unexpected number of door anims. Should have 0 or 3");
    all_or_none(SIDES, 3, "Unexpected number of left / right anims. Should have 0 or 3");
    all_or_none(CANOE, 5, "Unexpected number of canoe anims. Should have 0 or 5");
}
void Car::animations_begun() const {
    enum : uint32_t { RESTRAINT = 0x390, DOOR = 0x394, OTHER = 0x398, RESTRAINTS = 0x7c4, CANOE = 0x7d4 };
    const auto model = [this] { return its<void *>(ANIMATED); };
    if (!model()) return;
    const auto begun = [&](int32_t which) {
        tell(0x869890, model(), which, 1u);
        tell(0x860530, model(), self + 0x160);
    };
    tell(0x865580, model(), 0u, 0u);
    if (const int32_t which = its<int32_t>(RESTRAINT); which >= 0) {
        if (its(RESTRAINTS)) begun(which);
        else its<int32_t>(RESTRAINT) = -1;
    }
    if (const int32_t which = its<int32_t>(DOOR); which >= 0) begun(which);
    if (const int32_t which = its<int32_t>(OTHER); which >= 0) begun(which);
    else if (its(CANOE)) {
        tell(0x51de90, self, 1u);
        tell(0x50e980, self, 0xfu);
    }
}
void Car::effects_found() const {   // where water is thrown up, and what is left behind on it
    const auto found = [this](uint32_t to, const char *name, uint32_t most) { tell(0x510990, self, self + to, wide_text(name), most); };
    const auto any = [this](uint32_t high, uint32_t middle, uint32_t low) { return its<int32_t>(high + 4) > 0 || its(middle + 4) || its(low + 4); };
    enum : uint32_t { FORWARDS = 0x924, BACKWARDS = 0x940, EITHER_WAY = 0x941 };
    found(0x90c, "WaterSplashHigh", 6);
    found(0x914, "WaterSplashMed", 6);
    found(0x91c, "WaterSplashLow", 6);
    its<uint8_t>(FORWARDS) = any(0x90c, 0x914, 0x91c);
    found(0x928, "WaterSplashReverseHigh", 6);
    found(0x930, "WaterSplashReverseMed", 6);
    found(0x938, "WaterSplashReverseLow", 6);
    its<uint8_t>(BACKWARDS) = any(0x928, 0x930, 0x938);
    its<uint8_t>(EITHER_WAY) = its<uint8_t>(FORWARDS) || its<uint8_t>(BACKWARDS);
    found(0x944, "WakeHigh", 1);
    found(0x94c, "WakeMed", 1);
    found(0x954, "WakeLow", 1);
    found(0x964, "Ripple", 4);
}
void __fastcall car_bones_found(uint8_t *self) {
    g_repeats_u++;
    const Car car = {self};
    of(0x506320, self);
    uint32_t ours[5];   // (it is not let go meanwhile)
    in_place::reference_to(ours, self);
    if (uint8_t *const train = car.train(); !(train[0x2c] & 1)) of(0x800860, train);
    if (!has_object(&ours[1])) return (void)of(0x40f730, ours);
    enum : uint32_t { HELD_PART = 0x890 };
    car.its(Car::KIND) = tell(0xbcd1f0, field<void *>(car.train(), 0x29c), car.its(Car::PLACE));
    if (kept_part<0x12f515c>(self + HELD_PART + 4)) {   // (one held apart takes its place)
        tell(0x518650, self + Car::PARTS, 1u);
        tell(0x510780, car.its<void *>(Car::PARTS), self + HELD_PART);
        uint32_t none[7];
        tell(0x5127e0, none, 0u);
        tell(0x510780, self + HELD_PART, none);
        of(0x40f730, none);
    }
    of(0x519540, self);
    if (car.is_person()) car.person_made();
    else car.body_made();
    car.parts_joined();
    car.its<int32_t>(Car::FRONT) = car.needed_bone(Car::BONES, "CarFront");
    car.its<int32_t>(Car::REAR) = car.needed_bone(Car::BONES, "CarRear");
    car.its<int32_t>(Car::FRONT_CAMERA) = car.bone(Car::SWUNG_BONES, "CameraFront");
    car.its<int32_t>(Car::MID_CAMERA) = car.bone(Car::SWUNG_BONES, "BombCameraMid");
    car.its<int32_t>(Car::REAR_CAMERA) = car.bone(Car::SWUNG_BONES, "CameraRear");
    const bool rear_is_of_body = car.its<int32_t>(Car::REAR_CAMERA) == -1;
    if (rear_is_of_body) car.its<int32_t>(Car::REAR_CAMERA) = car.needed_bone(Car::BONES, "CameraRear");
    car.its<uint8_t>(Car::REAR_IS_OF_BODY) = rear_is_of_body;
    of(0x51dbd0, self);
    car.its<int32_t>(Car::NOSE_CAMERA) = car.bone(Car::BONES, "NoseCamera");
    const bool nose_is_of_body = car.its<int32_t>(Car::NOSE_CAMERA) != -1;
    if (!nose_is_of_body) car.its<int32_t>(Car::NOSE_CAMERA) = car.bone(Car::SWUNG_BONES, "NoseCamera");
    car.its<uint8_t>(Car::NOSE_IS_OF_BODY) = nose_is_of_body;
    car.tanks_found();
    car.links_found();
    car.axles_made();
    car.wheels_made();
    if (car.its(Car::MODEL)) car.sprung_wheels_found();
    if (const uint32_t model = car.its(Car::MODEL)) tell(0x581750, self + 0x8b8, model);
    const int32_t seats = car.seats_found();
    float front_link, rear_link;
    car.measured(seats, front_link, rear_link);
    void *const room = memory(0x10);
    car.its(0x428) = room ? tell(0x5189a0, room, field(car.train(), 0x29c) + 0x38) : 0;
    car.animations_found();
    car.animations_begun();
    for (uint32_t i = 0; i < 2; i++) tell(0x511d40, self, i, of(0x560f80, car.train()) + 0x3b4 + i * 0xc);

    struct { uint32_t unknown; float length; uint32_t seats; float to_axle, behind, front_link, rear_link; } sizes;
    sizes.unknown = 0;   // (left as it was in the game)
    sizes.length = car.its<float>(0x190);
    sizes.seats = car.its(Car::SEATS + 4);
    sizes.to_axle = car.its<float>(0x74c) > 0 ? car.its<float>(0x74c) : 0;
    const float out = -car.its<float>(0x754);
    sizes.behind = car.its<uint8_t>(Car::HAS_REAR_AXLE) && out > car.its<float>(0x190) ? (float)((Exact)out - car.its<float>(0x190)) : 0;
    sizes.front_link = front_link;
    sizes.rear_link = rear_link;
    tell(0xbbf9b0, car.kind(), &sizes);
    car.effects_found();
    const uint32_t flags = car.its(Car::FLAGS);
    car.its(0x96c) = car.its(0x970) = 0;
    car.its(Car::FLAGS) = flags & ~0x84u;
    of(0x40f730, ours);
}

// ---- the park's view, told what was pressed -----------------------------------------------------------------------------------------
// Every key that does something in a park is a command in the view, which says whether it was just pressed (or how far it is held). Each
// has its line here: what is switched, or what is told to whom, made first when there is none yet.
struct Area { float left, top, right, bottom; };
struct Point { float x, y; };
bool is_busy() { return at(0x12f841c) != 0; }
template <class T = uint32_t> void switched(uint32_t address) { at<T>(address) = !at<T>(address); }
uint8_t *the_camera() {
    uint8_t *const there = at<uint8_t *>(0x13429a8);
    return there ? there : singleton<uint8_t *>(0xa63450);
}
uint8_t *camera_view() {
    uint8_t *const camera = the_camera();
    uint8_t *const its_own = field<uint8_t *>(camera, 0x48);
    return its_own ? its_own : camera + 0x200;
}
uint8_t *the_game() { return singleton<uint8_t *>(0x440fd0); }
int32_t game_mode() { return field<int32_t>(the_game(), 0x70); }
void mode_begun(uint32_t mode) { tell(0x440bf0, the_game(), mode, 0u); }
bool is_allowed(uint32_t what) { return tell<uint8_t>(0x43ffb0, the_game(), what) != 0; }
void option_set(uint32_t which, bool on) { ((void(__fastcall *)(uint32_t, uint8_t))0x4797b0)(which, on); }
uint32_t option(uint32_t which) { return at(0x10edab8 + which * 8); }
uint8_t *got(uint32_t address, uint32_t maker) {
    uint8_t *const there = at<uint8_t *>(address);
    return there ? there : singleton<uint8_t *>(maker);
}
template <class... A> uint8_t *new_thing(uint32_t size, uint32_t make, A... a) {
    void *const room = memory(size);
    return room ? tell<uint8_t *>(make, room, a...) : nullptr;
}
void activated(uint8_t *object) {
    if (!(object[0x2c] & 1)) of(0x800860, object);
}
uint8_t *manager(uint32_t address, uint32_t size, uint32_t make) {   // (it makes itself known at `address`)
    if (!at(address)) {
        new_thing(size, make, 0u, 0u, 0u);
        activated(at<uint8_t *>(address));
    }
    return at<uint8_t *>(address);
}
uint8_t *water() { return manager(0x133a174, 0x3f0, 0x9288f0); }
uint8_t *water_surfaces() { return manager(0x133a270, 0x178, 0x947720); }
uint8_t *waterfalls() { return manager(0x133a1d8, 0x1b8, 0x92f800); }
uint8_t *night_lights() { return manager(0x1313c60, 0x88, 0x8dd190); }
uint8_t *water_flow() {
    if (!at(0x133a25c)) new_thing(0x38, 0x93c390, 0u);
    return at<uint8_t *>(0x133a25c);
}
uint8_t *effects() {
    if (!at(0x1306cd0)) new_thing(0xe4, 0x7b6180, 0u);
    return at<uint8_t *>(0x1306cd0);
}
uint8_t *fireworks() {
    uint8_t *&its = at<uint8_t *>(0x1341850);
    if (!its) its = new_thing(0xf0, 0x9e2070, 0u);
    return its;
}
uint8_t *ridden_from() {   // the ride camera's own part, that may be what is ridden now
    uint8_t *const all = at<uint8_t *>(0x12f4e4c);
    return all ? all + 4 : nullptr;
}
bool tutorial_runs() {
    uint8_t **const all = at<uint8_t **>(0x1342708);
    return all && *all && (*all)[0xa4];
}
Point pointer_place(uint8_t *pointer) {
    return {kept((Exact)field<float>(pointer, 0x7c) - field<float>(pointer, 0xd4)), kept((Exact)field<float>(pointer, 0x80) - field<float>(pointer, 0xd8))};
}

struct ParkView {
    enum : uint32_t { CAMERA_WAS = 0x649c, KEYS = 0x2a4, CODE_AT = 0x340, SMOOTH_ACROSS = 0x647c, SMOOTH_TURN = 0x6480, SMOOTH_ALONG = 0x6484, ZOOM = 0xbe8, ZOOM_WAS = 0x648c };
    uint8_t *self;
    float elapsed;
    bool are_keys_free, is_zoomed;
    float zoomed_by;
    template <class T = uint32_t> T &its(uint32_t at) const { return field<T>(self, at); }
    uint8_t *window() const { return self - 0xd4; }
    bool pressed(uint32_t command) const { return its(command) != 0; }
    bool command(uint32_t which) const { return pressed(which) && !is_busy(); }
    bool held(uint32_t command) const { return its<uint8_t>(command) != 0; }
    float amount(uint32_t command) const { return its<float>(command); }

    void camera_followed() const;
    void views_changed() const;
    void aids_switched() const;
    void ride_camera_told() const;
    void more_aids_switched() const;
    void things_opened() const;
    void sun_moved();
    void night_lights_told() const;
    void code_typed() const;
    void code_known() const;
    void camera_moved(uint8_t *camera);
    void pointed_at() const;
};
void ParkView::camera_followed() const {   // (those who look at what is under the pointer look again)
    struct Place { float x, y, z; };
    Place &was = its<Place>(CAMERA_WAS);
    const Place &now = field<Place>(camera_view(), 0x160);
    const Exact x = (Exact)now.x - was.x, y = (Exact)now.y - was.y, z = (Exact)now.z - was.z;
    if (!(root(x * x + y * y + z * z) > 0.01f)) return;
    const uint32_t *const from = &field(camera_view(), 0x160);
    for (uint32_t i = 0; i < 3; i++) its(CAMERA_WAS + i * 4) = from[i];
    const Point there = pointer_place(its<uint8_t *>(8));
    ((void(__fastcall *)(void *, uint8_t, Point))0x6af460)(window(), 1, there);
}
void ParkView::views_changed() const {
    if (pressed(0x1f00) && !tutorial_runs()) {   // (out of whatever it is)
        uint8_t *const ridden = at<uint8_t *>(0x12f503c);
        at<uint8_t>(0x10ec70d) = 1;
        const auto is_shown = [](uint32_t what) { return singleton<uint8_t>(what) != 0; };
        if (!ridden || !(is_shown(0x6245e0) || is_shown(0x624610))) {
            if (ridden) {
                if (void *const its_window = field<void *>(ridden, 0x18)) ask(its_window, 0, 1u);
                ask(ridden, 0x20);
            }
            const int32_t mode = game_mode();
            singleton(mode == 1 ? 0xa50330 : mode == 3 ? 0xa450d0 : 0x5f4000);
        }
    }
    if (command(0x34c8)) option_set(0x48, !option(0x48));
    if (singleton<uint8_t *>(0x40e730)[0x14]) at(0x1103c64) = 1;
}
void ParkView::aids_switched() const {
    const auto on_fireworks = [this](uint32_t which, uint32_t what, auto... a) {
        if (command(which)) tell(what, fireworks(), a...);
    };
    const auto on_water = [this](uint32_t which, uint32_t what) {
        if (command(which)) of(what, water());
    };
    const auto on_flow = [this](uint32_t which, uint32_t what) {
        if (command(which)) of(what, water_flow());
    };
    const auto water_switched = [this](uint32_t which, uint32_t flag) {
        if (command(which)) {
            uint8_t &its_flag = water()[flag];
            its_flag = !its_flag;
        }
    };
    if (pressed(0x1b28)) switched(0x1103c64);
    if (command(0x3424)) {   // a window in the corner, as large as it is
        uint8_t *const made = new_thing(0x174, 0x88aa10, 0u, 0u), *const over = at<uint8_t *>(0x12f83f0);
        const Area &size = field<Area>(made, 0x7c), &all = field<Area>(over, 0x7c);
        const Exact left = (Exact)kept((Exact)all.right - all.left) - ((Exact)size.right - size.left);
        const float top = kept(((Exact)all.bottom - all.top) - ((Exact)size.bottom - size.top));
        const Area area = {(float)left, top, (float)(((Exact)size.right - size.left) + left), (float)(((Exact)size.bottom - size.top) + top)};
        tell(0x6b1640, made, 6u, over, &area);
    }
    if (command(0x778)) {
        const int32_t mode = game_mode();
        if (mode == 1 || mode == 7) mode_begun(6);
        else if (mode == 6) mode_begun(7), mode_begun(0x17);
    }
    if (command(0x81c)) field(self - 0x40, 0) ^= 1 << 22;
    if (command(0x8c0)) of(0xa1f8e0, at<void *>(0x1342708));
    if (command(0x2048) && ++at<int32_t>(0x1103c80) >= 6) at(0x1103c80) = 0;
    if (command(0x20ec)) of(0x9ea5d0, got(0x1341930, 0x9ead70));
    if (command(0x26b0)) of(0x9ec740, at<void *>(0x1341c50));
    if (command(0x2754)) {
        if (game_mode() == 2) mode_begun(0x16);
        else {
            at<float>(0x10f1f0c) = 150;
            mode_begun(2);
        }
    }
    if (command(0x27f8) && game_mode() == 2) of(0x9ebc70, at<void *>(0x1341c50));
    if (command(0x289c)) {
        at<float>(0x10f1f0c) = 5;
        mode_begun(2);
        mode_begun(0x16);
    }
    if (command(0x4e8)) {
        if (uint8_t *const list = at<uint8_t *>(0x134292c)) of(0xa518f0, list + 0x14);
        if (void *const scenario = at<void *>(0x13428dc)) of(0xa44140, scenario);
    }
    if (command(0x5054) && got(0x1306194, 0x708520)) got(0x1306194, 0x708520)[0x1e4] = 1;
    on_fireworks(0x50f8, 0x9e3210);
    on_fireworks(0x519c, 0x9e0d50);
    on_fireworks(0x5240, 0x9e0d70, 1);
    on_fireworks(0x52e4, 0x9e0d70, -1);
    on_fireworks(0x5388, 0x9e3240, 1);
    on_fireworks(0x542c, 0x9e3240, -1);
    if (command(0x54d0)) switched(0x10f0c68);
    if (command(0x5574)) switched(0x133a26c);
    water_switched(0x5618, 0x315);
    on_water(0x56bc, 0x929ab0);
    water_switched(0x5760, 0x314);
    on_water(0x5804, 0x92d1e0);
    on_water(0x58a8, 0x929b20);
    water_switched(0x594c, 0x324);
    on_water(0x59f0, 0x624520);
    on_water(0x5a94, 0x624540);
    if (command(0x5b38)) *singleton<uint32_t *>(0x481560) ^= 1;
    on_flow(0x5bdc, 0x624560);
    on_flow(0x5c80, 0x93c9b0);
    on_flow(0x5d24, 0x624580);
    on_flow(0x5dc8, 0x93c200);
    on_flow(0x5e6c, 0x93c9e0);
    if (command(0x5f10)) {
        uint8_t *const settings = field<uint8_t *>(water_surfaces(), 0x154);
        settings[0x18] = !settings[0x18];
    }
    if (command(0x5fb4)) {   // (the one, then the other, then neither)
        uint8_t &one = at<uint8_t>(0x12f0164), &other = at<uint8_t>(0x1305e1c);
        if (one) one = 0, other = 1;
        else if (other) other = 0;
        else one = 1;
    }
    if (command(0x60fc)) of(0x9164f0, at<void *>(0x133a0f4));
    if (command(0x61a0)) {
        int32_t &which = field<int32_t>(at<void *>(0x133a0f4), 0x2c);
        if (++which >= 2) which = 0;
    }
}
void ParkView::ride_camera_told() const {
    if (command(0xc6c)) {
        void *const all = at<void *>(0x12f4e4c);
        if (at<uint8_t *>(0x12f503c) == ridden_from()) ask(ridden_from(), 0x18, 1u);
        else if (ask<int32_t>(all, 0x18) > 0) {
            if (void *const room = memory(0x2c8)) {
                uint8_t *const from = ridden_from();
                const Text name(wide_text("RideCamWindowArea"));
                Text full;
                const Block *const called = tell<const Block *>(0x6a39d0, &full.block, &name.block, window(), at(0x12f7190));
                tell(0x503f60, room, 0u, called, tell(0x4ccfb0, at<void *>(0x12f4e4c), 1u), from);
            }
        }
    }
    const auto ridden = [] { return at<void *>(0x12f503c); };
    if (ridden()) {
        if (pressed(0xfa0)) ask(ridden(), 0x24);
        else if (pressed(0xe58)) ask(ridden(), 0x34);
        if (pressed(0xefc)) ask(ridden(), 0x30);
        if (pressed(0xd10)) ask(ridden(), 0x2c);
        if (pressed(0xdb4)) ask(ridden(), 0x28);
        if (ridden() == ridden_from()) {
            const uint32_t ITS_OWN[][2] = {{0x1044, 0x50d0a0}, {0x10e8, 0x50d0c0}, {0x118c, 0x50d080}, {0x1230, 0x50d060}, {0x12d4, 0x50b240}, {0x1378, 0x50b260}, {0x141c, 0x50d0e0}};
            for (const auto &one : ITS_OWN)
                if (pressed(one[0])) singleton(one[1]);
        }
    }
    if (command(0x62e8)) of(0x6247f0, window());
}
void ParkView::more_aids_switched() const {
    const auto rides = [] { return at<void *>(0x12f4e4c); };
    const auto put = [](uint8_t *made, uint32_t how, void *over, const Area &area) { tell(0x6b1640, made, how, over, &area); };
    if (command(0x22d8)) {
        if (!at(0x12f5798)) new_thing(0x58, 0x61e450, 0u, 0u, 0u);
        activated(at<uint8_t *>(0x12f5798));
        of(0x61fc00, at<void *>(0x12f5798));
    }
    if (command(0x2234)) of(0x7b50d0, effects());
    if (held(0x2198) && !is_busy()) {
        of(0x781da0, (void *)0xb);
        if (!at(0x1306c68)) new_thing(0x58, 0x7a70a0, 0u, 0u, 0u);
        of(0x7a9a80, at<void *>(0x1306c68));
    }
    if (held(0x4b3c) && !is_busy()) {   // (money for the time it is held)
        const uint32_t had = field(the_park(), 0x58);
        const float so_long = kept((Exact)elapsed * 1000.0f);
        uint8_t *const park = the_park();
        field(park, 0x58) = whole(kept(below(so_long))) * 100 + had;
    }
    if (command(0x4bd8)) {
        uint8_t *const made = new_thing(0x160, 0x490e80, 0u, 0u);
        put(made, 6, at<void *>(0x12f83f0), {20, 100, 320, 400});
    }
    if (pressed(0x3c78)) {
        of(0x4cdc10, rides());
        of(0xb9c5f0, singleton(0x491140));
    }
    if (pressed(0x3d1c)) of(0x4cdcb0, rides());
    if (command(0x2568)) {   // the ground, all of it marked and drawn anew
        if (!at(0x1311650)) tell(0x8d41b0, manager(0x1311650, 0x98, 0x8d63a0), 0x5au, 0x5au);
        uint8_t *const ground = at<uint8_t *>(0x1311650);
        activated(ground);
        struct Square { uint8_t unknown[0x12], flags, more[5]; };
        uint8_t *const grid = field<uint8_t *>(ground, 0x54);
        const uint32_t width = grid[4], height = grid[5];
        for (uint32_t x = 0; x < width; x++)
            for (uint32_t y = 0; y < height; y++) field<Square *>(grid, 0x24)[y * grid[4] + x].flags |= 2;
        ask(grid, 0xc, 0u, 0u, (uint32_t)(uint8_t)(width - 1), (uint32_t)(uint8_t)(height - 1), 4u);
        tell(0x4944d0, got(0x12f468c, 0x494470), 0u, 0u, width, height);
    }
    if (pressed(0x40f4))
        for (int i = 0; i < 10; i++) singleton(0x79d3a0);
    if (pressed(0x4198)) singleton(0x79c010);
    if (command(0x3b30)) {
        void *const list = its<void *>(0x6478);
        switched<uint8_t>(0x12f5805);
        ask(list, at<uint8_t>(0x12f5805) ? 0xf8 : 0xfc);
    }
    if (pressed(0x58c)) {
        const struct { uint32_t table, object; int32_t which; } nothing = {0xf445b0, 0, -1};
        tell(0x7b5010, effects(), &nothing);
    }
    if (pressed(0x630)) {
        const uint32_t speed = field(got(0x1106c54, 0x444090), 0x48);
        field(got(0x1106c54, 0x444090), 0x54) = speed;
    }
    if (pressed(0x6d4)) {
        of(0x83fca0, singleton(0x841750));
        of(0x4cdbd0, rides());
        of(0xb9f4e0, singleton(0x491140));
    }
    if (pressed(0x3a0)) new_thing(0x18c, 0xaac350, 0u, 0u);
    if (pressed(0x444)) of(0x985050, singleton(0x4366e0));
    if (pressed(0x14c0)) at(0x12f552c)++;
    if (pressed(0x1564)) singleton(0x4e5910);
    if (pressed(0x16ac)) singleton(0x59a190);
    if (pressed(0x1608)) singleton(0x59a170);
    if (pressed(0x1750)) singleton(0x59a1b0);
    if (pressed(0x17f4)) at<int32_t>(0x13fe0f4) = (at<int32_t>(0x13fe0f4) + 1) % 4;
    if (command(0x193c)) of(0x9eb340, got(0x1341930, 0x9ead70));
    if (command(0x19e0)) at(0x13d316c) = at(0x13d316c) ? 0 : 0xffff;
    if (pressed(0x1a84)) {
        switched<uint8_t>(0x1103c60);
        at(0x10f2f78) = at<uint8_t>(0x1103c60);
    }
    if (pressed(0x3dc0)) switched<uint8_t>(0x1103c61);
    if (command(0x1bcc)) switched(0x1103c5c);
    if (pressed(0x1c70)) switched<uint8_t>(0x1306550);
    {
        enum : uint32_t { SPEED = 0x3c, SPEED_WAS = 0x40, STOPPED = 0x44 };
        uint8_t *const all = effects();
        uint32_t &speed = field(all, SPEED);
        if (pressed(0x1d14)) {
            field(all, SPEED_WAS) = speed;
            speed = speed == 2 ? 0 : 2;
        }
        if (pressed(0x1db8)) {
            if (speed == 1) of(0x7b5070, all);
            else {
                field(all, SPEED_WAS) = speed;
                speed = 1;
            }
        }
        if (pressed(0x1e5c)) field(all, STOPPED) = !field(all, STOPPED);
    }
    if (pressed(0x3f08)) switched<uint8_t>(0x1103c78);
}
void ParkView::things_opened() const {
    const auto put = [](uint8_t *made, uint32_t how, void *over, const Area &area) { tell(0x6b1640, made, how, over, &area); };
    const auto told = [this](uint32_t which, uint32_t what, uint32_t whom, auto... a) {
        if (command(which)) tell(what, singleton(whom), a...);
    };
    if (pressed(0x32dc) || command(0x3380)) {   // the list of effects, or that of fireworks
        switched<uint8_t>(0x12f5804);
        tell(0x9d0ac0, singleton(0x477680), (uint32_t)at<uint8_t>(0x12f5804));
        const auto list = [] { return field<uint8_t *>(at<void *>(0x1103c58), 0x34c); };
        Text name(wide_text("ParticleEffects"));
        if (pressed(0x3380)) {
            let_go(name.block);
            name.block = wide_text("Fireworks");
        }
        {
            uint8_t *const its_list = list();
            const Text title(name.shared());
            tell(0x9bfb70, field<void *>(its_list, 0x154), title.shared());
        }
        of(at<uint8_t>(0x12f5804) ? 0x6afc20 : 0x6b0990, list());
    }
    if (command(0x356c)) of(0x9401d0, water_surfaces());
    const uint32_t VIEWERS[] = {0x36b4, 0x3610};
    for (const uint32_t which : VIEWERS)
        if (command(which)) {
            uint8_t *const made = new_thing(0x120, 0xb80690, 0u, 0u);
            put(made, 4, window(), {0, 0, 700, 600});
        }
    told(0x39e8, 0x9fba30, 0x425920);
    told(0x3a8c, 0x9ff490, 0x425920);
    if (command(0x3bd4)) {
        float &reach = at<float>(0x10ef8b8);
        reach = reach > 1 ? 1 : 100;
    }
    if (command(0x3e64)) {
        const int32_t turn = ++at<int32_t>(0x12f5800) % 4;
        if (turn < 2) singleton(turn ? 0x9db100 : 0xa5b9f0);
    }
    if (command(0xa08)) activated(new_thing(0x140, 0xa189c0, 0u, 0u, 0u));
    if (command(0xaac)) {
        of(0xa0d670, at<void *>(0x13422c0));
        of(0xb6c320, at<void *>(0x13ceee8));
    }
    if (command(0xb50)) of(0xb6c360, at<void *>(0x13ceee8));
    if (command(0x964)) {   // balloons let go
        const float from[3] = {0, 5, 0};
        const int32_t count = singleton<int32_t>(0x4751e0) % 7 + 7;
        ((void(__fastcall *)(int32_t, const float *))0xa11f70)(count, from);
    }
    if (command(0x423c)) option_set(0x2e, !option(0x2e));
    if (command(0x42e0)) {
        switched<uint8_t>(0x12f57fc);
        tell(0x40c4e0, at<void *>(0x10ffa14), (uint32_t)at<uint8_t>(0x12f57fc));
    }
    told(0x4384, 0x83ff60, 0x841750);
    told(0x4428, 0x842710, 0x841750);
    for (uint32_t i = 0; i < 4; i++) told(0x44cc + i * 0xa4, 0x8424d0, 0x841750, i);
    if (command(0x475c)) of(0x9373c0, waterfalls());
    if (command(0x4800)) of(0x936f90, waterfalls());
    for (uint32_t i = 0; i < 2; i++)
        if (command(0x48a4 + i * 0xa4)) {
            uint8_t &flag = waterfalls()[0x1b0 + i];
            flag = !flag;
        }
    if (command(0x6244)) {
        uint32_t file[0xa0];
        tell(0xc0bed0, file, 0x100000u);
        tell(0xc161e0, file, "RCT3.dgf");
        tell(0xbe3820, at<void *>(0x13d0e04), file, 1u);
        of(0xc0fdb0, file);
    }
    if (command(0x638c)) switched<uint8_t>(0x1103ba0);
    if (pressed(0x6430) && at(0x1103b9c) && at(0x13ceee8)) of(0xb6cf00, at<void *>(0x13ceee8));
    told(0x4c7c, 0xa6c0e0, 0x477b20);
}
void ParkView::sun_moved() {   // (by the keys that else move the camera)
    const auto sun = [] { return at<void *>(0x13429b4); };
    if (!sun()) return;
    float across = held(0x4d28) ? -1 : 0;
    if (held(0x4dcc)) across += 1;
    tell(0xa637b0, sun(), across);
    float along = held(0x4e70) ? 1 : 0;
    if (held(0x4f14)) along -= 1;
    tell(0xa637c0, sun(), along);
    tell(0xa637d0, sun(), (uint32_t)held(0x4fb8));
    are_keys_free = false;
}
void ParkView::night_lights_told() const {
    enum : uint32_t { ALL_ON = 2, CHANGED = 4, LEFT_ALONE = 0x10, LIGHTS = 0x31 };
    enum : uint32_t { ON = 0, OFF = 1, AS_THE_SKY = 2 };
    uint32_t &flags = at(0x1313c64);
    if (pressed(0x49ec) || pressed(0x4a90)) {
        night_lights();
        flags |= CHANGED;
    }
    const bool on = held(0x49f4), off = !on && held(0x4a98);
    uint8_t *lights = night_lights();
    if (on || off) {
        if (!(flags & ALL_ON) || (option(LIGHTS) != 0) == off) {
            if (off) flags |= ALL_ON;
            option_set(LIGHTS, on);
            flags |= on ? ALL_ON | CHANGED : CHANGED;
            tell(0x8dd380, lights, on ? ON : OFF);
        }
        night_lights();
        flags &= ~LEFT_ALONE;
    } else if (!(flags & LEFT_ALONE)) {
        lights = night_lights();
        if (!(flags & ALL_ON) && !option(LIGHTS)) return;
        flags &= ~ALL_ON;
        option_set(LIGHTS, false);
        of(0x8dd710, lights);
        tell(0x8dd380, lights, AS_THE_SKY);
    }
}
void ParkView::code_known() const {   // the aids switched on, or off again, with a sound
    at(0x1103b9c) = 1 - at(0x1103b9c);
    its(CODE_AT) = 0;
    uint32_t sound;
    if (at(0x1103b9c)) {
        uint32_t found[16];
        sound = field(tell<void *>(0x5a3350, found, "CashTill01", 0x1303cfcu, 1u), 8);
        of(0xbd1880, found);
    } else sound = field(at<void *>(0x10eeecc), 8);
    if (!sound) return;
    uint8_t *const heard = new_thing(0x64, 0x47cee0, 0u, 2u, sound, 0u);
    {
        const Text name(wide_text("DebugAids"));
        text_shared(field<Block>(heard, 0x44), name.block);
    }
    enum : uint32_t { BEGUN = 0x10, MARKED = 0x11, SINGLE = 0x12, KEPT = 0x13 };
    heard[KEPT] = heard[BEGUN] = 1;
    if (!field(heard, 0x18)) heard[SINGLE] = 1;
    else if (!heard[MARKED]) {
        uint8_t *const settings = field<uint8_t *>(heard, 0xc);
        tell(0xce4770, settings, settings + 0x50);
        heard[MARKED] = 1;
        field(heard, 0x30) = 0;
    }
}
void ParkView::code_typed() const {   // what was typed, letter by letter, against the word that switches the aids on
    struct Keys { uint32_t unknown[4], typed[32]; int32_t from, to; };
    static_assert(offsetof(Keys, from) == 0x90);
    struct Code : Text {
        Code() { of(0x6248d0, &block); }
    };
    Keys &keys = its<Keys>(KEYS);
    uint32_t &so_far = its(CODE_AT);
    while (keys.from != keys.to) {
        const uint32_t key = keys.typed[keys.from++];
        if (keys.from >= 32) keys.from = 0;
        if (!key) break;
        const auto is_next = [&] {
            const Code code;
            return key == (so_far < code.block->length ? code.block->wide[so_far] : 0);
        };
        if (!is_next()) {
            so_far = 0;
            continue;
        }
        so_far++;
        const auto is_all = [&] {
            const Code code;
            return so_far >= code.block->length;
        };
        if (is_all()) code_known();
    }
}
void ParkView::camera_moved(uint8_t *camera) {
    enum : uint32_t { ACROSS = 0x3d0, ALONG = 0x3d4, PITCH = 0x3d8, HIGHER = 0x3dc, TURN = 0x3e0, NEARER = 0x3e4, HELD_BY = 0x3cc, KIND = 0x3b4, KINDS = 0x3b8, POINTS = 0x3c8 };
    const float NOTHING = 1e-4f;
    const auto size = [](float v) { return __builtin_fabsl((Exact)v); };
    zoomed_by = kept((Exact)its<float>(ZOOM) - its<float>(ZOOM_WAS));
    is_zoomed = false;
    const bool zooms = size(zoomed_by) > NOTHING;
    if (zooms) {
        its(ZOOM_WAS) = its(ZOOM);
        if (void *const ridden = at<void *>(0x12f503c)) tell(0x502070, ridden, zoomed_by);
        else is_zoomed = true;
    }
    if (!(field(self - 0x40, 0) >> 9 & 1)) {   // (the keys are for another window)
        uint8_t *const keys_for = at<uint8_t *>(0x12f56d4);
        if (!(keys_for && ((field(keys_for, 0x94) >> 9 & 1) || ask<uint8_t>(keys_for, 0x10c))) && !field(camera, HELD_BY)) return;
    }
    uint8_t *const all = the_camera();
    const auto kind = [all] { return field(all, KIND); };
    if (pressed(0x2420)) {
        const uint32_t NEXT[] = {1, 2, 3, 0};
        tell(0xa62eb0, all, NEXT[kind()]);
    }
    // how far each way: two keys for one, two for the other
    const auto between = [this](uint32_t more, uint32_t more_too, uint32_t less, uint32_t less_too) {
        return kept((((Exact)amount(more) + amount(more_too)) - amount(less)) - amount(less_too));
    };
    float across = between(0x2b28, 0x2a84, 0x293c, 0x29e0), turn = kept((Exact)amount(0x2e5c) - amount(0x2f00)), along = between(0x2c70, 0x2bcc, 0x2d14, 0x2db8);
    if (!are_keys_free) across = turn = along = 0;
    if (option(0x33) && *at<uint8_t *>(0x12f4618)) {   // the pointer at an edge of the window
        const float EDGE = 2;
        uint8_t *const pointer = its<uint8_t *>(8);
        const Exact x = (Exact)field<float>(pointer, 0x7c) - field<float>(pointer, 0xd4), y = (Exact)field<float>(pointer, 0x80) - field<float>(pointer, 0xd8);
        const Area &whole_view = field<Area>(self - 0x58, 0);
        const auto pushed = [&](float &way, Exact place, float from, float to) {
            if (place <= EDGE) way = kept((Exact)way - elapsed);
            else if (place >= ((Exact)to - from) - EDGE) way = kept((Exact)elapsed + way);
        };
        pushed(across, x, whole_view.left, whole_view.right);
        pushed(along, y, whole_view.top, whole_view.bottom);
        const uint32_t POINTERS[3][3] = {{0x10ec840, 0x10ec838, 0x10ec834}, {0x10ec844, 0, 0x10ec830}, {0x10ec848, 0x10ec83c, 0x10ec82c}};
        const auto side = [](float way) { return way > 0 ? 2 : way < 0 ? 0 : 1; };
        const uint32_t shown = POINTERS[side(across)][side(along)], looks = shown ? at(shown) : ~0u;
        if (looks != field(pointer, 0xe0)) {
            field(pointer, 0xe0) = looks;
            ask(its<void *>(8), 0x10);
        }
    }
    // a part of the way there at a time
    const float share = kept((Exact)elapsed * 1.8f), by = share > 1 ? 1 : share;
    const float rest = kept((Exact)1.0f - by);
    const auto smoothed = [&](uint32_t value, float to) {
        its<float>(value) = !(rest > 0) ? to : size(to) < NOTHING ? 0 : (float)((Exact)its<float>(value) * rest + (Exact)by * to);
    };
    smoothed(SMOOTH_ACROSS, across);
    smoothed(SMOOTH_TURN, turn);
    smoothed(SMOOTH_ALONG, along);
    const bool at_once = kind() == 1;
    field<float>(camera, ACROSS) = at_once ? across : its<float>(SMOOTH_ACROSS);
    field<float>(camera, ALONG) = at_once ? along : its<float>(SMOOTH_ALONG);
    field<float>(camera, TURN) = at_once ? turn : its<float>(SMOOTH_TURN);

    float pitch = kept((Exact)amount(0x3048) - amount(0x2fa4)), higher = kept((Exact)amount(0x30ec) - amount(0x3190));
    if (!are_keys_free) pitch = higher = 0;
    if (command(0x3fac) && kind() == 2) pitch = kept((Exact)pitch + 10);
    if (command(0x4050) && kind() == 2) pitch = kept((Exact)pitch - 10);
    field<float>(camera, PITCH) = (float)((Exact)pitch * -1.0f);
    field<float>(camera, HIGHER) = (float)((Exact)higher * 0.5f);
    if (is_zoomed) {
        const auto distance = [] { return singleton(0x8b0410); };
        if (field(distance(), 8)) tell(0x8b0470, distance(), zoomed_by);
        else field<float>(camera, NEARER) = zoomed_by;
    }
    const auto turned_about = [&](const Point &there) { ask(field<void *>(all, KINDS), 8, &there); };
    if (!field(camera, HELD_BY) && !kind() && (size(its<float>(SMOOTH_TURN)) > NOTHING || zooms || size(pitch) > NOTHING || size(higher) > NOTHING)) turned_about(pointer_place(its<uint8_t *>(8)));
    if (command(0x237c)) of(0xa62c90, all);
    if (!field(camera, HELD_BY) && pressed(0x24c4)) {
        const Point there = pointer_place(its<uint8_t *>(8));
        if (!kind()) turned_about(there);
        tell(0xa5f2c0, all + POINTS, 2u, &there, 0x6278b0u, window());
    }
    if (command(0x260c)) of(0x6afc20, field<void *>(at<void *>(0x1341cfc), 0x1c));
    if (its(0x65f4)) tell(0x6ae070, window(), self + 0x6614);
    else {
        const Text nothing(wide_text(""));
        tell(0x6ae070, window(), &nothing.block);
    }
}
void ParkView::pointed_at() const {   // rings on the water under the pointer, now and then
    float &left = at<float>(0x12f57f8);
    const Exact now = (Exact)left - elapsed;
    left = (float)now;
    if (!(now < 0)) return;
    left = 0.02f;
    const auto over = [] { return at<uint8_t *>(0x12f83f0); };
    const Point there = pointer_place(field<uint8_t *>(over(), 0xdc));
    uint8_t *const view = camera_view();
    const Area &all = field<Area>(over(), 0x7c);
    const Exact width = (Exact)all.right - all.left, height = (Exact)all.bottom - all.top;
    const float NO_END = 0x1.fffffep127f;
    float from[4], way[4], distance;
    from[3] = way[3] = NO_END;
    const auto across = [](float place, Exact size) { return (float)((((Exact)place + place) - size) / size); };   // (-1 to 1)
    tell(0xcd79c0, view, across(there.x, width), across(there.y, height), from, way);
    void *const pond = tell<void *>(0x944250, water_surfaces(), from, way, &distance);
    if (!pond) return;
    const float place[3] = {(float)((Exact)distance * way[0] + from[0]), (float)((Exact)distance * way[1] + from[1]), (float)((Exact)kept((Exact)distance * way[2]) + from[2])};
    const Exact chance = ((Exact(__cdecl *)())0x475180)();
    tell(0x90f6f0, pond, place, (float)(chance + chance + 1.0f), 1.0f);
}
void __fastcall commands_followed(uint8_t *self, void *, const float *elapsed) {
    g_repeats_u++;
    ParkView view = {self, 0, true, false, 0};
    const auto has_aids = [] { return at(0x1103b9c) != 0; };
    tell(0x6820f0, self, elapsed);
    view.elapsed = *elapsed;
    view.camera_followed();
    if (is_allowed(0x34) && !at<uint8_t>(0x1305c90)) {
        view.views_changed();
        if (has_aids()) view.aids_switched();
        if ((singleton<uint8_t *>(0x40ed50)[0x14] || has_aids()) && view.command(0x1898)) switched<uint8_t>(0x10ec70d);
    }
    if (is_allowed(0x35) && !at<uint8_t>(0x1305c90)) {
        the_camera();
        if (!tutorial_runs()) view.ride_camera_told();
        if (has_aids()) {
            view.more_aids_switched();
            view.things_opened();
            view.sun_moved();
        }
        view.night_lights_told();
        view.sun_moved();
        if (view.command(0x6058) && !at(0x12f503c)) {
            const int32_t before = field<int32_t>(the_game(), 0x74);
            if (before >= 0x14 && before <= 0x17) mode_begun(before == 0x17 ? 0x16 : 0x17);
        }
    }
    view.code_typed();
    tell(0xbd31f0, self + ParkView::KEYS, (uint32_t)!is_busy());
    uint8_t *const camera = the_camera();
    for (uint32_t at = 0x3d0; at <= 0x3e4; at += 4) field(camera, at) = 0;
    camera[0x40c] = self[0x3240];
    if (game_mode() != 1 && game_mode() != 2 && !is_busy()) view.camera_moved(camera);
    if (!is_allowed(0x2e)) view.pointed_at();
}

}   // namespace

// ---- where each is in the game ------------------------------------------------------------------------------------------
static const uint8_t first_0x51ee60[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0x2d, 0xaa, 0xe1, 0x00, 0x64};
REWRITE("RepeatsU::CarBonesFound", 0x51ee60, first_0x51ee60, (&car_bones_found), &g_repeats_u);
static const uint8_t first_0x6279d0[] = {0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0, 0x6a, 0xff, 0x68, 0xee, 0xe6, 0xe2, 0x00, 0x64};
REWRITE("RepeatsU::CommandsFollowed", 0x6279d0, first_0x6279d0, (&commands_followed), &g_repeats_u);
