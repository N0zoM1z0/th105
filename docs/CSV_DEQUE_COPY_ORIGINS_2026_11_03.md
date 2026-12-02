# CSV deque copy origins, 2026-11-03

The genuine CSV/file/script loading linked context emits two iterator specializations of `std::copy` and corresponding `_Copy_opt` implementations for `std::deque<std::string>`. Both specializations reproduce the whole 112-byte native body at `0x410ED0` and the whole 188-byte native body at `0x411040`, respectively, after only their named direct-call displacements are rebound. They are two physical native functions, not four. Both are classified as compiler-generated and excluded from authored-byte credit.

The emitted const and nonconst chains each continue to a 170-byte forward-iterator implementation, whole-body equal to `0x411280`, which already had an independent compiler origin. Its direct string assignment target and the static invalid-parameter runtime also retain independent origin evidence. The validation checks the real typed symbols and owner, source and native direct call sites, pinned standard headers and source closure, complete bodies and relocation boundaries, and all same-size inventory entries. No bytes are masked. The source and native parent functions are not claimed exact or identical.

The actual CSV CIL is rebuilt and its already-accepted script load and reader open roots are rechecked. The two source overloads are witnesses for the same physical native bodies; they are not counted twice. This classification changes the review/exclusion inventory, not the authored exact-byte total.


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
which calls it at `0x4105F6`; that wrapper retains its own review status.

A fresh real CSV graph emits the decorated `_Insert` specialization with
const deque-string iterators, the same private stack receiver and RET44
contract, all four insertion branches and both rollback paths. Its complete
physical span, including the two internal catch labels, is **1,764 bytes**.
The ordinary MAP-to-next-symbol slice stops at the first catch label and is
only 973 bytes; it is not the complete parent. The separate unchanged-header
`insert_strings` probe also emits a 1,764-byte instance. Native const/nonconst
instantiation folding and original inline visibility remain unresolved; the
parent is **nonexact**.

The existing provider qualification was rerun directly against the fresh
image: all six complete typed copy witnesses still match. The accepted script
load `0x405810` and reader open `0x40CF40` also replay exact. The focused origin
rule binds the complete native body, real caller edge and EH fields. No
validator or compiler setting changed. Evidence is in
`build/candidate-410600-work/`: `boundary.py` / `boundary.json`,
`csv-build.json`, `copy-providers.json`, `accepted-roots.json`,
`insert-probe.cpp` / `insert-probe.py`, `insert-probe.link.json`,
`insert-probe.span.json` and the current graph disassemblies.
This changes library classification only; authored exact totals are unchanged.
