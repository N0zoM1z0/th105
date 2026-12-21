# Giant Fighter Action-State Root Playbook

Practical workflow for reconstructing TH105 v1.06a Fighter vtable `+0x28`
(`*_dispatch_action_state_vslot28`, 37–82 KiB) and similar multi-table switch
roots to 100% canonical byte equality under VC8 SP1 (`/O2 /GS- /GR /EHsc /MT`).

Proven exact on all JP TH10.5 v1.06a Fighter `+0x28` roots. Canonical
acceptance and reproducible units are recorded in [matches.csv](../config/matches.csv)
and [match-units.toml](../config/match-units.toml): Reimu (`0x00478FA0`),
Marisa (`0x004A3710`), Sakuya (`0x004CADB0`), Alice (`0x004E9F50`), Patchouli
(`0x0050F200`), Youmu (`0x00530200`), Remilia (`0x00545090`), Yuyuko
(`0x0055D850`), Yukari (`0x0057B030`), Suika (`0x00598990`), Udonge
(`0x005BFD50`), Komachi (`0x005E20E0`), Aya (`0x00602250`), Iku (`0x00620920`),
and Tenshi (`0x0063D3E0`).

Update this playbook and [scripts/giant-root-iterate.py](../scripts/giant-root-iterate.py)
whenever a new root reveals a reusable pattern or compiler rule.

## 1. Fast Iteration Tooling

Use [scripts/giant-root-iterate.py](../scripts/giant-root-iterate.py) for tight
compile-audit-diff loops against any root registered in
[config/giant-action-switches.toml](../config/giant-action-switches.toml) and
[config/match-units.toml](../config/match-units.toml):

```bash
# Compile a scratch copy and print summary + non-exact owners + direct-call deltas
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/giant-root-iterate.py \
  --root aya-vslot28 --unit exact-first-aya-action-state \
  --compile build/aya-root-work/aya_v1.cpp --obj build/aya-root-work/aya_v1.obj

# Diff specific owners (target '-' vs candidate '+')
scripts/repo-python scripts/giant-root-iterate.py \
  --root aya-vslot28 --unit exact-first-aya-action-state \
  --obj build/aya-root-work/aya_v1.obj --diff low:214 mid:404

# Dump raw target disassembly of one or more owners
scripts/repo-python scripts/giant-root-iterate.py \
  --root aya-vslot28 --unit exact-first-aya-action-state \
  --target high:740
```

If an early draft has extra or missing `rel32` / `dir32` symbols (for example,
after changing a parameter width to `signed char` or `unsigned char`), pass
`--rel32 Symbol=0xAddress` or `--dir32 Symbol=Target` on the command line until
you promote the final source into `config/match-units.toml`.

