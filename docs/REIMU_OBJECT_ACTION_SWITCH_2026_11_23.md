# ReimuObject action-state root — 2026-11-23

Target: Japanese TH10.5 1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.

## Authored origin and the actual function boundary

The ReimuObject primary vtable's `+0x28` slot is stored at
`0x006C40CC`; its target bytes are `40 65 49 00`, i.e. the absolute entry
`0x00496540`. The target-SHA-pinned
`config/roster-character-object-vtable-origin-anchors.toml` records this as
ReimuObject's `+0x28` root. The current function-origin census classifies
`0x00496540` as `authored_game / characters / authored / observed` through
`roster-character-object-vtable-authored-106a`. This establishes authored
class ownership, not the original translation-unit name or code exactness.

The target is one multi-chunk function, not a second function beginning at
the remote tail. The target-attested IDA lookup resolves `0x00496540`,
`0x004A00F0`, and `0x004A1970` to `sub_496540` (main IDA size `0x9BAD`).
The reviewed byte-ownership record expresses its physical layout as:

- Main span: `0x00496540..0x004A00EC` (39,853 bytes)
- Main-span exclusion: seven alignment bytes at `0x0049D169..0x0049D16F`
- Remote code chunk: `0x004A00F0..0x004A1979` (6,282 bytes)
- Three-byte gap between the main span and remote chunk
- Reviewed owned total: 46,128 bytes; callable extent ends at `0x004A1979`

The top-level action destination table begins at `0x004A197C`, immediately
after the callable extent. It is switch metadata, not another function body.
The ownership record deliberately keeps `remote_exact = false`; the boundary
review adds no exactness credit. The separate 81,550-byte Fighter root at
`0x00478FA0` is a different function and a different vtable ownership
boundary.

## Top-level action selector

The target has a 200-byte selector map at `0x004A1A24` and a 42-entry
32-bit destination table at `0x004A197C`. The current C++ switch emits the
same 200 selector bytes (200/200) in its COFF `.text` section at offset
`0xAFC4`; its 42-entry address table is represented by 42
`IMAGE_REL_I386_DIR32` COFF relocations beginning at `.text` offset `0xAF1C`.
Thus all 200 action values select the same 42 handler groups, including the
remote action families. This closes the top-level case grouping without
inventing cases, padding, or instruction overrides.

## Primary-vtable origin-boundary coverage

The target-SHA-pinned raw primary-vtable coverage audit reports all configured
class-specific virtual pointers as candidate-ledger starts: Fighter has 15
owners, 360 slots, and 99 unique pointers; Object has 15 owners, 255 slots,
and 59 unique pointers. Both surfaces have zero interior pointers and zero
unledgered pointers. In particular, ReimuObject's `+0x28` slot at
`0x006C40CC` resolves to the ledger start `0x00496540`.

This closes the primary-vtable pointer-coverage boundary, not the ReimuObject
codegen boundary. The three target executable chunks and seven-byte alignment
exclusion remain recorded in `config/function-byte-ownership.toml`, and
`remote_exact = false` remains intentional until the full root and remote
chunk compare exactly. The coverage audit does not promote any byte-exactness
or original source-translation-unit claim.


## Earlier owner progress (2026-11-23)

The source keeps the large action bodies as natural C++ and is recovering the
original local packet lifetimes, shared exits, register lifetimes, and x87
ordering. Recent focused owner extents (candidate/target) are:

| Owner | Candidate | Target | Difference |
|---|---:|---:|---:|
| action 802 | 33 | 31 | +2 bytes |
| action 807 | 272 | 300 | -28 bytes; shared advance tail is remote in candidate |
| action 811 | 1,509 | 1,507 | +2 bytes; 38 diff groups |
| action 812 | 1,361 | 1,376 | -15 bytes; 28 diff groups |
| action 817 | 3,024 | 3,066 | -42 bytes; 80 diff groups |
| action 822 | 1,886 | 1,955 | -69 bytes; 19 diff groups |
| action 869 | 1,697 | 1,736 | -39 bytes; 43 diff groups |
| action 900 | 1,209 | 1,229 | -20 bytes; 27 diff groups |
| action 901 | 2,248 | 2,324 | -76 bytes; 56 diff groups |
| action 902 | 2,998 | 2,998 | exact owner extent; 39 diff groups |
| action 903 | 1,403 | 1,397 | +6 bytes |
| action 908 | 3,789 | 3,794 | -5 bytes; 60 diff groups |
| action 951 | 547 | 547 | exact owner extent; 2 diff groups |

