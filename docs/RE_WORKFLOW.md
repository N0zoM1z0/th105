# Reverse-engineering workflow

> Current workflow: follow the **Highest priority** section in `AGENTS.md`.
> Prefer affected exact comparisons and useful Markdown knowledge. Ordinary
> notes do not require full CI, native replay or document-hash/pin refreshes.
> Older broad validation instructions apply only when their impact is relevant.

The workflow copies TH08's conservative state machine while adapting its
mechanics to TH105's VC8/LTCG executable.

## Sources of truth

- `config/target.toml`: immutable target identity and PE facts.
- hash-attested target PE: byte, edge, and boundary evidence.
- verified IDA or target-attested Ghidra database: optional semantic working
  state, never committed; decompiler output remains a hypothesis.
- `config/functions.csv`: provisional function candidates and reviewed state.
- `config/function-origins.csv`: generated authored/compiler/library disposition.
- `config/function-origin-rules.toml`: fail-closed current-target origin/exclusion rules.
- `config/xiph-origin-anchors.toml`: relocation-free current 1.06a witnesses against the SHA-pinned official Xiph Win32 SDK; every anchor is revalidated for full-inventory uniqueness before exclusion.
- `config/xiph-relocated-origin-anchors.toml`: strict link-agnostic Xiph witnesses whose supported COFF relocation fields are masked only after boundary/form checks, minimum exact-byte coverage, alignment-tail checks, and full-inventory uniqueness.
- `config/reccmp-functions.csv`: durable address/name/category mappings.
- `config/implemented.csv`: mapped authored symbols whose source is present.
- `config/matches.csv`: accepted 100% exact functions only.
- `config/match-units.toml`: reproducible VC8 object/comparison graph.
- `config/known-symbols.csv`, `known-globals.csv`, and relocation ledgers:
  supported semantic and linker mappings.
- `docs/RE_HANDOFF.md`: current phase and blockers; ledgers override prose.

The analysis database is not the only durable record. Read back changes and
record accepted names, types, boundaries, and evidence in the repository.

## State layers

These transitions must remain separate:

1. **Candidate:** a disassembler or raw target edge suggests a function-like
   region; boundary is provisional.
2. **Identified/decompiled:** role, ABI, and control flow have target evidence.
3. **Mapped:** a durable name/category exists in `reccmp-functions.csv`.
4. **Source-present:** the authored name appears in `implemented.csv`.
5. **Compiles:** a configured VC8 unit builds, but may differ.
6. **Exact:** the canonical comparator reports 100%, recorded in
   `matches.csv` and as `matching` in `functions.csv`.
7. **Excluded:** compiler/runtime/third-party ownership has positive evidence.

No earlier layer implies a later one. In particular, retained old source and
IDA auto-names do not imply mappings or implementations.

## Bounded function loop

1. Read the handoff, inspect Git state, verify target, and run the status/ledger
   checks from `AGENTS.md`. Attest IDA only if using that session. Documentation
   and test-workflow maintenance need no target preflight or native build.
2. Select one bounded address or a tightly coupled group. Keep claims header-only.
   Prioritize complete large authored functions and accepted byte coverage.
3. Inspect exact disassembly plus callers, callees, xrefs, strings, globals,
   RTTI/vtables, access widths, cleanup, saved registers, and EH behavior.
4. Reconcile the full target control flow with the candidate extent. Record
   observations, inferences, and unknowns separately.
5. Apply supported names/types in an attested analysis database when available;
   read them back and update durable ledgers.
6. Recover the ABI, accessed storage widths, necessary layout constraints,
   lifetimes and complete control flow needed for truthful compiling source.
   Gameplay names and a complete nominal owner layout can remain unknown.
7. Select or adapt a natural implementation of the complete bounded body;
   compile and compare early. Add it to `implemented.csv` only when instruction
   semantics and complete behavior are supported. A partial receiver view must
   never be instantiated or embedded as a recovered complete owner.
8. Configure one reproducible unit, compile with the pinned VC8 environment,
   compare the smallest extent first, and audit floating relocations with
   `scripts/repo-python scripts/check-match-literals.py --require-target`.
