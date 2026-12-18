// Unit 0x005E590C-0x005E5964 (.text): fn_005E590C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E590C-0x005E5964 (.text): fn_005E590C, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Returns 1 if id is one of 0x30F, 0x32C-0x331 or 0x6C6, else 0.
extern "C" int fn_005E590C(void* self, int id) {
    switch (id) {
    case 0x30F:
    case 0x32C:
    case 0x32D:
    case 0x32E:
    case 0x32F:
    case 0x330:
    case 0x331:
    case 0x6C6:
        return 1;
    }
    return 0;
}
