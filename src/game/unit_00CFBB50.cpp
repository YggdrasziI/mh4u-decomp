// Unit 0x00CFBB50-0x00CFBB5C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0110B784[];

extern "C" void* fn_00CFBB50() {
    return lbl_0110B784;
}
