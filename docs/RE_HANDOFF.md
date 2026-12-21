# TH105 reconstruction handoff

The `semantic-readable` branch targets only the pinned Japanese TH10.5
v1.06a `resources/th105.exe`. Start with [AGENTS.md](../AGENTS.md), then
[the semantic index](SEMANTIC_INDEX.md) for current owners and
[semantic reconstruction](SEMANTIC_RECONSTRUCTION.md) for the workflow.
[Semantic history](SEMANTIC_HISTORY.md) records completed batches; it is
not a list of remaining work.

## Resume from the current checkout

```sh
git status -sb
git log -5 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

`config/matches.csv` is the exactness ledger, `config/implemented.csv`
records source presence, and `config/match-units.toml` tells you how to
rebuild the comparisons. A native link or playtest is not exact credit.
`CProfileDeckEdit::show_record` (`0x00448B40`) now uses the same shared
profile font as the constructor. The old partial Aya object scaffold is
retired; both production and the exact unit use
`src/characters/aya/AyaObjectActionState.cpp` at `0x0061A290`.

## Where to pick up

The scenario interpreter now names its background and CG layers, dialogue
window, actor state, and story-result presentation. The three result rows
carry damage, timeout, and spell-eligibility adjustments from round
resolution. See the [result evidence](SEMANTIC_HISTORY.md#story-results-carry-three-ranks-from-battle-to-presentation).

Bitmap, DDS, and text texture creation use the typed D3D9 `TextureCaps`
member and its square-only bit. The three loads retain their original
widths. The render cache now names its depth, cull, alpha, and stencil
state through the D3D9 setters and the auxiliary sprite pass. UI and battle
callers now name their point/linear filter and blend modes. The font renderer
now distinguishes its window DC, render font, and previous selection. Font
settings and interleaved gradient endpoints are named across markup, profile,
and scenario paths. The font now distinguishes its glyph drawing pixels from
the borrowed output pixels. The bitmap and palette loaders now share the
on-disk BMP headers. Indexed textures borrow the 1555 palette requested by
character selection and fighter PAT loading; the palette owner retains
separate word and dword formats. The BGM stream now names its start deadline,
ring refill offsets, gain transitions and deferred handoff. The unused
`OggDataSource` view is gone. Vorbis, CV3 and RIFF use the same WAVEFORMATEX
fields while preserving their packed record and aligned storage sizes.
Startup, normal buffers and spatial buffers now share a typed DirectSound
descriptor; the secondary COM interface references have separate names.
The audio services now name their master gains and the BGM worker's three
handle lists. Normal and story HUD binding now uses the real effect manager,
update ticks, panels, and borrowed fighter portraits. The story opponent
panel now names its two health gauges and distinguishes the countdown
value bindings from the two controls that fade. The normal HUD uses the
fighter's typed hand and names Mountain Vapor's hidden-card controls.
Rotation, preparation, readiness, spending and the roster policies now
use `Character::hand` directly. Its cost word is distinct from the
CSV payload. The roster object-manager, pool and handle-manager signatures
now name their template receivers. The input, battle, UI and network
signature pass also replaced opaque `void *this` and obsolete fighter/object
receivers with the real classes. Continue the receiver audit for other
stale declarations and nominal return types; the ledger now has no such
opaque receiver spellings, but that is not proof of the full milestone.
Opponent replacement now calls the real object-manager slot before it
publishes the new fighter pointer. The base fighter reset now implements
its real virtual directly; the extended reset calls it by qualification.
Story setup now uses the phase block's borrowed input manager, difficulty,
and signed page fields. The CSV parser writes the real opponent `MatchSetup::Side`;
replay setup uses the page count as its slot count. The real battle manager
now owns the named world render sequence. The stage-projection gate,
vertical offset and background transform now have separate names; their
virtual slots were checked in the native image. Implemented signatures
now refer to real source receivers rather than retired `*View` types.
Continue checking other legacy signatures against the source and accepted
symbols. Command gates now use the existing typed PAT action tree; the
signed word at `PatGroup+0x10` also participates in projectile clashes.
Arcade setup and opponent swaps now use the typed progress fields, and
round resolution names the base manager's separate intro index. The win
quote uses the actual scenario member. Alice, Aya and Udonge object entry
now read the typed owner skill array, and Udonge's self-buff level and tick
counter connect action 609 to its periodic effects. Group-A collision now
reads prepared geometry through `AttackObject::attack_state`; body collision
transforms the local box using the actual `AnimationObject`. The five
roster control modes now read the real opponent's signed health. The
object-manager ledger now distinguishes opponent replacement from parent
links and spawn attribution from the manager's borrowed fighter. Unused
PAT, Patchouli, and design view declarations are gone; only the live
checked PAT deque access remains in the loader. The PAT frame now names
its local attack/hurt boxes and distinguishes state flags from attack
flags. Graze, reflection, object damage and same-side interactions now
name their own gates. Youmu action 899 disables reflection after sequence
selection; both participants count a successful reflection. Practice and
collision now share named movement, hit-reaction and guard/recovery
ranges. Air recovery uses typed fighter input and named action IDs.
The guard selector distinguishes standing, crouching, air, and wrong-stance
guards and the forced path that leaves the action unchanged. Hit reaction
points, the short exchange hold timer, and Tenshi's armor timer now have
separate names. Weather damage multipliers now belong to the casting
fighter; heal and card-gauge transfer use the credited fighter. Skill
cards now write the full learned-level owner at `Character+0x624`;
Sprinkle raises the effective levels without changing the learned slots.
The shared skill/system card gate now names action 690 and its signed
100..199 ID range. The activation effect derives its original unchecked
read from the learned-level member; deck IDs pass a record lookup, not a
32-slot range check. The weather, gauge, healing and spirit-repair system
cards now name their actions. The weather card arms the user's weather drain
only when weather is active; the healing card still restores HP on the hit
frame that cancels its timer. The original deck records identify cards
1 and 2 as Spiritual Strike and Guard Reversal; the names now follow the
roster actions and the three object updates that test Guard Reversal.
`SpellCardResources` now names the shared local-record and texture owner
used by the profile editor, fighters, score and result screens. The CSV
loader's texture flag and local-before-common lookup are explicit. The
hand now names its record ID, card sprite, affordability and front-entry
discard. Discard applies story max health only when the next record is the
health kind. The CSV word at `SpellCardRecord+0x1E` is a kind-dependent
payload: skill group, displayed cost or story HP. It also indexes the
32-byte table of selected skill IDs. Komachi's expiry check now names
its signed damage threshold and remaining damage. Base reset is the only
confirmed threshold writer; `+0x654` is still opaque. Story card banners
now name their hold argument and attempt count; HP refill is a separate
helper. Next, trace successful-card counts and best remaining time from
`consume_spell_sequence_entry` through `ObservedRecord24`, persistence,
and the Result list. The collision preparation view still has the SIB
constraint below.

Keep these exact boundaries unless new evidence changes the source shape:

- **Spawn calls:** Aya action 811's word-slot call preserves action 817's x87
  order. Reimu's eight owner spawn calls preserve the action 869 schedule.
  The specific operands and tried forms are in [Aya's evidence](AYA_EVIDENCE.md)
  and [Reimu's evidence](REIMU_EVIDENCE.md).
- **Texture results and PAT deque:** the spell CSV parsers, deck constructor
  and scene timeline loader still have explicit texture-result boundaries.
  The filtered parser passes the loader's result address to the real deque.
  The unfiltered value-return trial reverses the two `back()` displacement
  bytes at `0x0043458F` and `0x00434592`. Fighter PAT's two checked reads after
  append still need `PatGroupDequeReadView`; stock VC8 `back()` swaps the loads
  at `0x00461ED2`. Don't repeat the same trials without a new hypothesis.
- **Collision:** the geometry uses real frame, bounds and shape types. A real
  `AttackObject` receiver still swaps the SIB operands at `0x0045C7C3`.
- **Gamepad vector:** at `0x0040D990`, the checked subscript compiles as a
  separate call; the checked `begin()` adds an extra guard. Keep the narrow
  layout until a direct typed read matches the original inline check.
- **Other open work:** weather ID 17 has a HUD group and first-hit boost gate
  but no observed gameplay producer. TU consolidation should be incremental;
  some split files preserve real COFF/CIL boundaries. In particular, keep the
  BGM lifetime and allocation comparison contexts sharing production owners.
  The [package opener note](PACKAGE_FILE_ENTRY_2026_10_19.md) records the
  separate non-exact function at `0x0041BFA0` and its retained context.

## Verify a batch

Use `scripts/repo-python scripts/semantic/replay_changed.py --list` to see
potential consumers. Replay the affected accepted units with at most two
workers (`verify-exact-units.py --units FILE --jobs 2`). If an enum or declaration
change touches a shared header, distinguish real consumers from unrelated
include-only dependents and record why scope can be narrowed. Include owned
switch data, relocations and unwind regions. Do not run a full cold replay for
an ordinary batch or edit sources while a replay or link is running.

For ownership or binding changes, verify the native links and compare the
relocatable image against the previous accepted baseline:

```sh
nice -n 8 scripts/repo-python scripts/probe-game-link.py --jobs 2
nice -n 8 scripts/repo-python scripts/probe-game-link.py --variant reloc --relocatable --jobs 2
scripts/repo-python scripts/semantic/compare_game_code.py \
  build/semantic/base.exe build/game-link/variants/reloc/th105-game.{exe,map}
