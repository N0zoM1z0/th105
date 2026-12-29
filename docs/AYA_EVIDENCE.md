# Aya root functions

All five large Aya roots are now 100% canonically exact under standalone VC8 SP1
`/O2 /GS- /GR /EHsc /MT`.

| Function | Address, bytes | Status | Source | Unit / note |
| --- | --- | --- | --- | --- |
| Action state (vslot 0x28) | `0x00602250`, 65,601 (66,704 envelope) | **exact** | `AyaActionState.cpp` | `exact-first-aya-action-state` (`c640faf9`) |
| CPU policy (vslot 0x58) | `0x006126E0`, 16,032 (16,661 envelope) | **exact** | `AyaCpuActionPolicy.cpp` | `gpt-web-aya-cpu-action-policy` (`b75c42c0`) |
| Object initializer (vslot 0x3C) | `0x0061F0B0`, 4,531 (4,859 envelope) | **exact** | `AyaObjectActionEntry.cpp` | `gpt-web-aya-object-action-entry` (`7e1d1c14`, [entry ABI note](AYA_ENTRY_SEQUENCE_WORD_ABI_2026_10_19.md)) |
| Object action state (vslot 0x28) | `0x0061A290`, 19,522 (19,992 payload) | **exact** | `AyaObjectActionState.cpp` | `gpt-web-aya-object-vslot28-full-root` (`d9973c69`) |
| Control mode (vslot 0x5C) | `0x00616800`, 1,726 (2,004 payload) | **exact** | `AyaControlMode.cpp` | `gpt-web-aya-control-mode` (`a1b398ab`, [control mode note](AYA_CONTROL_MODE_2026_10_24.md)) |

## Action state `0x00602250` (exact)

`Aya_dispatch_action_state_vslot28` matches the complete **65,601**-byte
callable (`[0x00602250, 0x00612291)`, 16,856 reachable instructions, 107/107
exact owners, 8-byte aligned frame `0x3E8`) and **66,704**-byte switch envelope
(`[0x00602250, 0x006126E0)`, 3 compact byte-index tables of 33/27/48 entries
with 584 index bytes, 4 direct jump tables of 4/4/4/8 entries, original
`8d4900`/`90`/`8bff` alignment padding, and 2,133 relocations across 33 direct
call targets) under VC8 SP1 `/O2 /GS- /GR /EHsc /MT` in
`exact-first-aya-action-state`
([AyaActionState.cpp](../src/characters/aya/AyaActionState.cpp)):

- **Callable SHA-256**: `04c7620574e00d6f05bb615a095188ee2c60e94cc9d94dbad2eed56b92ab7fd5`
- **Envelope SHA-256**: `42401b4701e475fbaab7d19a542aec6edbe503082a2a0dc2a2e22407e71903a3`
- **Key VC8 shapes proven**: the real `Aya` and `Character` layouts;
  `unsigned int` button counters (`0x6bc`/`0x6c0`/`0x6c4` `> 0`);
  inline `ORBIT_SPAWN` args in `740` (preventing
  `mov al` CSE); hoisted `float base;` + per-loop `for (float counter = 0.0f; ...)`
  in `720`/`721` (matching VC8's LIFO weight-sorted `esp+0x20`/`esp+0x10` stack
  packing across 14 cases); and `float dx` in `AIM_SHORT()`, with both
  coordinates read through one opponent pointer. This preserves action 529's
  `fld [esp+0x70]; fadd [esi+0xf0]` after moving the root onto
  `Aya::update_slot_28`. See
  [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md) and
  [GIANT_ACTION_ROOT_PLAYBOOK.md](GIANT_ACTION_ROOT_PLAYBOOK.md).

The superseded nonexact checkpoint log `AYA_ACTION_STATE_2026_10_28.md` and
unused `AyaActionState.hpp` were removed; Git history retains them.

## Object action state `0x0061A290` (exact)

`AyaObject::update_slot_28` (`gpt-web-aya-object-vslot28-full-root`,
[AyaObjectActionState.cpp](../src/characters/aya/AyaObjectActionState.cpp)) now matches
all **19,522** callable code bytes and all **19,992** switch-payload bytes
(7 switch tables, 67 table entries, 199 index bytes, zero byte differences)
under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`:

- **Callable SHA-256**: `18c813a20cea427b2c3577e2612e3f2e949a191ee2496dc9204331758bebb895`
- **Payload SHA-256**: `a33b642dd03ba8a268fa5fd31aa6566d9de29b722201b679ecd5a02c0a55fa9f`

Key source shapes that closed the root to 100% canonical equality:
- **Typed retirement (`CObjectBase::retire()` at `+0x330`)** and typed BGRA
  fields (`color_blue` through `color_alpha` in
  [AnimationObjectBase](../src/battle/animation/AttackObject.hpp)): removing
  raw `char *` aliasing barriers restored `sequence_index` CSE, fixed
  `case 903 c2/c3/c8` fade scheduling, and snapped the `case 861 -> 826`
  196-byte tail merge.
- **Byte-width direction ABI on `0x00435240`** (`unsigned char direction`) and
  direct float/double types closed `case 850`, `case 851`, `case 817`, `case 900`,
  and `case 990` stack-slot packing. The effect calls now use
  `AnimationObject::emit_effect`, and all spawns except action 811 use
  `CharacterObjectEx::spawn_unparented_related_object`. Using the shared
  signature in 811 would reverse the x87 operands of action 817's rotation
  update: `0x0061B2DD` loads `rotation_z`, and `0x0061B2EB` adds
  `work_float_0`.
- **Merged OOB + timer guard in `case 903 c9` + shared post-switch
  `advance_frame_and_dispatch()` tail for `case 903` and `case 980`**: merging
  `case 903 c9`'s `if (OOB || sequence_time >= 60) { retire(); return; }`
  and routing `case 903` and `case 980` via `break;` to a post-switch
  `if (advance_frame_and_dispatch()) retire();` (while keeping `case 807`/`815`/`862`
  early `select_sequence(2); return;` paths returning directly and inverting
  `case 815`'s `< 520 || > 524` range guard) kept `case 815`/`816` exact and
  aligned all 4 `case 903 c9` exit branches to `0x0061a42c` (`109` jumps to
  `0x61a359` and `13` jumps to `0x61a42c`).

The partial object-action scaffold and its last receiver overlay were
removed after the complete root took over both the native and comparison
builds. The action 811 call shape remains in the real root.

A later trial using the ordinary byte-parameter spawn confirmed the same
first mismatch at `0x0061B2DF`. Reordering the sum, naming the angle
before reading alpha, and factoring the shared 817/822 fade into an
inline helper all emitted the same candidate body. Neither facing cast
affected the result. Restoring the existing call shape matched the full
root again. See `build/semantic/aya-typed-811-*`; a new trial needs
evidence beyond a spelling change to the addition.

## CPU policy `0x006126E0` and Object initializer `0x0061F0B0` (exact)

- `AyaCpuActionPolicy.cpp` (`gpt-web-aya-cpu-action-policy`, commit `b75c42c0`)
  matches all 16,032 callable bytes and the 16,661-byte switch envelope (6
  tables).
- `AyaObjectActionEntry.cpp` (`gpt-web-aya-object-action-entry`, commit
  `7e1d1c14`) matches all 4,531 callable bytes and the 4,859-byte switch
  envelope (1 table).
