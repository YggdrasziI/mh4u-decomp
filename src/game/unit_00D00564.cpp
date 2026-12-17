// Unit 0x00D00564-0x00D00570 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_010BCF90[];

extern "C" void* fn_00D00564() {
    return lbl_010BCF90;
}
