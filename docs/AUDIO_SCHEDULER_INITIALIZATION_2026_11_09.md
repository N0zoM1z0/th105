# Audio scheduler global lifecycle

The real `AudioSchedulerState` at `0x00703864` now has an exact constructor
(`0x00418F00`, 249 bytes plus 98 bytes of EH) and destructor (`0x00419000`,
241 bytes, including both loop-alignment instructions). The same linked image
reproduces all 591 bytes of the scheduler thread at `0x00419100`. The target is
the pinned Japanese TH10.5 v1.06a executable.

## Constructor and callback

The constructor initializes the critical section, thread handle and listener
list before assigning the 16 ms tick interval, zero wait adjustment and
running flag. It then calls `timeBeginPeriod(1)`, clears the list, waits for
any previous thread, creates the scheduler thread, and requests priority 15.
`CreateThread` receives the real callback at `0x00418FC7` and the thread-ID
output at global `+0x20`, passed at `0x00418FC0`.

The linked comparison verifies the complete emitted callback before rebasing
its `PUSH` operand. It also checks the scheduler's 60-byte zero-initialized
storage, the 17-byte CRT initializer at `0x006BE8A0` and its table slot
`0x006C0390`, and the five-byte atexit wrapper at `0x006BEED0`. The two
constructor cleanup funclets, GS handler, FuncInfo and unwind map all match.

## Destructor and provider split

The destructor stops the worker, signals and closes its listeners under the
lock, clears the list, and then lets C++ destroy the members. Its cached end
iterator is independent of the live sentinel checks before each dereference
and increment. Recomputing `end()` in the loop condition loses a native check.

With all definitions visible, VC8 inlines the SDK list tidy and the second
thread wait, producing 371 bytes. Compiling `std::list<void *>::_Tidy` in a
separate `/Ob0` CIL module restores the native ESI-receiver call but leaves
303 bytes. Giving the actual `BattleThreadHandle::wait_for_exit` its own
`/Ob1` CIL module keeps both waits outlined and restores the complete 241-byte
destructor. The destructor has no EH handler; the constructor's two cleanup
states remain intact. The old free-function finalizer is superseded by the
real destructor in `src/audio/AudioSchedulerLifecycle.cpp`.

```sh
scripts/repo-python scripts/build.py --unit exact-first-audio-scheduler-lifecycle --compare --json
```

See `build/audio-scheduler-thread-work/sol283-lifecycle-formal.json` and the
CIL controls in `sol282-lifecycle.txt`. `sol283-check-bounds.txt` confirms the
26-byte sentinel allocator, 71-byte list tidy and 73-byte wait in the same
image, and records rejection of a changed callback pointer and body.
