# Progress

`code.bin` of `eur` (update v1.1), from the objdiff report (`build/eur/tracker/report.json`).
The badges, the card and the map in `progress/eur/` are drawn by
`python tools/common/progress_badges.py --record`, which also appends the `HEAD` commit to
`progress/eur/history.csv`.

[![Progress card](../progress/eur/card.svg)](../progress/eur/card.svg)

Milestones, newest last.

| Date | Milestone | Code linked | Functions matched |
|---|---|---|---|
| 2026-12-17 | Build from the original image, `build\eur\code.bin: OK`; whole image rebuilt from the split objects | 0 % | 0 / 40207 |
| 2026-12-17 | zlib 1.2.5 linked from source (30 functions and their tables) and two first game functions | 0.25 % | 32 / 40034 |
| 2026-12-17 | zlib 1.2.1, the second copy, linked from source (28 functions and its tables) | 0.45 % | 60 / 40035 |
| 2026-12-17 | The 991 `getDTI` and 27 functions of the same shape: one written, 1,017 clones (`clone_units.py`) | 0.51 % | 1079 / 40035 |
| 2026-12-17 | One function per class through the DTI's 6-bit field: one written, 406 clones | 0.67 % | 1486 / 40035 |
| 2026-12-17 | Two more per-class families through the same table (slot 0x38): two written, 530 clones | 0.82 % | 2018 / 40035 |
| 2026-12-18 | First region batch: 20 leaf functions with loops across the game, 12 matched; the game compiler narrowed to 4.1 b791-b1454 without b894 | 0.84 % | 2030 / 40035 |
| 2026-12-18 | Region 0x005DD000 (cArea...), first batch: 17 of 20 matched | 0.84 % | 2048 / 40035 |
| 2026-12-18 | Region 0x005DD000, second batch: 12 of 20 matched; the float functions stay unfinished | 0.85 % | 2060 / 40035 |
| 2026-12-18 | Region 0x005DD000, third batch without float code: 16 matched, 4 pending | 0.86 % | 2076 / 40035 |
| 2026-12-18 | Region 0x005DD000, fourth batch: 16 of 20 matched; `__aeabi_idivmod` named | 0.86 % | 2092 / 40035 |
| 2026-12-18 | Region 0x005DD000, fifth batch (first part): 11 matched; `__aeabi_memcpy4`, `__aeabi_memclr4` named | 0.87 % | 2103 / 40035 |
| 2026-12-18 | Region 0x005DD000, fifth and sixth batches: 29 of 39 matched | 0.88 % | 2121 / 40035 |
