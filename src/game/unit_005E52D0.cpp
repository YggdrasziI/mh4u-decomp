// Unit 0x005E52D0-0x005E52D8 (.text): fn_005E52D0, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E52D0-0x005E52D8 (.text): fn_005E52D0, a tail call to fn_005E52D8 with a
// zero second argument, written from the original assembly (region batch, 2026-12-18).
// Names are not proven.

#include "types.h"

extern "C" void fn_005E52D8(void* self, int arg);

extern "C" void fn_005E52D0(void* self) {
    fn_005E52D8(self, 0);
}
