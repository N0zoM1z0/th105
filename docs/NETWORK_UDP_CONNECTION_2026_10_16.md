# UDP connection and handshake-worker link closure

## The starter matches with a COFF thread-start provider (2026-12-10)

`0x00415340` now matches **542/542**, plus the 79 bytes of lock cleanup EH.
Compile `BattleThreadHandleRuntime.cpp` as COFF in the starter's LTCG unit:
this keeps the real `start` call in thiscall form instead of inlining
`CreateThread`. Preserve the lock destructor's ECX entry for the cleanup
funclet. The starter pushes the real linked worker's address at `0x004154EB`.

With those boundaries, the remaining 24 differing bytes were register
choices. Binding the DNS result to `const char *const &` restores the load
into EAX and the schedule of the two endpoint copies, the handoff address
and the unlock. Changing only the pointed-to type or naming the DWORD value
left all 24 differences. The targeted worker and receive units stay exact;
see `build/receive-next/handshake/{start-formal,worker-start-ref,rejection-start-ref}-dec10.json`.

## The connection worker is exact with its starter in the link (2026-12-10)

`0x00415D60` now matches all **1,009 bytes** in
`cross-v106a-network-winsock-connection-worker`. The link includes the real
aligned starter `0x00415340` and `BattleThreadHandle::start`. Use ordinary
`NetworkUdpPacketBuffer41C` locals: they inherit alignment and acquire the
native `0x420` spacing and `0x870` frame without a new ESP mask. An explicitly
over-aligned packet type makes LTCG realign the worker; omitting the starter
leaves a `0x864` frame and delays a register save.

Bind the first checked endpoint before the published address. This keeps
EDI as the socket until the native endpoint setup. For the request copy, test
the supplied handoff WORD but take the length from the packet header, then
reload it after copying. This restores the initial `MOVZX EAX` and the later
`MOV AX` at `0x00415E01`. Using either length for both roles leaves one of
those loads wrong.

The native comparison covers 17 relative calls and five absolute fields.
The four new SDK bindings attest the pinned `socket`, `bind`, `closesocket`
and `htonl` short import members and their canonical ordinal thunks. All five
accepted receive-loop comparisons also replayed exact. See
`build/receive-next/handshake/{formal,rejection}-dec10.json`.

## Earlier: the worker's extra frame word is alignment padding (2026-12-09)

All stack slots of `0x00415D60` match up to the request packet buffer, which
ends at frame offset `0x868` in both builds. The target then leaves four
unused bytes before the GS cookie (`0x86C`, frame `0x870`); the COFF build
puts the cookie at `0x868` (frame `0x86C`). `0x870` keeps the eight-byte
aligned packet owners aligned without an `and esp,-8`, which is what LTCG does
when it trusts the entry's alignment. The worker is only reached through the
`CreateThread` argument pushed at `0x004154EC`, like the send-thread entry
that also pads instead of realigning (see the
[send worker note](NETWORK_UDP_SEND_WORKER_2026_10_16.md)). A plain LTCG link
of this source realigns instead, so the missing piece is the same: what tells
LTCG that these thread procedures start aligned.

Compiling the worker as CIL together with its real address-taking caller
(`NetworkWinsockConnectionStart.cpp`) and `BattleThreadHandle::start`
(`BattleThreadHandleRuntime.cpp`), all in `exact-first-network-rejection`,
still realigns: `and esp,-8; sub esp,874`. Seeing the whole `CreateThread`
path does not make LTCG trust the entry alignment (2026-12-09).

The receive link now takes the connection-start implementation from
[`NetworkWinsockConnectionStart.cpp`](../src/network/transport/NetworkWinsockConnectionStart.cpp)
as ordinary COFF. It registers the checked owner and handoff with the
worker in [`NetworkWinsockConnectionWorker.cpp`](../src/network/transport/NetworkWinsockConnectionWorker.cpp).
The receive caller passes all four stack arguments without exporting the
start routine.

## Give each handshake packet its own aligned storage

The native opcode stores put the probe at settled `ESP+0x54` and the
request at `ESP+0x474`. Two independent 8-byte-aligned packet wrappers give
the existing `0x41C` packet owners the native `0x420` spacing. Unlike one
aligned pair, this keeps the pacing handle at `ESP+0x20`. The complete
1,009-byte worker drops from 86 to **75 differences**: all 22 relocations
replay, all 21 calls have their native destinations, and 20 calls also land
at their native sites. The frame is now `0x86C` vs. native `0x870`, and the
copy path still reloads the WORD with `MOVZX`, not `MOV AX`.

In the shared COFF TU, introducing the aligned type changes the unrelated
request's instruction scheduling (295 to 498 differences). Moving the
actual CreateThread worker to its own TU preserves the request's callable
and EH while retaining the 75-difference worker. The ordinary receive
thread entry, linked receive loop with all 14 switch destinations and 158
EH bytes, acceptance, rejection, and lock cleanup stay exact. See
`build/receive-next/worker-separate-packets-{coff,coverage,receive-coff,request-eh,root}.json`.

