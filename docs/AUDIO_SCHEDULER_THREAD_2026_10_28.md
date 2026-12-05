# Audio scheduler thread `0x00419100`

`AudioScheduler_thread_main` matches all **591 bytes** under the pinned VC8
SP1 LTCG profile. The complete comparison replays four calls to the checked
iterator diagnostic and 25 absolute fields, including the scheduler state,
IAT slots and the single-precision `60.0f` constant.

Keep the explicit float assignments in the drift clamp. Round the drift for
each comparison, then assign the chosen result directly to its float home.
A ternary with an uncast value arm gives VC8 a double-width temporary and a
`0x30` frame; casting the value arm introduces a second store and reload.
Explicit assignments keep all four native drift evaluations and the DWORD
stores. Iterate the listeners with the SDK's `const_iterator`, initialized
from the mutable list. The former mutable iterator allowed VC8 to eliminate
two of the four checked-owner calls. The same source under standalone COFF
has 591 bytes but omits alignment. The linked profile emits the native
`and esp, -8`, `0x28` reservation, and tail with all four checks.

```sh
scripts/repo-python scripts/build.py --unit exact-first-audio-scheduler-lifecycle --compare --json
```

`build/audio-scheduler-thread-work/sol283-lifecycle-formal.json` compares the
callback in the real scheduler owner image. `sol281-selected.json` records the
earlier standalone linked comparison; `sol280-cadence-and-iterator.txt` and
`sol281-linked-owner.txt` record the source controls.

The canonical Japanese 1.06a raw PE establishes the entire 591-byte stdcall
callable [419100,41934F), SHA256
`eec67e8897b41ffe61272030da24a17a0897d62a4e72d2bf827de6dcea376409`.
All decoded instructions are reachable. Its sole RET4 is 41934C; the following
INT3 is outside the function. No switch data or remote chunks are present.
Existing independent ownership evidence records 418F00 passing this entry to
CreateThread. No IDA session or external source was needed for this recovery.

The source uses the established AudioSchedulerState at 703864, without changing
its layout or any accepted consumer. It creates one auto-reset event, snapshots
the maximum correction 1000 minus 60 intervals, and maintains a timeGetTime epoch,
integer accumulated count, single-precision correction/prior drift/fraction and
an adjustment flag. Each elapsed second recomputes the clamped correction unless
the previous wait was externally adjusted. Fractional correction adds at most
one millisecond per iteration. A nonzero wait adjustment is consumed and cleared.
The existing checked list of listener events is traversed while the existing
critical section is held. Thread shutdown closes the temporary event and returns 0.
No missing-event fallback, additional locking or invented error handling is added.

Raw x87 stores establish float rounding at the drift comparison, selected drift,
correction and fractional accumulator. Ordinary nested comparison macros preserve
repeated expressions and the target's comparison polarity, including unordered
selection. The selected existing strict-FP profile disables exception-sensitive
scheduling locally, as independently used in the repository's angle/audio code.
This is a reconstruction hypothesis, not proof of the original compiler switches.

Full first default source produced 489 bytes; unsuffixed-double arithmetic produced
473 and a rounded-double variant 522. Strict default arithmetic produced 553;
exception scheduling disabled produced 555. Explicit single-precision drift
conversion and native clamp polarity produced the earlier 576-byte candidate. A standard
for_each trial removed native checked-iterator diagnostics and was not selected.
These are bounded whole-function controls, not credited fragments. Native frame
alignment, checked-iterator retention and scalar allocation remain unrecovered.

Scoping precise arithmetic and floating-point environment access in the source
later brought the real-global candidate from 523 to 577 bytes. That earlier
callback and constructor context is documented in
[AUDIO_SCHEDULER_INITIALIZATION_2026_11_09.md](AUDIO_SCHEDULER_INITIALIZATION_2026_11_09.md).
