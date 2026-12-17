#!/usr/bin/env python3
"""
Rebuilds the whole image from the split objects and compares it with the original.

The normal link (tools/ctr/link.py) copies from the original image everything that no
source file claims, so its SHA-1 check says nothing about the split. This check starts
from an empty image instead: every object of build/<version>/delink/ is placed and
relocated through symbols.txt, as a compiled object would be. A difference is a wrong
symbol, a wrong relocation or bytes the split lost. An ARM function whose address or size
is not a multiple of 4 is reported too: its state or its bounds are wrong.

Usage (after `ninja split`):
    python tools/relink_check.py [--version eur] [--limit 40]
"""

import argparse
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ctr.image import Image, VersionConfig
from ctr.linker import LinkContext, LinkError, PlacedObject
from ctr.symbols import Splits, SymbolTable
from ctr.units import object_name, resolve_units

ROOT = Path(__file__).resolve().parent.parent


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.strip().split("\n")[0])
    parser.add_argument("--version", default="eur")
    parser.add_argument("--limit", type=int, default=40, help="differences to print")
    args = parser.parse_args()

    config = VersionConfig(ROOT / "config" / args.version / "config.toml")
    image = Image.load(config)
    symbols = SymbolTable.load(config.symbols_path)
    ctx = LinkContext(config, image, symbols)
    delink = ROOT / "build" / args.version / "delink"

    out = bytearray(len(image.data))
    written = bytearray(len(image.data))  # 1 where an object gave the byte
    overlaps = 0
    errors = []
    for unit in resolve_units(config, Splits.load(config.splits_path), symbols):
        # inline=False: a split object already holds what armlink left in the image
        obj = PlacedObject(ctx, delink / object_name(unit), unit)
        for placement in obj.placements.values():
            if not placement.owned or config.section_at(placement.address).kind == "bss":
                continue
            try:
                data = obj.relocate(placement, inline=False)
            except LinkError as e:
                errors.append(str(e).split(": ", 1)[-1])
                continue
            start = image.offset(placement.address)
            if any(written[start : start + len(data)]):
                overlaps += 1
                print(f"  overlap: {unit.name} {placement.section.name} at 0x{placement.address:08X}")
            out[start : start + len(data)] = data
            written[start : start + len(data)] = b"\x01" * len(data)

    wrong = Counter()
    missing = Counter()
    padding = pooled = 0
    for section in config.sections:
        if section.kind == "bss":
            continue
        start = image.offset(section.address)
        for i in range(start, start + section.size):
            if written[i] and out[i] == image.data[i]:
                continue
            addr = section.address + i - start
            if not written[i] and config.string_pool_at(addr) is not None:
                pooled += 1  # a merged pool belongs to no unit (tools/ctr/units.py)
                continue
            sym = symbols.containing(addr)
            if not written[i] and sym is None and image.data[i] in (0x00, 0xFF):
                padding += 1  # alignment after a Thumb function: no symbol covers it
                continue
            name = sym.name if sym is not None else f"0x{addr & ~0xF:08X}"
            (wrong if written[i] else missing)[name] += 1

    total = sum(written)
    print(f"{total} bytes from split objects, {overlaps} overlapping sections, {padding} bytes of padding, "
          f"{pooled} bytes of string pools")
    for title, names in (("differ", wrong), ("not in any object", missing)):
        print(f"{sum(names.values())} bytes {title}, in {len(names)} symbols")
        for name, count in list(names.items())[: args.limit]:
            print(f"  {name}: {count}")
    print(f"{len(errors)} sections could not be relocated")
    for error in errors[: args.limit]:
        print(f"  {error}")
    text = config.section(".text")
    unaligned = [
        s for s in symbols.symbols
        if s.type == "function" and text.contains(s.address) and not s.thumb and (s.address | s.size) & 3
    ]
    print(f"{len(unaligned)} ARM functions not aligned on 4 bytes")
    for sym in unaligned[: args.limit]:
        print(f"  {sym.name}: 0x{sym.size:X} bytes")
    if wrong or missing or overlaps or errors or unaligned:
        raise SystemExit(1)
    print("split objects: OK")


if __name__ == "__main__":
    main()
