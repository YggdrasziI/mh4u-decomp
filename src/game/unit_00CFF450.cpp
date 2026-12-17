// Unit 0x00CFF450-0x00CFF45C (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_011199A4[];

extern "C" void* fn_00CFF450() {
    return lbl_011199A4;
}
