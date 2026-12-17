// Unit 0x00D08050-0x00D0805C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0110C0D8[];

extern "C" void* fn_00D08050() {
    return lbl_0110C0D8;
}
