// Unit 0x00CEC990-0x00CEC99C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_011159B4[];

extern "C" void* fn_00CEC990() {
    return lbl_011159B4;
}
