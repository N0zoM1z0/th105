# Semantic reconstruction

Semantic reconstruction replaces layout-shaped source (offset-named members,
address-named functions and globals, `*View` overlays and link-time
`/ALTERNATENAME` bindings) with evidence-backed C++, while every exact unit
stays byte-identical and the native game keeps behaving like the original.
The method follows TH08's
[semantic playbook](https://github.com/N0zoM1z0/th08/blob/main/docs/SEMANTIC_PLAYBOOK.md)
and TH20's port of it; TH105 names, layouts and protocols come from TH105
evidence only. Accepted batches are recorded in
[SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md).

## Select work

    scripts/repo-python scripts/report-semantic-debt.py
    scripts/repo-python scripts/report-semantic-debt.py --category link-binding --details

The report is a work selector, not a completion metric. Run it for current
candidates rather than carrying totals forward in handoff notes.

Start each batch from one question about one owner: who owns this storage,
what state transition a field takes part in, which values form one protocol,
or whether several names are the same object. Stop and split the batch when
it reaches another manager. Priorities, in order:

1. **Ownership closure.** Check whether a link binding or an alternate
   declaration hides the real owner. Unify names for one object, but keep
   distinct typed owners when identical-code folding shares a body.
2. **Overlay views.** Replace a `*View` where the real receiver and layout
   are established and the new source stays exact. Keep a justified view
   when the direct representation changes target code generation.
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
functions) is not scanned. For IDA xrefs, prefer the attested
[Factory-native session](FACTORY_IDA_2026_10_29.md). For the legacy bridge,
attest it with `scripts/check-ida-mcp.py` before using its xrefs.

## Source rules

- Preserve the x86 ABI, offsets, widths, signedness, class size, construction
  order, translation-unit ownership and the expression shapes code generation
  depends on; pin relied-on layout facts with `offsetof` assertions.
- Keep wire formats, bytecode and file records byte-oriented where byte
  addressing is their true representation.
- Do not trade an exact unit for a nicer spelling; when two spellings emit the
  same bytes, prefer the one that states the meaning.
- Declare a shared function or global in the header of the source that
  defines it; sources do not repeat the prototype.
- Comments say what the code does and where it lives in the original
  (`0x004BBE00: ...`). Matching history, unit names and byte counts belong to
  the ledgers. A code shape that only exists for the compiler keeps a short
  note saying what breaks without it.
- Format sources with `clang-format` using the checked-in `.clang-format`.
- Call functions directly. A macro is for control flow a function cannot
  express (`return`, `break`); the ones several sources use live in
  `characters/*Macros.hpp` and are not redefined locally.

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
- `scripts/repo-python scripts/verify-exact-units.py --units FILE --jobs 1`
  replays the listed units. Use `replay_changed.py --list` to find candidates
  and narrow shared-header changes to the real consumers.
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
- `scripts/semantic/old_new_diff.sh SOURCE OLD_SYMBOL NEW_SYMBOL` compares the
  normalized disassembly from HEAD and the working copy. Use a known exact
  HEAD as the baseline, then confirm any fix with the strict unit comparison.
- `scripts/semantic/drop_dead_views.py [--dry-run] [--any-class]` deletes
  view classes no source line uses any more (clusters that only name each
  other included), with their checks and bindings.
- `scripts/semantic/name_field_macros.py OWNER FILE...` replaces offset
  macros on `this` (`S(0x13C)`, `FIELD(int, 0x6B4)`) with the owner's member
  at that offset when its declared type matches the macro's exactly.
- `scripts/semantic/simplify_exact.py --pass {cast,compound,paren} FILE...`
  drops redundant casts and parentheses or folds `x = x + y` and keeps only
  the rewrites whose objects stay identical. Run a source that `#include`s
  another source in a separate invocation from the included one.
- `scripts/semantic/class_layout.sh SOURCE CLASS` prints VC8's layout report
  of a class as one source sees it.
- `python3 scripts/ci.py` is the ordinary local commit gate. The separate
  `scripts/semantic/gate.sh` also audits bindings and vtables in the default
  native build; use those audits when the change warrants them.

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

**Source batches:** find and replay the affected units only.

    scripts/repo-python scripts/semantic/replay_changed.py --list
    nice -n 12 scripts/repo-python scripts/verify-exact-units.py --units FILE --jobs 1

The candidate list follows source includes, changed manifest blocks and
changed relocation symbols. A shared header can reach TUs that do not use
the changed declaration. Check the real consumers and include all owned
extents, relocations, switch data and unwind regions. Finish replay before
the native build; do not edit active compiler inputs.

**Ownership, layout, or binding changes:** relink the affected native object
providers and compare against the preceding verified image. The
[handoff](RE_HANDOFF.md#check-a-source-change) shows how to link a baseline and
a changed tree side by side.
`compare_game_code.py OLD_EXE NEW_EXE NEW_MAP` checks normalized bodies, not
binding identity or exactness against the original. Investigate new LTCG
conventions, inlining and changed call targets. Run the relevant binding,
vtable or data relocation audit when its inputs change. Keep the EXE and map
from the same link; do not overwrite the historical baseline as a routine
step.

**Runtime trace:** choose a bounded check for the changed path, especially
when layout, lifetime or native LTCG changes reach beyond the exact unit.
For a battle change, trace a relevant replay or network match and compare
common frames with `compare-battle-frames.py`. Check which frames one run
missed; success on the common frames is not a full-coverage result. An
unchanged native image outside the PE timestamp does not need a fresh gameplay
matrix.

`scripts/semantic/replay_smoke.py` does this for five recorded battles. It
stages both executables with the local DATs and the fixture in
`build/game-link/smoke-fixture/` and drives the menus under Xvfb. Each run must
capture at least 1,000 frames. The smoke check requires matching trace fields
and at least 900 common frames; all common values must agree. A short trace is
inconclusive. The tracer uses the phase-local counter and the presentation tick
to reject samples from a frame that has started but not completed. Wine's ALSA
output goes to a null device, because disabling the audio drivers makes TH105
exit. Do not build TH105 while it runs. If a replay differs, rerun it by name
before investigating the reported frames.

    scripts/repo-python scripts/semantic/replay_smoke.py [NAME_SUBSTRING...]

## Milestone audit

Follow TH08's completion audit, not the exact-match percentage. Review
production weak names, overlays, and raw layouts by owner; keep serialized
or unobserved storage opaque only where the evidence warrants it. Join all
implemented names through `config/reccmp-functions.csv` to `config/functions.csv`:
check the calling convention, actual member receiver and lifecycle types, then
review suspicious remaining signatures against the source and target. Finish
with the exact evidence for affected units and a verified playable native build.

## Batch record

Record the finding in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md). Include
addresses, producers and consumers, the observations that support the name,
and the scope of the exact, native and runtime checks that were actually run.
Keep useful failed trials and unresolved questions where they affect the
next decision.
