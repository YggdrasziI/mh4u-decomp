// Unit 0x00CFE770-0x00CFE77C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01115874[];

extern "C" void* fn_00CFE770() {
    return lbl_01115874;
}
