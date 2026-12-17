// Unit 0x00CFA848-0x00CFA854 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E6ECC[];

extern "C" void* fn_00CFA848() {
    return lbl_010E6ECC;
}
