# Application scene handoff and retirement

Both scene roots are canonical exact. The checked list append also matches
as the stock SDK method in the actual bootstrap link.

## Observed target

Only original Japanese TH10.5 v1.06a was used, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Raw complete CFGs close the following return-terminated callables without gaps
or outgoing branch exits:

| Entry | Instructions | Bytes | Body SHA-256 |
| --- | ---: | ---: | --- |
| `Application_commit_pending_scene @ 408080` | 40 | 148 | `f8f0ee2b0f90eff8040c8263a995b83af56da12463581a95dea52bdd3a0dce5c` |
| `Application_scene_disposal_thread_entry @ 408870` | 90 | 281 | `a104fd62f975c4a5b345d769dd7bc6bc9c2786bbd8c387e2ee405210550ac54d` |

Source-present control worker `4081E0` calls handoff at `4083C8`, with no register
receiver or explicit arguments. Bootstrap `407DA0` supplies disposal callback
`408870` to CreateThread at `407F36`, storing the handle/id at application+6C.
Exact shutdown signals event+90 before joining that thread. Those game-owned
scene/thread lifetimes establish authored ownership independently of comparison.

## Complete behavior and native container

Handoff returns immediately when pending scene+80 is null. Otherwise it enters
native scene critical section+98, saves previous scene+7C, publishes pending as
previous, clears pending and leaves the lock. An old scene receives
on_scene_exit(requested+B0), is appended to retired list+84 and causes event+90
to be signaled. The new previous scene, if present, receives
on_scene_enter(active+B4); active then becomes requested. Existing IScene
slots+14/+10 describe those ordinary thiscall hooks.

The disposal callback is ordinary Win32 stdcall with one unused pointer and
zero return/RET4. Failed CoInitialize skips all work. Success creates an
unnamed automatic-reset event at+90, then waits indefinitely while running+4C.
Each wake drains retired scenes: if front is nonnull, virtual-delete it and
write front=null, then pop_front. The source intentionally repeats native
front() accesses; allocator/virtual calls and checked-iterator failures can
require the target's reloads. The callback checks running after draining,
calls CoUninitialize, then closes the event. It adds no null-event guard, lock,
extra final drain or event-pointer clearing.

The target's list fields are proxy+84, head+88 and size+8C, followed by event+90.
Real VC8 checked `std::list<IScene*>` has the observed 12-byte header. Its native
front/pop_front operations regenerate the safe-iterator checks, scalar-deleting
virtual call, link updates and node deletion. The same source models both
producer and consumer in `src/platform/ApplicationSceneLifecycle.cpp`, with
offset/size assertions and no shared-header change. The full application class
size and original source names remain unknown.

Private insertion helper `4089C0` closes 53 bytes / 26 instructions. The caller
supplies EAX=&old_scene and a stack container pointer; the helper reads that
value, calls independently compiler-classified51-byte node allocator `4129E0`,
invokes `40C6D0`, links the node and returns RET4. The pinned list header's
push_back/_Insert/_Incsize sequence corroborates those operations. Raw 154-byte
`40C6D0` checks `3fffffff - size < 1`, builds the list length error on failure,
otherwise increments size by 1 and returns without a count argument. These
private entry shapes differ from ordinary standalone template methods.

## Call the stock checked list append directly

The real bootstrap link outlines the ordinary `retired_scenes_084.push_back`
without a wrapper or a source alignment annotation. The complete **53-byte**
`std::list<IScene *>::push_back` uses the target's eight-byte frame and
private EAX value-reference entry. The exact caller at `0x004080DF` selects
it, and the comparison replays both the node allocation and size-growth calls.
Without this link context the old wrapper was useful for finding the boundary;
removing just its alignment makes a 13-byte forwarding body and changes the
caller from 148 to 154 bytes.

Build `cross-v106a-application-scene-lifecycle --compare --json` to replay
all three functions. Both authored scene roots remain exact (148 and 281
bytes). In the same link, the 790-byte control worker and its EH regions are
unchanged after replaying the shifted scene call.
See `build/scene-current/goal-retire-{configured,worker-consumer}.json`. The
53-byte append is compiler-generated and excluded from authored totals.

## Earlier: outline list insertion while recovering the caller

`Application_commit_pending_scene` now emits the native 148 bytes instead of
189, with **30 differences** after replaying its call and data relocations.
Keep the checked `push_back` in a file-local outlined helper. The private
insertion at `0x004089C0` aligns its frame to eight bytes and matches all
53 bytes, including its `_Buynode` and `_Incsize` calls. The actual caller's
call at `0x004080DF` matches in place. An explicit `end()` followed by
`insert` preserves the caller but leaves an extra check in the helper.

