# BGM stream constructor, JP1.06a

402820 is canonical exact 89/89, SHA256
124de7ed11ac64ee0b724656f9ceda7d2c77920d2324cc8a6a82c62de04d49f8.
The allocator at 4040D0 now matches 401/401 plus its full cleanup surface,
and [the allocation wrapper](BGM_ALLOCATION_CONTRACT_2026_10_29.md) matches
28/28. The constructor matches through both calls in the exact allocator.

## Actual object ownership and the recovered subobject

The native pool allocates 1378 bytes at 40414B. It calls 402820 at 404160 for a fresh
allocation and at 404231 when reusing an existing nonnull slot. The helper
initializes a string at 0, CDSBuffer at 24, gain/timing/state and linked-stream fields.
Its native receiver is EAX with RET 0; the ordinary C++ constructor acquires that
private convention naturally inside the genuine allocation/placement-new CIL.
No source calling-convention or register instruction pretends to express EAX.

A raw independent caller 402A00 computes ESI=stream+30 at 402A1B and calls the
reviewed Ogg open function 418A10 at 402A1E. Two PCM paths also pass stream+30 to
418B70. This proves that the two zero stores at 30/34 belong to the existing
OggDataSource reader/stream-size prefix, not two unrelated stream-body fields.
Its recovered 1310-byte layout includes the real Vorbis/loop/format fields.
The initializer-facing adapter only initializes reader and stream_size; it does
not claim that the original source had a derived class. Unknown 1340..134B bytes
remain untouched, as do start/target/master gain and the unobserved 1374 tail.

Flat body assignments and flat initializer-list assignments emit the same wrong
ordering: gain FSTP before the 30/34 stores. The actual Ogg member constructor
places those stores before gain publication and closes the whole 89-byte body.
No dummy lifetimes, alignment, padding for codegen or redundant writes are used.
The 1378 extent and member offsets are independently asserted against allocation
and consumer evidence; opaque unaccessed ranges are not extra stack storage.

## Canonical relocation and private-entry qualification

The sole address-bearing instruction publishes the member CDSBuffer table 6D6D44.
The existing full eight-byte anchor contains initialize 418310 and scalar deletion
4182A0; its primary RTTI names CDSBuffer. The generated CIL table independently
has the corresponding two functions, actual source-class RTTI, read-only storage,
unique CIL ownership and no extra executable third slot. The code field has its
actual HIGHLOW relocation. The table is not manually written in source.

The comparator freshly verifies the complete allocator body and its EH in
this image. Both reachable constructor calls must be present and in the
same order at `0x00404160` and `0x00404231`. The original exported-allocator
control established the constructor's private ABI but did not reproduce
the allocator itself.

```bash
scripts/repo-python scripts/build.py --unit exact-first-bgm-service-lifetime --compare --json
```

`src/audio/BgmStreamAllocation.cpp` contains the manager's allocation and
`src/audio/BgmStreamLifetime.cpp` contains the stream constructor. Both are
used in the game and comparison links. See [the allocation note](BGM_ALLOCATION_CONTRACT_2026_10_29.md)
for the token and checked-container boundaries.
