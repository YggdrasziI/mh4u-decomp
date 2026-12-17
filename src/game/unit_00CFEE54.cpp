// Unit 0x00CFEE54-0x00CFEE60 (.text). Draft from src/game/unit_005DDBC4.cpp:
// same bytes with other symbols.
// Hypothesis: the types of the template are not known to be those of this function.
// Flags: those of the template's library in configure.py.

#include "types.h"

extern u8 lbl_01119A24[];

extern "C" void* fn_00CFEE54() {
    return lbl_01119A24;
}
