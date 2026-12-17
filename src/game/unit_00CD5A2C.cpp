// Unit 0x00CD5A2C-0x00CD5A38 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B5D08[];

extern "C" void* fn_00CD5A2C() {
    return lbl_010B5D08;
}
