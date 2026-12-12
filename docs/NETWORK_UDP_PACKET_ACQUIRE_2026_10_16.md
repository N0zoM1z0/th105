# UDP packet slot acquisition

## Exact acquisition in the configured sender link

In the recycled-slot branch, read the output generation into a local
`unsigned` after popping the free index but before evaluating the checked
vector subscript. VC8 now keeps the generation across that check and
stores the slot in the native shared spill (`ESP+0x14`). Writing the token
field directly into `generations_28[slot]` instead kept the slot live in EDI
and delayed the token load. An explicit union for the two fresh append
arguments did not move either spill.

Preserve the ordinary ABI of `vector<unsigned>::push_back` so the fresh
append uses ECX, not ESI, and of the pool lock destructor so the one-state
unwind funclet passes the guard in ECX, not EAX. These are existing SDK and
source entries, not adapters around the acquire's private stack-self ABI.
The nonexported acquire is identified by the exact `send_client` call at
`0x004169AD`; the exact server uses the same entry at `0x00416BB5`.

The configured `cross-v106a-network-winsock-send-client` link matches all
410 bytes, 11 relative calls, four absolute fields, six INT3 bytes, and the
88-byte cleanup graph. The cleanup destructor matches all 13 bytes at
`0x00401870`, and the stock packet deque `back` matches its 82-byte body
through `0x00417706`. All five accepted sender peers remain exact. See
`build/udp-token-erase/goal-packet-capture-{linked,back-proof}.json`.

```sh
timeout 135s nice -n 19 scripts/repo-python scripts/build.py \
  --unit cross-v106a-network-winsock-send-client --compare --json
```

## Match the sender's range erase and packet deque growth

Both exact UDP senders call the same 106-byte `deque<unsigned>::erase`
wrapper at `0x004172C0`. Its call at `0x0041731C` reaches the 456-byte range
erase. In a separate link of the unmodified sender source, retain the
ordinary ABIs of `copy`, `copy_backward` and their two checked random-access
layers. That keeps the hidden result pointer on the stack; default LTCG
passes it in EAX and changes both range branches. The erase and all six
copy bodies now match, including their named calls and alignment. The five
sender peers and the 410-byte acquire remain exact in this link.

The same image matches the packet deque's 347-byte `_Growmap` at
`0x00417AF0`. Its typed maximum is `UINT_MAX / 0x41C`, the size of a packet;
it has seven relative calls, no HIGHLOW fields, and five INT3 bytes.
The smaller erase link folds packet allocation to `operator new(0x41C)`.
The separate positive-count link preserves the native call instead.

```sh
timeout 100s nice -n 19 scripts/repo-python scripts/compare-network-token-erase.py
```

Use the configured sender MAP to identify the four real copy instantiations.
The tool builds a separate verified image under `build/network-token-erase/`.
Pass `--replay` to check that image again without compiling. See
`build/udp-token-erase/goal-packet-capture-token-erase.json`.

## Match the packet append and its allocator in the same link

The exact acquisition calls the 95-byte packet deque append at
`0x00417701`. The append calls the already-matching `_Growmap` at
`0x00417A43`, then passes one in ECX to the allocator at `0x00417A65`.
That is the only direct native call into `0x00417DD0`.

Keeping the SDK allocator's hint overload visible in a separate CIL input
preserves the private runtime count. The public entry handles zero before
calling it, so no zero-count path is introduced inside the native private
allocator. The same image matches the 80-byte body, three named calls,
two HIGHLOW fields, `bad_alloc` vtable and throw records, and the 74-byte
CRT throw. The append has one INT3 byte; the allocator ends on an aligned
boundary. All six sender entries and nine erase/growth bodies remain
exact. No configured sender inputs change.

```sh
timeout 120s nice -n 19 scripts/repo-python scripts/compare-network-token-erase.py --packet-allocation
```

Add `--replay` to verify the existing image without recompiling. Report:
`build/udp-packet-joined-allocation/final.proof.json`.

## LTCG trial in the sender unit (2026-12-08, reverted)

As a private callee of the exact `send_client`, with `/GS` and the static
CRT cookie, `acquire` built at 418 bytes against 410. The COFF build is 427.
Three source details produced that:

- `packets_04.push_back(NetworkUdpPacketBuffer41C())` gives the native
  `memset` clear with only the EH-frame cookie.
- `extern template` keeps `list<unsigned>::erase` and `vector<packet *>::at`
  out of line.
- An exported `~NetworkUdpPacketPoolLock` lets the unwind funclet reach the
  shared destructor at `0x00401870`.

What still differs is the private ABI of the LTCG STL helpers: the target's
`deque::push_back` takes stack arguments, and `0x00404400` takes ESI plus a
stack value.

