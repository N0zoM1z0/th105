# UDP probe and timeout worker

## Inlining the per-peer send closes the match (2026-12-10)

`probe_peer` owns one iteration's lock, report send, counter update and wait.
VC8 inlines it into `0x00416F40` and now uses the native `[EAX+EBX+10]` at
`0x004170A4`. The complete `exact-first-network-probe-thread-linked` replay
is **692/692**, including both loop-alignment instructions, nine relative
and twelve absolute relocation fields. See `build/udp-probe-linked/exact-dec10.json`.

The helper takes the state by reference and binds its address locally.
Using the reference directly or passing a pointer instead restores the
one-byte mismatch. The read-only C2 traces in `build/udp-probe-linked/`
show why: the inlined `vector::operator[]` copy for the slot check moves
from symbol `0x189` to `0x18B`, whose weight `0x1C008` outranks the new
induction variable's `0x1A600`. The counter access still sorts the other
way. This is a source scope for a real operation, not a new call in the
native body. Try wrapping complete operations, not just address
expressions, for the remaining Scenario operand sorts.

## Earlier: one SIB byte left under LTCG (2026-12-08)

`exact-first-network-probe-thread-linked` emits the complete 692-byte worker
with the native aligned GS frame, the ten-byte loop padding at `0x00417046`,
and every call and relocation in place. Only `0x004170A4` differs: the send
loop's first `slot_10 != -1` check uses `[EBX+EAX+10]` where the target uses
`[EAX+EBX+10]`.

- The report is a packed `{opcode, capacity}` view over the shared
  `NetworkUdpPacketStorage`. The capacity is summed directly in the packet,
  as the target's `ADD [ESP+35],EDX` does. An `if/else` store of zero keeps
  the target's immediate store; a conditional expression merges the stores.
- Declaring one `slot` index before `CreateEventA`, shared by both loops,
  fixes the probe-count address `[EBX+ECX+14]`. With per-loop indices, or
  with the declaration after the event, the packet or the loop, both
  addresses are reversed.
- Neutral for the remaining check: a named slot value, an unsigned
  comparison, a peer reference, a reversed comparison and swapped branches.

### Why the SIB byte differs: operand weights

A gdb trace of `c2.dll` during the LTCG link stops at the `MscMergeSort`
call in `OptLeftWeightTree` (`0x10BB6625`). It shows each strength-reduced
peer address as a three-way `OPADD`: the induction variable (IV), the
`_Myfirst` load and the field constant. The sort is by `OptHashNode`:

- IV local: low word = `(symbol << 6) & 0xFFFF`. The send-loop IV is
  symbol 0x28C, giving 0xA300.
