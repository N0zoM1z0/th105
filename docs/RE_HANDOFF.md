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

Keep the detached worktrees, analyzer projects and both local Wine prefixes. See
[ARTIFACTS.md](ARTIFACTS.md) for nontrivial replay inputs.

## Recent verified checkpoints

- `0x0053CEA0`, Youmu object update: **25,944/25,944 + full 26,576-byte
  switch payload**. Two case-901 fade shapes fix the order of the label's
  references, which decides which fades the final-flow merges pair. See
  [the Youmu note](YOUMU_OBJECT_UPDATE_2026_10_25.md#exact-match-2026-12-03)
  and the playbook section on label reference order.
- `0x00412B10`, UDP owner constructor: **357/357 + 13-state cleanup EH**.
  The real endpoint vector, COFF token-deque destructor and `/Ob0` CIL
  `_Tree::_Tidy` members recover the four native cleanup receivers. The
  destructor `0x00412CC0` remains nonexact. See
  [the UDP lifetime note](NETWORK_UDP_PACKET_POOL_2026_10_16.md).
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

## Current focus: the four character action roots

Youmu `0x0053CEA0` is now exact (see recent checkpoints). Alice `0x004FCAB0`,
Reimu `0x00496540` and Udonge `0x005D46C0` remain, each with one known
late-pass cause:

- **Alice:** the 827/900 fold is fixed. Only the 849 phases 1..3/19..20
  `ecx`/`edx` swap remains. A gdb veto of the `Enterloads` undo of the
  constant-150 candidate makes the whole function exact. The original needs
  150 live across 849's switch exit without any emitted code; that construct
  is still unknown.
- **Reimu:** the residual is all in action 817: `mov edi, 1`, the footer
  position from `FgCodeMotion`, and a case 0 / 848 retire-host swap.
- **Udonge:** one `FgTryHeadMerge` decision in case 802.

See the per-root notes and
[the giant-root playbook](GIANT_ACTION_ROOT_PLAYBOOK.md).

Udonge is closest. With only the case-802 `FgTryHeadMerge` decision suppressed
in c2, the current source reproduces the complete 43,537-byte payload. The
next step is to find the source property that makes the original decline that
merge. [The Udonge note](UDONGE_OBJECT_UPDATE_2026_10_28.md#one-head-merge-decision-separates-the-source-from-the-target-2026-12-03)
lists the gate analysis and the rewrites already ruled out. Use an
exact-operand diff rather than `casediff` hunk counts: `casediff` hides
tail-merge host differences.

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
