# CSV file dispatch and iterator reset

Later same-day result: both file loaders are now exact 234/267 with full cleanup
EH; The initial checkpoint and
controls below remain historical evidence.

Two complete authored functions are now canonical exact in the real CIL context:

-408E40, FileBuffer_load_csv,140 bytes:
 307c2e312bd8c97d0cb197ea1dabc28ef22560efa4cfb48adc84344cb4ce2525.
-40F730, CsvReader_reset_iterators,151 bytes:
 4baeccc6540c6f698be3d89e497f44dd296c8a0046367190e622c891e7da46b7.

The 291 bytes add no acceptance for the file/CSV loader bodies, parser, library
providers or caller EH. No partial-function or size-only credit is used.

## Raw target and actual source context

Factory-native IDA passed a fresh metadata/entry, five mapped-byte samples and
inventory/disassembly/decompiler/call-graph preflight. No analysis-database metadata
or executable bytes were changed. The 575-byte parser decompilation was only
navigation; raw switch/field/call instructions establish the source behavior below.

The 8-byte FileBufferContext owns its allocation and size. In encoded-resource
mode, load_csv copies the path into a260-byte local and replaces its last four
bytes with .cv1; otherwise it calls the plain loader. Both return their actual
callee result. The existing real reader, package lookup, node and casefold CRC
implementations close the link, with real static CRT/Kernel32 providers. The
package global is bound to its independently attested native data, not a fake
initialized substitute. The original TU partition and class names are unknown.

CsvContext owns deque<deque<string>>, its 12-byte row iterator, its 12-byte field
iterator, and comment/quote bytes. load owns the file buffer, returns false on
file-load failure, then parses and resets iterators on success. The raw 170-byte
caller is independently reached by exact default-deck loader 431E80 at 431FCC.
Its current complete source emits 176 bytes and remains unaccepted.

reset assigns rows.begin() and, only if there is a row, assigns that row's
begin() to the field iterator. This jointly controls two reader-owned iterator
members. It is game policy, not one standard-container implementation. The old
origin rule incorrectly inferred compiler ownership merely from the private
ESI entry; that address is removed from the rule. The actual string erase,
nested-row push and EH-only tidy entries retain their existing classification.

Ordinary source definitions naturally produce the private entries: ECX/EDX for
the file wrapper, ESI for reset and encoded load. Exporting the file wrapper
as ordinary thiscall in the first private control instead produced 153 bytes;
using its actual CSV caller produces the complete 140-byte native body. No
fastcall/register declaration, noinline pragma, stub or artificial caller is
used. The plain loader and FileReaderOwner.open retain their known normal
public member interfaces.

## Parser and provider limits

The full parser is included in the actual caller graph but is not exact. Its
linked source callable is 777 bytes versus the native 575; their complete spans
including switch data are 839 and 635 bytes respectively. The recovered policy keeps
'#' as comment activation even inside quotes; quotes toggle even in comments;
commas commit a field regardless of quote state when not in a comment. Quoted
CR/LF are appended unless in a comment. Unquoted LF commits the field/row only
outside a comment and then clears comment state. EOF does not flush an
unterminated row. No extra validation or cleanup behavior is invented.

The casefold hash body is factored from ScoreMusicLookup.cpp into the shared
CaseInsensitivePathHash.cpp and calls the real C get_crc_table interface.
Its 293-byte body and the 99/86-byte score callers replay exact. The zlib 1.2.3
static-table getter is supplied by ZlibCrcTable.cpp using unchanged crc32.h.
All 8192 table bytes equal canonical 6C7630, SHA256
24363a766de82f6877f1c0e25912659526684c30b689fea3d960cc703067a718.
This library context receives no authored credit. No executable ABS binding,
synthetic returned pointer, unresolved link or force option is used.

## Narrow caller address-role witness

The existing private caller proof needs one uniquely owned unexported CIL
callee and one actual E8 edge in each complete source/native caller CFG. This
caller also installs its own compiler EH handler and loads the real CRT
security cookie. The new explicit caller_eh contract identifies only those
two address roles, without claiming the caller or its EH are byte-exact.

It requires the static pinned CRT cookie witness, unique private compiler
handler/cleanup funclet, bounded 27-byte GS handler with actual cookie-check/
FrameHandler3 branches, one-state cleanup-only FuncInfo, a valid unwind map,
exact HIGHLOW field coverage and exactly one handler/cookie operand in each
caller. Extra fields, aliases, wrong roles or wrong native handler/Info fail.
Native handler 6BE388 selects Info 6E4B40. Source/native frame offsets differ,
and receipts explicitly say caller_or_eh_exactness_claimed=false. No field in
either accepted callee is masked. Existing single-edge and two-edge contracts
remain unchanged; only the separately explicit role contract is new.

## Reproduction and focused checks

scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
    scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x00408E40 --address 0x0040F730 --json

Use address-selected comparison: the other configured root is a nonaccepted caller
witness, whose ordinary full canonical comparison remains blocked by its unmatched
EH surface. The two accepted bodies have closed CFGs and every byte/relocation is
replayed.

Focused source replay keeps all three score/hash functions exact. Legacy
private single-edge script destructor 95/pending cleanup 147 and the genuine
two-edge BGM constructor 89 also replay exact. Three small checker tests cover
this role contract and rejection cases; existing linked checks remain passing.
No cold corpus rebuild or broad runtime matrix was performed.

## Character lifetime follow-up, 2026-10-30

