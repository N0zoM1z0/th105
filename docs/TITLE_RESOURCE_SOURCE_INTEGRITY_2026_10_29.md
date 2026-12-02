# Title resource source-integrity correction

Both Title resource entries now have independent ordinary C++ acceptances:

| Address | Function | Complete bytes | Selected unit/provider |
| --- | --- | ---: | --- |
| `404C90` | texture load | 99 | `exact-first-csv-file-loading`, `TitleResourceLoad.cpp` |
| `404D70` | texture release | 115 | `gpt-web-design-base-cleanup`, `TextureHandleRuntime.cpp` |

The load acceptance was recovered on December 2; release was recovered in the
real design-cleanup context on November 1. See the
[selected loader context](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#selected-context)
and the canonical `matches.csv` rows for reproduction commands.

The target is original Japanese 1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Native body hashes are
`e1e7a44481f2af11e1217f3b250c9170f0855b87c9063a8b643f510ed5fe7917`
and `84ceca2dfdde55fc4ff7e0e10ee9071de7ba4ac9aa34367baf0f090e1ba76e03`.

## Historical withdrawal

On October 29, the earlier 99/115-byte matches were withdrawn because their
providers were naked assembly transcriptions. Byte equality did not make those
authored source reconstructions. The later ordinary C++ acceptances above
replace those withdrawn rows; the withdrawal is no longer the current status.
Historical source remains in Git.

The natural load acquires a token/cell, zeroes the cell, calls the bitmap loader,
recycles on failure and publishes the result. Normal member declarations let
C2 select private manager protocols. Release keeps the zero-handle guard,
eight cache cells, typed COM release and token recycling.

Earlier 93-byte load and 119-byte release contexts were failed controls, not the
selected providers. `TitleResourceRelease.cpp` remains an alternative probe;
its old nonexact result must not be confused with the accepted release in
`TextureHandleRuntime.cpp`.

The separate 167-byte manager-release acceptance at `405200`, reconstructed
through `NetworkUdpPacketHandleManager64::release`, remains independent. The
withdrawn Title assembly never supplied its genuine source witness.
