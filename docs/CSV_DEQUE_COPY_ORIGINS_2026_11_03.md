# CSV deque copy origins, 2026-11-03

The genuine CSV/file/script loading linked context emits two iterator specializations of `std::copy` and corresponding `_Copy_opt` implementations for `std::deque<std::string>`. Both specializations reproduce the whole 112-byte native body at `0x410ED0` and the whole 188-byte native body at `0x411040`, respectively, after only their named direct-call displacements are rebound. They are two physical native functions, not four. Both are classified as compiler-generated and excluded from authored-byte credit.

The emitted const and nonconst chains each continue to a 170-byte forward-iterator implementation, whole-body equal to `0x411280`, which already had an independent compiler origin. Its string assignment target and the static invalid-parameter runtime also retain independent origin evidence.

The checker rebuilds `exact-first-csv-file-loading` and uses the linked comparator's build provenance to verify the current source closure, including the CIL and COFF inputs. It rechecks the exact script load `0x00405810` and reader open `0x0040CF40`. The source parent's decoded MAP slice must contain the three calls to the typed helpers in order, independent of source offsets. The current slice has them at `+0x2DB`, `+0x44D` and `+0x4CB`. The native parent hash and target call offsets, pinned SDK headers, all six complete helper bodies, relocations and same-size inventory uniqueness are still checked. The current local proof is `build/origin-anchors/linked-csv-deque-copy/proof.json`.


## Complete range-insert parent, 2026-12-02

`0x410600` is now classified as compiler-generated
`std::deque<std::string>` bidirectional range insertion and excluded from
authored work. The complete 2,071-byte target, hash
`ab747b87e56abc3f3a4a417f0cc6a95f53e6bae15ab8095d9b99574243fcd9d6`,
contains the four prefix/suffix cases in the unchanged VC8 `deque::_Insert`
implementation. It chooses the nearer end, grows storage, constructs strings,
shifts existing elements and copies the incoming range. Both catch-all paths
remove newly inserted elements until the saved old size is restored, then
rethrow.

The boundary closes all 714 decoded instructions: 712 are reachable from the
normal entry and the two independently recorded EH catch roots; the other two
are three-byte alignment LEAs at `0x41073D` and `0x410C7D`. Three ordinary exits
use `RET 0x2C`. The final rethrow ends at `0x410E17`, followed by nine INT3 bytes
before `0x410E20`. Handler `0x6BE302` selects FuncInfo `0x6E4A88`, whose six
states and two try entries identify catch roots `0x410A4B` and `0x410DF7`.
The sole observed direct caller is the range-forwarding wrapper `0x4105A0`,
which calls it at `0x4105F6`. The wrapper now matches in the
[CSV copy-constructor chain](CSV_FILE_LOADING_2026_10_29.md#the-parsers-nested-row-append-and-growth-match).

The December 2 CSV graph emits the decorated `_Insert` specialization with
const deque-string iterators, the same private stack receiver and RET44
contract, all four insertion branches and both rollback paths. Its complete
physical span, including the two internal catch labels, is **1,764 bytes**.
The ordinary MAP-to-next-symbol slice stops at the first catch label and is
only 973 bytes; it is not the complete parent. The separate unchanged-header
`insert_strings` probe also emits a 1,764-byte instance. Native const/nonconst
instantiation folding and original inline visibility remain unresolved; the
parent is **nonexact**.

The separate range-insert origin rule binds the complete native body, its
real caller edge and EH fields. Evidence for the parent is in
`build/candidate-410600-work/`: `boundary.py` / `boundary.json`,
`csv-build.json`, `copy-providers.json`, `accepted-roots.json`,
`insert-probe.cpp` / `insert-probe.py`, `insert-probe.link.json`,
`insert-probe.span.json` and the current graph disassemblies.
### Current link: the mixed end-insertion boundaries are still missing

With the CSV parser's native COFF `push_back`, the complete parent now
emits **2,061 bytes**, including both catches. The first difference is
the frame reservation (`0x18` instead of `0x28`), and FuncInfo has five
states instead of six. In both long-insert cases, native calls the push
method for the incoming range but inlines it when reinserting existing
values from the insertion end. In the two short-insert cases it calls
the push method. The current control inlines all three front pushes and
outlines all three back pushes. It also calls the checked forward-copy
layers at different depths.

Restoring visibility of the stock `push_back` makes VC8 outline both
ends (1,766 bytes). Using the real COFF placement delete with visible
pushes instead inlines both ends (2,357 bytes), but does not get the
native frame. Timing and decoded call sites are in
`build/csv-load-work/goal-range-insert-{real-visibility,placement}.log`.
Use the C2 inlining decision for each push site as the next probe; the
current ten-byte size gap is not a measure of how close the code is.
