#!/usr/bin/env python3
"""Find the functions still in assembly that repeat a function already in C.

A function is a clone of another when its bytes are the same apart from the symbols
its relocations name, and the symbols of both pair one to one: the source of the
first, with other names, gives the second. Functions are read from the split objects
(build/<version>/delink/): there each relocated field holds only its addend, so two
clones have the same bytes and differ only by the names of their relocations. A
relocation to a string the split put in the object stands for the string itself,
which must be the same in both.

Commands:
  list      unsplit functions that are clones of a function at 100 % (default).
            --constants also takes those whose literal pool words differ, when each
            differing value maps to one value and is a literal of the template's
            source file: kind `const`, a guess that is wrong more often than `same`.
            Immediates inside instructions are not compared this way.
            --out DIR also writes a draft source for each clone whose template is a
            unit of one function and no data: DIR/unit_<address>/unit_<address>.<ext>,
            with the split block to add.
  families  unsplit functions outside the library regions of config.toml (the game,
            and libraries not placed yet) that repeat each other and no function at
            100 %: what to write first. Symbols are not paired here, so a family may
            need more than one source.

A clone is a candidate, not a result: the function still has to be split, compiled
and compared. A draft renames the generic names (fn_, lbl_) and the unit, and drops
the template's comments; its header comment lists what is left to check.

Run `ninja` first: the report gives the functions at 100 %.

Usage:
  python tools/clone_units.py [list] [--min-size N] [--constants] [--out DIR]
  python tools/clone_units.py families [--min-size N] [-n N]
"""

import argparse
import json
import re
import struct
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from ctr.elf import SHF_STRINGS, STT_FUNC, ElfFile  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
GENERIC = re.compile(r"(?:fn|lbl)_([0-9A-F]{8})$")
C_NUM = re.compile(r"(?<![\w.])(0[xX][0-9A-Fa-f]+|\d+)([uUlL]*)(?![\w.])")
# A comment, or a string (kept: it may hold a comment mark).
COMMENT = re.compile(r'''("(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')|//[^\n]*|/\*.*?\*/''', re.S)


def read_source(path):
    """Text of a source file without its comments: they state facts about the
    template (addresses, what it does) that are not known of a clone."""
    text = COMMENT.sub(lambda m: m.group(1) or "", path.read_text(encoding="utf-8"))
    text = re.sub(r"[ \t]+$", "", text, flags=re.M)
    return re.sub(r"\n{3,}", "\n\n", text).strip("\n") + "\n"


class Function:
    """One function of a split object: its bytes, the kinds and places of its
    relocations (`exact`), the symbols they name and its literal pool words."""

    def __init__(self, elf, section, sym, end):
        # `end`: the next function of the section, or its end. The symbol's size can
        # leave out the literal pool that follows the code, which belongs to the function.
        self.name, self.size = sym.name, end - sym.value
        self.addr = int(sym.name[3:], 16) if GENERIC.match(sym.name) else None
        data = section.data[sym.value:end]
        relocs = sorted((r for r in section.relocs if sym.value <= r.offset < end), key=lambda r: r.offset)
        self.symbols, key, strings = [], [], []
        for r in relocs:
            target = elf.symbols[r.symbol]
            where = elf.sections[target.shndx] if target.is_defined else None
            if where is not None and where.flags & SHF_STRINGS:
                # A string the split put in this object: the field holds its offset
                # there, which depends on the other strings of the unit.
                at = r.offset - sym.value
                start = target.value + struct.unpack_from("<I", data, at)[0]
                end = where.data.find(b"\0", start)
                key.append((at, r.type, where.data[start:end if end >= 0 else None]))
                strings.append(at)
            else:
                key.append((r.offset - sym.value, r.type))
                self.symbols.append(target.name or where.name)
        marks = sorted((y.value - sym.value, y.name[1]) for y in elf.symbols
                       if y.shndx == section.index and y.is_mapping and sym.value <= y.value < end)
        self.thumb = bool(marks) and marks[0][1] == "t"
        relocated = {k[0] for k in key}
        # Pool words: 4-byte words of the $d ranges that no relocation fills.
        self.pool = []
        for i, (start, kind) in enumerate(marks):
            if kind != "d":
                continue
            end = marks[i + 1][0] if i + 1 < len(marks) else len(data)
            self.pool += [o for o in range(start + (-start) % 4, end - 3, 4) if o not in relocated]
        self.numbers = [struct.unpack_from("<I", data, o)[0] for o in self.pool]
        data = bytearray(data)
        for o in strings:
            data[o:o + 4] = b"\0\0\0\0"
        loose = bytearray(data)
        for o in self.pool:
            loose[o:o + 4] = b"\0\0\0\0"
        self.exact = (bytes(data), tuple(key), self.thumb)
        self.loose = (bytes(loose), tuple(key), self.thumb)


