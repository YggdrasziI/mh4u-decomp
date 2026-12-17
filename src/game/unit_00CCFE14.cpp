// Unit 0x00CCFE14-0x00CCFE20 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01115FB8[];

extern "C" void* fn_00CCFE14() {
    return lbl_01115FB8;
}
