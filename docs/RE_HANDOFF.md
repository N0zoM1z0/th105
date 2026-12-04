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

- `0x00419FF0`, BMP loader: **2,230/2,230 callable, 2,277/2,277 payload
  and 88/88 EH bytes**. Four-entry palette groups recover the final spill
  order in the narrow reader LTCG input. The 21 compared alignment bytes
  are excluded from authored progress. See [the BMP note](CBITMAP_BMP_EH_2026_10_19.md).
- `0x005AC680`, Suika control mode: **3,292/3,292 callable and 3,568/3,568
  payload bytes**, including both switch tables and external tails. Publishing
  motion and returning in each branch keeps the shared tail after the edge
  conversion. See [the Suika note](SUIKA_CONTROL_MODE_2026_10_24.md).
- `0x00461B70`, Fighter PAT and palette loader: **3,885/3,885 + 215 EH bytes**.
  Both post-append deque decrements now use the native head-offset lifetime.
  The exact caller and placement-copy provider also replay unchanged. See
  [the PAT note](FIGHTER_PAT_RESOURCE_LOADING_2026_10_26.md#exact-match).
- `0x0043E2E0`, scene resource bootstrap: **3,722/3,722 + 158 EH bytes**.
  The same-TU out-of-line deque instantiation recovers the native stack slots
  without LTCG. Both deque providers revalidate in the same object. See
  [the bootstrap note](SCENE_RESOURCE_BOOTSTRAP_2026_10_26.md#exact-match).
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

## Character object action roots

Reimu `0x00496540` is now exact: **46,138/46,138 callable and
47,008/47,008 payload bytes**, including the remote chunk and all 22 jump
tables. Deferring the shared color fade closes action 817. A transitional
compiler barrier in the inline retire helper preserves 811's branch to
801's tail at `0x00496C0C`. See
[the Reimu note](REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md#complete-match-801-and-811-share-a-retire-tail).

Youmu `0x0053CEA0`, Alice `0x004FCAB0` and Udonge `0x005D46C0` are also
exact. The original source forms for the Alice 849 join and Udonge 802
barrier remain open; see the [giant-root playbook](GIANT_ACTION_ROOT_PLAYBOOK.md).

## Next large functions

- **Scenario interpreter `0x00458440`:** unselected. All 77 bytes of the
  command 1 append and marker searches match, with 21 of 23 destinations
  exact. The first difference is the saved head at `0x00458662`. The second
  synchronized pop matches both cursor checks; VC8's zero register makes the
  mutation four bytes short even with the real VC8 `pop_front()`. See
  [the interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md).
- **Profile deck editor constructor `0x0044AAC0`:** a later design-slot alias
  restores both loop allocations and the deque load order in the complete
  2,136-byte callable, leaving ten byte differences in the initial binding
  calls. The alias trial is unselected; both it and the current source replay
  all 380 cleanup/EH bytes. See [the constructor note](PROFILE_DECK_CONSTRUCTOR_2026_10_29.md#late-design-slot-addressing-changes-the-earlier-register-choices).
- **UDP endpoint list `0x00415C10`:** separate real VC8 member `push_back`
  restores the append call but does not recover the native owner/packet
  transport and both vector call ABIs. Its 315-byte trial has the wrong
  return cleanup. [The receive helper note](NETWORK_UDP_RECEIVE_HELPERS_2026_10_30.md)
  links the bounded trials.
- **CSV parse `0x0040F200`:** selective checked `end()` calls are now known,
  but caller-private EDI/RET0 and the default branch's inlined boundary
  remain unresolved. [The CSV note](CSV_FILE_LOADING_2026_10_29.md) records
  which controls changed the frame or switch layout.
- **Design loader `0x0040B000`:** the actual rectangle fill constructor
  `0x0040C610` is now **180/180 + 115 EH bytes** and classified as VC8 STL.
  The selected link also reproduces three map helpers at `0x0040C160`,
  `0x0040C820` and `0x0040CB70`. The loader remains nonexact at 2,653/2,666
  bytes: frame and cleanup homes differ, and late flow merges one list
  allocation too early. See [the design loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).
- **BGM stream start `0x00402A00`:** the separate-volume control recovers
  call scheduling but not the aligned frame, gain slot or first resource
  check. The `align-separate-volume-public-handoff` context is retained.
  See [the playback note](BGM_PLAYBACK_WORKER_2026_10_31.md#stream-start-calls-directsound-directly).