def one_to_one(pairs):
    """{a: b} of the pairs, or None if some a or b has two partners."""
    forward, back = {}, {}
    for a, b in pairs:
        if forward.setdefault(a, b) != b or back.setdefault(b, a) != a:
            return None
    return forward


def literal(token):
    return int(token, 16 if token[:2] in ("0x", "0X") else 10)


def pair(template, clone, source=None):
    """({symbol: symbol}, {value: value}) that turn the template into the clone, or
    None. Differing pool words are accepted only with the text of the template's
    source, which must hold each of them as a literal."""
    if template.exact != clone.exact and (source is None or template.loose != clone.loose):
        return None
    symbols = one_to_one([(template.name, clone.name), *zip(template.symbols, clone.symbols)])
    if symbols is None:
        return None
    if template.exact == clone.exact:
        return symbols, {}
    values = one_to_one(zip(template.numbers, clone.numbers))
    if values is None:
        return None
    values = {t: c for t, c in values.items() if t != c}
    if not values.keys() <= {literal(n) for n, _ in C_NUM.findall(source)}:
        return None
    return symbols, values


class Project:
    """Functions of this project: the templates (at 100 %, with a source) and the
    ones still to split, with the progress category of their unit."""

    def __init__(self, version):
        report = ROOT / "build" / version / "report.json"
        if not report.is_file():
            sys.exit(f"{report} not found: run ninja first")
        units = {u["name"]: u for u in json.loads(report.read_text(encoding="utf-8"))["units"]}
        config = json.loads((ROOT / "objdiff.json").read_text(encoding="utf-8"))["units"]
        self.templates, self.unsplit, self.sources, self.alone = [], [], {}, set()
        self.category = {}
        for entry in config:
            unit = units.get(entry["name"], {})
            meta = entry.get("metadata", {})
            path = ROOT / entry["target_path"]
            if not path.is_file():
                continue
            functions = self.read(path)
            if meta.get("auto_generated"):
                for f in functions:
                    self.category[f.name] = (unit.get("metadata", {}).get("progress_categories") or [""])[0]
                self.unsplit += functions
                continue
            source = ROOT / meta.get("source_path", "")
            score = {f["name"]: float(f.get("fuzzy_match_percent", 0)) for f in unit.get("functions", [])}
            done = [f for f in functions if score.get(f.name, 0) >= 100]
            self.templates += done
            self.sources.update((f.name, source) for f in done)
            # A unit of one function and no other section: its source can be copied whole.
            elf = ElfFile.load(path)
            alloc = [s for s in elf.sections if s.is_alloc]
            if len(functions) == 1 and len(done) == 1 and len(alloc) == 1:
                self.alone.add(done[0].name)
        self.unsplit.sort(key=lambda f: f.addr or 0)
        self.texts = {}

    @staticmethod
    def read(path):
        elf = ElfFile.load(path)
        out = []
        by_section = defaultdict(list)
        for y in elf.symbols:
            if y.type == STT_FUNC and y.is_defined and y.size and elf.sections[y.shndx].is_code:
                by_section[y.shndx].append(y)
        for index, syms in by_section.items():
            section = elf.sections[index]
            syms.sort(key=lambda y: y.value)
            ends = [y.value for y in syms[1:]] + [len(section.data)]
            out += [Function(elf, section, y, end) for y, end in zip(syms, ends)]
        return out

    def text(self, path):
        if path not in self.texts:
            self.texts[path] = read_source(path)
        return self.texts[path]


def find_clones(project, min_size, constants):
    """([(clone, template, differing values)], functions with the same bytes as a
    template but symbols that do not pair)."""
    exact, loose = defaultdict(list), defaultdict(list)
    for t in project.templates:
        exact[t.exact].append(t)
        loose[t.loose].append(t)
    clones, unpaired = [], 0
    for f in project.unsplit:
        if f.size < min_size:
            continue
        hit = next((t for t in exact[f.exact] if pair(t, f)), None)
        values = {}
        if hit is None:
            unpaired += bool(exact[f.exact])
            for t in loose[f.loose] if constants else ():
                found = pair(t, f, project.text(project.sources[t.name]))
                if found:
                    hit, values = t, found[1]
                    break
        if hit:
            clones.append((f, hit, values))
    return clones, unpaired


def rename(text, names):
    if not names:
        return text
    words = "|".join(map(re.escape, sorted(names, key=len, reverse=True)))
    return re.sub(rf"\b(?:{words})\b", lambda m: names[m.group(0)], text)


def put_values(text, values):
    def sub(m):
        token, suffix = m.groups()
        value = literal(token)
        if value not in values:
            return m.group(0)
        return (f"{values[value]:#x}" if token[:2] in ("0x", "0X") else str(values[value])) + suffix

    return C_NUM.sub(sub, text)


