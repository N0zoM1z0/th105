# UDP rejection and endpoint-list source recovery

The receive TU defines two authored helpers: rejection at `0x00415B90`
(122 bytes) and endpoint-list handling at `0x00415C10` (315 bytes). Both now
match with their complete cleanup EH.

## Endpoint vector growth and range erase

The exact endpoint-list handler now also reaches a fully matched checked
`std::vector<NetworkReceiveAddress16>` chain. `push_back` at `0x00416160`
(127 bytes) calls `insert` at `0x00416290` (137), which calls `_Insert_n`
at `0x004165F0` (**567**). Range erase at `0x00416320` (125) and five
move/fill/copy helpers also match: **1,204 callable bytes** and **60 alignment
bytes** across nine native bodies. Both const and mutable copy instantiations
match the same native body at `0x00416950`.

Stock growth emits 585 bytes in the receive link: both in-place moves inline
into copy calls. As with the 32-byte peer vector, using const sources for
reallocation leaves the SDK's mutable `_Umove` out of line for the two
in-place edits. Making all sources mutable while outlining `_Umove` instead
outlines both reallocation copies and emits 537 bytes. The selected inline
specialization is shared by the receive and connection-start CIL inputs.

Replay the growth's 14 calls, nine padding bytes, catches at `0x00416771`
and `0x0041677D`, and 177 EH bytes through the real receive-loop link:

```sh
timeout 95s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-network-rejection --json
timeout 30s nice -n 19 scripts/repo-python scripts/compare-network-endpoint-growth.py
```

All five existing authored entries remain exact. The linked receive request
is byte-identical to its previous candidate after replay, still 23 differences
out of 1,355. The endpoint allocator has a [separate proof](LINKED_ENDPOINT_ALLOCATOR_2026_11_01.md).

## Endpoint list: exact in the receive-loop LTCG link (2026-12-09)

`0x00415C10` is **exact (315/315)** in `exact-first-network-rejection`. The
receive loop, acceptance, rejection and lock destructor stay exact. Four
changes were needed:

- **Keep `push_back` out of line.** The target calls `vector::push_back` at
  `0x00416160`, as the COFF compile does, but LTCG inlined it and then
  realigned the frame. `NetworkWinsockReceiveLinked.cpp` now instantiates it
  `noinline`, next to the existing range `erase`.
- **Compile the other callers as CIL.** `NetworkWinsockConnectionStart.cpp`
  calls the same `push_back` and `erase`. As a COFF input it made both symbols
  externally referenced, and LTCG then kept the standard ECX receiver. The
  target passes `push_back`'s vector in ESI and pushes `erase`'s vector. With
  that source in `linked_cil_sources`, LTCG uses the target's transport.
  `start_connection` is listed in `preserve_public_members`, because its real
  second caller (`CMenuConnect_finalize_message` `0x004425D0`) is outside the
  link. Without it LTCG folds the receive loop's constant arguments
  (0, 0, 0, 0xFFFF) into `start_connection`.
- **Clamp the count with a conditional expression.** `count > 4 ? 4 : count`
  gives the target's register choice (packet in EBX, count in EBP).
  `if (count > 4) count = 4;` and three other spellings swap the two.
