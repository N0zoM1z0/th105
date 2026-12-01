# Battle outcome path B source, 2026-11-03

> [!NOTE]
> **Resolved (2026-12-01, commit `5e3464fa`)**: `CollisionContext_try_outcome_path_b`
> (`0x0046D610`) is now **canonical exact (542/542 bytes)** in
> `exact-first-outcome-path-b` (using direct `if / else` compound subtraction
> matching exact sibling `try_outcome_path_a`). The notes below are kept as
> historical investigation context.

The existing `CollisionContext::try_outcome_path_b` source is now tracked individually. The native callable at `0x46D610` is 542 bytes, SHA-256 `450e7afc48c3a42457f273e7d649db337ddc8595af95fc1a44e2bd6071b5d898`, with 153 decoded instructions and three `RET 8` exits. The exact dispatcher calls it at `0x46D94E` and `0x46D976`; that dispatcher and the exact sibling path A both freshly replayed.

The source covers the target's conditional scratch reset, nonlethal quantity adjustment, terminal gates, counters, result publication, facing, event and effect updates. Its dataflow is preserved independently of the exact sibling; a shared caller does not establish equality.

A separate `exact-first-outcome-path-b` probe compiles the existing source to 530
bytes versus native 542. The first canonical mismatch is offset 180 and involves a
register choice; the function remains nonexact. The separate unit leaves the
existing two-function exact unit usable. No source rewrite, forced register,
partial-byte or exact-byte credit was added.

## Counter amount promotion, 2026-11-06

Native `0x46D6E5` zero-extends the frame's 16-bit amount, doubles the resulting register when bit `0x400000` is set at `0x46D700`, and only truncates when the counter is stored at `0x46D704`. The source now keeps the amount as an unsigned integer through this arithmetic instead of truncating after doubling. Both produce the same stored low 16 bits; this change expresses the observed native intermediate rather than a claimed gameplay correction. VC8 removes its extra 16-bit truncation after doubling. The complete candidate is 526 bytes versus 542 native, first mismatch +180; its register allocation and branch layout still differ, so no exact credit is claimed.

## Signed depletion snapshots and return layout, 2026-12-01

The depletion gate compares two **signed 16-bit** snapshots. Observed target
`0x46D71C` is `cmp ax,bp`, followed by signed `jge` at `0x46D71F`.
The previous source saved `before` as `unsigned short`, promoting it to a
nonnegative `int` when compared with the signed counter. For example, old counter
`-2` and raw amount `0xFFFF` produce wrapped counter `-1`: the native comparison
does not enter the terminal path, but the old source compared `-1 < 65534` and
entered it. The source now keeps both snapshots as `short`.

Under VC8 SP1 `/O2 /GS-`, loading the widened amount before its 16-bit zero test
removes an extra promotion inside the branch. Computing a separate wrapped
`short after` before storing the counter keeps the raw subtraction in a register
and gives `before` its native EBP lifetime. This reproduces the two distinct
terminal calls, all three `RET 8` exits, and every branch destination at its
native offset. The complete candidate is now **542 bytes**, versus 532 in this
session's initial build (the older 526-byte report predates the current inputs).

The strict comparison still differs at **29 byte positions**. Its first mismatch
is `+0xF4` (`0x46D704`): the candidate normalizes AX and tests it before storing
the counter; the target stores first, then normalizes and tests. The other
differences are ECX/EDX/EAX rotations in the result-publication and effect tail
from `0x46D736`. These remain the next source-shape questions.

Reproduce with:

```bash
scripts/repo-python scripts/build.py --unit exact-first-outcome-path-b --compare --json
scripts/repo-python scripts/build.py --unit cross-v106a-outcome-path-a --compare --json
```

Path A remained exact at 530/530 bytes and the dispatcher at 446/446 (the
disposable `build/outcome-b-work/` trial outputs were deleted once path B
reached canonical exact in `5e3464fa`).
Target observations came from the hash-verified raw PE disassembly; no analyzer
session was used.

Direct field compound subtraction, a 32-bit saved counter, a ternary delta,
chained assignment, and returning a field snapshot from a small helper all
retained a memory subtraction or merged the two terminal tails. A boolean
helper outlined unless forced inline and still failed the complete comparison.
Keeping the wrapped result only in the field also lost the native return layout.
None of these trial helpers or source variants is selected.
