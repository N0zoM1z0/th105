---
name: th105-matching
description: Compile and tune Touhou 10.5 v1.06a Visual C++ 2005 x86 functions for strict canonical byte equality. Use for focused VC8 COFF builds, comparator failures, REL32/DIR32 replay, ABI/layout codegen, COMDAT/EH analysis, or determining that LTCG prevents a truthful standalone-object match.
---

# TH105 exact matching

Use together with `$th105-re`. Exact acceptance is defined by
`docs/BUILD_MATCHING.md`, not visual similarity or an old report.

## Focused loop

1. Verify the target and ledgers, then confirm an accepted function boundary,
   authored mapping, and source-present entry.
2. Add the smallest reproducible VC8 unit to `config/match-units.toml`.
3. Run:

   ```bash
   scripts/repo-python scripts/build.py --check
   scripts/repo-python scripts/build.py --unit UNIT --compare --json
   ```

4. Classify the first failure: target/boundary, COFF owner/extent, relocation,
   ABI/layout, missing behavior, compiler profile, or LTCG/TU ownership.
5. Change one evidence-backed source property and recompare the whole accepted
   extent. Do not optimize against an isolated first mismatch while later
   relocation or control-flow differences remain unexplained.
6. Record exactness only at zero differences with complete relocation replay;
   update `matches.csv` and the function ledger together.

For action switches, follow the
[case-level workflow](../../../docs/RE_WORKFLOW.md#giant-root-owner-diagnostics).
Verify the dispatch tables in the exact unit and keep metadata outside the
authored byte count. The [Sakuya initializer](../../../docs/RE_WORKFLOW.md#sakuya-action-initializer)
reproduces all 2,656 bytes with typed members, checked offsets and both compact
switch tables verified.

Runtime robustness matrices and allocation-failure/null-pointer tests are not
acceptance gates. Use diagnostics only for a concrete mismatch question; keep
the routine loop focused on complete-function byte comparison.

## VC8 rules

- Preserve x86 calling conventions, `this` placement, return cleanup, scalar
  widths, class/vtable layout, constructor/destructor/EH behavior, and static
  initialization.
- Resolve REL32 and DIR32 using durable symbol/relocation ledgers. An address
  equality without correct COFF symbol ownership/addend is not sufficient.
- Prove comparison extents from target control flow and COFF records. IDA tail
  chunks, jump tables, funclets, and adjacent data are not automatic members.
- Prefer natural C++ expressions and lifetimes that explain the target. Never
  use inline/native assembly, copied bytes, padding, fake returns, dead shaping
  code, or calling-convention lies.
- The target contains 42 C++ LTCG inputs. If independent compilation cannot
  truthfully reproduce a function because its boundary/profile was link-time
  transformed, document that concrete stop condition and seek a larger honest
  unit or later link-stage comparison.

## Shared-change safety

Build and compare the new unit and directly affected accepted consumers only.
Review dependency impact after header/layout/flag/TU/global/relocation changes.
Preserve unchanged prior acceptance receipts; incremental totals do not imply
fresh whole-corpus replay. Do not run `verify-exact-units.py --all` routinely.
Reserve it for an explicit user request or demonstrated unbounded repository-wide
invalidation, with a stated reason. Zero-difference criteria stay unchanged.

Do not add a reusable pattern to this skill until a clean 1.06a unit, command,
and exact result make it reproducible.

## Target-proven x87 environment control

`CSpriteEx_rotate_xyz @ 0x00407680` is canonical 1095/1095 under
`scripts/repo-python scripts/build.py --unit cross-v106a-effect-sprite-transforms --compare --json`.
Local `fenv_access(on)` reproduces its three angle-preserving zero comparisons;
shared real cosine/sine/x/y/z lifetimes recover its temporary stack slots.
Immediate exception delivery is a separate contract: plain strict mode did not
match. Keep this control local, preserve source sum association, and replay the
whole affected object. Do not
assume that other x87 residuals have the same cause.

## Target-proven private helper visibility

`cross-v106a-sprite-texture-setup` reproduces the complete caller
`0x00407160` **193/193** and helper `0x00407230` **261/261**. The same-TU
file-local `static void __stdcall` helper has a normal typed source definition;
VC8 privately passes its pointer in EAX and pops six floats. Both caller and
callee are canonically compared. Do not substitute an external standard-ABI
declaration or a fabricated fastcall facade for that generated boundary.

A private register entry alone does not prove that LTCG is required. Recover
true visibility, cleanup and all source callers first, then compile a closed
unit. This recipe does not establish another helper's convention or original
source spelling.


## Target-proven narrow forwarding ABI

The complete 164-byte A/B collision reply at `0x0046C930` and 100-byte
effect wrapper at `0x0046B650` are exact after declaring the effect
identifier as `short` and direction as `unsigned char` in **both** the
wrapper and downstream virtual sink. The independently exact manager spawn
slot supplies the actual scalar types. Full-width stack transport does not
prove full-width formals: narrowing the wrapper alone introduces redundant
conversion instructions and falsely rejects the hypothesis. Replay the
closed caller/provider chain and other directly affected callers before
selecting the ABI. Commands: `scripts/repo-python scripts/build.py --unit cross-v106a-object-responses --compare --json`
and the `cross-v106a-collision-effect-center` unit.
