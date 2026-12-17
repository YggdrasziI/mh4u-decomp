// Unit 0x005DEB90-0x005DEBD8 (.text): fn_005DEB90, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// The pointer at this global is the allocator passed to fn_00BF8914.
extern void* lbl_010572CC;

// Reserves size bytes, writes the size reserved to *out and returns the start (0 if none).
extern "C" u8* fn_00BF8914(void* heap, u32 size, u32* out);

// Reserves a page-rounded block; [this+0x14] = start, [this+0x18] = end (or 0).
extern "C" void fn_005DEB90(u8* self, u32 size) {
    u32 got = ((size + 0xFFF) >> 12) << 12;
    u8* p = fn_00BF8914(lbl_010572CC, got, &got);
    *(u8**)(self + 0x14) = p;
    if (p != 0) {
        p += got;
    }
    *(u8**)(self + 0x18) = p;
}
