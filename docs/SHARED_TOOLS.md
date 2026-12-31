# Shared Factory tools

Ghidra, JDK and the Wine executable are provided by the common Factory
installation. This repository's compiler and Ghidra frontends use that runtime.
The local launcher works without Factory MCP or a network connection:

```bash
./scripts/shared_runtime.py --describe ghidra
./scripts/shared_runtime.py java -- -version
./scripts/shared_runtime.py --describe wine
./scripts/shared_runtime.py wine -- cmd /c ver
./scripts/shared_runtime.py winepath -- -w "$PWD/build/probe.obj"
```

Use the existing repository Ghidra script for its target checks and project
lock. Direct headless arguments can also be passed with
`./scripts/shared_runtime.py ghidra -- ...`. Keep the original locked tool
version; moving the installation does not authorize changing tool hashes.

The ignored `.tools/shared-runtimes.json` chooses the installed versions,
repository-owned Wine prefix and architecture. `.tools/ghidra`, `.tools/jdk`
and `.tools/factory-runtime.py` are local selectors. Factory's provisioner
refreshes them if its checkout moves. Do not copy a complete installation into
this repository or borrow another game's prefix/project. Consult Factory
`docs/shared-runtimes.md` for provisioning and sandbox mounts.

Java home, temporary files, settings and caches stay below this repository's
`.analysis/factory-runtime/ghidra`. The existing analyzer project, compiler
profile, target and exactness evidence stay here too. Wine's normal prefix is
selected from this repository's configuration, independently of an ambient
`WINEPREFIX`. An explicit local probe prefix can be selected with
`./scripts/shared_runtime.py --prefix .analysis/probe-prefix wine -- ...`.
External prefixes must be the exact legacy path configured for this game.
Do not use the operator's global Wine prefix. Factory rejects prefixes already
owned by another repository and serializes Wine launches within this game.
Use existing headless/Xvfb compiler wrappers where required. Historical
verifier recipes naming system Wine retain the same shared binary and their
recorded game-specific prefix/profile.

Read-only source access to other registered games remains available through
Factory for cross-reference. Shared tools do not grant writes to their mutable
state. Ordinary analysis and source browsing do not require a full replay.

## Wine setup for a standalone build

On a fresh TH105 clone, install 32-bit-capable Wine and Python 3 as shown
in [Play on Windows](../README.md#play-on-windows). The following commands
attach the public Factory launcher and select TH105's dedicated Wine prefix.
Run them once from the TH105 checkout. If your checkout is already provisioned,
use its existing runtime configuration.

```bash
(
  set -eu
  test ! -e .tools/shared-runtimes.json
  factory="$PWD/../touhou-reconstruction-factory"
  if [ ! -d "$factory/.git" ]; then
    git clone https://github.com/N0zoM1z0/touhou-reconstruction-factory.git "$factory"
    git -C "$factory" checkout --detach 1a060dbd8de80b8afb0818615c0627dc019ae471
  fi

  wine_bin="$factory/.factory/shared-tools/wine/bin"
  mkdir -p "$wine_bin"
  for tool in wine winepath wineserver; do
    test -x "/usr/bin/$tool"
    if [ ! -x "$wine_bin/$tool" ]; then
      ln -s "/usr/bin/$tool" "$wine_bin/$tool"
    fi
  done
  ln -s "$(realpath "$factory/runtime/run.py")" .tools/factory-runtime.py

  printf '{"schema_version":1,"repository_id":"th105","owner_token":"%s","wine_prefix":".tools/wine-msvc8","wine_arch":"win32"}\n' \
    "$(cat /proc/sys/kernel/random/uuid)" > .tools/shared-runtimes.json
  python3 -B scripts/shared_runtime.py --describe wine
)
```

This setup supports the game build and exact replay. For headless Ghidra
queries, provision the locked Ghidra and JDK installations through Factory
([Factory provisioning](https://github.com/N0zoM1z0/touhou-reconstruction-factory/blob/main/docs/shared-runtimes.md)).