This script is strictly diagnostic. Canonical acceptance is always:

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit <unit> --compare --json
scripts/repo-python scripts/audit-giant-action-owners.py --unit <unit> <root> <object>
```

## 2. Five-Step Opening Pass (Apply Before Micro-Tuning)

Most early drafts carry structural artifacts that distort global register
allocation, tail merging, and branch sizing across all 100+ cases. Fix these
five items **first**, before looking at individual small diffs:

1. **Replace `byte_at` / `float_at` / `raw + offset` casts with typed struct members.**
   Char-pointer casts create aliasing barriers that block VC8 scheduling and
   hoisting. Define a character-scoped typed receiver (`*ActionStateView`) and
   peer struct (`*PeerView`) with compile-time `offsetof` assertions.
2. **Fix byte-width ABI signatures on shared fighter calls.**
   - `emit_fighter_effect(..., unsigned char direction, int trailing)` (`0x00435240`)
   - `spawn_owned_object_via_manager(..., signed char direction, int layer, const void *payload, int count)` (`0x00465190`)
   - Passing `int` instead of `unsigned char`/`signed char` adds sign/zero
     extension noise and blocks `push ebx` (`-1`) reuse.
3. **Flatten `goto` labels and early-`return` `__forceinline` helpers.**
   - Delete artificial shared `goto` labels (`landed`, `idle_drift`, etc.) and
     write each case's natural statements inline; VC8 `TailMerge` creates the
     real shared tails automatically.
   - Inline any `__forceinline` helper that contains early `return;` statements
     (such as `try_dispatch_verified_action`, `try_dispatch_verified_glide_action`,
     or multi-case fans) directly into the `switch`. Early returns inside
     inlined helpers reorder the `L_ret` predecessor list in `c2.dll:0x10B307E0`,
     reversing tail-merge winners across unrelated cases.
   - Place `advance_frame_and_dispatch();` immediately after the `switch` and
     exit bare-advance cases (`0, 2, 4, 5, 9`, and any trailing `break` owner
     such as Iku `781`) with `break;`.
4. **Lock global register allocation (`ebp`, `edi`, `ebx`) and direct-call counts first.**
   - Align `case 214` (flight/glide, ~2.2 KiB; structurally shared across
     roster characters — start from Reimu/Iku's exact `case 214` shape) and
     eliminate every direct-call count delta (`865/865`, etc.) before touching
     small cases.
   - A single wrong register choice (e.g. `ebx = 1` instead of `edi = 1`) causes
     dozens of false diffs across the entire function.
   - For projectile rings with `payload[0] >= 0.0f && payload[0] <= 180.0f ? 1 : -1`,
     write `if (...) spawn(..., 1, ...); else spawn(..., -1, ...);` — VC8
     tail-merges the `call 0x465190` and matches target call counts.
5. **Ignore 16-byte loop-alignment padding and `disp = 115..126` 6-byte `0F 85` diffs until all real code diffs are zero.**
   - See Section 4 (`WidenBranches` `0x10C56F50`). Both are pure downstream
     consequences of upstream size deltas of even 1–2 bytes and snap
     automatically once real code diffs reach zero.

## 3. Shared Fighter Receiver Offsets (v1.06a)

Verified across all 15 exact Fighter `+0x28` roots. Check each character's
accesses and pin every used field with compile-time `offsetof` assertions:

| Offset | Type | Meaning |
| --- | --- | --- |
| `0x000` | vtable | Virtual slots (`+0x08 set_action_and_finalize`, `+0x0C select_sequence`, `+0x10 set_sequence_frame`, `+0x14 next_sequence_block`) |
| `0x004` | subobject | Action scratch / motion helper base (`reset_fighter_action_scratch`, `set_oriented_components`) |
| `0x0EC` | `float` | `x_ec` |
| `0x0F0` | `float` | `y_f0` |
| `0x0F4` | `float` | `velocity_x_f4` |
| `0x0F8` | `float` | `velocity_y_f8` |
| `0x100` | `float` | `acceleration_y_100` |
| `0x104` | `signed char` | `facing_104` (`1` or `-1`) |
| `0x110..0x112` | `unsigned char` | RGB tint bytes (`byte_110`, `byte_111`, `byte_112`) |
| `0x130` | subobject | Event pair view (`set_global_pair`) |
| `0x13C` | `short` | `action_id_13c` |
| `0x13E` | `short` | `sequence_index_13e` |
| `0x140` | `short` | `frame_index_140` |
| `0x142` | `short` | `frame_timer_142` |
| `0x144` | `int` | `time_counter_144` |
| `0x168` | pointer | Secondary fighter/emitter view (character-specific) |
| `0x170` | pointer | `related_170` (opponent peer view: `x_ec`, `y_f0`, `facing_104`, `word_174`, `word_48c`) |
| `0x174` | `short` | `word_174` (active combo/guard word) |
| `0x180` | `int` | `state_180` |
| `0x186` | `short` | `word_186` (hitstop/freeze guard) |
| `0x47E` | `unsigned char` | `byte_47e` (air/ground slide flag) |
| `0x482` | `short` | `word_482` (spirit / guard meter) |
| `0x48A` | `short` | `word_48a` (spell freeze / flash timer) |
| `0x4A8`, `0x4AC` | `short` | Invulnerability / graze counters |
| `0x4B8` | `int` | `field_4b8` (weather / spirit modifier) |
| `0x606` | `unsigned char` | `byte_606` (card/skill level) |
| `0x655` | `unsigned char` | `byte_655` (portrait/cutin flag) |
| `0x6B4..0x6C8` | `int` | Directional & button inputs (`6b4` X, `6b8` Y, `6bc..6c8` buttons) |
| `0x72C` | `unsigned char` | `byte_72c` (mode/round flag) |
| `0x730..0x738` | `short` | Per-action work counters (`word_730..word_738`) |
| `0x73C`, `0x740` | `float` | Per-action work floats (`field_73c`, `field_740`) |
| `0x750`, `0x751` | `unsigned char` | Charge / guard-effect flags |
| `0x764..0x76C` | `short` | Story/spell counters |
| `0x78C`, `0x78E` | two `short`s | `story_effect_phase_done`, `story_effect_resume_requested` |
| `0x7A0`, `0x7A2` | `short` | Per-frame reset words (`0`, character constant) |
| `0x7B0..0x7B4` | `short`/`float` | Character-specific state words/floats |

## 4. Key VC8 SP1 `c2.dll` Mechanics Reference

Detailed proofs live in [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md):

- **Post-switch `advance_frame_and_dispatch()` (`0x10B281E0` before x87 `0x10C28970`)**:
  Places the shared `fstp st(0); mov ecx, esi; call advance; ret` tail on the
  designated `break;` owner (usually `case 9`; `case 781` in Iku) and prevents
  premature `mov ecx, esi` hoisting.
- **Tail-merge `saved_bytes` & `CanFoldBranch` (`0x10B307E0`, `0x10B30B97`, `0x10B30D90`)**:
  Under `/O2`, short merges (`<= 20B`) require either `CanFoldBranch` (branch
  right before the matched suffix) or an earlier `> 20B` merge that raised
  `[branch + 0x1c]` (`saved_bytes`, capped at 20). When two candidates both
  pass `CanFoldBranch`, the earlier predecessor on the target label's list stays
  inline. Avoid artificial labels and early-`return` helpers so the natural
  predecessor order matches.
- **Branch widening & phantom alignment slack (`0x10B24EE0`, `0x10C56F50`)**:
  VC8 starts all branches 2-byte short (`0x1c6`/`0x1c8`) and widens to 6-byte
  near (`0xf`/`0x10`) in a fixpoint loop. On forward branches to unvisited
  labels, `0x10C56F75` adds the pass's cumulative widening delta (`[esp+0x1c]`)
  to the previous-pass label offset while 16-byte loop alignment (`0x10B25058`)
  shifts `current_offset` without adjusting `[esp+0x1c]`. Thus a forward jump
  of `116..127` bytes can legitimately stay 6-byte `0F 85` in standalone COFF
  builds whenever upstream alignment savings push its pass estimate above `127`.
- **LIFO weight-sorted stack-slot packing (`esp+0x10` vs `esp+0x20`, proven via `/FA`)**:
  `c2.dll` sorts non-address-taken stack temps and spilled scalars by descending
  use count and assigns them to a LIFO list of 8-byte-aligned slots (`-984` =
  `esp+0x20` first, `-1000` = `esp+0x10` created at the list head upon the first
  interference). Every subsequent lower-weight symbol hits the newly prepended
  head slot (`esp+0x10`). In Aya `720`/`721`, hoisting `float base;` before
  `switch (g_aya_action_match)` (13 uses -> placed in `esp+0x20`) and using
  per-loop `for (float counter = 0.0f; ...)` (5 uses -> interferes with `base`,
  prepending `esp+0x10` right between use-count 6 and 4) simultaneously fixed
  all 168 `esp+0x10` vs `esp+0x20` diffs across 14 unrelated cases (`201`,
  `224`, `307`, `418`, `505..508`, `530`, `532`, `560`, `561`, `720`, `721`).

## 5. High-Frequency VC8 Source-Shape Idioms

| Target assembly signature | Natural C++ source shape |
| --- | --- |
| `fiadd dword ptr [esp+disp]` without float spill | `expr + static_cast<float>(word_x + 100)` |
| `cmp eax, 0x32; setb al; mov ecx, 1; add al, al; sub cl, al` | `static_cast<signed char>(1 - 2 * (static_cast<unsigned>(random(100)) < 50))` |
| `fld [esi+A]; fadd [esi+B]` when `B` appeared earlier in function | `double t = A; B = static_cast<float>(t + B);` |
| Right-to-left RNG arg evaluation inside `spawn(...)` | Call `static_cast<unsigned>(random(...))` directly in args, not via `__forceinline` wrapper |
| `movsx edx, [esi+0x104]; fmul ...; movzx ecx, [esi+0x104]` (no `mov al` CSE) | Inline `aya_cosine(...) * radius * facing_104 + x_ec` directly inside `spawn(...)` args instead of `double baseX`/`baseY` locals |
| `cmp dword ptr [esi+0x6bc], ebp; ja/jbe` on button hold counters | Declare `field_6bc`, `field_6c0`, `field_6c4` as `unsigned int` and test `> 0` |
| Uninitialized `count` with `>= 4`, `<= 3`, `<= 1` + synthesized `sub [esp+0x10], 0x14` | `int count; if (lv >= 4) count = 4; if (lv <= 3) count = 3; if (lv <= 1) count = 2; for (int i = 0; i < count; ++i) { packet[0] = i * -20 + 20.0; ... }` |
| Reverse-ordered `sub eax, 1; je` chain or descending direct table for `g_match_identifier` | `switch (g_match_identifier) { case 3: ... case 2: ... case 1: ... case 0: ... }` |
| `fld [esp+packet2]; fadd [esi+0xf0]` instead of `fld [esi+0xf0]; fadd [esp+packet2]` | Preserve `float dx = ...; aya_atan(related_170->y_f0 - y_f0, dx);` (natural `dx` local, inline `dy`) so `y_f0` and `packet` keep their target CSE/VN order |
| Head-merged `packet[0..2]` init before `if (!(word % 2))` | Write `packet[0..2]` assignments inside *both* `if` and `else` branches so VC8 head-merges them above `jne` |
| `mov ebx, 5` hoisted before `jne` on `frame_timer_142` | `if (sequence_index_13e == 0) { if (frame_timer_142 == 0 && frame_index_140 == 3) ... }` |
| `[esp+0x10]` vs `[esp+0x14]` float rounding temp | Assign directly to member instead of `float adjusted = ...; member = adjusted;` |
| `push 1` instead of `push edi` before a loop that clobbers `edi` | Check nested `if (frame_timer_142 == 0) { if (frame_index_140 == N) ... }` after loop |
| `fstp` / `call 0x465190` tail-merged across `1` / `-1` layer | `if (cond) spawn(..., 1, ...); else spawn(..., -1, ...);` |

## 6. Promotion & Verification Checklist

1. Promote clean source (no dead helpers, CRLF per `.gitattributes`, no
   trailing whitespace) into `src/characters/`.
2. Update `config/match-units.toml` (`rel32_targets`, `dir32_targets`, and full
   `switch_payload` with `load_offset` / `jump_offset` at instruction starts,
   not immediate displacement offsets).
3. Run strict verification:
   ```bash
   WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit <unit> --compare --json
   scripts/repo-python scripts/audit-giant-action-owners.py --unit <unit> <root> <object>
   ```
4. Update `config/functions.csv` (`matching,100.00`), `config/implemented.csv`
   (if absent), `config/matches.csv`, and `config/reccmp-relocations.csv` (if
   any new literals were needed).
5. Run ledger, literal, progress, and CI checks:
   ```bash
   scripts/repo-python scripts/verify-target.py
   scripts/repo-python scripts/validate-tracking.py --require-target
   scripts/repo-python scripts/check-match-literals.py --require-target
   scripts/repo-python scripts/progress.py
   scripts/repo-python scripts/report-reconstruction-status.py --summary
   python3 scripts/ci.py
   ```
6. Delete scratch directories under `build/<char>-root-work/`, update
   [RE_HANDOFF.md](RE_HANDOFF.md) and this playbook with any new findings, and
   commit cleanly.

## Youmu source-shape findings

`Youmu_dispatch_action_state_vslot28` at `0x00530200` now matches all
37,692 callable bytes and its complete 38,816-byte envelope under VC8 SP1
`/O2 /GS- /GR /EHsc /MT`, in unit `gpt-web-youmu-vslot28-full-root`.
[The source](../src/characters/youmu/YoumuActionState.cpp) and its
[manifest contract](../config/match-units.toml) reproduce four switches,
707 index bytes, 1,126 relocations and 98/98 instruction/edge-identical owners.
Callable SHA-256 is
`19f2d4fba4f6ea626b69a28f4717d0fcfae06ea97e95ddb24e656e0ea518ed74`;
full-envelope SHA-256 is
`07283bd567ce8a199d6d14db90f27218521b465e4a7a2954c231ae9b259b16b3`.
Use the same build/audit commands as Section 6 with this unit and `youmu-vslot28`.

The target observations and successful source controls support these additions
to the opening pass:

- **Keep float member updates direct.** Decompiler-created float copies such as
  `float next = velocity_x - amount; velocity_x = next; if (next < 0) ...`
  allocated competing stack slots across this root. Updating and testing the
  typed member directly recovered the target's shared rounding slots. Preserve
  explicit float rounding when removing a carrier that was subsequently widened
  to double; merely deleting that rounding changes the expression.
- **Read the opponent through the member at each operation.** Removing cached
  opponent pointers in actions 525/526 recovered the target's pointer reloads,
  virtual-call registers and complete physical owners. A same-layout receiver
  or inheritance-only rewrite did not resolve those cached lifetimes.
- **Retain independent early exits.** In actions 302 and 603, write
  `if (advance()) { set_action(0); return; }` followed by
  `if (sequence_entry(1)) { set_action(0); return; }`. Combining these into one
  `if (advance() || sequence_entry(1))` retained the instruction count but selected
  the wrong physical action-zero tail in 302 and a different volatile-register
  cycle in 603. Splitting them resolved the final differences. Copying the
  opponent X into a local, moving/initializing the payload array, adding an
  inlined emitter wrapper and changing the action parameter from short to int
  did not fix that register cycle.
- **Structure the whole action before adjusting local registers.** Removing
  action 603's shared `goto` labels and writing its sequence 0/2/3/4 blocks
  naturally recovered late constant lifetimes and downstream alignment together.
  An early local rewrite could reduce the owner count while correcting real
  arithmetic or argument scheduling; revisit global stack placement afterward.
- **Preserve signed byte reads separately from unsigned snapshots.** Youmu's
  `byte_184` comparisons are signed, two `byte_47e` tests read it as signed char,
  and the direction snapshots used by actions 600/730 are zero-extended before
  their signed arithmetic. Collapsing these distinctions lost otherwise equal
  owners. The exact local spawn view uses signed char for both direction and
  the control byte forwarded to factory `+0x33c`; the effect direction is
  unsigned char. Original declarations are not uniquely determined by the
  compatible caller view.

Action 720 also exposes a verifier scheduling case at `0x00538C5D`: after
`cmp eax, 3`, VC8 emits `mov edx, 10; lea ecx, [edx+10]` before `ja` and the
four-entry direct jump table. These instructions preserve EFLAGS and EAX.
The verifier accepts these specific register forms only when neither replaces
the selector, and still rejects branches into the protected setup. Positive,
selector-clobber, flag-clobber and bypass cases are in
[the focused tests](../tests/test_coff_switch_payload.py).


## Marisa source-shape findings

`exact-first-marisa-action-state` reproduces the complete 66,695-byte callable
and 67,936-byte envelope under VC8 SP1 `/O2 /GS- /GR /EHsc /MT`, with 125/125
owners. [The root note](MARISA_ACTION_STATE_2026_10_28.md) gives the hashes,
commands, relocation census and private result paths.

For actions 570–573, expand the volley into its actual branch arms and give
its positive and negative loops separate counter lifetimes. This shape removes
the extra eight-byte frame area and recovers the native `0x4C0` frame and
scalar slots. Keep the conditional packet level initialization as one store
per path. Merely shrinking the two partially initialized 307/308 arrays from
three floats to two also produced the right frame size, but moved their homes
and other payloads incorrectly. That trial was rejected; exact source retains
the three-float arrays and their unwritten third elements.

In 565–568, Y is computed as a double before the packet branch and narrowed to
float separately at each spawn call. A cached float Y emits one narrowing
before the branch; the target emits one in each call arm. Moving the float
cast changes precision and lifetime, so inspect the whole call site. Negative
integer offsets also use explicit float conversion where the target emits
`fisub`; widening the integer directly to double instead emits `fild/fsubp`.

Independent frame guards matter in 307/308/547: put the sequence test outside,
then test timer/frame separately for each arm. Combining the timer into the
outer guard caches the frame index and removes two native instructions.
Likewise, flatten the two frame guards in 615 while retaining the sequence
reread after its spawn calls; an extra outer sequence guard delayed the
shared constant-40 load. Separate the two action choices in 310 with an early
return to recover the physical set-action-2 tail and its consumers.

Use the target's physical action order: 658, 611, then 610. Reordering these
blocks recovered the remainder register in 658, its shared landing tail and
612's volatile vcall registers. In 525, the observed thresholds are explicitly
`>=4`, `<=3`, and `<=1`; equivalent bounds change reuse of the live constant 3.
These are local observations, not a rule to normalize bounds across a root.

The full comparison corrected actions 730/732's destinations to 731/733 and
retained both repeated flight-release gates. It also fixes the association in
720's horizontal velocity to `(destination - x) * rate * facing`, allowing the
rate to remain live for vertical velocity. Arithmetic association, callback
rereads and unwritten packet fields need target evidence even when a retained
candidate has the right action labels and direct-call counts.

## Sakuya source-shape findings

`exact-first-sakuya-action-state` reproduces the complete 76,336-byte envelope
at `0x004CADB0`, including ten remote code chunks, fourteen tables and all
2,805 relocations. The [root note](SAKUYA_ACTION_STATE_2026_10_28.md) preserves
its main boundary, owned-byte accounting and commands.

- **Keep independent guards independent.** Separate `ENTRY(1)` / `ENTRY(2)`
  tests in 404–406, 414–415 and 565–566 preserve the native time-counter
  lifetime. A shared outer time test caches the timer instead. In 520/521 and
  525/526, keep only sequence zero as the outer guard and repeat the timer
  test in each frame arm. The observed frame/timer order varies by action.
- **Let VC8 extract repeated arithmetic.** In 400/402, repeating `word_732 % 3`
  in the two sequence branches recovers the common leading division and native
  volatile registers. An explicit cached remainder changes those registers and
  breaks shared virtual-call tails. In 304, read the sequence member directly;
  a cached short introduces two extra jumps around the landing alternatives.
- **Use direct arguments and their observed precision.** In 605, cached facing,
  X and Y carriers prevent the native flash tail from merging with 607. In
  565/566, inline facing and trig expressions in the spawn arguments. For
  411/415/416, `30.0 - absolute(2.0 - i) * 2.0` preserves the double subtraction;
  a float temporary added to itself introduces narrowing and changes packet
  weights. Action 416 uses `30.0 + y_f0 + i * 6.0`; the second level-two arcs in
  546/548 use `i * 40.0 + y_f0 + 40.0`.
- **Recover each scalar lifetime.** In 720, declare the random float angle
  before the difficulty switch and keep each loop counter local to its arm;
  this also restores scalar slots in unrelated movement cases. In 721's
  hardest arm, a live double `offset = i * 15.0` before the payload assignment
  preserves multiply-before-member-load order. Action 603 similarly needs a
  float angle product before adding 15 degrees. In 730's easy arm, separate
  double row lifetimes recover both volleys; the first Y expression is
  `URAND(20) + (y_f0 + 10.0 + row) - 10.0`.
- **Retain the difficulty structure.** Story arms appear in source order
  3, 2, 1, 0. In 740, write the identical assignments in their separate cases
  and let the compiler merge them. The second volley uses a nested switch
  with cases 2 and 3 sharing a body. An equality disjunction emits two compares;
  a hand-written unsigned range changes volatile-register choices across the
  root. Preserve the uninitialized default reads.

The 95 payload homes include twelve four-float arrays passed with count three.
Initialize only the three target-written elements. Shrinking their storage loses
48 frame bytes; using a three-item aggregate initializer for a four-element array
adds unwanted fourth-element stores. The complete match supports this recovered
allocation; the original declarations remain unknown. Finally, action 10's
zero-input branch precedes its nonzero branch in the natural source.


## Alice source-shape findings

Alice's complete 44,072-byte code/switch payload is exact under
`exact-first-alice-fighter-update`; the [root note](ALICE_FIGHTER_UPDATE_2026_10_25.md)
records its scope and commands.

A single `if (word_186 != 0 || related_170->word_48c != 0) return;` recovers native
tail sharing. Two separate early returns produce the same entry instructions
but different common tails across the root: combining them raised the owner
diagnostic from 35/104 to 96/104 and closed every direct-call-count difference.
The final independent entry guards in 404/406 recover their time-counter
lifetime; the sequence-eight action-nine call continues into threshold checks.

Callback snapshots can distort global allocation as well as behavior. In
308/309, reload facing inside every request-loop iteration. Negate the float
index before multiplying by double 60. Direct velocity-member updates in 310
also recover the native temporary, while a separate float carrier changes it.

Packet declarations need a whole-home census. Alice 570/571 reserve three floats,
pass count four and leave the fourth transmitted word unwritten. Four-float
storage gives the wrong frame and moves other packet homes. The final complete
match supports the twelve-byte allocation; preserve the target overread.


## Tenshi source-shape findings

`exact-first-tenshi-action-state` matches 47,784 physical code bytes and the
48,968-byte six-table payload, with 107/107 owners. The [root note](TENSHI_ACTION_STATE_2026_10_27.md)
records full hashes, relocation counts and the seven alignment bytes excluded
from authored credit.

An initialization helper must reflect each site's actual writes: 560/561
initialize only burst slots 1/2, whereas 565/566 initialize all three. Removing
the two extra stores also fixed twelve other packet homes. Direct arguments
in 605's surface burst recovered the 602/605 shared landing tail and removed
32 bytes; changing every burst together instead damaged unrelated sharing.

Keep independent story/frame guards and immediate cleanup returns. In Tenshi,
224's explicit advance return restores the 201/224 tail owner; 604's independent
frame tests recover its zero register. Flattening the story helper into two
conditions fixes entry constant initialization. Even declaration order can
matter across the root: 99's index-before-pointer form preserves 740's FADD
operand order, while direct indexing matches 99 but changes that later block.

## Late-roster source-shape & `c2.dll` findings (Patchouli through Yukari)

The final seven exact Fighter `+0x28` roots established additional reusable VC8
SP1 `c2.dll` rules (full proofs in
[VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md)):

- **Lifting a zero-cost carried x87 `0.0f` interval (Patchouli `0x0050F200`):**
  General `Color` (`0x10B0CF40`) keeps `0.0f` in `st(0)` across the switch only
  when its interval spill cost is strictly positive. Separating the two
  `if (sequence_index_13e == 2)` guards in `201`/`224` let `0.0f` flow along the
  false edge (`+4` net cost). Writing `case 209:`, `case 212:`, `case 221:`
  separately also matched VC8's 17-iteration `FgDoLateFlowOpts` (`0x10B2C950`)
  merge order so `210` and `222` stay distinct.
- **Nested `if` vs flat `&&` in `InsertAdditionalSplits` (Yuyuko `0x0055D850`,
  Komachi `0x005E20E0`):** When a long-lived `1` constant splits across a
  saturated switch header, nesting `if (a) { if (b) { if (call()) ... } }` puts
  the call block's fresh region ahead of the non-call guard edges in the merge
  block's predecessor list, preserving local `mov ebx, 1` / `mov edi, 1` hoists.
- **Avoiding VC8 LICM `qword` spills and matching float loop limits (Komachi
  `0x005E20E0`, Suika `0x00598990`, Udonge `0x005BFD50`, Remilia `0x00545090`):**
  Omit intermediate `double angle` locals when `jitter + 180.0` would LICM-spill
  (Komachi `730`); use `float limit = static_cast<float>(byte_609 + 5.0); float
  m = 0.0f; double count = limit; if (0.0 < limit)` to pin `[esp+0x18..0x1f]` and
  `fstp [esp+0x20]` scheduling (Suika `525`/`526`); keep `float scale =
  field_7a8; float alpha = scale * word_7a6;` to preserve x87 operand order
  (Udonge prelude); and dispatch `0x00435160` through `+0x04` subobject members
  and `0x0045C030` through `owner_168` where target loads `[esi+0x168]` (Remilia).
- **Global constant priority (`CONST(0) -> EBP` vs `CONST(1) -> EBX`) in
  `c2.dll:0x10B14E2A` (Yukari `0x0057B030`):** When `CONST(6)`/`CONST(4)` split
  `CONST(0)` and `CONST(1)`, separate `case 2:` / `case 1:` in difficulty
  switches let `CONST(70)` take `EBP` before `TailMerge`, and unnesting repeated
  `!frame_timer_142` checks into sequential `if (!frame_timer_142 && ...)` guards
  shifts `CONST(0)`'s priority by `+8` with zero extra bytes. Write counted loops
  with `for (int i = 0; i < count; ++i)` (not `do/while (--count)`) when a
  pre-loop store schedules before loop-counter setup (`burst910`), and split
  `if (entry(1))` / `if (entry(2))` to select the native shared tail (`404`).

## 7. Roster Object `+0x28` Update Roots: Reusable Workflow & Lessons

The following table retains the target stack and LEA observations used during
reconstruction under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`. Current
acceptance is recorded in `matches.csv`; unresolved details belong in each
character's note. Per-case tools live under
`build/object-update-work/tools/{casediff,convert2,payload_contract,pretty,rawdiff}.py`.

