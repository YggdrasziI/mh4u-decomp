// Unit 0x005E6D08-0x005E6FD4 (.text): fn_005E6D08, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

// Unit 0x005E6D08-0x005E6FD4 (.text): fn_005E6D08, written from the original
// assembly (region batch, 2026-12-18). Names are not proven.

#include "types.h"

extern void* lbl_00EDBE90;

extern "C" u32 fn_009B3830(void* obj);
extern "C" int fn_009DB370(void* obj, u32 mask);

// A macro, not an inline function: with an inline function the shared "mov r4, r0" tail
// lands in the wrong branch.
#define Min(a, b) ((a) < (b) ? (a) : (b))

// Looks like a cursor moved in a grid of columns x rows cells split into pages (hypothesis);
// returns the new index. The divisions are the `/` and `%` operators (one __aeabi_idivmod
// call per pair). newPage and newCell, separate from page and cell and declared before the
// two fn_009DB370 calls, give the original register copies.
extern "C" int fn_005E6D08(void* self, int index, int count, int columns, int rows, int paging,
                           int wrap) {
    u32 pad = fn_009B3830(lbl_00EDBE90);
    int pageSize = columns * rows;
    int pages = (count - 1) / pageSize + 1;
    int cell = index % pageSize;
    int page = index / pageSize;
    int lastSize = count % pageSize != 0 ? count % pageSize : pageSize;
    int size;
    if (page < pages - 1) {
        size = pageSize;
    } else {
        size = lastSize;
    }
    int width = size >= columns ? columns : size;
    int height = size % width != 0 ? size / width + 1 : size / width;
    int newPage = page;
    int newCell = cell;
    int prev = fn_009DB370(lbl_00EDBE90, 0x100);
    int next = fn_009DB370(lbl_00EDBE90, 0x200);
    if (pad & 1) {
        if (cell >= columns) {
            newCell -= columns;
        } else {
            newCell = columns * (height - 1) + cell % width;
            if (newCell >= size) {
                newCell -= columns;
            }
        }
    } else if (pad & 2) {
        if (size - cell - 1 >= columns) {
            newCell = cell + columns;
        } else {
            newCell = cell % columns;
        }
    } else if (pad & 4) {
        if (cell % columns > 0) {
            newCell = cell - 1;
        } else {
            newCell = cell + columns - 1;
            if (page > 0) {
                newPage = page - 1;
                newCell = Min(newCell, size - 1);
            } else if (wrap != 0) {
                newPage = pages - 1;
                newCell = Min(newCell, lastSize - 1);
            } else {
                newCell = Min(newCell, size - 1);
            }
        }
    } else if (pad & 8) {
        if (cell % width < width - 1) {
            if (cell == size - 1) {
                newCell = cell - columns + 1;
            } else {
                newCell++;
            }
        } else {
            newCell = cell - width + 1;
            if (page < pages - 1) {
                newPage = page + 1;
                if (newPage == pages - 1) {
                    while (newCell >= lastSize) {
                        newCell -= columns;
                    }
                }
            } else if (wrap != 0) {
                newPage = 0;
            }
        }
    } else if (paging != 0) {
        if (prev != 0) {
            if (page >= 1) {
                newPage = page - 1;
            } else if (wrap != 0) {
                newPage = pages - 1;
                newCell = Min(cell, lastSize - 1);
            }
        } else if (next != 0) {
            if (page < pages - 1) {
                newPage = page + 1;
                if (newPage == pages - 1) {
                    newCell = Min(cell, lastSize - 1);
                }
            } else if (wrap != 0) {
                newPage = 0;
            }
        }
    }
    return newPage * pageSize + newCell;
}
