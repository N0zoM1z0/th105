# Complete ScoreData loader 42F6F0

## Shared buffer cleanup and load loop index

The loader and writer use the same eight-byte `ScoreBuffer`. Their four
native buffer cleanup funclets tail-jump to `0x0042C910` (two per caller).
The destructor clears the cursor at `+4` before calling array delete. With
that store restored, the entire **17-byte destructor** and its REL32 match;
it is part of `exact-first-score-persist`. The writer remains **1,155/1,155**.
Separate replays match all the owned handler, unwind, and FuncInfo regions
(117 loader bytes and 111 writer bytes).

The loader now reuses the index for the two successive per-character loops
(card counts and records). That changes only the second deduplication SIB
byte at `0x0042FCE3`, which now matches. The full 1,672-byte candidate still
differs at six SIB bytes in the SDK's inlined vector-clear copy loop. Hoisting
the shared index across the common-count loop can bring the deduplication
difference back, so keep the index scoped to one character. See
`sol92-shared-exact-first-score-load.json`, `sol92-shared-index.txt`,
`sol92-final-persist.json`, and `sol92-eh.txt` in `build/score-load-work/`.

The exact scene bootstrap now calls `ScoreDataDefaultsView::load_42f6f0`
through its typed score receiver. The native direct call is `0x0043F0ED`,
after loading the global score object `0x006FCC98` into ECX. The bootstrap's
3,722 callable bytes, 158 EH bytes, and both deque providers still match.
Compiling the real caller and loader in one COFF translation unit, in either
source order, leaves the loader's same six SIB differences. See
`sol116-bootstrap.txt` and `sol116-selected-bootstrap*.json` in
`build/score-load-work/`.

The six clear-loop differences survive grouping the real record fields into
key and counter subobjects, including assignment through a nested POD. Those
controls reproduce the full current candidate. Explicit field-by-field
assignment generates a different 1,698-byte loader with a different vector
copy loop. Keep the implicit record copy and investigate how VC8 forms the
address before the fold. See `sol124-record-copy.txt` in `build/score-load-work/`.

## Exact record-vector growth path

The loader's call at `0x0042FCFB` reaches the actual SDK
`std::vector<ScoreDefaultRecord24>::push_back` at `0x0042DFC0`. All
160 bytes match, including the call to `insert` at `0x0042DF10` (170
bytes), which calls `_Insert_n` at `0x0042DBE0` (713 bytes). The three
complete bodies are now compared from the loader's own VC8 object by
`exact-first-score-load`, not inferred from a masked fingerprint in
the defaults sibling.

The replay also matches the insert's 167 EH bytes: the 27-byte GS handler,
FuncInfo, unwind and try maps, and two catch-all records targeting
`0x0042DDB0` and `0x0042DDBC` inside its compared body. Ten additional
allocator, move, copy and fill destinations match from the same object.
See `build/score-load-work/sol171-{formal,insertion}.json`. No compiler
provider is counted as authored code. This rules out the outlined growth
path as the source of the mismatch; all six differing bytes are still
in the separate inlined clear path.

Naming the adjacent count pairs or hoisting the real record before the
inner loop did not change the six SIB encodings. The complete body was
also unchanged under `/Z7`, `/Ox`, `/Ob1` and `/arch:SSE`. See
`sol168-named-lifetimes.txt` and `sol169-native-profiles.txt` in the
same directory.

## Earlier clear-loop and deduplication diagnosis, 2026-12-02

The complete loader still emits **1,672 bytes / 521 instructions with seven
unequal bytes** under pinned VC8 SP1 `/O2 /GS /GR /EHsc /MT`. Fresh full
relocation replay reproduces target SHA-256
`603c5bbb9b498dd93944cab66f78b15ad41887b5fa3ec77b890ba47dd1e54ccf`
and candidate SHA-256
`6641fe764731d97cf81c02a03bfaff9bf796c5cc9341aade96bd991d624ddf46`.
The source and exact ledgers are unchanged.

