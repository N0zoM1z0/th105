# CDesignBase::load: current source and comparison frontier

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The complete loader at `0040B000..0040BA69` remains nonexact.

## Target observations

The callable is 2,666 bytes / 860 instructions, SHA-256
`756f150004243d88a9dd987bcf9aec662b7a4c7caf808a789a72749adf2b16e2`.
Its complete 2,696-byte payload has SHA-256
`31ac3171b3a55e616c06c0aa50b6334a276b03aaeeb06ee0337bce1caaa06b36`.
Dispatch at `40B430` reaches seven entries at `40BA6C`: sprite, base object,
four gauge modes and number. `8B FF` separates the return from the table.
All 860 instructions are reached, including the two range-failure sites.

Thirty virtual reads recover this format:

| Part | Fields |
| --- | --- |
| Header | ignored four-byte signature; unsigned texture count |
| Texture | unsigned filename length; counted filename bytes; signed x/y/width/height words |
| Object header | unsigned object count; then unsigned ID and signed one-byte tag |
| Tag 0 | texture index; signed x/y; flags |
| Tag 1 | signed x/y |
| Tags 2..5 | texture index; signed x/y; flags; gauge mode is tag minus 2 |
| Tag 6 | texture index; signed x/y; glyph width, glyph height, columns, spacing, integer digits, fractional digits |

The function ignores open/read results and the signature. Three real 260-byte
buffers hold directory, filename and combined texture path. The split-path
extension output is reused for filenames, cleared before each counted read.
The format string is `%s%s`. The temporary rectangle vector starts zero-filled;
the owned handle vector uses `assign(count,0)`. Number objects retain a rectangle
subscript check even though their dimensions come from separate fields.

RTTI and allocation sizes identify `CDesignSprite` (AC), `CDesignObjectBase`
(18), `CDesignGage` (BC) and `CDesignNumber` (E4), with contained render objects
at +18. All use the primary IColor interface. Positions are signed-int-to-float
conversions. Flag bit zero sets X scale to -1 and Y scale to 1. A nonzero ID
inserts without replacing an existing key and disables the new object. Every
recognized object enters the list; unknown tags consume no extra fields.

## Selected owner and lifetime context

`exact-first-csv-file-loading` now retains the real `CDesignObjectBase *` list
and map, the actual cleanup provider, and the ordinary COFF
`ScenarioResultResource` destructor. Render/color methods use the same owned
base type. Lookup/binding methods convert to the existing `UiDesignObject`
output view at the API boundary; its consumers have not been renamed.
The corresponding native tree-find instantiation and decorated STL bindings
now name the actual container element type.

This context restores all four native map-insertion calls. The complete map
insertion helper at `40C160` is **224/224**, including REL32 fields +99/+167 to
`40C3D0` and +135 to `40CB70`. Its canonical SHA-256 is
`4f726e80ce428f78eff041e97f7f777388fde7dad98d3013e48bfa74a98900db`.
Right rotation `40C7C0` remains **82/82**, SHA-256
`2f89359fd0d0c768ce8a145086e6eccc83741c05575d6849e3db233447831059`.
These compiler-helper diagnostics do not add authored exact credit.

The loader uses one integer coordinate temporary across its object cases.
**Observed:** all eight native coordinate reads address the same stack word.
**Inferred:** one shared local expresses that lifetime more accurately than
four independent address-taken locals. In the selected owner context, this
change recovers the complete **46-byte** GS handler at `6BE6A6`, with the native
`-3F4/-3F8` offsets. Three runtime branches and the FuncInfo pointer are replayed;
canonical SHA-256 is
`27b0f4d82daae9fc04e3ebf288da378808832c1ce7ffc23f90fbacbdc06091a2`.
The observed float spacing temporary remains before the glyph-width conversion.

