// Unit 0x00CDE798-0x00CDE7A4 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01115B94[];

extern "C" void* fn_00CDE798() {
    return lbl_01115B94;
}
