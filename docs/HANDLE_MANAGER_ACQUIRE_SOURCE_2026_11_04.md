# Resource handle manager acquisition

The game build now uses a concrete `CHandleManager<IDirect3DTexture9 *>`
for textures. The `--resource-tokens` check still requires the original
single shared entry. The current VC8 merge emits a separate texture acquire
body, with the two six-byte store-order differences described below; the
wave acquire and the three selected callers still match. The CSV range
replay runs without this extra check unless `--resource-tokens` is supplied.

## Original merged context

One private acquisition entry now serves the same four callers as the
original Japanese 1.06a executable: wave load `0x00401B0E`, title texture load
`0x00404CA3`, text texture creation `0x00404D12`, and the Design loader
`0x0040B190`. The merged CSV link reaches the shared source in
`src/assets/TextureTokenAcquire.cpp` (now
[WaveHandlePool.cpp](../src/audio/WaveHandlePool.cpp)) from all four sites. Its complete EDI
entry at `0x00405090` matches **364 bytes**, ten direct calls, four absolute
fields, four INT3 bytes, and **79 EH bytes**. The three smaller callers match
224, 99, and 111 bytes respectively. The shared release `0x00405200` matches
167 bytes, and the lock destructor `0x00401870` matches 13.

```sh
scripts/repo-python scripts/compare-csv-range-insert.py --build-merged
scripts/repo-python scripts/compare-csv-range-insert.py --merged-image build/csv-range-merged/merged.dll --resource-tokens
```

The first command builds and compares; use the second to replay the existing
image. See `build/design-rectangle-live/shared-wave/selected-merged-proof.json`.
The standalone wave unit also matches the caller and acquisition, including
its full cleanup. The checked vector accessor and list erase retain separate
CIL boundaries there. Ordinary COFF erase leaves a separate eight-byte result;
the CIL erase lets VC8 overlap it with fresh-branch temporaries, restoring the
native `0x14` frame. The 91-byte deque `back` remains a compiler exclusion.

## Why the shared owner matters

The wave load gives `acquire` the caller-owned return slot through a real
`ResourceHandleToken` member of its four-byte result. Texture callers correctly
use locals. With only local consumers, VC8 schedules each generation WORD
load before the slot WORD store. Moving the wave token to a local in the same
four-caller link reproduces all twelve differences at `0x004050F6..0x004050FB`
and `0x0040517B..0x00405180`. Keeping the wave return slot restores both stores
without changing the texture callers. See `shared-wave/{exact-joined,local-joined}.json`
under `build/design-rectangle-live/`.

The generation append keeps its ECX receiver. In the merge, the 110-byte
append `0x0040DCF0` and 143-byte checked insert `0x0040DEE0` match as well
(`selected-merged-append.json` in the same directory). The smaller CSV link
still specializes the insert call. The Design loader itself retains its 53
stack-displacement differences; matching its callee did not change the frame.

## Give the texture service a typed token member

The texture service's `0x84`-byte runtime view now contains the real
`TextureTokenManager` at offset zero, followed by eight cached bindings at
`+0x64`. Title and text loads, lookup, and release use that member rather
than casting the enclosing object to a different class. The 31 canonical
CSV hashes are unchanged. The full merged loader matches the standalone
payload, including the seven jump words and 120 EH bytes; its only remaining
differences are the same 53 stack displacements. The shared acquisition and
all four call edges still replay exactly. See
`build/design-rectangle-live/typed-manager-17/{merged-loader,merged}.json`.

## Native resource-manager lifetime types

The separate wave and texture lifetime sources now use the global
`CHandleManager<T>` template, with the original argument types. The linked
tables at `0x006D6994`, `0x006D699C`, and `0x006D69AC` name
`CWaveBuffer *`, `CDSBuffer *`, and `IDirect3DTexture9 *` respectively.
The three complete vtable/RTTI graphs match **392 bytes and 27 HIGHLOW
fields**. Both global startup paths, the three manager constructors and
their cleanup graphs, and all three normal and deleting destructors retain
their exact comparisons. The resource deque cleanup also remains exact.

See `build/resource-lifetime-cont16/` for the three scoped lifecycle
comparisons, `rtti.json`, and `resource-deque.json`.
