// Unit 0x00CFD808-0x00CFD814 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010825AC[];

extern "C" void* fn_00CFD808() {
    return lbl_010825AC;
}
