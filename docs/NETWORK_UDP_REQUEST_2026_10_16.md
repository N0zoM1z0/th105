# UDP request routing and peer admission

## Reuse the admission value's home for the reply length

`NetworkWinsock_receive_request` at `0x00415560` now matches all **1,355
bytes** in `exact-first-network-rejection`. The exact receive loop at
`0x0041D7C0` witnesses the private entry at `0x0041DA9E`: sender in ECX,
packet in EDX, owner on the stack. The body replays 30 REL32 and nine
HIGHLOW fields. The GS handler, both unwind actions, FuncInfo and unwind
map match all **120 EH bytes**. The five following INT3 bytes also match.

The tree copies the admission value before the caller computes the reply
length. Construct the real SDK value in aligned two-word storage, end its
lifetime after insertion, and then reuse its first word for the length.
That recovers the native pair/redirect-count/index/send-length home at
settled `ESP+0x1C`, but alone leaves 21 differences elsewhere. Declare the
callback's response code inside the callback path so it shares the
redirect selection's word at `ESP+0x28`. This restores the other native
homes without changing the frame reservation or any branch.

```sh
scripts/repo-python scripts/build.py --unit exact-first-network-rejection --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-network-rejection --json
```

The other five linked bodies, including the complete receive loop with
its switch and EH, retain their canonical hashes. The standalone 14-byte
thread entry and the matching multimap chain are verified separately.
See `build/receive-next/goal-request-exact-{unit,entry,insert}.json` and
`goal-request-response-scope.log` in that directory.

## Match the checked multimap insertion and its red-black fixup

The request at `0x00415946` now calls the SDK multimap `insert` directly.
It matches **106 bytes at `0x00416220`**, including the private ESI result,
`RET 8`, and the insertion-side boolean in the dead stack argument. The old
wrapper used the other argument's slot even when its extent was correct.
The nested `_Insert` at `0x004163A0` matches **580 bytes**. Outline the right
rotation only for an inside child; keep both left rotations and the outside
right rotation in the fixup. The stock all-inline form emitted 640 bytes.
The inside call at `0x00416556` reaches the complete 80-byte rotation shared
with peer erasure at `0x00413940`.

```sh
scripts/repo-python scripts/build.py --unit exact-first-network-rejection --compare --json
scripts/repo-python scripts/compare-network-peer-insert.py
```

The comparison follows both private caller edges and checks all ten address
fields in the fixup, 79 EH bytes, alignment, and the `length_error` throw
metadata. All receive peers and the standalone thread entry remain exact.

### Reproduce the private positive-count node allocator

The 56-byte value node builder `0x00416830` and the 81-byte allocator
`0x00414530` now match in one separate link. Outlining the stock allocator
without another live use specializes it to 9 or 11 bytes and removes the
caller's `MOV ECX,1`. Retaining the SDK hint overload as a comparison export
keeps ECX live and restores the entire node builder. A stock dynamic-count
allocator still emits 87 bytes because it also implements `allocate(0)`.

Both native calls (`0x00413E85`, `0x00416835`) pass one element. Model the
private entry for positive counts: divide the unsigned maximum by count,
throw `bad_alloc` if a 24-byte node would overflow, and otherwise allocate
the scaled size. The comparison export handles zero outside that entry.
The allocator and `_Buynode` stay private. Their named calls, two allocator
HIGHLOW fields, 15 and eight INT3s respectively, CRT throw, and complete
`bad_alloc` throw records and lifetime bodies match. The request and all
five receive peers keep their canonical hashes; the 580-byte fixup, outer
insert and rotation still match.

```sh
timeout 145s nice -n 19 scripts/repo-python scripts/compare-network-peer-insert.py --node-allocation
```

This builds only the diagnostic receive unit under
`build/network-peer-node-allocation/`. The configured receive link and its
receipts are unchanged.

The exact Winsock constructor also witnesses both head-node calls at
`0x00412B7E` and `0x00412BEB`. In the constructor-only control, the peer
multimap and pending map each emit the 55-byte head builder at native
`0x00413E80`, nine INT3 bytes, and the same 81-byte allocator for their
24-byte nodes. The 357-byte constructor, its 13-state unwind, and the
packet-manager lifetime peers stay exact. The script and result are
`build/receive-next/goal_peer_head_node_context.py` and
`build/network-peer-head-allocation/head.proof.json`.

## Keep the erase boundaries when joining receive and lifetime

The earlier joint link chose EDI instead of EAX for the pending tree in
constructor unwind state 11. Splitting the constructor into its own CIL
input does not fix it. A better control enables method inlining (`/Ob1`) in
`NetworkWinsockTreeCleanup.cpp` but keeps the SDK range `erase`, single-position
`erase`, `_Inc` and `_Erase` out of line alongside `_Tidy`.
Keep the already verified ECX token-deque cleanup in that link.

