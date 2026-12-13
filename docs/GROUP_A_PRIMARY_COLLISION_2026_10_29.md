# Group-A versus primary collision, 0x0046B940

Bind a reference to the first object's signed-byte count before checking the
opposing primary box, and accumulate the hit separately in the descriptor and
plain-box branches. VC8 SP1 merges the two result updates while preserving the
native allocation: EBP carries the context, and BL carries the loop index.
The plain-box branch reuses EBX for the separating gaps and reloads the index
from the first argument's former stack slot. The count reference does not
read the byte before the null-primary guard; the loop still reloads the count
at each comparison.

Both source properties matter. Moving the result update into each branch
without the early count binding emits 197 bytes with 61 differences. The count
binding alone recovers the eager ESI load but emits 193 bytes and still spills
`this`. Together they reproduce all **197 bytes**, including the three-byte
skipped alignment instruction at `0x0046B97D` and the calls to
`0x0046B7B0` and `0x0046B3B0`. See
`build/final-review/primary-{collision-accumulator-flow,conditional-join}.log`.

The accepted unit is `exact-first-group-a-primary-collision`:

```sh
scripts/repo-python scripts/build.py --unit exact-first-group-a-primary-collision --compare --json
```

The complete canonical SHA-256 is
`85ed2b3aae25817a15189dd4b28b698617c2566fd9b433ccecec6af1cb545d9b`.
The direct caller `0x0046DA10` replays 285/285, including its call at
`0x0046DACC`. Both geometry-provider units also replay, including the
248-byte descriptor test and 139-byte extent accumulator. Results are in
`build/final-review/*-primary-exact.json`.

## Target behavior

The primary-box pointer at `second+0x32C` gates the traversal and is read
again each iteration. The signed count at `first+0x1AF` bounds a signed-byte
index into the 16-byte boxes at `+0x204` and the descriptor pointers at
`+0x304`. A non-null descriptor invokes the shaped-box test. Otherwise four
wrapping DWORD subtractions give the separation gaps; bit 31 of their AND
selects extent accumulation. Every hit is ORed into the result. Both exits
pop eight bytes. There is no EH or switch table in this extent.

## Earlier controls

Caching the opposing pointer across calls was too short. Reading the
original pointer on each iteration, loading the descriptor before forming
the box, and using unsigned gap arithmetic recovered the core calculations.
The last nonmatching build still kept the index in BL through plain-box
arithmetic and spilled `this`. The read-only `Color` trace confirmed that
choice before local register assignment
(`build/final-review/primary-color-roles/color-primary.log`).

Keeping the real callees visible to LTCG with the public ABI reproduced
that same mismatch despite exact helper bodies. Letting LTCG specialize the
member through its real resolver instead changed the entry to ESI/EDI plus
a stack slot and `RET 4`; the target takes ECX and two stack arguments with
`RET 8`. Neither link was needed for the final COFF match.