9. Add `matches.csv` only after strict zero-difference relocation replay against
   `resources/th105.exe`; update the candidate row at the same time.
10. Update the handoff when the phase/blocker changes, then run the final local
    `python3 scripts/ci.py` gate, which includes staged/unstaged whitespace.
    Commit, push, or open a pull request after the applicable focused checks
    and basic CI pass in the finished worktree.

GitHub Actions is an additional check. Rerun the local gate after changes to
source, ledgers, scripts, tests or generated progress.

## Validation scope

Exact acceptance requires the complete canonical byte comparison. Do not make
allocation-failure, null-pointer, fuzz or broad runtime matrices prerequisites
for a reconstructed function. Preserve the target's actual guards and EH paths
in source. Use a bounded execution probe only when it answers a concrete ABI,
lifetime, floating-point or side-effect question blocking the comparison.

Basic CI checks all tracked Python/JSON/TOML/shell syntax, whitespace, portable
ledger/build-graph consistency and private artifacts using the standard library.
It needs no reconstruction environment or original executable. GitHub Actions
also checks whitespace throughout the PR/push commit range with `--base COMMIT`.
Native comparison contracts, target-byte validation, builds and tests run only
when relevant to the change. Broader tests remain available through
`scripts/repo-python -m unittest discover -s tests` when needed. Do not add
fixed progress totals, checkpoint status or source-string snapshots.
Generate progress explicitly when its inputs change.

## Exact-first trials

The exact phase is finished: every confirmed authored function but the
package opener (`0x0041BFA0`, see the handoff) has a zero-difference unit.
The current phase is [semantic readability](SEMANTIC_RECONSTRUCTION.md),
which keeps every unit exact while it replaces views with real owners. The
trial discipline that got here still applies when a fold breaks a unit:

- Compile and compare the complete affected function early; make each trial
  answer one target-backed question (one source-shape or compiler-context
  hypothesis), then inspect the canonical mismatch, relocations,
  frame/branch structure and size.
- Reuse a proven family body only after checking the new target's complete
  extent and its distinguishing branches.
- Local windows and execution matrices diagnose a specific uncertainty
  (lifetime, floating point, side effect); they do not replace the full
  comparison. After repeated byte-neutral controls, record a short receipt
  and move on until new evidence changes the question.
- No assembly, copied target arrays, ABI lies, inert locals, fake returns or
  padding.

