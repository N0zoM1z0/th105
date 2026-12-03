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
