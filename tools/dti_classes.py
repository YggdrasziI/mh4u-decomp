#!/usr/bin/env python3
"""
Lists the MT Framework classes the game registers.

Every class with a DTI has a static initializer that calls the MtDTI constructor
(fn_005BFABC) with the DTI object, the class name (an inline string), the DTI of the
parent class and the size of an instance, then stores the vtable of the class's own DTI
type. This reads those calls from the image.

Usage:
    python tools/dti_classes.py [--version eur] [--tree] [--json FILE] [name ...]
    python tools/dti_classes.py --entries FILE

Names filter the list (substring). --tree prints the hierarchy. The JSON also has the
vtables of each class: slot 4 is its getDTI (`ldr r0, =dti; bx lr`), and two zero words
(no RTTI) come before the table. --entries writes the functions the vtables point to, for
tools/ctr/analyze.py --entries.
"""

import argparse
import json
import sys
from pathlib import Path
from typing import Dict, List, Optional

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ctr import arm
from ctr.image import Image, VersionConfig
from ctr.symbols import SymbolTable

ROOT = Path(__file__).resolve().parent.parent
# The MtDTI constructor of each version. The other versions' were found by the bytes of
# eur's, with the offsets of b/bl left out: one place each, 67 of 70 words the same
# (the other three are its literal pool).
DTI_CONSTRUCTORS = {"eur": 0x005BFABC, "usa": 0x005BF96C, "jpn": 0x005975A0, "twn": 0x005975A0,
                    "kor": 0x005AB9BC}
DTI_CONSTRUCTOR = DTI_CONSTRUCTORS["eur"]
GETDTI_SLOT = 4


def ror(value: int, count: int) -> int:
    return ((value >> count) | (value << (32 - count))) & 0xFFFFFFFF if count else value


def step(image: Image, pc: int, regs: List[Optional[int]]) -> None:
    """Follows the constants an instruction puts in a register; anything else clears it."""
    insn = image.u32(pc)
    rd, rn, rm = (insn >> 12) & 15, (insn >> 16) & 15, insn & 15
    imm = ror(insn & 0xFF, ((insn >> 8) & 15) * 2)
    if insn >> 28 != arm.COND_AL:
        return
    if insn & 0x0F7F0000 == 0x051F0000:  # ldr rd, [pc, #imm]
        offset = insn & 0xFFF
        regs[rd] = image.u32(pc + 8 + (offset if insn & 0x00800000 else -offset))
    elif insn & 0x0FEF0000 == 0x03A00000:  # mov rd, #imm
        regs[rd] = imm
    elif insn & 0x0FEF0000 == 0x03E00000:  # mvn rd, #imm
        regs[rd] = ~imm & 0xFFFFFFFF
    elif insn & 0x0FEF0FF0 == 0x01A00000:  # mov rd, rm
        regs[rd] = regs[rm]
    elif insn & 0x0FE00000 in (0x02800000, 0x02400000):  # add / sub rd, rn, #imm
        base = pc + 8 if rn == 15 else regs[rn]
        sign = 1 if insn & 0x00800000 else -1
        regs[rd] = None if base is None else (base + sign * imm) & 0xFFFFFFFF
    elif (insn >> 26) & 3 == 0 and (insn >> 23) & 3 != 2 and rd != 15:
        regs[rd] = None
    elif (insn >> 26) & 3 == 1 and insn & 0x00100000 and rd != 15:
        regs[rd] = None


def read_classes(image: Image, symbols: SymbolTable) -> List[dict]:
    text = image.config.section(".text")
    classes = []
    for call in range(text.address, text.end - 3, 4):
        insn = image.u32(call)
        if not arm.arm_is_bl(insn) or arm.arm_branch_target(call, insn) != DTI_CONSTRUCTOR:
            continue
        function = symbols.containing(call)
        assert function is not None
        regs: List[Optional[int]] = [None] * 16
        for pc in range(function.address, call, 4):
            previous = image.u32(pc)
            step(image, pc, regs)
            if arm.arm_is_bl(previous):
                regs[0] = regs[1] = regs[2] = regs[3] = regs[12] = None
        dti, name, parent, size = regs[:4]
        text_name = None
        if name is not None and image.has_bytes(name):
            raw = image.read(name, 128).split(b"\0")[0]
            if raw and all(32 < c < 127 for c in raw):
                text_name = raw.decode("ascii")
        classes.append({"name": text_name, "dti": dti, "parent_dti": parent, "size": size,
                        "initializer": function.address, "call": call})
    by_dti: Dict[int, str] = {c["dti"]: c["name"] for c in classes if c["dti"] and c["name"]}
    for c in classes:
        c["parent"] = by_dti.get(c["parent_dti"])
    return classes