The first six differences belong to **inlined `vector::clear()`**, not the
serialized-record read. VC8's `clear()` calls `erase(begin(), end())`; its
checked iterator paths leave a generic element-copy loop in this body. The
source cursor is EAX and the destination delta is ECX. At `0x42FBC7`,
`0x42FBCD`, `0x42FBD4`, `0x42FBDB`, `0x42FBE2` and `0x42FBE9`, the target
stores six DWORDs through `[eax + ecx + displacement]`; the candidate uses
`[ecx + eax + displacement]`. The later 24-byte file-record copy agrees.
The seventh difference, at `0x42FCE3`, belongs to the second deduplication-key
comparison: target `[ecx + eax + 8]`, candidate `[eax + ecx + 8]`.

Read-only hardware tracing of the unchanged SP1 backend locates the clear-loop
fold in `CmdDoFoldDef` (`0x10C246D0`). At entry to `Color`, the six stores use
one-register `OPBASED` operands through temporary symbol 1571; the preceding
`LEA` already has delta symbol 1433 as base and cursor symbol 667 as index.
A hardware watch on the first destination's opcode stops immediately after
`0x10C24834` writes `OPINDEXED`. The fold transfers those components into the
store, retaining the candidate's order. After allocation they are ECX/EAX.
The deduplication comparison is already `OPINDEXED` at `Color` entry, so this
watch does not explain its earlier operand selection. Backend SHA-256 is
`497d1ffe57f75db8b458167bdea475f3962829e139b355a2672a4ef51c716413`;
the completed traced COFF replays to the same seven-byte candidate.

Four bounded controls were rejected:

| Control | Complete result |
| --- | --- |
| Return a real 24-byte record by value from the byte reader | Identical seven-byte candidate. |
| Keep one mutable record-vector reference for clear, lookup and insertion | 1,650 bytes / 514 instructions, 282 unequal shared-extent bytes and 22 missing bytes. The six clear-loop swaps remain. |
| Use the genuine RTM standard headers with the unchanged SP1 compiler | Identical seven-byte candidate. |
| Keep the file byte count separate from decoded entry counts | Identical seven-byte candidate. |

The vector-reference control is now fully comparable: its outlined `size()`
provider at `0x42C960` matches all 31 bytes, hash
`a7527ac09e8bd0418808b3f8f4e3bfae58ac462e794cc0037f2dbef31ba6f47c`.
Its exact decorated name was already qualified by
[`vc8-generated-score-defaults-emitted-origin-anchors.toml`](../config/vc8-generated-score-defaults-emitted-origin-anchors.toml).
The private diagnostic binds that specialization explicitly. This supersedes
the earlier unresolved-provider blocker for this control; the provider remains
compiler/library-owned and adds no authored credit.

Current evidence is under `build/score-load-work/`: `baseline.json`,
`baseline-diff.txt`, the four `*-diff.txt` controls, `record-size.json`,
`address-trace.txt`, `fold-trace.txt` and `compare-address-trace.txt`.
`trace.py` and the corresponding GDB scripts reproduce the backend probes:

```bash
scripts/repo-python build/score-load-work/trace.py src/config/ScoreLoad.cpp fold-trace fold.gdb
scripts/repo-python build/score-load-work/diff.py build/score-load-work/trace.obj
```

The next useful evidence is the earlier expression formation for the clear
`LEA` and the second checked indexed lookup, or genuine TU/link context that
changes them. Buffer-read rewrites and header-version changes did not affect
those expressions. Original source/context remains unresolved.

## Source registration, 2026-11-04

The complete source is now registered as source-present, still nonexact. A fresh
pinned compiler build emits 1672 bytes and preserves the seven unequal SIB-order
bytes and candidate SHA
`6641fe764731d97cf81c02a03bfaff9bf796c5cc9341aade96bd991d624ddf46`. The target
observer audit again reports all four bounded cases equal and the body nonexact; its
exit status 1 is expected, not an audit failure. Providers, real file I/O,
decompression and exception unwinding remain outside that test. No exact byte or
helper credit is added.

