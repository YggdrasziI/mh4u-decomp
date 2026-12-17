// Unit 0x00D01A90-0x00D01A9C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B71B8[];

extern "C" void* fn_00D01A90() {
    return lbl_010B71B8;
}