def find_vtables(image: Image, classes: List[dict]) -> Dict[int, dict]:
    """Address of every vtable whose slot 4 is the getDTI of a registered class."""
    config = image.config
    text = config.section(".text")
    by_dti = {c["dti"]: c for c in classes}
    getters: Dict[int, dict] = {}
    for addr in range(text.address, text.end - 11, 4):
        if image.u32(addr) == 0xE59F0000 and image.u32(addr + 4) == 0xE12FFF1E:
            owner = by_dti.get(image.u32(addr + 8))
            if owner is not None:
                getters[addr] = owner
    vtables = {}
    for section in config.sections:
        if section.kind in ("code", "bss"):
            continue
        for addr in range(section.address, section.end - 3, 4):
            owner = getters.get(image.u32(addr))
            if owner is not None:
                vtables[addr - 4 * GETDTI_SLOT] = owner
    return vtables


def vtable_slots(image: Image, vtable: int) -> List[int]:
    """Words of a vtable: function pointers, or 0 where armlink removed the function."""
    text = image.config.section(".text")
    slots: List[int] = []
    addr = vtable
    while image.has_bytes(addr, 4):
        word = image.u32(addr)
        if word and not text.contains(word & ~1):
            break
        slots.append(word)
        if slots[-3:] == [0, 0, 0]:
            break
        addr += 4
    while slots and not slots[-1]:
        slots.pop()
    return slots


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.strip().split("\n")[0])
    parser.add_argument("--version", default="eur")
    parser.add_argument("--tree", action="store_true")
    parser.add_argument("--json", type=Path)
    parser.add_argument("--entries", type=Path)
    parser.add_argument("names", nargs="*")
    args = parser.parse_args()

    global DTI_CONSTRUCTOR
    DTI_CONSTRUCTOR = DTI_CONSTRUCTORS[args.version]
    config = VersionConfig(ROOT / "config" / args.version / "config.toml")
    image = Image.load(config)
    classes = read_classes(image, SymbolTable.load(config.symbols_path))
    if args.json or args.entries:
        vtables = find_vtables(image, classes)
        for c in classes:
            c["vtables"] = sorted(a for a, owner in vtables.items() if owner is c)
    if args.entries:
        words = {w for a in vtables for w in vtable_slots(image, a) if w}
        args.entries.write_text("".join(f"{w:08X}\n" for w in sorted(words)))
        print(f"{len(words)} functions in {len(vtables)} vtables")
        return
    if args.json:
        args.json.write_text(json.dumps(classes, indent=1) + "\n", encoding="utf-8")

    def line(c: dict) -> str:
        size = f"0x{c['size']:X}" if c["size"] is not None else "?"
        dti = f"0x{c['dti']:08X}" if c["dti"] is not None else "?"
        return f"{c['name'] or '?'} : {c['parent'] or '-'}  size {size}  dti {dti}  init 0x{c['initializer']:08X}"

    if args.tree:
        children: Dict[Optional[int], List[dict]] = {}
        known = {c["dti"] for c in classes}
        for c in classes:
            parent = c["parent_dti"] if c["parent_dti"] in known and c["parent_dti"] != c["dti"] else None
            children.setdefault(parent, []).append(c)

        def show(parent: Optional[int], depth: int) -> None:
            for c in sorted(children.get(parent, []), key=lambda c: c["name"] or ""):
                print("  " * depth + line(c))
                if c["dti"] is not None:
                    show(c["dti"], depth + 1)

        show(None, 0)
    else:
        for c in sorted(classes, key=lambda c: c["name"] or ""):
            if not args.names or any(n in (c["name"] or "") for n in args.names):
                print(line(c))
    unread = sum(1 for c in classes if not c["name"] or c["dti"] is None or c["size"] is None)
    orphans = sum(1 for c in classes if c["parent"] is None)
    print(f"{len(classes)} registrations, {unread} not fully read, {orphans} without a known parent",
          file=sys.stderr)


if __name__ == "__main__":
    main()
