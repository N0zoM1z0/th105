# Semantic reconstruction

Semantic reconstruction replaces layout-shaped source (offset-named members,
address-named functions and globals, `*View` overlays and link-time
`/ALTERNATENAME` bindings) with evidence-backed C++, while every exact unit
stays byte-identical and the native game keeps behaving like the original.
The method follows TH08's
[semantic playbook](../../../th08-reconstruction/th08/docs/SEMANTIC_PLAYBOOK.md)
and TH20's port of it; TH105 names, layouts and protocols come from TH105
evidence only. Accepted batches are recorded in
[SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md).

## Select work

    scripts/repo-python scripts/report-semantic-debt.py
    scripts/repo-python scripts/report-semantic-debt.py --category link-binding --details

The report is a work selector, not a completion metric. Baseline at the
start of the phase (2026-12-17): 90,567 offset-suffixed and 26,713 anonymous
member uses, 4,781 `*View` overlay uses (533 types), 1,254 address-named
uses, 251 raw byte-offset accesses and 1,597 link bindings. Run the report
for the current figures.

Start each batch from one question about one owner: who owns this storage,
what state transition a field takes part in, which values form one protocol,
or whether several names are the same object. Stop and split the batch when
it reaches another manager. Priorities, in order:

1. **Ownership closure.** A link binding or a second declaration of the same
   global means the sources do not yet say that two names are one object.
   Rename the alias onto its owner, or give the view its real owner type.
2. **Overlay views.** Replace a `*View` by its real owner type once the
   owner is established. The fighter, character-object, network session
   and replay storage views are folded; the handoff lists what remains.
3. **Address-named identifiers.** Rename when producers and consumers support a
   role; keep the address in a declaration comment.
4. **Offset-named members.** One owner and field family at a time.
5. **Protocols.** Inventory action, sequence, weather, scene, sound and
   effect domains with their owners.

## Evidence

For each name record identity (address, symbol, units, source owner),
representation (offset, width, signedness), producers, consumers, transitions
(initial value, domain, reset, lifetime) and unknowns. Name only to the
strongest supported rung: physical fact, lifecycle fact, structural role,
behavioral role, presentation identity. A neutral name is a valid result.

Collect producers and consumers from the attested target:

    scripts/repo-python scripts/semantic/target_xrefs.py 0x006FA88F:1 0x006FA894

It disassembles every ledger function in the hash-verified executable and
prints each read and write of the given range with its width and the ledger
function. Code in ledger gaps (detached chunks of the large action-state
functions) is not scanned; use IDA `get_xrefs_to` after
`scripts/check-ida-mcp.py` attests the database, and compare the counts.

## Source rules

- Preserve the x86 ABI, offsets, widths, signedness, class size, construction
  order, translation-unit ownership and the expression shapes code generation
  depends on; pin relied-on layout facts with `offsetof` assertions.
- Keep wire formats, bytecode and file records byte-oriented where byte
  addressing is their true representation.
- Do not trade an exact unit for a nicer spelling; when two spellings emit the
  same bytes, prefer the one that states the meaning.

## Tools

- `scripts/semantic/rename_words.py OLD=NEW...` renames unique identifiers in
  `src/`, `config/match-units.toml`, `config/*.csv` and the link bindings.
  Renaming an alias onto its owner leaves `X=X` bindings;
  `scripts/semantic/drop_self_aliases.py` removes them. Check
  `config/reccmp-relocations.csv` for duplicate rows afterwards and keep the
  one with the owner's real width.
- `scripts/semantic/rename_members.py TSV [--apply]` renames data members
  whose every declaring class is in a given list and holds the member at the
  given offset; it is the tool for the per-offset names of overlay views.
  Read its clash report: a local or accessor of the new name in a changed
  file must be renamed first.
- `scripts/verify-exact-units.py --units FILE --jobs 12` replays the listed
  units in parallel; `--all --jobs 12` replays every accepted function in
  about five minutes.
- `scripts/semantic/fold_view.py SOURCE VIEW OWNER [--dry-run]` turns a
  view's methods in SOURCE into methods of OWNER (a roster fighter or
  object class, `Character`, `CharacterEx`, or a global base such as
  `AnimationObject`). It maps view members onto the owner's by offset from
  the compiler's `/d1reportSingleClassLayout` report (expanding
  `attack_state` and `previous_input`, arrays included), renames virtual
  slots and bound helpers, rewrites calls through peer pointers, `+4`
  helpers and accessors, updates the unit's manifest block and the link
  bindings, and deletes the view. It stops, writing nothing, on a member or
  helper it cannot resolve; `--dry-run` lists those. `fold_one.sh OWNER VIEW
  [SOURCE]` runs it and replays the folded unit.
