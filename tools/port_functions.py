#!/usr/bin/env python3
"""Carry eur's C library functions over to another version's symbols.txt.

The analysis (tools/ctr/analyze.py) cuts some Thumb functions of the C library into
pieces; eur's were corrected by hand (notes/SPLITS.md). Each eur function of the library
regions of config/eur/config.toml whose bytes, with the call fields (ARM b/bl/blx, Thumb
bl/blx pairs) and the literal pool addresses left out, are at one place only in the other
version's .text replaces the analysis' functions there, with eur's size, state and name.
Functions under 8 bytes, or found at more than one place, are left as the analysis made
them.

Usage (after the analysis of the version):
    python tools/port_functions.py <version>
"""
import re
import sys
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
B = 0x100000
v = sys.argv[1]
REGIONS = [(r["start"], r["end"]) for r in
           tomllib.loads((ROOT / "config/eur/config.toml").read_text(encoding="utf-8"))["regions"]]

def masked(b, start, end):
    out = bytearray(b[start - B:end - B]); i = 0
    while i + 4 <= len(out):
        hi, lo = int.from_bytes(out[i:i+2], 'little'), int.from_bytes(out[i+2:i+4], 'little')
        if 0xF000 <= hi <= 0xF7FF and lo >= 0xE800:
            out[i:i+4] = b'\0\0\0\0'; i += 4; continue
        if (start + i) % 4 == 0 and out[i+3] in (0xEA, 0xEB, 0xFA, 0xFB, 0x0A, 0x1A):
            out[i:i+3] = b'\0\0\0'; i += 4; continue
        if (start + i) % 4 == 0 and B <= int.from_bytes(out[i:i+4], 'little') < 0x01200000:
            out[i:i+4] = b'\0\0\0\0'; i += 4; continue
        i += 2
    return bytes(out)

line = re.compile(r'^(\S+) = \.text:0x(\w+); // type:function size:0x(\w+)(.*)$')
def table(path):
    return [(int(m[2], 16), m[1], int(m[3], 16), m[4]) for m in map(line.match, open(path, encoding='utf-8')) if m]
eu = open(ROOT / 'orig/eur/code.bin', 'rb').read(); vb = open(ROOT / f'orig/{v}/code.bin', 'rb').read()
text_end = B + int(re.search(r'name = "\.text"\s+type = "code"\s+address = \w+\s+size = (\w+)', open(ROOT / f'config/{v}/config.toml').read())[1], 16)
vm = masked(vb, B, text_end)
eus = [f for f in table(ROOT / 'config/eur/symbols.txt') if any(s <= f[0] < e for s, e in REGIONS)]
vs = {a: (n, s, r) for a, n, s, r in table(ROOT / f'config/{v}/symbols.txt')}
placed = skipped = 0
for a, name, size, rest in eus:
    pat = masked(eu, a, a + size)
    hits = [m.start() for m in re.finditer(re.escape(pat), vm) if (m.start() % 2 == 0)]
    hits = [h for h in hits if (h % 4 == 0 or 'thumb' in rest)]
    if len(hits) != 1 or size < 8:
        skipped += 1; continue
    at = B + hits[0]
    inside = [x for x in vs if at <= x < at + size]
    tail = max((x + vs[x][1] for x in inside), default=at + size)
    for x in inside:
        rest_x = vs.pop(x)
    prev = max((x for x in vs if x < at), default=None)
    if prev is not None and prev + vs[prev][1] > at:
        n, s, r = vs[prev]; vs[prev] = (n, at - prev, r)
    vs[at] = (name if not name.startswith('fn_') else f'fn_{at:08X}', size, rest)
    if tail > at + size and (at + size) not in vs:
        vs[at + size] = (f'fn_{at + size:08X}', tail - at - size, rest_x[2])
    placed += 1
print(f'{v}: {placed} eur functions placed, {skipped} not at exactly one place (or smaller than 8 bytes)')
lines = open(ROOT / f'config/{v}/symbols.txt', encoding='utf-8').read().split('\n')
other = [l for l in lines if l.strip() and not line.match(l)]
funcs = [f'{n} = .text:0x{a:08X}; // type:function size:0x{s:X}{r}' for a, (n, s, r) in vs.items()]
key = lambda l: int(re.match(r'\S+ = \.\w+:0x(\w+);', l)[1], 16)
syms = [l for l in other if re.match(r'\S+ = \.\w+:0x', l)]
head = [l for l in other if l not in syms]
open(ROOT / f'config/{v}/symbols.txt', 'w', encoding='utf-8', newline='\n').write('\n'.join(head + sorted(funcs + syms, key=key)) + '\n')
