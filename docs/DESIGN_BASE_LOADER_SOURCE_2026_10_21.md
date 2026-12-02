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

## Selected context

Checkpoint `8a7d53b9` selects `src/ui/DesignBaseLoad.cpp` through
`DesignBaseLoadLinked.cpp` and `src/battle/ScriptFileLoading.cpp` in
`exact-first-csv-file-loading`. It composes real reader, bitmap, token and
render providers, plus ordinary COFF background and number runtimes.

- `TitleResourceManager::load_texture @ 404C90` is 99/99, with acquisition,
  bitmap loading and recycling calls at +20/+45/+61. The source keeps normal
  member declarations; C2 derives the private EDI/EAX manager entries.
- `vector<DesignTextureHandle>::_Assign_n @ 40C2E0` reproduces all 105 bytes
  and five REL32 fields. Canonical SHA-256:
  `0e96086f14d8b6f467c839fa8602ed0b001d88cf5fff4e3b2d9450013cc3c037`.
  Its compiler origin is excluded from authored progress.
- Both background handle vectors use the four-byte handle class. Packed-word
  operations use `.value`; implicit assignment otherwise changes the common
  initializer from 512 to 501 bytes. The selected form preserves 512/512,
  BG04 335/335, BG16 868/868 and 45 accepted consumers across 26 affected units.
- The real COFF number runtime preserves the seven-argument tile boundary.
  Its complete tile initializer and integer renderer reproduce 266 and 312 bytes.

All 64 accepted functions affected by that checkpoint replayed exact. The
selected caller is 2,504 bytes / 799 instructions, with a 2,532-byte switch
payload. Its strict comparison fails the 46-byte cleanup handler: source
`-3FC/-400` versus native `-3F4/-3F8`. File cleanup uses `ECX,[EBP-3B4]`
versus `ECX,[EBP-3A8]`; vector cleanup uses `ESI,[EBP-3E4]` versus
`ECX,[EBP-3D0]`. Both unwind states remain present. The linked comparator checks
the entire switch envelope and keeps complete EH equality mandatory.

```bash
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x00404C90 --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

The last command currently fails. `Canonical-diagnostic.json`,
`Canonical-loader.txt`, `loader-dense-compare.json`, `csv-accepted-replay.json`,
`background-accepted-replay.json` and `mixed-native-provider-compare.json` under
`build/design-load-work/` retain the selected checkpoint's evidence.

## Unretained owner-lifetime experiment

The next source hypothesis adds the real `ScenarioResultResource` COFF destructor
and the design cleanup provider. Cleanup deletes through the actual
`CDesignObjectBase` instead of redeclaring `UiDesignObject`: the existing manual
view in `UiPrimitives.hpp` otherwise conflicts in the combined CIL source.
The scenario owner calls its actual `design_008.virtual_cleanup()` member.

This restores the map insertion helper at `40C160` to **224/224**, including
three REL32 fields (+99/+167 to `40C3D0`, +135 to `40CB70`). Canonical SHA-256:
`4f726e80ce428f78eff041e97f7f777388fde7dad98d3013e48bfa74a98900db`.
Right rotation `40C7C0` is **82/82**, SHA-256
`2f89359fd0d0c768ce8a145086e6eccc83741c05575d6849e3db233447831059`.
These private compiler-helper comparisons add no authored exact credit; the
map insertion origin row remains under review.

With the existing pointer views, the caller is 2,623 bytes / 841 instructions.
Using `CDesignObjectBase *` in its list/map, ordinary derived-to-base casts and
the observed float spacing temporary restores all four native insertion call
sites and yields **2,654 bytes / 851 instructions**, with a **2,684-byte** payload.
The full callable has not matched. Handler offsets remain `-3FC/-400`, file
cleanup is `ECX,[EBP-3A4]`, and rectangle cleanup is `ESI,[EBP-3E8]`.

The inner tree insertion remains 582/native562 because left rotation is still
inlined; right rotation is out of line. The earlier selected context inlines
both and emits 640 bytes. Adding a native left-rotation definition alone does
not change this. A CIL scenario-owner control also leaves the map insertion's
private return-buffer protocol wrong. Use a real caller/ownership explanation
rather than an arbitrary ABI declaration.

The broad object-type refactor was **rolled back for handoff**. Its shared
header affects 80 configured units / 137 accepted functions, whose replay was
unfinished. Only the focused cleanup control had passed both existing 310/115
comparisons. Its stale registered build outputs were removed; the private
`actual-owner-cleanup.json` retains that experimental result.

The best candidate and recipe are local under `build/design-load-work/`:

```bash
scripts/repo-python build/design-load-work/scenario-context.py coff ActualObjects
scripts/repo-python build/design-load-work/inspect-context.py ScenarioContextActualObjects
scripts/repo-python build/design-load-work/map-helper-compare.py ScenarioContextActualObjects CDesignObjectBase
```

The recipe starts from checkpoint `8a7d53b9` and the selected unit's build
metadata. It temporarily edits the involved source files and restores them.
Review it before replaying against a later source tree. The retained DLL, map,
objects, commands, disassembly and diagnostics share the
`ScenarioContextActualObjects` prefix. Original TU partition and nominal
container spelling remain unknown.

## Closed controls and next action

The all-CIL assignment cost **82 < 84** was traced in pinned SP1 C2 at
checkpoint `b15fa0e8`; it is not a failure of the current mixed context.
The historical GDB recipes/traces and `build/bgm-frame-work/c2.pdb` remain useful.

Copy operations, a named zero, split 16-bit handle construction, raw-token
assignment, a rectangle temporary and linker ICF did not close the caller.
The genuine gauge member control did not recover the private entry. The
selected `41B280` helper uses ESI for its receiver, EAX for mode and RET12,
derived from an ordinary static-stdcall definition with a typed handle. Its
360 bytes / 107 instructions have eight differing scratch offsets at
+214/+218/+234/+238/+247/+263/+292/+296: source reuses ESP+8, while target
reuses the dead width parameter at ESP+C. `gage-diff.py` diagnoses this scope.
A large select-constructor context required 62 unrelated unresolved symbols
and was stopped.

Resume with the retained owner-lifetime candidate: reconcile typed lookup/render
views and STL symbol bindings, then compare its affected consumers. Investigate
the remaining frame homes and tree-rotation boundary. Acceptance requires the
complete 2,696-byte target payload, all relocations and full EH equality.