Historical references below to this function being unselected describe their
respective checkpoints.

## Superseding focused result, 2026-10-27

The newly exact story refresh 42E3F0 supplied independent evidence for testing
native vector.clear() rather than erase(begin,end). Applying that single natural
operation to the existing per-character record vector recovers the complete
**1672-byte length**, with **seven unequal bytes** instead of 1666/564. First
mismatch moves from 42F91B to 42FBC9. This is **still nonexact and unselected**;
no matches.csv, implemented.csv or authored exact-byte increment is made.

Canonical candidate SHA256:
6641fe764731d97cf81c02a03bfaff9bf796c5cc9341aade96bd991d624ddf46.
The seven residuals are SIB base/index order:42FBC9/42FBCF/42FBD6/42FBDD/
42FBE4/42FBEB use 01 instead of 08;42FCE3 uses 08 instead of 01. The same-register
address sums are commutative, but their encodings are not equal and are not
masked or rewritten. All four existing native/candidate observer cases agree.
That is bounded service/container evidence, not execution of real I/O or EH.

A genuine defaults/persist/load combined TU leaves the new seven-byte residual
unchanged while preserving 2428/2428 defaults and 1155/1155 persistence. An isolated
ordinary fieldwise record assignment control regresses to 1698/496 and is not
selected; the shared public record header is untouched. No spelling/flag grid
or manual encoding transformation follows these controls.

The final source is the original complete loader with only its vector clear
operation changed. Final CI is pending at writing; use its terminal exit file. This
scope rebuilds only the changed loader, not the complete accepted corpus. Earlier
tables below remain historical results, superseded where stated here.

The whole 1672-byte target has complete source and full relocation replay.
The public candidate is **nonexact**:1666 bytes,564 unequal shared-extent
positions, six missing target bytes, first difference 42F91B. Candidate SHA-256
is `9979a9c50f74adbc0df6a075e2665f12a74403e48ca00cc86dcadfc84e796645`.
The first 555 bytes agree. Source is unselected; no implemented.csv or matches.csv
row is added. A whole native/candidate observer audit agrees in four cases.

## Observed identity, ownership and boundary

