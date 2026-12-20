# UDP initialization and native worker ownership

The current source uses [`CNetworkUDP::initialize`](SEMANTIC_HISTORY.md#udp-socket-and-worker-initialization)
with the shared peer records and real thread handles. The notes below
record how the initializer and its SDK callees first matched.

## Preserve the shared deque cleanup's ECX entry

`NetworkWinsock_initialize_udp` at `0x00412E10` now matches all **441 bytes**.
The old link specialized `std::deque<unsigned int>::_Tidy` to take its
receiver in ESI, so the initializer could not keep its own receiver there
across that call. Retaining the real SDK member through a comparison-link
export keeps the native ECX entry at `0x00413A90`. VC8 then keeps the owner
in ESI and uses EDI for both the initial state and the socket-failure
reference decrement. No C++ source or calling-convention declaration changes.

The complete replay verifies 13 relative fields and 16 absolute fields,
including the three exact thread addresses. The call at `0x00412F3D` reaches
the real cleanup, whose full 104 bytes match including its loop alignment.
The four standalone Winsock entries and both MenuConnect callers at
`0x00442530` and `0x004425D0` still match. See `build/goal-21/udp/` for the
formal comparisons and `initializer-tidy-proof.json`.

```sh
scripts/repo-python scripts/build.py --unit cross-v106a-network-udp-initialize-linked --compare --json
```

## Exact peer-vector growth through the mixed worker link

`vector<NetworkInitializePeer20>::_Insert_n @ 0x00413EC0` now matches all
**590 callable bytes**, two alignment bytes and **177 EH bytes**, including
both catches at `0x00414039` and `0x00414045`. In `NetworkInitializePeerGrowth.hpp`
the reallocation copies from const pointers into the new buffer. The two
in-place moves still call the SDK's outlined mutable `_Umove`. With mutable
sources on all paths, VC8 either inlines the in-place moves into their copy
calls (613 bytes) or outlines the reallocation copies too (560 bytes).

The five linked support bodies also match: `_Umove`, `fill`, backward move,
uninitialized fill and uninitialized copy. The mutable and const copy
instantiations both match the native entry at `0x004145C0`. The eight bodies
in this assignment/erase/growth chain total **1,044 exact callable bytes**;
the independently proven allocator remains exact. Reproduce the complete
chain and EH with `scripts/repo-python scripts/linked_peer_allocator_origins.py`.

## Exact peer assignment and range erase

The real mixed worker link reproduces `_Assign_n @ 0x004139D0` (120)
through the initializer's call and checked range `erase @ 0x00413BE0`
(114) through `_Assign_n`. All seven call sites, the cookie reference and
22 bytes of inter-function alignment match. The compiler folds the actual
count of 16; the assignment takes its seed in EDX and its vector on the
stack, and calls the out-of-line erase and growth before returning with
`RET 4`.

`scripts/repo-python scripts/linked_peer_allocator_origins.py` builds and
replays these two bodies with the existing 81-byte allocator proof. Keep
the receive thread in ordinary COFF: compiling it as CIL in this context
moves its receiver to EDI and expands the exact 14-byte entry to 16. This
is a separate compiler-origin link, not a replacement for the 441-byte
initializer candidate below.

The earlier `/Ob0` and `/O2` split-provider growth controls produce 476
and 641 bytes respectively, including both catches and their continuations.
Measuring only to the first catch symbol undercounts both. See
`build/udp-init-current/cont36-growth-complete-extents.log`.

## Earlier: restore the vector call and thread addresses

The original `cross-v106a-network-udp-initialize-linked` replay compared the whole
`0x00412E10` body. The separate CIL `erase` and `_Insert_n` implementations
restore the `0x24` aligned GS frame and the native `_Assign_n` interface:
the vector is pushed, the peer value is in EDX, and the callee pops four
bytes. The linked body is **441 bytes with 174 differences**; the earlier
COFF body emitted 439 bytes and differed at 427 common positions.

All 13 relative and 16 absolute fields replay, including the actual IAT
slots and the three exact worker entry addresses. The first difference at
`0x00412E26` is the owner move: the target keeps `this` in ESI and uses EDI
for the constant shared by the state store and reference release. The
candidate holds `this` in EDI and uses immediate ones. Naming a scalar for
that constant, or using it in the inlined decrement, does not change the
allocation. The four exact standalone Winsock bodies and all five exact
sender-link entries still match.

```sh
scripts/repo-python scripts/build.py --unit cross-v106a-network-udp-initialize-linked --compare --json
```

See `build/udp-init-current/cross-v106a-network-udp-initialize-linked-19.json`
and `initial-state-19.log` for the complete comparison and the constant
lifetime controls.

## Out-of-line `erase` and `_Insert_n` give the native `_Assign_n` ABI (2026-12-09)

Keeping `vector<NetworkInitializePeer20>::erase(first,last)` and `_Insert_n`
out of line fixes the `_Assign_n` interface. Declare both `extern template`
in the initializer's LTCG TU and instantiate them in a separate `/Ob0` CIL
input. LTCG then passes the value in EDX and the vector on the stack, with
the count of 16 folded away (`push eax; lea edx,[esp+10]; call; ret 4`), as at
`0x00412E51`. A scratch LTCG pair shows the same switch: with both members
inlined, the vector goes in EBX instead.

A trial link with that change built and linked; its prerequisites are listed
below. The initializer then matched the target's frame, calls and inlining,
including the inlined `network_winsock_release` on the socket-failure path.
The remaining difference is register colouring: the target keeps `this` in
ESI and the constant 1 in EDI (shared by `state_144 = 1` and the inlined
`sub [refcount],1`), while the link keeps `this` in EDI and uses immediates.
An inline-parameter renumbering probe (K = 1 to 128) does not move it.

The link needed:

- the two types in a shared header (`winsock2.h` before `windows.h`);
- an out-of-line `NetworkInitializeThread8::wait_for_exit` as COFF, like the
  constructor TU's own copy;
- the send, receive, probe, receive-lock, connection start/worker, accept,
  peer-removal and thread-runtime sources as COFF;
- SDK contracts for `socket`, `bind` and `closesocket`. Their thunks are at
  `0x006898B4`, `0x006898C0` and `0x006898C6`, and their WS2_32.Lib members
  have ordinals 23, 2 and 3.

At the time the trial lacked attested callback addresses for `0x00416D90`
and `0x00416F40`. The configured link above uses their now-exact entries
and the original IAT slots directly; it needs no change to the comparison
tools.

## LTCG reproduces the aligned frame; `_Assign_n` ABI still differs (2026-12-08)

The native aligned GS frame (`and esp,-8; sub esp,24`) is LTCG codegen for
the 32-byte `NetworkInitializePeer20` local passed to `assign(16, peer)`.
The COFF compile keeps a 4-byte-aligned frame here; see the
[shutdown note](NETWORK_UDP_PREPARE_SHUTDOWN_2026_10_16.md#match-through-ltcg-with-eight-byte-aligned-packet-storage-2026-12-08).

A trial linked unit compiled `NetworkWinsockRuntime.cpp` with `/GL`. The
real send, receive and probe entries, peer removal, connection sources and
`BattleThreadHandleRuntime.cpp` were linked as COFF. For the link,
`NetworkInitializeThread8::start` called `BattleThreadHandle::wait_for_exit`,
and `_g_winsock_data`, `__imp__wsprintfA` and `__imp__MessageBoxA@16` were
bound. The link succeeded and the frame aligned. LTCG still passed the
vector to its own `_Assign_n` in EBX; the native `0x004139D0` takes the value
in EDX and the vector on the stack, and the owner then moves from ESI to EDI.
The comparator also rejected one unattested absolute reference
(`0x1000D100` in the trial image). The trial was not kept. Next, compile
`_Assign_n`'s callers and callees (`0x00413BE0`, `0x00413EC0`) as they are
in the target before retrying.

## Observed target boundary and callers

The original Japanese TH10.5 v1.06a target has SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
`NetworkWinsock_initialize_udp @ 00412E10` has 149 instructions /441 bytes,
all reached by raw CFG traversal. Three RET 8 exits, no indirect jump, no
escaped branch or remote chunk, and surrounding INT3 padding establish its
complete main boundary. Body SHA-256 is
`e1f2b573d83afe2ba21e29b92e87702aad50aad9427e80f24ea90b02d394a686`.

Two independently canonical-exact MenuConnect methods call this entry:
442530 at 4425AF and 4425D0 at 442652. ECX supplies their UDP subobject at+3B4;
two DWORD stack slots supply the 16-byte connection-key pointer and port.
The raw entry independently reads those slots and all exits pop eight bytes.
Only AL 0/1 is established. Source uses bool; original bool/char spelling is
unknown. The earlier UI int declaration merely forwards full EAX in one
wrapper and does not prove a meaningful upper 24-bit return contract. That
shared header is left for a complete consumer/return review.

## Complete recovered behavior

`src/network/transport/NetworkWinsockRuntime.cpp` contains the full initializer and its
real socket-bind helper alongside the already exact Winsock lifetime/error
functions. The method-focused owner view names only supported fields, with
native vector/deque/thread storage and compile-time offset/element assertions.
It reaches+17C; the separately reviewed full CNetworkUDP owner remains 314
bytes. Original class spelling and TU partition are not recovered here.

The source preserves these target operations in order:

1. Set state+144 to 1 and the peer limit+11C to 16. Assign
   sixteen 32-byte peer records, initializing only signed slot+10 to-1.
   Endpoint and remaining bytes are left untouched in the local value, as
   observed; no blanket zero initialization is invented. Clear active count+118.
2. Copy the four-DWORD key to owner+4, then copy it again to owner+14.
   Acquire the process-wide Winsock runtime through exact 41DDC0. On failure,
   return false without socket creation or later cleanup/thread operations.
3. Store `socket(AF_INET, SOCK_DGRAM, 0)` at+28. On INVALID_SOCKET, report
   the exact CP932 socket-error text and release the runtime reference before
   returning false. The source's real release call naturally inlines here,
   including reuse of zero/one constants already live in the caller.
4. Call the private bind routine 413080. On failure, call exact 41DEC0 and
   return false. No new socket close or address clearing is added to this path.
5. Free a nonnull prior buffer+78 and clear its pointer. Set running+74 and
   call the native token deque's clear operation at+168. The observed 413A90
   callee releases the deque's storage as well as emptying its elements.
6. For each thread wrapper+5C/+64/+6C, first call exact wait-for-exit414640,
   then create a native thread with the UDP owner, zero flags, null security
   and zero stack-size arguments, and wrapper+4 as thread-id destination.
   Store each returned handle. Entry points are 416D90,41D7B0 and 416F40.
   Set the first two priorities to 15, including when creation returns null;
   the third has no priority call here. No new API-error guard is inserted.

The source key is a16-byte value and the peer is a32-byte POD; its only
initialized local field is slot+10. Active-count meaning is independently
corroborated by reviewed peer removal 413170. Request 415560 subsequently compares active count+118 with+11C before
allocating a peer, establishing the limit role independently of this initial
constant. The source field is now named `peer_limit_11c`.

## Actual private interfaces and source controls

The complete 120-byte peer assignment callee 4139D0 receives its record pointer
in EDX and vector pointer on the stack, copies 32 bytes, erases the old range,
then inserts sixteen values. Its native insertion callee independently has
constant 16. This supports `peers.assign(16, value)` semantics; original
template/TU specialization and its private boundary remain unknown. No new
compiler/library exclusion or authored credit is assigned to these callees.

The complete 68-byte bind routine 413080 receives owner in ECX and port in EAX,
with no stack parameters. It writes AF_INET at owner+2C, converts the port
through htons, writes INADDR_ANY and binds the complete 16-byte address. Its
padding bytes are retained. SOCKET_ERROR reports the original CP932 bind text
and returns AL 0; success returns AL 1. Every caller of the shared error reporter
discards incidental EAX, so no fabricated status value is introduced there.

The initial user-constructor/temporary peer control produced 398 bytes without
a GS cookie. The explicit POD local, with only slot initialized, produces the
observed GS protection and 442 bytes. Public/private member-access controls for
bind are byte-neutral apart from symbol spelling: their 76-byte ordinary
member still loads/pops a conventional stack port parameter. These controls
are evidence about this source shape, not a general GS or compiler recipe.

A complete file-local `static bool __stdcall` bind definition and its actual
initialization caller naturally produce the target ECX/EAX private interface.
The whole helper is 68/68 in a diagnostic canonical comparison, and the
initializer becomes 439/441 nonexact. There is no external custom-register
prototype, forced compiler attribute or synthetic caller. Original member
versus file-local source form remains unknown. A subsequent independent
bounded acceptance records the complete 68-byte bind below; the initializer
continues to be source-present/nonexact.

A separate file-local assign wrapper around the same native operation emits
only a nine-byte wrapper and leaves the initializer unchanged. It does not
recover the target 120-byte boundary and is not retained. The selected source
uses the direct native assign operation. No copied STL body, aligned dummy
record, inert local or frame-padding adjustment is added.

## Full canonical results and remaining link boundary

All initializer relocations resolve, including native callback pointers,
the Winsock ordinal IATs and full NUL CP932 texts. Ordinary COFF function
pointer replay uses the actual SDK stdcall callback declarations and pinned
target entry bytes. It does not create executable ABS bindings for a linked
PE or provide implementation/exact credit for those callback declarations.

| Address | Source / target bytes | Result |
| --- | ---: | --- |
| 412E10 initialization | 439 /441 | Nonexact at+0, aligned frame/private assign and API pointer allocation |
| 413080 socket bind | 68 /68 | Exact, naturally private ECX/EAX entry |
| 41DDC0 acquisition | 148 /148 | Exact; adjacent 103 metadata bytes separately verified |
| 41DEC0 release | 47 /47 | Exact |
| 41DEF0 error reporter | 84 /84 | Exact |

The smallest source control has no aligned EBP frame. Target assigns the peer
value through EDX plus one stack pointer; standalone native `_Assign_n`
instead uses the normal receiver/count/value interface. Target caches
CreateThread in EBX and directly reads SetThreadPriority twice; the ordinary
candidate allocates EBP and EBX to those pointers. No partial prefix or
same-sized diagnostic is accepted as exact.

A real pinned `/GL` compile followed by `/LTCG /NODEFAULTLIB` link at this
checkpoint stops with LNK2001/LNK1120 for the three actual thread-entry symbols
and the new thread-view wait declaration. The wait and send bodies are
recoverable from other reviewed source units. The service callback 416F40 is
subsequently source-defined in
[the probe-worker checkpoint](NETWORK_UDP_PROBE_WORKER_2026_10_16.md), retaining
this initializer's existing callback symbol. The receive loop subsequently
gains full nonexact source in [the receive checkpoint](NETWORK_WINSOCK_RECEIVE_2026_10_16.md);
request 415560 is now implemented in [the request checkpoint](NETWORK_UDP_REQUEST_2026_10_16.md),
while its connection 415340 link input remains missing. No `/FORCE`, stub, fabricated return,
import facade or executable ABS binding is used to bypass them. This is a
concrete limit of the attempted source unit; it proves neither that LTCG is
required nor that a completed linked unit would match the initializer.

```bash
python3 scripts/audit-candidate-boundaries.py 0x00412E10 --json
python3 scripts/build.py --unit cross-v106a-network-winsock-runtime --json
python3 scripts/compare-unit-object.py cross-v106a-network-winsock-runtime build/match-units/CrossV106a_NetworkWinsockRuntime.obj --json
```

The complete comparison intentionally returns 1 for initialization. Fresh
accepted-only comparison selects 413080/41DDC0/41DEC0/41DEF0 and preserves all four.
The target-backed origin rule pins the full main hash, both exact caller
edges, seven exact helper edges and native callback/IAT fields. The separate
bind adds 68 authored exact bytes; initialization remains nonexact. No new
exclusion rows are added. Only the affected runtime source unit is replayed.

## Accepted socket-bind boundary

`NetworkWinsock_bind_udp_socket @ 00413080` is independently canonical
**68/68**, SHA-256
`db31570b87c5c3560214f32a8027e3b96488c1c75703b712326b0b03a4959a3f`.
All 26 instructions are reachable, with two plain RET exits and no indirect
jump, escaped edge, remote chunk or extra executable tail. Its complete
source COFF section is 68 bytes. The sole instruction-checked incoming E8 is
412EFC, and a raw absolute-entry scan finds no function-pointer references.

The complete real caller and normal typed file-local definition produce the
private ECX owner/EAX port interface under ordinary `/O2 /GS`. The source
does not declare an external custom-register ABI or use a register wrapper.
Its native htons/bind IATs, CP932 error text and call to the complete real
error reporter all replay; endpoint bytes+34..3B are retained. This proves a
reproducible source/byte result, without recovering original member versus
file-local spelling or making the 439-byte caller exact.

```bash
python3 scripts/build.py --unit cross-v106a-network-winsock-runtime --json
python3 scripts/compare-unit-object.py cross-v106a-network-winsock-runtime build/match-units/CrossV106a_NetworkWinsockRuntime.obj --address 0x00413080 --json
```

The result is `build/network-udp-bind-formal.json`. A fresh build and focused
accepted-only replay preserve this 68-byte body and the existing 148/47/84
helpers. Ghidra saves and independently reads back the supported name,68-byte
body, ECX/EAX pointer/scalar storage, zero stack pop and AL:1 bool return.

## Direct analysis and gate

IDA preflight reports a different executable and is not used for analysis.
Direct Ghidra first attests executable/program SHA, base, entry marker,
x86 Windows identity and all mapped .text bytes. Owner/key/peer types, the
complete 441-byte main extent, physical ECX/key/port storage and AL return,
plus EAX-port and EDX-value callee storage, are saved and checked in a fresh
read-only invocation. Existing runtime 689D25 uses Ghidra's standard
`security_check_cookie` call fixup, consistent with the independently
VC8-attested15-byte checker preserving EAX. This avoids mistaking the cookie
call for the authored result; decompiler output remains a hypothesis.

One process uses 768MiB heap/two CPUs. Private probes and saved analysis stay
below `.analysis/`; temporary database copies and compiled probes are removed.
The local CI gate passes 155 tests and `git diff --check` passes. No all-unit
replay or new aggregate exact claim is made.

## Subsequent connection-chain closure

The later [connection and handshake-worker checkpoint](NETWORK_UDP_CONNECTION_2026_10_16.md)
implements 415340 and 415D60 in the actual receive TU. A genuine mixed COFF/LTCG
image now links with all actual peer-removal, acceptance and platform-thread
inputs and zero missing implementations. Earlier missing-input statements above
are historical. Native EH/GS replay and original packet storage remain open;
this link success adds no authored exact credit.

## 2026-11-01 complete real worker link and allocator ownership

The current receive/send/service bodies and actual thread wait now close a
seven-TU all-CIL initialization graph. Four explicit opaque-view connections
in origin-only generated contexts select real implementations; source files
and the ordinary comparison unit stay unchanged. Sole public initialization
export retains actual callback uses, no fake providers or COFF barriers.
Original peer allocator 413C60/81 is whole canonical with complete exception
proof. Linked initialization 470/native441 remains nonexact; ordinary 439/native441
and accepted 148/47/84/68 helpers freshly retain their results. See
LINKED_PEER_ALLOCATOR_2026_11_01.md. The old unresolved-link observation is historical.
