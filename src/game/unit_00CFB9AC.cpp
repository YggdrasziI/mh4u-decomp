// Unit 0x00CFB9AC-0x00CFB9B8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E6D4C[];

extern "C" void* fn_00CFB9AC() {
    return lbl_010E6D4C;
}
