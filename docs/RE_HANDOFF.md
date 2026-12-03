# TH10.5 reconstruction handoff

The target is the original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The 100% exact goal is still open. Use the canonical ledgers rather than
counts or build results quoted in older research notes:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

Read [AGENTS.md](../AGENTS.md) and [the matching contract](BUILD_MATCHING.md).
Work on one function at a time, run VC8 and analyzers serially, and replay
only the affected functions and their accepted consumers. A full match must
cover the owned code, dispatch data, cleanup/EH and relocations where
applicable. Commit exact checkpoints as `gpt-6.2-sol: <summary>`.

Preserve the pre-existing changes in `src/characters/SuikaControlMode.cpp`
and `.hpp`. They were not staged in the current checkpoints. Keep
`build/suika-control-work/`, `build/suika-control-current.json`, the detached
worktrees, analyzer projects and both local Wine prefixes. See
[ARTIFACTS.md](ARTIFACTS.md) for nontrivial replay inputs.

## Recent verified checkpoints

- `0x0046BF80`, general hit resolver: **1,579/1,579**. The unboosted surface
  branch's explicit exit keeps the common assignment at `0x0046C18D`.
  Caller `0x0046DA10` replays **285/285**. See
  [the resolver note](GENERAL_HIT_RESOLVER_2026_10_27.md) and
  `build/general-hit-work/action-decided-formal.json`.
- `0x00415AB0` and `0x00415B90`, UDP acceptance and rejection:
  **223/223 + 95 cleanup bytes** and **122/122 + 79 cleanup bytes**.
  Both are witnessed through the real receive switch in
  `exact-first-network-rejection`; the receive loop itself is nonexact.
  The shared lock destructor at `0x00401870` also replays **13/13**.
  See [acceptance](NETWORK_UDP_ACCEPT_2026_10_16.md) and
  [rejection](NETWORK_REJECTION_FULL_EH_2026_11_01.md).
- `0x004084F0`, graphics worker: **401/401 + 126 handler/EH bytes**,
  including the typed catch continuation. See
  [the graphics worker note](APPLICATION_GRAPHICS_WORKER_2026_10_16.md).
- `0x0046FF30`, battle-info update: **2,005/2,005**. The real fighter pointer
  identity recovers the deque head/count loads. Older handoff text calling
  this update nonexact described a superseded control. See
  [the HUD update note](BATTLE_INFO_RECORD_UPDATE_SOURCE_2026_11_04.md).

## Recommended next target: UDP owner constructor `0x00412B10`

The configured `exact-first-network-udp-lifetime` comparison currently
stops at cleanup funclet 6. A bounded, unselected VC8 trial recovers the
receiver in all four differing cleanup actions: EAX for the two tree
lifetimes, ESI for the actual endpoint vector at `+0x14C`, and ECX for the
pending-token deque. The source and complete disassembly are in
`build/udp-ctor-work/`, under `address-deque-tidy-ob0`.

The next step is a strict comparison of the 357-byte body, all 13 cleanup
states, FuncInfo and handler. Confirm the actual `_Buynode` edges to
`0x00413E80` and the primary vtable ownership before promotion. The trial's
register agreement is not a full comparison. Recheck the accepted packet
manager ctor/dtor and deleting-wrapper witness if the provider graph changes.
See [the UDP lifetime note](NETWORK_UDP_PACKET_POOL_2026_10_16.md).

## Other retained frontiers

- **Scenario interpreter `0x00458440`:** unselected. The real graph recovers
  frame `0x288` but saves `_this$GSCopy$` at `ESP+0x30` instead of `+0x40`.
  Work on stack packing and actual lifetimes before the final switch-payload
  replay. [The interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md)
  has the current commands and dependencies. Do not purge its prebuilt
  provider files in `build/match-units/` indiscriminately.
- **UDP endpoint list `0x00415C10`:** separate real VC8 member `push_back`
  restores the append call but does not recover the native owner/packet
  transport and both vector call ABIs. Its 315-byte trial has the wrong
  return cleanup. [The receive helper note](NETWORK_UDP_RECEIVE_HELPERS_2026_10_30.md)
  links the bounded trials.
- **CSV parse `0x0040F200`:** selective checked `end()` calls are now known,
  but caller-private EDI/RET0 and the default branch's inlined boundary
  remain unresolved. [The CSV note](CSV_FILE_LOADING_2026_10_29.md) records
  which controls changed the frame or switch layout.
- **Design loader `0x0040B000`:** the latest selected 2,644-byte body remains
  below the 2,666-byte target. Both cleanup actions match; the GS frame,
  receiver allocation and list tail still differ. See
  [the design loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).
- **BGM stream start `0x00402A00`:** the separate-volume control recovers
  call scheduling but not the aligned frame, gain slot or first resource
  check. The `align-separate-volume-public-handoff` context is retained.
  See [the playback note](BGM_PLAYBACK_WORKER_2026_10_31.md#stream-start-calls-directsound-directly).
