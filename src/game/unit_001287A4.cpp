// Unit 0x001287A4-0x001287B0 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01082CEC[];

extern "C" void* fn_001287A4() {
    return lbl_01082CEC;
}
