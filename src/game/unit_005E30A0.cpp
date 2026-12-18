// Unit 0x005E30A0-0x005E30AC (.text): fn_005E30A0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E30A0-0x005E30AC (.text): fn_005E30A0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Returns the word at 0x41C with its low four bits cleared.
extern "C" u32 fn_005E30A0(u8* self) {
    return *(u32*)(self + 0x41C) & ~0xFu;
}
