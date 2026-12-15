# Application bootstrap and its private helper island

## Recover the native audio options value member — exact root

The four-byte audio option at startup-options offset +0x10 is itself the
by-value `BootstrapAudioOptions` record accepted by the private DirectSound
initializer. The startup constructor initializes its actual value member.
Passing this record directly from the copied startup options removes the
intermediate aggregate construction in the bootstrap root. The original
direct HWND/HINSTANCE call can also be restored.

The pinned VC8 SP1 linked build now matches **all 472 bytes** of
`0x00407DA0`, including both DirectInput argument registers, both callback
dispatches, all 13 relative references and 12 absolute references. The
read-only local register-allocation trace established that the prior
DirectInput snapshot changed the temporary allocation sequence; the
actual audio record source shape resolves that coupling without artificial
locals or forced registers.

The exact root, all four linked helpers and every previously exact
comparison in the 14 affected units were replayed; the already nonexact
control worker remains pending. See
`build/gpt-web-bootstrap-alloc/formal-bootstrap.json` and the other unit
reports in that directory.

## Isolate the input-window snapshot

The selected root now snapshots only the DirectInput window handle before
the call. The original direct graphics-thread member calls can remain
unchanged. This is sufficient to recover both native scene-manager/fade
virtual calls (EDX table, EAX target) and preserve timestamp publication.
The complete 472-byte root has **two differences**: at `0x00407E83` and
`0x00407E85`, the window uses EAX instead of EDX. The instance uses native
ECX. All 13 relative and 12 absolute fields replay.

The earlier graphics-thread reference by itself moved the six virtual-call
differences to four DirectInput argument differences. Adding the window
snapshot reduced those to two; removing the reference again gives identical
canonical root bytes. Reusing the original window local, returning it
through an inline getter, or capturing it in an inline input owner has
the same residual. Capturing both handles can reintroduce the virtual-call
differences. Prefer the minimal branch-local snapshot.

Read-only VC8 SP1 C2 traces distinguish global allocation from lowering.
Without a snapshot, both input arguments are still virtual registers at
color exit; lowering selects ECX/EDX with the original graphics member
calls, or EAX/ECX with the graphics-thread reference. With the snapshot,
the window has already acquired the EAX color before lowering, and the
instance receives ECX during lowering. Scheduling then puts the instance
load first. Thus the remaining issue is the window register assignment,
not the argument evaluation order or call convention. See
`build/gpt-web-bootstrap/{original,graphics-ref,checkpoint}-input-trace.log`
and `reuse_trials.log`.

Adding the real DirectInput/keyboard/mouse translation unit or the real
render-mode initializer to the LTCG link, while preserving the original
out-of-line calls, yields the same canonical root SHA-256
`45d356bc7723b452053c41e32c496e4ddc2c9495592dbdaa27d4e26c66111e70`.
Those trials are not selected units; they rule out merely exposing these
callee bodies as a way to eliminate the residual.

The formal minimal-source comparisons retain exact graphics (547), audio
(583), IME (111), gamepad (176), COFF window path (137), three scene
lifecycle entries (148, 53, 281), and two mouse-bootstrap entries (282,
22). See `build/gpt-web-bootstrap/*.minimal.json`. The root stays
implemented, not exact.

## Type the DirectInput handle boundary

The caller's window and instance are HWND and HINSTANCE respectively:
the callee at `0x0040D360` stores the first in the HWND global, and passes
the second to IDirectInput8::Initialize (slot +0x1C). The selected C++
declaration, implementation, COM view and all four caller bindings now
preserve these distinct handle types. The callee remains exact (138/138).
The bootstrap still differs at the same two bytes; typing the handles
in the startup-options and application records also leaves that residual.
The direct-expression form instead recovers the input call and loses
the two native virtual dispatch encodings (six differences).

The focused rebuilds preserve 44 accepted comparisons across the
bootstrap, system utilities, scene lifecycle, mouse initialization,
file list, profile writer, effect resources and connect-main state.
The application control worker then still differed at `0x004081F3`
(stack frame size); it is now exact in its own linked unit. Reports are under
`build/gpt-web-bootstrap-focus/*.typed.json`.

