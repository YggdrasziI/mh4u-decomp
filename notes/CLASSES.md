# Class registry (MT Framework DTI)

Every class of Capcom's MT Framework with run-time type information has a static
`MtDTI` object. Its static initializer calls the `MtDTI` constructor (`fn_005BFABC`):

| Argument | Meaning | Evidence |
|---|---|---|
| r0 | the class's DTI object (`.bss`) | stored to |
| r1 | class name, an inline string | `uEm016`, `sMhCec`... |
| r2 | DTI object of the parent class | 992 of 993 are a registered class; `MtObject` has none |
| r3 | size of an instance | kept in the low bits of `[dti, #0x18]` |
| stack 1 | class id; the hash of the name when 0 | stored to `[dti, #0x1C]` |
| stack 2, 3 | 3 and 6 bits of `[dti, #0x18]` (bits 29-31, 23-28) | meaning not identified |

`python tools/dti_classes.py` reads the 993 registrations from the image: name, parent,
size, DTI address, initializer, vtables. `--tree` prints the hierarchy (8 levels under
`MtObject`), a name filters (`python tools/dti_classes.py uEm`), `--json` writes everything.

## Vtables

1,094 vtables are found by slot 4, the class's `getDTI` (`ldr r0, =dti; bx lr`, one
function per class for 979 of 982). There is no C++ RTTI: the two words before a table
are zero for 809 of them. A slot is 0 where armlink removed the function.

| Slot | Function | Status |
|---|---|---|
| 0, 1 | destructors | hypothesis (usual order of the ABI; one of the two is often removed) |
| 4 | `getDTI` | proven |

991 functions are slot 4 of a registered class's vtable. In C, one is
`extern "C" void* fn_<addr>() { return lbl_<dti>; }` (`game/unit_005DDBC4.cpp`, `cArea`):
the name `getDTI` says what the function does, it is not a name read in the image.
All 991 are in C (2026-12-17): the other 990 are clones of that unit (`tools/ctr/clone_units.py`).

## A function per class through the 6-bit field

407 functions of 0x38 bytes, one per registered class (each refers to the DTI object of a
different class: subclasses of `uShell` 59, `uEnemy` 56, `MtObject` 38, `cSystem` 32...),
pass the class's DTI to `fn_001076CC`. It returns the entry of a 64-entry table
(0x010BDC88) indexed by the 6-bit field of `[dti, #0x18]` (bits 23-28, the third stack
argument of the constructor); the function then tail-calls slot 0x24 of that object with
its two arguments and the class id (`[dti, #0x1C]`). Written as
`game/unit_00106518.cpp` (`MtPhysicalAllocator`), the others are its clones (2026-12-17).
Hypothesis, not proven: the field selects an allocator and the function is the class's
allocation (`operator new`); its name and the roles of the arguments are not known.

Two more families go through the same table and call slot 0x38 of its object with one
argument (2026-12-17, all in C, templates and clones at 100 %):

- 172 functions (`game/unit_0013FB74.cpp`, `MtGeomAABB`), 166 classes (six have two):
  slot 0x38 with the function's argument.
- 360 functions (`game/unit_0014EB1C.cpp`, `nCollision::uPreviewModel`), one per class:
  first a call with the same argument (125 different callees, each storing a vtable in
  the object, `fn_009622DC` here), then slot 0x38 with its result.

Hypothesis, not proven: slot 0x38 frees, the first family is the class's `operator
delete` and the second its deleting destructor (the destructor, then the class's free).

## `MtDTI` layout (from its constructor)

| Offset | Content |
|---|---|
| 0x00 | vtable |
| 0x04 | name |
| 0x08 | next sibling |
| 0x0C | first child |
| 0x10 | parent |
| 0x14 | next class with the same low byte of the id |
| 0x18 | size and flags, bit field |
| 0x1C | id: hash of the name (`fn_005BF8B0`) without its top bit |

The hash is CRC-32 (the standard table, at 0x00E30340) started at 0xFFFFFFFF, without the
final inversion: `~zlib.crc32(name) & 0x7FFFFFFF` in Python. The low byte of the id indexes
a table of 256 lists.

## Naming

A class name read here is proven. It does not prove the name of its methods, nor which
class a function belongs to; a function found only in the vtables of one class belongs to
it. Function names are not in the image.