## Align the connection handoff on the stack

The target aligns ESP to eight bytes, then passes its 16-byte handoff from
settled `ESP+0x1C`, an eight-aligned address after the frame saves. Aligning
that local in `0x00415340` restores the EBP frame, the `0x20` reservation,
and the native argument and lock homes. The ordinary COFF body grows from
524 to **542 bytes** and drops from 499 to **272 differences**. The complete
8-byte cleanup, 27-byte GS handler, 8-byte unwind map, and 36-byte FuncInfo
now all match with their relocations. Alignment of the lock instead grows
the reservation and does not recover its cleanup home.

The first body mismatch is the EH-state store at `0x004153B5`: the target
stores the state just after entering the lock, while the COFF build schedules
it after the state load. Array allocation cleanup and the private vector
append call also still differ. The exact receive loop and MenuConnect
finalizer retain their native calls. See
`build/receive-next/start-handoff-align-selected-{coff,proof,root,menu}.json`.

## Give the retry count and socket address independent lifetimes

Once the candidate rollover is in place, independent locals still spill the
request count. The stack order now matches the target: retry count, socket,
length, and pacing handle at settled `ESP+0x14/+0x18/+0x1C/+0x20`, then the
local address at `+0x28`. The 1,009-byte body drops from 96 to **86 differences**.
Twenty of 21 calls are still at native sites, and the accepted receive code
is unchanged. See `build/receive-next/worker-scalar-selected-{coff,coverage,root}.json`.

The read-only C2 trace shows the count merging with the address in the old
build and sorting with the scalars in the new one. An aligned packet pair
restores the request to `ESP+0x474` but swaps the pacing-handle group with
an anonymous spill in the three-way sort tie. That control leaves 77
differences and is not selected. Both traced builds reproduce their
untraced hashes. See `build/receive-next/worker-scalar-frame.txt`.

Binding the published endpoint after the initial vector check gives the
native EDI socket register, but VC8 then delays the EBP save until the
loop. Binding the lock before the empty-vector guard restores the entry
save and keeps the socket register, but hoists the six-byte lock-address
calculation before the first empty-vector branch. That control has 92
differences. Keep
the earlier endpoint binding until the lock address and save can be
separated. See `build/receive-next/worker-first-lock-placement.txt`.

## Earlier: check the next candidate before resetting the probe count

Bind the checked vector entry before clearing the count and publishing the
endpoint. The worker's entire candidate-rotation window
`[0x00416062, 0x0041609C)` now matches, including the bounds-failure call and
16-byte endpoint copy. This brought the 1,009-byte COFF body from 144 to 109
differences. Initializing the bind flag before creating the auxiliary socket
then restores the store and call at `0x00415E6B..0x00415E73`, leaving **96
differences**. Twenty of 21 calls sit at native addresses; only the initial
candidate bounds-failure call is still displaced. The receive loop, its
switches and EH, and all exact peers replay unchanged. See
`build/receive-next/worker-early-bound-selected-{coff,coverage,root}.json`.

## Use the probe count for the first send to the previous endpoint

The word at `0x00415FB4` is written from BX, the low 16 bits of the live probe
counter. Only the sends to the published endpoint use literal zero. Using the
counter removes two bytes from the earlier immediate store. Reloading the
request's WORD size only on the copy path adds those two bytes back before the
handshake loop. Moving the retry-count initialization after acknowledgement
then recovers the store order in the prelude.

The worker at `0x00415D60` remains 1,009 bytes and drops from **433 to 144
differences**. All 21 ordered call targets match; 18 are at native sites. Only
the socket call and two checked vector failure calls are displaced. The
17 REL32 and five DIR32 fields replay. The receive loop retains all 14 switch
words and 158 EH bytes, its three linked helpers and the ordinary thread
entry stay exact, and the request payload and cleanup are unchanged. See
`build/receive-next/worker-probe-reload-selected-{coff,coverage,root}.json`.

The post-copy reload still uses `MOVZX` instead of `MOV AX`. The frame is
`0x864` rather than `0x870`; the request and retry count remain at settled
`ESP+0x470` and `+0x24` instead of `+0x474` and `+0x14`. An 8-byte-aligned
packet pair recovers the request address but not the frame or the other
homes. Keep the separate packet owners and follow the live state slots.

## Earlier: use real packet buffers in the worker

Replacing the minimum-size wire objects with views into two
`NetworkUdpPacketBuffer41C` payloads, grouping the socket address with the
request retry counter, and binding the published endpoint before the loop
recovered the 1,009-byte extent and dropped the earlier 945-byte build from
933 to 433 differences. See
`build/receive-next/connection-packet-selected-{coff,coverage,root}.json`.