scripts/repo-python scripts/audit-native-pi.py reloc
scripts/semantic/gate.sh
```

Use the **new** link map in the comparison and inspect changed call targets
when LTCG moves a boundary. Keep `base.exe` and `base.map` together; refresh
both from the verified relocatable build after accepting the batch. Run
`python3 scripts/ci.py` before committing with `gpt-6.2-sol:`. Prose-only edits
need only a diff review and do not invalidate exact receipts.

## Local build and runtime

The production launcher uses `build/game-link/application/th105-game.exe`:

```sh
scripts/repo-python scripts/run-game.py --data-dir build/game-link/local-data
```

Use Linux-local `th105a/b/c.dat`; missing patch data makes both builds fail on
some Youmu actions. Use the
existing game-specific Wine prefixes and ALSA null routing for headless runs.
Choose a Wine path that exercises the changed behavior; use a recorded replay
or a loopback match when checking battle or input changes. [Native runtime
smoke](NATIVE_RUNTIME.md) describes earlier coverage, not fresh checks of all
modes after each commit.

See [local artifacts](ARTIFACTS.md) for what to regenerate. A stage's
`th105.exe` is disposable: recreate it from the pinned original or the new
native link as appropriate, keeping the native map from that same link.
Game data, saves, private worktrees and analysis projects are not scratch.
