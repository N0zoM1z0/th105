# Application control worker `0x004081E0`


## Exact in its own linked unit (2026-12-15)

`application_control_worker` (`0x004081E0`) is exact, 771/771 bytes with the
typed `catch(int)` funclet and EH data, in
`exact-first-application-control-worker-linked`:

```sh
scripts/repo-python scripts/build.py --unit exact-first-application-control-worker-linked --compare --json
```

The last change publishes the FPS counts straight from the counters:

```cpp
self.control_fps_030 = self.control_count_034;
self.render_fps_03c = self.render_count_044;
self.present_fps_040 = self.present_count_048;
self.timestamp_038 = previous_time + 1000;
self.control_count_034 = 0;
self.render_count_044 = 0;
self.present_count_048 = 0;
```

The caption then reloads `control_fps_030`, so that count's web loses its push
use, sorts after the render and present counts and takes EDX, as in the
target. Writing `self.timestamp_038 += 1000` instead costs two bytes, and
interleaving each publication with its reset is also worse.

The unit compiles `ApplicationControlContextLinked.cpp` (which includes the
worker) with the bootstrap root, the scene producer and consumer, and the
audio-scheduler listeners as CIL. Without the listeners in the link, the
calls after the `try` may throw and VC8 adds `mov [ebp-4],-1` on both exits.
The worker reads the input backend through `application_control_input_base`
and the reset flag through `g_render_mode_manager_reset_flag`, and passes the
scene thread's address literal (`0x00408840`). The official merged CSV image
(`compare-csv-range-insert.py --build-merged`) gives the same 771 bytes with
zero differences. The old COFF probe unit was removed.

## Initialize readiness from the captured scene

Capture the previous scene once and initialize readiness from its low render
bit, or zero when there is no scene. In the real merge this removes the
pre-call store of one and the post-call AND against the stack field. VC8
now emits the native `AND AL,1` and then stores the result. The complete
worker shrinks from **774 to 769 bytes** against 771, with fewer byte
differences. The frame and first 118 bytes stay exact. Both waits and the
shared `SetEvent` remain; the 139-byte EH graph and rebased 78-byte catch
and continuation still match. The catch is now two bytes early.

A scalar readiness byte restores BL but loses the native startup clear
and emits 767 bytes. Carrying the byte through the two wait latches also
changes the frame. Grouping the three FPS samples or using them directly
for the caption is neutral; evaluating caption enable before publishing
the samples grows the body to 799 bytes. Keep the scene snapshot and work
on the two back edges without separating the notification call. Evidence:
`build/control-cont13/{selected-coverage.json,worker-layout-trials.log,scene-result-trials.log}`.

Declaring the caption array separately from the worker record lets a scalar
readiness byte keep BL and all four native stack homes (owner, FP word,
listener and caption). The control emits 767 bytes, replays 13 relative and
29 absolute fields, and retains both waits, one `SetEvent`, 139 EH bytes and
the 78-byte rebased suffix. It still clears EBX too late, omits the two latch
clears and loads the notification handle once instead of separately on the
pending and failure paths. Resetting the byte at both waits preserves the
frame but does not recover that schedule. Keep the current worker and use
the separate array to study the scalar lifetime without altering the frame.
A read-only C2 trace shows both forms share the FP-setup and EH-state zero
before `Color`. By `Color` exit the scalar uses immediate zeros for startup
and has moved the EBX zero to the first timer block. The divergence is not a
late instruction-scheduling change. See `build/control-cont13/notify-trace/`
and `build/goal-21/worker/scalar-caption-as-real-array-object.coverage.json`.

The native caption path reloads `control_fps_030` after publication while
keeping the other two samples in registers. Copying that field into the
caption argument still lets VC8 forward the stored value. A volatile read
forces the reload but changes scheduling and moves the catch one byte late.
In the scalar control, staging that read with the two other caption values
also restores the native FPS publication registers. It still reloads control
FPS into EDX instead of ECX and emits 770 bytes. The catch starts one byte
early; all 13 relative and 29 absolute fields, 139 EH bytes, and the rebased
78-byte suffix replay. Keep the selected source. See
`build/control-cont13/caption-argument-owner/scalar-record-after-publication.coverage.json`.

