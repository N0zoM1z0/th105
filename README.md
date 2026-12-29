# 東方緋想天 ～ Scarlet Weather Rhapsody

<p align="center">
  <img
    src="resources/title-screen.jpg"
    width="640"
    alt="Original Japanese TH10.5 1.06a title screen">
</p>

<p align="center">
  <img src="resources/progress.svg" alt="TH105 exact source reconstruction progress">
</p>

This project reconstructs the original Japanese TH10.5 version 1.06a
executable with reproducible byte comparison as the acceptance criterion.

All but one of the authored functions compare exact, the source uses
evidence-backed names and real class owners, and the native rebuild plays under
Wine. Start with the [handoff](docs/RE_HANDOFF.md) and
[agent rules](AGENTS.md) if you are continuing the reconstruction.

## Exact target

Supply your own `resources/th105.exe`:

| Property | Required value |
| --- | --- |
| Version | original Japanese 1.06a |
| Size | `3,129,344` bytes |
| SHA-256 | `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e` |
| MD5 | `2ae711a6c92c4addbdbf526bc61d8e59` |
| Image base | `0x00400000` |
| Entry point | `0x0068B9D2` |

The [official 1.06a updater](https://tasofro.net/touhou105/download.html),
`th105_update_106a.exe`, contains this executable. The old `th105c.exe`/1.06
target is different and is deliberately rejected.

```bash
scripts/import-target.sh /path/to/th105.exe
scripts/repo-python scripts/verify-target.py
```

Copyrighted executables and game data are not included.

## Build and run the native game

`scripts/repo-python scripts/probe-game-link.py` builds the native PE32 game
at `build/game-link/application/th105-game.exe`. It requires LLVM dlltool and x86
MinGW DirectInput data and GUID archives; see `--dlltool` and `--dx-lib-dir`.
It also builds the [pinned PNG and zlib providers](docs/PNG_PROVIDER_VERSION_2026_11_03.md)
from source under `.tools/upstream/` and links the static Ogg/Vorbis 1.0.1
providers from `.tools/upstream/OggVorbis-win32sdk-1.0.1.zip`. The
[Xiph fetch script](scripts/fetch-xiph-sdk-object.py) records the archive URL
and hash; the probe checks both the archive and the three library members.
The Connect menu uses pinned Boost.Regex 1.40 headers and sources. If they
are missing, fetch them explicitly before building:

```bash
scripts/repo-python scripts/upstream_boost.py --fetch --instances
scripts/repo-python scripts/upstream_boost_sources.py --fetch
```

The current rebuild passed five silent replay checks against the pinned
original under Wine. See the [semantic follow-up](docs/SEMANTIC_FOLLOW_UP.md#replay-coverage)
for the sampled-frame results and the [native runtime notes](docs/NATIVE_RUNTIME.md)
for earlier interactive and network checks.

Run the rebuilt EXE under Wine with your own original `th105a.dat`,
`th105b.dat` and patch archive `th105c.dat`:

```bash
scripts/repo-python scripts/run-game.py --data-dir /path/to/game-data
```

The launcher prints the staged EXE's SHA-256 and uses a fresh directory under
`build/game-link/run/` for saves and logs. It never falls back to an installed
EXE. `--reference` explicitly runs the pinned original as a control.
The launcher stages `th105c.dat` whenever the data directory has it, as the
executable mounts it after the base archives. It carries the patched character
data the 1.06a code expects: the 1.00 `youmu.pat` in `th105a.dat` has no
action 311, and a Youmu input check for it crashes both the original and the
rebuild in `_invalid_parameter_noinfo`. `--base-only` skips the patch archive.
On WSL, use DATs on the Linux filesystem to avoid slow `/mnt/d` loading.

## Workflow status

The project tracks provisional function boundaries, code origin, source presence
and canonical exact matches separately. Auto-analysis and retained source do
not establish exactness. VC8 LTCG also makes standalone function/TU accounting
unsafe. Current inventory and review counts come from
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.

The source tree began as a corpus retained from the former 1.06 effort. Only
files selected by the 1.06a ledgers and build graph are reconstruction results.

Start reconstruction or ledger work with:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

For IDA, prefer the Factory-native provider and freshly verify the target, all
five mapped-byte samples and analysis operations as specified in
[AGENTS.md](AGENTS.md) and [Factory IDA](docs/FACTORY_IDA_2026_10_29.md).
`scripts/check-ida-mcp.py` applies to the legacy bridge, not as a mandatory
prerequisite for an independently attested Factory session. Documentation and
test-workflow maintenance need no target/IDA preflight or native build.

## Documentation

- [Current handoff](docs/RE_HANDOFF.md)
- [Semantic method](docs/SEMANTIC_RECONSTRUCTION.md), [index](docs/SEMANTIC_INDEX.md) and [history](docs/SEMANTIC_HISTORY.md)
- [Aya root functions](docs/AYA_EVIDENCE.md)
- [Reimu root functions](docs/REIMU_EVIDENCE.md)
- [Local inputs and disposable outputs](docs/ARTIFACTS.md)
- [Architecture and TH08/TH105 differences](docs/ARCHITECTURE.md)
- [Reverse-engineering workflow](docs/RE_WORKFLOW.md)
- [Giant Fighter root playbook](docs/GIANT_ACTION_ROOT_PLAYBOOK.md)
- [Tool routing](docs/TOOLS.md)
- [IDA MCP attestation](docs/IDA_MCP.md)
- [VC8 matching](docs/BUILD_MATCHING.md)
- [Generated progress](docs/PROGRESS.md)
- [Agent rules](AGENTS.md)

Basic CI needs only Python 3.11+, Git and Bash, with no package installation:

```bash
python3 scripts/ci.py
```

It checks all tracked Python/JSON/TOML/shell syntax, staged/unstaged whitespace,
ledger consistency, the basic build graph and accidentally tracked private
artifacts. Nonignored untracked files are checked too. GitHub Actions passes
`--base COMMIT` to check whitespace throughout the PR/push commit range,
including commits behind its merge commit. A clean checkout needs no target or
private tools. Native comparison contracts, compilation, exact comparison and
tests remain task-specific commands.

Use `scripts/repo-python` for reconstruction and analysis Python commands. It
checks the exact CPython version in `.python-version`, all package versions in
`scripts/requirements-ci.txt`, and the importable decoder/emulator native APIs
before executing with that interpreter. Its default environment is `.venv`;
`TH105_PYTHON` can select another interpreter meeting the same locks.

Create the isolated environment with `uv`:

```bash
uv venv --python "$(cat .python-version)" .venv
uv pip install --python .venv/bin/python -r scripts/requirements-ci.txt
```

With the exact configured CPython already installed, `python3 -m venv .venv`
and `.venv/bin/python -m pip install -r scripts/requirements-ci.txt` are equivalent
setup steps. GitHub Actions reads the same Python version file but runs only
basic CI, without creating `.venv` or installing analysis dependencies.

Run `scripts/repo-python scripts/progress.py` when ledger inputs change.
Progress freshness and historical source pins are not part of basic CI.

The reconstruction loop is a focused VC8 build and whole-function exact
comparison. Allocation-failure/null-pointer coverage, broad execution matrices
and source/checkpoint snapshot tests are not routine acceptance requirements.
Optional analysis/probe tests can be run by filename with
`scripts/repo-python -m unittest discover -s tests -p 'test_NAME.py'`, or together
with `scripts/repo-python -m unittest discover -s tests`. They diagnose specific
questions and do not establish exactness.

## Pinned Boost reference headers

The native connect-menu comparison uses an unmodified Boost 1.40 header closure
as a compatible historical reference. On a network-enabled development machine:

```bash
scripts/repo-python scripts/upstream_boost.py --fetch
scripts/repo-python scripts/upstream_boost.py
```

The source lock pins immutable official commits and every original byte. Fetch
is explicit; native builds only verify and fail on missing/altered source.
Metadata-only CI does not download or require this SDK. The headers keep their
original Boost Software License 1.0. See
[reference identity and comparison evidence](docs/BOOST_REGEX_REFERENCE_2026_10_31.md).

The separate original narrow-instance library probe additionally requires
`scripts/repo-python scripts/upstream_boost.py --fetch --instances`; use
`--instances` without `--fetch` for offline verification. See
[library origin evidence](docs/BOOST_REGEX_LIBRARY_ORIGINS_2026_10_31.md).

## Isolated patched VC8 runtime reference

Some original-runtime provenance probes explicitly select Microsoft's KB 971090
archive set. This never changes the active compiler or default link libraries.
Use `scripts/repo-python scripts/upstream_vc8_runtime.py` to verify it;
`--fetch` explicitly downloads/extracts the official package without running
the installer. Optional extraction dependencies and pinned source hashes are
documented in [runtime provenance](docs/VC8_PATCHED_RUNTIME_ORIGINS_2026_10_31.md).

## License

Repository-authored code and documentation are provided under the MIT License.
This does not grant rights to the original game or its assets.
