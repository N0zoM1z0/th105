# Scenario rendering, JP1.06a

> [!NOTE]
> **Status update (2026-12-02, commit `d33c8651`):** `CScenarioData::render`
> (`0x00457F90`) is now **canonically exact** (930/930 bytes) in
> `exact-first-scenario-render`. The note below preserves the earlier nonexact
> investigation.

CScenarioData render 457F90 now has selected complete 930-byte source in
src/battle/ScenarioRender.cpp. Native and source each decode to 281 instructions.
The canonical comparison remains nonexact:33 unequal bytes, first+14.
No exact credit is added.

Native SHA256:
4a83363d0de8a6689f8e0e5200af816aec5118290412f001c64a9186aca3a848.
Source SHA256:
bbb50a3988afcba679be595d5bfef8dc812a97c292246defb562709ac7aeabfa.

## Ownership and complete flow

The primary CScenarioData vtable 6C2990, RTTI COL 6D9474, has 457F90 at slot 0C
(address 6C299C). The full body ends at 458331 RET, with no remote code chunk.
Existing lifetime/constructor work independently establishes the 524-byte
owner, empty Environment base and real SystemEffectManager at 004,
TextFontOwner194 at 068, TextFontConfig128 at 1FC and CScript at 35C.
This TU uses a pointer-only view and never constructs or destroys it.
Its sprite view is genuinely polymorphic; no vptr is written manually.

After setting blend mode 1, lists 338 and 344 render each sprite at(0,0).
One checked-list iterator is reused. The string-keyed map 32C is visited twice:
nonzero resource handles with flag 0D7 equal 0 first, then those with flag 0D7
nonzero. Both passes invoke independently exact dynamic render 454DA0 and the
ordinary checked map iterator increment 435C00.

SystemEffectManager::render_each58BEE0 receives the actual two-DWORD MSVC MI
pointer to SystemEffectObjectBase::render_effect: virtual thunk 454F40
(8B01FF600C) and zero this-adjustor. No callback/adjustor facade substitutes
for the C++ member pointer. The generated thunk is not counted as authored.

Blend mode 1 is restored. When field 324 is nonzero, a nonzero field 328 draws
(8,392,632,float(double(field 324)*2+392)), using field 328 as color and flag 1.
If byte 50D is set, list 350 sprites get scales(1,float(double(field 324)/40))
and render at(0,394). With field 328 zero and byte 50D set, their scales become
(1,1) and positions(0,392). Every path finally calls result render 454890 on 390.

## Evidence-driven change and residual

The old private source evaluated the window scale before checked sprite
access. Native 458220..458233 performs those iterator checks first, then reads
field 324. Moving the real sprite pointer acquisition before scale evaluation
reproduces that ordering, including the tail's complete instruction stream.
It reduces the full comparison from 82 unequal bytes to 33, without adding
checks, padding, barriers or artificial locals. Native and source are identical
from 458167 through the final RET; that suffix is diagnostic, not exact credit.

The remaining differences are the EBX/EBP receiver/map/end-value allocation
and the order of publishing the two map-iterator words to the stack. A genuine
map reference covering both passes is byte-neutral and not selected. The old
930/930 private observation was not an accepted match; fresh typed ownership
and focused replay preserve that distinction. Original source spelling and
whole-program allocation context remain unknown.

## Reproduction and validation

scripts/repo-python scripts/build.py --unit exact-first-scenario-render --compare --json

Four new relocation records bind the complete five-byte PMF thunk and three verified
floating literals. Existing relocation records and shared headers are unchanged; no
previously accepted function is modified. The two exact render callees are pinned as
native call witnesses by the authored-origin rule. Default CI validates the new
source selection, ledgers and tooling; this is not a full cold-corpus rebuild.

## Shared text-entry type, 2026-11-04

The two map render passes now use the real shared `ScenarioTextEntryDC` and
call its actual `render_dynamic` member, replacing a duplicate text-entry
view. A fresh full candidate comparison reproduces the same 930-byte source
SHA-256 and the same mismatch at +14 recorded above. All five functions in
the real Scenario runtime provider unit, including `render_dynamic`, remain
canonical exact. The render root is still nonexact; this does not add authored
exact bytes or prove the full-program link.

## Shared scenario and list owners, 2026-11-04

The selected render source now implements `CScenarioData::render` directly,
uses its actual `ScenarioRenderEntry9C` list values, and calls the real
`ScenarioResultResource::render`. This removes the remaining duplicate
pointer-only render, list-value and result-resource views from this unit.
The real owner preserves the observed field layout. The rebuilt canonical
render candidate remains byte-for-byte the same 930-byte source candidate
SHA-256 shown above, and remains nonexact against the target.
