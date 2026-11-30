# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md), [shared tools](SHARED_TOOLS.md) and the
[reconstruction workflow](RE_WORKFLOW.md). Keep compiler/analyzer work serial.
Run `scripts/repo-python scripts/report-reconstruction-status.py --summary` or
read [PROGRESS.md](PROGRESS.md) for current ledger totals.

## Latest milestone: `SuikaObject` `+0x28` update root exact (`0x005B0460`) — 7/15 exact

`SuikaObject_update_action_state` (`0x005B0460`, unit
`exact-first-suika-object-update`) is now canonically exact under standalone
VC8 SP1 `/O2 /GS- /GR /EHsc /MT`, bringing Roster Object `+0x28` roots to
**7/15 exact** (Remilia, Yuyuko, Iku, Yukari, Tenshi, Patchouli, Suika):

- **Callable code** `[0x005B0460, 0x005BD03E)`: **52,190** bytes (52,177
  reachable + 13 internal alignment bytes), SHA-256
  `7d949921e4b7bd78fee89e6c400dd0d5f627e7207a4b9f51d075693f1e5b5b46`.
- **Complete 18-table switch payload** `[0x005B0460, 0x005BD374)`: **53,012**
  bytes (822 metadata bytes: 18 tables, 155 destination words, 200 remap bytes),
  SHA-256 `81051d3a275426cada3750802f29fd476452a718e4db0e6e1700438bdc2a677f`.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-suika-object-update --compare --json
```

Key fixes: MI typed view header
[SuikaObjectUpdate.hpp](../src/characters/SuikaObjectUpdate.hpp), prologue
`int &ownerMode = owner_348->field_4b8;` hoisting (`case 853`), removing
synthetic `short action` locals in `812`/`998` (preventing VC8 16-bit range
folding), removing `goto suika_812_impact`, reversing
`switch (g_match_identifier)` blocks (`3, 2, 1, 0`), splitting `case 811`'s
three trailing `{ retire(); return; }` guards, and flipping `case 815` `case 6`
to `if (color_a_113 >= 15)`. `scripts/coff_switch_payload.py` allowlists
`movzx ecx, word ptr [esi + disp]` between `cmp` and `ja` (verified by
`tests/test_coff_switch_payload.py`). See the
[Suika note](SUIKA_OBJECT_UPDATE_2026_10_28.md) and
[Playbook Section 7](GIANT_ACTION_ROOT_PLAYBOOK.md#7-roster-object-0x28-update-roots-reusable-workflow--lessons).

## Previous milestone: `PatchouliObject` `+0x28` update root exact (`0x00520890`) — 6/15 exact

`PatchouliObject_update_action_state` (`0x00520890`, unit
`exact-first-patchouli-object-update`) is now canonically exact under standalone
VC8 SP1 `/O2 /GS- /GR /EHsc /MT`, bringing Roster Object `+0x28` roots to
**6/15 exact** (Remilia, Yuyuko, Iku, Yukari, Tenshi, Patchouli):

- **Callable code** `[0x00520890, 0x0052CE69)`: **50,649** bytes (50,606
  reachable + 43 internal alignment bytes), SHA-256
  `bf3a47cba713db2ffc1d72d9e3803aaa7b5b39e49da0ea11f34aed09ca8ab7ce`.
- **Complete 21-table switch payload** `[0x00520890, 0x0052D1FC)`: **51,564**
  bytes (915 metadata bytes: 21 tables, 173 destination words, 219 remap bytes),
  SHA-256 `6f0593093c471bd996eaa1f871a72f1339e80e5d0291a81224ba9b53608ac0cf`.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-patchouli-object-update --compare --json
```

