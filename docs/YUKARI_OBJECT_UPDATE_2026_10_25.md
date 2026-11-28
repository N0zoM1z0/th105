# Yukari Object update, JP1.06a 0x0058DB80

`YukariObject_update_action_state` (primary Object slot `+0x28`) is **6 bytes
from exact** in `exact-first-yukari-object-update`
([YukariObjectUpdate.cpp](../src/characters/YukariObjectUpdate.cpp),
[YukariObjectUpdate.hpp](../src/characters/YukariObjectUpdate.hpp)). It earns
no exact credit yet.

- Callable `[0x0058DB80, 0x00595F34)`: 33,972 bytes. Our callable size,
  instruction stream and register allocation match the target.
- Full payload: 34,800 bytes, 33-entry primary table plus nested tables. The
  contract is in `config/match-units.toml`; all table and remap bytes match.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-yukari-object-update --compare --json
scripts/repo-python build/object-update-work/tools/rawdiff.py exact-first-yukari-object-update 33972 | grep -v 0xf000
```

The second command prints the real byte differences (`0xf000....` lines are
the tool's placeholders for unmapped literals).

## The remaining 6 bytes

Two `jne` targets differ, at `0x0059192E` (851 seq 4) and `0x00592570`
(854 seq 4). Both come from
`if (related_34c->sequence_index_13e != 2) { retire(); return; }`.

In the target, these two jumps go to the retire+`ret` copy at `0x0058DE8A`,
the one that ends case 800's `OUTSIDE` check. Ours go to the shared retire
copy at `0x0058DC26`, which already receives 87–89 other jumps. The two
copies are byte-identical. The question is which one VC8's cross-jumping keeps
for these two blocks.

These spellings were tried with no change: `== 2 ? break`, `else break`,
`if (== 2) break; retire(); return;`. Compiling only cases 800 and 851 in
isolation also gives a different layout, so the choice is not local to
those cases. The next lead is the ordering of retire blocks in the return
label's predecessor list.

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
