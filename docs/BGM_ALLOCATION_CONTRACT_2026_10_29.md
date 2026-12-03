# BGM handle allocation contract

`BgmAllocationServiceView::allocate_handle @ 0x004036C0` is exact 28/28
in `exact-first-bgm-service-lifetime`. Keeping the genuine checked stream
pointer accessor in a separate `/Ob0` CIL input changes the acquisition
receiver from ECX to the native EDI. The service wrapper itself needs
no further source change.

The wrapper zeroes the hidden result cell before the call at `0x004036D0`,
passes the token by reference, ignores the returned stream pointer and
returns its own result-cell pointer. Acquisition writes separate slot and
generation words to the stack argument and returns a pointer from the
checked stream vector. These are distinct result types.

```bash
scripts/repo-python scripts/build.py --unit exact-first-bgm-service-lifetime --compare --json
```

The four playback roots replayed, as did the existing stream and service
lifetime roots. The linked wrapper comparison and its actual acquisition
call are in `build/origin-anchors/linked-unsigned-list-growth/proof.json`.

## Acquisition and stream construction

Acquisition at `0x004040D0` matches 401/401 through the exact wrapper,
plus its 27-byte handler, 8-byte funclet, 36-byte FuncInfo and 8-byte
unwind map. The separate SDK list erase lets `pop_back()` retain the
native call and stack slot. Reading the generation into an unsigned local
moves the word read before checked indexing. The normal ECX lock
destructor preserves the original cleanup entry.

The allocator's fresh and reused paths call the exact 89-byte stream
constructor at `0x00404160` and `0x00404231`; both actual sites are
verified in the same linked unit.
