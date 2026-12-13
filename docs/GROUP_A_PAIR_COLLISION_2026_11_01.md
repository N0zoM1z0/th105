# Group-A/B collision traversal

Bind a single reference to the **second** object's signed count before the
outer loop and use it in both inner loops. This puts the ESI save and the
second-argument load after the first count comparison but before its branch.
It does not read the second count in the prologue: the generated code still
loads the byte at each inner comparison. Both `0x0046BB10` (A/B) and
`0x0046BCA0` (B/B) now match **398/398 bytes**, including all helper calls and
in-body alignment. Binding only the first count leaves the old 22-byte
residual; splitting the hit update by branch is unnecessary. See
`build/final-review/pair-arm-owned-accumulation.log`.

The full A/B body is `[0x0046BB10,0x0046BC9E)`, SHA-256
`d588b612c1745b00bfaed71261f0175426f2219bb9dd26558a796ad94da9fefc`.
Both predicates use ECX and two stack arguments and return with `RET 8`.
The 285-byte resolver `0x0046DA10` still matches, including its A/B call at
`0x0046DAD7`. Both accepted object responses (`0x0046C9E0` and `0x0046CA80`)
still match at 147 and 542 bytes. The separate `0x0046C930` response keeps
its two-byte WORD load residual. Complete comparisons are in
`build/final-review/*-pair-exact.json`.

```sh
scripts/repo-python scripts/build.py --unit exact-first-group-a-pair-collision --compare --json
scripts/repo-python scripts/build.py --unit exact-first-group-b-pair-collision --compare --json
```

## Layout and traversal

The exact preparation routine `0x0045C500` establishes the signed counts at
`+0x1AF/+0x1B0`, five group-B boxes at `+0x1B4`, five group-A boxes at
`+0x204`, descriptor storage at `+0x254/+0x2A4`, the primary box at `+0x2F4`,
and five descriptor pointers per group at `+0x304/+0x318`.

The outer test selects the first descriptor's path. The first descriptor
is read again at `0x0046BB83` and `0x0046BB9E` at the actual call sites, not
cached across the inner loop as in the old source. Two descriptors call
`0x0046BA10`; one calls `0x0046B7B0` with the shaped box first. Plain boxes
AND four wrapping DWORD separations and use bit 31 to gate accumulation
at `0x0046B3B0`. Result accumulation never exits early. Declaring the second
plain box pointer before the first gives `OptLeftWeightTree` the operand
order seen in the target.

## Earlier controls

A volatile parameter read put ESI in the entry block but moved its load
*before* the count comparison. An early value snapshot also moved the count
load away from the comparison. Keeping the real callees visible in CIL did
not change the ordinary body's 22 residual bytes. Private specialization
with the real callers changed the entry ABI. The count reference recovers
the intended schedule without any of those changes.
