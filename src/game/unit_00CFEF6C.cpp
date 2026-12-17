// Unit 0x00CFEF6C-0x00CFEF78 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01119B0C[];

extern "C" void* fn_00CFEF6C() {
    return lbl_01119B0C;
}