Further source trials of grouped handle values, startup-option references,
base-interface callbacks, and positive or split initialization guards
either retain the two/six-byte patterns or grow the body. Rebuilding
with the actual system-utilities or render-mode implementation retains
the same virtual dispatch residual in the direct-expression form.
The remaining root problem is the coupled allocation of the input-window
register and the later virtual-call registers, not the handle ABI.

## Preserve the Win32 handle types in shared bootstrap storage

The path initializer publishes its HWND and HINSTANCE arguments at
`0x00702A1C` and `0x00702A20`. The HWND is consumed by
`ImmGetContext` and `GetWindowRect` in the IME initializer. Use these
distinct pointer types in the globals, IME import declarations and matching
relocation symbols, without changing either address or allowed addends.
The root remains 470/472 with the same two input-window register differences.
All ten previously exact comparisons in the four affected units remain
exact; see `build/gpt-web-bootstrap-cont/typed-globals-bootstrap.json`
and `*.typed-globals.json` in that directory. Typing the scene-factory
virtual return as `IScene *` in a separate diagnostic compile also leaves
the two/six-byte patterns unchanged; it is not a selected source change.

## Type the private bootstrap window arguments

The private path, graphics and audio helpers now take the observed Win32
handle types throughout their public-to-private calls. The path publishes
the instance and window, graphics passes HWND to window queries and device
creation, and audio passes HWND to SetCooperativeLevel. The native private
argument allocation is unchanged; update the decorated comparison symbols
rather than replacing the private conventions with source register facades.

Focused COFF and linked comparisons retain all ten accepted entries:
the path (137 bytes), graphics (547), audio (583), IME (111), gamepad (176),
three scene lifecycle bodies (148, 53, 281), and the mouse initializer and
its reporter (282, 22). The root remains 472 bytes with the same two
input-window register differences. The reports are
`build/gpt-web-bootstrap-cont/*.handles.json`.

The read-only C2 callback traces also show that the two virtual targets
are still virtual registers at color exit in both the direct-expression
and window-snapshot forms. Lowering selects EDX for the direct form but
EAX for the snapshot form; the native create-scene dispatch is unchanged
in both. This narrows the next question to the register selection during
lowering, not a different virtual-table or callback ABI. The traces are
`build/gpt-web-bootstrap-cont/{direct,snapshot}-callbacks.log`.

## Give the scene manager its native global RTTI

`WinMain` allocates the four-byte `::CSceneManager`, derived from
`::ISceneManager`. The selected source now uses those global types; the
`th105` names are source aliases. The actual VC8 COFF `WinMain` emits the
five-slot table at `0x006C74AC`, the locator at `0x006DBD58`, and both native
type names, `.?AVCSceneManager@@` and `.?AUISceneManager@@`. The table and
RTTI graph match **200 bytes with 19 DIR32 fields**. The factory at
`0x0041E320` also matches its full **366-byte EH graph**: the GS handler,
FuncInfo, unwind map and all sixteen delete actions, with 36 relocations
replayed. See `build/scene-manager-global/{rtti,factory-eh}.json`.

All nineteen accepted functions in the affected units still match,
including the 695-byte `WinMain` and the five manager methods. The merged
application and CSV range checks also pass. The bootstrap still differs in
only the same six virtual-dispatch bytes; the control worker is unchanged
at 774 emitted bytes in that comparison.

## Recover the fade table emitted by WinMain

`WinMain` now emits global `::CFade : ::IFade`. Its vptr immediate at
`0x006659F1` resolves to the native five-slot table `0x006C74C4`, including
COL `0x006DBDA4` and both global type descriptors. The complete table and
RTTI match **184 bytes / 19 COFF DIR32 fields**. Four slot bodies replay
through `RenderSceneConsumers.cpp`; the one-byte fade shutdown body also
matches the shared target leaf at `0x0041F890`.

The 695-byte `WinMain` and 68 other accepted bodies match after the change.
The merged application still matches all thirteen accepted bodies. The
bootstrap retains its two dispatch-register swaps (six bytes), and the
control loop still emits 769 against the native 771. See
`build/bootstrap-live/fade/{rtti,merged-application,exact-first-application-bootstrap-linked}.json`.

