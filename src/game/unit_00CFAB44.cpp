// Unit 0x00CFAB44-0x00CFAB50 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E6E6C[];

extern "C" void* fn_00CFAB44() {
    return lbl_010E6E6C;
}