The parent still saves ESI on the taken path instead of before the pending
scene branch, and restores it before the enter hook rather than at return.
Linking through the real control worker does not change those save points. Wrapping the body in a single `if (pending)` block instead of the early
`return` emits identical code (2026-12-08). The early exit already shares the
final epilogue in the target, so the difference is where VC8 places the ESI
save, not the block layout.
The 281-byte retirement callback stays exact; the control worker's 771-byte
payload, catch and EH are unchanged. See `build/scene-current/selected-formal.json`,
`selected-helper-replay.json` and `build/worker-current/scene-helper-consumer.txt`.

## Earlier canonical result and compiler-phase evidence

The initial ordinary COFF producer/consumer candidates are 186/148 and 278/281.
The consumer already has 148 consecutive central bytes identical to the target,
but its prologue/epilogue and loop alignment differ. A complete static insertion
wrapper is naturally inlined and leaves the producer unchanged; no noinline
attribute, fake external private ABI or forced alignment is retained.

A genuine `/GL` plus resolved `/LTCG` build naturally produces the consumer's
eight-byte-aligned frame, saved frame-pointer/EBP=1 lifetime and the complete
**281/281 canonical exact** body. Target and canonical linked-body SHA-256 are
identical to the table above. Five named CRT REL32 fields (four invalid-parameter
calls and operator delete) replay; all absolute data/IAT references are checked.
The named linked extent and complete CFG independently agree on 281 bytes.
The earlier producer emitted 189 bytes for the 148-byte target, inlining
the list insertion and moving the frame.

### Bounded visibility controls

Fresh resolved links of the same source, hash
`5cc6d01abe5462ae539a2f0feaa2754d21dc137f4ebe46e6e14a647d5394ab67`,
tested three independent compiler properties after the accepted checkpoint.
These are diagnostic main callable extents, not canonical acceptance results
or claims about ownership of remote EH chunks:

| Compiler control | Scene commit | Retirement callback | Native `_Incsize` |
| --- | ---: | ---: | ---: |
| Accepted `/O2 /GL /GS-` baseline | 189 | 281 | 133 |
| Baseline plus `/Os` | 167 | 255 | 136 |
| Baseline plus `/Ob1` | 189 | 281 | 133 |
| Baseline with `/GS` | 189 | 281 | 153 |
| Original target | 148 | 281 | 154 |

Every diagnostic used the same actual VC8 import libraries, original data/IAT
bindings and resolved link without `/FORCE`. The `/Os` output is densely packed and
does not outline the observed insertion helper. `/Ob1` leaves the two authored
extents unchanged. `/GS` restores a cookie-bearing `_Incsize`, but its frame, saved
ESI and string-construction call contract still differ. A near-sized helper is not a
match. None of these controls resolves the producer's private insertion boundary; no
source/profile change was retained.

Raw E8 discovery followed by instruction/CFG verification identifies shared
`40C6D0` calls from `4036E0` (three), `403B90`, `403CE0` (two), `4089C0`,
`411790`, `414CB0` and `419350`. The latter two are independently source-present
device-reset and audio-event list producers, using different pointer element
types. This supports shared pointer-list growth code, without proving whether
COMDAT folding, template ownership or another compiler phase produced it.
At the time of this audit, the additional raw E8 candidate at `40B9DC` had not
been reached by the bounded `40B000` inspection. The subsequent
[complete CDesignBase loader audit](DESIGN_BASE_NATIVE_VECTOR_2026_10_21.md)
resolves the switch and reaches all 860 instructions, including this call to
`40C6D0`. Count that caller edge as verified; generic-helper source ownership
remains open.

The insertion helper `4089C0` has one verified call, at `4080DF`. A later
trial outlined the existing `push_back` into a separate `/Ob1` CIL input. An
8-byte-aligned local list pointer used for the call was optimized away, but
left the native stack frame and reference-in-EAX/list-on-stack convention.
The entire 53-byte helper agrees after replaying `_Buynode` and `_Incsize`.
The handoff is now 148 bytes in that trial, but VC8 saves ESI after the first
branch and restores it before the second scene hook, unlike the target.
The 281-byte retirement callback still matches. See
`build/scene-retirement-work/wrapper-aligned-list-ob1.json` and the adjacent
diff. The trial is not selected; the helper's original source owner remains
unresolved.

