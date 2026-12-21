# Scene resource bootstrap 0x0043E2E0

## Exact match

A same-TU explicit `std::deque::push_back` instantiation marked `noinline`
lets VC8 see that the pointer-reference argument does not escape while
retaining both out-of-line calls. The device pointer now shares `ESP+0x14`
with the policy pairs; the indices and keyboard pointer share `ESP+0x28`.
An unchanged VC8 SP1 compiler matches all **3,722 callable bytes**, including
213 relocations and the two skipped alignment instructions. The latter are
excluded from the **3,712 authored bytes**. The same object matches the
compiler-owned `push_back` at `0x006183F0` (117 bytes) and `_Growmap` at
`0x00618290` (344 bytes). No compiler or linker workaround is used.

```sh
scripts/repo-python scripts/build.py --unit exact-first-scene-resource-bootstrap --compare --json
```

A complete relocation replay separately matches the **90-byte EH code** at
`0x006B8F50` and the **68-byte unwind table and FuncInfo** at `0x006DEF70`.
The four 11-byte funclets have parent states `[-1, 0, 1, -1]` and tail-call
`0x00401E00`, `0x0043BEC0` (twice), and `0x0042C950`. The 46-byte handler
checks both cookies and transfers to `__CxxFrameHandler3`. See
`exact-first-scene-resource-bootstrap.formal.json`, `sol-formal-eh.json`
and `sol-local-noinline-color.txt` under `build/scene-bootstrap-work/`.
The scene-manager caller, result input accessor, input table initializer and
all 13 existing generated-container origin anchors also replay successfully.

## Actual input owners in the game build

Startup and frame update now share `CInputManagerEx` at `0x006FBD60`, the
actual gamepad vector at `0x006FCA2C` and the combined cluster at `0x006FCF80`.
Startup now builds its defaults in the shared `InputBindings` record and
passes it to `CInputManager::assign_bindings`. The earlier private scalar
record solved a stack-placement mismatch in the old compiler context; it
is not needed with the current source and unit. The 3,722-byte callable
body, both deque helpers and the 158-byte EH envelope match with the real
binding array (`build/semantic/profile-input-bootstrap-complete.json` and
`build/semantic/profile-input-eh.json`).

## Earlier stack storage and actual input-type controls

The former opaque-deque candidate was 3,722 bytes with eleven mismatches.
Read-only C2 tracing reproduced its canonical hash
`dd302ab4d718d3e410fedf672ea3caa5aadf75ba1daf3bdcf86e363d0ded2486`.

The target and candidate share stack storage among different sets of values.
At the end of `ColorStackElements`, C2 places the candidate's character index,
device index, keyboard-pointer temporary and the 48 eight-byte policy-map
pair temporaries in one eight-byte color. Its recorded size and reference
weight are 8 and 156. The device-entry pointer occupies a separate four-byte
color with weight 3. The native instructions instead place the policy pairs
and device-entry pointer at the same steady-ESP displacement `+0x14`, while
the two indices and keyboard pointer use `+0x28`. The pairs' displacements
already agree, so exchanging two complete color offsets would break them.
The next useful question is the color membership chosen before final layout.

Three complete controls were rejected:

| Target-backed input or lifetime control | Bytes / unequal bytes |
| --- | ---: |
| Replace the local input base with the current, independently exact `CInputManager` base | 3,722 / 11, byte-identical to the baseline |
| Also use actual `CInputManagerEx`, initialize only the observed flag and mask, and end its lifetime immediately after vector assignment | 3,722 / 46 |
| Give both pointer-reference arguments named local values | 3,722 / 204 |

The last control produces ten stack colors instead of nine: the named keyboard
pointer's longer lifetime prevents its former storage sharing and adds a
four-byte color. It does not recover the native membership. The two actual
input-type controls use qualified constructor/destructor, vector assignment,
profile assignment, vtable and global bindings; no unresolved relocation is
assigned a diagnostic score. They are private controls; selected source and
exact ledgers remain unchanged.

