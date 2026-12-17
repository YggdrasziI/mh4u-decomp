// Unit 0x00CF33E4-0x00CF33F0 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_00E4DEB0[];

extern "C" void* fn_00CF33E4() {
    return lbl_00E4DEB0;
}
