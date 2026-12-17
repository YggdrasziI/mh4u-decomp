// Unit 0x00CFCF98-0x00CFCFA4 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010822E0[];

extern "C" void* fn_00CFCF98() {
    return lbl_010822E0;
}
