# Factory-native IDA workflow

On 2026-10-29 at 21:12–21:14 UTC the registered `th105-ida` provider
exposed 46 allowlisted operations through Factory-owned stdio and passed a
read-only preflight. This records that session, not the identity of the
database a later session opens.

The metadata matched the canonical Japanese 1.06a executable: SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`, MD5
`2ae711a6c92c4addbdbf526bc61d8e59`, 3,129,344 bytes, base `0x00400000`. The
independently retrieved entry point was `0x0068B9D2`. Factory labels this initial check
metadata-only; it must not be reported as full mapped-byte verification.

The same five 16-byte samples as `scripts/check-ida-mcp.py` were read from the
database and compared with the pinned raw PE: `0x00401000`, `0x0068B9D2`,
`0x00420000`, `0x00570000` and `0x006B0000`. All agreed. This checks samples, not
the whole mapped image. The inventory probe returned `0x00401000` with a
provisional size of 52; its 17 disassembly lines, decompilation, callers and
callees all worked.
The byte-read fallback followed failed global-value queries for the code probe.

The legacy repository bridge failed before connecting during that check
because its Python runtime lacked `mcp` 1.26.0. The Factory-native provider
is independent of that runtime. Use the pinned raw PE if neither session
passes the current preflight.

For the next bounded scope, re-attest metadata/entry/sample bytes and retain
fresh results. Use the discovered schemas, not assumed tool arguments. Factory
readbacks remain provisional analysis and add zero exactness credit. Check the
operation's truncation/retained-artifact metadata; do not treat a preview as a
complete decompilation. Raw control flow, calling convention and canonical
compiler comparison still decide source acceptance.

Metadata edits are allowed only within the reconstruction task and must be
mirrored into repository evidence and read back. Target-byte patches remain
forbidden. Do not invoke a bridge shell through semantic operations or infer
that the new provider authorizes additional system/credential changes.
