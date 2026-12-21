# ScoreData loader `0x0042F6F0`

`src/config/ScoreLoad.cpp` matches all **1,672 bytes** under VC8 SP1
`/O2 /GS /GR /EHsc /MT`. The body has 521 reached instructions and returns
at `0x0042F795`, `0x0042F876` and `0x0042FD77`. Its relocated SHA-256 is
`603c5bbb9b498dd93944cab66f78b15ad41887b5fa3ec77b890ba47dd1e54ccf`.

```sh
scripts/repo-python scripts/build.py --unit exact-first-score-load --compare --json
```

The loader's 33-byte GS handler, three cleanup funclets and 60-byte EH
metadata also match, along with the vector insertion chain and the bootstrap
caller. See `sol220-exact-first-*.json`, `sol220-eh.txt` and
`sol220-insertion.json` under `build/score-load-work/`.

## Count and map decoding restore the vector-clear operand order

Read the five container counts directly into the reused `count` with
`ScoreBuffer::read`. Construct the two maps' `value_type` directly from the
key and value rather than converting a `pair<int, int>`. Each change alone
leaves the six mismatches; together they reproduce the whole function. The
SDK's checked `vector::clear()` and the implicit record copy are unchanged.

The inlined clear's generic copy loop uses the source cursor (EAX) as the
SIB base and the destination delta (ECX) as the index. A read-only VC8 SP1
trace shows both the loader and the already exact defaults function start
with cursor first after loop induction elimination. `FactCanonSort`
(`0x10B26860`) reverses the loader's `OPADD` when its delta ranks 91,392
against the cursor's 87,872. Count reads alone narrow the gap to 32. With
both source changes the cursor ranks 87,648 and the delta 84,224, so the
compiler keeps cursor first. `BuildAddr` carries that order into the `LEA`,
and `CmdDoFoldDef` copies it into all six stores. See `sol218-{load,defaults}.txt`,
`sol219-trace-counts-read.txt` and `sol220-rank-selected.txt`.

Explicit `erase` with separate iterator locals lost six bytes. Compiling
alongside the bootstrap or defaults, binding the record-vector receiver,
and changing the record copy did not solve the operand order. Keep the
character-map and record loops' shared `index`; sharing it with the common
map loop changes the second deduplication lookup at `0x0042FCE3`.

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
  `0x0042D3F0` matches all 1,155 callable bytes and 111 EH bytes. See
  `sol92-final-persist.json` and `sol220-eh.txt`.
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
though defaults initializes only 15 roster keys. The current owner is
`src/config/ScoreData.hpp`; each `StoryCardResultRecord` still occupies
24 bytes. The original nominal class extent beyond the observed owner
prefix and the original TU are unknown.
