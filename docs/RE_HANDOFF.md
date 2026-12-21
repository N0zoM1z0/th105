# TH105 reconstruction handoff

`semantic-readable` targets the pinned Japanese TH10.5 v1.06a
`resources/th105.exe`. Start with [AGENTS.md](../AGENTS.md), use the
[semantic index](SEMANTIC_INDEX.md) to find owners, and use
[semantic history](SEMANTIC_HISTORY.md) for the evidence behind accepted names.

## Resume from the checkout

```sh
git status -sb
git log -5 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

`config/implemented.csv` records source presence; `config/matches.csv` records
exactness; `config/match-units.toml` specifies how to reproduce the comparisons.
A successful link, normalized native comparison or playtest is not exact credit.
The TH08 semantic-readability milestone remains open; exactness totals alone do
not measure it.

## Where to pick up

The [scene handoff](SEMANTIC_HISTORY.md#the-application-publishes-the-active-scene-before-retiring-the-outgoing-one)
now distinguishes active and pending pointers from their IDs and the
disposal event. The scoped native build and strict comparisons are in
`build/semantic/application-scene-owner-*`. The preceding build's
render smoke is in `build/semantic/application-present-smoke/`, and the
full original/rebuilt spell replay is in `build/semantic/spell-overlay-smoke/`.

The [scene fade clock](SEMANTIC_HISTORY.md#the-scene-fade-holds-at-full-coverage-until-the-scene-can-commit)
now names the midpoint, reveal, and tint. The current native build
reached battle in `build/semantic/scene-fade-smoke/`, which includes
the live handoff trace.

The [opening/ending timeline clock](SEMANTIC_HISTORY.md#the-opening-and-ending-timelines-advance-on-a-smoothed-millisecond-clock)
now names the tempo anchors, smoothed time, and shared update. See
`build/semantic/scene-timeline-clock-*` for the loader, EH, and native call checks.

[Timeline interpolation](SEMANTIC_HISTORY.md#timeline-interpolation-keeps-the-displayed-value-separate-from-its-base)
now distinguishes displayed values from their committed bases. See
`build/semantic/timeline-interpolation-*`.

[Timeline content ownership](SEMANTIC_HISTORY.md#the-scene-render-cluster-owns-pictures-script-and-timeline-events)
now names the owning list, borrowed index, and script. The scoped
native caller and lifetime checks are in `build/semantic/timeline-content-*`.

[Timeline picture options](SEMANTIC_HISTORY.md#timeline-pictures-select-address-modes-and-pivots-independently)
now distinguish U/V addressing, pivot, and blend. See
`build/semantic/timeline-picture-*`.

[Scripted system effects](SEMANTIC_HISTORY.md#scripted-system-effects-select-one-of-three-display-profiles)
now name their display profiles, post-fade-in timer, and typed alpha.
See `build/semantic/system-effect-display-*`.

[Continue and End menus](SEMANTIC_HISTORY.md#continue-borrows-the-story-manager-end-accepts-the-common-battle-manager)
now distinguish the story and common battle owners, and name their
prompt and fade states. See `build/semantic/continue-menu-*`.

[HUD gauges](SEMANTIC_HISTORY.md#hud-gauges-own-their-value-adapters-not-their-samples)
now distinguish owned adapters from borrowed HUD/fighter samples and
name the three fill directions. See `build/semantic/battle-gauge-*`.

[Design split passes](SEMANTIC_HISTORY.md#design-rendering-resumes-at-the-next-object-after-a-split-pass)
now distinguish the owning list, borrowed ID map and draw cursor.
See `build/semantic/design-draw-cursor-*` for the exact and native
checks and the original/rebuilt battle trace.

[Number widgets](SEMANTIC_HISTORY.md#number-widgets-keep-their-display-format-separate-from-the-sampled-value)
now name the borrowed samples and their independent digit and sign
format. See `build/semantic/design-number-format-*`.

[D3D presentation](SEMANTIC_HISTORY.md#the-d3d-backend-separates-adapter-format-from-presentation-settings)
now names the device settings and uses typed Reset and GetSwapChain
parameters. Windowed replay passed; the small Xvfb screen only
exercised a failed fullscreen request. See `build/semantic/d3d-presentation-*`.

[Window dispatch](SEMANTIC_HISTORY.md#fullscreen-requests-share-the-win32-system-key-path)
now uses the Win32 message and handle types and verifies both IME
switch tables. The original also hit the null-swap-chain fault
after a failed fullscreen request in Xvfb. Keep the original path;
successful fullscreen still needs a compatible display mode. The
new windowed replay passed. See `build/semantic/window-dispatch-*`.

[Profile text editing](SEMANTIC_HISTORY.md#the-profile-editor-separates-edit-text-ime-composition-and-submission)
now distinguishes edit text, composition, cursor bytes, and the
Enter request consumed by Create and Rename. Original/rebuilt ASCII
editing produced identical profile files. See
`build/semantic/profile-ime-edit-*`.

[The profile editor font](SEMANTIC_HISTORY.md#the-profile-editor-borrows-a-font-and-owns-two-text-textures)
is now a borrowed `TextFontOwner194`, all the way through texture
creation. See `build/semantic/profile-font-typed-*` for the layout,
exact replay, EH, and original/rebuilt editor smoke.

[Profile file operations](SEMANTIC_HISTORY.md#profile-operations-keep-the-action-row-operation-phase-and-filenames-separate)
now distinguish rows, operations, phases and filename operands.
The original/rebuilt create and copy flows matched; see
`build/semantic/profile-operation-*`.

[Profile editor ownership](SEMANTIC_HISTORY.md#deck-and-key-editors-borrow-the-profile-menus-temporary-player-slot)
now uses the real player slot for both child editors and separates
name-texture release from member destruction. Both Wine runs verified
the borrowed pointers. See `build/semantic/profile-slot-owner-*`.

[Key configuration](SEMANTIC_HISTORY.md#key-configuration-captures-eleven-rows-in-a-complete-binding-draft)
now owns a typed working draft. Original/rebuilt keyboard capture
and profile saves matched. See `build/semantic/key-config-draft-*`.

[The profile roster](SEMANTIC_HISTORY.md#the-profile-roster-uses-two-cursor-axes-and-a-separate-back-row)
now names both axes, the Back row, and the owned preview. Original and
rebuilt matched the fresh-score and expanded routes in Wine. See
`build/semantic/profile-roster-*`.

[Deck drafts](SEMANTIC_HISTORY.md#the-deck-editor-keeps-draft-copies-separate-from-unlocked-inventory)
now distinguish edited copies from unlocked inventory and the saved
slots. The original and rebuilt editors matched the filter and save
paths in Wine. See `build/semantic/profile-deck-draft-*`.

[Collision preparation](SEMANTIC_HISTORY.md#collision-preparation-saves-inputs-before-the-pair-passes)
now takes an `AttackObject *`; the pair tests and lists name the actual
boxes and candidate sets. The internal flat view still preserves the
mirrored descriptor encoding. See `build/semantic/typed-collision-snapshot-*`.

[Fighter defeat](SEMANTIC_HISTORY.md#collision-latches-the-live-defeat-state-before-resolving-hits)
now distinguishes the live byte at `Character+0x4E9` from the snapshot
at `+0x4EA`. Round resolution reads the live state; attack and damage
resolution preserve their separate snapshot gates.

[Fighter category](SEMANTIC_HISTORY.md#match-setup-carries-the-fallback-category-for-an-unlinked-fighter)
now names the same protocol from setup and replay storage to shared and
roster readers. The constructor uses live category zero for a linked
side; an unlinked side keeps the ordinary, story, or practice category.
See `build/semantic/fighter-category-*`.

[Secondary animation trails](SEMANTIC_HISTORY.md#secondary-trails-retain-motion-samples-and-render-paired-strip-edges)
now separate the motion samples from the interpolated edge pairs. The
sampling gate does not hide the remaining strip, and the expiry step
retains its signed-byte interpretation. See `build/semantic/secondary-trail-*`.

[Fighter slots](SEMANTIC_HISTORY.md#fighter-slots-own-the-objects-and-publish-a-separate-active-list)
now use `FighterPhaseContext` for creation as well as retirement. The
active vector borrows the slot objects, and the two events wake distinct
load and release workers. See `build/semantic/fighter-slot-owner-*`.

[Background ownership](SEMANTIC_HISTORY.md#the-stage-manager-loads-backgrounds-and-retires-them-on-separate-workers)
now names the load and retirement workers, their separate events, and the
handoff from the live renderer list to the retirement queue.
See `build/semantic/background-owner-*`.

[Practice controls](SEMANTIC_HISTORY.md#practice-separates-the-editable-rows-from-the-current-guard-decision)
now keep seven editable values separate from the runtime guard word.
Original/rebuilt menu and policy observations are in `build/semantic/practice-options-*`.

[Logical input words](SEMANTIC_HISTORY.md#local-input-words-and-replay-words-give-different-meanings-to-the-high-bits)
now distinguish the local Start and eighth-button slots from the replay
menu-key bits. Injection still prefers Left and Up and uses the native
byte and word loads. See `build/semantic/logical-input-word-*`.

[Menu input provenance](SEMANTIC_HISTORY.md#keyboard-modifiers-and-the-menus-contributing-device-are-separate)
now separates the keyboard's Shift/Alt/Ctrl gates from the contributor ID
of the merged device counters. See `build/semantic/menu-input-provenance-*`.

[Profile input bindings](SEMANTIC_HISTORY.md#profile-input-selection-applies-bindings-not-a-deck)
now share `InputBindings` with startup. `PlayerSlotRecord` preserves the
requested source separately from the validated live binding. See
`build/semantic/profile-input-*`.

[Saved profile decks](SEMANTIC_HISTORY.md#saved-profile-decks-are-borrowed-by-the-editor-and-copied-into-matches)
now distinguish the optional copy from the borrowed result. The twenty
file slots survive a save, but the roster only picks from the first
fifteen. See `build/semantic/saved-decks-*`.

[Select's Random choices](SEMANTIC_HISTORY.md#select-remembers-random-choices-after-resolving-match-ids)
now distinguish the two character flags from the stage flag. A VS COM
round trip restored both Random and explicit choices. See
`build/semantic/select-random-choices-*`.

[Replay slot cursors](SEMANTIC_HISTORY.md#replay-playback-ends-only-when-the-last-recorded-slot-is-drained)
now distinguish the serialized count, last recorded slot, current playback
index and queue lock. See `build/semantic/replay-slot-cursor-*`.

[Story round transitions](SEMANTIC_HISTORY.md#story-round-transitions-select-the-hud-effect-and-update-rate)
now distinguish the CSV-supplied speed/effect code from the player defeat
latch used for spell ranking. See `build/semantic/story-round-transition-*`.

[The HUD round-start cue](SEMANTIC_HISTORY.md#the-round-start-request-comes-from-the-hud)
now names the one-frame request at `CBattleManagerBase+0x08`. The live
normal match trace follows the intro cue into active play. See
`build/semantic/round-start-hud-*`.

[BGM banners](SEMANTIC_HISTORY.md#the-round-intro-banner-uses-the-selected-bgm-path)
now name the path lookup and HUD owner separately from the round-start
cue. Two Wine stage transitions matched the track labels and banner
positions. See `build/semantic/bgm-banner-*`.

[Stage and sky changes](SEMANTIC_HISTORY.md#stage-changes-select-a-sky-without-changing-music)
now separate stage requests from BGM and use the original front insertion
for weather skies. Original and rebuilt sky order matched in Wine; the
prior build faded the new layer instead. See `build/semantic/stage-sky-*`.

[Secondary trails](SEMANTIC_HISTORY.md#secondary-trails-keep-the-newest-sample-at-the-front)
now call the same prepend helper as weather skies. All 16 trail calls
and the helper were checked. Original and rebuilt traces match ordered
sample and strip coordinates; the old append path only matched counts.
See `build/semantic/trail-prepend-*`.

[Youmu's pose history](SEMANTIC_HISTORY.md#youmus-delayed-poses-can-reload-the-phantoms-remaining-hits)
now separates pending pose data from the committed deque and names the
byte that reloads the phantom's remaining hits. Wine matched the history
and staged hits; original and rebuilt delayed reads agreed in emulation.
See `build/semantic/youmu-pose-*`.

[Card HUD slots](SEMANTIC_HISTORY.md#the-card-hud-highlights-stock-but-lights-only-a-payable-hand)
now distinguish charge gauges, the cost prefix, and the slots beyond it.
Original and rebuilt replay traces show that queued cards count for the
markers, but actions 32/33 only light up when enough cards are held.
See `build/semantic/hud-card-slots-*`.

[The draw queue](SEMANTIC_HISTORY.md#starting-cards-and-the-live-draw-queue-have-separate-lifetimes)
now distinguishes starting IDs from the remaining draw order. Full
fighter setup shuffles ordinary decks but deals Story opponent decks
in order. Wine verified Practice F2/F3 on both sides; normal round
entry does not refill the queue. See `build/semantic/spell-draw-queue-*`.

[Card charge](SEMANTIC_HISTORY.md#action-and-collision-charge-feed-the-same-draw-meter)
now distinguishes the action and collision gain rules, the signed hand
capacity, and the continuity pass that spends a full meter on a draw
attempt. The natural draw and forced hand fills share
`draw_card_into_hand`. See `build/semantic/card-charge-*`.

[Spirit recovery](SEMANTIC_HISTORY.md#broken-orb-repair-advances-independently-of-spirit-refill)
now separates the orb repair accumulator from the active refill delay.
Break and restore effects select the same slot from the capacity on
opposite sides of the update. See `build/semantic/spirit-orb-recovery-*`.

[Border escape](SEMANTIC_HISTORY.md#border-escape-leaves-guard-not-hitstun)
now names the two DD gates and their action IDs. Both leave guard;
the airborne gate checks successful air guard (158), not hitstun.
The input history, spell-action latch, and Sunny cost waiver were
checked against both images. Wine also matched the ground backdash
and its one-orb cost. See `build/semantic/border-escape-*`.

[Air dash and flight](SEMANTIC_HISTORY.md#air-dashes-and-flight-share-a-limit)
use one counter for actions 202, 203 and 214. Wind and Rain raises the
limit from two to three; the common movement update resets the count
at the stage surface. The original and rebuilt Practice traces show
the flight and forward-dash increments and resets. See
`build/semantic/air-movement-*`.

[Fighter frame gates](SEMANTIC_HISTORY.md#fighter-frames-separate-attack-input-from-the-skill-and-card-lock)
now read typed PAT fields and distinguish attack input from movement
overrides. The `+0x4B0` lock gates only skill motions and cards.
The direct writers found so far clear or decrement it. See
`build/semantic/skill-card-lock-*`.

[Blue Sky skill cancels](SEMANTIC_HISTORY.md#blue-sky-tracks-skill-cancels-in-roster-specific-latches)
now use typed per-roster latches. They override a destination window
only from a skill action, and Aya's airborne 421+B tests and blocks
different slots. Original and rebuilt Wine runs agreed on the
slot-0 set and clear after Reimu's action 500. See
`build/semantic/blue-sky-cancel-*`.

[Combo modifiers](SEMANTIC_HISTORY.md#skill-and-spell-card-cancels-stack-as-separate-combo-modifiers)
now name the distinct skill and spell card cancel bits and their
HUD slots. Both 0.85 factors apply when both bits are set. The
Komachi–Alice replay matched live masks and combo totals; the
spell-card and label paths were checked in emulation. See
`build/semantic/combo-modifier-*`.

[PAT combo modifiers](SEMANTIC_HISTORY.md#pat-modifiers-apply-after-the-hit-that-adds-them)
now name the prepared frame byte and the HUD's reported mask. The
resolver applies the bits after damage scaling, and exchange reset
clears only the credited side's HUD. The loaded Reimu–Marisa
records agree; the low-bit artwork was not observed. See
`build/semantic/combo-pat-*`.

[PAT damage](SEMANTIC_HISTORY.md#hit-damage-and-chip-use-the-prepared-frame-scripted-damage-uses-live-state)
now separates ordinary HP damage, chip, scripted damage, and card
awards. Hit and guard use the prepared health and frame; scripted
damage can scale against live values. Wine traces agree from the
first prepared snapshot onward; chip and scripted paths were
checked in emulation. See `build/semantic/pat-damage-*`.

[Collision transfers](SEMANTIC_HISTORY.md#collision-applies-healing-and-card-drain-after-both-sides-resolve)
now name the per-side totals and their flush order. Healing skips
defeated fighters; card drain still runs. Both images matched the
Snow drain and single-card payment in Practice. See
`build/semantic/collision-transfer-*`.

[Projectile credit](SEMANTIC_HISTORY.md#projectile-reflection-changes-combat-credit-not-ownership)
now names the fighter that receives combat credit. Reflection retargets
and recredits the projectile without changing its spawning manager.
The collision pass re-bins it only on the next pass. Both images agreed
in emulation and in a Wine smoke with Youmu's reflection-immune action;
no live reflection occurred. See `build/semantic/reflected-credit-*`.

[Object-pool links](SEMANTIC_HISTORY.md#pooled-objects-unlink-relatives-without-destroying-them)
now share the slot/generation token view. A retiring parent unlinks
but does not destroy its children. Both images matched stale-token
rejection, LIFO reuse, and both unlink orders in emulation. See
`build/semantic/object-pool-link-*`.

[Object clash results](SEMANTIC_HISTORY.md#object-clash-results-distinguish-interruption-overpowering-and-resistance)
now name outcomes 4, 5, and 8 and distinguish the shared recovery
counter from action-specific retirement. The Wine replay matched the
interruption path; overpowering, resistance and the counter limit
were checked in emulation. See `build/semantic/object-clash-result-*`.

[Reversal contact](SEMANTIC_HISTORY.md#reversal-contact-is-not-a-normal-hit-confirm)
now names result 3 and its paired PAT flags. The result reaches the
fighter's reversal action without entering ordinary damage or cancel
paths. Live PAT rows and emulated transitions agree. See
`build/semantic/paired-pat-contact-*`.

[Graze and direct object damage](SEMANTIC_HISTORY.md#grazed-projectiles-can-recover-a-hit-damageable-objects-lose-live-health)
now name results 6 and 9. The graze counter can rearm the projectile;
direct damage changes only the target object's live health. The object
pass can damage multiple targets with one prepared hit. See
`build/semantic/graze-object-damage-*`.

[Hit-confirm and guard results](SEMANTIC_HISTORY.md#hit-confirm-state-can-come-from-an-action-script-or-from-collision)
now distinguish results 1, 2 and 7. Reimu action 400 can grant a hit
confirm without dealing damage. A below-threshold hit still deals
damage and can KO the target. See `build/semantic/fighter-contact-result-*`.

[Outgoing push](SEMANTIC_HISTORY.md#horizontal-push-is-stored-on-the-fighter-whose-opponent-will-move)
now distinguishes the peer contribution from the receiver's movement
scales. The physics phase consumes both contributions before clearing
either, and the wall slots stay latched to the first arrival. See
`build/semantic/fighter-outgoing-push-*`.

[Stage-surface clearance](SEMANTIC_HISTORY.md#the-stage-surface-blocks-horizontal-movement-at-the-destination-column)
now distinguishes destination clearance from the floor predicate and
Tenshi's target heights from the shared collision table. `+0x6A8`
remains unknown; only the battle-init zero store has been found.

[Komachi's floor check](SEMANTIC_HISTORY.md#komachi-reads-the-low-byte-of-the-shared-floor-predicate)
now calls the shared `AnimationObject` predicate without a linker alias.
The distinct above-floor fighter helper can request action 9, 71 or 704.

[Dash momentum](SEMANTIC_HISTORY.md#a-dash-can-carry-momentum-into-a-later-action)
now names the `+0x47E` carry flag and distinguishes dash-brake expiry
from replacement at jump launch. The [ground-dash gate](SEMANTIC_HISTORY.md#ground-dash-permits-a-backward-only-window-bypass)
now names the backward-only threshold override and Yukari's cross-stage
wall back dash. Both images took the same wall route in Practice.

[Guard direction](SEMANTIC_HISTORY.md#starting-guard-checks-opponent-relative-input-not-facing)
now distinguishes the opponent-relative start check from ongoing guard
and from the Practice dummy's start latch. No setter for the `+0x4ED`
bypass beyond the zero initialization has been found.

Next, trace the guard response actions and the prepared PAT action
offset through `CBattleManagerBase::resolve_guard`, including which paths
replace that offset with fixed reaction IDs. Use [the semantic index](SEMANTIC_INDEX.md) and
[the completion audit](SEMANTIC_RECONSTRUCTION.md#milestone-audit) for
remaining repository-wide review.

## Boundaries to retain

- **Roster spawns:** Aya's action 811 word-slot call preserves action 817's
  x87 order. Reimu's eight owner spawn calls preserve action 869's schedule.
  See [Aya's evidence](AYA_EVIDENCE.md) and [Reimu's evidence](REIMU_EVIDENCE.md).
- **Texture results and PAT:** keep the explicit texture-result boundaries in
  the CSV parsers, deck constructor and scene timeline loader. The unfiltered
  value-return trial reverses the displacements at `0x0043458F`/`0x00434592`.
  The fighter PAT loader's `PatGroupDequeReadView` retains two checked reads;
  stock `back()` swaps the loads at `0x00461ED2`.
- **Collision and DirectInput:** the direct `AttackObject` geometry receiver
  swaps the SIB operands at `0x0045C7C3`. The checked gamepad vector subscript
  emits a separate call at `0x0040D990`; checked `begin()` adds a guard.
- **Unresolved behavior:** the base reset is the only confirmed writer of
  Komachi's story-card damage threshold; `Character+0x654` stays opaque.
  Weather ID 17 has a HUD group and boost consumer but no observed gameplay
  producer. The separate non-exact package opener at `0x0041BFA0` has a retained
  compiler context in [its evidence note](PACKAGE_FILE_ENTRY_2026_10_19.md).
- **TU boundaries:** consolidate incrementally. In particular, keep the BGM
  lifetime and allocation comparison contexts tied to their production owners.

## Verify only the affected scope

Use `scripts/repo-python scripts/semantic/replay_changed.py --list` to find
potential consumers. Narrow shared-header changes to real consumers and relevant
emitters. Include owned switch payloads, relocations and unwind regions. Use
`nice -n 12 scripts/repo-python scripts/verify-exact-units.py --units FILE --jobs 1`
for focused comparisons. Do not edit live build inputs or run a full cold
replay for an ordinary batch.

For native ownership or behavior changes, run the smallest affected build and
runtime check. The full production build command, if incremental objects aren't
available, is `nice -n 12 scripts/repo-python scripts/probe-game-link.py --jobs 1`.
To relink its objects relocatably and compare against the accepted baseline:

```sh
nice -n 12 scripts/repo-python scripts/probe-game-link.py --variant reloc --relocatable --jobs 1
scripts/repo-python scripts/semantic/compare_game_code.py \
  build/semantic/base.exe build/game-link/variants/reloc/th105-game.{exe,map}
scripts/repo-python scripts/audit-native-pi.py reloc
scripts/semantic/gate.sh
```

Use the new link map and check changed call targets when placement moves. Once
accepted, copy both the new EXE and map to `build/semantic/base.{exe,map}`.
Run `python3 scripts/ci.py` or the semantic gate before committing source or
ledger changes with the `gpt-6.2-sol:` prefix. Prose-only edits need a diff review,
not a replay.

## Local runtime and storage

The production launcher uses `build/game-link/application/th105-game.exe`:

```sh
scripts/repo-python scripts/run-game.py --data-dir build/game-link/local-data
```

Keep the local DATs and the game-specific Wine prefixes. Missing patch data
makes both builds fail on some Youmu actions. [Native runtime](NATIVE_RUNTIME.md)
records prior coverage; rerun just the path relevant to the current change.
See [local artifacts](ARTIFACTS.md) before cleaning. Smoke-stage executables and
trial binaries are expendable, but saves, maps paired with retained historical
traces, private worktrees, and analyzer projects are not.
