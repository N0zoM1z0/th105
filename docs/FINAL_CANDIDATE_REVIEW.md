# Final 1.06a candidate review

These decisions closed the last provisional candidates; none remains in review.

Use `scripts/repo-python scripts/audit-candidate-boundaries.py --review` for
reachability triage. The reported gaps in switch owners and the apparent
fall-through after nonreturning calls need manual checks against the pinned PE.

## Archive and scalar entry points

- `0x0040CF30` is the public cdecl archive loader entry called three times
  by the exact `WinMain`. Its two instructions load the path into ECX and
  tail-jump to the private implementation at `0x0041BA70`. The selected
  source already provides that public interface. The CSV link compares the
  complete nine-byte entry and the complete 629-byte implementation; the
  latter already had authored credit. The original TU split is unknown.
- `0x00406330` is an aligned float absolute-value adapter used by the game
  action roots. Under the same strict-noexcept VC8 profile, taking the
  addresses of the unmodified SDK `abs(float)` and `fabsf` yields 35 and
  27 bytes with no aligned frame. A live 64-byte-aligned input copy consumed
  by `fabsf` reproduces the complete 46-byte adapter and the `_fabs` call,
  including both x87 float round trips. The source is a separate unit so the
  accepted angle lookups and their bootstrap context are not changed.
  Replay `exact-first-absolute-scalar-float` for this leaf.

## Font string subscript

The `gpt-web-text-font-color-linked` image directly emits the pinned VC8
`std::string::at(size_t)` for the color parser. Its 33-byte private entry
matches `0x00412920` after rebinding the actual `MSVCP80.dll` `_String_base::_Xran`
import to `0x00665B33`. The six direct calls in the CIL parser have the same
inter-call spacing as the six native sites. The body implements only SDK
range checking and SSO selection. The file-local COFF wrapper can still
serve as a compilation witness without treating the accessor as authored
markup logic. The markup parser `0x00411FA0` is exact in
`exact-first-text-font-renderer`.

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

The Windows traits constructor at `0x006B3790` also identifies the checked
`std::map` subscripts at `0x006B2380` (int to string, 302 bytes) and `0x006B24B0`
(string to unsigned long, 255). The same unmodified Boost instance source
needs the `boost-regex-checked-set-builders` unit's `/EHs` profile here;
the release `/EHsc` object differs. Both full bodies match with relocations.
The unwind sections match separately at `0x006BD070`/`0x006E3464` (43 and
52 bytes) and `0x006BD0A0`/`0x006E3498` (35 and 44 bytes). Each map's pair
cleanup is bound to its own specialization, not the neighboring map's
pair destructor.

## Game and SDK lifetimes

- The exact DirectInput shutdown at `0x0040D3F0` calls checked VC8 `vector<void
  *>::clear` at `0x0040DC40` and `vector<int>::clear` at `0x0040DD60`. Their
  corresponding bodies in the shutdown link use the stock SDK emitters but
  do not have the same inline choices as these native helpers. The 58-byte
  device clear outsources the range erase to `0x0040DDC0` (99 bytes); its
  checked iterator ownership and returned iterator match the SDK operation.
  The 87-byte int clear inlines the erase, including `_memmove_s` and the
  end-pointer update. The same clears appear in the global input initializer.
- `0x004251A0` is the checked int vector's `push_back`: incoming int reference,
  capacity test, one-element fill or checked `insert` fallback. The exact
  `CSelectScenario` and `CMenuResult` constructors both call it. Their
  `SelectIntVector16::append` symbol records a typed view of that SDK method.
- `0x0042A140` and `0x004378E0` are five-byte `E9` aliases of exact destructors
  `0x00439FC0` and `0x00437280`. They are entered from cleanup actions reached
  through `CMenuReplay` constructor/destructor and `CScenarioData`
  constructor/destructor unwind maps. The actions already compute the
  appropriate member receiver from the saved frame; the aliases add no work.
- `0x0042A530` destroys a single fixed-slot element in two VC8 copy cleanup
  loops. The body destroys the deque at `+0x3C` and runs the VC8 reverse
  destructor iterator on the two contiguous `0x14`-byte deques at `+0x08`.
- `0x00427700` is the 248-byte authored `GameConfig` constructor, called by
  `0x006BEC10` on `g_game_config` (`0x006FC598`). It sets `Profile1P.dat` and
  `Profile2P.dat`, the default port/address and initial menu/audio values.
  VC8's anonymous-struct extension explains the two views of the same
  storage: one anonymous union member holds two named strings and the other
  holds a two-element string array. VC8 constructs both views. The registered
  atexit thunk at `0x006BF0E0` passes the same object to `0x0043DC70`, which
  destroys the deque, the string array, and the individual strings in reverse
  order. A plain `std::string[2]` emits 221 bytes and two unwind states; a
  union with a directly named nontrivial array is rejected by VC8 (C2621).
  The two anonymous struct views compile and give the target's four states.

  `scripts/repo-python scripts/build.py --unit exact-first-game-config-defaults --compare --json`
  verifies all 248 callable bytes. `scripts/repo-python scripts/audit-game-config-constructor-eh.py`
  verifies the four funclets and handler (76 bytes at `0x006B7A60`) and the
  unwind map and FuncInfo (68 bytes at `0x006DDBAC`) from the same COFF object.
  The SP1 CIL control reorders a state store before the second string's
  initialization. The generated member-only destructor remains excluded.
