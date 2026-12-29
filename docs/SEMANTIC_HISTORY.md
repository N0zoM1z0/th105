# Semantic reconstruction history

Append-only records of accepted semantic batches, in the format described in
[SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md#batch-record). Current
declarations live in the linked sources; exact status lives in the ledgers.

### Battle difficulty and stage — 2026-12-17

Question: what are the battle-wide globals at 0x006FA894 and 0x006FA88F,
which the sources reached through eight names?

Observed:
- 0x006FA894 is a dword with two writers, both copying `MatchSetup` +0x00:
  battle setup (0x00472110) and battle initialization (0x00470880). Every
  path that fills `MatchSetup` +0x00 takes `GameConfig` +0x64: match runtime
  preparation (0x0043AC60), character select entry and scenario select. The
  config menu's first row edits `GameConfig` +0x64 as one of four choices
  (clamped to 0..3, default 1, drawn as EASY/NORMAL/HARD/LUNATIC), and
  scenario select draws and changes the same value beside "Difficulty".
  160 instructions read 0x006FA894 (IDA; the ledger scan finds 151, the other
  nine sit in detached chunks of Reimu's object and Sakuya's action-state
  functions); they are character action and AI paths that branch on the
  values 0..3.
- 0x006FA88F is a byte with one writer, `BattleObjectManager::publish_stage`
  (0x00467850), which stores its stage argument. Its 16 readers select
  stage-specific behaviour: the weather effect category, Tenshi's
  stage-5 effects, the stage-6 system commands and the round transition.
- The sources declared 0x006FA894 as `g_match_identifier`,
  `g_aya_action_match`, `g_sakuya_action_match` and `g_update_selector`, and
  0x006FA88F as `g_battle_transition_mode`, `g_stage_music_mode`,
  `g_tenshi_weather_selector` and `g_update_mode`; six link bindings joined
  the names.

Names:
- `g_battle_difficulty` (behavioral role), `MatchSetup::difficulty` and
  `GameConfig::difficulty` (behavioral role; the values are the four
  difficulty levels).
- `g_battle_stage` (behavioral role: the stage id the battle object manager
  publishes). The stage numbering itself is not named in this batch.
- The six link bindings are removed. Two address-named relocation rows of
  the Tenshi object unit (`_tenshi_object_update_006fa88f`/`…894`) and a
  duplicate 4-byte row for the stage byte are folded into the owners' rows.

Layout: `offsetof(GameConfig, difficulty) == 0x64` already asserted;
`MatchSetup::difficulty` is the first member of the asserted 0x50-byte
record.

Oracles: `verify-exact-units.py --all --jobs 12`: 810 units, 1,729
functions exact. The game relinks with 1,591 bindings (six fewer); the vtable
audit, the binding audit (all 1,591 at their target addresses) and the PI
audit of a relocatable relink pass. The renames change no code, so no runtime
trace was needed.

### Animation and attack object state — 2026-12-17

Question: what do the shared fields of every animated battle object
(`AnimationObject`, 0x000–0x158) and of every attacking object
(`AttackObject`, 0x158–0x330) hold? Fighters and character objects derive
from `AttackObject`; effect objects only from `AnimationObject`.

Observed:
- `AnimationObject::prepare_render_transform` (0x0043A5E0 family in
  `AnimationRenderTransforms.cpp`) scales the sprite by +0x11C/+0x120,
  rotates it by +0x124/+0x128/+0x12C (z multiplied by the facing sign),
  moves the scale and rotation center by +0x108/+0x10C, and translates by
  +0xEC/+0xF0; +0x104 is the ±1 facing; when +0x134 is set the position is
  used without the battle-layout transform, and `render_to_battle_scene`
  draws only while +0x135 is set and subtracts +0x138 from y.
  `render_color_mode` switches on +0x114 (0 plain, 1 grayscale, 3/4 tint,
  5 grayscale tint) and reads the tint bytes at +0x118.
- The sequence virtuals in `AnimationSequenceVirtuals.cpp` keep the action
  id at +0x13C, the sequence index at +0x13E, the frame index at +0x140, the
  frame timer at +0x142 against the frame duration at +0x14C, and clear
  +0x144 whenever the sequence changes; +0x148 is the sequence frame count,
  +0x15C the current sequence block and +0x160 the action-to-sequence tree.
- Object spawn (`RosterObjectSpawns.cpp`) stores the manager's fighter at
  +0x168, the caller's related object at +0x16C and that object's +0x170,
  which for a fighter is the opponent.
- Fighter initialization sets +0x174 and +0x176 to 10000; the damage
  formula in `HitScalars.cpp` scales by +0x174/+0x176 of the target; round
  resolution grades the damage accumulated at +0x178 (reset each round).
  The same formula indexes the owner's skill-level table at +0x604 with
  +0x17C.
- Collision outcomes write a result code to +0x180 and decrement the
  remaining-hit count at +0x184 from the snapshot at +0x1A0; +0x186 receives
  the frame's hit-stop and the update returns early while it is nonzero;
  +0x18C/+0x190 receive the frame's knockback and become the velocity on
  landing. `CollisionPreparation.cpp` snapshots health, result, remaining
  hits, frame, sequence, action and facing at +0x198…+0x1AE and counts the
  attack boxes (+0x1AF, the group that has rotation descriptors) and hurt
  boxes (+0x1B0).

Names: `position_x/y`, `velocity_x/y`, `acceleration_x/y`, `facing`,
`center_x/y`, `color` with `color_blue/green/red/alpha`, `color_mode`,
`tint` with its channels, `scale_x/y`, `rotation_x/y/z` (behavioral role);
`screen_space`, `render_to_battle`, `battle_y_offset`, `current_action`,
`sequence_index`, `frame_index`, `frame_timer`, `sequence_time`,
`sequence_frame_count`, `frame_duration`, `collision_frame`,
`sequence_block`, `action_tree`, `wave_handles`, `owner_fighter`,
`related_object`, `opponent`, `health`, `max_health`, `round_damage`,
`skill_index`, `collision_result`, `remaining_hits`, `hit_stop`,
`hit_velocity_x/y`, `prepared_*`, `attack_box_count`, `hurt_box_count`.
`current_action`, `owner_fighter` and `related_object` avoid the names of
locals and parameters already in scope. Kept neutral: +0x130 (the owner's
texture-handle list pointer and the `EventSubobject130` call target share
it), +0x14A, +0x14E. Effect objects keep their own names from +0x158 on.

Layout: the `AnimationSpriteState` assertions now name `position_x`,
`facing`, `scale_x` and `color_alpha`; the 16 bytes at +0xF0 became the
velocity and acceleration floats.

Oracles: the 386 exact units the change reaches replay exact. The game
compiles and links, and every one of the 6,786 functions of a relocatable
relink has a byte-identical body (relocations masked) in the relink made
before the batch (`scripts/semantic/compare_game_code.py`).

Pitfalls: a local such as `double facing = facing_104;` captures the renamed
member silently; four units caught it. Rename such locals first; the
`rename_members.py` clash report lists the files to check. Views with an
accessor method of the new name (`int facing()`) fail to compile.

### Weather state — 2026-12-18

Question: what are the battle globals at 0x006FA880, 0x006FA884,
0x006FA88C and 0x006FA890, which the sources reached through nine names?

Observed:
- `set_weather` (0x00435CE0, formerly `select_pair_mode_434780`) stores its
  argument to 0x006FA884 and 0x006FA880, replacing 14 by a random value
  below 14 in 0x006FA880; with its flag set it first calls
  `announce_weather` (0x00434E90), which stores the id to 0x006FA890, shows
  the id's name label and sets the background event. `announce_weather_forecast`
  (0x00434E40) stores to 0x006FA884 and shows a second label of the same id.
- `CBattleManager::update_weather_timer` (0x00472A70, formerly
  `update_event_timer`): while 0x006FA880 is 16 the word at 0x006FA88C counts
  up, a random forecast is announced at 499 when none is pending, and at 999
  `set_weather(forecast)` starts it; otherwise the word counts down every
  other frame and `set_weather(16)` ends the weather at 0. The info HUD
  draws the word divided by 10; practice mode pins it at 999 and cycles
  0x006FA880 modulo 14.
- Every fighter copies 0x006FA880 into +0x4B8 at initialization; character
  code branches on that copy and on the global.

Names: `g_weather` (current weather, 16 for none), `g_weather_forecast`,
`g_weather_timer`, `g_announced_weather`; `set_weather`,
`announce_weather`, `announce_weather_forecast`, `update_weather_timer`.
The weather ids themselves are not named in this batch. Three link bindings
and two duplicate relocation rows go away.

Oracles: 389 affected units replay exact. Four non-exact game functions
compile with a different instruction order once the aliases are one symbol
(the compiler can now see that two names were one object); every other
function body is unchanged.

### Fighter gauges, combo and weather copy — 2026-12-18

Question: which fighter fields hold the spirit gauge, the time stop, the
combo counters, the damage multipliers and the weather copy?

Observed:
- Initialization sets +0x482 and +0x484 to 1000; `adjust_counter_482(200,
  120)` spends 200 of +0x482 and sets the regeneration delay +0x486, which the
  shared update counts down; guard crush lowers +0x484 by 200
  (`consume_counter_484_steps(1)`); practice mode writes +0x482 as the
  configured number of orbs times 200. +0x482 is the spirit gauge, +0x484
  its maximum.
- Moves set +0x48A to 40 or 60 on their activation frame; continuity copies
  it to +0x48C, and every fighter and object update returns early while the
  opponent's +0x48C is nonzero.
- The combo HUD shows +0x498 (capped at 99), +0x49A and +0x49C; hits add the
  forwarded hit count and damage to the attacker's +0x498/+0x49A and copy the
  target's +0x4A2 into +0x49C; +0x4A2 accumulates each frame's limit
  increment. The damage formula multiplies by the attacker's +0x494 and
  lowers it per flag in +0x491.
- +0x49E is set to 0x4000 on guard crush, counts down, and must be zero for
  an airborne fighter in a hit state to recover.
- The shared update resets +0x4BC and +0x4C0 to 1.0 every frame, character
  buffs multiply them (Udonge raises +0x4BC and lowers +0x4C0, Tenshi and
  Suika lower +0x4C0), and the damage formula multiplies the attacker's
  +0x4BC by the target's +0x4C0.
- Initialization copies `g_weather` into +0x4B8.

Names: `spirit`, `max_spirit`, `spirit_regen_delay`, `pending_time_stop`,
`time_stop`, `combo_hits`, `combo_damage`, `combo_limit`, `limit`,
`combo_rate`, `combo_modifiers`, `untech_time`, `attack_multiplier`,
`damage_taken_multiplier`, `weather`, `player_index`; the attack-object
names of the previous batch now also cover the collision and render views
that the first pass had to skip.

Oracles: the game builds and every function body is identical to the
previous relink; the 11 affected units whose sources the game link does
not compile replay exact.

### Character object links — 2026-12-18

Question: what are the fields that every character object adds after the
attack state (+0x330…+0x364)?

Observed: `CObjectBase` sets +0x330 to 1 and the object managers erase
objects whose +0x330 is zero; objects retire themselves by decrementing it.
The pool stores the acquired handle at +0x334. Spawn (`RosterObjectSpawns.cpp`)
stores the call's draw-layer byte at +0x33C, allocates and copies the call's
parameter array to +0x340, the manager's fighter to +0x348, the parent object
to +0x34C, and appends the new object to the parent's deque at +0x350. Object
code reads +0x340 as float parameters (angles, radii), follows +0x34C to its
parent and +0x348 to its character, and flips +0x33C between 1 and -1.

Names: `active` (also the same flag of effect objects and the scenario
result resource), `pool_handle`, `draw_layer`, `spawn_params`,
`owner_character`, `parent_object`, `child_objects`. The per-action work
fields from +0x364 stay to be named.

Oracles: every game function body is unchanged; the four affected units
outside the game link replay exact.

### Sprite state member — 2026-12-18

The `AnimationSpriteState` subobject that every animated object carries at
+0x4 (`AnimationObjectBase::effect_000`, the views' `sprite_004` and the
object views' per-character `motion_004` overlays of it) is now
`sprite_state` everywhere, so its fields read `sprite_state.position_x`,
`sprite_state.scale_x` and so on. The same name `sprite_004` on menu and
scenario sprites (a `CSprite`) is untouched. Oracles: every game function
body is unchanged; the six affected units outside the game link replay exact.

### Flat animation state, named attack state — 2026-12-18

Question: can the animation and attack state be addressed the way the
views address it, as plain members of the object?

- `AnimationObjectBase` now declares the sprite and its transform fields
  directly instead of holding an `AnimationSpriteState` member; the layout,
  the constructor and every function body are unchanged, and code reads
  `position_x` instead of `sprite_state.position_x`. `AnimationSpriteState`
  stays as the description of the same layout for views that reach it from
  outside an object.
- `AttackObject` keeps `AttackObjectState` as a member, renamed from
  `state_158` to `attack_state`. Flattening it changes the exact constructor
  at 0x0045FA30: with the stores in the constructor body (directly
  or through a forced-inline member function) the compiler sinks the vptr
  store below them, while the target stores the vptr first, as the member's
  inlined constructor does. Base-class forms are ruled out because they add
  an RTTI base the target does not have.

Oracles: every game function body is unchanged; the six affected units
outside the game link replay exact. `compare_game_code.py` now splits a
function at alignment padding, because a reordered link can place unnamed
library code (the head of `_strchr`) after a named function.

### Rejected: fighter work area as arrays — 2026-12-18

Question: should the fighter work area (+0x730…+0x75A: five shorts, five
floats, eleven bytes) be declared as arrays?

Observed: `FighterSparseReset` (0x00460200 family) clears all of it slot by
slot, and the event handlers and action roots use each slot for their own
counter, timer or flag. Rewriting the 69 views as `action_counters[5]`,
`action_values[5]` and `action_flags[11]` compiled, but four action roots
changed, among them the exact `Alice_dispatch_action_state_vslot28`
(0x004E9F50) and `Yuyuko_dispatch_action_state_vslot28` (0x0055D850): VC8
weights an array element differently from a scalar member when it orders
x87 operands, so `x * field_744` and `x * action_values[2]` schedule
differently. The original declares these slots as scalar members.

Result: reverted. The slots keep scalar declarations; their names remain
open (each action gives them its own meaning). `compare_game_code.py` now
also masks calls in code that follows an embedded switch table.

### Card gauge, hand and spirit orbs — 2026-12-18

Question: what do +0x558, +0x55A, +0x55B, +0x4D0 and the spirit helpers do?

Observed:
- `Fighter::add_card_gauge` (0x0045CED0) adds to +0x558 capped at 500 while
  +0x55A is below +0x55B, at two thirds of the amount two short of +0x55B and
  half one short. `reduce_card_gauge` (0x0045D510) subtracts, and when the
  gauge is short it takes 500 back with one entry of the deque at +0x55C
  (advancing it) or clears the gauge. `charge_card_gauge` (0x00478DF0) adds
  the value times +0x4D0, halved with four or more entries and times 0.66
  with three. Initialization sets +0x55B to the selected card count.
- `consume_spirit` (0x0046BF30, formerly `adjust_counter_482`) spends spirit
  and sets the regeneration delay; `crush_spirit_orbs` (formerly
  `consume_counter_484_steps`) lowers the maximum spirit by 200 per step and
  clamps the spirit to it, and continuity restores it by 200 over time.

Names: `card_gauge`, `hand_count`, `hand_size`, `card_gain_multiplier`,
`max_spirit` (the Fighter overlay's last unnamed spirit field),
`add_card_gauge`, `reduce_card_gauge`, `charge_card_gauge`,
`consume_spirit`, `crush_spirit_orbs`.

Oracles: every game function body is unchanged; the 39 affected units
outside the game link replay exact.

### Fighter input, landing slide and category — 2026-12-18

Observed: `update_input_4631c0` copies the bound input source's axes into
+0x6B4/+0x6B8 and its four button hold counts into +0x6BC…+0x6C8; +0x6CC is
the A+B chord (the smaller of the two counts when they differ by less than
two frames, or a dedicated key) and +0x6D0 the B+C chord. It records, for
each button, the hold count at the frame it is released in +0x6F4…+0x708.
+0x6D4 holds the previous frame's input record. Moves treat
`facing * horizontal > 0` as forward and `vertical > 0` as crouch, check the
D count to keep flying and dashing, and clear their per-action flag when B
or C is released. Landing actions set +0x47E, and while it is set the
horizontal speed decays by 0.5 per frame until it reaches zero. The
constructor copies the setup's fighter category into +0x72C.

Names: `input_binding`, `input_horizontal`, `input_vertical`, `input_a` …
`input_d`, `input_ab`, `input_bc`, `previous_input`, `released_a` …
`released_bc`, `landing_slide`, `fighter_category` (the category values are
not named here).

Oracles: every game function body is unchanged; the affected units outside
the game link replay exact.

### Effect object state — 2026-12-18

Observed: effect objects (`EffectObjectBase` and its four RTTI classes) put
`CObjectBase` at +0x158, so +0x158 is the same active flag the managers test
and +0x15C the pool handle. Spawn (`EffectManagerSpawn.cpp`,
`InfoEffectManager.cpp`) stores the caller's context object at +0x164 and the
layer byte at +0x16C; `apply_sequence_frame` keys the map at +0x160 by the
action id and keeps the current group at +0x168. Weather effects retire once
+0x170 is set and turn and scroll by the accumulated +0x178; info effects run
a fade timer at +0x174 (set to 1, counted to 90) and slide by +0x170.

Names: `active`, `pool_handle`, `action_tree` (as for character objects),
`spawn_context`, `sequence_block`, `render_layer`, `retiring`, `drift`,
`fade_timer`, `slide_factor`. Reimu's mirror `AttackObjectView` now calls its
attack subobject `attack_state` like `AttackObject`.

Oracles: every game function body is unchanged; the affected units outside
the game link replay exact.

### Fighter work slots and the weather seal — 2026-12-18

Question: what are the fighter fields +0x730…+0x760?

Observed:
- +0x730…+0x752 (five shorts, five floats, three bytes) are cleared on action
  entry and by `FighterSparseReset`, and every action root and event handler
  uses them for its own counters, angles and once-only flags. The array form
  was rejected earlier because the target declares them separately.
- The shared update (vslot +0x40) sets +0x753 when the limit reaches 100 and
  the effect is shown, and clears it outside hit states; it sets
  +0x754…+0x758 to 1 every frame and clears them under weather 3 outside the
  500…599 actions (Sakuya's code calls three of them skill cancels); it sets
  +0x75A while the opponent's action is in 600…689.
- Tenshi's move sets the opponent's +0x4B2 to 900; it counts down, and while
  it is nonzero the shared update skips every weather modifier and keeps
  +0x759 set, spawning an effect every +0x75C frames (60…119) while +0x760
  counts down.

Names: `work_short_0`…`4`, `work_float_0`…`4`, `work_flag_0`…`2` (neutral by
design: the meaning belongs to each action), `limit_effect_shown`,
`skill_cancel_0`…`4`, `opponent_in_spell`, `weather_seal_time`,
`seal_aura_active`, `seal_aura_period`, `seal_aura_duration`.
`rename_members.py` now takes offsets after an anonymous union from the
member names.

Oracles: every game function body is unchanged; the affected units outside
the game link replay exact.

### Character object work slots and grazing — 2026-12-18

Observed: `try_candidate_flag_outcome` (`CandidateOutcomes.cpp`) sets
collision result 6 when a grazeable attack frame (flag 0x400000) meets a
fighter whose frame allows grazing (0x400), spends 4 spirit when the frame
asks for it, and increments the fighter's +0x4A6. Bullets that see result 6
count it in their +0x384 and restore their remaining hit until the count
reaches their limit. The other object fields from +0x364 (shorts +0x364…
+0x36C and +0x386, floats +0x370…+0x380) are cleared per action and used
per action.

Names: collision result 6 is a graze; `graze_count` (object +0x384 and
fighter +0x4A6); `work_short_0`…`5` and `work_float_0`…`4` for the object
work slots. `CharacterObjectEx` now declares them instead of a 0x24-byte
block.

Oracles: every game function body is unchanged; the 11 affected units
outside the game link replay exact.

### Fighter control-mode and policy fields — 2026-12-18

Observed: the control-mode updates (`*ControlMode.cpp`, the scripted
opponents) run a state machine on +0x76A (phases 0…3), count steps in
+0x76C, wait on the random countdown +0x768 (30…119 frames) and clear +0x764
and +0x766 with it; +0x76E counts up and +0x770 is set to 255 or 0. Action
entries set +0x778/+0x77C to small launch speeds and +0x780…+0x788 to random
distances and a scale. +0x78C flags an expired effect that owned objects fade
on. Action roots reset +0x7A0/+0x7A2 every frame (Reimu to 0 and 85) and
copy them into the render center.

Names: `control_phase`, `control_step`, `control_delay`, `control_count`,
`control_word_0`…`2` (cleared with the control state; no reader in the
recovered sources), `motion_x`, `motion_y`, `policy_x`, `policy_y`,
`policy_scale`, `expiry_flag`, `default_center_x`, `default_center_y`.

Oracles: every game function body is unchanged; the affected units outside
the game link replay exact.

### Leftover transform names, the auxiliary sprite and the environment — 2026-12-18

- Views that the first pass skipped because a menu class also declares
  `field_12c`, and object views with `channel_11x`/`color_11x`, now use
  `rotation_z` and `color_blue/green/red`. `rename_members.py --scoped` applies
  such a row only in files that do not mention the other declaring classes.
- The 0x108-byte auxiliary sprite (`AuxiliarySpriteRuntimeView` and the
  per-character aux views): `render_auxiliary` scales by +0xF8/+0xFC about the
  pivot +0xF0/+0xF4, rotates by +0x100 times the facing at +0x104 and
  translates to +0xE8/+0xEC: `position_x/y`, `pivot_x/y`, `scale_x/y`,
  `rotation`.
- +0x130 of every animated object is the `Environment` base that RTTI places
  there; the event and weather calls (`announce_weather`, ...) go through it.
  The member views call it `environment` instead of `event_subobject_130`.
- `set_velocity_polar` (formerly `set_oriented_components_f0_f4`) sets the
  velocity from an angle and a speed.

Oracles: every game function body is unchanged; the affected units outside
the game link replay exact.

### Fighter invulnerability and guard timers — 2026-12-18

Observed: `resolve_attack_candidate_against_fighter` skips a bullet frame
(attack flag 0x400000) while the target's +0x4AC is nonzero or its frame has
flag 0x4000, a melee frame while +0x4A8 is nonzero or flag 0x2000, and a grab
(attack flag 0x80, tested against the collision box) while +0x4AA is nonzero
or flags 0x1800; it then records in +0x490 whether the hit was not a bullet.
Continuity counts all three down, sets +0x4AA to 10 on frame flag 0x1000,
and counts down +0x48E, which makes the outcome selector refuse to guard, and
+0x4AE, which allows a graze without the frame's graze flag; landing sets
+0x4AE to 2 and +0x4A8/+0x4AC to 2 or 3.

Names: `melee_invulnerable_time`, `bullet_invulnerable_time`,
`grab_invulnerable_time`, `guard_disabled_time`, `graze_time`,
`hit_by_melee`.

Oracles: every game function body is unchanged; the 21 affected units
outside the game link replay exact.

### Skill levels and skill card levels — 2026-12-18

Observed: the damage formula indexes the 32-byte table at +0x604 with the
attack's skill index (+0x17C) and adds a tenth of the entry; action code
tests single entries against 0…4 to choose a move's strength. Using a skill
card (common action 690 in `CommonFighterActionInitialization.cpp`) takes
the front hand entry's id 100…115, raises entry `[id / 4 - 25][id % 4]` of the
4×4 table at +0x624 (from -1 to 1, capped at 4) and sets the other three
entries of that column to -1: each skill slot holds one of four variants.

Names: `skill_levels` (+0x604, indexed by skill index; views that declare
single entries call them `skill_level_<index>`), `skill_card_levels` (+0x624,
`[variant][slot]`, -1 when the variant is not equipped).

Oracles: every game function body is unchanged; the affected units outside
the game link replay exact.

### Corner pushback, command flags, KO state and the damage bar — 2026-12-18

Observed: hit-stun actions 50/51 at a wall store 0.75 of the remaining
horizontal speed in +0x6AC when the hit was melee, and body collision moves
the attacker by it; body overlap writes +0x6A4/+0x6A8. The CPU policies and
control modes build command bits in +0x724 and +0x728. The KO sequence counts
+0x4E8, waits on +0x4E9 and finishes on +0x4EB. The info manager lowers each
health bar's red segment towards +0x47C by a 120th of the maximum per frame;
initialization sets it to 10000. Object views' base-class `lifetime_330` is
the same active flag as `CObjectBase::active`.

Names: `corner_pushback`, `body_overlap_x/y`, `primary_command_flags`,
`secondary_command_flags`, `terminal_delay`, `terminal_pending`,
`terminal_finalize`, `health_bar_target`, `statistic_candidate`,
`post_advance_value`, `active`. `rename_members.py --trust-suffix` takes the
offset from the name when a base-class subobject lays itself out from zero.

Oracles: every game function body is unchanged; the affected units outside
the game link replay exact.

### Offset suffixes on descriptive member names — 2026-12-18

Question: which offset suffixes only repeat what the layout already says?

954 data members whose stem was already a role (`request_data_078`,
`connection_worker_13c`, `swap_chain_024`, `outcome_band_94`, packet fields
such as `opcode_00`) lost the suffix. `scripts/semantic/drop_offset_suffix.py`
renames a member only when its stem is not a generic storage word, no class
declaring it has another member of that stem, and the stem does not already
occur unqualified in a file that uses it. The fighter, object, effect and
auxiliary-sprite families were left out: their members get the canonical
per-offset names instead. The names themselves are the earlier sessions'
evidence-backed choices and were not re-derived in this pass.

Oracles: every game function body is unchanged; the 89 affected units
outside the game link replay exact.

### Address suffixes on descriptive function and global names — 2026-12-18

128 functions and globals whose name already described them lost the
original-address suffix (`dispatch_indexed_sequence_window_45c8b0`,
`emit_fighter_effect_433cc0`, `network_udp_service_thread_416f40`, ...): the
stem had to be unused anywhere in `src` and to come from one address only,
so the seven `connect_join_text_*` strings and other repeated stems keep
their addresses. The renames reach the manifest, the ledgers (including
`Class_method` keys and C-decorated `_name@N` symbols, which a whole-word
rename misses) and the link bindings; the binding audit's exemption for
`render_debug_geometry` follows the new name. The addresses remain in
`config/functions.csv`.

Oracles: every game function body is unchanged; the 163 units with changed
sources or manifest blocks outside the game link replay exact; the vtable
audit and the binding audit (1,588 bindings at their target addresses)
pass.

A second pass took 37 more names whose stem occurred in the file only as a
qualified member or in another role; trying the remaining 192 broke the
build where the stem was a method of the same class (`start`, `transition`)
or a parameter (`path`), so they stay for review. The pass now also counts a
class's methods when it checks for collisions.

### Collision boxes, hand and object manager — 2026-12-18

`CollisionPreparation.cpp` builds the prepared hurt boxes at +0x1B4, attack
boxes at +0x204, their rotated shapes at +0x254/+0x2A4, the collision box at
+0x2F4 and pointer tables at +0x304/+0x318/+0x32C; the collision code's own
views now use those names (`hurt_boxes`, `attack_boxes`, `attack_box_shapes`,
`hurt_box_shapes`, `collision_box`, `*_ptrs`) and the canonical
`collision_frame`, `prepared_frame`, `render_frame`, `aux_sprite` and
`related_object`. The deque of card records at +0x55C that `reduce_card_gauge`
advances is `hand`; the owned-object manager at +0x658 is `object_manager`.

Oracles: every game function body is unchanged; the affected units outside
the game link replay exact.

### Character declares the fighter state it owns — 2026-12-18

Question: can the RTTI class `Character` describe the fighter fields that so
far only the `Fighter` overlay and the views named?

`Character` replaced three padding blocks with the fields the earlier
batches established: +0x47C…+0x4EF (health bar target, landing slide, spirit,
time stop, guard, combo, limit, invulnerability and graze timers, weather
seal, weather copy, multipliers, KO state), the skill card table at +0x624
and the input block +0x6B4…+0x70F (current axes and buttons, the previous
frame's record, release counts), and named the body overlap and corner
pushback at +0x6A4…+0x6AC. Offsets are asserted at +0x47C, +0x482, +0x4B8,
+0x4ED, +0x624, +0x6AC, +0x6B4, +0x6D4 and +0x708. `Character` and `Fighter`
still differ in a few types (`skill_levels` is unsigned in one and signed in
the other; +0x4F0 and +0x55C are typed by different helper classes), which
blocks folding `Fighter` into `Character` for now.

Oracles: every game function body is unchanged; the affected units outside
the game link replay exact.

### Main window handle — 2026-12-18

0x00702A1C was `g_main_window` in the scene and menu code and
`g_bootstrap_window` in the startup data and the IME window; both are the
`HWND` the application creates and posts `WM_SYSKEYDOWN` to. One name,
`g_main_window`, and one relocation row remain; the link binding goes away.
The other 28 data bindings join globals declared as different view types and
close only when those views fold into their owners.

Oracles: every game function body is unchanged; the five affected units
replay exact.

### Fighter initialization without byte-offset stores — 2026-12-18

`Fighter::initialize_fighter_battle_state` cleared 19 fields through
`store_word/byte/int(this, offset, value)`. The `Fighter` overlay now
declares those fields (landing slide, the 0x4B0 timer block with
`weather_seal_time`, the skill card table, +0x644…+0x6A3), and the
initializer assigns them by name; the byte stores compile to the same code.
The `memset` of +0x624 clears 0x20 bytes, the 4×4 skill card table and the 16
bytes after it, and now says so. One store (+0x135, inside the
`Environment` subobject's placeholder storage) keeps its offset.

Oracles: every game function body is unchanged; both units built from
`FighterInitialization.cpp` and the affected units outside the game link
replay exact.

### Source directories for fighters and battle subsystems — 2026-12-18

The 202 files that belong to one fighter moved to `src/characters/<name>/`
and 288 battle files to `src/battle/{animation,background,collision,effects,
fighter,info,input,scenario,spell}/`; the battle flow (`BattleManager*`,
`BattleController*`, rounds, scenes) stays in `src/battle`. The UI sources
moved to `src/ui/{connect,design,menu,profile,replay,scene,select}/`.
Units do not search `src/ui`, so an include that only resolved through it
(`"../engine/SceneBase.hpp"` from a moved header) is now spelled from `src`.
`scripts/semantic/rename_file.py` moves a file with its includes and every
path in config, docs, scripts and tests.

Moving a source changes the `?A0x` hash MSVC derives from its path for the
anonymous namespace, so units whose manifest names a TU-local symbol fail
until the hash follows (`scripts/semantic/sync_anon_hashes.py`, after the
units are rebuilt). Origin anchors pin source bytes; six pins that this
session's renames had made stale were renewed. The other stale pins in
`config/*-origin-anchors.toml` predate the session (their files differ from
the pins at `ac0a900d` too), and the tests that read them were failing
before it; they are left for the owners of those proofs.

Oracles: every game function body is unchanged; all 423 units built from
moved or edited sources replay exact; the binding and vtable audits pass.

### One spell deck type — 2026-12-18

Question: are `Character`'s `CharacterSpellResources` and the `Fighter`
overlay's `SpellDataOwner` at +0x4F0 the same object?

Observed: both are the 0x20-byte spell resource group followed by two
`deque<short>` (loaded card ids and the deck order that `shuffle_selection`
permutes and `select_spell_record_id` draws from) and a 32-byte table; one
held the group as a member, the other as its base, which gives the same
layout and the same construction and destruction order. `Character`'s
constructor fills both queues from the setup side (`initialize_side_payload`)
and its destructor clears the spell entries (`clear_resources`).

Names: one type `SpellDeck` with all eight methods; the member is
`spell_deck` in both `Character` and `Fighter`. `CharacterSpellResource.hpp`
is gone.

Oracles: every game function body is unchanged; the 331 affected units
replay exact; the binding and vtable audits pass.

### The hand is a deque — 2026-12-18

Question: what is `FighterSequenceController`, the 0x14-byte object at
Fighter+0x55C with its own `entry_at_checked`?

Observed: it is the fighter's hand, a VC8 `std::deque<FighterSequenceSlot>`
(same size, `Fighter` already declared it so). Its only method duplicated
`deque::operator[]`, and the target has just one function for that,
0x004399C0, which the natural instantiation reproduces byte for byte.

Change: the controller and its handwritten accessor are gone; the control
modes, command gates, CPU policies, info panel and initializer index `hand`
directly and read `hand.size()`. The exact units now name the
`operator[]` symbol for 0x004399C0.

Oracles: the 293 affected units replay exact. In the LTCG game link the
handwritten accessor had taken a custom register convention; with every
caller on the real `operator[]`, 13 callers (control modes, CPU policies,
info rendering, Reimu's gate) allocate registers differently. The accessor
body itself is unchanged, and the binding and vtable audits pass.

### Hand views folded into the deque — 2026-12-18

The 25 per-character `*InputSequenceView` / `*ControlSequenceView` classes
and `TenshiSequenceSlotsView` each declared one method returning a `short *`
and were bound to 0x004399C0, the hand's `deque::operator[]`. Their `FRONT`
macros now read `hand[0].record_id_00` from the real
`std::deque<FighterSequenceSlot>`, the 26 views and their 11 link bindings
are gone, and the exact units name the `operator[]` symbol. Tenshi's update
view declares the 0x14-byte deque at +0x55C.

Oracles: the 26 affected units replay exact. The game link reassigns
registers in the 52 functions that call the accessor, as in the previous
step; the audits pass with 1,576 bindings.

### Fighter and Character agree on field types — 2026-12-18

Fighter (the overlay in `Collision.hpp`) and Character describe the same
object. Before merging them, every field both declare must have one type.
The VC8 layout reports (`/d1reportSingleClassLayout`) of both classes
listed the differences; each was settled by the instructions that read it.

- `player_index` (+0x334) and `skill_levels` (+0x604): Fighter's code reads
  them with `movsx`, so both are `signed char` in Character too.
- `field_688`: the battle-state initializer stores one byte, so Character
  declares `unsigned char` and three unknown bytes.
- `facing` (+0x104): signed, as in `AnimationObjectBase`. The command gates
  that compared it with `0xff` now compare with `-1`, and Yukari's gate
  compares `classify_fighter_x_boundary()` with it directly.
- `Fighter::emit_fighter_effect_433cc0` takes `(short, float, float,
  unsigned char, int)`, the types of the `EffectSink::emit_effect` call it
  forwards to. `reduce_card_gauge` needs the byte direction (it
  zero-extends `facing`), and the short effect code clears the binding
  audit's three narrow-argument warnings. The wrapper still compiles exact.
- `field_670` is `unsigned` in both.

The full replay caught the `reduce_card_gauge` sign extension that the
game-wide comparison did not (the LTCG link folded it either way).

Oracles: game bodies unchanged; 293 affected units replay exact.

### Fighter holds the attack state — 2026-12-18

Fighter's +0x158..+0x330 block (collision frame, opponent, health, round
damage, collision result, hit stop, hit velocity, prepared health) is the
`AttackObjectState` that every `AttackObject`, Character included, owns at
that offset. `AttackObjectState` now names those fields (`collision_frame`,
`opponent` as `Fighter *`, `round_damage` as `int`, `hit_velocity_x/y`,
`prepared_health`), and Fighter declares `::AttackObjectState attack_state`
in their place. The compiler listed each access that had to change; 120
lines now read `fighter->attack_state.health` and so on, and the
initializer's `unknown_184[0]` store is `attack_state.remaining_hits`.

`AnimationSpriteState.hpp` and `AnimationAuxiliarySprite.hpp` include
`engine/Sprite.hpp` for the sprite classes instead of `EffectSprite.hpp`,
which pulled `Collision.hpp` back into `AttackObject.hpp`. Dropping the
`Collision.hpp` include from `EffectSprite.hpp` instead broke the cycle too,
but changed LTCG register allocation in `CProfileDeckEdit::update`.

Oracles: game bodies unchanged; 293 affected units replay exact; the audits
pass. Fighter and Character now share the layout from +0x158 on.

### Fighter is Character — 2026-12-18

Question: is the `Fighter` overlay a second declaration of `Character`?

Observed: after the previous steps the two agree field for field. The VC8
layout reports give the same offsets from +0x158 to the end (0x730), and
below +0x158 `Character`'s bases declare what Fighter left as unknown
bytes (position, velocity, facing, the `Environment` tag at +0x130, the
current action). The target's RTTI names the class `Character`.

Change: `struct Fighter` is gone. Its 38 methods are declared on
`Character`; every source spells the type `Character`, and decorated names
changed from `PAUFighter@` to `PAVCharacter@` (class, not struct) and from
`@Fighter@` to `@Character@`, as did the ledger keys. `Collision.hpp`
includes `Character.hpp`; `FighterPhaseRenderState.hpp` includes
`engine/Sprite.hpp` so that `Character.hpp` no longer reaches back into
`Collision.hpp`. Fighter's names that `Character` lacked were taken over
(`byte_47f`, `byte_480`, `field_644`, `field_648`, `statistic_enable_655`);
`record_key_330` became `character_key_330`.

Two smaller owners closed on the way:
- The weather announcements and the shared pair setter belong to the RTTI
  class `Environment`, the empty base at +0x130. `BattleEnvironment` is
  now only the views' 12-byte stand-in, derived from `Environment`.
- `FighterMotionResetView::Fighter_zero_velocity_acceleration` is
  `Character::zero_velocity_acceleration`.

Oracles: game bodies unchanged; all 810 exact units replay exact; the
binding and vtable audits pass.

### Shared fighter helpers on Character — 2026-12-18

Three prefix views existed only to give a fighter helper a receiver:
`FighterFaceFlipView` (turn to face the opponent and flip horizontal
velocity), `FighterLandingTransitionView` (stage-surface landing, the
layout scalar and the indexed event forwarder) and
`FighterTextureStateView` (publish a texture index for a duration). Their
six methods are `Character` methods now, and the 140 view bindings that
reach them name `Character`. The texture helper names the fields at +0x6A0
and +0x6A2: `texture_state_duration` and a signed `texture_index`, which it
uses to index `textures_68c`.

`FighterOwnedObjectSpawnView` stays: it passes the fighter as the
manager's `related` argument, which `ICharacterObjectManager::spawn_object`
types as `CharacterObject *`.

Oracles: game bodies unchanged; 240 affected units replay exact; the audits
pass.

### First roster method: Youmu's control mode — 2026-12-18

`Youmu::update_control_mode` (0x00539C40, the +0x5C slot) was defined on
`YoumuControlModeView` and bound to the real virtual by a link alias. It is
defined on `Youmu` now; the view and its two bindings are gone. Its fields
are `Character`'s and `CharacterEx`'s; the opponent's health is read as
`attack_state.opponent->attack_state.health`.

The target decrements `control_delay` with a sign-extended byte immediate,
so `CharacterEx`'s control words are `short`, as all the views already
declared them.

In the LTCG game link the body loses one `mov ecx, esi` before the call to
`Character::face_opponent_and_flip_horizontal_velocity` (the register
already holds `this`); the exact unit is unchanged.
`scripts/semantic/drop_aliases.py` removes bindings by view symbol.

### Folding tool and Komachi's control mode — 2026-12-18

`scripts/semantic/fold_view.py FILE VIEW OWNER` folds a view into the
class it overlays. It reads VC8 layout reports (`/d1reportSingleClassLayout`)
for the view and the owner (with `attack_state` and `previous_input`
expanded), renames each used view member to the owner's member at the same
offset, maps virtual slots by index and bound helpers to their owner
methods, defines the methods on the owner, deletes the view and rewrites
the unit keys and bindings. Members reached through another view pointer
(here the opponent's health) still need a hand edit.

Its first run moved `Komachi::update_control_mode` (0x005F6020) off
`KomachiControlModeView`; the unit replays exact, and the LTCG link drops
the same redundant `mov ecx, esi` as Youmu's.

While checking it, a broken source was reported exact: cl prints errors on
stdout, and an empty failure message counted as success in
`verify-exact-units.py`. Fixed in the previous commit; a full replay with
the fix passes all 810 units, so no earlier batch hid a compile failure.

### Seven more control modes; select_sequence takes a short — 2026-12-18

`fold_view.py` moved the +0x5C control modes of Alice, Aya, Marisa, Reimu,
Remilia, Sakuya and Suika onto their roster classes. Each unit replays
exact; the LTCG link drops the redundant `mov ecx, esi` before calls on
`this`, as for Youmu and Komachi. The tool now also finds a view declared
in the sibling header, removes its offset checks there, deletes opponent
views the bodies no longer name, maps members read through such a pointer,
and keys bound helpers by their full decorated name (a compact switch tail
jump is matched only that way).

Marisa's control mode calls slot +0x0C with `control_phase + 1` and passes
the sum without sign extension, so the parameter is `short`, as her view
declared. The implementations agree: with a natural `short sequence` and
no casts, `AnimationSequenceObjectView::select_sequence` and
`EffectObjectBase::select_sequence` still compile exact. `AnimationObject`,
`AttackObject` and the effect hierarchy now declare
`select_sequence(short)`.

### The sound helper belongs to AttackObject — 2026-12-18

`dispatch_character_wave_handle` (0x0045C030) plays sound `index` from the
handle table at +0x164, which characters and their objects both carry in
`attack_state`. It is an `AttackObject` method now (the ledger already
named it so), `AttackObjectState` names the table `wave_handles`, and the
43 view bindings name the new owner. The scenario runner's
`ScenarioCharacterView` (four virtuals at Character's slots 16..19) is
`Character`, so its reset call is `initialize_battle_state`.

Oracles: game bodies unchanged; 295 affected units replay exact.

### The fighter's object spawner — 2026-12-18

`Character::spawn_owned_object_via_manager` (0x00465190) replaces
`FighterOwnedObjectSpawnView`. It takes the manager's own parameter types,
`(int action, float x, float y, signed char facing, unsigned char group,
const unsigned *words, int count)`, returns the `CharacterObject *`, and
passes the fighter itself as the related object; the unit stays exact.

The manager interface types that argument `AttackObject *`. A related
object is either another object or the fighter, and `CharacterObject`
places its `AttackObject` base at offset zero (the non-polymorphic
`CObjectBase` follows at +0x330), so both are the same pointer. Aya's
object root calls the spawner on `Character` with its signed `facing` and
still compiles exact; the binding audit no longer needs an exemption for
this helper.

### All fifteen control modes on their fighters — 2026-12-18

Iku, Patchouli, Tenshi, Udonge, Yukari and Yuyuko complete the set: every
+0x5C control mode is defined on its roster class, and no control-mode view
or binding remains. Three facts came out on the way:

- The spawn helper's `group` parameter is a `signed char`. Yukari and
  Patchouli pass -1 and the target pushes a register holding -1, not
  `push 0xff`; Remilia's and Youmu's views already declared the parameter
  signed. The helper forwards it to the manager's `unsigned char` and
  compiles exact, and the binding audit reports no narrow argument.
- `AttackObjectState::owner_fighter` is a `Character *` (Yukari reads its
  owner's health through it), and the per-roster object managers keep a
  `Character *owner_64`.
- Yukari's tail declares the words her control mode and action state use
  (`word_7a4`..`word_7c8`, `byte_7a8`, `bridge_7ac`); they still carry
  offset names.

In the LTCG link the six bodies change register use; Yuyuko's also inlines
the sound helper, which is now a direct call. 298 affected units replay
exact.

### Input policies on the fighters — 2026-12-18

All fifteen `dispatch_input` overrides (+0x50) are roster methods now. The
views' helper names map to the shared command gates on `Character`
(`gate493ac0` is `try_dispatch_signed_gate_actions_208_210`, and so on).
Their `pack_input` was the free `__fastcall` function at 0x00464200, which
fills the 90-entry input history at +0x710 with the current packed buttons;
it is `reset_input_history(Character *)`, declared in `Character.hpp`, and
reads `history_710` directly.

Yukari has her own dash gate (0x0058C170). It was a method of a second
`th105::Yukari : Character` type; it is now declared on `::Yukari`, where
it hides the shared gate, so her `dispatch_input` reaches it by name.
`fold_view.py` initially mapped her helper to the shared gate, since the
class names matched without the namespace; the unit replay caught it, and
the tool now requires the owner's exact qualification. It also renames
inside the files' `#define` bodies, where these policies keep their calls.

The units replay exact. In the LTCG link the shared gates lose their
standard convention (for example `lookup_command_gate_value` takes `this`
in EDX and returns without popping): every caller now calls them directly,
which lets LTCG customize them. The target keeps the standard `ret 4`, and
the exact units reproduce that; the difference is the link's, not the
source's.

### Character events on the fighters — 2026-12-18

The fifteen `handle_character_event` overrides (+0x60) moved off their
`*EventView`s. The views called the method `handle_event_bridge`; it is the
virtual's own name now. Smaller findings:

- The shared-event setters at 0x00476AB0..0x00476AF0 ignore their receiver
  and are called only on fighters, so they are `Character` methods (still in
  their own file, which keeps VC8 from inlining the setters).
- The views' `BattleEnvironment environment` at +0x130 is the
  `Environment` base: the bodies call `announce_weather` and
  `set_global_pair` directly.
- `CharacterEx` at +0x78C holds a dword for some fighters and two shorts for
  others (Iku, Tenshi); it is declared as a union of both. Iku's tail names
  `word_7b0`, `word_7b2` and `float_7b4`.
- `SequenceLifecycleEventRoots.hpp` declared old free-function forms of
  these roots and was included by nothing; it is deleted.

`fold_view.py` mapped Iku's byte `color_blue` at +0x110 onto the dword union
`color` at the same offset (layout reports omit primitive types); the unit
caught it. The tool now keeps a view name the owner also has at that
offset, drops the `environment.` qualifier, turns view pointers into
`Character *` and passes spawn words as `const unsigned *`.

Oracles: 267 affected units replay exact; the LTCG link changes register
use in the fifteen bodies; the audits pass with 1,238 bindings.

### Fighter tails and the slot-17 resets — 2026-12-18

`RosterFighters.hpp` now declares every fighter's own state past +0x7A4
instead of an unknown block, gathered from the layout reports of all 147
character views and checked against the code that reads it. Names that
views already gave are kept (Reimu's `x_lower_0`..`y_lower_1`, Alice's
`doll_x`/`doll_y`/`doll_flags`, Udonge's `opacity`/`scale`, Tenshi's
`terrain_y`/`pillar_x`/`pillar_y`, Yukari's `portal_x`/`portal_y`); the rest
keep offset names. Counters are `short`, as their readers use them. Iku's and
Yuyuko's first three words are `int` (their control modes count and take
remainders of them), and so is Udonge's `field_7b8`: their resets store them
through a zeroed register, which floats would not.

With the tails in place:

- `FighterSparseResetView::reset_sparse` (0x004776D0) is
  `CharacterEx::initialize_battle_state`. It was written `int ... return 0`,
  but a `void` body compiles to the same bytes (EAX is zero from the last
  stores), and the override's base is `void`.
- The fourteen roster resets in `CharacterRoundResetRuntime.cpp` are the
  fighters' `initialize_battle_state` overrides; each clears its tail and
  calls `CharacterEx::initialize_battle_state()` explicitly. Remilia's body
  also serves Aya, as in the target, where the linker folded the two
  identical overrides; Aya's slot is bound to Remilia's.
- Patchouli's reset also clears `skill_card_levels[1][0]`.

Oracles: game bodies unchanged; 52 affected units replay exact.

### One CPU policy body for eleven fighters — 2026-12-18

Eleven fighters' +0x58 slot points at one function, 0x005F1F80, bound from
each roster class to `CpuActionPolicyView::update_default_cpu_action_policy`.
A first fold made it `CharacterEx::update_cpu_action_policy`, an inherited
default. The target disagrees: `CharacterEx`'s own table holds `_purecall`
in that slot (and in +0x3C), so each fighter overrides it. The eleven
overrides were identical and the linker kept one body, which sits beside
Komachi's other code (0x005F6020, 0x005F66D0, 0x005F6700). The body is
`Komachi::update_cpu_action_policy`, and the other ten roster slots are
bound to it, as Aya's reset is to Remilia's. Reimu, Marisa, Alice and Aya
define their own policies on their classes; `CpuActionPolicies.hpp` and its
views are gone.

The vtable audit had passed the first version because it skipped every
`_purecall` slot as library code. It now requires such a slot to hold the
native `_purecall`, and reports the CharacterEx variant when it is put back.

Oracles: game bodies unchanged; 58 affected units replay exact.

### The shared action entry; button counters are unsigned — 2026-12-18

`CommonActionEntryView::initialize_common_action_entry` (0x00477830), the
default branch of every fighter's +0x3C action entry, is a non-virtual
`CharacterEx` method. `CharacterEx`'s own +0x3C slot is pure in the target,
so it is not an inherited override. Its six helpers map to `Character`
methods; the bindings that named the view method as their target name
`CharacterEx` now, and `fold_view.py` rewrites such targets itself.

It tests `input_d > 0` with an unsigned branch (`jbe`). The command gates
cast the same counters to `unsigned`, and the input policies read them as
`U(...)`: the six button counters (`input_a`..`input_bc`) are held-frame
counts, `unsigned` in `Character`, while the two direction values stay
`int`. The gates' casts are gone. Two views that declare the counters `int`
keep their casts.

Oracles: 272 affected units replay exact; the LTCG link lays out the entry's
blocks differently.

### Ten action entries on the fighters; the transform reset — 2026-12-18

The +0x3C action entries of Reimu, Marisa, Sakuya, Alice, Remilia, Yuyuko,
Suika, Komachi, Iku and Tenshi are roster methods (`finalize_action`, the
slot's name on `AttackObject`). `scripts/semantic/spawn_args.py` passes a
spawn's word array as `const unsigned *`, which the views had declared as
`int` or `const void *`; the folding tool applies it to every body.

`FighterActionScratch` was a view of `AnimationObjectBase`, not of a sprite
subobject: `AnimationObject` has the vptr, so its non-polymorphic base sits
at +4, and the "this + 4" calls simply converted a fighter to that base.
The reset (0x00435110), which `AnimationObjectBase`'s own constructor calls
on `this`, is `AnimationObjectBase::reset_transform`. Callers write
`fighter->reset_transform()` and the compiler adds the 4.

Udonge's, Patchouli's, Youmu's, Yukari's and Aya's entries still wait on a
sibling view or on element names inside the skill arrays.

Oracles: 330 affected units replay exact; the LTCG link changes register use
in the ten bodies.

### Frame advance and polar velocity on the animation bases — 2026-12-18

Two helpers on `CharacterObjectRuntime` belong to the animation bases that
fighters and objects share:

- `set_velocity_polar` (0x00435160) is called with `this + 4` and writes
  +0xF0/+0xF4 of that pointer, which are the object's `velocity_x` and
  `velocity_y`: it is `AnimationObjectBase::set_velocity_polar`.
- `advance_frame_and_dispatch` (0x004351C0) is called with the object itself
  and calls virtual slots 8 and 5; it is `AnimationObject`'s, written with
  `next_sequence_frame()` and `next_sequence_block()` instead of raw vtable
  indices, and still compiles exact.

The object views' `motion_core()` accessors and `+4` casts now yield an
`AnimationObjectBase *`, so their `component_f0`/`component_f4` read as
`velocity_x`/`velocity_y`. The two counters past +0x384 stay on
`CharacterObjectRuntime`, an object-side view.

Oracles: game bodies unchanged; 332 affected units replay exact.

### Four more action entries; element names — 2026-12-18

Patchouli's, Yukari's, Aya's and Youmu's +0x3C entries are roster methods.
Their views had named single elements of `Character`'s arrays as fields
(`skill_level_5` at +0x609, `field_625` at +0x625) and Youmu's record byte
at +0x7CD; `fold_view.py` now maps such a member to `skill_levels[5]`,
`skill_card_levels[0][1]` or `record.phase_29`, and rewrites free-function
declarations and unit keys that took a view pointer (`stage_surface_height_at_x`)
to `Character *`.

A cleanup pass meant to drop bindings whose view no longer exists misread
decorated names (`YIMPAV...View`) and removed live ones; the link caught it,
the pass was redone with proper name parsing, and only the four folded
views' bindings went. Udonge's entry still calls a sibling view.

Oracles: the affected units replay exact; the audits pass with 1,130
bindings.

### Shared helpers of the fighters' +0x28 update — 2026-12-18

Every fighter's +0x28 action-state root calls the same shared helpers,
which were still defined on their own views:

- `CharacterExActionStateView::update_common_action_state` (0x004740C0) is
  a `CharacterEx` method. Inside it, the view's `action_scratch()->reset()`
  is `reset_transform()`, its `storage_00[5]` is `flag_005` (+0x135) and its
  pair-mode call on `event_130` is `set_weather`, inherited from
  `Environment`.
- `PairEmbeddedModeView::set_weather` (0x00435CE0) announces weather through
  its own receiver, which every caller sets to an `Environment` subobject;
  it is `Environment::set_weather`.
- `charge_card_gauge`, `try_dispatch_directional_action_208_210` and
  `configure_render_history` are `Character` methods; the last one writes
  the countdown at +0x670, now `render_countdown`, and calls the real
  `FighterPhaseRenderState` setters.
- `forward_hit_quantity` (0x0045C060) is an `AttackObject` method that
  passes its `attack_state.opponent`.
- `Character::byte_4ec` replaces `unknown_4ec`; the round transition and
  the battle manager read it.

Oracles: 341 affected units replay exact; the LTCG link inlines and
reallocates inside the shared update.

### One header per fighter — 2026-12-18

The fifteen fighter classes were one macro expansion each in
`RosterFighters.hpp`. Each now has its own header next to its sources
(`characters/iku/Iku.hpp`, ...) with the complete class: the seven virtual
overrides, its own state past +0x7A4 and its size check. `RosterFighters.hpp`
includes the fifteen. Sakuya's object-manager views moved from
`sakuya/Sakuya.hpp` to `sakuya/SakuyaObjectManager.hpp` to free the name.
A fighter's own helpers can now be declared in its class; the large +0x28
action-state roots need that, because their views carry inline helpers.

Oracles: game bodies unchanged; 73 affected units replay exact.

### Iku's action state on Iku; remaining hits are signed — 2026-12-18

`Iku::update_slot_28` (0x00620920, the +0x28 action-state root, about
60 KB of code) is defined on `Iku`. Its view carried thirty-eight inline
helpers (`middle_ring`, `emit_six_ring`, ...); they are `__forceinline`
members of `Iku` now, declared in `Iku.hpp` and defined beside the root.
`fold_view.py` does this generally: it hoists a view's in-class helpers out
of the class (dropping default arguments from the definitions), declares
every moved helper on the owner (all overloads), forward-declares the
file-local types their signatures use, removes offset-check macros that
name the view, and fixes spawn word arguments inside macros.

Two facts settled on the way:

- `AttackObjectState::remaining_hits` (+0x184) is `signed char`. Iku tests
  `remaining_hits > 0` with a signed branch (`jle`); of the 49 views, 21
  declared it signed and none of the 28 unsigned ones compares it
  relationally.
- Iku's short at +0x78C is the union's `word_78c`, not the dword
  `expiry_flag` the tool matched by name.

Oracles: 338 affected units replay exact; the LTCG link reallocates inside
the root.

### Patchouli's and Youmu's action states — 2026-12-18

`Patchouli::update_slot_28` and `Youmu::update_slot_28` are defined on their
classes, with their views' helpers as members. The folding tool learned
three more cases from them:

- A `>` before a member name can be a comparison (`x>opponent->x`), and a
  `:` can end a `default:` label; only `->`, `.` and `::` mark a qualified
  name now.
- A view member that points at another object of the same layout
  (`owner_fighter`, `opponent` typed as the view) takes the view's own
  renames after `->`, slots included (`set_action_and_finalize` becomes
  `set_action` on the opponent too).
- Free functions the views declared on their own pointer type
  (`patchouli_surface`, `patchouli_on_surface`) were bindings to
  `stage_surface_height_at_x` and `is_y_at_or_below_stage_surface`; the
  calls use those names, which `Character.hpp` now declares. Youmu's
  `void *` declaration of the latter is gone with its cast.

Alice's +0x28 root stays on its view for now: with every member, helper and
call renamed, four spawn calls still schedule one x87 load and the `this`
setup differently from the target, and none of the single-property trials
(member access path, parameter and return types, base-class call, a byte
union) reproduced the target order.

Oracles: 290 affected units replay exact.

### Remilia's action state; the surface test returns int — 2026-12-18

`Remilia::update_slot_28` is defined on Remilia. Its view had declared the
surface test as returning `unsigned char` and the input-history reset as
returning `int`; both bind to the shared functions, whose callers decide
the types. Some exact callers test the whole of EAX after
`is_y_at_or_below_stage_surface`, which a `bool` result would not allow, so
it stays `int` and the callers that test AL keep a `static_cast<unsigned
char>` (62 of them already did; Remilia's eleven join them). The reset is
`void`. Remilia's helpers took the button counters as `int &` and only test
them for zero; they take `unsigned &`, the counters' type. `fold_view.py`
now drops local declarations of every view free function bound to a
`Character` one and rewrites unit keys to the bound function's own
decoration.

Oracles: 74 affected units replay exact.

### Yukari's and Komachi's action states; landing slide is signed — 2026-12-18

`Yukari::update_slot_28` and `Komachi::update_slot_28` are fighter members.
`Character::landing_slide` (+0x47E) is `signed char`: Komachi, Suika and
Udonge test `landing_slide > 0` with signed branches, and none of the views
that declared it unsigned compares it relationally. Both fighters' helpers
take the button counters as `unsigned &`, as Remilia's do; Komachi's
already cast one of them to unsigned before comparing.

`fold_view.py` also renames through view-typed locals (`View *other = ...`)
and accessors (`peer()`, `owner()`), and wraps calls in
`static_cast<unsigned char>` where a view declared a byte result for a
function that returns `int`.

Oracles: 293 affected units replay exact.

### Yuyuko's and Udonge's action states — 2026-12-18

Both +0x28 roots are fighter members. Udonge's `opacity` (+0x7A6) is a
signed `short`; her root sign-extends it. Her root copied `scale` into a
local of the same name before multiplying; renaming the view's
`field_7a8` to `scale` turned that into `float scale = scale;`, which the
exact unit caught. The local is `current_scale` now, and `fold_view.py`
stops when a rename's target is also a local's name. The tool also no
longer writes a header before its checks pass: a stopped run had already
moved the header's inline helpers out and lost them.

Oracles: 78 affected units replay exact.

### Tenshi's action state — 2026-12-18

`Tenshi::update_slot_28` is a Tenshi member. Like Iku, she stores a short
at +0x78C, the union's `word_78c`; the tool had matched the dword
`expiry_flag` by name. Nine of the fifteen +0x28 roots are now fighter
members (Iku, Patchouli, Youmu, Remilia, Yukari, Komachi, Yuyuko, Udonge,
Tenshi). Six stay on their views: Reimu's, Marisa's and Sakuya's roots are
defined outside the files that declare their views, Alice's has the spawn
scheduling difference noted above, Aya's declares a local named like a
member, and Suika's reads two input words the owner does not declare.

Oracles: 79 affected units replay exact.

### One header per fighter object class — 2026-12-18

The fifteen `XObject` classes (each fighter's projectiles and effects, RTTI
`.?AVReimuObject@@` and so on) were macro expansions in
`RosterObjectPools.hpp`. Each has its own header beside its fighter
(`characters/reimu/ReimuObject.hpp`); their common base
`CharacterObjectEx<Fighter, Object>` moved to `RosterObjectBase.hpp`, and
`RosterObjectPools.hpp` includes the fifteen. The object views can now fold
into classes that can take their helpers.

Oracles: game bodies unchanged; the affected units replay exact.

### Object helpers on CharacterObject — 2026-12-18

`CharacterObjectEffectEmitter` mixed two owners. Five of its methods only
touch `CharacterObject` state and are `CharacterObject` methods now:
`turn_heading_toward_related` (turns the heading in `spawn_params[0]`
toward the opponent) and the four secondary-animation helpers. The field
they share at +0x338, which the destructor already deleted as a
`SecondaryAnimationRenderRuntimeView *`, is `secondary_renderer`, and
`spawn_params` is a `float *` (32 views declared it so, 3 as `unsigned *`;
the spawn code allocates and copies the same words). The other five methods
use `owner_character` and the work slots of `CharacterObjectEx`, which the
RTTI shows is a class template with fifteen instantiations; they come next.

Oracles: game bodies unchanged; 86 affected units replay exact.

### The effect emitter belongs to AttackObject — 2026-12-18

The wrapper at 0x00435240 passes its receiver to `EffectSink::emit_effect`
only as the effect's context, and objects call it as often as fighters
(26 fighter views, 8 object views). It is `AttackObject::emit_effect`
now, no longer `Character::emit_fighter_effect_433cc0`; every view
spelling of it became `emit_effect`, and its unit key is
`AttackObject_emit_effect`.

Oracles: game bodies unchanged; 352 affected units replay exact.

### Object helpers on the CharacterObjectEx template — 2026-12-18

The other five `CharacterObjectEffectEmitter` methods (the two related-object
spawns, the owner-relative placement, the ping-pong motion and the repeated
effects gated on the owner's action) use `owner_character` and the work
slots, which live in `CharacterObjectEx<Fighter, Object>`. The RTTI lists
that template with fifteen instantiations, so these are its member
functions: declared in `RosterObjectBase.hpp`, defined in
`CharacterObjectEffects.cpp` and explicitly instantiated there for each
fighter. Every instantiation compiles to the same code; the target keeps
one body per helper (the linker folded them), and each fighter's object
views bind to their own instantiation. `owner_character` is a
`Character *`, and the view names `update_mode_13e` and
`ping_pong_phase_113` are `sequence_index` and `color_alpha`.

The spawns still call the manager's slot through a function-pointer type
with dword facing and layer arguments, as the exact unit requires; the
binding audit's review of those two arguments now covers the thirty
instantiation symbols.

Oracles: 17 affected units replay exact; the LTCG link keeps fifteen copies
of each helper.

### Object hit counters on CharacterObjectEx — 2026-12-18

`advance_state_six_counter_conditional` and
`advance_phase_counter_conditional` count a graze (collision result 6) or a
hit result (4 or 8) in the object work words at +0x384 and +0x386 and clear
the result while under a limit. Those words belong to `CharacterObjectEx`,
so both are members of the template, instantiated per fighter like the
other shared object helpers; their callers and bindings name each fighter's
instantiation. `CharacterObjectRuntime` keeps no methods.

Oracles: 23 affected units replay exact.

### Bounds, auxiliary sprite and texture handles on the animation bases — 2026-12-18

Four more object helpers belong to the shared bases:

- `publish_bounds_descriptor` (0x004FC710) allocates and fills the box that
  `AttackObject`'s destructor frees at `attack_state` +0x3C; the pointer is
  `attack_state.bounds` (`AttackBounds`), and the helper is an
  `AttackObject` method.
- `replace_auxiliary_sprite` reads the action tree in `attack_state` and the
  texture handles at +0x130, so it is an `AttackObject` method too. That
  +0x130 word, `AnimationObject::owner_field` until now, is the owning
  fighter's `std::vector<unsigned> *` of texture handles: object spawns copy
  it from the fighter, and now say `object->texture_handles =
  owner->texture_handles` instead of reading the owner at a raw offset (the
  action tree likewise).
- `release_auxiliary_renderer` and `set_sprite_uv_size` act on
  `AnimationObject`'s `aux_sprite` and sprite; the latter's receiver is the
  object itself, not the sprite base at +4.

Oracles: game bodies unchanged; 352 affected units replay exact.

### Object action 980 on CharacterObjectEx — 2026-12-18

The shared entry of object action 980 (0x00596370), which every fighter's
object entry falls through to, uses the owner and the work slots, so it is
`CharacterObjectEx::continue_action_980`, instantiated per fighter. Its
source no longer needs a view: it reads `position_x`, `color_alpha`,
`scale_x` and `velocity_y` directly and calls the inherited
`set_velocity_polar` and `select_sequence`.

Oracles: 19 affected units replay exact.

### Stage surface height of any animation object — 2026-12-18

`stage_surface_height_at_x` (0x00435D60) reads only `position_x` at +0xEC
and is called for fighters and their objects alike, so it takes an
`AnimationObject *`. Object views that declared their own copy can now call
it with `this`. `fold_view.py` also accepts free functions bound to
`AnimationObject *` targets, rewrites calls through a helper view at +4 (a
`MOTION` macro or member) into the `AnimationObjectBase` method they bind
to, renames virtual-slot definitions, and no longer treats a qualified call
in a macro as a definition.

Oracles: game bodies unchanged; 300 affected units replay exact.

### Udonge and Suika object entries — 2026-12-18

The object action entries of Udonge (0x005C6E40 family) and Suika are now
`UdongeObject::finalize_action` and `SuikaObject::finalize_action`, written
against the object's own fields. Their `MOTION->set_components` calls are
`set_velocity_polar` on `AnimationObjectBase`, and the units' rel32 targets
now name that method.

Alice's and Sakuya's object entries stay on their views: each reads `facing`
as an unsigned byte and then sign-extends it from the loaded register, which
`AnimationObjectBase::facing` (signed everywhere else; making it unsigned
breaks 24 units) does not reproduce, even with explicit casts at the use.

Oracles: 2 affected units replay exact. In the game link the folded entries
now call `continue_action_980` through LTCG's custom convention, so those
two instantiations no longer fold with the others; the units are unchanged.

### Iku and Komachi object entries — 2026-12-18

Both object action entries are `finalize_action` overrides on `IkuObject`
and `KomachiObject`. Their `stage_height()` helpers are calls to
`stage_surface_height_at_x(this)`, and Iku's skill gate reads
`owner_character->skill_levels[11]` (the byte at fighter +0x60F) rather
than doing byte arithmetic on the owner pointer.

Sakuya's object update (0x004E0D30) folds and compiles, but case 804 then
allocates registers differently (zero in `ebx` instead of `edi`, so the
constant 1 is no longer hoisted). Switching `collision_result` to `int`
did not change that; the view stays for now.

Oracles: 2 affected units replay exact. The game link now inlines a helper
into both entries with an aligned frame, an LTCG difference.

### Objects know their fighter's class — 2026-12-18

`CharacterObjectEx<FighterType, ObjectType>::owner_character` is a
`FighterType *`, and each roster object manager's `owner_64` is the
concrete fighter, as Sakuya's and the template manager's already were.
Object code reads fighter-specific fields past 0x730 (work slots, skill
cancels and the like), which only the concrete class declares. The partial
`th105::Sakuya : Character` view that stood in for `::Sakuya` in the Sakuya
object manager is gone.

`fold_view.py` now maps fields read through a peer pointer onto the class
the owner member actually points to (including array elements such as
`skill_levels[5]`), rather than onto the owner's own layout.

Oracles: game bodies unchanged; 24 affected units replay exact.

### Object pool counter, hit stop and the Yuyuko object entry — 2026-12-18

`CObjectBase::active` is an `int` (19 of 22 views agree), and objects end
their life with `CObjectBase::retire()` (`--active`), the inline helper
every object view had declared for itself. `AttackObjectState::hit_stop`
is a `short` (16 of 19). Iku's object update proved both: with them it
compiles exact except for the spawn call below. `YuyukoObject::finalize_action`
replaces the Yuyuko entry view.

`fold_view.py` now drops view inline methods that a base class already
provides, picks the union member whose declared type matches the view's
(`word_78c` over `expiry_flag`), finds peer pointers declared in a view's
base classes, rewrites method calls through peers, and maps the peer
views' rel32 targets in the unit.

Open: the facing parameter of the shared spawn helper (0x0064CCB0). Iku's
object update passes `static_cast<unsigned char>(-facing)` as
`movzx; neg dl; push edx`, which needs a byte parameter, as Aya's own call
view and the managers' `spawn_object` declare. With a byte parameter,
Aya's object update still matches every instruction but swaps the operands
of one `rotation_z += work_float_0` (an x87 tie-break that no source
spelling moved), and it matches only while its ten direct calls use the
`int` signature. The shared helper keeps `int`, and Iku's object update
stays on its view.

Oracles: 353 affected units replay exact; one LTCG body differs in the
game link (the new Yuyuko entry).

### Battle layout scalar on AttackObject — 2026-12-18

`publish_battle_layout_scalar` (0x004359D0) ignores `this` and is called by
fighters and objects alike; it sits among the `AttackObject` helpers at
0x00435xxx, so it is `AttackObject::publish_battle_layout_scalar`. Its
definition stays in the fighter landing-transition unit. Object spawn calls
in folded code now pass their word arrays as `const unsigned *`, and
macros get the same peer rewrites as method bodies.

Oracles: game bodies unchanged; 353 affected units replay exact.

### Object spawns take a facing byte — 2026-12-18

`CharacterObjectEx::spawn_unparented_related_object` and
`spawn_parented_related_object` (0x0064CCB0, 0x004FCA60) take
`unsigned char facing` and forward it to the manager unchanged. Iku's object
update passes `-facing` as `movzx; neg dl; push edx`, and Suika's update
loads `facing` zero-extended for the call before sign-extending it for a
multiply; both need a byte parameter. The helpers' own units are exact with
the byte forwarded.

Aya's object update keeps its direct spawns on a local `int`-slot call view
(`AyaObjectSpawnWordCallView`, bound to the same address): with the byte
signature, one x87 operand order in action 817 flips and no source spelling
moved it. Identical-code folding in the original allows two declarations
for 0x0064CCB0, so the target is consistent with that, but which wrapper
Aya's source really used is open.

Oracles: game bodies unchanged except one LTCG difference; 24 affected
units replay exact.

### Iku, Udonge and Yukari object updates; Alice object entry — 2026-12-18

`IkuObject::update_slot_28`, `UdongeObject::update_slot_28`,
`YukariObject::update_slot_28` and `AliceObject::finalize_action` replace
their views; with the byte spawn facing, `int active` and `short hit_stop`
in place, each folds without hand edits.

Oracles: 4 affected units replay exact. In the game link LTCG now
specializes the object helpers these roots call directly (custom
conventions, 16 bodies); the units are unchanged.

### Marisa object update, Remilia object entry, landing test on AnimationObject — 2026-12-18

`MarisaObject::update_slot_28` and `RemiliaObject::finalize_action` replace
their views. `has_crossed_stage_surface_while_descending` (0x005F9310)
reads only `position_y`, `velocity_y` and the stage height, and objects call
it as well as fighters, so it is an `AnimationObject` method; its unit stays
exact without the old `Character *const fighter = this` local.

`fold_view.py` maps a unit's `Type_method` rel32 names for helpers at +4
and peers, and rewrites a call to a helper named like its free function
only once.

Oracles: 359 affected units replay exact; the game link differs only in
LTCG bodies of the newly folded roots.

### Remilia object update — 2026-12-18

`RemiliaObject::update_slot_28` replaces its view. `Character.hpp` now
declares the battle random-number functions (`selector_random_roll`,
`selector_random_range`) beside `stage_surface_height_at_x`. `fold_view.py`
retypes locals of a peer view type to the class they point at, maps single
view members onto owner array elements (`skill_levels[0]`), and turns +4
helper calls bound to plain free functions into calls of those functions.

Patchouli's object update folds and compiles but hoists the constant 1 into
a register, which changes the tail merging of its `retire(); return;`
paths. `signed char draw_layer` and `int collision_result` (the view types)
did not restore it, so the view stays.

Oracles: 312 affected units replay exact.

### Tenshi object update; stage surface fill on Environment — 2026-12-18

`TenshiObject::update_slot_28` replaces its view. Three findings made it
exact:

- `fill_stage_surface_range` (0x00434EE0) is a member of `Environment`, the
  empty base at +0x130: Tenshi's calls load `ecx` with the object's +0x130
  before calling, and the callee ignores it. It was a free `__stdcall`
  function, which produced the same callee bytes but not those callers.
- `CharacterObject::draw_layer` is a `signed char`. Tenshi stores both
  `color_alpha = 255` and `draw_layer = -1`; with an unsigned layer both are
  0xFF and the compiler keeps that byte in a register.
- The spawn helpers' layer parameter is a `signed char` too. Every unit
  accepts it; it pairs with the byte facing, as Iku's and Yuyuko's views
  declared.

Tenshi's call into its owner's object manager now reads
`owner_character->object_manager->spawn_object(...)`.

Oracles: 362 affected units replay exact.

### Yuyuko and Suika object updates — 2026-12-18

With `draw_layer` a `signed char`, `YuyukoObject::update_slot_28` and
`SuikaObject::update_slot_28` fold without hand edits.

Oracles: affected units replay exact; only LTCG bodies differ in the link.

### Secondary animation key is a short — 2026-12-18

`CharacterObject::replace_secondary_animation` (0x00496420) takes
`short key`. The body had truncated an `int` key itself, and Marisa's
object entry passes `sequence_index + 991` with a plain `add` and no
sign extension, which only a 16-bit parameter allows. The callee unit and
104 affected units replay exact.

### Marisa and Patchouli object entries — 2026-12-18

With the short secondary-animation key, `MarisaObject::finalize_action`
and `PatchouliObject::finalize_action` fold without hand edits. Affected
units replay exact.

### Sakuya object entry — 2026-12-18

`SakuyaObject::finalize_action` replaces its view; its skill gate reads
`owner_character->skill_levels[5]` instead of the byte at owner +0x609.
`fold_view.py` now rewrites `*reinterpret_cast<T *>(pointer + 0xNNN)` on
an owner pointer member into the named field or array element of the class
it points at. Affected units replay exact.

### Alice and Komachi object helpers — 2026-12-18

Three object helpers are members of their object classes:
`AliceObject::update_from_owner_and_target`,
`AliceObject::update_owner_tracking_and_proximity` and
`KomachiObject::emit_owner_gated_object_826_pair` (0x005F9350). The last
reads Komachi's `field_7a8` and calls `object_manager->spawn_object`
directly; the two partial owner and manager views it used are gone.
`fold_view.py` now recognises self-typed pointers on views whose names do
not end in View, treats a view embedded at offset 0 as the object itself,
and retargets bindings to a folded helper's new symbol (its symbol suffix
match stopped at the first `@`). Affected units replay exact.

### Komachi object update — 2026-12-18

`KomachiObject::update_slot_28` replaces its view. Komachi's objects test
`has_crossed_stage_surface_while_descending` as a byte (`test al, al`)
where every other caller tests the full `int`. The function (0x005F9310)
sits right before Komachi's own object helper at 0x005F9350, so
`KomachiObject` declares a byte-returning version bound to the same
address, as identical-code folding in the original allows; the body stays
`AnimationObject`'s. Affected units replay exact.

### Tenshi object entry — 2026-12-18

`TenshiObject::finalize_action` replaces its view. The view had typed
`owner_character` as itself, so Tenshi's +0x828 looked like an object
field; `fold_view.py` now maps such self-typed pointers onto the class the
owner member really points to and ignores view members read only through
them. Affected units replay exact.

### Random range on AnimationObjectBase — 2026-12-18

`selector_random_range` (0x004351A0) is `AnimationObjectBase::selector_random_range`:
every caller loads `ecx` with the object's +4 before the call, and the
body ignores it. Its address sits with the other `AnimationObjectBase`
methods (0x00435110–0x00435160). It was a free `__stdcall` function, which
gave the same callee but would drop that `lea ecx` from folded callers.
368 affected units replay exact.

### Yukari object entry — 2026-12-18

With the random range on `AnimationObjectBase`, `YukariObject::finalize_action`
folds without hand edits. Affected units replay exact.

### Spawn facing is a signed char; Patchouli object update — 2026-12-18

The spawn helpers' facing parameter is a `signed char`, the type of the
manager's `spawn_object` it is forwarded to. Patchouli's object update
passes a literal `-1` as both facing and layer and shares the 32-bit -1
register between them; with an `unsigned char` facing the -1 becomes 255
and the register is lost. Iku's `neg dl; push edx` and Suika's
zero-extending load only needed a byte parameter, and every affected unit
replays exact with the signed one. `PatchouliObject::update_slot_28` now
replaces its view; with the random range on `AnimationObjectBase` its
register allocation matches as well.

### Sakuya object update — 2026-12-18

`SakuyaObject::update_slot_28` replaces its view: the owner reads go through
`owner_character` (a `Sakuya *`) and the child spawns through the object helpers.
The register-allocation difference seen earlier came from the free random-range
call and the byte spawn types, fixed above. Affected units replay exact.

### Alice object update — 2026-12-18

`AliceObject::update_slot_28` replaces its view. Alice's objects keep the
doll slot they stand for in `AliceObject::doll_index`, a `short` at +0x388
(it was an `unsigned int` placeholder), and read the owner's
`doll_counters`, `doll_x`, `doll_y` and `doll_flags` arrays. `fold_view.py`
now maps array members of peer views onto the owner's arrays, scans the
pointee's own header for arrays, and types a peer-view local from its
initializer. Affected units replay exact.

### The frame on screen is a FrameData — 2026-12-19

`AnimationObject::render_frame` (+0x150) is a `th105::FrameData *`: fighter
and object sequences point it at a `PatRecord88`, effects at a plain
`FrameData`. The render code reads the record's own fields instead of three
local frame views: `pivot_x_bits`/`pivot_y_bits`, the render `tag`, and the
optional payload's `blend_mode` and ARGB `color` (the loaders fill that
colour byte by byte; `mode_00` was the blend mode). `render_main` keeps its
frame local, which the target holds in `ebx`.

`AnimationSpriteFrameView` is gone: `apply_current_frame` (0x00436760) is
`AnimationObject`'s, and the select-screen transform (0x0041FAD0) is
`CSelectObject::prepare_render_transform`, the override it was bound to.
`fold_view.py` now folds into the global bases (`AnimationObject` and the
rest) as well as the roster classes.

Oracles: game bodies unchanged; 397 affected units replay exact.

### Collision boxes are LocalAabbs; the collision frame is a PatRecord88 — 2026-12-19

The pattern record's 16-byte collision records (`PatRaw16`) are the
`LocalAabb` boxes the collision code already read them as: left, top,
right, bottom. `PatRecord88` now holds `LocalAabb *primary_collision_box`
and vectors of `LocalAabb`, and the loader, the vector instantiations, the
nested-vector probe and its origin anchors use the one type.

`AttackObjectState::collision_frame` is a `PatRecord88 *`, the record
`AnimationSequenceVirtuals` stores there; the `FighterFrame` view of it
(flags at +0x4C, the body box at +0x54) is gone and body collision reads
`collision_frame->primary_collision_box`.

Oracles: game bodies unchanged; 397 affected units replay exact.
`function-origins.py --check` already fails on HEAD at 0x00414D50, so the
renamed anchors were checked only by the exact replay.

### Shared fighter update and Youmu's afterimages — 2026-12-19

`CharacterEx::update_shared_state` (0x00476D10, vtable +0x40) replaces
`FighterSharedUpdateView`. Two types came out of it: the seal aura's
`seal_aura_period` and `seal_aura_duration` are `int`s (they count down
with signed tests), and its facing check reads `facing == -1`.

Youmu's override records one afterimage per frame and then calls
`CharacterEx::update_shared_state()`; her objects replay the records with
`YoumuObject::apply_owner_record`. `YoumuObjectRecord` is named field by
field: the `PatRecord88 *frame` drawn (it was an `unsigned` identifier),
the transform, `facing` and `phase`. Both views are gone.

`fold_view.py` maps bare helper names in rel32 lists. It still writes a
non-virtual suffix when it retargets a binding to a virtual override;
that one binding was fixed by hand.

Oracles: 130 affected units replay exact.

### Youmu object update — 2026-12-19

`YoumuObject::update_slot_28` replaces its view, calling the
`apply_owner_record` helper on the object itself. Affected units replay exact.

### Youmu object entry — 2026-12-19

`YoumuObject::finalize_action` replaces its view; its owner gate reads
`owner_character->skill_levels[0]`. `fold_view.py` now recognises inline
accessors that only compute an address from `this` (a field at a fixed
offset, the object itself, or its `AnimationObjectBase` at +4), rewrites
their calls into the fields and base methods, and drops them. Affected
units replay exact.

### Reimu object entry — 2026-12-19

`ReimuObject::finalize_action` replaces its view. Fields read through an
accessor returning another view of the object (`effect_emitter()->...`) map onto
the object's own fields by offset. Affected units replay exact.

### Aya's object entry and update — 2026-12-19

`AyaObject::finalize_action` and `AyaObject::update_slot_28` replace
`AyaObjectActionView`, which both roots shared from its own header.
`is_y_at_or_below_stage_surface` (0x00435DC0) takes an `AnimationObject *`
like `stage_surface_height_at_x`, so Aya's objects call both directly
instead of their `aya_*` aliases; owner reads through `owner` locals and
raw +0x13C/+0x13E/+0x174/+0x751 offsets name `current_action`,
`sequence_index`, `attack_state.health` and `work_flag_1`. The Aya spawns
still go through the two local call views noted earlier.

`fold_view.py` finds a view declared in any header the source includes.
When two sources share a view, the second fold needs the view's header
restored and its rel32 names remapped from the previous bindings, as done
here by hand.

Oracles: 328 affected units replay exact.

### Reimu's action state — 2026-12-19

`Reimu::update_slot_28` (0x00478FA0) replaces `ReimuActionStatePreludeView`.
Reimu, Marisa and Suika test the stage-surface check at 0x00435DC0 as a
byte (`test al, al`) where other callers test the full `int`, so
`Character` declares `unsigned char is_at_stage_surface()` bound to the
same body as the free `is_y_at_or_below_stage_surface`, as with Komachi's
landing check. 327 affected units replay exact.

Alice's action state folds and compiles but still schedules the x87 loads
of `facing * packet[0]` in its four object-821 spawns differently from the
target; swapping the operands and narrowing the group argument did not
move it.

### Marisa's and Sakuya's action states — 2026-12-19

`Marisa::update_slot_28` (0x004A3710) and `Sakuya::update_slot_28`
(0x004CADB0) replace their action-state views. `Character.hpp` now also
declares `is_state_13c_in_32_95`. `fold_view.py` finds indented view
classes and drops forward declarations of the view instead of turning them
into a second, namespaced declaration of the owner. 329 affected units
replay exact.

### Suika's action state; input counters are unsigned — 2026-12-19

`Suika::update_slot_28` (0x00598990) replaces its action-state view. Two
`Character` types came out of it, both matching the views that had them:

- `released_a` .. `released_bc` are `unsigned`: Suika tests
  `released_a > 0 && released_a < 3` with unsigned jumps.
- `FighterInputSnapshotValues::buttons` (the previous frame's press
  counters, `previous_input.buttons[0..5]`) are `unsigned`, like the
  `input_a` .. `input_bc` counters they copy.

`fold_view.py` maps view members onto arrays inside expanded members
(`previous_input.buttons[1]`). Suika's grab poses call the opponent's
`set_action`, which its view had named `set_action_and_finalize`.

Aya's action state (0x00602250) folds and compiles but its object-816 spawn
adds `packet[2] + position_y` with the operands loaded the other way round;
none of the differing field types moved it. Aya's local loop counter is now
`shot`, freeing the name of the `counter` helper.

Oracles: 331 affected units replay exact.

### Udonge's action entry — 2026-12-19

`Udonge::finalize_action` (0x005D0E60) and its helper
`Udonge::reset_action_visual_state` (0x005D06D0) replace their views. All
15 fighters' action entries are now `finalize_action` overrides on their
own classes. 124 affected units replay exact.

### Dead views removed — 2026-12-19

`scripts/semantic/drop_dead_views.py` deletes view classes that no source
line uses outside their own declaration and offset/size checks, repeating
until nothing changes, and drops the bindings named after them. The first
run removed 21: the per-fighter `*EntryMotionView` helpers left behind by
the object folds, Iku's and Reimu's peer views, five unused battle
controller dependency views and a few loader views. Game bodies unchanged;
408 affected units replay exact.

### Dead view clusters — 2026-12-19

The object folds left each `<Fighter>Object{Update,ActionState}.hpp` with
its old receiver, owner and base views (`*UpdateMotionView`,
`*UpdateOwnerView`, `*AttackBase`, `*LifetimeBase`), which named only
each other, so `drop_dead_views.py` kept them. It now computes the dead
set as a greatest fixed point: a class is live only if some line outside
the spans of dead classes names it. `--any-class` extends the scan from
`*View*` classes to every class, keeping local `struct X {...} var;`
types and `*Checks` structs, and counting only assertion lines (not every
`sizeof`) as non-uses.

Removed 87 classes, among them the stale `ProfileMenuBaseDataLifetime`
(now `PlayerSlotRecord`), `ScoreDefaultRecord24`, `SelectString24` and
three headers left empty. 35 bindings named the deleted views. Game
bodies unchanged; 464 affected units replay exact.

### Entry scratch resets are `reset_transform` — 2026-12-19

Six action entries (Aya, Iku, Komachi, Marisa, Patchouli, Yukari) reset
the sprite transform through `reinterpret_cast<*EntryScratchView *>(this
+ 4)->reset()`. `+4` is the `AnimationObjectBase` subobject behind
`AnimationObject`'s vptr and the callee is 0x00435110, so they now call
`reset_transform()` directly. The 13 `*ActionInitialization.hpp` and
similar headers this left empty are deleted. Game bodies unchanged; 15
affected units replay exact.

### Subobject call views in the action states — 2026-12-19

Youmu's and Iku's action states called `reset_transform` (0x00435110) and
`set_velocity_polar` (0x00435160) through views of `this + 4` and
`Environment::set_global_pair` (0x00434E10) through a view of
`this + 0x130`; both offsets are base subobjects of `AnimationObject`, so
the calls are now plain member calls. Sakuya's objects test the wide
retire bounds with `SakuyaObject::is_outside_wide`, an inline method on
`position_x`/`position_y`, instead of a view of `this + 4`. The unused
`MOTION` macros and their views in Alice's and Iku's object entries are
gone. Alice's action state keeps its scratch view until it is folded.

Oracles: 46 affected units replay exact. In the game only Sakuya's object
update (the root that now calls the inline method) changed.

### Engine math helpers have one declaration — 2026-12-19

Eleven action states declared their own names for the engine's angle and
random helpers (`aya_atan`, `komachi_random`, `suika_sine_int`, ...),
each bound to the real function in the game link. `engine/BattleMath.hpp`
now declares the helpers at 0x00406330..0x004067D0 once, and the action
states call them by name; Tenshi's BGM and fade calls use
`set_bgm_volume`, `start_scene_fade_in/out` and `play_bgm`. Where an
alias returned `unsigned` for `selector_random_roll` (all but Aya's and
Sakuya's), the call is cast to `unsigned`, which keeps the unsigned
arithmetic the targets compile. 72 bindings are gone.

Oracles: 11 affected units replay exact. In the game, LTCG now sees the
helpers' callers directly: `absolute_scalar_float`,
`lookup_orientation_tangent`, `set_bgm_volume` and `start_scene_fade_out`
changed convention or were inlined, so the 18 roots that call them
changed too; no other body changed.

### Environment owns the stage music; fighter command and system virtuals — 2026-12-19

Question: whose method is the stage/music publisher at 0x00434DE0?

Observed: the target's RTTI lists `Environment` as an empty base at +4 in
`CBattleManagerBase` (and Normal/Arcade/Story), `CInfoManagerBase`,
`BackgroundBase` and `CScenarioData`, and at +0x130 in every
`AnimationObject`. Every caller of 0x00434DE0 passes one of those
subobjects: the battle managers `&frame_counter` (+4), the scenario
interpreter `&system_effects` (+4), the fighters' system command and
Tenshi's spell `this + 0x130`. Its neighbours 0x00434E10 and 0x00434E90 are
already `Environment::set_global_pair` and `announce_weather`.

Names: `Environment::set_stage_music(stage, value)`; `CBattleManagerBase`
and its `BattleController` view now derive from `::Environment`, so the
calls need no receiver cast. `BattleAudioSetupView`,
`FighterEvent130SystemView` and `TenshiEvent130` are gone.

The command builder 0x00476B10 and the system-command handler 0x004773A0
were view methods bound to `CharacterEx::build_command_flags` and
`CharacterEx::handle_system_command`; both are now those virtuals, and
`Character::match_command` (0x00463500) is the matcher. The system command
calls `g_shared_event_state` directly. That global and
`g_global_battle_setup_state` are two declarations of the camera at
0x006FBCC0, still to merge.

`fold_view.py` reads layout reports through the tracked
`scripts/semantic/class_layout.sh` (`compile-unit.sh` passes
`TH105_EXTRA_CL_ARGS` through); the old runner under `build/` was gone.

Oracles: 396 affected units replay exact. In the game, the three
`Environment` helpers and `handle_system_command` changed convention under
LTCG now that their callers name them, and the 26 callers (each fighter's
`handle_character_event`, the battle-manager setup paths, the scenario
update and the practice controls) changed with them.

### Battle camera — 2026-12-19

Question: are `GlobalBattlePairState`, `SharedEventState`,
`BattleBackgroundLayoutView`, `BattleBackgroundLayoutRenderView` and the
byte array `g_global_battle_setup_state[]` one object?

Observed: all five name 0x006FBCC0, and their methods are the contiguous
run 0x00426B80..0x00427320. Direct reads outside the methods touch only
+0x0C/+0x10/+0x14 (sprite transforms, collision debug, BG04) and the
viewport +0x5C..+0x68 (object bounce and retire tests). Inside the
methods, 0x00426BB0 frames the two tracked positions (+0x44..+0x50): the
zoom from the diagonal of their span, clamped to [0.5, 1]; the centre from
their midpoint; the lift from their height. Each of the three can be
replaced by a forced value (+0x20/+0x24/+0x28, flags +0x2C..+0x2E) that
the three setters 0x00427290..0x004272D0 write. 0x00426DF0 eases
+0x14/+0x18/+0x1C toward the target at fixed rates, runs a decaying shake
(+0x30..+0x40, amplitude *0.95, phases +83 and +107 degrees a frame) and
derives the screen offset +0x0C/+0x10 and the viewport. 0x00427280 only
writes the shake amplitude; 0x00427200 places background layers from
the centre plus shake, scaled by per-layer parallax.

Names: `BattleCamera g_battle_camera` with `compute_target`,
`follow_target`, `track_positions`, `reset_tracking`, `apply_to_sprite`,
`place_background_sprite`, `start_shake`, `force_center_x/y`,
`force_scale` and `snap_to_target`; the fighters' forwarders are
`Character::force_camera_center_x/y` and `force_camera_scale`. The old
background view's `left/top/right/bottom` at +0x18/+0x1C/+0x30/+0x34
were the centre and the shake offset. The sources are
`BattleCameraBackground.cpp`, `BattleCameraForcing.cpp` and
`BattleCameraForwarders.cpp`; the two relocation rows are one.

Layout: offsets of the forced values, shake, tracked pointers, viewport and
the 0x6C size.

Oracles: 336 affected units replay exact. In the game only the callers of
`compute_target` and `follow_target` changed (they called a `__fastcall`
alias before) and `snap_to_target`.

### The battle HUD owns its effects and counters — 2026-12-19

Question: what is `g_info_manager` (0x006FBCA8), which code reached
through ten views and a 0x16C-byte stub?

Observed: the scene bootstrap stores a `new CInfoManagerNormal` or
`CInfoManagerStory` there, and RTTI gives `CInfoManagerBase` an empty
`Environment` base at +4. Every view lined up with a member of the real
class: the four vtable views call slots 3..6 (`bind_fighters`,
`update_info`, `render_info`, `emit_record_effect`); the transition and
emitter views call 0x0046E9D0/0x0046EA10/0x0046EB00 on the effect manager
at +4 (vslot +0x0C is `spawn_effect`); the `+0x494` views read the HUD's
slide-in counter, which the info phases count up to 30 and Story counts
down, and the effect visual eases with `cos(3 * n)`; the stub's
`indexed_entries` at +0x16C are `short_records`, and 0x0046A8A0 resets one
(timer 10, progress and value 0, mask 0, entries cleared).

Names: `CInfoManagerBase::emit_effect`, `publish_transition_effect`,
`publish_transition_effect_at`, `slide_progress`;
`InfoShortRecord34Runtime::reset_combo`. Story's battle manager (and its
`BattleController` view) holds `CInfoManagerStory *info_manager` at +0x8C
and calls `bind_story_values_471d00` and `refresh_roster_state_471ec0`
directly. The views `PostSequenceTransitionView`,
`PostSequenceContextView`, `InfoEffectEmitterView`,
`InfoVisualManagerView`, `StoryInfoPhaseCounterView`,
`InfoManagerPhaseCounter494View`, `HitExchangeIndexedEntry` and the four
vtable views are gone.

Oracles: 254 affected units replay exact on the first build. In the game
only the three Story functions that call the Story HUD changed.

### Spell card banner — 2026-12-19

`PlayerIndexedCallbackView` (0x00432DE0) and the byte alias
`g_battle_scene_renderer + 0x1D4 + i * 0x154` addressed the HUD's
`long_records[i]`, whose render (0x004325C0) and update (0x004327C0) slide
a frame sprite and a name sprite in, hold them and fade them out. 0x00432DE0
resets that animation and loads the declared card's name from the
fighter's spell deck (bound at 0x00432550 from `fighter + 0x4F0`, now
`&fighter->spell_deck`). The class is `SpellCardBanner` with `bind`,
`render`, `update` and `show_spell_card(record_id, hold_frames)`; the
view's angle and colour names were wrong guesses for the position,
velocity, alpha and name scale.

Plain member names collided twice with locals (`float scale = scale`,
`int timer = timer`) and once with a parameter (`duration = duration`);
each compiled and failed its unit. `rename_members.py` checks for this;
hand-written renames must too.

Oracles: 348 affected units replay exact. In the game nine callers of the
HUD's virtuals (the battle pipelines, Story's post-update wrapper and
`crush_spirit_orbs`) changed under LTCG; their units replay exact.

### The battle manager base owns the fighter pair and the phase — 2026-12-19

Seven views of `g_scene_renderer` (a `CBattleManagerBase *`) read the two
fighters at +0x0C/+0x10, some by a variable index, the phase at +0x88 and
vslot 3, and call vslot 14 (`render_battle`). Normal and Story both keep
+0x74..+0x8B the same way, so those words move into the base:
`Character *fighters[2]`, `scene_result` (+0x84, what the frame update
returns while a menu is up) and `battle_phase` (+0x88, which selects the
pipeline the frame update runs). Vslot 3, `dispatch_battle_state_frame_472b20`,
is `update_frame`; the network battle scenes call it once per received
frame and switch on its result. `SceneRendererView`,
`BattleSceneRendererView`, `BattleNetworkUpdateRenderer`,
`SceneRendererFighterPairView`, `NormalSceneRendererProfileView`,
`LocalPracticeSceneView`, `PracticeSceneView` and `WinQuoteOwnerView` are
gone.

Oracles: 51 affected units replay exact. In the game the two network
battle updates and the Story HUD's `bind_fighters` changed under LTCG; their
units replay exact.

Runtime trace, build `ffe1c9ca`: the Reimu vs Marisa replay played to its
end with 10,936 frames in common with the original's trace; one frame
(round 5, frame 1425) differs only in the RNG index and three fields the
next frame agrees on, a snapshot taken mid-update. The run used Wine with
no PulseAudio and ALSA's `null` device: with every audio driver disabled
TH105 reports that DirectSound failed and exits.

### BattleController is the Story battle manager — 2026-12-19

`BattleController` had Story's 0xA8 layout, and the link bound each of
Story's virtual slots to one of its methods; its `run_phase_0..6` are the
base's pipeline slots 4..10 in the same order as the Normal manager's
`update_frame` switch. Its methods are now Story's overrides, and the pair
setup 0x0046AE70, which Normal and Arcade also call, is
`CBattleManagerBase::initialize_fighter_pair`.

The base's address- and slot-named virtuals take the names their
implementations support: slot 11 `on_fighter_defeated(fighter)` (Normal
marks the fighter's KO), slot 12 `advance_round_resolution`, slot 13
`enter_battle_phase(phase)` (every implementation first stores
`battle_phase`) and slot 16 `update_battle_input` (scripted input, the
pause menu, practice controls). The menu constructors that took a
`BattleController *` take a `CBattleManagerBase *`.

A method rename also has to rewrite bare `symbol_base` keys, and two
classes' methods that end up with the same new name must keep their own
units: the slot-12 rename briefly pointed Normal's unit at Story's symbol.

Oracles: 50 affected units replay exact. In the game five functions of the
Story manager and its HUD and phase-context callees changed under LTCG.

### Story continues — 2026-12-19

`ContinueOwnerRuntimeView` and `ContinueOwnerView` were two more views of
the Story battle manager: the continue menu decrements +0xA0 and sets
+0xA4, Story setup stores 3 and 0 there, and the round transition offers
a continue while +0xA0 is positive. They are
`CBattleManagerStory::remaining_continues` and `continued`, and
0x00471180, which the menu calls after a continue to restart the round, is
`CBattleManagerStory::continue_battle`. Its two vtable views resolve to
`Character::initialize_battle_state` (vslot 17) and the HUD's
`bind_fighters`; the pair setup's vslot-17 cast is the same call.

The continue menu declares `dispatch_indexed_event` and
`is_menu_initial_press` with C linkage while `Collision.hpp` and
`BattleController.hpp` declare C++ ones, so once the Story header is
included the calls are qualified with `::`; the two declarations of each
are still to merge.

Oracles: 13 affected units replay exact; the game's code is unchanged.

### One declaration each for the menu press test and the sound event — 2026-12-19

`is_menu_initial_press` (0x0043ABD0) had 21 local declarations: C and C++
linkage, `int` or `unsigned char`/`bool` parameters, and one alias named
`is_menu_control_pressed` returning `unsigned char`; three bindings tied
them to the definition. `dispatch_indexed_event` (0x0043B1A0) had a dozen,
half of them `extern "C"`. Each now has its one declaration
(`input/MenuInput.hpp` with the definition's
`(unsigned char, bool, bool, bool)`, and `audio/IndexedSoundEvents.hpp`),
which the headers that used to declare them include.

Oracles: 275 affected units replay exact. In the game LTCG now sees every
caller of both functions: `dispatch_indexed_event`'s own body and 25
menu, battle-input and dispatcher callers changed.

### The battle manager base owns collision — 2026-12-19

`CollisionContext` overlaid `CBattleManagerBase` exactly: the fighter pair
at +0x0C, running overlap bounds at +0x1C..+0x28, the three
`CollisionList[2]` families the base already constructs (+0x2C, +0x44,
+0x5C) and the deferred counters at +0x74/+0x7C. Its 33 methods (box and
shape tests, outcome paths, hit resolution, body collision and the
per-frame collision phase) are now members of `CBattleManagerBase`, whose
lists are named `fighter_attackers`, `hittable_objects` and
`object_attackers` after the view's evidence-backed names. Calls that
cast the manager to the view lost the cast.

The two fastcall helpers that take the manager clear both fighters'
input: 0x0046B080 every direction, button and command flag
(`clear_fighter_input`), 0x0046AFF0 only A, B, C and B+C
(`clear_fighter_attack_input`). Local `void *` declarations and Story's
thiscall `_view` wrappers of them are gone.

`CollisionPhase` and `ClashContext` still view the same object with
`std::list<void *>` lists and a `PhaseFighter` view of `Character`.

Oracles: 236 affected units replay exact. In the game the helpers whose
aliases went away (`clear_fighter_*`, body collision) and the 13 manager
pipelines that call them changed under LTCG.

### GameConfig's network settings — 2026-12-19

The connect menu's three views of `GameConfig` name what the
configuration loader stored as `timeout_38`, `values`, `timeout_44` and
`recent_entries`: the hosting port (default 10800), the remote address
(default 192.168.0.1), the remote port and the connect history the menu
lists (at most ten entries of up to 1024 bytes are saved). They are now
`server_port`, `remote_address[4]`, `remote_port` and `connect_history`.
The menu's views of the config still have to be replaced.

Also found while tracing the network owner: `CriticalSectionWrapper` is
0x1C bytes, so the two `ScenePacket0C` records sit at +0x64 and +0x70 as
the base constructor stores their vptrs, and the client's and server's
`set_state`/`state` (0x0043CD10, 0x0043CBA0) are `payload[0]` of the first
and second packet, read with `movsx`.

Oracles: 36 affected units replay exact; the game's code is unchanged.

### Obsolete uncompiled variants — 2026-12-19

37 sources are compiled by no exact unit and no game file and included by
none. Five of them were superseded copies whose functions the compiled
sources define: the two file-buffer loaders (now
`FileBufferContext::load_plain`/`load_encoded` in `CsvFileLoading.cpp`, which
deletes with `delete[]` as the target does), a BGM handle allocation and
service shutdown (the methods of the BGM load service), and an older title
resource release (`TextureHandleRuntime.cpp`). They are deleted with their
views. The rest hold the only source of some function (Ogg decoding, SFL
loop metadata, the spell texture pool, explicit STL instantiations) and
stay. The game's code is unchanged.

### BGM service names — 2026-12-19

The game's BGM owner at 0x007026E0 and its stream allocator were complete
classes named as views: `BgmLoadServiceView` is now `BgmService` and
`BgmLoadManagerView` `BgmStreamManager`. The exact unit
`exact-first-bgm-service-lifetime` still verifies the constructor,
destructor, shutdown, handle allocation and stream allocator through its
hand-copied context (`BgmServiceLifetime.cpp`, `BgmStreamAllocation.cpp`).
Renaming that context's classes to the production names broke its LTCG
link (its export and preserve lists name the copies, and
`exact-first-bgm-stream-lifetime` compiles `BgmStreamAllocation.cpp` on its
own), so the copies keep their names until the unit is rebuilt on the
production sources.

Oracles: 12 affected units replay exact; the game's code is unchanged.

### Fighter movement, render and facing views — 2026-12-19

`FighterMovementActionStateView` and `FighterRenderView` fold into
`Character` (`update_movement_action_state`, 0x0045AF60, and `render`).
The render history countdown at +0x670 is tested with a signed jump
(`countdown <= 0`), so `Character::render_countdown` is an `int`, as the
view had it. The facing update 0x0045E070 (`update_fighter_facing_from_other_x`)
now reads the fighter and its opponent through `Character`; its view
existed because, earlier, the growing `Character` type made VC8 hoist the
opponent load, which no longer happens.

Oracles: 339 affected units replay exact; the game's code is unchanged.

### Command gates read named members — 2026-12-19

`CommandGates.cpp` reached its fields through byte offsets and a
`FighterActionRepeatView`. Mapped through the compiler's layout of
`Character` and `CharacterEx`: +0x724 is `primary_command_flags`
(also tested as a byte, `test byte ptr`, which the `int` member emits the
same way), +0x13E `sequence_index`, +0x12C `rotation_z`, +0x75A
`opponent_in_spell`, +0x740 `work_float_1` (the flight direction's angle)
and +0x47F the count of air dashes and flights since the fighter last
touched the ground: `update_movement_action_state` clears it on landing,
actions 202, 203 and 214 increment it and refuse above a limit. It is now
`air_action_count` (was `byte_47f`). The three gates that touch
`CharacterEx` fields (220–224, 225–226 and 214) are `CharacterEx` methods;
`set_action` is called as the virtual it is.

Oracles: 339 affected units replay exact. In the game the three gates
202, 203 and 214 and the 15 `dispatch_input` overrides that call the gates
changed under LTCG.

### Common fighter update and timers — 2026-12-19

The common update calls the fighter's vslots 18 and 20
(`update_movement_action_state`, `dispatch_input`) and the state window
vslot 2 (`set_action`) as virtual calls instead of through slot views. One
call stays hand-written: the random retreat (actions 0xB4/0xB5) loads the
vtable before it rolls, which a virtual call with the roll as its argument
does not. The per-frame timer pass names what it reached by offset:
`render_countdown`, `weather_seal_time`, `texture_state_duration`,
`gate_4b0`, and `field_4a4`/`limit` (cleared as `short` index 594/593), and
calls `dispatch_indexed_event_member` directly.

Oracles: 4 affected units replay exact. In the game only
`decrement_fighter_timers_and_cleanup`, which lost its alias call, changed.

### Fighter fields behind offset macros — 2026-12-19

The fighters' input policies, CPU policies, control modes and two action
entries read their fields through local macros (`S(0x13C)`, `I(0x6B4)`,
`C(0x104)`, `FIELD(type, offset)`): about 5,750 uses in 29 files.
`scripts/semantic/name_field_macros.py` replaces a use with the owner
class's member at that offset when the compiler's layout puts a member of
exactly the macro's type there (or an array of it), so `S(0x13C)` becomes
`current_action`, `I(0x6B4)` `input_horizontal`, `C(0x609)`
`skill_levels[5]`. 4,170 uses were replaced. The rest disagree in
signedness with the member (`U(0x728)` on the `int` secondary command
flags, `I(0x180)` on the `unsigned` collision result), sit inside a member
(`B(flag)` with a variable offset) or name pointers as bytes; changing
their types decides comparison jumps, so each needs its own check.

Oracles: 29 affected units replay exact; the game's code is unchanged.

### Remaining fighter offset macros — 2026-12-19

The command flags at +0x724/+0x728 are `unsigned`, as the folded command
builder's view had them; every policy reads them as `U(...)`. For the
other macro uses whose member has the other signedness,
`name_field_macros.py --cast` writes the read as
`static_cast<MACRO_TYPE>(member)` and the write as the plain member: the
policies test `collision_result`, the input counters `input_a..input_ab`
and `landing_slide` with signed jumps while other code compares them
unsigned, so the cast states which comparison each reader compiles. 1,122
uses in the fighter directories and the 535 of Komachi's shared CPU
policy (`CpuActionPolicies.cpp`, bound to eleven classes) are named; the
opponent reads `PEER(0xF0)` etc. are `attack_state.opponent->position_y`.

Oracles: 339 affected units replay exact; the game's code is unchanged.

### Attack objects own their sequence virtuals — 2026-12-19

`AnimationSequenceObjectView` held the bodies of `AnimationObject::set_action`
and `set_action_sequence` (0x00435200, 0x00435220) and of AttackObject's
seven sequence virtuals and `apply_sequence_frame` (0x0045C110..), each
bound to its owner. Its fields name what `AttackObjectState` kept as bytes:
+0x15C is the current block (`PatGroup *sequence_block`; `PatGroup` is the
sequence block, `AnimationSequenceBlock` a typedef of it) and +0x160 the
fighter's `std::map<int, PatGroup *> *action_tree` (was `unsigned`), whose
blocks chain through `next`/`previous_18`. The bodies are now the owners'
methods. The view returned `int` from the tail calls; the declarations and
the effect hierarchy's overrides return `void`, and the `void` bodies
compile to the same tail jumps. Three fighter calls through the view's
slot 2 are plain `set_action` calls.

Oracles: 390 affected units replay exact; vtable audit 0 wrong. In the game
`apply_current_frame`, both `apply_sequence_frame`s, AttackObject's
`set_action`/`set_action_sequence` and Youmu's `apply_owner_record` changed
under LTCG now that they call each other directly.

### Effect emission and system sounds belong to AnimationObject — 2026-12-19

Effect objects derive from `AnimationObject` only, yet their entry and
update views were bound to `AttackObject::emit_effect` (0x00435240) and
`Character::dispatch_indexed_event_member` (0x004359F0). The first passes
`this` to the effect sink as the effect's context, the second only plays
system sound `index`; neither touches an attack or fighter field. Both are
now `AnimationObject` methods, which fighters, objects and effects
inherit.

Oracles: 390 affected units replay exact; the game's code is unchanged.

### Effect object entry — 2026-12-19

`fold_view.py` now folds into the effect classes (`EffectObjectBase`,
`EffectObject`, `WeatherEffectObject`, `InfoEffectObject`,
`CSelectObject`, declared in `EffectObjectHierarchy.hpp`).
`EffectObject::initialize_effect_action` (0x0065BF90) replaces
`EffectObjectEntryView`. `EffectObject`'s +0x170/+0x174 are per-action
floats (`work_float_0/1`: a growth rate, a fade phase, an alpha decay, a
spin). The effect managers pass the emitting object as an `int`
`spawn_context`; the effects that read it are emitted by fighters
(`limit` at +0x4A2), so `context_fighter()` reinterprets it as a
`Character *`, reading it anew each time as the target does.

Open: `EffectObject::update_slot_28` (0x00659AA0) folds and compiles but
loads `position_y + velocity_y` in case 101 with the operands swapped,
like Alice's and Aya's action states; the `active` and spawn-context types
and the operand spelling did not move it. The weather and HUD effect
views need their owners' +0x170.. fields typed first.

Oracles: 9 affected units replay exact. In the game only the folded entry
changed.

### Effect object update: the x87 order came from a callee signature — 2026-12-19

The open swap in `EffectObject::update_slot_28` (0x00659AA0) is not a field
type. Starting from the exact view source and changing one thing at a time,
only the view's `emit_effect` declaration flips case 101's
`fld [position_y]; fadd st, st(1)` to `fld st(0); fadd [position_y]`: the
effect sources declare the facing argument `int`, fighters declare it
`unsigned char`, and 22 fighter units stop matching with an `int` facing.
So, as with Komachi's surface test, the original had two declarations of
0x00435240 merged by identical-code folding: `EffectObjectBase::emit_effect
(int, float, float, int, int)` is declared for the effects and bound to
`AnimationObject::emit_effect`. With it the update folds exactly; the entry
calls it too.

Oracles: 10 affected units replay exact. In the game only the folded update
changed.

### Alice's action state: what the fold still needs — 2026-12-19

Retried with the effect lesson. Alice's view declared the spawn helper as
`int spawn_owned_object_via_manager(int, float, float, signed char, int,
const void *, int)`; declared that way on `Alice` (an ICF twin bound to
0x00465190), with the doll counters at +0x7A4 given an `int` view (the
defeat path clears two of them with one dword store) and the group
argument of the four object-821 spawns read as the low byte of
`work_short_1`, the folded root differs from the view build only in those
four spawns: the view schedules `movsx edx, al` (the facing for
`facing * packet[0]`) before `sub esp, 8` and multiplies by the packet
word in memory, the fold after it, loading the packet first. Ruled out:
the view's virtual signatures (`select_sequence(int)`, `int`-returning
slots), `emit_effect`'s id width, a `signed char` group, a byte member at
+0x732 instead of the cast, the operand spelling, and the owner field
types that differ from the view (`landing_slide`, `pending_time_stop`,
`graze_time`, `weather`, `fighter_category`). The later
[Alice fold](#alices-action-state-belongs-to-alice) resolves the four spawns.

### Weather effects — 2026-12-19

`WeatherEffectObject::initialize_effect_action` (0x00664E10) and
`update_slot_28` (0x00663B70) replace their views. Its +0x170.. fields,
bytes until now, are `retiring` (set once the current weather,
`g_event_runtime_state`, differs from the effect's; the effect then fades
out), `spawn_weather` (that weather at spawn, 16 for none), `drift` and
`state_17c`. The two partial state structs (`WeatherEffectState`,
`EffectObjectState`) are gone.

Oracles: 12 affected units replay exact. In the game the folded update,
`AnimationObject::set_sprite_uv_size` (no longer reached through an alias)
and Iku's and Komachi's object updates, which call it, changed under LTCG.

### HUD effects — 2026-12-19

`InfoEffectObject`'s update (0x0065CB40), render transform and action entry
replace `InfoEffectUpdateView` and `InfoEffectVisualView`. Its +0x170/+0x174
are `slide_factor` (1, -1 or 0: how the effect follows the HUD's slide-in,
`(1 - cos(3 * slide_progress)) * 200 * slide_factor` pixels) and
`fade_timer`. The two helpers 0x006609C0 and 0x006609F0 ignore their
receiver while every caller loads the effect into ECX, so they are
`InfoEffectObject::emit_info_effect` (a HUD effect through the info
manager) and `set_battle_pending` (stores `g_scene_renderer->pending`;
`g_effect_scene_state` was an alias of the battle manager). The
`AnimationObject` byte at +0x134 draws the sprite in screen coordinates,
skipping the camera and the y flip: `screen_space` (was `flag_004`).

Oracles: 396 affected units replay exact. In the game the three folded
functions, `emit_info_effect`, the network battle updates and Story's
`bind_fighters` (readers of the battle manager the alias hid) changed under
LTCG.

### Tinted sprite draws belong to CSpriteEx — 2026-12-19

`SpriteRenderEffectView` added no fields to `CSpriteEx`; its four methods
(0x006654D0 `render_rgb`, `render_alpha_rgb`, `render_luma`, 0x006656E0
`render_luma_alpha`) set the battle effect's tint vectors and draw the
sprite through it, or draw it plainly when the tints are zero. They are
`CSpriteEx` methods now, and the animation colour modes and the
background layers call them on their sprites without a cast. The game's
code is unchanged; 565 affected units replay exact.

Runtime trace, build `24e79d01`: the Youmu vs Marisa replay matched the
original's trace on all 5,813 common frames.

### Auxiliary sprites and secondary animations — 2026-12-19

The object an animation's `aux_sprite` points at (0x108 bytes, a
`CSpriteEx` and its own transform) and the trailing ribbon a character
object's `secondary_renderer` owns (0x54 bytes, two point deques and a
vertex strip) were complete classes named as views; they are
`AuxiliarySprite` and `SecondaryAnimation`, and their pointer-only twins
(`AuxiliarySpriteRenderView`, `SecondaryAnimationRenderView`) are merged
into them, `finish_render_pass` (0x004350F0) included. The ribbon's
`initialize` (0x00430750) took views of its owner and frame record; they
are an `AnimationObject` (position, texture handles) and a `PatRecord88`,
whose texture index and size words the ribbon reads as signed
(`static_cast<short>(texture_index_bits)`).

Oracles: 400 affected units replay exact. In the game the ribbon's update
and render and two render callbacks changed under LTCG.

### Character objects draw their own layer — 2026-12-19

0x00493820, which the object managers call for each draw layer, compares
the layer with the object's `draw_layer` (+0x33C) and draws the auxiliary
sprite, the ribbon and the frame. It is `CharacterObject::render_group_callback`;
`AnimationRenderObjectView` and its frame view are gone. 131 affected
units replay exact.

### Design objects are CDesignObjectBase — 2026-12-19

Every menu, HUD and result screen held its design objects as
`UiDesignObject *`, a view with a raw vtable array and `x`, `y` and
`enabled` members. The objects are the `CDesignObjectBase` the design
loader creates (sprites, gauges and numbers, seven-slot vtables), so
the view is gone and all 49 files use the class. Its members now have
names: `origin_x`/`origin_y` (+0x04/+0x08), `position_x`/`position_y`
(+0x0C/+0x10) and `enabled` (+0x14). The scenario result screen's two
object views went the same way. The character select's per-player name
pointers, cast to a design object to reach vtable slot 7, are
`CSprite *player_names[2]`: slot 7 of `CSprite` is `render(x, y)`.

Oracles: 269 affected units replay exact and the game's code is
identical to the previous build.

### Menus hold a CDesignBase — 2026-12-19

Seven menus (connect, select, scenario select, profile, replay, result,
music) held `TitleDesignResource`, a copy of `CDesignBase` with a raw
vtable array, a hand-written red-black tree (`UiDesignTree`) and its own
`bind_object`/`bind_object_alt` definitions that the game link bound to
the real ones. They hold a `CDesignBase` now; `prepare(id)` was
`render_through` (slot 8). `DesignResource.cpp`, `DesignTree.cpp` and
four link aliases are gone.

A probe settled the one doubt: VC8 does not devirtualize a call on a
member object (`design.render()` loads the vtable), so the menus' indirect
calls need no pointer. The scenario select constructor (0x00425350) is
the one place where the target inlines `find_object`, with `this` in a
register; `CDesignBase::find_object_inlined` is that body, and spelling
the lookup out with the member's `std::map` instead left the loop's
registers different.

Oracles: 251 affected units replay exact. In the game the menus'
constructors and destructors change, because they now call
`CDesignBase`'s constructor and destructor directly and LTCG inlines them.

### HUD gauges and round outcomes — 2026-12-19

The player panel bound its gauges through three views: one for the
gauge's value slot (+0x18+0xA0), one for the fighter's values and one for
`enabled`. The gauges are `CDesignGage` objects whose `CGage::value_a0`
takes a `TGageValue<T>`, and the target's RTTI shows that class is
`TGageValue<T> : IGageValue` at global scope; the source had it in
`th105` with no base, and the view interface `GageValueView` is now
`IGageValue`. The fighter values are `attack_state.health`/`max_health`,
`health_bar_target`, `spirit`, `card_gauge` and the field at +0x488, which
counts toward 4800 to give back a broken spirit orb (`orb_repair`). The
panel's effects are `InfoEffectObject`s released with `retire()`, and the
count the card row reads at +0x534 is the deck's
`spell_deck.selection_ids.size()`.

The battle managers' round bookkeeping had placeholder names:
`terminal_pending` is `defeated` (set by `on_fighter_defeated`),
`terminal_delay` is `round_marks` (rounds won in versus, counted up to 2;
the story player's remaining rounds, counted down from 3; the HUD shows
one marker per round), `terminal_finalize` is `lost_match` and `byte_4ec`
is `phase_ready` (the managers wait for both fighters before entering the
next phase).

Oracles: 439 affected units replay exact and the game's code is identical
to the previous build.

### The player HUD panel — 2026-12-19

`PlayerInfoPanel` (0xF8 bytes, one per side in the normal HUD) had
offset names and a union with the story panel's fields that nothing read.
The unions are gone and the members are named from what the panel does
with them: `side`, `shown_health` and `shown_trail` (the bar values that
chase `health` and `health_bar_target` by max/120 a frame), `health_bar`
and `trail_bar`, the five spirit orbs as `spirit_fill`, `spirit_full`,
`spirit_slot`, `spirit_broken` and `spirit_repair` (shown when the orb is
the one `orb_repair` is restoring), the card row as `card_fill` (the
`card_gauge` fill), `card_cost` (the slots the first card in hand
covers), `card_held` and `ready_glow` (the effects over a castable card),
`round_mark_1..3`, and `first_card_width`/`card_scale`, the width of the
first card slot's texture and the ratio of the second slot to it, which
`render_hand` uses to place and scale the hand. `initialize` (0x0046FD20)
takes the HUD's two `CDesignBase` layouts; `InfoDesignResourceSubobject`
and `InfoManagerResourceView` were views of `CInfoManagerBase::upper`,
`lower` and `effect_004`. `group_9c` stays unnamed: it is shown only while
the fighter's `unknown_4e7` is set.

Oracles: 44 affected units replay exact and the game's code is identical
to the previous build.

### The HUD's update and render — 2026-12-19

`CInfoManagerNormal::render_info`, `update_info` and the story manager's
pair read their own members through `this + offset` and seven local
vtable views. They now use `fighter_sprites`, `upper`/`lower`
(`render_offset_through` is slot 6, `render_offset` slot 7),
`effect_004` (`update_effects`, `render_effects_for_layer`), `ticks`,
`slide_progress` and the weather display, now `weather_seconds` and
`weather_numbers` (one shown under weather 16, the other otherwise). A
fighter's profile name is hidden when `fighter_category` is nonzero; in a
network session the names come from `CNetworkBase::sprites`, otherwise
from the player slot records.

One finding: the render only matches when the player slot record is
reached through an inline accessor. Calling `get_player_slot_record(0)`
directly for both the name length and the sprite leaves VC8 computing
`&string_0b4` again (a dead `add eax, 0xB4`). The record's type makes no
difference; a full-layout copy and `PlayerSlotRecord` behave the same.

Oracles: 37 affected units replay exact and the game's code is identical
to the previous build.

### The combo counter — 2026-12-19

`InfoComboResourceRuntimeView` was no view: it is the HUD's shared combo
layout, now `ComboDisplay`, with `hits`, `damage`, `rate_percent` and
`limit` bound to its four numbers and six modifier `labels`.
`InfoShortRecord34Runtime` is a side's `ComboCounter` (`bind`, `update`,
`render`, `reset_combo`): it shows once a combo reaches two hits, stays
`visible_frames` (180) after the last one, slides in over `slide_in`
frames and queues a `ComboLabel` for each new bit of the fighter's
`combo_modifiers`. `CInfoManagerBase` holds them as `combo_display`,
`combo_counters` and `spell_banners`.

Oracles: 43 affected units replay exact and the game's code is identical
to the previous build.

### Effect spawning, texture handles and the background offset — 2026-12-19

`CEffectManager::spawn_effect` (both copies) wrote the new object through
`EffectSpawnObjectView`; the fields are `EffectObjectBase`'s own:
`texture_handles = &resources_64`, `action_tree = &lookup`,
`spawn_context`, `position_x/y`, `facing`, `render_layer`, then the
virtual `set_action` (slot 2) and `initialize_effect_action` (slot 15).
The weather and effect "motion" views were `AnimationObjectBase::
set_velocity_polar` on the +4 subobject. `Environment::set_global_pair`
(0x00434E10) sets `BattleObjectManager::background_offset_x/y`; it is
`set_background_offset` and returns the manager.

The texture handle vectors hold `DesignTextureHandle`. The evidence: the
character constructor allocates `std::vector<DesignTextureHandle>` for
`texture_handles`; the one out-of-line `erase` the effect manager calls
(0x0040C270) is that instantiation's, and VC8 inlines
`vector<unsigned>::erase` but keeps the handle vector's out of line, so
`clear_effects_and_resources` matches with `resources_64.clear()` and no
noinline wrapper. The frame and auxiliary sprite readers match with a
`DesignTextureHandle` local passed to the handle overload of
`set_texture_options`. The two PAT loaders (`load_effect_resource`,
`load_pat_data_and_palette_resources`) still reach the vector through
offset casts as `vector<unsigned>`: spelled with the handle type their
frames shift by four bytes, which `assign`'s fill value does not explain.
They are the next thing to look at in this area, together with the
loader living on `IEffectManager` instead of being a `CEffectManager<T>`
member that ICF folds.

Oracles: 428 affected units replay exact. In the game the effect manager
clears and the two loaders change under LTCG with the vector
instantiation.

### A character's resource pointers — 2026-12-19

`Character`'s constructor and destructor reached `texture_handles`
(+0x130), `attack_state.action_tree` (+0x160) and the 64 sound handles
(+0x164) through an offset view. They use the members now;
`attack_state.wave_handles` is a `WaveHandle *` (was `unsigned *`; the
array is allocated as `WaveHandle[64]`), and `CharacterWaveHandle4` is
`WaveHandle`. The destructor matches only when it reaches the attack state
through a local `AttackObjectState *state = &attack_state`: with
`attack_state.wave_handles[i]` VC8 swaps the base and index registers of
the handle load (`[ecx+edi]` for `[edi+ecx]`). An index of type `int`, a
`this->` qualifier and a conversion operator on `WaveHandle` do not.

Oracles: 404 affected units replay exact and the game's code is identical
to the previous build.

### The fighter's input link — 2026-12-19

`Character::input_binding` was a `void *`. It points at a
`PlayerInputLink` — the input manager and the profile's
`direct_combo_buttons` flag — which sits in the player slot record at
+0x138 (was `input_owner` and `flag_13c`) or, in network play, in the
session at +0x1F0. With the type in place three views fold:
`FighterInputRuntimeView::update_input` is `Character::update_input`
(0x004631C0; it reads `hold.horizontal`, `vertical` and `buttons[0..5]`
and, unless the profile has dedicated pair buttons, counts A and B
pressed within two frames as A+B), `ScriptedInputView::update` is
`Character::update_scripted_input_state` (0x00463E40, until now a link
alias; its three "policy" slots are `build_command_flags`,
`update_cpu_action_policy` and `update_control_mode`, slots 21-23), and
the two pause checks read `link->manager->hold.buttons[6] == 1` instead
of a +0x58 view.

Oracles: 506 affected units replay exact. In the game
`update_scripted_input_state` and the two `update_battle_input`s change
under LTCG now that the function is defined directly.

### The spell card cut-in and the fighter phase lists — 2026-12-19

Five views covered one 0xAC-byte object at `Character+0x3D0`: the
portrait from data/stand/cutin that slides across the screen when a
fighter declares a spell card. It is `SpellCutIn` (`load` 0x004651E0,
`start` 0x004652B0, `update` 0x004652F0, `render` 0x004653F0, destructor
0x00465420), a `Character` member named `cut_in`; the views were
`CharacterSpriteResource98` plus 20 unnamed bytes, `FighterCutinResource`,
`FighterSequenceEffectView`, `FighterEmbeddedState3d0` and its runtime
twin, whose "color" vtable was the sprite's (`set_color`, slot 7
`render`). The face portrait at +0x338/+0x33C is `face_texture` and
`face_sprite`; the loader matches with `face_texture` as a
`DesignTextureHandle`, and the destructor then passes `face_texture.value`
(the handle overload shifts its registers).

`FighterPhaseContext`'s slot, fighter and release lists hold
`Character *`. The phase loops call `update_shared_state`,
`update_slot_28`, `render_main`, `render_to_battle_scene` and the object
manager's `invoke_slot_40_each`, `update_objects`, `render_group_each` and
`invoke_slot_30_each` instead of numbered view slots, and the four phase
helpers take `Character *` (one link alias fewer).

Oracles: 357 affected units replay exact. In the game three renamed
helpers and one caller change.

### Dead sources — 2026-12-19

Six source files were compiled by no unit and no game build and named no
function in the ledgers: `FighterBaseInitialization.cpp` (a hand-inlined
copy of the `Character` constructor, which `CharacterConstructor.cpp`
matches at 0x00462AB0), `FighterSequenceIterator.cpp`,
`SpellTreeDestroy.cpp`, `ScenarioEffectConfigDefault.cpp`, an empty
`SakuyaContracts.cpp` and the `TextFontMarkupNative.cpp` wrapper. They
and their two declarations are gone. Unbuilt files that a config input or
an open note still names (the Ogg decoder, the composite text and texture
token sources, the Aya scaffold) stay.

Oracles: 383 affected units replay exact and the game's code is identical
to the previous build.

### Practice settings and the battle menus — 2026-12-19

The 0x30-byte object at 0x006FA888 was `PairInputState` in one file and
`g_battle_input_gate`, `PresentationInputView`, `PracticeBattlePolicyView`,
`LocalPracticeSettingsView`, `PracticeBattleSettingsView` and raw `[8]`,
`+0x24` and `+0x28` reads elsewhere, held together by five link aliases.
It is `PracticeSettings` (`g_practice_settings`): `restore` and
`weather_locked` (the versus F-key toggles) and the practice menu's eight
`options` — `guard` (set each frame from `guard_policy`), `weather`,
`dummy_spirit`, `dummy_stance` (3 hands the dummy to player 2),
`dummy_movement`, `guard_policy`, `counter_hit` and `recovery`. Its three
functions are `reset` (0x00428030), `handle_function_keys` (0x00428070) and
`apply_to_fighters` (0x00428260); it derives from the empty `Environment`
tag, so `set_weather` needs no cast. `BattleInputGate` (the player 2 input
object) loses the two practice fields it had borrowed.

The battle managers built their menus through size-only stand-ins
(`SceneExitTransition`, the three `*DispatchView`s, `ContinueMenu`,
`EndMenu`); they now construct `CMenuBattle`, `CMenuPractice` (whose owner
is a `CBattleManagerBase`; its `menu_state` was `scene_result`),
`CMenuContinue` and `CMenuEnd`. The round reset calls
`reset_fighter_round_counters` directly. 15 link aliases are gone.

Oracles: 44 affected units replay exact. In the game 34 functions change
under LTCG, the menus' constructors and the newly direct helpers among
them.

### The battle effect pool — 2026-12-19

`g_effect_sink` (`EffectSink`, a nine-slot vtable view) was the battle
effect pool, `g_battle_effect_pool`, a `CEffectManager<EffectObject>`:
`release_all_effects` (slot 4), `update_effects` (5), `spawn_effect` (3)
and `clear_effect_context` (8), which the setup code calls with the
outgoing fighter as the context to drop the effects it spawned. Spawned
effects record their spawner as `spawn_context`, so
`AnimationObject::emit_effect` passes `reinterpret_cast<int>(this)`. The
relocation key and three stale alias rows are gone.

Oracles: 241 affected units replay exact. In the game
`CharacterEx::update_shared_state` changes under LTCG.

### Sound handles and the background sprite hand-off — 2026-12-19

`OpaqueWaveHandleService g_wave_handle_service` (two declarations) was
`g_wave_service_lifetime`, the `WaveServiceLifetime`. The character's 64
sound handles load with `attack_state.wave_handles[i].value =
g_wave_service_lifetime.load_wave(path).value`: `WaveLoadResult` now
overlays its handle token with a dword `value`, which the target's order
needs (the old inline `packed()` memcpy made VC8 read the result before
the array pointer); `packed()` is gone. `BattleObjectManagerRenderView`
was `BattleObjectManager::render_sprite` (0x00466AB0), which hands a
sprite to the topmost background renderer.

Oracles: 37 affected units replay exact. In the game 107 functions change
under LTCG: the sound-playing callers now see `dispatch_wave_handle`
directly.

### One CSV reader — 2026-12-19

`CsvReader` and `CsvReaderRuntimeInit` were byte-for-byte copies of
`CsvContext` (a deque of rows, a row and a field iterator, two parser
flags) with hand-written zeroing constructors and a destructor that
called `clear_rows`. The story script block, the filtered spell CSV
parser and the weather initializer now hold a plain `CsvContext`, like
the four readers that already matched with it. The implicit destructor
calls the rows deque's `_Tidy`, the same function as `clear_rows`
(0x0040FDB0), so those units map both names to it. `CsvReader.hpp` and
nine alias rows are gone; `next_string` takes a `std::string &`.

Oracles: 18 affected units replay exact. In the game 25 functions change
under LTCG, among them the block's constructor and destructor and the
filtered parser.

### The battle frame phases are manager methods — 2026-12-19

The managers called their three per-frame phases through member stand-ins
(`run_global_action_owned_phase_view`, `..._position_status_timer_...`,
`run_post_update_callbacks_view`) that link aliases bound to free
functions. Calling the free functions directly fails: the target loads
`ECX` with the manager before each call, so they are
`CBattleManagerBase::run_fighter_action_phase` (0x0046AF90),
`run_fighter_physics_phase` (0x0046AFA0) and `finish_frame`
(0x0046AFB0), which calls the virtual `update_presentation` (slot 15),
clears `pending` and runs the HUD and camera; `PostUpdateContextView` and
five alias rows are gone.

Oracles: 243 affected units replay exact. In the game 14 functions change
under LTCG.

### Call sites use the real function names — 2026-12-19

Nine callers declared a function or global under a local name that a
link alias bound to the real one: `update_background_pattern`
(`update_weather_emission`), `battle_input_recording_format_marker`
(`get_current_replay_header_code`), the `extern "C"` names
`close_config_menu`, `get_scenario_name` (`character_key_to_name`),
`prepare_result_match` (`prepare_title_match_mode`),
`prepare_scenario_match`, `reset_profile_menu_data`
(`initialize_default_player_profiles`) and `g_profile_name_list`, which
is `g_profile_ui_files`, the `CProfileList` whose `CFileList::contains`
the profile create and rename screens call. They use the real
declarations now; the relocation key at 0x006FD2C8 is the C++ name.

Oracles: 35 affected units replay exact. In the game 10 functions change
under LTCG.

### The attack state's collision tail — 2026-12-19

`AttackObjectState` ended in 0x153 unnamed bytes and an eleven-word
`tail_1ac`. The collision preparation view spells them out, and they are
now members: the prepared snapshot (`prepared_collision_result`,
`prepared_remaining_hits`, `prepared_frame` as a `PatRecord88 *`,
`prepared_sequence`, `prepared_action`, `prepared_facing`), the
`attack_box_count` and `hurt_box_count` (signed, as every reader treats
them), five `hurt_boxes` and `attack_boxes`, their `ShapeWords` edge
vectors and pointers, and the body `collision_box` with its pointer.
`ShapeWords` moved next to `LocalAabb`, and a frame's
`group_a_descriptors` holds `ShapeWords *` (the loader allocates them as
shapes). `AttackBounds` is the oriented extra box a script attaches: a
`LocalAabb box` plus `angle`, `pivot_x` and `pivot_y`.

`CollisionDebugObjectView` was `AttackObject::render_debug_geometry`
(0x0045E950): it outlines the boxes with
`RenderModeManager::draw_line` and draws a fighter's `untech_time` as a
bar. The preparation function itself (0x0045C500) stays on its view for
now: written against `AttackObject` and `PatRecord88` it compiles to the
same instructions except that VC8 swaps the base and index registers of
two descriptor loads, both as a free function and as a member, and a
local state pointer adds a frame slot. Its three helpers stay with it.

Oracles: 430 affected units replay exact. In the game the debug geometry
and `draw_line` change under LTCG.

### Object managers hold a std::list — 2026-12-19

`TObjectManagerBase::linked_objects` was the hand-rolled `CollisionList`
(a sentinel node, out-of-line `buy_sentinel` and destructor) while every
function that walks it went through a view declaring
`std::list<BaseObjectType *>` at the same offset. It is that
`std::list` now, and `ICharacterObjectManager::objects()` returns
`std::list<CharacterObject *> &`. The 15 character object managers'
constructors match unchanged; the four manager-base lifetime units map
the list's `_Buynode` (0x00435E50) and `_Tidy` (0x00435EB0) — the
functions `CollisionList::buy_sentinel` and its destructor stood for —
in each function's relocation list. The views that existed for this
member go in the following batches.

Oracles: 157 affected units replay exact. In the game 60 functions
change under LTCG, the object managers' lifetimes among them.

### Tracked-list views gone — 2026-12-19

With `linked_objects` a real `std::list`, the effect managers'
`EffectManagerTrackedState`, the system effect manager's two copies of it,
`TrackedObjectReleaseView` and the effect object's `pool_handle` prefix
view are gone: the template bodies use `linked_objects`, `handle_pool`
and `pool_handle` directly. 11 affected units replay exact.

### The object managers' template bodies — 2026-12-19

The 15 fighters' object pools and managers were stamped out by macros on
stand-in classes (`ReimuObjectPool`, `ReimuObjectManagerBase`,
`ReimuObjectManager`, Sakuya's hand-written copies) whose functions 30
link aliases bound to the template instantiations the vtables name. Their
bodies were the template bodies, already written once for the effect
managers. They are now: `CHandleManagerEx<T>::acquire`
(`ObjectPoolAcquire.hpp`), `TObjectManagerBase<T, B>::acquire_and_link_object`
and `preallocate_object_pool` (`TrackedObjectList.hpp`, now shared with
the effect managers) and `CharacterObjectManager<F, T>::spawn_object`
(`CharacterObjectSpawn.hpp`), with explicit instantiations for each
fighter. `SakuyaObjectManager.hpp` and the mirror types in
`RosterOwnedObjects.hpp` are gone; the pool acquire mappings use the
template's names.

Oracles: 46 affected units replay exact. In the game the 30 bodies are
the same code under their template names.

### An object's fighter — 2026-12-19

`AttackObjectState::related_object` was a `void *`. Every spawn passes a
fighter as `related` — the fighter itself, or an object's own
`related_object` — and the collision and manager code read fighter fields
through it, so it is a `Character *`, the fighter an object belongs to;
`opponent`, already typed, is copied from that fighter's. The spawn
interface takes `Character *related` and three casts at call sites are
gone. This settles the question that kept `AttackCandidate`,
`CollisionObject` and the object-manager runtime lane apart from
`AttackObject`.

Oracles: 411 affected units replay exact and the game's code is identical
to the previous build.

### The object managers' per-frame members — 2026-12-19

`CharacterObjectManager<F, T>`'s virtuals forwarded, through a cast, to a
non-template `CharacterObjectManagerRuntime` built on three views
(`CharacterManagerObjectRuntimeView` for the object,
`CharacterObjectManagerBaseRuntime` for the base, `CharacterObjectPoolRuntime50`
for the pool) and five aliases. They are now the template's own bodies:
`update_objects` skips the frame while the owner's opponent has stopped
time and otherwise runs `update_and_prune(&CharacterObject::update_for_manager)`;
the others call `invoke_each` with `on_manager_callback`,
`render_to_battle_scene`, `render_group_callback`,
`AttackObject::render_debug_geometry` and `replace_opponent`.
`CharacterObject::update_for_manager` (0x004937D0) holds an object while
its fighter's time is stopped unless `ignores_time_stop` (+0x344) is set,
then counts down hit stop before updating. What the runtime called
`replace_parent_each` retargets objects aimed at a replaced fighter: it is
`replace_opponent_each`. The iteration templates moved to
`TrackedObjectList.hpp` beside the acquire templates, with two new
overloads. The 15 specializations compile to the same code; the unit
checks Reimu's, and the vtable audit needs no forwarder rule any more.

Oracles: 430 affected units replay exact; the vtable audit reports 0
wrong. In the game the 15 copies now each exist (the link keeps them
apart) where the forwarders inlined one body.

### No more CollisionList — 2026-12-19

The battle manager's six collision lists (`fighter_attackers`,
`hittable_objects`, `object_attackers`, one per side) were the last
`CollisionList`s. They are `std::list<void *>` — the payload type the
collision code already casts from; typing the elements comes with the
`CollisionObject` fold. The array element constructor and destructor the
manager passes to the vector iterators (0x0046B1D0, 0x0046B1F0) are the
list's own out-of-line `list()` and `~list()`, and
`resolve_attacks_on_objects` (0x0046DB30) walks the lists with ordinary
checked iterators; the target keeps each loop's `end()` in a local, which
is how the source now spells it. `CollisionList.hpp`, `CollisionList.cpp`
and the hand-written node walk are gone.

Oracles: 316 affected units replay exact. In the game ten functions
change under LTCG.

### The collision phase is the battle manager's — 2026-12-19

`CollisionPhase` (a view of the battle manager with `PhaseFighter` and
`PhaseObject` views of the fighters and objects) and `ClashContext` (with
`ClashObject`) carried `run_attack_projectile_collision_phase`
(0x0046DFF0) and `resolve_object_clashes` (0x0046DD40); six alias rows
bound them to `CBattleManagerBase`. They are its methods now, over
`Character` and `AttackObject`: the objects come from the fighter's
`object_manager->objects()` (called twice, for `begin` and `end`, as the
target does), the fighter's `state_4ea` copies `defeated`, and the
healing gathered during the pass goes through `Character::add_health`.

Oracles: 354 affected units replay exact. In the game 19 functions
change under LTCG.

### Collision code works on AttackObject — 2026-12-19

`AttackCandidate` and `CollisionObject` were two partial views of
`AttackObject` used by every hit, clash and outcome function. With the
attack state complete and its fighter links typed, they are gone: the
collision functions take `AttackObject *`, reach `attack_state` for the
prepared frame, results, hit counts and hit stop, and `PatGroup`'s
`field_10`/`field_12` for the clash ranks (the view's
`CollisionObjectClashFrame`). The view's `counter_188` and `gate_189` are
the state's `flag_030` and `flag_031`. The four hit-quantity helpers are
`AttackObject` methods. Typing the battle manager's collision lists as
`AttackObject *` is the remaining step here.

Oracles: 416 affected units replay exact and the game's code is identical
to the previous build.

### The collision lists hold AttackObjects — 2026-12-19

The battle manager's six collision lists are `std::list<AttackObject *>`;
the casts from `void *` at every use are gone, and the list's out-of-line
constructor and destructor (0x0046B1D0, 0x0046B1F0) are that
instantiation's. 244 affected units replay exact and the game's code is
identical to the previous build.

### Five battle one-liners — 2026-12-19

Five local views each stood for one real member: the presentation
phase's fighter view for `texture_state_duration`, the round tally view
for the story block's `script.result_resources.add_nonnegative`
(+0x3F8 = the script at +0x68 plus its result resources at +0x390), the
owned-manager view's slot 2 for `object_manager->release_all()`, the
outcome code's fighter view for the virtual `set_action`, and BG04's
camera view for `g_battle_camera.offset_x`. 7 affected units replay
exact and the game's code is identical.

### One box type — 2026-12-19

`CollisionAabb` and `LocalAabb` were the same 16-byte integer box under
two names; the collision geometry uses `LocalAabb` throughout now. The
group A/B pair tests read the attack state's boxes, shape pointers and
counts directly instead of through `PreparedPairView` and
`PreparedGroupBView`. 243 affected units replay exact and the game's code
is identical to the previous build.

### The story block's own members — 2026-12-19

Three views of `BattlePhaseBlock` are gone. Its two int lists are the
story stage's outcome codes: `transition_codes`, consumed one per round
by `consume_transition_code` (0x0045A360), and `saved_transition_codes`,
which a continued round copies back (`restore_round_state`). The second
byte after `page_index` is `page_count`, the first value of the
character's story.csv; the story manager ends when `page_index` reaches
it. `select_script_label` (0x0045A450) jumps the script to "Win", "Lose"
or "Continue". 18 affected units replay exact and the game's code is
identical.

### Spell card records; the message box helpers are Menu members — 2026-12-19

`SpellRecordView` was the value type the spell map stores, not a view;
it is `SpellCardRecord`.

The shared message box's two helpers, `update_profile_message`
(0x0043F6E0) and `update_profile_confirmation` (0x0043F870), were
`extern "C"` functions that some menus called through member stand-ins
(`CMenuBattle::message_result`, `DeckUpdateMenuView`), because those call
sites load `ECX`. They are non-static `Menu` members whose bodies ignore
`this`: every caller is a menu method, and the call sites that skip the
`ECX` load are the ones where it already holds the menu. All 465
affected units replay exact with that one spelling. `render_profile_menu_footer`
loses its deck-edit stand-in the same way; five alias rows are gone.

Oracles: 465 affected units replay exact. In the game nine menu functions
change under LTCG.

`hide_profile_message` (0x0043F8D0) follows the same pattern: three menus
called it through their own `hide_profile_message_43f8d0` declarations
and four alias rows; it is a `Menu` member now. 99 affected units replay
exact.

### The module path object reads the clipboard — 2026-12-19

`ModulePathTextView` was the real utility object behind
`g_module_path_text` (the module directory, `split_path_components`,
`extra_bytes`); it is `ModulePathText`. The connect menu's clipboard read
passes it in `ECX`, so the `__stdcall` `read_clipboard_ansi` (0x0040D160)
is its member `read_clipboard`; the stand-in view and alias are gone. 10
affected units replay exact.

### One menu input getter; the select scene's effects — 2026-12-19

The combined menu input had two getters for each address: `extern "C"`
copies in `MenuInputRuntime.cpp` and the matched `th105` functions, which
returned an opaque `MenuInput *` and a `signed char *`. There is one of
each now, `CInputManagerCluster *get_combined_menu_input()` (0x0043B020)
and `int *get_combined_menu_input_counters()` (0x0043B030); the game
build loses the duplicate. The connect menu's `endpoint_edit_buttons` and
`connect_history_buttons` stand-ins were the same counters getter
(confirm and cancel are counters 2 and 3), and its cursor binding reads
`hold.horizontal`/`hold.vertical` instead of `+0x38`/`+0x3c`.

`CSelect::selected_effects` (0x1954) points at the chosen character's
`CEffectManager<CSelectObject>`; the select scene calls its
`update_effects` and `render_effects_for_layer` slots instead of two
callback views. The per-side flags at 0x90 are `bool`: the entry code
copies them straight into `CDesignObjectBase::enabled`, which an
`unsigned char` source would normalise.

Oracles: 103 affected units replay exact; the game's code is identical
except for the removed duplicate and three LTCG differences.

### The network session is CNetworkBase, CNetworkServer and CNetworkClient — 2026-12-19

Thirty-five views of the session object are gone; its 17 primary slots,
the UDP callbacks and the replay helpers are members of the three RTTI
classes. The layout, all of it typed now:

- 0x04 `NetworkSessionProfile` (both names and the score flags; the
  server sends this 0x44-byte record when it accepts a peer).
- 0x64 two scene packets, the server's and the client's. Each side tags
  its input packets with its own scene; `peer_scene`/`set_peer_scene`
  read and force the other side's (both signed bytes: `bind_result_input`
  stores -1 to them and to the input tag from the register that later
  holds the dword -1, which an unsigned byte would not share).
- 0x7c the server's and the client's input, 0x80 the adaptive and base
  delay, pacing and wait bytes, 0x84 `NetworkFrameCounters` (frames
  ahead/behind and their 60-frame sum; the client's pacing sums them in
  the struct's own `sample`, and the flat-member spelling loads them in the
  other order).
- 0x1f0 the two `PlayerInputLink`s the match reads, 0x200 the local
  profile's link, 0x204/0x208 the local input.
- 0x20c a real `MatchSetup`. The old `NetworkStateRecord4C` and the
  "queue pair" were the same 0x50 bytes; the constructor's EH unwind calls
  `MatchSetup`'s own destructor (0x0043C380) and `Side`'s (0x0043BF50),
  which `audit-network-base-constructor-eh.py` replays exactly under those
  names. Select publishes its setup with `import_setup` and takes the
  negotiated one back with `export_setup`.
- 0x3a4 `peer_joined`, `export_pending`, `ack_pending`, `terminated`,
  `option_flag`, `option_bits`, `score_flags`; 0x3b4 the 0x200-byte
  transport (`CNetworkUDP`, still a view family), 0x5b4 the send buffer,
  0x6b4 the replay storage, 0x6b8 the ACK sequence, the replay sequence,
  the replay end frame and 0x6c8 the replay words.
- `CNetworkServer` adds the delay samples and the acknowledged sequence;
  `CNetworkClient` adds `watching`. `INetworkUDPEventProc` is the bare
  interface: the dword after it differs per class.

The UDP callbacks are ordinary overrides. VC8 compiles an override of a
second base's slot with `this` at that base, so `on_primary_data`,
`on_accepted`, `route_payload` and the others reproduce the old
negative-offset view bodies exactly; their forwarders and alias rows are
gone.

All input and replay words in the packets are `unsigned short`
(`deque<unsigned short>`), as are the decks in `NetworkAckInfoPacket40`,
whose fields are named after the `MatchSetup` entries they carry. Three
units fix this together: the replay consumer keeps `this` in EDI only
when it pushes an unsigned word onto an unsigned deque, the replay
dispatch pushes replay words into a packet of the same element type, and
the client's packet dispatch tail-merges the replay packet's destructor
with the input packet's. The ICF-folded deque bodies give both element
types the same addresses.

`MatchSetup::Side` names `player_index` and `palette` (the character's
`palette` byte); the story block's `BattlePhaseBlock` ledger names follow
the earlier fold.

Oracles: 438 affected units replay exact; the network constructor EH
audit is exact; the game builds with 6795 functions (forwarders and a
duplicate gone) and 29 network functions differ under LTCG. 174 link
bindings remain.

### The session's users call its members — 2026-12-19

Nine more views of the session are gone: the battle scenes, the watch
loading screen, the network Select scenes, the match preparation, the
continue menu's replay save, the profile panel and Select's constructor
call `CNetworkBase`/`CNetworkClient` members and read `profile`,
`sprites`, `links`, `input` and `score_flags` directly. The renamed slots
read naturally there: Select loops on `enter_scene(3)`, publishes its
setup with `import_setup` and waits on `finish_session`; a watcher's
shift+digit keys call `update_delay`. `CBattleSV`/`CBattleCL::local_input`
(0x08) is the local profile's `CInputManagerEx`, read raw each frame.
`CNetworkBase::mark_replay_end` (0x00426160) closes the replay when the
match ends; two other exits spell the same test inline.

Oracles: 45 affected units replay exact; 12 network-scene functions
differ in the game under LTCG. 169 link bindings remain.

### The replay storage — 2026-12-19

`BattleInputGate`, `SynchronizedInputState`, the fixed-slot envelopes and
eleven more views were one object: `ReplayStorage` (the old
`ReplayStorageLifetime`, `g_replay_storage`), which records both sides'
control words and plays replays back. Its members: the two linked input
managers (0x00), two injected `CInputManagerEx` for playback (0x08), the
two `PlayerInputLink`s a played-back match setup points at (0xd8), the
file's `ReplayHeader` (0xe8: month, day, game mode, match count, linked
side mask), the `ReplayStorageSlot`s (0xf4), the selected slot (0x104),
the file name (0x108), the lock and the last saved and loaded slot
(0x140/0x141). A slot is one match: per side the character, palette,
category and player index bytes, the deck, the combo buttons; the
difficulty, stage, music, seed; and the control words. Every former view
method is a member: recording (`collect_control_words`,
`queue_control_word`, `save_setup_slot`, `save`, `build_filename`),
playback (`load`, `load_setup_slot`, `publish_control_words`,
`peek_control_word`, `playback_finished`), the network watcher's
`configure_watch_player`/`copy_controls_to`/`reset_locked`, and the
replay menu's `read_header_code`. `get_player2_input` returns it.

Findings the exact units fixed:

- `load` and `reset_slots` fill the vector from a temporary
  `ReplayStorageSlot()`. A named local slot is a /GS buffer (it holds
  byte arrays) and moves to the cookie, which the target's frame does not
  show; VC8 does not classify temporaries.
- `ReplayStorageSlot::read` reads a deck card into a `short` (converted on
  the push into the unsigned deck) and a control word into an
  `unsigned short`; that is the target's 0xc frame.
- `queue_control_word(unsigned short)` copies its word to a local before
  the push, which gives the target's in-place zero extension of the
  argument slot.
- `load_setup_slot` reads the storage through one alias of `this` taken
  before the bounds check; without it VC8 swaps the base and index of the
  deck address.
- The scenario update's inlined peek and pop are LTCG inlining of the
  storage's methods; reading the deque's length field (through
  `ShortDeque8`) reproduces it, `size()` does not.
- The vector's checked `operator[]` (0x004284C0) is out of line in the
  slot functions' TU (`template __declspec(noinline)`).

Oracles: 140 affected units replay exact; 56 functions differ in the
game under LTCG. 151 link bindings remain.

`NetworkInputEndpoint7C::advance_delay_queue` (0x0044EA80) feeds the
endpoint's next delayed word to its injected input with the deque's own
`front` (out of line, 0x004321B0) and `pop_front`; the
`NetworkInputDelayQueueView` and its `front_checked` binding are gone.
43 affected units replay exact.

### The deck editor's own members — 2026-12-19

`CProfileDeckEdit::select_filter` (0x00449E90) and `show_record`
(0x00448B40) were defined on `ProfileDeckFilterView` and
`ProfileDeckDisplayView` and reached from `update` through
`DeckUpdateMenuView`; they are the class's own private members now, and
the save goes straight to `PlayerSlotRecord::save_to_profile`. The four
bytes at 0x40c are the filter `category` (signed: the filter indexes
its marks with it), `result_open`, `save_prompt_open` and `card_held`.
Nine affected units replay exact; seven link bindings are gone.

### Decks hold short card ids — 2026-12-19

`MatchSetup::Side::deck`, the profile's twenty decks and their
`copy_deck`/`load_default_deck`, the replay slots' and the ACK packet's
decks are `std::deque<short>`. Three call sites read them as signed
without a conversion temporary: the deck editor imports and exports the
profile deck as `deque<short>`, `SpellDeck::initialize_side_payload`
assigns the side's deck to its own `deque<short>` lists (it no longer
takes the deck as a `ShortDeque8`), and the spell-card result menu
pushes the chosen card, a `short` that is -1 for a card not yet seen,
into the opponent's deck. The replay file reader keeps its card word
unsigned: that conversion is the temporary in its 0xc frame.

`ResultSelectionView` is gone: `CMenuResult` is a friend of `ResultList`,
whose rows are now `characters`, `difficulties` and `spell_cards`, and
writes the match setup's fields by name. A result match is the spell
card's character on the card's difficulty, with that one card as the
opponent's deck.

Oracles: 504 affected units replay exact; 12 functions differ in the
game under LTCG.

### Small owners — 2026-12-19

- The 5-byte function at 0x0042E980 is `CsvContext`'s compiler-generated
  destructor, which EH cleanups call out of line (normal paths inline it
  and call the rows deque's `_Tidy`). Its unit now compiles the deck
  loader, whose TU emits the COMDAT; `CsvReaderLifetimeView` and its
  file are gone.
- `D3DBackend::register_reset_listener` (0x00414CB0) is the backend's own
  member; `D3DBackendListenerRuntimeView` is gone.
- `PaletteDataView` was the real palette type (`g_texture_palette`) and
  is `PaletteData`; `CBitmapSourceView` is the `BitmapSource` description
  that `CBitmapData::copy_from` reads.

Oracles: 111 affected units replay exact; the game's code is identical.

### The texture loader returns its handle — 2026-12-19

`TitleResourceManager::load_texture` (0x00404C90) is defined as what it
is, a by-value `DesignTextureHandle` return (the class has a
constructor, so VC8 returns it through a hidden pointer). The event
effect initializer and the result menu call it directly; their two
by-value views are gone. Most callers now spell it by value. Where a
caller's frame shows a named result local instead of the call's
temporary, the call keeps the pointer spelling, declared beside the
real one and bound to it: the background constructors and fighter
resource loaders that store into `unsigned` containers, the spell
parsers, the scene timeline, the select scenario screens and the deck
editor (`DesignTextureHandle(*load_texture(&result, ...))` in a block,
which is what the old inline wrapper expanded to). The base background
initializer assigns the returned handle to its `DesignTextureHandle`
element directly.

Oracles: 168 affected units replay exact.

### Scene timeline entries; DirectInput interface names — 2026-12-19

The scene cluster's timeline update interpolates `RenderTimelineEntry`
members (`translate_x`, `alpha`, the secondary targets, ...) on the entry
its `objects` map holds; `SceneAnimatedObjectUpdateView` is gone. The
hand-written DirectInput COM declarations (the toolchain has no DirectX
SDK) are named after the SDK interfaces they stand for:
`IDirectInput8`/`IDirectInput8Vtbl`, `IDirectInputDevice8`/
`IDirectInputDevice8Vtbl` and `DIDEVICEOBJECTINSTANCE`, in
`DirectInputInterfaces.hpp`. `RectangleStripView`, a borrowed vertex
array rather than an overlay, is `RectangleStrip`. 12 affected units
replay exact and the game's code is identical.

### The Connect menu owns its state — 2026-12-20

`CMenuConnect` now owns its host string, list renderer and menu actions.
The two digit cursors are an array at +0x3F8 (`0x00441BD0` accesses the
second at +0x14 from the first). `select_list_entry` (`0x00443030`) reads
the list cursor's selection at +0x3F0. The joining side's +0x3B8 answer
selects play or spectate and becomes the first byte of the 0x28-byte join
request (`0x004425D0`); +0x3B9 answers the host's separate allow-spectators
prompt. The windows at +0x3D0 and +0x650 are still unknown. The menu uses
`g_configex_ini` (the same `IniFile` used for replay settings) and the existing
`g_profile_ui_files`; it does not own the UDP transport.

Three VC8 differences in the fold were resolved without receiver views:

- `0x004434B0` (714 bytes): releasing `list_texture.value` through the raw
  handle overload restores the checked-deque load order. Changing the
  deque reference or iterator spelling did not fix it.
- `0x00444490` (699 bytes): separate typed transport and status locals in
  the play and watch branches restore the immediate substate bound.
- `0x00442E30` (269 bytes): `host.assign("")` retains the two-argument
  string assign call at `0x004021C0`; spelling `assign(empty, 0u)` inlines
  part of it. The compiler's pooled empty literal replaces the named copy.

`replay_changed.py --jobs 2` verified 63 affected exact units (137 functions).
Render, join, main menu and virtual update compare the complete dispatch
payloads (768, 760, 856 and 224 bytes), with table bytes outside callable
coverage. The COFF unwind code and metadata for the constructor, destructor,
profile choice, both list loaders, history writer and main menu also replay
exact (`build/semantic/connect/eh.log`).

The native link moved code only within Connect: 17 exact methods and two
compiler-generated entries for `remember_endpoint` whose frame slots changed
under LTCG. The binding, vtable and position-independence audits passed.
In Wine the rebuilt menu opened `address.txt`, reached the play-or-watch
prompt from its loopback entry, cancelled, handled empty history, and returned
to the title. Local logs and screenshots are under `build/semantic/connect/`.

### UDP owner and peer queries — 2026-12-20

The Complete Object Locators for the vtables at `0x006D6C5C` and
`0x006D6EA4` name `CNetworkUDP` and `CNetworkWinsock`. The derived hierarchy
places `CNetworkWinsock` at offset zero. The session embeds this 0x200-byte
owner at +0x3B4.

`CNetworkUDP::publish_callback` (`0x00413360`, 39 bytes) stores the typed
`INetworkUDPEventProc *` at +0x80 under the callback lock. `status`
(`0x00415D50`, 7 bytes) returns the connection state at +0x144.
`peer_disconnected` (`0x00413390`, 143 bytes) checks the real peer vector
at +0x108 under its lock. A slot of -1 means unused; otherwise the test reads
+0x14 of the 0x20-byte record. The probe worker increments that count at
`0x00417114`, and the receive worker clears it when it hears from the peer.
Peer removal and the owning vector now use the same `NetworkPeerRecord20`.
Two link-only bindings and the entire `NetworkSendStateView` are gone.

The affected replay passed 62 exact units (136 functions), including the UDP
constructor/destructor and their unwind metadata. The session constructor's
EH audit also passes: the `MatchSetup::Side` cleanup uses `deque<short>`,
while `InputPacket24` still uses `deque<unsigned short>`. Both `_Tidy` calls
reach `0x00420A80`; the audit now checks the actual distinct COFF symbols.

Only seven bodies changed in the native relink. LTCG inlines callback
registration into the client/server constructors and deleting wrappers;
the factories call the revised constructors, and the Connect join branch
now reads the state directly at session+0x4F8. The binding, vtable and
position-independence audits pass. In Wine the rebuilt host bound UDP 10800,
released the socket on cancel, and exited normally. A fresh playback of the
Youmu/Marisa fixture agreed with the recorded original on all 5,813 common
frames. Logs and comparison reports are in `build/semantic/udp-owner/`.

### UDP peer removal and shutdown — 2026-12-20

The socket at +0x28 belongs to `CNetworkWinsock`. `CNetworkUDP` owns the
primary endpoint at +0xC0 and its lock. `find_peer` (`0x00412A60`) searches
by address and filters by port. `remove_peer` (`0x00413170`) updates the
owner's tree and slot under the peer lock before calling the listener.
Shutdown (`0x00412FD0`) prepares the notification in `0x004130D0`, stops
and wakes the workers, joins them in target order, then releases Winsock
and the pending request buffer. The peer-removal view and shutdown alias
are gone.

`CNetworkUDP` now owns `BattleThreadHandle` and `CriticalSectionWrapper`
objects. The linked lifetime probe includes the actual lock implementation
in its main CIL input so the vtable, constructor seed, and unwind references
all resolve to their real providers. The compiler still gives the same-TU
shutdown helper its private ESI receiver. Both teardown units and the owner
lifetime unit compare complete, including the emitted unwind metadata.

The affected replay passed 62 exact units (136 functions). The native
link comparison confined changes to teardown and its callers, plus four
UDP constructor/destructor unwind thunks. For example, the title's scene
entry now inlines session cleanup and directly calls `CNetworkUDP::shutdown`
on the embedded owner. The binding, vtable and position-independence audits
passed. The host opened and closed UDP 10800 in Wine, and a fresh Youmu/Marisa
replay matched the original on all 5,812 common frames. Evidence is under
`build/semantic/udp-shutdown/`.

### UDP send queue and worker — 2026-12-20

Client send `0x00416990` snapshots the primary endpoint; server send
`0x00416B60` uses the selected peer's endpoint. Both queue a pool token and
signal the event at +0x1E0. The thread entry `0x00416D90` passes the live
transport to `0x00416DB0`, which drains the deque at +0x168 under the +0x1E4
queue lock, checks the packet lifetime, and returns each valid token to the
pool at +0x17C. The thread owns the event's creation and close. Shutdown
signals that same event to let the sender exit.

These are now methods of `CNetworkUDP`; the session calls them through its
embedded `transport` at +0x3B4 rather than casting through `sender()`.
The two senders, worker entry, worker, release and acquire compare exact.
The linked probe still verifies the worker's private ESI receiver, the
SDK send thunk, and the acquire cleanup graph.

Only the affected 63 exact units (142 functions) were replayed. The token
erase and deque allocator diagnostics pass with the new owner header. All
6,781 compared native bodies match the previous link, and the binding and
vtable audits pass. The rebuilt host and hash-verified original client
joined and played a localhost match in separate Wine prefixes. Both showed
the same five-hit, 1,426-damage combo and exited normally. Comparison logs
and match screenshots are under `build/semantic/udp-sender/`.

### UDP probe and acceptance — 2026-12-20

The service worker (`0x00416F40`) now reads the owner's real peer vector and
primary endpoint. Its report adds the advertised capacities at peer+0x1C
to the available direct slots. These capacities come from the receive
loop's probe report path. The worker increments each peer's missed-probe
counter under the peer lock; the primary endpoint has a separate counter
at owner+0xD4 under the endpoint lock.

Acceptance (`0x00415AB0`) sets the primary endpoint, resets that counter,
and calls the listener before publishing the connected state. The receive
loop and accept handler now use the same packed 12-byte header, with the
payload length at +8. Peer lookup and acceptance share the transport's
16-byte socket address type. This removes the probe and accept receiver
views without changing the linked caller's private register convention.

The 692-byte probe worker and the complete receive unit replay exact,
including the 1,480-byte receive dispatch envelope and the acceptance
cleanup code and metadata. The affected replay passed 63 exact units (142
functions); all 6,781 compared native bodies remained identical, and the
binding, vtable and position-independence audits passed.

The rebuilt host and original client accepted the connection and played a
localhost match through multiple probe intervals. The independently sampled
battle traces agreed on all 1,015 common frames (52,780 values). Both games
exited and released their sockets. Logs, traces, and screenshots are in
`build/semantic/udp-liveness/`.

### The UDP transport starts its own connection — 2026-12-20

`CNetworkUDP::start_connection` (`0x00415340`) and its worker (`0x00415D60`)
now use the real transport and thread handle. The WORD at +0x7C is the length
of the request buffer at +0x78, not a port. The starter prepares the candidate
endpoint list and waits for the worker to copy its 16-byte stack handoff
before returning. The base's three socket-address records are the local,
published, and previous endpoints; the worker advances the candidate index
at +0x148. Connect no longer needs the start-connection link alias.

The starter (542 bytes plus cleanup metadata), worker (1,009 bytes), and
receive unit's complete callable, dispatch table, and unwind records remain
exact. The starter still takes the thread-start member from COFF, and the
worker's linked unit still includes the real starter to establish the stack
alignment. The thread handle's only shared declaration change is an inline
read-only accessor used by these two files. The focused replay passed 66
exact units (150 functions), including the thread-handle unit but not
unrelated header users.

In the native link, LTCG passes the request length in ECX and the owner on
the stack. Only the starter and its two callers changed. The binding,
vtable and position-independence audits passed. The rebuilt client joined
the original host over loopback; all 52,624 values in the 1,012 common
battle frames agreed. Logs and traces are under
`build/semantic/udp-connection/`.

### UDP receive and admission

`CNetworkUDP::receive_loop` (`0x0041D7C0`) and the request, rejection and
endpoint-list handlers now use the transport and its `NetworkPeerRecord20`
directly. The receive thread (`0x0041D7B0`) no longer casts to an overlay.
Opcode 4 writes the peer's advertised relay capacity at `+0x1C` (or the
primary endpoint's capacity at owner `+0xDC`) and clears missed probes.
The service worker sums the active peers' capacity and the request handler
uses it to select a redirect. Admission stores the callback's response
code at peer `+0x18` and sends it back in the acceptance packet.

The focused link needs the existing peer-removal source as CIL while
retaining its public `thiscall` entry. With a COFF provider, VC8 holds
`this` in ESI rather than EDI in the receive loop. Calling the removal-side
`find_peer` directly also changes register transport and does not replay;
the local receive lookup remains, but it uses the same typed index and
records. `exact-first-network-rejection` matches the full 1,480-byte switch
envelope (14 destinations), the loop's 158 cleanup EH bytes and each
handler's complete body and cleanup. Focused replay passed 65 units and
144 functions. The initializer's separate peer-vector allocator proof
also passed with the new receive-thread symbol.

Both game links and the binding, vtable and position-independence audits
passed. The native body scan matched 6,780 bodies to the prior rebuild.
The only changes are `find_peer` and its caller `remove_peer`: after the
STL specializations are shared, LTCG passes all three lookup arguments on
the stack rather than keeping the owner in EAX. The rebuilt host accepted
the original client; all 53,092 values in 1,021 common battle frames agreed.
Both peers exited and released UDP 10800. Evidence is under
`build/semantic/udp-receive/`.

### UDP socket and worker initialization

`CNetworkUDP::initialize` (`0x00412E10`) assigns the shared peer records,
opens the base socket, and starts the send, receive and probe workers at
`+0x5C`, `+0x64` and `+0x6C`. The seed peer still sets only `slot_10 = -1`.
The bind helper (`0x00413080`) fills the same 16-byte endpoint record used
by the rest of the transport. Connect and the initializer's wait calls now
link directly, removing the two aliases for the initializer and thread view.

The exact initializer needs to inline the real `BattleThreadHandle::start`
while keeping the call to `wait_for_exit`. Its existing body is now in
`src/platform/BattleThreadStart.cpp`: the ordinary thread runtime includes
it, and the two comparison DLLs can compile it as CIL without recompiling
`wait_for_exit` in the same link. The 441-byte initializer, 68-byte bind
helper and send unit replay exactly, with 76 affected units and 178
functions checked in all. The real worker-graph proof still matches the
allocator at `0x00413C60` and the checked peer-vector growth and cleanup.

Both native links passed. The body scan found 26 changed bodies along the
initializer and shared thread-handle call chains. For example, the native
initializer now receives the owner in EDI and the key in ECX; the shared
wait receives its handle in ESI instead of ECX. The position-independence
audit originally decoded the end of Reimu's CPU switch index and the first
two bytes of a relocated jump destination as a single memory operand.
It now distinguishes that overlap from a real fixed operand. The rebuilt
host and client agreed on all 52,416 values in 1,008 common battle frames,
then both exited and released UDP 10800. Evidence is under
`build/semantic/udp-initialize/`.

### The UDP packet pool uses the real critical section

The packet pool constructor (`0x00413780`) stores the `CCriticalSection`
vtable at pool `+0x48` and passes `+0x4C` to `InitializeCriticalSection`.
`NetworkUdpPacketHandleManager64` now holds the existing
`CriticalSectionWrapper` there. The send-side guards use that same member;
its offsets and the pool's `0x64` extent are unchanged.

The UDP lifetime comparison passes the 145-byte constructor, its 120 EH
bytes, the 98-byte destructor and the outer owner cleanup. The six send
entries and the private packet deque `back()` also replay exactly. The
embedded `CNetworkBase` lifetime and the pointer-resource manager checks
passed; those managers still use the old view. The two native links passed,
and all 6,782 named native bodies matched the previous rebuild after address
normalization. In the new PE, the pool constructor's `+0x48` store targets
`CriticalSectionWrapper`'s vtable rather than the overlay's. The rebuilt
host and original client agreed on all 51,792 values in 996 common battle
frames and released UDP 10800 on exit. Evidence is under
`build/semantic/udp-pool-lock/`.

### Pointer-resource pools use the same critical section

`CHandleManager<T>` now owns `CriticalSectionWrapper` at `+0x48` for texture,
wave and DirectSound pointer resources. This removes the final users of
`NetworkUdpPacketCriticalSectionView` and the asset header's dependency on
network packet declarations. The stock wrapper is part of the exact texture
and pointer-manager comparison TUs, so their vtable checks still prove
ownership in the actual initializer's CIL object. A separate CIL provider
linked but did not satisfy that ownership check.

The texture constructor and destructor at `0x00404F00` and `0x00404FD0`
remain exact, including the initializer table, callback and constructor
unwind map. The wave service constructor/destructor and its two member
constructors also replay with their cleanup, as do both pointer-manager
destructors. In all, 59 affected authored functions passed, along with the
checked scalar wrappers and deque helpers.

Both native links and the audits passed. All 6,781 named native bodies
matched the previous rebuild after address normalization. The rebuilt host
and original client agreed on all 52,572 values in 1,011 common battle
frames and released UDP 10800. Evidence is under
`build/semantic/resource-pool-lock/`.

### Texture-size queries use the service lookup

`TitleResourceManager::get_texture_size` (`0x00404E60`) calls the existing
`CHandleManager4::lookup_token` on its base instead of casting to a view.
The lookup still checks the token's slot and generation under the pool lock
before reading the stable slot. `ResourceHandleLookupRuntime.cpp` now emits
that service method for both the native texture runtime and the exact size
query. The duplicate `CHandleManagerLookupView` declaration and definition
are gone.

The size query and tile texture-options root remain exact. The shared
native lookup at `0x00417800` is tracked under the real `CHandleManager`
name. Both the texture method in the Design link and the `CDSBuffer *`
specialization in wave gain reproduce the 196-byte body and 79-byte unwind
map. The Design proof also replays the checked pointer-vector range path.
All 38 accepted functions in the affected comparisons passed; the full CSV
candidate report still shows the known `0x0041BFA0` residual.

The two native links and the audits passed. The native body scan found
one change: the texture-size query now loads the real service in ECX and
calls its lookup. The other 6,773 named bodies matched the previous build
under address normalization. The rebuilt host and original client agreed
on all 51,948 values in 999 common battle frames and released UDP 10800.
Evidence is under `build/semantic/resource-lookup/`.

### Alice's action state belongs to Alice

`Alice::update_slot_28` (`0x004E9F50`) now uses the actual fighter, its
inherited methods and its doll records. On defeat the target clears the
first two doll counters with one dword store at `+0x7A4`; the union keeps
that store and the individual halfword accesses on the same storage.

The four object-821 spawns share a 32-bit unsigned copy of the facing byte
between the spawn argument and the signed-byte horizontal multiplier.
A byte local made VC8 spill and reload the argument. The unsigned `int`
local restores the target's `movzx` argument and signed `fild` followed by
the memory `fmul`. No alternate spawn signature is needed. The complete
44,072-byte envelope matches, including 16 switch tables, 165 destinations
and 685 index bytes. The affected replay checked 53 authored functions,
including Alice's factory, round reset, and object consumers.

Both native links and the audits passed. The only changed named body was
Alice's action root; the fold removed 20 bindings. Komachi vs. Alice replayed
on both the original and rebuilt executables with all 318,292 values equal
across 6,121 frames. That fixture does not exercise Alice's actions 545–548;
the full byte comparison covers those spawns. Evidence is under
`build/semantic/alice-action-owner/`.

### Game configuration uses the concrete file reader

`GameConfig::load_config` (`0x00427800`) constructs `CFileReader` and uses
its open check and read method. VC8 inlines the same direct `ReadFile`
calls when the reader definition is visible. The comparison TU supplies
that definition without introducing a second reader type or vtable alias.

All 953 callable bytes match against v1.06a. The three cleanup actions and
GS handler at `0x006B7AB0` match all 91 bytes, and the unwind map and
FuncInfo at `0x006DDBF0` match all 60 bytes. The first cleanup calls the
ordinary `CFileReader` destructor at `0x0040CEB0`. Profile startup, Connect
configuration and the reader destructor also replayed exactly.

The two native links and audits passed. All 6,772 named bodies matched the
previous build under address normalization; the config loader's vptr stores
now point at `CFileReader`. The rebuilt host read non-default port 10801
from `config.dat`. It and the original client agreed on all 52,312 values
across 1,006 common battle frames, then released the port. Evidence is under
`build/semantic/config-reader/`.

### Score and replay code share the concrete file reader

The score loader (`0x0042F6F0`), replay filename check (`0x0042A560`) and
replay header reader (`0x00429A30`) construct `CFileReader` directly. Replay
load (`0x0042C5C0`) uses its open check instead of a layout cast. This removes
both `PlainFileReader` and `CFileReaderAccess` without changing the on-disk
formats or moving the reader's implementation.

All four affected units passed. The complete out-of-line cleanup code and
unwind data match as well: 117 bytes for score load, 215 for replay filename,
92 for replay header read and 133 for replay load. Both native links and
the audits passed. All 6,770 named bodies matched the previous build after
address normalization; the three reader constructors now store the real
`CFileReader` vtable. The Komachi vs. Alice replay matched the original
on all 318,292 values across 6,121 frames. Evidence is under
`build/semantic/reader-users/`.

### Profile file workflows use VC8 strings

The profile editor writes directly to `std::string` at `0x0044C0E0`.
Create, copy, delete and rename use the stock VC8 string operators
(string + suffix at `0x00408C40`, prefix + string at `0x00429970`).
The update TUs still call the string destructor out of line, while the
file commits inline local destruction. That visibility difference, not
an alternate layout, explains why the old source needed a second
`ProfileStringTemporary` type. Both types and six link aliases are gone.

The 44 affected units replayed all 76 authored bodies. The four update
switch envelopes include 17 destinations; the update and commit roots
also reproduced 881 distinct bytes of EH code and unwind data (copy
and delete share the same update handler). Both native links and the
binding, vtable and PI audits passed. The native scan found 6,726 of
6,770 bodies unchanged. The residuals include the changed profile
workflows and other callers of the shared string/file helpers; making
those calls direct lets LTCG change object/argument transport and stack
slots in the native image. The affected exact comparison still uses the
original calling sequences.

A rebuilt Wine run and a separate original control each created a long
profile name, copied it, renamed the original and deleted the copy. The
remaining 726-byte profile was identical, and both processes exited
normally. The Komachi vs. Alice recording also matched the original
across 6,121 frames. Evidence is under `build/semantic/profile-editor-string/`.

### Fighter PAT loading uses the character's resources

`Character::load_pat_data_and_palette_resources` (`0x00461B70`) loads
textures into the `DesignTextureHandle` vector at `+0x130`, gets the
palette byte from `+0x335` with sign extension, and inserts sequence roots
and aliases in `attack_state.action_tree` at `+0x160`. The texture loop
assigns the return value of `TitleResourceManager::load_texture` directly;
it no longer spells the hidden result pointer. The vector's typed fill
calls the same `_Assign_n` at `0x0040C2E0` as the Design loader. At frame
`+0x48` the file supplies a word, then the next byte replaces its upper
byte at `owner_flag_bits`; the loader keeps both reads.

The `+0x65C` deque is used directly for insertion and the read before
insertion. The two post-insertion reads still need the checked head reads
in `checked_last_pat_group`. Stock VC8 COFF `back()` starts the addition
with the count rather than the head, differing at `0x00461ED2`. The view
is now confined to that helper and no longer takes a raw character offset.

The single affected exact unit reproduced the 3,885-byte loader and all
15 helper bodies. The loader and three vector helpers reproduced 659
additional EH bytes. The `vector<PatRecord88>::size` origin proof passed.
Both native links and audits passed. In the native link, LTCG inlines
texture loading and calls the typed vector accessor; only the loader and
its two list cleanup funclets changed in the body scan. The rebuilt
Komachi vs. Alice replay matched all 318,292 values across 6,121 frames.
Evidence is under `build/semantic/fighter-pat-owner/`.

### Effect PAT loading belongs to the manager template

All four `load_effect_resource_and_preallocate` wrappers pass the unchanged
manager receiver to the target body at `0x00437EC0`. `CEffectManager<T>`
now supplies this body directly: the vector at `+0x64` holds
`DesignTextureHandle`, the deque at `+0x74` owns the groups, and the map at
`+0x88` maps action keys to group roots. `IEffectManager` has no role in
loading the resource. Texture results use the same value return and
vector fill as the fighter PAT loader.

The four emitted VC8 COFF specializations each replayed the same 2,528
callable bytes and 196 bytes of cleanup and unwind data. The 89 affected
accepted units reproduced 211 functions, the Design lifetime probe matched
its 11 bodies, and both generated `vector<FrameData>` origin proofs passed.
The native linker keeps four separate specializations; each wrapper calls
its own loader in both links. All 12 changed bodies in the native scan
were these loaders and their list cleanup funclets. The binding, vtable
and position-independence audits passed. The rebuilt Komachi vs. Alice
replay matched all 318,240 values in 6,120 common frames and exited
normally. The tracer missed one interior frame, with both adjacent frames
matching. Evidence is under `build/semantic/effect-pat-owner/`.

### Backgrounds take the texture service's value return

BG02 (`0x00467F90`), BG04 (`0x00468570`) and BG16 (`0x00469100`) now
assign `load_texture`'s `DesignTextureHandle` result directly. The native
x86 return slot still has a separate lifetime per call. BG02 retains the
handle-then-sprite checked lookup order when it applies the dimensions.

All three constructors and their 227 distinct cleanup and unwind bytes
matched 1.06a. Both native links and audits passed; the body scan found
only the three constructors and two BG02 EH routines changed. In the
rebuilt game, Practice loaded BG02 with all 48 texture handles populated
and BG04 with its cloud texture. BG16 was covered by exact comparison,
not by that playthrough. Evidence is under
`build/semantic/background-texture-result/`.

### Scenario selection uses the texture service's value return

The scenario menu constructor at `0x00425350` assigns the background,
clear marker and character-name textures directly. The portrait update at
`0x004245D0` also stores the handle before passing that member to the
sprite. Initializing a separate `DesignTextureHandle` local instead made
VC8 load from its stack slot rather than through the result pointer in
EAX, growing the preview body from 186 to 188 bytes.

Both affected functions and the constructor's 246 cleanup/unwind bytes
matched 1.06a. The native body scan found only the constructor changed;
LTCG uses four fewer stack bytes. Both links and audits passed. In Wine,
the three fixed textures remained live while moving the story selection
replaced the stand texture in the same slot with a new generation.

The deck editor and timeline keep the pointer spelling for now. A direct
value return in the deck editor reverses the checked deque head/count
loads at `0x0044B20B`; in the timeline it grows the loader, changing the
exit branch at `0x0045416A`. Evidence is in
`build/semantic/ui-texture-return/`.

### The scene factory returns the scene interface

`CSceneManager::create_scene` (`0x0041E320`) allocates the concrete
`CSelectScenario` instead of a size-only declaration. Its result is
`IScene *`, the type both application callers store and later delete
through the scene vtable. No constructor needs an adjusted return pointer.

The 980-byte factory matched with its 21 jump destinations (1,064 bytes
including the table). Its 16 allocation cleanup states reproduced all
366 handler and unwind bytes. The 11 affected exact units reproduced
23 bodies. Both native links and audits passed; all 6,806 compared native
bodies matched the previous build after address normalization. The rebuilt
Wine run traversed Logo, Opening, Title, scenario selection, Loading and
Battle, then exited normally. Evidence is under
`build/semantic/scene-factory-owner/`.

### Collision preparation uses the actual frame and shape records

The preparation at `0x0045C500` now follows `PatRecord88` to its checked
box vectors and uses the `AttackBounds` extra box directly. Its rotation
helper at `0x0045BA70` takes a `LocalAabb` and writes a box plus two
edge vectors in `ShapeWords`, without casts to `int *`.

The 2,156-byte body on `AttackObject` differed in one byte: at `0x0045C7C3`
VC8 encodes the descriptor read with ECX
as the SIB base and EBX as the index instead of EBX and ECX. Both are
unscaled. Naming the source descriptor or destination slot did not
change that instruction, and a local alias for `attack_state` grew the
stack frame. Keep the receiver view while using the actual records.

Both affected units matched all four bodies. Both native links and the
audits passed, and all 6,806 native bodies matched after address
normalization. The rebuilt Komachi vs. Alice replay matched the original
on all 318,292 values across 6,121 frames. Evidence is under
`build/semantic/collision-geometry-owner/`.

### Commands own their dispatch ID

Every command factory sets the parsed object's ID at `+0x04` regardless
of specialization. This is now `CCommandBase::command_id`; payloads
still start at `+0x08`. Battle scenario dispatch and label lookup read the
ID without a `CCommand0` downcast. The Opening/Ending timeline loader no
longer reads it through a header overlay.

`SceneTimelineCommands.hpp` names the 18 IDs registered at `0x00453BC0`.
Loader `0x004540F0` and playback update `0x00451400` share those names.
The script names `u` and `v` interpolate UV width and height respectively;
`play` is registered but has no dedicated loader case. The battle
scenario uses a separate registry and does not use these IDs.

The 69 affected accepted units matched 196 bodies. The timeline loader's
full 1,676-byte envelope and the construction/cleanup chain replayed.
The affected origin proofs also passed after correcting stale probe
includes for `ScenarioData.hpp` and two template anchors that still used
names predating `RenderTimelineEntry`. Both native links and audits passed;
all 6,806 compared bodies matched after address normalization. In Wine,
Opening loaded 29 render records and advanced its pending timeline events
from 193 to 179 before the test entered a story battle and exited normally.
Evidence is under `build/semantic/script-command-identity/`.

### BGM uses the same stream lifetime in comparisons and in the game

The allocation and release comparisons now use `BgmStreamRuntime` and
its `OggStreamSource`, not copies of their layouts. `BgmStreamLifetime.cpp`
holds the implementation shared with playback. The comparison TU sees
the real `FileReaderOwner` destructor inline so the Ogg cleanup still
has its own 15-byte private root at `0x00418A00`.

At `0x00402820` both allocation and placement-new call sites still
recover the private constructor entry, and the 220-byte destructor at
`0x00402880` still replays its three cleanup states. The four affected
BGM and wave SDK origin proofs passed using their current source
closures. Across the 12 affected units, 39 accepted bodies matched.
Both native links and audits passed, with all 6,806 compared bodies
unchanged after address normalization. The rebuilt Music Room played
`ta00.ogg` and `st00.ogg`, reused both stream addresses with new token
generations, returned to the title track and exited normally. Evidence
is under `build/semantic/bgm-stream-owner/`.

### Vorbis callback comparisons use the game's source

The four callbacks in the target table at `0x006FA194` now compare from
`BgmStreamRuntime.cpp` on `OggStreamSource` and `CFileReader`, matching
39, 81, 25 and 23 bytes. The four slots in the verified native image already
point to that implementation and each has a HIGHLOW relocation. The BGM
open, PCM fill, loop metadata and gain bodies already have exact units on
the live source, so their superseded drafts and the callback twin were
removed. No production input changed. Evidence is under
`build/semantic/ogg-callback-owner/`.

### BGM lifetime and handle allocation use the production owners

`BgmService` at `0x007026E0` owns the playback and loading threads at
`+0x00` and `+0x08`, and the `BgmStreamManager` at `+0x38`. The service
initializes the two workers in that order and joins both before closing
its events and draining the three handle queues. The stream manager
reuses a freed slot with a new generation. Its free list stores slot
indices; the queues hold complete slot/generation tokens.

`BgmServiceLifetime.cpp` now includes the game implementation instead of
redeclaring the service. `BgmStreamAllocationLinked.cpp` keeps the VC8
container and destructor context for the real manager. The loading worker
includes only the release definition in its comparison context: including
allocation there also instantiates the manager's critical-section lifetime.
The game builds that release definition once, in `BgmStreamRelease.cpp`.

The 199-byte service constructor at `0x004032F0`, 148-byte destructor at
`0x004033C0` and 449-byte shutdown at `0x004034F0` remain exact. So do the
401-byte acquire at `0x004040D0`, 184-byte release at `0x00404270`, and both
stream constructor call sites. The service and manager lifetime links
verify 812 distinct bytes of cleanup code and metadata. All 52 accepted
bodies in 15 affected units and the four BGM/wave origin proofs passed.
Three input origins that include the BGM header still refer to the retired
`SceneBootstrapInputEx`; the same failures reproduced on the parent commit.

The normal and relocatable game links and audits passed. Of 6,806 native
bodies checked, 11 changed: the service constructor and destructor now
handle two individual thread members, acquire uses the shared lock shape,
and eight cleanup funclets reflect the resulting lifetime or calling
convention changes. The six non-BGM funclets still pass the same member
addresses, now in ESI instead of ECX; the thread destructor tail-jumps to
the unchanged `wait_for_exit` body. In Wine the Music Room loaded `ta00.ogg`
and `st00.ogg` through the queue, reused both stream addresses with fresh
handle generations, returned to `op.ogg`, and exited normally. Evidence is
under `build/semantic/bgm-manager-owner/`.

### Battle scenario scripts have their own command IDs

The 24 registrations in `CScenarioData::CScenarioData` (`0x00459C90`)
select 23 IDs. `Bgm` and `PlayBgm` both create the string command for ID 9.
The empty registration name installs the dialogue fallback at ID 1, and the
label reader at `0x00455490` searches `Label` (ID 0) after rewinding the script.
`ScenarioCommandIds.hpp` now names this vocabulary for registration, label
lookup and the interpreter. The shared `CCommandBase` ID remains a 32-bit
value at `+0x04`; Opening and Ending still use their own registry.

The interpreter at `0x00458440` matched its complete 6,216-byte envelope:
6,121 code bytes, three alignment bytes and all 23 jump destinations.
Its 250 cleanup bytes matched separately. Four accepted bodies in three
units and the three compiler-generated lifetime anchors passed. Only the
three affected production objects were rebuilt; both native links and
audits passed, with all 6,806 normalized bodies unchanged. The original
and rebuilt Wine runs loaded the same sequence of 91 commands on the first
story page and agreed at five wait checkpoints, including advance into
rendered dialogue. Both exited normally. Evidence is under
`build/semantic/scenario-command-ids/`.

### The input vector copies real device records

The copy at `0x0043B760` transfers thirteen binding DWORDs at `+0x04`, ten
counter DWORDs at `+0x38`, two shorts at `+0x60` and `+0x62`, and the flag
at `+0x64` of each 0x68-byte `CInputManagerEx`. With the old `hold`/`counters`
union VC8 transferred the counters twice. Treating the three tail bytes
as members copied bytes the target skips. `CInputManager` now owns one
`HoldCounters`; scene and menu code uses its axes and buttons directly.
The three bytes after the binding's source ID are natural padding as well:
leaving them as a named array changed checked vector growth and fill.

`MenuInputRuntime.cpp` emits the 73-byte `_Tidy` at `0x0043C280` from the
production global `g_frame_result_inputs`. Its initializer registers the
callback that passes `0x006FCA2C` to `_Tidy`; the comparison-only global is
gone. The real scene bootstrap emits the allocator at `0x0043B3B0` and all
13 original copy, fill and insertion anchors with the checked sizes and
relocation rules unchanged.

All 414 accepted functions in the 230 affected exact units and eight input
origin rules passed. Both native links and audits passed. The native comparison
found 13 residuals, all in scene bootstrap, input-vector helpers and their
cleanup. LTCG now inlines the record copy constructor and `_Ufill`, eliminating
two separate bodies; the bootstrap has the same size with changed argument
transport and register allocation. A Wine fixture using the production objects
exercised vector copy and assignment, keyboard fallback, and rebinding a
separate pad input without double assignment. The rebuilt Komachi vs. Alice
replay agreed with the original on all 6,121 frames (318,292 values).
Evidence is under `build/semantic/input-table-owner/`.

### Reimu's object update uses the real object and fighter

`ReimuObject::update_slot_28` (`0x00496540`) now uses the concrete object,
its parent, and `Reimu *owner_character`. The object and staging views are
removed, as are seven link bindings. Action 902 writes the two rectangles
through Reimu's checked members at `+0x7A8..+0x7C4`. The duration check in
action 817 reads `skill_levels[9]`: the target loads a signed byte at
`+0x60D`, with the skill table starting at `+0x604`.

The comparison still verifies the whole 47,008-byte envelope, including
6,282 remote bytes, 22 tables with 164 destinations, and 209 index bytes.
All 43 owners in the case audit agree. The eight calls to the fighter's
spawn helper at `0x00465190` keep their word-slot view: the typed calls
swap the x87 loads at `0x0049C3A7` in action 869. A plain shared retire label
also moved the 801/811 tail, so the existing barrier remains there.

Only the Reimu production object was recompiled. Of 6,804 native bodies,
18 changed: `replace_secondary_animation`, its initializer, Reimu's update,
and 15 other direct callers. Removing the call alias let VC8 specialize the
private argument transport and propagate the callers' constant blend mode
`2`. The native links, PI and vtable audits passed. Reimu vs. Marisa
matched all 10,939 frames in the original trace, with eight additional
samples in the rebuilt run. The live Reimu object vtable pointed to the
new method; the samples covered ten object actions, including 801 but
not 869. Evidence is under `build/semantic/reimu-object-owner/`.

### Aya's action state belongs to Aya

`Aya::update_slot_28` (`0x00602250`) now reads the real fighter and
opponent and calls `Character::spawn_owned_object_via_manager`. This removes
`AyaActionStateView`, `AyaPeerView`, `AyaActionScratch` and 27 linker bindings.
Reading both coordinates for `AIM_SHORT` through one `Character *` preserves
VC8's load of `packet[2]` before the add of `position_y` in action 529's
object-816 spawn. Changing the spawn declaration or using a compound
assignment did not correct the reversed x87 operands.

The cold comparison passed all 65,601 callable bytes and the full 66,704-byte
switch envelope, including three byte-index tables and four direct jump
tables. All 107 owners agree. Both native links and the PI, vtable and binding
audits passed. The native scan found 109 residuals among 6,803 bodies after
LTCG could specialize formerly alias-bound helpers. For example, callers now
pass the wave index in EAX, the stage-height receiver in EAX instead of ECX,
and the spirit delay in EDX instead of a stack slot. The banner's zero-ID
branch also moved from a caller into the private helper.

Practice in Wine entered Aya's actual update slot and showed the same
sequence of sampled actions and objects in both executables, including
shots 400, 410 and 404 and objects 800 and 801. Both exited normally.
Action 529 was checked by the exact comparison, not exercised in Practice.
The Reimu vs. Marisa replay checked shared fighter helpers: 568,776 values
matched across 10,938 frames, with one missed interior sample whose adjacent
frames matched. Evidence is under `build/semantic/aya-fighter-owner/`.

### Aya's object spawns use the shared helpers

`AyaObject::update_slot_28` (`0x0061A290`) now calls the shared spawn helper
at 24 sites and uses `AnimationObject::emit_effect` directly. Two call views
and their linker aliases are gone. Only the action 811 spawn keeps its
word-slot form: using byte parameters there makes VC8 load `work_float_0`
before `rotation_z` in the addition at `0x0061B2DD`–`0x0061B2EB` in action
817. Changing the addition's spelling did not restore the order. The 817
spawn itself uses the shared method.

The cold replay matched 19,522 callable bytes and the 19,992-byte switch
payload, including all seven tables. The case audit agreed on all 34 owners.
Both native links and the PI, vtable and binding audits passed, and all
6,803 normalized native bodies matched the previous link. Practice in Wine
verified the live object update slot and matched the sampled transitions
through 214B (action 520 and object 815). Case 811 and 817 coverage is exact
only. Evidence is under `build/semantic/aya-object-calls/`.

### Fighter command words name their motions and buttons

`CharacterEx::build_command_flags` (`0x00476B10`) writes two dwords at
`Character +0x724/+0x728`. The first records movement: `NRNR` and `NLNL`
are absolute right and left taps, while `N07` and `N09` request backward and
forward high jumps relative to facing. The two 44-byte translation tables
read by `Character::match_command` (`0x00463500`) swap only the `L` and `R`
entries. The input sampler packs back and forward relative to facing, which
is why both the tables and the dash gates account for it.

The second word has eight motion nibbles. The builder shifts each motion's
base by the matcher's A/B/C/D ordinal minus one; it still returns the final
`2N2X` match. `FighterCommandBits.hpp` names these bits for the builder, the
fighter dispatchers and CPU policies. The dispatchers still check 700–799
as direct action requests before testing bits. Aya, Alice and Komachi CPU
control can write action 750 there. The physical words and input history
are unchanged.

All 36 functions in the 27 affected exact units passed, including both the
matcher and builder and Remilia's full action switch. The two tables matched
all 88 target bytes in the linked image. Both native links and the PI, vtable
and binding audits passed. The relocatable executable differs from the
previous one only in the COFF timestamp. In Wine, Aya's 236B, 214B, right
and left double taps, and neutral high jump produced the same five command
words and action transitions in both executables. Evidence is under
`build/semantic/fighter-command-protocol/`.

### Fighter input history and command tokens use separate bits

The 90 entries at `Character +0x710` are shorts, not command flags. The
sampler (`0x00463E40`) writes directions in bits 0–3, A/B/C/D press edges in
bits 4–7, and AB/BC edges in bits 8–9. `reset_input_history` (`0x00464200`)
refills all 90 entries from held A/B/C/D and absolute horizontal input.
Live samples use horizontal input relative to facing. The refill now passes
an ordinary `short` to the deque without changing this distinction.

`Character::match_command` reads only the low byte of each sample. `0` in
a pattern means any down direction, including diagonals. `X` accepts any
of A/B/C/D and returns its ordinal, with A taking precedence over B, C and
D. The matcher can consume the last direction and button on the same
sample. `FighterInputHistory.hpp` names the sample bits; pattern wildcards
stay local to the translator. This keeps the two encodings distinct even
where a wildcard and mask have the same numeric value.

All five functions in four affected exact units passed. Both generated deque
helpers kept their target fingerprints, and both linked translation tables
matched the original 88 bytes. The native links and audits passed; the
relocatable PE differs only in its COFF timestamp. Wine reproduced the five
command checkpoints from the previous run and read a live 90-entry deque;
the B+C key wrote `0x0200` and the next sample cleared it. Evidence is under
`build/semantic/fighter-input-history/`.

### Weather IDs connect Practice, the HUD, and fighter rules

The original executable's Practice menu renders `Weather_list.bmp` at the
row stored in `PracticeSettings +0x10` (`0x00445BA0`). The screenshots use
local Chinese assets. Row 0 shows 无; rows 1–14 run from 快晴 through 台風.
At `0x00428260`, row 0 becomes None (16) and other rows become `row - 1`.
The last row was observed applying active, forecast and announced ID 13.

`WeatherIds.hpp` names those IDs at the consumers without changing the
integers used for storage. Sunny (0) is an active weather, not None (16).
The fixed-weather cycle uses 0–13. Normal forecasts include Random (14),
which `set_weather` at `0x00435CE0` resolves only for the active word; when
published, the HUD and forecast retain 14. ID 15 is set by Tenshi's action
750 finale at `0x006482B7`. ID 17 maps to HUD group 200 and enables the
first-hit boost gate; no gameplay producer was found. The weather IDs
remain separate from the HUD effect IDs, background sprite slots and
Practice rows.

All 97 functions in the 77 affected exact units and the four source-dependent
origin rules passed. Both native links and audits passed; the relocatable PE
matched the previous one except for its COFF timestamp. Wine reproduced all
15 Practice labels and the same row-14 transition to Typhoon. Evidence is
under `build/semantic/weather-ids/`.

### Fighter portraits and spell backgrounds use texture values

`SpellCutIn::load` (`0x004651E0`) and the fighter resource initializer
(`0x00463070`) now store the returned `DesignTextureHandle` before binding
it to the sprite. The cut-in still uses width minus one. The spell-background
loop uses the same value return and pushes its DWORD token into the actual
`textures_68c` deque until the first zero handle, with a limit of ten loads.
This removes three calls through the explicit hidden-result overload and the
receiver cast at `+0x68C`.

All three bodies in the affected exact unit passed. Both native links and
audits passed. LTCG now inlines the background texture load and failure
cleanup, passes the initializer's receiver on the stack, and moves a stack
cleanup in the cut-in loader. The three native residuals are those two
loaders and the fighter factory that calls the initializer. All 15 factory
switch destinations and unwind funclets still agree.

Original and rebuilt Wine sessions loaded the same face and cut-in tokens,
mirrored the right-side sprites, and stopped after seven backgrounds for
both Youmu and Marisa. The cut-ins were loaded but no spell was declared.
Evidence is under `build/semantic/fighter-texture-results/`.

### Filtered spell CSV uses the deck's real containers

The wrapper at `0x00434300` now passes `SpellDeck`'s texture deque and spell
map directly to the filtered parser at `0x00433B30`. The parser indexes the
selected-ID deque directly: keeping a separate pointer for that deque reversed
the head/count loads in its first checked read. `DwordDeque4`, `SpellTree`,
and their unused node and iterator declarations are gone.

The parser still passes the texture loader's returned token address to
`push_back` and reads the inserted value with `back()`. Returning the handle
by value changed the filtered parser's stack frame. In the unfiltered parser,
a typed token accessor reproduced the 1,646-byte extent but still reversed
the head/count reads in `back()`. Both exact call forms stay in place.

The five direct and adjacent exact units passed all eight bodies. Filtered
parser cleanup at `0x006B8260` and unwind records at `0x006DE4A4` matched all
253 bytes and 23 relocations. Both generated set helpers passed their origin
proof. The native rebuild covers the translation units that include
`SpellData.hpp`; the cold comparisons cover the callers and implementations
of the changed nonvirtual declaration. Both links and audits passed, and
all 6,803 normalized native bodies matched. The linked wrapper calls the
new parser symbol with the same unwind graph. In Wine, original and rebuilt
loaded the same eight selected Youmu records and seven Marisa records,
including their card tokens, composite textures and tile offsets. Evidence
is under `build/semantic/spell-csv-owners/`.

### Replay control words separate fighter input from menu keys

`ReplayStorage::collect_control_words` (`0x0042B460`) uses the real
`get_network_session()` accessor. It records bits 0–9 for both sides and adds
F1, F2, F3, F5, F6 and F7 to the first side's high six bits offline. The
publisher (`0x004289A0`) splits those fields again. Client and server input
packets also use the low-ten-bit mask. The extra buttons in the input
manager are a different domain; the replay word does not store them there.

`ReplayStorage::load` (`0x0042C5C0`) now assigns its filename through
VC8 `std::string::assign`, kept out of line rather than called through a
receiver view. The Continue menu already uses the production network
session for its replay filenames, so its old view binding is gone as well.

All 12 bodies in the six affected exact units matched. The replay loader's
73 cleanup bytes and 60 unwind bytes matched all 11 relocations against the
target. Both native links and audits passed. LTCG inlines the session getter
and drops its standalone body, moving the collector's private receiver
from EDI to ESI at its Normal and Story callers. The native loader also
inlines the empty-string assignment path. Those four bodies account for
the native differences. In Wine, both builds recorded the same six
individual menu-key edges in the first linked side's word. The rebuilt
loader and publisher reproduced all 6,121 original Komachi–Alice replay
samples (318,292 values). Evidence is under
`build/semantic/replay-control-words/`.

### Fighter actions call their real animation base

The +4 receiver of `0x00435110` is `AnimationObjectBase`, not a sprite view
or fighter scratch object. The helper resets the center, color, scale and
rotation. Eleven fighter action roots now call `reset_transform()` there.
Remilia and Suika also use `set_velocity_polar()` (`0x00435160`) on the same
base; it converts a degree angle and magnitude to the velocity components.
This removes 13 link aliases without changing any class layout or vslot.

All 11 affected roots replayed exactly: 617,047 callable bytes and
629,834 bytes including switch tables and alignment. The deleted helper
declarations were nonvirtual and used only by those roots. The
native build recompiled the full affected include closure (123 TUs).
Both links, the vtable and binding audits, and Tenshi's emitted sine origin
passed. LTCG now passes the transform receiver in EAX instead of ECX and
passes the polar-velocity receiver directly in ESI. The two helpers and
57 direct callers account for all 59 native body differences. Youmu's
native update now has an eighth reset call; the added call has the existing
spell-recovery gate (`frame_timer == 0`, `frame_index == 10`). In Wine,
the Reimu–Marisa replay matched all 10,939 reference frames (568,828
values); the rebuild sampled eight additional frames. Evidence is under
`build/semantic/animation-transform-owners/`.

### Match modes and replay options are separate

`CTitle::update` (`0x00425990`) passes two numbers to match setup
(`0x0043B8F0`). The first selects Story (0), Arcade (1), VS Com (2), local
VS Player (3), network host/client/watch (4–6), or Practice (8). Mode 7
comes from the Result menu at `0x004472A0`: it starts a single spell-card
rematch, not the normal Practice mode. The battle manager factory at
`0x0043AC10` assigns separate paths to 0, 1 and 7. The mode-3 branch of
`prepare_match_runtime_by_mode` (`0x0043AC60`) copies two local decks and
binds two profile inputs; the mode-4/5 branches bind the network links.

The second number controls replay setup and input: 0 does not record or
play back, 1 saves setup and collects controls, and 2 restores setup and
publishes recorded controls. A spectator uses 6/2, with controls supplied
by the network. The replay header keeps the recorded mode byte; the title
starts non-Story replay files with live mode 3 and option 2 regardless of
which versus mode recorded them. `GameMode.hpp` names the two domains;
callers still pass the same values and the serialized layout is unchanged.

The 38 directly affected comparison units and accessor checks matched
all 75 accepted functions. The title's two switch tables and the scenario
interpreter's switch envelope were included. The Select constructor,
scenario interpreter, title update and replay filename builder matched
all 1,291 remote cleanup and unwind bytes in their four audits. Both native
links and the position-independence, vtable and binding audits passed. The
relocatable executable is identical to the previous build outside the COFF
timestamp. In Wine, the host and client entered battle with 4/1 and 5/1,
matched 1,058 sampled frames, and released UDP 10800. A file recorded in
mode 2 entered battle with mode 3 and option 2; all 445 sampled playback
frames matched the original trace. Evidence is under
`build/semantic/match-mode-protocol/`.

### The full Aya object update replaces its partial scaffold

`AyaObjectActionState.cpp` is both the production owner and the exact source
for `AyaObject::update_slot_28` (`0x0061A290`). The uncompiled partial scaffold
was the last user of `CharacterObjectEffectEmitter`; the six live files that
included its header now use their own declarations and the actual secondary
animation header. The obsolete effect-call alias and scaffold manifest entry
are gone. Action 811 still uses its documented word-slot call.

All 17 functions in nine focused units matched, including Aya's 19,992-byte
envelope and all 34 owners. Both native links and audits passed; function
placement changed but all 6,801 normalized bodies matched. Wine played a
short Komachi–Alice replay sample with all 443 common frames matching the
original trace. Evidence is under `build/semantic/aya-scaffold-retirement/`.

### Selected-card descriptions use the shared profile font

`CProfileDeckEdit::show_record` passes `0x006FD0B8` to text texture creation
at `0x00448BE7`, the same font the deck constructor configures at `0x0044ACE9`.
Startup `0x006BEC50` constructs it and registers `0x006BF1D0` for cleanup.
The display now uses the declaration in `ProfileUiFont.hpp`; the only
storage remains in `ProfileUiStorage.cpp`. The deck-local alias is gone.

The affected display unit matched all 439 bytes with relocations. Both
native links passed, including byte comparison of the relocatable PE outside
its timestamp. The link map resolves the display's font reference to the
single `ProfileUiStorage.obj` definition.

### Deck editor presentation uses its own fields

The deck renderer (`0x00448F60`) writes the list anchor's `origin_y` at
`0x00448FCF` and adds it to `position_y` at `0x0044902C` to place the cursor.
The design object's layout already asserts both offsets. The renderer now
uses those members and indexes the same `filtered` deque as the filter and
update methods, without a duplicate iterator type or cast.

The selected-card display renders its description into the texture at
`+0x94` and binds it to the sprite at `+0x98`. The sprite at `+0x1C4` borrows
the card art from the spell record. The constructor renders digits into the
atlas used by the tile at `+0x25C` and loads the character name from
`data/profile/deck2/name/%s.bmp`. The destructor releases the three owned
textures, not the borrowed card art. Those roles name the members now; their
offsets and the `0x6B0` class size are asserted.

The constructor, display, renderer and lifetime units passed (six authored
functions), as did the 30-byte deleting wrapper. The renderer's 88 EH bytes,
the destructor's 309 and the constructor's 380 matched after relocation.
The other five units found through the header use none of these fields;
no declarations, layout or link bindings changed for their code.

### Deck filter pages are not card-record categories

The five entries at `0x0044A3F0` select All (common cards then local), System
(common only), Skill (local selector 1), Spell (local selector 2) and Deck
(IDs present in the working counts). An empty deck skips the Deck page:
from All it goes to Spell, and otherwise it goes to All. These pages have
their own constants; the selected page stays a signed byte at `+0x40C`.
The constructor attaches `+0x3F8` to horizontal input, and `select_filter`
binds `+0x3E4` to the vertical card list. `update` copies the accepted page
back to the horizontal cursor after the fallback.

The constructor, filter, renderer and update units passed (six authored
functions). The filter's full 1,396-byte extent includes the one alignment
byte and all five relocated entries. The constructor and renderer's owned
EH also matched. Other deck-editor includes use none of the changed fields.

### Spell CSV rows distinguish skill cards, spell cards and health entries

Both parsers (`0x00433B30`, `0x004343A0`) store the third CSV column in the
signed byte at `SpellCardRecord+0x1C`. The deck editor matches 1 to the Skill
page and 2 to Spell. Skill cards also populate the per-skill lookup in
`0x00432200` and set a one-card cost in `0x0045DC90`. The hand advance at
`0x0045D040` treats `0xFF` as a health entry: it reads the next record's
word at `+0x1E` and writes max HP. The default display path doesn't test a
specific System kind, so no numeric value is assigned to it here.

The seven units that write or inspect `kind` passed (nine authored
functions); the other includes see the same layout and ABI. The replay
also matched both parsers' and the hand builder's EH, the filter's full 1,396
bytes, and the filtered parser's generated tree helpers. Keep the unsigned
comparison in hand advance: testing the signed value directly changed the
branch displacement at `0x0045D04C` and no longer matched.

### Spell records carry a row in the card-name atlas

Both CSV parsers append the card name followed by `<br>`, set the row's Y
coordinate to `16 * names_in_batch`, and render a 512×256 texture every
sixteen rows or at EOF. Each record in the batch borrows that texture from
the owner's texture deque. The HUD (`0x00432DE0`) and deck renderer
(`0x00448F60`) pass the handle at `+0x40` and the Y coordinate at `+0x48`
to the sprite setter; the score and result screens use the name itself.
The record now names those three fields without changing its layout.

All six reader/writer units matched. The two parsers, deck renderer, story
name selector and result list also matched their complete cleanup and unwind
regions. The filtered parser's generated tree helpers stayed exact.

### Spell card images share dimensions, not loader state

Both spell CSV parsers pass `0x006FA6C4` for the width output of `load_texture`
and `0x006FA6C0` for height. The deck editor uses them both as sprite extents
and, halved, as the X/Y strides of its card grid. The hand builder uses them
for the card sprite too. All three now use the shared dimension declarations.

The atlas does not use another upload-state object. The reload at `0x00434AC0`
configures the same `TextFontOwner194` at `0x006FA6E0` that the parsers pass
to text texture creation. Startup `0x006BE930` constructs it and registers
cleanup at `0x006BEF00`. The real font has one declaration and one relocation
entry; the obsolete upload-state spelling is gone.

Seven affected exact units passed (ten authored functions), including parser,
renderer and hand-builder cleanup regions and the filtered parser's generated
helpers. Other include-only units do not reference the replaced declarations.
Both native links passed. All 6,801 normalized bodies matched the prior link;
the three renamed globals retained their code references and the font kept its
CRT initializer slot. In Wine, the original and rebuilt Reimu deck editors
matched the filter labels, selected art and description, and the interiors of
the 20 deck cards on all five pages. Evidence: `build/semantic/spell-card-image-smoke/`.

### The obsolete spell texture scaffold is retired

The six old `SpellTexturePool` and composite-text files did not provide any
accepted or production body. The game uses `TitleResourceManager` and
`TextFontOwner194`. The scaffold's only live build input was an explicit VC8
`std::string::compare(const char *)` instantiation. Moved that instantiation
to `src/library/Vc8CStringCompareOrigin.cpp` and replayed the origin rule:
the same three target fingerprints (`0x00405560`, `0x00405C00`, `0x00412950`)
passed. No production or exact unit depended on the removed files.

### Story card timing follows one countdown

Fighter reset (`0x00460200`) and hand advance (`0x0045D230`) sign-extend
`SpellCardRecord+0x3C` to `Character+0x650` for story entries below ID 200. Sequence
finalization (`0x0045D110`) starts the countdown at `+0x64C` from that limit;
`0x0045E500` decrements it while positive. A negative value means no active
timer, while zero is the timeout consumed by round resolution. The HUD at
`0x00471930` divides the remaining frames by 60 and stores the displayed
seconds at `StoryInfoRecord80+0x10`. Its one-second delay before the fade
uses the time limit minus the remaining time.

The CSV word, fighter timer pair and HUD seconds now use those names.
Twelve affected units matched 24 functions. The two parsers and hand builder
also matched their owned EH, and the filtered parser's generated tree helpers
replayed. No layouts, flags or call targets changed.

### Story spell declarations arm the result tally

The character-specific declaration actions set the byte at `Character+0x655`
when they start a spell. On the opponent's defeat, `0x00470D60` clears it if
the phase has a positive limit and the player lost a round during it.
`0x0045D230` records the remaining time for a qualifying ID below 200 only
while the flag is set, then clears it for the next entry. Timeout is checked
separately. The byte is now `story_spell_result_eligible`, without naming it
as a timer or equating it with a successful capture.

Twenty-two affected units matched 25 functions, including all configured
switch envelopes for the declaration writers and the hand builder's EH.
The flag keeps its original byte offset and type.

### Match-end rewards draw from the card stock pools

`ScoreData::grant_card_reward` (`0x0042E990`) picks the shared pool, a
character from the secondary roster, or the supplied character. A second
roll chooses CSV tier 0, 1 or 2 on six, three or one of the ten outcomes,
respectively. `SpellCardRecord+0x3E` is that signed tier, separate from the
card kind at `+0x1C`. If the chosen pool and tier have no candidate the draw
returns false. Otherwise it increments that card's stock and adds `new`
when the old count was zero. The deck editor reads the same stock maps.

The global byte at `0x006FA88E` counts reward draws, not rounds played or
cards successfully granted. Normal setup seeds it to 3–6. Arcade and story
award draws along their own result paths; the end menu at `0x004404F0` and
tile renderer at `0x0043FB60` both read the signed byte and cap their loops
at 32. The declaration now lives in `src/battle/CardRewards.hpp`.

Twelve affected units passed 26 functions. The end menu also passed its
512-byte switch envelope. The grant function, menu, arcade setup and
transition, and both parsers passed their owned EH; the filtered parser's
compiler-generated helpers still match. Both native links passed. All 6,801
normalized bodies matched the prior link; the end menu still calls the grant
function at the same site and all 13 references to the draw count agree.

### Reimu's random-range calls use the animation base

The two range calls in each of actions 400, 401, 404 and 406 pass the
`AnimationObjectBase` at `this+4` to `0x004351A0`. Reimu now calls that
member directly; the drawing bounds and evaluation order are unchanged.
The receiver view and its link alias are gone. The complete 82,924-byte
Reimu envelope and range provider replayed, as did the Patchouli object
update and Yukari object initializer that call the same helper.

Native LTCG now passes the bounds in EDI/EAX and emits a plain return. The
four changed native bodies were the helper and its three callers. All 11
call sites still use their original bounds; a bounded instruction check
matched the previous and new provider at all four observed intervals, with
one RNG read and the right stack cleanup. In Wine, a held B shot in Reimu
Practice matched the original's 70 sampled charged-action states, including
sequences 4–7. The two live runs did not share a seed, so their total RNG
advance is not a parity result. Both link audits passed.

### Retired battle owner views no longer have link aliases

`Environment::set_background_offset` (`0x00434E10`) already addresses the
production battle object manager; its comparison no longer lists the old
pair-view relocation. Yukari and Yuyuko already call the real animation and
attack helpers, so their five old owner-view bindings were also removed.
The three bodies in `cross-v106a-event-subobject130` matched. Both native
links reused the verified production objects; the relocatable PE changed
only in its timestamp.

### The font owner holds the ruby annotation state

Text-render startup (`0x004119A0`) sets the pen position and clears the ruby
flag. The `<ruby>` arm at `0x00412214` saves the current pen at `+0x18C`,
assigns the annotation string at `+0x170`, and opens the flag at `+0x16D`.
`</ruby>` at `0x00412263` uses the saved start and current pen to place the
small text, then clears the flag. Those fields are named and have offset
checks on the real `TextFontOwner194`. The renderer and text-texture backend
use that type directly instead of the old typedef.

The five font and texture units matched 17 functions, including the markup
parser's cleanup, unwind map and tag literals. No type layout or link symbol
changed.

### Scenario dialogue uses the shared font configuration

The scenario constructor (`0x00459C90`) initializes a font at `+0x68` and
configures it from `+0x1FC`. The `Font` command writes face, height, vertical
origin and spacing to that same configuration; `Face` and character install
publish the speaker's RGB as the second endpoint of the text gradient.
`rebuild_text` (`0x00456760`) sends the configured font to the text-texture
manager. `CScenarioData` now embeds the real `TextFontConfig128` and
`TextFontOwner194` at those checked offsets, without the duplicate type or
cast in `ScenarioFontView.hpp`.

Seven affected units matched 13 functions, including the complete 6,216-byte
command envelope. The command audit and `build/semantic/audit-scenario-dialogue-eh.py`
matched 1,205 bytes of cleanup and unwind data across seven functions.
Both native links passed; all 6,801 normalized bodies and all eight scenario
font call sites matched the previous native build. In Wine, original and
rebuilt Marisa Story loaded the same 91 commands and reached the same first
two fully open dialogue waits. A 230×55 text-region crop matched at both
waits; the animated scene outside that crop was not frame-synchronized.

### Scenario dialogue window and page state

`CScenarioData::update` (`0x00458440`) raises the window half-height at
`+0x324` by four to 40 while the request byte at `+0x50D` is set. When the
request clears, update fades the text layers at `+0x350` before shrinking the
window. The renderer (`0x00457F90`) doubles the half-height for the colored
rectangle and divides it by 40 for the text's vertical scale. `Window` packs
ARGB at `+0x328`; a zero alpha clears the packed value.

`Face` saves a map key, not a character resource name, at `+0x4F0`. Text
accumulates as markup at `+0x4B8`. A trailing `@` waits and keeps that markup;
a trailing backslash waits and queues a page reset at `+0x510`. The next
text line starts with the saved `<color …>` opening tag at `+0x4D4` and
fades the previous raster layer. The layer builder (`0x00456760`) reads the
low byte of `+0x520` as the fade-in step; reset writes 20 and `Cg BLACK`
writes 4. The storage widths and write order are unchanged.

Nine related units matched 15 functions, including the complete command
switch envelope, renderer and alpha updater. The command, page builders,
and scenario lifetime cleanup and unwind data matched. The two dialogue
waits checked in Wine in the font batch above both reached half-height 40.

### Ending resumes its scenario on a staff-roll timeline notification

The pause byte at `CScenarioData+0x50C` gates command dispatch after a text
wait or a pending fighter action. Normal advance uses confirm or the replay
control word. `Next` sets the delay at `+0x51C` and selects advance without
input (`+0x511`); the delay can release the pause, but the mode alone does
not. `Sleep` uses the separate countdown at `+0x518` and yields before input
processing. `End` sets `+0x50F` so teardown waits for the portrait visibility
flags to clear.

`StaffRoll` sets the same no-input mode and pulses `+0x514` for one scenario
update. `Ending::update` (`0x0041E7C0`) uses that pulse to start the shared
timeline. `SceneRenderCluster` clears its notification each update and sets
it when a scheduled `Notify` fires (`0x00451400`). While the ending script
is still active, this releases its command pause. The two signals belong
to different interpreters; neither is an input button.

Nine affected units matched 18 functions. The scenario command, timeline
loader, and timeline update matched their complete 6,216-, 1,676-, and
848-byte envelopes. The timeline update's 11-entry table is now in its
unit's comparison contract. Timeline entry construction and the applicable
scenario, ending, constructor and loader cleanup also matched.

### Scenario actors carry portrait state and fighter commands

Character install (`0x00456EB0`) indexes the actor by its script key and
keeps the character directory separately at `+0x98`. `Face` uses the latter
for the `stand/` texture and publishes the RGB bytes at `+0xB5`. The signed
fighter slot at `+0xD4` supplies the battle-side lookup; the adjacent facing
sign mirrors the portrait. `Action` stores the command at `+0xD0` and keeps
retrying while the fighter returns a nonzero pending result.

`render_dynamic` (`0x00454DA0`) slides the portrait horizontally by the
facing-signed cosine offset from its base position. The request at `+0xD6`
controls the 0–30 slide count, and `+0xD9` stays visible until the slide-out
finishes. Focus at `+0xD7` selects full alpha and brings the horizontal and
vertical focus offset down to zero. `+0xC4` contributes to Y but is only
observed being cleared, so it keeps its provisional name.

Ten affected units matched 15 functions, including the full command
switch and the actor constructor, destructor, and story-page loader. The
applicable scenario and actor cleanup and unwind data matched.

### Story results carry three ranks from battle to presentation

Round resolution (`0x00470D60`) passes three deltas to the story result:
player damage taken, timeouts, and failed spell-result eligibility. The
result starts each rank at 3 and clamps the sum at zero. Those integers
are the columns of `rankFont.bmp`, not the reveal frame: the design owns
three moving panels and three rank anchors. Each icon has its own color
and scale. At dismissal, `0x00454840` gives each rank one roll in the range
0–2; rolling below its level increments the number of card reward draws.

The result update (`0x00454A50`) retains its signed phase byte and names
phases 0–3: fade in, reveal ranks, wait for advance, fade out. Its frame
counter resets on a phase change; the wait does not advance it. The
scenario's `Background` and `Cg` commands use separate layer lists at
`+0x338` and `+0x344`: the renderer draws background first, then CG, then
actors. `Cg BLACK` uses a solid layer and changes the dialogue fade-in step.

The 18 affected units matched 55 functions. The round transition now checks
its full 632-byte envelope including seven jump destinations; the scenario
interpreter still matches its 6,216-byte envelope. The round-transition,
result, and scenario cleanup and unwind data also matched. Both native
links passed; 6,801 normalized bodies and all seven result call/storage
references agreed with the previous build. A bounded x86 replay compared
the original, previous native link and new link through two complete result
presentations: all 342 phase, panel position, icon and reward snapshots
agreed with the same orientation table and controlled random words.

### Bitmap data distinguishes pixel stride from RLE byte count

BMP loading (`0x00419FF0`) rounds the in-memory row stride up to a multiple
of four pixels; PNG (`0x0041A910`) uses the visible width. The source descriptor copies both
width and stride (`0x0041ABD0`). The uploader (`0x0041AE60`) advances raw
rows by that stride scaled by pixel size, independently of the locked
texture's byte pitch. The count at `CBitmapData+0x14` instead gives the
number of bytes to copy or read for the RLE stream, and selects its run
unpacker when nonzero. The bitmap owns the pixel bytes, not the borrowed
1555 palette used for indexed pixels.

The format byte keeps the native values: indexed 8, ARGB1555 16, RGB 24 and
ARGB 32. Both 24 and 32 use four-byte pixels after decoding. The named
file-header types still encode the fixed 14- and 40-byte BMP header layout.

Four affected units matched 31 functions, including BMP's 2,277-byte
switch envelope, the uploader's 1,041-byte two-switch envelope, and the
configured loader cleanup regions. The separate compiler-generated deleting
wrapper matched too. A bounded replay of the original and linked uploader
matched all eight raw/RLE format cases, including output pixels, row
padding and the private calling convention.

### Texture creation uses D3D9 TextureCaps

Graphics bootstrap (`0x0041499F`) clears the 304-byte record at backend
`+0x28` and passes it to `IDirect3DDevice9::GetDeviceCaps`. The SDK
`D3DCAPS9` layout identifies its dword at `+0x3C` as `TextureCaps` and bit
`0x20` as `D3DPTEXTURECAPS_SQUAREONLY`. The original tests the low byte in
DDS (`0x00409020`) and text (`0x004097A9`) creation; bitmap creation loads
and masks the full dword (`0x00409377`). All three make a square allocation
from the larger dimension when that bit is set. The backend now exposes
that dword on the typed capability record; the unchecked portions of the
record remain opaque. Nine affected units matched 40 functions, including
the complete graphics initializer, bitmap/DDS loader cleanup, and text
texture wrapper and backend.

### The render cache names its D3D9 states and stencil passes

`RenderModeManager` caches cull mode, depth test/write and comparison, and
alpha blend/test so `on_device_reset` (`0x004014C0`) can republish them.
The setters at `0x00404940`–`0x00404A40` identify each byte or dword by its
`SetRenderState` ID. The cache is still 0x1C bytes at manager `+0x0C`;
ordinary members replace the two unused packed aliases. The blend path
still dispatches on the old/new transition key, with named D3D operations
and factors at its leaves.

The auxiliary sprite path prepares stencil writes by enabling stencil with
depth comparison `Never`, then sets the reference and selects `Replace` on
depth failure. The test pass restores depth settings and compares against
the requested reference. The pass finalizer disables stencil and restores
the cached depth settings. Resetting the pass counter clears the stencil
buffer. These four operations remain separate from the SDK state IDs.

Thirteen affected units matched 35 functions. The blend leaf's full 347-byte
envelope includes 14 jump destinations and a 35-byte index map; the stencil
leaf's full 500-byte envelope includes four destinations. Both native links
passed. The relocatable executable, including the bitmap and capability
changes above, differed from its previous build only in the COFF timestamp.
A D3D9 call recorder replayed seven stencil and three alpha cases against
the original and both native links; calls, cached bytes and calling
conventions agreed. In Wine, the original and rebuilt game reached the same
first two Marisa Story dialogue waits, matched the sampled text crops, and
exited normally.

### Rendering selects named sampler and blend modes

`RenderModeManager::set_sampler_filter` (`0x00404750`) assigns point (1) or
linear (2) to sampler 0's mag, min, and mip filters together. It skips an
unchanged filter. The game blend selector (`0x004047E0`) uses normal alpha
(1), additive (2), reverse subtract (3), and multiply (4). Each blend
transition updates only the D3D state that differs; its dispatch key remains
`new + 8 * old - 1`. The zeroed cache is not itself a blend preset.

Twenty-nine affected units matched 71 functions. This includes the blend
switch envelope, the 2,452-byte secondary animation update with four jump
destinations, and the affected guide and phase-render cleanup paths. Both
native links passed; the relocatable PE again differed only in the COFF
timestamp. A D3D9 call recorder verified five sampler selections and all
20 transitions from an empty or known blend cache to a named blend mode
against the original and both native links.

### Text rendering restores the previous GDI font

Font startup (`0x004119A0`) creates an `HFONT`, gets the window `HDC`, and
saves the font displaced by `SelectObject`. The two glyph routines use that
DC to measure and fetch `GGO_GRAY4_BITMAP` coverage. Cleanup (`0x00411AD0`)
selects the previous font back into the DC, deletes the displaced render
font, releases the DC, and clears the three fields. The typed handles at
`+0x00`, `+0x04`, and `+0x08` keep the original order and widths. The font
creation arguments now identify Shift-JIS, TrueType output precision, proof
quality, and the modern fixed-pitch family.

Five affected units matched 17 functions, including the linked ESI start/end
helpers, both glyph routines, markup cleanup, and texture population.

### Font settings name both ends of the gradient

`TextFontOwner194::configure` (`0x004115A0`) copies the full 0x128-byte
configuration. Its six color bytes are interleaved by channel: top and
bottom red, top and bottom green, top and bottom blue. The configured ramp
interpolates between those endpoints over the font height. With a base
ramp, a markup override keeps the configured top color and uses the supplied
bottom color. Ruby text copies the top color to both ends. The active row
pointer borrows either the owned base ramp or a temporary markup ramp;
without an active ramp, glyphs instead use the packed solid RGB value.

The six named fields keep their byte order. Scenario, profile, replay,
and network result code use the same layout. Sixteen affected units matched
36 functions, including the scenario interpreter with its complete switch
payload and the renderer's markup unwind. The scenario, deck, profile color,
replay list, and network name texture cleanup also matched. Both native
links passed with the typed GDI handles and gradient fields; the relocatable
PE differed from the previous build only in its COFF timestamp. In Wine, the
original and rebuilt game agreed on the configured color bytes, all 24 ramp
rows, and the sampled rendered text at both checked Marisa Story waits.

### The font draws into typed pixels

The text texture backend (`0x004097A0`) binds the locked texture to both
pixel pointers and converts pitch from bytes to dwords. With outlining
active, `render_text` (`0x00412670`) instead draws glyphs into a local
scratch allocation at `+0x140`, composites it into the borrowed output at
`+0x144`, and frees the scratch. Ruby rendering binds a subregion of the
parent drawing surface. The surface setter (`0x00411760`) still receives
its font in EAX, pixels in ECX, and width plus row geometry on the stack.

Five affected units matched 17 functions, including the typed setter,
ruby and outline calls, glyph drawing, the texture population wrapper,
and markup unwind data. Both native links passed, and the relocatable PE
again differed only in its COFF timestamp. At two Marisa Story waits, the
original and rebuild both used a 1024×128 surface with a 1024-dword pitch,
distinct drawing and output pointers, and released GDI handles. The ramp
and sampled text pixels matched as well.

### BMP and PAL share palette formats, not file layout

The image loader and `PaletteData::load_bmp_palette` (`0x00419A60`) read
14-byte file and 40-byte information headers. Both consume the on-disk
BGR entries; the image loader copies the fourth byte and the palette
loader ignores it, synthesizing opacity except for entry zero. The
palette owner stores the format byte at `+0` and the allocated entries
at `+4`. Format 16 stores 256 ARGB1555 words; 24 and 32 both store 256
RGBA dwords after BMP conversion.

The dispatcher (`0x00408F70`) instead passes a `.pal` path to the raw
reader (`0x00419E80`) in encoded mode. That reader uses the file's own
format byte and copies the entries unchanged. Character selection and
fighter PAT loading both request format 16 for BMPs; bitmap upload
borrows those entries without adding a tag check.

Six affected units matched all 33 functions, including the 2,277-byte
BMP and 1,041-byte upload envelopes. The palette loaders' cleanup and
the remote cleanup for selection and fighter PAT loading matched. Six
emulated BMP/PAL cases agreed on the file names, entries, release order,
and reader cleanup; eight raw/RLE upload cases still agreed on the
pixels, pitch, and private ABI. Both native links passed; the
relocatable PE differed only in its COFF timestamp.

### BGM separates start scheduling, ring refill and fades

`BgmStreamRuntime::start` (`0x00402A00`) opens the decoder and sets up the
1 MiB DirectSound ring. The mode at `+0x1C` is 3 after preparation or
stop, and 0 after a start request or handoff. It controls starting the
buffer, not whether decoder setup finished (`+0x20`). The update at
`0x00402C10` compares the device's play/write cursors with the stream's
own byte offsets, refills in 32 KiB blocks, and records EOF separately.

`+0x134C` is a start deadline; `+0x1350/+0x1354` are the fade start time
and signed duration in milliseconds. The transition at `0x00402B70`
either sets the gain immediately or captures the initial and target
gains for interpolation. The service's master scale is applied after
interpolation. Handoff (`0x00402FC0`) saves a source when the destination
isn't initialized yet; the backlink prevents retirement until the
destination resumes from the source's position.

Fourteen affected units matched 48 functions, including the private
start/update entries, both workers, and stream preparation/destruction
cleanup. Nine emulated updates agreed on start deadlines, fade gains,
ring wrap and EOF offsets, and retirement with and without a handoff.
Both native links passed; the relocatable PE differed only in its COFF
timestamp.

### Vorbis and wave readers share the PCM format fields

`OggStreamSource::open` (`0x00418A10`) populates 16-bit PCM format fields
at `+0x12F8` from the library-owned `ov_info` result. `WaveData` owns the
sample bytes at `+0x14`, with their byte count at `+0x18`. The CV3 reader
(`0x00419590`) reads exactly 18 format bytes; the RIFF reader (`0x00419690`)
uses the `fmt ` chunk length. Both objects keep their 20-byte aligned
format slots, while the silent-buffer initializer still uses an 18-byte
stack record. The unused `OggDataSource` and its reader interface are gone.

The first Vorbis trial accessed the packed format through a local reference.
VC8 reloaded the info pointer at `0x00418AC9` and changed the write order.
Direct member accesses through the real aligned owner match all 291 bytes.
The affected replay covered 15 units, including cleanup for the BGM and
wave readers. Emulated CV3 and 16-/18-byte RIFF formats matched format
bytes, payload and cleanup, and two mocked Vorbis info results matched the
mono/stereo PCM fields and padding. Both native links passed; the relocatable
PE differed only in its COFF timestamp.

### DirectSound buffer owners share one descriptor

`CDSBuffer::initialize` (`0x00418310`), `CDS3DBuffer::initialize`
(`0x00418180`) and primary startup (`0x00418670`) use the same 36-byte
SDK descriptor, with the borrowed PCM format pointer at `+0x10` and the
algorithm GUID at `+0x14`. The normal secondary buffer requests software
placement; the spatial one requests deferred placement and 3D control.
Both request volume, global focus and the more accurate play cursor.

The base buffer owns its `IDirectSoundBuffer8` reference at `+4`; its
stored byte count at `+8` is supplied by raw or wave loading. The spatial
buffer additionally owns the queried `IDirectSound3DBuffer` at `+0x0C`
and releases it before the base reference. Whole-buffer locks, looping
play, and playing status now use separate constants.

The affected replay matched 67 functions in 23 units, including the
583-byte primary startup path and the wave/stream cleanup regions.
A recording DirectSound device saw the same descriptors, interface
queries and temporary release, and deferred 3D distance in the original
and native build. Both native links passed; the relocatable PE differed
only in its COFF timestamp.

### Script command signatures record the actual specializations

The scenario command runtime's mapping now distinguishes each parser's
concrete `TCommand` receiver from the corresponding `CScript::CCommandFactory`
receiver. Parsers take a writable argument string; factories return
`CCommandBase *` even though they allocate a specific command class. The
string-pair destructor names its specialization too. The signatures come
from the accepted `cross-v106a-script-command-runtime` symbols and their
source declarations; no executable input changed.

### Audio services separate master gain from stream and buffer gain

BGM's setter (`0x00403A30`) clamps `BgmService+0xAC`, multiplies it by
`+0xB0`, and stores the product on each active stream. Initialized streams
then multiply by their own current gain before applying DirectSound volume.
Wave's setter (`0x00401C20`) clamps `+0x450` and combines it with the
`+0x454` default when updating pool buffers. Newly loaded buffers use that
same default, but the handle-specific setter multiplies the requested
per-handle gain directly by the master. The menu supplies 0.75 at 100%.

BGM's play entry (`0x004036E0`) pushes queued tokens to the front of the
pending load list. Successful starts move to the active list; failed
starts and streams retired by the playback worker go to the release list.
The loading worker drains that list through the token manager. The three
lists hold handles, not stream pointers.

The 11 affected units matched after the menu helpers kept their original
literal expression. A named `double` emitted `_MenuMaxGain` instead of
the pooled constant, so that trial did not preserve the relocation.
Both native links passed; the relocatable PE changed only its timestamp.
Six emulated mixer cases agreed on clamping, stream/buffer multipliers,
volume writes and the inactive stream's cached gain.

### The implemented ledger records every signature

Filled the remaining empty signatures from the accepted COFF symbols or
link maps and the corresponding definitions. In particular, network scene
getters return `int` but their delay getters return `signed char`; effect
sequence steps that report wrapping return `unsigned char`, not `bool`.
The DirectInput constructor and destructor retain their private target ABI.
The HUD rows now point to their actual normal/story and combo owners. No
source or comparison input changed.

### The HUD borrows portraits from the active fighters

Normal and story HUD binding (`0x0046EF40` and `0x00471F10`) store
`&Character::face_sprite` in the two portrait slots at `+0x47C`. Both
reset update ticks and clear the HUD's tracked effects through the
`CEffectManager`'s secondary base at HUD `+8`. The story HUD names its
player and opponent panels separately. When the roster swaps the second
fighter, `bind_story_opponent` (`0x00471EC0`) rebinds just that side's combo
counter, portrait, opponent panel and spell banner.

Ten affected units matched 21 functions. The normal HUD constructor and
destructor still share the same 62-byte unwind code and 52-byte metadata;
the deleting wrapper matched its complete 30 bytes. Both native links
passed, with only the relocatable PE timestamp changing. Emulated normal
binding and story-opponent replacement agreed on portraits, panel inputs,
clock reset and the effect-manager receiver.

### The story opponent panel separates countdown values from fade controls

The initializer at `0x00471C10` binds upper-story design IDs 11 and 16 to
health and trailing health. The gauge binder (`0x00471A80`) gives both
number controls, IDs 110 and 111, a pointer to the countdown in seconds.
The update at `0x00471930` tints and shows IDs 110 and 120 instead; it
retains both virtual color calls and the subsequent pointer reloads.
ID 121 is bound but has no established role in the panel. The `0x80`-byte
`StoryOpponentPanel` is distinct from the normal player panel.

Seven affected units matched 20 functions, including the 323-byte update,
the gauge binder, and the round-resolution call. The original and native
build agreed on all six control IDs, all four adapters and four countdown
transitions under emulation. Both native links passed; the relocatable PE
changed only its COFF timestamp.

### Mountain Vapor hides the hand without changing its cards

`CharacterEx::update_shared_state` (`0x00476D10`) clears the byte at
`Character+0x4E7` before the weather switch and sets it for unsealed
Mountain Vapor. The normal HUD update (`0x0046FF30`) then shows the five
hidden-hand controls at `PlayerInfoPanel+0x9C`, suppresses held-card
controls, and retires ready glows. The hand renderer (`0x00470710`)
skips drawing; the queued cards remain in the real deque.

The card row initializer reads width at design gauge `+0x90`: the
embedded gauge at `+0x18` owns the sprite's texture width at `+0x78`.
It still converts both widths to integers before computing the scale.
The update retains its checked const iterator and the renderer uses
`Character::hand` directly.

Six affected units matched eight functions. The weather comparison now
includes all 17 jump-table entries in its 1,676-byte envelope without
counting the table as authored code. The original and native rebuild
agreed on the card widths and normal, hidden, and weather-sealed hand
states under emulation. After recompiling the five consuming translation
units, both native links passed and the relocatable PE changed only its
COFF timestamp.

### Spell-hand rotation and spending use the same card type

The 0x98-byte hand element stores the record ID, an unsigned 16-bit
`card_cost`, and the card sprite. Preparation (`0x0045DC90`) copies the
CSV payload into the cost word and sets skill cards to one. Readiness
(`0x0045D1B0`) and spending (`0x0045DEB0`) apply the Cloudy discount with
a minimum of one; the HUD uses its own highlight rule. The CSV field also
supplies story health and profile setup, so it is not a global cost field.

Rotation (`0x0045DDA0`) copies the real `FighterSequenceSlot`, removes the
front element, and appends the copy. The duplicate rotation type and the
unused raw controller view are gone. Seven affected units matched nine
functions. The 8-byte slot destructor, 116-byte sprite copy, both 44-byte
unwind sections, and the generated sprite assignment and deque erase
witnesses matched with the current types. Both native links passed. The
only removed map symbols belonged to the duplicate rotation type; the
rotation now calls the existing hand `push_back`. Every retained native
body matched after relocation normalization, CRT initializer order was
unchanged, and the original and native hand tests agreed on affordability
and the full-card rotation.

### Roster policies read the fighter's typed hand

The signed card ID at slot `+0x00` feeds player dispatch, CPU spell choice,
and scripted control modes. These readers, along with the common action
initializer (`0x00477830`) and Patchouli's initializer (`0x0051D650`), now use
`hand[0]` rather than a raw deque cast. This retains the original guards,
checked indexing, and read order. The only remaining literal `0x55C` hand
offsets in the source are layout assertions. All 32 affected units matched,
including the full CPU, control-mode and action-initializer switch envelopes.
Both native links passed. The relocatable image differed only in the COFF
timestamp and its symbol/address rows were unchanged.

### Roster object-manager signatures name the owning specialization

The receiver at `0x00493750` is `CharacterObjectManager<Reimu, ReimuObject>`;
its base lifetime at `0x00493570`/`0x00493640` belongs to
`TObjectManagerBase<ReimuObject, CharacterObject>`, not the outer manager
or `ICharacterObjectManager`. The base also owns acquisition and pool
preallocation. `CHandleManagerEx<ReimuObject>` has its own constructor and
destructor (`0x004932B0`/`0x00492FE0`). These distinctions hold for the 15
roster instantiations. The 106 corrected signatures are grounded in the
source templates and the decorated VC8 symbols selected by accepted units.
The ledger change leaves address mappings, conventions and compiler inputs
unchanged.

### Input and file readers name their receivers

Eleven signature records now identify the input manager, input state table,
DirectInput backend, or file-reader class. `0x00409F70` is the virtual
`CInputManagerEx::update_player_input_counters_from_raw`, not a mask builder;
`0x00407C40` and `0x0041B880` are const `FileSize` accessors in the reader
vtables. The source and accepted VC8 symbols agree on the member types.

The gamepad accessor at `0x0040D990` stays on its existing narrow vector
layout. With the standalone VC8 profile, `&gamepad_states[index]` leaves an
out-of-line checked subscript where the target has inline code. A manual
size check followed by `_VEC_ITER_BASE(gamepad_states.begin())` adds a second
invalid-parameter call from `begin()` and grows the function from 88 to 105
bytes. Any replacement needs to preserve the single checked subscript and
reload of the start pointer.

### Battle, roster, menu and network signatures name their actual receivers

The remaining `void *this` and obsolete fighter/object receiver spellings in
implemented signatures were replaced from source declarations and the VC8
symbols used by accepted comparisons. In particular, `0x00465190` returns a
`CharacterObject *` and takes two signed bytes plus an unsigned-word array
and count; `0x004776D0` is the void `CharacterEx::initialize_battle_state`
override. Collision takes typed bounds, shape and attack objects. Effect
manager list walkers take member-function pointers, not data pointers.
The shared counter bodies at `0x004963A0` and `0x0064CD00` name the
`CharacterObjectEx` template: exact roster callers bind several different
specializations to each same address. The 123 edits change signature cells
only; addresses, calling conventions, source selection and compiler inputs
are unchanged.

### Fighters retarget their objects before replacing an opponent

At `0x0045F640`, `Character::set_opponent` reads the old opponent at `+0x170`.
If it is non-null, it calls `ICharacterObjectManager::replace_opponent_each`
(slot `+0x20`) before publishing the new pointer. The manager walks its
objects and changes only references to the old opponent. Pair setup, story
roster setup and the scenario interpreter now call the typed setter. Story
roster setup also calls the real `initialize_battle_state` virtual instead
of a raw slot `+0x44` cast.

The setter's 58 bytes and all six functions in four affected units matched,
including the scenario interpreter's 6,216-byte switch envelope and 250
remote EH bytes. Both native links passed. The link moved addresses without
changing normalized bodies, call/jump edges in the four tested native
functions, or the scenario jump destinations. Original and native emulation ran the actual
manager and two object callbacks: first binding skipped them, and replacing
or clearing an opponent updated only the object aimed at the old opponent.

### The fighter base reset owns its virtual slot

The original `Character` vtable at `0x006C2BE4` points from slot `+0x44` to
`0x00460200`. That function is now implemented as
`Character::initialize_battle_state` itself. `CharacterEx` uses a qualified
call to run the base before its extra resets, so there is no need for the
separate nonvirtual declaration or the linker alias.

Three affected units matched, including the 1,247-byte base and 346-byte
extended reset. Both native links preserve the two virtual slots and the
qualified call. The old alias provider was the only removed map symbol.
The PE's import order changed, but all moved Winsock imports and their
thunks resolve to the same entries; the normalized bodies matched. In Wine,
the pinned original and rebuilt game loaded the same 91-command Marisa
story page and agreed on player and opponent position, action, health,
spirit, weather and hand count at both dialogue checkpoints.

### Story setup uses the typed phase block and match side

`BattlePhaseBlock::initialize_story` (`0x0045A4E0`) borrows the selected
`CInputManager` at `+0x58C`, configures the interpreter with it and keeps
match difficulty at `+0x590`. `read_opponent_row` (`0x0045A7A0`) writes a
`MatchSetup::Side`: the row identifies the opponent, difficulty selects one
of four deck columns, and the final column supplies the round transition
code. `load_next_story_page` (`0x0045A2E0`) consumes the signed page index
then increments it. The signed page count is also the replay slot count.
Roster setup and round transition now read those members directly.

Keep the typed `current_phase_setup_slot()` helper in the two replay
branches of `0x00470A60`. Passing the field directly let VC8 move the load
past `get_match_setup()` and eliminate the target's temporary stack slot.
Six affected units matched eleven functions, including the full 632-byte
round transition and 309 remote EH bytes. Both native links passed; the
relocatable PE changed only its timestamp. Wine confirmed the same story
page, input-manager identity, difficulty, opponent deck and six replay slots
in the original and rebuilt game at two Marisa dialogue waits.

### The battle manager owns the world render order

The battle manager's render slot (`0x0046BF00`) calls its world pass
(`0x0046BE30`) before drawing the HUD. The call passes the same receiver;
`SharedBattlePhaseController` is no longer needed. The fighter context now
names its stage projections, object layers, spell cut-ins, afterimages
and priority draw. The sprite list at `Character+0x674` is `render_history`:
the transform pass samples sprites from live animation and the afterimage
pass renders them with the stored blend and ramped alpha.

When only one of the first two fighters has action `>= 300`, the priority
pass records that fighter in the signed foreground slot at `0x006FD38C`.
Otherwise it retains the previous slot. It draws that fighter second while
depth compare is `Always`, then disables depth before drawing extra slots.
Six units matched 26 functions, including the 333-byte afterimage body
and 88 separate EH bytes. Both native links passed and the relocatable PE
changed only its timestamp. Original and rebuilt priority passes produced
the same draw and D3D depth calls in four action-pair cases.

### Stage projections have their own gate and background transform

`AnimationObject::render_stage_projection` (`0x00435740`) tests the byte at
`+0x135` and subtracts the float at `+0x138` from the sprite's translated Y.
Battle reset enables the projection; the common fade action disables it.
Alice's action 817 and Yukari's action 865 also enable it in particular
sequences. The object manager's projection slot calls the same animation
virtual on owned objects. The background manager applies the topmost
stage's transform: the shared path tints black, while BG16 tints white.
This is a separate draw of the same sprite through the battle camera,
before the main sprite pass.

The producer and renderer units plus vtable emitters matched 127 functions
in 29 units. This includes the full Alice, Yukari and common-action switch
regions and 1,372 bytes of constructor unwind evidence. Both native links
passed. LTCG needed four additional vtable emitters not visible in the
previous public map. All 73 projection slots still reach the same methods
and all normalized bodies matched. Original and native replay agreed on
five cases, including the disabled gate, empty renderer list, topmost
selection and both tints; the projected vertices matched before final draw.

### Function signatures no longer name the retired layout views

The remaining 212 implemented signatures that named a `*View` receiver
now follow the real source declarations and the VC8 symbols selected by
accepted comparisons. This also corrects nominal returns and parameter
types: `AttackObject::select_sequence` takes a `short` and returns `void`,
round reset is a void virtual, and the shared object-list walkers take
member-function pointers. The latter name the source templates rather
than claiming the code-folded body is exclusive to Reimu. For the encoded
file loader, the ledger still records the private target calling convention
separately from its ordinary `FileBufferContext` source signature.
Only signature cells changed; address mappings and exact evidence are unchanged.

### Command gates use the fighter's existing PAT action tree

`Character::lookup_command_gate_value` (`0x00493D40`) sign-extends the
short key, looks up the current `PatGroup` and reads the signed word at
`+0x10`. The three inline lookups in `0x00494450` now use the same
`attack_state.action_tree` member, like PAT loading and sequence selection.
The casts at `Character+0x160` and the redundant `CommandGateMap` alias
are gone. Comparisons retain the checked iterator and do not add a
missing-action fallback. The same PAT word participates in projectile
clashes, so it is not called a command-window field globally.

All eleven functions in the three affected units matched, including the
78-byte lookup. Both native links passed; the relocatable PE changed only
its timestamp. The target and native checked-tree lookups agreed on both
negative and positive keys and signed threshold values.

### Arcade progress tracks pending opponents, not rounds within a match

Arcade setup (`0x00473520`) fills the pending-opponent list at `+0x5B4`,
takes the first opponent and sets `match_number` at `+0x5C0` to one.
`preload_next_opponent` (`0x00473110`) reads the next entry without removing
it and uses the match number for the default stage/BGM schedule. Once the
fade and load finish, `start_next_opponent` (`0x00473050`) swaps the fighter
slots, resets the base manager's `round_intro_index`, initializes the pair,
then increments the match number and removes the consumed entry. The intro
index at `+0x5B0` instead advances within a match and selects a HUD effect.
The win-quote loader now also uses the real scenario member at `+0x8C`.

Eight affected units matched nineteen functions. The opponent preload and
normal phase checks cover their full 308-byte and 424-byte switch extents;
setup, phase-transition and win-quote unwind regions matched another 363
bytes. Both native links passed. Address placement moved, but normalized
bodies, affected call/jump targets and both native switch tables agreed.
Original and native emulation matched six preload cases, including the
empty queue, mirror palette, stage and BGM selection, and the deck and
scene requests.

### Object entry reads the owner's skill levels and Udonge buff

Alice, Aya and Udonge object entry now use the existing typed owner and
signed `Character::skill_levels` array at `+0x604`. Alice reads indices
0, 3 and 5 for hit counts; Aya reads index 7 for the same purpose. Udonge
sign-extends index 3 into a per-object work slot.

Udonge's action 609 raises `self_buff_level` at `+0x7B4` or clears it
on the overload path. The update uses the level for attack and incoming
damage multipliers; `self_buff_ticks` at `+0x7B8` schedules the periodic
object 859 effects. Its sequence 4 reads the same level for alpha, with
truncation before multiplication. Round initialization clears both fields.

Five exact units matched eighteen functions, including four full switch
extents. Both native links passed; the relocatable image differed only in
its COFF timestamp. Emulation matched 46 original/native object-entry
cases, including negative skill values, hit thresholds, and fractional
buff levels.

### Group-A collision reads the prepared attack geometry

`CBattleManagerBase::test_group_a_against_primary_box` (`0x0046B940`)
now reads the signed attack count at `+0x1AF`, attack boxes at `+0x204`,
and shape pointers at `+0x304` through `AttackObject::attack_state`. The
opposing box pointer at `+0x32C` selects the other actor's prepared body
box. A shape pointer takes the descriptor path; otherwise the overlap
test accumulates the strict AABB intersection.

The affected unit matched all 197 bytes and both REL32 targets. Both
native links passed; address placement moved, but normalized bodies and
both call targets agreed. Eight original/native cases matched the null
box, signed count, edge contact, descriptor and running-intersection paths.

### Roster control modes check the real opponent health

Alice, Patchouli, Sakuya, Tenshi and Yuyuko read the same borrowed
opponent at `AttackObject+0x170` and signed health at `+0x174`. Their
control modes now use `attack_state.opponent->attack_state.health`.
The check stays at each original decision point: zero and negative health
can skip an action, advance the local phase, or return immediately.

All five functions matched with their switch envelopes. Added missing
full-payload contracts for Sakuya (2,116 bytes), Alice (2,560) and Yuyuko
(1,688), including their slot-58 tail epilogues. Both native links passed;
normalized bodies and all five roots' call/jump edges agreed. Original
and native emulation matched 25 health cases, with identical fighter
state, action requests, and random-call bounds.

### Body collision uses the live animation transform

`CBattleManagerBase::transform_local_aabb_to_world` (`0x0046B6E0`)
borrows the `AnimationObject` passed by both sides of body collision
(`0x0046CCA0`). It reads the live position and signed facing. Only
facing `1` translates the original X endpoints; all other values reflect
and exchange them. Both paths subtract the same position from Y.

The two units matched all five functions and the two calls to the typed
helper. Both native links passed, with normalized bodies and all 16
body-collision edges preserved. Nine original/native transforms agreed
for normal and alternate facing, fractional position, and large integer
bounds under the respective x86 entry conventions.

### Object-manager tracking follows the opponent replacement protocol

The three tracking names at `0x00493880`, `0x0053B130` and `0x0053B180`
now say opponent, not parent. The manager walks its checked list and
replaces the old fighter in each matching object's opponent field; it
never touches the parent link. The other folded manager entries now use
the real template receiver and `std::list<CharacterObject *> &` return
where applicable. Source was unchanged, and the 14-body unit still matched.

### A character object manager borrows its owning fighter

The manager constructor (`0x00493750` for Reimu) stores its fighter at
`+0x64`. Spawn (`0x004938D0`) copies this fighter, its texture handles,
and its action tree into the pooled object. The separate `related`
argument supplies the object’s attack attribution and opponent. The
manager-wide update (`0x0058BF30`) checks time stop on the owning
fighter’s opponent, not the spawned object’s related fighter. The spawn
signatures now name these real types for all fifteen specializations.

Four units replayed 45 accepted bodies. The constructor object also
matched its implicit lifetimes, fifteen constructor unwind regions (690
code and 780 metadata bytes), and the shared destructor cleanup and
adjustor thunks. Both native links passed. All 165 manager vtable slots
and the affected call/jump edges agreed. Original and native emulation
matched four spawn bindings and four manager update gates.

### Only the live checked PAT deque layout remains

Removed the unused PAT grow declaration and opaque deque stub, the unused
Patchouli forward declaration, and the design alias of `IColor`. The live
PAT loader view now names the VC8 block map, capacity, first element
offset, and element count. It still rereads the head at the same points
in the checked decrement; replacing it with stock `back()` changes the
target load order.

The PAT loader and 15 helpers matched, including 659 EH bytes. The
Patchouli root matched its complete 55,610-byte switch envelope; the
Design base and Select constructor matched their bodies and audited EH.
The removed declarations have no remaining consumers.

### PAT frames distinguish local attack and hurt geometry

The loader (`0x00461B70`) fills the frame's local hurt boxes at `+0x58`
and local attack boxes and optional descriptors at `+0x68` and `+0x78`.
Preparation (`0x0045C500`) uses a supplied attack descriptor before the
`0x00400000` rotation fallback; `0x00800000` rotates hurt boxes. When
`0x01000000` is set, the loader copies attack rectangles into the local
hurt vector. Preparation also shares any appended attack bounds and its
shape with the hurt group; candidate collection (`0x0046DFF0`) counts
that extra hurt box. The field at `+0x4C` still carries other flags.

Seven affected units replayed 11 accepted functions. The PAT loader
and effect specializations also matched their helpers and EH regions.
Both native links passed with identical normalized bodies and matching
call/jump targets in the affected roots. Original/native emulation agreed
on 24 preparations, including both facings, cached frames, explicit
rotation descriptors and shared extra bounds.

### PAT state and attack masks distinguish graze, reflection and damage

The loader stores actor state at `PatRecord88+0x4C` and attack properties
at `+0x50`. Projectile and melee attacks take different immunity gates;
throws test the primary body box. `try_graze_attack` (`0x0046C7F0`) checks
grazing state or timer, rejects ungrazable attacks, and conditionally
spends four spirit before recording a graze.

The prepared reflector bit takes the hurt-box overlap path in
`try_reflect_object` (`0x0046C9E0`). A successful reflection reverses
facing and copies attack attribution and opponent, not the object owner.
`try_damage_object` (`0x0046C930`) instead tests attack boxes against hurt
boxes when the target's state has bit `0x40`; that bit is a counter-hit
window when read on a fighter. Damage targets and reflectors are excluded
from ordinary projectile clashes. Attack bit `0x100000` allows same-side
interactions.

Eighteen units matched 26 authored functions, including the full 476-byte
outcome dispatch with all seven destinations. The PAT loader EH matched.
Both native links passed; 173 call/jump edges agreed across ten roots.
Original/native emulation matched thirteen graze and reflection cases,
including spirit limits, the weather-specific delay, and reflection gates.

### Reflection has an object-local count and inhibit byte

`AttackObject` initialization (`0x0045FA30`) clears both bytes. The
reflection response increments `+0x188` on both participants when
reflection succeeds. Youmu object action 899 sets the inhibit byte at
`+0x189` after sequence selection; reflection reads it on the target
object, separately from the PAT frame's unreflectable bit.

Four units matched seven functions, including Youmu's full 5,492-byte
switch envelope. Both native links passed, and the relocatable image
changed only its COFF timestamp. Emulation ran action 899 and the action
900 control before testing reflection: action 899 inhibited it, while the
control reflected and wrapped both counters from 255 to zero.

### Practice and collision share the fighter reaction ranges

The signed action gates at `0x0045E0D0`–`0x0045E11B` distinguish basic
movement below 50, hit reactions in 50–149, and guard/recovery in
150–199. The last range also includes air-recovery actions 180 and 181;
it is not a guard-only predicate. The practice dummy's reactive guard
policy enables guard during hit reaction, clears it during guard/recovery
or when both fighters return to basic movement, and otherwise leaves it
unchanged. Restores use the movement range separately.

At `0x0045E390`, the incoming-hit filter checks positive absolute Y,
zero untech time, and the hit-reaction range. The actual recovery update
(`0x0045B0F0`) still checks health, limit, the PAT inhibit bit and the stage
surface before counting down or requesting a direction. The defeat path
now calls the battle manager's real virtual directly.

Sixteen units matched 22 functions, including all four switch envelopes.
Both native links passed; 1,620 call/jump edges and the affected switch
entries agreed. Original/native emulation matched 24 cases across action
boundaries, dummy guard policy, timer expiry and forward/back air recovery.

### Guard selection names the matched stance and the crush path

`Character::select_guard_outcome` (`0x0045E120`) dispatches standing,
crouching and air guards from separate attack bits. The raw input update
adds to the vertical counter on Down and subtracts on Up, so the positive
branch is crouching. A mismatched ground stance still guards unless the
attack disallows it. An unguardable attack or disabled-guard timer takes
precedence over the defender's forced guard-without-action-change flag.

`resolve_guard` (`0x0046D830`) now names each of the seven results. The
matched and wrong-stance routines retain different spirit costs; the
latter can request an immediate crush. `apply_guard_crush` (`0x0046C6E0`)
crushes one spirit orb. The PAT loader and these routines now name the
guard spirit damage, source/target guard hitstop, and guard card gain fields.

Seven units matched eight functions, including the 476-byte dispatch and
the PAT loader's EH. Both native links passed; 267 call/jump edges and the
seven dispatch destinations agreed. Original/native emulation matched
18 selector inputs and 28 dispatches, recording the selected damage path
and action while supplying both normal-guard and crush results at that call boundary.

### Minor hits hold the exchange without forcing a hit reaction

`resolve_general_attack_hit` (`0x0046BF80`) adds the signed PAT gain at
`+0x26` to the fighter's `hit_reaction_points` (`+0x4A0`). Defender bits can
suppress or halve that gain unless the attack bypasses frame resistance.
The outer scale check still applies. At 100 points the resolver clears the
accumulator and starts a reaction; below 100 it records result 7 and holds
the exchange for 20 frames at `+0x4A4` without changing the action. Both
paths still account for damage and limit. The timer update (`0x0045E500`)
decays the points and the hold separately, stops under hit stop or the
opponent's time stop, and clears the hold on hit reaction entry.

Typhoon zeros the gain scale at `+0x4C4` and disables guarding. Tenshi's
900-frame action-606 armor uses the same two controls and reduces incoming
damage to 75%; object 856 follows the owner while that timer is positive.
The PAT velocity, untech, and limit fields now name their actual consumers.

Thirteen units matched sixteen authored functions, with the complete Tenshi
switch extents and the PAT loader/helper EH. Both native links passed;
2,059 call/jump edges and 331 switch destinations agreed. Original/native
emulation matched eleven reaction decisions, eight timer transitions, and
three Tenshi armor updates.

### Weather separates damage scaling from credited resource transfer

Drizzle and Hail set 1.25 damage multipliers on the casting fighter at
`+0x4C8` and `+0x4CC`. The hit scalars (`0x0045B4A0`, `0x0045B600`)
apply them only for attack bits `0x1000` and `0x0800` respectively.
Heavy Fog heals the credited fighter from damage; Snow drains the
defender's card gauge from a share of the guard or hit's gauge reward,
not from the damage value. The collision phase (`0x0046DFF0`) applies
queued healing and gauge drain after processing the candidates. The
forwarded-hit path heals immediately. Sunshower forces a wrong-stance
guard crush; weather 17 sets the defender's first-hit counter window.

Ten units matched twelve authored functions, including the weather and
guard switch extents. Both native links passed; the relocatable image
changed only its COFF timestamp. Seven weather refreshes and eight
original/native damage/resource cases distinguished caster and credited
fighters, both PAT gates, and the separate healing and gauge quantities.

### Learned skill slots are separate from effective levels

`Character+0x624` owns 32 signed learned levels, including the 16 bytes
formerly declared as unknown. Base reset fills all 32 with `-1` before
the extended reset enables the default variants at level zero. Common
action 690 (`0x00477830`) replaces variants in groups of four; Patchouli
(`0x0051D650`) uses groups of three and does not learn from card 115.
The activation effect uses `130 + learned level`, before the effective
array at `+0x604` is refreshed. The unchecked effect lookup accepts a wider
range than the known cards; follow the deck producers before changing it.

`0x0045E3D0` copies nonnegative levels and substitutes zero for a disabled
slot. Sprinkle (`0x00476D10`) sets `+0x4E5`, causing the same refresh to use
level four for enabled slots, including learned level zero. A two-pointer
loop introduced a second address at `0x0045E4BC`; a single walk of the
owning object's bytes, with both offsets derived from its members, matched.
The same replay caught the stale Tenshi reset reference to `+0x838`, now
reset through `armor_buff_frames`.

Eight units matched 23 functions, including all three switch envelopes
(5,521, 3,868 and 1,676 bytes). Both native links passed. All 6,796 normalized
bodies agreed; the only moved symbols were two D3DX import/thunk pairs, and
all eleven affected call sites retained their targets. The original and
native builds agreed on 36 skill-card activations and on enabling, clearing
and restoring Sprinkle with all 32 slots populated.

### The skill/system card gate classifies IDs, not CSV kinds

`Character::try_use_skill_or_system_card` (`0x00494450`) checks the signed
front-card ID against 100..199 for action 690. System IDs 0..5 request
691, 695, 696, 692, 693 and 694 respectively; card 2 has the additional
150..157 guard-reaction requirement. Both the PAT window and the fighter's
current action/collision state still gate the request. Success resets
input history before calling the virtual action setter.

The side deck is copied into both ID deques at `0x004324F0`; drawing at
`0x00432310` takes the next ID as stored. Hand preparation (`0x0045DC90`)
requires a record for that ID and uses its CSV kind for the cost, but it
does not validate a learned-slot index. The two action-690 initializers
still read a signed byte relative to the whole fighter for the effect:
`offsetof(learned_skill_levels) + card_id - 100`. For known skill cards
that reads the newly learned level. The named expression preserves the
wider gate instead of asserting that every accepted ID has a slot.

The 21 affected units matched 29 functions, including the three complete
switch envelopes (5,521, 3,868 and 10,725 bytes). Both native links passed;
6,796 normalized bodies, all 15 roster calls to the gate, and 221 relocated
internal operands across the switch roots agreed. The original and native
builds agreed on 18 gate decisions and reset/request call ordering, plus
36 learning/effect cases. The gate probe stops at the action and history
call boundaries.

### System cards own separate weather, gauge, healing and spirit effects

The common action update (`0x004740C0`) arms `Character+0x4B6` on action
691's frame 20 if weather is active. The shared update (`0x00476D10`)
subtracts three from the global timer while that byte equals one, then
clears the fighter's flag when there is no weather or fewer than three
units remain. With no active weather, the action instead sets the timer
to 999 and tries to start the forecast. Action 692 adds 15 to the card
gauge per frame in sequence 1; action 694 restores spirit and advances
orb repair there. These are separate from the healing timer at `+0x4B4`.

Action 693 sets that signed timer to 250 at sequence 1 entry. It heals four
HP per active update, bounded by maximum HP. A hit reaction clears the timer
inside the branch, so that frame still heals, can emit both effects, and
ends with the timer at `-1`. A defeated fighter clears it before the branch.

Nine units matched 17 functions, including the full common-initializer,
common-update and weather switches. Both native links passed, and the
relocatable image differs only in its COFF timestamp. Three original/native
producer cases, seven shared-update cases and the 18 gate regressions agreed.

### Spiritual Strike and Guard Reversal keep their roster timing

The pinned original's deck editor loaded common record 1 as `「霊撃」`
(Spiritual Strike) and record 2 as `「ガード反撃」` (Guard Reversal).
The card gate (`0x00494450`) requests actions 695 and 696 respectively;
only Guard Reversal requires a grounded guard action (150–157). Its common
initializer clears the slide flag and queues 15 frames of time stop. The
fighters still choose their own movement, sound, and object timing.
Marisa, Patchouli and Yuyuko also test for the owning fighter's reversal
action before retiring object 848; their other eligible moves differ.

Spiritual Strike uses the same sound event and five-effect burst at a
roster-specific frame: Reimu at six, Aya and Patchouli at seven. Original
and native matched 14 frame snapshots across those three fighters and 18
card-gate cases. The frame probe supplies the animation step and observes
sound/effect calls and movement, not hit outcomes.

Twenty-three units matched 31 functions, including 20 complete switch
envelopes. Both native links passed. Placement changed, but all 6,796
normalized bodies and the audited internal relocations and external calls
across the 21 affected native roots agreed. Ten stale ledger signatures now
point to their actual roster virtual methods.

### SpellCardResources owns local records and their loaded textures

The 32-byte owner formerly named `ProfileDeckResourceGroupNative20` is used
by the profile editor, `SpellDeck`, score defaults, card rewards and result
lists. It keeps image and name-atlas handles at `+0x00`, and local CSV
records at `+0x14`. `0x00434A10` loads the character's story or ordinary
card CSV. Metadata-only callers pass no texture deque. Lookup `0x00432D20`
checks the local records first, then the separate common map. Explicit
clear at `0x00433A80` releases the title-owned texture handles before
clearing the containers; the empty destructor body only invokes their C++
destructors. Do not move release into that destructor.

Nineteen units matched 26 functions. Ten remote EH graphs matched 1,800
bytes, and the profile constructor's separate 248-byte cleanup/handler and
132-byte metadata replay passed with the new destructor symbol. Both game
links passed, and all 6,796 normalized bodies and 406 named edges in 24
paired roots agreed. Ten original/native lookup cases checked precedence,
fallback and missing IDs. In Wine the Reimu deck's All, System and Skill
card art, lists and details matched their original crops, as did the
close-confirmation dialog.

### A hand entry carries a record ID and a borrowed card image

The signed word at `FighterSequenceSlot+0x00` identifies a record, not
necessarily a playable card. `Character::discard_front_hand_entry`
(`0x0045D040`) pops once and reads the *new* front ID. Only CSV kind
`0xFF` updates max HP; the current HP is unchanged. The unsigned cost at
`+0x02` remains separate. `can_afford_hand_entry` (`0x0045D1B0`) applies the
Cloudy discount without reducing the required hand size below one.

The slot's own `CSprite` at `+0x04` uses the texture held by the card
resources. Preparation (`0x0045DC90`) binds it only when a texture exists.
The HUD (`0x00470710`) draws back to front and sets the front card to full
scale; it skips the hidden hand without touching the deque. Rotation still
copies the whole slot, including its sprite, through the existing VC8
lifetime routines.

Fifty-five affected units matched 66 authored functions. The 20 configured
switch envelopes and 22 supplemental input/control envelopes matched in
full, including their alignment, index bytes and relocated destinations.
Preparation and rotation each matched 44 bytes of unwind code and 44 bytes
of metadata. The 8-byte slot destructor and 116-byte sprite copy also matched. Both native links
passed; 6,796 normalized bodies and 34 calls to the renamed accessors
agreed. Original/native probes matched four removals, four HUD render
cases, Cloudy affordability and full-slot rotation.

### The card CSV payload is interpreted by kind

Both CSV loaders write the fourth column to the word at
`SpellCardRecord+0x1E`. It is a cost for playable system/spell cards and
health for story records. For skill rows it supplies the group index:
`SpellDeck::finalize_loaded_spell_data` (`0x00432200`) clears its table at
`+0x48` and walks the loaded IDs in order, storing only skill-card IDs.
The last matching row wins when two loaded cards share a group. This
32-byte ID table is not the fighter's learned or effective skill levels.

In the profile editor the byte at `+0x3E0` is bound to the cost number,
not a color. `show_record` (`0x00448B40`) temporarily uses it to select a
skill badge, then writes one and hides the number for skill rows. The
original and native Wine captures agree on System cost 1, a Skill badge
and Spell cost 2, with matching card art, list and detail crops.

Nine units matched 13 functions, including the CSV parsers' remote EH and
the profile constructor's cleanup graph. Both native links passed, with
only the COFF timestamp changing in the relocatable image. Four original/
native table cases covered group overwrite, local precedence/common fallback,
non-skill and missing records, and an empty deck.

### Komachi checks a damage threshold before the stopped-frame gate

The two initial cases in Komachi's update (`0x005E20E0`) accept story
front records 0–4 and 5–8. Both subtract accumulated damage taken
(`AttackObject+0x178`) from `Character+0x648` and publish the signed
remainder at `+0x644`. At zero or below, for action at least 700 and
`work_flag_2 == 1`, she turns toward the opponent, requests action 149,
clears the work flag and `+0x654`, then emits effect 68. This runs before
the hit-stop check. Ordinary and forwarded hit paths add to the damage
accumulator; they do not write the threshold. The only confirmed writer
of the threshold is the zero in base reset (`0x00460200`). The two clears
alone do not establish what `+0x654` represents.

Three units matched three functions, including the full 65,176-byte Komachi
envelope and the battle reset. Both native links passed; only the COFF
timestamp changed in the relocatable image. Eleven original/native cases
agreed on the signed remainder, branch conditions, facing, action request
and effect; they supply the threshold and work flag and do not establish
how a live story encounter arms them.

### Story card presentation records an attempt, not a result

`Character::set_story_card_banner` (`0x0045D110`) passes its argument
through as the banner's hold duration. An empty hand returns immediately;
zero hides the banner without restarting the timer or the cut-in. A
nonzero duration starts the cut-in and copies a nonnegative timer limit;
`-1` holds the banner until explicitly cleared. `ScoreData` records an
attempt in the player's existing row for the opponent and card ID only
in live Story, not during replay. The Result list uses the attempt count
as its denominator. The separate `restore_health_to_max` (`0x0045B250`)
copies only the signed 16-bit max HP into current HP.

Twenty-four affected units matched 26 functions, including 19 full switch
envelopes and the Result list's 125-byte unwind code and 76-byte metadata.
Both native links passed. All 6,796 normalized bodies and the audited
branch targets of the 24 affected native roots agreed. Six original/native
banner cases exercised timer, attempt, replay suppression and texture
binding; three HP refills preserved the adjacent damage accumulator.

### Story card results preserve attempts, clears, and best remaining time

`StoryCardResultRecord` names the existing 24-byte score row. `ScoreData`
keeps one vector per player character. Rows are keyed by opponent and card
ID; difficulty is payload assigned by the defaults parser, not a second
key. Load and persist still read and write all six words in order.

The story hand consumer (`0x0045D230`) calls `record_story_card_clear`
(`0x0042D010`) only for an eligible front ID below 200. The score writer
increments the matched row only in live Story, and replaces the best time
only when the supplied remaining frame count is greater. The Result list
formats clears/attempts and converts the best remaining frames at 60 fps.

Nine affected units matched 12 functions. The six remote EH graphs matched
1,093 bytes and the three scoped origin checks passed, including the
vector constructor's array call site. Both native links passed, with 6,796
normalized bodies and 208 named branches in nine roots unchanged. Eleven
original/native cases exercised consume, score updates and replay gating.
Both Wine builds also opened and navigated the Result list from the same
existing save; that save showed undiscovered rows rather than clear values.

### Result rows pair display text with spell practice setup

The Result menu caches one `ResultList` per player character.
`refresh_selected_character` (`0x00447080`) marks it initialized before
setting the player key at +0xB4 and calling `populate` (`0x004478B0`).
Population finds the opponent's card, writes the formatted statistics or
the unseen row, and appends two independent strings at +0x04 and +0xB8.

The ResultList vtable at `0x006C2058` uses the base finalizer
(`0x0043A590`) and formatter (`0x00439B20`). Those read the inherited
+0x04 rows to build display textures. The +0xB8 deque receives copies of
the same row text; no reader was found in rendering or selection. Keep
both deques and their independent lifetimes, without calling the second
one an index or assigning it a purpose the target does not show.

The per-row opponent (+0xCC), difficulty (+0xE0), and signed short card ID
(+0xF4) feed spell practice in `update_active` (`0x004472A0`). A negative
ID fails confirmation; for a known card the menu sets the match difficulty
and gives the opponent a single-card deck. Population does not clear the
difficulty deque, consistent with the menu populating each list once.
Offset and size assertions retain the layout.

Seven affected accepted units matched nine functions, with the ResultList
destructor and both deleting wrappers also checked. Replaying the four
Result population/menu cleanup graphs matched 393 remote code bytes and
288 metadata bytes. See `build/semantic/result-rows-*.{log,json}`.

### File list browsing and label trimming are separate policies

`CFileList::populate` (`0x0043A150`) tests the byte at +0xB0. In Replay
browsing mode it appends subdirectories first, then files matching the
wildcard at +0x54 under the browse directory at +0x8C. It puts a byte flag
for each row into +0x18. The formatter and directory-entry method consume
those flags. Without browsing, as in Profile, the wildcard is a path sent
directly to `FindFirstFileA`. The Replay constructor (`0x0042A0A0`) sets
both directory strings to `Replay`; +0x70 is the root that
`go_parent_directory` (`0x004398B0`) will not leave.

The base constructor (`0x00439F40`) strips four trailing bytes from
displayed names (+0xAC), typically the extension. The formatter
(`0x00439910`) then uses the limit at +0xA8 to stop on the first Shift-JIS
character boundary at or beyond the limit, so it is not a glyph count or a
strict maximum. Replay sets 96; Profile sets 24. Music and Result disable
both trimming operations. These are display rules: the row still holds
the full filename used for navigation and file operations.

The replay covered seven direct units and 21 authored functions, with
393 EH code bytes and 372 metadata bytes also exact. The shared header
changed names only; callers of the out-of-line API and the object layout
are unchanged. See `build/semantic/file-list-{exact,eh}.log`.

### Replay separates the action menu from file and delete navigation

The signed byte at `CMenuReplay+0x04` selects the action menu, replay
browser, or deletion workflow. The constructor (`0x00446DE0`) binds design
IDs 100–102 to the three action rows. The action handler (`0x00446590`)
enters browsing or deletion only if the list is not empty. The per-frame
dispatcher (`0x00446C90`) selects the visible guide with the same byte, and
render selects the action cursor or the file cursor.

Deletion has its own signed byte at +0x05: select a file, confirm, then
dismiss the result. `0x00446A60` refreshes the list only on successful
deletion, but shows a result on either outcome. When the user descends
into a directory, both the browse and delete paths push the selected row
onto the list at +0x274. Going up restores that row; backing out at the
root returns to action selection. The mode and delete handlers now use
`HoldCounters` directly rather than treating its horizontal counter as
the start of an array.

Six affected accepted units matched eight functions. The deleting wrapper
and list sentinel matched separately, and both lifetime EH graphs matched
202 code bytes and 152 metadata bytes. See `build/semantic/replay-menu-*.log`.

### Shared message responses distinguish cancellation from the second choice

The two-choice prompt (`Menu::update_profile_message`, `0x0043F6E0`)
returns 0 while open, 2 when cancelled, and 3 or 4 when the first or second
row is confirmed. The result notice (`0x0043F870`) returns 0 while open,
1 on confirm, and 2 on cancel. The choice labels are deliberately positional:
Network can assign the two rows to player/spectator, and the deck editor
goes back to editing on cancel but exits on the second choice.

The raw target's direct-call sites and the implemented consumers agree.
`Menu::MessageResponse` now names the return codes without changing the
two functions' integer return or their callers' dispatch order. Twelve
affected units matched all 18 authored functions. Five cleanup graphs
mapped exactly. Battle menu update's 49-byte remote code also matched;
its target handler at `0x006BB9C6` uses the table for the other cleanup
actions at `0x006BB9F0` and `0x006BB9FB`, not the two adjacent delete
funclets. The probe's table and all EH relocations are unchanged from
HEAD; the actual target table is not part of the probe's exact credit.
See `build/semantic/menu-message-{exact,eh}.log`.

### The battle pause menu publishes the battle's exit result

The pause constructor (`0x00440B50`) takes the actual battle manager and
stores it at +0x74. Update (`0x004407E0`) reads and writes the manager's
`scene_result` at +0x84, the same result the normal and Story dispatchers
return while UI selection is active. The Select and Title prompt literals
corroborate values 1 and 2. The menu's own byte at +0x04 is a separate
state: choose an action, ask whether to save before the chosen exit, or
wait for acknowledgement of the save result. The constructor omits some
actions by mode; the menu does not renumber them.

`GameConfig+0x71` is the saved automatic replay-save switch, not a
continue flag. Config option 4 toggles it (`0x004411B0`); Pause, Continue
and End test it before choosing between prompting and calling
`0x0043BAF0`. That helper writes a named replay only in recording mode.
The config loader and writer retain the byte at its original position.
Using the true `CBattleManagerBase` and `GameConfig` fields removes both
pause overlays without changing layout, calling conventions or emission.

Ten affected units matched 23 authored functions, including the pause
switch payload. The config constructor's cleanup and six other EH
graphs also matched; the Battle update's probe graph remains unchanged.
See `build/semantic/battle-menu-*exact.log` and
`build/semantic/battle-menu-{eh.log,config-ctor-eh.json}`.

### The shared pause and end helper saves the recording

`save_recorded_replay` (`0x0043BAF0`) checks the session option at
`0x006FBD44` and exits unless it is recording. It passes the two network
profile names (inline strings at +0x04 and +0x24) or the local slot names
(`PlayerSlotRecord+0xB4`) to `ReplayStorage::build_filename`
(`0x0042A560`), then calls `save` (`0x00428D90`) on the same recording
object at `0x006FBDD0`. There is no network-state refresh.

The six target call sites are in Battle pause, Continue construction and
update, and End update. They share a declaration now, and all compiled
edges resolve to the same symbol. Four affected units matched ten authored
functions. Continue's two cleanup graphs replayed exactly; Battle's
physical cleanup code matched and its probe table remained unchanged.
See `build/semantic/save-recorded-replay-{exact,eh}.log`.

### The player slot keeps a filename and a display name

The successful profile loader (`0x00431AC0`) assigns the supplied filename
to +0x98. Save (`0x004317A0`) accepts a replacement or reuses that name;
reload (`0x00431DA0`) copies it before calling the loader. Both the config
menu close and scene shutdown save the filename with its extension. The
actual files are under `profile/`; the slot keeps the name relative to it.

The normalizer (`0x00431690`) copies the filename to +0xB4, strips the
four-byte extension, then trims to the first Shift-JIS boundary at or
beyond 16 bytes. +0xB4 is the displayed player name, not a path: the
name-text texture and battle HUD read it, and the network UI and local
replay filename builder use it as the player's label. Both string offsets
and their construction order are unchanged. Reload still copies the
filename before passing its buffer back into the loader.

Twelve affected units matched 16 functions, including the loader's
728/728 bytes. Five cleanup graphs also matched, including load, save, and
reload. See `build/semantic/profile-names-{exact,eh}.log`.

### The player slot owns the name texture used by its sprite

`PlayerSlotRecord::set_name_color` (`0x00431440`) releases the previous
texture at +0x00, renders the display name with a white-to-RGB font
gradient, and binds the new handle to the sprite at +0x04. These are not
portrait resources. The Profile UI, Select constructors, and battle HUD
use the same name sprite. Local slot cleanup (`0x00431390`) releases and
clears the texture handle; the embedded sprite layout is unchanged.

The provider name, callers, and EH relocation now describe the name
texture operation. Fourteen affected authored units matched 25 functions.
The separately selected design lifetime unit and the applicable cleanup
graphs, including the Select constructor's, also matched. See
`build/semantic/profile-name-sprite-*.{log,json}`.

### GameConfig saves the two selected profile filenames

`GameConfig+0x00/+0x1c` are the first and second local player's profile
filenames. Config close (`0x0043CDD0`) copies the names from the two
player slots into those strings; scene shutdown does the same. The
loader (`0x00427800`) reads them from `config.dat` in slot order.
Startup (`0x0043BA10`) tries each saved filename before falling back to
`Profile1P.dat` or `Profile2P.dat`. These values are relative to the
profile directory, not display names.

The pair and array views remain a VC8 anonymous union: the constructor
initializes both views, and both sets of cleanup actions remain. The
serializer is now `GameConfig::save_config` (`0x00427390`). Six directly
affected units matched, including both incoming tail calls, with the
constructor, loader and writer EH also matching. See
`build/semantic/config-filenames-*`.

### Config separates setting rows, value selection, and live fullscreen mode

The Config menu uses a vertical setting cursor for Difficulty, BGM volume,
sound volume, Display, Replay Save, and Exit. A separate horizontal cursor
selects the current value: four difficulty choices, 21 volume steps of
five percent, or either side of a toggle. Design objects 300 and 400 are
volume meter anchors; 500 and 501 are the fullscreen and windowed labels.
The paired volume sprites share the meter texture.

The display setting is the saved byte at `GameConfig+0x70`. Update
(`0x004411B0`) asks the window procedure to toggle via
`WM_SYSKEYDOWN/VK_RETURN`, then resynchronizes the byte from the actual
D3D `windowed` setting before drawing the labels. This matters if a
device reset fails and the backend restores the previous mode. Startup
(`0x0043E2E0`) applies the saved choice; shutdown (`0x0043D670`) records
the current choice before restoring windowed mode. No behavior was
assigned to the other serialized bytes at +0x5c–+0x60.

Nine affected units matched 15 functions. The Config menu lifetime,
startup, and configuration persistence cleanup regions also matched.
See `build/semantic/config-display-{exact,eh}.log`.

### Sakuya has continuous and alternating time-stop counters

Sakuya's action update (`0x004CADB0`) checks two signed words before the
hit-stop guard. The counter at +0x7A6 requests one tick of time stop on
even iterations. The counter at +0x7A4 requests two ticks every iteration,
refreshes both invulnerability timers, and manages the opponent's color
override. Actions 601 and 604 respectively start the two counters at
300; story actions 730 and 740 start the continuous one at 60. Battle
initialization (`0x004DE030`) and the common spell flash clear both.
Cancellation can clear a counter and still reach its final decrement in
the same update; the signed words and that ordering remain.

The complete 76,336-byte action envelope and all 14 round initializers
in the shared unit matched. The separate dispatcher audit pairs all 106
owners and now uses the emitted `Sakuya::update_slot_28` symbol in the
unit recipe. See `build/semantic/sakuya-time-stop-*`.

### Alice's summoned orbit dolls respond to two distinct commands

Alice's fighter update (`0x004E9F50`) advances the signed phase at +0x7AC
and wraps at 360. The doll object update (`0x004FCAB0`) scales that phase
and adds the doll's spawn slot to position orbiting dolls and select their
draw layer. The first short at +0x7A4 counts orbiting dolls: action 568
increments it up to three and passes the count in the new doll's spawn
parameters.

Actions 565 and 566 set the byte at +0x7D0 on entry (`0x004F9850`).
For 565, only the doll whose spawn slot matches the current count takes
action 831 and clears the request. For 566, each eligible orbit doll can
take action 834 while the request is set; the fighter clears it at
sequence 0/time 1. Spell entries also set the byte, but no doll-command
reader was found for those actions. Both the orbit phase and the command
byte reset at battle initialization.

Five affected units matched 18 functions, including the complete
44,072-byte fighter and 63,248-byte object envelopes. The diagnostic owner
pairs are 104/104 and 40/40; the object diagnostic maps the primary switch,
while the strict replay compares its auxiliary tables too. See
`build/semantic/alice-orbits-*`.

### Alice's placed dolls register positions for a chain projectile

Deployable doll 805 registers a slot when it enters sequence 5
(`0x004FE763`). The current count at `Alice+0x7A6` becomes its index at
`AliceObject+0x388`; it increments the count and stores its position into
the owner's X/Y tables at +0x7B0/+0x7C0. While placed, it keeps those
coordinates current. Commands 560 and 609 remove it from the count and move
it into object actions 825 and 859 respectively.

The chain projectile (827) aims at the newest registered slot, snaps to it
on arrival, marks it consumed in the byte table at +0x7D1, and decrements
the count. It then aims at the previous slot or, after the last one, at the
opponent. The doll's own update acknowledges and clears the consumed byte
without decrementing the count a second time. This is independent of
the orbiting doll count at +0x7A4.

The input policy, CPU policy, both action-entry methods, both full update
envelopes, and the shared round initializers matched in seven focused
units. See `build/semantic/alice-placed-*`.

### Marisa's orbiters have a lifetime, an attack window, and a shared angle

Marisa's action 615 starts a 600-tick lifetime at +0x7A6 and spawns six
instances of object 865 on `0x004A3710`'s summon path. The input policy
substitutes orbiter commands for the ordinary moves while that lifetime is
positive. The object update (`0x004BBE00`) disperses the orbiters when it
expires or a fighter is defeated.

The attack window at +0x7A8 is separate. Actions 420–422 set 40 ticks and
arm a shot request; every fifth tick while armed, the fighter publishes an
orbiter index in the command word at +0x7A4. The selected object fires and
returns the command to the armed state. Actions 430–432 set 60 ticks and
request beams from the orbiters instead. The object uses the fighter's
angle at +0x7AC when positioning itself and its beam. +0x7B0 is the step
subtracted from that angle, adjusted by mode. Keep the observed shot-mode
comparison with 3 even though it stores 12.

Six affected units matched 19 functions, including the full 67,936-byte
fighter and 49,744-byte object envelopes. The fighter's separate
dispatcher diagnostic pairs all 125 owners. See
`build/semantic/marisa-orbit-*`.

### Youmu's phantom receives commands and copies a delayed pose

Youmu's fighter action entry (`0x0053A1D0`) requests one phantom (object
899) after each battle reset. Fighter update writes a signed command
at +0x7E6. The phantom's idle sequence consumes commands 1–6 for bursts
and dashes; command 10 sends it toward the center for story action 740.
The accompanying byte at +0x7E5 is a status write shared by both objects.
The reviewed fighter and object code writes it but does not read it.

A hit in the phantom's alternate dash (sequence 8) sets +0x7E8 to 180.
While the countdown is nonzero, the idle phantom follows the opponent
instead of Youmu. The separate timer at +0x7EA covers the mimic behavior
started by actions 602 and 605. It keeps the phantom in sequence 7,
applying the owner's ten-frame-old record. +0x7EC suppresses card gain
while that timer is active for the 602 version. The timer checks and
copies remain in their original update order. The [pose record audit](#youmus-delayed-poses-can-reload-the-phantoms-remaining-hits)
explains which snapshots restart the phantom's hits.

Five affected units matched 18 functions, including both action roots
and both entry handlers. The separate owner diagnostics pair 98/98 for
the fighter update and 30/30 each for the phantom update and object
entry. See `build/semantic/youmu-phantom-*`.

### Youmu's story slash splits nearby ring shots

During story action 740, Youmu's phantom spawns ring shots and aimed
slashes on separate timers. Both use object 930, but their sequence
selectors differ. The slash charges for 60 ticks and starts its active
sequence. For the first ten ticks of that sequence it publishes its
current X, Y and angle at `Youmu+0x7F0/+0x7F4/+0x7F8` and sets the byte
at +0x7FC. Those fields describe the live slash line, not the phantom or
afterimage record.

On nonzero difficulty, a ring shot reads the line while the byte is set.
It projects its displacement onto the slash axis and subtracts the
squared projection from the squared distance. Within 50 pixels of the
line, it bursts into 3, 5 or 7 fragment shots. The producer clears the
byte when the line expires or its owner is defeated. The fighter's battle
initializer clears the whole pose.

All three affected units matched, including the 26,576-byte object update
and 5,492-byte object entry switch envelopes. Both owner diagnostics
pair 30/30. See `build/semantic/youmu-slash-*`.

### Reimu's story shots cross the inner boundary before the outer one

Story action 730 spawns object 902 at a common center, with sequence 0
for the inner rectangle and sequence 1 for the larger one on Hard and
Lunatic. The two objects write their four edges into interleaved scalar
fields at `Reimu+0x7A8..0x7C7`. The shot uses sequence 2. When it crosses
an edge in the direction of travel, it flips that velocity component,
moves to the opposite edge, and emits sequence-3 flashes at both
positions. The outer check requires that the shot has already crossed
the inner rectangle; the four edge checks retain their original order.

Six affected units matched 19 functions, including the full
82,924-byte fighter and 47,008-byte object envelopes. Pairing the edges
as arrays preserved offsets but changed the object root's code beginning
at `0x0049655F`; the named scalar fields restore equality. Removing the
constant branch scaffolding from story actions 730/760 changed the fighter
root from `0x004791F3`, so this batch keeps that source shape. See
`build/semantic/reimu-boundary-*`.

### Reimu's seven-orb spell charges before it releases

Spell entry 619 spawns seven orbiting objects (869) indexed from 0 to 6.
The fighter starts the window at `Reimu+0x7C8` with 900 ticks and clears
the charge count at +0x7CA. While the window is active, a collision
result of 1 or 7 adds one charge only if the short at +0x7CC is clear.
The same update locks out a second charge. Action initialization clears
the lock for eligible attacks and presets it for attacks that must not
add a charge.

Each orb flashes once when the charge count passes its slot. With seven
charges, the fighter takes release action 669 when its current action is
at most 10; the charge phase does not use the orb's flash as the trigger.
The release and timeout paths retire the orbiting objects differently.
The signed countdown still decrements after the in-update defeat clear,
so it can finish that update at -1.

Six affected units matched 19 functions, including the full fighter
and object envelopes. See `build/semantic/reimu-orb-exact.log`.

### Reimu's knockdown effect follows the tumble and waits onstage

Fighter action initialization at `0x00491C40` and the fighter update
set the short at +0x7A4 before spawning object 951. At `0x004A144B`,
the object sets the same latch each time it updates. It copies Reimu's
X and alpha, but follows her Y only during sequences 0 and 3. Between
those phases it uses the stage height, pausing on frame 4 of sequence 1
until the fighter reaches the matching get-up frame.

A new knockdown or air recovery can retire the previous effect at the
start of the fighter sequence. Retirement also occurs when certain
get-up actions reach sequence 2. These paths clear the latch; the generic
animation-end path only decrements the object's activity. The field
remains a short latch, not an object pointer or an exact liveness query.

The round reset, fighter update and entry, and both object roots passed:
18 functions across five units. See `build/semantic/reimu-knockdown-exact.log`.

The follow-up at `Reimu::update_slot_28` (`0x00478FA0`) removed the
compile-time branch copies from actions 71–78 and 197–199. The wall test
still runs before landing in 74 and after it in 75. The forward and
backward get-up hops keep their respective launches at +12.5 and -12.5;
the stationary get-up has no launch. The complete 82,924-byte fighter
envelope matched in `build/semantic/reimu-clean-actions.log`.

### Tenshi's aimed release is consumed, but the group release is shared

Tenshi's skill action 525 creates four object-816 orbiters 90 degrees
apart. At `0x0064325E` the fighter adds to the held-orbiter count
(+0x834); the signed window at +0x82E lets the input policy select
a release instead of a new summon. Fighter actions 526 and 527 write
1 and 2 respectively to the command at +0x830.

At `0x0064E75E`, the first attached orbiter receiving command 1 clears
it and launches toward the opponent, clamping the angle. Command 2
stays set so all eligible orbiters can see it: they detach into orbits
whose centers move horizontally. Either release subtracts one from the
count. Timeout breaks the remaining attached orbiters and clears the
count; the count is not a general registry of live objects.

Six affected units matched 19 functions, including Tenshi's full
48,968-byte fighter and 41,984-byte object update envelopes. See
`build/semantic/tenshi-orbiter-*`.

### Tenshi's stage objects switch who supplies the segment heights

Objects 960 and 961 update eight 160-pixel strips of the collision
surface. When the flag at +0x82C is clear, the strips fall and publish
their current heights in the fighter's array at +0x7A4. Actions 720 and
740 set the flag before spawning their segments and write destinations
to the same array; the objects then move toward those targets. The
finale's object 962 applies the height directly rather than chasing it.

The float at +0x828 is the backdrop shift, not part of the collision
surface. Action 740 passes it to the background with a positive sign;
action 750 passes the negative value as the surface descends. The
auxiliary sprite reads the negative value separately.

The round reset, fighter root, and both object roots matched all 17
functions in four units. See `build/semantic/tenshi-terrain-*`.

### Tenshi's pillar rain and finale use separate fighter state

For story cards 8–11, `0x00649689` tests +0x83C against the spawn period
for the selected difficulty. The control path increments this tick
only if it does not return early to start action 731. The falling
object 920 (sequence 9) emits a pillar on landing and passes +0x824
as its slot. The child converts the float to a slot index; the producer
cycles through 0–11, resetting after sending 11.

During the finale transition, the defeated fighter starts object 997
and sets the short at +0x840 to 1. The object changes it to 2 on
landing at `0x0065696F`. Action 99 waits for that signal before counting
toward the spawn of the finale terrain. The short is a state, not the
delay itself.

Five affected units matched all 18 functions, including the story
control dispatcher and the full fighter and object roots. See
`build/semantic/tenshi-story-*`.

### Iku's reveal, melee ward, and story storm have separate clocks

Character events 138 and 139 set the backdrop Y to 300. Event 134
starts action 781 and seeds the reveal tint at 32; the fighter
increments it to 255 and screen-space object 995 copies its low byte
into green and blue. Event 135 selects the sequence that restores the
backdrop to zero. This offset goes to the background renderer, not the
stage height. The shared +0x78C cue makes the screen-space effects fade
during restoration; it is not the tint.

At `0x0062CA29`, card 207's action sets a 900-tick melee ward. Selected
movement branches refresh melee invulnerability while the count is
positive. Aura 857 follows Iku and starts fading when the count expires.
The original health comparisons remain asymmetric: own HP at or below
zero, opponent HP strictly below zero.

For story cards 12–15, the main storm tick at +0x7A4 schedules a ring
and a separate burst. The latter begins with next shot 1 and age 0,
emits every four ticks, and stops after the post-emission shot count
exceeds its difficulty limit. The extra shot implied by the strict
comparison is retained.

Eight affected units matched all 21 functions, including the full
60,194-byte fighter and 34,524-byte object envelopes. See
`build/semantic/iku-state-*`.

### The two shared story-effect cues are independent

The extended fighter reset at `0x00477809` clears the pair with one
DWORD store. The first short (+0x78C) marks a phase boundary: the
traveling scene effect sets it on landing in Reimu, Sakuya, Alice, Youmu,
and Komachi; Iku sets it to start the reveal-effect fade, while Tenshi
sets it when the camera pan stops. The second short (+0x78E) is the cue
the traveling effects check before resuming their departure animation.
Tenshi's event 139 also writes that short at `0x00659992`; a complete
script path from that event to a departing effect has not been traced.

The pair still uses one reset store and two independent signed member
accesses. Sakuya's object uses the same typed members instead of
reinterpreting the owner's bytes. Ten affected units replayed exact,
including the reset and the full switch envelopes of all changed roots.
See `build/semantic/story-cues-*`.

### Sakuya's object roots use the actual fighter and motion members

The alternating and continuous stop screen effects read different
fighter counters. The story knife volley (920) remains still while the
continuous counter is active and sets its release heading at 30 ticks.
The ring (930) advances its held sequence at 60, enables collision at
1, and does not step position until the counter reaches zero. These
checks retain their original frame and sequence gates.

The object update at `0x004E0D30` and entry at `0x004E8060` now use
ordinary inherited calls. VC8 still supplies the +4 animation-motion
receiver for `set_velocity_polar`; neither a byte offset nor a cast is
needed. The fighter root and both object roots matched their full
envelopes. See `build/semantic/sakuya-typed-objects-exact.log`.

### Komachi's burst command applies to her existing objects

Komachi's action 412 opens a ten-tick window at +0x7A8
(`0x005E7A23`). Eligible projectiles call `spawn_burst_if_ordered`
(`0x005F9350`): while the window is nonzero, the helper spawns
the hit and flash sequences of object 826 and the caller retires
the old projectile. An already drifting 826 can change its own
sequence to the hit and spawn just the flash, provided its age
is below 90. Neither reader consumes the window.

The fighter decrements the counter before the hit-stop return.
The short at +0x7A4 still has only a confirmed reset store, so it
stays unknown. Seven affected units matched all 27 functions,
including the full fighter/object roots and the relocated helper
call. See `build/semantic/komachi-burst-*`.

### Patchouli's element orbs answer different skill families

Card 205 sets +0x7A4 to 1200 ticks and spawns five object-855
orbiters. Their sequence selects one of the five action bands
500–519 through 580–599. Once armed, a matching skill triggers
that orb's shot ring. The orb spends 210 ticks recharging and
checks the shared window even during recharge; it retires when
the window ends.

The level-four linked shots use a separate two-tick redirect
signal at +0x7B0. The first qualifying collision marks that object
and signals the remaining shots, which enter their aiming sequence.
The stored pushback speed at +0x7B4 is separate again: actions 540
and 541 set it, and the fighter decays it and selects its sign
before publishing corner pushback.

Story cards 4–7 use an independent target-respawn countdown and
periodic ring cooldown. When the respawn counter reaches zero,
the controller spawns object 910 and sets the counter to -1;
the object's fade-out rearms it at 360. Cards 8–11 instead count
toward a lattice of successive rings, using the current ring index
to pick the radius. The reset-only short at +0x7AC stays unknown.

All 20 functions in seven affected units replayed exact, including
the full 55,610-byte fighter and 51,564-byte object update envelopes.
See `build/semantic/patchouli-state-*`.

### Stage selection keeps stage IDs and BGM IDs separate

The constructor at `0x004231A0` fills parallel stage ID, default BGM,
and alternate BGM lists from the three target tables at
`0x006E6208`, `0x006E6248`, and `0x006E6288`. A negative alternate
disables the music chooser; moving to another stage resets the BGM
cursor. Confirmation writes the stage and track independently.
Random selection excludes row zero and can pick an alternate track.

At `0x004205F9`, moving a row starts a ten-tick scroll. The selection
flow eases the stored starting offset toward zero; rendering reads
the current offset in rows and multiplies by 80 pixels. The stage
panel's byte alpha is independent of that scroll and the looping
character backdrop.

Twelve affected exact units replayed 19 functions. The fresh
constructor audit also matched 461 EH code and 188 EH metadata bytes.
A scoped native relink of the nine changed TUs found no unmatched
function bodies against the existing relocatable link; all three
64-byte tables matched their target bytes. See
`build/semantic/select-stage-*`.

### Character select owns cursor pairs and routes input after confirmation

Each side owns a horizontal and vertical cursor at `CSelect+0x100`.
The 16-entry table at `0x006E61C8` maps their grid cell to a character
ID, including the random cell. Confirmation at +0x7F8 is separate from
portrait visibility at +0x90. In modes using one input, confirming the
first side routes the device to the second; the flag at +0x92 instead
means retry binding a distinct second input in local versus.

The renderer uses the same typed cursor pair as update. The constructor
calls the real effect-bank virtuals: it loads the character stand and
spawns the two layer-specific effects. CSelect no longer casts its
cursor storage or effect manager to a call view.

Twelve affected units matched 19 functions, and the constructor's
461-byte EH code and 188-byte metadata matched again after the typed
effect calls. The scoped native relink found no unmatched function
bodies. Under Wine, a VS COM smoke moved both character cursors, confirmed
them, scrolled the stage list and reached battle. Screenshots and the
scene/frame trace are in `build/semantic/select-character-smoke/`.

### Story selection uses a vertical route list and a horizontal difficulty cursor

The story selector at `0x00425350` lists only characters marked
available in the score. Scene entry (`0x00424790`) restores the selected
route and difficulty independently. Moving vertically reloads the stand
preview and starts a ten-tick row scroll; moving horizontally only
changes the difficulty and its indicator. The clear badge reads the
selected difficulty bit for each route. The player-name sprite comes
from the profile slot, not from the selected route.

The selector retains the actual checked vector of scenario IDs. The
old integer-vector overlay had no users and was removed. Seventeen
selected units replayed all 22 accepted functions, including the
constructor, destructor, preview, and both cursor paths. See
`build/semantic/select-scenario-exact.log`.

### Score data separates clear badges from roster availability

The ending calls `ScoreData::record_story_clear` at `0x0042E750`.
It sets the difficulty bit for the scenario and the corresponding
overall progress bit; route 14 also sets bit 8. The scenario renderer
uses the per-route bits to draw the badge. Selection and arcade read
the aggregate flags to choose their available content. The original
replay and network exclusions remain at the writer.

The story route bytes at +0x1C govern the story selector and Result
roster. The separate +0x30 bytes govern the two late arcade opponents
and seed the random card-reward character pool; an offline story clear
sets both late-character bytes. The two vectors are derived lists.
The four persisted fields retain their order and widths.

Fourteen affected exact units matched 19 functions. Constructor EH
matched for both CSelect and CNetworkBase. The scoped native relink
also included the preceding scenario selector changes and found no
unmatched function bodies. See `build/semantic/story-score-*`.

### PAT action chains keep command gates and clash ranks distinct

The fighter and effect loaders interpret key -2 as an appended sequence
block and -1 as an action alias. An appended block points back to the
chain root through its next link, but the root's previous link is null.
Both loaders resolve deferred aliases in reverse insertion order; the
fighter loader retains its existing checked deque reads.

In fighter records, `0x00493D40` reads the signed +0x10 word as the
command-window limit. The object clash at `0x0046CA80` compares the
separate signed +0x12 ranks and also uses +0x10 in zero-rank paths.
The first word therefore keeps both roles in its name. In particular,
the asymmetric branch still uses the other object's prepared hit count.
[The input-policy audit](#fighter-frames-separate-attack-input-from-the-skill-and-card-lock)
also found a fighter-input use for the +0x12 word.

Nine affected units matched 36 functions, including both loaders and
the command, clash, and sequence consumers. The fighter's remote EH
regions and the effect loader's 112 code and 84 metadata bytes matched.
See `build/semantic/pat-gates-*`.

### PAT custom frames store a tint and three rotations, not three extra scales

The fighter and effect parsers both allocate render options only for
style 2. They read the tint in alpha, red, green, blue order, and
translate file blend selectors 0–2 into the renderer's alpha,
additive, and reverse-subtract modes. A single scale populates all
three axis slots. The following three words populate rotations:
`0x00436760` passes the two triplets to `scale_xyz_pivots` and
`rotate_xyz` respectively.

Style 0 doubles the base sprite's X and Y. Styles 0 and 1 use the
object color with alpha blending. The custom draw at `0x00435280`
sets the PAT tint and then multiplies it by the object color.
Both loaders retain the separate stores and reads in file order.

Five affected units replayed all seven exact functions. Both loaders'
remote EH checks matched again. See `build/semantic/pat-frame-*`.

### Suika's spirit drain and giant form run on separate timers

At `0x005989B3`, Suika decrements the +0x7A4 counter and drains two
spirit from the opponent with a recovery delay of 30. The completed
grab in action 604 starts the counter at 600. The +0x7A6 counter
instead halves incoming damage while the giant form is active; the
intro of action 605 refreshes it to 600, and ground movement checks
for expiry before selecting the shrink sequence.

Both timers act before the hit-stop return. If either fighter has
been defeated, the current update clears the active timer but still
applies that update's drain or damage multiplier. Five affected units
matched all 18 functions, including the fighter and object switch
envelopes. See `build/semantic/suika-counters-*`.

### Udonge's waves govern two independent effects

Object 820 refreshes the +0x7AC shroud while the opponent is within
the wave. This increments the fighter's bullet invulnerability and
lowers the opacity multiplier toward 0.5; it does not change the
sprite's geometric scale. When the shroud ends, opacity scaling
recovers toward 1.

Object 821's wave instead writes +0x7AE. While that timer is positive,
selected otherwise translucent shots gain a hit and brighten.
Story action 726 and object 911 can keep it at three ticks. Both
timers pause their countdown during time stop. The cone's +0x7B0
float is its half-angle: the fighter tests both tangent edges and
the boundary objects use their signed angles.

Four affected units matched all 17 functions, including the full
67,964-byte fighter and 43,537-byte object envelopes. The short at
+0x7A4 remains unknown. See `build/semantic/udonge-waves-*`.

### Yukari's stockpile and paired orbs are separate skills

Object 820 adds a shot credit on clash result 8, adds a second credit
at skill level four, and caps the count at 13. The release gap spends
one credit every five ticks, generating a fresh shot rather than moving
the original projectile. Retiring an interrupted release clears the
stockpile.

Object 821 uses a separate cast count. Two active casts steer toward
each other's published position. The target writes the X pair at
+0x7AC/+0x7B0 and the Y pair at +0x7B4/+0x7B8. The old update named
the latter through out-of-range X subscripts; it now uses the actual
Y array. The second orb still emits the burst when the two approach,
using the original position expressions.

Six units matched all 19 functions, including the complete fighter and
object envelopes. A native relink of the six changed TUs found no
unmatched bodies against the prior scoped link. See
`build/semantic/yukari-gap-*`.

### Yukari's story controller uses independent attack clocks

For cards 8–11, action 730 sets the ambush window. The controller
spawns gap object 920 on the difficulty-dependent period inside that
window. A separate signed countdown determines when the controller
can cast action 730 again. When a defeat clears the active window,
the original modulo test and final decrement still run that tick.

For cards 12–15, a low-health cooldown gates object 930 at the
opponent's position. Action 741 instead starts an edge barrage:
the first row is centered and later rows are mirrored in Y, 75 pixels
farther apart on each emission. The finale uses a different counter
to emit object 940 every 300 ticks during its active sequence.

The recovery-effect latch is independent of those timers. Both
remaining bytes at +0x7A8 and +0x7A9 stay unknown: the observed
writes clear them, but do not show a use. Seven affected units
replayed all 20 functions, including the controller and full action
envelopes. See `build/semantic/yukari-story-*`.

### Yuyuko emits spiral waves only during the story hover barrage

Action 730 moves Yuyuko into the center hover (731). The controller
at `0x0056C170` decrements the signed timer at +0x7A4 only in the
barrage sequence. At nonpositive multiples of 30, it spawns 12
emitters at 30-degree intervals from one randomized center and
radius, then increments +0x7AC once per wave. On the next eligible
tick after the difficulty's wave limit, it clears the count and sets
a 180-tick wait. From the round-reset value of zero, the first wave
is at -30, not zero.

Object 920 tightens its orbit around that center and emits shots.
Object 922 is the separate aura tied to Yuyuko's hover. The adjacent
+0x7A8 decrement has no established reader, and +0x7B0 is only known
from reset; both stay unnamed by purpose.

Six affected units replayed all 19 functions, including the complete
fighter and object switches. See `build/semantic/yuyuko-story-fields-target.txt`
and `build/semantic/yuyuko-spiral-*`.

### CPU policies write through the fighter's typed buttons

The CPU roots at `0x005F1F80` (eleven roster classes), `0x0048D390`
(Reimu), `0x004B4070` (Marisa), `0x004F4B80` (Alice), and
`0x006126E0` (Aya) wrote A, B and C at +0x6BC/+0x6C0/+0x6C4 through
raw offset macros. Those DWORDs are the existing `Character` button
members used by input dispatch. The roots now write those members
directly. Each branch still sets the button and axes in its original
order. Alice's later input branches still continue at policy dispatch
rather than breaking as the other roots do.

All five roots matched their complete code and switches. A scoped
native relink also covered the Yukari story and Yuyuko hover changes;
all 6,796 mapped bodies matched the previous build after normalization.
See `build/semantic/cpu-typed-input-*`.

### CPU input plans are not fighter action IDs

All five CPU roots sign-extend the selector at `CharacterEx+0x766`
before dispatch. With no plan selected, the roots choose one from
distance, current action, and random gates. The chosen plan sets
axes, buttons, or command flags; the fighter's action dispatcher
then consumes those inputs. A plan can remain selected for several
ticks without becoming a fighter action itself.

Plans 1 and 2 use absolute X directions; plan 5 also uses absolute
right, unlike the facing-relative jump in plan 3. Plans 11–18 issue
the eight directional flight inputs. Marisa's 101/102 arms substitute
B/C for the A in plan 100; the handlers are observed, but no producer
for those two values is known. The enum leaves the signed storage and
all transitions unchanged. Five complete roots replayed exact; see
`build/semantic/cpu-plan-*`.

The member is now `cpu_input_plan`, still a signed short at +0x766.
The sparse battle reset and the story entry/controller writers clear
it to `CPU_PLAN_UNSELECTED`; they do not assign a story-specific
value. All 37 units with a direct reader or writer matched, including
the complete affected action switches. See
`build/semantic/cpu-plan-member-*`.

### Background fades, tile resources, and RGB adjustments are separate

The request dispatcher at `0x00467380` starts the first background
opaque. When replacing it, a nonzero delta starts the new background
fading in, and all existing backgrounds start fading out by 0.01 per
tick. At `0x00466F40`, the multi-background update sends transparent
entries to the deletion worker. The lone-background fast path still
steps and updates its entry without testing for retirement.

The vectors at +0x04/+0x14 own the 30 numbered base tiles. The vectors
at +0x24/+0x34 hold stage-specific details: BG02 draws these in the back
pass, BG04 in the front, and BG16 in middle and front. Both groups use
the normalized fade alpha at +0x4C. The three floats at +0x50/+0x54/+0x58
are RGB adjustments forwarded to `CSpriteEx::render_rgb`, not a
3-D position. The draw offsets at +0x44/+0x48 remain separate.

Seventeen affected units matched all 55 functions. The setter and
dispatcher now check their full 424- and 1,064-byte switch envelopes.
The dispatcher matched 214 cleanup/handler and 172 metadata bytes;
the three detail constructors matched their cleanup and unwind regions.
A native relink with the same fighter objects on both sides found no
unmatched background-batch bodies. The older comparison image had
a Reimu object predating the knockdown simplification. See
`build/semantic/background-fade-*`.

### Stage requests carry fade deltas; weather supplies RGB targets

The stage publisher at `0x00467850` writes the stage ID immediately.
It forms the new background's per-tick alpha delta as the reciprocal
of a nonzero duration, or zero. With queuing enabled, a nonempty
renderer list, and a positive duration, it sends the eight-byte
stage ID/delta record to the render worker. Other requests call the
same dispatcher directly.

Weather emission at `0x00660B30` writes RGB targets at
`EventEffectStateData+0xDC/+0xE0/+0xE4`. The battle object manager
moves its own RGB adjustment toward these targets by 0.01 on each
channel, clamping to the target. It then supplies that adjustment to
each background separately from its fade alpha and draw offsets.
The call with `WEATHER_NONE` during the battle overlay clears the
targets; it does not immediately zero the smoothed values.

Eight affected units matched 20 functions, including both jump
tables in the 12,348-byte weather emission envelope. The three
compiler-owned request-list routines also matched. Event resource
initialization matched 101 cleanup/handler and 76 metadata bytes.
See `build/semantic/background-weather-*`.

### The battle overlay samples two fighter textures on a screen quad

A fighter publishes a texture handle to both slots when neither
fighter has an active texture-state duration. During an active
effect it updates just its player slot. The back-layer tail binds
the two handles separately, copying the other handle into a zero
slot before drawing.

Each vertex stores screen XYZ/RHW, diffuse ARGB, and two UV pairs,
matching FVF 0x244. The second pair reverses U across the quad.
Both pairs drift by 0.005 per tick on each axis. Presentation
requests a transparency change of -10 while either fighter's
texture-state duration is nonzero. The draw alpha is three quarters
of the inverse transparency, rounded down; 255 skips the draw.

Five affected units matched all 14 functions. See
`build/semantic/battle-overlay-*`.

### Fighters own spell background handles and a signed overlay timer

The loader at `0x00463070` appends handles from
`back/spell%03d.bmp` to `Character+0x68C` until the first missing
texture, up to ten. The publisher at `0x0045F560` reads the same
deque through the checked index helper at `0x0042D1B0`. It copies
the handle to the battle overlay, not ownership of the resource.
The destructor at `0x00462CE0` releases the handles and clears the
deque. The shared checked helper supports keeping the existing
unsigned DWORD element type.

The signed index at +0x6A2 is separate from the signed timer at
+0x6A0. Positive timers decrement only when fighter timers run.
A story request of -1 stays active instead of counting down.
The round reset clears the timer.

Eight affected units matched 13 functions. The character destructor
matched 191 cleanup/handler bytes and 140 metadata bytes. A scoped
native relink also covered the stage request, weather RGB, and
overlay quad changes; all 6,796 function bodies matched after
normalization. The original and rebuilt Wine runs of Komachi vs.
Alice each logged 6,121 frames, with all 318,292 compared values
equal. The replay included Komachi's spell action 605. See
`build/semantic/spell-overlay-*`.

### Loaded sound handles are separate from prepared wave buffers

The wave service's +0x64 table owns the buffers allocated by
`load_wave`. Handle gain, dispatch, and release all look up that
table. The dispatch receiver at `0x00401D50` is the wave service,
not a separate volume service. It stops a playing buffer if needed,
rewinds it, and starts a non-looping play.

The arrays at +0xC8 and +0x248 are instead prepared from silence
when the service starts. Master gain updates both arrays, and
shutdown releases their DirectSound interfaces. The DWORDs at
+0x448/+0x44C are observed being cleared at init; no confirmed
reader makes them playback cursors.

Eight focused units matched 15 functions, including the linked
global lifetime and both handle-management paths. See
`build/semantic/wave-service-storage-*`.

### Scene BGM fades distinguish milliseconds from target gain

At `0x0043B140`, the second integer is a delay in milliseconds, not
a target volume. The wrapper passes both times to `0x00403940`,
whose stream transition always targets silence. It clears the
scene's handle immediately; the worker handles retirement.
`set_bgm_volume` at `0x0043B170` passes a zero delay, converts its
percentage to a gain, and does not request retirement.

The timed stream transition at `0x00402B70` starts at
`timeGetTime() + delay_ms`. The nonpositive-duration branch sets
gain directly without scheduling a fade or updating the retirement
flag. Crossfade requests `duration_ms / 2` of delay on the outgoing
stream and a separate 1,000 ms delay on the incoming stream.

The title and selection callers now use the common declarations.
Six focused units matched 15 functions, including the private
stream transition and both title switches. The title update also
matched 93 cleanup/handler and 84 metadata bytes. See
`build/semantic/bgm-scene-*`.

### The audio scheduler paces registered event listeners

The constructor at `0x00418F00` sets the base wait to 16 ms. The
callback at `0x00419100` tracks scheduled waits in one-second
windows. It adds a fractional millisecond correction each tick and
adds a whole millisecond to the wait when the fraction reaches 1.
The repeated drift expressions keep the target's x87 evaluation
and rounding. The +0x28 adjustment, when nonzero, changes one wait
and skips the next correction update; no nonzero writer was found.

The listener list owns auto-reset event handles. The scheduler
signals them after each wait, including the application control
worker's event. Removal signals and closes one event; teardown
joins the scheduler thread before draining the list.

Both focused units matched all six routines, including the
constructor's 98 cleanup and metadata bytes. The separate checked
list erase matched its 96-byte body. A scoped native relink also
covered the previous wave and BGM batches, with all 6,796 bodies
matching after normalization. See
`build/semantic/audio-scheduler-*`.

### The graphics wake event retries a pending presentation

In the default non-vsync path, the control worker at `0x004081E0`
renders a frame, sets the byte at `RenderModeManager+0x2A`, and
tries to present. If it cannot present, it signals the graphics
worker's wake event at `ApplicationState+0x60`. That worker tries
at most 16 times per wake. A successful swap clears the pending
byte. Shutdown also signals this event before joining the worker.
It is not an audio scheduler listener or a device-reset flag.

The startup byte at option +0x25 both selects the vsync presentation
interval and moves scene rendering to the graphics worker. The
default WinMain sets it false. The separate +0x26 byte gates the
FPS counters in the window title. Back-buffer dimensions at
+0x08/+0x0C apply only if both are positive; otherwise graphics
initialization measures the client area.

All 14 affected units matched 31 functions. The workers matched
their typed catch and cleanup regions (139 control, 126 graphics
bytes). The scoped native relink found no unmatched bodies, and
Wine's default-mode replay reached and rendered battle. All 656
captured frames matched the original trace's common frames. The
vsync branch was compared statically, not exercised in that run.
See `build/semantic/application-present-*`.

### The application publishes the active scene before retiring the outgoing one

At `ApplicationState+0x7C`, both workers use the active scene, not
the previous one. Bootstrap creates the first pending scene at +0x80;
later requests use the creation callback at `0x00408840`. The
control worker waits for the fade midpoint when a fade is present.
Even at the midpoint, the commit at `0x00408080` returns until a
pending pointer is available.

Commit swaps the pointers under the scene lock. After unlocking, it
notifies the outgoing scene of the requested ID, queues that scene
for deletion, and signals the disposal event at +0x90. The incoming
scene then receives the previous active ID before the active ID is
updated. The disposal worker at `0x00408870` deletes queued scenes
and removes their list entries. Shutdown joins the workers and
deletes any still-owned active or pending scene itself.

Ten affected units matched all 19 functions, including the control
and graphics workers' typed catch regions. A scoped native relink
had zero unmatched bodies after normalization. See
`build/semantic/application-scene-owner-*`.

### The scene fade holds at full coverage until the scene can commit

`CFade+0x08` counts update ticks, not elapsed milliseconds. The
pending-scene path covers the screen until tick 60. A new transition
during the reveal reflects the tick around the midpoint before
advancing, so it does not restart from zero coverage. At tick 60
the fade waits for the pending pointer. After the commit it reveals
the new scene through tick 120, then clears its clock and tint.

The tint at +0x04 supplies RGB; rendering ORs it with the alpha
computed from the clock. Opening can set a white tint. Both units
matched all 12 functions, and the scoped native relink had no
unmatched bodies. In Wine, the original-to-rebuilt replay comparison
matched all 663 captured battle frames. The rebuilt fade trace also
showed five active scene publications at tick 60, followed by the
reveal and reset. See `build/semantic/scene-fade-*`.

### The opening and ending timelines advance on a smoothed millisecond clock

`SceneRenderCluster::advance_timeline` at `0x00451400` starts the
timeline's own BGM and records `timeGetTime()`. Subsequent updates
average elapsed clock time with the previous timeline value plus
16 ms, truncating the result. Interpolations and picture frame
selection use this timeline value, not the application fade tick.

The loader at `0x004540F0` keeps an anchor beat and its accumulated
milliseconds across tempo changes. It converts script coordinates
to absolute timeline timestamps using the current tempo, while
frame intervals are taken directly. The `End` command sets the
timeline's finish time.

Both callers now name the shared update directly. Four units
matched all eight functions, including the full 848-byte update
and 1,676-byte loader envelopes. The loader's entry-construction
proof and both the loader and Ending update EH comparisons passed.
The native link preserved the Opening and Ending call edges to the
shared method and had no unmatched bodies after normalization.
See `build/semantic/scene-timeline-clock-*`.

### Timeline interpolation keeps the displayed value separate from its base

The byte and float helpers at `0x004501B0` and `0x00450290` read the
base value while a segment is in progress and write only the displayed
value. On completion, or for a zero-length segment, they commit the
endpoint to both fields. The renderer at `0x00450EA0` consumes the
displayed transform and ARGB values, not the base.

The byte helper uses the full signed DWORD target in its easing
expression; at completion it reads only the low byte. The loader
still stores the original DWORD. Picture frame selection divides
the smoothed timeline clock by the frame interval, then wraps the
frame number by the sprite count on draw.

Five direct units matched all six functions. The update and loader
envelopes, loader cleanup/EH, and owned list entry construction all
matched. See `build/semantic/timeline-interpolation-*`.

### The scene render cluster owns pictures, script, and timeline events

The list at `SceneRenderCluster+0x58` owns pictures in draw order.
The map at +0x4C borrows their addresses for script ID lookup; it
does not own another set of pictures. The multiset at +0x64 owns
pending interpolation and notify entries. The CScript at +0x18
owns the parsed commands and registered factories.

Opening and Ending call the same explicit cleanup at `0x00452E60`
before member destruction. It clears pending events, destroys the
picture list (releasing texture handles), then clears the index
and script. The renderer at `0x00450FC0` and command registration at
`0x00453BC0` also use the cluster itself. The unused partial
receiver declarations are gone, and the symbol ledgers name the
actual owner.

Nine affected units matched 27 functions. The loader payload and
list entry construction matched, and the five loader/destructor
cleanup and unwind regions matched. The native relink had no
unmatched bodies after normalization and preserved both scene
classes' render, registration, and cleanup call edges. See
`build/semantic/timeline-content-*`.

### Timeline pictures select address modes and pivots independently

In the `pic` payload, the address selector maps 0–3 to wrap both
axes, clamp U, clamp V, or clamp both. The picture stores the two
D3D address values separately. Its renderer passes them to
`SetSamplerState` for sampler 0, and the cluster restores wrap
on both axes after drawing the list.

The next selector uses top-left, center, bottom-left, top-right,
or bottom-right pivots. Top-left calls the ordinary texture
wrapper, which supplies zero pivot coordinates; the other cases
pass explicit pixel pivots. The last argument is the blend mode
and is passed through unchanged.

Three affected units matched all three functions. Both picture
switches stayed exact inside the complete loader envelope; its
entry construction and EH matched too. See
`build/semantic/timeline-picture-*`.

### Scripted system effects select one of three display profiles

The battle scenario's `Object` command passes a display selector
to the spawn routine at `0x00458340`, which publishes it at +0x13C
before reset. Selectors 0 and 2 stay still and change alpha in steps
of three; profile 2 holds longer before fading out. Selector 1
drifts right and uses faster fade-in and fade-out steps. The timer
at +0x140 is zero during fade-in and continues through fade-out.
Once a profile finishes fading, it decrements the existing active
count; the manager's prune path owns reclamation.

The byte at +0x11B is the existing typed `color_alpha` member.
Using it directly matches the reset and update bodies. Combining
the reset's three identical arms instead emitted a single memory
compare at `0x00660B00`; the separate arms reproduce the original
dispatch. Four focused units matched seven functions, including
spawn, pool allocation, and pruning. See
`build/semantic/system-effect-display-*`.

### Continue borrows the story manager; End accepts the common battle manager

Only the story defeat path creates Continue. It reads the story
continue count and flag and calls `continue_battle` after the fade.
The End menu also comes from ordinary battles and arcade. It reads
and writes only the common `CBattleManagerBase::scene_result`;
the ending scene passes no owner and End returns to the title
through the scene selector instead. Both menus borrow their manager;
neither destructor deletes it. The constructors and members now
express those separate pointer contracts.

Both menus name the replay prompt, choice, and notice as separate
states. Continue then offers another attempt and waits for the
covering fade before restarting. The signed-byte dispatch and
the original prompt, save, and fade order are unchanged.

Seven units matched all 13 functions, including all typed
constructor callers and the complete 486- and 276-byte menu
switch envelopes. Both constructor cleanup graphs and Continue's
update EH matched. The native relink emitted both typed
constructors with no unmatched bodies. The older baseline's
replay saver still used its prior name, so the relink also
refreshed that provider and the pause-menu caller. See
`build/semantic/continue-menu-*`.

### HUD gauges own their value adapters, not their samples

`PlayerInfoPanel::bind_fighter` (`0x0046FA90`) and the story binder
(`0x00471A80`) replace each owned `CGage::value_source` with a
16-byte adapter. Health and trailing health adapters sample the
panel's displayed integers rather than reading the fighter directly.
The other adapters read the fighter's signed-short spirit, repair timer,
or card charge. They return an unclipped fraction; rebinding and
destruction release the adapter with scalar `operator delete` and
leave the sample alone.

`CGage::render` (`0x0041B3F0`) skips nonpositive values and caps the draw
fraction at one. Design kinds 2, 3, and 4 fill from the right, bottom,
and left respectively, in local coordinates before the loader's
optional horizontal flip. Kind 5 still reaches submission without a
fill geometry branch; its intended use is unknown.

Eight units passed 46 comparisons, including the full 2,696-byte
design loader envelope, its EH and vtable checks, and the gauge
render and lifetime functions. The scoped native relink had no
unmatched bodies across 6,796 functions. Evidence:
`build/semantic/battle-gauge-*`.

### Design rendering resumes at the next object after a split pass

`CDesignBase::load` (`0x0040B000`) appends every constructed design
object to the owning draw list. It inserts only nonzero IDs into
the borrowed lookup map and initially disables those objects.
`virtual_cleanup` (`0x0040BB40`) deletes from the back of the list and
releases the texture handles; the ID map does not delete its targets.

The four draw methods (`0x0040BC80`–`0x0040BEC0`) share the checked
iterator now named `draw_cursor`. A split draw stops after visiting the
requested object and advances to its successor. A missing or already
passed ID makes the loop run to the end. Reaching the end resets the
cursor to the beginning. Character Select inserts portraits and names
at two split points; Scenario Select inserts its list; the battle HUD
draws the lower HUD and effects between the two parts of the upper HUD.

Sixteen units matched 53 functions. A separate replay of the
design lifetime probe matched all 11 bodies, and map-erase EH
matched 35 code and 44 metadata bytes. The scoped native relink
had no unmatched bodies across 6,796 functions. A rebuilt
Komachi–Alice replay matched all 34,216 recorded values over 658
frames against the original; the captured battle frame shows both
HUD passes. See `build/semantic/design-draw-cursor-*`.

### Number widgets keep their display format separate from the sampled value

Design kind 6 passes the atlas column count, glyph spacing, and signed
integer and fractional digit counts to `CNumber::initialize`
(`0x00414E40`). `render_bound` (`0x00414EB0`) selects the integer
getter only when the fractional count is zero; any nonzero count
selects the floating getter. The floating renderer draws a fractional
part only for a positive count. A positive integer digit count fixes
the width (including leading zeroes); a nonpositive count draws the
available digits. Glyphs are drawn right to left, and the low byte of
the last initializer argument controls whether to draw a plus sign
for nonnegative values. The float at +0x10 is initialized to 1.0, but
no reader established its purpose.

The widget owns its value adapter, not the scalar it reads. Combo
and countdown displays, the deck editor, and the Connect menu bind
live values of different widths; the Connect menu can also render a
port or address component directly as an integer.

Thirteen units matched 58 accepted functions. The direct lifetime
replay also matched both generated deleting destructors. The design
loader comparison covered its dispatch data, EH and emitted vtables.
The scoped native relink had no unmatched bodies across 6,796 functions.
Wine rendered the integer damage and fractional weather displays
in the Komachi–Alice replay; 616 common frames and 32,032 recorded
values matched the original. See `build/semantic/design-number-format-*`.

### The D3D backend separates adapter format from presentation settings

The graphics initializer (`0x004147E0`) reads the adapter mode, then
builds a separate presentation record. It uses the requested buffer
dimensions only when both are positive; otherwise it uses the client
area. The three creation attempts are HAL with hardware vertex
processing, HAL with software vertex processing, then the reference
device with software vertex processing. All three request a
multithreaded device. VSync chooses one vertical interval rather than
immediate presentation; `Present` still requests nonblocking submission.

On reset (`0x00414A10`), windowed mode uses the adapter format and
fullscreen requests X8R8G8B8. The message loop retries on
`D3DERR_DEVICENOTRESET`, not `D3DERR_DEVICELOST`. The backend owns
the device and swap chain. It releases the chain before Reset and
reacquires it on success. The typed Reset and GetSwapChain signatures
preserve their COM slots and the original failure path.

Twenty-two related units matched 72 functions, including graphics
bootstrap, the backend lifetime with EH, both reset paths, and the
render-state switch payload. The scoped native comparison found no
unmatched bodies across 6,796 functions. The windowed replay matched
all 32,084 recorded values over 617 common frames.

The 640x480 Xvfb test requested a 640x460 fullscreen buffer. Both games
rolled back to windowed mode with a temporarily null swap chain. The
original later reacquired it in that run; the rebuilt run faulted in
the byte-matched Present caller before recovery. This test did not
exercise successful fullscreen Reset. The normal replay and the two
toggle traces are under `build/semantic/d3d-presentation-*`.

### Fullscreen requests share the Win32 system-key path

`WinMain` installs the typed window callback. At `0x00408690`, the
dispatcher gives the IME first refusal, then handles `WM_SYSKEYDOWN`:
Enter requests a toggle, F4 goes to `DefWindowProcA`, and other system
keys are swallowed. The helper at `0x00408780` checks the **current**
fullscreen mode against its argument before taking the scene lock.
Its return is not a Reset success flag.

Scene bootstrap, Config, and scene shutdown all send the same
synthetic system-key message as Alt+Enter. Config reads the live
back-buffer mode again before drawing its labels; shutdown records
the live mode before returning to windowed and saving it.

Both exact units passed all seven functions, including the 715-byte
IME handler envelope with two destination tables and both index maps.
The scoped native comparison had no unmatched bodies across 6,796
functions. A windowed replay matched all 32,344 values over 622 frames.

With an 800x600 Xvfb screen, a 640x480 fullscreen request also failed.
The latest rebuilt run recovered the swap chain, while an original run
faulted at `0x0040107D`, the same null-swap-chain load that faulted in
the earlier rebuilt run. Recovery timing varied across runs of the
failed request; successful fullscreen Reset still needs a compatible
display mode. See `build/semantic/window-dispatch-*`.

### The profile editor separates edit text, IME composition, and submission

The profile controller keeps the name being edited separate from
uncommitted composition text and its attributes. Its cursor counts
bytes, and the target's Shift-JIS lead-byte check makes cursor moves
and deletion step over two-byte characters. The editor's 60-tick
caret clock is separate from the text cursor. The unobserved region
at +0x408 remains opaque.

`read_edit_text` (`0x0040EB60`) returns the edit buffer and clears its
pending flag regardless of whether it was set. In contrast,
`take_composition_update` (`0x0040EB70`) returns null without a pending
composition update. Enter only queues submission at `0x0040ED90`
when neither update is pending. The editor consumes the request,
leaves editing mode, and returns the result that Create and Rename
use to read the name. Escape clears editing mode instead. The
Win32 IME handler keeps its original suppression mask for the
default composition, candidate and guideline UI.

Eight units passed all 24 comparisons, including both IME switch
tables, controller helpers, and editor rendering. The scoped
native link had no unmatched bodies across 6,796 functions.
In Wine, both the original and rebuilt editors accepted the same
ASCII name after Left, insertion, Backspace, and Enter, and saved
byte-identical profile files. This tested the text edit and submit
path, not Japanese composition. See
`build/semantic/profile-ime-edit-*`.

### The profile editor borrows a font and owns two text textures

`CProfileMenu` passes the shared `g_profile_ui_font` and a 24-byte
name limit to `ProfileEditor168::initialize` (`0x00427BD0`).
The old “records” pointer is a `TextFontOwner194 *`. The editor takes
its full cell size from the configured font height, advances half a
cell per byte, and adds the outline byte to each atlas origin.
The editor releases the two texture handles, not the shared font.
`TitleResourceManager::create_text_texture` (`0x00404D00`) also takes the
actual mutable font: its renderer writes the surface and pen state.

Direct config member access folded the +0x0C base adjustment at
`0x00427C00` into the field displacements. A typed config pointer
formed from the byte cursor folded the same way. The selected
cursor uses `offsetof` for the observed byte/word accesses while
the owner and all callers use the font type.

Twenty-four related units matched 34 functions; the generated
164-byte tile copy and both the profile menu constructor and
player name-color EH regions also matched. The scope-limited native
link refreshed callers still using the older player color symbol;
all 6,796 normalized function bodies matched. The original and
rebuilt ASCII editing runs created identical profile files, and
the captured 150x18 input strip was pixel-identical. Wine displayed
substitute glyphs in both images. See
`build/semantic/profile-font-typed-*`.

### Profile operations keep the action row, operation phase, and filenames separate

The action list (`0x0044BCF0`) maps rows to a separate operation
selector (`0x0044D240`); Create is row 2 but operation 1. Each operation
starts at byte phase 0. That phase edits a name in Create and browses
profiles in Copy, Delete, and Rename. Phases 1 and 2 wait on success
and failure notices, 3 asks for confirmation, and 4 edits the new
name in Rename. Dismissing a Create notice returns to the action
list; the other file operations return to profile browsing.

The file handlers distinguish the selected filename (with extension),
its displayed stem, the newly entered stem, and the requested
destination filename. Prompt and result text shares a fifth string
and is not a path. Copy appends underscores to find a new filename.

Ten units matched 15 functions, including complete dispatch tables
for action selection, operation dispatch, and all four file workflows.
Create and Rename each matched 43 EH code and 52 metadata bytes;
Copy and Delete share the target's 35+44-byte cleanup. The scoped
native link had no unmatched bodies. Both the original and rebuilt
UI created a profile, declined a copy without writing a file, then
confirmed it. The generated files and the copies matched.
See `build/semantic/profile-operation-*`.

### Deck and key editors borrow the profile menu's temporary player slot

`CProfileMenu` owns a `PlayerSlotRecord` at +0x04. The deck and key
openers (`0x0044BEF0`, `0x0044BFE0`) load the selected file into it and
pass its address to the child menu only on success. The character
selector passes that same address and a pointer to its stand sprite
to the deck editor. The key editor receives live slot -1, so saving
from this menu does not rebind a live player. The same child classes
can also borrow live player records from other menus.

`PlayerSlotRecord::release_name_texture` (`0x00431390`) releases and
zeros just the name handle. The implicit destructor (`0x0042D320`)
destroys the value members and remains compiler-owned. Returning
from a child does not destroy the parent slot; the menu stack
deletes children before their parent. Creating a new file uses a
separate local slot.

Sixteen units matched 24 accepted functions. The generated
205-byte slot destructor also matched, and both child-open EH
graphs and the Profile menu destructor cleanup matched. The scoped
native link matched all 6,796 normalized bodies after refreshing
the older save-config provider and caller. In Wine, both images
passed the parent's slot through the character and deck editors,
borrowed the same stand sprite, opened the key editor with slot
-1, and returned to the parent. See
`build/semantic/profile-slot-owner-*`.

### Key configuration captures eleven rows in a complete binding draft

The key editor seeds a 52-byte draft from the profile's keyboard or
secondary binding. The draft has the same byte layout as
`InputBindings`, but exposes the codes in menu row order. Capture
edits eleven rows and leaves the last stored code alone. Saving
copies the whole draft back to the binding selected by its device ID.
The separate option byte controls direct combo-button mappings.

`capture_binding` (`0x0044B540`) accepts new inputs after the held-input
counter returns to zero and rejects codes already captured. Choosing a
keyboard starts at the first direction row. A gamepad starts at row
four, after the uneditable direction rows; button capture checks the
axis-center window. The render and save paths read the same draft.

Three units matched six functions. The key editor constructor and
destructor each matched 98 EH code and 76 metadata bytes. The scoped
native link had no unmatched bodies. In Wine, both images rejected a
held and repeated keyboard code as a second assignment, captured
eleven distinct codes, preserved the final stored code, and wrote
identical profile files. Gamepad capture was checked statically.
See `build/semantic/key-config-draft-*`.

### The profile roster uses two cursor axes and a separate Back row

`CProfileCharacterSelect` (`0x004487E0`) uses seven character rows on
fresh score data and eight when the story progress flags are nonzero.
The last character row has only a left cell, and the next row is Back.
The limited roster binds Back explicitly to design ID 115; the full
roster includes that anchor at the end of its design list.

The update (`0x004485B0`) processes the row cursor before the column
cursor and clears the column on both trailing rows. A typed two-element
cursor array retains that order and eliminates indexing across separate
members. Calling the separate members directly changed register
allocation at `0x004485C1`. Entering Back sets the character ID to -1
and releases the stand texture; entering a character loads its stand.
The deck editor borrows that sprite and returns without resetting the
selector. The unused sprite at +0xA8 retains its lifetime; +0xA4 is
still only known to be cleared.

Five scoped units matched all six functions. Constructor and destructor
EH each matched 88 code and 76 metadata bytes, and update EH matched
38 and 44. All 6,796 normalized native bodies matched. In Wine, both
images navigated the expanded roster with the saved score and the
limited roster with no score file, confirmed the one-column final row
and Back, and returned from Deck Edit with the same selection. See
`build/semantic/profile-roster-*`.

### The deck editor keeps draft copies separate from unlocked inventory

The profile editor imports a saved deck into a map of card IDs to
draft copy counts (`0x00449BE0`). Import and export cap each ID at
four; export walks the map in key order to write repeated IDs into
the deck slots. The constructor sets the draft total to zero before
import; import itself does not reset it.

The unlocked count (`0x00448DF0`) comes from the character reward
map, falling back to the common map only when the key is absent.
It is capped at 99 and is not reduced by draft copies. Editing
checks both that inventory and the four-copy cap. F1 zeroes the
draft; changing filters prunes zero-count entries. An empty Deck
Contents filter falls back to Spells from All Cards, and to All Cards
from another filter. Saving only exports a draft of exactly twenty
cards. Declining the prompt leaves the stored deck untouched.

Six units matched nine functions, including the complete 1,396-byte
filter envelope. The deck constructor's 380 EH bytes, render EH,
and destructor cleanup also matched. The scoped native link matched
all 6,796 normalized bodies. Original and rebuilt Wine runs cleared
the draft, exercised both empty-filter fallbacks, stopped at four
copies, and rejected an underfilled save without writing the file.
They then reopened the unchanged twenty-card deck and saved matching
profile files. See `build/semantic/profile-deck-draft-*`.

### Collision preparation saves inputs before the pair passes

`prepare_collision_geometry_from_frame` (`0x0045C500`) now takes an
`AttackObject *`. It saves the live fields before collision resolution;
`HitScalars.cpp` reads the saved health, and `ObjectResponses.cpp` reads
the saved `PatGroup` for the clash rank and fallback comparison. The saved
`PatRecord88 *` also keys the local box-count and shape-slot cache. Geometry
still transforms each call. The word at `AttackObject+0x1A2` is cleared;
no reader has been confirmed.

The collection pass (`0x0046DFF0`) keeps separate lists for fighter-hit
candidates, objects with hurt boxes, and candidates for the object-hit pass.
Names at `0x0046B940`, `0x0046BB10`, and `0x0046BCA0` now identify attack
against primary box, attack against hurt boxes, and hurt-box overlap.
Object clashes (`0x0046CA80`) use the last test; object damage and fighter
hits use attack boxes, except the fighter throw path that uses the primary
box. The pass order and live/saved gates are unchanged.

The private preparation view remains flat: the direct owner trial changes
the first mirrored descriptor SIB at `0x0045C7C3`; the shared embedded state
trial first differs at `0x0045C7F8`. Typing the entry and sequence pointers
without changing that view preserves all 2,156 bytes. Ten focused units
matched 14 functions, including the 1,452-byte collision phase and its
relocations. The scoped native link matched all 6,796 normalized bodies;
Wine matched all 32,084 sampled values across 617 common Komachi–Alice
frames (658 original, 617 rebuilt). See `build/semantic/typed-collision-snapshot-*`.

### Collision latches the live defeat state before resolving hits

`Character+0x4E9` is the live `defeat_state`: initialization and recovery
clear it, the regular manager writes 1 (`0x00472490`, except for category 3),
and the story manager writes 2 (`0x00470D00`) before choosing its effect.
Round resolution reads that live byte. At `0x0046E0C9` the collision pass
copies it to `defeat_state_at_collision_start` (`+0x4EA`) before resolving
any pair. Candidate resolution rejects a source whose owner had either
kind of defeat and rejects a target with the story value. General hits and
both guard chip paths subtract health only if the target's snapshot is
zero. The separate forwarded-quantity helper does not use that gate.

Both members remain unsigned bytes. Fifteen focused units matched 31
functions, including the complete 10,725-byte common-action and
48,968-byte Tenshi switch envelopes. Tenshi's 107 owners matched, and
three phase functions matched their cleanup and unwind regions. The
scoped native link matched all 6,796 normalized bodies, and the sampled
collision calls and both managers' defeat vtable slots stayed bound to
the same symbols. Wine matched all 6,121 frames and 342,776 values in
the Komachi–Alice replay, including both defeat bytes. The trace caught
the live byte changing to 1 before the snapshot, and the snapshot
remaining 1 after the live byte was cleared. Story defeat (2) was
verified against the target code, not exercised by this replay. See
`build/semantic/fighter-defeat-*`.

### Match setup carries the fallback category for an unlinked fighter

`prepare_match_runtime_by_mode` (`0x0043AC60`) puts category 1 in both
side records, except that Practice supplies 3 for the second side.
`prepare_scenario_match` (`0x0043AE90`) supplies 1 and 2. The `Character`
constructor (`0x00462AB0`) copies the setup byte at `Side+0x06` to
`Character+0x72C` only when no input link is bound; it writes 0 otherwise.
The HUD uses that zero value to decide whether to draw a profile name.
Replay storage keeps the original setup bytes and serializes one byte per
side after the player index, independently of the replay's input-link mask.

At `0x00463E40`, a bound input source takes precedence. Without one,
category 2 runs the story opponent's control routine, category 3 runs
practice dummy input, and the default arm runs the normal CPU policy.
The named constants now cover shared and roster readers, including story
spell and recovery behavior, and practice guard, air recovery, and defeat.
The setup and serialized fields remain unsigned bytes; the live category
remains a signed byte.

The 43 affected units matched all 71 functions. The match setup dispatcher
now also checks its full 556-byte envelope, including the alignment and
all eight destinations. Its `pop esi` between `cmp ecx` and `ja` preserves
flags and the selector; the verifier rejects a pop that overwrites the
selector. Character constructor EH matched 194 code and 140 metadata
bytes, and spell-sequence preparation EH matched 44 and 44. The scoped
native link matched all 6,796 normalized bodies. In Wine, the original
and rebuilt VS COM, Practice, and Story starts agreed on both setup
bytes and both input bindings. Their live category pairs were `(0, 1)`,
`(0, 3)`, and `(0, 2)`, respectively. See `build/semantic/fighter-category-*`.

### Secondary trails retain motion samples and render paired strip edges

`SecondaryAnimation` borrows its object and texture handle. It retains
object positions in `motion_samples` and owns a separate deque of paired
strip-edge points plus the submitted vertex array. The sample-span limit
and Hermite subdivisions per span size that array. Render reads the edge
pairs, projects them through the battle camera, assigns UVs and submits a
triangle strip when more than two edge points remain.

`update_secondary` (`0x004309F0`) reads the expiry step at `+0x25` as signed.
Beyond the sample-span limit it expires at least one span; otherwise it
uses the supplied step. In the non-clearing branch it pops one motion
sample and erases the edge points for the expiry count before deciding
whether to append a new sample. The byte at `+0x24` gates appending, not
rendering. Iku's two calls to `set_secondary_animation_sampling`
(`0x00632C10`) set `(0, 1)`, so existing geometry can draw while the trail
shortens. The 32-bit field at `+0x0C` is initialized to -1 without a confirmed read.

Six units matched eighteen functions, including the complete 2,452-byte
trail update and 34,524-byte Iku object envelopes. The replacement
function's 38 cleanup/handler and 44 unwind bytes matched. Refreshing a
stale Komachi object caller resolved its old helper reference during the
scoped native link; all 6,796 normalized bodies then matched, and both Iku
sampling calls retained their target. The Reimu–Marisa Wine replay matched
90,180 values across 1,503 common frames, including 79 frames with drawable
strips. Iku's explicit stop-sampling path was checked statically. See
`build/semantic/secondary-trail-*`.

### Fighter slots own the objects and publish a separate active list

The factory (`0x004642F0`) stores the new fighter in the same three slots
that `FighterPhaseContext` activates and retires. It now belongs to that
context directly instead of casting the receiver to `BattleSlotState`.
Activation rebuilds the vector of borrowed fighters in slot order, and
simulation and rendering read that vector. The simulation wrappers now
pass a typed context. `retire_slot` (`0x004650B0`) clears the active flag,
rebuilds the vector, moves the pointer to the release queue, clears the
owned slot, then signals the worker. Bulk retirement unpublishes the vector
before signaling too.

The context owns two auto-reset events. `initialize_slot` (`0x00465130`)
can queue a slot and a borrowed `MatchSetup::Side *` and signal +0x20, or
load immediately. The loader consumes that queue (`0x00464D40`); the other
worker waits on +0x24 and deletes retired fighters (`0x00464DD0`). Shutdown
clears the run byte, signals both events, joins both workers, closes the
events, then disposes of any remaining fighters. The shared header uses
SDK `HANDLE`; the scenario event uses the same declarations instead of
private imports.

Eighteen scoped units matched 47 callable functions. The 828-byte roster
factory envelope includes all 15 destinations; its 192 cleanup/handler
and 156 metadata bytes matched. The shared constructor/destructor EH
matched 79 code and 76 metadata bytes for each owner, and the scenario
interpreter matched 142 and 108. Scoped native comparison found all 6,796
normalized bodies unchanged and verified the updated factory, retirement,
and simulation call bindings. In Wine, both builds kept the same two
workers and event handles while returning from VS COM to selection and
starting a new pair. The slot owners, active vector, and battle manager
agreed on Reimu–Marisa and then Sakuya–Marisa. The asynchronous request
branch was checked statically. See `build/semantic/fighter-slot-owner-*`.

### The stage manager loads backgrounds and retires them on separate workers

`publish_stage` (`0x00467850`) publishes the stage byte before loading. It
queues a background ID and fade delta only when queuing is allowed, an
active background exists, and the requested fade is positive. The +0x20
load event wakes the worker that constructs the background and appends it
to the live list. That worker does not draw. The render passes borrow from
the live list, which owns backgrounds until they retire.

The +0x24 event wakes the release worker, which deletes only backgrounds
in the retired list. During a crossfade, update queues a transparent
background, signals release, then erases the active list entry. Reset moves
all active backgrounds to retirement before signaling. Shutdown wakes and
joins both workers, closes both events, and drains both owning lists. Their
names now reflect those roles. The tick at +0x114 counts background updates
since reset; no reader has been confirmed.

Four focused units matched 13 functions, including the 1,064-byte factory
switch envelope. Three generated request-list helpers also matched, with
35 cleanup/handler and 44 unwind bytes for list growth. Factory EH matched
214 and 172 bytes; the constructor and destructor shared a target handler
and matched 90 and 84 bytes each. The scoped native link matched all 6,796
normalized bodies and verified the worker entry and dispatch bindings.
In Wine, both builds kept the same workers across two matches and switched
from stage 0 to stage 1. In each match, one opaque background remained active
and both queues were empty when the round began. Queued loading and the
crossfade handoff were checked statically. See `build/semantic/background-owner-*`.

### Practice separates the editable rows from the current guard decision

The editable practice rows start at `PracticeSettings+0x10` and contain
weather, spirit cap, stance, movement, guard policy, counter-hit policy,
and air recovery. The menu indexes these seven integers from the Weather
row. The integer at `+0x0C` is not the Resume row's option: presentation
updates `dummy_guard_enabled` (`0x00428260`), and collision checks it before
starting an automatic guard. After-Hit guard enables it in hit reaction,
clears it in guard/recovery or when both fighters return to movement, and
otherwise keeps the last value. Standing and Crouching also select the
direction of the guard. The forced counter-hit setting supplies the gate
only for the first eligible hit, not for attacks lacking the PAT flag.

Stance supplies vertical input, except Player Two, which assigns an input
link instead. Movement selects the left edge, center band at 630–650,
right edge, or no horizontal input. The target's extra movement value 4
also supplies no input but is not a menu choice. Air recovery selects
forward, backward, random, or off and still respects the recovery gates.
The versus refill and weather-lock keys remain separate from these choices.
The reset bytes at `+0x00`, `+0x2C`, and `+0x2E` have no confirmed reader.

Twelve affected units matched 25 callable functions. The practice CPU
input also matches its 192-byte switch envelope and the policy's
576-byte envelope remains exact. The practice menu constructor and
destructor each matched 98 cleanup/handler and 76 unwind bytes. The
menu's option-color loop retains the exclusive upper bound: spelling it
as `<= RecoveryRow` changed VC8's compare at `0x00445EF3`. All 6,796
normalized native bodies matched, as did 24 original/rebuilt emulation
cases for reactive guard, action-range boundaries, and air recovery. In Wine, editing
six options updated the matching stored values without writing the live
guard word; after resuming, both games applied guard, left/crouch input,
and the 800 spirit cap. See `build/semantic/practice-options-*`.

### Local input words and replay words give different meanings to the high bits

`CInputManagerEx::update_player_input_counters_from_raw` (`0x00409F70`)
updates eight named button slots and two signed direction counters. A
sampled device produces a local word from those counters; an injected
word drives them and is copied back to `resolved_mask`. Opposing injected
directions prefer Left and Up. A change of direction resets the old
signed count before the first step in the new direction. B, C, and D are
reloaded from the low byte; AB through the eighth slot use word reads.

Start is slot 6 and opens the pause menu. No separate action is known
for slot 7. Those local slots use bits 10 and 11, but replay recording and
playback keep only the low ten fighter bits: the first side's offline
replay word uses its high bits for the menu F-keys. Keeping those two
contracts separate prevents confusing an injected replay F7 bit with
local Start. The checked layout fixes the two local words at `+0x60` and
`+0x62` and the injection flag at `+0x64`.

Ten affected units matched 19 callable functions, including the 378-byte
logical-input body and the linked startup and control units that compile
the real DirectInput context. The two pause callers' cleanup and unwind
regions matched (38/44 and 49/52 bytes). The scoped link preserved all
6,796 normalized bodies, the local sampler call, and the +4 input override.
Fourteen original/rebuilt emulation cases exercised opposing directions,
sign changes, all eight button bits, and packing sampled counters. In the
Wine replay, 38,006 sampled values matched across 613 common frames; the
linked side's injected and resolved words agreed and stayed within ten
bits. See `build/semantic/logical-input-word-*`.

### Keyboard modifiers and the menu's contributing device are separate

`InputStateTableStorage::update_input_state_table` (`0x0040A550`) ages
only the tracked scan-code counters. Each of the three bytes at +0x410
through +0x412 combines the left and right DirectInput scan codes for
Shift, Alt, or Ctrl. `is_initial_press` (`0x0040A660`) requires a counter of
exactly one and checks only the modifiers the caller requests. Extra held
modifiers do not block an otherwise valid press. The raw key table and
its three modifier bytes do not select a device.

`CInputManagerCluster` (`0x0040A0F0`) borrows keyboard and gamepad sources.
It clears the merged counters each update and selects each axis by
absolute magnitude and each button by unsigned hold count. A tie keeps
that component's previous winner. The signed byte at +0x74 records the
last source to replace any component, not a single device responsible
for the whole merged input. If no source contributes, the byte is left
unchanged. Menu input binding and the profile key editor read that ID.

Five affected units matched ten functions, including the linked key
table updater and registration. The linked comparison retained the
checked-vector error-tail contract. The scoped native link matched all
6,796 normalized bodies. Emulation matched 81 observations of modifier
pairs, key ages and mixed input sources; the predicate is inlined in the
production link, so its direct probe used the exact COFF member. Wine
confirmed Shift with a held and released F1, independent Alt and Ctrl,
and Down contributing through the keyboard. Releasing Down cleared the
counter but kept the keyboard's source ID. Mixed devices were checked in
emulation, not with a physical controller. See
`build/semantic/menu-input-provenance-*`.

### Profile input selection applies bindings, not a deck

`PlayerSlotRecord::select_input_source` (`0x004313B0`) saves the
requested ID at +0x1A8. Keyboard (-1) copies the primary binding record;
other IDs stamp the secondary record before it is copied. The byte at
+0x1A8 is serialized after the two 52-byte binding records and the
combo-button byte. It records the request even if the live binding
ends up disabled. Deck contents are not accessed by this operation.

`CInputManager::assign_bindings` (`0x00409D60`) copies the 52-byte record
into the live input manager. When the signed source is at least the
available gamepad count, it clears the copied record and sets the source
to -2. The hold counters are untouched. Startup (`0x0043E2E0`) now builds
its keyboard and gamepad defaults in the same `InputBindings` type.

Fourteen affected units matched 23 accepted functions, including the
556-byte match-mode switch envelope. Bootstrap also matched both
generated deque bodies, 90 bytes of EH code and 68 bytes of EH metadata. Profile read and write each matched 64 EH code bytes
and 60 metadata bytes. The scoped production link retained all 6,796
normalized bodies and the four callers' edges to the renamed member.
Emulation checked seven keyboard, valid gamepad, out-of-range and
unbound cases. In Wine, both games applied the edited keyboard binding
and saved identical profiles, including the requested-source byte.
Gamepad selection was exercised in emulation, not with hardware. See
`build/semantic/profile-input-*`.

### Saved profile decks are borrowed by the editor and copied into matches

`PlayerSlotRecord::saved_deck` (`0x00431E50`) computes the address of a
20-byte deque at `+0x1AC + slot * 0x14`. It always returns that borrowed
pointer, even when it also assigns the deque to the caller's destination.
The editor imports from and exports to the borrowed slot; local and
network match setup copy into their own side decks.

Profile I/O at `0x004317A0` and `0x00431AC0` visits twenty slots, each
with a one-byte length followed by two-byte card IDs. Defaults
(`0x00432050`) clear all twenty and load stock decks only for roster
IDs 0–14. No separate meaning is established for slots 15–19.

Eleven affected units matched 16 accepted functions, including the
match-mode switch envelope. The deck editor constructor's 380 EH bytes
matched, as did profile construction and persistence and the snapshot
import's lock cleanup. The native link matched all 6,796 normalized
bodies and retained nine inlined deck accesses across five callers. In Wine, both builds saved the edited roster
deck and preserved five seeded trailing slots with lengths 1–5; the
resulting files matched byte for byte. See `build/semantic/saved-decks-*`.

### Select remembers Random choices after resolving match IDs

`MatchSetup+0x4C/+0x4D` remember whether each fighter came from Random;
`+0x4E` remembers the stage row choice. `prepare_title_match_mode`
(`0x0043B8F0`) starts with explicit fighters and the Random stage row.
`CSelect::update_stage` (`0x00420560`) replaces the Random fighter ID 15
with a real roster ID before match setup, while recording the choice in
the separate byte. Its stage row zero chooses a real stage and BGM.
Arcade confirms only player one in `update_characters` (`0x0041FC90`).

On entry (`0x00421120`), Select uses those bytes to restore the Random
fighter cell or leave the stage cursor at row zero. When the bytes are
clear it searches for the recorded character and stage IDs and restores
the BGM choice. The render and portrait binding paths distinguish ID 15
from real characters. Replay setup records the resolved IDs, not these
menu flags.

Six affected units matched byte for byte. The scoped native link matched
all 6,796 normalized bodies; code, data and relocation sections were
unchanged. Original and rebuilt Wine VS COM both resolved Random choices
into playable IDs, restored Random on return, then cleared the flags and
restored the explicit row after a second match. The sampled random fighter
IDs need not match between runs. See `build/semantic/select-random-choices-*`.

### Replay playback ends only when the last recorded slot is drained

`ReplayStorage+0x140` is the last recorded slot index, not the number of
slots allocated for the session. `reset_slots` (`0x0042C4D0`) prepares
empty slots and starts the index at zero. `save_setup_slot` (`0x0042B9B0`)
keeps the larger of that index and the supplied slot. The file writer
(`0x00428D90`) stores index plus one in the ten-byte header; the loader
(`0x0042C5C0`) reverses that conversion.

`load_setup_slot` (`0x0042BAF0`) selects a borrowed slot and records its
playback index at `+0x141`. `playback_finished` (`0x004712B0`) checks both
index equality and queue exhaustion under the critical section at
`+0x124`; an earlier empty queue does not end playback. The same lock
covers queue reads, pushes, pops, clearing, suffix copies and the watcher
buffer checks. Slot allocation and file serialization are separate.

Fourteen affected units matched 33 accepted functions, including the
6,216-byte Scenario command envelope. Four generated slot-config bodies
also matched. Loader, writer, slot setup, queue guards and watcher EH
matched, along with the Scenario interpreter's 142 code and 108 metadata
bytes. The scoped native link matched all 6,796 normalized bodies and
retained the checked lock and playback call targets after placement moved.
In Wine, short one- and two-slot fixtures showed both games returning to
title on final-slot drain but remaining in battle when the earlier slot
ran dry. The two-slot fixture did not advance to its second match.
See `build/semantic/replay-slot-cursor-*`.

### Story round transitions select the HUD effect and update rate

The fifth column of each opponent's `story.csv` row supplies a transition
code, separate from the four difficulty-specific card IDs. The phase
block keeps the initial integer list and the remaining queue. A continue
restores the queue. Entering phase 3 (`0x00470F00`) consumes one code
after an opponent defeat, stores its low byte at Story manager `+0x90`,
and chooses HUD effect 22, 18 or 17 for codes 0, 1 or 2. A player-only
defeat uses code 0 and does not consume the queue.

The phase-3 pipeline (`0x00471670`) runs every tick for code 0. Codes 1
and 2 run every fourth tick until frame 120 or 180, then every tick.
Code 2 still reads input, but clears it after frame 180, not on that
frame. Presentation and the ready check run even on skipped ticks.
The separate byte at `+0x91` latches a player defeat until the current
opponent segment ends; it can disqualify a timed spell result even if
the player recovered before the opponent was defeated.

Six affected units matched 12 accepted functions, including the 632-byte
phase-entry switch envelope. Phase entry, opponent row parsing and the
Story info phase matched their complete EH regions. The scoped native
link matched all 6,796 normalized bodies. Twenty original/rebuilt
emulation cases checked the HUD selection, timing boundaries, health
restore and defeat latch with engine calls observed at their boundaries.
Wine both reached active Story play with the same first-page queue;
post-defeat timings were covered by the emulation cases.
See `build/semantic/story-round-transition-*`.

### The round-start request comes from the HUD

`CBattleManagerBase+0x08` is a one-frame round-start request. In
`finish_frame` (`0x0046AFB0`) the battle updates presentation, clears the
request, then updates the HUD. Round intro actions 10–13 spawn the
round-start cue (action 15) at tick 90. At tick 30 that cue calls
`InfoEffectObject::set_round_start_request` (`0x006609F0`), which writes
through the active battle manager. Both normal and Story intro pipelines
read the request after `finish_frame` and enter phase 2 when it is set.
It is separate from the fighters' phase-ready bytes.

Eleven affected units matched 31 accepted functions. The 15,330-byte HUD
update envelope covers both switch tables; the initializer now also
checks its full 576-byte envelope. Its screen-space byte store between
`cmp` and `ja` is a narrow addition to the switch verifier, with positive
and negative cases; all 43 tests passed. Normal and Story phase-entry
switches and EH also matched. The native link matched all 6,796 normalized
bodies; both virtual consumers and the inlined HUD store were checked.
Wine VS COM traces were identical: action 15 at age 30 was followed by
phase 2 with request 1 at age 31, then request 0 at age 32. See
`build/semantic/round-start-hud-*`.

### The round intro banner uses the selected BGM path

`initialize_shared_battle_runtime` (`0x00438F50`) registers 23 paths,
`data/bgm/st00.ogg` through `st22.ogg`, with HUD actions 900–922. The
lookup is keyed by the selected BGM path, not the stage ID or the
audio worker's active stream. `current_bgm_path_key` (`0x0043BB90`)
reads the path published by the BGM request. The existing noncryptographic
path checksum and the 32-bit key/16-bit action layout are unchanged.

`CInfoManagerBase::show_bgm_banner` (`0x0046EB00`) does nothing for an
unregistered path. A hit spawns the title effect offscreen at x=2,000,
with the caller's y: 400 for a normal match's first intro and 480 for
Story. Tenshi's story action also requests a banner after selecting
`st06.ogg`. The banner slides in independently of the central round-start
cue. Both HUD members now live in `src/battle/info/InfoManagerTransition.cpp`.

Six affected units matched ten accepted functions, including Tenshi's
48,968-byte envelope and all 107 dispatch owners. Bootstrap and both
phase-entry EH regions matched. The scoped native link retained all
6,796 normalized bodies and verified the three banner call sites and
the shared lookup object. In Wine, both images showed `st00.ogg` as
action 900 and `st01.ogg` as action 901, at y=400. Screenshots show the
track title beside the separate round cue. Tenshi's caller was checked
statically. See `build/semantic/bgm-banner-*`.

### Stage changes select a sky without changing music

`Environment::change_stage` (`0x00434DE0`) publishes the background ID
and fade length, then selects the weather sky for the signed stage byte.
It does not touch BGM. The background manager can queue a positive-length
fade; the sky selection uses the stage immediately. The Scenario stage
and BGM commands call separate functions.

`EventEffectStateData::refresh_stage_sky` (`0x00469D50`) reads the
stage's `sky.csv` row at the current weather index. The byte at `+0x04`
is the selected sky sprite, not the battle stage. On change, a new fully
opaque layer goes at the front of the deque. Later layers render over
it and fade by 15 per update; the front does not fade. A negative sky
ID contributes no sprite.

The old sky caller matched only because its `push_back` relocation was
mapped onto `0x004306D0`. That helper decrements and writes the deque
head: it is `push_front`. The corrected caller and all 120 bytes of its
emitted helper now match; the [trail audit](#secondary-trails-keep-the-newest-sample-at-the-front)
found the same issue in two other callers.

Twelve affected units matched 20 accepted functions, plus the generated
sky prepend helper. Scenario and Tenshi switch envelopes, 107 Tenshi
owners, and the relevant sky and Scenario EH regions matched. The only
new native normalized body is the corrected deque helper. In Wine, both
games changed from sky 0 to sky 3 on stage 0 and kept sky 3 opaque while
sky 0 faded. The prior build retained sky 0 and faded the newly selected
sky instead. See `build/semantic/stage-sky-*`.

### Secondary trails keep the newest sample at the front

The initializer (`0x00430750`) and update (`0x004309F0`) call the same
deque prepend as weather skies: three and thirteen sites, respectively.
Each update inserts the current position at sample 0, uses the following
older samples for Hermite tangents, and inserts the new strip pairs at
the front. Expiry still pops one oldest sample and erases the requested
number of spans from the back. The renderer walks those edge points in
deque order, assigning increasing texture V.

The previous source appended both samples and edges. Its callers looked
exact because a relocation override sent `push_back` to the target's
`push_front` address. After correcting the source and call mappings,
four affected units matched all 22 functions, including the 2,452-byte
update envelope. The trail specialization independently reproduced all
120 bytes at `0x004306D0`; the manifest keeps the generated comparison
under the sky unit so the shared body is not counted twice. The native
link changed no section bytes outside the generated trail helper's
range, and all sixteen calls now resolve to the prepend symbol.

Wine matched 1,503 common replay frames, 81 with a drawable strip,
including the raw coordinates of samples and edges in deque order.
The prior build disagreed on geometry in 47 of its 1,202 common frames
without differing on sample or edge counts. A count-only trail oracle
misses this bug. See `build/semantic/trail-prepend-*`.

### Youmu's delayed poses can reload the phantom's remaining hits

The byte at `Youmu+0x7CD` is the `mimic_hit_reload` in the pending
pose (`+0x7A4`, byte `+0x29`). Fighter action entry writes it with the
new hit count: 1 for many attacks, 3 for action 546, 5 for 601, and 6
for 604. Two mid-action hit resets also stage 1. It is not a live
copy of the fighter's remaining hits. The battle reset clears the
staging byte and frame pointer, not the deque.

The history override (`0x00539B70`) borrows the current collision
frame pointer, copies the transform and facing, prepends the pose to
`pose_history` (`+0x7D0`), and keeps at most 60 entries. It clears
the staging byte before the shared fighter update. Phantom sequence 7
selects index 10. `YoumuObject::apply_delayed_owner_pose` (`0x0053CDF0`)
copies the pose and changes both frame pointers if the frame differs.
A nonzero reload replaces the phantom's remaining hits and clears its
collision result; zero preserves both.

Seven affected units matched 20 functions, including the 38,816-byte
fighter update, 1,874-byte entry, and 26,576-byte object update envelopes.
The generated deque prepend and checked accessor matched independently
at `0x00539B00` and `0x0053CD90`. All 6,796 normalized native bodies
matched the preceding link; the Youmu vtable and delayed-pose call also
resolved to the right owners. Native LTCG specializes the accessor to
index 10. Emulation ran 70 commits, five action entries, and 14 pose
reads per image with the shared-update and frame-application calls
intercepted. In Wine, all 973 common frames matched, including stored
reloads of 1 and the 60-pose cap; the replay did not activate mimic.
See `build/semantic/youmu-pose-*`.

### The card HUD highlights stock but lights only a payable hand

For each side, `PlayerInfoPanel::initialize` (`0x0046FD20`) borrows five
design objects in each row starting at IDs 120, 140, 200, and 205, plus
ten times the side. They are the charge gauges, hidden-hand overlays,
cost markers, and remainder markers. Each charge gauge borrows the
same `card_gauge` value on a 0–500 scale; the gauges also position the
hand's sprites and ready effects.

`PlayerInfoPanel::update_runtime` (`0x0046FF30`) adds the held and queued
card counts. The charge gauge is enabled at the held count only if a
queued card remains. The marker split uses the front card's cost, with
the Cloudy discount only above one. If the adjusted cost exceeds total
stock, the cutoff becomes 15 so every remaining slot gets a cost marker.
A slot outside the cost prefix can still represent a queued card, not
just a held one.

Only a positive cost covered by the held count creates glows. The first
slot requests action 32, which sets a different sprite pivot, and the
other slots request 33. The HUD manager owns the pooled effects; the
panel retains pointers and requests retirement when the glows are no
longer needed. Hiding the hand enables all overlay and cost markers and
retires the glows without changing the charge selection.

Eight affected units matched 20 functions, including the complete
15,330-byte effect update and 576-byte action initializer envelopes.
All 6,796 normalized native bodies matched the preceding link, and the
normal and Story panels still call the same update and hand renderer.
Emulation checked both sides' bindings and 24 slot/glow transitions
with the design lookup and effect allocation intercepted. In Wine the
1,374 common Komachi–Alice frames matched: one held card highlighted
both required slots without lighting them, and 279 frames with two held
cards had both effects at matching positions. See
`build/semantic/hud-card-slots-*`.

### Starting cards and the live draw queue have separate lifetimes

`SpellDeck::initialize_side_deck` (`0x004324F0`) copies a non-null
setup deck into `starting_card_ids` (`+0x20`) and `draw_queue`
(`+0x34`). A null pointer leaves both unchanged. The card CSV loader
can supply the starting IDs; the draw queue is the copy gameplay
consumes. `reset_draw_queue` (`0x00432520`) recopies the starting IDs
before checking the shuffle byte. When asked to shuffle a nonempty
queue, `0x00432420` makes 100 moves from a selected position to the
front. `draw_next_card_id` (`0x00432310`) pops the front ID and returns
-1 on empty.

The split in `Character::initialize_battle_state` (`0x00460200`) is by
fighter category, not by scene: a Story opponent draws its whole
queue in starting order, while other fighters shuffle and start with
an empty five-slot hand. Story Continue calls full initialization
again; entering an ordinary next round does not. The Practice,
VS COM and VS Player F3 path instead discards both hands and rebuilds
both queues with shuffle; F2 draws from their current fronts.

Ten affected units matched 11 functions. The shuffler's generated
122-byte prepend and 108-byte erase matched independently, as did
constructor and hand-preparation EH. All 6,796 normalized native bodies
matched the prior link and the constructor, reset, F2/F3 and draw edges
resolved correctly, including the native inlined deck assignment.
Emulation verified every move with scripted RNG outputs, including
duplicates, wrap, one-card and empty queues. In Wine, F2 moved exactly
the next five IDs into each hand; F3 restored both 20-card multisets,
and F2 dealt the new prefixes. The two local sessions used independent
shuffle seeds. See `build/semantic/spell-draw-queue-*`.

### Action and collision charge feed the same draw meter

The action helper (`0x00478DF0`) uses fixed held counts: at three cards
it multiplies by the binary32 value 0.66 promoted to double, and at four
or more by 0.5. It then applies the fighter's gain multiplier, truncates,
and adds to the signed 16-bit meter without clamping. The collision award
helper (`0x0045CED0`) instead uses the signed hand capacity at `+0x55B`:
two free slots scale the award to two thirds, one to half. It caps the
result at 500 and skips full hands and Story opponents. Callers supply
the award, including any multiplier appropriate to the outcome.

The continuity pass (`0x0045E500`) skips charge processing during the
opponent's time stop or the fighter's hit stop. At 500 or more with
fewer than five cards and a non-Story-opponent fighter, it calls
`draw_card_into_hand` (`0x0045DC90`), dispatches indexed sound 36, and
clears the meter even if no card was granted. The draw itself checks the
actual capacity and remaining queue, then clears charge before consuming
an ID; a missing record does not return the ID to the queue. At five
or more held cards the continuity pass clears the meter without a draw.
A drain (`0x0045D510`) that exceeds the meter either computes old charge
minus drain plus 500 and spends one front card, or clears the meter when
the hand is empty. It does not loop over the hand for larger drains.

Seven affected units matched 16 functions and the draw's 44-byte EH
code and 44-byte metadata. All 6,796 normalized native bodies matched
the preceding link, and the charge, award, drain and draw call edges
agreed. Emulation checked 27 cases per image, including fixed versus
capacity-relative scaling, empty or missing card records, and a single
discard request for a large drain. In Wine, the card fields matched in
all 1,298 common Komachi–Alice frames. Both draws moved one queued ID
into the hand and reset charge on the same frame. Three isolated
non-card samples differed, with matching adjacent frames. See
`build/semantic/card-charge-*`.

### Broken orb repair advances independently of spirit refill

`update_spirit_recovery` (`0x0045B300`) advances the signed repair
progress at `Character+0x488` even when the spirit regeneration delay
at `+0x486` is active. At capacities 800, 600, 400, 200 and 0 it adds
5, 7, 10, 18 and 28 points, respectively. Sunshower adds 50 instead.
Crossing 4,800 requests HUD action 2 at the **old** capacity divided by
200, adds 200 to the capacity, and clears progress. The spirit repair
card's active sequence adds 240 but stops at 4,799 so this pass completes
the repair. Active spirit refills by 6, or 12 in Hail, once its delay
expires, and stops at the current capacity.

The crush helper (`0x0045B260`) lowers capacity by one 200-point orb
per step, sets current spirit to the new capacity, clears the refill
delay, and requests HUD action 1 at the **new** capacity divided by 200.
It keeps the repair progress. Normal round entry (`0x0045F610`) resets
both meters to full spirit with no pending repair.

The HUD's repair gauges all read the same progress, but it shows a
gauge only at the row whose lower spirit bound equals the capacity.
`PlayerInfoPanel::emit_spirit_effect` (`0x0046F9F0`) uses that orb
row's slot position and the side's facing. Normal mode routes both
sides; Story routes only the player. The restored-orb action plays
indexed sound 47 on its first update.

Twelve affected units matched 22 functions, including the full
common-action, Practice and HUD effect switch envelopes. All 6,796
normalized native bodies matched the previous link; both recovery
calls and both HUD vtable routes retained their targets. Emulation
checked 27 cases per image with the final effect spawn intercepted:
both normal sides, Story filtering, all five orb rows, and notification
before the restored capacity is stored. Wine matched Alice's crush and
repair on the same frames, with both effects at (485, 438). Of 2,649
common snapshots, one original sample repeated the previous frame's
state; the next frame agreed again. See
`build/semantic/spirit-orb-recovery-*`.

### Border escape leaves guard, not hitstun

The command builder matches two D presses in the last 15 samples and
sets bit `0x20` at `Character+0x724`. The live history stores press
edges, not held D; the matcher checks the ABCD mask, so an A+D sample
does not count as D alone. The roster dispatchers route grounded
input to `CharacterEx::try_ground_border_escape` (`0x00493B40`) and
airborne input to `try_air_border_escape` (`0x00493C50`).

The first gate accepts ground guard actions 150–157. Down-back
requests the back jump (222); straight down and down-forward both
request the vertical jump (220). The forward jump action 221 exists
but neither gate dispatches it. With no down input, forward requests
223 and the remaining directions request 224. The air gate checks
action 158, the successful airborne guard produced by
`resolve_guard`, not an air hit reaction. It requests 226 for forward
and 225 otherwise.

Both gates test the sampled opponent spell-action byte at `+0x75A`
(600–689) and require at least one 200-point spirit orb unless the
weather is Sunny. They reset input history before setting the action
and break one orb after setting it, except in Sunny. The normal
high-jump commands are separate.

Twenty affected units matched 29 functions, including all fifteen
input policies and the shared guard resolver, action entry, and spell
latch envelopes. The native link kept all 6,796 normalized bodies and
the 30 roster call edges. Emulation checked seven DD histories, five
spell-action boundaries, and 28 escape decisions per image. It ran
the real history refill and orb deduction, intercepting the virtual
action setter and HUD cue. In Wine against the CPU, both images took
two D presses seven frames apart, entered action 224 from a ground
guard, and lowered the spirit cap from 1,000 to 800. The air gate
and Sunny waiver were checked in emulation. See
`build/semantic/border-escape-*`.

### Air dashes and flight share a limit

`try_air_dash_forward` (`0x004940E0`) and `try_air_dash_back`
(`0x004941D0`) read the absolute double-tap flags relative to facing.
`try_start_flight` (`0x004942C0`) instead needs a held D and a
direction; it seeds action 214's steering angle in `work_float_1`
(`+0x740`). Action 214 then steers and consumes spirit in its update,
separate from the command's use of the aerial allowance.

All three commands reset history, increment `air_action_count`
(`+0x47F`), and then set the action. Each input policy allows two
starts, or three when its fighter weather is Wind and Rain. The air
dash gate blocks repeats until sequence 2, except that Yuyuko's back
dash permits sequence 1. All three share the rising-height check:
with positive vertical velocity, position Y must exceed 100. The
common movement update (`0x0045AF60`) clears the byte at or below
the stage surface; initialization and some special action paths
also clear it. Border escape does not spend this allowance.

Nineteen scoped units matched 27 functions. The scoped native link
retained all 6,796 normalized bodies and the same PE section bytes;
all 45 roster call edges still reached the three intended gates.
Emulation ran 40 aerial dispatch decisions and three surface checks
per image with PAT lookup and the action setter intercepted. Wine
Practice executed an upward flight (214) and a forward air dash
(202) in both images; each spent one start and reset it on touching
the ground. Back dash and the third Wind and Rain start were checked
in emulation. See `build/semantic/air-movement-*`.

### Fighter frames separate attack input from the skill and card lock

The 15 dispatchers read the signed current window from the active
`PatGroup` at `+0x12`, not from the destination action's threshold at
`+0x10`. Object collisions read `+0x12` as a rank from the prepared
sequence, so the shared field is `input_window_or_clash_rank`.
Both input bits come from the collision frame's `state_flags` at
`+0x4C`. Bit `0x20` admits both movement and attack processing;
`0x200000` admits movement and direct action requests without
opening the attack branch. It bypasses some movement thresholds,
not all of them.

`Character::skill_and_card_lock_frames` (`+0x4B0`) is a signed
short. A nonzero value skips the skill-motion and card branch but
does not block normal attacks, movement, or direct action requests.
The timer update at `0x0045E500` decrements positive values only,
after the opponent-time-stop and hit-stop exits. The shared update
at `0x00476D10` clears it if either fighter's health has reached zero.
The direct writers found in the target only clear or decrement it;
no path that sets a positive duration was identified. The adjacent
`+0x4B2` weather seal has its own writers and consumers.

The 24 scoped units matched 29 functions, including the PAT loader
and all 15 input policies. All four PAT loader exception-region
pairs matched. The scoped native build retained all 6,796 normalized
bodies. The only raw differences were an import-order swap and four
call displacements; resolving the thunks confirmed the same imports.
Emulation covered 18 dispatch decisions, six countdown decisions,
and four health-branch snapshots per image. It intercepted PAT
threshold and card helpers and the action setter. See
`build/semantic/skill-card-lock-*`.

### Blue Sky tracks skill cancels in roster-specific latches

The shared update at `0x00476D10` writes 1 to all five latch
bytes (`CharacterEx+0x754..+0x758`) outside Blue Sky or under a
positive weather seal. In unsealed Blue Sky, it clears the bytes
outside actions 500–599 and leaves them alone within that range.
A motion skill can bypass its destination window only from
500–599 with the selected latch clear. The usual spirit and
collision checks still apply. On dispatch the policy writes 1
before resetting history, even if the ordinary window already
allowed the skill.

The latches are not fixed motion slots. Reimu's 236 uses slot 0;
Sakuya's 236 uses slot 2. Patchouli alone uses slot 4 (421).
Aya's airborne 421+B is asymmetric: it tests slot 2 and writes
slot 3 for action 567. The typed members keep those roles separate.

Seventeen affected units matched exactly, including all 15
input policies and the shared weather switch. The scoped native
relink retained all 6,796 normalized bodies and identical PE
section bytes. Emulation ran 13 weather/reset observations and
33 command decisions across Reimu, Sakuya, Patchouli, and Aya per
image. It used the real latch writers and history reset with
destination threshold lookup and the action setter intercepted.
In Wine Practice, both images switched to Blue Sky, set slot 0
when Reimu entered action 500, and cleared it one tick after
returning to idle. The actual window override was exercised in
emulation. See `build/semantic/blue-sky-cancel-*`.

### Skill and spell card cancels stack as separate combo modifiers

The attacker accumulates a mask at `Character+0x491`. At an
active PAT window of 10 or more, the motion-skill branches set
bit `0x08` after resetting input history;
`dispatch_spell_card_action` (`0x00493D00`) sets bit `0x10`
before setting the action and resetting history. The spell
helper selects an action; it does not itself spend the card.
Guard crush sets `0x04` and the counter-hit path sets `0x20`.

The two hit scalars, `0x0045B4A0` and `0x0045B600`, read
the combo owner's mask. Guard crush contributes a 0.8 factor.
Each cancel bit contributes its own 0.85 factor, so both apply
when both bits are present. Counter hit uses a separate hit path,
not a factor in these scalars. The lowest two bits also scale
by 0.8; their PAT producer semantics remain to be traced.

When the hit count changes and the mask increases, the HUD update
(`0x0046AC30`) appends slots from the low six bits of the numeric
difference, not XOR. The label loader (`0x0046A8C0`) maps skill
and spell card cancels to slots 3/4 and design IDs 2100/2101.
Guard crush and counter hit map to slots 2/5 and IDs 2105/2102.

Twenty-seven scoped units matched 37 functions. The generated label
deque append and growth bodies matched independently (101 and 341
bytes). The native link retained all 6,796 normalized bodies;
the roster card edges reached the same action IDs, with 160 original
and 164 native call sites because some original cases share calls.
Emulation checked both producers at windows 9–11, the two hit scalars,
and ordered HUD updates and layout in both images. It intercepted
destination lookup, action assignment and the final draw call.
The Komachi–Alice Wine replay matched all 1,654 common frames,
including live skill-cancel and guard-crush bits. It did not reach
a spell card cancel or enqueue a label; those boundaries were
checked in emulation. See `build/semantic/combo-modifier-*`.

### PAT modifiers apply after the hit that adds them

The fighter PAT loader (`0x00461B70`) reads a word starting at
`PatRecord88+0x48`, then separately reads the byte at `+0x49`.
The latter is `owner_combo_modifier_bits`. The general hit
resolver (`0x0046BF80`) ORs the whole byte from the *prepared*
record into the credited fighter's mask after computing the hit
quantity. Even if the source fighter and credited fighter differ,
the credited fighter gets the bits. A new low bit does not reduce
the hit that awards it; it affects later hits in the same exchange.

The general hit path starts a new exchange when the defender is
outside hit reaction and its exchange hold is zero. The reset
(`0x0046B350`) clears the credited fighter's combo fields, then
clears only that side's HUD queue and reported mask. The HUD
compares its reported mask with the live mask only when the hit
count changes; a lower mask does not clear the existing labels.

Wine loaded identical nonzero modifier data in 752 Reimu–Marisa
PAT records: for example, Reimu 304 supplies bit 0 and 302 supplies
bit 1. Combo totals, masks and queue snapshots matched across all
1,313 common replay frames. The two HUD slots map to IDs 2103/2104,
but the fixture did not land either low-bit attack, so it did not
show their artwork. The individual bit names remain open.

Ten scoped units matched 14 functions, including the 3,885-byte
loader and 1,579-byte hit resolver. The loader's four exception-region
pairs and the generated 104-byte label deque tidy matched.
The rebuilt link retained all 6,796 normalized bodies. Emulation
compared 12 hit paths per image, including four real resets:
each freed the selected side's label blocks before its table
and left the other side alone. It intercepted the frees and hit
visuals. See `build/semantic/combo-pat-*`.

### Hit damage and chip use the prepared frame; scripted damage uses live state

The PAT signed word at `+0x1C` is base hit damage. The general
fighter hit scales it and truncates the result; damageable
projectiles and objects use the raw word. The word at `+0x20`
is base guard chip damage. Both guard branches scale it with the
same prepared-health and prepared-frame inputs as the ordinary hit,
then keep a live defender at or above 1 HP. The spirit cost is
a separate PAT word.

`calculate_prepared_damage_scale` (`0x0045B600`) reads the
collision snapshot's health and frame flags. `calculate_live_damage_scale`
(`0x0045B4A0`) reads current health and the current collision frame.
Scripted throws and spell actions forward explicit HP damage to
`0x0046C5B0`; the caller chooses whether to apply the live scale.
That path updates HP, combo totals and the defender's card gauge
from the applied damage. Ordinary hit resolution instead gets the
attacker's card award from PAT `+0x32`; guard awards use `+0x34`.
The PAT `+0x1E` word sets the per-thousand combo-rate factor for
subsequent hits, independently of these awards.

Nine affected units matched 15 functions; only the forwarded unit
needed a retry after a missed local rename. The PAT loader's four EH
pairs also matched. The native relink retained all 6,796 normalized
bodies; six roster call sites still reached the forwarding wrapper,
and the hit and two guard paths still selected the prepared scalar.
Differential emulation checked 26 outcomes per image with conflicting
live and prepared inputs, including chip clamping, independent card
awards and scripted damage with scaling both on and off. The
Komachi–Alice Wine replay matched all 1,510 common frames from the
first prepared snapshot onward, including 36 HP drops during hit
reactions. The raw trace differed only in one fighter's prepared
health before collision wrote it. The sampled replay did not reach
chip or scripted damage; those paths were checked in emulation.
See `build/semantic/pat-damage-*`.

### Collision applies healing and card drain after both sides resolve

The collision phase (`0x0046DFF0`) clears the two per-side
totals at `+0x74` and `+0x7C` before collecting candidates.
Hits and chip add healing to the credited fighter's side; card
drain goes to the defender's side. Each outcome contributes a
signed short to an int total. After resolving both attack lists,
the phase processes side 0 then side 1, healing before draining
on each side. The total is tested for zero before narrowing to
a signed short. The entries remain until the next pass clears
them.

Heavy Fog heals for half the computed hit or chip damage, before
HP clamping. The phase skips a recipient whose HP is nonpositive
and caps healing at maximum HP. Snow queues half the hit's card
award as drain instead of giving the defender its usual card
credit. On guard, matched
stance uses half the adjusted guard award as the drain basis;
wrong stance and crush use half the raw guard award. Card drain
still runs against a defeated fighter, but the gauge reducer
skips Story opponents and spends at most one front card.
Scripted damage heals its credited fighter immediately instead
of using the collision totals.

Eight scoped units matched ten functions, including the complete
1,452-byte phase and the guard/weather switch data. The native
link retained all 6,796 normalized bodies and identical section
bytes. Emulation checked five full phase runs with synthetic
candidate outcomes, including ordering, signed narrowing and
defeat, and separately ran the real hit, guard, scripted and
weather paths. In Snow Practice, the original and rebuilt games
both drained ten card points on a 200-HP hit, spent one card
from a five-card hand, and left 490 charge. See
`build/semantic/collision-transfer-*`.

### Projectile reflection changes combat credit, not ownership

`AttackObject+0x168` points to the spawning manager's fighter, which
also supplies the move resources. `+0x16C` is `credited_fighter` and
`+0x170` is `opponent`.
Reimu's spawn (`0x004938D0`) acquires from its own manager before
storing these links. It takes the credited fighter from the call and
copies that fighter's opponent. A projectile can spawn children in
its original manager while passing along its current combat credit.

`try_reflect_object` (`0x0046C9E0`) reverses facing, copies the
reflector's credit and opponent, and increments both reflection
counts. It does not move the projectile, its resources, or its
parent link to another manager. Both damage scalars still use the
spawning fighter's attack and Hail multipliers, but take combo rate
and modifiers from the credited fighter and damage-taken state from
its new opponent. Combo, card gain and healing also use the credited
fighter. The per-object time-stop gate at `0x004937D0` reads credit;
the manager's earlier gate still reads the spawning fighter's opponent.
Collision (`0x0046DFF0`) collects into lists by credited side before
reflection. The ensuing fighter pass keeps those lists and their
targets; only the next collection uses the new side.

All 18 scoped units matched (55 functions), including the collision and
Tenshi object switch data and both spawn implementations. Character
constructor cleanup and unwind matched 194 and 140 bytes. The native
relink retained all 6,796 normalized bodies despite address changes.
Differential emulation exercised reflection, both scalars, the update
gate, and the manager's split-credit spawn with allocation intercepted.
Two actual collision passes (with test boxes and a tracing fighter
resolver) took the old-side route and then the new-side route. The
Youmu–Marisa Wine replay matched all 1,542 common frames of object
lists and fighter links. It saw action 899's immunity and action 810's
reflector flag, but no successful live reflection. See
`build/semantic/reflected-credit-*`.

### Pooled objects unlink relatives without destroying them

The roster spawn records the parent at `+0x34C` and appends the
child to the parent's deque at `+0x350`. Neither pointer owns the
other object. Reimu's `CharacterObjectEx` destructor (`0x00493110`)
removes itself from the parent's deque if present, then clears each
remaining child's parent pointer. It destroys its deque and passes to
`CharacterObject` for the copied spawn words and trail renderer. The
children can still be active; their own updates decide how to respond
when the parent is gone.

The tracked list borrows live objects from the handle pool. The
update-and-prune body (`0x0058BE10`) calls the update before testing
`active` for zero. It releases the handle before removing the list
node. The shared release (`0x0056D8F0`) compares the token's high-word
generation to the slot's current entry, then clears the entry,
invokes the destructor without deallocating the object, and pushes
the slot at the back of the free list. Reimu's acquire (`0x00493340`)
reuses that end of the list, reconstructs the object in place, and
issues the next generation, wrapping 65,535 to 1. The constructor
starts the reused object active with no parent. Roster and effect
acquirers that use a word view now share `ObjectPoolHandle`; the
weather acquire path retains its byte-copy spelling.

Nine scoped units matched 104 functions. The 18 changed acquisition
bodies reproduced their two shared target cleanup regions (63 code and
60 unwind bytes each). The native relink kept all 6,796 normalized
bodies. On both images, emulation confirmed stale-token rejection,
LIFO reconstruction with a generation wrap, and both orders of
parent–child destruction. The release probe intercepted the virtual
destructor to verify generation clearing and the non-deleting flag;
a separate probe ran the actual relationship destructor and checked
which deque allocations it freed. See `build/semantic/object-pool-link-*`.

### Object clash results distinguish interruption, overpowering and resistance

`resolve_object_clash` (`0x0046CA80`) is the writer of results 4, 5,
and 8 at `AttackObject+0x180`. Overlapping hurt boxes trigger signed
comparisons of the prepared PAT groups. Equal nonzero ranks interrupt
both objects (4); unequal nonzero ranks interrupt the lower-ranked
object and mark the other as resisting (8). A rank-zero object can be
overpowered (5) when its peer has a nonzero rank. With both ranks zero,
the lower fallback takes 4, or both take 8 on a tie. Result 8 is not an
outright win. Mixed-rank fallback branches can leave one object alone.
In the left-nonzero branch that writes only a left interruption, its
new hit count comes from the right object's prepared count. The normal
writes subtract one from the recipient's own prepared count, not its
already-modified live count.

`CharacterObjectEx::count_recoverable_clash` (`0x0064CD00`) increments
`clash_count` at `+0x386` only for 4 or 8. It restores one hit and clears
the result unless a positive limit has been reached, in which case it
returns true without restoring or clearing. The result itself does not
destroy the projectile. Roster actions handle it separately: Marisa's
action 800 retires immediately on 5, while 4 and 8 enter the action's
normal update.

All 34 scoped units matched (52 functions), including all 15 roster
object switch envelopes and the action-entry resets. The native link
retained all 6,796 normalized bodies and the same 101 helper call
sites across 14 roots. Emulation compared 11 clash routes, seven
counter decisions and the three results at Marisa's action-800 entry.
The Reimu–Marisa Wine replay agreed on 1,319 common frames, including
43 with result 4 on action 800; results 5 and 8 and the counter limit
were covered by emulation. See `build/semantic/object-clash-result-*`.

### Reversal contact is not a normal hit confirm

`try_reversal_contact` (`0x0046C8A0`) pairs the attack's prepared flag
at `PatRecord88+0x50` with the defender's live frame state at `+0x4C`.
The pairs are `0x2000/0x8000`, `0x4000/0x10000`, `0x8000/0x20000`,
and `0x10000/0x40000`. The first three have neutral A/B/C names;
the fourth marks the projectile contact channel in the sampled PATs.
That contact tag is distinct from `PatProjectile`, which the resolver
uses for immunity. After a valid overlap and the immunity checks,
a matching pair writes result 3 to both objects and clears the overlap
extents before the graze, guard, or damage paths. It spends no hit and
sets no hit stop.

Loaded Reimu action 550, sequence 0 frame 3, enables all four windows.
Youmu 530/531 and Sakuya 565/566 open A/B/C only. In the action roots,
Reimu clears result 3 and advances; Youmu also restores a hit; Sakuya
spawns object 818 and requests 60 frames of time stop. Ordinary
attack-confirm cancels exclude result 3, and CPU preparation does not
roll a new cancel decision from it.

Two scoped replays matched 64 functions in 52 units, including the
reversal roots' full switch payloads and the input/CPU consumers. The
fighter and effect PAT loader unwind regions matched. The native relink
retained all 6,796 normalized bodies and identical PE sections. Both
images agreed in emulation on all 16 individual flag pairs, seven
resolver routes, six reversal-entry decisions and four dash-cancel
checks. The loaded Reimu–Marisa PAT rows matched in Wine; the replay
was a data check, not a live reversal. See
`build/semantic/paired-pat-contact-*`.

### Grazed projectiles can recover a hit; damageable objects lose live health

`try_graze_attack` (`0x0046C7F0`) spends one hit from the projectile's
prepared count, sets its result to 6, and increments the defending
fighter's graze total at `+0x4A6`. The projectile's separate counter
at `+0x384` advances only if its action handles the graze.
`CharacterObjectEx::count_projectile_graze` (`0x004963A0`) returns
true at a positive limit without restoring a hit or clearing the
result. Otherwise it restores one live hit and clears the result so
the projectile can hit again. The helper does not change the fighter's
total. Actions that count a graze inline use the same result code.

`try_damage_object` (`0x0046C930`) checks the target's live PAT damage
flag and attack-box overlap. It sets result 9 and hit stop on the
attacker, then subtracts the prepared frame's signed base damage from
the target's live health. It does not write a hit result to the target.
The object pass checks eligibility once per attacker and tries
reflection before damage. Each accepted target uses the same prepared
hit count, so the attacker can damage another target even when its
first contact leaves zero live hits. Reimu object 804 slows on result
9 as it does on a fighter hit. Alice object 805 instead reads its own
health and takes the fall sequence below -500, not at -500.

All 22 scoped units matched (40 functions), including the roster
switch payloads. The native link retained all 6,796 normalized bodies
and the same 261 graze-helper call sites across 13 roots. Emulation
compared graze eligibility and limits, multi-target and same-side
object passes, reflection priority, and the Reimu and Alice action
responses. The Komachi–Alice Wine replay agreed on 1,717 common
frames, including result 9 from Komachi object 810 on the frame when
Alice objects 825 and 810 fell from zero to -800 health. The
Reimu–Marisa replay agreed on 1,296 common frames and showed result
6 and projectile graze-counter increments on Reimu objects 801 and
810. See `build/semantic/graze-object-damage-*`.

### Hit-confirm state can come from an action script or from collision

`resolve_general_attack_hit` (`0x0046BF80`) writes result 1 when the
defender's reaction meter reaches 100. It clears the meter and exchange
hold before selecting the usual hit reaction. Result 7 means the hit
stayed below that threshold: the meter survives, the exchange hold is
set to 20 frames, and the defender normally keeps its facing and
current action. Both paths still deal damage, spend a hit and update
hit stop and combo credit. A lethal result 7 can still turn the defender
and request a defeat action. Result 2 records guard contact in matched,
wrong-stance, forced-without-reaction and guard-crush paths; it does not
by itself distinguish those reactions.

Result 1 is also a hit-confirm token that a move can set on its own.
Reimu's action 400 writes it while spawning object 800, before any
fighter collision. Practice runs of both images reached result 1 at
sequence 2, frame 1 with both fighters still at 10,000 HP and no combo
credit. The enum names the code, rather than implying every consumer
observed a physical hit. Zero means no recorded result; boolean tests
and direct clears still use the field's zero value.

The 49 scoped units matched 50 functions, including the guard switch
and the affected roster switches and relocations. The scoped native
relink retained all 6,796 normalized bodies. Differential emulation
checked six hit cases, including the 99/100 boundary, PAT resistance,
and a lethal hit below threshold. Four complete guard routes reached
the same result 2 while retaining their different actions, spirit and
presentation effects. See `build/semantic/fighter-contact-result-*`.

### Horizontal push is stored on the fighter whose opponent will move

`Character+0x6AC` is `outgoing_push_x`. The position integrator
(`0x0045AE30`) adds the **opponent's** value to the receiver's own X
velocity and body-overlap correction, then applies the receiver's facing
and horizontal movement scale at `+0x4DC`. Vertical integration uses
`+0x4E0` and the fighter's own Y velocity. Komachi's objects can lower
the horizontal multiplier without changing the stored velocity. Only
the default vertical multiplier has a confirmed writer.

The active battle pipeline runs action and object updates before body
collision (`0x0046CCA0`). Physics (`0x00464780`) integrates both fighters
before transient maintenance clears their outgoing pushes and resets the
scales to one. Body collision calculates coupled motion with the same
opponent contribution, but still uses uncoupled motion for ordinary
approach tests. It latches the battle-array slot that first reaches each
wall. `0x006E7B6C` is the left-wall slot (`x <= 40`, classifier +1);
`0x006E7B6D` is the right-wall slot (`x >= 1240`, classifier -1). A
second fighter cannot take the latch while the existing slot stays at
that wall.

In common reaction action 50, a wall reaction publishes three quarters
of the remaining horizontal speed only when `contact_was_nonprojectile`
(`+0x490`) is set. The candidate resolver writes that byte after admitting
the overlap but before reversal, graze, guard or damage, so it is not
proof of a damaging melee hit. Skills and objects also write outgoing
push away from walls. River Mist writes the peer's slot for the current
fighter to consume; its signed adjustment drives idle fighters toward
480 units of separation, with a maximum of three units per fighter per
tick.

All 20 affected units matched (26 functions), including the changed
roster switches and the wall-slot relocations. The scoped native link
kept all 6,796 normalized bodies. Original and rebuilt emulation matched
position integration, the two-fighter consume-then-reset order, wall
latching, contact gating and River Mist's sign and clamp. In Wine
Practice, both idle fighters followed the same positions on all 178
shared River Mist ticks as their gap widened from 320 to 475.522.
See `build/semantic/fighter-outgoing-push-*`.

### The stage surface blocks horizontal movement at the destination column

`Character::stage_surface_blocks_x_move` (`0x00435950`) reports whether
`position_y + 5` is strictly below the height at `position_x + delta_x`.
The check samples only the destination. The physics integrator uses the
old Y for this check, then integrates Y and clamps it to the surface at
the resulting X. Ordinary body separation checks each fighter's
proposed X independently. `0x00435DC0` is instead an inclusive floor
predicate at the object's current position.

The height table at `0x006FA898` has 1,280 world-X columns. For in-game
coordinates, reads round to the nearest column and clamp to 0–1279.
`Environment` fills
(`0x00434EE0`) truncate both endpoints and include the last column.
Pair initialization and Story Continue clear the entire table. Tenshi's
960–962 terrain segments write their 160-column bands. In 961, the
object publishes its current Y before moving toward the owner's target;
when the terrain is deactivated it falls, preserves the descending
height in the owner's slot, and clears the band before retiring. In 962,
it publishes the owner's height directly. The owner's eight values are
not the collision table.

The adjacent `Character+0x6A8` is now `unknown_float_6a8`: its only
observed direct access is the zero store at `0x004602DD`. The position
integrator applies the X correction at `+0x6A4` but has no corresponding
Y correction. Ten scoped units (19 functions) matched, including the
Tenshi switch envelope and table relocations. The rebuilt PE retained
all 6,796 normalized bodies. Original/rebuilt emulation covered table
bounds, the five-unit threshold, body separation and 961/962 terrain
publication; only animation advance was stubbed in the object probes.
See `build/semantic/stage-surface-clearance-*`.

### Komachi reads the low byte of the shared floor predicate

All five Komachi object calls now use `AnimationObject`'s int-returning
predicate (`0x005F9310`) and explicitly test the low byte. The target's
`test al, al` does not require a separate byte-returning member or a
native linker alias. The expression tests current Y at or below the
surface and strictly negative Y velocity; it reads no previous pose.

The separate fighter helper at `0x00473DD0` takes no action at or below
floor level. Above it, a gap of at most five units or action 98/99 snaps
Y down without changing action. A larger gap requests action 71 in
50–149, 704 in 700–799, or 9 otherwise. Emulation matched both
predicates and the three request routes, with the virtual `set_action`
call intercepted. It also exercised both outcomes at each of Komachi's
five real call sites. The strict comparison covers the shared helper and
Komachi's entire 28,520-byte object switch envelope. Removing the alias
lets the native LTCG link pass the receiver in ESI rather than ECX; the
predicate and its 21 native callers change in the normalized comparison.
In Wine, the rebuilt Komachi–Alice replay matched 1,675 common frames
against the original trace. The five specific object branches were
verified in emulation, not in that replay. See
`build/semantic/fighter-ground-transition-*`.

### A dash can carry momentum into a later action

`Character+0x47E` is `carry_dash_momentum`, not a landing-only flag.
The shared action initializer (`0x00477830`) sets it for forward dash
200 and forward ground border escape 223, even though entry zeros the
velocities. Reimu's updates refresh it during those dashes; Suika also
sets it during backward dash 201 and backward ground border escape
224. Keep the signed byte and the different nonzero and positive tests.

When the flag is set, selected idle, jump and attack entries skip the
velocity reset. Reimu's 302 entry can keep the velocity and clear the
flag in the same call, so the flag is not an alias for nonzero speed.
Reimu's 204 brake subtracts 0.75 per update; landing exactly on zero
leaves the flag alone until the next negative step or animation end.
A dash jump (212) keeps the flag during startup and clears it when the
launch replaces the carried velocity with `(9, 15)`.

All 34 affected units matched, with the fighter switch envelopes and
relocations; the native link kept all 6,796 normalized bodies. Emulation
covered shared entry, Reimu's normal entries and brake/launch paths,
and Suika's backward writers. In both Wine Practice runs Reimu braked
through the same fourteen moving ticks and cleared the carry on the
212 launch. The manually timed jump request landed one dash tick
apart. See `build/semantic/fighter-dash-momentum-*`.

### Ground dash permits a backward-only window bypass

The shared `Character::try_ground_dash` (`0x00493F90`) accepts a
facing-relative double tap, or D held with horizontal input and no
vertical input. It tries forward dash 200 first. The forward branch
rejects action 204 and always checks the destination's PAT threshold;
the backward branch can bypass its own threshold when the current PAT
frame supplies the movement override. From attacks (300 and up), both
branches require a nonzero result other than reversal contact (3).
The helper reseeds the packed input history before setting the action.

Yukari's own gate (`0x0058C170`) differs after entering backward dash
201. It selects sequence 4 only if the wall classifier equals her
facing: left wall while facing right, or right wall while facing left.
Sequence 5 then moves her to the opposite wall and samples ground Y
there. An interior back dash starts at sequence 0. The caller checks
for ground before dispatch; the dash helper does not recheck height.

All 20 affected exact units matched (28 functions), including Yukari's
switch envelope. Original/rebuilt emulation checked both gates and the
wall decision, with PAT lookup, history reset and virtual action and
sequence changes intercepted. In Wine Practice, both builds started the
interior back dash at x=475.5 and sequence 0. Starting at x=40, both
entered sequence 4, advanced through sequence 5, and reached x=1240;
all 22 wall-relative sampled frames through the move matched. Naming
sequence 5 after that observation left all native PE sections unchanged.
See `build/semantic/ground-dash-gate-*`.

### Starting guard checks opponent-relative input, not facing

`Character::select_guard_outcome` (`0x0045E120`) tests horizontal input
against the opponent's current X, not the incoming projectile or the
fighter's facing. Outside guard/recovery (150–199), a neutral axis or a
positive product of axis and opponent displacement rejects guard. At
exactly equal X, either nonzero direction passes. `+0x4ED` bypasses only
this check; its only direct writer found is the battle-init zero store
at `0x004604F7`. It does not bypass PAT or guard-disable checks.

An unbound Practice dummy clears its axes before trying to start a
guard, then synthesizes input only if `dummy_guard_start_allowed` is
positive. The separate After Hit policy at `0x00428260` arms the latch
during hit reaction, clears it in guard/recovery or when both fighters
return to ordinary movement, and otherwise preserves it. A dummy
already in guard/recovery can select a stance without consulting that
latch or rewriting horizontal input. A non-Practice unbound fighter
synthesizes guard input on a roll below 70 or 95 at difficulty 0 or 1,
and unconditionally at other values; a failed roll leaves existing
axes intact rather than forbidding guard.

All eight scoped units matched (15 functions), including the Practice
switch tables and guard dispatch. The native link retained all 6,796
normalized bodies. Emulation checked 42 guard decisions and 13 latch
updates, intercepting only the RNG. In Wine After Hit Practice, each
image recorded 176 armed hit-reaction ticks and cleared the latch on
return to neutral; that run did not reach a subsequent guard. See
`build/semantic/guard-direction-*`.

### Guard reaction actions use the attacker's prepared PAT offset

`resolve_guard` (`0x0046D830`) adds the prepared frame's signed
`reaction_action_offset` (`PatRecord88+0x48`) to the standing (150),
crouching (154), wrong-standing (159) or wrong-crouching (163) action
base. Neither the airborne reaction (158) nor the ground/air crush
reactions (143/145) use that offset. A forced guard normally changes no
action; if it crushes, the floor check selects 143 or 145.

For ordinary hits, `resolve_general_attack_hit` (`0x0046BF80`) uses the
ground override (`+0x38`) when present, otherwise the grounded fallback
action base and offset. The airborne action (`+0x36`) is also used on
terminal hits; a terminal request for 70 becomes 71. The counterhit boost
adjusts the hit resolver's local offset, not the prepared byte.

All eight scoped units matched (nine functions), including the guard
switch data and both shared action roots. The PAT loader EH regions
(123 and 92 bytes) and three generated vector EH pairs also matched.
Both images agreed on thirteen guard routes and five hit selectors in
emulation, including a negative offset and terminal remapping. The
native link retained all 6,796 normalized bodies. See
`build/semantic/pat-guard-reaction-*`.

### Scanner categories closed — 2026-12-22

Changes:
- Types carry their RTTI names (`CRenderer`, `CCriticalSection`,
  `CharacterFrameData`, `PatternData`, the `CDPP_*` packets and others).
- Offset-named members became role names, or `unused_`/`unread_` names where
  the target only stores them. Dead layout views (`UiPrimitives.hpp`,
  `CharacterObjectRuntime`, `PointerBlockDeque`, `ShortTree`, the old fixed
  battle-setup slot) were removed.
- `network/NetworkProtocol.hpp` names the transport and session opcodes.
- `report-semantic-debt.py` ignores layout-assertion names and Windows SDK
  names, and lists three required overlays with their reasons instead of
  counting them. Only the link bindings remain counted.

`std::deque::empty()` does not reproduce the control-queue test in
`ScenarioCommandUpdate.cpp`; it keeps a length read through
`ShortDequeLayout`. Folding `CollisionGeometryObject` into `AttackObject`
differs by one SIB byte, so that view also remains.

All 810 replayed units matched. `gpt-web-collision-geometry-preparation` hashes
its anonymous namespace from the source path, so it matches only in the main
checkout, not in a temporary worktree.

### Common fighter actions and temporary locals — 2026-12-22

`FighterStanceAction` names actions 0–10 from the movement, landing and event
code: stand, the three crouch phases, walking, the three jumps, falling and
landing. Fighter action states, event bridges and input policies use the names.
Object, skill and spell actions keep their numbers: each family numbers its
own PAT keys.

`FighterCommonActionState.cpp` lost its decompiler temporaries. Each fold was
accepted only when the unit still matched. The object action headers dropped comments about call views that no longer
exist.

### Spawn parameters are floats; Youmu action-state locals — 2026-12-22

The spawn family (`spawn_owned_object_via_manager`, the manager's
`spawn_object` and both related-object helpers) takes `const float *`: the
words are copied into `spawn_params`, a float array. The copy is a `memcpy`,
so code generation is unchanged, and about 2,300 `reinterpret_cast`s went away.

`YoumuActionState.cpp` no longer has `vNNN` locals. Spawn parameter arrays are
named after the object they feed (`object815_params`). Moving them into their
`case` blocks changes the stack layout for most of them, so they stay at
function scope.

### Link bindings and the client delay method — 2026-12-22

An empty alias table leaves 19 unresolved symbols in the native link. All are
identical-code folds in the original linker or listed call views, so the
scanner records them with their reason; a new binding is still counted. Three
`EffectObject`/`WeatherEffectObject` aliases resolved without help and are gone,
as are the compression and stage-surface aliases, which the source now calls
by their real names.

Client vtable slot `+0x34` points straight at `0x0044E9E0`. The function that
sends the delay packet is therefore `CNetworkClient::update_delay` itself; the
separate `send_delay` and its forwarding override were removed. The native
vtable audit reports 0 wrong and 0 unpaired slots.

### Named branch labels and native replay check — 2026-12-22

The 44 `LABEL_N` targets in the Youmu and common action states are named after
the action and the step they start, or removed where nothing jumps to them.
Every function that differs between the native link and the pre-cleanup link
either has an exact unit or only calls an aliased body directly. Five recorded
replays (Reimu, Marisa, Youmu, Komachi, Alice, Remilia, Sakuya, Suika) played
through the original and rebuilt executables with silent audio; no compared
frame differs.

The native link had been broken since `f9b1ba46` renamed the background list
without updating two sources outside every exact unit; the type-name commit
`3edd7c5f` fixed it. Relink after header changes: exact replay does not compile these.

### The overlay menu stack and the uncalled scene hook — 2026-12-22

The "UI selection" state is the stack of menus drawn over a scene.
`set_menu_stack_suspended(1)` records the current depth as suspended, so only
menus pushed later are shown; `(0)` restores them and calls the top menu's
`on_resume` (vtable slot 1), which returns `g_scene_mode` to 22.
`g_ui_menu_close_pending` is set when a menu's `update` returns false; the menu
is popped once the confirm and cancel buttons are released.

`IScene` slot 3 has no caller in the recovered code; CTitle and
CSelectScenario implement it empty. It is named `uncalled_scene_hook`.

### Effects keep a pointer to their emitter — 2026-12-22

`EffectObjectBase+0x164` holds the `AnimationObject` that emitted the effect,
not an `int`. `AnimationObject::emit_effect` passes `this`; battle setup calls
`forget_effect_emitter` (manager vtable slot 8) for the second fighter, which
clears matching pointers. The byte that `spawn_effect` calls `layer` is the
effect's render layer (`render_layer`), so callers' trailing `1` and `-1`
draw in front of or behind the fighters.

### Raw offsets behind accessor macros — 2026-12-22

The scanner missed offsets passed to accessor macros. Sixteen input policies
read `position_x` of the opponent through `FIELD(unsigned char *, 0x170) +
0xEC`, and the Aya and Reimu CPU policies read its health and position through
`PEER(t, o)`. All now use `attack_state.opponent`. The other copies of these
macros, and every other macro nothing expands, were removed. The scanner now
reports macros that add an offset to a byte pointer.

### Fighter action ranges — 2026-12-22

Hit resolution picks the reaction entries: a grounded standing target takes
`50 + offset` (`56 + offset` when the attack sets attack flag bit 0), a
crouching one `62 + offset`, an airborne one the frame's air action (70 by
default), and 71 is the launched variant. `offset` is the attacker's prepared
PAT offset, raised by one on a counter hit. Frame state bits 1 and 2 are the
standing and crouching postures that choose between these families.

The fighter ranges now have names: hit reactions 50-149, guard 150-158,
cancels that need a connected attack from 300, skills 500-599 and spell cards
600-689. VC8 compiles `> 49` and `>= 50` differently, so each comparison keeps
its operator and spells the old constant as an enum expression.

### Character action numbers — 2026-12-22

The game's own card tables give the action numbering. A skill action is
`500 + 20 * slot + 5 * variant` plus its B/C and ground/air form, where skill
card `100 + 4 * variant + slot` (5 for Patchouli) selects the variant; every
input policy follows this. Spell card `200 + n` runs action `600 + n` or
`650 + n`, and story record `4 * spell + difficulty` selects the story
patterns. Projectile object ids take the name of the move that spawns them.
The names and their Japanese originals are in [ACTION_IDS.md](ACTION_IDS.md).

The same pass found that the input policies' `UP` macro tests
`input_vertical > 0`, which is down (2A, not 8A); it is now `DOWN`.

Follow-up actions, reactions 72-149 and a few object ids were still numeric at
this point; later sections name those with a table entry or caller behaviour.

### Scene ids, battle phases and frame results — 2026-12-22

`CSceneManager::create_scene` defines the scene numbering
([SceneIds.hpp](../src/engine/SceneIds.hpp)); scene `update`, the enter and exit
hooks, the network peer scene and the menu request in `g_scene_mode` all use it.
No class is built for 4 or 7, although the title's enter hook lists 4.
`g_next_scene_mode` holds a `GameMode`, not a second scene id. In the replay
branch `CBattleCL::update` returns `SceneSelectSV`, the server's select scene;
the source keeps that.

`enter_battle_phase` takes a `BattlePhase`, and `update_frame` returns a
`BattleFrameResult`: continue, leave for select, quit to the title or ending.
`g_async_scene_load_request` names the loader thread's five jobs, and
`MatchSetup::Side::character_key` follows the factory's roster order
([CharacterIds.hpp](../src/characters/CharacterIds.hpp)).

### Menu, transport and file-format values — 2026-12-22

The connect menu's `state` and `substate` are `ConnectMenuState`,
`ConnectHostStep` and `ConnectJoinStep`. `CNetworkUDP::status()` returns a
`TransportState`; after a rejection the host's code says only whether watching
is allowed, so the same code selects different prompts for a player and a
watcher. The modal editors and profile picker return a `MenuEditResult`.

Scenario scripts send `ScenarioFighterCommand` values to every fighter; other
numbers fall through to `handle_character_event`, where each character's script
defines its own ("Story command codes" below names them). Animation colour modes, the phase sprite
blend, design-file object kinds, stream seek origins, DDS fourccs and the
suppressed `WM_IME_NOTIFY` commands are named where they are decoded.

The shared sounds played through `dispatch_indexed_event` have names only where
every caller agrees: cursor (39), confirm (40), cancel (41), weather change (53)
and peer joined (57). The rest are attack and movement sounds whose identity
would need listening, so their indices stayed numeric until "Shared sounds by
role" below.

Story action policies that branch on `g_battle_difficulty` now compare it with
`DifficultyEasy` through `DifficultyLunatic`. Scenario events 50 and 101 place
each fighter off screen and start `FighterStoryEntrance` (797) or
`FighterStoryAltEntrance` (798).

The HUD's knock-out banners are `InfoEffectObject::KnockoutAction`: 16 after an
ordinary round, 17 when the match is decided, 18 for the story's shorter slow
motion and 22 alone otherwise. The three banners each emit 22, which plays the
knock-out sound.

Two numeric actions are shared by all fifteen fighters. 310 is an airborne
fall with repeating hits (`FighterAirDiveAttack`); no input policy selects it.
139 is named only by its writer, scenario event 8, which starts it beside
object 999. CPU policies hold back while the opponent is in actions 96 to 139.
The remaining numeric fighter actions are reactions and character follow-ups
with no table entry or shared behaviour to name them by.

### Reaction, held and crush actions

The reactions above the plain hit bases are named from three sources: the
common action code (gravity, wall and floor transitions), the hit-action
fields of the fifteen fighter PAT files, and the rendered Reimu poses. Attack
data selects 72 to 75, 77 and 88. The counter-hit path turns 71 into 74 and 73
into 88. Actions 100 to 109 are single poses that Suika's and Komachi's grabs
give the opponent; River Mist skips that range. Actions 140, 144 and 167 have
animations but no selector in code or attack data, and 149 is selected only
when a story card breaks in Komachi's fight.

### Follow-ups, unused slots and story stages

The remaining numeric fighter actions are now named from what selects them.

- **Follow-ups** take the move and input that start them: air A after air A,
  Youmu's fifth A and far 2A, Iku's 4C, and Marisa's shots while orbiters are
  out (420-432).
- **Card slots without a card** stay expressed through the numbering rule:
  `FighterSpellActionFirst + n` for spell ids missing from a character's card
  table, and `FighterSkillSlot3First + 10` and its relatives for skill
  variants no card teaches. The code for them is shared template code.
- **Story stages** take the spell whose decade they are in (7n0 is spell n),
  with `FollowUp` for a stage the previous one hands over to and `PatternB` or
  `PatternC` for the others. Actions a story event starts are named for what
  they do. Alice, Aya and Komachi carry code for fourth or fifth spells they do
  not have (`FighterStoryUnusedSpell4Pattern`, `...5Pattern`).
- **No selector:** Suika's 330 and 331 have animations but nothing starts them.

### Remaining object actions

With the follow-ups and story stages named, most remaining object ids have a
named spawner, including the ones reached through spawn helpers. The ids still
numeric are listed in [ACTION_IDS.md](ACTION_IDS.md): nothing spawns them with a
literal id.

### Card ids and story records

Hand record ids are written through the card numbering: `SKILL_CARD_FIRST_ID + n`
for skill cards, the character's `<Name>Card...` enumerator for spell cards, and
`FighterSpellCardFirst + n` for spell ids that have no card. Story record ranges
use the story spell stem plus a difficulty.

### Story command codes

Scenario commands that the shared handler does not take go to
`handle_character_event`. Twenty-three codes have the same role in all fifteen
handlers, each with the fighter's own positions and weather
(`ScenarioStoryCommand`): camera setup for the opening, the appearances and
exits with the code that waits for each, and the weather changes. The codes only
some fighters implement are `<Name>StoryCommand` in their action headers.

### Shared sounds by role

The shared sound indices the code plays are `SystemSound` values. Most have one
role across their callers: guard and wrong-stance guard, hard impact, spell
declaration, light, medium and heavy swings, landing, dash, the knockout burst,
orb restoration, the card effects and four weather loops. The last eleven (1,
25, 26, 35, 37, 38, 43, 45, 50, 54 and 58) take the name of the effect that
goes with them: 1 is played by an Alice object with hit effect A, 43 by the
recover and super jump effects, 38 by the border crash effect and Reimu's
Kyoukai Miko objects, and each of the others by one shared effect. Calls through the fighter's `dispatch_indexed_event_member` use the same
values; an earlier pass had missed them.

### Common, weather and HUD effect ids

`battle/effects/EffectIds.hpp` names the actions of the three shared effect
sets. The texture names inside each PAT (`superJump`, `guardCancel`,
`spellCall`, `smokeBa`, `cardCrash`) and the emitting event agree, so the names
follow them. Weather particles are grouped by the weather that emits them, not
by the file's numbering: the first-hit boost, wind and rain, vapor and typhoon
ids are offset from their weather numbers. The HUD weather display does follow
the numbering (`100 + 10 * weather + part`). The former `category` local is the
stage's weather style: stages 4, 6, 14 and 16 show none and stage 05 shows its
own sky. Effect ids 301-309 and weather ids 133 and 170 have handlers but no
emitter in the reconstructed code and stay numeric.

### What stays numeric

The remaining literals are not protocol names waiting to be recovered:

- Quantities: frame and sequence indices, timers, phase and step counters,
  skill level values, card costs, arcade match numbers and menu grid positions.
- Resource numbers the target itself formats into paths, such as guide numbers,
  and per-character sound, animation and auxiliary sprite (989-995) ids. Stages
  and battle tunes are named in `battle/StageIds.hpp`.
  Character sound numbers name `data/se/<character>/NNN` files. All 1236
  numeric calls were checked against the three archives; 25 name a number that
  character has no file for. The target makes those calls anyway, so they are
  silent in the original too and are left as they are.
- Object actions that only spawn themselves or nothing ([ACTION_IDS.md](ACTION_IDS.md)
  lists them), secondary animation ids 989 and 990, HUD effect ids 900-922,
  effect ids 301-309 and weather ids 133 and 170.
- UI layout object ids bound from each screen's design file, and menu cursor
  rows and columns.
- Indices used as plain arithmetic, such as the generic skill card handler,
  which reaches the other forms of a command at `+4`, `+8` and `+12`.

### Work slots and spawn parameters

`work_short_N`, `work_float_N` and the spawn parameter words are scratch storage
whose meaning belongs to the running action. Where every use inside one action's
handlers agrees, the slot is spelled with a role alias from the same anonymous
union: `count`, `flag`, `state`, `delay`, `degrees`, `angle`, `speed`,
`velocity`, `scale`, `growth`, `spin`, `drift`, `offset`, `saved_x` and
`saved_y`. Spawn parameters 0 to 2 are `SpawnParamHeading`, `SpawnParamSpeed`
and `SpawnParamVariant` where the object reads them that way.

A second pass names structural roles where every use in the action fits one:
`rate` is added to a transform field, `ease` decays from one and is read as
`1.0 - x`, `factor` multiplies and is never a term of a sum, `speed` multiplies
the heading cosine and sine, `counter` increments by one, `target_x`/`target_y`
hold a coordinate, `alpha` feeds the colour alpha, `roll`/`random` hold a random
value, `step` is the integer rate, `limit` bounds a counter, and `heading`/`turn`
are the flight target direction and the remaining turn.

The rest were read action by action. Additional aliases include `aim`/`tilt`
(float and short packet headings), `momentum_x`/`momentum_y` (velocity kept in
hundredths across a bounce), `side` (a plus or minus one passed as facing),
`anchor_x`/`anchor_y`, `offset`, `radius`, `ease`, `ramp`, `push`, `interval`,
`delay` and `segment`. A float and a short slot need different alias names for
the same index because they share one class scope.

Helper functions outside the action switches use the alias their callers use,
and `camera_y` for the story event bridges that scroll the camera. Where an
object reads `owner_character->work_*` or `parent_object->work_*`, it takes the
name used by the handlers that spawn it.

Sequences of one action can reuse a slot, so agreement inside an action is not
enough. A child object that reads `parent_object->work_short_0` often runs the
same action as its parent in another sequence, and takes the name the parent's
sequence writes. Three earlier aliases were wrong for this reason and are
corrected:

- the falling stone of `TenshiStoryObjectEarthCalmingStone` (sequences 9 and 10)
  keeps a state in the slot that sequences 0 and 1 use as a pillar index;
- the petals of `YuyukoObjectMujuNoYume` wait `duration_0` frames and watch the
  parent's `flag_0`, which had been spelled the other way round;
- `AyaGensouFuubiPattern` counts volleys in sequence 1 and counts down a delay
  in sequence 2 in the same short.

The slots below have no role to read. They are named for their lifecycle:
`unread_*` is written and never read, `reset_only_*` is read and only ever
reset. `work_*` now appears only where a whole set of slots is cleared.

A slot is only unread if nothing in the whole class reaches it: the handler of
the action, the fighter's per-frame update, the shared fighter states under
`src/battle/fighter/` and children reading through `owner_character` or
`parent_object`. An earlier pass looked at the action's own case and was wrong
for five entries:

- the wall-slam and wall-bounce increment is the recoil counter the shared
  airborne hit states count down;
- Marisa's Orrery's Universe float 2 is the orbit speed read by the per-frame
  update, and its floats 0 and 1 are the orbit heading and radius that the
  orbiting objects read from their owner;
- Suika's float 0 value 2 is the size overshoot of the giant form and the
  Missing Purple Power pattern;
- the Komachi scythe's short 0 is written by the same sequences' entry code;
- the Iku event bridge's float 1 is the amplitude `IkuStorySpiralDescent`
  reads. The patrol commands preload the same float and the reach short with the
  descent's values; whether the story reaches the descent before another action
  clears them is not established.

| Owner | Slot | What the target shows |
| --- | --- | --- |
| `CommonEffectSpiritualStrikeBanner` | float 0 | set to 1.0 on entry, not read by the effect |
| `FighterAirAttack6A`, `FighterDashShotC` | float 4 | set to 6.0, not read |
| `AyaObjectShotB` | short 0 | set to 3, not read |
| Iku story patrol commands | float 2 | set to 800, no reader found |
| `IkuObjectRyuuguuMessengerSwarm` | float 2 | set to 45, not read |
| `MarisaSkillUpSweep` | float 0 | advanced by 2.0, not read |
| `SuikaObjectJireiMitsu`, `SuikaObjectJireiSo` | float 0 | set to -0.15 or 0.15, not read |
| `TenshiStoryObjectEarthCalmingStone` | float 2 | advanced by 4.0, not read |
| `YuyukoObjectYuugaYuugatou`, `YuyukoStoryObjectMeikaiMysterySpot` | float 2 | set to 1, not read |
| `PatchouliSkillDoyouSpear` | short 1 | tested with `% 5`, only ever cleared |
| `SuikaObjectGanKiDama` | owner's short 1 | compared with 1, the skill only clears it |

"Not read" means the action's handlers and their helpers have no read of the
slot. Names are read from the code's arithmetic and branches; the exact build
checks the layout, not the meaning. Two source forms were rejected because they
change the object code: a local reference alias moves the stack frame, and an
array instead of separate members reorders x87 operands.

The earlier scans missed three forms: slots read inside `#define` action bodies
(they skipped preprocessor lines), numeric spawn-parameter indices, and effect
ids passed through macros or forwarders. The macro slots now carry their
handlers' aliases. Spawn parameters have role constants in
`SpawnParam` (`characters/SpawnParams.hpp`; position offset, velocity, radius, scale, growth,
spin, ordinal, duration, limit, selector and so on, suffixed with the word
index), and the common effect ids use `EffectIds.hpp`. One wrong alias surfaced
on the way: the tether petals of `YuyukoObjectKoushiNoRei` read a saved X, not a
spin. The script command members `arg0`-`arg4` belong to the generic
`TCommandN` templates and keep positional names; the timeline loader states each
command's arguments beside its case.

### Fighter flags and cross-handler alias check

The three fighter flags after the work slots each have one meaning in every
action, so the earlier "neutral by design" decision was wrong for them.
`button_held` is set on move entry and cleared when the button is released; it
picks the charged or sustained variant. `guard_barrier_spawned` keeps the guard
barrier from spawning twice. `story_card_crush_pending` gates Komachi's timed
story-card crush; no writer of 1 is known.

A check that compares, for each action label, the aliases its entry and update
handlers give one slot found more wrong names: the orbit anchor X of the two
Alice doll patterns, the anchor X of `IkuObjectRaikoDan`, the Y offset of
`PatchouliObjectAutumnEdge`, two spawn heights named as spin and roll, two
draw-side values named as counts, and a few single-counter resets left under
the neutral name. The remaining cases where one slot has two names are reuse
across sequences or branches. The check cannot find a name that is wrong in
every handler.

The same comparison through the helpers a case calls found one more family: a
volley counter that helpers count and compare was started with a write spelled
`flag_0 = 1` in the case. It is `count_0`. The aim angle, the Patchouli shot
count, a Suika speed ramp and a Yuyuko speed bonus were also named one way in
the helper and another in the case.

### Skill levels

`skill_levels[i]` is indexed by command slot plus the slot count times the form
(five slots for Patchouli, four for the others). Of 145 reads inside skill
actions, 144 read the action's own level under this formula; Komachi's Dakkon no
Gi also reads Muken no Michi. `<Name>SkillLevel` names the indices.
Indices for a third form with no established card name are
`<Name>LevelSlot<N>Form2`; the input policies still test them. No archive has a
card-table row for them: the patch overlay lists the same card ids as
`th105a.dat`. Only Alice and Marisa have card art for one, a placeholder and an
unlabelled picture. The skill-card
learning code computes `learned_skill_levels` indices arithmetically and stays
numeric.

### Platform values

Sources that declare imports themselves take Win32 and Winsock values from
`platform/Win32Constants.hpp`, keyboard scan codes from
`input/DirectInputScanCodes.hpp`, and vertex formats and primitive types from
`engine/D3DRenderStates.hpp`. The SDK's `CLSCTX_ALL` is 7 in these units, so
DirectInput's `0x17` is written with `CLSCTX_REMOTE_SERVER` added.

### Numbers where an enum already existed

Scanning every field and argument position that takes an enumerator somewhere
found literals the earlier scanners did not look for: the reaction, guard and
cancel-only action boundaries, spell card record ranges, the story records that
run no pattern, scene, roster, difficulty, transport, route-result and contact
values, and the flag that says which owner reaction scatters a summoned object.
Contact results copied into a local had also kept `5` and `6`.

Two forms change the object code and are written otherwise: `difficulty <=
DifficultyLunatic` compiles differently from the target's `< 4`, so the bound is
`DifficultyLunatic + 1`, and a signed `state > 299` stays a strict comparison
against `FighterHitCancelOnlyFirst - 1`. Scene 4 stays numeric: the factory
builds nothing for it.

`report-semantic-debt.py` counts the forms that are easy to reintroduce under
`domain-literal`: a numeric button, skill-level or spawn-parameter index, a
numeric fighter action in a comparison or `set_action`, and a numeric shared
effect id. It is an on-demand report, not a CI gate;
other domains still need review by domain.

Array subscripts are a separate position the field scans miss.
`InputButtonIndex` now lives in `input/InputButtonIndex.hpp`, because the
fighter input snapshot keeps the same six-button order as the bindings and hold
counters.

`BattleThreadHandleRuntime.cpp` includes other sources inside a namespace, and
two files have their includes inside an `#ifdef`; put new includes above both.
`MatchModePreparation.cpp` is covered by `exact-first-match-mode-preparation`.
The [follow-up audit](SEMANTIC_FOLLOW_UP.md) confirmed all 286 bytes of
`0x0043B8F0` match after the stage include fix.

### Readability completion audit — 2026-12-23

Checked against TH08's closures and the
[milestone audit](SEMANTIC_RECONSTRUCTION.md#milestone-audit):

- **Exact:** a cold replay of every unit matched (810 units, 1729 functions),
  run again after the last rename of this audit, since the shared class headers
  had changed again.
- **Ledger join:** all 1730 implemented names join to `functions.csv` and to a
  compiled symbol. Demangled symbols agree with the recorded calling
  convention, and `_ctor`/`_dtor` names with constructor and destructor
  symbols. Six rows were wrong and are fixed: `initialize_scene_auxiliary` and
  `shutdown_scene_auxiliary` are `__cdecl`; `split_path_components` and the
  three profile message members are `__thiscall`, their callers load `ECX`.
  Where a durable name's class prefix differs from the symbol's class, the
  receiver is a template instance or a derived class.
- **Weak names, overlays, raw layouts:** every `report-semantic-debt.py`
  category is zero apart from its listed justifications. A separate census of
  identifiers, macro bodies, literal call arguments and short locals led to the
  spawn-parameter names, the macro slot aliases, the remaining effect ids, and
  names for single-letter spawn packets, distances and parameters. The short
  names left are geometry terms (`a`-`f`, `q0`-`q3`), comparator operands, SDK
  interface arguments and the generic script command members.
- **Native build:** the game links, and five recorded battles played silently
  in the original and the final rebuilt EXE differ on no captured frame. Runs
  made while builds were loading the machine showed scattered single-frame
  sampling differences; the one in the final run vanished when that replay was
  run again. This covers those replays only; the limits under "Boundaries to retain" in the
  [handoff](RE_HANDOFF.md) still apply. The repository has no portable target.
- **Left neutral on purpose:** see
  [Neutral items](#neutral-items-and-why-they-stay).

### Alias meaning verification

The earlier checks compared a slot's names with each other. This pass compared
each name with the code, for every character, action and alias (about 2300
groups): an angle should reach a direction, a trigonometric function or a
rotation; a speed a magnitude; a position a coordinate; a count an increment or
an integer test. Helper functions and macro bodies were expanded first. The
groups without a fitting use, the statements that contradict a name, one slot
spelled two ways within a sequence, and slots written but never read were then
read by hand.

It found names that were wrong, mostly where one object gives a slot another
role in another sequence:

- a fall speed, an orbit radius, a height offset, an ease value and a spray
  angle called `spin_1` in Tenshi objects, and similar cases in Yuyuko, Reimu,
  Suika and Patchouli objects;
- a sweep angle called `counter_1` (Aya), an angle called `factor_2` (Tenshi),
  a ring shot count called `speed_1` (Remilia), a speed called `distance_1`
  (Patchouli), one orbit angle spelled two ways in one statement block (Yuyuko);
- anchor positions spelled `saved_x_0` where the entry stores them and
  `anchor_x_0` where a macro advances them (Komachi, Suika);
- written-only values that still had role names (now `unread_*`), and Suika's
  Gan Ki Dama latch called `reset_only_short_1` although the fighter writes it.

That first reading only covered groups a pattern had flagged, and two gaps in
the helper scripts hid the rest: `this->` accesses were treated as belonging to
another object, and a braceless `if (sequence_index == N)` was not treated as
its own sequence. All 1156 distinct alias groups were then read, and each
pattern of misuse found was scanned for across the whole tree:

- amounts added to a rotation each frame, named `angle_*`, `aspect_0`,
  `offset_0` or `speed_0` (now `spin_*`);
- values that decay from one into a scale (now `ease_0`), amounts added to the
  scale (`growth_*`) and sprite heights (`height_0`), including entry values
  that the shared `EXPANDING_TAIL` macro reads as `growth_0` while the entry
  wrote `ease_0`;
- amounts added to a velocity, named `velocity_*` (now `accel_*`);
- 0/1 and 0/1/2 state held in `count_0` (now `flag_0`, `state_0`);
- single cases such as a burst heading read as `pulse_1` in the state where the
  slot is `aim_1` (Reimu's fourth Boundary Miko).

The 115 accesses through `owner_character` or `parent_object` use a name the
target class also uses for that slot.
A last pass found three more: the airborne copy of Patchouli's Doyou Spear loop
still used an angle name for its spear index, Yuyuko's Sphere Bloom cast index
was `angle_1`, and Akiba Summer's `angle_1` is the angular speed added to the
two aim angles.

The affected units replayed exact. All 6795 functions of a relocatable link
match those of the previous commit's link, whose five recorded battles differed
on no captured frame. A five-battle run of the new image at machine load 30
showed isolated one-frame differences that healed on the next frame.

A name can still be wrong where every use of it is consistent with the wrong
reading. Nothing short of watching the move in the game would show that.

### Neutral items and why they stay

TH08 accepts a physical or lifecycle name when the target proves no more, and a
number for indices, quantities and per-file resource ids.

| Kept | Check | Reason |
| --- | --- | --- |
| `work_float_N`, `work_short_N` | every use outside the union declarations clears to zero (about 1160) | the statement clears a set of slots, whatever their roles |
| `unread_*` | no statement reads one | lifecycle name |
| `reset_only_short_1` (Patchouli Doyou Spear) | only the entry writes it; the action reads the zero | lifecycle name |
| `arg0`-`arg4` | members of the `TCommandN` templates | one instantiation serves several commands; each reader's command id is named |
| sequence, frame and level indices, timers, quantities, sound numbers | [What stays numeric](#what-stays-numeric) | quantities and per-file resource numbers |
| object ids listed in [ACTION_IDS.md](ACTION_IDS.md) | no spawn call and no move named by their code | per-file ids with no established identity |
| `Unlisted...`, `...Form2` | no card-table row in any archive | no source for a name |
| geometry terms, comparator operands, SDK parameters | | conventional or fixed by the interface |

## Source cleanup to the TH08 standard — 2026-12-23

The debt report was already zero, so this pass worked from what a reader sees.

- Comments state what the code does and where it sits in the original. Notes on
  how a shape was matched stay only where removing them would invite a change
  that breaks the unit.
- Include-only headers and dead sources are gone, shared script and policy
  macros live in `characters/*Macros.hpp`, and the duplicated lock and event
  guards are `ScopedLock`, `ScopedCriticalSection` and `ScopedEventWait`.
- Files and types are named after their class or subsystem instead of
  `Runtime`, `Leaves`, `Facade` or `EventBridge`.
- Win32 and Winsock imports, structs and constants come from the SDK headers.
- The tree is formatted with the checked-in `.clang-format`. It changes layout
  only: the token stream, comments and directives of every file are unchanged.
  Tables grouped by hand are fenced with `clang-format off`.
- Locals that only held a literal (`zero`, `one`, `extra`) and the `register`
  specifiers are gone. One-case `switch` statements remain where an `if`
  changes the code.

What the SDK switch needed:

- `CCriticalSection.hpp` includes a lean `windows.h`. Winsock 1 declares
  `sendto` and friends without `dllimport`, so calls go through the import
  thunk; Winsock 2 declares them `dllimport`, so calls go through the import
  table. The original does both, and each network source includes the header
  its calls show. `NetworkWinsockPeerRemoval.cpp` needs Winsock 2.
- `TryEnterCriticalSection` needs `_WIN32_WINNT` 0x0500.
- A renamed type changes the decorated names in `config/`. `rename_words.py`
  misses those that follow a type code, such as `3UName@`.

Manual vtable calls (`set_action`, `next_sequence_block`, `spawn_object`) turned
out to match as ordinary virtual calls. Still different, so the narrow layout
views stay: `size()`, `operator[]` and `at()` on the gamepad vector, and
`size()` on the scenario control deque.

## Name census and the six closures — 2026-12-23

The debt scanner was zero, but it cannot tell whether a name says what the code
does. A census of every function, type, global, parameter and file name, read
against the bodies, found names that were vague or wrong.

| Was | Is | What the code does |
| --- | --- | --- |
| `run_*_pipeline`, `constant_one` | `update_entrance` … `update_end_menu` | one update per battle phase |
| `FighterSequenceSlot`, `FighterSequenceDeque`, `dispatch_indexed_sequence_window` | `HandCard`, `HandCardDeque`, `use_hand_card` | the player's hand |
| `ShapeWords`, `*_descriptor_*` | `RotatedBoxEdges`, `*_rotated_box*` | edge vectors of a rotated hit box |
| `dispatch_wave_handle`, `dispatch_indexed_event` | `play_sound`, `play_system_sound` | sound playback |
| `publish_texture_state`, `publish_battle_layout_scalar` | `show_spell_background`, `shake_camera` | screen effects |
| `EventEffectStateData`, `g_event_runtime_zero` | `WeatherScenery`, `g_scenery_weather_frames` | weather sky and particles; frames since it changed |
| `FighterPhaseContext`, `FighterPhaseRenderState` | `FighterRoster`, `AfterimageTrail` | fighter slots and loading threads; afterimages |
| `SceneRenderCluster`, `BattlePhaseBlock` | `SceneTimelinePlayer`, `StoryScenario` | opening and ending timeline; story script |
| `g_pair_state` | `g_battle_frames` | battle frame counter used by replays |
| `option_flag`, `option_bits` | `watchers_allowed`, `join_reply_code` | network join settings |
| `advance_frame_and_dispatch` | `advance_animation` | one tick; true when the sequence starts over |

The same pass named the easing modes, the render layer passed as `flag`, the
send timeout passed as `option`, the spawn variant and heading passed as `mode`,
and replaced the literal blend mode `2` in the secondary animation calls with
`RenderBlendAdditive`. Three declarations without a definition or caller are
gone.

Macros, enumerators and labels were read the same way. `CONTACT2468` and
`CONTACT24768` now list their contacts (`BLOCKED_GRAZED_OR_CLASHED`, the second
adding a weak hit), `PREPARE200` and `PREPARE_TIMER` say they roll the CPU combo
choice, and the `group6fc` label of the input policies is `c_button_inputs`.

A rename touches more than `src/`: `match-units.toml` spells some symbols as
`Class_function` or `_function@N`, moved files can be included by bare name, and
type names appear inside decorated symbols after a type code.

The six closures of TH08's semantic playbook, for this tree:

1. **Representation.** `report-semantic-debt.py` is zero in every category apart
   from its listed justifications. The three narrow views it lists and the two
   layout views with a comment are needed for the object code; the other layout
   types only hold offset assertions. Ogg Vorbis state and reserved DDS words
   stay opaque because their owners are external formats.
2. **Consumer.** Names follow producers and consumers as above. Work-slot
   aliases were checked against their arithmetic in
   [Alias meaning verification](#alias-meaning-verification) and are unchanged.
3. **Protocol.** Battle phases, scene ids, network opcodes, script command ids,
   weather ids, sounds, effects, easing and blend modes are enums;
   [ACTION_IDS.md](ACTION_IDS.md) records the action ids, including the ones
   whose move is not identified.
4. **Ownership.** The game builds and links in the normal and the relocatable
   variant. Every implemented name joins to `functions.csv` and
   `reccmp-functions.csv` and every `source_file` exists; a renamed durable
   name, one older mismatched one and one moved source path needed fixing.
   Where a durable name is spelled differently from its symbol, the set is the
   same as before these renames.
5. **Oracle.** At `f821c1ce`, after every source change of this census, a cold
   replay of all 810 units (1729 functions) matched, the game built and linked
   in both variants, and five recorded battles played silently differed on no
   captured frame. An earlier run at machine load 30 had shown three
   single-frame differences in Youmu against Marisa; they did not recur. The
   scanner had also shown three numeric spawn-parameter indices left by an
   earlier removal of pointer aliases, now named.
6. **Memory.** This record and `report-semantic-debt.py --fail`. A scanner can
   reject a placeholder, not a plausible wrong name; that takes reading bodies.

## Second census: what the scanners do not see

A later read of the zero-debt tree found forms no category matched.

**Spawn words at the producers.** Handlers named the words they read, but about
5,500 stores into the arrays passed at the spawn still used `[0]`, `[1]`, `[2]`.
Each store now uses the constant that the spawned action's handler uses for that
word in the sequence it starts in. 178 handler reads were wrong as well: a word
read as an orbit radius, a scale or a growth step was called `Speed` or
`Heading`. The constants moved to `characters/SpawnParams.hpp` because fighters
and objects share them, and the arrays are all called `params`; they had been
`packet`, `payload`, `request`, `copied` and so on. Eleven `heading` aliases of
`spawn_params` in Aya's object entry were unnecessary and are gone. The aliases
left in Reimu's, Komachi's and Sakuya's objects change register use and stay.
`report-semantic-debt.py` now reports numeric indices of these arrays.

**Truth-valued functions.** The surface and fighter gates were declared `int`,
and about 900 calls cast the result to a character type. They return `bool`: the
definitions and all callers compile to the same code without the casts. Some 45
other functions that only return 0 or 1 are `bool` as well. A few keep a wider
or older type because the code depends on it: the box tests, whose `int` results
are ORed together, and `handle_character_event`, `next_sequence_frame` and the
network session callbacks, which return a comparison as `unsigned char`.

**Truth-valued parameters.** Parameters that callers only fill with 0 or 1, such
as the camera forcing `enabled` and `set_weather`'s `announce`, are `bool`, and
the calls pass `true` or `false`. The `bypass_*` parameters keep `int` because
callers pass a masked PAT flag. `set_alpha_state` and `apply_profile` keep
`unsigned char`, since `bool` adds a conversion at one of their callers.
`try_directional_high_jump` takes a `HighJumpCondition`: its argument was called
`hit_only`, but 0 also excludes a hit.

**Stages and battle tunes.** `battle/StageIds.hpp` names both number spaces. The
stage names are on the select screen's `bg_nameNN` pictures and the tunes in
`data/csv/system/music`. Stages 0 and 10 are both labelled Hakurei Shrine; the
backgrounds show 0 in ruins and 10 intact. Stage 6, which the select screen does
not offer, is the sky above the earth, where Tenshi's last story spell takes
place. The effects known only as "stage 05" are an aurora.

**Action numbers used as bounds.** `> N` tests whose neighbour had a name but
whose own number did not use `...Last` and `LastBefore...` constants. Rewriting
them as `>= N + 1` would change the code. Skill and spell actions that no card
teaches are `<Name>SkillSlotNFormM` and `<Name>SpellUnlisted2NN`, and
`skill_index` takes the character's `<Name>Level...` constant.

**Shared script macros.** Characters had private copies of the spawn, fade,
retire and dash-line macros under names like `FINISH`, `SMOKE` and `FADE_GE`.
One copy of each is in `characters/ObjectScriptMacros.hpp`, and 443 spelled-out
sequence-start tests use `AT_SEQUENCE_START`.

**Leftovers.** 395 blocks that scoped nothing, redundant `th105::` qualifiers,
empty branches, repeated includes and comments separated from their subject are
gone. One empty branch stays, in `scatter_if_owner_hit`, because inverting the
test changes the code.