The native notification path has two handle loads entering one `SetEvent`.
The scalar control has only one load before `Color`. Marking the alternatives
volatile still emits one load. Spelling two calls retains two loads but
also emits two notifications and three waits. An explicit
nonthrowing import declaration does not merge those sites. See
`build/goal-21/worker/notify-volatile-edge.log` and
`build/control-cont13/notify-trace/{scalar,split}.ir.log`. Reading one
handle through the saved application owner keeps two loads, one `SetEvent`
and two waits, but adds a receiver reload and grows the complete worker to
780 bytes. All 139 EH bytes and the rebased 78-byte suffix still match.
A representation copy from the same owner leaves one load. See
`build/final-review/worker-event-publication-owner.log` and
`build/control-cont13/event-publication-owner/handle-join-state-owner-for-failure.coverage.json`.

Returning the three actual frame outcomes from an inline pacing helper
keeps both waits and one notification, but lengthens the scalar control
from 770 to 788 bytes. Returning the sampled handle through an output
reference brings it back to 770 bytes; VC8 still merges the two handle
loads, and the cleanup registers change. Keep the two native wait paths
in the root. See `build/goal-100/worker-render-disposition.log`.

Inline FPS publication (returning either the two graphics samples or all
three counters) and scoped ownership of the D3D critical section both
reproduce the scalar caption body byte for byte. Neither changes the
notification join. In the fresh selected and scalar links, all 13
application peers, 13 worker calls, 29 absolute fields, and 139 worker EH
bytes replay. The catch remains two bytes early in the selected link and
one byte early in the scalar one. See `build/goal-100/worker-fps-window-owner.log`
and `build/goal-100/worker-locked-render/{selected,scalar}-coverage.json`.

The matching Alice and Udonge action entries also re-materialize EBX=0
after calls on multiple edges, but those edges join repeated zero stores
in shared switch tails, not a loop condition. In the worker both waits
instead jump back to `0x00408256`, where `running_04c` is compared to an
immediate zero. See `build/goal-100/scan-control-loop-zero.log`.

## Nested frame pacing leaves only the FPS publication (2026-12-15)

With the ordinary locals, writing frame pacing as nested `if` statements
instead of `goto` labels brings the real merge to 766 bytes against 771 with
16 shape edits:

```cpp
if (!self.options_08.graphics_flag_25) {
    if (!g_render_mode_manager.reset_flag_2a) {
        // clear the reset flag, render scene/manager/fade into ready
        if (ready) {
            // set the reset flag
            if (present_d3d_frame())
                ++self.render_count_044;
            else
                SetEvent(self.event_060);
        }
    } else {
        SetEvent(self.event_060);
    }
}
wait_audio_scheduler_listener_event(listener);
```

VC8 now duplicates the wait tail itself: both waits, the two separate handle
loads joining one `SetEvent`, and the `xor ebx,ebx` restores after the waits
all match, and the zero register starts before `_controlfp_s`. Keeping a
`continue` after the successful present instead gives 794 bytes, and testing
the reset flag first is worse (790). The only difference left is the FPS
publication: the target loads the control, render and present counts into
EDX, EAX and ECX and reloads `control_fps_030` for the caption, while the
build uses EAX, ECX and EDX and pushes all three from registers. Taking any
caption argument from the local counts instead of the published fields is
neutral.

## Separate locals replace the worker record (2026-12-15)

The worker now declares `ready`, `owner`, `fp_state`, `listener` and `title`
as ordinary locals instead of one `WorkerState` record. In the real merge it
emits 767 bytes against 771 with 36 shape edits (from 769 and 55): the
readiness byte lives in BL, and the owner, FP word, listener and caption keep
their native homes (`ebp-0x124`, `-0x120`, `-0x11C`, `-0x118`). The order of
the declarations, and declaring `ready` at the loop top instead, change
nothing. What remains: the zero register starts inside the loop instead of
before `_controlfp_s` (the two zero arguments and the EH state are
immediates), the FPS caption pushes the published samples from registers
instead of reloading `control_fps_030`, and the tail has one handle load and
no `xor ebx,ebx` after the waits. The scene-lifecycle unit that compiles the
same source stays exact.

## The native EBX is a split zero web (2026-12-15)

