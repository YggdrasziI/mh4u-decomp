// Unit 0x00CE548C-0x00CE5498 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010A02F0[];

extern "C" void* fn_00CE548C() {
    return lbl_010A02F0;
}
