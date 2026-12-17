// Unit 0x00CD89B0-0x00CD89BC (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010B98D8[];

extern "C" void* fn_00CD89B0() {
    return lbl_010B98D8;
}
