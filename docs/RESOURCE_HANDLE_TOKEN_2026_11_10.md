# Resource-handle token lookup

`CHandleManagerLookupView::lookup_token_417800` matches 196/196 plus the
full 79-byte cleanup handler, funclet, FuncInfo and unwind map. The
existing wave-handle-gain graph already generates the native state store
and EAX receiver for checked `vector::at`. The cleanup destructor must
keep its observed ordinary ECX entry. Its emitted 13-byte body also
matches the shared lock destructor at `0x00401870`.

The lookup copies the four-byte packed argument with `memcpy` into a real
`ResourceHandleToken`, avoiding a struct access through an unrelated
integer lvalue. VC8 eliminates the copy and reads the low and high words
directly from the argument at `0x00417852` and `0x00417870`, as in the
target. The checked generation/slot policy and lock lifetime are unchanged.

An isolated linked build of the same source has a different save schedule
and emits 195 bytes. Separately instantiating the checked accessor in that
isolated graph also changes the GS handler. Neither is needed in the
actual caller context.

```bash
scripts/repo-python scripts/build.py --unit exact-first-wave-handle-gain --compare --json
```

The gain caller still matches 109/109. Its actual lookup call at
`0x00401D2B` and the title-resource release call at `0x00404DB7` reach
the same target. Reports are in `build/text-texture-match/`.

## Use the same unwind ABI in the Design link

The sprite renderers call the real `CHandleManager4::lookup_token` in the
CSV/Design link. Its 196-byte main body already matched, but LTCG put the
receiver of `ScopedTextureTokenLock::~ScopedTextureTokenLock` in EAX, so the
unwind action began with `lea eax,[ebp-0x10]` instead of the native ECX form.
Preserving the ordinary member entry restores the 8-byte action and the
complete 13-byte release body at `0x00401870`. The Design vtable comparison
now verifies both bodies, 79 EH bytes and their named relocations. Changing
the funclet back to EAX is rejected.

The same lookup and cleanup match beside the 107-byte binder in the merged
CSV link. The five sprite/gauge render bodies, the checked map insertion
and erase proofs, and all previously exact CSV and donor comparisons
retain their bytes. See
`build/design-current/goal-design-native-render/final/lock/`.

## The checked pointer-vector range path

The exact lookup calls the stock checked `vector<void *>::at` at
`0x00417881`. Its 95-byte target at `0x00417A90` keeps the private EAX
receiver and all four call sites. The range failure at `0x0040A8A0` matches
the complete 117-byte body, its 79-byte cleanup graph, the typed
`out_of_range` metadata and the static CRT throw. Together with lookup and
release, the Design link checks 421 callable bytes and 158 EH bytes.
The [byte-vector specialization](INPUT_TRACKED_KEY_2026_11_04.md#ranges-in-the-merged-csv-context)
also matches the shared range-failure contribution in the merged static
link. Neither specialization requires a source ABI declaration.

## BGM handle lookup

`BgmLoadManagerView::lookup @ 0x00404330` has the same check and cleanup
shape with the BGM manager's field offsets. Splitting the integer with a
shift kept the whole value in EBX across the bounds checks. Copying it
into the typed token lets VC8 read each word where needed and restores
the two native epilogues. The ordinary ECX lock destructor provides the
shared cleanup entry.

`exact-first-bgm-master-gain` matches lookup 196/196 plus 79 cleanup bytes
and its actual volume caller 284/284. The load-service, playback-worker
and four previously accepted stream-lifetime roots also replayed.