The [TH075 reconstruction](https://github.com/N0zoM1z0/th075) uses
VC7.1 build 3077 with `/Od /Ob0 /Gy /GR- /GX- /Zi`; TH105 uses VC8 with
42 C++ LTCG Rich records and mostly `/O2`. Copy its compile/compare
discipline, not its addresses, fields, ABI declarations or compiler
settings.

## Giant-root owner diagnostics

For compiler behavior questions, consult [VC8_REFERENCE.md](VC8_REFERENCE.md)
and its SHA-pinned official Visual Studio 2005 text/Markdown library. Treat
official documentation and previous experiment notes as external corroboration,
not proof of source shape, compiler profile, or exactness; revalidate the
specific claim against the target and a fresh build.

For a large action root with a switch map in `config/giant-action-switches.toml`,
build the complete unit and find the first divergent action or shared tail.
Use the switch mapper for merged or split cases and their destinations. Use the
owner audit when the difference is inside a case or on an outgoing edge.

```bash
scripts/repo-python scripts/build.py --unit UNIT --json
scripts/repo-python scripts/compare-giant-action-switches.py ROOT OBJECT --json
scripts/repo-python scripts/audit-giant-action-owners.py ROOT OBJECT --unit UNIT --json
scripts/repo-python scripts/compare-unit-object.py UNIT OBJECT --json
```

Use the generated COFF path as `OBJECT` and the switch-map name as `ROOT`.
These commands let you diagnose and compare the same object without a second
compile. Change one target-backed source property per trial and rerun the
complete comparison. Before recording exactness, confirm a reproducible
`build.py --unit UNIT --compare --json` with every owned code extent,
relocation, and the switch data the function actually reads. A diagnostic
owner count describes progress on case recovery. It confers zero exact credit.
See [GIANT_OWNER_AUDIT.md](GIANT_OWNER_AUDIT.md) for the common Fighter example,
and [GIANT_ACTION_ROOT_PLAYBOOK.md](GIANT_ACTION_ROOT_PLAYBOOK.md) (with
`scripts/giant-root-iterate.py`) for the reusable five-step opening pass and
VC8 SP1 `c2.dll` patterns proven across all 15 Fighter `+0x28` roots.

### Sakuya action initializer

`Sakuya_initialize_action_entry` at `0x004DE060` is
`Sakuya::finalize_action()`, written with the ordinary members of `CharacterEx`
and its bases. Keep the source's store order, comparisons and case grouping when
editing members. The default VC8 SP1 `/O2 /GS-` probe reproduces the initializer
with ordinary member access.

```bash
scripts/repo-python scripts/build.py --unit exact-first-sakuya-action-initialization --compare --json
```

The command verifies 2,656 bytes after relocation replay. The first 2,106 are
callable code. The remaining 550 cover two destination tables (20 and 27
entries), both byte maps (119 and 240 entries), and three alignment bytes.
The table checks also close the reachable code through two `zero_motion` tail
calls and the default tail to the common initializer. For the regression
check, changing the first index in a temporary COFF copy from 0 to 1 redirected
action 300. The old callable comparison passed. The full unit reports a
mismatch at `0x004DE8EC`. Configure reviewed compact tables with
`switch_payload` and leave their bytes outside the authored code count.
The other exact action-entry units use the same verifier. Their reviewed
tables include direct indexed jumps, byte maps, and dispatches with receiver
stores or saved-register pushes scheduled around the range check. The
verifier reports internal alignment that no reachable edge enters. Record
such ranges in the byte-ownership ledger while still comparing their bytes.

When discovering candidate boundaries through indirect/data-driven call surfaces, `scripts/audit-roster-primary-vtable-coverage.py` closes the current Fighter/Object primary vtables against candidate starts, and `scripts/rank-unledgered-rdata-text-pointers.py` ranks aligned canonical `.rdata` pointers that land outside all tracked main spans and reviewed remote chunks. These are discovery tools, not per-function acceptance gates. Neither report assigns authored or exact credit. A raw pointer can name a compiler startup thunk, EH helper, deleting destructor, jump-table byte sequence or a real authored virtual/callback. Promote only after raw boundary isolation plus ownership/RTTI/caller evidence; then require the ordinary canonical comparator before exact acceptance. `CSceneManager::initialize @ 0x0041E070` is the current positive example: IDA had no containing function, but RTTI/vtable ownership plus a separately padded 162-byte body established the candidate and ordinary VC8 source subsequently matched 162/162.

## Shared-change replay

The default loop builds and canonically compares the new reconstruction and
only directly affected accepted units. Headers, layouts, inline functions,
compiler flags, TU partitions, globals and relocation mappings require an
explicit consumer/dependency review; replay those consumers, not unrelated
units. Keep target identity, full-boundary and zero-difference checks intact.

Build provenance fingerprints the selected unit settings, its local include
closure, and any explicit vendor inputs. Owned extents and switch payloads
also record their boundary ledgers. Comparators resolve the current relocation
bindings when they replay an object. Keep unaffected receipts when adding a
unit or an unrelated binding. Recheck origin and progress ledgers when their
own inputs change.

Use `scripts/repo-python scripts/verify-exact-units.py --all` only on an explicit
user request or a demonstrated repository-wide invalidation that cannot be
narrowed. State the reason first. The existing final local CI remains required;
it is not an instruction to rebuild all accepted native units.

## Analysis lifecycle

- Audit direct branch targets that IDA represents only as remote tail chunks. If raw PE shows an independently isolated callable (for example INT3/alignment boundary plus its own return), do not inherit IDA ownership automatically. Split/add a candidate only after control-flow/xref review and an independently reproducible source/object comparison; a tail jump alone proves neither chunk nor separate-function ownership. Conversely, when IDA and target switch edges prove that a source function owns discontiguous executable chunks, record those chunks in `function-byte-ownership.toml` and hash any alignment excluded from the provisional main span. `functions.csv` span length is not authored-byte ownership.
- `.analysis/` contains private analysis state as well as regenerable exports.
  Preserve analyzer projects and inputs needed by current work or a concrete
  unresolved compiler question. Delete obsolete exports and their references;
  keep useful findings in topic notes. See [local inputs and disposable outputs](ARTIFACTS.md).
- `scripts/export-ida-inventory.py --write` deliberately replaces the entire
  candidate/origin baseline and never merges old status. Use it only for a
  target reset or an explicitly reviewed inventory refresh.
- A failed IDA preflight forbids using that IDA session. Raw PE instruction
  decoding remains available; a Ghidra database requires separate target-file,
  entry-point, and mapped-byte attestation before semantic use. Never treat
  auto-analysis boundaries, decompiler output, or an unverified project name
  as a target fact. Use at most one Ghidra process and keep private projects
  under `.analysis/`.
- Never patch the original image or commit private databases/logs.

## Target changes

A target hash change invalidates every address, boundary, name, origin rule,
match unit, exact report, and architecture note unless explicitly re-proven.
This rule is why all former 1.06 progress was reset when 1.06a was established.

### Writable callback-table boundary audit

Direct CALL/JMP closure and RTTI vtables do not cover mutable function-pointer tables. Periodically run `scripts/rank-unledgered-rdata-text-pointers.py --section .data` and inspect uncovered `.text` targets against raw padding, complete return closure, callers/consumers, and library/runtime provenance. Do not auto-promote a pointer target: compiler startup tables and runtime callbacks share the same surface. Conversely, when a writable table is copied into a known callback ABI and raw PE isolates the pointed body, treat that as first-class missed-candidate evidence even when IDA has no function object at the target.

### Qualifying raw code islands before candidate promotion

A padding-isolated, RET-terminated `.text` island is only a boundary lead. Before adding it to `functions.csv`, classify every incoming edge. EH/unwind tails that first derive a subobject from `EBP`/another live enclosing-frame register are remote cleanup chunks, even when the destination has padding on both sides. Strong independent-boundary evidence includes a normal call/thread/vtable/callback edge or an atexit wrapper that targets a complete prologue/epilogue body without inherited frame state. `0x00419000` is the positive atexit case; `0x00426080` and `0x004422E0` are EH funclets. `0x00418A00` was first rejected as one too, but it is `OggStreamSource::~OggStreamSource()` with a private EAX receiver, now exact in `exact-first-bgm-stream-lifetime`: an unusual receiver register alone does not make a funclet.

### Separate third-party provenance from authored call-site constants

A library fingerprint identifies the origin of the callee bytes, not the values an authored caller passed to that library. When reconstructing wrappers around third-party code, pin call-site literals from the canonical PE independently. The CBitmap PNG path is a caution: its caller and native PNG header-version getter both use `"1.5.2"`, while `"1.2.5"` is passed to zlib initialization and does not identify the native PNG release. The earlier linked libpng 1.2.5 provider rejected the original literal; the current pinned 1.5.2 provider passes a bounded synthetic decode test, without proving full native-runtime equivalence. See `docs/PNG_PROVIDER_VERSION_2026_11_03.md`.

### Main body versus adjacent switch metadata

A function can read compiler-emitted destination and index tables beyond its
final RET. Prove the callable boundary independently and verify the tables
the function reads as part of the strict comparison. At
`CBitmapData::load_bitmap 0x00419FF0`, RET4 ends at `0x0041A8A6` (exclusive),
followed by two alignment bytes, the destination table at `0x0041A8A8` and the
index table at `0x0041A8BC`. The
[Sakuya initializer](#sakuya-action-initializer) shows how to configure the
replay while preserving the callable byte count.

### Preserve allocator provenance inside one object lifetime

Recover allocation and release independently; a `free` call does not prove a
`malloc` allocation. `PackageFileIndexNode` is the current counterexample:
constructor 41B7F0 and the copies in 41BCF0/41D320 allocate filename storage with
array `new` at 665B8A, while the exact destructor 41B850 releases it through CRT
`free`. Child nodes use scalar `new` and recursive `delete`. Preserve these
observed calls rather than normalizing the filename to `malloc`, `strdup` or
`delete[]`. Earlier wording inferred a CRT allocation from the destructor and
was incorrect. See [the constructor/lifetime evidence](PACKAGE_INDEX_UPDATE_2026_10_19.md).

### Same-size witnesses are not matches

A target-sized candidate is useful diagnostic evidence, never acceptance. `FileBufferView_load_plain @ 0x00419860` reached 234/234 once the real FileReaderOwner destructor was visible, yet still differed at +0x0E because the target had a different frame lifetime; it matched later in the linked unit `exact-first-csv-file-loading`. Record a same-size witness as compiler or TU evidence. Do not add dummy locals, fake cleanup CFG, custom calling conventions or register forcing to turn it into a byte claim.

- When a canonical candidate is exact-sized and differs only in the condition code after `test`, inspect whether the target branch is merely an equivalent flags spelling before rewriting source. For `CDPP_INPUT_parse`, `test bl,bl; jbe` is semantically zero-only because TEST clears CF. Attempts to express unsigned `<=` or nested positive gates made VC8 range-fold the whole guard and worsened the function. Keep the clean same-size source while looking for the cause; this one is now exact in `gpt-web-network-packet-leaf-runtime`.
- A runtime ABI facade need not be reused for constructor recovery when target construction proves a more concrete physical member type. `ProfileEditor_ctor` requires real polymorphic CTile members to obtain the target base-clear/vptr order, while runtime methods can continue using the lighter UiTile facade. Keep such constructor-only physical views isolated in their own TU and guard size/offsets with compile-time assertions.

- Treat negative A/B results as **phase-scoped evidence**. A truthful source change can be wrong in isolation yet become exact after another independently proved lifetime changes the allocator/scheduler phase. The reference case is `save_battle_setup_slot`: real vector-size visibility alone was 301/305, ternary max alone was 306/305, but the two target-backed changes together are 305/305 exact. Re-test only when there is new independent target evidence; do not perform combinatorial source searching.

### Source-owned globals in linked comparisons

The optional static-runtime linked contract uses real pinned VC8 DLL startup,
never synthetic constructor callers or forced private exports. An actually
included source file must provide an independent native COFF zero-storage
layout witness. Full initial storage, CRT initialization-table retention,
initializer/atexit helper bodies and private natural lifecycle identities are
attested before rebasing fields. Cleanup-only VC8 EH requires all parent,
handler, funclet, FuncInfo and unwind-map bytes, with typed operand roles and
exact HIGHLOW coverage. Unsupported metadata or edges block acceptance even
when parent instructions agree. Compiler witnesses confer no authored credit.
Quoted implementation includes are transitive provenance inputs. See
[archive lifecycle acceptance](PACKAGE_ARCHIVE_STORE_2026_10_19.md).

### Out-of-link callees in linked comparisons

LTCG frame and register decisions can depend on the caller: a callee of a
root that realigns its stack (`and esp,-8`) gets frames padded to keep eight
bytes of alignment. To compare such a callee, link it with its real caller
and bind everything the caller reaches outside the link through
`link_code_targets = ["symbol=0xADDRESS"]`. Each address must start a
candidate in `config/functions.csv`. LINK cannot use absolute symbols as
REL32 targets, so the builder emits one INT3 placeholder per binding in a
separate object; the comparator maps each placeholder to its target for E8
calls and for `push`/`mov reg` address operands (taken thread procedures) and
rejects any memory access through it. LTCG sees these callees as ordinary
external functions, so use the binding only when the target calls them with
the standard ABI. Functions compiled inside the link whose
address is taken go in `link_code_addresses` instead (same role, no
placeholder). A callee that must stay unexported but is a namespace-scope
function rather than file-static can still be compared through its caller's
call site with `private_static_leaf` plus `private_unexported_global`.
`exact-first-application-bootstrap-linked` is the first user: it made the
audio (`0x00418670`), IME (`0x0040E780`) and gamepad (`0x0040D620`)
initializers exact.
