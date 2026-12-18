// Unit 0x005DEAF0-0x005DEB74 (.text): fn_005DEAF0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Takes an array of 8-byte elements, its count and a third word; returns an array pointer.
extern "C" void* fn_005E29DC(void* data, s32 count, u32 arg2);
// Copies arg2 bytes from src to dst.
extern "C" void __aeabi_memcpy4(void* dst, void* src, u32 size);

struct UnkEntry {
    u8 unk00[0x8];
    void* data;
    s32 count;
};

extern "C" s32 fn_005DEAF0(u8* self) {
    u32 i;
    for (i = 0; i < *(u32*)(self + 0x6AEC); i++) {
        UnkEntry* e = ((UnkEntry**)(self + 0x66EC))[i];
        void* r = fn_005E29DC(e->data, e->count, *(u32*)(self + 0x44));
        if (e->data != r) {
            __aeabi_memcpy4(e->data, r, e->count << 3);
        }
    }
    *(void**)(self + 0x34) = fn_005E29DC(*(void**)(self + 0x34), *(s32*)(self + 0x38), *(u32*)(self + 0x44));
    return *(s32*)(self + 0x38);
}
