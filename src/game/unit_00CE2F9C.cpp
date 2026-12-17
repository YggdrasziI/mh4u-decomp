// Unit 0x00CE2F9C-0x00CE2FA8 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_011160D8[];

extern "C" void* fn_00CE2F9C() {
    return lbl_011160D8;
}
