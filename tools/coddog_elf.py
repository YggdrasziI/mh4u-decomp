#!/usr/bin/env python3
"""
Writes the functions of code.bin as one ELF object, with a decomp.yaml, for coddog.

coddog (https://github.com/ethteck/coddog) reads the functions of an ELF through
objdiff. It has no reader for a flat code.bin, and its "n3ds" platform decodes raw
bytes as Thumb only, while this image is mostly ARM. The object written here has one
.text section holding the original .text, a function symbol for every function of
symbols.txt, and the mapping symbols ($a, $t, $d) of the split objects, so that
objdiff decodes each function in its own state and skips its literal pools.

Usage (after `ninja split`):
    python tools/coddog_elf.py [--version eur] [--root <project>] [-o <folder>]
    cd build/eur/coddog && coddog cluster -m 20

--root reads another project with the same layout (config/<version>/, build/<version>/
delink/), for coddog compare2 between games. The output is build/<version>/coddog/ of
that project unless -o is given; the folder holds code.o and decomp.yaml.

The opcodes that match, cluster and compare2 compare come from objdiff, which takes the
ARM / Thumb state from the mapping symbols. The platform of decomp.yaml only selects the
decoder of coddog's other hash ("equivalence", not used by those commands). coddog 0.6.3,
the latest release, accepts none of the ARM platforms (gba, nds_arm9, n3ds come after it),
so --platform defaults to psp: a little-endian platform whose decoder reads 4-byte words.
It crashes on 2-byte instructions, so with a platform other than n3ds the Thumb functions
(the C library) are left out. Pass `--platform n3ds` with a later coddog.
"""

import argparse
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

from ctr.elf import (  # noqa: E402
    SHF_ALLOC,
    SHF_EXECINSTR,
    STB_GLOBAL,
    STB_LOCAL,
    STT_FUNC,
    STT_NOTYPE,
    ElfFile,
    ElfWriter,
    Section,
    Symbol,
)
from ctr.image import Image, VersionConfig  # noqa: E402
from ctr.symbols import SymbolTable  # noqa: E402

YAML = """\
name: {name}
platform: {platform}
versions:
- name: {version}
  fullname: {version}
  paths:
    target: code.bin
    build_dir: .
    map: code.map
    compiled_target: code.bin
    elf: code.o
"""


def mapping_symbols(delink: Path, symbols: SymbolTable):
    """(address, $a/$t/$d) of every code section of the split objects."""
    marks = {}
    for path in sorted(delink.rglob("*.o")):
        elf = ElfFile.load(path)
        for section in elf.sections:
            if not section.is_code or not section.name.startswith("i."):
                continue
            named = symbols.by_name.get(section.name[2:])
            if not named:
                continue
            sym = named[0]
            for mark in elf.symbols:
                if mark.shndx == section.index and mark.is_mapping:
                    marks[sym.address + mark.value] = mark.name[:2]
    return marks


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.strip().split("\n")[0])
    parser.add_argument("--version", default="eur")
    parser.add_argument("--root", type=Path, default=ROOT, help="project folder")
    parser.add_argument("-o", "--out", type=Path, help="output folder")
    parser.add_argument("--platform", default="psp", help="platform written to decomp.yaml")
    args = parser.parse_args()

    root = args.root.resolve()
    out = (args.out.resolve() if args.out else root / "build" / args.version / "coddog")
    os.chdir(root)  # the paths of config.toml are relative to the project
    config = VersionConfig(root / "config" / args.version / "config.toml")
    image = Image.load(config)
    symbols = SymbolTable.load(config.symbols_path)
    delink = root / "build" / args.version / "delink"
    if not delink.is_dir():
        sys.exit(f"{delink}: run `ninja split` first")

    text = config.section(".text")
    marks = mapping_symbols(delink, symbols)
    writer = ElfWriter()
    section = writer.add_section(
        Section(".text", flags=SHF_ALLOC | SHF_EXECINSTR, data=image.read(text.address, text.size), align=4)
    )
    functions = 0
    for sym in symbols:
        if sym.type != "function" or not text.contains(sym.address) or not sym.size:
            continue
        if sym.thumb and args.platform != "n3ds":
            continue
        offset = sym.address - text.address
        # A function without split object (none expected) still gets its state
        marks.setdefault(sym.address, "$t" if sym.thumb else "$a")
        writer.add_symbol(Symbol(sym.name, offset | int(sym.thumb), sym.size, STB_GLOBAL, STT_FUNC,
                                 shndx=section.index))
        functions += 1
    if args.platform != "n3ds":
        marks = {a: m for a, m in marks.items() if m != "$t"}
    for address, name in sorted(marks.items()):
        if text.contains(address):
            writer.add_symbol(Symbol(name, address - text.address, 0, STB_LOCAL, STT_NOTYPE,
                                     shndx=section.index))

    out.mkdir(parents=True, exist_ok=True)
    writer.write(out / "code.o")
    title = root.name
    (out / "decomp.yaml").write_text(YAML.format(name=title, version=args.version, platform=args.platform), encoding="utf-8")
    print(f"wrote {out / 'code.o'}: {functions} functions, {len(marks)} mapping symbols")


if __name__ == "__main__":
    main()
