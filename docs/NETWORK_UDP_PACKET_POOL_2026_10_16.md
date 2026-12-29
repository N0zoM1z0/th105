# UDP packet-pool and owner lifetimes

## Current comparison

`exact-first-network-udp-lifetime` reproduces the packet-manager constructor
at `0x00413780` (**145 bytes and the complete three-state cleanup EH**), the
normal destructor at `0x00413820` (**98 bytes**), the compiler-generated
scalar deleting wrapper at `0x004138B0` (**30 bytes**) and the owning UDP
constructor `0x00412B10` (**357 bytes plus a 27-byte handler, 13 cleanup
funclets, FuncInfo and unwind map**). The wrapper is not counted as authored
code. The owner destructor `0x00412CC0` also matches all **333 bytes**
with three INT3 bytes and **289 bytes of EH**.

```sh
scripts/repo-python scripts/build.py --unit exact-first-network-udp-lifetime --compare --json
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
at native site `0x00412D2E`. The owner is `0x200` bytes: in `CNetworkBase`
its storage spans `+0x3B4..+0x5B3`, before the packet buffer.

| Pool offset | Member | Size |
| --- | --- | ---: |
| `00` | Primary vptr | 4 |
| `04` | `deque<NetworkUdpPacketBuffer41C>` | 20 |
| `18` | `vector<NetworkUdpPacketBuffer41C*>` | 16 |
| `28` | `vector<unsigned int>` generations | 16 |
| `38` | `list<unsigned int>` free indices | 12 |
| `44` | Current generation | 4 |
| `48` | `CriticalSectionWrapper` (`CCriticalSection` in the target RTTI) | 28 |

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
  lives in `src/network/transport/NetworkReceiveAddress.hpp`.
- `std::deque<unsigned int>::~deque()` keeps its ordinary ECX entry. This
  originally required COFF; the current CIL input preserves it through the
  exported `_Tidy` entry.
- The two real `_Tree::_Tidy` members are instantiated in a separate CIL input
  with inlining disabled (`src/library/NetworkWinsockTreeCleanup.cpp`).
  Instantiating the map destructors instead leaves both tree funclets in ESI.

`src/network/transport/NetworkWinsockConstructorLinked.cpp` declares those three
instantiations `extern` and includes the runtime source. Both node allocations
(`0x00412B7E`, `0x00412BEB`) replay to the folded `_Buynode` at `0x00413E80`,
and the primary vtable binds to `.?AVCNetworkUDP@@`.

The constructor keeps the critical-section base vtable in EBX and stores it
at `+0x84`, `+0xE0`, `+0x120` and `+0x1E4`. `linked_pe.py` accepts that
register-held vptr only through an explicit `vptr_seed` that names the load
site and table. The store set must match the target's exactly.

## Keep the SDK cleanup visible to LTCG with its ECX entry

Compile `UnsignedDequeCleanup.cpp` as CIL and retain a link export for
`std::deque<unsigned int>::_Tidy`, not just for `~deque`. That keeps the
native ECX call at `0x00412D39` without the extra unwind state introduced by
COFF. Exporting only `~deque` leaves `_Tidy` using ESI and gives a 337-byte
owner destructor. The export reproduces the ABI in this comparison link;
the target's cross-TU callers also reach this shared ECX entry.

The 333-byte owner destructor matches 11 REL32 fields, six absolute references
and all 11 cleanup actions. Its saved EBP vptr feeds four critical-section
stores. Conditional deallocation branches may skip neither those stores nor
the register's setup and restore. The 357-byte owner constructor and all
three packet-pool entries still match. The same image matches the deque
cleanup's 104-byte body (including its internal loop alignment) and the
five-byte destructor thunk. The cleanup's subsequent eight-byte native gap
is not reproduced by this DLL's section placement.

See `build/udp-tidy-cil-abi/final-cleanup-extent.json`. The existing standalone
single-position tree-erase origin gate still expects a different CIL owner;
its rejection is identical in the COFF control and the current link.