## Publish the back-buffer width in each branch

The graphics initializer at `0x004147E0` matches all **547 bytes** in
`exact-first-application-bootstrap-linked`. Publish width in either branch,
then publish the display format and the common height in that order. Keep the
fallback's computed width with its `WINDOWINFO` in a 16-byte-aligned query
record. VC8 keeps width in a register and puts the 60-byte API buffer at
`ESP+0x14` after the saved registers. Aligning the buffer alone put it four
bytes too early.

The comparison replays all four relative and 45 absolute fields. The call
at `0x00407E43` matches its setup: EAX holds width, ESI holds HWND, and height
and sync are on the stack. Audio, IME, gamepad, the COFF window paths and
the linked scene lifecycle routines remain exact. See `build/application-bootstrap-work/graphics-{selected,caller,window,scene}-17.json`.

## Publish the normalized mode byte separately from the window handles

Copy the normalized `bool` to the mode global with `memcpy`, and keep the
window and instance snapshots as separate locals. VC8 now compares the
flag first, publishes HWND and instance, then materializes the result in
DL and stores the mode byte. The normalized flag's placement before or
after the handle snapshots in source is byte-neutral with the copy; keeping
all three in one record leaves ten extra differences.

The aligned bootstrap `0x00407DA0` drops from 23 to **6 differences in
472 bytes**. All 13 relative and 12 absolute fields replay. The remaining
bytes are the EAX/EDX operands of the two virtual `initialize` calls; the
first is at `0x00407EE3`. The four accepted linked helpers, COFF window
paths, scene lifecycle entries and merged CSV/application bodies still
match. See `build/bootstrap-live/selected*.json`.

Keeping the unexported initializer through the real COFF `WinMain` does
not change the six encodings. The scratch link uses abstract interface
views and binds the concrete methods to the native slot addresses. Its
complete 695-byte caller and call at `0x00665A6A` replay. Giving `WinMain`
to LTCG instead specializes the receiver to the singleton: the initializer
grows to 554 bytes and addresses `0x00702828` directly. Keep the ordinary
member boundary. Exporting the initializer while linking the real
`WinMain` as CIL with the current global RTTI names preserves the 472-byte
body and the same six differences, but grows `WinMain` to 713 bytes.
That scratch context does not replace the exact COFF caller. A coherent
VC8 RTM build of the two bootstrap CIL inputs with the same SP1 headers
and donors also retains the six differences.
See `build/bootstrap-live/{winmain-control-proof.json,winmain-abstract-control.log,profile.log}`
and `build/final-review/bootstrap-winmain-public-context.log`.

An explicit vtable view at the original call site keeps the same six
register differences. Capturing the manager's table before publishing
`timeGetTime()` makes **both** initializers use the native EDX table and
EAX call target, but emits the manager table load before the timestamp
store, rather than after it (five differences). A volatile table read
*after* the store keeps the native instruction order and fade call, but
uses EAX for both manager loads (two differences). Restricting the
receiver or timestamp pointer has not recovered the combination.

Keep the ordinary virtual calls: the useful lead is the manager table
load's overlap with the timestamp in EAX before register allocation, not
a different interface declaration. All three versions compare the full
472 bytes with 13 relative and 12 absolute fields; the 547-byte graphics
helper stays exact. See `build/goal-21/bootstrap/{timestamp,table-stamp,noalias}.log`
and the `*-stages.log` compiler traces there. The exact D3D reset at
`0x00414A10` is a control for the same slot-zero call: its ordinary virtual
listener call leaves the table and method target uncolored after `Color`,
then lowering chooses EDX and EAX. The bootstrap chooses the opposite pair
at lowering. Duplicating the clock publication across the IME paths makes
VC8 cache the IAT function in ESI and grow the root to 476 bytes without
changing the dispatch registers. The explicit IME join is byte-neutral.
See `build/final-review/bootstrap-d3d-dispatch-trace/trace.log` and
`build/final-review/bootstrap-ime-join.log`.

