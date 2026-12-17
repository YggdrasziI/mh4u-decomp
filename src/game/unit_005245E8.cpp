// Unit 0x005245E8-0x005245F4 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_011126F0[];

extern "C" void* fn_005245E8() {
    return lbl_011126F0;
}
