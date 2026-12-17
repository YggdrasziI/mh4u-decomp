// Unit 0x00CFABA8-0x00CFABB4 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E6F2C[];

extern "C" void* fn_00CFABA8() {
    return lbl_010E6F2C;
}