## Observed target and boundaries

Only original Japanese 1.06a SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`
is used. IDA still reports another executable and is not used. Raw PE CFG
audits close both bodies without missing bytes, external tails, indirect
jumps, invalid decoding or overlap:

| Entry | Instructions / bytes | Native ABI | Full body SHA-256 |
| --- | --- | --- | --- |
| `415340` |160 /542| ECX owner; endpoint, port, packet, size in four stack slots; AL 0/1; RET 16 |`5adc2f59eba3c9831a6813a1bf82cfe0e803ae2e9db354c558524d6f83089b3b`|
| `415D60` |286 /1009| stdcall handoff pointer at stack 4; EAX 0; RET4 |`96a7f05395f2e1d7f83cc661e6448e87ba2688726fbe50acc4a751f5d24383f5`|

Connection has normal calls from receive `41DBD6` and the independently exact
MenuConnect finalizer `4426F2`. The latter supplies a40-byte ConnectPacket40;
the former passes null endpoint/data and the FFFF reuse sentinel. Connection
registers worker 415D60 at `4154EB` through the real 8-byte native thread owner
and its separately accepted `414600` start implementation. These caller,
protocol, state and ownership operations establish authored provenance for
both entries; no generated container/helper gains new exclusion credit.

## Connection behavior

Before locking, a nonnull worker handle is queried with GetExitCodeThread;
exit code 259 rejects another start. The API result is discarded and its local
output is not initialized by the target. Under the endpoint wrapper+E0/native
E4 scoped lock, state 2 or 3 rejects the operation.

For size below FFFF, release the old buffer+78 through array delete 68AA26,
publish WORD size+7C, allocate a nonempty replacement through array new 665B8A
and copy it, or clear the pointer for zero size. FFFF
preserves both old fields. No allocation-failure recovery is invented. A16-byte
stack handoff stores owner+0, WORD size+4, data pointer+8 and DWORD copied+C;
the unused two bytes following size remain untouched.

A nonnull endpoint writes AF_INET and htons(port) to owner+A0/A2, then tries
inet_addr. Result FFFFFFFF uses gethostbyname and its first address; null host
or null first address rejects the operation. No extra h_addr_list null guard,
address-family check or rollback is added. A null endpoint retains the existing
A0 address, as required by the real receive retry caller.

Copy all 16 endpoint bytes into published+3C and previous+4C, clear the native
candidate vector+14C and push the retained/resolved endpoint. Publish state 2,
start 415D60 with the stack handoff and poll its copied DWORD through 16ms waits
on the stored worker handle. Start's bool result is discarded; the target has
no separate failure exit. The endpoint guard remains held until acknowledgement
and success return. The worker copies the handoff before trying that lock.

Connection prologue points to the complete 27-byte handler `6BE158`, SHA-256
`bdcc78d85c1ef9c87c7a30a484b78603f7859d057dc8c7da8c0ab1b69ba6de55`.
Its FuncInfo `6E488C` has magic 19930522, one unwind state, map `6E4884` and
flags 1. State 0 unwinds to-1 through the 8-byte cleanup `6BE150`, which derives
the guard at EBP-0x24 and tail-calls its real destructor. Main RETs are 41553D
and 41555B. The aligned COFF handoff now reproduces both exits and all
four EH records; the main body is still nonexact.

## Worker behavior

Capture the native worker handle before acknowledgement. Build opcode 5 with
key 16 at+1, owner WORD24 at+11, low byte of peer limit 11C at+13, WORD payload
size at+15 and copied data at+19. Holes+14/+17/+18 remain untouched. Its
transmitted length is 25+WORD size. Only after copying this data, store DWORD1
at handoff+C (`415E1D`); the main function can then release its stack handoff.

Create a separate UDP socket with AF_INET/SOCK_DGRAM/protocol0. Its zeroed
local endpoint uses htonl(0) and port
`htons((unsigned short)timeGetTime() %1000 +11000)`. The target import is
WINMM timeGetTime at 6C0258, not GetTickCount. A negative bind result closes
the socket immediately; only a successfully bound auxiliary socket is used
or closed at final cleanup. Socket failure does not abort the handshake.

Reset candidate index+148. An empty candidate vector skips the loop. Otherwise
publish candidate 0 to+3C, then take/release the endpoint lock manually on every
iteration, with no EH guard added:

| State | Observed policy |
| --- | --- |
|2| Send 37-byte opcode 1 with both endpoints=published and port 0 through the main socket, and through the bound auxiliary socket when available. Replace the first endpoint with previous+4C; send main-socket probes to that previous address with the low WORD of the probe counter, then owner WORD24+probe counter, then ntohs(local auxiliary port)+counter when auxiliary bind succeeded. The second endpoint stays published. Signed `probe_count++ >32` advances the candidate index; exhaustion sets state 6. Otherwise check the next vector entry, reset the count, then copy the endpoint. Reset the request retry counter. |
|3| Send the prepared opcode 5 request through the main socket to published+3C. Signed `request_count++ >100` sets state 6. Reset the probe counter. |
|other| Clear the loop flag. |

If running+74 is zero, set state 6 after the state-specific work. Unlock, wait
128ms on the captured worker handle, then check the loop flag. Thus state 6
publication does not itself skip the current wait or the next state check.
The 37-byte probe has a WORD at+21 and two untouched tail bytes+23/+24.
The worker returns zero after closing only a successfully bound auxiliary
socket. Its sole RET4 is 41614E; it has GS protection and no EH frame.

## Source inference and storage unknowns

Normal C++ thiscall and stdcall signatures explain the physical entries.
Source char versus bool spelling for connection is not uniquely determined by
AL 0/1; the existing actual caller contract uses char and is preserved. Packed
wire views, native vector operations, scoped connection lock and manual worker
locks follow the target. No volatile flag, failure recovery or additional
packet initialization is introduced without evidence.

The native packet addresses are `0x420` apart, which motivated the two
packet-buffer views. The first control moved to 992/1,009 bytes with a
`0x860` frame. Grouping the retry counter with the auxiliary address then
restored the callable extent. See `build/receive-loop-work/sol-turn23-connection-state.txt`
for those earlier controls.

## Genuine linked control and verification

Calls use the actual existing class declarations; there are no substitute bodies,
executable ABS symbols or `/FORCE`. Only attested nonexecutable data/IAT bindings
are absolute link inputs.

The link succeeds with zero unresolved implementations. Connection is also
exported to preserve its real external UI call surface; without that visibility
an exploratory link specialized it to the receive caller's FFFF/null arguments
and eliminated real DNS/copy behavior. The corrected diagnostic retains the
complete 542-byte connection body; worker is 948 bytes. These lengths are not
canonical exact claims. The main receive map extent also contains switch
metadata, so its map extent is not an accepted callable boundary.

At this stage, the ordinary receive callback remained 14/14 exact, and the
148/33 dependency controls remained exact in origin review. The receive
loop, request, connection start and worker were not yet exact. The fully
linked callback was also 14 bytes; the receive loop was later accepted with
its EH and switch data.

Reproduce the focused build and comparisons:

```bash
python3 scripts/audit-candidate-boundaries.py 0x00415340 0x00415D60 --json
scripts/repo-python scripts/build.py --unit exact-first-network-connection-start --compare --json
scripts/repo-python scripts/build.py --unit cross-v106a-network-winsock-connection-worker --compare --json
scripts/repo-python scripts/build.py --unit cross-v106a-network-winsock-receive-thread --compare --json
```

The direct Ghidra save and separate readback re-attest
the executable, mapped .text, entry, x86 Windows language and both complete
bodies; owner/handoff types and physical argument/return storage are saved.
Decompiler locals and imported prototypes remain hypotheses; raw bytes decide
the packet offsets, handle capture, acknowledgement and loop lifetimes.

## Linked whole-body discriminator

The next bounded pass restores observed handoff publication order (copied 0C,
owner, data pointer, WORD size) and retains the first resolved DNS address in
a real local before null-check and dereference. Ordinary connection remains
524/542 nonexact; full receive/request/worker extents and the accepted 14-byte
callback are unchanged. Both source changes are retained as target-backed
lifetimes, without forcing registers.

Private full-body relocation diagnostics verify real named source callees and
the SDK import thunk/DLL/ordinal identities; native handler, cookie and thread
pointer replay remains explicitly hypothetical, not canonical acceptance.
With all code references resolved, baseline 542 has 158 differing bytes and first
real mismatch+E8; handoff order moves it to+105; the retained DNS pointer moves
it to+14C with 84 differing bytes. Remaining differences include the DNS value
register, endpoint-copy schedule, private vector argument placement and loop
alignment. They are real code differences, not just metadata addresses.

A direct native vector.clear control reproduces those same 84 differences, so the
existing complete wrapper is not the cause. RTM 14.0.50727.42 cl/c2/link with the
same pinned SP1 headers/import libraries and SP1 msobj80 resolver also retains
exactly those 84 differences; this mixed control is not a recovered original profile.
No additional padding, ABI adapter or profile sweep is used. The next priority is the shared 10219-byte Fighter root 4740C0, called by every roster
action root; the network residual is recorded for a later new discriminator.

The [October19 allocation-interface follow-up](ALLOCATOR_INTERFACES_2026_10_19.md)
corrects the retained source's malloc alias to real array new. Fresh ordinary
and mixed-link comparisons remain nonexact with the existing complete
payload/diagnostic counts; no new authored exact credit is claimed.