def draft(project, clone, template, symbols, values):
    source = project.sources[template.name]
    text = project.text(source)
    unit = f"unit_{clone.addr:08X}"
    names = {t: c for t, c in symbols.items() if t != c and GENERIC.match(t)}
    if re.fullmatch(r"unit_[0-9A-F]{8}", source.stem):
        names[source.stem] = unit
    text = "".join(line if line.startswith("#include") else rename(put_values(line, values), names)
                   for line in text.splitlines(keepends=True))
    by_hand = [f"{t} is {c} here" for t, c in symbols.items() if t != c and t not in names]
    by_hand += [f"constant {t:#x} is {c:#x} here, every {t:#x} of the source was replaced"
                for t, c in values.items()]
    lines = [f"Unit 0x{clone.addr:08X}-0x{clone.addr + clone.size:08X} (.text). Draft from "
             f"{source.relative_to(ROOT).as_posix()}:",
             "same bytes with other " + ("symbols and constants." if values else "symbols."),
             "Hypothesis: the types of the template are not known to be those of this function.",
             "Flags: those of the template's library in configure.py."]
    lines += ["By hand:"] + ["  " + x for x in by_hand] if by_hand else []
    return "".join(f"// {line}".rstrip("\\") + "\n" for line in lines) + "\n" + text


def write_drafts(project, clones, out):
    count = 0
    for clone, template, values in clones:
        if template.name not in project.alone or clone.addr is None:
            continue
        source = project.sources[template.name]
        folder = out / f"unit_{clone.addr:08X}"
        path = folder / f"unit_{clone.addr:08X}{source.suffix}"
        if path.exists():
            print(f"kept  {path.as_posix()}: already there, delete it to write it again")
            continue
        folder.mkdir(parents=True, exist_ok=True)
        symbols, _ = pair(template, clone, project.text(source) if values else None)
        path.write_text(draft(project, clone, template, symbols, values), encoding="utf-8", newline="\n")
        lib = source.relative_to(ROOT).parts[1] if source.parts[-3:-2] else ""
        (folder / "splits.txt").write_text(
            f"{lib}/{path.name}:\n\t.text       start:0x{clone.addr:08X} end:0x{clone.addr + clone.size:08X}\n",
            encoding="utf-8", newline="\n")
        count += 1
    print(f"{count} drafts written to {out.as_posix()}")


def show_families(project, min_size, limit):
    done = {t.exact for t in project.templates}
    families = defaultdict(list)
    for f in project.unsplit:
        if project.category.get(f.name) in ("", "game") and f.size >= min_size:
            families[f.exact].append(f)
    families = [v for v in families.values() if len(v) > 1]
    todo = [v for v in families if v[0].exact not in done]

    def saved(v):
        return v[0].size * (len(v) - 1)

    todo.sort(key=lambda v: (-saved(v), v[0].addr or 0))
    print("   saved  funcs   size  first functions")
    for v in todo[:limit]:
        print(f"{saved(v):8d}  {len(v):5d}  {v[0].size:5d}  {' '.join(f.name for f in v[:4])}")
    print(f"{len(todo)} families, {sum(map(len, todo))} functions, {sum(map(saved, todo))} bytes "
          f"saved by one source each; {len(families) - len(todo)} more families "
          f"({sum(saved(v) for v in families) - sum(map(saved, todo))} bytes) repeat a function at 100 %")


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("command", nargs="?", choices=["list", "families"], default="list")
    parser.add_argument("--version", default="eur")
    parser.add_argument("--min-size", type=lambda v: int(v, 0), default=0x8,
                        help="smallest function size listed (default: 0x8)")
    parser.add_argument("-n", type=int, default=40, help="number of families to show")
    parser.add_argument("--constants", action="store_true",
                        help="list: also clones whose literal pool words differ")
    parser.add_argument("--out", type=Path, help="list: folder of the drafts, outside the repository")
    args = parser.parse_args()
    if args.command == "families" and (args.constants or args.out):
        parser.error("--constants and --out go with list")
    if args.out:
        args.out = args.out.resolve()
        if args.out == ROOT or ROOT in args.out.parents:
            parser.error(f"{args.out} is inside the repository: drafts go outside it")

    project = Project(args.version)
    if args.command == "families":
        show_families(project, args.min_size, args.n)
        return
    clones, unpaired = find_clones(project, args.min_size, args.constants)
    for f, t, values in clones:
        unit = project.sources[t.name].relative_to(ROOT).as_posix()
        print(f"{f.name:<14} {f.size:5d}  {'const' if values else 'same '}  <- {t.name} ({unit})")
    const = sum(1 for c in clones if c[2])
    print(f"{len(clones)} clones ({const} with other constants), {sum(c[0].size for c in clones)} bytes, "
          f"{len(project.templates)} templates; {unpaired} more functions have the bytes of a "
          "template but symbols that do not pair")
    if args.out:
        write_drafts(project, clones, args.out)


if __name__ == "__main__":
    main()