A `Color` trace of the selected merged link (`local_alloc_probe`-style probe
run through the worker's own link command) shows one global zero-constant web
`ffffffd9/1f/c` (31 references) in EBX for the whole function; the readiness
byte lives in the stack record, so every zero compare uses `bl`. In the target
EBX holds that zero at entry (both `_controlfp_s` zero arguments and the EH
state) and through the loop, but BL carries readiness in the render block and
`xor ebx,ebx` restores the zero on both wait back edges. That is the shape of
a split global register: c2 has `InsertSplitPoints`/`ColMakeSplitPoint`
(`0x10b13460`, `0x10b185d0`) and value-aware interference (`ItfCSE*`,
`0x10b84830..`), which lets two webs with equal values share a register.

A scalar `ready` declared at the loop top or before `try` takes BL and matches
the render block, but the zero web then starts inside the loop at its first
use (767 bytes; `bool` 770, `int` 758). Explicit `ready = 0` after either wait
is a dead store and changes nothing. The record homes also shift by four
unless the caption array is declared separately, as noted below. Find what
makes c2 split the zero web around the readiness byte instead of starting a
new one.

## Earlier reduction from 790 to 774 bytes: listener removal

Annotating the real removal definition eliminated both `mov [ebp-4], -1`
stores and the jump between the normal and catch continuations. Annotating
only the worker's declaration was ineffective with the listener definition
visible to LTCG. Removal closes a Win32 event and erases an existing node
of plain handles; there is no C++ throw path in the native removal chain.

All three listener entries, 13 merged peers and 45 CSV range regions
remained exact. The worker still had both waits and one `SetEvent`, but
its catch began at `+0x2B8` instead of `+0x2B5`.
See `build/control-live/{listeners-selected,merged-selected-application,merged-selected-range}.json`.

## Caption width and the aligned startup

The 256-byte caption array first matched the initial **118 bytes** in
the real merged link, up to the running flag check at `0x00408256`. It
recovers the `0x11C` frame, the native owner, FP word and listener homes,
and both immediate `_controlfp_s` cleanups without losing the initial
EBX clear. The complete 774-byte comparison replays 13 calls, 29 absolute
operands and 139 EH bytes. The 78-byte catch and continuation match when
compared at their native address; the compiled catch is still three bytes
late. The three scene callable bodies and all merged peers still match.
See `build/control-live/short-selected-{coverage,application,range}.json`.
The target does not pass a caption capacity, so 256 is a reproducing choice,
not a recovered declaration.

In the same merged link, carrying a zero byte from FP setup through the
counter resets and both wait continuations still produces the 767-byte
scalar form. It does not restore the early EBX clear. Keeping that byte in
the captured state instead grows the code to 818 bytes and adds a wait
site. The original 774-byte body still replays all 139 EH bytes. See
`build/control-live/{steady-mask.log,round3-record-control-coverage.json}`.

Reusing the FP output word for readiness reaches the same reservation but
puts the state four bytes too low. The shorter caption leaves the state at its native homes. The worker still
tests running against BL instead of an immediate zero, and does not clear
EBX on the back edges. Before the real removal definition carried the
no-throw contract, this control also emitted extra EH-state stores. See
`build/worker-current/{owner-layout,leading-snapshot,short-caption}-continue6.log`.

In the merged link with the real application singleton and scheduler,
the 256-byte caption and scalar readiness produce a 783-byte body with
the native `0x11C` frame and one `SetEvent`. Converging both paths before
the listener wait shortens it to 776 bytes, but loses the target's second
wait site and moves the catch farther from its native position. A
nonthrowing declaration alone did not remove the two EH-state stores
when the link contained the real scheduler callee. The definition now
supplies the contract; keep both waits while working on the notification
argument paths. See
`build/worker-current/goal-owned-worker-{shapes,suffix}.log`.

## A local notifier reference restores the running test in a control

In the scalar-readiness, 256-byte-caption control, split notification into
pending and presentation-failure paths. Borrow the actual `SetEvent` function
locally on the failure path. VC8 then clears EBX after listener creation and
uses the native immediate-zero test for `running_04c`. The first **122 bytes**
match through that compare with all five relocations replayed. The immediate
presentation path also clears EBX after its wait, but the other path clears
it before waiting. The two `SetEvent` calls do not merge, and the complete
body remains 783 bytes. Keep the configured worker unchanged.

An explicit read of the published control FPS restores the three counter
registers in a separate control, but it still pushes the caption arguments
in different register roles. Taking the event handle by volatile read does
not merge the two notification paths. See `build/worker-current/goal-notify-startup-proof.json`,
`goal-notify.log` and `goal-{fps,event}.log` in that directory.

## The catch table can match while the continuation moves

In a separate VC8 link with the real control callback and scene, scheduler,
input and presentation providers, the callback still compares exact and the
catch begins at its native offset `+0x2B5`. The linker names the catch `$4`
rather than `$0`; the catch descriptor points to that actual entry. The
99 bytes of EH records, including the `int` type descriptor, and the 40-byte
GS handler all match after relocation. Nevertheless, the catch and normal
exit each store `-1` to the EH state. The continuation starts seven bytes
late and the complete body is 787 rather than 771 bytes. These are code
differences, not different EH table states.

The strict comparison now finds the adjacent `$4` catch without a script
substitution. A fresh link still fails at the native-size check; the callback
replays exact. The accepted graphics worker's `$0` handler, catch and tables
also replay. See `build/worker-current/goal-catch-{control-build.log,control-caller.json,graphics-formal.json}`.
Opening the bootstrap link's `try` only after the first running check makes
the 256-byte-caption body longer; a catch inside each iteration moves the
startup away from the native running test (`try-scope-27.log`).

In the short-caption link, a nonthrowing declaration for listener removal
eliminates both state stores and yields 774 bytes. A scalar render result
reduces that to 767 and recovers the native BL mask, but delays the EBX
clear until after the first timer call. Keeping readiness live across both
waits instead grows the frame to `0x124`. Separating the two graphics
notifications increases the body to 797 bytes, while a shared event local
is byte-neutral. Keep the configured worker unchanged. See
`build/worker-current/cont48-{frame-pacing,ready-lifetime,scalar-ready-diff}.log`.

## The real bootstrap link keeps the startup cleanups separate (2026-12-10)

The existing `cross-v106a-application-scene-lifecycle` link gives the worker
both inherited and outgoing stack alignment through the actual control
callback and scene commit. Both `_controlfp_s` calls occur at the native
worker offsets (`+0x52`, `+0x6B`), each followed by `ADD ESP,0xC`. The
771-byte comparison described below lacks this context but has the better
frame and catch. Neither body should replace it yet: the bootstrap link
emits 790 bytes, reserves `0x124` instead of `0x11C`, and emits extra
EH-state resets in the catch and on normal exit from the try.

A scalar readiness flag recovers the `0x11C` reservation in that link, but
moves the owner, FP word, listener and caption four bytes below their
native homes and loses the startup EBX clear. Moving the real listener
creation, removal and wait implementations into the bootstrap link does
not remove the EH-state stores. The read-only frame trace shows 8-byte
alignment in both readiness variants with no late rounding at `0x10C5477D`.
Look at stack allocation and the zero's lifetime rather than the late
frame pad. Evidence: `build/worker-current/scene-{frames,groups,frame-trace}-dec10.log`
and `scene-listeners-build.json` in that directory. Scene commit and creation
still match in `scene-baseline-dec10.json`.

## Use the actual application and thread owners

The worker uses `ApplicationState`, `CSceneManager` and `CFade` directly.
The real `BattleThreadHandle::start` inlines the native wait/CreateThread
sequence; `wait_for_exit` remains a separate call. The linked worker still
emits the same 771 bytes with 577 differences, and its catch, continuation,
GS handler and EH records are unchanged. The COFF probe still emits 787
bytes, with the first difference at `0x00408237`. The actual linked control
callback is exact at 28/28 with its call to the worker. The three standalone
callbacks and six thread-handle unit comparisons also replay exact. See
`build/application-control-work/sol-worker-selected-real-owner-link.txt`.

Keyboard and mouse polling now use the existing `DirectInputDevice8View`
instead of a worker-local COM declaration. `Acquire` and `GetDeviceState`
remain at vtable offsets `0x1C` and `0x24`. The worker captures each device
for the guarded read and reloads its global on failure before reacquiring it.
The complete linked worker remains byte-identical to the previous candidate,
including the catch and continuation. The linked control callback still
matches all 28 bytes, and the shared mouse-bootstrap unit still matches its
22-byte error reporter. See `sol-worker-input-owner-*` under
`build/application-control-work/`.

Separate wrappers for the two FP calls are byte-neutral, even when compiled
as `__cdecl` or `__stdcall` functions in another CIL input and inlined by the
linker. Reading the running flag through a volatile view does not recover the
native immediate-zero test. Reloading only control FPS in the title arguments
leaves the compiler forwarding the published value. See `sol-worker-real-owner.txt`
and `sol-worker-controlfp-boundaries.txt` in the same build directory.
Separating either call's output word into a new local instead shrinks the
linked worker to 740 bytes and loses the native frame. Another name for the
same output pointer leaves the merge unchanged (`sol-worker-fp-lifetimes.txt`).

Capturing the record's timestamp into a scalar before `timeGetTime` removes
the post-call reload and shortens the clock control from 779 to 773 bytes.
It still moves the catch two bytes late and has 674 differences. Binding the
event separately on both notification paths still merges the argument setup.
Keep the selected readiness field. See `sol-worker-clock-and-notify.txt`.

## The two startup cleanups merge in late stack optimization

The selected 771-byte link was reproduced from the current worker and its
real callback. In VC8 SP1's `LoFinalStackOpt`, the second `_controlfp_s` call
sees 12 pending argument bytes from the first call and adds its own 12.
The worker lacks the `0x100000` outgoing-alignment flag that prevents this
merge in the [font parser's same-input control](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#final-stack-optimization-explains-the-deferred-allocation-cleanup).
The read-only trace in `build/worker-current/fp-gates.txt` identifies the
pass responsible; it does not establish the target's flag setting.

Changing the loop's entry spelling is byte-neutral. Moving the render mask
from the record to a scalar after the manager call restores a register
accumulator but moves the catch to `0x004084A5` instead of `0x00408495`.
The selected worker remains at 577 differences with the native catch and
EH. See `build/worker-current/{flow,mask}.txt`.

## Separate the render mask from the frame reservation

Putting the caption-window snapshot in `WorkerState` instead of the
readiness byte leaves readiness in BL and reproduces all 50 render-mask
bytes from the scene lookup through the last fade mask. That span is twelve
bytes late. The whole candidate is 773 bytes: it has the native `0x11C`
frame and immediate running-flag test, but still merges the FP stack cleanups,
puts a jump over alignment before the loop, and clears EBX near the timer
instead of on both back edges.

Using the same record field for a device or notification handle has the same
773-byte extent. Carrying the live readiness mask around the loop instead
brings back the biased EBP frame. Keep the current 771-byte candidate and
its EH layout. See `pi-worker-state-live-field.txt` and
`pi-worker-carried-readiness.txt` under `build/application-control-work/`.

## Match the linked frame and unwind paths

Putting the live render-readiness byte at the start of `WorkerState`
recovers the `0x11C` frame without moving the owner, FP word, listener or
buffer. The linked candidate keeps the flag at `EBP-0x128`; the native loop
keeps it in BL. The real-provider link emits **771 bytes**. Differences fall
from 668 to 577, and the first 87 bytes match. The catch and continuation match
all 78 bytes at
`0x00408495`, with no rebasing. So do the complete GS handler, FuncInfo,
unwind map, try record, catch descriptor and int type descriptor.

COFF emits 787 bytes with 659 differences; it also matches through the first
`_controlfp_s` call. The first mismatch in both builds is at `0x00408237`,
where the compiler merges that call's cleanup with the second call's cleanup.
The linked loop already clears EBX before the first call, but still compares
the running flag with BL instead of an immediate zero. Keep the exact frame and
EH while recovering the normal loop. The three thread entries still match.
See `sol-next-worker-{formal.json,selected-link.txt,selected-eh.txt,entries.json}`
under `build/application-control-work/`.

An alternative frame puts the live previous timestamp in `WorkerState` and
keeps readiness as a scalar. It also reserves `0x11C` and restores the native
BL computation through the fade call. It still combines the FP cleanups and
zeros EBX after the loop test instead of on both back-edges. The catch is eight
bytes late in the 779-byte link. In the selected frame, making the scene test
assign the masked render result directly still spills readiness to the stack
and moves the catch five bytes early. See `sol-next-worker-clock-link.txt`
and `sol-next-worker-ready-link.txt` in the same directory.

Moving the readiness reset to a `for` latch shortens the field-based worker
by seven bytes. Carrying scalar readiness through that latch with the clock
in the record instead brings back the biased EBP frame. Neither preserves
the catch location. Binding the two listener arguments separately and passing
the caption arguments through an inline formatter leave the 771-byte payload
unchanged. See `sol-worker-fps-and-pacing.txt` in the same directory.

Using the current tick or the sampled render count as the record's extra
member gives 773 bytes and moves the catch two bytes past its native
entry. An explicit top-of-loop break or a comma expression joining the
FP calls reproduces the selected 771-byte payload, including the merged
cleanup. Keeping the zero readiness flag live across the listener waits
instead collapses the clock control to an EBP-biased frame. In the selected
frame, combining the fade result only at the final test preserves the size
and catch location but adds five differences. Keep the current loop. See
`sol-turn22-worker-link.txt`, `sol-turn35-worker-reset-linked.txt` and
`sol-turn35-worker-linked.txt` in the same directory.

## Match the listener-removal caller

`remove_audio_scheduler_listener_event` (`0x00419400`), called by the worker
at `0x004084C2`, now matches **193/193 bytes** with seven relative calls and
ten absolute references. The call at `0x004194A6` passes the list, hidden
iterator result and by-value iterator on the stack. An ordinary `__stdcall`
member on the typed listener-list subobject reproduces that edge in a COFF
provider and leaves EBX free for the saved `CloseHandle` result. The
object layout is unchanged. `0x00414DE0` now matches all **96 bytes**.
Bind the receiver's sentinel by reference before the SDK's checked
postincrement. This distinguishes the receiver from the iterator's own
container and puts them in EBX and EDI respectively. Capturing the sentinel
by value hoists the read and produces 102 bytes; leaving it as a direct
member access gives the right extent but swaps the two receiver registers.
The original inlined SDK wrapper emits 90 bytes.

```sh
scripts/repo-python scripts/build.py --unit vc8-listener-list-erase --compare --json
scripts/repo-python scripts/build.py --unit gpt-web-audio-scheduler-listeners --compare --json
```

Audio listener creation, removal and wait retain their exact bodies. D3D
reset-listener removal also calls the same native helper at `0x00414DC3`;
its separate caller is still nonexact. Reports are in `build/worker-list/`.

The separate assignments to the current and end iterators still matter:
aggregate initialization lets VC8 eliminate checks the native loop retains.
When both native callers are linked with the actual SDK instantiations,
identical COMDAT folding can share their body, but LTCG still passes the
list in EBX and emits `RET 12` instead of the native `RET 16`.

Creation (169 bytes), wait (184), scheduler construction/teardown/thread
(249/241/591), and BGM service initialization (133) remain exact. See
`sol-listener-selected-gpt-web-audio-scheduler-listeners.json` and
`sol-listener-shared-provider.txt` under `build/application-control-work/`.

## Earlier: keep the catch receiver with the worker state

Putting the application owner, floating-control word, listener and title
buffer in one live record restores the ordinary EBP frame and the four native
homes at `EBP-0x124`, `-0x120`, `-0x11C` and `-0x118`. The normal loop still
uses the singleton directly; the catch reloads the saved owner. The first
mismatch is now the frame reservation at `0x004081F3`: `0x118` instead of
`0x11C`. The full replay improves from 717 to **680 differences**; the emitted
body grows from 761 to 783 bytes against 771 native. One of 40 GS-handler
bytes and the displaced catch entry still differ. The first two cdecl stack
cleanups still merge, and both paths out of the try/catch add a state reset
absent in the target. All three thread callbacks still match. See
`build/application-control-work/sol415-*`.

Using a true member or a typed pointer/reference in the separate real CIL
context lets VC8 specialize away the callback's receiver argument, but leaves
the worker's biased frame unchanged. Reading the whole loop through the record
instead of just saving the catch receiver reloads the pointer after calls and
is worse. See `sol411-worker-receiver.txt` and `sol412-worker-scope.txt`.

## Earlier: real linked providers recover the catch and continuation

Linking the current worker record with the actual scene, scheduler and
callback providers removes both COFF-only EH state resets. This build emits
767 bytes versus 771 native. With the catch span rebased for diagnosis, all
78 bytes of the catch and continuation match, including FP cleanup, listener
removal and the GS check. The catch is still four bytes early in the full
body, so its descriptor differs at `0x006E4C0C`. FuncInfo, unwind map, try
record and the int type descriptor match after relocation; the GS handler
still reads the cookie four bytes too high.

The full linked comparison keeps a seven-byte ESP self-LEA skipped by the
initial loop-entry jump and has 668 differences. The extra jump/alignment,
merged FP stack cleanup and missing EBX zero before the loop remain. An
explicit loop exit changes COFF but reproduces all 767 linked bytes. Moving
the rendering flag to tick or worker scope loses the plain EBP frame;
wrapping the two FP calls in inline members is byte-neutral in COFF. Keep
the selected worker and investigate the normal loop in the real linked
context rather than trying to remove COFF-only state resets in source.
`build/application-control-work/sol497-worker-catch-relocated.txt` records
the focused EH replay; see also `sol497-worker-current-provider-link.txt`
and `sol496-tick-readiness.txt` in the same directory.

Moving just the second `_controlfp_s` into the try block moves the EH state
store but still merges the stack cleanups. Grouping the FPS counts and next
clock value in a snapshot likewise leaves the 767-byte link and 668-difference
count unchanged. Separate graphics notifications grow the link to 790 bytes
and emit a third listener wait rather than the target's two. None of these
controls is selected. Native code clears EBX before the first FP call and on
both back-edges to the running test at `0x00408256`. The linked candidate
instead clears it after the timestamp subtraction on each trip. Compare that
zero lifetime before revisiting the catch.
See `build/application-control-work/sol520-startup.txt`.

## Earlier: frame pacing and FPS snapshots

The pending-presentation branch and failed immediate presentation now share
one graphics notification. Keep the separate wait after successful immediate
presentation: VC8 emits the two native pacing calls, down from three. Capturing
the three FPS counts before publishing them follows the native read order.

That COFF body was **761 bytes versus 771 native**, with 717 differences
instead of 757. The first difference is still the biased EBP frame at
`0x004081E1`. Full replay includes the local catch and its continuation. The
FuncInfo, unwind map, try descriptor and `.H` record match; the 40-byte GS
handler and catch entry address still differ. See
`build/application-control-work/sol287-selected.json` and
`sol287-selected-eh.json`. All three application thread entries remain exact.

A linked control with the actual scheduler, scene, input and presentation
providers and the two real control/creation callbacks leaves the biased frame.
Forcing an ordinary EBP frame in that control gives a 767-byte body but adds
unreachable loop alignment; it is not selected. See `sol286-real-worker-context.txt`
for those results. The native first two `_controlfp_s` calls still clean up
separately, unlike either current build.

## Observed target and complete boundary

Only original Japanese TH10.5 v1.06a was used, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Exact native callback `408800` calls this no-argument worker at `40880C`.
`Application_control_worker @ 4081E0` establishes singleton `702820` itself.
Its complete physical callable ends at RET `4084E2`, before INT3 padding.
Whole-body SHA-256:
`2605408e36e40aead462ff799627921a8943b3c1f68bfd59dbcc35e695e35010`.

Normal CFG closure reaches 755 bytes / 240 instructions. The remaining 16 bytes
at `[408495,4084A5)` are an int-catch funclet, selected through GS/EH handler
`6BE3E0`, FuncInfo `6E4C24`, try block `6E4C10` and catch descriptor `6E4C00`.
The descriptor names int type `6FA40C` / `.H`, with no named catch object.
Two unwind states have null actions. The catch clears running+4C and returns
continuation `4084A5`, which resets floating control and removes the listener.
Together these close **771 bytes / 244 instructions**. Ghidra's first
decompilation omits the catch and remains a private hypothesis.

The combined 88-byte EH tables `[6E4BF0,6E4C48)` have SHA-256
`4ca138700af3cb1d0d3302c639bc8fb62c3cb851dcd73861b749ee8fba4c358b`.
The complete 40-byte GS/EH handler has SHA-256
`b0db13c05a84f6f69d6081b83c14fa697d280eef529a6c81d6754ae051e0f4c0`.
It checks two frame cookies and tail-enters CxxFrameHandler3 `6899E7`.

## Behavior and source selection

The worker obtains an audio-scheduler listener event, queries floating control,
then selects upward rounding. The actual calls are:

```cpp
_controlfp_s(&fp_state, 0, 0);
_controlfp_s(&fp_state, _RC_UP, _MCW_RC); // 0x200, 0x300
// control loop and catch(int)
_controlfp_s(&fp_state, _CW_DEFAULT, 0xffffffffu); // 0x9001f
```

The pinned VC8 float.h and raw three-argument CRT wrapper independently support
the signature and constants. `200/300` controls rounding; VC8 precision control
uses `20000/30000`. Exit selects the default word rather than restoring the
initially queried value. This is a current-thread runtime policy, not evidence
for a global compiler flag or every thread's environment.

While running+4C, the worker publishes three per-second counters and advances
timestamp+38 by 1000 when unsigned elapsed time reaches 1000. Option byte+2E
enables a title update using the exact `%s    Game:%dFPS    Draw:%d+%dFPS`
format and empty prefix. The three live counters are cleared in the observed
+34/+44/+48 order.

The input option gates exact gamepad polling `40D6D0`, keyboard GetDeviceState
for 256 bytes, and mouse GetDeviceState for 20 bytes. A keyboard failure reacquires
the device and clears its state; a mouse failure only reacquires. Narrow COM
views preserve Acquire+1C and GetDeviceState+24, including global reloads.
Existing native input layout is reused without changing its header.

The manager updates every tick. When requested state+B0 equals active state+B4,
fade and the previous scene update; scene result -1 clears running but still
reaches frame pacing. A changed scene state joins the creation-thread owner+64
and starts native callback `408840`. Otherwise, an absent or ready fade permits
pending-scene commit `408080`. That helper independently uses singleton globals;
no private register receiver is fabricated for the source declaration.

With sync option+2D false, pending presentation byte `6FA246` selects either
signaling graphics event+60 or rendering a new request. The latter explicitly
clears the byte under backend locking, combines scene/manager/fade render
results with bitwise AND, then publishes a successful request under the same
lock. Successful immediate `401060` presentation increments render count+44
and follows the fast listener-wait/continue path. Failed presentation signals
the graphics event. Every completed iteration reaches scheduler pacing.
Normal and caught-int exits reset floating control and remove the listener.
Listener creation, wait and removal each have an exact comparison. The
shared erase helper reached by removal still differs.

`src/platform/ApplicationControlWorker.cpp` contains the entire ordinary C++
loop, real API outputs, typed callbacks, manual lock ownership and int catch.
The accessed application prefix has compile-time offset checks. Existing
shared headers, flags and relocation permissions are unchanged. A dedicated
input alias allows only the keyboard/mouse pointer and keyboard-buffer addends;
other new mappings attest the singleton, title literals, mouse output,
creation callback, full GS/EH handler and SetWindowTextA IAT slot.

## Earlier: focused result before the exact unit

The boundary audit shows the EH-only interval. A plain COFF compile emitted
782 bytes against 771 and first differed at the `0x118` frame reservation,
so the COFF probe unit was dropped once the linked unit matched.

```sh
scripts/repo-python scripts/audit-candidate-boundaries.py 0x004081E0 --json
```

The merged comparison of that source emitted 769 bytes with the native
`0x11C` frame and no extra EH-state resets, but still differed in its body
and catch placement.
Compare a prepared merged image by attesting its singleton and donors first:

```sh
scripts/repo-python scripts/compare-merged-application.py IMAGE > build/application-witness.json
scripts/repo-python build/control-live/worker-coverage.py IMAGE build/application-witness.json
```

The private worker diagnostic can grade a displaced catch; it is not an
acceptance unit.

An independent authored-origin rule checks the exact callback edge, exact
input/thread-wait/presentation calls, existing scheduler source, complete body, FP
constants, key input/title/callback operands and the entire EH table shape. Only
this origin row changes after checking unchanged older rules for overlap; unrelated
library fingerprints are preserved without a full regeneration. Direct Ghidra
save/readback sessions attest executable/program SHA, image/entry, x86 Windows
identity, every mapped .text byte and EH/type data hashes before verifying
the 771-byte cdecl/void no-argument contract, purge 0 and catch label. Each process
uses 768MiB and two active processors. The mismatched IDA session is excluded from
analysis.
