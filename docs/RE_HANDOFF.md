# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md), [shared tools](SHARED_TOOLS.md) and the
[reconstruction workflow](RE_WORKFLOW.md). Keep compiler/analyzer work serial
(`timeout 30 env WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= ...`).
Run `scripts/repo-python scripts/report-reconstruction-status.py --summary` or
read [PROGRESS.md](PROGRESS.md) for current canonical ledger totals.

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
| **Alice** | `0x004FCAB0` | 62,278 / 63,248 B (40 cases) | `f795970a`: **38/40 exact owners**, `delta=+0`, 63,218/63,248 B (99.95%). Two `c2.dll` residuals (`827 c2` vs `900 c3` 20 B / `I1` vs `U1` tail-merge; `849` `Color` `edx`/`ecx` priority swap). | `exact-first-alice-object-update`, [Alice](ALICE_OBJECT_UPDATE_2026_10_28.md) |
| **Youmu** | `0x0053CEA0` | 25,944 / 26,576 B (29 cases) | `70b7a9fa`: **29/30 cases exact**, 2 real hunks / `+14 B` (+ prolog remap). Sole diff is `case 930 c4` (`0x54312c`) not tail-merging its 14 B fade check into `case 901 c3/c4` (`0x541750`; `TryTailMerge` requires `> 20 B` and post-switch `901+930` lets `930` survive at `L->preds` head). | `exact-first-youmu-object-update`, [Youmu](YOUMU_OBJECT_UPDATE_2026_10_25.md) |
| **Reimu** | `0x00496540` | 46,138 / 47,008 B (41 cases) | `23b34e8b`: **42/43 cases exact**, 6 hunks (all in `case 817`: `0x498CEB` `mov edi, 1` vs `lea edi, [ebx+1]` and `0x4993A9` vs `0x49984F` `call 0x4351C0` block placement; persists under `/GL /LTCG`). | `gpt-web-reimu-object-action-state`, [Reimu](REIMU_EVIDENCE.md) |
| **Udonge** | `0x005D46C0` | 42,688 / 43,537 B (32 cases) | `9892f9d7`: **31/32 cases instruction-exact**, 12 total hunks (`-24 B`; 58/58 LEA slots exact, zero `0xf0->0xf8` sites). Sole real instruction diff: `case 802` (`0x5d6114`) `mov ecx, esi` hoisted before `jne 0x5d615a` (even under RTM and `/GL /LTCG`), triggering a `-22 B` tail-merge from `case 821`. | `exact-first-udonge-object-update`, [Udonge](UDONGE_OBJECT_UPDATE_2026_10_28.md) |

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

### Recent exact completions (2026-11-30 to 2026-12-01)

Canonical ledger at commit `5e3464fa`: **1,558 exact functions / 2,029,700 bytes**
(1,717 source-present, 1,719 authored, 1,895 mapped, 207 review, 2,102 excluded,
868 match units). Highlights closed since the prior handoff note:

- **Effect/Weather update roots**: `WeatherEffectObject_update_state`
  (`0x00663B70`, 4,381 / 4,758 B, `0c413e65`) and `EffectObject_update_state`
  (`0x00659AA0`, 8,895 / 9,448 B, `dcf36191`).
- **Fighter control-mode & event-bridge roots**: `Patchouli_update_control_mode`
  (`0x0051D3D0`, `9800e7ec`), `Tenshi_update_control_mode` (`0x00649330`,
  2,973 / 3,268 B, `59f1c2f1`), and `Yukari_handle_event_bridge` (`0x005983B0`,
  1,247 / 1,492 B, `69c9a8ca` — completes **15/15** roster event bridges).
- **Collision & battle runtime**: `BattleCollisionPhase_run` (`0x0046DFF0`,
  1,452 B, `6e4a7590`), `CollisionContext_apply_forwarded_quantity_to_pair`
  (`0x0046C5B0`, 301 B, `d2021352`), and `CollisionContext_try_outcome_path_b`
  (`0x0046D610`, 542 B, `5e3464fa`, direct `if / else` compound subtraction
  matching sibling `try_outcome_path_a`).