Action 811 keeps sequence-3 and sequence-4 channel/alpha fades as separate
branches, matching the target's two control-flow paths rather than combining
them under one `sequence == 3 || sequence == 4` condition. Its final pure
state-field test is ordered sequence-first so Clang does not tail-merge the
811 epilogue into action 804. The current owner is 1,509/1,507 bytes with 38
instruction-difference groups; the condition order and final two-byte extent
are still not exact.

Action 900's three terminal sequence-0/1 branches now construct and emit
their packets in the owning branches through one case-local emitter pointer.
The current handler is 1,209/1,229 bytes with 27 owner-difference groups. Clang folds
the three calls to one candidate call tail at `0x00499CF8`; the target enters
its shared tails at `0x00499DF6` and `0x00499DF8`. This is a source-level
shared-call reconstruction, not yet the same physical boundary.

Action 901's sequence-1 burst paths converge on one direct C++ spawn call
inside the handler. The three-word packet is represented as three floats,
not a four-float zero-initialized array when only three words are passed.
Its owner is 2,248/2,324 bytes with 56 difference groups; the remaining
differences are concentrated in VC8 register lifetimes, loop control, and
x87 packet preparation.

The dispatcher-wide `retiring_action`, `retiring_packet`, `retiring_words`,
and `emit_retiring_world` path have been removed. Actions 822, 902, and 908
issue packet-specific spawn/decrement/return calls in their owning C++
branches. Their current extents are 1,886/1,955, 2,998/2,998, and 3,789/3,794
respectively. Action 903 remains 1,403/1,397 with 26 instruction-difference
groups after moving its two terminal packet calls into the health/burst
branches. Packet arrays for 822, 869, 900, 902, 903, and 908 are scoped to
their owning cases, allowing the compiler to reuse stack storage.