The control restores EAX in constructor states 6 and 11 and emits the
native 357- and 333-byte owner body extents. The pending `_Tidy` and range
`erase` match 56 and 199 bytes in the positional comparison. The joined
peer range `erase` still emits 215 bytes, and the peer `_Tidy` uses a
different saved register. In the lifetime-only control both outer range
bodies have the native 199-byte shape. Do not select the provider until the
full caller, range and single-position chain, including EH, has been replayed.

See `build/receive-next/goal_udp_tree_range_boundary.py` and
`build/receive-next/goal-udp-tree-range-children.log`. The native range loop
also resolves the two distinct single-position entries: `0x00413BB6` calls
`0x00413420` from the peer range, while `0x00413DC6` calls `0x00414110` from
the pending range. That is a stronger owner observation than an isolated
714-byte match from a layout-compatible specialization.

## Earlier: response-code scope alone changes the send-size slot and unwind

Declaring `response_code` inside the callback branch moves the final send
size into the same stack word as the redirect count and scaled admission
index. The peer-lock unwind action also becomes exact. But the entry pair
still has its own home, and the shared word moves to `ESP+0x14` rather than
the native `+0x1C`. The full 1,355-byte body goes from 23 to 35 differences,
all at stack displacements; all 30 relative and nine absolute fields still
replay. Keep the selected source.

Giving the insertion value a narrower lexical block or returning the
inserted iterator through an inline registration helper leaves the selected
payload unchanged. Inspect the stack interference of the address-taken
entry pair across admission and the send, rather than moving its declaration
again. See `build/receive-next/continuation2-{admission-lifetime,request-order}.log`
and the fresh linked baseline `continuation2-request.json` in that directory.

## Load the admission slot from the checked vector storage

In the admission loop, validate the slot before loading the SDK vector's
backing pointer by value. Reading the actual `_Myfirst` member through a
pointer-to-member leaves the vector type unchanged and preserves the SDK
range check. The indexed comparison at `0x00415858` now uses the native SIB
encoding; binding the backing pointer by reference or using `operator[]`
keeps the operands reversed.

The complete 1,355-byte body now differs in **23 bytes**, down from 24. The
only changed byte is `0x0041585A`. All 38 call sites, 39 relocations, the
147-byte exact prefix and the existing EH result stay unchanged. Five linked
peers and the standalone thread entry stay exact. The remaining differences
are stack homes, including the one-byte peer-lock unwind displacement. See
`build/receive-next/request-slot-backing-proof-25.json`.

## Declare the owner first and let LTCG recover the private entry

Declare the ordinary `__stdcall` parameters in owner, sender, packet order.
The real receive-loop link still passes sender in ECX, packet in EDX and owner
on the stack. It now stores the three `/GS` parameter copies in native order
at `0x004155AA`, `0x004155AE` and `0x004155B2`. The first 147 bytes match;
the complete 1,355-byte body is down from 30 to **24 differing bytes**, with
all 38 call sites and 39 relocation fields replayed. The handler and callback
unwind action match; the peer-lock unwind still differs by one byte.

The receive loop and its four linked peers stayed exact, including the call
at `0x0041DA9E`. The standalone thread entry stayed exact too. Standalone
COFF no longer reproduces the request's private frame and emits 1,371 bytes;
use the caller's LTCG context to tune the request. See
`build/receive-next/request-owner-first-{proof,link,entry}-8.json`.

## Recovering the pair slot alone does not recover size reuse

An eight-byte diagnostic record holding total length and payload length
moves the insertion pair, peer-lock object and callback data pointer to
their native homes. Both unwind actions now match. In this control only the
total length is read from the record: C2 colours the record with the saved
iterator at `ESP+0x2C`, not with the insertion pair at `+0x1C`. C2 still
marks the record as interfering with the pair. The other slot moves raise
the comparison to 38 differences. Reading both fields changes the extent;
a one-field record or a converted length reference retains 24 differences.
Keep the scalar. The useful distinction is between reordering colours and
ending the pair's lifetime before the size spill. See
`build/receive-next/request-{owner-first,length-send-only}-8.stack.txt`.

## Earlier: measure the request in the receive-loop link (2026-12-10)

A scratch comparison of `0x00415560` in `exact-first-network-rejection`
finds 30 unequal bytes in the 1,355-byte body, versus 53 in standalone
COFF. It replays 30 relative and 9 absolute fields. The EH handler and
second unwind action match; the first unwind action differs by one byte.
The five accepted bodies in the receive-loop unit replayed exact. The
request itself is not yet a comparison in that unit.

