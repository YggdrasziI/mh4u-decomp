// Unit 0x005DEB84-0x005DEB90 (.text): fn_005DEB84, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Returns the word at offset 0x420 with its low four bits cleared.
extern "C" u32 fn_005DEB84(u8* self) {
    return *(u32*)(self + 0x420) & ~0xF;
}
