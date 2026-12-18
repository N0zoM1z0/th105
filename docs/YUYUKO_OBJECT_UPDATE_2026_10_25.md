# Yuyuko Object update, JP1.06a 0x0056F700

`YuyukoObject_update_action_state` (primary Object slot `+0x28`, cell
`0x006C55EC`) is **canonically exact** under standalone VC8 SP1
`/O2 /GS- /GR /EHsc /MT`:

- Callable `[0x0056F700, 0x00577CE6)`: 34,278 bytes, SHA-256
  `5c6d0bac072dda180fac2f0d65b1f444381257ec8940d330e781cbd906052e8d`.
- Full payload `[0x0056F700, 0x00577FF4)`: 35,060 bytes, SHA-256
  `606cd3d61fb4798f134297a76237c045d28ee45f215f9be95bfdb1984b24d7de`
  (16 tables, 121 destination words, 291 remap bytes, `8bff`/`90`/`8d4900`
  alignment).

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-yuyuko-object-update --compare --json
```

Source: [YuyukoObjectUpdate.cpp](../src/characters/yuyuko/YuyukoObjectUpdate.cpp) and
[YuyukoObjectUpdate.hpp](../src/characters/yuyuko/YuyukoObjectUpdate.hpp).

## What closed it

The previous source was a dense `AT()/F()/B()` offset-macro hypothesis
(about 490 normalized hunks). In order of impact:

1. **MI typed view.** `YuyukoObjectUpdateView : YuyukoLifetimeBase (+0x330,
   retire()) , YuyukoAttackBase (+0x000)`, as for Remilia. The owner gets its
   own typed view; `dispatch_character_wave_handle` is an owner member.
2. **Per-case footers.** Each top-level case ends with
   `if (advance_frame()) retire(); return;`. No post-switch footer and no
   cross-case `goto` labels. One case had its final `break;` inside braces and
   silently lost `advance_frame()`; check every case ending after such rewrites.
3. **Positive-polarity fades.** `#define FADE(t,d) if (a >= t) a -= d; else
   { retire(); return; }`, and `if (a > 15) {...} else { retire(); return; }`
   for `jbe` sites. The negative form left 13 inline retire+`ret` copies
   (74 `ret` against the target's 62) and blocked the sibling fade tail merges.
   This was worth about 20 hunks and fixed every case's size.
4. **No local copies of `params_340` or `facing_104`.** Deleting
   `float *heading = params_340;` lets VC8 make its own `mov reg, edi` copies
   and reloads. Deleting the twelve `unsigned int facing = ...;` temporaries
   before `spawn_unparented` and passing `static_cast<unsigned char>(facing_104)`
   directly aligned the whole-function register allocation. That one edit took
   154 raw hunks down to 3.
5. **`for (int count = 0; count < N; ++count)` spawn bursts** instead of
   `int count = N; do { ... } while (--count != 0);`. The emitted loops are
   identical, but this fixed the last two x87 `fld [374]; fadd [f8]` operand
   swaps (848 and 855) through global float coloring.

The smaller fixes are all ordinary source spelling that follows the target:

- Write inclusive guards to match the immediate: `cmp 0xf; jl` is `>= 15`, not
  `> 14`. For shorts, `cmp ax, 1; jl` is `>= 1`, not `> 0`.
- `velocity_y_f8 = velocity_x_f4 = 0` emits `fst [f4]; fstp [f8]`.
- Out-of-line null branches are written `if (related_34c != 0) { ... } else
  FADE(5, 5);`. Fade-ins are written `if (a <= 245) a += 10; else a = 255;`.
- Product order `lookup_cos(...) * params_340[1] * facing_104 + base` emits the
  `fmul [p+4]` straight after the call.
- `int angle = static_cast<int>(x) % 360;` computed once gives the target's
  `idiv`. Testing `angle % 360` twice gave magic-multiply code.
- `time_counter_144 >= params_340[1]` loads `time` first. The reverse spelling
  reverses the `fcompp`.
- Read the owner action directly (`owner_348->action_id_13c > 49 && ... < 150`).
  A `short action` local becomes an unsigned range check.
- 815 seq 0 duplicates its fallback block in source: an `==` chain for actions
  520..523, an inner frame check, and the same `word_364 = 1; ...` body in both
  `else`s. VC8 keeps both heads and merges only their tails.
- In 811 seq 0..3, an `if/else` instead of an early `break` makes seq 12's
  `MOVE()` host the shared tail. 848 tests `owner->frame_index_140 == 0` in each
  sequence case, and 854 picks the spawn layer with two `SPAWN`s in an if/else.

Diagnostics used per-case normalized instruction diffs plus a register-
normalized view. A rebuild takes about 4 seconds, so trying one edit per
build was cheap.