LTCG makes a const reference or pointer to the insertion pair emit the
same body as `ReceivePeerInsertBinding`. The insertion pair stays at
`ESP+0x20` instead of native `+0x1C`, measured before the insertion-call
pushes. The `+0x44` and `+0x40` displacements in the earlier callback setup
refer to the reply-data out parameter, not the pair. A temporary or
`make_pair` is byte-neutral; moving the packet-size calculation past reply
construction changes the extent. See `build/receive-next/request_probe.py`
and `request-*-shapes-dec10.log` in that directory.

The linked stack trace confirms that the insertion pair and final packet
size still interfere, even though LTCG fixes the frame reservation. Neither
interferes with the redirect count or scaled slot index. Naming just the
returned iterator does not change the body, but naming the entire returned
pair changes the extent. See `build/receive-next/request-selected.stack.txt`
and `request-offer-shapes-dec10.log`.

## Direct LTCG call: native frame and argument transport (2026-12-09)

Call the request directly from receive case 5 and read the peer through
`(*it).second` inside the request. In `exact-first-network-rejection` the
linked request then has the native prologue: `sub esp,468`, the cookie at
`+0x460`, sender in ECX, the request in EDX and the owner pushed. The receive
loop, acceptance, rejection and lock destructor all stay exact, and the COFF
request is unchanged at 53 differences.

Two things were in the way. First, VC8 SP1 turns a parameter that the callee
loads into ESI, EDI or EBX at entry into a register argument
(`MdmFlexParams`, `0x10C59460`; EBP is excluded), so the transport follows the
callee's own register allocation. Second, the unit's forced out-of-line
`iterator::operator->`, which the receive loop needs, also reached the
request. The request then took 36 calls instead of 38, its allocation changed,
the owner landed in EBX and the sender in EBP, and LTCG passed the owner in
EDX. `operator*` keeps the request's dereferences inline and leaves the
loop's calls alone. With those 38 calls, the linked body differs from the
target only in the same stack slots as the COFF compile.

Taking the request's address keeps the standard convention but makes LTCG
realign the frame (`and esp,-8; sub esp,470`). `__declspec(nothrow)` and
`throw()` keep the loop exact, but they drop the request's EH frame.

The remaining 53 bytes are a permutation of the stack homes of the lock, the
reply data, the redirect counters and the insertion temporaries. Declaration
order changes at most one byte (53 or 54 in ten orders). The linked
comparator still cannot select this function: it rejects cleanup EH on a
private fastcall free function.

VC8 does not lay these homes out in declaration order. `StackPacking`
(`0x10BE8B80`) builds interference sets and `ColorStackElements`
(`0x10BEAEF0`) assigns each colour one offset, walking colour numbers from
high to low. In the current COFF compile there are 14 colours: the 0x41C
packet buffer is colour 13, then a 0xC element, and colours 4, 2 and 5 each
share one slot between two or three elements. The packet buffer keeps the
native offset, so the colour order is not reversed; the elements are grouped
or numbered differently. Each colour's members are a bit set over the
element table `[0x10D0FAA0]` (count `[0x10D0FAAC]`). The tracer is
`build/tools/stack_colors.py`.

Named stack symbols form a list from `[0x10D0FA8C]`, linked through `+0x30`,
with the element index at `+0x3C` and the name pointer in the first field.
In the request they are elements 0xC to 0x12, in this order: `owner` (its
parameter home), `peer_lock`, `callback_lock`, `it`, `value`, an unnamed
0xC-byte temporary and `outgoing`. Elements are coloured greedily in index
order, and higher colours sit higher in the frame. So `outgoing` gets colour
13, `value` shares colour 4 with elements 4 and 5, and `peer_lock` shares
colour 5 with elements 0xA and 0xB. The list is not in declaration order:
`callback_lock`, declared inside the slot loop, comes before `it` and
`outgoing`, which explains why reordering declarations moved nothing.
`StackPacking`'s collector (`0x10BE8F10`) walks the IL and registers every
kind-3/4/5 operand through `0x10BE9190`, which keeps one list
(`[0x10D0FAB0]`, linked through `+0x30`, name pointer in the first field).
The list is sorted by size, ascending. Within one size it is sorted by the
number of IL references (`+0x38`, bumped on every repeat registration),
descending, and new elements go after their equals. So to move a home,
change a variable's IL reference count or its interference, not its
declaration.
Walking that list at colouring time gives all 19 elements of the current
COFF build:

| Colour | Body offset | Elements |
| ---: | ---: | --- |
| 0 | param | `owner` |
| 1 | `+14` | `owner$GSCopy` |
| 2 | `+18` | `offset`, `packet$GSCopy` |
| 3 | `+1C` | critical-section pointer temporary |
| 4 | `+20` (8) | `count`, a temporary, `value` |
| 5 | `+28` | `selected`, `packet_size`, `peer_lock` |
| 6 | `+2C` | `sender$GSCopy` |
| 7 | `+30` | `reply_size` |
| 8 | `+34` (8) | `it` |
| 9 | `+3C` | `response_code` |
| 10 | `+40` | `reply_data` |
| 11 | `+44` | `callback_lock` |
| 12 | `+48` (0xC) | insertion temporary |
| 13 | `+54` | `outgoing` |

