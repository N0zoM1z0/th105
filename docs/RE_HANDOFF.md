# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md), [shared tools](SHARED_TOOLS.md) and the
[reconstruction workflow](RE_WORKFLOW.md). Keep compiler/analyzer work serial
(`timeout 30 env WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= ...`).
Run `scripts/repo-python scripts/report-reconstruction-status.py --summary` or
read [PROGRESS.md](PROGRESS.md) for current canonical ledger totals.

## Current focused function: CDesignBase::load at 0x0040B000

Continue this one function before choosing another frontier. Its target owns
2,666 callable bytes and a 2,696-byte complete switch payload. The real
reader/bitmap/token/render source graph now reproduces its texture-load
dependency `0x00404C90` at **99/99 bytes**, including all three named calls.
The caller remains nonexact. A real COFF background initializer now preserves
its `_Assign_n` call, and the complete helper at `0x0040C2E0` equals all 105
native bytes and five call relocations. Background handle-class vectors retain
45 accepted consumers when packed-word operations use `.value`. A real COFF
number runtime also restores the seven-parameter tile call; its tile initializer
and integer renderer reproduce 266 and 312 bytes respectively.

The current complete caller CFG is 2,504 bytes / 799 instructions, with a
2,532-byte switch payload. Its strict comparison still stops at the EH cleanup
handler: frame references remain `-3FC/-400` versus native `-3F4/-3F8`, with
different file/vector homes and a private map-insert result protocol. Continue
with those lifetimes and STL boundaries. Keep the recovered mixed source graph;
the original TU partition remains unknown. See
[the current note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#mixed-coff-callers-recover-two-loader-boundaries-2026-12-02).

## Current frontier: Roster Object `+0x28` update roots (11/15 exact)

Eleven Roster Object primary-vtable `+0x28` (`update_action_state`) roots are
canonically exact under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT` (zero byte
differences across callable code and complete switch payloads):

| Character | Address | Callable B | Payload B | Tables | Match unit | Commit | Note |
| --- | --- | ---: | ---: | ---: | --- | --- | --- |
| Remilia | `0x00557690` | 17,793 | 18,388 | 12 | `exact-first-remilia-object-update` | `e8c10302` | [Remilia](REMILIA_OBJECT_UPDATE_2026_10_25.md) |
| Yuyuko | `0x0056F700` | 34,278 | 35,060 | 16 | `exact-first-yuyuko-object-update` | `b9cd676f` | [Yuyuko](YUYUKO_OBJECT_UPDATE_2026_10_25.md) |
| Iku | `0x00632C30` | 33,617 | 34,524 | 25 | `exact-first-iku-object-update` | `4a412def` | [Iku](IKU_OBJECT_UPDATE_2026_10_25.md) |
| Yukari | `0x0058DB80` | 33,972 | 34,800 | 20 | `exact-first-yukari-object-update` | `4d93f102` | [Yukari](YUKARI_OBJECT_UPDATE_2026_10_25.md) |
| Tenshi | `0x0064CD50` | 41,001 | 41,984 | 28 | `exact-first-tenshi-object-update` | `d7b81e0e` | [Tenshi](TENSHI_OBJECT_UPDATE_2026_10_25.md) |
| Patchouli | `0x00520890` | 50,649 | 51,564 | 21 | `exact-first-patchouli-object-update` | `e3effbe6` | [Patchouli](PATCHOULI_OBJECT_UPDATE_2026_10_28.md) |
| Suika | `0x005B0460` | 52,190 | 53,012 | 18 | `exact-first-suika-object-update` | `1c6d2ace` | [Suika](SUIKA_OBJECT_UPDATE_2026_10_28.md) |
| Aya | `0x0061A290` | 19,522 | 19,992 | 7 | `gpt-web-aya-object-vslot28-full-root` | `d9973c69` | [Aya](AYA_EVIDENCE.md) |
| Komachi | `0x005F9420` | 27,874 | 28,520 | 15 | `exact-first-komachi-object-update` | `88d11cbb` | [Komachi](KOMACHI_OBJECT_UPDATE_2026_10_25.md) |
| Marisa | `0x004BBE00` | 48,771 | 49,744 | 18 | `exact-first-marisa-object-update` | `c9e6f20b` | [Marisa](MARISA_OBJECT_UPDATE_2026_10_28.md) |
| Sakuya | `0x004E0D30` | 28,985 | 29,476 | 7 | `exact-first-sakuya-object-update` | `83e9cf53` | [Sakuya](SAKUYA_OBJECT_UPDATE_2026_10_25.md) |

### Remaining 4/15 Object `+0x28` roots (all on `main`, nonexact, no exact credit)

All four remaining Object `+0x28` roots have their MI / typed-view
checkpoints committed directly on `main` (per-case tools remain under
`build/object-update-work/tools/{casediff,convert2,payload_contract,pretty,rawdiff}.py`):

| Character | Address | Size (Callable / Payload) | Current state & blocker on `main` | Unit / Note |
| --- | --- | --- | --- | --- |
| **Alice** | `0x004FCAB0` | 62,278 / 63,248 B (40 cases) | **30 differing bytes** remain: `827 c2` tail destination and `849` `Color` `edx`/`ecx` priority swap. Dec-02 actual lifetime/attack base layout is byte-neutral; the complete 18-table payload contract is now pinned, with all metadata equal. Inline retirement and unsigned fade controls do not close the residuals. | `exact-first-alice-object-update`, [Alice](ALICE_OBJECT_UPDATE_2026_10_28.md#actual-base-layout-and-complete-switch-contract-2026-12-02) |
| **Youmu** | `0x0053CEA0` | 25,944 / 26,576 B (29 cases) | `70b7a9fa`: **29/30 cases exact**, 2 real hunks / `+14 B` (+ prolog remap). Sole diff is `case 930 c4` (`0x54312c`) not tail-merging its 14 B fade check into `case 901 c3/c4` (`0x541750`; `TryTailMerge` requires `> 20 B` and post-switch `901+930` lets `930` survive at `L->preds` head). Dec-02 explicit labels and shared fade helpers also fail; a shared scale local restores early 901 folding and the same 930 residual. The full 26,576 B / 12-table payload contract is now pinned. | `exact-first-youmu-object-update`, [Youmu](YOUMU_OBJECT_UPDATE_2026_10_25.md) |
| **Reimu** | `0x00496540` | 46,138 / 47,008 B (41 cases) | `23b34e8b`: **42/43 cases exact**, 6 hunks (all in `case 817`: `0x498CEB` `mov edi, 1` vs `lea edi, [ebx+1]` and `0x4993A9` vs `0x49984F` `call 0x4351C0` block placement; persists under `/GL /LTCG`). Dec-02 hardware tracing identifies the immediate-shortening input; ordinary branch, loop and type controls do not close it. | `gpt-web-reimu-object-action-state`, [Reimu](REIMU_EVIDENCE.md) |
| **Udonge** | `0x005D46C0` | 42,688 / 43,537 B (32 cases) | `9892f9d7`: **31/32 cases instruction-exact**, 12 total hunks (`-24 B`; 58/58 LEA slots exact, zero `0xf0->0xf8` sites). Sole real instruction diff: `case 802` (`0x5d6114`) receiver move hoisted before `jne`, triggering a `-22 B` tail-merge from `821`. Dec-02 watchpoints identify `FgTryHeadMerge`; a real shared selection exit stops the hoist but has the wrong placement. The full 17-table / 43,537-byte payload contract is pinned. A componentwise position-copy control is byte-neutral over the complete emitted payload. | `exact-first-udonge-object-update`, [Udonge](UDONGE_OBJECT_UPDATE_2026_10_28.md) |

### Reusable Object `+0x28` workflow

All reusable compiler rules live in
[Playbook Section 7](GIANT_ACTION_ROOT_PLAYBOOK.md#7-roster-object-0x28-update-roots-reusable-workflow--lessons)
and [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md). The loop that
closed Remilia, Yuyuko, Iku, Yukari, Tenshi, Patchouli, Suika, and Aya:

1. Build a checked MI typed view (`<Char>LifetimeBase` at `+0x330` with
   `__forceinline void retire() { --lifetime_330; }` + `<Char>AttackBase` at
   `+0x000..+0x330`, mirroring `CharacterObject : public CObjectBase, public
   AttackObject`) and convert macros mechanically with
   `build/object-update-work/tools/convert2.py` + `pretty.py`.
2. Diff per case with `build/object-update-work/tools/casediff.py <unit>`
   (`REGNORM=1` / `CONSTNORM=1` to isolate structural diffs; `rawdiff.py` for
   real jump targets). A build takes ~4 seconds — change one property per trial.
3. Derive the `switch_payload` contract with
   `build/object-update-work/tools/payload_contract.py <addr> <callable_len> <payload_len>`
   and verify `scripts/build.py --unit <unit> --compare --json` reports
   `"result": "exact"` with full `validated_switch_payload`.

## Completed major root families

### Roster Object `+0x3C` action-entry roots (12/12 exact)

Zero byte differences across all **89,252** callable bytes and **93,544**
complete switch-payload bytes under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`
(see [Playbook Section 8](GIANT_ACTION_ROOT_PLAYBOOK.md#8-roster-object-0x3c-action-entry-roots-1212-exact--reusable-checklist)):

| Character | Address | Callable B | Payload B | Tables | Match unit | Commit |
| --- | --- | ---: | ---: | ---: | --- | --- |
| Patchouli | `0x0052D200` | 10,831 | 11,180 | 2 | `exact-first-patchouli-object-entry` | `49e632de` |
| Yuyuko | `0x00578000` | 10,828 | 11,143 | 1 | `exact-first-yuyuko-object-entry` | `49e632de` |
| Marisa | `0x004C8050` | 10,126 | 10,532 | 2 | `exact-first-marisa-object-entry` | `d7e6e77e` |
| Suika | `0x005BD380` | 8,956 | 9,284 | 1 | `exact-first-suika-object-entry` | `fe2724fa` |
| Tenshi | `0x00657150` | 8,590 | 8,902 | 1 | `exact-first-tenshi-object-entry` | `fe2724fa` |
| Yukari | `0x005964C0` | 7,588 | 7,920 | 1 | `exact-first-yukari-object-entry` | `b75842dd` |
| Sakuya | `0x004E8060` | 6,538 | 6,868 | 1 | `exact-first-sakuya-object-entry` | `7e1d1c14` |
| Komachi | `0x00600390` | 6,216 | 6,540 | 2 | `exact-first-komachi-object-entry` | `57a2e172` |
| Youmu | `0x00543670` | 5,159 | 5,492 | 2 | `gpt-web-youmu-object-action-entry` | `7e1d1c14` |
| Remilia | `0x0055BE70` | 4,997 | 5,384 | 3 | `exact-first-remilia-object-entry` | `7e1d1c14` |
| Reimu | `0x004A1CE0` | 4,892 | 5,440 | 8 | `gpt-web-reimu-object-action-entry` | `7e1d1c14` |
| Aya | `0x0061F0B0` | 4,531 | 4,859 | 1 | `gpt-web-aya-object-action-entry` | `7e1d1c14` |

### Fighter CPU `+0x58` action-policy roots (5/5 exact)

Zero byte differences across all **80,524** callable bytes and **83,691**
complete switch-payload bytes (33 switch tables, 1,862 relocations):

| Character | Address | Callable B | Payload B | Tables | Match unit | Commit |
| --- | --- | ---: | ---: | ---: | --- | --- |
| Alice | `0x004F4B80` | 16,354 | 17,009 | 9 | `exact-first-alice-cpu-policy` | `a3637b5d` |
| Marisa | `0x004B4070` | 16,229 | 16,907 | 8 | `exact-first-marisa-cpu-policy` | `9130deb0` |
| Reimu | `0x0048D390` | 15,999 | 16,573 | 4 | `gpt-web-reimu-cpu-action-policy` | `0b71cd91` |
| Default (11 roster) | `0x005F1F80` | 15,910 | 16,541 | 6 | `gpt-web-default-cpu-action-policy` | `4bb6a057` |
| Aya | `0x006126E0` | 16,032 | 16,661 | 6 | `gpt-web-aya-cpu-action-policy` | `b75c42c0` |

### Fighter `+0x28` action-state roots (15/15 exact)

All 15 Fighter primary-vtable `+0x28` roots (135 owned switch tables) are
canonically exact under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`:

| Character | Address | Callable (owned) B | Payload B | Tables | Match unit | Commit | Note |
| --- | --- | ---: | ---: | ---: | --- | --- | --- |
| Reimu | `0x00478FA0` | 81,550 | 82,924 | 11 | `neon-reimu-action-state-root` | `473165f6` | [Reimu](REIMU_EVIDENCE.md) |
| Marisa | `0x004A3710` | 66,695 | 67,936 | 6 | `exact-first-marisa-action-state` | `da319f04` | [Marisa](MARISA_ACTION_STATE_2026_10_28.md) |
| Sakuya | `0x004CADB0` | 75,042 (74,937) | 76,336 | 14 | `exact-first-sakuya-action-state` | `8472f081` | [Sakuya](SAKUYA_ACTION_STATE_2026_10_28.md) |
| Alice | `0x004E9F50` | 42,721 (42,718) | 44,072 | 16 | `exact-first-alice-fighter-update` | `2256c156` | [Alice](ALICE_FIGHTER_UPDATE_2026_10_25.md) |
| Patchouli | `0x0050F200` | 54,452 (54,445) | 55,610 | 4 | `exact-first-patchouli-action-state` | `95e4fa05` | [Patchouli](PATCHOULI_ACTION_STATE_2026_10_27.md) |
| Youmu | `0x00530200` | 37,692 | 38,816 | 4 | `gpt-web-youmu-vslot28-full-root` | `7bad1ce8` | [Youmu](YOUMU_ACTION_STATE.md) |
| Remilia | `0x00545090` | 61,962 (61,959) | 63,316 | 16 | `exact-first-remilia-action-state` | `b602cc68` | [Remilia](REMILIA_ACTION_STATE_2026_10_28.md) |
| Yuyuko | `0x0055D850` | 58,619 | 59,672 | 5 | `exact-first-yuyuko-action-state` | `bd4e8f26` | [Yuyuko](YUYUKO_ACTION_STATE_2026_10_28.md) |
| Yukari | `0x0057B030` | 57,042 | 58,248 | 9 | `exact-first-yukari-action-state` | `488f575e` | [Yukari](YUKARI_ACTION_STATE_2026_10_28.md) |
| Suika | `0x00598990` | 79,435 (79,426) | 81,124 | 20 | `exact-first-suika-action-state` | `60926b84` | [Suika](SUIKA_ACTION_STATE_2026_10_28.md) |
| Udonge | `0x005BFD50` | 66,787 | 67,964 | 7 | `exact-first-udonge-action-state` | `20c38b34` | [Udonge](UDONGE_ACTION_STATE_2026_10_28.md) |
| Komachi | `0x005E20E0` | 63,993 | 65,176 | 7 | `exact-first-komachi-action-state` | `6cedde2f` | [Komachi](KOMACHI_ACTION_STATE_2026_10_28.md) |
| Aya | `0x00602250` | 65,601 | 66,704 | 7 | `exact-first-aya-action-state` | `c640faf9` | [Aya](AYA_EVIDENCE.md) |
| Iku | `0x00620920` | 59,038 | 60,194 | 3 | `gpt-web-iku-action-state` | `ee6a5e7f` | [Iku](IKU_ACTION_STATE.md) |
| Tenshi | `0x0063D3E0` | 47,784 (47,777) | 48,968 | 6 | `exact-first-tenshi-action-state` | `6d5aca6d` | [Tenshi](TENSHI_ACTION_STATE_2026_10_27.md) |

## Next useful actions

### Recent exact completions (2026-12-02)

Current totals come from the canonical status command above and
[PROGRESS.md](PROGRESS.md). The remaining authored work includes the four
parked Object roots and the medium/small functions below.

Latest completion: **Title texture loader `0x00404C90`, 99/99 bytes**, in the
expanded `exact-first-csv-file-loading` source graph. Its ordinary C++ token
acquire/recycle definitions naturally recover EDI/EAX and the native frame.
Fourteen previously accepted reader/file/palette/PNG/DDS functions remain exact
in the expanded graph. Keep work focused on its `0x0040B000` caller above.

The preceding **lock-guard destructor `0x00401870`, 13/13 bytes**, is naturally
emitted by the existing receive TU. The previously omitted candidate is now
registered beside its accepted constructor. Its explicit unlock body and full
IAT relocation are exact; no source change was needed. This also lets the BGM
lifetime comparator reach its real cleanup-ABI mismatch. Four accepted BGM
lifetimes with EH and the network entry/constructor replay exact; see
[the evidence](NETWORK_REJECTION_FULL_EH_2026_11_01.md#independently-exact-guard-destructor-and-missing-inventory-entry-2026-12-02).

The earlier **BGM playback worker `0x00403B90`, 326/326 bytes** is exact in
`exact-first-bgm-playback-worker`. The actual service/stream/token graph plus
a separate `/Ob1` volume-method CIL module naturally restores the private EDI
update call and all 98 worker instructions. Seven affected accepted functions
and four legacy CIL/COFF lifetime controls remain exact. Stream update
`0x00402C10` remains nonexact. Its x87 and resource-reload sequences now agree;
the nine remaining instruction regions are the aligned frame and one Boolean
clear. Hardware C2 tracing confirms that the current call graph inherits
alignment from callers. Adding the real loading graph or a COFF gain boundary
does not close it. Eight affected accepted functions remain exact; see
[the trace and next action](BGM_PLAYBACK_WORKER_2026_10_31.md#update-alignment-decision-traced-in-c2-2026-12-02).

Ten authored functions (+14,902 B) were closed since `feba98d6`
(`1,580 -> 1,590 exact`):

- **UI & menus**: `CSelect_ctor` (`0x004231A0`, 4,247 B main + 461 B EH code +
  188 B EH metadata / 19 unwind states, `fb54df86` — adding
  `DesignTextureHandle` overloads on `CSpriteEx::set_texture` /
  `set_texture_options` with same-TU forwarding closed the last 13 bytes at
  `+2928`), `CSelect_render` (`0x0041FF00`, 1,497 B, `554414b8`),
  `CScenarioData_render` (`0x00457F90`, 930 B, `d33c8651`), and
  `CScenarioData_install_character` (`0x00456EB0`, 598 B, `ac28f39d`).
- **Characters, battle & audio**: `Yukari_update_control_mode` (`0x005893C0`,
  3,934 / 4,260 B, `b132bdec`), `Aya_update_control_mode` (`0x00616800`,
  1,726 / 2,004 B, `a1b398ab`), `BgmStreamRuntime_handoff` (`0x00402FC0`,
  806 B in LTCG `exact-first-bgm-stream-runtime`, `44b89695`),
  `PracticeBattlePolicy_update` (`0x00428260`, 553 / 576 B, `49717d95`),
  `BattleInputGate_load_battle_setup_slot` (`0x0042BAF0`, 332 B, `c502625b`),
  and `BattleObjectManager_ctor` (`0x004678F0`, 279 B, `e54b634c` — using
  `DesignTextureHandle textures_d8[2]` in `BattleObjectManagerRuntime.hpp`).

> [!NOTE]
> Preserve dirty working-tree files `src/characters/SuikaControlMode.cpp` and
> `src/characters/SuikaControlMode.hpp` (plus `build/suika-control-work/` and
> `build/suika-control-current.json`) until reconciled with the concurrent Suika
> control-mode session.

### Recommended next targets

The 2,071-byte `0x410600` review candidate is now identified as VC8
`deque<string>` range insertion, including its two EH rollback paths. It is
compiler-excluded and remains nonexact; see
[the complete parent evidence](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md#complete-range-insert-parent-2026-12-02).

1. **Remaining medium/small non-exact authored functions**
   (check [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md#parked-residuals-tried-still-nonexact)
   before repeating already-tested trials; `build/match-units/` and `build/tmp*`
   were cleared so `scripts/build.py --unit <unit> --compare --json` rebuilds
   cleanly on demand):
   - **BMP checkpoint retained (2026-12-02)** — `CBitmapData::load_bitmap`
     (`0x00419FF0`, 2,230 B): direct row indexing and ordinary RGB555 now live
     in selected source. Standalone COFF is 2,210/2,230 callable bytes; the unit
     pins the full 2,277-byte switch payload. A minimal real reader-open LTCG
     control reaches the target size, 672 instructions and 0x430 frame, with
     13 residual instructions in palette32 spill ordering and one SIB byte.
     Five accepted COFF siblings and 14 accepted linked consumers remain exact.
     OR regrouping/order, unsigned-long elements and row-addition reversal do
     not change the residuals; see [the checkpoint](CBITMAP_BMP_EH_2026_10_19.md#retained-row-indexing-checkpoint-2026-12-02)
     and `build/bmp-work/`. No new exact credit.
   - **Large unexplored / structural candidates**:
     `CScenarioData_update_commands` (`0x00458440`, 6,121 B — full 6,216-byte
     payload pinned; six unbound STL helper forms remain after a complete
     decorated-symbol inventory. The 38-byte string destructor is bound.
     Direct LTCG needs the real provider graph; see
     [the current frontier](SCENARIO_COMMAND_UPDATE_2026_10_25.md#current-comparison-frontier-2026-12-02)),
     `CDesignBase_load` (`0x0040B000`, 2,666 B — current focused function above;
     its texture boundary is now exact; complete linked switch comparison
     reaches the remaining STL/frame/cleanup differences;
     [evidence](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#real-loader-context-and-exact-texture-boundary-2026-12-02)),
     `CProfileDeckEdit_ctor` (`0x0044AAC0`, 2,136 B — the explicit input guard
     restores the native size; 58 EDI/EBP byte differences remain at +1127..+1921.
     Real numeric members are byte-neutral. Read-only C2 tracing exposes loop
     priorities and forced-neighbor costs; see
     [the current finding](PROFILE_DECK_CONSTRUCTOR_2026_10_29.md#explicit-input-guard-and-traced-allocation-2026-12-02)),
     `BattleInfoRecord_update_runtime` (`0x0046FF30`, 2,005 B — now complete
     linked comparison, only two deque head/count addition bytes at +1241/+1247;
     real 16-bit spawn-ID declaration and three iterator checks recovered;
     44 affected units / 108 accepted functions replay exact;
     [evidence](BATTLE_INFO_RECORD_UPDATE_SOURCE_2026_11_04.md#complete-linked-comparison-and-16-bit-spawn-ids-2026-12-02)),
     `TextFont_parse_text_markup` (`0x00411FA0`, 1,744 B),
     `CollisionContext_resolve_general_attack_hit` (`0x0046BF80`, 1,579 B —
     Dec-02 real float resource local closes x87 ordering; complete 1,579/1,579
     with 163 unequal bytes. Only the shared unboosted-action assignment tail
     remains misplaced. Keep the 32-bit selected-action local; the short control
     disturbs later allocation. See [the evidence](GENERAL_HIT_RESOLVER_2026_10_27.md#resource-conversion-and-isolated-action-tail-2026-12-02)),
     `cross-v106a-network-winsock-receive-thread` (`0x0041D7C0` 1,424 B /
     1,480-byte full switch payload now pinned. A real five-CIL-TU shared-guard
     graph still changes the native guard ABI; request1355, worker1009 and
     connection542 remain nonexact. See
     [the current control](NETWORK_WINSOCK_RECEIVE_2026_10_16.md#complete-switch-contract-and-expanded-caller-graph-2026-12-02)),
     `exact-first-csv-file-loading` (`0x00409080` 1,106 B, `0x00419A60` 1,047 B,
     `0x0041AE60` 954 B, `0x00405930` 399 B, `0x0041BFA0` 356 B),
     `CGage_render` (`0x0041B3F0`, 1,010 B),
     `exact-first-bgm-stream-runtime` (`0x00402C10` 943 B, `0x00402A00` 358/358 B),
     `Application_control_worker` (`0x004081E0`, 771 B),
     `NetworkWinsock_probe_thread_entry` (`0x00416F40`, 692 B),
     `load_package_archive_impl` (`0x0041BA70`, 629 B) and
     `register_package_file_entry` (`0x0041BCF0`, 628 B),
     `AudioScheduler_thread_main` (`0x00419100`, 591 B),
     `cross-v106a-network-winsock-send-client` (`0x00416B60` 548 B,
     `0x00416990` 464 B, `0x00416DB0` 395/395 B),
     and the 2 authored functions not yet in a match unit
     (`CsvReader_parse` `0x0040F200`, 575 B; `CHandleManager_acquire_token`
     `0x00405090`, 364 B).
   - **Close medium/small candidates**:
     `ScoreData_load_42f6f0` (`0x0042F6F0`, 1,672/1,672 B — seven SIB bytes:
     six in the inlined vector clear, one in the second deduplication key.
     Read-only C2 tracing locates the six-store `CmdDoFoldDef` fold; record-read,
     separate file-count and RTM-header controls are byte-neutral. A named
     vector reference is fully comparable after qualifying its exact 31-byte
     `size()` provider, but regresses to 1,650 B. See
     [the current evidence](SCORE_LOAD_2026_10_26.md#clear-loop-address-folding-and-deduplication-2026-12-02)),
     `BG02_ctor` (`0x00467F90`, 924 B — `std::vector<DesignTextureHandle>` +
     `CSpriteEx::set_texture(DesignTextureHandle, ...)` drops 77 diffs to 2 SIB
     bytes `[405, 626]`),
     `CMenuBattle_ctor` (`0x00440B50`, 800/800 B — 6 stack-home bytes),
     `UiTileA4_render` (`0x004099F0`, 756/756 B — all 246 insns identical except
     `sub esp, 0xc` vs `8`),
     `SystemEffectObjectPool_acquire` (`0x00456B70`, 498/499 B — `edi`/`ebp`
     swap causing `-1 B` on `[ebp+0]` vs `[edi]`),
     `InfoComboResource_load` (`0x0046A8C0`, 413 B),
     `GroupAPairCollision` / `GroupBPairCollision` (`0x0046BB10` / `0x0046BCA0`,
     398/398 B each),
     `RenderModeManager_draw_rect` (`0x004012A0`, 394/395 B — `push edi`
     shrink-wrap + forward `z` stores),
     `commit_profile_ime_composition` (`0x0040E8B0`, 383 B — positive 2-`if`
     Shift-JIS predicate reaches `382/383`),
     `CSelectObject_prepare_transform` (`0x0041FAD0`, 154/154 B),
     `CScript_next_command` (`0x00405AC0`, 104 B — 103/104 exact, 1-byte LTCG
     private-EAX `deque::operator*`), and
     `linear_gain_to_ds_volume` (`0x00418990`, 103 B — LTCG 64-byte frame that
     also propagates `and esp, -8` to audio callers).
   - **Avoid blind retries on already-pinned `c2.dll` tie-breaks**:
     `Fighter_load_pat_data_and_palette_resources` (`0x00461B70`, 3,885/3,885 B,
     four unequal bytes in deque range-check sums. C2 tracing locates the first
     reversal in `FactCanonSort` before register allocation; see
     [the sorting keys](FIGHTER_PAT_RESOURCE_LOADING_2026_10_26.md#remaining-load-order-traced-before-register-allocation-2026-12-02)),
     `initialize_scene_resources_43e2e0` (`0x0043E2E0`, 3,722/3,722 B, 11 stack
     displacements: C2 tracing reveals different storage sharing among indices,
     input pointers and map temporaries. Actual input types do not close it;
     [evidence](SCENE_RESOURCE_BOOTSTRAP_2026_10_26.md#stack-storage-sharing-and-actual-input-types-2026-12-02)), `Fighter_initialize_battle_state` (`0x00460200`,
     1,247/1,247 B, now 13 EAX/EDX bytes from `+989`: using the actual
     `set_action_and_finalize(short)` virtual interface closes the old CL/AL
     cascade; same-source `0x464200` remains exact. See
     [the interface recovery](FIGHTER_BATTLE_RESET_2026_10_27.md#actual-action-virtual-interface-2026-12-02)),
     `GameConfig_save`
     (`0x00427390`, 877/877 B, 2-byte `deque` add flip),
     `CNetworkClient_advance_frame` (`0x0044EAD0`, 573/573 B, 2-byte
     `[esi+0x88]+[esi+0x84]` flip), and the three render-transform siblings
     (`0x00435360`, `0x00435740`, `0x0045E6E0`, shared 5-byte `fild`/`push edi`
     schedule).
2. **Drive or investigate the 4 parked Roster Object `+0x28` roots** (currently
   **11/15 exact**; all 4 are pinned on narrow `c2.dll` `TryTailMerge`/`Color`
   residuals listed in the table above).
3. **Classify/reconstruct the 207 `unknown`-origin review candidates** in
   `config/function-origins.csv` (see open private contexts in
   [ARTIFACTS.md](ARTIFACTS.md#private-inputs-still-in-use)).
