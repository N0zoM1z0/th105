# Descriptor and group-B collision predicates, JP1.06a

## Shape-pair predicate `0x0046BA10`

The 252-byte function matches in `cross-v106a-hit-geometry`, with canonical
SHA-256 `3be2cc0099c532a34618e3294822af7e05ae13518319cfa40a2a0570b49e247f`.
The two-return `RET 16` body ANDs the four coarse separations and uses bit 31
to gate five short-circuited calls to the point predicate `0x0046B8B0`. These
test the second shape's two box endpoints and two descriptor-offset points,
and the first shape's initial point. A hit calls the 110-byte descriptor
extent accumulator `0x0046B5E0` and returns 1.

The same-TU helper context matters: the isolated candidate only emitted 232
bytes. The original signed comparison also let VC8 combine the last AND
into a TEST. The explicit bit-31 test restores the native instructions.

## Group-B pair traversal `0x0046BCA0`

The complete 398-byte predicate matches in `exact-first-group-b-pair-collision`,
with canonical SHA-256
`16e4c866f3f10ab7056cc41a4e7d29389a94e62799d33384c1d00b406e146e4b`.
The [shared second-count reference](GROUP_A_PAIR_COLLISION_2026_11_01.md)
restores the native eager ESI save and argument load in both pair predicates.

Both counts are signed bytes at `+0x1B0`. Each object has five group-B boxes
starting at `+0x1B4` and five descriptor pointers at `+0x318`. The original
source candidate cached the first descriptor across calls; the native loop
reloads it at both call sites. With two descriptors it calls `0x0046BA10`;
with one it calls `0x0046B7B0` with the shaped box first. Two plain boxes
use the bitwise sign of the four separating gaps before calling
`0x0046B3B0`. Both loops accumulate every result and the entry returns with
`RET 8`.

```sh
scripts/repo-python scripts/build.py --unit cross-v106a-hit-geometry --compare --json
scripts/repo-python scripts/build.py --unit exact-first-group-b-pair-collision --compare --json
```

## Historical call-chain check

Before byte exactness, a bounded execution comparison exercised the two
shape roots (`0x0046B7B0` and `0x0046BA10`) through their real point and extent
helpers. All 8,192 cases agreed on returns and the complete owner state,
including cases with extreme signed coordinates. All five short-circuit
point calls were reached. This checked the wrapping-arithmetic correction;
the byte-exact comparison above is the acceptance evidence.
