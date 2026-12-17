// Unit 0x00CF8410-0x00CF841C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BCE50[];

extern "C" void* fn_00CF8410() {
    return lbl_010BCE50;
}
