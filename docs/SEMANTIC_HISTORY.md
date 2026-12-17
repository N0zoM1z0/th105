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