That trial was reverted. The current static-CRT link keeps the exact sender
peers while recovering the acquire and its cleanup.

## Observed identity, boundary and ABI

Only original Japanese TH10.5 v1.06a was inspected, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
`NetworkUdpPacketHandleManager_acquire @ 417660` owns 410 bytes through
RET 8 at `4177F7`, SHA-256
`ffc37d12373208d75b91a5ce48359fc4247ae7a6775a05e824718ea56cbdd621`.
Raw CFG traversal reaches all 125 instructions, without unowned tails,
indirect jumps, overlapping decode or escaping direct branches. Padding
isolates the body on both sides. Adjacent helper extents are not folded into
this authored boundary.

Two independently classified authored send methods call acquisition:
client `416990` at `4169AD`, and server `416B60` at `416BB5`. Both push the
output token pointer and their UDP owner+17C, then consume the EAX packet
pointer. The callee reads owner at entry stack+4 and token at+8, returning
with RET 8. Its physical interface can be described as stdcall; its original
C++ source convention remains unknown. Source keeps a normal member instead
of imposing an external private-ABI facade.

The caller immediately writes protocol opcode 0E or 0D at packet+1C,
options+14, timeGetTime timestamp+10, endpoint+0 and copied bytes from+1D.
Native manager construction/destruction and original RTTI
`CHandleManager<NET_PACKET_UDP_BUFFER>` independently establish its game
payload specialization and 0x64 layout. These facts support authored ownership
of the allocation/token policy, without classifying any new STL helpers.
See [the recovered manager lifetime](NETWORK_UDP_PACKET_POOL_2026_10_16.md).

## Complete behavior

The function acquires the manager's critical section at+48/native+4C and
retains the guard through its return or exception unwind.

When the unsigned-index free list at+38 is empty:

1. Read the fresh slot from packet deque size+14. Increment generation+44;
   if its unsigned value exceedsFFFF, assign 1.
2. Write slot as the low 16 bits to output+0, generation as the low 16 bits to
   output+2. No additional capacity, overflow or invalid-token check is added.
3. Zero one complete 0x41C-byte packet local, then push a copy into the native
   packet deque at+4. Push the address of its back element into stable pointer
   vector+18, and the output generation into unsigned vector+28.

When the free list is nonempty:

1. Read its last DWORD index, preserving both native iterator checks.
2. Increment/wrap generation and write both output words as above.
3. Pop the last free index, then write the output generation to the checked
   generation-vector element at that index. The packet and stable pointer
   remain unchanged; recycled payload is not cleared.

Both branches return the pointer stored in `slots_18.at(slot)` after releasing
the lock. The generation vector uses native `operator[]` checks; final stable
slot lookup uses `at`, including its out-of-range path. Native C++ operations
preserve the observed partial updates if a later allocation throws; no
transactional rollback is invented.

The source reuses the independently recovered `ResourceHandleToken` layout,
two unsigned 16-bit fields, and the real `NetworkUdpPacketHandleManager64`
members. Packet size is 0x41C: endpoint 16, three DWORDs, payload 1024. The new
method declaration is nonvirtual and adds no fields or vtable slots. No
assembly, byte arrays, manual iterator implementation or artificial frame
storage is introduced.

## EH and compiler context

The main body pushes handler `6BE58B`. Its full 33-byte body validates the
security context, loads FuncInfo `6E4D8C` and tail-jumps to the C++ frame
handler. FuncInfo magic is 19930522, with one unwind state and no catches.
Unwind map `6E4D84` contains state 0 ->-1 through `6BE580`: an 11-byte cleanup
derives the lock guard at enclosing EBP-430 and tail-jumps to `401870`.
These compiler chunks remain separate from the 410-byte callable and receive
no new authored or exclusion credit.

An earlier `/O2 /GS` COFF build emitted 427 bytes and separate buffer and
EH cookie setups instead of the native single cookie. Turning off `/GS`
removed that setup but still emitted 387 bytes with the wrong entry.
Standalone LTCG recovered the aligned frame but kept an ECX receiver.
Neither standalone control reproduced the behavior of the real callers.

## Boundary analysis

```sh
scripts/repo-python scripts/audit-candidate-boundaries.py 0x00417660 --json
```

The attached IDA preflight still reports the wrong executable; no IDA analysis
is used. The typed-re request records that blocked session, while all boundary,
ABI, caller, width and EH observations above come from the hash-attested PE.
Direct Ghidra independently checks executable/program SHA, image base, entry
marker, x86 Windows compiler identity and every mapped .text byte before use.
Initial decompiler output was a hypothesis with missing private-register
types, and was not pasted as source. Accepted packet/token types, physical
stack parameters, name and complete extent were saved and checked in a fresh
read-only invocation. One process uses 768MiB and two CPUs.

The original function spelling and translation-unit partition remain unknown.
