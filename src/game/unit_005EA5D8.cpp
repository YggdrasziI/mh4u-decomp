// Unit 0x005EA5D8-0x005EA5F8 (.text): fn_005EA5D8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005EA5D8-0x005EA5F8 (.text): fn_005EA5D8, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

// Maps an index below 0xA8 through an optional u8 table; 0xFFFF when out of range.
extern "C" u16 fn_005EA5D8(int index, const u8* table) {
    if (index >= 0xA8) {
        return 0xFFFF;
    }
    if (table != 0) {
        return table[index];
    }
    return index;
}
