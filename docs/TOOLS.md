# Tool routing

> Current workflow: follow the **Highest priority** section in `AGENTS.md`.
> Prefer affected exact comparisons and useful Markdown knowledge. Ordinary
> notes do not require full CI, native replay or document-hash/pin refreshes.
> Older broad validation instructions apply only when their impact is relevant.

Every route is pinned to `config/target.toml`. Semantic output is evidence;
only the canonical comparator can establish exactness.

## Preferred Factory-native workflow

Use the registered repository shell and native IDA provider when available.
Before trusting that session's semantics, verify the canonical hash/size/base,
entry point, all five mapped-byte samples and inventory/disassembly/decompiler/
callers/callees operations. See [Factory IDA](FACTORY_IDA_2026_10_29.md) and
[AGENTS.md](../AGENTS.md). Metadata-only attestation is insufficient; historical
connection success is not current proof. Documentation-only maintenance needs
no native analysis session.

## Legacy direct local workflow

Use this only for the legacy repository bridge when its dependencies and session
are available. It is not a prerequisite for independently attested Factory IDA:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/check-ida-mcp.py
scripts/repo-python scripts/ida-mcp-call.py --call decompile_function '{"address":"0x..."}'
```

`scripts/repo-python` uses the `.venv` setup in README.md and checks the exact
`.python-version` and dependency pins before each command. `TH105_PYTHON` is an
explicit alternative interpreter, subject to the same checks. The launcher
removes ambient PYTHONPATH/PYTHONHOME overrides; subprocesses use the same Python.
CI uses this entry point as well. TH10's interpreter/decoder selection supplied
the workflow example; TH105 retains its own Capstone 4.0.2 and Unicorn 1.0.2 pins.

The IDA client entry points pin Python package `mcp==1.26.0`. If the selected
`python3` does not provide that version (as with the GPT-web systemd login
shell), they transparently re-exec through `uv run --no-project`; no global
Python installation or activated virtual environment is required. `uv` must
be on `PATH`.

`ida-mcp-call.py` re-attests the target on every process and blocks writes by
default. `patch_address_assembles` is never allowed. Use `--allow-write` only
for reviewed names, types, comments, and other metadata; read back the result.

## Legacy GPT-web Bash + IDA adapter

`.tools/mcp_for_gptweb` is an ignored nested checkout adapted from the TH08
two-tool service. It exposes exactly:

- `run_command`: shell commands restricted to the TH105 workspace.
- `ida_call`: one allowlisted IDA MCP call after fresh target attestation.

The adapter checks the canonical local executable plus IDA metadata and mapped
bytes before every semantic call. Target patching is permanently blocked;
metadata writes are controlled by environment policy.

Local setup:

```bash
cd .tools/mcp_for_gptweb
cp .env.example .env
# Fill endpoint paths/tokens privately; never commit or print .env.
npm ci
npm run typecheck
npm test
npm run build
```

The service/Funnel templates and operator commands are in that nested README
and `TH105_WORKFLOW.md`. Keep endpoints loopback-only unless the authenticated
Funnel route is intentionally enabled. Do not expose raw IDA MCP directly.

## Backend policy

If `scripts/check-ida-mcp.py` fails, do not query or write through that IDA
session. Exact target PE disassembly remains a valid bounded evidence source.
Use a Ghidra database only after independently checking the imported target
hash, entry point, and mapped bytes; treat its decompiler output as a
hypothesis. Keep one Ghidra process at a time. A failed legacy session does
not invalidate an independently attested Factory-native session, nor authorize
using the failed session through a different route.

## Matching tools

- `scripts/function-origins.py --check`: target-backed replay of generated authored/excluded origin census rules (requires canonical target plus SHA-pinned VC8 and Xiph SDK archives). It also recompiles tracked VC8 generated-COMDAT anchors such as the checked PAT vector helpers and verifies relocation-masked inventory uniqueness.
- `scripts/build.py --check`: validate the VC8 unit graph.
- `scripts/build.py --unit NAME --compare`: focused build and strict compare.
- `scripts/compare-function.py`: canonical COFF/function comparator.
- `scripts/verify-exact-units.py --all`: fail-fast cold rebuild and replay of
  every function accepted by `matches.csv`. It builds each containing unit once
  but filters mixed units before comparison, so an intentional nonexact probe in
  the same object cannot make the accepted-exact gate fail by construction.
  This cold run requires an explicit request or demonstrated repository-wide
  invalidation that cannot be narrowed; routine work uses affected-unit replay.
- `scripts/report-reconstruction-status.py`: select work from current ledgers.
- `scripts/rank_retained_exact.py`: target-attested retained-1.06 source ranking for 1.06a; dual `/GS` profiles, normalized instruction shape, and relocation-masked raw mismatch counts are prioritization signals only. Repeatable `--historical-status` filters may widen the archaeology queue to old `implemented`/`compiles` rows without changing acceptance semantics.
- `scripts/audit-roster-primary-vtable-coverage.py`: raw-PE closure check for all fifteen Fighter and fifteen Object primary-vtable surfaces. It reconstructs each vtable base from the SHA-pinned RTTI/origin-anchor manifests and reports candidate starts, candidate interiors and unledgered code pointers without consulting IDA function discovery.
- `scripts/rank-unledgered-rdata-text-pointers.py`: aligned raw `.rdata -> .text` pointer census against `functions.csv` main spans plus reviewed remote chunks. Uncovered targets are candidate-discovery leads only; startup/EH tables, scalar-deleting destructors and table data must be separated from authored callbacks with independent provenance before promotion.
- `scripts/ci.py`: standard-library syntax, whitespace, portable ledger/build
  graph and private artifact checks. Run with `python3`; `--base COMMIT` also
  checks the PR/push commit range. Native contracts, target-backed validation,
  exact comparisons and tests are separate commands.

## Giant authored action-switch topology

For large Fighter vslot28 roots whose sparse switches use VC8 byte-index tables, use the fail-closed mapper instead of hand-decoding table bytes:

```bash
scripts/repo-python scripts/map-giant-action-switches.py youmu-vslot28
scripts/repo-python scripts/map-giant-action-switches.py youmu-vslot28 --json
```

Root/table witnesses live in `config/giant-action-switches.toml`.  The mapper reads `resources/th105.exe`, validates every byte index against the destination-table count, requires every decoded destination to stay inside the reviewed callable, checks retained call/RET/group census invariants, and annotates each physical action destination with direct callees from `config/functions.csv`.  Add new roster roots to the manifest only after independently attesting their callable and metadata boundaries.  The emitted spans are source-ownership evidence; they do not split the authored exact-byte ledger.

JSON `direct_call_sites` and `direct_call_target_count` count decoded immediate
CALL instructions; `direct_call_census_basis` identifies the linear decode.
The separate `raw_e8_sanity` is the historical byte-scan fingerprint. Manifest
`expected_direct_call_sites/targets` still validate that raw fingerprint. An E8
inside another instruction can pass its address-range filter: ReimuObject
496540 has 404 decoded direct calls to 25 targets, versus raw 405/26. Its dedicated
CFG auditor already excludes the FLD 1 byte at 49C35B. Use the decoded/CFG evidence
when selecting callees; retain raw counts only as regression guards.

Compare a compiled giant-root candidate against that target ownership map with:

```bash
scripts/repo-python scripts/compare-giant-action-switches.py youmu-vslot28 build/match-units/GptWeb_YoumuActionState.obj
scripts/repo-python scripts/compare-giant-action-switches.py youmu-vslot28 build/match-units/GptWeb_YoumuActionState.obj --json
```

The candidate mapper parses i386 COFF directly and discovers each sparse destination table from relocation topology rather than compiler-generated `$LN...` symbol numbers: it requires the expected run of local `.text` `IMAGE_REL_I386_DIR32` relocations followed immediately by an in-range byte-index table.  It fails closed on ambiguous tables, wrong physical-group counts, destination-count changes, or target groups that split in the candidate.  Use its per-group `drift` and `span_diff` to find common-tail ownership inversions; never treat an exact action span as partial authored-byte acceptance.

## Raw data-pointer boundary discovery

Use `scripts/repo-python scripts/rank-unledgered-rdata-text-pointers.py` to scan aligned `.rdata` dwords into canonical `.text` without trusting IDA function inventory. Use `--section .data` for writable callback/function-pointer tables. The scanner subtracts tracked main spans plus reviewed remote byte ownership and reports ledger starts, owned interiors, and uncovered targets. An uncovered pointer is only a discovery lead: require raw boundary/isolation and independent provenance before creating or classifying a candidate. The Ogg callback table at `0x006FA194` is the positive `.data` reference case.
