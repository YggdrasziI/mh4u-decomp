#include "types.h"

// The MtDTI object of cArea (notes/CLASSES.md).
extern u8 lbl_010E691C[];

// Slot 4 of the vtables of cArea: returns its MtDTI object (notes/CLASSES.md, getDTI).
// The function's name is not in the image.
extern "C" void* fn_005DDBC4() {
    return lbl_010E691C;
}
