# ScoreData loader `0x0042F6F0`

`src/config/ScoreLoad.cpp` is registered as source-present, not exact. Under
VC8 SP1 with `/O2 /GS /GR /EHsc /MT`, all 1,672 bytes compare with six SIB
encoding differences. The target body begins at `0x0042F6F0`, has 521 reached
instructions and returns at `0x0042F795`, `0x0042F876` and `0x0042FD77`.

```sh
scripts/repo-python scripts/build.py --unit exact-first-score-load --compare --json
```

Expect the loader comparison to report a mismatch; its compared SDK
providers match. The canonical candidate SHA-256 is
`0ecc22bb37fefc5aab1b4c8b9ec7eb12b4a8fb49f3350782f30da517c20176ce`.
See `sol171-formal.json` and `sol203-clear-inputs.txt` under
`build/score-load-work/`.

## The exact defaults sibling isolates the vector-clear mismatch

The six SIB bytes at `0x0042FBC9`, `0x0042FBCF`, `0x0042FBD6`,
`0x0042FBDD`, `0x0042FBE4` and `0x0042FBEB` belong to the generic copy
loop left by VC8's inlined, checked `vector::clear()`. The target uses the
source cursor (EAX) as base and destination delta (ECX) as index; the candidate
reverses them. This is not the copy that reads a record from the file. The
older seventh difference, at `0x0042FCE3` in the second deduplication key
lookup, was fixed by sharing the count and record loop index within each
character. Sharing that index with the common-count loop brings it back.

The exact defaults function `0x0042ED70` uses the same library operation. Its
stores at `0x0042F2D4` through `0x0042F2FC` have the target operand order. In a
read-only SP1 backend trace, the `LEA` already takes the cursor first in
Defaults and the delta first in Load at entry to `Color`. `CmdDoFoldDef`
(`0x10C246D0`) transfers that order to the six stores. Compare the earlier
formation of those `LEA` operands using `sol98-*-address-origin.txt`,
`sol98-*-machine-pass.txt` and `sol69-clear-phase.gdb` in
`build/score-load-work/`. The final store fold is not where the orders diverge.

Keep the genuine clear and implicit record copy. Explicit `erase` with
checked-iterator locals shrinks the body to 1,666 bytes and still swaps the
SIB operands. A vector reference across clear, lookup and insertion outlines
an exact 31-byte SDK `size()` at `0x0042C960` but worsens the loader. A record
returned by value, nested POD assignment, separate key/value reads and the
RTM headers are byte-neutral; copying each field individually changes the
loop. Naming counts and using a signed or const character count are also
neutral. The actual bootstrap caller and the defaults sibling were each
compiled with the loader in both source orders without changing the body.
A shared typed inline clear and outlining the defaults call were neutral.
Combining the writer with the loader in a single TU hit conflicting Win32
declarations, so that control did not produce a comparison. See `sol98-*`,
`sol116-bootstrap.txt`, `sol124-record-copy.txt` and `sol203-*`/`sol204-*`.

## Exact surrounding code

- The loader calls SDK `push_back` at `0x0042DFC0` from `0x0042FCFB`.
  That body, `insert` at `0x0042DF10` and `_Insert_n` at `0x0042DBE0` match
  160, 170 and 713 bytes respectively. The replay also checks ten additional
  allocation and copy destinations and all 167 EH bytes for `_Insert_n`,
  including catch targets `0x0042DDB0` and `0x0042DDBC`. These providers are
  compiler-owned. See `sol171-{formal,insertion}.json`.
- Both load and persist use an eight-byte `ScoreBuffer`. Its 17-byte
  destructor at `0x0042C910` clears the cursor at `+4` before array delete.
  Four native cleanup funclets tail-jump to that destructor. The writer
  `0x0042D3F0` matches all 1,155 callable bytes. The loader's own 117 EH bytes
  and writer's 111 EH bytes match separately. See `sol92-eh.txt` and
  `sol92-final-persist.json`.
- The exact scene bootstrap `0x0043E2E0` calls the loader at `0x0043F0ED`
  with ECX set to the score object at `0x006FCC98`. Its 3,722 callable and
  158 EH bytes match with the typed receiver. See `sol116-bootstrap.txt`.

## Target behavior and layout

The loader opens `score.dat` for shared read. A missing file or zero decode
result calls defaults and returns false. A valid file owns two 512 KiB
buffers. The file size controls both the requested read and the reverse/XOR
transform (low byte of `7 * index`); the read result and actual byte count
are not checked here. Codec `0x00406890` receives the transformed bytes and
output capacity. Buffers are released in reverse order before the file closes.

After decoding, skip the first DWORD. Restore flags at `+0x04` and three
20-byte arrays at `+0x08`, `+0x1C` and `+0x30`. Rebuild the unsigned sets at
`+0x44` and `+0x50` and the common count map at `+0x9C`. For each represented
character, rebuild its count map and clear its record vector. All six DWORDs
of each 24-byte record are retained; deduplication compares only keys at
`+0x00` and `+0x08`, so the first complete record wins. Map insertions also
retain the first value. Unrepresented slots are untouched and the defaults
parser's 200 threshold does not apply. The loader then calls story refresh
`0x0042E3F0`, sets the initialized byte and returns true.

The static initializer at `0x006BEC30` calls the score constructor
`0x0043E1A0` on `0x006FCC98`. Its native vector construction calls establish
20 maps (stride 12, `+0xA8`) and 20 record vectors (stride 16, `+0x198`),
though defaults initializes only 15 roster keys. These fields are shared in
`ScoreDataDefaults.hpp`; the complete original owner size and TU are unknown.
