// Unit 0x00111E14-0x00111E20 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0111D0E8[];

extern "C" void* fn_00111E14() {
    return lbl_0111D0E8;
}