| Character | Address | Callable B | Target `sub esp` | LEA slots | Status / remaining blocker |
| --- | --- | ---: | --- | ---: | --- |
| Remilia | `0x00557690` | 17,793 | `0x20` | 2 | **Exact** (`e8c10302`, 18,388 B payload) |
| Yuyuko | `0x0056F700` | 34,278 | `0x238` | 46 | **Exact** (`b9cd676f`, 35,060 B payload) |
| Iku | `0x00632C30` | 33,617 | `0x258` | 48 | **Exact** (`4a412def`, 34,524 B payload) |
| Yukari | `0x0058DB80` | 33,972 | `0x260` | 48 | **Exact** (`4d93f102`, 34,800 B payload) |
| Tenshi | `0x0064CD50` | 41,001 | `0x2a8` | 53 | **Exact** (`d7b81e0e`, 41,984 B payload) |
| Patchouli | `0x00520890` | 50,649 | `0x3e0` | 80 | **Exact** (`e3effbe6`, 51,564 B payload) |
| Suika | `0x005B0460` | 52,190 | `0x360` | 67 | **Exact** (`1c6d2ace`, 53,012 B payload) |
| Aya | `0x0061A290` | 19,522 | `0x20` | 1 | **Exact** (`d9973c69`, 19,992 B payload) |
| Sakuya | `0x004E0D30` | 28,985 | `0xd0` | 13 | **Exact** (`exact-first-sakuya-object-update`, 29,476 B payload) |
| Alice | `0x004FCAB0` | 62,278 | `0x348` | 40 | Nonexact: case 827 branch target and case 849 color-register choice; [current note](ALICE_OBJECT_UPDATE_2026_10_28.md) |
| Youmu | `0x0053CEA0` | 25,944 | `0x48` | 2 | Nonexact: case 930 c4 tail merge; [current note](YOUMU_OBJECT_UPDATE_2026_10_25.md) |
| Reimu | `0x00496540` | 46,138 | `0x438` | 77 | Nonexact: case 817 immediate shortening and block placement; [current note](REIMU_EVIDENCE.md) |
| Udonge (Reisen) | `0x005D46C0` | 42,688 | `0x2d0` | 58 | Nonexact: case 802 receiver hoist; [current note](UDONGE_OBJECT_UPDATE_2026_10_28.md) |
| Marisa | `0x004BBE00` | 48,771 | `0x340` | 66 | **Exact** (`exact-first-marisa-object-update`, 49,744 B payload) |
| Komachi | `0x005F9420` | 27,874 | `0x40` | 4 | **Exact** (`exact-first-komachi-object-update`, 28,520 B payload) |


