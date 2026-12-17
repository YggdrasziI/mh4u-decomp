// Unit 0x00D023F4-0x00D02400 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B7E88[];

extern "C" void* fn_00D023F4() {
    return lbl_010B7E88;
}