The shared `InputManager.hpp` now declares the actual base constructor and its
verified two-slot virtual interface. The earlier note below that it lacks the
constructor describes the original checkpoint. That recovered declaration
makes the current controls possible but does not close the stack difference.

Reusing the checked gamepad entry for both assignment and enqueue removes
a native range check and shortens the body by 72–73 bytes. Keeping the two
checks with a named entry changes none of the eleven displacements. Naming the
policy pairs individually or using `make_pair` likewise keeps the same stack
homes; reusing a pair object changes the homes of the already-correct policy
writes instead. See the complete comparisons in `build/scene-bootstrap-work/`.

Evidence and reproduction are in `build/scene-bootstrap-work/`: `baseline.json`,
`baseline-diff.txt`, the three control comparisons, `stack.gdb`, `stack-trace.txt`
and `stack-trace-diff.txt`. `trace.py` uses hardware breakpoints in the unchanged
SP1 compiler; it accepts the source and output label as arguments.

## Observed target evidence

Only original Japanese 1.06a SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`
was inspected. IDA preflight again rejected the different GUI executable;
no IDA analysis or byte writes were used. Raw PE decoding closes the entire
`43E2E0..43F16A` extent, SHA-256
`6ed872ce668bf9f01a571e00f18e0879828a40ef79c854fc2f5a5f22efeccb4c`.
All 3722 bytes decode into 823 instructions,821 reachable. The two unreachable
operations at 43F006/43F00D are pinned internal alignment. There are no escaping
edges or indirect jumps. The sole RET 0 is 43F169; six INT3 bytes separate 43F170.
The exact 162-byte scene-manager initializer 41E070 calls this root at 41E104
(`e8d7010200`). The frame aligns ESP to 8, allocates 210 bytes, and uses GS/EH.

The root performs game-specific startup policy:

- It mutates15 local 16-byte character names by decrementing every non-NUL byte,
  then inserts into the character-name map 6FCF70. Its order is reimu, marisa,
  sakuya, alice, patchouli, youmu, remilia, yuyuko, yukari, suika, udonge, aya,
  komachi, iku, tenshi. It recomputes strlen inside the character loop.
- Stage map 6FC60C keys 0..14 receive
  `0,11,12,13,14,15,16,17,0,5,18,3,2,4,5`. BGM map 6FCA3C receives
  `10,11,12,13,15,14,17,16,18,19,20,21,22,4,5`.
- Effect map 6FBF14 receives keys 0..9 with 100..190, then 17 with 200, then 10..16
  with 210..270. These three maps call the same 185-byte insert 4606E0 48 times.
- Key table 6FC618 is reset and registers 13 keys:
  `1,59,60,61,62,63,64,65,66,67,68,87,88`.
- A52-byte zeroed binding record receives signed source=-1, directions
  `200,208,203,205`, and seven button DWORDs `44,45,46,30,31,32,1`.
  Assign-profile409D60 copies it to keyboard 6FBD60; deque push 6183F0 enqueues
  that pointer in the combined input's actual member 6FCF80+60.
- The same binding record is cleared and receives buttons0..6. Vector 6FCA2C
  assigns input-limit702B48 copies of a104-byte temporary. Base constructor
 409CF0, inputEx vptr 6C1154, byte+64=0 and WORD+60=0 are observed. **WORD+62
  is not initialized here.** Base destructor 409D50 follows vector assignment.
  Each entry gets its source index/profile and is enqueued through 6183F0;
  the invalid-range guard remains present. The larger 44D8F0 constructor
  independently shows the same base/vptr/+60 pattern with flag+64=1 and no
  +62 store, without proving this temporary's original nominal type.
- Two selected pointers 6FBD3C are cleared and source bytes 6FBD38 become FE.
  Profile UI 43FCA0, auxiliary 6654A0, profiles 43BA10, common resources 434AC0
  (receiver 6FBD3A, RGB 255/96/96), and score 42F6F0 (receiver 6FCC98) follow.
  Flag 6FC608 controls SendMessageA(HWND702A1C,104,13,0). BGM percent6FC600
  scales through double arithmetic by 0.01f and 0.75, rounds to float and calls
  service 7026E0/403A30. SE percent6FC604 goes to 43B1F0.

The full game policy and actual exact caller establish authored ownership.
That does not transfer authored or library-origin credit to any provider.

## Source and ABI inferences

Private complete base/inputEx views retain virtual destructor/update order,
96/104-byte sizes,52-byte bindings and 40-byte hold counters. The retained
InputManager type lacks the base-constructor declaration and has a different
virtual declaration shape, so it is not instantiated unchanged. A pointer-only
member interface describes the independently called deque provider 6183F0:
this in ECX, one pointer-reference stack argument and RET4. Its actual body
calls Growmap618290 and allocates 16-byte pointer blocks. The member belongs to
the combined input object; it is not an independent global owner.

Eight independent scalar button fields are a same-layout source hypothesis.
They remove the local binding array's GS-buffer classification and recover
native string/temporary placement without padding, attributes or inert locals.
This result does not establish the original field spelling. The declaration
leaves resolved_mask+62 uninitialized because the target does so.

The effect map has DWORD comparisons and DWORD values in this root. Its local
`map<int,int>` projection is not a unique nominal-type claim. Existing accepted
char-key getter declarations and shared headers/bindings are unchanged. VC8
may pool the 185-byte insert across compatible 8-byte pairs/24-byte nodes;
this work does not establish a unique original specialization or LTCG boundary.

## First whole comparison and finite controls

Every row is a complete compiling source, immediately replayed over its entire COFF
section. Oversize candidates are diagnostic whole section comparisons; they do not
enlarge the accepted target boundary.

| Complete source/control | Bytes | Unequal positions | Interpretation |
| --- | ---: | ---: | --- |
| First complete source |3895 |2659 | Initial strict attempt first stopped at unqualified EH; full qualification then exposed inlined second deque push |
| Independent actual deque provider |3744 |2494 | Both call sites now use 6183F0 |
| Earlier binding lifetime |3744 |2494 | Byte-neutral; retained and closed |
| Separate keyboard/gamepad binding scopes |3712 |2597 | Negative control, frame 1F0 instead of 210 |
| Same 52-byte scalar binding view |3722 |92 | Native local buffer/temporary placement recovered |
| Only observed inputEx initialization |3722 |11 | Removes incorrect extra WORD+62 initialization |
| Signed device index |3722 |11 | Byte-neutral |
| One index reused across both loops |3722 |11 | Byte-neutral; finite counter/storage lane closed |

The final three controls share canonical SHA-256
`dd302ab4d718d3e410fedf672ea3caa5aadf75ba1daf3bdcf86e363d0ded2486`.
Public source keeps the observed-constructor version. The 11 differences are at
43E63F,43E6BC,43E7D9,43EF4F,43EF59,43F001,43F072,43F083,43F08F,43F098,
43F09D. Character index/keyboard-pointer temporary/device index use native
ESP+28 versus candidate+14; the device-entry pointer temporary uses native+14
versus candidate+28, including call-time ESP changes. All remaining bytes agree
after full relocation replay. This is not a100% result. No new flag, spelling,
volatile, lifetime or visibility grid is justified by the neutral controls.

## Relocation qualification and reproduction

All actual REL32 providers, EH, vtable, globals and initialized literals are
qualified by the ordinary comparator. Thirteen genuine encoded string objects
have full initialized COFF/PE byte identity. Twenty nonzero-addend references
use the existing addend-specific DIR32 override syntax and independently pinned
literal slices of the actual operand width. Each slice remains relative to its
original object base. This avoids incorrectly requiring a full seven-byte
string payload at an interior six-byte offset; it does not waive any operand.
The public audit independently decodes all 33 actual literal loads and rejects
any read crossing its full initialized object extent. No comparator changes,
relocation masks, copied code, assembly, fixed stack homes or buffer padding.

```bash
scripts/repo-python scripts/build.py --unit exact-first-scene-resource-bootstrap --compare --json
```

Target-only audit exits 0. Public receipts: `formal-first.json`, `formal-second.json`,
`public-target-audit.json`, `public-object-audit.json` in the build directory.
The full `scripts/repo-python scripts/verify-exact-units.py --all` replay passes
525 cold accepted units/all1413 functions; receipt `cold-all.log` is in that
same build directory. Exact authored totals remain 1413 functions/382816 bytes.

Nominal map/input specializations and original source spelling remain unknown.

## Follow-up: event-effect key width, 2026-11-09

The earlier char-key getter declaration was incorrect. Its actual native find
provider reads and compares signed DWORD keys, so the reader and this writer
now share `EventEffectRecords.hpp` and `map<int,int>` at `6FBF14`. The complete
lookup wrapper and emitted find compare 72/72 and 105/105; bootstrap code, data
and EH remain unchanged.

The stage and BGM readers now also share the writer's real map declarations.
Their old unimplemented lower_bound facade has been replaced by the native
find operation, including rejection of a non-equal candidate. Both 72-byte
wrappers and the actual 105-byte provider remain exact; all 348 bootstrap
sections are unchanged.

## Deque providers and the stack conflict

The separate COFF deque instantiation matched both providers without moving
any bootstrap bytes. Several four-byte element specializations call the same
native address, so the match does not identify which specialization the
original linker kept. Moving the instantiation into the bootstrap TU retains
both providers without a duplicate source file.

A read-only SP1 C2 trace identifies the conflict before frame layout. In COFF,
`colorElemental` considers the device temporary before the 48 policy pairs.
At the call to the input-base destructor, the backward liveness walk adds
the device temporary to the live set. The earlier policy pair definitions
therefore cannot reuse its slot even though their addresses are used before
the gamepad loop. The relevant sets are in `sol-color-baseline.txt` and the
first toggles in `sol-live-toggle.txt` under `build/scene-bootstrap-work/`.
Scope and pointer-spelling controls, and the RTM compiler, leave the COFF
candidate unchanged.

With a visible, non-inlined VC8 `push_back` in a diagnostic `/GL` link,
the policy pairs no longer interfere with the device temporary. An opaque
native COFF provider in the same link leaves the interference in place.
With the other STL bodies left visible, both roots are 3,445 bytes and keep
the gamepad index in a register. The visible-provider trial then places the
device pointer with the character index rather than with the pairs.

Making the three `_Tree::insert` instantiations and the gamepad vector's
`_Assign_n` opaque native COFF providers restores the 3,722-byte extent and
keeps the gamepad index on the stack. With the visible deque body, all eleven
previously differing displacements now match. A full relocation replay leaves
103 differing byte positions from four moved EH stores (states `0`, `1`,
`-1` and `3`) and one reordered vector-argument setup. The state `2` store and
both `push_back` calls match. The opaque-deque control still misplaces the
stack homes on top of those scheduling differences.

The linked discrepancy was in the final scheduler. `sol-dag.gdb` saw extra
ordering edges from the LTCG EH stores. `sol-c2opts.gdb` showed why:
`/d2:-EHs` is accepted during setup, but VC8 LINK passes only `-GD` to the
final DLL `CodeGen` call, resetting `_Synchronous_EH`. Linking as an EXE
and switching to RTM did not change the linked body. Setting the flag in a
private debugger diagnostic removed all 103 byte differences; that object was
not used for acceptance. The ordinary same-TU COFF build preserves both the
alias information and synchronous EH scheduling.
