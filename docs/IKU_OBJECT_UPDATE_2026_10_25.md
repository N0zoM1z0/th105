# Iku Object update, JP1.06a `0x00632C30`

`IkuObject_update_action_state` (`0x00632C30`, primary Object slot `+0x28`,
vtable cell `0x006C64CC`) is **canonically exact** in
`exact-first-iku-object-update`
([IkuObjectUpdate.cpp](../src/characters/iku/IkuObjectUpdate.cpp),
[IkuObjectUpdate.hpp](../src/characters/iku/IkuObjectUpdate.hpp)) under standalone
VC8 SP1 `/O2 /GS- /GR /EHsc /MT`:

- **Callable code** `[0x00632C30, 0x0063AF81)`: **33,617** bytes (33,614
  reachable code bytes + 3 internal alignment bytes at `+29,645..+29,648`),
  SHA-256 `138baaf0eb38d0e9c40e3dbace9bf7c89ca77bcd520f01a01d79d5ba29368ddf`.
- **Complete 25-table switch payload** `[0x00632C30, 0x0063B30C)`: **34,524**
  bytes (907 metadata bytes: 25 jump tables, 176 destination words, 199 remap
  bytes, `8d4900` and `90` alignment), SHA-256
  `7c578a068ac0dac2e594bcadcf05671ced799940e8c730f0998c9657bd04525a`.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-iku-object-update --compare --json
```

## Changes that closed the root

Starting from the nonexact MI typed-view rewrite (~305 constant-normalized
hunks, `-213` B), the following target-backed source fixes closed all 31
action-state segments to zero byte differences:

1. **Fade and range polarities.** Added `FADEGT(t, d)` (`color_a_113 > t`) for
   sites that emit `jbe` instead of `jb` (`802`, `812`, `815`, `816`, `817`,
   `852`, `853`, `857`, `898`, `910`), restored exact inclusive/exclusive bounds
   across `810`–`910`, added the missing `if (ENTRY(3)) retire();` footer in
   `818`, and matched branch polarities (`related_34c != 0`, `word_364 == 0/1`,
   `y_f0 >= 150.0f`, `<= 405.0`, `byte_184 == 0`) in `801`, `802`, `818`, `852`,
   `859`, `900`, `920`, and `930`.
2. **Natural control flow and tail-merge hosts.** Removed the `iku815_*` goto
   web in `815`, unfactored `(seq == 1 && frame >= 13) || (seq == 1 && frame >=
   7)` in `815`, and split combined `if (emit_repeated(...) || ...)` guards into
   separate `if` statements in `813` (`c5`) and `815` (`c0`/`c1`/`c3`/`c4`).
   Splitting those guards moved the shared `STEP()`/footer host from `c0` to
   `c5` in `813` and `c4` in `815`, closing both actions completely.
3. **Spawn calls, loops, and difficulty switches.** Replaced `int layer = ...`
   ternaries with two `if`/`else` spawn calls (`802`, `816`, `817`, `853`,
   `857`, `910`), converted `do`/`while` spawn bursts in `850` and `910` to
   `for (int n = 0; n < N; ++n)`, and ordered all five `switch
   (g_match_identifier)` blocks (`900` `c2`, `910` `c0` ×3, `920` `c2`) as
   `case 3, 2, 1, 0`.
4. **Alias locals removed.** Removing synthetic alias locals (`short a`/`action`,
   `bool end`, `double y`/`y_now`/`next_y`/`owner_y`/`sine`, `signed char
   skill`, `unsigned char facing`, `float dx`/`dy` intermediates, `int lo/hi`)
   snapped all 48 packet-array stack slots (`sub esp, 0x258`) and resolved the
   `860` `fild`/`fld` schedule automatically.
5. **x87 `fadd` operand order (`817` `c3`, `818` `c4`, `850` `c4`, `910` `c2`).**
   Binding `double scale = scale_x_11c; SCALE(scale + field_370);` preserves
   target `fld [esi+0x11c]; fadd [esi+0x370]` at all four sites (the same VC8
   idiom proven on `Iku_dispatch_action_state_vslot28` `0x00620920`).
6. **`case 900` hoisted `fldz` vs `fld [6.0f]` (`0x00638FFD`).** Tracing
   `c2.dll:0x10B581F0` (`HoistEnterLoads`) showed that it walks the `case 900`
   footer's predecessor list `[0x639758 + 8]` and hoists
   `LiveIn(footer) ∩ LiveOut(pred)` to the common dominator `0x638FF6`,
   appending each float-constant `ENTERLOAD` (`kind == 7`) in visit order.
   Writing `case 0` as `if (related_34c) { ... } else { SCALE(...); ... } break;`
   (one shared post-`if`/`else` exit instead of an early `break;` inside `if`)
   re-links `case 0` ahead of `case 2` in the footer's predecessor list,
   hoisting `0.0f` before `6.0f` and matching `0x638FFD` (`fldz; cmp eax, 7;
   fld [6.0f]`) and all nine `fstp st(0)`/`fstp st(1)` sites in `case 900`.
7. **Switch payload validator.** `scripts/coff_switch_payload.py` now permits
   VC8's flag-preserving scalar `fld dword ptr [disp32]` scheduled between `cmp`
   and `ja` in `case 900` (`+25,554`), with positive and negative unit tests in
   `tests/test_coff_switch_payload.py`.

## Scope notes

The original full `IkuObject` class layout and translation unit remain unknown;
the exact comparison covers the complete 33,617-byte callable and 34,524-byte
switch payload against pinned JP TH10.5 v1.06a.
