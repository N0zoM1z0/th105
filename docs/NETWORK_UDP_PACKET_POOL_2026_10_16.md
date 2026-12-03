# UDP packet-pool and owner lifetimes

## Current comparison

`exact-first-network-udp-lifetime` reproduces the packet-manager constructor
at `0x00413780` (**145 bytes and the complete three-state cleanup EH**), the
normal destructor at `0x00413820` (**98 bytes**) and the compiler-generated
scalar deleting wrapper at `0x004138B0` (**30 bytes**). The wrapper is not
counted as authored code. The owning UDP constructor `0x00412B10` (357 bytes)
and destructor `0x00412CC0` (333 bytes) remain nonexact.

```sh
scripts/repo-python scripts/build.py --unit exact-first-network-udp-lifetime --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-network-udp-lifetime \
  --address 0x00413780 --address 0x00413820 --address 0x004138B0 --json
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

## UDP owner constructor: retained diagnostic

The configured comparison for `0x00412B10` stops at cleanup funclet 6, before
accepting its main body. Raw unwind-table inspection shows 13 matching state
transitions, but mismatched receivers at states 6, 10, 11 and 12:

| State | Owner member | Native receiver | Configured receiver |
| --- | --- | --- | --- |
| 6 | Peer multimap `+0xFC` | EAX | ESI |
| 10 | Endpoint vector `+0x14C` | ESI | ECX |
| 11 | Pending tree `+0x15C` | EAX | ESI |
| 12 | Token deque `+0x168` | ECX | ESI |

The unselected `address-deque-tidy-ob0` trial in `build/udp-ctor-work/`
changes the owner view to the endpoint vector used by the actual receive
source, instantiates the token-deque destructor as ordinary COFF, and
instantiates the two real VC8 `_Tree::_Tidy` members in a separate `/Ob0`
CIL input. This recovers the four native receivers. Instantiating the two
map destructors instead left both tree funclets in ESI. The retained
`provider-trial.py`, `cleanup-inspect.py` and `address-deque-tidy-ob0.txt`
show the inputs and the remaining comparison boundary.

The next replay must cover all 357 main bytes, the complete handler and
unwind regions, and the typed relocations. Verify both native node-allocation
calls (`0x00412B7E`, `0x00412BEB`) to `0x00413E80` and the primary RTTI/vtable
binding. Recheck the exact pool witnesses in the same graph before changing
credit. The trial has not yet passed that comparison.
