// Unit 0x00CE411C-0x00CE4128 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B9F48[];

extern "C" void* fn_00CE411C() {
    return lbl_010B9F48;
}
