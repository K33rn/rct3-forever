// Folders of track looked through (repeats_o.cpp, repeats_p.cpp): which of a folder's folders to go into, and a file kept by its path
// from the game's own folder on.
#pragma once
#include "repeats.h"

namespace {

bool same_as(const Block &name, const char *other) {   // (both in bytes)
    const Text its(made_by(0xbcfb10, other));
    return !tell(0xbcf040, (void *)&name, &its.block);
}
bool same_but_for_case(const Block &a, const Block &b) {
    const uint8_t compared_by = 0;
    return !tell(0xcd5640, (void *)&compared_by, &a, &b);
}
bool is_folder_inside(Files &files) {   // (not the folder itself, or the one it is in)
    const FileName one(files);
    if (same_as(one.block, ".")) return false;
    const FileName again(files);
    return !same_as(again.block, "..");
}
Block *path_in(const Block &folder, Text &start, Block *to, const Block &name) { return joined(*joined(folder, &start.block, "\\"), to, name); }
Block own_folder() {
    const char *const its = singleton<const char *>(0xc03a80);
    return its ? wide_text(its) : no_wide_text();
}
// `path` from past `own`, found in it at `start`: known to `self` in bytes, then forgotten
void kept_from(uint8_t *self, const Block &path, uint32_t start, const Block &own) {
    Block &kept = field<Block>(self, 0x18);
    {
        Text rest;
        text_shared(kept, *part_of_text(path, &rest.block, start + own->length, -1));
    }
    {
        const Bytes name(kept);
        of(0xbdae70, self, &name.block);
    }
    let_go(kept);
    kept = wide_text("");
}
// a track of a player's own: its file kept without its ending
void unique_track_kept(uint8_t *self, const Block &folder, const Block &its_name) {
    const Text ending(wide_text(".unique.ovl"));
    const uint32_t length = its_name->length, its_end = ending.block->length;
    if (length < its_end + 1) return;
    Text end;
    part_of_text(its_name, &end.block, length - its_end, its_end);
    if (!same_but_for_case(end.block, ending.block)) return;
    Text stem, path;
    part_of_text(its_name, &stem.block, 0, its_name->length - ending.block->length);
    {
        Text start;
        path_in(folder, start, &path.block, stem.block);
    }
    Text own(own_folder());
    kept_from(self, path.block, tell(0xbd0960, &path.block, letters_of(own.block), 0u), own.block);
}

}   // namespace
