# Network rejection: exact body and cleanup EH

`NetworkWinsock_receive_rejection @ 0x00415B90` matches all 122 bytes and
all 79 bytes of its cleanup EH. The original receive loop calls it at
`0x0041DAEA` with the owner in ESI and packet pointer on the stack.

The real VC8 all-CIL graph joins receive, acceptance, peer removal and
thread-handle code. Linking the existing `NetworkReceiveLock` destructor as
a public root preserves its normal ECX receiver; the rejection helper itself
remains unexported. The destructor at `0x00401870` replays 13/13 with its
`LeaveCriticalSection` IAT reference. Without that root, the same graph
matched the 122-byte body but passed EAX to the destructor from the unwind
funclet. Sharing a nominal guard type between the three network owners did
not fix the ABI. The ordinary COFF build instead differed in the scheduling
of the EH state store.

| Owned EH region | Native address | Bytes |
| --- | --- | ---: |
| Handler | `0x006BD688` | 27 |
| Cleanup funclet | `0x006BD680` | 8 |
| FuncInfo | `0x006E3C5C` | 36 |
| Unwind map | `0x006E3C54` | 8 |

The caller witness decodes the full receive loop and its 14-entry switch on
both sides, verifies the source dispatch/table relocations and finds the
unique direct call. This does not match the caller's bytes; its stack homes
and register allocation remain open. `receive_endpoint_list @ 0x00415C10`
is also nonexact.

```sh
scripts/repo-python scripts/build.py --unit exact-first-network-rejection --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-network-rejection \
  --address 0x00415B90 --address 0x00401870 --json
```

The ordinary receive entry, guard constructor, request key and checked-access
controls replay unchanged. Both linked allocator origin anchors and the
receive TU's emitted template witnesses also replay.
