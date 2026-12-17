// Unit 0x00CD101C-0x00CD1028 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0110CD70[];

extern "C" void* fn_00CD101C() {
    return lbl_0110CD70;
}