The new [linked comparison contract](LINKED_PE_MATCHING.md) pins the compiler,
linker, header trees and real VC8 import libraries, rejects unresolved links,
and never executes the comparison image. Early `/FORCE` inspection artifacts
are diagnostic only and are not the accepted evidence. Absolute code-symbol
bindings are rejected; no fake callee bodies are used. Fresh builds with the
CI and development decoders both reproduce the same full consumer hash.

```bash
python3 scripts/audit-candidate-boundaries.py 0x00408080 0x00408870 0x004089C0 --json
python3 scripts/build.py --unit cross-v106a-application-scene-lifecycle --json
python3 scripts/compare-linked-unit.py cross-v106a-application-scene-lifecycle --address 0x00408870 --json
```

Full-unit comparison
still reports the producer mismatch. Only the consumer enters matches.csv;
the producer has an independent hash/edge/data-backed authored-origin rule.
Unrelated origin fingerprints are preserved after scope/overlap checks.

Direct Ghidra sessions independently attest executable/program SHA, image/entry, x86
Windows identity and every mapped .text byte before saving and freshly reading back
both names, complete extents, return/parameter widths, cdecl 0 versus stdcall 4 and
body hashes. Processes use 768MiB and two active processors; no failed IDA session or
factory adapter supplies analysis.

## Use the application singleton for scene creation and retirement

The scene creation callback (`0x00408840`), commit (`0x00408080`), and
retirement thread (`0x00408870`) now name the real `ApplicationState`
singleton at `0x00702820`, just as the control worker does. The creation
callback dispatches through `CSceneManager` and casts the returned scene
pointer as bootstrap does. The old scene-only data symbols are no longer
needed. All three callbacks and the commit, list append and retirement
thread in the lifecycle link remain exact. The commit's absolute fields
now replay through the real singleton symbol and its recorded addends.
See `build/worker-current/goal-application-owner/`.

## Link the real application singleton and worker callees together

The merged CSV link no longer resolves `g_application_state` to an absolute
alias. `ApplicationLifecycle.cpp` contributes the 184-byte zero-filled
object, exact 255-byte constructor, 17-byte CRT initializer and 73-byte
atexit cleanup. Bootstrap uses that input's thread-handle methods, and
initialization uses the critical-section methods already supplied by BGM.
Both sets are compiled once.

`scripts/compare-merged-application.py` replays 13 complete bodies on
`build/csv-range-merged/merged.dll`: the constructor, wait helper, three
thread entries, scene commit/list append/retirement, graphics worker, frame
presenter and three scheduler listener methods. It checks the three actual
`CreateThread` callback arguments and the nonexact control worker's direct
calls to the verified scene, thread-wait, presenter and scheduler callees.
The merged control worker is 790 bytes, with its catch 696 bytes from entry;
the native body is 771 bytes with the catch at +693. The callback and callees
match, not the control body.

The application, Design, CSV and font replays used the same image. The
previous exact CSV and donor results remain unchanged. Reports are in
`build/worker-current/goal-joined-owned-state/`, including
`strict.application.json` and `strict-range.json`.

## Scene commit exact through inherited alignment (2026-12-09)

`application_commit_pending_scene` `0x00408080` is canonical exact in
`cross-v106a-application-scene-lifecycle`, and the retirement callback
`0x00408870` stays exact. The commit's source is unchanged. The target saves
ESI before the pending-scene test, which a shrink-wrapped build moves into the
taken branch. That entry save comes from LTCG double alignment: the bootstrap
root `0x00407DA0` aligns its own frame (`and esp,-8`) and passes the control
thread `0x00408800` to `CreateThread`, the thread entry and the control loop
`0x004081E0` inherit alignment, and so does the commit they call. Stack
alignment 8 makes `MdmCanShrinkWrap` refuse the commit.

The unit now compiles `src/platform/ApplicationBootstrapLinked.cpp` (with its
`AngleLookup.cpp` context) and `src/platform/ApplicationControlContextLinked.cpp`
(thread entries plus control loop) as CIL, with the bootstrap root exported and
the bootstrap's own out-of-link callees, data and imports bound. The context
file defines `TH105_BATTLE_THREAD_RUNTIME_ELSEWHERE` so the control loop does
not compile a second copy of the thread-handle methods, which the bootstrap TU
already owns; the control loop's standalone probe is unchanged. The control loop
itself is still nonexact in this link.
