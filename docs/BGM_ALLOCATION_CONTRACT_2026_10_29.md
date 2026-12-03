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

## Acquisition follow-up

Acquisition at `0x004040D0` is still unaccepted. In the wrapper's selected
link it emits the native 401-byte length, but the recycled generation
read/store and lock-exit load order differ. A separate SDK list erase,
`pop_back()` and an explicit generation local recover the normalized
instruction sequence (`build/bgm-release-work/service-erase-pop-local-acquire-diff.txt`).
The next comparison needs all call/data relocations and the shared cleanup
handler, funclet and EH data. The stream constructor already uses its two
actual acquisition call sites as a separate witness.
