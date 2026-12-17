// Unit 0x00D0C6F0-0x00D0C6FC (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E8590[];

extern "C" void* fn_00D0C6F0() {
    return lbl_010E8590;
}