- The DirectInput global initializer at `0x006BE800` calls `0x0040D200`,
  then registers `0x006BEE80` with `_atexit`; that thunk jumps to `0x0040D2A0`.
  Both routines are specialized to the singleton at `0x00702A28`. VC8's
  empty `vector` constructor only calls `_Buy(0)`; after that initialization,
  the native constructor explicitly zeros the interface/keyboard/mouse
  pointers and calls the three `clear` members. The destructor calls the
  exact game shutdown before releasing the vectors in reverse order. Both
  therefore have authored work beyond the implicit members. Recover the
  148- and 182-byte bodies have `/GS` handlers at `0x006BDE79` and `0x006BD777`
  and unwind maps at `0x006E4474` and `0x006E3D14`. Both now match with full
  EH; see [the lifetime comparison](DIRECT_INPUT_SHUTDOWN_SOURCE_2026_10_31.md#both-global-backend-lifetimes-are-exact).

## UDP tree cleanup

In `exact-first-network-udp-lifetime`, the 357-byte constructor and 333-byte
owner destructor still compare exactly. Their cleanup uses two checked tree
specializations: the peer multimap at receiver offset `+0xFC` and the pending
map at `+0x15C`. Unwind actions at `0x006BE1F5`, `0x006BE23A` and `0x006BE5F5`
compute those receivers in EAX before jumping to the five-byte SDK destructor
aliases `0x00412CA0` and `0x00412CB0`. The actions are named by the owner
unwind maps at `0x006E4940` and `0x006E4DB0`.

These aliases jump to the `_Tidy` methods at `0x00413990` and `0x00413A50`.
Each 56-byte body erases a full range and frees the sentinel; its outgoing
call identifies its 199-byte range-erase instance at `0x00413B10` or
`0x00413D20`. The range bodies differ only in REL32 fields and each contains
five skipped alignment bytes between the normal paths. Their two
single-iterator erase targets are already identified separately.

## UDP checked-access and GUID leaves

The original wrappers kept the matching parents intact but did not establish
which SDK operation VC8 had outlined. Three separate `exact-first-network-rejection`
CIL trials now call the SDK functions directly and recover their full native
bodies. The selected source is unchanged:

- `0x004161E0`: call `endpoints_14c.clear()` from the actual connection-start
  member and instantiate the stock `vector<NetworkReceiveAddress16>::clear`
  out of line. C2 passes the vector in ESI. All 52 bytes agree after two
  invalid-parameter calls and the typed range-erase call are rebound.
- `0x00413740`: call the stock mutable `vector<NetworkReceivePeer20>::operator[]`
  at the previously outlined request sites and retain the inline const
  subscripts in the scan. The emitted member matches all 33 bytes, with
  ESI receiver, EDI index and the invalid-parameter call. The trial uses
  seven out-of-line calls rather than the target's eight; keep the selected
  exact request body instead of adopting the trial.
- `0x004152A0`: trace the key from `get_connect_key` at `0x0043ABA0` through
  the two connect-menu sites and UDP initializer. Its constant at `0x006C161C`
  is the Windows memory representation of the RFC 4122 version-4 GUID
  `5ff7108f-cebf-45a6-91b7-74dc28fd7d96`, not an arbitrary 16-byte buffer.
  Directly calling `IsEqualGUID` from the pinned `Guiddef.h`, outlined in
  the CIL trial, emits all 148 native bytes. Both request calls remain at
  offsets `+0x6F` and `+0x7D`. The spelling using `InlineIsEqualGUID` would
  emit four comparisons instead of the observed expanded `memcmp`.

## Package vector and map

The archive-store link separates the native `vector<string>` operations
from game archive policy. Rebuild `gpt-web-package-archive-store`, then run
`scripts/check-package-vector-insert.py` for the parent insertion and its
EH. In that image the private `_Ufill` (`0x0041C600`, 46 bytes), `fill`
(`0x0041D3B0`, 38), `_Unchecked_move_backward` (`0x0041D3E0`, 81), and
`_Move_backward_opt` (`0x0041D720`, 132) match with their relative calls
and cookie reference rebound. The 109-byte string range erase at
`0x0041C590` takes its iterator arguments from the vector's `clear`. It
calls the forward assignment loop at `0x0041D4A0` (76 bytes), destroys
trailing strings, and updates the vector end.

The checked map range erase at `0x0041CC40` clears the tree on a complete
range or iterates the single-node erase. Its 199-byte span includes the
five skipped bytes `EB 03 8D 49 00` at `0x0041CCBB`. The 140-byte value-node
`_Buynode` at `0x0041CDB0` ends at the catch's rethrow, not at its ordinary
`RET 16`: the handler at `0x006BD871` references FuncInfo `0x006E3E64`, whose
catch record explicitly points to `0x0041CE27`. Both node builders pass one
node to the 81-byte allocator `0x0041D440`. It guards `count * 0x28`, and
both the vptr locator and catchable-type record on the overflow path name
`std::bad_alloc`. The linked `_Buynode` control still folds away that shared
allocator call; its caller's exact match identifies the SDK edge but does
not make the builder exact.
