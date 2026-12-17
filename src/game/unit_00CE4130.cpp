// Unit 0x00CE4130-0x00CE413C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0110CB70[];

extern "C" void* fn_00CE4130() {
    return lbl_0110CB70;
}
