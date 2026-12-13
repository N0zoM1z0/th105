# Remaining 1.06a candidate review

Use `scripts/repo-python scripts/audit-candidate-boundaries.py --review` for
reachability triage. The reported gaps in switch owners and the apparent
fall-through after nonreturning calls need manual checks against the pinned PE.

## Short library entries

- `0x0067CB50` is Xiph `_host_is_big_endian`, not a game stub. The official
  Vorbis Win32 SDK 1.0.1 `vorbisfile.obj` has the same three-byte `xor eax,eax;
  ret` body before alignment. More importantly, the `_ov_read` COMDAT has a
  REL32 relocation to that file-local symbol at `+0xA`; the corresponding
  target call at `0x0067C7F9` lands here. Extract with `scripts/fetch-xiph-sdk-object.py
  --component vorbisfile --object vorbisfile.obj --output build/review-vorbisfile.obj`,
  then compare `0x0067CB50` with `scripts/compare-function.py --symbol-base
  _host_is_big_endian` and the extracted object.
- `0x0069EE70` is the default VC8 `_matherr`. Both pinned `libcmt.lib` releases
  (SP1 and KB971090) contain `../build/intel/mt_obj/matherr.obj` with a
  relocation-free `__matherr` body `33 c0 c3`. The same three bytes appear at
  the Xiph entry, so identity relies on the calls from `__umatherr` and
  `__87except` and the fallback pointer in `__libm_error_support`.
- Unmodified Boost 1.40 `regex.cpp` reproduces `get_mem_block` at `0x006B4BC0`
  (10 bytes), `put_mem_block` at `0x006B4BD0` (12), `raise_runtime_error` at
  `0x006B5460` (6), and `regex_error::raise` at `0x006B55B0` (6). The first two
  bind the same loader-zero cache at `0x006FDEE4` as the atexit cleanup
  `0x006BF310`; the last two end at a direct call to the appropriate
  nonreturning `boost::throw_exception` specialization, followed by `INT3`.
  Replay with `scripts/repo-python scripts/build.py --unit boost-regex-source-core
  --compare --json` (12 exact library comparisons).

## Boost restart and parser instances

`scripts/repo-python scripts/build.py --unit boost-regex-release-library-origin
--compare --json` passes the complete stock Boost 1.40 instance unit. The
newly reviewed entries are:

- `0x006A0B10`: three-byte `find_restart_lit`. Both narrow Boost iterator
  variants emit the same stub. The target's restart table at `0x006D6138`
  uses this address in both literal-restart slots; the source table uses
  `find_restart_lit` in both slots as well.
- `0x006A0E60` (`get_restart_type`), `0x006A90C0` (`parse_options`) and
  `0x006B2760` (`parse_basic`): the original callable sizes stand at 73,
  194 and 328 bytes. Full COMDATs are 122, 268 and 392 bytes, respectively.
  `parse_options` owns two identical selector maps, each with its own jump
  table; neither can be skipped. `parse_basic` has five relocated tail jumps.
- `0x006A94F0` (`raise_error`): the original 132-byte candidate stopped at
  the call to `raise_runtime_error`. The stock COFF object also emits the
  cleanup and `/GS` epilogue after that call, as does the target through
  `0x006A95CC` inclusive (221 bytes total). Using the same release object,
  replay of the unwind-action/handler section at `0x006BCC10` (56 bytes) and
  the unwind-map/FuncInfo section at `0x006E2FB4` (60 bytes) also matches.
  The two unwind actions call the string destructor and the folded
  `std::runtime_error` destructor at `0x006A4B30`.