Native 40F284 reads the current character into AL before switch dispatch.
The CR, quoted LF and default insertion paths preserve that byte before
checked-iterator/helper calls (40F2FB, 40F330 and 40F390), rather than reading
the input again after those calls. CsvFileLoading.cpp now captures that real
character lifetime explicitly.

The selected parser is still nonexact: its linked symbol span is 839 bytes,
including its switch data. Its callable extent through RET 4 is 777 bytes;
the native callable extent is 575 bytes through RET, followed by alignment
and 59 bytes of jump-table/selector data (635-byte combined native span).
The older 843-byte source span included switch data too, so it must not be
read as a like-for-like callable-size comparison against native 575.

Seven accepted functions in the sole source-dependent unit replay exact.
No new exact bytes are claimed. The private clear-field boundary and iterator
evaluation-order controls did not establish a canonical match and were not
selected. Script-line common-tail and genuine token-acquire context controls
also remain private; neither improved the accepted source boundary.

The source dependency scan identifies only exact-first-csv-file-loading; unrelated
native units were not rebuilt.

## Additional native-container controls, 2026-10-30

The unchanged clear operation was exported in the full real script/file CIL graph.
It is a10-byte wrapper, with the genuine nested-deque _Tidy125 emitted separately;
this does not close native clear 125 and does not justify copying STL internals into
the authored method. Adding the real advance-row consumer gives 207/native167 because
its row iterator helper is inlined. Adding actual next-int and next-string consumers
remains 207; an Ob1 compiler control is also neutral. All controls stay private and
receive no credit.

## Parser source registration, 2026-11-04

The complete existing `CsvContext::parse` source is now registered for the 575-byte
native parser at `0x0040F200`. The original loader call at `0x0040F1CC`, complete
native body hash and application-specific CSV policy identify it as authored game
code. This adds a source-present mapping, not a canonical exact function: the target
uses a private receiver and the real linked source has different code, switch layout
and exception machinery. The source behavior above remains a reconstruction
hypothesis; no full-game execution or independent parser runtime matrix is claimed.
The focused origin rule validated the native body and loader edge. That
checkpoint preserved the 839-byte source span and the exact CSV wrapper and
iterator reset.

## String clear restores the parser's frame

The native parser calls a no-argument checked string clear at `0x0040F7D0`
in its comma and row-commit cases. The selected source now uses
`std::string::clear()`, which performs `erase(begin(), end())` in VC8 and
retains that call boundary. The callable body shrinks from 764 to 589 bytes
(target 575), and the local allocation returns to `0x68`. The 651-byte
payload still differs at 574 bytes from the 635-byte target payload. All 35
selector bytes match, but the destination words do not. FuncInfo and the
unwind map match; the handler and both funclets still differ.

All 38 accepted functions across the CSV, bitmap and dependent audio units
replay exact. The Design loader, bitmap loader and bitmap upload have
unchanged canonical payload hashes. The parser is unreferenced and absent
from the separate wave-resource-dispatch image. See `sol424-*` and
`sol418-ExactFirst_CsvFileLoading-envelope.json` in `build/csv-load-work/`.

The loader still emits 176/native 170, first differing at `0x0040F166`.
Its parse call passes the reader on the stack, unlike the native EDI
receiver. Compiling the real parser separately with `/Ob0` gives a no-pop
return, but places the receiver in EDX and outlines too many operations
(500 callable bytes). Separate `/O2` and `/Ob1` inputs, a COFF nested-deque
cleanup provider, and explicit COFF string `end`/`insert` instantiations
leave the loader's frame and receiver unchanged. See
`build/csv-load-work/parse-extents.txt` and the corresponding `*-load.txt`
comparisons.

Supplying the SDK row `push_back` and row `_Tidy` together as COFF inputs
removes the parser's `RET 4` and matches both cleanup funclets. The parser
still receives the owner in EDX and reserves `0x64` instead of `0x68`; the
handler differs at one byte. Outlining the string insert as COFF in that
context gives a 579-byte callable / 639-byte payload with 524 differences,
but the loader grows from 176 to 177 bytes. This diagnostic link is not
selected. See `sol419-native-row-abi.txt` and the
`sol418-csv-native-coff-rowpush-rowtidy-insert-envelope.json` replay.

The checked string `end()` at `0x0040FBF0` is now exact and classified as
VC8-generated. The normal SDK instantiation in `vc8-string-range-erase-origin`
emits all 90 bytes, including the invalid-parameter call. A standalone COFF
instantiation outlines the iterator constructor, whereas LTCG inlines it; both
const and mutable overloads reproduce the linked body, so the bytes do not pick
one overload. The existing 257-byte range erase replayed unchanged. See
`build/csv-load-work/formal-string-end-and-erase.json`.

The adjacent iterator insertion at `0x0040F9E0` remains nonexact. Outlining
its real `operator+=` restores the native call boundary but leaves a
237-byte body versus the target's 244, with additional register and guard
differences. See `build/csv-load-work/string-one-op-plus-separate.json`.

With the original checked clear and a separate non-inlined SDK `end()`,
the real CSV graph emits a 537-byte parser. It calls `end()` on three paths;
the native parser calls it only on two and inlines the checked end in the
default case. The outlined build reserves 0x70, not 0x68. Both ordinary
static argument orders and the member variant keep the reader on the stack
with RET4, rather than in EDI with RET0. None is selected.
See `build/csv-load-work/csv-private-*-parse.txt`.
