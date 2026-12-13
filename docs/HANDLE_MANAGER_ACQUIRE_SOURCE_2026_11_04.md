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

## The Design loader reaches the same private entry

At `0x0040B190`, the Design loader passes its token to the private EDI
entry. Capturing the recycled generation after `pop_back` and before the
checked subscript reduces the linked acquisition from 50 to 12 differing
bytes out of 364 in the controlled CSV link. The same 12 bytes remain in
the real merge. The two six-byte ranges
start at `0x004050F6` and `0x0040517B`. VC8 advances the WORD generation
load ahead of the slot store in both branches. Passing the counter by
value or reference through an inline helper and copying the slot with
`memcpy` leave that order unchanged. Moving the acquisition to a separate
CIL input, with or without separate checked `at` and `erase` providers,
is also neutral. A control that gives `CHandleManager4` the actual SDK
members and removes the receiver cast keeps both differences, even with
an implicit polymorphic prefix. The text texture entry in the same merge
has the same two residuals. See `build/design-rectangle-live/acquire-ltcg-owner.log`
and `build/design-rectangle-live/acquire-owned-fields.log`.

### The wave caller explains the store-order split

In the exact wave link, `acquire` writes into the caller-owned return slot.
Using a real `ResourceHandleToken` member of the four-byte wave result, in
place of its cast from a packed DWORD, retains the native store order.
Moving just the token to a local and packing it into the return slot instead
reproduces all twelve texture differences at the same two addresses. This
happens whether the pack is directly after `acquire` or at the return.
The standing wave unit still matches all 364 bytes and 79 EH bytes; the
storage controls compare the instruction stream with its relocation fields
held out. See `build/design-rectangle-live/wave-token-alias-control.log` and
`current-wave-acquire.json` in the same directory.

The native `load_texture` and `create_text_texture` both pass a local, at
`0x00404CA3` and `0x00404D12`. Do not change them to write the output early.
Join the wave and texture callers around one real acquisition owner and see
whether the public wave result prevents the scheduling change in that link.

The Design acquisition replays ten direct calls, four absolute references,
four INT3 bytes and the complete 79-byte cleanup. Preserving the SDK append's
ECX receiver in the configured links fixes the caller's register operand.
In the merge, both the 110-byte generation append (`0x0040DCF0`) and its
143-byte checked insert (`0x0040DEE0`) match. The smaller CSV link still
specializes the insert call, leaving four bytes in the append. Retaining
the insert and `_Insert_n` interfaces in a control also matches both bodies.
The wave unit remains the exact authored witness for the acquisition itself.
See `build/design-rectangle-live/{acquire-verified,acquire-merged,acquire-public-uint-insert-n}.json`.

`linked_wave_pointer_back_origins.py` validates the actual source and native
wave-root/acquisition/deque-back call graph and pins the full native acquisition
hash. It proves the deque helper's origin independently; it does not establish
full acquisition equality, actual concurrent execution, allocation failures
or exception behavior. The allocator's full comparison is separate from
this deque origin proof.
