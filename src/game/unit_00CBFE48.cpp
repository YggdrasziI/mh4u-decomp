// Unit 0x00CBFE48-0x00CBFF0C (.text): fn_00CBFE48, a leaf function with a loop or a
// switch, written from the original assembly (2026-12-18). Names are not proven.

#include "types.h"

// Checks the 16-bit id at 0x372 of the object at 0xE30 when its byte 0x371 is 4.
extern "C" bool fn_00CBFE48(u8* self, s32 mode) {
    u8* obj = *(u8**)(self + 0xE30);
    if (obj[0x371] == 4) {
        u16 id = *(u16*)(obj + 0x372);
        switch (id) {
        case 0x3:
        case 0x4:
        case 0xE:
        case 0xF:
        case 0x31:
        case 0x32:
        case 0x36:
        case 0x37:
        case 0x38:
            switch (mode) {
            case 0:
                return true;
            case 1:
                switch (id) {
                case 0x3:
                case 0x4:
                case 0x31:
                case 0x36:
                case 0x37:
                case 0x38:
                    return true;
                }
                break;
            case 2:
                switch (id) {
                case 0xE:
                case 0xF:
                case 0x32:
                    return true;
                }
                break;
            }
            break;
        }
    }
    return false;
}
