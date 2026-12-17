// Unit 0x00CE078C-0x00CE0798 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01119B8C[];

extern "C" void* fn_00CE078C() {
    return lbl_01119B8C;
}
