// Unit 0x005DEB74-0x005DEB84 (.text): fn_005DEB74, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Returns the word at 0x420 aligned down to 16 bytes, plus 0x80.
extern "C" u8* fn_005DEB74(u8* self) {
    return (u8*)(*(u32*)(self + 0x420) & ~0xF) + 0x80;
}
