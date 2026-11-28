# Iku Object update, JP1.06a 0x00632C30

`IkuObject_update_action_state` (primary Object slot `+0x28`, 33,617-byte
callable, 34,524-byte full target per the old ledger) is **source-present,
nonexact, and in progress** in `exact-first-iku-object-update`
([IkuObjectUpdate.cpp](../src/characters/IkuObjectUpdate.cpp),
[IkuObjectUpdate.hpp](../src/characters/IkuObjectUpdate.hpp)).

## Current state

The old `AT()/F()/B()` offset-macro source is converted to the MI typed view
used by Yuyuko and Yukari. One `IkuUpdateFighterView` covers both
`owner_348` and `target_170`, because the source selects between them with
`?:`.

These rewrites are already applied:

- Positive-polarity fades (49 inline sites converted).
- `velocity_y_f8 = velocity_x_f4 = 0` store order.
- Inclusive guard spellings.
- `for` loops in place of the increment `do`/`while` loops.
- No `params_340` pointer aliases.
- The 812/852 `iku_ground_*` gotos replaced by inline bodies.

The constant-normalized per-case diff went from 436 hunks to about 305. The
callable is −213 B.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-iku-object-update
CONSTNORM=1 scripts/repo-python build/object-update-work/tools/casediff.py exact-first-iku-object-update summary
```

## Next steps

1. **Packet-array stack slots.** VC8 assigns address-taken `float[3]` locals
   to stack slots in **first-use order**; declaration order does not matter
   (checked with a three-array probe). 813 and other cases still use a
   different array than the target at some sites. Map each spawn site's target
   frame slot and rename arrays so that the first-use order reproduces the
   target layout. The frame must stay at 48 arrays (`0x258`).
2. **Remove the remaining locals that only alias fields or arguments.** These
   are the `short a`/`short action` copies of `owner_348->action_id_13c`, the
   `unsigned char facing` ternaries, and `double y = y_f0` where the target
   does not spill. Locals changed whole-function register allocation in
   Yuyuko.
3. **Rewrite 815's goto web (`iku815_*`) as natural per-sequence bodies.**
4. **Tail-merge hosts.** The shared retire and 800's footer are hosted late
   in ours and early in the target. Expect this to settle once 1–3 are done.
5. Then work through the per-case diffs as in the
   [Yukari note](YUKARI_OBJECT_UPDATE_2026_10_25.md).

The private probe project `.analysis/iku-vslot28-20261002` predates this
rewrite.
