// Unit 0x0055F4D0-0x0055F4DC (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01117900[];

extern "C" void* fn_0055F4D0() {
    return lbl_01117900;
}
