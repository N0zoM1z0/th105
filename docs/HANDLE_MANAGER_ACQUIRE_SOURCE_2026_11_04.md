# Resource handle manager acquisition

The native `0x00405090` is the game resource manager's token-acquisition
policy. The wave loader, title texture loader and text texture wrapper call the
same body. It locks the manager, selects a fresh or recycled slot, advances a
16-bit generation (wrapping to one), publishes the token, updates the checked
container structures and returns the stable slot. The existing ordinary source
is `WaveLoadManager64::acquire` in `src/audio/WaveServiceLoad.cpp`.

Acquisition matches 364/364 through the exact wave loader's private EDI
call at `0x00401B0E`. The separate checked vector accessor establishes
that register choice. For list erase, ordinary COFF leaves a separate
8-byte result slot. The same SDK method in a separate `/Ob0` CIL input
lets LTCG overlap its result with temporaries in the fresh branch,
restoring the native `0x14` allocation. The ordinary unsigned-vector
provider keeps the generation append in ECX. Reading the generation into
a local before checked indexing reproduces the recycled-slot store.

The complete 79-byte cleanup surface also matches: 27-byte GS handler,
8-byte funclet, 36-byte FuncInfo and 8-byte unwind map. Preserving the
cleanup destructor's independently observed ECX entry restores the
funclet. Its 13-byte body matches the shared target at `0x00401870`.

Replay with `scripts/repo-python scripts/build.py --unit
exact-first-wave-service-load --compare --json`. See
`build/wave-gain-alignment-work/formal-wave-acquire.json` for the complete
body, relocations, and cleanup comparison. The original nominal type and
translation unit are unknown.

`linked_wave_pointer_back_origins.py` validates the actual source and native
wave-root/acquisition/deque-back call graph and pins the full native acquisition
hash. It proves the deque helper's origin independently; it does not establish
full acquisition equality, actual concurrent execution, allocation failures
or exception behavior. The allocator's full comparison is separate from
this deque origin proof.
