# 東方緋想天 ～ Scarlet Weather Rhapsody

> [!NOTE]
> The [Windows x86 reconstruction preview](https://github.com/N0zoM1z0/th105/releases)
> uses data files from your own Japanese TH10.5 installation.
> [Play on Windows](#play-on-windows) covers both the preview release and source builds.

A function-by-function C++ reconstruction of the original Japanese **Touhou
10.5: Scarlet Weather Rhapsody** v1.06a executable, rebuilt with Visual C++
2005 SP1 (`14.00.50727.762`, whole-program `/GL` + `/LTCG`). A function counts
as exact only when its complete extent (code bytes, switch tables and every
relocation) compares byte-identical to the original.

<p align="center">
  <a href="https://www.youtube.com/watch?v=157QjBEtKts">
    <img src="https://i.ytimg.com/vi/157QjBEtKts/maxresdefault.jpg" width="640" alt="Watch the TH105 rebuild's final stage and Arcade matches on YouTube">
  </a>
</p>

[▶ Watch on YouTube](https://youtu.be/157QjBEtKts) · Sakuya Izayoi, Story final stage and ending · Patchouli Knowledge, first three Arcade matches · Normal · Player one invincibility practice launcher enabled

<p align="center">
  <img
    src="resources/title-screen.jpg"
    width="640"
    alt="Original Japanese TH10.5 1.06a title screen">
</p>

<p align="center">
  <img src="resources/progress.svg" alt="TH105 exact source reconstruction progress">
</p>

## Play on Windows

### Run the preview

Download the Windows x86 ZIP from
[Releases](https://github.com/N0zoM1z0/th105/releases) and extract it to a
writable folder, such as `C:\Games\th105-reconstruct`. Copy `th105a.dat` and
`th105b.dat` from your Japanese installation into that folder (on the same NTFS
volume, you can hard-link them instead). Each launcher below creates the
`profile\` and `Replay\` folders the game expects.

- Run **`Play TH105.cmd`** for normal gameplay with the original rules.
- Run **`Practice TH105.cmd`** to start via `th105-practice.exe`, which keeps
  player one's health from dropping. Hits, knockdowns, spirit loss and guard
  crushes still happen, and player two takes normal damage. Network modes keep
  the original rules. The launcher patches only the running process. Replays
  recorded this way stay in sync only when played back through the practice
  launcher, so use `Play TH105.cmd` for replays you want to share.
- Run **`Practice Final Stage.cmd`** for the same protection with Story starting
  at the chosen character's final stage. Play its replays back with it too.

Setup notes:

- **Patch data.** The game also mounts `th105c.dat` when it is present. Copy it
  if your Japanese installation has one. Fan translations use the same file
  name, and their text shows up garbled in this Japanese build, so leave those
  out. With only the 1.00 archives, the 1.06a code can crash in matches with
  Youmu, Tenshi and other fighters; the original executable does the same
  ([details](docs/NATIVE_RUNTIME.md#build-and-run)). If a translated archive is
  all you have, `python3 scripts/extract-patch-data.py SOURCE OUTPUT` copies only
  its fighter, effect and sound data, and the text stays Japanese.
- **Runtime.** The game needs the 32-bit `d3dx9_33.dll` from the
  [DirectX End-User Runtimes (June 2010)](https://www.microsoft.com/en-us/download/details.aspx?id=8109),
  like the original.
- **Replays.** They are saved under `Replay\replay\`. To choose the folder and
  file names yourself, copy `configex.ini` from your installation.
- **Updating.** Keep `config.dat`, `score.dat`, `profile\` and `Replay\`.

To verify the download, compare the ZIP's hash with `SHA256SUMS.txt`. You can
also check the executable with `.\th105-practice.exe --check`.

```powershell
Get-FileHash -Algorithm SHA256 .\th105-reconstruction-preview-windows-x86-*.zip
```

### Build from source

#### 1. Prepare the Japanese game

Install the Japanese full version and apply Twilight Frontier's
[official 1.06a update](https://tasofro.net/touhou105/download.html). The
commands below use `C:\Games\TH105-original` as the example path.

| File | Used for |
| --- | --- |
| `th105.exe` | Original Japanese 1.06a executable. The build verifies its SHA-256 and reads the icon, manifest and two compiled Direct3D effects from it. |
| `th105a.dat`, `th105b.dat` | Game resources and music for the playable build. |

#### 2. Set up the build environment

Build in an x86-64 Ubuntu 24.04 WSL 2 terminal and run the result directly on
Windows. Keep the clone inside the WSL filesystem. If WSL is new to your
machine, run `wsl --install -d Ubuntu-24.04` from an administrator PowerShell
([Microsoft WSL setup](https://learn.microsoft.com/en-us/windows/wsl/install)).

Install Git, 32-bit-capable Wine, LLVM's `dlltool` and the MinGW import
libraries, plus [uv](https://docs.astral.sh/uv/) for the pinned Python:

```bash
sudo dpkg --add-architecture i386
sudo apt update
sudo apt install git python3 wine wine32:i386 llvm-18 mingw-w64-i686-dev

mkdir -p ~/src
cd ~/src
git clone https://github.com/N0zoM1z0/th105.git
cd th105
uv venv --python "$(cat .python-version)" .venv
uv pip install --python .venv/bin/python -r scripts/requirements-ci.txt
```

Provide Visual C++ 2005 SP1 at the revision pinned in
[config/tools.lock.toml](config/tools.lock.toml), then the library sources the
game links. The build checks every file against its lock:

```bash
git clone https://github.com/bananapizzuh/msvc80-sp1.git .tools/msvc80-sp1
git -C .tools/msvc80-sp1 checkout --detach cd5f81de4228351ed9ed5b2dc8059d57da8f554a

git clone --depth 1 --branch v1.5.2 https://github.com/pnggroup/libpng .tools/upstream/libpng-1.5.2
git clone --depth 1 --branch v1.2.3 https://github.com/madler/zlib .tools/upstream/zlib-1.2.3
git clone --depth 1 --branch v1.2.5 https://github.com/madler/zlib .tools/upstream/zlib-1.2.5-headers
scripts/repo-python scripts/upstream_boost.py --fetch --instances
scripts/repo-python scripts/upstream_boost_sources.py --fetch
```

The static Ogg/Vorbis 1.0.1 libraries come from an archive of the Xiph SDK.
Extracting any one object downloads and checks the archive for the build:

```bash
scripts/repo-python scripts/fetch-xiph-sdk-object.py \
  --component ogg --object bitwise.obj --output build/xiph-probe.obj
```

Attach the shared Wine launcher using
[the one-time standalone Wine setup](docs/SHARED_TOOLS.md#wine-setup-for-a-standalone-build).

#### 3. Verify the target and build

```bash
original='/mnt/c/Games/TH105-original'
scripts/import-target.sh "$original/th105.exe"
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/probe-game-link.py
```

This builds `build/game-link/application/th105-game.exe` and its `.map`. The
[position-independence checks](docs/POSITION_INDEPENDENCE.md) relink the same
objects in reverse order at another base.

#### 4. Stage the executable and start the game

```bash
game='/mnt/c/Games/th105-reconstruct'
mkdir -p "$game"
cp -- "$original"/{th105a.dat,th105b.dat} "$game/"
cp -- build/game-link/application/th105-game.exe "$game/th105-reconstructed.exe"
cp -- "scripts/windows/Play TH105.cmd" "$game/"
```

Open the folder in Windows Explorer and run `Play TH105.cmd`. The optional
[practice launcher](scripts/windows/practice-launcher.cpp) pins one executable's
SHA-256 and addresses, so update it after rebuilding
([how](docs/RE_HANDOFF.md#windows-preview)).

To run the build
under Wine instead, with a fresh save folder each time:

```bash
scripts/repo-python scripts/run-game.py --base-only --data-dir /path/to/game-data
```

Omit `--base-only` to mount `th105c.dat` as well, and add `--reference` to run
the pinned original as a control. On WSL, keep the DATs on the Linux filesystem;
loading them from `/mnt/c` is slow.

## Exact target

Place your own legal copy at the ignored path `resources/th105.exe`. Original
executables, game data, analysis databases and downloaded tools are never
committed.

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

## Status

Live counts come from the ledgers; see [docs/PROGRESS.md](docs/PROGRESS.md).

- **Exact codegen:** `1,729 / 1,730` authored functions
  (`2,308,674 / 2,309,030` bytes) compare exact. The open one is the package
  opener at `0x0041BFA0`, two bytes off: the compiler picks EAX where the
  original has ECX ([notes](docs/PACKAGE_FILE_ENTRY_2026_10_19.md)).
- **Runtime parity:** five recorded battles played in the original and the
  rebuild matched on all 43,076 sampled frames. After the readability pass, a
  shorter check of the same battles matched on all 5,166
  ([frame traces](docs/POSITION_INDEPENDENCE.md#frame-level-replay-check),
  [latest check](docs/SEMANTIC_FOLLOW_UP.md#replay-coverage)).
- **Position independence:** a build linked in reverse order at `0x10000000`
  passes the same audit and matches the original on 43,084 sampled frames.
- **Played on Windows:** Sakuya's Story final stage through the ending and eight
  Arcade matches as Patchouli, on Normal, with the practice launcher and
  [extracted patch data](scripts/extract-patch-data.py)
  ([video](https://youtu.be/157QjBEtKts)).
- **Modes tried under Wine:** Story through the ending, Arcade, VS Com,
  Practice, replays, profiles and decks, and network play and spectating
  against both the rebuild and the original
  ([native runtime](docs/NATIVE_RUNTIME.md#verified-behavior)).

### Tracking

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

- [Documentation index](docs/README.md): every current guide, and how to read the
  dated evidence notes
- [Current handoff](docs/RE_HANDOFF.md)
- [Semantic method](docs/SEMANTIC_RECONSTRUCTION.md), [index](docs/SEMANTIC_INDEX.md) and [history](docs/SEMANTIC_HISTORY.md)
- [Aya root functions](docs/AYA_EVIDENCE.md)
- [Reimu root functions](docs/REIMU_EVIDENCE.md)
- [Native runtime](docs/NATIVE_RUNTIME.md) and [position independence](docs/POSITION_INDEPENDENCE.md)
- [Character action ids](docs/ACTION_IDS.md)
- [Local inputs and disposable outputs](docs/ARTIFACTS.md)
- [Architecture and TH08/TH105 differences](docs/ARCHITECTURE.md)
- [Reverse-engineering workflow](docs/RE_WORKFLOW.md)
- [Giant Fighter root playbook](docs/GIANT_ACTION_ROOT_PLAYBOOK.md)
- [Tool routing](docs/TOOLS.md) and [shared tools](docs/SHARED_TOOLS.md)
- [IDA MCP attestation](docs/IDA_MCP.md)
- [VC8 matching](docs/BUILD_MATCHING.md)
- [Generated progress](docs/PROGRESS.md)
- [Agent rules](AGENTS.md)

## Development checks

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

## Contribute

This reconstruction was built with AI coding agents. Contributions and feedback
are welcome:

- **Testing and bug reports.** Try different characters, decks, weather, Story
  routes, replays and network play.
  [Report bugs](https://github.com/N0zoM1z0/th105/issues/new) with your release
  or commit, OS, reproduction steps, and expected versus actual behavior
  (replays or screenshots help). Fullscreen, gamepads and Japanese text input
  have had the least testing.
- **Semantics and readable code.** Improve remaining names, types and comments
  while keeping the affected exact units green.
- **Exact frontier.** Close the two-byte difference at `0x0041BFA0`.

## Credits

### Original game

**黄昏フロンティア (Twilight Frontier / Tasofro)** and **ZUN / 上海アリス幻樂団
(Team Shanghai Alice)** created *Scarlet Weather Rhapsody*. The original game's
code, characters, art, audio and data belong to their respective creators
([Twilight Frontier's TH10.5 page](https://tasofro.net/touhou105/) ·
[Team Shanghai Alice](https://www16.big.or.jp/~zun/)).

### Reconstruction and references

- **N0zoM1z0** maintains the reconstruction. AI coding agents assisted with
  source recovery, tooling and verification
  ([repository history](https://github.com/N0zoM1z0/th105/commits/main/)).
- **nmlgc and the ReC98 contributors** provided the position-independence
  definition used here. **TH08** supplied the semantic and readability standard,
  and **TH075** and **TH10** the layout of this page
  ([ReC98](https://github.com/nmlgc/ReC98) ·
  [TH08](https://github.com/N0zoM1z0/th08) ·
  [TH075](https://github.com/N0zoM1z0/th075) ·
  [TH10](https://github.com/N0zoM1z0/th10)).

### Libraries and toolchain

- The game links **libpng**, **zlib**, **Ogg Vorbis** and **Boost.Regex**, each
  under its own license.
- **Microsoft** provided Visual C++ 2005 SP1 and the Platform SDK. Thanks to
  **bananapizzuh** for preserving the
  [pinned toolchain](https://github.com/bananapizzuh/msvc80-sp1).
- **[Wine](https://www.winehq.org/)** runs the compiler, linker and replay checks
  on Linux. **[Touhou Reconstruction Factory](https://github.com/N0zoM1z0/touhou-reconstruction-factory)**
  supplies the shared runtime launcher ([SHARED_TOOLS.md](docs/SHARED_TOOLS.md)).
- **IDA Pro**, **[Ghidra](https://github.com/NationalSecurityAgency/ghidra)**,
  **[Capstone](https://www.capstone-engine.org/)** and
  **[Python](https://www.python.org/)** support the analysis and comparison tools.

## License

Repository-authored code and documentation are provided under the MIT License.
This does not grant rights to the original game or its assets.
