// Unit 0x00CFF984-0x00CFF990 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0111ABAC[];

extern "C" void* fn_00CFF984() {
    return lbl_0111ABAC;
}
