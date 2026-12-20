# Reimu root functions

All five large Reimu roots match under standalone VC8 SP1, including
object action state `0x00496540` on `ReimuObject::update_slot_28`.

| Function | Address, bytes | Status | Source | Unit / note |
| --- | --- | --- | --- | --- |
| Action state (vslot 0x28) | `0x00478FA0`, 81,550 (82,924 envelope) | **exact** | `ReimuActionStateRoot.cpp` | `neon-reimu-action-state-root` (`473165f6`) |
| Action initializer (vslot 0x3C) | `0x00491C40`, 3,785 (4,738 envelope) | **exact** | `ReimuActionInitialization.cpp` | `exact-first-reimu-action-initialization` ([note](REIMU_ACTION_INITIALIZATION_2026_10_25.md)) |
| CPU policy (vslot 0x58) | `0x0048D390`, 15,999 (16,573 envelope) | **exact** | `ReimuCpuActionPolicy.cpp` | `gpt-web-reimu-cpu-action-policy` (`0b71cd91`) |
| Object initializer (vslot 0x3C) | `0x004A1CE0`, 4,892 (5,440 envelope) | **exact** | `ReimuObjectActionEntry.cpp` | `gpt-web-reimu-object-action-entry` (`7e1d1c14`) |
| Object action state (vslot 0x28) | `0x00496540`, 46,138 (47,008 envelope) | **exact** | `ReimuObjectActionState.cpp` | `gpt-web-reimu-object-action-state` ([ownership and switch evidence](REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md)) |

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

The charged B shots in actions 400, 401, 404 and 406 use the real animation
base for both random-range calls. See [the receiver fold](SEMANTIC_HISTORY.md#reimus-random-range-calls-use-the-animation-base) for
all eight relocations and the separate native LTCG calling convention.

## CPU policy `0x0048D390` and Object initializer `0x004A1CE0` (exact)

- `ReimuCpuActionPolicy.cpp` (`gpt-web-reimu-cpu-action-policy`, commit
  `0b71cd91`) matches all 15,999 callable bytes and the 16,573-byte switch
  envelope (4 tables). Its wall predicates use ordered float forms; see
  [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md).
- `ReimuObjectActionEntry.cpp` (`gpt-web-reimu-object-action-entry`, commit
  `7e1d1c14`) matches all 4,892 callable bytes and the 5,440-byte switch
  envelope (8 tables; the 548 bytes of switch metadata belong to `0x004A1CE0`).

## Object action state `0x00496540`

The current source uses the genuine `ReimuObject` and `Reimu` fields.
[The complete match](REIMU_OBJECT_ACTION_SWITCH_2026_11_23.md#complete-match-801-and-811-share-a-retire-tail)
resolved the earlier tail placement. The notes below describe intermediate
nonexact comparisons before that fix.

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

## Complete-root controls and immediate shortening (2026-12-02)

At this intermediate checkpoint, the `gpt-web-reimu-object-action-state`
COFF payload was 47,012 bytes against the 47,008-byte target. The normalized
case diagnostic retains the six-hunk result above; the owner audit also shows
branch/table displacement and alignment differences caused by code movement.
The complete receipt is `build/reimu-tail-work/baseline.json`.

For 817's sequence-6/7 counter branch, reversing the `if`/`else` or exiting
the first arm with `break` leaves the wrong footer host. Moving 6/7 after 9
shortens the payload to 46,992 bytes and changes other shared tails. Byte-width
spawn formals, a float-typed copied-parameter pointer and an unsigned lifetime
view do not repair 817. Rewriting its two 14-shot loops as forward `for` loops
reaches 47,008 bytes but retains 817's differences and changes 869/901 FADD
order and a 908 shared tail. All controls were discarded.

The target uses two packet homes: the initial parented
requests at `498DC9` and `49962A` use steady-ESP offsets `0x84` and `0x78`.
The current two-array source preserves both homes.

Hardware breakpoints in the pinned SP1 C2 now capture the immediate rewrite.
The Microsoft public PDB names `10B9F040` as `MscClean` and `10C57820` as
`MdmShortenLoadImmedWithReg`; earlier notes call this area `RedunLoad`.
For this root, the latter receives a MOV tuple (`op=1`), immediate 1, known
EBX value 0 (`RegSym[4]`) and destination EDI (`RegSym[8]`). It returns success
with an effective-address tuple (`op=12h`), producing `lea edi,[ebx+1]`.
Native `498CE6..498CEB` instead has `xor ebx,ebx; cmp eax,9; mov edi,1`.

Reproduce the read-only hardware trace with
`scripts/repo-python build/reimu-tail-work/trace.py`; inputs and output are
`shorten.gdb` and `shorten-trace.txt` in that directory. It uses the same pinned
compiler and local Wine prefix as the BGM alignment trace. No compiler code or
data is modified. The remaining question is how the original source/context
ordered or constrained these constant initializations before cleanup, together
with the footer host. Repeating equivalent source spellings does not answer it.

Tracing `AvoidAirlocks` / `GetEnterInsertPoint` (`10B581F0` / `10B58500`)
now places the order earlier than register allocation: both 0 and 1 are moved
into the 817 dispatch block before its comparison, with 0 inserted first.
The insertion-point trace for 1 already contains the -1, 0 and 2 enterloads.
The local boolean entry-guard control is byte-neutral; a normal status-returning
helper is not inlined and introduces a nonnative call. Neither is retained.
The bounded trace is `build/reimu-tail-work/enter-trace.txt`, produced by
`trace-enter.py` and `enter.gdb` there; opcode names come from the pinned C2
`TupOpcodeName` table at `10CEB3D8`.
