# Class sample programs: expected results

These are the 20 sample programs collected from the class. Every program is loaded at address `00`, and the PC starts at `00`.

**Conventions**
- All values are hex. "Screen" means what is written to `FF`.
- "Steps" is the number of instructions executed, counting the final `C000` (HALT). If your simulator counts differently, adjust the column.
- Registers not listed are `00`. Memory cells not listed contain the loaded program or `00`.
- The IR at the end is `C000` for every program that halts normally.
- Suggested file names are in the first column. Rename `program (N).txt` to `classNN_*.txt`, because spaces and parentheses are awkward when piping input in PowerShell.

## How to run one

Input file contents (always end with `5`):

```
0
tests/<file>
00
3
0
1
5
```

For a program that must be rejected, use `0`, `tests/<file>`, `00`, `4`, an empty line, then `5`. Memory must stay all `00`.

## Summary

| # | Suggested file | Status | Screen | Key registers / memory | Steps |
|---|---|---|---|---|---|
| 1 | class01_add_and_mask.txt | Ready | `01` | R1=0A R2=0B R3=0C R4=15 R5=21 R6=0F R7=01 | 9 |
| 2 | class02_countdown_3.txt | Ready | `03 02 01` | R0=00 R1=00 R2=FF | 15 |
| 3 | class03_countdown_5.txt | Ready | `05 04 03 02 01` | R0=00 R1=00 R2=FF | 23 |
| 4 | class04_countdown_5.txt | Duplicate of 3, skip it | same as 3 | same as 3 | 23 |
| 5 | class05_add_5_3.txt | Needs cleanup | none | R0=05 R1=03 R2=08, mem[10]=08 | 5 |
| 6 | class06_conditional_jump.txt | Needs cleanup | none | R0=01 R1=01, mem[10]=01 (jump taken) | 5 |
| 7 | class07_and_xor_or_add.txt | Ready | `10` | R0=06 R1=07 R2=08 R3=02 R4=08 R5=01 R6=07 R7=09 R8=10 | 12 |
| 8 | class08_or_and_rotate.txt | Needs split + cleanup | none (see below) | A: R2=3F. B: R0=80 | A: 5, B: 4 |
| 9 | class09_or_0A_0B.txt | Needs cleanup | none | R0=0A R1=0B R2=0B, mem[00]=0B | 5 |
| 10 | class10_even_odd_memory.txt | Ready | `00` | R0=00 R1=00 R2=01 R3=00 (jump taken) | 8 |
| 11 | class11_arith_logic_store.txt | Ready | `0F` | R0=0A R1=05 R2=0F R3=03 R4=03 R5=02 R6=11, mem[F0]=0F mem[F1]=03 mem[F2]=11 | 12 |
| 12 | class12_or_6_8.txt | Ready | `0E` | R0=06 R1=08 R2=0E | 5 |
| 13 | class13_or_8_9.txt | Needs one fix (`//`) | `09` | R0=08 R1=09 R2=09 | 5 |
| 14 | class14_add_and_and.txt | Needs split | none (see below) | A: R2=0E. B: R2=05 | A: 5, B: 5 |
| 15 | class15_multiply_4x3.txt | Ready | `0C` | R0=00 R1=04 R2=0C R3=FF R4=00 | 20 |
| 16 | class16_multiply_4x3.txt | Needs cleanup | `0C` | R0=00 R1=04 R2=00 R3=0C R4=FF | 20 |
| 17 | class17_odd_even_char.txt | **Rejected as written** (`CO00`) | none | memory all `00` | 0 |
| 18 | class18_add_3_4.txt | Ready | `07` | R0=03 R1=04 R2=07 | 5 |
| 19 | class19_or_0F_30.txt | Ready | `3F` | R0=0F R1=30 R2=3F | 5 |
| 20 | class20_multiply_4x3.txt | Ready (same logic as 16) | `0C` | R0=00 R1=04 R2=00 R3=0C R4=FF | 20 |

"Ready" means the file only has comments, blank lines and valid instructions, so the loader should accept it as is.

## Problems in the files

**Rejected by the loader as written**
- **17**: the two halt lines are `CO00` with the **letter O**, not `C000`. The loader must reject it, like `bad02_bad_character`. If you fix both lines to `C000`, the program runs: R1=0B, R3=01, jump not taken, screen `4F`, 8 steps. Keep it as a rejection test or as a valid test, but not both.
- **5, 6, 9, 16**: the files contain prose, boxes or a header that is not a `;` comment, so every such line is an invalid instruction. Put `;` in front of the prose, or delete it. In 16, the ID lines and the "Did you verify..." text at the end also need `;`.
- **8**: has a prose header, and the line `20250167-20250171-...` starts with `2025`, which a lenient loader would read as a valid instruction (`2025`). Comment out or delete the header.
- **13**: the first line starts with `//`, not `;`. Change it to `;`.

**Two programs in one file (8 and 14)**
The files hold two programs one after the other. If you load the whole file at `00`, the first `C000` stops the run and the second program never executes. Split each into two files.
- 8A: `200F 2133 7201 3202 C000` gives R2=3F. 8B: `2001 A001 3000 C000` gives R0=80 (01 rotated right once).
- 14A: `2007 2107 5201 3200 C000` gives R2=0E and mem[00]=0E. 14B: `200F 21A5 8201 3210 C000` gives R2=05 and mem[10]=05.

**Programs with no screen output**
5, 6, 8, 9 and 14 store to a memory address other than `FF`, so the screen stays empty. This is correct. The comments in 8, 9 and 12 say "screen" but 8 and 9 write to `00` or `02`. The result is in memory, not on the screen.

**Programs that overwrite their own code**
- 8A writes `3F` to address `02`, where the `2133` instruction was. 8B writes `80` to address `00`.
- 9 and 14A write to address `00`.
These stores happen after the overwritten instruction has already run, so the result is unaffected. The memory display will show the new value there instead of the original opcode byte.

**Other notes**
- **9**: the comment says the result is 10, but `0A OR 0B = 0B` (11 decimal). The expected memory value above is `0B`.
- **10** reads memory address `20`, which is empty (`00`), so the number is treated as even and the screen shows `00`. To test the odd path, load the program, edit memory `20` to `01` with menu option 1, then run it. The screen should show `01`.
- **2, 3, 4** use `B006` (R0 compared with itself) as an unconditional jump back to `06`.
- **16 and 20** are the same program. **3 and 4** are identical files. One of each pair is enough, so you can keep the others as duplicates or drop them.
- **Lowercase hex** in 9 and 14 (`c000`, `200f`, `21a5`): your loader should accept it. If it rejects lowercase, note that as a FAIL for those files.
- **No space before `;`** in 13 (`2008;Load...`): this is valid, because only the first four hex digits count.

## Counts

- Files: 20. Unique programs: 22, because 8 and 14 each hold two and 3/4 are the same.
- Valid as is: 1, 2, 3, 7, 10, 11, 12, 15, 18, 19, 20. Needs a small fix first: 5, 6, 8, 9, 13, 14, 16, 17.
- If you add these on top of your existing 21 tests, put them in `tests/` and add this README next to `README_expected_results.md`.
