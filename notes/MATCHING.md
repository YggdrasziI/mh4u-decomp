# Matching notes

Techniques proven on this game, by symptom. What other armcc projects found:
`tools/common/docs/armcc.md`. A technique proven elsewhere is a lead here.

## Tools

- `python tools/disasm.py <symbol>`: the original function.
- `python tools/common/asm_compare.py <unit> <symbol>`, `python tools/why_diff.py <unit>
  <symbol>`: differences.
- `python tools/reloc_names.py`: names the callees of a function whose bytes match.

## Entries

- **Data table below 100 % while its bytes are right**: integers that look like addresses
  became relocations in the split object. Add `no_pointers` (or `function_pointers`) to the
  symbol in `symbols.txt` (zlib `lenfix`, `configuration_table`).
- **Last function of a run 4 bytes too long, ending in 0xFFFFFFFF**: alignment fill counted
  in the function; shorten it in `symbols.txt` and `splits.txt` (`flush_pending`).
- **Field copies**: armcc keeps the order of the assignments in the source
  (`fn_001609F4`: 0x0, 0x4, 0x6, 0x2, 0x5, 0x7, 0x8).

- **`mov r0, r0` where a call was** (armlink removed a call to an empty function): a
  local `__declspec(noinline) static void fn_inline_<address>() {}` called there; the
  linker writes `mov r0, r0` back (`fn_005DD1DC`, `fn_005DD7BC`, `fn_005DDB7C`).
- **`ldr rK, =0xFFF6D054; sub rB, r0, rK`**: a local pointer to the sub-object at
  0x92FAC of the object (`fn_005DD1DC`, `fn_005DD674`, `fn_005DD7BC`).
- **A loop or tests merged, threaded or unrolled where the original keeps them**: a
  `static inline` helper, or a `do { } while (++i < N)` loop (`fn_001BADF0`, `fn_00B46708`).

- **Float code (VFP) of 0x005E3000-0x005E3948**: matrix products and box-against-plane
  tests stayed at 59-80 %. Other `--fpmode` values and `-Ospace` give no gain. What
  helped: `--fpmode=fast` reassociates the products itself (write the plain sum); a
  literal kept in a register (`fmacs` by 1.0) is a `float one = 1.0f` local; 0.0f first
  in the pool comes from a local or a zeroing Vec3 constructor; a 3-float add loaded
  `fldmias r!, {s0}` then `{s1, s2}` is an inline `operator+` returning by value. What
  is missing: plane and global loads repeated inside the loop in the original.

## Tried, not matched

- `fn_001D4114` (turns a 16-bit angle by a step): the float product is computed before the
  subtraction in the original, after it in the draft `u16 step = (u16)(speed * t); u16 d =
  to - from;`. Every build.