The `+14`, `+18` and `+2C` homes are `/GS` shadow copies of the three
pointer parameters (`$GSCopy`), not register spills. The target keeps those
three, `reply_size` at `+30` and the temporary at `+24`, but puts
`peer_lock` alone at `+40` and `reply_data` at `+3C`. Here c2 lets the lock
share a colour with `selected` and `packet_size`, so it treats their live
ranges as disjoint; in the target they interfere. The registration probe and
the sorted-list dump are in `build/tools/stack_colors.py`.

Pairing the differing instructions gives the target's homes (body offsets,
same push depth): the shadow copies and `reply_size` as ours; `count`,
`value` (8 bytes) and `packet_size` share `+1C`; the critical-section
pointer temporary is at `+24` (ours `+1C`); `reply_data` is at `+3C`; and
`peer_lock` is alone at `+40`. So in the target `packet_size` joins the
`count` colour, and `peer_lock` gets a colour of its own above `reply_data`.
In both builds the lock's own slot is only written on the normal path: every
`LeaveCriticalSection` reads the pointer temporary. The difference is
therefore in the element order or the interference sets, not in how the lock
is used.

The second temporary in colour 4 is the slot loop's scaled induction
variable (`slot * 0x20`, the target's `add [esp+1C],20`). Reference counts
from the registration trace are `owner$GSCopy` 8, `sender$GSCopy` 5,
`count`/`offset`/`reply_size` 4, `packet$GSCopy`/`reply_data`/`response_code`
3, `selected`/`packet_size` 2 and `owner`/`peer_lock`/`callback_lock` 1
(4-byte elements); `it` 7 and `value` 3 (8 bytes). The target's `+1C` colour
holds `count`, the induction variable, `value` and `packet_size`. Ours has
the first three, and `packet_size` (processed after `count` and the induction
variable, before `value`) cannot join them. So in our IL `packet_size`
interferes with `count` or the induction variable, and in the target it does
not. Once `packet_size` leaves colour 5, `peer_lock` no longer has a cheap
colour to share, which matches its separate home in the target. Moving or
inlining `packet_size` (262 differences) and initializing or reordering
`selected` (1,087 or 53) do not fix it.

The interference sets themselves can be read at colouring time: each element
in `[0x10D0FAA0]` points to a bit set (nodes of base, two 32-bit masks and a
next pointer at `+0xC`). For `packet_size` the set is {critical-section
temporary, `reply_size`, `response_code`, `reply_data`, `value`, `outgoing`}.
It does not include `count` or the induction variable. The blocker is
`value`: c2 treats the insertion pair as live where `packet_size` is defined
after the slot loop. The target also passes `&value` to `0x00416220`
(`lea eax,[esp+1C]; push eax`), yet shares the slot, so its `value` dies
before `packet_size`. Passing `&value` or `value` by reference instead of
the `ReceivePeerInsertBinding` wrapper breaks the private insertion call
(1,131 differences).

## LTCG trial in the receive-loop unit (2026-12-08)

`exact-first-network-rejection` already compiles this function with `/GL`
through `NetworkWinsockReceiveLinked.cpp`. That build aligns the frame
(`and esp,-8; sub esp,470`), but the native `0x00415560` has a plain
`sub esp,468`. Some current local is therefore an eight-byte-multiple
aggregate that the original is not; check the reply/redirect locals against
the [aligned-frame rule](NETWORK_UDP_PREPARE_SHUTDOWN_2026_10_16.md#match-through-ltcg-with-eight-byte-aligned-packet-storage-2026-12-08)
before moving this function into that unit. The linked comparator also
rejects cleanup EH on a private fastcall free function: it accepts private
EH bodies only for members, constructors and source-only stdcall functions.

## Capture the promoted payload size before the callback

Capture the packed WORD payload size as the `int` required by the callback.
VC8 now loads the virtual target into EDX and prepares the arguments with
EAX, matching all 15 previously differing register bytes in
`0x00415889..0x004158B0`. Only the reply-data and response-code stack
displacements still differ in that window. The complete 1,355-byte body has
**53 differences**, with all 38 call sites and targets and all 39 relocations
replayed. The request EH and accepted receive code are unchanged. See
`build/receive-next/request-callback-length-{coff,coverage,eh,root}.json`.

A direct CIL call with the current body emits the native `0x468` frame
reservation and cookie displacement, but not the native argument transport.
The VC8 SP1 trace shows `MdmAllocateFlexParam` assigning registers to the
packet and owner at the direct boundary; the caller pushes the sender
instead. The typed call bypasses those assignments and keeps the receive
loop exact, but the linked request then realigns ESP and reserves `0x470`.
The typed caller's exactness and the separate COFF request comparison are
therefore still distinct. Making the handler a normal member does not
restore the native linked call in this graph. See
`build/receive-next/request-{frame-inheritance,flex-params,member}.txt`.

## Earlier: initialize the redirect offset before binding the write cursor

Initialize the inspected-offset counter after the copied-entry count and
before binding the first destination. That restores the native store and
address calculation at `0x004156F5..0x004156FC`, fixing six bytes without
losing any. The complete 1,355-byte request fell to **68 differences**. All
38 call sites and 39 relocations still replay; the request EH is unchanged.
The exact receive loop, switch and cleanup EH, its accepted helpers, and the
ordinary receive thread entry all replay. See
`build/receive-next/request-redirect-offset-{coff,coverage,eh,root}.json`.

## Preserve the request ABI when capturing the acceptance size

In receive case 5, call through a local typed `__fastcall` handler. VC8
still emits a direct call, but now keeps ECX for the sender, EDX for the
packet and one stack argument for the owner. With a direct source call,
LTCG moves the owner into EDX when the acceptance size is captured early.
The typed call avoids that rewrite without exporting the handler or
splitting it from the receive loop.

The request captures the send size immediately after writing the acceptance
opcode and binds the owner fields through a reference. Its complete
1,355-byte COFF body now has **74 differences**, down from 295. All 38 call
sites and 39 relocations replay. The callback still loads the same vtable
slot through EAX instead of EDX. The frame still reserves `0x460` rather
than `0x468`; the GS handler and both cleanup actions differ in stack
operands, while FuncInfo and the unwind map match.

The receive loop, including all 14 switch words and 158 EH bytes, its
accepted helpers and the ordinary thread entry remain exact. See
`build/receive-next/request-typed-handler-{coff,coverage,eh,root}.json`.

An aligned packet wrapper grows the frame to `0x464` and puts the cookie
at its native displacement, but raises the difference count to 287.
The C2 stack trace shows why alignment alone cannot recover the frame:
both builds have the same 14 groups in the same order, with the redirect
selection, acceptance size and peer guard all in one word. The native
peer-guard pointer store at `0x004155F0` and redirect selection store at
`0x004156CB` instead use `ESP+0x40` and `ESP+0x28`. Both traced objects
reproduce their untraced payloads. See `NetworkWinsockReceiveThread.frame.txt`
and `request-callback-align-type8.native.frame.txt` under `build/receive-next/`.

## Earlier: return early when there is no peer to accept

An explicit no-peer return at the acceptance tail restores the native
branch direction and cleanup edge in the earlier no-redirect case. The
1,345-byte COFF body has **295 differences** instead of 299; the first 31
calls stay in place, and EH replay is unchanged. The linked receive loop
and its helpers, and the ordinary thread entry, remain exact. See
`build/receive-next/request-early-return-{coff,eh,root}.json`.

The earlier send-size control reached **74 differences in 1,355 bytes**
but changed the linked case 5 ABI. Changing parameter order, using separate
ordinary ownership, and adding a real CIL constructor using the same tree
all failed to recover the exact caller. See
`build/receive-next/request-role-liveness-early.txt`,
`request-template-ownership.txt` and `request-real-ctor.txt`.

## Earlier: consume the insertion result directly

Assign the returned pair's `.first` directly to the saved iterator. Using
an intermediate pair local made VC8 reload both fields from its stack
slot. Using the temporary reads through EAX as the target does and removes
three bytes immediately after `0x00415946`.

The selected COFF body is **1,345 of 1,355 bytes** with **299 differences**,
down from 453. The first 31 direct and indirect call sites are in place,
including the rejection send and both checked accesses on the existing-peer
path. All 39 relocations and the complete EH comparison replay, and the
linked receive loop, its helpers and the standalone thread entry stay exact.
See `build/receive-next/request-temporary-selected-{coff,eh,root}.json`.

Capturing the send size just after writing the acceptance opcode now places
all 38 calls in a 1,355-byte COFF body with 115 differences. It still moves the
owner into EDX in linked case 5, so that control is not selected. See
`build/receive-next/request-insert-temporary-probe.txt`.

## Earlier: use the real UDP packet payload for replies

Build all three replies in the `payload_1c` member of the same
`NetworkUdpPacketBuffer41C` used by the receive loop. The reply base now
lands at native `ESP+0x70` for every send. The redirect and rejection
argument setup use the native displacements. A plain 1,024-byte union
reaches only a `0x444` frame and still misplaces the payload; the real packet
object reaches `0x460`, eight bytes short of the native reservation.

The selected COFF body is **1,348 of 1,355 bytes**, down from 729 to **453
byte differences**. The first 24 calls, through the tree insertion, are at
native addresses. All 39 relocations replay. Cleanup action 0, FuncInfo and
the unwind map are exact; action 1 has one differing stack displacement and
the GS handler has three. The exact receive loop, its switch and EH, the
linked acceptance/rejection/guard helpers, and the standalone thread entry
all replay. See `build/receive-next/request-packet-selected-{coff,eh,root}.json`.

At this stage, computing the size before filling the reply changed the
request ABI in the linked caller. The retained CIL request has
an unreachable eight-byte loop-alignment sequence that the simple request
replay does not accept. The COFF comparison is the request's selected body.

## Earlier: preserve the tree insertion's private return ABI

Pass the insertion entry as a one-pointer view by value. The outlined SDK
multimap insertion now takes both arguments on the stack, returns the
iterator/bool pair through ESI and ends in `RET 8`, as at `0x00416220`.
A scalar reference was promoted to EBX and left only one stack argument.
The helper is 106 bytes, but has 46 differences after replaying its call
to the inner `_Insert` at `0x004163A0`; its inner call convention and frame
still differ. See `build/receive-next/request-insert-helper-extent.json`.

In the linked image, outlining either SDK rotation gives the outer insert
its native call into `_Insert`, leaving only three bool-slot displacements
in the 106-byte body. This also outlines both calls to that rotation inside
`_Insert`. Native outlines only the inner right rotation at `0x00416556`.
The 80-byte right rotation itself is exact in this control, but the inner
insert shrinks to 511 bytes versus native 580. A separate node allocator
instantiation still specializes the count to one, so it cannot explain
native `0x00414530`, which checks overflow with a runtime ECX count. Adding
the real constructor reconnects the other native allocation path, from
the tree's head-node builder at `0x00413E80`. Both calls still fold to the
same 11-byte allocation of one 24-byte node. See
`build/receive-next/request-tree-scope-proof.json` and `request-real-ctor.txt`.

The request's selected COFF body grows from 1,313 to **1,335 of 1,355
bytes**, and falls from 826 to **729 differences**. All 39 relocations and
all three sends replay. The GS handler and both unwind actions remain
nonexact; the first action now uses a short stack displacement. The CIL
request body is 1,286 bytes and has more differences than the COFF probe.
The linked receive loop, its switch and EH,
and all three accepted helpers stay exact, as does the standalone thread
entry. See `build/receive-next/request-insert-selected-{coff,eh,root,linked}.json`.

Computing the final send size before filling the packet brings the COFF
probe to 1,345 bytes and 713 differences, but changes the request ABI in
the LTCG caller: case 5 passes the owner in EDX and pushes the sender.
Moving the whole request to COFF restored case 5's argument convention
but changed the larger receive loop's
register allocation. See `build/receive-next/request-insert-late.txt` and
`request-native-boundary.txt`.

## Earlier: inline the checked reads and retain the outlined peer accesses

Use the SDK vector subscript in the minimum-report and redirect scans and
for the inactive-slot check. The target repeats its bounds check before
copying a redirect endpoint. Keep that check in the copy accessor, and
advance the typed destination cursor only when an endpoint is copied.
Removing the separate checked read caused VC8 to merge two sends.

The ordinary COFF body grows from 1,265 to **1,313 of 1,355 bytes** and drops
from 889 to **826 differences**. All 13 invalid-parameter calls, eight
outlined peer accesses, three sends and 39 relocations replay. The redirect
send moves from `0x004157D6` to `0x00415806`, two bytes before the native
site. The complete cleanup comparison is unchanged. The known 14-byte
thread entry and the exact linked receive loop, its switch and EH, and its
three accepted helpers still match. See `build/receive-next/request-access-{coff,eh,root}.json`.

The frame still starts at `0x98` versus native `0x468`. Native uses one
reply base at settled `ESP+0x70` for all three sends and stores the GS cookie
at `+0x474`; the `0x404` interval does not by itself separate buffer bytes
from other storage. The plain 81-byte union was the baseline for the
packet-object test above.

## Earlier: keep report selection as an unsigned threshold

Testing the report with `> 0` rather than `!= 0` restores the two native
`JBE` encodings at `0x004156C1` and `0x00415782`. The 1,265-byte COFF
body drops from 891 to 889 differences; all 38 relocations and the complete
cleanup regions are unchanged. LTCG also switches both branches to `JBE`,
but they are still displaced in its 1,290-byte body. All three `sendto` sites
remain. The receive-loop payload is unchanged. The thread and lock entries,
and the linked acceptance and rejection bodies with their cleanup EH, still
match.

A 1,024-byte reply storage control gives a `0x444` frame rather than native
`0x468`, without changing callable size. The exact original request reply
capacity is still unknown. In the redirect loop, forcing the SDK index inline
restores one checked access pattern, but does not recover both adjacent native
bounds checks. The direct assignment also merges two send sites; its fixed-size
`memcpy` variant keeps all three but moves more of the body. Keep the outlined
accessor for now. See `build/receive-loop-work/sol-turn9-request-{selected-coff,eh,link,linked-peers}.json`
and the `sol-turn9-request-{shape,inline}.txt` trials in the same directory.

## Observed boundary and ABI

The original Japanese TH10.5 v1.06a executable has SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
`NetworkWinsock_receive_request @ 00415560` contains 410 instructions /
1355 bytes, all reached by raw CFG traversal. There is one RET4 at 415AA8,
with no indirect jump, escaped branch, overlap or remote authored chunk.
Body SHA-256 is
`88cfb779934e14a2dae7c87e48c014676e9fb8b000e0817774411a89dfa45ed1`.

Receive opcode 5 calls this function at 41DA9E after requiring payload length
to equal its WORD+14 plus 24. ECX is the 16-byte sender, EDX the packed request
header and the sole stack slot the UDP owner. The entry saves all remaining
general registers before use. This physically fits an ordinary three-argument
x86 fastcall definition; original declared/private spelling remains unknown.
The source uses void because the caller discards the incidental result.

## Complete recovered policy

`src/network/transport/NetworkWinsockReceiveThread.cpp` now supplies the full request
body beside its real receiver and private helper definitions. The owner view
adds the observed keys+4/+14, WORD+24, active count+118 and peer limit+11C,
and names peer+18 as response code. The limit role follows the actual
allocation guard 415647/41564F, independently of initialization to 16. The
initializer's former `timing_value_11c` name is corrected to `peer_limit_11c`.

1. Drop requests when running+74 is zero or the peer limit is zero. Compare
   all 16 key bytes with owner+4, then owner+14 only on the first mismatch.
   Drop a double mismatch before taking a lock.
2. Initialize reply pointer and WORD length to zero once. Leave the response
   code local untouched until a callback writes it. Under a scoped peer lock
   at wrapper+120, find the sender through the native IP-key multimap and
   WORD port filter. An existing nonnull peer proceeds directly to another
   acceptance reply, without routing, allocation or active-count changes.
3. On a miss with active count at least the limit, find the first active peer
   with the smallest positive report+1C strictly below FFFFFFFF. If none
   exists, drop the request. Otherwise inspect at most four circular vector
   positions starting there; this counts inspected positions, not emitted
   addresses. Copy active peers with nonzero reports into the redirect and
   send all 69 bytes even when fewer than four addresses were copied.
4. Below the limit, examine inactive vector slots in order. Hold a nested
   callback guard at wrapper+84 while calling vtable slot+10 with six DWORD
   argument slots: index, response-code pointer, payload at request+18,
   zero-extended WORD length+14, reply-pointer output and WORD-length output.
   A null callback or a result other than 0/9 continues to later slots. Outputs
   persist across those attempts rather than being reinitialized per slot.
5. Result 0 copies the full sender 16, writes slot+10, clears probe counter+14
   and stores callback code at+18. It leaves report+1C untouched, inserts the
   real record pointer under its IP key and increments active count. The
   callback guard ends before sending the acceptance, while the peer guard
   remains held. Result 9 sends the five-byte rejection and exits both guards.
6. For a nonnull accepted/existing peer, emit opcode 6, low slot byte,
   owner WORD+24, stored response code and reply WORD length. Copy payload
   only when its output pointer is nonnull; send 13+length bytes to the stored
   peer endpoint. Do not add length clamps, output ownership/freeing, a new
   report reset or reply initialization absent from the target.

The source preserves these wire writes:

| Reply | Bytes | Fields written |
| --- | ---: | --- |
| Acceptance | 13+payload length | Opcode+0, slot+1, WORD+3, DWORD+5, WORD+9, optional data+D |
| Rejection | 5 | Opcode 7 and DWORD code+1 |
| Redirect | 69 | Opcode 8, DWORD count+1 and only the selected 16-byte addresses+5 |

Acceptance byte+2 and bytes+B..C remain untouched. Unused redirect entries,
the peer report+1C and callback response-code local also remain untouched until
their observed producers write them. These are target facts, not new zero
defaults or padding used to obtain a comparison.

## Storage evidence and source controls

Constructor sites 43CB84/43CCF4 register the secondary object at owner+6DC with
the UDP subobject+3B4. Their vtables 6C16CC/6C1734 dispatch slot+10 to the
independently exact server 289-byte44F600 and client 93-byte44E880 route bodies.
Both successful routes publish exactly `0x44` (68) bytes.
The base table 6C1630 instead points to 43AA30, which returns 9/RET24 without
writing outputs. The former 81-byte storage held the acceptance header (13)
plus these 68 data bytes, and the 69-byte redirect. The wire views still cover
those writes. The variable copy/send lengths are not changed.

The initial direct native-container source emits 1275 bytes. Two boundary
facts support the selected 1265-byte source: a complete file-local checked
accessor naturally produces the target ESI-vector/EDI-index entry, and the
target's insertion returns a native 12-byte iterator/bool pair whose first
component is consumed. The source uses the pinned VC8 multimap's public
`_Mybase::insert(...).first` operation. Its real header implementation owns
allocation/insertion. Mapping the separate eight-byte public multimap wrapper
to the target's pair-returning stage would be the wrong boundary.

The frame mismatch starts at `+0x10`. An earlier control used the genuine RTTI-backed
`NetworkUdpPacketBuffer41C` and its payload member. It emits 1281 bytes with a0x460
frame, still nonexact. That pool type is known elsewhere; its local ownership
is not established here, so neither it nor extra buffer bytes are retained to
fit the target frame. Original local storage and compiler/TU context remain
unknown.

## Dependency equality and provenance

The full actual caller and ordinary typed file-local definitions canonically
reproduce key equality 4152A0 at 148/148 and checked access 413740 at 33/33. Their
configured unit records complete extents and all relocations, including the
checked accessor's invalid-parameter call. They use no register directives,
external private-ABI facade, synthetic caller or fake return.

Neither result is accepted as authored progress. The key helper's generic
`memcmp(...,16)==0` operation also appears as `IsEqualGUID` in the pinned SDK
`PlatformSDK/Include/Guiddef.h`; comparison bytes cannot distinguish SDK
ownership from an equivalent wrapper. Native-container versus wrapper
ownership of the checked accessor is also unresolved. Both rows stay in
origin review, outside `implemented.csv` and authored `matches.csv`. Their
physical ABI facts are recorded without assigning durable authored names.
The source's SDK/header hash corroboration is in the raw fact packet.

## EH, link boundary and reproduction

The complete 46-byte GS/EH handler 6BDDD6 has SHA-256
`8968bd9422fe7e8d69b276ab34d76409717eb74962a423f7d4ed11b93a493039`.
FuncInfo6E441C has magic 19930522, two states, unwind map 6E440C and EHs flag 1.
State 0 unwinds to-1 through 6BDDC0; state 1 unwinds to 0 through 6BDDCB. Both
eleven-byte chunks derive their guard from the enclosing EBP and tail-jump
to 401870. They remain compiler auxiliary code outside the 1355-byte main.
The source uses the actual nested peer/callback lifetimes and ordinary EHsc.

A genuine pinned GL/LTCG control includes the actual ordinary-COFF acceptance
and peer-removal source, real VC8 runtime/WS2_32 libraries and attested data/IAT
bindings. Request 415560 now resolves. The link stops at LNK2001/LNK1120 for
only the real connection 415340 body. No stub, executable ABS binding or forced
unresolved link bypasses it. This establishes the remaining source input,
not a claim that a completed LTCG unit would match.

```bash
python3 scripts/audit-candidate-boundaries.py 0x00415560 --json
python3 scripts/build.py --unit cross-v106a-network-winsock-receive-thread --json
python3 scripts/compare-unit-object.py cross-v106a-network-winsock-receive-thread build/match-units/CrossV106a_NetworkWinsockReceiveThread.obj --json
python3 scripts/compare-unit-object.py cross-v106a-network-winsock-receive-thread build/match-units/CrossV106a_NetworkWinsockReceiveThread.obj --address 0x0041D7B0 --json
```

The complete comparison intentionally returns 1 for the two nonexact authored bodies.
The accepted-only callback remains 14/14; the two 148/33 dependency controls earn no
authored credit. The four affected Winsock runtime functions are independently
rebuilt/replayed after the limit-field rename and retain 148/47/84/68 exact. No
shared header, compiler flag or earlier relocation permission changes. Fresh source/object hashes
and unit-input digests are independently checked against both builds.

IDA preflight still identifies another executable and is not used for
analysis. Direct Ghidra attests executable/program SHA, base, entry marker,
x86 Windows identity and all mapped .text bytes. It saves and independently
reads back the 1355/148/33 extents and physical parameter/return storage, the
packed 24-byte request, native peer/vector types and method-specific13C-byte
owner prefix. Decompiler output remains a hypothesis. The new origin rule classifies only request 1355
as authored, with no new exact or library exclusion credit.

## Subsequent connection-chain closure

The later [connection and handshake-worker checkpoint](NETWORK_UDP_CONNECTION_2026_10_16.md)
implements 415340 and 415D60 in the actual receive TU. A genuine mixed COFF/LTCG
image now links with all actual peer-removal, acceptance and platform-thread
inputs and zero missing implementations. Earlier missing-input statements above
are historical. Native EH/GS replay and original packet storage remain open;
this link success adds no authored exact credit.