Key fixes: MI typed view header [PatchouliObjectUpdate.hpp](../src/characters/PatchouliObjectUpdate.hpp),
`case 811` fade polarity `< 10` (fixing `c2.dll:0x10B306C0` `TailMergeLabel`
`855 -> 821` pairing), splitting `case 800`'s entry guard and inlining its
synthetic `float speed` local (triggering `c2.dll:0x10B9F040` `RedunLoad`
`lea ebx, [ebp + 2]` in `case 815`), wrapping `case 816`'s tier burst in
`if (owner_348->byte_60a >= 2)` (folding `0x00522814` to `0x00521636`), and
`float dir = facing_104;` in `case 821 seq 8` (`0x005242B3`).
`scripts/coff_switch_payload.py` allowlists `lea ebx, [edi + disp]` between
`cmp` and `ja` (verified by `tests/test_coff_switch_payload.py`). See the
[Patchouli note](PATCHOULI_OBJECT_UPDATE_2026_10_28.md) and
[Playbook Section 7](GIANT_ACTION_ROOT_PLAYBOOK.md#7-roster-object-0x28-update-roots-reusable-workflow--lessons).

## Previous milestone: `TenshiObject` `+0x28` update root exact (`0x0064CD50`) — 5/15 exact

`TenshiObject_update_action_state` (`0x0064CD50`, unit
`exact-first-tenshi-object-update`) is now canonically exact under standalone
VC8 SP1 `/O2 /GS- /GR /EHsc /MT`, bringing Roster Object `+0x28` roots to
**5/15 exact** (Remilia, Yuyuko, Iku, Yukari, Tenshi):

- **Callable code** `[0x0064CD50, 0x00656D79)`: **41,001** bytes (40,993
  reachable + 8 internal alignment bytes), SHA-256
  `d5ed24f23b4e6e385588593fe81b5e9ec83bd77c402fa7a3d387412823e571b2`.
- **Complete 28-table switch payload** `[0x0064CD50, 0x00657150)`: **41,984**
  bytes (983 metadata bytes: 28 tables, 195 destination words, 199 remap bytes),
  SHA-256 `44fedf398c8bfbf882959b4a8d33f15217a8a4ddca02cdbcb695fd330af82fc4`.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-tenshi-object-update --compare --json
```

Key fixes: MI `TenshiLifetimeBase`/`TenshiAttackBase` with
`TenshiSurfaceView::fill_stage_surface_range` (`0x00434EE0`, `+0x130`
`__thiscall`), typed owner arrays (`terrain_y_7a4[8]`, `pillar_x_7c4[12]`,
`pillar_y_7f4[12]`), `float p584[4]` in `801 seq 4` (snapping `sub esp` from
`0x2b0` to `0x2a8` and all 53 packet slots), natural `for` loops with zero
synthetic alias locals, and `case 900 c1` `if/else` (raising the `SCALE(*0.95f)`
rounding temp into `esp+0x20`). `scripts/coff_switch_payload.py` allowlists
`lea ebx, [ebp + disp]` between `cmp` and `ja` and volatile `edx` CFG register
bounds (verified by `tests/test_coff_switch_payload.py`). See the
[Tenshi note](TENSHI_OBJECT_UPDATE_2026_10_25.md) and
[Playbook Section 7](GIANT_ACTION_ROOT_PLAYBOOK.md#7-roster-object-0x28-update-roots-reusable-workflow--lessons).

## Previous milestone: `YukariObject` `+0x28` update root exact (`0x0058DB80`) — 4/15 exact

`YukariObject_update_action_state` (`0x0058DB80`, unit
`exact-first-yukari-object-update`) is now canonically exact under standalone
VC8 SP1 `/O2 /GS- /GR /EHsc /MT`, bringing Roster Object `+0x28` roots to
**4/15 exact** (Remilia, Yuyuko, Iku, Yukari):

- **Callable code** `[0x0058DB80, 0x00596034)`: **33,972** bytes (33,972
  reachable), SHA-256
  `8b43493cedfa766b141c4834245b7a8c2d68a63900d0da6734657ba3dde5678e`.
- **Complete 20-table switch payload** `[0x0058DB80, 0x00596370)`: **34,800**
  bytes (828 metadata bytes: 20 tables, 157 destination words, 200 remap bytes),
  SHA-256 `d809538c763402e688b3a7ebf53c58ab67ebec0ac5e552b745495947c334ee64`.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-yukari-object-update --compare --json
```

Closing fix (traced in `c2.dll:0x10B30D90` `CanFoldBranch` via `winedbg --gdb`):
rewriting `case 4` of `851` and `854` as `if (related_34c != 0) { ... if
(related_34c->sequence_index_13e != 2) { retire(); return; } } else { retire();
return; } break;` places the `else` block between the inner test and `break;`,
so `0x0059192E` and `0x00592570` fold into `0x0058DE8A` instead of `0x0058DC26`.
`scripts/coff_switch_payload.py` also allowlists two flag-preserving scheduled
instructions (`lea ebp, [ebx + disp]` and `mov ebx, 2`) verified by
`tests/test_coff_switch_payload.py`. See the
[Yukari note](YUKARI_OBJECT_UPDATE_2026_10_25.md) and
[Playbook Section 7](GIANT_ACTION_ROOT_PLAYBOOK.md#7-roster-object-0x28-update-roots-reusable-workflow--lessons).

## Previous milestone: `IkuObject` `+0x28` update root exact (`0x00632C30`)

`IkuObject_update_action_state` (`0x00632C30`, unit
`exact-first-iku-object-update`) is now canonically exact under standalone VC8
SP1 `/O2 /GS- /GR /EHsc /MT`:

- **Callable code** `[0x00632C30, 0x0063AF81)`: **33,617** bytes (33,614
  reachable + 3 internal alignment bytes), SHA-256
  `138baaf0eb38d0e9c40e3dbace9bf7c89ca77bcd520f01a01d79d5ba29368ddf`.
- **Complete 25-table switch payload** `[0x00632C30, 0x0063B30C)`: **34,524**
  bytes (907 metadata bytes: 25 tables, 176 destination words, 199 remap bytes),
  SHA-256 `7c578a068ac0dac2e594bcadcf05671ced799940e8c730f0998c9657bd04525a`.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-iku-object-update --compare --json
```

Key fixes closing the root: `FADEGT` (`>`) polarity, splitting combined
`emit_repeated() || ...` early-retire guards in `813`/`815`, removing synthetic
alias locals (snapping all 48 packet-array slots), reversing the five
`switch (g_match_identifier)` blocks, `double scale = scale_x_11c;` at the four
`scale_x_11c + field_370` sites, and writing `case 900` `case 0` as
`if (related_34c) { ... } else { ... } break;` so `c2.dll:0x10B581F0`
(`HoistEnterLoads`) hoists `0.0f` before `6.0f` at `0x00638FFD`. See the
[Iku note](IKU_OBJECT_UPDATE_2026_10_25.md).

## Previous milestone: `YuyukoObject` `+0x28` update root exact (`0x0056F700`)

`exact-first-yuyuko-object-update` reproduces all 34,278 callable bytes and the
complete 35,060-byte payload (16 tables). The old offset-macro source was
rewritten on the Remilia MI typed view. Three rules carried most of the gain:
positive-polarity fades, no local copies of `facing_104` or `params_340`, and
`for` spawn bursts. See the [Yuyuko note](YUYUKO_OBJECT_UPDATE_2026_10_25.md);
apply the same checklist to the remaining Object `+0x28` roots below.

## Previous milestone: first Roster Object `+0x28` update root exact (`RemiliaObject` `0x00557690`)

`RemiliaObject_update_action_state` (`0x00557690`, unit `exact-first-remilia-object-update`)
is the first Roster Object primary-vtable `+0x28` update root in JP TH10.5 v1.06a
to reach canonical exactness under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`:

- **Callable code** `[0x00557690, 0x0055BC11)`: **17,793** bytes, 29/29 exact owners,
  SHA-256 `b53af50d6bfdf124d8c16098abfa56c043f8cd1bca9606cc8d73b892610d4fe2`.
- **Complete 12-table switch payload** `[0x00557690, 0x0055BE64)`: **18,388** bytes
  (98 destination words, 199 remap bytes, `8d4900` and `90` alignment), SHA-256
  `793c1954983d385b07ead1e850f95b4c521448100500074eaa0b371e2f3b0cd6`.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-remilia-object-update --compare --json
```

Key breakthrough unlocking Object `+0x28` roots (recorded in
[Playbook Section 7](GIANT_ACTION_ROOT_PLAYBOOK.md#7-roster-object-0x28-update-roots-reusable-workflow--lessons)):

- **Real multiple-inheritance `CObjectBase` (`+0x330`) + `AttackBase` (`+0x000`)
  layout with `CObjectBase::retire()`**: mirroring `CharacterObject : public
  CObjectBase, public AttackObject` immediately resolved all three remaining
  compiler-level residuals at once — blocking `[esi+0x144]` CSE across `retire()`
  in `811` (which also closed `826`'s 4-byte tail-merge collision), preserving
  `add [esi+0x330], -1` before `mov eax, [esi+0x348]` in `998`, and emitting
  `fld [esi+0x380]; fadd [esi+0xf4]` in `815`.
- **Checked typed views + natural branch polarities**: removing raw `char *`
  offset macros and synthetic `goto`s, fixing `<= 0` vs `< 1` cutoffs, missing
  `++word_384` in `901 case 4`, `color_a/g/b` fade store order, and positive
  `if (alpha >= N) { ... } else { retire(); return; }` polarities on tail-merged
  cases closed all 29/29 owners.

## Previous milestone: all 12 remaining Object `+0x3C` action-entry roots exact

All twelve remaining Object primary-vtable `+0x3C` (`initialize_action_entry`)
roots in JP TH10.5 v1.06a are now canonically exact under standalone VC8 SP1
`/O2 /GS- /GR /EHsc /MT` (zero byte differences across all **89,252** callable
bytes and all **93,544** complete switch-payload bytes, covering every switch
table, remap table, alignment pad, and tail jump to `0x00596370`):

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

Key reusable VC8 `/O2` insights closing all twelve roots:

- **Checked typed views over raw `unsigned char *` offset macros**: removing
  `char *` aliasing barriers and explicit `float *const input` temporaries lets
  VC8 field-level CSE naturally emit `mov reg, edi; fld [reg]` across quantized
  trig calls (Patchouli, Yuyuko, Suika, Tenshi), restore `pop ebp` scheduling
  (Yukari), and recover native register allocation (Marisa).
- **Natural numeric `case` order without artificial cross-case `goto`s**: placing
  duplicate/shared cases in numeric order lets VC8 `TryTailMerge` fold identical
  arms automatically while advancing `c2.dll`'s round-robin register search
  pointer (`0x10D0F854`) identically to the original compile (Sakuya, Komachi,
  Youmu, Remilia, Reimu, Aya).

## Previous milestone: all 5/5 Fighter CPU `+0x58` action-policy roots exact

All five Fighter primary-vtable `+0x58` CPU action-policy roots in JP TH10.5
v1.06a are now canonically exact under standalone VC8 SP1
`/O2 /GS- /GR /EHsc /MT` (zero byte differences across all **80,524** callable
bytes and all **83,691** complete switch-payload bytes, covering all 33 switch
tables and 1,862 relocations):

| Character | Address | Callable B | Payload B | Tables | Match unit | Commit |
| --- | --- | ---: | ---: | ---: | --- | --- |
| Alice | `0x004F4B80` | 16,354 | 17,009 | 9 | `exact-first-alice-cpu-policy` | `a3637b5d` |
| Marisa | `0x004B4070` | 16,229 | 16,907 | 8 | `exact-first-marisa-cpu-policy` | `9130deb0` |
| Reimu | `0x0048D390` | 15,999 | 16,573 | 4 | `gpt-web-reimu-cpu-action-policy` | `0b71cd91` |
| Default (11 roster) | `0x005F1F80` | 15,910 | 16,541 | 6 | `gpt-web-default-cpu-action-policy` | `4bb6a057` |
| Aya | `0x006126E0` | 16,032 | 16,661 | 6 | `gpt-web-aya-cpu-action-policy` | `b75c42c0` |

Key patterns closing all five roots without `/LTCG` (natural C++ control flow
replacing synthetic `goto` labels, missing-`break;` fallthrough in nested
`switch (FRONT)` blocks, `do { ... } while (0)` in Reimu Phase 2, and
`case 414`'s `switch (FRONT)` exit structure in Default/Aya) are recorded in
[VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md).

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit gpt-web-aya-cpu-action-policy --compare --json
```

## Previous milestone: all 15/15 Fighter `+0x28` action-state roots exact

With `Yukari_dispatch_action_state_vslot28` (`0x0057B030`, commit `488f575e`),
every Fighter primary vtable `+0x28` action-state root in JP TH10.5 v1.06a is
now canonically exact under VC8 SP1 `/O2 /GS- /GR /EHsc /MT`, covering all
135 owned switch tables and zero byte differences against `resources/th105.exe`.

### Latest completed root: Yukari (`0x0057B030`)

`exact-first-yukari-action-state` reproduces [YukariActionState.cpp](../src/characters/YukariActionState.cpp)
and [YukariActionState.hpp](../src/characters/YukariActionState.hpp):

- Callable code `[0x0057B030, 0x00588F02)`: 57,042 bytes, 14,501 reachable
  instructions, zero alignment holes, SHA-256
  `7caa43b9c69087875de1d8db150434733ad7b8a0fbd0d7bd245ee288f3db5db3`.
- Complete nine-table switch payload `[0x0057B030, 0x005893B8)`: 58,248 bytes
  (144 destination words, 623 index bytes, 7 alignment bytes), SHA-256
  `8c76f4df41ea9627a161193cf132671508311cd6e04717a4314a7cb2390682af`.
- Relocations: 1,769 verified (889 REL32 calls across 32 targets, 880 DIR32
  fields). Owner audit: 122/122. Private reports:
  `build/yukari-root-work/{canonical,owners}.json`.

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-yukari-action-state --compare --json
scripts/repo-python scripts/audit-giant-action-owners.py --unit exact-first-yukari-action-state yukari-vslot28 build/match-units/ExactFirst_YukariActionState.obj --json
```

See the [Yukari note](YUKARI_ACTION_STATE_2026_10_28.md) and
[VC8 source-shape patterns](VC8_SOURCE_SHAPE_PATTERNS.md) for the `c2.dll:0x10B14E2A`
global constant-coloring findings (`CONST(0) -> EBP`, `CONST(1) -> EBX`).

### Completed Fighter `+0x28` roots (15/15)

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

All reusable compiler rules and iteration tooling for giant switch roots live in
[GIANT_ACTION_ROOT_PLAYBOOK.md](GIANT_ACTION_ROOT_PLAYBOOK.md) and
[VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md).

## Recent Object `+0x28` update root checkpoints (nonexact, no exact credit)

Four near-exact MI + typed-view patches are preserved cleanly under
`build/object-update-work/` (all verified `git apply --check` clean against
`main`, accompanied by `diff_{youmu,sakuya,aya,marisa,komachi}.py`), and
`KomachiObject` is updated directly on `main`:

- **YoumuObject `0x0053CEA0`** (`build/object-update-work/youmu-2hunk.patch`,
  25,944 B callable / 26,576 B payload): dropped from 494 hunks to **2 hunks /
  `+14 B`** (**28/29 cases exact**, 99.95% bytes). Sole remaining diff is `case
  930 c4` (`+0x628c`) not tail-merging into `case 901 c3/c4` due to
  `c2.dll:0x10B306C0` full-block `CanFoldBranch` skipping `saved_bytes`.
- **KomachiObject `0x005F9420`** (`exact-first-komachi-object-update`, on
  `main`): MI typed-view rewrite in
  [KomachiObjectUpdate.hpp](../src/characters/KomachiObjectUpdate.hpp) and
  [KomachiObjectUpdate.cpp](../src/characters/KomachiObjectUpdate.cpp) dropped
  callable size from `29,072 B` to `27,868 B` (`-6 B` vs `27,874 B` target;
  section tail `28,512 B` vs `28,520 B`; 14/28 cases `+0 B`, 7 cases 0 non-ESP
  hunks). Parked at `sub esp, 0x48` vs `0x40`: minimal VC8 SP1 probes proved
  standalone `/O2` never overlaps function-scope address-taken `float[3]` arrays
  with `qword` spills, whereas `/GL` + `/LTCG` with a visible non-escaping
  `spawn_unparented` does. See [Komachi note](KOMACHI_OBJECT_UPDATE_2026_10_25.md).
- **SakuyaObject `0x004E0D30`** (`build/object-update-work/sakuya-5hunk.patch`,
  28,985 B): 5 hunks (includes 2 `0xf0 -> 0xf8` sites).
- **AyaObject `0x0061A290`** (`build/object-update-work/aya-11hunk.patch`,
  19,522 B): 11 hunks (down from `18/34` / `+196 B`; has `0xf0 -> 0xf8` sites).
- **MarisaObject `0x004BBE00`** (`build/object-update-work/marisa-35hunk.patch`,
  48,771 B): 35 hunks / `+7 B` (19 `fld`/`fadd` operand swaps + `0xf0 -> 0xf8`).
- **AliceObject `0x004FCAB0`** (`gpt-web-alice-object-vslot28-full-root`, commit
  `f795970a`): clean typed view [AliceObjectUpdate.hpp](../src/characters/AliceObjectUpdate.hpp)
  and [AliceObjectUpdate.cpp](../src/characters/AliceObjectUpdate.cpp), 38/40
  exact owners, 63,218/63,248 bytes (99.95%), first mismatch `+21,593`
  (`0x00501F09`). See [AliceObject note](ALICE_OBJECT_UPDATE_2026_10_28.md).

## Next useful action

Choose the next high-value target cluster from the canonical ledgers and verify
each function with strict zero-difference comparison before granting exact
credit:

- **Roster Object `+0x28` update roots (6/15 exact: Remilia, Yuyuko, Iku,
  Yukari, Tenshi, Patchouli).** Next highest-value standalone-solvable targets:
  1. Convert the remaining zero-`0xf0 -> 0xf8` roots:
     `SuikaObject` (`0x005B0460`) and `ReimuObject` (`0x00496540`), then
     `UdongeObject` (`0x005D46C0`).
  2. Revisit the harder LTCG / `0xf0 -> 0xf8` / allocator-tie tier
     (`YoumuObject`, `AliceObject`, `SakuyaObject`, `AyaObject`,
     `MarisaObject`, `KomachiObject`).

  The workflow that closed Yuyuko, Iku, and Yukari:
  - Convert macros mechanically with
    `build/object-update-work/tools/convert2.py` and a per-root field map
    (`yukari_map.py` and `iku_map.py` are examples). Reformat with `pretty.py`.
  - Diff per case with `casediff.py`. `REGNORM=1` normalizes registers;
    `CONSTNORM=1` also hides constant-register coloring. Check real jump
    targets with `rawdiff.py`.
  - Derive the `switch_payload` contract with `payload_contract.py`. Check its
    map sizes against the validator, since alignment padding can end in
    `00`.
  - Apply the [Playbook Section 7](GIANT_ACTION_ROOT_PLAYBOOK.md#7-roster-object-0x28-update-roots-reusable-workflow--lessons)
    checklist. A build takes about 4 seconds, so try one edit per build.
- **Remaining Fighter input-policy (`+0x50`) and control roots** (check for raw
  `char *` offset macros and out-of-order/goto cases per
  [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md)).
- **Remaining scene, UI, audio, and LTCG clusters** (see parked residuals in
  [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md#parked-residuals-tried-still-nonexact)
  and open private contexts in [ARTIFACTS.md](ARTIFACTS.md#private-inputs-still-in-use)).
