// Unit 0x00D10880-0x00D1088C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BC62C[];

extern "C" void* fn_00D10880() {
    return lbl_010BC62C;
}
