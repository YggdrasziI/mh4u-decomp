// Unit 0x00D100AC-0x00D100B8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BC1D0[];

extern "C" void* fn_00D100AC() {
    return lbl_010BC1D0;
}