The exact 66-byte helper at `0x004963A0` remains independently exact. For the
current root, see [the complete match](#complete-match-801-and-811-share-a-retire-tail).

## Focused reproduction

```sh
export DISPLAY= WAYLAND_DISPLAY=
scripts/repo-python scripts/build.py --unit gpt-web-reimu-object-action-state --compare --json
scripts/repo-python scripts/audit-giant-action-owners.py reimu-object-vslot28 build/match-units/GptWeb_ReimuObjectActionState.obj --unit gpt-web-reimu-object-action-state --json
```

These focused results are not whole-root exactness claims.


## Action 903 terminal-call ownership

The action-903 health and special-burst terminal paths now issue their
packet-specific `spawn_unparented_related_object` calls directly in the
owning sequence branches, rather than carrying a packet pointer/word count
through a post-switch dispatcher tail. This restores the two distinct
argument-preparation paths visible in the target and reduces the action-903
instruction-difference groups from 36 to 26. Its candidate extent is now
1,403/1,397 bytes (+6), while the whole-root instruction-difference count
falls from 1,204 to 1,190. The root remains nonexact; the health-death branch
still reaches a candidate shared call tail at a different physical address
than the target's `0x00499DF6` tail. No padding or instruction overrides are
used.


## Action 869 branch-local retirement

The two sequence-0 retirement branches now build and emit their own three-word
packets directly in the owning C++ branches. This removes the post-switch
`retiring_packet_869`/`retiring_words_869` handoff and grows the owner from
1,656 to 1,669 bytes while reducing its instruction-difference groups from
57 to 46. The latest root audit is 45,488 candidate main bytes against the
46,138-byte target callable extent, with 1,127 instruction-difference groups.
The target routes both branches to the shared `0x00499DF6` call tail; the
candidate still selects different shared call tails, so this is real semantic
and ownership progress, not an exactness claim. The full root remains
nonexact, and the separate action-901 and action-817 large-body gaps remain.


## Shared advance-and-retire boundary at `0x00497191`

IDA xrefs identify `0x00497191` as a second major shared tail in the same
46,138-byte ReimuObject root. It has 23 incoming code references across
13 owner families: 807, 850, 851, 855, 856, 859, 866, 869, 900, 903, 951,
980 and 998. The tail calls `advance_frame_and_dispatch`, tests the result,
returns without retirement on false, and decrements `state_330` before the
common epilogue on true. It is physically placed immediately after action
807, not at the remote end of the dispatcher.

The C++ `advance_and_retire_on_completion` label has been moved to the
post-807 boundary so those large action families share the same source-level
control-flow owner. This changed the focused audit from 1,192 to 1,132 instruction-difference
groups and moved 902 to an exact 2,998-byte owner extent. Reordering the
`register one` and `register zero` declarations in action 817 then reduced the
root to 1,127 instruction-difference groups and the candidate main to 45,488
bytes. Current focused extents are: 807 272/300, 808 415/410, 811 1,509/1,507,
812 1,361/1,376, 817 3,024/3,066, 821 1,083/1,119, 822 1,886/1,955,
869 1,697/1,736, 900 1,209/1,229, 901 2,248/2,324, 902 2,998/2,998,
903 1,403/1,397, 908 3,789/3,794, and 951 547/547. The complete root remains
nonexact. The root entry branch at `0x0049655F` is still the first raw-byte
mismatch. These results are focused owner evidence only, not a cold replay.

Action 901's two sequence-1 terminal burst branches now each own their
packet-specific spawn and retirement directly. This removes the extra local
`emit_901_burst_tail` join and reduces action-901 instruction-difference
groups from 75 to 70 while preserving the three-word packet semantics.


## Action 817 register lifetime ordering

Action 817 keeps one then zero as root-scoped register locals, while the two
14-particle collision bursts retain literal-one spawn arguments. At the
previous checkpoint this lowered the root to 1,108 difference groups and the
owner to 3,024/3,066 bytes with 80 groups. The subsequent action-822 branch
rewrite changes register allocation and physical layout across the large
switch; the current action-817 owner is 3,024/3,066 bytes with 80 groups
after using the root-scoped zero local in both do/while termination tests.
That checkpoint was 1,095 groups; subsequent action-869/action-908 work
has reduced the root to 1,054 groups.
The target still begins the owner with
`xor ebx, ebx; mov edi, 1`, while the candidate emits `mov ebx, 1`;
the particle loop also remains `sub edi, ebx` rather than
`sub edi, 1`. This is a measurable source-level code-generation
experiment, not an exact register-lifetime match.

## Action 900 terminal packet branches

Action 900's three terminal sequence-0/sequence-1 branches now construct and
emit their own packet at the branch that owns the retirement, rather than
carrying a packet pointer and word count through one post-switch call. The
VC8 compiler naturally folds their common call/return tail into a shared
candidate tail. This moves action 900 from 1,185/1,229 to 1,207/1,229 bytes and increases
its owner-local difference groups from 32 to 39. The whole-root audit now
improves from 1,132 to 1,127 instruction-difference groups after keeping the
emitter pointer live across the three retirement branches and reordering the
action-817 register locals; candidate main code grows from 45,456 to 45,488
bytes. The shared candidate
call tail is still physically at a different address (`0x00499CF8`) from the
target's `0x00499DF6`/`0x00499DF8` entries, so action 900 is not exact.

The target has three action-900 branches entering those two target tail
addresses: one jumps to `0x00499DF8`, while two jump to `0x00499DF6`. The
candidate currently folds the three natural C++ calls to one common call
site. This is an explicit next boundary to refine; no padding or instruction
overrides were introduced.


## Action 951 owner-state retirement ordering

Action 951 no longer snapshots the owner's sequence, frame, and action fields
at handler entry. It keeps the owner pointer and reads those fields in the
target's short-circuit order. The two owner-action retirement families
(70–88 plus 181/180/145, and 100–111) remain separate, and each exit resets
the owner flag before returning. This reduces the action-951 owner audit from
12 to 2 instruction-difference groups. The current extent is now exactly
547/547 bytes; the remaining two groups are branch destinations to the shared
advance tail. The target tail is at `0x00497191` after action 807; Clang places the
same advance/retire sequence at `0x004A1505` inside the candidate action-951
owner. The latest focused root audit reports 1,054 instruction-difference groups,
with 45,648 candidate main bytes and 46,516 candidate section-tail bytes.
This is a local control-flow improvement with an open physical ownership boundary, not a whole-root
exactness claim.


## Action 817 collision-burst loop and register scopes

The sequence-0 and sequence-9 collision bursts use natural post-decrement
do/while loops for their 14 particle emissions. Both termination tests now
compare the decremented counter with the existing root-scoped zero local
rather than a literal zero. This moves action 817 from 3,026/3,066 bytes and
82 difference groups to 3,024/3,066 bytes and 80 groups, and reduces the
focused root from 1,100 to 1,095 groups without changing its 45,636-byte
candidate main span.

The target initializes EBX=0 and EDI=1, then decrements the particle count
with `sub edi, 1`; the candidate still initializes EBX=1 and emits
`sub edi, ebx`. This is a source-level code-generation improvement, not an
exact register-lifetime match.

## Action 822 sequence entries and alpha saturation

The sequence-1 alpha saturation uses a natural C++ if/else rather than a
conditional expression. This reproduces the target instruction block exactly:
`cmp al, 0xcd; ja; add al, 0x32; mov [esi+0x113], al; jmp; mov byte [esi+0x113], 0xff`.
The target block is at `0x0049A185..0x0049A1A3`; the candidate block at object
offset `0x3B87..0x3BA5` has the same instruction sequence.

Sequences 2 and 3 are now separate C++ switch entries instead of a
sequence-equality ternary. Sequence 3 uses a mutable float local and compound
addition to recover the target x87 operand order:
`fld [esi+0x11c]; fadd qword [0x6c0e80]`.
The rounded result is then published to both float fields before the shared
alpha/channel fade. The remaining local mismatch is that the candidate
publishes the fields inline, whereas the target's sequence-3 path jumps to the
shared publish tail at `0x0049A1BC`; the temporary also occupies a different
stack slot.

Action 822 is now 1,886/1,955 bytes with 19 instruction-difference groups,
down from 45 groups. The focused root moves from 1,107 to 1,082 groups; the
candidate main and section-tail sizes are 45,640 and 46,508 bytes. The first
root mismatch remains at `0x0049655F`; these are focused local improvements,
not a whole-root match.

## Action 980/998 remote-owner source order

The source switch now places actions 980 and 998 after action 951 and before
999, matching the target's remote-chunk order. Their candidate starts moved
from object offsets `0x6364/0x636e` to `0xaeca/0xaed4`; target starts are
`0xb0d2/0xb0dc`. This moves both owners out of the earlier main
switch body and into the same late code region as the target remote chunk.
Action 980 is exact at 10/10 bytes; action 998 is 345/317 bytes with three
difference groups, mainly because the candidate still owns the shared
advance/retire tail inside its contiguous span. Action 999 starts at
`0xb02d` versus target `0xb219`.

This is an origin-boundary/layout improvement, but not a root-match improvement:
the immediate remote-order checkpoint rose from 1,082 to 1,100 groups.
Subsequent action-869/action-908 work has reduced the focused root to 1,054
groups, with candidate main and section-tail sizes now 45,648 and 46,516
bytes. The remaining 490-byte main deficit is still the dominant displacement
between the late remote owners. No assembly or padding was introduced.

## Action 869 sequence bound and angle-update ordering

Action 869 now keeps the sequence limit as a natural C++ five local and
uses an explicit sequence-range guard before the switch. This changes the
large switch's generated layout and reduces the focused root from 1,100 to
1,054 instruction-difference groups. The owner is 1,697/1,736 bytes with 43
difference groups. The target uses one cmp eax, ebx; ja range check; Clang
still emits an additional signed guard before its switch check, so the
dispatcher block is not yet exact.

Both owner-action-669 and alternate-owner angle updates now spell the addition
left-first instead of using copied_words_340[0] += state_37c. The generated
x87 sequence fld [eax]; fadd [esi+0x37c]; fstp [eax] now matches the target
operand order. This is a verified local block improvement within the large
handler, not a whole-owner match.

## Action 908 accumulator and register lifetimes

The state-374 accumulation now widens the existing float to a double,
adds the signed state-366 counter, then narrows once when publishing the
result. The source also gives the sequence-zero state transitions explicit
one and two locals and uses a shared -1 countdown value for state-366 and
state-368. Current action 908 is 3,789/3,794 bytes with 60 instruction-
difference groups.

The target accumulator block loads state-374 before the signed integer and
uses faddp; the current candidate still loads the integer first and uses
fadd [esi+0x374]. The one/two register allocation is also reversed from the
target (candidate EBX=2/EDI=1, target EDI=2/EBX=1), and the -1 lifetime is
still materialized as an immediate by Clang. These are open x87/register
lifetime differences, not reasons to introduce inline assembly.

The latest focused root audit is 1,054 difference groups, with 45,648
candidate main bytes and a 46,516-byte candidate section tail. The first root
mismatch remains at 0x0049655F; the full dispatcher is still nonexact.

## Action 812 register lifetimes and shared movement tail

Action 812 has an explicit case scope for the three register values visible in
the target handler: five = 5, one = 1, and retire_delta = -1. The source uses
five for the phase-state and modulo-five tests, one for the state-364 increment
and related-object spawn arguments, and retire_delta for state-330 retirement
updates. This recovers the target's EDI=1 and EBP=-1 lifetimes and reduced the
owner from 1,294/1,376 to 1,393/1,376 bytes (+17), with 29 difference groups.

IDA xrefs confirm the target's movement tail at 0x00497F17 has three entries,
from action 812 sequences 0, 1, and 2. The source now routes those three
sequences through one natural C++ move_with_facing_velocity_812 label. The
target's advance/dispatch tail at 0x004982CF is also represented by a shared
advance_812 label, with sequence 3/4 retirement bypassing the movement block.
This reduces the action-812 owner to 1,361/1,376 bytes (-15) and 28
instruction-difference groups. The whole-root audit now reports 1,054 groups after the action-869
sequence-bound and x87 expression refinements; candidate main code is 45,648 bytes.

The target also keeps five in EBX for the phase-state comparison and modulo
operation; the current compiler still rematerializes the constant at those
sites, so action 812 is not exact. The root remains nonexact and its remote
ownership boundary remains provisional.

## Action 817 residual traced to three late-pass decisions (2026-12-03)

`casediff` reports 6 hunks. The 850 and 903 hunks are padding and table
addresses that move with the size difference. The real residual is in
action 817 and has three parts. An exact-operand branch diff
(`build/udonge-headmerge-work/brdiff.py`) found the third.

1. **Dispatch constant.** The target keeps `mov edi, 1`, while ours emits
   `lea edi, [ebx+1]`. `MscClean` (PreEncode) rewrites the constant only when
   `xor ebx, ebx` comes first. At MscClean time, our dispatch block enter-loads
   0 before 1. The target must have enter-loaded 1 first, and the scheduler
   later put both in the final order. Every other `xor`/`lea [reg+1]` and
   `mov reg, 1` site in the function already matches. This order is set when
   `AvoidAirlocks` inserts enter-loads at the 817 dispatch block.
2. **Footer position.** The target places the footer's head (`call
   advance_frame; test; je L1; or eax,-1; add [esi+0x330],eax; jmp L2`) after
   case 6/7, which falls into it, and case 9 ends with `jmp` to it. In ours,
   the head follows case 9. Only `FgCodeMotion` phase 1 can produce the target
   layout. It runs once, after the final flow-opt loop.
   `FgCanMoveCode` refuses to move a block that its layout predecessor falls
   into (`FgSafeLocation`). Our case 9 falls into the head. A gdb override of
   that check moves the head after case 0's `jmp` rather than after case 6/7.
   So in the target, either the head became movable only partway through the
   walk, or the earlier jumps did not qualify. The airlock block L1 is
   always inserted directly before its destination L2
   (`FgInsertAirlockBlock`).
3. **Retire host.** In case 0, the `counter >= limit` retire branches to
   `0x4971A0` in the target (a footer retire in an earlier action, 21
   references) but to `0x4967E4` in ours (139 references). Case 9's identical
   check goes to `0x4967E4` in both. In our build, case 0's retire merges with
   action 800's retire (line offset 44) in the first final pass.

Neither combining the two retire checks of cases 0 and 9 into one `||`
condition nor adding an explicit trailing `default:` or `case 5:` changes
anything, except that the combined form adds hunks in 869/901. All three
parts are late-pass ordering effects and probably share one source
difference in action 817.

### Why case 0 and action 848 swap retire hosts

At the epilog label, our first final pass compares action 800's retire
(offset 44, host `0x4967E4`) with the later retires in list order. Action
800's retire has `saved_bytes = 0`. Action 807's footer retire (offset 309,
host `0x4971A0`) reaches `saved_bytes = 20` through earlier partial merges.

- 817 case 0's first retire falls straight out of its `jcc` with no label, so
  `FgTailMergeWithoutCheck` folds it into the first matching host, 800.
- Action 848 phase 1's retire block carries the label that its
  `act != 302 ||` test jumps to. It is merged by threshold instead:
  12 + 0 fails against 800, and 12 + 20 succeeds against 807.

The target has the opposite pairing, so the two block shapes are exchanged
there. Writing 817 case 0's two retire tests as one `||` condition, and
848's test as two separate `if` statements, reproduces the target hosts
(`jge 0x4971A0` in case 0). It also flips commutative x87 operand order in
869, 901 and 908, for example `fld [eax]; fadd [esi+0x37C]` becomes the
reverse. The `||` change causes the 869/901 flips and the 848 split causes
the 908 flip. Those orders depend on global numbering, and the current
869/908 source shapes were tuned against the present 817/848 structure.
The footer position and `mov edi, 1` remain open under both variants.

The host swap needs nothing beyond these two block shapes. A gdb run on the
current source that forces `FgTailMergeWithoutCheck` to return 0 for case 0's
retire and 1 for 848's (`build/udonge-headmerge-work/forcewc.gdb`) produces
the target hosts. No other part of the function changes, and 817 is left
with only `mov edi, 1` and the footer position.

Our results come from two shapes. For case 0, the `jcc` before the retire
targets the label right after it (the second test), so the without-check
rule applies. For 848, the `frame == 0` test is threaded past its skip label
to the switch exit, so the label after the retire is no longer the jump
target and the rule fails. The original therefore had a label or threading
difference at these two sites that is invisible to the optimizer: the
`||`/split rewrites change commutative operand order elsewhere, so they
alter optimizer-level IL. `else if` folds away.

### Footer position: which jump the head follows (2026-12-03)

In the target, the footer head sits inside case 6/7, right after the
`counter_144 >= 40` branch (source line 1219). The `counter % 10` else branch
(`cdq; idiv`) follows it. So `FgCodeMotion` phase 1 moved the head to replace
that branch's jump, not case 6/7's final `break`.

`FgCanMoveCode` (`0x10B319B0`) checks four things:

1. The tuple after X is a label.
2. L comes after X.
3. `FgSafeLocation` accepts the instruction before L, which means that
   instruction has no fall-through.
4. The moved region (from L to the first instruction without fall-through) is
   valid.

None of these depends on X beyond its position. With the same L, every jump
to the head would get the same answer, so in the original the head only
became movable partway through the walk. Two facts also have to hold there:
cases 0..4's earlier jumps to the head were refused, and case 9 already ended
in a jump to the head. The final target keeps that `jmp`.

A gdb override that accepts the move only for the line-1219 jump
(`forcesafe67.gdb`, `SAFE_X=1145`) puts the head exactly where the target has
it. But case 9 then falls through past the head, which is invalid code, and
only `mov edi, 1` and that missing `jmp` remain in 817. Case-order
permutations, empty `case 5:`/`default:` labels, a goto-placed head after case
6/7, and a `goto` ending case 9 do not reproduce the state. The earlier passes
restore the head after case 9, and a jump to the next instruction is removed
before code motion. `_ReadWriteBarrier()` at the 817 case 0 or 848 retire sites
also disturbs other merges and x87 orders (12 hunks).

### How our build loses the footer pad (2026-12-03)

`headctx*.gdb` (in `build/udonge-headmerge-work/`) prints what precedes the
footer head at each c2 stage. Our pipeline is:

1. The front end emits case 9's `break` as an `OPGOTO`. The first
   `FgFlowOpts` removes it as a jump to the next instruction, so case 9 falls
   into the head. Writing the head after case 6/7 with `goto`s does not help:
   the block order is already head-after-case-9 by the first late flow-opt
   pass.
2. After coloring, `GrgAirlockEnterloads` (mode 1) gives the head block
   enter-loads of 2 (and once 1 and -1). Single-successor predecessors get
   them before their own `jmp`. The dispatch's `ja` edge gets an airlock
   block. `FgInsertAirlockBlock` puts it directly before the head, so case 9
   gains a `jmp HEAD` over it.
3. `GrgSpillCheapSyms` later drops the constant 2, which leaves the airlock
   as a bare `jmp HEAD` pad. `MscShrinkWrap` (called from `MdmGenProlog`)
   runs `FgThreadDFOAndFreeDeadCode` and `FgFlowOpts`, which remove the pad.
   Skipping those two calls in gdb only delays the removal to the first
   PostCodegen flow-opt pass.

The pad state (`case 9 ... jmp HEAD; P: jmp HEAD; HEAD`) is close to what the
target needs, but it is not enough. Cases 1, 3 and 4 end in single-successor
jumps, so they keep targeting HEAD and would claim the move before case 6/7
does. `FgCodeMotion` phase 2 has a second move rule: a jump's target region
is moved when the label is preceded by an unconditional jump. It has the same
dependence on the head's predecessor. The original must therefore have had,
at code-motion time, either case 0..4 jumps aimed at a different label than
case 6/7A's, or a head predecessor that changed during the walk. Neither
happens in our compile.

## 817 reduced to the footer position (2026-12-03)

Two of the three 817 parts are now fixed in source. The footer position is
the only residual left in the function. The other hunks `casediff` reports
(prolog, 850, 903) come from the length change.

**Retire hosts.** These source changes are marked `TRANSITIONAL`:

- Case 0 shares one retire block between its two tests, with a `goto` from
  the first.
- Action 848 tests `act != 302` and `frame == 0` in separate `if`s.

This gives both retires the target hosts. Any shared-block form of case 0
also creates one extra optimizer local, and that flips the x87 operand order
in 869, 901 and 908. The order is set by the low two bits of the local symbol
number behind each `BASED` operand. `OptHashNode` hashes a `BASED` node as
`(0x27C - 0x274) + (hash(base) << 8)` and a local as `number << 6`, both
truncated to 16 bits, so only `number & 3` survives in bits 14-15.

The measured base locals at those three sites are:

| Site | Current source | Shared-block form | Needed |
| --- | --- | --- | --- |
| 869 | #16848 | #16849 | `& 3 == 0` |
| 901 | #16991 | #16992 | `& 3 == 3` |
| 908 | #19601 | #19603 | `& 3 == 1` |

Two `const short owner_action` locals put all three back: one in case 0's
second test, one in 822's `!= 530 && != 531` test. A search over five such
rewrites (`lsearch.py`, `localize.py`) found that pair.

**`mov edi, 1`.** `AvoidAirlocks` walks the footer head's predecessor edges
in list order and enter-loads, in bit order, the candidates that are live
into the head but not available at that predecessor. The first edge used to
be case 1's `else` branch, which has neither 0 nor 1, so 0 (bit 4) was loaded
before 1 (bit 7) and `MscClean` rewrote `mov edi, 1` as `lea edi, [ebx+1]`.
An explicit `break;` at the end of case 1's `then` branch creates that edge
first. That branch already has 0 available, so 1 is loaded before 0, as in
the target.

**Footer position.** Still open; see the two sections above. The target
state at code motion appears to be
`case 9 (falls into) P: jmp HEAD; HEAD`. Here the breaks from cases 0..4
target P and case 6/7A targets HEAD directly, so only 6/7A can move the head.
In our pipeline every such pad is removed before code motion.

### Footer position: constraints the original must satisfy (2026-12-03)

The phase-1 walk visits jumps in layout order and moves the first region
`FgCanMoveCode` accepts. Phase 2 cannot move the head, because its region ends
at the conditional `je L1`. Every check in `FgCanMoveCode` except the
position checks is the same for all jumps to one label. So the original state
at code motion must satisfy all of these:

- The predecessor of the head had no fall-through when the 6/7A jump was
  visited. Case 9's final `jmp HEAD` therefore already existed then.
- The jumps that ended cases 1, 3 and 4 failed the same test earlier. Either
  they targeted a different label whose predecessor falls through (a pad such
  as `P: jmp HEAD` placed between case 9 and the head), or they were not
  followed by a label.
- Case 1's `else` tail was already merged into 6/7A's
  `mov al, 0xEC; add [0x111], al; add [0x112], al`. So 6/7A and that branch
  shared one target when the merge ran.

None of these hold in our pipeline:

- Jumps to the next instruction are removed before the first flow-opt pass.
- The only late pad, the dispatch `ja` airlock, loses its constant-2
  enter-load and disappears in `MscShrinkWrap`.
- Single-successor predecessors never route through an airlock.

These controls did not move the head:

- 23 permutations of cases 4, 6/7, 8 and 9. With 6/7 last, the layout is
  `6/7A, 6/7B, head`; the casediff alignment hides this.
- Six footer rewrites.
- `_ReadWriteBarrier()` pads around the head. These break case 1's tail
  merge and the RA constants.

No `OPSCOPEEXITGOTO`/`OPEXITGOTO` (the flag-`0x08` jumps that
`FgRemoveJumpToNextInstr` keeps) occurs in this function.
`PtInlReplaceExitGotos` only emits them after noreturn calls.

Further footer controls (2026-12-03), none of which moves the head:

- `_ReadWriteBarrier()` landing blocks. A `P` (switch end, `goto` head) and a
  `Q` (barrier, then head) were tried, with 6/7A and case 1's `else` sent to
  `Q`. Case 1's tail merge survives, but the block order is built by reverse
  postorder before the first flow-opt pass, so `Q` lands right after 6/7A,
  not between `P` and the head.
- An inverted case-9 inner `if`: the compiler canonicalizes it and the bytes
  are unchanged.
- A full footer copy at the end of case 9: it is not tail-merged back
  (+126 bytes).

`FgDoLateFlowOpts` repeats `FgDoLateFlowOptsOnce` until a pass changes
nothing (at most 17 passes), so no jump to the next instruction survives to
code motion. The only flag-`0x08` jumps that `FgRemoveJumpToNextInstr` keeps
are exit and scope-exit gotos. `RdrFunction` and `PtInlReplaceExitGotos` create
them for the function exit or after noreturn calls, and
`FgAdjustJumpToExitGoto` only rewrites jumps to them. This function has none.
The reverse-postorder layout always puts the first block that reaches the head
in depth-first order (here case 9's x-update) directly before it. That
analysis assumed the moved region started at the footer label. The next
build showed that it can start at the fade instead.

## 817 closes and only the 811 retire branch remains

In action 817, case 1 and case 6/7 now set `color_fade` instead of each
subtracting 20 from both color bytes. A single fade after the sequence
switch precedes the advance call at `0x004993AB`. VC8 folds the flag into
edges. `FgCodeMotion` moves **the fade and footer head together** into
6/7's fade path; jumps to the footer alone do not select the move because
the fade falls through into it. Case 9 keeps its jump to `0x004993A9`.
`build/reimu-tail-work/817-fade-order.trace` shows the fade following case
9's jump before `FgCodeMotion`, and following 6/7's alpha subtraction after
it. Duplicating the advance call instead let `FgTryTailMerge` choose the
later copy, after case 9.

The explicit no-fade default restores `mov edi, 1` at `0x00498CEB`. The
case-1 early alpha exit and direct owner-action reads in 822 restore the
remaining commutative x87 operand orders in 817, 869, 901 and 908.

The canonical build (`build/reimu-tail-work/sol-selected.json`) still fails.
Across all 47,008 bytes after relocation replay, only `0x00497B1A..1B` differ
(`sol-selected-full-delta.txt`): action 811's parent-sequence `je` retires
through `0x004967E4`, not `0x00496C0C` in action 801. All 22 switch tables,
their padding and both index maps already have the target bytes in this
intermediate build.

`FgDoCommonTailMerge` first folds that guard into action 800's retire under
`FgTailMergeWithoutCheck`. Vetoing only that exception in a compiler trace
leaves the ordinary threshold at 12 versus the required greater than 20;
the compiler then selects the target host. The diagnostic object passes the
full payload verifier but is not a source match. Sharing a source label
with 801 moved that case's tail and caused widespread differences.

## Complete match: 801 and 811 share a retire tail

Stock VC8 SP1 now reproduces the whole root: **46,138/46,138 callable bytes
and 47,008/47,008 payload bytes**. This includes the 6,282-byte remote
chunk, both alignment gaps inside the callable region, 22 jump tables
(164 destination entries), and 209 index bytes. Only the 46,128 owned
code bytes count toward progress. The focused command above writes the
canonical report at `build/reimu-tail-work/sol-exact.json` when redirected
there.

The two target retire exits use one `retire_sequence_effect` inline helper
with a **TRANSITIONAL** `_ReadWriteBarrier()` before the decrement. With it
only on 811, the retire stays separate; using it at both sites lets
`FgDoCommonTailMerge` reject 800 and accept 801
(`build/reimu-tail-work/811-paired-ctm2.trace`). The barrier emits no machine
code. The original compiler-visible distinction between the two retire
groups remains unknown.
