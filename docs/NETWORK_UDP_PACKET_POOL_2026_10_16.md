# UDP packet-pool and owner lifetimes

## Current comparison

`exact-first-network-udp-lifetime` reproduces the packet-manager constructor
at `0x00413780` (**145 bytes and the complete three-state cleanup EH**), the
normal destructor at `0x00413820` (**98 bytes**), the compiler-generated
scalar deleting wrapper at `0x004138B0` (**30 bytes**) and the owning UDP
constructor `0x00412B10` (**357 bytes plus a 27-byte handler, 13 cleanup
funclets, FuncInfo and unwind map**). The wrapper is not counted as authored
code. The owner destructor `0x00412CC0` (333 bytes) remains nonexact.

```sh
scripts/repo-python scripts/build.py --unit exact-first-network-udp-lifetime --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-network-udp-lifetime \
  --address 0x00412B10 --address 0x00413780 --address 0x00413820 --json
```

This is the current linked unit, not the older standalone packet-pool or
owner-construction probes. Real unsigned list/vector instantiations keep the
shared normal-ABI helpers while the private packet-deque cleanup retains its
ESI receiver. Both source and native vtables are checked through their
primary RTTI and deleting entries. The packet constructor uses an ordinary
C++ constructor: the native stack receiver and `ret 4` are selected by the
real call from the UDP owner at `0x00412C3E`, not by an artificial declaration.

## Target layout

In the original Japanese 1.06a executable, UDP owner vtable `0x006D6C5C`
identifies `CNetworkUDP` and pool vtable `0x006D6C64` identifies
`CHandleManager<NET_PACKET_UDP_BUFFER>`. The packet pool begins at owner
`+0x17C`, ends before the separate event field at `+0x1E0`, and is destroyed
at native site `0x00412D2E`. The owner ends at `+0x314`.

| Pool offset | Member | Size |
| --- | --- | ---: |
| `00` | Primary vptr | 4 |
| `04` | `deque<NetworkUdpPacketBuffer41C>` | 20 |
| `18` | `vector<NetworkUdpPacketBuffer41C*>` | 16 |
| `28` | `vector<unsigned int>` generations | 16 |
| `38` | `list<unsigned int>` free indices | 12 |
| `44` | Current generation | 4 |
| `48` | Virtual critical-section wrapper | 28 |

Pool acquisition zeroes `0x41C` bytes and the native deque growth uses the
same stride. The send paths establish the payload at `+0x1C`; an independently
observed DWORD load from the free-list node establishes the index width.
The owner's `+0xFC` is the real IP-key multimap. The exact key/mapped
semantics of the separate tree at `+0x15C` remain unknown.

## UDP owner constructor

The old comparison stopped at cleanup funclet 6 because four unwind actions
used the wrong receiver register:

| State | Owner member | Native receiver | Old receiver |
| --- | --- | --- | --- |
| 6 | Peer multimap `+0xFC` | EAX | ESI |
| 10 | Endpoint vector `+0x14C` | ESI | ECX |
| 11 | Pending tree `+0x15C` | EAX | ESI |
| 12 | Token deque `+0x168` | ECX | ESI |

Three source facts recover all four:

- `+0x14C` is the real `std::vector<NetworkReceiveAddress16>` used by the
  receive source, not a `vector<unsigned int>`. The 16-byte address type now
  lives in `src/network/NetworkReceiveAddress.hpp`.
- `std::deque<unsigned int>::~deque()` is an ordinary COFF instantiation
  (`src/library/UnsignedDequeCleanup.cpp`).
- The two real `_Tree::_Tidy` members are instantiated in a separate CIL input
  with inlining disabled (`src/library/NetworkWinsockTreeCleanup.cpp`).
  Instantiating the map destructors instead leaves both tree funclets in ESI.

`src/network/NetworkWinsockConstructorLinked.cpp` declares those three
instantiations `extern` and includes the runtime source. Both node allocations
(`0x00412B7E`, `0x00412BEB`) replay to the folded `_Buynode` at `0x00413E80`,
and the primary vtable binds to `.?AVCNetworkUDP@@`.

The constructor keeps the critical-section base vtable in EBX and stores it
at `+0x84`, `+0xE0`, `+0x120` and `+0x1E4`. `linked_pe.py` accepts that
register-held vptr only through an explicit `vptr_seed` that names the load
site and table. The store set must match the target's exactly.

The destructor's source FuncInfo still has a different state count from the
target's 11 states, so its comparison is blocked by the cleanup-only
FuncInfo check.

## Owner destructor EH states (2026-12-09)

The target owner destructor `0x00412CC0` has 11 unwind states, which stop at the
endpoint vector (`+0x14C`): its FuncInfo has no state for the pending map
(`+0x15C`), the token deque (`+0x168`), the send pool or the last critical
section, so LTCG knows their destruction cannot throw. Ours has a twelfth state
because the deque `_Tidy` comes from the COFF input `UnsignedDequeCleanup.cpp`,
which LTCG cannot see. Compiling `_Tidy` as CIL with default inlining makes its
body match `0x00413A90` exactly and gives the destructor the target's 11 states.
But a CIL `_Tidy` with no outside reference becomes an LTCG flex function (`this`
in ESI), while the target keeps `this` in ECX. Referencing it from the COFF
destructor keeps ECX but brings the twelfth state back, apparently because an
externally referenced function loses its nothrow summary. `MdmAllowFlexParams`
(`0x10C59420`) also vetoes flex for symbol flags `0x2400`, `sym+0x50` bit 4 and
inline assembly; which of those, if any, applies to the target's `_Tidy` is open.
The experiment was reverted.
