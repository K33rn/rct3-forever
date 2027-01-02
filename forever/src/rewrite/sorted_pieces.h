// Pieces kept in order by their groups, and a piece put in where it belongs (for the repeats_*.cpp files from repeats_zzzzzzzzzv.cpp on).
#pragma once
#include "whereabouts.h"

namespace {
// A piece put where it belongs among those kept in order, and its group among the groups: a group knows where its last one ends.
struct Kept {   // (one of those in order)
    uint8_t flags, unknown[3];
    uint32_t number, unknown_two, group;
    uint32_t rest[0x50];
};
static_assert(sizeof(Kept) == 0x150);
struct Group {
    uint32_t its;
    uint8_t is_apart, unknown[3];
    int32_t until;
};
struct InOrder {
    uint32_t unknown[4];
    uint8_t *places;   // (of each one by its number)
    Kept *all;
    int32_t many, room, plain_many;
    uint32_t unknown_two[3];
    float least[3];
    uint32_t unknown_three;
    float most[3];
    uint32_t unknown_four;
    Group *groups;
    int32_t groups_many, groups_room, plain_groups;
};
static_assert(__builtin_offsetof(InOrder, least) == 0x30 && __builtin_offsetof(InOrder, groups) == 0x50);
void inserted_in_order(InOrder *self, const Kept *piece, const Place *least, const Place *most) {
    enum : uint32_t { PLACE_OF = 0x88f9a0, GROUP_OF = 0x88fa10, COPIED = 0x88d160, BLANK = 0x88d140, MADE_EACH = 0x402b90, PLACES = 0x3b4, MORE = 0x20, MORE_GROUPS = 0x10 };
    enum : uint8_t { IS_APART = 1 };
    const auto copied = [](Kept *to, const Kept *from) { tell(COPIED, to, from); };
    const auto place = [self](uint32_t number) -> int32_t & { return in<int32_t *>(self->places, PLACES)[number]; };
    const int32_t at_place = tell<int32_t>(PLACE_OF, self, piece->group, (uint32_t)(piece->flags & IS_APART));
    const auto moved_up = [&](int32_t i, const Kept *from) {
        copied(&self->all[i], from);
        place(self->all[i].number) = i;
    };
    if (self->many >= self->room) {
        Kept *const old = self->all;
        const int32_t room = self->many + MORE;
        Kept *const all = (Kept *)room_for_many(room * sizeof(Kept));
        if (all) ((void(__stdcall *)(void *, uint32_t, int32_t, uint32_t))MADE_EACH)(all, sizeof(Kept), room, BLANK);
        self->all = all;
        for (int32_t i = 0; i < at_place; i++) copied(&self->all[i], &old[i]);
        for (int32_t i = at_place + 1; i <= self->many; i++) moved_up(i, &old[i - 1]);
        freed(old);
        self->room = room;
    } else
        for (int32_t i = self->many; i > at_place; i--) moved_up(i, &self->all[i - 1]);
    self->many++;
    for (uint32_t k = 0; k < 3; k++)
        if ((&least->x)[k] < self->least[k]) in(&self->least[k], 0) = in((void *)least, k * 4);
    for (uint32_t k = 0; k < 3; k++)
        if ((&most->x)[k] > self->most[k]) in(&self->most[k], 0) = in((void *)most, k * 4);
    place(piece->number) = at_place;
    Kept *const its = &self->all[at_place];
    copied(its, piece);
    if (!(its->flags & IS_APART)) self->plain_many++;

    int32_t group;
    if (tell<uint8_t>(GROUP_OF, self, piece->group, (uint32_t)(piece->flags & IS_APART), &group)) {
        for (int32_t i = group; i < self->groups_many; i++) self->groups[i].until++;
        return;
    }
    const auto later = [self](int32_t i, const Group &from) {
        self->groups[i] = from;
        self->groups[i].until++;
    };
    if (self->groups_many >= self->groups_room) {
        Group *const old = self->groups;
        const int32_t room = self->groups_many + MORE_GROUPS;
        self->groups = (Group *)room_for_many(room * sizeof(Group));
        for (int32_t i = 0; i < group; i++) self->groups[i] = old[i];
        for (int32_t i = group + 1; i <= self->groups_many; i++) later(i, old[i - 1]);
        freed(old);
        self->groups_room = room;
    } else
        for (int32_t i = self->groups_many; i > group; i--) later(i, self->groups[i - 1]);
    Group &new_one = self->groups[group];
    new_one.its = piece->group, new_one.is_apart = piece->flags & IS_APART, new_one.until = at_place + 1;
    self->groups_many++;
    if (!(its->flags & IS_APART)) self->plain_groups++;
}
}   // namespace
