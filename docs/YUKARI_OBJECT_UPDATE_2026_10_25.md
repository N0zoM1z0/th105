# Yukari Object update, JP1.06a 0x0058DB80

`YukariObject_update_action_state` (primary Object slot `+0x28`, cell `0x006C596C`)
is **canonically exact** under standalone VC8 SP1 (`/O2 /GS- /GR /EHsc /MT`) in
`exact-first-yukari-object-update`
([YukariObjectUpdate.cpp](../src/characters/yukari/YukariObjectUpdate.cpp),
[YukariObjectUpdate.hpp](../src/characters/yukari/YukariObjectUpdate.hpp)).

- **Callable code** `[0x0058DB80, 0x00596034)`: **33,972** bytes (33,972 reachable),
  SHA-256 `8b43493cedfa766b141c4834245b7a8c2d68a63900d0da6734657ba3dde5678e`.
- **Complete 20-table switch payload** `[0x0058DB80, 0x00596370)`: **34,800** bytes
  (828 metadata bytes: 20 tables, 157 destination words, 200 remap bytes),
  SHA-256 `d809538c763402e688b3a7ebf53c58ab67ebec0ac5e552b745495947c334ee64`.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-yukari-object-update --compare --json
```

## What closed the final 6 bytes (`0x0059192E` and `0x00592570`)

Two `jne` targets in `case 851 seq 4` (`0x0059192E`) and `case 854 seq 4`
(`0x00592570`) differed only in which of two byte-identical `retire(); return;`
copies they jumped to (`0x0058DE8A` in case 800's `OUTSIDE` check vs `0x0058DC26`
in case 800 `seq 0`).

Tracing `c2.dll`'s `TailMergeLabel` (`0x10B306C0`), `TryTailMerge` (`0x10B307E0`),
and `CanFoldBranch` (`0x10B30D90`) under `winedbg --gdb --no-start` showed why:

1. `0x0058DC26` precedes `0x0058DE8A` in `L_ret`'s predecessor list, and both
   keep `saved_bytes == 0` because full-block `CanFoldBranch` merges bypass the
   `> 20`-byte threshold without incrementing `saved_bytes`.
2. `CanFoldBranch` returns `TRUE` for a conditional `je` (`op=0xf`) only when
   `je`'s target label is the **immediately following** tuple after `jmp L_ret`.
3. With flat early returns (`if (related_34c == 0) { retire(); return; } ... if
   (related_34c->sequence_index_13e != 2) { retire(); return; } break;`), the
   second `je` jumped directly over `{ retire(); return; }` to the immediately
   following `break;` label, so `CanFoldBranch == TRUE` let `0x0058DC26` absorb
   both jumps before `0x0058DE8A` was tried.
4. Rewriting `case 4` in `851` and `854` as:
   ```cpp
   if (related_34c != 0) {
       x_ec = related_34c->x_ec;
       y_f0 = related_34c->y_f0;
       if (related_34c->sequence_index_13e != 2) {
           retire();
           return;
       }
   } else {
       retire();
       return;
   }
   break;
   ```
   places the `else { retire(); return; }` block (`related_34c == 0`, which still
   folds into `0x0058DC26`) between `if (sequence_index_13e != 2)` and `break;`.
   Both `0x0059192E` and `0x00592570` then fold into `0x0058DE8A` (`0f 85 56 c5 ff ff`
   and `0f 85 14 b9 ff ff`), closing the root to 0 byte differences.

`scripts/coff_switch_payload.py` also needed two flag-preserving scheduled
instructions between `cmp` and `ja` added to its allowlist: `lea ebp, [ebx + 2]`
(`case 811`, `+3123`) and `mov ebx, 2` (`case 854`, `+18121`), with unit coverage
in `tests/test_coff_switch_payload.py`.

Unsuccessful trials kept for reference: `== 2 ? break`, `else break`,
`if (== 2) break; retire(); return;`, `case 800` `OUTSIDE` `if/else` (+380 B),
negative fade in `case 800` (-168 B), `/Ob1` (unchanged), and `/Ob0` (-704 B).

## What closed the rest

The checklist from the [Yuyuko note](YUYUKO_OBJECT_UPDATE_2026_10_25.md)
applied unchanged: MI typed view, per-case footers, positive fades, no
`facing` or `params_340` local copies. Yukari added these findings:

- **Owner `0x7ac..0x7b8` is a `float[4]` array** (`bridge_7ac[4]`). Declared
  as four scalar floats, VC8 reloaded `owner_348` and `params_340` after every
  store into them (+35 B in 821). As an array, VC8 treats the element stores
  as non-aliasing, matching the target.
- **Both `switch (g_match_identifier)` blocks (930, 940) are written
  `case 3, 2, 1, 0`.** The target lays them out in that order; the jump table
  still maps 0→20, 1→10 and so on.
- **Return blocks the target sinks are written as `if (ok) {...} else
  {...; return;}`**: 850/853 `owner->frame_index_140 <= N`, 851
  `byte_184 > 0`, 820 `owner->word_7a6 >= 1`. Plain early-return `if`s stay
  inline.
- **Duplicated source bodies VC8 merges itself:** 800 seq 0/1/2, 826/910
  "rise" tails, 851/854 head checks (two guarded copies of the same
  `select_sequence(3)` block).
- **Three-term exits.** 826/910 write `(a != X && a != Y) || (a == X && seq
  != 0) || (a == Y && seq != 0)`; the target tests each action again.
- **Spawn facing parameter is `unsigned char`** (as in Yuyuko).
- **Smaller spellings:**
  - `FADEGT` (`a > t`, for `jbe`) for 821's fades.
  - `byte_184 != 0 ? 2 : 1` in 811.
  - `float dx = ...; float distance = fabs(dx);` in 851.
  - Flat owner checks in 999.
  - Inclusive guards (`word_174 <= 0`, `>= 15`, `>= 600 && <= 689`, ...).
