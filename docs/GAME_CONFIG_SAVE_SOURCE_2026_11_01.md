# GameConfig save at 0x00427390

Share one `length` local between the profile-path and recent-entry loops.
This restores the last two bytes: the final checked deque bound loads the
head at `[ESI+0x54]` and adds the size at `[ESI+0x58]`, not the other way
around. Both loops still assign `length` before serializing it. The SDK
container code is unchanged.

The original Japanese 1.06a body matches all 877 bytes through the `RET` at
`0x004276FC`. Its canonical SHA-256 is
`ad633c071c15bf198ec6c453d794d3f513e30d8aa7ceae7d3d95d522e6ee0880`.
The separate 35-byte GS/cleanup section at `0x006B7A30` and 44-byte
unwind/FuncInfo section at `0x006DDB80` also match.

## Ownership and ordinary source

Fresh canonical callers close_config_menu 43CDD0/48 and
shutdown_scene_resources 43D670/264 both pass in full. Their tail jumps at
43CDFB and 43D773 respectively reach 427390. The scoped origin rule checks the
complete body hash and these exact incoming edges, not a name or prefix.

src/config/GameConfigSave.cpp uses actual std::string[2], std::deque<std::string>
and the existing polymorphic CFileWriter. Compile-time layout checks establish
string size 1C, deque size 14, complete view size 74 and offsets 48/64.
The actual version getter 43AA40 returns 6A. The serializer writes version,
two profile paths capped at 260 bytes, timeouts and four ushort values, at most
ten recent strings capped at 1024 bytes, then the observed flags, mode, default
game type and volume fields. The writer retains actual CreateFileA/WriteFile/
CloseHandle behavior. No builds execute configuration file I/O.

The native prologue has a real security cookie and EH handler. The selected
vc8-sp1-probe-o2 unit therefore enables GS. The November 8
[writer identity check](FILE_WRITER_GLOBAL_IDENTITY_2026_11_08.md) now compares
the complete 35-byte cleanup/handler section at 6B7A30 and 44-byte unwind/FuncInfo
section at 6DDB80, including every relocation. The global CFileWriter type,
complete four-slot vtable and all six RTTI records also compare equal.
The config.dat literal binding remains 6C0F5C.

## Compiler evidence and replay

The prior 877-byte build differed only at offsets `+579` and `+582`. A
read-only VC8 SP1 trace shows `FactCanonSort` reorders the third deque bound
in both builds. The difference is later: at code generation the shared-local
build loads the head into the temporary and leaves size as the memory operand;
the separate-local build does the reverse. Binding the entry or payload to a
local and switching to the const deque overload did not fix it. The global
GameConfig constructor's string and EH layout are separate from this serializer.

```sh
scripts/repo-python scripts/build.py --unit exact-first-game-config-save --compare --json
scripts/repo-python scripts/build.py --unit cross-v106a-config-close --compare --json
scripts/repo-python scripts/build.py --unit exact-first-scene-resource-shutdown --compare --json
```

`build/config-save-bounds-work/` contains `sol236-formal.json`, the EH replay
in `sol236-eh.{py,json}`, the traced phase dumps, and `sol235-record-loop.txt`
for the source controls.
