// Unit 0x00CE2EB0-0x00CE2EBC (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010E8350[];

extern "C" void* fn_00CE2EB0() {
    return lbl_010E8350;
}
