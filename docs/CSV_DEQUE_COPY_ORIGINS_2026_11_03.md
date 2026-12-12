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

A speed-biased CIL control also matches both pushes and the constructor,
including their 5, 4 and 15 INT3 bytes respectively. It keeps the
constructor's cdecl interface by exporting the real `_Construct`
instantiation; without that export C2 passes the destination in ECX and
shortens each push by one byte. In this control the insert's six weighted
push costs are `81/62/81` and `80/61/80`, all below the limit of 84. The
native parent inlines only the middle call in each group. Compiling the
parent for size removes the frequency discount rather than fixing that
selection. Changing the nested allocator provider leaves the two push
bodies intact but still moves the parent catches. Evidence:
`build/csv-load-work/goal-csv-{linked-string-push-proof.json,push-outline-trace.log,push-nested-provider.log}`.

### A larger genuine link recovers the parent and both pushes together

VC8 SP1 C2 adjusts the weighted limit from the link-wide IL size estimate
at `0x10B68980`. The speed control estimates 62,342; adding the font renderer
raises it to 68,027, still at a limit of 84. Reusing the real text-texture,
BGM stream/service, listener, network rejection and bootstrap CIL units
raises the estimate to 99,615, still at 84. Adding input-state update raises
it to **102,574** and drops the limit to **79**, without changing any of the
six site costs. Now only the two middle calls inline.

That link reproduces every region of the 2,071-byte parent proof, including
both catches, the full EH graph, the forwarder, rollback pops and checked
copy chains. In the *same image*, both outlined pushes and the string
constructor match their full bodies, relocations and padding. The 341-byte
string `_Growmap` also matches there with seven named calls and 11 INT3
bytes. Replay and proofs are in `build/csv-load-work/goal_csv_range_merged_context.py`,
`goal-csv-range-merged-threshold.log`, `goal-csv-threshold-push-proof.json` and
`goal-csv-merged-context/{combined,growmap}.proof.json`.

The merged image also matches the upstream chain: the 170-byte load
`0x0040F150` reaches the 635-byte switch-inclusive parser `0x0040F200` at
`0x0040F1CC`; the parser reaches the 152-byte row append `0x0040F840`
at `0x0040F371`. They retain their 79, 108 and 88 EH bytes respectively.
The append's calls to row growth `0x0040FC50` and row copy `0x004104A0` are
unchanged. Row growth matches 347 bytes and five INT3s; row copy matches
232 normal bytes, the adjacent 17-byte catch, the 27-byte GS handler and
88 metadata bytes. The copy takes the exact forwarder to `_Insert`.
Evidence: `build/csv-load-work/goal-csv-merged-context/` contains
`combined.callers.json`, `row-growmap.proof.json` and `goal-row-deque-copy.json`,
all bound to the same image hash.

A separate pass over the fresh merged image compares all 31 configured CSV
entries, including the 213-byte `FileReaderOwner::open`, the package tail
forwarder and loader, Design peers, PNG callback, and bitmap dispatcher.
It replays named calls, HIGHLOW fields, private call edges, applicable
switch tables and cleanup graphs. All 28 previously exact entries match in
that image, including the newer row append. The opener, Design loader and
bitmap upload retain their previous canonical body hashes and the same
first differences. See `build/csv-load-work/goal-csv-fresh-context/combined.peers.json`
and `build/csv-load-work/goal_csv_merged_peer_compare.py`.

The seven contributed units keep all 26 accepted entries exact in the
fresh tracked merge. This includes the receive loop's full 1,480-byte
switch envelope and the input update's external `_Xran` edge. For the
latter, the merged image calls the complete, 74-byte static CRT throw
instead of the DLL thunk. Its noncontinuable record, import, and all call
and data fields replay. The original `/GS-` merge emitted a 106-byte
`_Xran`; the `/GS` input now matches the native 117 bytes. Bootstrap's 472-byte
root remains nonexact. The reports are under `build/csv-range-merged/merged.*.json`;
these are comparisons of the merged image, not replacements for the
configured unit receipts.

Moving the Design vtable renderers from CIL to COFF moved the range catch
roots again. The tracked merge now also retains the real Scenario render,
rectangle and line CIL inputs from the [texture binder unit](TEXTURE_STAGE_BINDING_2026_10_21.md#exact-through-inherited-alignment-2026-12-09).
It keeps the binder and lookup already present in CSV rather than adding
competing definitions. This restores all 45 range regions and the complete
107-byte binder at `0x00404DF0` in the same image as the Design renderers.
The 28 exact CSV comparisons and 26 prior exact donor entries remain unchanged.

Rebuild that context from the tracked sources and unit settings with:

```sh
timeout 220s nice -n 19 scripts/repo-python scripts/compare-csv-range-insert.py --build-merged
```

The command reuses current compiler inputs and only rebuilds stale or missing
ones, serially. It does not replace any configured build. It uses the stock
speed-biased push instantiations and the cdecl string constructor.
The merge now uses the [aligned font renderer](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#share-the-font-and-csv-string-providers-in-one-link)
as its sole font provider and shares the string and deque growth with the
markup parser. To replay the 45 CSV regions, pass
`--merged-image build/csv-range-merged/merged.dll` instead. The adjacent MAP
must identify all the outlined providers. The smaller default link still
matches its 33 regions, but is rejected if supplied as the merged image.

The fresh tracked build reproduced all 45 regions and all 31 CSV peer
results, including 28 exact entries. All 26 exact donor entries also replayed.
See `build/csv-range-merged/merged.peers.json`.

### Retain the two native vector range frames

The Design loader's calls at `0x0040B3D5` and `0x0040B3DA` both reach the
123-byte aligned `_Xran` at `0x0040C350`. In the merged proof, exporting the
stock handle and rectangle specializations gives them their own alignment
instead of the inherited 117-byte frame. Both now match all three calls,
five HIGHLOW fields, five INT3 bytes, 79 EH bytes and the typed exception
path. The pointer and byte specializations still match their distinct
117-byte target at `0x0040A8A0`. The same command reports all four proofs
with the CSV range; it rejects a swapped loader edge or an unaligned entry.

The exports are a comparison control, not part of the configured link.
A separate ICF control groups the two 123-byte bodies at one address while
keeping the 117-byte group separate. The 53 stack displacements in the
loader do not change. See
`build/design-current/goal-design-native-render/ranges/aligned-merged.json`
and `ranges/icf/aligned/folded.proof.json` under the same work directory.

The merged link also keeps the real Scenario destructor through `/INCLUDE`.
Use [the Design tree replay](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#retain-the-exact-erase-chain-beside-insertion)
on the same DLL to check insertion and erasure, including the stock
56-byte node builder. `scripts/compare-merged-application.py` also checks
the real application singleton, thread callbacks and worker callees in this
DLL. The smaller split link still checks 33 CSV regions.
