# Provenance of reused code

## Build system (`configure.py`, `tools/`)

Source: [T3CHNOLOG1C/BigRed](https://github.com/T3CHNOLOG1C/BigRed) (**CC0-1.0**), commit
`3236a656edbb8c6f353b53779445fed18c9cb4df`, as changed in the owner's dqmj3-decomp
(**CC0-1.0**), commit `9aaf1de3adc83d7a2c4e5a8be32e606eab91ea64`, copied on 2026-12-17. The changes dqmj3-decomp
made to each file are listed in its `notes/PROVENANCE.md`. Since 2026-12-17 `tools/ctr/` is
the git submodule [YggdrasziI/3ds-decomp-tools](https://github.com/YggdrasziI/3ds-decomp-tools)
(**CC0-1.0**), made from this project's copy, with `relink_check.py`, `clone_units.py` and
`coddog_elf.py`.

| Our file | Changes here |
|---|---|
| `configure.py` | version `eur`, own libraries and compiler |
| `tools/ctr/analyze.py` | `--entries`, entries from `[init_array]`, repeated while calls contradict a state; data labels cut at the initializer table |
| `tools/ctr/split.py` | symbol attributes `no_pointers` and `function_pointers` |
| `tools/ctr/linker.py` | Thumb entries of the initializer table keep their +1 |
| other files of `tools/ctr/`, `tools/*.py`, `tools/ghidra/` | `jpn` → `eur`, names of the Ghidra project |
| `notes/BUILD_SYSTEM.md` | rewritten where it described another game |
| `.clang-format`, `.editorconfig`, `.gitattributes`, `.gitignore`, `LICENSE` | none |

`tools/progress_image.py` was left out. `tools/why_diff.py` and `tools/permute.py` come from
the owner's dqmj2-decomp (**CC0-1.0**) through dqmj3-decomp.

## zlib 1.2.5 (`libs/zlib/`)

Source: [madler/zlib](https://github.com/madler/zlib) tag `v1.2.5`, commit
`9712272c78b9d9c93746d9c8e156a3728c65ca72`, Copyright (C) 1995-2010 Jean-loup Gailly and Mark
Adler, **zlib license** (`libs/zlib/README`, `LICENSES/Zlib-zlib.txt`). The library files
without the `gz*` ones, unaltered, copied from dqmj3-decomp. `libs/zlib/stub/` holds our own
empty headers for what armcc lacks.

## zlib 1.2.1 (`libs/zlib-1.2.1/`)

Source: [madler/zlib](https://github.com/madler/zlib) tag `v1.2.1`, commit
`1d3da3b28c2c6b5f4740c8cd40894cdcb9ca5baf`, Copyright (C) 1995-2003 Jean-loup Gailly and Mark
Adler, **zlib license** (notice in `libs/zlib-1.2.1/README`). The library files without
`gz*`, `compress`, `uncompr`, `infback` and the ports, unaltered; owner's approval
2026-12-17. `libs/zlib-1.2.1/stub/names.h` is our own file.

## Shared tools (`tools/common/`)

Git submodule [YggdrasziI/decomp-tools](https://github.com/YggdrasziI/decomp-tools)
(**CC0-1.0**; its `ninja_syntax.py` is from Ninja, **Apache-2.0**).

## Own scripts

`tools/ctr/relink_check.py`, `tools/dti_classes.py`, `tools/ctr/coddog_elf.py`,
`tools/port_functions.py`.

`tools/ctr/clone_units.py`: after `clone_units.py` of the owner's wii-decomp-tools
(**CC0-1.0**), commit `86c6beb`: the same commands and pairing; the functions are read
from the split objects instead of the assembly, drafts are made for one-function units.
