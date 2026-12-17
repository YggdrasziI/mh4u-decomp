// Unit 0x00CD6F50-0x00CD6F5C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01115E18[];

extern "C" void* fn_00CD6F50() {
    return lbl_01115E18;
}
