// Unit 0x00D0EE2C-0x00D0EE38 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BB5FC[];

extern "C" void* fn_00D0EE2C() {
    return lbl_010BB5FC;
}
