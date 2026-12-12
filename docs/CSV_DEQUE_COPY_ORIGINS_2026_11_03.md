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

The origin rule binds the native body, its exact forwarder edge and EH
fields. The configured CSV link still emits 2,061 bytes with its COFF
`push_back`: it inlines all three front pushes, outlines all three back
pushes, and has five unwind states.

### A split CIL input recovers all 2,071 bytes and both rollbacks

Compile the two stock SDK push instantiations in a separate VC8 SP1
`/Os` CIL input, leaving the range caller at `/O2`. Keep placement delete
outside CIL. The six push sites have static execution weights of
`125M, 625M, 125M` at either end. With default visibility the weighted
costs are all below or all above C2's limit of 84, depending on placement
delete visibility. In the split size-biased link the front costs are
`94, 72, 94`, and the back costs are `99, 77, 99`. Only the two sites
reinserting existing elements in long cases inline. This recovers the
0x28 frame and both placement-unwind actions, including the missing
sixth state. The trace is in
`build/csv-load-work/goal-range-size-inline-proof.log`.

The comparison link preserves the ordinary ABI of the four push/pop
entries and both nonconst copy entries with comparison exports. The
parent and its forwarder remain private. The complete
**2,071-byte parent**, including both catches, matches with 61 REL32
fields and two HIGHLOW fields. Its nine-byte alignment and all **217 EH
bytes** match as well: both cleanup funclets, the GS handler, FuncInfo,
unwind/try maps, and two catch descriptors. The **95-byte forwarder**
replays its native call at `0x004105F6` in the same link. Both rollback
pop methods (`0x00410E80`, `0x00410190`) also match, including alignment.

Preserve the two checked `_Copy_opt` / `_Copy_backward_opt` random-access
entries (`0x00411100`, `0x004111C0`) as well. Without those exports, C2
prunes the hidden result-pointer argument, so the 115-byte callers at
`0x00410F40` and `0x00410FC0` each lose a push. Keeping the ABI restores
both wrappers, the 183- and 187-byte checks and the 172-byte backward
loop `0x00411330`. Both forward chains reach `0x00411280` in the target;
the proof link emits the const and nonconst input instantiations at
separate addresses and compares each 170-byte body, its named calls,
and its alignment. The original checked forward chain and all parent
and EH regions retain equality. See
`build/csv-load-work/goal-range-complete-copy.json`.

The exported push bodies themselves still differ in the size-biased
link. Adding normal COFF push definitions changes the inlining decisions
again and loses the native catch offsets, regardless of their input order.
Keep the separate proofs while recovering a link that also matches those
out-of-line providers. See `build/csv-load-work/goal-range-provider-precedence.log`.

After a configured CSV build, reproduce only this proof:

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/compare-csv-range-insert.py
```

This uses a separate build directory and leaves the existing CSV
comparison and its accepted caller chain unchanged.

### The outlined pushes and string constructor match in native COFF

The unchanged `FileList.cpp` and `MenuConnectHistoryRuntime.cpp` emit the
91-byte `push_back` at `0x0040F8F0` and 92-byte `push_front` at `0x00410E20`
respectively. Both use the same three callees: string deque `_Growmap`
`0x0040FE30`, `operator new`, and `_Construct<std::string>` `0x00410430`.
The growth contribution here is for a deque of strings, not the deque of
CSV rows whose growth matches at `0x0040FC50`.

The 97-byte `_Construct` body matches from either source. Its placement
rollback action at `0x006BA770`, adjacent GS handler, one-state unwind map,
and FuncInfo match all 88 bytes. This replays the placement-delete call to
`0x00402810`, rather than masking it along with the other relocations.

```sh
timeout 50s nice -n 19 scripts/repo-python scripts/compare-csv-string-push.py
```

This is a COFF body and EH proof. Final linker padding and the combined
link with the 2,071-byte parent are still separate work.
