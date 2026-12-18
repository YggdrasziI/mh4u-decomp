// Unit 0x005E64B0-0x005E64C0 (.text): fn_005E64B0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E64B0-0x005E64C0 (.text): fn_005E64B0, a leaf function, written from the
// original assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// A 0x38-byte .bss table of words, indexed by id.
extern u32 lbl_0108A1B4[];

// Returns the word of id in lbl_0108A1B4 (self is unused).
extern "C" u32 fn_005E64B0(void* self, int id) {
    return lbl_0108A1B4[id];
}
