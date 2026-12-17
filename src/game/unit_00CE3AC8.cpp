// Unit 0x00CE3AC8-0x00CE3AD4 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010A0290[];

extern "C" void* fn_00CE3AC8() {
    return lbl_010A0290;
}
