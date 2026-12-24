// The game's streams: what is in its files, read. Shared by hand9k.cpp and after.
#pragma once
#include "window_layout.h"

namespace {
enum { kStreamSize = 0x34 };             // (of the game's streams, which know where they are)
enum { kFileStreamSize = 0x38 };         // (of what opening a file gives: one word more)
struct Stream {
    uint32_t words[kFileStreamSize / 4];  // (it may be a file's)
    Stream() { call<void>(0xbd9ad0, this); }
    explicit Stream(const void *as) { call<void, const void *>(0xbd9ba0, this, as); }
    // what is in a file, opened as the other stream is
    Stream(const Text &file, const Stream &as) {
        // the copy given is made where it is given, as it keeps its own address; it is the callee's to end
        __asm__ volatile(
            "subl $0x34, %%esp\n\t"
            "movl %%esp, %%ecx\n\t"
            "pushl %[as]\n\t"
            "movl $0xbd9c10, %%eax\n\t"
            "call *%%eax\n\t"
            "movl %[to], %%ecx\n\t"
            "movl %[file], %%edx\n\t"
            "movl $0xbd9f00, %%eax\n\t"
            "call *%%eax\n\t"
            :
            : [as] "S"(&as), [to] "D"(this), [file] "b"(&file)
            : "eax", "ecx", "edx", "memory", "cc");
    }
    Stream(const Stream &) = delete;
    ~Stream() { call<void>(0xbd99e0, this); }
};
struct InputStream {
    uint32_t words[kStreamSize / 4 + 1];
    InputStream() { call<void>(0xbdbd90, this); }
    InputStream(const InputStream &) = delete;
    ~InputStream() { call<void>(0xbd99e0, this); }
    const Stream &stream() const { return *(const Stream *)this; }
    void reads(const Stream &from, uint32_t which = 0) { call<void, const Stream *>(0xbd9d20, call<void *, uint32_t>(0xbdbe60, this, which), &from); }
};
// what is in a file named by its path (a narrow text), opened as the other stream is (0xBDAA50; the copy of the other is the callee's to end)
struct NamedFileStream {
    uint32_t words[kFileStreamSize / 4];
    NamedFileStream(const char *path, const Stream &as) {
        __asm__ volatile(
            "subl $0x34, %%esp\n\t"
            "movl %%esp, %%ecx\n\t"
            "pushl %[as]\n\t"
            "movl $0xbd9c10, %%eax\n\t"
            "call *%%eax\n\t"
            "movl %[to], %%ecx\n\t"
            "movl %[path], %%edx\n\t"
            "movl $0xbdaa50, %%eax\n\t"
            "call *%%eax\n\t"
            :
            : [as] "S"(&as), [to] "D"(this), [path] "b"(path)
            : "eax", "ecx", "edx", "memory", "cc");
    }
    NamedFileStream(const NamedFileStream &) = delete;
    ~NamedFileStream() { call<void>(0xbd99e0, this); }
    const Stream &stream() const { return *(const Stream *)this; }
};
// the game's files are used by one at a time
void hold_files() { ((void(__cdecl *)())0xbdadc0)(); }
void let_files_go() { ((void(__cdecl *)())0xbd9fa0)(); }
}   // namespace
