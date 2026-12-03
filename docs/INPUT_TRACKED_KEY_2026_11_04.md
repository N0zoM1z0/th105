# Input tracked-key registration

`InputStateTableStorage::add_tracked_key` at `0x0040A6C0` matches all 202
bytes of Japanese TH10.5 v1.06a. It scans the checked byte vector and appends
only a missing key. Its 13 direct calls are all in the still-nonexact scene
bootstrap, starting at `0x0043EE3B`.

Aligning the real scan index to eight bytes restores the entry frame. The
last difference was the receiver for byte-vector `insert`: compiling a whole
`/Ob0` provider left the call out of line but pushed the receiver. The actual
VC8 explicit instantiation in `src/library/TrackedKeyVectorInsert.cpp` uses
`noinline` only on that member. LTCG then passes the receiver in EAX at
`0x0040A77C`, with the original four stack arguments and no source ABI change.
The linked wrapper keeps this choice out of the ordinary input-cluster build,
which still emits the five previously identified template witnesses.

`exact-first-input-state-update` verifies the full registration body and all
six call relocations. The input-state update remains 266/266 and qualifies the
shared `_Xran` helper through the native throw, imported CRT and exception
metadata. The input-cluster constructor, source getter, initial press and
reset also replayed. Reports: `build/tracked-key-work/formal-*.json`.

A separate bounded comparison reaches the actual VC8 `insert` body through
the registration call. The body at `0x0040A7F0` reproduces 126/126 including
its five call relocations and is classified as compiler-generated.
The `_Insert_n` edge at `0x0040A836` reaches `0x0040A920`; that next
body remains in review. The existing 78-byte allocator and 37-byte fill
helper also replay in the new CIL context. See
`build/tracked-key-work/formal-byte-insert-witness.json`.

The following `_Insert_n` body emits 461 versus 462 bytes. The original uses
one entry stack word and calls `_Ufill` twice; the current image has two frame
words, one `_Ufill` call and a direct byte store in the grow path. Explicitly
outlining the real `_Ufill` instance, including in a separate CIL module, did
not change that body. See `build/tracked-key-work/byte-insert-n-diff.txt`.
