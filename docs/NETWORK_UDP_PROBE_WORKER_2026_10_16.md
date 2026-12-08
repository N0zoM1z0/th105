# UDP probe and timeout worker

## One SIB byte left under LTCG (2026-12-08)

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

`src/network/NetworkWinsockProbeThread.cpp` defines the initializer's existing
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

## Source controls and remaining frame question

The selected ordinary VC8 `/O2 /GS` source uses only the five transmitted
bytes. It emits 664 bytes against the 692-byte target, with every selected
COFF relocation resolved. The first difference is the frame prologue:
source reserves 14 bytes without aligned EBP; target aligns ESP to eight,
reserves 434 bytes and stores its GS cookie at frame+430. Source additionally
keeps the report in a scalar through accumulation, then serializes it into
the five-byte message. Target writes and accumulates directly in its local
packet payload. Original local type/capacity, lifetime and TU context remain
unknown. No buffer enlargement or inert local is used to fit the frame.

A separate control reuses the genuine RTTI-backed `NetworkUdpPacketBuffer41C`
type and its payload+1C. It emits 670 bytes with a428-byte frame and still
has no aligned EBP frame. Pool storage establishes that type elsewhere; it
does not establish that this callback used the same local type.

Both controls also compile with `/GL` and complete genuine `/LTCG
/NODEFAULTLIB` links against the actual ordinary-COFF
`NetworkWinsockPeerRemoval.cpp`, pinned VC8 runtime/WS2_32 libraries and
attested data/IAT bindings. The source calls the actual peer-removal view;
there is no synthetic callee, executable ABS binding, stub or forced
unresolved link. These resolved controls retain 664/670-byte RET4 bodies and
the same unaligned frame shapes. Function extents alone establish their
nonexactness. They are diagnostic controls, not accepted linked match units
or a full canonical replay of their native CRT GS global. No backend or
comparison permission changes are needed. These results explain neither
the target frame nor its original storage ownership, and do not prove that
LTCG is required.

## Reproduction and saved analysis

```bash
python3 scripts/audit-candidate-boundaries.py 0x00416F40 --json
python3 scripts/build.py --unit cross-v106a-network-winsock-probe-thread --json
python3 scripts/compare-unit-object.py cross-v106a-network-winsock-probe-thread build/match-units/CrossV106a_NetworkWinsockProbeThread.obj --json
```

Its packet is `build/network-udp-service-facts.json`. The strict whole-function
comparison intentionally returns 1 for 664/692 nonexact. Fresh build provenance is
independently checked against the current source/object hashes and unit input
digest. The known-type
COFF control is `build/network-udp-service-known-packet-compare.json`; resolved-link
extent results are `build/network-udp-service-linked-comparisons.json`, with
commands, tool pins, source hashes and data bindings in the two
`build/network-udp-service-linked-*.diagnosis.json` files.

The origin rule pins the full 692-byte hash, callback operand, CreateThread
IAT load, event IATs, real removal call and native sendto thunk IAT operand.
One game function moves from review to authored/source-present, with no
new exact credit or compiler/library exclusion. No accepted unit shares a
changed source/header/flag, so verification is limited to this new unit.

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