The current callable is **2,639 bytes / 851 instructions**, with a **2,668-byte**
switch payload. The complete loader comparison still fails: its first texture
loop has a jump over eight unreachable alignment bytes, whereas the target
reaches all 860 instructions. Source file cleanup uses `ECX,[EBP-3A4]` rather
than `ECX,[EBP-3A8]`; rectangle cleanup uses `ESI,[EBP-3D8]` rather than
`ECX,[EBP-3D0]`. The target initially preserves `this` in ESI and zero in EBX;
the source preserves zero in ESI. That difference continues into the object
switch and changes list-tail sharing and register allocation.

The previously accepted texture wrapper `404C90` remains **99/99**. Handle
assignment `40C2E0` remains **105/105**, with five replayed REL32 fields and
canonical SHA-256
`0e96086f14d8b6f467c839fa8602ed0b001d88cf5fff4e3b2d9450013cc3c037`.
The native background/number providers retain the handle and seven-argument
tile boundaries recovered at checkpoint `8a7d53b9`.

All 137 accepted functions across the 80 affected units replayed exact. The
focused consumer selection and complete results are recorded in
`build/design-load-work/owner-consumer-replay.json` and
`owner-consumer-selection.json`. During that replay, the weather initializer's
`_Assign_n` binding was corrected to its actual emitted `vector<unsigned>`
specialization; the complete caller at `46A260` remains **941/941**. Historical
acceptance receipts and exact totals are unchanged.

## Reproduce the current comparison

```bash
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
scripts/repo-python build/design-load-work/inspect-context.py ../match-units/ExactFirst_CsvFileLoading
scripts/repo-python build/design-load-work/compare-loader-handler.py
scripts/repo-python build/design-load-work/map-helper-compare.py ../match-units/ExactFirst_CsvFileLoading CDesignObjectBase
scripts/repo-python build/design-load-work/compare-assignment.py ../match-units/ExactFirst_CsvFileLoading
```

The second command must still fail. The private `retained-owner-compare.json`,
`retained-owner-diagnostic.json`, `retained-owner-handler.json` and
`vector-assignment-control.json` record the current results. The complete CFG
and helper reports also reside beside the configured DLL under `build/match-units/`.

## Closed controls and next action

- A named base-pointer local, a handle-vector reference, a value-return texture
  overload and implicit derived-pointer pair conversion do not close the caller.
- Reusing the texture count for the object count is consistent with the native
  shared stack address, but the tested source makes the handler frame eight bytes
  too small (`-3EC/-3F0`). Other live values must be recovered first.
- Count-only rectangle value initialization recovers the separate EAX zeroing
  sequence. It does not by itself recover the saved receiver or frame homes.
- A genuine native vector-destructor instantiation restores the cleanup receiver
  to ECX without changing the caller or local offsets. This separates that ABI
  question from stack allocation; it is not selected yet.
- Exposing the existing `CNumber::initialize` body to CIL while keeping its tile
  and integer-render providers native produces 2,644 bytes / 853 instructions.
  It recovers real parameter homes in the number case, but file/vector cleanup
  remains at `-3AC/-3D4` and the caller is not exact.

Investigate the receiver/zero lifetime before the first texture loop. The target
zeros EDI immediately before the rectangle construction call, then uses it for
the initial loop index and zeros ESI only on entering the loop. Moving the real
texture-loop index initialization before rectangle construction alone produces
the identical 2,639-byte caller, so that control is closed. Examine the source
values that make C2 retain the zero register across both loops, together with
the number initializer's inlining boundary and remaining list-tail sharing.

The inner tree insertion remains 582/native562 because left rotation is still
inlined; right rotation is out of line. A native left-rotation definition alone
did not change this. The earlier all-CIL assignment cost **82 < 84** was traced
in pinned SP1 C2 at checkpoint `b15fa0e8`; it is not the current mixed-context
failure. The historical GDB traces and `build/bgm-frame-work/c2.pdb` remain useful.

Gauge initialization `41B280` still has eight scratch-home differences in
360 bytes: source uses ESP+8, target reuses the dead width parameter at ESP+C.
The ordinary static-stdcall source gives the observed ESI receiver/EAX mode and
RET12. `gage-diff.py` diagnoses this independent residual.
