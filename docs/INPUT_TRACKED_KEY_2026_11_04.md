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
The `_Insert_n` edge at `0x0040A836` reaches `0x0040A920`, now identified as
compiler-owned. The existing 78-byte allocator and 37-byte fill helper also
replay in the stock CIL context. See
`build/tracked-key-work/formal-byte-insert-witness.json`.

## Growth needs both `_Ufill` calls and a one-word frame

The shipped body is 462 bytes, followed by two `INT3` bytes. It receives the
value reference in EAX, pops 12 bytes on all three exits, and calls `_Ufill`
at `0x0040A9E7` and `0x0040AA6E`. The configured link emits 461 bytes and
replaces the first fill with a direct byte store.

Declare the same out-of-line specialization to the input and insert TUs.
Changing only the insert TU leaves the stock `_Ufill` definition from the
input TU in use. With both TUs participating, the **470-byte** growth control
recovers the native instruction sequence, graph and 12 named calls except
for the extra frame word: `sub/add esp,8` instead of `push/pop ecx`, with
14 stack operands shifted by four. The 37-byte `_Ufill` matches, but the
tracked-key registration then incorrectly calls it in the single-byte append
fast path. See `build/byte-growth/cont45-qualified-layout.json`.

Calling the SDK uninitialized fill directly in that fast path and advancing
from the saved placement pointer preserves the exact 202-byte registration
and the 126-byte insert. With only the two growth call sites left, VC8 instead
reduces the outlined `_Ufill` to a 22-byte `memset` wrapper and changes its
private argument locations. A construct-per-element countdown keeps the
native call locations and 470-byte growth shape but emits a 42-byte fill.
The frame does not shrink with a one-element snapshot, four-byte alignment,
or removal of the eliminated catch paths. Keep the configured source and
revisit the shared fill's visibility and the extra frame word separately.
Probe results are in `build/byte-growth/cont45-{closed-fill,algorithm,fill-loops}.log`.