A constant C++ member pointer to `CSceneManager::initialize` does not
lower to the native slot-zero call. It emits an extra direct call to a
vcall thunk (`mov eax,[ecx]; jmp [eax]`); taking the pointer on the base
interface or using a generic member-pointer invoker does the same. A
callback template that makes ordinary virtual calls instead reproduces
all 472 baseline bytes, with the same six differences. Capturing the
receiver between reading and publishing the clock is also byte-neutral.
See `build/goal-100/bootstrap-dispatch.log` and `bootstrap/member-pointer.log`
under the same `build/goal-100/` directory.

Adding the real scene-manager
and fade method definitions as separate CIL inputs reproduces the selected
bootstrap payload and all four exact helpers; method visibility alone does
not fix either call (`actual-both.bootstrap.compare.json` in the same directory).
The same result holds when all three `CreateThread` operands name real
callbacks in the bootstrap's CIL input. The control, graphics and disposal
entries match 28, 28 and 281 bytes, respectively. The otherwise unused
scene-creation entry also matches its 48 bytes. All four accepted bootstrap
helpers stay exact, and the 472-byte root keeps the same canonical hash
(`build/goal-21/bootstrap/real-all-startup-threads.compare.json`).

Copying the manager table pointer through `memcpy` after the timestamp store
also yields the two-byte residual at `0x00407EE3` and `0x00407EE5`, without a
volatile table read. Copying the timestamp itself or binding it to a const
reference does not change the register choice. The native store order is
therefore reproducible independently of the volatile table view; the
remaining question is the manager call's register assignment. See
`build/goal-21/bootstrap/tick-dispatch-publication.log`.

An inline helper that publishes the clock and returns the manager, and a
value object carrying the tick and manager together, both reproduce the
ordinary virtual calls with the same six differences. Sampling the clock
inside the value object's constructor moves the receiver load ahead of the
clock call and grows the function to 474 bytes. Separate scratch declarations
with 32-bit return values also leave both slot-zero calls unchanged when
their results are discarded. See `build/goal-100/bootstrap-clock-receiver-owner.log`
and `build/goal-100/bootstrap-initializer-result-width.log`.

Inlining the clock and both callbacks through one application view gives the
same six differences, even when the helper is defined after the caller or
has its own size/speed optimization scope. Borrowing the three fields
separately moves a receiver load before the clock and grows the body to 474
bytes. In the two-difference table control, naming or borrowing the method
pointer still leaves both manager loads in EAX. Copying the method pointer
instead changes the fade registers without fixing the manager. See
`build/goal-100/bootstrap-{callback-family-owner,inline-scheduling-scope,table-target-lifetime}.log`.

A scan of the authored bodies found no matching slot-zero control that
stores EAX just before loading the table into EDX. The later `create_scene`
call in this same root does use EDX, but it still needs EAX for the stack
argument when it loads the table. See
`build/goal-100/bootstrap-dispatch-neighbors.log`.

The native manager initializer leaves AL from its final async scene launch
call. Declaring the initializer to return that byte, and returning the real
launch result in CIL, leaves the entire 472-byte bootstrap unchanged. It
also grows the manager initializer from 162 to 164 bytes. Keep the void
interface (`build/goal-21/bootstrap/scene-return-type.log`).

Declaring the virtual methods `const` or `volatile`, or testing an abstract
or `novtable` base in a private header, leaves all six bytes unchanged.
Typing the two startup-option fields as concrete pointers or as interface
pointers also preserves the entire 472-byte candidate and the exact graphics
helper (`build/final-review/bootstrap-option-callback-types.log`).
Borrowing `timeGetTime` once for both calls, including through a function
reference, also preserves the full payload. Omitting `dllimport` and using
the real WinMM library instead creates direct calls to its import thunk;
the two virtual calls still use the same registers. Keep the native IAT
calls (`build/final-review/bootstrap-clock-call-lifetime.log`).
Reusing a single table-pointer temporary does not make the manager use EDX.
`/arch:SSE` and `/GA` leave the ordinary body and the early-table control
unchanged; `/arch:SSE2` instead grows the ordinary body to 510 bytes. See
`build/goal-21/bootstrap/{virtual-slot-qualifiers,shared-table-temporary,indirect-call-scheduling-profile}.log`.

