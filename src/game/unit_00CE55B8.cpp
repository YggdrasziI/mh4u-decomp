// Unit 0x00CE55B8-0x00CE55C4 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010A03D0[];

extern "C" void* fn_00CE55B8() {
    return lbl_010A03D0;
}