- `scripts/semantic/old_new_diff.sh SOURCE OLD_SYMBOL NEW_SYMBOL` compiles
  HEAD's and the working copy of a source and diffs one function. HEAD's
  view version was exact, so the diff is the defect.
- `scripts/semantic/drop_dead_views.py [--dry-run] [--any-class]` deletes
  view classes no source line uses any more (clusters that only name each
  other included), with their checks and bindings.
- `scripts/semantic/name_field_macros.py OWNER FILE...` replaces offset
  macros on `this` (`S(0x13C)`, `FIELD(int, 0x6B4)`) with the owner's member
  at that offset when its declared type matches the macro's exactly.
- `scripts/semantic/class_layout.sh SOURCE CLASS` prints VC8's layout report
  of a class as one source sees it.
- `scripts/semantic/gate.sh [PIN_BASE]` is the pre-commit gate: tracking,
  binding audit with no warnings, vtable audit, basic CI.

### Folding notes

- A fold is a layout change: the folded root compiles against the owner's
  declarations, so every type the view declared differently is tested. When
  the unit fails, diff it with `old_new_diff.sh` and fix the owner's type
  where the view had it right (signedness of `facing`, `draw_layer`, the
  input counters and `hit_stop` were all found this way), not the fold.
- x87 operand order and register allocation in a large root react to types
  and call signatures anywhere in the function. A swapped `fld`/`fadd` pair
  is usually a type difference elsewhere; find it by trying the differing
  field types one at a time.
- A helper both fighters and objects call belongs on a shared base
  (`AnimationObject`, `AnimationObjectBase`, `AttackObject`,
  `Environment`). A callee that ignores `this` but whose callers load `ecx`
  is a member of the class at that offset, not a free `__stdcall` function.
- x87 operand order in a large root also reacts to the parameter types of
  calls it makes: Effect update's `position_y + velocity_y` flipped with
  `emit_effect`'s facing declared `unsigned char` instead of `int`. Try the
  callee signatures the view used before the field types.
- Where callers disagree on a byte versus an `int` result or parameter for
  one address, the original had two declarations folded by identical-code
  folding; declare the second on the class that uses it and bind it (see
  Komachi's `has_crossed_stage_surface_while_descending`).
- Several headers use CRLF line endings; edit them with byte-exact Python,
  not `sed` patterns anchored at `$`.
- When two sources share one view, fold the first, restore the view header
  from HEAD, fold the second, and remap its unit's rel32 names from HEAD's
  bindings. Retargeted bindings to a virtual override need the `UAE` suffix
  by hand.
- When a fold leaves one site wrong and the cause is not a type, bisect:
  copy HEAD's file beside the new one (`git show HEAD:... > _old_x.cpp`,
  with HEAD's header under another name when the new header no longer
  declares the view), check that it reproduces the target, then move one
  piece of the new code into it at a time. This found that
  `load_setup_slot` needs one alias of `this` taken before its bounds
  check, and that the scenario update's inlined replay peek needs the
  deque's length field rather than `size()` (both in the replay storage
  history entry). Delete the copies before replaying.
- `/GS` treats a named local whose type contains byte arrays as a buffer and
  moves it next to the cookie; a temporary of the same type is not
  classified. A frame that differs only in such a local's position wants
  the temporary (`v.assign(n, T())`).
- A frame one dword short or long usually means a conversion temporary:
  pushing an `unsigned short` into a `deque<short>` (or the reverse) makes
  one, so the element types of containers show in the callers' frames.
  `deque<short>` and `deque<unsigned short>` bodies are folded by ICF, so
  both decorated names map to the same addresses in `match-units.toml`.
- An override of a second base's virtual (the network UDP callbacks)
  compiles with `this` at that base; there is no need for a negative-offset
  view of the derived object.
- A by-value return of a class with a constructor goes through a hidden
  pointer. Callers that keep the result in a named local and callers that
  use the call's temporary produce different frames, so match each caller
  to its own spelling.
- Never edit sources while `replay_changed.py` or a relink runs in the
  background; they compile the tree as they find it.