## Audio and IME initializers are exact in the LTCG link (2026-12-09)

`exact-first-application-bootstrap-linked` compiles the bootstrap root with
the IME initializer under LTCG. The root realigns its stack, so LTCG pads
the frames of its private callees to keep eight-byte alignment: `0x8C` for
audio (`0x00418670`) and `0x34` for IME (`0x0040E780`). A COFF compile
reserves four bytes less in both. With that context, and with the listener
`QueryInterface` result tested directly instead of stored, both match
(583/583 and 111/111). Everything the root calls outside the link is bound
with `link_code_targets` (see [the workflow note](RE_WORKFLOW.md#out-of-link-callees-in-linked-comparisons)).

Gamepad initialization (`0x0040D620`) joined the link the same way and
matches 176/176 with its `0x60` frame. It must not be exported (an exported
copy realigns its own stack), so it is compared through the root's call at
`0x00407EA0` with `private_unexported_global`; its enumerate callback,
whose address it passes to `EnumDevices`, is named in `link_code_addresses`.
The source keeps the device count as `unsigned` before narrowing it, which
gives the target's full-width `size()` and `movzx`. Mouse initialization
(`0x0040D810`) did not match in this link. Its accepted 282-byte comparison
is in the separate `exact-first-directinput-mouse-bootstrap` unit.

The bootstrap declarations now name the real callees: `0x00401430` is
`initialize_render_mode_manager`, `0x0040D620` is
`initialize_gamepad_devices` and `0x0040D810` is `initialize_mouse_device`
(its result is ignored). The linked `AngleLookup.cpp` input gives the graphics
call at `0x00407E43` its native private argument transport.

```sh
scripts/repo-python scripts/build.py --unit exact-first-application-bootstrap-linked --compare --json
```

## Target observations

All observations use original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Fresh raw CFG reconciliation reaches every byte of all four callables, with
no overlapping decode, gaps, indirect jumps or outgoing direct branches:

| Entry | Instructions | Target bytes | Returns | Initial COFF result |
| --- | ---: | ---: | ---: | --- |
| `ApplicationState::initialize @ 407DA0` | 164 | 472 | 2 | 458/472, first difference +2 |
| `Application_initialize_window_paths @ 40D020` | 36 | 137 | 1 | **137/137 exact** |
| `Application_initialize_graphics @ 4147E0` | 180 | 547 | 4 | 539/547, first difference +0 |
| `Application_initialize_audio @ 418670` | 174 | 583 | 6 | 587/583, first difference +452 |

The last column gives complete candidate/target extents, not a percentage of
matching bytes. At this stage only the path helper matched. Body SHA-256s:

```text
407DA0 0bd28b47c79d27772dbb6171f55da61f1d00b14543177d6735b7813ac7e65119
40D020 8ad374e1fdcf4e398b4e5720d15454f27435bd3ae2d4f48580c517279788dae3
4147E0 655ebd37d76ed149f0f37f6c82ca0b1428763e2ee3aa71e6db8533455564f5ae
418670 32326c72192f86557516f3f1e32b2ca738cf97e8ff35c0f27d0121e1ece7504e
```

Exact WinMain calls the root at `665A6A`, passing the application singleton
`702820` in ECX and a pointer to the 40-byte startup options on the stack.
Raw incoming E8 searches find only the root's `407E12`, `407E43` and `407EBE` calls to the three
helpers, respectively; no aligned .rdata/.data helper pointers were found.
These observations support testing a closed TU; they do not prove the original
source partition or exclude computed references.

## Behavior and source selection

The root copies ten option dwords into application+8, publishes window/instance,
normalizes option byte+27 into global `7028D8`, and selects manager/fade callbacks.
It starts the one-millisecond timer period, seeds MT19937 from timeGetTime,
checks CoInitialize, initializes window paths, and optionally hides the cursor.
After setting running+4C it applies the graphics, input, audio and IME gates.
Graphics/control/scene thread owners use eight-byte handle/id records at
application+58/+50/+6C and the existing exact wait helper `414640`. The graphics
and scene threads get priority -15; the control thread has no priority call.
The manager/fade initialization and manager vslot+10 scene creation follow the
observed current/previous scene zeroing order and initial-state stores.

The path helper publishes HWND `702A1C` and instance `702A20`. Its real
260-byte module-path buffer uses GetModuleFileNameA, searches for '/' and then
'\\', retains the last separator by writing last[1]=0, and copies with
strcpy_s to `702918`, capacity 260. The target does not guard the result after
the second separator search. The source preserves that observed behavior.

Graphics initialization saves GWL_STYLE at `703840`, obtains Direct 3D9 and the
adapter display mode, and zeroes the 56-byte presentation record. If either
requested dimension is nonpositive, it zeroes a real 60-byte WINDOWINFO and
uses its client rectangle. The target does not set cbSize after zeroing.
Presentation settings include one back buffer, windowed mode, automatic depth
stencil format 75, flags 2 and interval 1 or `80000000`. Device creation tries
HAL/flags44, HAL/flags24, then REF/flags24. Success fills 304-byte caps, obtains
swap chain 0 and clears color/depth. Failure messages and titles are pinned to
the actual Shift-JIS strings.

Audio initialization creates and initializes DirectSound8, tries cooperative
level 2 then 1, obtains native 96-byte capabilities, and creates a primary buffer
from a real 36-byte descriptor. Option bit 0 enables flag 16 and listener
QueryInterface. On listener success, the target calls `Release` on the
primary buffer through vtable offset `+8` at `0x00418884`, not `AddRef` at
`+4`. Play uses flags 1. The source reloads the global owner after COM calls, matching target
storage lifetime observations. GUIDs and error strings are independently pinned.

`ApplicationState::initialize` now shares the singleton with `WinMain`, the
message loop, shutdown and the control worker. The scene and fade calls use
`CSceneManager` and `CFade`, and the three thread starts use the real
`BattleThreadHandle` operations. The bootstrap still keeps all three private
`static __stdcall` helpers in its own translation unit, so VC8 selects their
register conventions. The API-written COM and window records are unchanged.

The whole bootstrap grows from 454 to 458 bytes and drops from 451 to 445
unequal bytes. Graphics and audio retain their complete candidate hashes;
the path helper remains exact. The same `ApplicationState` in WinMain,
message loop and shutdown preserves **695/695**, **177/177** and **245/245**
respectively. Singleton construction and its cleanup still match. See
`build/application-bootstrap-work/sol-bootstrap-actual-*.json`.

## ABI, accepted result and remaining unknowns

| Entry | Observed target arguments | Stack purge |
| --- | --- | ---: |
| `407DA0` | ECX receiver; options pointer on stack | 4 |
| `40D020` | ECX instance; HWND on stack | 4 |
| `4147E0` | EAX width; ESI HWND; height and byte sync on stack | 8 |
| `418670` | ECX HWND; flags on stack | 4 |

The complete path helper's naturally optimized ABI and all 137 bytes match,
including its 264-byte GS frame. All REL32/DIR32 relocations replay under the
formal manifest; complete target and complete COFF section tail have the same
SHA-256 shown above. A new bootstrap-only backend alias allows precisely its
observed field addends; earlier accepted backend mappings are unchanged.

In the earlier COFF probe the root used EBP as receiver, whereas the target has an
eight-byte-aligned frame and EBX receiver. Graphics retained HWND in ESI but the
candidate passes width in ECX, sync in AL and only height on the stack/RET4;
the target additionally has a 16-byte-aligned 72-byte frame. A by-value
height/sync record restores EAX width, ESI window and both stack words
(`RET 8`). Putting the actual clear depth and window-info buffer in a
16-byte-aligned local record also restores `AND ESP,-16`, the 72-byte
frame and the native `GetWindowInfo` buffer displacement. The emitted body
is 530 bytes and leaves the sync byte on the stack until late; native
loads BL at entry. Grouping sync with the buffer introduces a spill, and
storing width in each branch can push width as a third stack word in that
COFF context.

The four-byte `BootstrapAudioOptions` value restores the native audio call:
window in ECX, the options word on the stack, and `RET 4` on all six exits.
Keeping the used listener query result with the capabilities record also
restores the `0x8C` frame, both API-written record homes, and the first
452 bytes. The compiler still emits one four-byte
`MOV [ESP+4],EAX` at `0x0041884D`. After accounting for that store, every
other instruction and edge corresponds to native, but the whole comparison
still has 105 differences. The path helper stays exact; graphics is unchanged.
See `build/application-bootstrap-work/sol-turn19-audio-formal.json` and
`sol-turn19-selected-summary.json` in the same directory.

A restricted caps pointer removes both the unwanted listener-status store
and the required `dwSize = 96` write. Forcing the size write through a
volatile field restores the native 583-byte length, but moves the write
past the virtual target load. Only the 22 bytes at `0x0041877A..0x00418790`
differ in this control. A C COM interface view with a volatile table pointer
reduces this to nine differences: VC8 pushes the caps pointer before writing
`dwSize` and loading the table, unlike the target. Moving the write into the
call's pointer, receiver or target expression leaves the same schedule.
An inlined typed pointer or reference helper does too; without volatile it
still loses the size write. Keep ordinary caps access. See
`sol-turn24-audio-com-view.txt` and `sol-turn26-audio-args.txt` under
`build/application-bootstrap-work/`.

Following ESP through all six exits shows that the native function never
accesses the word at settled `ESP+4`, just before the caps buffer at `+8`.
Moving the DirectSound receiver into the probe record removes the late
listener-status store but puts another store in that same word. Capturing
the receiver before `memset` adds a spill and reload and emits 588 bytes;
reloading it afterward writes the word at `0x00418781` and emits 587.
Separating the status from the caps still emits 580 bytes, even when the same
scalar is used for both COM creation and the listener result. Grouping the
caps and buffer descriptor with no status changes the early return joins
(four returns instead of six); explicit descriptor clearing keeps the six
returns but still emits 580 bytes. Initializing the probe's result member
from an earlier COM call, even as a const member, only moves the same
four-byte store to that call. Keep the current 587-byte body and ordinary
`dwSize` store. The path helper still matches 137/137. See
`pi-audio-probe-actual-status.txt`, `pi-audio-status-current-formal.json`
and `sol-audio-caps-frame-word.json` in `build/application-bootstrap-work/`.

A single diagnostic /GL /GS compilation and two serial LTCG links, exported
versus retained-only, preserved the three nonexact entries. Both audio probes
reserved 140 bytes, but through an eight-byte-aligned EBP frame absent from the
target, and retained the wrong private argument assignment. This establishes
that compiler phase can change frame reservation without changing real locals;
it neither reproduces the target nor proves an LTCG-only obstacle. The linked
DLLs had unresolved references, were inspected only, and were never executed
or accepted. Original TU visibility, argument optimization and frame ownership
remain unknown. Do not add padding, inflated buffers or forced registers.

## Reproduction and durable state

```bash
scripts/repo-python scripts/build.py --unit cross-v106a-application-bootstrap --compare --json
scripts/repo-python scripts/compare-unit-object.py cross-v106a-application-bootstrap build/match-units/CrossV106a_ApplicationBootstrap.obj --address 0x0040D020 --json
```

The complete comparison intentionally reports three mismatches. The final
selected comparison succeeds. Four source selections and durable names are recorded. The three nonexact
roots have an independent authored-origin rule with body hashes, checked
incoming/outgoing edges and data operands; the exact helper uses the canonical
baseline. Only these four origin rows change. Existing fingerprint inputs and
rules are checked unchanged and preserved without recompiling unrelated
library anchors or replaying every exact unit.

Sequential direct Ghidra sessions independently attest executable/program SHA, image
base, entry/external entry marker, x86 Windows identity and every mapped .text byte
before saving all four names, extents and parameter storage. Normal thiscall is used
only for the root; private helper storage is explicit and custom. Same-session
readback and a fresh read-only session verify names, sizes, purges, storage and
complete body hashes. Each process uses a 768MiB heap and two active processors. The
unattested IDA session is not used for analysis.
