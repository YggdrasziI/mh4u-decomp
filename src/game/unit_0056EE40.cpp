// Unit 0x0056EE40-0x0056EE4C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_0110D048[];

extern "C" void* fn_0056EE40() {
    return lbl_0110D048;
}
