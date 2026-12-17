// Unit 0x00CD8EAC-0x00CD8EB8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B9998[];

extern "C" void* fn_00CD8EAC() {
    return lbl_010B9998;
}
