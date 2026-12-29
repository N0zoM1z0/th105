# Winsock receive thread and UDP dispatch boundary

The current implementation uses [`CNetworkUDP`](SEMANTIC_HISTORY.md#udp-receive-and-admission)
and matches the endpoint-list handler. The experiments below describe the
older receive view and its compiler constraints.

## Observed target and native entry

Only the original Japanese TH10.5 v1.06a executable was inspected, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.

| Address | Role | Main bytes | Body SHA-256 |
| --- | --- | ---: | --- |
| `41D7B0` | `NetworkWinsock_receive_thread_entry` | 14 | `29085c8a40c4412b819dc9284c0eb4b36ebea1ea27583ad9fa7998613c54eb6a` |
| `41D7C0` | `NetworkWinsock_receive_loop` | 1424 | `11a2105c52c0611564483f615280639f7c050bd22086e473474c83ba64410912` |

The initializer at `412E10` supplies entry `41D7B0` at `412F7F` to the
PE-attested CreateThread import, with the Winsock owner as its parameter and
the thread handle/id stored at owner+64/+68. The four-instruction callback
loads that parameter into ECX, calls `41D7C0` at `41D7B4`, returns zero and
executes RET4. The loop consumes ECX, has no explicit stack arguments and
returns through plain RET. No custom register convention is needed here.

Natural C++ in `src/network/transport/NetworkWinsockReceiveThread.cpp` compiles to
**14/14 canonical exact**, with the complete COFF extent and one named REL32
replay. The socket+28/running+74/worker+64 fields agree with the separately
reviewed Winsock constructor and shutdown.

## Exact receive loop: pass the endpoint-list view by value

Passing a one-pointer endpoint-list view by value keeps the private owner in
EDI and pushes the payload pointer in case 8. With a scalar pointer, VC8
instead put the packet in ECX; passing the view by reference added a spill.
The single `PUSH` restores the native size of case 8 and puts the later
cases, loop tail and switch table back at their native addresses.

`exact-first-network-rejection` now compares **1,424/1,424 callable bytes**,
all **14 switch destinations**, and **158 cleanup EH bytes** exactly. The
root comparison replays 26 relative calls and checks 15 address fields.
Acceptance, rejection and the lock destructor remain exact, as does the
14-byte thread entry in the ordinary COFF unit. Reproduce with:

```sh
scripts/repo-python scripts/build.py --unit exact-first-network-rejection --compare --json
```

See `build/receive-next/endpoint-view-exact.json`. The endpoint-list callee's
own body still differs: it has the native EDI receiver, stack argument and
`RET 4`, but emits 443 bytes compared with the target's 315.

## Earlier: write the converted port directly into the packed reply

Store the conversion result into the reply's two-byte port field in each
branch, rather than merging it into a scalar local. VC8 folds the two
`htons` expressions into the native single call and eliminates the extra
`MOVZX`. The two reply sends and both conversion calls in case 1 now land
at the native addresses. Only the jumps to the common continuation differ
within that case.

The complete payload drops from 869 to **532 differences**. Cases 1 through
8 start at their native addresses, and all **158 EH bytes** match. The
endpoint-list call is still one byte short, leaving the
later destinations one byte early. The 1,480-byte payload includes one
extra alignment byte; the callable body is 1,423 bytes, not 1,424. The strict
replay and independent byte count agree on the payload hash. See
`build/receive-next/strict-forward-word.json` and `forward-word-proof.json`.

## Earlier: outline the endpoint vector's checked range erase

Keep the SDK `erase(first, last)` call outlined in case 8's helper, but
inline the element copy inside it. This restores EDI as the main receive
loop's owner register. The complete loop keeps its 1,426-byte extent and
all 158 matching EH bytes, while its payload drops from 884 to **869
differences**. The first mismatch is again a branch displacement at
`0x0041D824`. The three accepted linked helpers remain exact. See
`build/receive-next/strict-endpoint-erase.json`.

At this checkpoint the endpoint-list helper emitted 435 bytes. The outlined erase body
contains the native copy loop and checked call, but is 120 of 125 bytes:
VC8 still passes the vector in ECX and emits `RET 20` instead of the native
stack receiver and `RET 24`. The endpoint-list append remains open. See `build/receive-next/endpoint-range-erase.json`.

## Earlier: preserve the ordinary connection-start call

The receive link now uses the real `NetworkWinsockConnectionStart.cpp` as
ordinary COFF, with the receiver and stack handoff shared with the worker
in `NetworkWinsockReceiveView.hpp`. Case 11 passes all four native stack
arguments and the ECX receiver with no export. Its 212-byte span now matches
the native extent, as do both following callback spans. The start body
itself remains nonexact at 524 of 542 bytes.

The linked receive loop emits **1,426 callable / 1,484 payload bytes** and
still has 884 differing bytes. The early forward-port conversion lengthens
case 1 by three bytes; the later endpoint-list call is one byte short.
All EH regions and the exact acceptance, rejection, lock destructor and
thread entry remain unchanged. See `build/receive-next/start-selected-proof.json`.

The formal linked comparison now replays the full body, all fourteen switch
words and all **158 EH bytes**. It binds the four Winsock ordinal thunks to
their pinned SDK members and follows the actual unwind map: the compiler
emits actions `$1` through `$4` after dropping the first nonthrowing guard
scope. The strict comparison reports the first byte difference at
`0x0041D80D`; the independent payload diagnostic produces the same canonical
hash. See `build/receive-next/strict-coff-start.json`.

## Earlier: preserve the native peer-removal call boundary

Compile `NetworkWinsockPeerRemoval.cpp` as ordinary COFF in the receive
link. The native case 11 call uses ECX and a stack slot for the peer index;
the all-CIL build used ESI and EBX instead, which spilled the live lock
pointer. With the COFF input, the caller keeps the lock in EBX and matches
all four cleanup funclets. The 46-byte GS handler, 36-byte FuncInfo and
32-byte unwind map still match. The entry and all of case 4 differ only in
branch and table destinations.

The complete payload drops from 917 to **884 differences**. The linked root
is 1,415 callable / 1,472 payload bytes; its exact acceptance, rejection and
lock destructor are unchanged. The connection-start call is still specialized.
A diagnostic export of its real body restores the four stack arguments and
brings the root to 1,428 callable bytes, but the export is not selected.
See `build/receive-next/coff-peer-proof.json` and `case11-provider.txt`.

## Earlier: recover the packet frame and checked iterator calls

Use two independent `NetworkUdpPacketBuffer41C` objects and keep the VC8
SDK's iterator arrow outlined in the linked receive unit. Dereference the
iterator directly inside `find_receive_peer` so that lookup retains its
private EAX owner argument. Together these changes recover the native
`0x890` frame, receive and reply homes at settled `ESP+0x70` and `+0x490`,
and the 46-byte GS handler. All five checked-arrow calls now target the
same **32/32-byte** SDK body at `0x00413890`, with the native ESI receiver
and both invalid-parameter calls. The guard call and the entries of cases 1
and 4 also land at their native addresses.

The complete payload drops from 1,157 to **917 differences**. It emits
1,438 callable / 1,496 payload bytes against 1,424 / 1,480 native. The first
difference is the sender length home at `0x0041D81D`; four cleanup receiver
displacements and twelve switch destinations still differ. The exact
acceptance, rejection, lock destructor and thread entry remain unchanged.
See `build/receive-next/packets-proof.json` and `packet-peer-arrow.json`.

## Earlier: keep the case 4 guard constructor outlined

Case 4 calls `0x00401850` on the peer-miss path. Compiling that guard
constructor as an ordinary COFF provider retains the native ECX receiver,
stack wrapper address and `RET 4`; whole-program specialization instead
passes both arguments in registers. The receive loop uses the reference
overload at this one site, leaving the existing inline acquisitions elsewhere.
The constructor matches **25/25 bytes** both standalone and in the linked
receive image, including the `EnterCriticalSection` import field.

The call lands at `0x0041D8FA`, one byte late. The complete receive payload
has **1,157 differences in 1,520 bytes**, down from 1,240. The section still
has a short frame and nonexact cleanup displacements. The acceptance,
rejection, lock destructor and thread entry remain exact. See
`build/receive-next/ref-selected-proof.json`, `ref-linked-guard.json` and
`ref-exact-first-network-receive-lock.json` in the same directory.

### The packet storage controls before outlining the iterator

At settled ESP the native receive and reply pointers are `+0x70` and
`+0x490`. Two independent `NetworkUdpPacketBuffer41C` locals reproduce their
`0x420` spacing; both pointers and the frame are eight bytes too high. A
compact pair of the same packet type gives the native `0x890` frame and
46-byte EH handler but places the reply four bytes before its required
position relative to the receive pointer. Outlining the iterator lets the
independent packet objects keep their spacing while shifting both to the
native homes. See
`build/receive-next/packet-storage.txt` and `coff-guard.txt`.

## Earlier: recover the dispatch register roles and first case

Capture the opcode before reducing the receive count to a payload length.
For the two callbacks, measure from the payload start to the end of the
received bytes instead of reusing the adjusted length. VC8 now spills the
unadjusted count before the length branch and uses ECX for the switch index,
while EAX carries the payload length. Putting case 4 first lands its entry
at the native `0x0041D874`.

The full diagnostic replay drops from 1,284 to **1,240 differences**, with
1,455 callable and 1,512 payload bytes. The frame and cleanup displacements
still differ; FuncInfo and the unwind map match. The strict root comparator
now passes the switch guard and stops at an unbound internal address. The
exact acceptance, rejection, lock destructor and thread entry still pass.
See `build/receive-next/selected-proof.json` and the focused comparison
reports beside it.

## Earlier: recover both reads of the forward port

Keeping the first port read as a DWORD and re-reading its low WORD after
`ntohs` reproduces the native read widths and 16-bit add. The linked code
still zero-extends AX before `htons`, unlike the target. It retains all three
`sendto` calls; the shorter control that kept a single live DWORD through
conversion merged the two one-byte reply call sites and was rejected.

The selected link emits 1,449 callable / 1,508 payload bytes, down from
1,455 / 1,512. The complete byte comparison drops from 1,294 to 1,284
unequal bytes. The four-state FuncInfo and unwind map match. The frame
reservation, four cleanup receivers and physical switch destinations remain
open. A 1,024-byte reply-buffer control still reserves `0x858` instead of
`0x890` and moves the receive buffer farther from its native home. Keep the
minimum known reply storage until its capacity is supported independently.

`build/receive-loop-work/sol-turn4-selected-receive-proof.json` replays the
complete envelope and EH. This diagnostic admits the same intervening
stack `MOV` in the dispatch guard as the exact caller witness; the formal
root comparator still rejects that non-native guard order. The exact thread
entry, lock constructor/destructor, acceptance and rejection all replay.

## Separate the receive result from the dispatch length

Native code saves the unadjusted receive result at `ESP+0x14` before the
first guard's branch. It decrements EAX for the case checks and independently
reloads and decrements the saved count for each callback. VC8 instead
computes and spills one adjusted count in the selected link. Spelling
`received - 1` separately in the callbacks, changing signedness, or using
postdecrement gives the same full 1,508-byte payload. Computing the size
inside every case restores ECX as the switch index, but removes the shared
decrement before dispatch and grows the payload to 1,536 bytes. Keep the
current source rather than moving the formal guard check. The fresh link
still has 1,284 differences and retains the exact lock destructor,
acceptance and rejection helpers. See `pi-receive-dispatch-size.txt` and
`pi-receive-current-peers.json` under `build/receive-loop-work/`.

## Complete main control flow

The initial direct-edge audit reached only 226 bytes because dispatch at
`41D86D` is indirect. Raw instructions at `41D859` zero-extend the opcode,
subtract one, reject indexes greater than 13 and index the 14-entry dword
table at `41DD50`. Seeding precisely those destinations closes **364
instructions/all1424 main bytes**, with no overlap, escaped direct branch,
unreached main bytes or additional indirect jump. The sole RET is at `41DD4F`.

The following 56 table bytes are metadata, not part of the callable extent.
Their SHA-256 is
`5160d7cf990c7db8cba03302f230877d399c2ca515846b226e8443ff8c4a57da`.
The table maps these opcode values; packet meanings remain provisional:

| Opcode | Destination | Observed length gate / action |
| ---: | --- | --- |
| 1 | `41D93B` | Payload 36; compare two embedded endpoints, reply 3 or forward 21-byte packet 2 with a converted port |
| 2 | `41DA0E` | Payload 20; send one-byte packet 3 to the embedded destination |
| 3 | `41DA40` | Publish 16-byte sender address at owner+3C; transition state+144 from 2 to 3 |
| 4 | `41D874` | Payload 4; find sender peer, update peer+1C and clear peer+14, or update matching primary peer+DC/+D4 |
| 5 | `41DA82` | Payload length equals word at `packet+0x15` plus 24; call private `415560` |
| 6 | `41DAA8` | Payload length equals word at `packet+0x09` plus 12; call private `415AB0` |
| 7 | `41DACD` | Payload 4 and state+144 equals 3; call private `415B90` |
| 8 | `41DAF4` | Payload 68; call `415C10` |
| 9, 10, 12 | `41DD22` | Resume receive loop |
| 11 | `41DB0C` | Call `413170` with peer+10, or `415340` for the matching primary peer with terminal value FFFF |
| 13 | `41DBE0` | For matching primary sender clear+D4; dispatch callback slot+8 under its lock |
| 14 | `41DC6C` | Clear peer+14, then dispatch callback slot+C with peer handle and payload |

The 1024-byte receive buffer is zeroed once before the loop. Each iteration
calls the PE-attested WS2_32 `recvfrom` thunk at `6898BA` using socket+28 and
a16-byte sender address. The unsigned length check accepts 0..1023 and rejects
SOCKET_ERROR and 1024; payload length is the result minus one. Several cases
have no independent payload-length gate. Do not add a new zero-length guard
or clear the buffer again when recovering source. Running+74 is checked before
the first receive and at the common continuation. `sendto`, `ntohs` and
`htons` independently resolve through the target PE import directory.

## Locks, EH and remaining source boundary

Three critical-section wrappers are observed at owner+84, +E0 and +120;
their native critical sections begin four bytes later. The peer container is
at+FC, with a sentinel at+100. `412A60` queries an IP-key range and checks
peer ports, returning a checked iterator. Native multimap semantics are an
inference from its tree/iterator and equal-range behavior, not a new library
exclusion claim. The iterator accessor at `413890` uses ESI; the lookup and
several protocol helpers also consume private register arguments. External
fastcall declarations would not preserve their actual contracts.

The loop's GS/EH handler is `6BE54C`,46 bytes, hash
`c9d6b556d9a8247ab1dd2def2ceda19beb2234c720dbf29bcc47447542855c08`.
It supplies FuncInfo `6E4D60` (magic 19930522), whose four-entry unwind map is
at `6E4D40`. States 0..3 each unwind directly to state-1 through 11-byte chunks
at `6BE520`, `6BE52B`, `6BE536` and `6BE541`. Each derives a local lock guard
from the enclosing EBP and tail-jumps to lock-guard destructor `401870`.
These are compiler auxiliary chunks, not additional independent authored
functions or an excuse to include the adjacent jump table in the main body.

The selected source uses the separately reviewed native
`multimap<unsigned int, Peer20 *>` and vector layouts. Original source/TU
visibility, template boundaries and the large reply-storage frame remain
open. The actual receive caller and ordinary C++ helper definitions
generate EAX owner for the checked peer lookup and ESI owner for rejection. There is no external custom-register declaration or synthetic
caller. The endpoint-list and peer lookup remain nonexact. For the current
comparison and the exact rejection witness, see
[UDP receive helpers](NETWORK_UDP_RECEIVE_HELPERS_2026_10_30.md).

## Complete source and preserved edge cases

The source retains every opcode gate in the table above. The received buffer
is 1024 bytes and zeroed once, and sender length is initialized to 16 once.
Unsigned receive-length filtering rejects errors and 1024 while retaining
zero-length datagrams. The source does not invent an empty-packet guard:
the retained opcode byte and size-1 behavior remain as observed.

Opcode 1 compares IP/port fields in two packed 16-byte endpoints. Equal endpoints
produce one-byte opcode 3 to the sender. Otherwise the handler constructs
opcode 2, copies the complete sender 16, and replaces its embedded port with
`htons(port)`; a low 16-bit value below 1024 first adds `ntohs(sender.port)`.
It forwards 21 bytes to the second embedded endpoint. Only the first 17 reply
bytes are written: the trailing four bytes remain untouched in the target.
The selected 21-byte local preserves that fact without zeroing them or guessing
the original larger local capacity. Opcode 2 replies with one-byte opcode 3 to
its embedded endpoint. Opcode 3 publishes the entire sender 16, then changes
state 2 to 3 under the native endpoint lock.

Opcode 4 manually locks the peer table. A found peer receives its report at+1C
and counter+14=0. On a miss, the peer lock is released before a scoped endpoint
lock compares the primary IP/port, updates owner+DC and clears+D4. Opcode 11
uses a scoped peer lock; the found-peer path removes its signed slot bits and
exits that scope. The miss path destroys that guard before constructing a
separate endpoint guard, then calls ordinary connection 415340 with
`(null, 0, null, FFFF)` only for the matching primary sender.

Opcodes 13/14 preserve manual endpoint/peer locking and release that lock
before a scoped callback guard. Opcode 13 clears the primary probe counter and
calls callback slot+8; opcode 14 clears the found peer counter, saves its slot
and calls slot+C. Their payload lengths are the actual receive result minus
one. Manual locks are not upgraded to RAII: native lookup failure/exception
behavior differs from the four observed scoped guards. The ordinary source's
FuncInfo independently has exactly four states, each unwinding to-1, matching
the target's four independent cleanup scopes.

Opcode 7's complete same-TU helper calls slot+4 with its packed DWORD and sets
state 9 before guard destruction. Opcode 8's complete helper clamps its signed
count only above 4. A matching published IP/port returns without further writes;
otherwise it backs up/publishes endpoints, writes marker+148=FFFFFFFF, clears
the native endpoint vector and appends the clamped count, then writes state 2.
Negative and zero counts still publish the first endpoint and clear the vector.
No new lower-bound guard is added.

The source reconstructs opcode 5 request 415560 after checking its complete
physical entry: ECX sender, EDX request, one stack owner pointer, saved
remaining registers and RET4 fit a normal fastcall prototype. Acceptance 415AB0
uses a private ordinary stdcall definition whose real link supplies native
ECX sender and EDX owner; see [UDP acceptance](NETWORK_UDP_ACCEPT_2026_10_16.md).
The connection 415340 declaration preserves its ordinary ECX receiver, four stack
slots, RET 16 and observed AL 0/1 result. These are typed native contracts,
without register forwarding wrappers; original source spelling remains unknown.

## Earlier COFF and mixed-link controls

The earlier minimum-storage source reserved 470 bytes versus target 890.
It emitted 1,456 callable bytes followed by the 56-byte switch table.
All selected relocations resolve, including internal switch destinations,
the full GS/EH handler and every native/protocol call. The main remains
nonexact, first at+0x16 in frame allocation; the affected native callback
remains 14/14 through the actual full loop definition with GS enabled.

A pinned `/GL` compile and real `/LTCG /NODEFAULTLIB` control includes the
actual ordinary-COFF acceptance and peer-removal implementations, native VC8
runtime/WS2_32 libraries and attested data/IAT bindings. Its private source
uses the genuine peer-removal view's declaration and implementation. The link
stops at LNK2001/LNK1120 for exactly two genuine missing bodies: request 415560
and connection 415340 at this earlier checkpoint. Request 415560 is subsequently
implemented in [the request checkpoint](NETWORK_UDP_REQUEST_2026_10_16.md),
leaving only connection 415340. No stub, fake return, executable ABS symbol or forced
unresolved link is introduced. This does not prove that LTCG is required or
that the remaining source inputs would make the full loop exact.

## Reproduction and analysis state

Build `cross-v106a-network-winsock-receive-thread` for the COFF probes, then
compare the exact callback separately from the open request and connection
functions:

```bash
scripts/repo-python scripts/build.py --unit cross-v106a-network-winsock-receive-thread --json
scripts/repo-python scripts/compare-unit-object.py cross-v106a-network-winsock-receive-thread build/match-units/CrossV106a_NetworkWinsockReceiveThread.obj --address 0x0041D7B0 --json
```

Build `exact-first-network-rejection` for the current linked receive-loop
context. In that image, compare the accepted lock, acceptance and rejection
functions at `0x00401870`, `0x00415AB0` and `0x00415B90`. Comparison of the
loop at `0x0041D7C0` now produces a strict body and switch mismatch with
all linked cleanup regions verified. The diagnostic above also counts the
remaining byte differences. A boundary audit without the table cannot close
the switch; use the table-seeded target CFG below.

Direct Ghidra inspection independently attests executable/program SHA, base, entry
marker, x86 Windows identity and every mapped .text byte before analysis. Decompiler
output remains a private hypothesis. Supported names, complete main extents,
return/parameter widths and ECX versus native stdcall storage are saved and checked
in a fresh read-only session. The source checkpoint adds the supported 15C-byte owner
prefix and native address/peer/map/vector types; complete original owner size
remains separately reviewed as 314. Only one Ghidra process runs at a time,
with 768MiB and two active processors.

## Subsequent connection-chain closure

The later [connection and handshake-worker checkpoint](NETWORK_UDP_CONNECTION_2026_10_16.md)
implements 415340 and 415D60 in the actual receive TU. A genuine mixed COFF/LTCG
image now links with all actual peer-removal, acceptance and platform-thread
inputs and zero missing implementations. Earlier missing-input statements above
are historical. Native EH/GS replay and original packet storage remain open;
this link success adds no authored exact credit.

## Complete switch contract and expanded caller graph, 2026-12-02

The linked receive context pins the entire 1,480-byte owned payload: 1,424 callable
bytes followed immediately by fourteen DWORD destinations at 41DD50. Its hash
is `02210eed5a0dd95eb01f1ec29486e561442657f4b1d27da797a928000ca74d55`.
A fresh raw-PE traversal seeded by that exact table reaches all 364 instructions,
with one RET at 41DD4F. Callable ownership remains 1,424 bytes. Future acceptance
must compare every table word as well as the main body.

A private five-CIL-TU control combines the actual receive, peer-removal,
acceptance, thread-handle and BGM allocation sources. The four lock classes use
one ordinary shared definition; the existing unsigned-list/vector library COFF
inputs and actual CRT/Xiph/Winsock libraries close the link. Guard methods are
not exported. `/LTCGOUT` also emits a real native COFF object for full replay.
The receive result is 1,468+56 bytes versus native 1,424+56, still with frame
470 versus 890. Request1355 and worker1009 emit 1290 and948 bytes. The rejection
main remains exactly122, but its cleanup still uses EAX and fails the native
ECX ABI. Its shared constructor also specializes to15/native25; the destructor
remains13 bytes with three unequal register bytes. The larger real graph does
not close these boundaries.

A separate ordinary-source control places case4 first, following native physical
order. It retains 1,456+56 bytes and the wrong frame/register allocation. Using
the raw received count minus one at both payload callbacks is byte-neutral in
that phase. Neither source control is retained. Packet capacity and actual
source/link ownership remain the useful unresolved inputs.

The target-only CFG packet and current formal comparison are `target-switch.json`
and `receive-full-payload.json` in `build/network-context-work/`. `expanded.py`
recreates the bounded shared-guard graph; `expanded-comparison.json` and
`expanded-receive-diff.txt` record its complete replay and remaining unbound
endpoint-vector erase. The native COFF is compiler output, not reconstructed
source or exact credit.
