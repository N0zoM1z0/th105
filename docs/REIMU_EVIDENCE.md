# Reimu root functions

Four of the five large Reimu roots are now 100% canonically exact under
standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`; only Object action state
(`0x00496540`) remains nonexact (at 42/43 cases exact, 6 hunks left).

| Function | Address, bytes | Status | Source | Unit / note |
| --- | --- | --- | --- | --- |
| Action state (vslot 0x28) | `0x00478FA0`, 81,550 (82,924 envelope) | **exact** | `ReimuActionStateRoot.cpp` | `neon-reimu-action-state-root` (`473165f6`) |
| Action initializer (vslot 0x3C) | `0x00491C40`, 3,785 (4,738 envelope) | **exact** | `ReimuActionInitialization.cpp` | `exact-first-reimu-action-initialization` ([note](REIMU_ACTION_INITIALIZATION_2026_10_25.md)) |
| CPU policy (vslot 0x58) | `0x0048D390`, 15,999 (16,573 envelope) | **exact** | `ReimuCpuActionPolicy.cpp` | `gpt-web-reimu-cpu-action-policy` (`0b71cd91`) |
| Object initializer (vslot 0x3C) | `0x004A1CE0`, 4,892 (5,440 envelope) | **exact** | `ReimuObjectActionEntry.cpp` | `gpt-web-reimu-object-action-entry` (`7e1d1c14`) |
| Object action state (vslot 0x28) | `0x00496540`, 46,138 (47,008 envelope) | nonexact (6 hunks) | `ReimuObjectActionStateStaging.cpp` | `gpt-web-reimu-object-action-state` (`23b34e8b`) |

## Action state `0x00478FA0` (exact)

`Reimu_dispatch_action_state_vslot28` matches the complete 81,550-byte callable
and 82,924-byte switch envelope (`0x00478FA0..0x0048D38C`, 11 switch tables,
2,477 relocations) in standalone VC8 SP1 COFF (`neon-reimu-action-state-root`).
Key VC8 `c2.dll` patterns recovered here (post-switch
`advance_frame_and_dispatch()` with `break;`, `TailMerge` `saved_bytes`
separation of `214`/`404`, and `signed char` direction on
`spawn_owned_object_via_manager`) are documented in
[VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md) and
[GIANT_ACTION_ROOT_PLAYBOOK.md](GIANT_ACTION_ROOT_PLAYBOOK.md).

## CPU policy `0x0048D390` and Object initializer `0x004A1CE0` (exact)

- `ReimuCpuActionPolicy.cpp` (`gpt-web-reimu-cpu-action-policy`, commit
  `0b71cd91`) matches all 15,999 callable bytes and the 16,573-byte switch
  envelope (4 tables). Its wall predicates use ordered float forms; see
  [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md).
- `ReimuObjectActionEntry.cpp` (`gpt-web-reimu-object-action-entry`, commit
  `7e1d1c14`) matches all 4,892 callable bytes and the 5,440-byte switch
  envelope (8 tables; the 548 bytes of switch metadata belong to `0x004A1CE0`).

## Object action state `0x00496540` (nonexact, 42/43 cases exact)

- Complete target ownership covers the 46,138-byte callable (`0x00496540`
  through its 6,282-byte remote chunk) and 47,008-byte switch payload (22
  tables, 200-byte primary remap). See
  [ReimuObject switch and remote ownership](REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md).
- Commit `23b34e8b` restored `CharacterObjectRuntime::advance_state_six_counter_conditional`
  (`0x004963A0`, 66/66 exact) back into `src/characters/CharacterObjectRuntime.cpp`
  (`cross-v106a-character-object-runtime`) and reduced `0x00496540` from 501
  hunks down to **6 hunks (42/43 cases exact)**:
  - `case 848`: splitting the combined `||` owner check into three separate
    `if (...) { _root_state.state_364 = 1; return; }` statements triggered
    `lea edi, [ecx - 2]; push edi; mov [esi+0x364], di` (0 hunks).
  - `case 808` / `case 900`: flipping `if (alpha <= 15) { --state_330; return; }`
    to `if (alpha > 15) { alpha -= 15; phase = 0; } else { --state_330; return; }`
    reversed the `y += vy` tail-merge host so `808` jumps to `900` (`0x49ceab`,
    both 0 hunks).
  - `case 800` / `case 858`: splitting `case 800`'s combined entry guard into
    two `if` statements shifted global `RedunLoad` constant-init order and
    snapped `case 858` (`0x49baa2`, `lea ebx, [ebp + 3]`, 0 hunks).
  - `case 901` `case 0`: caching `float *params = reinterpret_cast<float *>(copied_words_340);`
    restored `fld [eax+4]; fadd [esi+0x370]` (`0x49ceed`, 0 hunks).
  - `case 900` / `case 908`: removing the synthetic `CharacterObjectEffectEmitter *const emitter`
    alias snapped `case 908` (`0x4a076a`, 0 hunks).
- **Remaining 6 hunks (all in `case 817`)**:
  - `0x00498CEB`: `mov edi, 1` vs `lea edi, [ebx + 1]` (`RedunLoad`).
  - `0x004993A9` vs `0x0049984F`: `call 0x4351C0` (`advance_frame_and_dispatch`)
    basic-block placement inside `case 817` (persisted across subset bisection,
    pure-MI trials without `_root_state`, and a `/GL /LTCG` link control).
