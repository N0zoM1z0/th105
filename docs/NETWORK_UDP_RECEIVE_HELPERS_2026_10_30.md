# UDP rejection and endpoint-list source recovery

The receive TU defines two authored helpers: rejection at `0x00415B90`
(122 bytes) and endpoint-list handling at `0x00415C10` (315 bytes). Rejection
now matches with its complete cleanup EH; the endpoint-list helper remains
nonexact.

## Endpoint list: out-of-line `push_back` under LTCG (2026-12-09)

In `exact-first-network-rejection` the linked endpoint list inlines
`vector<NetworkReceiveAddress16>::push_back`, realigns its frame and is far
from the target. The target calls `push_back` at `0x00416160` and the range
`erase` at `0x00416320`, as the COFF compile does. Adding
`template __declspec(noinline) void ReceiveEndpointVector::push_back(...)`
to `NetworkWinsockReceiveLinked.cpp` removes the realignment. The body is
then the target's with three systematic differences: the owner and vector
registers are swapped (ESI/EDI against EDI/ESI), and the two calls use the
standard ECX receiver. The target passes `push_back`'s vector in ESI and
pushes `erase`'s vector on the stack. The receive loop then stops matching,
because the endpoint list's own register transport changes with the swap.

The reason is that the explicit instantiation blocks LTCG's custom argument
transport. A link-time trace of `MdmAllowFlexParams` (`0x10C59420`) shows
`[sym+0x20]` with bit `0x2000` on both explicitly instantiated members, and
on `basic_string::erase`, which the SDK header instantiates explicitly. That
bit vetoes custom transport. Ordinary functions in the same link
(`0x800024`/`0x800030`/`0x800830`) do not have it. The target's two vector
members do use custom transport, so the original instantiated them
implicitly, and LTCG chose not to inline them. Moving
`NetworkWinsockConnectionStart.cpp` (the other `push_back` caller) from the
COFF inputs into this CIL object does not keep `push_back` out of line, and
it makes the endpoint list worse.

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
