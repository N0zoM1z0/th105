# VC8 source-shape patterns from target residuals

Each entry names a target signature, the source shape that reproduces it and
the function where it was proven.

## Patterns that produced exact matches

**Local references and shared locals change register coloring.** Binding a
member subobject to a local reference (`Progress &p = this->progress;`) or
funnelling two branch results through one local before a single store can
leave every instruction in place but give the wrong registers. In the Arcade
finalizer 0x473110, reading the list and round through the receiver accessor
at each use produced the native `SETE CL` and EDI switch index, and storing
each stage choice directly into the destination produced the native `SETE
DL`. When only registers differ, try removing such locals before tuning
expression forms; the rotation rule below explains why.

**Local temporaries rotate through EAX, ECX and EDX.** Values that global
`Color` leaves uncolored get a register in the per-block lowering pass
`c2.dll:0x10bda5c0`, which calls `0x10bda7c0` for each new temporary. A
temporary with a copy-derived preference takes that register without moving
anything. Otherwise the DWORD rotating path scans `EAX, ECX, EDX` from
`0x10d0f854`, wrapping to EAX at the end of the caller-saved part of the
register class (`0x10d0cfd0`). It takes the first free register outside the
temporary's conflict set and advances the pointer. If all three are
unavailable, the separate fallback can take a callee-saved register without
advancing. See the [package opener control](PACKAGE_FILE_ENTRY_2026_10_19.md#allocating-the-node-reload-in-esi-does-not-advance-the-rotation).
The pointer resets at the start of each function and advances in
block-processing order, so one extra or missing local temporary anywhere
earlier changes the register of every later temporary. That is why one
added `SETcc` rotated the Arcade bytes, and why a local can change registers
when a value elsewhere moves between global coloring and local lowering.
`build/tools/local_alloc_probe.py` logs every pick (path, pointer, register,
instruction) when run through `build/tools/link_trace.py` for an LTCG unit;
`build/tools/probes/local_alloc.gdb` does the same for a direct `cl` compile.
The LTCG probe's `FORCE=pattern=reg` option moves the pointer before a
matching pick, and `GFORCE=pri/d9/d16=reg` overrides a global `Color` choice.
These forced runs show which allocation the target needs before you search
for the source that produces it.

**How `Color` priorities accumulate.** The priority that orders global
coloring (field `+0x0C` of each candidate record, printed as `pri` by the
traces) is summed block by block at `c2.dll:0x10b11480..0x10b114e3`. For each
block, the allocator computes a factor: a per-block count times the block
weight (`edi * [esp+0x28]`). Each candidate referenced in the block gains
`references * factor`; each candidate merely live through the block loses
the factor (or the bare weight in one mode). A value with many uses in a few
blocks therefore beats one that is live across many blocks. To flip two
priorities without changing emitted bytes, change which blocks a value is live
through or referenced in, not how an expression is spelled. In the system
effect pool the fresh object (0x54) still beats the recycled slot (0x4D) for
every constructor and acquisition spelling tried. Run `build/tools/c2_trace.py` with
`GDBSCRIPT=build/tools/probes/watch_priority.gdb`, `FNSUB` and
`WATCH=name=address,...` to log each write to a record's `+0x0C`; record
addresses repeat between runs of the same compile.

**How `Color` breaks ties between free registers.** Before choosing, the
cost routine at `c2.dll:0x10b14b70` clears a per-register weight table at
`0x10d14f10` and walks the candidate's interference neighbors. For each
neighbor whose field `+0x40` is positive, every preference edge of that
neighbor (`+0x38` list: target register record, amount) adds its amount to the
candidate's weight for that register, but only if the register is in the
neighbor's own allowed set. A neighbor that can use exactly one register adds
`+0x40 * 100` to that register. The candidate's own preference edges then
subtract their amounts. `Color` takes the lowest weight in the order EAX, ECX,
EDX, ESI, EDI, EBX, EBP. So a free EAX loses only when a live neighbor wants
it, when a neighbor is pinned to it, or when the candidate prefers another
register; with no such edge the first free register wins. Log these terms with
breakpoints at `0x10b14bd2` (neighbor, its `+0x40` and preferences),
`0x10b14c2c` (neighbor preference added), `0x10b14caa` (single-register
neighbor) and `0x10b14d59` (own preference). Create software breakpoints after
`c2.dll` loads: the probe already uses hardware slots.

**Inline wrapper constructors add invisible coloring candidates.** An inline
constructor whose only work is to call an out-of-line member or base
constructor emits no extra code. Its adjusted `this` is still a separate
candidate in global coloring, and it raises the priority factor of every block
where it ends. In the system effect pool 0x456B70 this was the whole residual:
treating the out-of-line function 0x421FF0 as `AnimationObjectBase`'s own
constructor, with the contained state left constructorless, removed the
candidate and gave EDI to the slot instead of the fresh object. If an out-of-line
function is only ever called to construct one base or member, consider making
it that class's constructor. Check every target caller before you rename it.

**Reduce the function to a standalone file for fast trials.** Copying the
function with minimal stand-in types and compiling it with `cl /O2 /GS- /GR
/EHsc /MT` takes about a second per variant. The Arcade reduction reproduced
the old 270-byte output exactly and the fix transferred unchanged to the real
unit. A COFF compile of an LTCG unit's TU can also reproduce a local block, as
it did for the markup `<br>` sequence, but check that first.

**Integer comparisons can retain the written cutoff.** VC8 may emit
`x < 1` as `cmp x, 1; jge` and `x <= 0` as `cmp x, 0; jg`. A register
operand can also share its value with later instructions, as in
[Sakuya's object update](SAKUYA_OBJECT_UPDATE_2026_10_25.md#the-805-literal-groups-before-folding).
Off-by-one spellings are a large share of the residual in the giant
character functions. A greedy search fixed many at once. For each distinct
(operator, constant) pair, rewrite every matching integer field comparison to
its alternative (`< k` and `<= k-1`, `> k` and `>= k+1`), rebuild, and keep
the change only if the function's instruction diff shrinks and every other
function in the unit stays exact. It took the Alice CPU policy
0x4F4B80 from 91 to 40 differing instructions, Iku's object update 0x632C30
from 722 to 541 and Komachi's 0x5F9420 from 1064 to 949. Leave float
comparisons alone; see the next entry.

**Float comparisons: `!(a > b)` is not `a <= b`.** The two differ when a value
is NaN, and VC8 keeps the difference: after `fcomp`/`fnstsw`, a
`test ah, 41h; jp` or `test ah, 5; jp` sequence shows which ordered test the
source wrote. Komachi's action 214 0x5E3D97 needs `!(peer_x > self_x)`, Yukari's
object facing 0x593222/0x594B8F needs `dx > 0 ? 1 : -1`, and Yuyuko's action 720
guard needs an ordered `counter <= 100` test rather than an early return on
`counter > 100`. Also keep float temporaries as `float` when the target stores
and reloads them as m32 (Alice object actions 834/855, 0x502D4E/0x506CBD).

**One trailing return reached by an else-if chain, not repeated returns.** When
the target has several separate copies of a small return (`xor eax, eax; pop
ebx; ret`), including one right after the last test, write
`if (a) {...} else if (b) {...; return x;} else if (c) {...} return 0;`. VC8
duplicates the single trailing return into each predecessor. Separate
`return 0;` statements instead let the last one cross-jump into an earlier copy.
Proven on `update_profile_message` 0x43F6E0. The battle menu update 0x4407E0
needed the switch version of the same idea (cases ending in `break`).

**Switch lowering counts distinct case bodies, not distinct addresses.** VC8
decides between one jump table and a split decision tree before it merges
identical case blocks. `EffectObject::update` 0x659AA0 has 79 case values in
1..300, mapped to 62 distinct addresses. Written with shared labels
(`case 126: case 127: ...`, giving 62 bodies), VC8 splits off case 300. Each case
written separately, with duplicated bodies, gives the target's single 300-entry
table. Indexing that table through `ecx` also restores every
`mov ecx, esi` before the case calls. A greedy search shows only some groups were
duplicated in the original (126, 131, 135, 150, 151 and 162; 58, 102, 60 and 112
stay shared). This took the function from 55 regions to 24.

**Update a global in place, not through a local copy.** A global short that is
read before a branch and then updated in both arms
(`mov ax, [g]; ...; sub ax, cx` / `add ax, 1`) comes from
`g -= (flag & 1); if (g <= 0) ...` and `++g; if (g >= 499) ...`.
`short timer = g; timer = ...; g = timer;` narrows the arithmetic to 8 bits and
reloads `g` in each arm, and so does casting the flag to `unsigned char`. Proven
on `CBattleManager::update_event_timer` 0x472A70 (172 bytes).

**Late branch into the entry `return false` epilogue.** If a final test branches
back into an earlier `xor al, al; ret` while the fall-through returns true, write
one trailing `return true` reached from several paths. An adjacent
`if (x) return false; return true;` pair folds into `setne`.
Proven on `CProfileKeyConfig::capture_key_input` 0x44B540.

**Clamp with a repeated upper-bound test.** The signature is
`cmp v, hi; jg → hi; cmp v, lo; jge → (cmp v, hi; jle → v; else hi); else lo`,
with the operand re-read from memory each time. That is a macro clamp,
`max(min(v, hi), lo)`, written with the `std::min`/`std::max` comparison order. Use
`TH105_CLAMP` from `src/engine/MinMax.hpp`. The CRT `__min`/`__max` macros give `jge` instead of
`jg`, and the `std::` templates bind temporaries and grow the code.
Proven on `CMenuConfig` constructor 0x441520.

**AND of arithmetic sign masks.** Four `sar r, 31` results ANDed together come
from `(a >> 31) & (b >> 31) & ...` on `int`. An unsigned
`(a & b & ... & 0x80000000) != 0 ? -1 : 0` lowers to `neg`/`sbb` instead.
Proven on `test_point_in_rotated_box` 0x46B8B0
([note](COLLISION_SEMANTICS_2026_11_07.md)).

**Char local at the bottom of its slot.** When a single `char` whose address is
taken lives at offset 0 of a 4-byte slot, it is a by-value `char` parameter of an
inlined helper. Scalar `char` locals and `char[1]` arrays go at offset 3. Proven on
`CFileList::go_parent_directory` 0x4398B0.

**Typed fields instead of `char *` offset views.** A load hoisted above a byte
store in the target, such as a vtable load before `++state`, needs a typed member.
Access through `reinterpret_cast<unsigned char *>(this)[offset]` may alias
anything, so VC8 keeps the original order. Proven on the Arcade post pipeline
0x472F80. Offset-macro
sources such as the character input policies are candidates for the same fix.

**Offset macros, not an inline accessor template.** For typed offset fields, an
inline `template<class T> T &at(void *p, unsigned off)` hides the base from VC8's
memory disambiguation, so stores and x87 loads stay in source order. The macro
`*reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(this) + off)` lets
the scheduler interleave them the way the target does (`fld [f4]; xor ebx, ebx;
fld c; mov [180], ebx; fmul ...`). It also changes which duplicate tails merge.
Switching `Reimu_initialize_action_entry` 0x491C40 to the macro cut its diff
from 25 regions to 7. The exact sibling initializers already use the macro.
The giant action-state roots use a member `__forceinline` `at<T>()` template
that behaves the same way. Switching Tenshi's (0x63D3E0) to the macro removed
about 35 diff regions out of 1637. The other eight roots measured unchanged.
With the macro, VC8 also reorders independent stores, so a case whose stores
come out permuted needs a brute-force search over statement order, not reasoning
from the target order. The search made `Suika_initialize_action_entry`
0x5AD4A0 exact: case 402 became `I(0x180)=0; B(0x184)=1; ...` and case 542
became `I(0x180)=0; B(0x17c)=2; B(0x184)=1; B(0x750)=0;`.

**A bare tail case that the target places inside another case is a
fallthrough.** In 0x491C40, case 321 (`B(0x184)=1; ...; return;`) is only
`xor ebx, ebx; jmp tail`, and the target places it at the end of case 408. Writing
`case 408: ...; case 321: ...; return;` reproduces that layout. It also freed
case 304's merge into case 302's `B(0x750)=1` join, which our separate case 321
had been taking.

**Member stores through a materialized subobject pointer.** If the target writes
an embedded object's fields through a register that holds its address, use an
inline member on that object instead of `owner.member.field = value`.
**Loop induction base.** The array referenced first inside the loop body becomes
the loop's pointer induction variable. A local such as `row = items[i]` can
move that choice. Both were proven on `CTitle::render` 0x425740.

**Post-switch `advance_frame_and_dispatch()` places the shared `fstp st(0); call advance; ret` tail in `case 9` (or a later `break` case).**
Across the 15 roster Fighter `+0x28` roots (14 on `case 9`, and Iku on `case 781`), `case 0` never owns `fstp st(0); mov ecx, esi; call 0x4351c0; ret` and `case 9` does not hoist `mov ecx, esi` above `je`. Putting `advance_frame_and_dispatch();` immediately after the `switch` and exiting `case 0, 2, 4, 5, 9` with `break;` causes `c2.dll:0x10B281E0` to place the shared `advance` block right after `case 9` *before* x87 lowering (`0x10C28970`), which inserts `fstp st(0)` at `0x47973A`, blocks `mov ecx, esi` hoisting in `case 9`, and automatically keeps `6/7/8/9/306` distinct from `208..223`. Proven on `Reimu_dispatch_action_state_vslot28` `0x00478FA0` (81,550 / 82,924 bytes) and confirmed across all 15 Fighter `+0x28` roots.

**`c2.dll:0x10B30B97` tail-merge `saved_bytes` accumulator separates `case 214` from `case 404`.**
Under `/O2`, `0x10B307E0` rejects merging a 2-byte `call eax; jmp L_ret` tail (`2 <= 20`) unless the retained branch's `[branch + 0x1c]` (`saved_bytes`, capped at 20) was already raised by an earlier >20-byte merge. An artificial shared label placed right after `case 201` raises `case 201`'s `saved_bytes` to 20 before `case 214` is scanned, pulling both `214` and `404` onto `case 201`'s label where `0x10B30D90(214)` then swaps `214` into `404`. Inlining the landing statements in `case 226` and `case 414` raises `case 201`'s `saved_bytes` *after* `case 214` and *before* `case 404`, leaving `214` on `L_ret` while pulling `404`/`414` onto `case 201`'s label. Proven on `Reimu_dispatch_action_state_vslot28` `0x00478FA0`.

**`signed char` direction parameter enables `push ebx` (`-1`) reuse.**
Declaring `spawn_owned_object_via_manager`'s direction parameter as `signed char` (matching `facing_104`) lets VC8 emit 1-byte `push ebx` (reusing prologue `or ebx, -1`) instead of 5-byte `push 0xff` in Reimu action `730` (`0x0048C37A`). Proven on `Reimu_dispatch_action_state_vslot28` `0x00478FA0` and `Iku_dispatch_action_state_vslot28` `0x00620920`.

**Early `return;` inside `__forceinline` helpers reorders `L_ret` predecessors in `c2.dll:0x10B307E0`.**
In `TailMerge`, when two matching tails both satisfy `0x10B30D90` (`CanFoldBranch`), the first predecessor on the target label's list stays inline while later ones jump into it. Moving `case 214` and `cases 400..406` out of `__forceinline` helpers that contained early `return;` statements restored the original `L_ret` predecessor order, fixing four simultaneous tail-merge swaps (`214 -> 309`, `650 -> 201`, `406/416/417 -> 404`, and `414 -> 9`) in `Iku_dispatch_action_state_vslot28` `0x00620920`.

**`c2.dll:0x10C56F50` (`WidenBranches`) widens forward branches with `disp = 116..121` via phantom alignment slack.**
VC8 starts all branches as 2-byte short (`0x1c6`/`0x1c8`) and widens them to 6-byte near (`0xf`/`0x10`) in a fixpoint loop (`0x10B24EE0`). For a forward branch whose target label has not yet been visited in the current pass, `0x10C56F75` adds the pass's cumulative widening delta (`[esp+0x1c]`) to the label's previous-pass offset, while loop 16-byte alignment (`0x10B25058`) adjusts `current_offset` without updating that delta. Earlier 1–2 byte size deltas change modulo-16 alignment padding upstream, which changes the phantom slack added to later forward spans (`603` `+121`, `740` `+119`, `797` `+116`). Restoring upstream exact sizes (here, nested `if (frame_timer_142 == 0) { if (frame_index_140 == 14) ... }` in `404`/`406` so `AnimationObject_emit_effect` emits `push 1`) automatically restores all three 6-byte `0F 85` encodings. Proven on `Iku_dispatch_action_state_vslot28` `0x00620920`.

**Small x87 / integer idioms proven on `Iku_dispatch_action_state_vslot28` `0x00620920`:**
- `if (cond) spawn(..., 1, ...); else spawn(..., -1, ...);` tail-merges `call 0x465190` instead of a ternary `int` local.
- `+ static_cast<float>(word_738 + 100)` emits `fiadd dword ptr [esp+0x14]` without spilling (action `780`).
- `static_cast<signed char>(1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) < 50))` emits `cmp eax, 0x32; setb al; mov ecx, 1; add al, al; sub cl, al` (action `781`).
- `double step_y = field_73c; field_740 = static_cast<float>(step_y + field_740);` preserves `fld [esi+0x73c]; fadd [esi+0x740]` even when `field_740` appeared earlier in the function (action `781`).
- Calling `static_cast<unsigned>(selector_random_roll(...))` directly inside outer call arguments (not through a `__forceinline` wrapper) preserves right-to-left stack argument evaluation order (actions `602`, `781`).
- `switch (g_match_identifier) { case 1: ... case 2: ... case 3: ... }` emits the reverse-ordered `sub eax, 1; je` chain (action `730`).

**LIFO weight-sorted stack-slot packing (`esp+0x10` vs `esp+0x20`) proven on `Aya_dispatch_action_state_vslot28` `0x00602250`:**
Inspecting VC8 `/FA` listings shows `c2.dll` sorts non-address-taken stack temps and spilled locals by descending reference count and assigns them to a LIFO list of 8-byte-aligned stack slots (`-984` = `esp+0x20` first, prepending `-1000` = `esp+0x10` to the list head on the first live-range collision). Every lower-weight symbol scanned afterward hits the new head slot (`esp+0x10`). In Aya actions `720`/`721`, hoisting `float base;` before `switch (g_aya_action_match)` (13 uses -> placed in `esp+0x20`) and writing per-loop `for (float counter = 0.0f; ...)` (5 uses -> collides with `base`, prepending `esp+0x10` right between use-count 6 and 4) simultaneously resolved all 168 `esp+0x10` vs `esp+0x20` differences across 14 cases (`201`, `224`, `307`, `418`, `505..508`, `530`, `532`, `560`, `561`, `720`, `721`).

**Additional source shapes proven on `Aya_dispatch_action_state_vslot28` `0x00602250` (65,601 / 66,704 bytes):**
- Passing `aya_cosine(...) * radius * facing_104 + x_ec` and `aya_sine(...) * radius + (y_f0 + 100.0)` inline as `spawn(...)` arguments (without `double baseX`/`baseY`/`cosine` locals) prevents `mov al, [esi+0x104]` CSE across `movsx`/`movzx` and recovers all 13 `ORBIT_SPAWN` call sites (`case 740`).
- Declaring button hold counters (`0x6bc`, `0x6c0`, `0x6c4`) as `unsigned int` and testing `> 0` emits unsigned `ja`/`jbe` (`cases 525..529`, `550..553`).
- `int count; if (sbyte_608 >= 4) count = 4; if (sbyte_608 <= 3) count = 3; if (sbyte_608 <= 1) count = 2; for (int i = 0; i < count; ++i) { packet[0] = i * -20 + 20.0; ... }` emits the exact guard chain and VC8's synthesized induction variable (`sub dword ptr [esp+0x10], 0x14`) in `505..508`.
- Writing `packet[0..2]` assignments inside both `if` and `else` branches lets VC8 head-merge the common stores above `jne` (`case 606`), and keeping `float dx = ...; aya_atan(related_170->y_f0 - y_f0, dx);` in `AIM_SHORT()` preserves target `fld [esp+0x70]; fadd [esi+0xf0]` ordering in `case 529`.

**Extra checked-iterator range test after `begin()`.** A `+=` range check
directly after the `begin()` check means `begin() + n`. Look for a seek or
index helper called with 0. Proven on `CScenarioData::select_label` 0x455490, which also needed its search loop
written as `for (;;)` with the null exit first.

**`compare(0, size, ptr, 0)` means `== ""`.** An explicit compare call with
those arguments schedules differently from the inlined `std::string == ""`.
Map the `""` literal symbol in the unit's `dir32_targets`. Proven on 0x4317A0
([note](PROFILE_WRITER_CHECKED_DECK_2026_10_29.md)).

**Checked container comparisons kept under LTCG need `const_iterator`.** When
the target compares an iterator's container against a global list address on every
step, declare the loop iterators as `const_iterator`. Plain iterators let LTCG fold
those checks. Proven on 0x4194D0.
Linked units declare in-function alignment filler with `alignment_sites`.

**Compare in memory, then reload: two access paths.** A field tested directly
and then used inside an inline member of the object that contains it (or the
other way round) is not merged by VC8. The target then compares in memory and
reloads. Look for an embedded object whose inline members do the work. Proven on
0x4038D0 and 0x403840. The 0x45D040
deque rewrite showed the same effect.

**Rebuild before trusting a nonexact ledger entry.** Three functions were
already exact in their units but had never been accepted
([note](PENDING_EXACT_ACCEPTANCE_2026_11_14.md)). After a shared header change,
rebuild the units that hold nonexact functions, not just the exact ones.

**Grouped x87 stores mean a small unrolled loop.** When VC8 interleaves x87
stores with nearby integer stores but the target keeps them grouped, look for
array fields cleared in a short loop. `Yukari_reset_character_state` 0x58A470
stores its four portal floats in x/y/x/y order ahead of the counters. Four scalar
assignments in any order, chained assignment or a zero local all interleave.
`float portal_x_7ac[2], portal_y_7b4[2]` cleared by `for (portal = 0; portal < 2;
++portal)` is exact 125/125. The override also returns `int` like its slot-17
siblings, which is byte-neutral. The same holds for `import_ack_info_tail`
0x44E6D0 (now `CNetworkClient::import_setup`): its two side-tail copies are
`for (side = 0; side < 2; ++side)` over `MatchSetup::sides`. The
scalar copies scheduled the second store after the `leave` receiver load.

**A cap written as `__min` re-evaluates its operand.** `adjust_capped_counter_558`
0x45CED0 recomputes `counter_558 + amount` on the in-range path, with the merged
amount in EAX. The CRT macro `__min(counter_558 + amount, 500)` from `<stdlib.h>`
is exact. A named `capped` local, with an `if` or a ternary, lands the amount in
EDX, and `TH105_MIN` gives `jle` for `jl`.

**Texture handles are a 4-byte class, and the release has two overloads.**
`TitleResourceManager::release_title_resource_handle` 0x404D70 serves both
`release(unsigned)` and `release(DesignTextureHandle)`. The bodies are
identical, so the linker folds them into one function.

The evidence:
- All 81 target call sites push the value directly.
- With a class-only parameter, `unsigned` arguments build a temporary in place
  and regress about 30 callers. Background vectors now use the handle class,
  with `.value` for packed-word loads/stores and scalar texture/release APIs.
  Implicit conversion/assignment temporaries otherwise change the initializer
  from 512 to 501 bytes. Explicit member operations retain all 512 bytes,
  both accepted BG04/BG16 constructors and 45 accepted consumers across 26 units.
  A real COFF background caller also preserves the CIL loader's `_Assign_n`
  boundary at `0x40C2E0`, reproducing its complete 105 bytes and five REL32
  fields. Its 99-byte word-copy erase at `0x40C270` independently matches the
  handle-class vector; scalar COFF erase uses a 90-byte `memmove_s` body.
  The earlier all-CIL background control did not recover this boundary. See
  [the handle-vector investigation](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#exact-handle-vector-insertion-boundary).
- With class-typed handle fields and the class overload, the parked
  in-memory handle tests become exact: `Character_dtor` 0x462CE0 (905),
  `GuideOverlay::~GuideOverlay` 0x43F330, `ProfileEditor168::update_selection`
  0x427C60 (dead `push ecx` included), `ProfileMenuBaseData::cleanup` 0x431390,
  and `FighterCutinLifetime` 0x465420.

What changed:
- `TextureHandleResult` is now an alias of `DesignTextureHandle`.
- `release_texture` takes `DesignTextureHandle &`.
- `ConnectTextureHandle` is unified into `DesignTextureHandle`.
- About twenty handle fields and four profile globals are
  `DesignTextureHandle`, with the globals renamed in `reccmp-relocations.csv`.

`NetworkResultFinalize`'s view of `texture_278` stays `unsigned`: its
virtual `CSprite::set_texture(unsigned, ...)` call schedules differently with
a class argument. A matched impacted-unit replay (811 results) shows no
regressions.

**The virtual sprite setters take the handle class too.**
`CSprite::set_texture` and `set_texture_options` take `DesignTextureHandle`.
`CProfileDeckEdit::show_record` 0x448B40 tests `card_texture_handle_44` in
memory and reloads it for the call; that is exact once the record field is the
class (0x45DC90 as well). Two of the callers needed a change in the same pass:
- `CSelect` character binding 0x41FB80 loads the handle into its member
  before passing it;
- the spell CSV parser 0x4343A0 needs a plain `SpellRecordView` local (the
  members zero themselves) and a handle copy, not `.value`.

**The texture binder takes a `DesignTextureHandle` by value.** Its call sites
show the parameter's type:
- on-device-lost 0x401610 builds the argument in place (`push 0; push ecx;
  mov eax, esp; mov [eax], 0`), which is `bind_texture(0, 0)` through the
  converting constructor;
- the line and rectangle primitives push a zeroed register twice, which is
  `bind_texture(DesignTextureHandle(), 0)`;
- the render tail and textured-primitive callers push the stored value, so
  their handles are `DesignTextureHandle` objects.

With `TitleResourceManager::bind_texture(DesignTextureHandle, int)`, a
`DesignTextureHandle` parameter for `submit_textured_primitive`,
`SecondaryAnimationRender::texture_handle_20` and `BattleObjectManager`'s two
handles, `draw_line` 0x401180 and `on_device_lost` 0x401610 are exact. 0x401130,
0x4666A0 and 0x4302A0 stay exact.

`BattleObjectManager`'s constructor 0x4678F0 initially lost exact credit when
its two texture handles were switched to separate `DesignTextureHandle` fields,
leaving an EH-state scheduling diff after `state = 5`. Grouping them as a real
array `DesignTextureHandle textures_d8[2];` in `BattleObjectManagerRuntime.hpp`
restored `0x004678F0` to canonical exact 279/279 (`e54b634c`, all 9 consumer
units / 22 functions verified exact). Similarly, adding `DesignTextureHandle`
overloads on `CSpriteEx::set_texture` and `CSpriteEx::set_texture_options` in
`src/engine/Sprite.hpp` (mirroring `TitleResourceManager::release_title_resource_handle`
and `CSprite`, while keeping the `unsigned` overloads for existing callers) with
same-TU forwarding in `src/ui/select/SelectConstructor.cpp` closed `CSelect_ctor`
`0x004231A0` to canonical exact 4,247/4,247 main + 461 EH code + 188 EH
metadata (`fb54df86`, all 12 `CSpriteEx` consumer units verified exact).

**Each background texture load has a separate result lifetime.** At
`0x00467F90`, `0x00468570` and `0x00469100`, assign the real
`DesignTextureHandle` result from `TitleResourceManager::load_texture`
(`0x00404C90`) straight into the checked slot. VC8 creates distinct hidden
result temporaries; the explicit result locals used in the earlier source
are unnecessary. BG04 (335 bytes) and BG16 (868 bytes) remain exact,
including their shared 55-byte EH code and 52-byte metadata.

**Copy the handle object after both checked lookups.** BG02 (`0x00467F90`)
binds a reference to the checked handle slot, then a reference to the
checked sprite, then copies the `DesignTextureHandle`. Passing the copy's
`.value` to the existing unsigned setter reproduces all 924 body bytes.
Copying only the unsigned scalar after the same checks leaves 77 differences;
checking the sprite first emits the checks in the wrong order. The 68-byte
cleanup code and 52-byte metadata still match. See `sol238-stage-options.txt`,
`sol238-argument-type.txt` and `sol239-bg02-{formal.json,eh.txt}` in
`build/bg02-constructor-work/`.

`CSprite::render_rectangle` 0x4070C0 binds a copy of its handle: the target
loads `value_04` only after the vertex stores. Passing `value_04` directly lets
VC8 hoist the load. `DesignTextureHandle texture = value_04;
bind_texture(texture, 0);` is exact, as is a by-value getter. The same local
makes `CSpriteEx::finalize_render` 0x407AD0 exact (219/219; its new unit is
`exact-first-sprite-ex-finalize-render`). A
reference-taking vertex helper is not.

**Statement order picks the association of a commutative sum.** In
`draw_font_glyph` 0x411B80 the target computes `ascent - origin.y + cursor_y +
height` from `ascent` onward. With `bottom` computed first, VC8 reassociates
it to start from the `cursor_y` it already loaded. Operand order and
parentheses inside the expression are canonicalized away. Computing `right`
before `bottom`, two independent statements, is exact 624/624.

**A copy-through local can rotate registers.** `CNetworkClient::import_snapshot`
0x44F200 was 399/399 with AL and CL swapped through the rest of the body. The
source loaded `packet->sequence_03c` into an `unsigned char` local, cleared two
pacing values, then stored the local. Storing `sequence_6b8 =
packet->sequence_03c` first, then clearing the values, is exact. Dropping the
local alone or chaining the clears is not.

**A late store into a shared slot means a fresh, non-escaped local.**
`parse_scenario_event_row` 0x45A7A0 reuses one stack slot for two values. The
first value's address goes to `ShortDeque8::push_back`; the second goes to
`std::list<int>::push_back`, and the target stores it only after loading the
list head. Reusing one variable (formerly an int/short union) makes VC8 store
it early, because the escaped address may alias the list nodes. A fresh `int`
would take a new slot (frame +4). Exact 543/543: give the selected column value
its own block scope, then declare `int source_value` after the block.

**Clear a released handle through a reference.** When the target stores
`handle = 0` before loading an unrelated field of the same object, VC8 has not
reordered them, so the store went through a pointer. The inline member
`TitleResourceManager::release_texture(unsigned &handle)` (release, then clear)
makes `refresh_character_preview` 0x4484F0 and `refresh_selected_character`
0x447080 exact. The spelled-out pair lets VC8 hoist the next load above the
store. The helper is byte-neutral in the exact 0x4245D0. It moves
`ProfileEditor168::update_selection` 0x427C60 to 332/333: its first guarded
release now compares in memory and reloads as the target does, but the second
still loads into EAX, and the dead `push ecx` slot remains. The guarded 29-byte
`ProfileMenuBaseData::cleanup` 0x431390 is unchanged.

**Dereference a lookup result at the call.** `CSprite::render` 0x406BE0 and
`render_fvf4142` 0x406E50 bind their texture through
`void **texture = lookup_token(handle); device->SetTexture(0, *texture);`.
Dereferencing into a `void *` local first loads the COM slot into EAX instead
of ECX, 610/610 nonexact at +541. Passing the lookup inline loads the device
before the lookup. The spelling was byte-neutral in the standalone
`CTile::render` probe. The [accepted tile link](CTILE_REAL_OWNER_2026_11_02.md#exact-renderer-with-native-caller-and-angle-lookups)
recovered the frame through its native caller and angle providers.

**Same-shape LTCG trial for `release_all_tracked`.** The three 122-byte list
releases (0x46EEB0, 0x56DA90; 0x436E60 is similar) differ only in EAX/EDX for the
handle token. Six source spellings change nothing. A manual `/GL` build with
`release_handle` visible gives that callee a private EAX `this` ABI, which the
target lacks, so LTCG does not explain the register.

- **Literal map keys reuse a dead parameter slot.**
  `Character::try_use_skill_or_system_card` at `0x00494450` stores the
  second and later `find` keys into its own parameter's stack slot once the
  parameter lives in EBX. `find(691)` supplies an unnamed temporary; a named
  `command_key` or a reassigned parameter gets its own slot or forces an extra
  register copy. The same function needs the 150..157 range test written
  against `current_action`. Through a `short` local, VC8 folds the test into
  `lea; cmp; ja` instead of the target's two signed compares.

- **Duplicate-body merging stops for a branching `ACTION` body after a plain
  pair.** VC8 merges `if (a) S; if (b) S;` with identical `S` into `a`, `S`,
  then `b` jumping back into `S`. In `Marisa_choose_input_action` 0x4B9FA0
  the target does this for the 308, 402 and 412 pairs. A 412 body written as
  `if (S(0x7A6) > 0) ACTION(431); ACTION(412);` (two macro returns) stops
  merging once an earlier plain `ACTION` pair has merged; the `||` and `goto`
  forms lay out `a`, `b`, `S` instead. Writing the body as `if (...)
  set_action(431); else set_action(412);` followed by one reset and `return`
  emits identical code (VC8 duplicates the tail) and still merges. A minimal
  repro is a plain `ACTION` pair followed by the branching pair; a `__forceinline`
  helper behaves like the macro.

- **`fimul` needs a float literal.** `CProfileDeckEdit_render` 0x448F60 computes
  `16.0f * row + y` with `fimul dword [row]`. `16.0 * row` (a double literal)
  emits `fild; fmulp`, and its register pressure also flipped a later inlined
  deque `[+0x10] + [+0xc]` operand order. One literal fixed both. Before
  treating a commutative deque sum as an LTCG residual, check nearby x87
  expressions for literal types.

- **A duplicated GS epilogue can mean a missing branch `return`.** In the
  replay browser 0x446860 the target jumps from every path to one epilogue
  that loads `mov al, 1`. With a single trailing `return 1;`, VC8 kept 1 in
  BL (it was also the `== 1` compare operand) and duplicated the epilogue on
  three paths. Adding `return 1;` at the end of the first `if` arm of the
  `if / else if` chain, while keeping the trailing return, gave the shared
  epilogue.

- **Repeated `cmp eax, ebx` on one loaded value means the source re-read the
  member.** `CSelect::update` 0x421430 tests the same input pointer once per
  cursor, with no jump threading between the tests. Writing each publication as
  `if (inputs_010[i]) cursor.input_counter = &inputs_010[i]->counters[n]; else
  ... = 0;` gives that shape, because the reload is folded only after VC8 has
  threaded jumps. A static helper taking the pointer by value threads the tests
  together; a ternary or a per-cursor helper is worse. The same function also
  needed its assignment flags read as `fields_7f8[n]` bytes rather than through
  a struct pointer view, which moved an `add esp, 4` back next to its call.

- **A branch that jumps back into the other branch's tail can come from duplicated
  source.** When the target lays out `if (a) { A; T } else { B; jmp T }`, with
  `B` placed after `T`, the source repeats the tail statements `T` in both
  branches and VC8 cross-jumps them. A shared tail after the `if/else` puts
  `B` inline instead. This made the scenario list fade 0x455850 exact, where
  `T` is the colour publication plus `++it`. The battle menu update 0x4407E0
  needed the same thing: its auto-save branch repeats the outer
  `end_pending_84` stores and `return true`, so the session check jumps into
  that copy and the message branch follows it.
  Komachi's initializer 0x5F6700 needed it for two cases that differ in one
  float constant: the second case repeats the whole body, with its first two
  stores swapped, and VC8 cross-jumps it after `fld1`. A `goto` into the first
  case's body lays the stub out before the shared code. Youmu's initializer
  `0x0053A1D0` also needs distinct copies. The state clear comes first
  in both publishing cases and the reset-only cases follow them. The first
  successful late comparison supplies a saved length to the second.
  [Youmu case note](YOUMU_FIGHTER_ACTION_INITIALIZATION_2026_10_25.md#case-order-preserves-both-tail-merges)

- **Write sibling cases' branches in the same direction.** The common fighter
  initializer 0x477830 has cases 6, 7 and 8 that either call `set_action` or
  run the stop tail that conditionally calls `zero_motion()` and clears
  `acceleration_y_100`.
  Cases 7 and 8 test the `set_action` condition first. Case 6 was written with
  the stop tail inside nested negated tests. Its block was then identical to
  case 7's and became the shared retarget for the bare returns, so VC8 could
  not schedule `pop edi` into it. Writing case 6 like its siblings, as
  `if (set) { set_action(208); return; }` followed by the stop tail, made the
  4849-byte function exact. Cases 150–166 keep the store order for
  `field_730`, horizontal velocity, vertical velocity, and `phase_state_180`.
  Direct accesses to the typed `skill_levels_624` array preserve the complete
  match, including the three jump tables.

- **A "remote chunk" reached only by `jmp` after an epilogue is a tail call.**
  The scene frame update 0x43B4A0 pops its registers and jumps to 0x4400D0,
  which ledgers recorded as a remote chunk. It is a separate `void` function
  with its own returns. VC8 emits a call to it at the end of the caller as
  `pop ...; jmp`. Check other `function-byte-ownership.toml` chunks for this
  shape: a chunk with its own `ret`, no use of the caller's saved registers,
  and a location among unrelated functions.

- **A hoisted field local can change zero-register placement.** In
  `CSelect::on_scene_enter` 0x421120 the search loop compares
  `setup_00c->sides_08[side].character_key_00` directly. A named `character`
  local before the loop added a `jmp`, moved `xor ebx, ebx` out of both arms
  of an earlier select and changed the setup register. Before reordering
  statements, try removing locals that only cache a field.

- **`cmp [mem], reg; je; mov r, [mem]` comes from a reference parameter.** The
  watch-input setup 0x42BC40 tests a token pointer in memory and reloads it
  in the branch. A small inline helper taking the token as
  `SetupTokenInput *&` reproduces this; a direct field test or a reference
  local loads it once into a register. Pass any other destination the helper
  writes (here a tag byte) by reference too: a struct pointer or reference
  parameter hoists its address computation above the branch.

- **Keep a fade helper's frame test separate from the next frame read.**
  InfoEffectObject update `0x0065CB40` compares the signed frame in memory
  above the alpha subtraction and loads it again before the motion check.
  Inlining just the fade with the frame, alpha and lifecycle state passed
  by reference preserves both reads. Direct member tests share one register
  value. The same root recovers the low retirement tail by moving the case 10
  return below case 100 in source. VC8 then offers the case 10 copy first
  during its late tail comparison. The emit calls retain their positions.
  [Info effect update](INFO_EFFECT_UPDATE_2026_10_27.md#the-retirement-order-and-frame-references-that-match)

- **`mov ecx, [global]; ...; mov edi, ecx` is an inlined member's `this`.**
  In the round reset 0x471180 the target loads the phase-block global into
  ECX, derives addresses from it and copies it to EDI for later member calls.
  A local pointer gets EDI directly. Wrapping the statements in a small inline
  member called on the global reproduces the copy. The same function needed
  `dst = src` (`list::operator=`) rather than a hand-written self-check and
  `assign`; `operator=` uses the `_Const_iterator` `_Assign` instantiation,
  which needs its own rel32 mapping.

- **`movzx` before `movsx` of a 16-bit parameter.** Both
  `BattleCollisionPhase_run` (`0x0046DFF0`, 1,452/1,452 exact) and
  `CBattleManagerBase_apply_direct_damage` (`0x0046C5B0`, 301/301
  exact) emit `movzx reg, word ptr [...]` followed by `movsx reg, reg16` before
  the clamped `health_174 + amount` sum. Declaring a `short`-parameter helper
  (`add_health(short)` / `add_fighter_health(Fighter *, short)`) before the
  caller and defining its ternary clamp body *after* the caller lets `c1xx`
  lower the 16-bit call argument and `c2.dll` inline the clamp, matching both
  targets to zero byte differences.

- **Exact stack-buffer sizing (`MAX_PATH + 1`).** In `WinMain` (`0x00408B40`,
  `a0cea6ad`), declaring `char module_path[MAX_PATH + 1]` (261 bytes) rather
  than `MAX_PATH` reproduces the exact stack-frame size and `GetModuleFileNameA`
  buffer layout.

- **Real containers, single-precision index arithmetic, and shared trailing
  return in `CSelectScenario`.** In `CSelectScenario_render` (`0x00424A40`,
  756/756, `9d844bca`), using a real `std::vector<int>`, computing
  `static_cast<float>(item - 3) + transition_33c`, and indexing
  `get_score_data()[ids[i] + 8]` directly matches the exact evaluation order.
  In `CSelectScenario_update_selection` (`0x004248A0`, 414/414, `3555e622`),
  writing the `+1`/`-1` transition branches as an `if / else if` chain flowing
  into one shared trailing `return 16;` matches the target's tail ownership.

- **Assigning the handle first lets VC8 pack texture-size outputs into dead
  argument slots.** In `CSprite_set_texture_options` (`0x00406A90`, 334/334,
  `fc44a548`), storing `value_04 = handle;` before the size query and passing
  ordinary `unsigned texture_width, texture_height;` locals lets VC8 pack both
  outputs into the consumed parameter slots while keeping `DesignTextureHandle`
  intact.

- **Verify void return types from callers before tuning return layout.**
  `CsvReader_next_string` (`0x0040F580`, 245/245, `843db2d8`) was long stuck on
  empty-return tail merging because the reconstructed signature returned
  `std::string &`. Inspecting all callers proved the return value is unused;
  making the function return `void` with `if / else if / else` matched all 245
  bytes immediately.

- **Group related global struct writes before publishing mode flags.**
  `prepare_title_match_mode` (`0x0043B8F0`, 286/286, `8d6df467`) matched once
  the `g_scenario_match_runtime` field initializations were grouped together
  ahead of storing `g_game_mode` and `g_session_setup_option`.

- **Aggregate subobjects anchor loop induction bases.**
  `CSelect_update_characters` (`0x0041FC90`, 619/619, `7ac74ae8`) had a 25-byte
  induction-base residual until the horizontal/vertical `MenuCursorState` pairs
  were grouped into a `SelectCursor2D` subobject with inline `update()` /
  `advance()` methods, anchoring the loop pointer at `esi+0x100`.

- **Direct `if / else` compound subtraction matches sibling outcome paths.**
  `CBattleManagerBase_apply_wrong_stance_guard` (`0x0046D610`, 542/542, `5e3464fa`)
  matched once it dropped the manual wrapped `short after` local and used the
  same direct `if / else` compound subtraction (`fighter->counter_482 -= ...`)
  as its exact sibling `try_outcome_path_a`.

- **Non-const local divisor suppresses VC8 magic-multiply strength reduction.**
  In `MenuCursorState_update` (`0x0041FA20`, 117/117, `feba98d6`), writing
  `int repeat_interval = 6;` (non-const) before `input % repeat_interval`
  reproduces the target's `mov edi, 6; cdq; idiv edi` under standalone `/O2`
  without LTCG parameter propagation, and storing the updated cursor into a
  local `int next;` before a single `selection = next;` store matches the exact
  `lea` and window-clamp sequence.

## LTCG call-graph diagnostics

### Inherited stack alignment

An unexplained four-byte frame difference or entry save that LTCG moves
past a branch can come from an aligned *caller*, not from the callee's
locals. This explains the exact UDP send thread and loop, texture binder,
scene commit and CNumber initializer. Use the real target call chain. Link
the caller as CIL, preserve its public entry when required, and bind its
other dependencies through the configured link targets.

In pinned VC8 SP1, `CgDoubleAlignCollectInfo` weights eight-byte traffic by
loop depth. `CgComputeAccumWeight` adds callee weight times call count and
subtracts one at levels without own weight. The initial alignment threshold
is accumulated weight above six. `CgNewDoubleAlignDecision` (`0x10B06F90`)
marks a callee inherited (`0x200000`) if an aligned caller reaches it and
its accumulated weight is at least one; the caller becomes a provider
(`0x100000`). Passing a function's address can create an edge, as with a
thread entry passed to `CreateThread`. Virtual calls do not supply such an
edge in the non-PGO links studied here. An external or address-taken
function may align itself below the initial threshold when it passes an
eight-byte argument and the final pass cannot assume an aligned caller.

Inherited alignment raises `func+0x48` to eight and disables register
shrink-wrapping in `MdmCanShrinkWrap` (`0x10C54FE0`). That gate also rejects a
`/GS` function with EH (`func+0xAC` bit `0x40000`; the compiland's GS flag
is `[0x10D195CC]+0x44C` bit `0x20000`). `MdmAlignCallTree` can pad calls to
inherited callees. `MdmFixFrameAlignment` (`0x10C54070`) adds a frame pad
when `[0x10D0F870]` is set or the function is a provider with `func+0xAC`
bit `0x800`. Taking the address of an aggregate whose size is a multiple
of eight can set the first flag through `MdmDetermineDoubleAlignAndFpo`;
this accounts for the remaining [rectangle frame pad](RECTANGLE_PRIMITIVE_2026_10_26.md).

The [tracked-key growth helper](INPUT_TRACKED_KEY_2026_11_04.md#recover-the-one-word-growth-frame-without-shrinking-the-register-saves)
needs inherited alignment but not the provider bit. A const iterator conversion
retains enough alignment weight to keep the register saves at entry after
`_Xlen` leaves CIL. `MdmFixFrameAlignment` then skips the extra four-byte pad.

The [rectangle](RECTANGLE_PRIMITIVE_2026_10_26.md#exact-pass-the-borrowed-vertex-stream-by-value)
uses the other route: a borrowed vertex stream copied by value inside the
submission arguments. `LoLowerArgplace` sets `func+0xB0 & 0x20000`, so VC8
keeps the entry register saves without inheriting alignment or padding the
frame.

The local `build/tools/aligned_ancestors.py` searches the target call graph.
For a built link, `build/tools/link_trace.py STEM OBJDIR build/tools/probes/cg_edges.probe`
prints alignment flags and weights for nodes selected by `NAMES`. See
[local artifacts](ARTIFACTS.md#compiler-diagnostics) for the frame and
shrink-wrap probes.

### Rare incoming EBX transport

A scan for callee-saved registers read before their first save or write found
41 ESI cases, 19 EDI, two EBP and one EBX in the target (library function
`0x006679E0`). This is a heuristic, not a guarantee about private conventions.
Native `load_raw` instead uses `push ebx; mov ebx,[esp+0x10]`, and the two
checked list erases at `0x00414DE0` and `0x00416320` take `this` on the stack.

In the pinned compiler, `MdmFlexParams` (`0x10C59460`) excludes EBX when
`_FHasMustAlign` (`0x10D08FE0`) is set or `MdmWillUseEbxConservative` says so.
`OtlScanFuncLeaves` (`0x10BB8E98`) sets `[sym+0x50] & 0x40000` when a symbol
requires alignment above four bytes. One such symbol in the link can set the
global flag. Merely realigning a stack frame is not enough. The genuine
`align(64)` locals in `src/engine/AngleLookup.cpp` supply this context in
small links. Preserve normal externally called entries where the stronger
alignment would otherwise change their ABI. For an example see the
[RIFF reader](WAVE_RESOURCE_DISPATCH_2026_10_31.md).

The [D3D listener removal](D3D_LISTENER_REMOVAL_2026_10_29.md) needs the
opposite boundary at the root: both real shutdown callers see the same
unexported, out-of-line function. With the root exported, the otherwise
identical link still has 37 differences. Keeping it private recovers the
EBX load before the lock and the complete 140-byte body, while both callers
still pass the listener on the stack.

### Operand-order tracing

When a SIB or commutative operand pair is reversed, trace `OptLeftWeightTree`
before trying more source spellings. Its key is
`(OptNodeComplexity << 16) | OptHashNode`. The low word for the observed
simple leaves is `(symbol << 6) & 0xFFFF` for type-3 temporaries and
`((symbol ^ (symbol >> 16)) & 0x7FF) << 5` for named locals. A dereferenced
local in the traced path uses `(((symbol << 6) << 8) + 8) & 0xFFFF`.

Compare both the differing site and nearby matching sorts. The exact
[Scenario continuation](SCENARIO_COMMAND_UPDATE_2026_10_25.md#reuse-the-storage-pointer-local-in-both-continuation-checks)
reloads the data pointer into its original local. Both reloads keep that
symbol instead of acquiring heavier temporary symbols, restoring the two
native addition destinations. The [UDP probe worker](NETWORK_UDP_PROBE_WORKER_2026_10_16.md)
closes its address sum by giving the real per-peer operation an inline
scope. Do not move symbol numbers with inert parameters or locals.

## Trials on stubborn residuals

These trials date from the exact phase. Every function named here is now exact
except the package opener at `0x0041BFA0`; find its unit in
`config/matches.csv` and read the current source for the shape that worked.
Counts such as "2 bytes" or "still differs" describe the trial, not the present
state. The lists of neutral and worse variants remain useful when a similar
difference appears.

- **Angle-lookup `idiv` by 3600 (0x406360 / 0x4063D0).** (`MenuCursorState_update`
  `0x0041FA20` was resolved under standalone `/O2` in `feba98d6`; see above.)
  The angle lookups' `idiv` by 3600 may be a non-const local divisor or LTCG
  parameter propagation.
- **Fighter sequence advance 0x45D040.** (`BackgroundBase_set_transition`
  `0x004654F0` was matched canonically in `d81358fd`.) In `0x45D040`, the
  target uses immediate zeros in the inline `deque::pop_front`, while ours
  keeps zero in `ecx`. `empty()` and `!= 0` forms and LTCG did not change it.

- **Scenario character install 0x456EB0 initial EH state (resolved in `ac28f39d`).**
  Marking the proven non-throwing `ScenarioTextEntryDC::ScenarioTextEntryDC()`
  (`0x00455360`) as `throw()` eliminated the spurious unwind state before the
  entry constructor and matched all 598/598 bytes canonically.

- **Compiler settings ruled out for the merge and scheduling residuals
  (2026-11-14).** These left the residuals of Reimu 0x491C40, Komachi 0x5F6700,
  the CSV reader 0x40F580 and Udonge 0x5D0E60 unchanged (0x491C40, 0x5D0E60 and
  0x40F580 were subsequently matched through source-structure fixes):
  - VC8 RTM instead of SP1;
  - a manual `/GL` + `/LTCG` link;
  - `/Z7`;
  - adding another large function to the same TU.

  `/fp:fast` and `/fp:strict` are much worse. `/O1` and `/Os` turn the ack
  packet constructor's (0x44DAC0) zero store into `and [esi+4], 0` rather than
  the target's `xor eax, eax; mov [esi+4], eax`. Treat these residuals as
  source-structure questions.

- **One-region near misses checked on 2026-11-14.** (`CsvReader::next_string`
  0x40F580 and `Yukari` event bridge 0x5983B0 have since been matched exactly.)
  - Network client pacing 0x44EAD0: `[+0x88] + [+0x84]` follows neither source
    operand order nor declaration order. Only swapping the if/else that
    increments the two counters flips it, and that breaks the layout.
  - Object responses 0x46C930 loads `source_hitstop_2a` (formerly `candidate_output_2a`) with `movzx`, while
    the general hit resolver's identical store uses `mov ax`. `short`, `int` and
    local-variable conversions do not change it. Neither do a signed
    `result_186`, two-byte struct copies, or a late-defined single-store helper
    with a `short`, `int`, `unsigned` or `unsigned short` parameter: c2 folds the
    extension when the load sits next to the store. A late-defined helper
    that performs all three result stores does keep `movzx`, but it evaluates
    the load before the other two stores and colors it in EBP (166 bytes).
    Binding the field to a converted `const int &` or `const unsigned &`
    also gives `movzx`, but VC8 then moves `sub cl,1` ahead of the `+0x180`
    store and colors the load in ECX instead of EDX (29 differences).
    Declaring the reference earlier, binding the slot byte the same way, or
    naming the frame pointer is worse (32 to 88); `const unsigned short &`
    leaves the plain `mov` (2).
  - The animation, fighter and select transforms (0x435360, 0x435740,
    0x45E6E0, 0x41FAD0) place `lea edi, [esi+4]` after the first `fild`
    when the pivots are bound as `const float &pivot = frame->pivot_short;`.
    The reference binds a converted temporary. A `const float` value gives the
    same loads but hoists the `lea` above them. The select transform became
    exact this way on 2026-12-08; the other three were already exact with it.

- **Udonge action entry 0x5D0E60 (2026-11-14).** The target is one plain switch
  in case order: the `jg 0x12d / jge 0x12c` and `0x230/0x231` splits are VC8's
  own decomposition. The old `if (action <= 301)` partition and its gotos were
  replaced by ordinary cases. That, Reimu's 71/73 statement order and full bodies
  for 408/409 and 726 took the diff from 27 regions to 7. Changing only the
  integer-store order leaves the wrong EDI restore and the jump from 650
  into 404/406's tail. The 2026-11-23 match moves the first x87 operation
  before the last flag store in 404/406. Both arms then restore EDI after
  the initial x87 store and keep their own scaling code.
  [Udonge scaling tails](UDONGE_ACTION_ENTRY_2026_10_24.md#ordering-the-horizontal-multiply-in-cases-404-and-406)

- **Reimu action initialization 0x491C40 cross-jumps.** The November 14
  baseline had two cross-jump differences.
  - Cases 404 and 414 share the tail `fmul st(1), st(0); mov [180], ebx; ...;
    jmp`. In the target, 404 jumps forward into 414's copy; ours makes 414 jump
    back into 404's.
  - Case 322's `if (B(0x47e) == 0) zero_motion();` uses a near `jne` straight
    into case 305's `mov [738], bx; jmp` tail. The call path keeps its own copy.
    Ours branches to its local join. The address-normalized diff hides this, so
    compare instruction lengths too.

  A manual `/GL` + `/LTCG` link with out-of-line callee stubs gives the same two
  residuals. That source keeps the 404 copy. Moving 404 after 414 changes
  the merge direction and the switch layout. Small sub-switches sometimes
  merge the target's way (for example,
  only 400/404/408/321/414 without the `default:` tail call). Removing any one or
  two of the large cases 76, 78, 89, 609, 610, 696 or 760 does not. The following
  made no difference: every order of the five 404 statements, the 414 store order,
  `0.25f`, chained versus separate zero stores, label order inside a group,
  splitting 404/406, 414/416 or 410/412 into separate cases, cast spellings and
  loop spellings. The target also has fallthroughs 307→306 and 710–740→797,
  which are now written that way (neutral). The next lead is some other
  difference in earlier IR size (helpers inlined in the original, for example)
  rather than in these cases.

  The exact build retains distinct case 322 reset arms and puts the first
  flag reset reachable from 404/406 and 414/416 after the switch. This keeps
  the two lowered x87 tails separate until the late join pass, which now
  keeps 414's copy. Expanding the shared reset to action 400 changes the
  layout. See the [whole-function trace](REIMU_ACTION_INITIALIZATION_2026_10_25.md#shared-reset-after-the-switch).

- **Background runtime 0x466F40 (resolved 2026-12-01, exact in `66fd20c0`).**
  Matched 1,074/1,074 B under standalone `/O2`.

- **`interpolate_scene_byte` 0x4501B0 register roles (resolved 2026-12-09).**
  The target keeps `entry->start_04` in EDI and reuses EBX for the `current`
  pointer and the base value. Every named `start` local swaps ESI/EDI or hoists
  the load, and a named `base` local makes VC8 reload `start_04`. It matches
  211/211 when the eased value is one expression that reads `*current` first
  and computes the progress inline:
  `*current + (target - *current) * apply_easing(type, (float)(elapsed - start_04) / (float)(end_08 - start_04))`.

- **Marisa CPU policy 0x4B4070 (resolved 2026-11-28, exact in `9130deb0`).**
  Previously parked when `goto policy_dispatch` hid tail-merge boundaries;
  resolved under plain `/O2` by natural C++ control flow (see the Fighter CPU
  `+0x58` entries below).


- **Checked-deque bound operand order.** `GameConfig_save` 0x427390 (2 bytes)
  swaps `[_Myoff]` and `[_Mysize]` in one `_Myoff + _Mysize` sum. (The filtered
  spell CSV parser 0x433B30 and `PlayerSlotRecord_load_profile` 0x431AC0 have
  since been matched exactly.) Neutral: passing `c_str()` directly to `write`,
  `begin()[i]`, `(begin() + i)->`, `data()`, three equivalent forms of the length
  cap, and `size_t` or `size_type` loop indices. The `<` and `int` index forms
  break earlier code.
  The same unexplained commutative-operand swap appears in
  `CNetworkClient_advance_frame` 0x44EAD0 (`[+0x88] + [+0x84]`; both source
  orders and a split `=`/`+=` are neutral) and `ScoreData_load` 0x42F6F0
  (`[eax + ecx]` addressing). An open lead is LTCG code generation: these
  units compile with plain `/O2`. A linked trial needs real callee definitions,
  which LTCG would inline where the target keeps the call.
  `Character_load_pat_data_and_palette_resources` 0x461B70 (exact to +866 of 3885)
  has the same residual in an inlined `back()` (`Character_dtor` 0x462CE0 is now
  exact). Probe results:
  - inlined VC8 deque derefs are emitted size-first;
  - the out-of-line `back()` instantiation is off-first, like the target;
  - the PAT loader's surrounding code matches the target instruction for
    instruction.

  So the choice comes from outside the function. One trial TU combined the PAT
  loader with the neighbouring `Character` constructor and destructor sources (in
  address order). It changes neither function, so that partial TU composition does
  not explain it.

  **LTCG explains the `back()` case.** In a minimal probe built with `/GL` and
  `/LTCG`, the inlined `deque::back()` deref is emitted off-first
  (`mov edx, [q+off]; add edx, [q+size]`), exactly as in the target. The same
  probe under plain `/O2` is size-first. Under LTCG the inlinee keeps its
  out-of-line operand order. `operator[]` stays size-first under LTCG too, so the
  `GameConfig_save` and spell-parser cases need another explanation. The PAT
  loader therefore needs a linked LTCG unit. That is blocked on missing real
  definitions: `PatFileReaderOwner` construction, destruction and `open`, and
  `PatPaletteService::load_palette`, are views with no source body yet. The other
  dependencies (`PatRecord88`, `FrameData`, `load_texture`,
  `character_key_to_name`, globals and `wsprintfA`) exist.

  **Integration attempt (2026-11-14, reverted).** The PAT source was moved onto
  the real `FileReaderOwner` and `PaletteDecodeMode`; the palette call matches the
  exact `CSelect` form on `&g_bootstrap_mode` with `select_palette_6fa258`. A
  combined linked source (`ScriptFileLoading.cpp`, `PatRecordLifetime.cpp`,
  `TitleResourceLoad.cpp`, `ScenarioEventNameResolver.cpp`, then the PAT loader)
  compiles cleanly. Linking still needs three data globals (title resource
  manager, scenario event name map, `select_palette_6fa258`) and three functions
  that `TitleResourceLoad.cpp` reaches only through views:
  `TitleResourceAcquireView::acquire` (native private-EDI 0x405090), the shared
  release 0x405200 and `TextureLoader_load_bitmap_to_resource_cell`. These views
  must be replaced by real definitions first.

  The target calls the trivial `FileReaderOwner` constructor 0x40CF10 out of line
  at only seven sites, including this 3885-byte loader, and inlines it everywhere
  else. That fits LTCG's per-caller inlining budget running out in very large
  callers. A real linked build of the loader should therefore make the same choice,
  but plain `/O2` with the header's inline constructor cannot.
- **Clash resolver `resolve_group_b_object_clash` 0x46CA80 (resolved 2026-12-01,
  exact in `06cf0887`).** Matched 542/542 B.
- **Netplay updates `CBattleSV_update` 0x426180 and `CBattleCL_update` 0x426380
  (resolved 2026-12-01, exact in `34553115`).** Both matched (514/514 B total).
- **A converted token reference fixes the list-unlink register order
  (resolved 2026-12-09).** All three `update_and_prune` bodies (`0x00456D70`,
  `0x00422D30`, `0x0058BE10`) match when the release takes
  `const unsigned &token = (*it)->handle_token_004;` and the token is the
  class-typed `ObjectHandleValue` of the real `CObjectBase`. Binding the
  reference to a class with `operator unsigned()` creates a temporary; that
  is what rotates the erase temporaries to EAX/ECX/EDX. With a plain
  `unsigned` token the same spelling changes nothing, which is why the effect
  and character copies stayed nonexact while they used private
  `{unsigned, unsigned}` stand-ins for `CObjectBase`.
  `erase(it++)` removes the iterator temporary and does not reproduce the
  target frame.
- **A dead `push ecx` slot can be LTCG alignment padding.** The exact
  private `OggStreamSource::open` (`0x00418A10`, in
  `exact-first-bgm-loading-worker`) has an unused entry slot that our LTCG
  link reproduces. It keeps the 16-byte by-value `ogg_callbacks` argument on
  an eight-byte boundary for a callee whose entry alignment LTCG controls.
  The unshrink-wrapped saves and dead slots of `send_loop` `0x00416DB0`,
  its thread entry `0x00416D90` and `bind_texture` `0x00404DF0` turned out
  to be inherited alignment from an own-aligned caller that was missing from
  our links (the UDP initializer, which passes the thread entry to
  `CreateThread`; `CScenarioData::render` for the binder). All three are
  exact; see [inherited stack alignment](#inherited-stack-alignment).
- **Dead 4-byte stack slot (`push ecx` / `pop ecx`).** The standalone
  `CNumber::initialize` `0x00414E40` was 102/104 after changing the width
  arithmetic to reuse the `right` parameter. The real Design loader and
  separate CIL tile provider reproduce the alignment slot and all 104 bytes.
  See [the number note](CNUMBER_INITIALIZER_FRAME_2026_10_21.md).
- **Separate an argument conversion from the call.** In the exact Fighter
  reset `0x460200` (1,247 bytes), naming the two `int` lookup keys instead of
  passing the signed deque IDs directly changes how VC8 assigns the
  sign-extended values. Naming the second key also fixes the register choices
  in both later virtual calls. A `const short &` leaves the old allocation.
  See [the reset note](FIGHTER_BATTLE_RESET_2026_10_27.md).
- **EH state store sunk past the first load after a lock guard.** In four
  functions (0x404330, 0x415340, 0x415B90, 0x417800) the target stores EH state 0
  straight after `call [EnterCriticalSection]`. VC8 sinks it below the next
  `this` load and test. A reference-holding guard, or a guard calling
  `CriticalSectionWrapper::enter/leave`, changes nothing. `/EHs` changes
  nothing either. `/EHa` keeps the store in place, but it adds `-1` state stores
  before each destructor that the target lacks, so the profile is not `/EHa`.
  `/Ox`, `/Oy-` and the spelled-out `/O2` components do not help. (The
  offset-0 handle-test cluster — `0x43F330`, `0x465420`, `0x431390`, `0x42BC40`,
  `0x448B40`, `0x45DC90` — was resolved by class-typed `DesignTextureHandle` /
  reference-parameter helpers; see above.)
- **An inline subobject member can change commutative operand order.**
  `CNetworkClient::advance_frame` (`0x0044EAD0`, 573/573) loads `+0x88` before
  adding `+0x84` when the sample uses an inline method on the real three-count
  subobject. Reversing source operands, naming the loads, and passing the
  counters to an inline free function all loaded `+0x84` first. Merely grouping
  the fields without the member did not help. See [the pacing note](NETWORK_CLIENT_PACING_2026_11_04.md).
- **Stack slot order in `WeatherScenery_initialize_resources` 0x46A260
  (resolved 2026-12-01, exact in `9fb1b424`).** Matched 941/941 B.
- **No PGO markers in the target Rich header.** It lists 42
  `Utc1400_LTCG_CPP` records and no POGO product IDs. Do not assume a PGO
  explanation for unmerged epilogues or block order without other evidence.
- **Check whether a tie depends on symbol numbering before chasing it.** A
  diagnostic-only `static __forceinline void probe(int p0, ...) {}` called
  with K zeros at the top of a function adds K inline parameter symbols and
  emits no code. In Scenario `0x00458440`, K=255–285 fixes both remaining sums
  (see [the Scenario note](SCENARIO_COMMAND_UPDATE_2026_10_25.md)). K from 1
  to 256 or 512 changes nothing in `0x00422D30` (since matched by a type
  change), `0x0045D040`, `0x0046C930`,
  `0x0041FAD0`, `0x00411FA0` or `0x0040B000` (linked). That perturbation
  did not explain those residuals. Scenario's symbols are near `0x7FF`,
  where the named-local weight wraps, which may be why it responds.
  Never select the probe itself.
- **A conversion operator in a call argument can delay a vtable load.** In
  `bind_texture` 0x404DF0, `device->SetTexture(stage, *lookup_token(handle))`
  with a class-typed `handle` loads the device vtable after the lookup call.
  With `handle.value` it loads it before the call, as the target does.
- **Callee-save placement in `draw_rect` `0x004012A0`.** The standalone
  build shrink-wraps EDI into the outline branch. The selected render/binder
  link restores both entry saves but pads the frame to `0x54` instead of
  `0x50`, leaving 22 differences over 395 bytes. See the
  [rectangle note](RECTANGLE_PRIMITIVE_2026_10_26.md).
- **`consume_spell_sequence_entry` 0x45D230 (exact, 2026-12-09).**
  The target writes `statistic_enable_655` before `statistic_candidate_64c`
  in both exits; VC8 reverses adjacent stores here, so the source assigns
  `64c` first. The cost store is delayed past the next call's setup and keeps
  the 16-bit `mov ax` when the value goes through a temporary built from the
  short and bound to a reference:
  `const SpellRecordCopyShort &health = SpellRecordCopyShort(record->value_1e.value);`
  (binding `const short &` to `operator short()` gives `movzx`, 6
  differences; the copy constructor or a plain copy is worse). The last four
  bytes were the record id and `value_3c` loads in ECX/EDX instead of EAX/ECX.
  Binding the second lookup's id to a local fixes both:
  `const int id = sequence_controller_55c.entry_at_checked(0)->record_id_00;`
  followed by `find_local_then_common_spell_record(id)->value_3c.value`. A
  `const short id` regresses to 106, and inline helpers returning `short` or
  `const short &`, a `?:`, a shared `-1` default and an early `return 1` are
  all worse or unchanged. An `int` local holding a widened short argument is
  worth trying when a widened load lands one register too high.
- **`release_all_tracked` EAX/EDX, fourth member.** The system-effect release
  0x436E60 has the same single difference (EDX for the handle token). A range
  `erase(begin(), end())` becomes an out-of-line call, and a `std::list &`
  local shrinks the body to 101 bytes.
- **`CGage::render` 0x41B3F0 case 1.** The `fraction * height` product still
  loads `height` first. Removing the `const float &height` binding regresses to
  +346, swapping the factors is neutral, and computing `top` earlier regresses.
- **Binder 0x404DF0 device reads.** In the lookup branch the target loads the
  device's vtable before `lookup_token` and reloads the device for `this`.
  Calling through an explicit vtable slot does not reproduce it, because VC8
  still evaluates the slot after the arguments.
- **LTCG `this` in ESI.** `PackageFileIndexNode_ctor` 0x41B7F0 receives `this`
  in ESI and returns it from there. Only a linked unit can match it.
- **RTM compiler control.** Building 0x431390, 0x427390, 0x46C5B0 and 0x414E40
  with the local VC8 RTM toolchain (`TH105_MSVC8_ROOT=.tools/msvc80-rtm`) fixed
  none of these residuals (0x431390 and 0x46C5B0 were later solved as source
  shapes), and it made GameConfig_save worse (+233). The SP1 pin stays.
- **8-byte-aligned frames (`push ebp; mov ebp, esp; and esp, -8`).**
  `InputStateTableStorage::add_tracked_key` 0x40A6C0 and `WaveService_load_wave`
  0x401AF0 align their frames although neither has a visible 8-byte local. The
  first one was compiled with each of these added to `/O2`:
  - `/Z7`: no change;
  - `/arch:SSE`, `/arch:SSE2`, `/Ox`, `/fp:fast`, `/G7`: no change;
  - `/Oy-`: matches the EBP frame setup but not the alignment;
  - `/Zi`: still fails under Wine with C1902.

  `operator[]` instead of `at()` is worse (153 bytes).
- **Trial notes from 2026-12-01 and 2026-12-02 (all since matched):**
  - `linear_gain_to_ds_volume` (`0x00418990`, 103 B): `/Oi- /fp:strict /fp:except-`
    with `log10(gain)` produces both `fld; fstp` round-trips at 89 B (reusing
    `[esp+4]`, no aligned frame); `static_cast<float>(log10(static_cast<double>(gain)))`
    in LTCG produces `and esp, -64; sub esp, 0x40` (87 B, 0 round-trips);
    `double logarithm = log10(gain); float g = static_cast<float>(logarithm);`
    gets both the aligned frame and both round-trips (119 B due to extra double
    spill). Confirmed LTCG automatically propagates `and esp, -8` from
    `0x00418990` to callers (`0x00402A00`, `0x00401CE0`, `0x00402B70`,
    `0x00401C20`, `0x00401AF0`).
  - `CProfileDeckEdit_ctor` (`0x0044AAC0`, 2,136 B): replacing `?:` with
    `if (input) ... else ...` fixes `+1978..+2136` to exact `2,136/2,136`; only
    58 `edi`/`ebp` swap bytes at `+1126..+1921` remain. `i <= 4` in both loops
    flips `edi`/`ebp` through `+1815` but changes `cmp 5; jl` to `cmp 4; jle`;
    shared `i`, `unsigned`, split arrays `decks_74[5]`/`tabs_60[5]`, `for (200..205)`,
    and `filtered_3cc.front()`/`at(0)`/`begin()[0]` keep the swap.
  - `Character_initialize_battle_state` (`0x00460200`, 1,247 B): indexing via
    `(*reinterpret_cast<std::deque<FighterSequenceSlot>*>(controller))[0]`
    reaches exact `1,247/1,247` (`first=853`, 25-byte `al`/`cl` cascade;
    `size()`, `state_55a` order, direct `clear()`, `int` return on
    `set_sequence_mode`, `reset_hand` helpers, `if`/`else`, `front()`, and
    `/GL` LTCG all leave the 25 bytes unchanged).
  - `CSelect_render` (`0x0041FF00`, 1,497 B) and `Aya_update_control_mode`
    (`0x00616800`, 1,726/2,004 B) have since been matched canonically (`554414b8`
    and `a1b398ab`).
  - `CSelectObject_prepare_render_transform` (`0x0041FAD0`, 154 B): resolved
    2026-12-08 by binding the pivots as `const float &` (see above).
  - `CScript_next_command` (`0x00405AC0`, 104 B): standalone COFF matches
    103/104 bytes (only 1-byte `mov ecx, esi` vs LTCG private-EAX `mov eax, esi`
    on `deque::iterator::operator*`); in a small LTCG DLL, single-caller
    inlining inlines `operator*` (156 B) even under `/Ob1`.
  - `DirectInputBackend_shutdown` (`0x0040D3F0`, 331 B): sibling `0x0040D200`
    is the `DirectInputBackend` ctor calling the same three `vector::clear()`s
    (`0x40DC40`/`0x40DC80`/`0x40DD60`), but small-TU LTCG `/O2` and `/Ob1`
    still inline `clear()` into `shutdown` (585 B).
  - `InfoComboResource_load` (`0x0046A8C0`, 413 B): removing the `CDesignNumber*`
    local drops `push ebp` (`first` `2 -> 42`) but reloads `found` (437 B); a
    direct-offset struct view without `+0x18` adjustment still CSEs
    `lea edi, [eax+0x3c]; mov ebp, eax` (427 B).
  - `CBitmapData::load_bitmap` (`0x00419FF0`, `exact-first-cbitmap-bmp`)
    matches 2,230 callable, 2,277 compact payload and 88 cleanup/EH bytes.
    The narrow LTCG input keeps the real reader-open lifetime visible and
    preserves the public destructor's ECX entry. Explicit four-entry palette
    groups recover a spill choice not reproduced by VC8's automatic unroll,
    with direct indexing in the subsequent black test. See
    [the BMP loader note](CBITMAP_BMP_EH_2026_10_19.md).
  - `CBattleManagerBase_resolve_general_attack_hit` (`0x0046BF80`, 1,579 B):
    `short selected_action = -1;` reaches exact `1,579/1,579` (fixing `+1339`
    `fild`/`fmul`), leaving `+485..+655` (`boosted_path` branch layout) and
    `+1165` (`scale_4d8` `fld`/`fmulp` vs `fild`/`fmul`); `switch`, pre-assign,
    `!boosted_path`, helpers, operand swaps, `double`, and `#pragma float_control`
    did not close them.
  - **Shift-JIS truncation uses the tested byte's address.** In
    `commit_profile_ime_composition @ 0x0040E8B0` (383/383), save a pointer
    to the final available byte. If it is not a lead byte, write the
    terminator at `last[1]`. Otherwise clear `*last` and load the limit
    again for the terminator. Repeating the indexed assignment in both
    arms lets VC8 merge the stores; capturing just the integer limit does
    not prevent it. The real application-window unit verifies all six
    callables and the IME handler's switch data.
  - Confirmed narrow `c2.dll` tie-breaks (do not repeat blind retries):
    `std::deque` `_Myoff + _Mysize` 2-byte add flip in `GameConfig_save`
    (`0x00427390`, 877/877 B, `/Ob1` & `/GL` neutral) and
    `Character_load_pat_data_and_palette_resources` (`0x00461B70`, 3,885/3,885 B,
    4 B); `initialize_scene_resources` (`0x0043E2E0`, 3,722/3,722 B, 11 B
    `[esp+0x28]`/`[esp+0x14]` swap); `CNetworkClient_advance_frame` (`0x0044EAD0`,
    573/573 B, 2 B `[esi+0x88]+[esi+0x84]` flip).
    The shared `FILD`/`PUSH EDI` difference at `0x00435360`, `0x00435740`,
    and `0x0045E6E0` is now resolved by [binding the converted pivots to const
    float references](ANIMATION_RENDER_EDI_X87_SCHEDULING_2026_10_02.md).

  **The cause is LTCG.** A trial `vc8-sp1-ltcg-o2` linked build of the unchanged
  `InputStateTableUpdate.cpp` reproduces the target prologue exactly (`push ebp;
  mov ebp, esp; and esp, -8; sub esp, 0xc`) and the whole lookup loop. The existing
  linked audio-scheduler unit also reproduces the aligned prologue of 0x419400.
  What still differs is that the target calls `vector<unsigned char>::insert`
  0x40A7F0 out of line with a private EAX receiver, while the small LTCG context
  inlines it. 0x40A7F0 has no other caller in the executable, so the inlining
  difference has another cause. These four functions were matched
  through linked units, not `/O2` source changes. (The binder's dead `push ecx` slot does come from
  LTCG once its aligned caller chain is in the link; see above.)
- **`CsvReader_advance_row` uses a private EDI deque access.** Ordinary COFF
  swaps ESI/EDI and passes the iterator in ECX; default LTCG inlines the access.
  An explicit SDK const dereference in a separate `/Ob0` CIL input gives the
  native private EDI receiver through the unchanged mutable wrapper.
  `exact-first-csv-advance-row` matches both 167-byte caller and 62-byte helper.
  The extern instantiation is local to the advance TU so that the ordinary
  COFF field readers can still inline their row accesses.
- **Aligned-frame chain through `linear_gain_to_ds_volume` 0x418990.** The callee
  runs on a 64-byte-aligned frame (`and esp, -64; sub esp, 0x40`) and stores and
  reloads its float log10 result through `[esp+0x3c]` twice. Its LTCG caller
  `WaveService_load_wave` 0x401AF0 has an 8-byte-aligned EBP frame and spills the
  gain product into a local. The existing linked unit instead emits `push ecx`
  and reuses the dead `path` parameter slot, with the rest nearly identical. Lead:
  recover the callee's real aligned local and float casts first, then rebuild its
  callers in one LTCG context. Adding invented alignment is not acceptable.
  The gain converter at 0x418990 now matches. In
  `WaveService_set_handle_gain` 0x401CE0, an aligned copy of the input used by
  the multiply also restores the entire eight-byte-frame residual. The
  copy itself disappears and the actual x87 argument read is unchanged;
  `exact-first-wave-handle-gain` compares 109/109. This is distinct from
  aligning the product's materialized float slot, which is at a different
  offset within the frame. Other callers need their own comparisons.
- **Sequence pop as a real `std::deque`.** `Character_discard_front_hand_card`
  0x45D040 pops a `std::deque<FighterSequenceSlot>`: `front()` (its two range
  checks), then `pop_front()`, whose element destructor resets only the `CSprite`
  member's vptr non-virtually. The old hand-written pop called the `CSprite`
  destructor virtually. With the real deque, read through a `sequence_queue(this)`
  helper, the first 18 instructions now match (190 bytes against 198). The
  remaining difference is that ours keeps zero in ECX for the offset resets and the
  first `entry_at_checked(0)` push.
- **Battle setup slot load: payload LEA base/index order (resolved in `c502625b`).**
  `ReplayStorage::load_setup_slot` (`0x0042BAF0`, formerly
  `ReplayStorage_load_setup_slot`) is canonical exact 332/332 in
  `cross-v106a-fixed-slot-select`; on the real types it needs one alias of
  `this` taken before the bounds check (see SEMANTIC_HISTORY).
- **The 64-byte-frame island looks globally unoptimized.** The quantized angle
  lookups 0x406360/0x4063D0 share 0x418990's `and esp, -64; sub esp, 0x40`
  frame and float store/reload chain. They also compute `index % 3600` with
  `cdq; mov ecx, 0xe10; idiv ecx`. At `/O2`, with or without `/GL`, VC8 always
  turns that into a magic multiply, even when 3600 comes from an extern const
  or a never-written global in another `/GL` object. The `idiv` appears only
  with global optimization off: `/O1`, `/Od`, or `#pragma optimize("g", off)`.
  - `/Od /Ob1` with the C++ `fabs(float)` overload (`magnitude =
    fabs(magnitude)`, no `#pragma function`) reproduces the call shape, the
    inlined overload's store/reload, and the `idiv` epilogue.
  - Two differences remain under `/Od /Ob1`: the target's frame is
    64-byte-aligned and uses ESP-based locals, and the target does not spill
    `index` to the stack.
  - `/fp:fast` reproduces the target's single-precision constants (`fmul
    dword`); `/fp:precise` emits `qword`.
  - `#pragma optimize("", off)` inside a `/GL` file stops the overload from
    inlining.
  So the island is probably a separately built object, or a region with
  different optimization settings. The flags that produce the 64-byte
  alignment are still unknown.
- **0x418990 call shape, 2026-11-14.** The target's `sub esp, 8; fstp qword
  [esp]; call _log10` is the non-intrinsic double `log10` call. `/Oi-` or
  `#pragma function(log10)` reproduces it, with or without `/GL`; the default
  intrinsic emits `call _CIlog10` instead. With the C++ float overload and
  extern constants, the scale order `fld units; fmul scale; fmul [gain]`
  also matches. No combination of `/GL`, `/fp:precise`, `/arch:SSE`/`SSE2` or
  `#pragma fenv_access(on)` (which stops `log10f` inlining) produced the
  `and esp, -64` frame. The intrinsic setting is therefore a second unexplained
  property of this island, alongside the frame.
- **0x418990 frame is reproduced; two float round-trips remain (2026-11-14).**
  The current `exact-first-bgm-stream-runtime` LTCG build of the existing source
  (`static_cast<float>(log10(static_cast<double>(gain)))` under the file's
  `#pragma function(log10)`) already emits `push ebp; mov ebp, esp; and esp, -64;
  sub esp, 0x40`, the `_log10` call and the float store at `[esp+0x3c]`. It is
  87 bytes against 103. The only difference is that the target follows that
  store with `fld; fstp [esp+0x3c]` twice before the scale multiply. That matches
  the CRT chain `log10(float)` -> `log10f` -> `(float)log10((double)x)` with a
  non-intrinsic inner call. Trials:
  - `log10(gain)` (C++ overload): inner call becomes `_CIlog10`, because the
    pragma does not reach `math.h`'s inline bodies; no frame.
  - same with `/Oi-`, or with `#pragma function(log10)` declared before any
    include: `_log10`, one round-trip, the value lives in the parameter slot,
    no aligned frame (81 bytes).
  - `double logarithm = log10(gain); float g = static_cast<float>(logarithm);`
    with `/Oi-`: aligned frame and one round-trip, matching to +39 (95 bytes).
  - `/fp:strict` switches to `__ftol2_sse_excpt`; `/fp:fast` (67) and `/Ob1`
    (81) are worse; `#pragma optimize("g", off)` deoptimizes the whole body.
- **Out-of-line tiny helpers under LTCG follow the callee module's `/Ob`.**
  A manual two-TU LTCG link shows a helper defined in an `/Ob1` module stays out
  of line at every call site and gets a private register argument; defined in
  an `/Ob2` module it is inlined everywhere, even into an `/Ob1` caller module.
  For `report_direct_input_error` 0x40D540, building the mouse unit with `/Ob1`
  makes `initialize_mouse_device` 0x40D810 identical except one instruction:
  LTCG propagates the single call site's constant message into the helper, so
  the 5-byte `mov eax, message` disappears. With a second, different-message
  caller the helper bytes match the target exactly (`mov ecx, window; ...; push
  eax; push ecx; call MessageBoxA`). The target has no second call site, so what
  blocks the constant propagation is still unknown. Routing all nine sibling
  error sites through the helper under default `/Ob2` inlines all of them.
- **Audio initializer flag composition (2026-11-14).** `initialize_audio`
  0x418670 builds the primary-buffer flags with `add ecx, 9` after the
  `neg/sbb/and` select, so the source is `9 + (listener ? 16 : 0)`, not `9 | ...`.
  With a four-byte options value rather than a scalar, `/O2` COFF also keeps
  the argument on the stack and uses ECX for the window. The complete audio
  body still has an extra status store; see the
  [bootstrap comparison](APPLICATION_BOOTSTRAP_2026_10_16.md#abi-accepted-result-and-remaining-unknowns).

## Pinned C2 x87 liveness investigation (2026-11-26)

The fixed SP1 `c2.dll` has SHA-256
`497d1ffe57f75db8b458167bdea475f3962829e139b355a2672a4ef51c716413`.
Its [Microsoft public PDB](https://msdl.microsoft.com/download/symbols/c2.pdb/8E3C6AD714BE4E55B528B0DBEB3BABD81/c2.pdb)
has SHA-256 `5895796d070abb17862735845eff3a4d30d19248c461bc199a32d05629fb48d8`.
The GUID matches `8e3c6ad7-14be-4e55-b528-b0dbeb3babd8`. The PE and PDB DBI
ages are one; the PDB Info age is two. All section RVAs agree and there is no
OMAP. Four section headers match byte-for-byte; `.rsrc` differs only in virtual
size, 1,008 versus 1,408 bytes. The public names provide external corroboration
for these addresses; the instruction observations below use the pinned DLL.

| Address | Public name | Relevant operation |
| --- | --- | --- |
| `10C28970` | `LoFinalLower` | Final instruction lowering |
| `10C2EB00` | `X87MapGFxToSTx` | Calls liveness construction, lifetime marking and stack mapping |
| `10C2EFB0` | `BuildLiveOnEntryAndExitSets` | Computes block masks to a fixed point |
| `10C32630` | `SetGFxLifeAndDeath` | Marks operand lifetime boundaries |
| `10C2EC80` | `AppendFldZeroToBlock` | Builds a zero load for a required stack entry |
| `10C33550` | `FPColor` | Floating register allocation |
| `10C34C20` | `FPSpillWorthless` | Removes unprotected regions with non-positive cost |
| `10C33F00` | `TryToReverseFCOMP` | Can reverse a comparison and its conditional branch |
| `10C38E40` | `CanExtendLifetime` | Checks whether a lifetime can cross intervening instructions |

Raw instructions at `10C2F330..10C2F357` OR linked blocks' `+B4` masks into
`+124`, then compute `+B4 = (+124 & ~+38) | +34`. This is the standard backward
liveness equation: the outgoing set is the union of successor incoming sets.
`10C2EC80` constructs a zero operand using the object at `10D188A0`, corroborated
by the public name `Flzero`. An unused-looking zero/pop sequence therefore
needs its predecessor constraints and register lifetime reviewed before choosing
a source explanation.

GDB hardware breakpoints through WineDbg's `--gdb --no-start` proxy provide
working execution control without modifying code or data. Root-name conditions
distinguish the dispatcher from earlier inline-helper compilations. (Note:
WineDbg commands issued at its DLL-load stop are unreliable; also, GDB's Python
`Breakpoint.stop()` callback can fire even when `.condition` is false, so filter
inside the callback before logging.)

Under this profile (`/O2 /GS- /GR /EHsc /MT`), module flags `+44C = 0805C100`
at `10B0D0BF` route floating-point intervals through general `Color`
(`10B0CF40`, register class 1) rather than `FPColor` / `FPSpillWorthless`.
Follow general `Spillcosts` (`10B10420`, subtract sites `10B10957`/`10B10F85`,
add sites `10B109C5`/`10B11007`), `SpillObvious` (`10B11560`) and
`SpillOrDefer` (`10B0D690`).

**Resolution (Patchouli `0x0050F200`, 54,452/55,610 canonical exact):**
On the pre-exact Patchouli candidate, the prefix `0.0f` interval had 16
`Enterload` deductions (`-2` each) and 16 use credits (`+2` each), leaving
spill cost `0` so general `Color` discarded it before `X87MapGFxToSTx`.
Separating the two `if (sequence_index_13e == 2)` checks in cases `201` and
`224` (instead of nesting the velocity update inside the `landing()` guard)
allowed the prefix `0.0f` live range to flow across the false edge into both
cases, adding two `+2` net intervals (`+4` total) so general `Color` kept
`0.0f` in `st(0)` across the switch. Writing `case 209:`, `case 212:` and
`case 221:` as separate switch cases also matched VC8's 17-iteration
`FgDoLateFlowOpts` (`0x10B2C950`) merge order, merging `209`/`212`/`221` while
leaving `210` and `222` distinct.

**Nested `if` vs flat `&&` reorders merge predecessors in `InsertAdditionalSplits`.**
When a long-lived constant (`imm == 1`) loses its last free register across a
switch dispatch header, VC8's `InsertAdditionalSplits` (`0x10B15D50`) greedily
groups blocks into regions in layout order by scanning each block's predecessor
list for the first compatible region. If a case starts with non-call guards
followed by a call guard, flat `if (a && b && call())` places the non-call
guard edges (which still belong to the switch header's near-saturated region)
ahead of the call block's fresh region in the merge block's predecessor list,
pulling the merge block back into the switch header's region and severing the
case's local constant interval. Nesting `if (a) { if (b) { if (call()) ... } }`
reorders the merge block's predecessors so the call block's region comes first,
keeping the post-guard constant uses in one region. Proven on Yuyuko `0x0055D850`
cases `502`/`503`/`507`/`508` (`mov ebx, 1`) and `512`/`513` (`mov edi, 1`),
closing the 58,619/59,672-byte root to 109/109 canonical exact
([note](YUYUKO_ACTION_STATE_2026_10_28.md)). Confirmed on Komachi `0x005E20E0`
case `405`: nesting `if (sequence_index_13e < 2) { if (crossed()) { ... return;
} }` restored the local `mov ebx, 1` hoist at `+0x47FB`, closing the
63,993/65,176-byte root to 107/107 canonical exact
([note](KOMACHI_ACTION_STATE_2026_10_28.md)).

**Avoid intermediate `double` locals in x87 trig rings when VC8 LICM spills
`jitter + 180.0`.** In Komachi `0x005E20E0` case `730`, writing `double angle =
n * 45.0 + base_angle; packet[0] = static_cast<float>(angle + jitter + 180.0);`
caused VC8 LICM to hoist `jitter + 180.0` into an 8-byte `qword` frame spill
(expanding the frame from `0x490` to `0x498`), whereas writing `coord =
static_cast<float>(n * 45.0 + base_angle); packet[0] = static_cast<float>(n *
45.0 + base_angle + jitter + 180.0);` kept `n * 45.0 + base_angle` in x87
`st(0)` (`fst; fadd; fadd`) with no `qword` spill. Hoisting `float coord;`
before `switch (g_match_identifier)` with per-loop `for (float n = 0.0f; ...)`
simultaneously restored LIFO stack-slot packing (`esp+0x10` vs `esp+0x28`)
across 15 owners.

**Global constant priority (`CONST(0) -> EBP` vs `CONST(1) -> EBX`) in
`c2.dll:0x10B14E2A` (Yukari `0x0057B030`, 57,042/58,248 canonical exact):**
When high-priority local constants (`CONST(6) -> EBP`, `CONST(4) -> EBX`) split
both `CONST(0)` and `CONST(1)` in general `Color` (`0x10B0CF40`), the post-split
priority scores computed by `0x10B14E2A` decide which constant claims `EBP`
versus `EBX` across the entire dispatcher.
- Writing `case 2:` and `case 1:` separately in a difficulty switch (`action 720`,
  before `TailMerge` merges them) gave `CONST(70)` `score = 1` (`lea ebp,
  [eax+0xa]`), shifting `CONST(0)`'s post-split priority deficit against
  `CONST(1)` from 93 points down to 6 (`-1458` vs `-1452`).
- Unnesting repeated `!frame_timer_142` frame guards into sequential
  `if (!frame_timer_142 && frame_index_140 == ...)` checks added `+8` priority
  to `CONST(0)` with zero extra code bytes, flipping `CONST(0)` ahead of
  `CONST(1)` so `0 -> EBP` and `1 -> EBX` across all 122 owners.
- Writing `for (int i = 0; i < count; ++i)` instead of `do { ... } while (--count)`
  in `burst910` scheduled `word_738 = 1` before loop-counter setup; splitting
  `if (entry(1))` and `if (entry(2))` in `action 404` restored its shared
  `0x57F6B5` `set_action_and_finalize(9)` tail.

**Float loop limits, prelude rounding and subobject dispatch (Udonge
`0x005BFD50`, Suika `0x00598990`, Remilia `0x00545090`):**
- In Udonge's `word_174 > 0` prelude, writing `float scale = field_7a8; float
  alpha = scale * word_7a6; byte_113 = static_cast<unsigned char>(alpha);`
  simultaneously reproduces `fld [esi+0x7a8]; fild; fmulp` at entry, `fld
  [esi+0x7b0]; fadd [esi+0x73c]` in `expand_cone`, and `fld [esi+0x73c]; fadd
  [esi+0x740]` in `565..568`.
- In Suika `525`/`526`, writing `float limit = static_cast<float>(byte_609 +
  5.0); float m = 0.0f; double count = limit; if (0.0 < limit) do { ... } while
  (m < count);` keeps `double count` at `[esp+0x18..0x1f]` (stabilizing global
  stack slots) and schedules `fstp dword ptr [esp+0x20]` at the exact target
  slot.
- In Remilia, calling `0x00435160` (`oriented_components`) through a `+0x04`
  subobject emits `lea ecx, [esi+4]`, calling `0x0045C030` through `owner_168`
  in `607`/`710` emits `mov ecx, [esi+0x168]`, and `double step = field_73c *
  90.0;` in `710` mode 1 preserves the target x87 schedule and `0x4f0` frame.

**`TailMerge` 20-byte threshold (`c2.dll:0x10B30B74`) and `Color` `G_owner`/`G_act`
priority (`c2.dll:0x10B104B0..0x10B114EA`) in `AliceObject` `0x004FCAB0`
(from the 63,218/63,248 checkpoint of 2026-11-28; since matched):**
- Under `/O2`, `TryTailMerge` (`0x10B307E0..0x10B30B76`) sums exact instruction
  sizes via `0x10C21010` and merges whenever the matching suffix exceeds 20 bytes
  (`cmp ebp, 20; jg`). `TuplesEqual` (`0x10B29EDD`) and `SingleOperandEqual`
  (`0x10BF7012` -> `0x10BF7B50`) reject merging if operand types differ (`I1` vs
  `U1`), even when the lowered x86 bytes (`mov al, 0xf6; add [esi+0x111], al;
  add [esi+0x110], al`) are identical.
- In `AliceObject` `case 849` `c1..3` and `c19..20`, `G_owner` (`[esi+0x348]`)
  and `G_act` (`[owner+0x13c]`) differ by `prio(G_owner) - prio(G_act) = +2` and
  `+3`, respectively (`6*N_15 - 3*N_1 - 3*N_3 - sum(N_4..N_14)` with `W_B = 1`).
  Spilled rematerializable constants live-in to `Block 1` (such as `CONST(150)`
  in a `848..998` sub-switch) raise `N_1` by 1 and drop the gap by `-3` in both
  arms with zero emitted instructions, though the full 800..999 dispatcher still
  leaves those 26 bytes swapped under VC8 SP1, RTM, and `/GL` + `/LTCG`.
  See [AliceObject update note](ALICE_OBJECT_UPDATE_2026_10_28.md).

**`char *` aliasing, `TryTailMerge` host polarity, and `0x10B321E8` `0x64` cap
in `AyaObject` `0x0061A290` (closed to 100% canonical exact in `d9973c69`;
initial 2026-11-28 notes):**
- Accessing BGRA color channels through `reinterpret_cast<unsigned char *>(this)[0x113]`
  acts as a `char *` aliasing barrier on `this` in VC8, blocking CSE of
  `sequence_index_13e` into `cx` across `801`/`807`/`820`/`821`/`853`/`854` and
  preventing `mov al, [esi+0x113]` from scheduling ahead of `fstp [esi+0x120]`
  in `903`. Switching to typed `AnimationSpriteState::color_b_10c..color_a_10f`
  and reading `sequence_index_13e` directly (without `short const sequence`,
  which triggers unwanted jump-threading) closed those owners immediately.
- Declaring `AnimationObject_emit_effect` (`0x00435240`) with `unsigned char
  direction` emits `movzx edx, [esi+0x104]; neg dl; push edx` without extra
  zero-extension (`850`/`851`), and avoiding `static_cast<double>` on
  `object_x_0e8` in `851` recovers `fisub dword ptr [esp+0x24]`.
- In `903` `case 2/3/8`, flipping `if (color_a_10f < 20) { --lifetime; return; }`
  to `if (color_a_10f >= 20) { ... } else { --lifetime; return; }` makes `case 2`
  host the shared `sub al, 0x14` tail so `case 3` and `case 8` tail-merge into
  `case 2`. In `851`, a single `if (sequence_index_13e == 1)` stops `mov ecx,
  esi` from hoisting above `jle 0x61a41d`, which simultaneously prevents `903
  case 7`'s `next_sequence_block(); return;` from merging into `851`.
- Pre-regalloc `TryTailMerge` (`c2.dll:0x10B321E0`) checks
  `cmp dword ptr [eax+0x3b], 0x64; jg` (`0x10B321E8`), skipping any label with
  `> 100` references. In `AyaObject`, `actions:861` cleanly cascades all 196
  bytes into `actions:826` (`0x61c27e` + `0x61c2a7`) in the 12-case subset
  `800..817 + 826 + 861`, but remains unmerged (`+196 B`) in the full 34-case
  switch once `820`'s `sequence 4/6` block (`aya_stage_surface_height_at_x` +
  `double object_y`) or `821` is present.
  See [Aya evidence](AYA_EVIDENCE.md) and
  [Playbook Section 7](GIANT_ACTION_ROOT_PLAYBOOK.md#7-roster-object-0x28-update-roots-reusable-workflow--lessons).

**Roster CPU `+0x58` policy exact pattern (`Alice_update_cpu_action_policy`
`0x004F4B80`, 16,354/17,009 canonical exact, 2026-11-28):**
- Standalone `/O2 /GS- /GR /EHsc /MT` matches the full 17,009-byte root without
  `/LTCG` once synthetic `goto` labels are replaced by natural C++ control flow:
  - Removing `float aim_x` and `goto air_against_ground`/`air_aim`/`air_tail`
    in favor of ordinary `if (PEER(0xF0) == 0.0f) { ... } else { ... }` with
    inline `atan2_degrees` restores the prologue's `[esp+0x10]` temp slot and
    native air-branch tail merges.
  - Inlining the `S(0x766) = 100; S(0x768) = roll(20) + 10;` body instead of
    `goto approach_policy;` lets `TailMerge` emit `jne; jmp` at the first site.
  - Removing `goto expire_policy`/`wait60`/`check214` and using per-case `break;`
    in `switch (S(0x766))` cases `1..100` prevents `case 0`'s seven
    `DURATION(..., 30, 0)` arms from over-merging into `WAIT(30)` while merging
    `case 3..8`, `9`, `10`, and `100` cleanly into `case 11..18`'s expire tail.
  - In `case 200`, writing `if (S(0x764) < 50) break;` inside the facing guard
    (rather than `&& S(0x764) >= 50`) both emits `cmp word, 0x32; jl` and keeps
    the `switch (S(0x13C))` break label above `c2.dll`'s 100-reference
    `TryTailMerge` cap so cases `300..416` do not over-merge.
  - See [Alice CPU note](ALICE_CPU_TARGET_2026_10_24.md).

**Remaining four Fighter CPU `+0x58` roots (Marisa `0x004B4070`, Reimu
`0x0048D390`, Default `0x005F1F80`, Aya `0x006126E0` — all 5/5 exact,
2026-11-28):**
- **Missing-`break;` fallthrough in nested `switch (FRONT)`:** Original source
  frequently omitted the trailing `break;` after `if (cond) { I(0x6D0)=2; break; }`
  before the next `case`. When the next case also writes `I(0x6D0)=2; break;`,
  VC8 folds both arms into one basic block and leaves a dead float compare
  (`fld; mov [esi+6d0], 2; fcomp; fnstsw ax; jmp`) without `test ah, 0x41`
  (Reimu `case 302` `204->205` and `206->209->210`; Default/Aya `case 302`/`322`/`410`
  `200->201->202` and `205->212`, `case 307` `211->212`, `case 400` `205->211`).
- **Switch dispatch threshold (`movzx` remap vs direct jump table):** Grouping
  identical `I(0x6D0)=2` cases under shared labels (`case 200: case 201: ...`)
  can drop distinct pre-merge targets below 6 and cause VC8 to emit a byte-remap
  `movzx` table instead of a direct `jmp dword ptr [eax*4 + table]` (Reimu
  `case 302` needed separate `case 200..212` bodies).
- **Phase 2 tail-merge host polarity (`GG` vs `GA`):** In Reimu (`0x0048D390`),
  `switch (S(0x766)) { case 0: ... break; }` and `if (S(0x766)==0) ... goto`
  both let `GA` host `approach` and two `0x6BC` control tails, whereas wrapping
  the facing-check body in `if (...) do { ... break; } while (0);` reversed
  predecessor order into Phase 3 so `GG` hosted all three tails cleanly.
- **Outer-switch tail-merge interaction in Default/Aya `case 414`:** In
  `0x005F1F80` and `0x006126E0`, writing `case 414`'s `switch (FRONT)` as
  `if (RANGE(95,100) && C(0x55A)>0) { switch (FRONT) { case 211: I(0x6D0)=2; break; case 212: if (v<150.0f) { I(0x6D0)=2; break; } } break; }`
  kept `case 402`/`307`/`321` late-hosted while letting `case 414` host the
  shared `jne; mov [esi+6d0], 2; jmp` tail (`0x5f37af`/`0x5f37b5`) for `case 302`,
  `304`, `307`, `308`, `322`, `400`, `404`, and `410` simultaneously (clearing
  the spurious `test ah, 0x41` in `case 400` as well).
- **Nested `if` for live-register jump threading:** In Default/Aya Phase 2 `GG`,
  `if (h<=600.0f) { if (RNG(1000)<=5) { ... } }` instead of `&&` threads the
  false branch directly to `movsx eax, [esi+0x766]` (`0x5f3de1`), skipping the
  redundant `mov edi, 2` (`0x5f3ddc`).
- **Default vs Aya delta:** `Aya_update_cpu_action_policy` (`0x006126E0`,
  16,032/16,661 bytes) is identical to `Character_update_default_cpu_action_policy`
  (`0x005F1F80`, 15,910/16,541 bytes) across all of Phase 1 and Phase 3, differing
  only by two 61-byte Phase 2 branches (`U(0x728)=0x400` in `GG`, `U(0x728)=0x200`
  in `GA`).

**All twelve remaining Object `+0x3C` action-entry roots (89,252 callable B /
93,544 payload B, 12/12 exact under standalone `/O2`, 2026-11-28):**
- **Checked typed views + direct `params_340` trig operands restore `mov reg, edi;
  fld [reg]` CSE copies.** Four large Object initializers — Patchouli
  `0x0052D200` (10,831 B), Yuyuko `0x00578000` (10,828 B), Suika `0x005BD380`
  (8,956 B), and Tenshi `0x00657150` (8,590 B) — were all blocked on missing
  `mov <reg>, edi; fld dword ptr [<reg>]` copies before quantized cosine/sine
  calls (`0x4063D0`/`0x406360`), plus downstream register/alignment shifts.
  The cause was two artifacts in the draft sources: raw
  `reinterpret_cast<unsigned char *>` offset macros (which act as a `char *`
  aliasing barrier on `this`) and an explicit `float *const input = H;` local.
  Replacing the macros with checked `offsetof`-verified typed struct members
  (`params_340`, `x_ec`, `y_f0`, `motion_004`, `aux_154`, `owner_348`,
  `target_34c`) and writing `cos(params_340[0]) * params_340[1] + ...;
  sin(params_340[0]) * params_340[1] + ...;` directly lets VC8 field-level
  non-aliasing keep `edi = params_340` across `cos` and `x_ec = ...`, emit the
  exact `mov reg, edi; fld [reg]` copy, reuse `edi` for `sin`'s argument, and
  reload `params_340` after `sin`. All four roots jumped straight to 0 byte
  diffs on the first build. The same typed-view conversion also closed Yukari
  `0x005964C0` (7,588 B, fixing the lone `pop ebp` scheduling diff in `case 825`)
  and cleared the register diffs in Marisa `0x004C8050` (10,126 B).
- **Natural numeric `case` order (no artificial cross-case `goto`s or hand-merged
  fallthroughs) aligns `c2.dll:0x10D0F854`'s round-robin register search.**
  `c2.dll` carries a stateful preferred-register cursor (`EAX -> ECX -> EDX`)
  across switch cases during allocation. When earlier reconstructions mimicked
  the target's physical post-`TryTailMerge` layout by moving a case out of order
  (`case 817: ...; case 802:`, `case 857: ...; case 848:`, `case 811: ...; case
  800:`, `case 801: case 854:`) or adding cross-case `goto`s (Youmu
  `812`/`820`/`821`/`848`/`854`, Reimu `906 -> 908`, Aya `800`/`811`/`854`),
  VC8 still produced identical bytes for the shared blocks but arrived at the
  next case with the round-robin cursor shifted by 1–2 steps. Writing every case
  (and nested sequence switch arm) in natural ascending numeric order with its
  own body — letting VC8 `TryTailMerge` fold identical tails automatically —
  eliminated all remaining 2–21 byte register residuals across all six remaining
  roots: Komachi `0x00600390` (moved `800` before `801`), Sakuya `0x004E8060`
  (moved `802` and `804` into numeric order), Remilia `0x0055BE70` (moved `820`,
  `848`, `980`, `998`), Aya `0x0061F0B0` (moved `801` and `854`, removed
  `goto`s), Youmu `0x00543670` (moved `848`, removed `goto`s and
  `AnimationSequenceObjectView` casts), and Reimu `0x004A1CE0` (split `case 5`
  in `905`/`906` and ordered `908` `2..9` numerically).
- **`double` carrier over rounded `float` product flips x87 `fadd` operand
  order.** In Komachi `0x00600390` `case 817`, `float scale = static_cast<float>(
  random_float(50) * static_cast<double>(0.01f));` emitted `fld [eax]; fadd
  [esp+0x14]`. Declaring `double scale = static_cast<float>(random_float(50) *
  static_cast<double>(0.01f)); scale_y_120 = scale_x_11c = static_cast<float>(
  scale + params_340[0]);` preserved the single-precision rounding spill and
  emitted target's `fld dword [esp+0x14]; fadd dword [eax]` (closing the final 5
  bytes).
- **`short` key parameter on `replace_secondary` (`0x00496420`).** The callee
  (`CharacterObjectSecondaryAnimation.cpp`) consumes only the low signed 16-bit
  key; declaring the caller view as `short key` instead of `int key` removes
  redundant zero/sign-extension bytes (Marisa `0x004C8050`, Patchouli
  `0x0052D200`, Yuyuko `0x00578000`).
- **Failed / unproductive approaches to avoid on similar switch roots:**
  Testing `/GL` + `/LTCG`, VC8 RTM, `float *const input = H;` caches, or local
  expression rewrites inside a case whose diff is only `EAX`/`ECX`/`EDX`
  rotation wastes iterations. First verify (1) zero `reinterpret_cast<unsigned
  char *>` aliasing barriers on `this`, (2) no artificial `float *` field-cache
  locals across calls, and (3) natural ascending numeric `case` order with zero
  artificial cross-case `goto`s.

**Roster Object `+0x28` patterns proven on `YoumuObject` (`0x0053CEA0`, 28/29
cases exact / 2 hunks) and `KomachiObject` (`0x005F9420`, 2026-11-28):**
- **Preventing VC8 LICM `fst qword` promotion of `float count` loop bounds:**
  `for (float n = 0; n < count; n += 1.0)` and `for (int n = 0; n < count; ++n)`
  hoist `(double)count` to a `qword` stack spill. Rewriting as
  `float n = 0; if (0.0 < count) { do { ... n += 1.0; } while (n < count); }`
  (and the matching `int n` form) emits `fcom qword [0.0]; test ah, 0x41; jne` +
  `fcomp`/`fcompp; test ah, 0x41; je` with zero `qword` spill.
- **`signed char` `-1` byte fields share `0xffffffff` with `retire()`:**
  Assigning `255` to `unsigned char byte_17c`/`byte_33c` creates a global `0xff`
  constant in `c2.dll` that steals `bl` from `ebx = 2` and breaks sibling tail
  merges. Declaring `signed char` and assigning `-1` shares `0xffffffff` with
  `add [esi+0x330], -1` (Youmu 23 -> 5 hunks). Declaring `signed char layer` on
  `spawn_unparented` with `static_cast<signed char>(2 * (cond) - 1)` emits exact
  `add al, al; sub al, 1`.
- **`c2.dll:0x10B306C0` (`TailMergeLabel`) `CanFoldBranch` vs `saved_bytes`:**
  Full-block matches (`0x10B30D90`) bypass the `> 20` byte threshold and skip
  updating `saved_bytes`; when `swapped == 1`, `TailMergeLabel` restarts from
  the head of the label's predecessor list (`0x10B307BF`).
- **Block-scoped vs function-scope `float[3]` arrays under standalone `/O2`
  (`KomachiObject` `0x005F9420`, corrected 2026-12-01):**
  Standalone `/O2` never overlaps *function-scope* address-taken `float[3]`
  arrays with compiler `qword` spill slots (external `spawn_unparented` may
  escape the pointer), which produced an artificial `sub esp, 0x48` when four
  packet arrays were hoisted to function scope. Replacing those four arrays
  with ordinary block-scoped `float pkt[3]` declarations lets standalone `/O2`
  overlap them with `qword` spills (`Remilia` `-32`, `Youmu` `-40`, `Komachi`
  `sub esp, 0x40` with all 65/65 stack slots exact) without `/LTCG`. See
  [Komachi update note](KOMACHI_OBJECT_UPDATE_2026_10_25.md) and
  [Playbook Section 7](GIANT_ACTION_ROOT_PLAYBOOK.md#7-roster-object-0x28-update-roots-reusable-workflow--lessons).
- **`c2.dll:0x10BB64B0` (`RankAndSortExpr`) `sym->id` parity & shared pointer
  CSE spill coloring (`SakuyaObject` `0x004E0D30`, 2026-12-01):**
  Commutative `OPADD` operand order is chosen by operand rank derived from
  `sym->id` / `def_expr`. In `SakuyaObject`, introducing a real `const double
  scale` local in `case 800` shifted `sym->id` parity with 0 extra bytes and
  snapped both `0x4e37ed` (`815`) and `0x4e7d9f` (`999`) to `fld [esi+0xf0];
  fadd [esi+0xf8]`. Assigning a single function-scope `float *params;` to
  `parameters_340` in both `case 815` and `case 849` flipped `0x4e3502` to
  `fld [esi+0x370]; fadd [ecx+4]` while keeping the `params[1] -= 0.5` spill
  temp CSE'd (`refcount = 2` at `[esp+0x18]`). Combined with post-switch
  `FRAME_EXIT()` for `901`/`998` (`break;`) and `if (parent_object_34c) { ... }
  else RETIRE();` in `859 c3`/`901 c1`, this brought `0x004E0D30` to `delta=+0`
  and `0` instruction hunks (later closed to canonical exact in `83e9cf53`). See
  [Sakuya update note](SAKUYA_OBJECT_UPDATE_2026_10_25.md).
- **`c2.dll:0x10B581F0` (`HoistEnterLoads`) footer-predecessor order sets hoisted
  float-constant load order (`IkuObject` `0x00632C30`, 33,617/34,524 canonical
  exact):**
  Before `Color`, `0x10B581F0` walks blocks backwards and iterates each merge
  block's predecessor list `[block + 8]`, hoisting
  `LiveIn(block) ∩ LiveOut(pred)` to the common dominator via `0x10B58500` +
  `0x10C235C0`. For static float constants (`kind == 7`, not integer `0xd`),
  `0x10B58538` skips the backward scan over existing `0x295` (`ENTERLOAD`)
  tuples and appends each constant in predecessor-visit order. In `IkuObject`
  `case 900`, writing `case 0` as `if (related_34c) { ... } else { ... } break;`
  (a single post-`if`/`else` merge into the footer `0x639758` instead of an
  early `break;` inside `if`) placed `case 0` ahead of `case 2` in
  `[0x639758 + 8]`, hoisting `0.0f` before `6.0f` (`fldz; cmp eax, 7;
  fld [6.0f]`) and matching all nine `fstp` sites in `case 900`. Splitting
  combined `emit_repeated() || ...` guards in `813`/`815` and binding `double
  scale = scale_x_11c; SCALE(scale + field_370);` in `817`/`818`/`850`/`910`
  closed the full 34,524-byte payload. See
  [Iku update note](IKU_OBJECT_UPDATE_2026_10_25.md).
- **`c2.dll:0x10B30D90` (`CanFoldBranch`) adjacency check selects which
  identical `retire(); return;` copy absorbs a conditional jump (`YukariObject`
  `0x0058DB80`, 33,972/34,800 canonical exact):**
  In `TailMergeLabel` (`0x10B306C0`), when two identical `retire(); return;`
  hosts (`0x0058DC26` and `0x0058DE8A`) both have `saved_bytes == 0`,
  `CanFoldBranch` (`0x10B30D90`) returns `TRUE` for a conditional `je` (`op=0xf`)
  only if `je`'s target label is the immediately following tuple after
  `jmp L_ret`. With flat early returns (`if (related_34c == 0) { retire();
  return; } ... if (sequence_index_13e != 2) { retire(); return; } break;`),
  the second `je` targeted the immediately following `break;` label and was
  absorbed by the earlier `0x0058DC26` host. Rewriting `851`/`854` `case 4` as
  `if (related_34c != 0) { ... if (sequence_index_13e != 2) { retire(); return;
  } } else { retire(); return; } break;` places the `else` block between the
  inner test and `break;`, redirecting `0x0059192E` and `0x00592570` to
  `0x0058DE8A` and closing all 34,800 payload bytes. See
  [Yukari update note](YUKARI_OBJECT_UPDATE_2026_10_25.md).