### Key breakthroughs proven on `RemiliaObject` (`0x00557690`) through `YukariObject` (`0x0058DB80`)

Yuyuko (`0x0056F700`) added three whole-function rules on top of the list below.
First, write fades with positive polarity (`if (a >= t) a -= d; else { retire(); return; }`).
Second, pass `static_cast<unsigned char>(facing_104)` and `params_340[i]` directly
instead of copying them into locals. Removing synthetic alias locals alone snaps
dozens of packet-array stack slots at once (151 hunks on Yuyuko; all 48 slots on
Iku). Third, write spawn bursts as `for (int count = 0; count < N; ++count)` loops;
the countdown `do`/`while` form flipped two unrelated x87 `fadd` operand orders.
Details are in the [Yuyuko note](YUYUKO_OBJECT_UPDATE_2026_10_25.md).

Yukari (`0x0058DB80`, 33,972 / 34,800 B exact; [note](YUKARI_OBJECT_UPDATE_2026_10_25.md))
added five rules:

- Owner fields that VC8 treats as non-aliasing are arrays (`float[4]` at
  `0x7ac`).
- A return block the target places below the normal path is written as
  `if (ok) { ... } else { ...; return; }`.
- Some small `switch (g_match_identifier)` blocks are written in reverse
  case order (`case 3, 2, 1, 0`).