- `_Myfirst` load (`OPBASED` over the inlined vector's `this` copy): low
  word = `((symbol << 6) << 8) + 8`, so only the symbol modulo 4 matters
  (0x0008, 0x4008, 0x8008, 0xC008).

The begin-copy symbols are 0x15E and 0x16E in the sum loop, and 0x189
(`slot_10`), 0x198 (endpoint) and 0x1A6 (`probe_count`) in the send loop.
The target order requires the `slot_10` load to outrank the IV while the
`probe_count` load does not. That needs the `slot_10` copy to be ≡ 3 (mod 4).
Shifting every send-loop copy by ±2 before that site satisfies all five
sites.

These numbers are stable. None of these moved them: named temporaries, a peer
reference or inline accessors, a hoisted lock pointer, loop and condition
forms, `sockaddr`-typed `sendto`, or a combined sender+probe TU. Only the IV
numbers moved. Per-loop indices add one copy after `slot_10`. The numbers
are not drawn from `_CurTmpvarSymNum`, which is written once in this
function. `SymAlloc` (`0x10BEF1D0`) recycles freed symbol records and keeps their
old numbers. Even so, linking the UDP initializer as a CIL input alongside
the probe (so other LTCG functions compile in the same link) leaves every
begin-copy number unchanged. These numbers depend neither on the caller's
named locals nor on compile order in the link. The local tracer is `build/udp-probe-linked/ltcg_sort_trace.py`. It replays
the recorded `.link.json` command under gdb and reuses the helper seed in
`build/scenario-command-work/scenario-suffix-global.gdb`.

The comparator now accepts this padding outside compact switches: a
seven-byte `LEA ESP,[ESP+0]` followed by a declared site that ends at an
aligned loop head (`tests/test_linked_pe.py`).

## Observed target, registration and boundary

The original Japanese TH10.5 v1.06a executable has SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
`NetworkWinsock_probe_thread_entry @ 00416F40` owns 692 bytes through RET4 at
4171F1. Body SHA-256 is
`32a4bac3ae247113a2a9e87691983eb8af62126ceaa2a007e38a24ea1e5cabc4`.
Raw CFG traversal reaches 201 instructions /682 bytes, with no indirect jump,
escaped direct edge, overlap or invalid decode. The only skipped range,
417046..41704F, is two alignment LEAs (`8da424000000008d4900`) before the
second peer loop. Those ten bytes remain part of the complete main extent.
INT3 padding separates the preceding and following functions.

The reviewed initializer 412E10 loads native CreateThread from IAT 6C0138 at
412F59. Its third thread setup at 412FA6 pushes this callback, passes the UDP
owner, uses zero creation flags, stores the thread id at owner+70 and records
the returned handle at+6C. The callback independently reads its sole DWORD
parameter from EBP+8, returns EAX 0 and pops four bytes. This is an ordinary
Win32 stdcall thread entry, with no private register interface to invent.

## Complete recovered behavior

`src/network/transport/NetworkWinsockProbeThread.cpp` defines the initializer's existing
`network_udp_service_thread_416f40` symbol. Its method-specific owner view
uses the reviewed native vector and 28-byte critical-section wrappers, and
asserts every selected owner offset and the 32-byte peer width. It does not
change a shared header or another accepted source unit.

The target performs these operations in order:

1. Create an unnamed, initially nonsignaled auto-reset event and retain its
   handle locally. Store packet opcode 4 once. Do this even when running+74
   is initially zero; no new API-error branch is added.
2. While running, snapshot active count+118 and compute the unsigned wait
   duration `500 / (active + 1) + 1`. Start the report DWORD at zero when
   limit+11C is below active, otherwise at limit minus active. Under peer
   critical section+124, iterate the dynamically reloaded vector count;
   for each peer whose signed slot+10 is not-1, add its DWORD+1C. The
   arithmetic wraps as unsigned 32-bit arithmetic. Release the lock.
3. Iterate the current vector count again. Lock+124 separately for every
   slot and preserve the three checked vector accesses on the active path.
   Send five bytes, opcode 4 followed by the unaligned little-endian report
   DWORD, to the active peer's16-byte endpoint. Ignore the send result.
   Postincrement its counter+14; if the old value was at least 10, call the
   real peer removal 413170 while still holding the recursive critical
   section. Release the lock, then wait on the local event for the computed
   duration. Inactive slots only release the lock and skip that wait.
4. Under native endpoint critical section+E4, when state+144 is zero, send
   the same five bytes to primary endpoint+C0. Postincrement counter+D4;
   if its old value was at least 10, set state+144 to 6. Release the lock and
   always perform one more timed wait. Check running only at the outer
   continuation; do not add cancellation checks inside either peer loop.
5. Close the local event and return zero, including when the outer loop
   never ran. The event is separate from the send worker's owner+1E0 event;
   this routine neither publishes nor signals its local handle.

There are five checked peer-vector accesses in total: two in the accumulation
loop and three in the send/counter loop. Vector begin/end are owner+10C/+110,
with 32-byte elements and the native proxy at+108. Receive opcode 4 independently
writes peer+1C and clears its counter+14 at 41D8C7..41D8DF; the matching-primary
path writes owner+DC and clears+D4 at 41D918..41D92B. This corroborates report
feedback and probe-counter roles. The precise meaning of the report value,
limit+11C and state values remains provisional; source names do not establish
a protocol specification.

## Earlier COFF controls

The ordinary `/O2 /GS` COFF unit emitted 664 of 692 bytes, without the
aligned EBP frame, and kept the report in a scalar until the end. A control
using `NetworkUdpPacketBuffer41C` reached 670 bytes, still unaligned, and so
did genuine `/GL` + `/LTCG` links of both controls. The aligned frame came
only after the report moved into the shared eight-byte-aligned
`NetworkUdpPacketStorage`, as described at the top of this note.

## Reproduction

```bash
python3 scripts/audit-candidate-boundaries.py 0x00416F40 --json
scripts/repo-python scripts/build.py --unit exact-first-network-probe-thread-linked --compare --json
```

The origin rule pins the full 692-byte hash, callback operand, CreateThread
IAT load, event IATs, removal call and native sendto thunk IAT operand.
The 2026-12-10 linked comparison adds exact credit for the full body. The
initializer binds the callback by target address; it does not compile the
worker source in its comparison unit.

IDA preflight identifies a different executable and is not used for analysis.
Direct Ghidra independently attests executable/program SHA, base, entry
marker, x86 Windows identity and all mapped .text bytes. The initial project
has no function object at 416F40; a bounded function is created after raw
boundary reconciliation. Owner/peer/vector/critical-section types, complete
692-byte body, ordinary stdcall owner parameter, four-byte stack pop and
32-bit return are saved and checked in a fresh read-only invocation. The
earlier decompiler's aligned-stack aliases and untyped sendto-thunk calls
misrepresent local values, so the raw instructions determine behavior.
Only one Ghidra process runs at a time with 768MiB heap/two CPUs.
