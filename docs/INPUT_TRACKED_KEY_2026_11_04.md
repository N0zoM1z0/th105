# Input tracked-key registration

> [!NOTE]
> **Status update (2026-12-31):** `initialize_scene_resources` (`0x0043E2E0`,
> 3,722 bytes) is exact in `exact-first-scene-resource-bootstrap`. The note
> below keeps the results and names of its own date.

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

## Ranges in the merged CSV context

The exact input update at `0x0040A550` reaches the byte vector's `_Xran`
through the jump at `0x0040A5DE`. The merged link uses the real static CRT
throw instead of the standalone DLL thunk. It preserves the 266-byte
update and the 202-byte registration entry without changing either source.

The configured input unit now uses `/GS`. Its two exact callers, 126-byte
insert, 37-byte fill, 462-byte growth and 78-byte allocator retain their
full comparisons. In the static merged image the byte-vector and
[Design pointer-vector](RESOURCE_HANDLE_TOKEN_2026_11_10.md#the-checked-pointer-vector-range-path)
specializations both match the native `_Xran` at `0x0040A8A0`: 117 bytes,
three calls, five HIGHLOW fields, 11 INT3 bytes, 79 EH bytes, and the typed
`out_of_range` throw metadata. All 45 CSV range regions and the previously
exact merged peers stay exact. See
`build/design-current/goal-design-native-render/ranges/shared-xran.json`.

Without own alignment, `/OPT:ICF` folds the Design handle and rectangle
specializations into the 117-byte body as well. With the two aligned entries
retained in the [merged proof](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md#retain-the-two-native-vector-range-frames),
the same linker instead makes two distinct groups, just as the target
requires for these calls. The configured link still uses `/OPT:NOICF`; the
folded control only checks these helpers. See
`ranges/design-aligned-partition.log` under the same work directory.

## Reproduction

`exact-first-input-state-update` verifies the full registration body and all
six call relocations. The input-state update remains 266/266 and qualifies the
shared `_Xran` helper through the native throw, imported CRT and exception
metadata. The input-cluster constructor, source getter, initial press and
reset also replayed. Reports: `build/tracked-key-work/formal-*.json`.

## Recover the one-word growth frame without shrinking the register saves

`_Insert_n` at `0x0040A920` now matches **462 callable bytes and two alignment
bytes**. The exact 126-byte `insert` calls it at `0x0040A836`. The growth body
keeps all 12 calls, both `_Ufill` sites and three `RET 12` exits.

With both fills outlined and `_Xlen` visible in CIL, the growth function
inherits eight-byte alignment and also provides it to `_Xlen`. VC8's
`MdmFixFrameAlignment` reserves an extra word, giving 470 bytes. Putting
the real `_Xlen` in COFF removes that outgoing alignment edge. Alone, this
allows VC8 to delay the EBP and EDI saves. Keeping a `const_iterator` view
of the insertion position retains inherited alignment without making the
growth function a provider, so the saves stay at entry and its local is
reserved with `PUSH ECX`. The compiled length-failure body here is 105 bytes;
the native 123-byte `0x0040AAF0` is matched in the [BGM link](VECTOR_XLEN_ORIGIN_2026_11_03.md).

Keep the existing-capacity append on the SDK single-element construction
path. Both growth sites instead call the same 37-byte `_Ufill`. A direct
uninitialized-fill call in that helper becomes a 22-byte `memset` wrapper;
a countdown with a reference to the source in the loop keeps the native
byte load. Initialize the countdown before the cursor to recover the two
entry moves in order. The 202-byte registration, 266-byte input update and
78-byte allocator (including its `bad_alloc` graph) stay exact.

```sh
scripts/repo-python scripts/linked_byte_allocator_origins.py
```

The command builds only `exact-first-input-state-update` and writes the
proof to `build/origin-anchors/linked-byte-allocator.json`. The frame and
fill controls are in `build/byte-growth/cont51-{frame-fix,xlen-coff-frames,xlen-fill-entry}.log`.