- VC8 assigns packet arrays to stack slots in first-use order, not
  declaration order.
- To prevent an earlier `retire(); return;` copy from absorbing a later
  conditional retire via `c2.dll:0x10B30D90` (`CanFoldBranch`, which requires the
  branch target to be the immediately following tuple), wrap the outer pointer
  check as `if (related_34c != 0) { ... if (cond) { retire(); return; } } else {
  retire(); return; } break;` so the `else` block sits between the inner test and
  `break;` (`851`/`854` `seq 4`).

Iku (`0x00632C30`, 33,617 / 34,524 B exact; [note](IKU_OBJECT_UPDATE_2026_10_25.md))
added four more rules:

- Use `FADEGT` (`a > t`, emitting `jbe`) wherever target fades branch on `<= t`
  instead of `< t`.
- Split combined `if (emit_repeated(...) || ...)` early-retire guards into two
  separate `if` statements when the target hosts the shared `STEP()`/footer
  block on a later sequence case (`813` `c5`, `815` `c4`).
- In `c2.dll:0x10B581F0` (`HoistEnterLoads`), float-constant `ENTERLOAD`s
  hoisted to a switch header are appended in the footer's predecessor-list
  visit order. Writing `if (related_34c) { ... } else { ... } break;` (one
  shared exit instead of an early `break;` inside `if`) placed `case 0` ahead
  of `case 2` in `900`'s footer predecessor list, flipping `fld [6.0f]; cmp;
  fldz` to `fldz; cmp; fld [6.0f]`.
- Bind `double scale = scale_x_11c; SCALE(scale + field_370);` to preserve
  `fld [esi+0x11c]; fadd [esi+0x370]` when VC8's global commutative order
  prefers `[esi+0x370]` first.

Tenshi (`0x0064CD50`, 41,001 / 41,984 B exact; [note](TENSHI_OBJECT_UPDATE_2026_10_25.md))
added four more rules:

- Check oversized packet slots used as loop scratch (`float p584[4]` in `801
  seq 4`, passing count 3 while storing loop angle in `p584[3]`) whenever
  standalone `sub esp` is 8 bytes larger than target and leaves an alignment
  gap.
- Dispatch `0x00434EE0` (`fill_stage_surface_range`) as `__thiscall` on the
  `+0x130` subobject (`surface_130`), not `__stdcall`, and expose fixed owner
  arrays (`terrain_y_7a4[8]`, `pillar_x_7c4[12]`, `pillar_y_7f4[12]`).
- Converting all counted/float loops to natural `for` loops and removing
  synthetic alias locals (`double y = y_f0`, `float heading = ...`) tips
  `StackPack`'s cumulative `-672 <-> -680` bucket weights across the entire
  function at once (505 -> 12 raw hunks in one pass).
- Writing `case 900 c1` as `if (word_364 == 0) { ... } else { SCALE(*0.95f);
  FADE(10, 10); } break;` instead of fallthrough raises the shared rounding
  temp's reference count into `esp+0x20` while preventing a false tail-merge
  in `900 c3`.

When a residual resists black-box trials (such as `HoistEnterLoads` in Iku or
`CanFoldBranch` in Yukari), trace `c2.dll` directly inside Wine with
`winedbg --gdb --no-start --port <N>` plus a short Python `gdb` script setting
breakpoints on the relevant `c2.dll` VA (`0x10B306C0`, `0x10B307E0`,
`0x10B30D90`, `0x10B581F0`). One trace usually identifies the exact CFG predicate
in minutes.

0. **Use the real multiple-inheritance `CObjectBase` (`+0x330`) + `AttackBase` (`+0x000`) hierarchy and `CObjectBase::retire()`.**
   In TH10.5 (`src/characters/CharacterObject.hpp`), every CharacterObject inherits
   from `CObjectBase` (non-virtual, placed by MSVC at `+0x330`, holding `lifetime_330`)
   and `AttackObject` (primary vtable at `+0x000..+0x330`). Putting `retire()`
   (`--lifetime_330;`) on the `+0x330` base class and `x_ec..byte_184` on the
   `+0x000` base class simultaneously fixed three compiler-level diffs that flat
   structs could not reproduce:
   - Prevented VC8 from CSE-ing `time_counter_144` across `retire()` in `811`
     (restoring `or eax, -1` and immediately fixing `826`'s 4-byte tail-merge collision).
   - Prevented VC8 from hoisting `mov eax, [esi+0x348]` above `add [esi+0x330], -1` in `998`.
   - Flipped `velocity_x_f4 += field_380` (`AttackBase` + derived) to target
     `fld [esi+0x380]; fadd [esi+0xf4]` in `815`.
   - Also check BGRA fade store order (`color_a`, `color_g`, `color_b` vs `color_a`,
     `color_b`, `color_g`) and use positive `if (alpha >= N) { ... } else { retire(); return; }`
     (`>` for `<= N` / `jbe`) on tail-merged cases so `FgOrderBlocks` hosts the
     post-switch footer behind the exact target case and lets `TryTailMerge` fold
     sibling tails automatically.
1. **Eliminate VC8 LICM `qword` spills on `float count` loop bounds (Youmu `0x0053CEA0`).**
   Under VC8 `/O2`, `for (float n = 0; n < count; n += 1.0)` and `for (int n = 0;
   n < count; ++n)` hoist `(double)count` into a `qword` stack spill (`fst qword`)
   and compare with `fcom qword; test ah, 5; jnp`. Rewriting as
   `float n = 0; if (0.0 < count) { do { ... n += 1.0; } while (n < count); }`
   (and `int n = 0; if (0.0 < count) { do { ... ++n; } while (n < count); }`)
   emits exact `fcom qword [0.0]; test ah, 0x41; jne` + `fcomp`/`fcompp; test ah,
   0x41; je` with zero `qword` spill.
2. **Use `signed char` for `-1` byte fields (`byte_17c`, `byte_33c`) and `signed char layer`.**
   Assigning `255` to an `unsigned char` field creates a global `0xff` constant in
   `c2.dll` that steals `bl` from `ebx = 2` across multiple cases and breaks tail
   merges. Declaring `signed char` and assigning `-1` shares `0xffffffff` with
   `retire()` (dropping Youmu from 23 to 5 hunks in one edit). Likewise,
   `spawn_unparented(..., unsigned char facing, signed char layer, ...)` with
   `static_cast<signed char>(2 * (cond) - 1)` emits exact `add al, al; sub al, 1`.
3. **Match array scope & size to VC8 stack coloring (block-scoped vs function-scope arrays).**
   - Block-scoped arrays (`float pkt[3]` inside a case/if block, while shared
     arrays stay at function scope only when truly live across blocks) overlap
     compiler `qword` temps under standalone `/O2` (`Remilia` `-32`, `Youmu`
     `-40` shrinking `0x50 -> 0x48`, and `Komachi` `sub esp, 0x40` with all
     65/65 stack slots exact).
   - Function-scope address-taken arrays do NOT overlap `qword` spills under
     standalone `/O2` (external `spawn_unparented` may escape the pointer),
     which previously caused `Komachi`'s artificial `sub esp, 0x48` frame until
     its four function-scope packet arrays were replaced with ordinary
     block-scoped `float pkt[3]` declarations.
4. **Account for `c2.dll:0x10B306C0` / `0x10B307E0` (`TailMergeLabel` / `TryTailMerge`) full-block mechanics.**
   Partial-block merges require `matched_cost + max(A->saved_bytes, B->saved_bytes) > 20`;
   full-block matches (`CanFoldBranch` at `0x10B30D90`) bypass `> 20` AND skip
   updating `saved_bytes`; when `swapped == 1`, `TailMergeLabel` restarts from the
   head of the label's predecessor list (`0x10B307BF`). This explains Youmu's sole
   remaining 2-hunk (`+14 B`) residual in `case 930 c4`.

### How Object `+0x28` roots differ from Fighter `+0x28` roots

1. **Mixed per-case `return;` vs post-switch `FRAME_EXIT()` (`break;`).**
   Many Object cases end with `if (advance_frame_and_dispatch()) --lifetime_330;
   return;` so VC8 `TailMerge` hosts the shared copy inside an early case, while
   specific cases (and `default:`) `break;` into a post-switch `FRAME_EXIT()`.
   Matching which cases `break;` vs `return;` closed `AyaObject` (`0x0061A290`,
   exact) and closed `SakuyaObject` `case 901 c1` (`-85 B`) and `case 998`.
2. **Typed BGRA color channels on `AnimationSpriteState` are mandatory.**
   Writing `reinterpret_cast<unsigned char *>(this)[0x113] -= N` creates a
   `char *` aliasing barrier on `this` in VC8. That single cast blocked
   `sequence_index_13e` CSE into `cx` across six cases (`801`, `807`, `820`,
   `821`, `853`, `854`) and blocked `mov al, [esi+0x113]` / `fstp [esi+0x120]`
   scheduling in `903`. Using the typed `color_b_10c..color_a_10f` fields in
   [AnimationSpriteState.hpp](../src/battle/animation/AnimationSpriteState.hpp) fixed all
   seven cases immediately (verified byte-neutral on all exact consumers).
3. **Never introduce `short const sequence = sequence_index_13e;` unless target
   actually jump-threads it.**
   A local `short` copy lets VC8 prove `sequence == 1 => sequence != 2` and
   jump-thread past later `if (sequence == 2)` checks. Reading
   `sequence_index_13e` directly (once `char *` aliasing is eliminated!) lets
   VC8 CSE `movzx ecx, word ptr [esi+0x13e]` *after* jump-threading, keeping
   every `cmp cx, 2` intact.
4. **Byte-width ABI on `emit_fighter_effect_433cc0` (`0x00435240`) and
   `spawn_unparented_related_object` (`0x0064CCB0`).**
   Declare the direction parameter as `unsigned char` (or `signed char`), not
   `int`, so negated facing emits `movzx edx, [esi+0x104]; neg dl; push edx`
   with no extra zero-extension (`Aya 850`/`851`), matching `AliceFighter` and
   `Youmu`. Keep `object_x_0e8 - 100 * facing` in `float` (no
   `static_cast<double>`) when target emits `fisub dword ptr [esp+disp]`.
5. **Typed owner/peer views and `double object_y` frame alignment.**
   - Start with a clean typed view header (`*ObjectActionView.hpp` /
     `*ObjectUpdate.hpp`) with compile-time `offsetof` asserts; keep raw
     `byte_at`/`float_at` casts out of the action body.
   - Check the entry prologue first: `push ebp; mov ebp, esp; and esp, -8; sub
     esp, 0x20` is triggered by a spilled `double` local (such as `double
     object_y` in `aya_stage_surface_height_at_x(this) >= object_y`). Evaluate
     `object_y = sprite_004.object_y_0ec` lazily inside `||` via the comma
     operator when target emits `fld [esi+0xf0]; fstp qword ptr [esp+0x18]`
     only after the integer guards.
   - Beware `__forceinline` wrappers in 60 KiB+ Object roots (e.g. `AliceObject`):
     plain `inline` is *not* inlined at that size and leaves unresolved external
     symbols; only keep `__forceinline` on tiny non-returning helpers verified
     against target call counts, and never hide early `return;` inside them.

### Commutative x87 operand order follows symbol numbering

The load order of `a + b` (for example `fld [eax]; fadd [esi+0x37C]` versus
the reverse) is set in `OptFuncExpr`, the first pass after `GlobalOptimize`.
`OptLeftWeightTree` gives each node the value `OptHashNode | OptNodeComplexity`
and merge-sorts commutative operands with `OptCmpHashVal`. A leaf's hash is
built from its symbol number (`[sym+0x1C]`), and temporaries are numbered in
creation order across the whole function.

Two consequences:

- Swapping the operands in source, adding casts or inserting blank lines
  changes nothing.
- Adding or removing a statement that creates temporaries can flip operand
  order in unrelated later actions. In Reimu, merging or splitting one retire
  test in 817/848 flips sites in 869, 901 and 908.

So when every such site already matches, the temporaries created before them
probably match the original too, and a remaining difference elsewhere should
come from labels or late passes. To find where an order changes, watch one
`OPADD` across the PreLower steps with
`build/udonge-headmerge-work/opsteps.gdb`, and print the sort keys with
`sortkey.gdb`. Reimu 908's add has the keys `0103075A` and `01030756` both
before and after the 848 split. The two subtrees trade keys, which means their
leaf symbol numbers traded places. Such a flip cannot be fixed at the
flipped site; the statements that create temporaries earlier in the function
have to match.

### Transitional constructs for a single late-pass decision

When a gdb veto of one late-pass decision makes a root exact but no natural
source form is known, a zero-byte construct can sometimes stand in. Mark it
`TRANSITIONAL` in the source, ledger evidence and unit notes, and keep
looking for the original form.

- **Keep a constant live at a join:** `if(x<K) f(); else f();` with identical
  call arms keeps the compare with `K` until register allocation, then tail
  merging folds the arms and the dead compare disappears. Compare a value that
  is loaded anyway right afterwards, or the load stays. Alice 849 used this
  for 150.
- **Block one head merge:** a `_ReadWriteBarrier()` (`<intrin.h>`,
  `#pragma intrinsic`) at the start of one successor becomes that successor's
  only DAG head in `FgTryHeadMerge`, so nothing is hoisted. It emits no code.
  Udonge 802 used this.