- **Pass the packet as a plain pointer.** The old `ReceiveEndpointListView`
  wrapper is a memory object, so VC8 loaded it only after
  `EnterCriticalSection`. A pointer parameter is loaded at entry, as in the
  target. The function now has external linkage (the linked comparator
  requires its map owner to be the unit's CIL object), and its loop-head
  filler `0x00415C6D` is declared in `alignment_sites`.

The flag that decides the transport is bit `0x2000` of `[sym+0x20]`, which
`MdmAllowFlexParams` (`0x10C59420`) checks. A scratch link shows that it marks
an externally referenced symbol (an exported root has it), not an explicit
instantiation: a `noinline` explicit instantiation has no such bit.

## Observed behavior and boundaries

The canonical Japanese 1.06a receive loop calls rejection at 41DAEA after its
opcode 7, four-byte payload and state 3 gates. The helper uses ESI for the UDP
owner and one stack packet pointer, returning with RET4. It locks callback
member +84, invokes virtual slot +4 with packet DWORD +0 if callback +80 is
nonnull, sets state +144 to 9, then unlocks. All 35 instructions / 122 bytes
are reachable. Complete body SHA256:
`ae62a5f7d4885b130e65630893135dd3df77835c188955e3f3c1c52bea30e9ca`.

Opcode 8 instead requires a 68-byte payload and calls 415C10 at 41DB02.
This helper uses EDI owner and one stack packet pointer. Under endpoint lock
+E0, signed count is clamped only above four. A current address/port repeated
in those entries returns early. Otherwise it copies the old endpoint to +4C,
selects packet entry zero even when count is nonpositive, sets marker +148 to
FFFFFFFF, erases the endpoint vector's complete iterator range, appends count
entries, then sets state +144 to 2. Do not add a nonnegative-count guard.

The native range erase at 415D06 retains begin/end iterator checks. The old
source's clear() omitted these operations; it now uses erase(begin(), end()).
The full 315-byte extent includes the three-byte alignment LEA at 415C6D and
an early-return cleanup branch after the main RET4. No padding is waived.
Complete body SHA256:
`232bf915cc0c440bbc53b8d9f606e3fc93456875053a427e324062edec2e2e6d`.

Both helpers have native one-state cleanup EH. Rejection selects handler
6BD688 / FuncInfo 6E3C5C; endpoint-list selects 6BE128 / 6E4860. The complete
27-byte handlers are recorded as symbol-owned address bindings for ordinary
COFF comparison. This binding alone does not prove compiled EH equality.

## Fresh source results

Ordinary COFF rejection has 12 differences in EH-state store scheduling.
The [exact linked unit](NETWORK_REJECTION_FULL_EH_2026_11_01.md) replays the
entire body and cleanup with the ECX guard destructor and the real switch
caller.

Endpoint-list is 400/315 in ordinary COFF and 515/315 in the current linked
unit. A separate member-only `noinline` instantiation of the real VC8
`vector::push_back` restores the native call boundary, reducing the linked
body to 312 bytes, but passes the packet in ECX and emits `ret` instead of
`ret 4`. Adding `/Ob0` to just the provider restores the stack packet and
`ret 4` at 317 bytes, but moves the owner from EDI to ESI. At the append call,
it also passes the vector on the stack and the entry in EAX, the reverse of
the target's stack-entry and ESI-vector arrangement. Outlining `erase` as
well gives 315 bytes with the wrong `ret`. Outlining the real single-element
`insert`, splitting off `_Uninit_fill_n`, or exporting the actual connection
caller did not change the 312-byte control's entry or return ABI. See
`build/receive-loop-work/endpoint-push-trial.py`.

The ordinary `cross-v106a-network-winsock-receive-thread` unit retains
the exact 14-byte thread entry and 25-byte guard constructor. The 148-byte key
and 33-byte checked-access controls still replay and remain in origin review.

Reproduce the ordinary unit:

`scripts/repo-python scripts/build.py --unit cross-v106a-network-winsock-receive-thread --compare --json`

## Adjacent negative controls

The UDP owner's actual peer/send contexts and ordinary CIL tree
instantiations still emit a 341-byte destructor versus native 333. The packet
pool destructor remains 98-byte exact. A fresh known-packet shutdown control
still emits 150 versus 149 and lacks the target's aligned EBP frame; the
native minimum opcode source remains selected. These are bounded negatives,
not exclusions from future target-backed reconstruction.

## 2026-11-01 endpoint allocator ownership

A fresh all-CIL origin-only graph of current receive/peer/accept/thread source
proves original endpoint allocator 413CC0/81, whole canonical with complete
exception metadata. The larger connection 558/native542 remains nonexact.
Ordinary source/unit are unchanged; entry 14 freshly passes in both contexts.
See LINKED_ENDPOINT_ALLOCATOR_2026_11_01.md. No helper 148/33 or parent promotion.