- **UI, assets & entry**: `CScenarioData_ctor` (`0x00459C90`, 1,527 B,
  `2c79a287`), `SpellDataOwner_parse_filtered_spell_csv` (`0x00433B30`, 1,987 B,
  `d9c7131c`), `PlayerSlotRecord_load_profile` (`0x00431AC0`, 728 B, `a7763d99`),
  `ConnectMenu_load_history_list` (`0x004434B0`, 714 B, `eeff88ab`), `WinMain`
  (`0x00665810`, 695 B, `a0cea6ad`), `CSelectScenario_render` (`0x00424A40`,
  756 B, `9d844bca`), `CSelectScenario_update_selection` (`0x004248A0`, 414 B,
  `3555e622`), `CSprite_set_texture_options` (`0x00406A90`, 334 B, `fc44a548`),
  `CsvReader_next_string` (`0x0040F580`, 245 B, `843db2d8`),
  `prepare_title_match_mode` (`0x0043B8F0`, 286 B, `8d6df467`), and
  `CSelect_update_characters` (`0x0041FC90`, 619 B, `7ac74ae8`).
- `src/input/PracticeBattlePolicy.cpp` (`0x00428260`, 553+20 B) now compiles
  again against `Fighter::accumulated_counter_488` and narrows to two `xor`
  scheduling pairs after splitting `case 0..3` (still nonexact, no exact credit).

> [!NOTE]
> Preserve dirty working-tree files `src/characters/SuikaControlMode.cpp` and
> `src/characters/SuikaControlMode.hpp` (plus `build/suika-control-work/` and
> `build/suika-control-current.json`) until reconciled with the concurrent Suika
> control-mode session.

### Recommended next targets

1. **Remaining non-exact authored units** (all authored probe units have been
   scanned; check [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md#parked-residuals-tried-still-nonexact)
   before repeating already-tested trials):
   - **High-byte-value / multi-block candidates**:
     `CScenarioData_update_commands` (`0x00458440`, 6,121 B),
     `CSelect_ctor` (`0x004231A0`, 4,247 B — single 8-insn block at `+2928`),
     `Yukari_update_control_mode` (`0x005893C0`, 3,934 B),
     `CProfileDeckEdit_ctor` (`0x0044AAC0`, 2,136 B, `2132/2136` at `+1127`),
     `BattleInfoRecord_update` (`0x0046FF30`, 2,005 B),
     `CSelect_render` (`0x0041FF00`, 1,497 B — addend grouping + `guide_mix` load at `+871`),
     `Fighter_initialize_battle_state` (`0x00460200`, 1,247 B, `first=853`),
     `CFileList_finalize` (`0x0043A590`, 1,106 B),
     `EventEffectState_initialize_resources` (`0x0046A260`, 941 B),
     `CScenarioData_render` (`0x00457F90`, 930 B),
     `CMenuConnect_load_address_list` (`0x00443130`, 881 B).
   - **Small/medium close candidates**:
     `commit_profile_ime_composition` (`0x0040E8B0`, 383 B — only the tail Shift-JIS
     lead-byte `if / else` tail-merge at `+295` differs),
     `GroupAPairCollision` / `GroupBPairCollision` (`0x0046BB10` / `0x0046BCA0`,
     398 B each), `CMenuBattle_ctor` (`0x00440B50`, 800 B — 3 stack slot swaps),
     `PracticeBattlePolicyView::update_428260` (`0x00428260`, 553+20 B — 2 `xor` pairs),
     `CScenarioResult_update` (`0x00454A50`, 403 B), and the 2 authored functions
     not yet in a match unit (`0x00405090` 364 B, `0x0040F200` 575 B).
2. **Drive or investigate the 4 parked Roster Object `+0x28` roots** (currently
   **11/15 exact**; all 4 are pinned on narrow `c2.dll` `TryTailMerge`/`Color`
   residuals listed in the table above).
3. **Classify/reconstruct the 207 `unknown`-origin review candidates** in
   `config/function-origins.csv` (see open private contexts in
   [ARTIFACTS.md](ARTIFACTS.md#private-inputs-still-in-use)).