Only original Japanese 1.06a SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`
was used. Fresh target, status and tracking checks passed. IDA again rejected
the 10350095 target; no IDA semantic queries or writes were used.
All 521 instructions/1672 bytes are reachable, with no escaping direct edges or
indirect jumps. Native RET 0 sites are 42F795,42F876 and 42FD77; eight following
INT3 bytes separate the next callable. Native AL is boolean: both fallbacks
return false and the parsed-data path returns true.
The aligned frame allocation is 74, with EH cookie and handler 6B8058. The file
is a12-byte plain CFileReader lifetime with its real five-slot vtable 6C0F34.
Two independent eight-byte owning buffers each allocate 512KiB through array
new 665B8A and release through array delete 68AA26.

The `score.dat` path, reverse/XOR policy, default fallback, availability arrays,
sets, card-count maps, story-record policy and refresh establish authored config
ownership independently of OS, codec, allocation and STL providers. The existing
scene resource bootstrap calls this address and ignores AL; its previously
provisional void declaration is corrected to bool with the corresponding
explicit decorated relocation binding. Focused caller build/audit retains 3722
bytes and 11 differences, SHA
`dd302ab4d718d3e410fedf672ea3caa5aadf75ba1daf3bdcf86e363d0ded2486`.
No additional caller exactness follows.

## Complete target behavior

Open `score.dat` with CreateFileA(access 1,share 1,OPEN_EXISTING3,attributes 80).
INVALID_HANDLE_VALUE becomes zero. A missing file calls exact defaults 42ED70
and returns false. A valid handle owns two 512KiB buffers. GetFileSize determines
the ReadFile request and the transform loop count; ReadFile's boolean and actual
byte count are not checked here. The second buffer receives the reversed first
buffer XORed with the low byte of 7*index. Codec 406890 is called with encoded
pointer/file count/decoded pointer/512KiB capacity. A zero result calls defaults
and returns false, preserving reverse buffer cleanup and handle closure.

After successful decoding, the first DWORD is skipped. Restore flags+04 and the
three 20-byte arrays+08/+1C/+30. Clear/rebuild unsigned sets+44 then+50 from
unsigned counts and DWORD keys. Clear/rebuild common counts+9C from DWORD key/
value pairs, preserving std::map insertion's first value for duplicate keys.
Read an unsigned character count. For each represented character, clear/rebuild
its map at+A8+12*index, erase the record-vector range at+198+16*index and read
an unsigned record count. Every serialized record copies all six DWORDs.
Deduplication compares only record+00 and+08; difficulty+04 and statistics do not
participate, so the first complete record wins. No 200 threshold applies in this
loader. A zero character count preserves every character map and record vector.
No file count/character count bounds checks are added to this source hypothesis.

Finally call story refresh 42E3F0, set initialized byte+00 to 1 and return true.
Both buffers are released in reverse construction order before file closure.
The public audit observes the caller policy; it does not execute codec 406890,
real file I/O, allocation implementations, STL helpers or EH unwinding.

## Newly observed shared layout

Native static initializer 6BEC30 loads g_score_data6FCC98 and calls 43E1A0 at
6BEC35; its atexit wrapper 6BF170 tail-calls43DF10 with the same receiver.
The 306-byte constructor 43E1A0 has SHA-256
`991bc3a6dde8fab75eeea8f3d07879689361f418cc7e241cc8ff31a513ec690c`.
Its real vector-construction calls pass count 20/stride12 at+A8 and
count 20/stride16 at+198. The prior defaults view's fifteen map slots plus opaque
3C-byte gap are therefore corrected to 20 map slots; record-vector capacity is
also 20. Defaults 42ED70 still loops over only 15 roster keys. No constructor,
initializer, destructor or helper is promoted or given new coverage credit.

Shared definitions now live in `src/config/ScoreDataDefaults.hpp`.
`ScoreDefaults.cpp` includes them, and focused replay preserves its entire
2428/2428 target SHAedf62017. The loader's20-slot correction is whole-payload
byte-neutral. Neither this bounded view nor the constructor evidence proves the
complete original ScoreData owner size, nominal record names or original TU.

## Finite whole-source trials

Every scored row uses the complete available COFF section and all qualified
relocations. Difference counts cover only the common extent; size remains a
separate condition. These are diagnostics, never local-window acceptance.

| Source phase | Candidate bytes | Unequal positions | Evidence/conclusion |
| --- | ---: | ---: | --- |
| First complete source, GS disabled |1536 |1469 | First 42F704; native EH cookie requires the local GS setting. |
| Native GS/EH setting |1553 |1247 | Native aligned 74 frame/cookie recovered; generic 64-byte memcpy remains external. |
| Flags getter and three 20-byte copies |1666 |627 | First 398 bytes agree; header scalar-register grouping differs. |
| One typed 64-byte header assignment |1557 |1259 | Emits REP MOVSD, absent from target; discarded. |
| DWORD-read header loop |1589 |1283 | Retains a loop, absent from target; discarded. |
| Four real header-field copies |1666 |658 | First 555 bytes agree. |
| Scalar getter uses memcpy instead of dereference |1666 |658 | Whole-payload byte-neutral; getter implementation lane closed. |
| Read set keys through actual output locals |1666 |564 | Native key-reference argument/lifetime shape recovered further. |
| Independently proved 20-slot capacity |1666 |564 | Whole-payload byte-neutral; retain corrected layout. |
| Shared public declarations |1666 |564 | Two public builds reproduce full SHA 9979a9c5. |

A genuine local record-vector reference control externalized vector::size().
That new provider has no qualified binding in this scope; its complete canonical
comparison is blocked and receives no invented address or diagnostic score.
The retained direct native-array accesses have no such unresolved relocation.
Remaining differences include temporary stack homes, insertion scheduling and
vector erase guard/reload/operand scheduling. No repeated spelling/flag matrix,
manual instructions, padding, inert locals or fake returns were introduced.
Standalone mismatch alone proves no LTCG impossibility. Keep these source lanes
parked until independent lifetime/TU evidence changes the question.

## Reproduction and receipts

Source: `src/config/ScoreLoad.cpp` (complete, unselected).
Unit: `exact-first-score-load` (GS enabled, pinned VC8 SP1 O2).

```bash
taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit exact-first-score-load --compare --json
```

Both commands intentionally return 1 for the recorded complete nonexact result; the
audit returns 2 for an evidence/fixture failure.

Four complete native executions and candidate replays cover missing file,
decode failure, populated data and zero character count. They pin open flags,
reverse/XOR bytes, codec capacity, set duplicate handling, first-map-value
retention, full 24-byte record preservation, value 300 above the defaults parser threshold,
pair-key deduplication, unchanged
unrepresented character slots, exact cleanup order, AL result, stack, callee
saves and FS0 restoration. These are targeted observer cases, not general codec,
malformed-file or exception equivalence. The new probe/data ownership and shared
header conservatively invalidate old accepted receipts. Fresh origin generation
and independent check both pass all 4024 rows; the current-manifest cold replay
passes 527 accepted units/all1415 functions,388331 authored bytes. The prior
score defaults remain 2428/2428 and the caller 3722-byte/11-difference body is
preserved. Float audit remains 399 ledger literals/1603 explicit mappings,2002
target references. Final local CI receipt: `local-ci.log`.

Next coherent medium peer is score persistence 42D3F0,
provisional 1155 bytes, requiring a fresh bounded preflight and early whole build.

Registration verification: defaults 2428/2428, its 205-byte implicit support,
and persistence 1155/1155 replayed exact; target-independent CI passed 1,024
tests and progress checks. The loader itself remains nonexact.

## Scalar byte-buffer ownership, November 10

`read_u32` now uses `std::memcpy` into a real unsigned object instead of a casted
unsigned load from its byte allocation. The fixed four-byte copy is fully inlined:
complete COFF contents and relocations are unchanged. All four existing observer
cases agree; the full 1672-byte body retains exactly seven SIB-encoding differences
and is still nonexact. The paired writer remains 1155/1155 exact.

## The exact defaults sibling isolates the vector-clear mismatch

`initialize_defaults_42ed70` uses the same VC8 `vector<ScoreDefaultRecord24>::clear()`
as the loader. Its copy at `0x0042F2D4`–`0x0042F2FC` has the source cursor as
SIB base and the destination delta as index, as the loader target does.
A read-only SP1 `c2.dll` trace at `Color` entry and after codegen shows that
the defaults LEA already takes the cursor first, while the loader LEA takes
the delta first. The folded stores inherit those operand orders. This is
not a last-stage binary encoding difference or evidence for a custom vector.
The traced defaults object still compares exact at `0x0042ED70` and
`0x0042D320`.

The second deduplication access at `0x0042FCE1` shows the same native operand
order in the defaults function, but naming the loader record/reference or
using the const subscript does not change its SIB byte. Keep the genuine
checked operations. The next useful control would test whether the loader's
address formation changes in a resolved LTCG context. Evidence is in
`build/score-load-work/sol69-{defaults,load}-clear.txt`,
`sol69-baseline-formal.json` and `sol70-variants.txt`; the pinned RTM build
also retains all seven differences (`sol70-rtm.txt`).
