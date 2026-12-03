# UDP connection acceptance handler

`NetworkWinsock_accept_connection @ 0x00415AB0` matches all 223 callable
bytes and all 95 bytes of cleanup EH against the Japanese v1.06a target.
The closed body runs from `0x00415AB0` through the `ret 4` at `0x00415B8C`;
its SHA-256 is `3267aef9af3bb9ddf47a699372593cbe049989009ea3a8cf9e8308430e9182e7`.

The receive loop reaches the helper at `0x0041DAC3` on opcode 6 after
checking the payload length against the word at payload+8 plus 12. The
native call puts the sender address in ECX, the UDP owner in EDX and the
packet pointer on the stack. The helper returns unless owner+0x144 is 3.
It then locks the endpoint wrapper at +0xE0, copies the 16-byte sender to
+0xC0 and clears the probe counter at +0xD4. Under the nested callback
lock at +0x84, it calls slot 0 of the optional callback at +0x80 with the
packet code, payload and length. It clears state +0x144 before releasing
the callback and endpoint locks in reverse order.

## What recovered the bytes

Both native cleanup funclets call the same destructor as rejection.
The linked sources now use that same `NetworkReceiveLock` class. The
exported destructor root preserves its ECX receiver and replays 13/13.
Sharing the guard fixes both funclets but alone leaves the main body's
two incoming register saves reversed. Declaring the private helper with
owner before sender gives the real VC8 receive link the native register
assignment: ECX sender and EDX owner. The source uses a normal `__stdcall`
function; its actual linked caller supplies those private registers,
without a register adapter or public fastcall claim.

| Owned EH region | Native address | Bytes |
| --- | --- | ---: |
| Handler | `0x006BD6C0` | 27 |
| Endpoint cleanup funclet | `0x006BD6B0` | 8 |
| Callback cleanup funclet | `0x006BD6B8` | 8 |
| FuncInfo | `0x006E3C90` | 36 |
| Unwind map | `0x006E3C80` | 16 |

The complete receive-switch witness checks the actual direct edge and the
source dispatch relocations. The receive loop is still nonexact.

```sh
scripts/repo-python scripts/build.py --unit exact-first-network-rejection --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-network-rejection \
  --address 0x00415AB0 --address 0x00415B90 --address 0x00401870 --json
```