- **Distinguish one pair of retire tails:** put the same `_ReadWriteBarrier()`
  before the terminal write on both paths that should merge. In Reimu this
  prevents the common-tail merge into 800 but lets the 801/811 pair match.
  Putting it only at 811 prevents both merges.

### Label reference order drives final-flow merges

The final-flow merges compare a label's jumps in reference-list order, so
which jumps get paired, and which block becomes the host, depends on that
order. A jump is moved to the end of the list when it is threaded late
through a jump pad. Nested `if` blocks, and redundant conditions that only c2
folds (`else if(a<n)` after `if(a>=n)`), create such pads. Literal constants
(`if(1)`), `do/while(0)` and plain braces are folded by the front end and
change nothing. Youmu `0x53CEA0` became exact by reordering two fades this way
([note](YOUMU_OBJECT_UPDATE_2026_10_25.md#exact-match-2026-12-03)). To diagnose,
print `[label+0x28]` reference lines at `FgTryCommonTailMerge` entry
(`0x10B306C0`) and the threshold at `0x10B30B74`. Before searching for
source, veto single merges in gdb to confirm the target state.

### Object-root `c2.dll` pitfalls & fast diagnosis

- **Control `TryTailMerge` host selection via branch polarity (`0x10B307E0`).**
  When `case 2`, `case 3`, and `case 8` share a `> 20 B` suffix (e.g. Aya `903`
  fade `sub al, 0x14; g -= 20; b -= 20; jmp 0x61a41d`), `if (alpha < 20) {
  --lifetime; return; } alpha -= 20;` makes `case 8` host the suffix and forces
  `case 2`/`case 3` to emit inline `--lifetime; return;`. Flipping to
  `if (alpha >= 20) { alpha -= 20; ... } else { --lifetime; return; }` makes
  `case 2` host the suffix and restores exact tail-merging for `case 3` and
  `case 8`. Likewise, in 4-case difficulty switches (`Aya 902`), pairing
  `if (time > N || hp <= 0)` on `case 3/1` with `if (time <= N && hp > 0)
  break;` on `case 2/0` selects the exact `(3, 1)` / `(2, 0)` tail-merge host.
- **Keep the phase write with each motion exit.** In
  [Suika control mode `0x005AC680`](SUIKA_CONTROL_MODE_2026_10_24.md),
  branch-local scale/action publication alone did not recover the shared tail.
  Including the real phase write and returning from each edge branch made
  `FgTryTailMerge` keep the tail after the edge conversion; the center path
  then jumps backward to it. Moving labels or isolating the center exit did
  not reproduce the callback count and layout together.
- **Keep `float + float` operand order explicit (and watch global `FADD`/`FMUL`
  ties).**
  VC8 loads the RHS memory operand first for `float + float` when uncanonicalized
  (`sprite_004.reset_one_118 + state_370` emits `fld [esi+0x370]; fadd
  [esi+0x11c]`). When global CSE canonicalizes commutative `FADD`/`FMUL`,
  operand order can depend on local-symbol/block creation order earlier in the
  function (e.g., Patchouli `0x00520890`: removing synthetic `float speed` in
  `case 800` aligned all seven `FADD` pairs, and `float dir = facing_104;` in
  `case 821 seq 8` kept `fild [esp+0x10]; fmul [ecx+4]`).
- **`RedunLoad` (`c2.dll:0x10B9F040`) `lea` constant derivation & `TailMerge`
  jump-target folding.**
  - `RedunLoad` (`0x10B9F040` -> `0x10C57820`) replaces `mov ebx, 1` with
    `lea ebx, [ebp + 2]` only when `RegAlloc` emits `or ebp, -1` earlier in the
    same basic block (Patchouli `case 815` `0x005220CD`, triggered by splitting
    `case 800`'s entry bounds check).
  - Wrapping a conditional burst before a trailing `retire(); return;` as
    `if (cond) { loop } retire(); return;` (instead of early-return `if (!cond)
    { retire(); return; } loop; retire(); return;`) lets VC8 redirect the skip
    branch to the shared bare `retire` epilogue (`0x00521636`) rather than an
    earlier `color_a = 0; retire()` epilogue (`0x00520C18`) — closed Patchouli
    `case 816` (`0x00522814`).
  - **Prologue reference hoisting (`Suika` `0x005B0460`).** Writing
    `int &ownerMode = owner_348->field_4b8;` before the primary switch when a
    case (`853`) checks that field after callbacks emits the exact prologue
    `lea eax, [ecx+0x4b8]; mov [esp+0x14], eax`.
  - **Preventing VC8 16-bit range folding (`Suika` `cases 812, 998`).**
    Removing a synthetic `short action = owner_348->action_id_13c;` local and
    reading `owner_348->action_id_13c` directly in both arms of
    `if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150)`
    keeps two explicit `cmp cx, 0x31 / cmp cx, 0x96` checks (while CSE still
    caches the single `movzx` load) instead of folding into `add reg, -0x32;
    cmp reg, 0x63; ja`.
  - **Splitting trailing `retire(); return;` checks (`Suika` `case 811`,
    `Reimu` `cases 800, 848`).** Writing independent `if (...) { action;
    return; }` statements instead of one combined `||` check matches
    `or ecx, -1; add [esi+0x330], ecx` register allocation, restores local
    `lea` constant derivation (`Reimu 848`: `lea edi, [ecx - 2]`), and shifts
    global `RedunLoad` constant-init order (`Reimu 800` split snapped
    `case 858` `0x49BAA2` `lea ebx, [ebp + 3]`, mirroring Patchouli
    `800 -> 815`).
  - **Inlining repeated owner-target loads (`Aya` `case 852`) and pointer-cached
    `FADD` order (`Reimu` `case 901`).** Reading `owner->target_170->facing`
    directly inside each branch instead of hoisting `int const nested_facing`
    keeps `fild; fld; fchs; fmulp` instead of spilling to `fimul`; caching
    `float *params = params_340;` before `params[1] + state_370` flips
    commutative `FADD` operand order to `fld [eax+4]; fadd [esi+0x370]`.
- **Pre-regalloc `TryTailMerge` cap (`c2.dll:0x10B321E8`) & `I1`/`U1` type check
  (`0x10BF7B50`).**
  - `0x10B321E8` (`cmp dword ptr [eax+0x3b], 0x64; jg`) skips pre-regalloc
    tail-merging on any label with `> 100` references (common on `L_ret` in
    giant Object switches), and `0x10B30B74` enforces a `> 20 B` suffix
    threshold under `/O2`.
  - `SingleOperandEqual` (`0x10BF7B50`) rejects merging `I1` vs `U1` operands
    even when lowered bytes match (`Alice 827 c2` vs `900 c3`).
  - Use a 2–3 case mini-reproducer + binary search over cases (`build/<char>-work/`)
    to separate local AST issues from whole-function `c2.dll` interactions in
    seconds before investing time in blind micro-edits.
- **Operational hygiene for fast, safe iteration:**
  Always wrap Wine/VC8 builds in `timeout 30`, run serial builds only (never
  concurrent Wine/cl.exe jobs), and replay only the affected unit (plus direct
  consumers if a shared header changed).

---

## 8. Roster Object `+0x3C` action-entry roots (12/12 exact — reusable checklist)

All twelve remaining Object `+0x3C` (`initialize_action_entry`) roots (89,252
callable bytes / 93,544 full switch-payload bytes) reached canonical exactness
under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT` by applying this short
checklist before any micro-tuning:

1. **Eliminate raw `char *` offset macros and explicit pointer-cache locals.**
   Replace `#define FIELD(t,o) (*reinterpret_cast<t *>(reinterpret_cast<unsigned
   char *>(this)+(o)))` and `float *const input = H;` with checked
   `offsetof`-verified typed struct views (`*ObjectEntryView`,
   `*EntryMotionView`, `*AuxiliaryView`, `*OwnerView`) and direct `params_340`
   accesses. This single pass resolved 100% of diffs in Patchouli (`10,831 B`),
   Yuyuko (`10,828 B`), Suika (`8,956 B`), Tenshi (`8,590 B`), and Yukari
   (`7,588 B`) on the first compile.
2. **Restore natural ascending numeric `case` order and remove synthetic
   `goto`s / hand-merged fallthroughs.**
   Never rearrange cases to match post-`TryTailMerge` physical addresses. When
   cases are ordered numerically with their own complete bodies, VC8 both
   tail-merges identical arms automatically and keeps `c2.dll:0x10D0F854`'s
   round-robin register cursor (`EAX`/`ECX`/`EDX`) aligned across cases. This
   closed Sakuya (`6,538 B`), Komachi (`6,216 B`, plus `double scale` in `817`),
   Youmu (`5,159 B`), Remilia (`4,997 B`), Reimu (`4,892 B`), and Aya
   (`4,531 B`).
3. **Check callee parameter widths against actual callee reads.**
   Keep `select_sequence(short)` and `replace_secondary(short, ...)` narrow when
   target consumes only the low 16 bits, and keep facing parameters byte-width
   where target avoids extra extension.
4. **Verify complete `switch_payload` ownership in `config/match-units.toml`.**
   Include every jump table, remap table, alignment byte, and bound tail jump
   (using the mangled symbol name in `rel32_targets` so
   `scripts/coff_switch_payload.py` verifies the external `REL32` binding).

See [VC8_SOURCE_SHAPE_PATTERNS.md](VC8_SOURCE_SHAPE_PATTERNS.md) for the exact
instruction signatures and `c2.dll` mechanics behind each rule.
