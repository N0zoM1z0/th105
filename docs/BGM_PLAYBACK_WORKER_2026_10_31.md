# Complete BGM playback-worker source, JP1.06a

The playback polling worker (`0x00403B90`, 326 bytes) and its stream update
(`0x00402C10`, 943 bytes) both match in `exact-first-bgm-playback-worker`.
[Update's aligned frame](#updates-aligned-frame) records the final comparison;
the earlier sections follow the source and compiler trials.

Native [403B90,403CD6) is 326 bytes, with 98 instructions, all reachable, 15
calls and one final RET at 403CD5. Whole body SHA-256:
8b33f92a9dbc11c1a586018f99162f8a49cd950c46fa90e45b4299f386340ae1.
Exact COM wrapper 403B50 calls it at 403B5C. The wrapper owns COM initialization
and shutdown; this source does not create another thread or add COM policy.

## Observed policy and data

While the existing service running byte +18 is true, wait up to 16 milliseconds
on event +10, then enter lock +20. Iterate the native checked unsigned-handle
list at +88. For each token, resolve it through manager +38 at 404330. A
missing stream stays in the active list. If stream update 402C10 returns false,
advance normally. If it returns true, append the same handle to retired +A0,
erase its active node using the returned next iterator, and signal event +14.
Leave the service lock only after the active traversal, then recheck running.

Wait and signal return values are ignored, as in the target. No extra running
check, allocation policy, missing-stream removal or recovery path is added.
The loader worker owns subsequent release of retired tokens. The bounded global
view contains only independently observed fields; it is never constructed.

The new data alias names only this worker's observed event/running/lock/manager/
list offsets relative to 7026E0. It does not expand the old BGM base-only
relocation contract or silently unblock the loading-worker unit. Raw native
absolute operands and known checked-list field accesses justify the explicit
offset set. Compile-time offset assertions check the ordinary source layout.

## Comparison and private ABI boundary

The public unit exact-first-bgm-playback-worker compiles ordinary C++ and
replays all source relocations. Its full 331-byte source body versus 326 native
is a mismatch at byte zero: the target has an 8-byte-aligned EBP frame absent
from standalone compilation. No local, padding, volatile state or alignment
directive is added to manufacture that frame.

A separate genuine whole BGM CIL graph includes actual stream start/update/
handoff, codec/readers, lifetimes, handle manager, shutdown, loading worker and
this new caller. With the existing separately compiled unsigned-list library
it emits 337 bytes. Natural single-CIL template visibility instead emits 326
and recovers the actual aligned 8-byte frame. It is still nonexact: native
keeps the list owner in EBX, whereas this source keeps it in EDI and hoists the
element address into EBX before lookup. Most importantly, native 403C1E moves
the stream to EDI before calling update; the compiler-generated source call
uses ordinary ECX. No invented register convention is declared to bridge it.

These are bounded complete-context diagnostics, not canonical exact receipts.
They do not establish equality of neighboring stream providers or justify a
register/type-spelling search. The complete public standalone comparison is
unambiguously nonexact; neither equal CIL size nor recovered frame earns credit.

## Validation and accounting

The new authored-origin rule checks the complete native body hash, exact
wrapper edge and calls to the already source-recovered lookup/update methods.
Only this new origin row is materialized. Fresh affected replay preserves
service linking 4039E0 / 73 and both thread wrappers 403B50/403B70 / 28 each.

Source: src/audio/BgmPlaybackWorker.cpp.

Source functions increase to 1,751; authored ownership to 1,771; review becomes
616, exclusions remain 1,640. Match units become 745. Exact authored remains
1,553 functions / 441,679 bytes. No game/audio execution or global all-unit
rebuild was performed.

## Real token queue context follow-up

After the service lifetime/load recovery, the same worker policy was tested with the
actual BgmHandleResult queues and complete BgmStreamRuntime provider context.
Its 326-byte size still agrees, but the first mismatch remains at 65: native retains
the list owner in EBX and source selects EDI. Stream update is 918/native943 and
also unaccepted. Both accepted play 351 and prepare 159 roots remain exact in this
private context. The token type alone therefore does not close the worker. No ABI or
register declarations were added, and the control was restored out of selected
source.

## Canonical completion with a separate volume module (2026-12-02)

The complete worker now reproduces all 326 bytes and 98 instructions, with
11 direct-call relocations and all four IAT calls replayed. Canonical SHA-256
is `8b33f92a9dbc11c1a586018f99162f8a49cd950c46fa90e45b4299f386340ae1`.

The source uses the actual `BgmLoadServiceView`, `BgmStreamRuntime` and
`BgmHandleResult` queues. The volume method is compiled separately from
`BgmBufferVolume.cpp` with `/O2 /GL /Ob1`; the worker and real service/stream
definitions retain `/O2 /GL`. This naturally keeps the volume operation out of
line and gives stream update its native EDI receiver. That in turn restores
the worker's EBX list owner, iterator registers and aligned frame. No register
ABI is declared in source. The original project partition/options remain
unknown; this is a reproducible matching context.

A formal control changes only the volume module's inline mode back to
`default`. The 326-byte worker then differs at `+65` (`0x403BD1`): its list
owner returns to EDI instead of native EBX. This closes the default-inline
control; its generated trial products are disposable.

`BgmBufferRuntime.hpp` shares the unchanged buffer declaration. Other existing
stream contexts still include the same volume definition at its previous
position. The optional `linked_cil_sources` setting binds the additional
source, transitive headers, inline mode and compiled object in build evidence.

Reproduce the accepted complete worker:

```bash
scripts/repo-python scripts/build.py --unit exact-first-bgm-playback-worker --compare --json
```

At that acceptance checkpoint, seven directly affected accepted functions
remained exact: stream handoff, stop, Ogg open, SFL
metadata, service play, preparation and PCM fill. A legacy CIL-plus-COFF
lifetime smoke also preserved its four accepted functions. The linked-tool
tests covered invalid module settings, missing/duplicate sources, transitive
headers and modified source/object rejection.

Both the worker and its 19-byte volume method are now in the exact ledger.
The comparator verifies the full private call path and the separate CIL
owner of the volume method. Stream update `402C10` still emits 959/native943. A private scoped-fenv control reaches 957 bytes with the
target x87 sequence, leaving eleven instruction regions: aligned EBP setup and
seven exits, Boolean-result clearing, and a resource-pointer load/check. It is
not retained. A local static-stdcall form is byte-neutral, while a double
elapsed-time local changes the native single-precision constant operand and
does not recover alignment. Continue from the accepted worker's real call
context; the frame remains the principal open question.

## Update alignment decision traced in C2 (2026-12-02)

Stream update now calls the existing `buffer_24.play(true)` method in its
scheduled-play branch and uses local `fenv_access(on)` with
`float_control(except,off)`. The method call restores the target's separate
resource check and reload at `402DCE..402DD4`; the floating controls restore
the complete native x87 sequence. In the accepted worker's CIL context the
whole update is still 959/native943 bytes. Its nine instruction regions are
the aligned prologue, seven epilogues, and `xor eax,eax; cmp [edi+1370],eax`
instead of `cmp [edi+1370],0`. All 17 direct calls replay. The full diagnostic
is `build/bgm-frame-work/retained-diff.txt`, produced by `diff.py` there.
The exported comparison root in the older stream unit remains 969 bytes.

Hardware execution breakpoints in the pinned SP1 C2 identify why this candidate
omits alignment. `CgNewDoubleAlignDecision` (`10B06F90`) sets node flag
`200000`, meaning alignment is inherited from callers. Before
`CgFinalDoubleAlignDecision` (`10B06B00`), update has flags `300914`; during
`MdmDetermineDoubleAlignAndFpo` (`10C57F80`) they are `300904`. At
`10C58603..10C58617`, inherited alignment without flag `80000` skips the
function's own alignment decision. Its FUNC `+B0` stays `1`, while the worker's
becomes `180`. These are observations of the current compiled graph; the
original pre-optimization call graph and settings remain unknown.

The trace uses the C2 hash and Microsoft PDB recorded in
[the pinned compiler investigation](VC8_SOURCE_SHAPE_PATTERNS.md#pinned-c2-x87-liveness-investigation-2026-11-26).
Reproduce with `scripts/repo-python build/bgm-frame-work/debug-direct.py`;
it reuses the formal worker's captured link command and writes
`direct-trace.txt`. GDB runs the shared Wine installation's underlying
`/usr/lib/wine/wine` with this game's prefix and `WINELOADERNOEXEC=1`.
`starti` must precede hardware breakpoint creation. The trace changes no
compiler instructions or data.

Adding the real loading-worker/start/release/destructor graph leaves update
at 959 bytes. An ordinary COFF gain-provider boundary also leaves it at 959.
Neither closes the alignment problem. The target has only three direct
update calls (`402B33`, `402B58`, `403C20`), and no additional tail jump or
mapped absolute function-pointer reference was found. Further work needs an
explanation of the original alignment decision, rather than another dummy
local, alignment directive or register declaration.

Fresh complete affected comparisons are in `runtime-final.json`,
`service-final.json` and `worker-final.json` under `build/bgm-frame-work/`.
All eight previously accepted functions remain exact. No exact ledger changes.

## Stream start calls DirectSound directly

The startup path at `0x00402AA3..0x00402AC5` guards the buffer, calls its
volume slot, then checks the resource again before setting position zero.
It does not call `0x00401830`. Writing that guard and direct method call in
`BgmStreamRuntime::start` removes the extra setter call from the separate-CIL
worker build. The ordinary linked start comparison is still nonexact at
357/native 358, first difference +6; the private worker context emits 339
bytes. All nine accepted functions in the affected stream, service-load and
worker units replay exactly, including the 19-byte setter.

In the private CIL graph the 339-byte baseline already receives `this` in
EAX. All six direct calls resolve, but the unaligned frame lets VC8 keep zero
in EBP even after EBX takes `timeGetTime`; the native frame uses EBX for zero
first and uses immediates after that register is overwritten. Compare that
allocation before tuning each zero comparison separately. A named buffer
reference addresses the volume load through ESI but folds each later guard's
reload into its test, yielding 337 bytes. An explicit early return after the state-driven
update moves that call ahead of the scheduled-start branch, unlike the target.
Neither control changes the selected source. An aligned copy of either real
volume input gets the private start body to 352/358. VC8 now saves EBP, but
still omits `and esp, -8` and rounds the product at `[ebp-4]` rather than the
native ESP-relative slot. Aligning the product itself emits 354 bytes
with or without scoped `fenv_access(on)`, uses `[ebp-8]` and still omits
`and esp, -8`. Both forms combine the first resource check with the load
of the receiver, unlike the target. See
`build/bgm-start-call-work/*-start-diff.txt`.

The exact loading worker supplies another real caller to start. Moving
start itself to a separate `/Ob0` or `/Ob1` CIL input still keeps EBP without
`and esp, -8`. Using the existing buffer methods separately restores the
resource test/reload (355/358), but leaves the handoff and update receiver
schedules different. The separate volume module together with the ordinary
ECX handoff entry instead restores all call-register schedules (352/358).
That leaves three regions: the missing stack alignment, the EBP-relative
gain slot and the first resource check folded with its receiver load. Keeping gain conversion
public or compiling it separately as CIL or COFF leaves the 352-byte
extent and the same instruction differences. Aligning the actual product instead of the requested
gain gives 354 bytes but still does not realign ESP. The complete diffs
are under `build/bgm-loading-work/`; none of these controls is selected.

## Update's shared return

Writing both linked-stream checks as explicit true/false returns lets VC8
share the native compare-to-immediate and `sete al` tail. Changing just the
first exit fixes its comparison but clones the later volume call, giving a
991-byte body and 18 direct calls. The paired change emits 958 bytes and keeps
the 17 native direct calls. Its instruction diff now consists of the prologue
and seven epilogues: the source still lacks the target's aligned EBP frame.
See `build/bgm-start-call-work/update-two-explicit-returns-diff.txt`.
All ten accepted functions replay in the affected linked units. No update
bytes enter the match ledger.

The aligned-input spelling that closes per-handle wave gain and BGM
transition does not fix update. Aligning either actual transition level
makes VC8 keep EBP without aligning ESP; it moves the buffer lanes and
security cookie to EBP-relative addresses. Both controls emit 977 bytes
and keep the 17 direct calls. The 958-byte baseline remains selected.

The fresh worker build confirms that alignment is the only remaining update
body difference. Pairing the instructions across the prologue and seven exit
replacements gives 220 identical encodings, 17 calls to the same relocated
providers, and 24 branches with unchanged widths and corresponding destinations.
See `build/bgm-frame-work/sol264-frame-branches.txt`; the worker and its volume
method still replay exact in `sol264-worker-formal.json`.

At C2's inheritance decision, both `start` and the playback worker already
have the alignable bit set. `start` inherits it from service `play`. Moving
method definitions or compiling the real update in a separate default or
`/Ob1` CIL input preserves both the graph decision and all 958 bytes.
Making start public changes its own alignment decision, but update still
inherits from it. The PCM buffer's byte or signed-sample type is byte-neutral;
using double intermediates changes the arithmetic, not the frame. See
`sol259-function-order.txt` through `sol262-SolBgm259-base.txt` in the same
folder. Changing definition order or splitting the same CIL bodies is not
an alignment lever in this graph.

Replacing the worker export with its real COM thread entry also leaves
update at the same 958 bytes. The wrapper and worker match all 28 and 326
bytes with the wrapper before or after the worker, or in a separate CIL
module. Rebuilding that graph with the pinned RTM compiler and the same
SP1 runtime libraries reproduces the same update payload. Disabling frame
pointer omission makes update save EBP but still does not align ESP.
See `build/bgm-frame-work/sol278-thread-entry.txt` and
`sol279-frame-profile.txt`. Neither the worker export nor the SP1 revision
explains this alignment difference.

## Update's aligned frame

Scoping VC8 `#pragma optimize("g", off)` to `BgmStreamRuntime::start` in the
playback link makes `update` align its own stack while keeping the private EDI
receiver. A read-only C2 trace shows that `start` no longer qualifies as an
aligned caller, so update takes the local-alignment path. The result is the
native `and esp,-8`, `0x8024` probe, cookie at `[esp+0x8020]`, and all seven
native exits. `update` itself still uses the normal optimization profile.
Addressing update through a pointer-to-member also made it align locally, but
changed the receiver to ECX and made the worker differ. Size/speed hints,
`noinline`, and scoped floating-point controls on `start` did not change
update's inherited frame.

The [playback-worker source](../src/audio/BgmPlaybackWorker.cpp) enables the
scoped pragma; other stream builds leave `start` unchanged. The worker call
at `0x00403C20` now witnesses all 943 bytes of `update`, including 17 REL32
and six DIR32 operands. Canonical SHA-256:
`6cb0f82e49c6b4b2b1222b1f4c5f4a7270b4d43e2914fbd16f376fc8a4b2f854`.
The same link verifies the worker, the 45-byte `stop_if_playing` through
`0x00402C85`, and the 19-byte `set_volume` through all three update calls.
The separate stream-runtime link still matches handoff and gain conversion.
The loading-worker link matches [start, Ogg open, and SFL loading](#start-in-the-loading-worker-link).

```sh
nice -n 10 scripts/repo-python scripts/build.py --unit exact-first-bgm-playback-worker --compare --json
```

See `build/bgm-frame-work/sol354-worker-formal.json` for the full replay,
`sol355-*` for the other stream consumers, and `sol351-eligibility.txt` and
`sol356-start-alignment.txt` for the C2 trace.

## Start in the loading-worker link

`exact-first-bgm-loading-worker` matches all 358 bytes of `start`, with six
REL32 and two DIR32 operands. Keep `start` optimized normally but expose
service `play` under `#pragma optimize("g", off)`; then `start` aligns its
own frame. It also needs a `BgmBufferRuntime &` for the initial guard,
volume slot, and position reset. Without the reference VC8 uses a single
load and register test instead of the native `[esi+4]` test and reload,
shortening the function by one byte. This link separates the volume CIL
input and keeps handoff public.

The 461-byte loading worker calls `start` at `0x00403D4B`. `start` in turn
calls Ogg open at `0x00402A1E` (291 bytes and four callback pointers), which
calls SFL loading at `0x00418B25` (484 bytes plus all 101 bytes of cleanup EH).
Each private body is compared in full; the SFL comparison freshly replays
its two exact ancestors in the same image. `start`'s canonical SHA-256 is
`73f7ccb4f53ae4cfd1a71d3dcd4ca8f76bd5f215370a0ff11904425c21919ac2`.
`update` and service `play` are still compared in their own units: the copies
here are 958 and 291 bytes rather than the native 943 and 351.

```sh
nice -n 10 scripts/repo-python scripts/build.py --unit exact-first-bgm-loading-worker --compare --json
```

See `build/bgm-frame-work/sol364-loading-formal.json` for the full replay,
`sol365-*` for the shared-source consumers, and `sol359-loading-context.txt`
for the alignment and receiver trials.
