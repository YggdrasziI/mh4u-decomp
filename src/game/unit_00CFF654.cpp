// Unit 0x00CFF654-0x00CFF660 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0111AB8C[];

extern "C" void* fn_00CFF654() {
    return lbl_0111AB8C;
}
