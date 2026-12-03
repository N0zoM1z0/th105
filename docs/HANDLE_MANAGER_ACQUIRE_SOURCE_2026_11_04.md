# Resource handle manager acquisition

The native `0x00405090` is the game resource manager's token-acquisition
policy. The wave loader, title texture loader and text texture wrapper call the
same body. It locks the manager, selects a fresh or recycled slot, advances a
16-bit generation (wrapping to one), publishes the token, updates the checked
container structures and returns the stable slot. The existing ordinary source
is `WaveLoadManager64::acquire` in `src/audio/WaveServiceLoad.cpp`.

The native body is 364 bytes and uses a private EDI receiver. A separate
SDK checked slot accessor keeps that call out of line and recovers EDI
in the exact wave loader's link. The allocator emits 371 bytes in this
graph. Also keeping the list erase call out of line reaches 364 bytes,
but changes local allocation and leaves differences after the erase.
The original nominal type and translation unit are still unknown.

`linked_wave_pointer_back_origins.py` validates the actual source and native
wave-root/acquisition/deque-back call graph and pins the full native acquisition
hash. It proves the deque helper's origin independently; it does not establish
full acquisition equality, actual concurrent execution, allocation failures
or exception behavior. See [the wave loader note](WAVE_SERVICE_LOAD_SOURCE_2026_10_31.md)
for the selected linked graph and its strict comparison.