## Acceptance

Verification is tiered so that small batches stay cheap. A folding or
retyping batch runs, in order:

    scripts/semantic/check_same_code.sh
    scripts/repo-python scripts/semantic/replay_changed.py
    scripts/semantic/gate.sh

then copies the relocatable relink over `build/semantic/base.exe` after the
commit. In the game link, a folded root and the helpers it now calls
directly may change through LTCG (custom conventions, inlining); that is
expected when their exact units replay exact. Any other changed body is a
defect.

**Every batch:** replay only the units the working-tree change can reach.

    scripts/repo-python scripts/semantic/replay_changed.py

It selects units whose source closure contains a changed file, whose
manifest block changed, or whose sources name a changed relocation symbol,
and replays them with 12 jobs. A private `.cpp` change replays one unit in
about ten seconds; a widely included header reaches a few hundred units.
Pass `--list` to see the selection first.

**Rename-only batches:** compare the whole game's machine code instead of
replaying units. Keep a relocatable relink from before the batch, build, and
check that every function still has an identical body:

    scripts/repo-python scripts/probe-game-link.py
    scripts/repo-python scripts/probe-game-link.py --variant reloc --relocatable
    scripts/repo-python scripts/semantic/compare_game_code.py \
        build/semantic/base.exe build/game-link/variants/reloc/th105-game.{exe,map}

This covers the sources no exact unit compiles, in a few minutes with the
parallel compiler (`--jobs`, default 12). Copy the new relink over
`build/semantic/base.exe` after each accepted batch.

Then replay the units the comparison cannot cover:

    scripts/repo-python scripts/semantic/replay_changed.py --outside-game

That leaves out units whose sources the game compiles, which is right for
data-member renames only. A batch that renames functions changes the symbol
names the units expect (including `Class_method` ledger keys and
C-decorated `_name@N` symbols, which a whole-word rename misses): replay it
without `--outside-game`.

**Checkpoint** (every few batches, and before a push): the whole-game oracle.

    scripts/repo-python scripts/verify-exact-units.py --all --jobs 12
    scripts/repo-python scripts/probe-game-link.py
    scripts/repo-python scripts/audit-native-vtables.py
    scripts/repo-python scripts/audit-link-aliases.py
    scripts/repo-python scripts/probe-game-link.py --variant reloc --relocatable
    scripts/repo-python scripts/audit-native-pi.py reloc

The game link is the only build of the sources that are not exact units, so
a rename that breaks one of them shows up here. Renames, comments and
retyping that keeps width and signedness emit the same code and need nothing
more.

**Runtime trace:** only when a batch can change code that no exact unit
covers, such as a layout, view or storage-owner change in non-exact source.
Then replay the five recorded battles with `trace-battle-frames.py` and
compare with `compare-battle-frames.py`.

A run that worked on 2026-12-19: stage a directory with the rebuilt EXE as
`th105.exe`, symlinks to the three local DATs, a copy of the install's
`configex.ini`, `config.dat`, `score.dat` and `Profile/`, and one replay in
`Replay/`. Start Xvfb, then run the tracer silently, because the host's
audio is in use; disabling Wine's audio drivers makes TH105 exit, so
route ALSA to a null device instead:

```sh
printf 'pcm.!default { type null }\npcm.null { type null }\n' > asound-null.conf
DISPLAY=:93 PULSE_SERVER=unix:/nonexistent/pulse \
ALSA_CONFIG_PATH=$PWD/asound-null.conf \
WINEDLLOVERRIDES="winepulse.drv,wineoss.drv=d" \
scripts/repo-python scripts/trace-battle-frames.py STAGE \
  --map build/game-link/variants/reloc/th105-game.map --out new.log --status new.scene
```

Drive the menus to the replay with `xdotool` (z; six Downs to Replay; z
three times) and wait for the status file to leave scene 5. Trace the
original with `--original` the same way. `pactl list clients short` should
list no Wine client during the run. The reloc build's replay of a
5813-frame battle matched the original on every frame.

## Batch record

Append to [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md):

    ### Owner / field family — YYYY-MM-DD
    Question: the one question the batch answers
    Observed: addresses, widths, producers, consumers, transitions
    Names: chosen names, the rung each reaches, unknowns kept
    Layout: assertions added
    Oracles: replay scope and result; link, audits and traces when applicable
