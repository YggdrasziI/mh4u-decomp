// Unit 0x00D0FE60-0x00D0FE6C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BC114[];

extern "C" void* fn_00D0FE60() {
    return lbl_010BC114;
}
