# Script command cursor source

## Byte-exact cursor and SDK dereference

`CScript::next_command @ 0x00405AC0` is exact at 104/104. The cursor reads
through a const-iterator reference and still increments the original mutable
iterator. `src/library/ScriptCommandDeque.cpp` explicitly instantiates the
real VC8 const dereference from `<deque>`. Compiling that translation unit
with `/Ob0` while the cursor keeps `/O2` holds the call out of line. LTCG
naturally passes the receiver in EAX; there is no private prototype.

The linked comparison identifies the SDK member in its own hashed CIL
object, checks the only direct call in both cursor bodies (native
`0x00405AF9`), and compares the complete 73-byte helper with its two checked
failure calls. The helper is compiler-generated and adds no authored credit.
`/Ob1` on the separate instantiation still inlines it; `/Os` on the cursor
keeps the call but changes register allocation and branch layout.

```bash
scripts/repo-python scripts/build.py --unit exact-first-script-next-command --compare --json
```

The exact timeline loader, including its complete 1,676-byte switch payload,
and the 276-byte Scenario label selection both still match. The focused
reports are under `build/script-cursor-work/`.

## Earlier source and ABI controls

The game-owned `CScript::next_command` at `0x00405AC0` is now represented by
ordinary C++ over the real 20-byte checked command deque and 12-byte iterator:
return null at end; otherwise read the command, advance the iterator and
return it. The complete 104-byte native body and two calls from the exact scene
timeline loader are independently pinned in `SCRIPT_COMMAND_CURSOR_2026_10_29.md`.

The source's fresh VC8 object emits a 104-byte section, but its normal checked
iterator dereference uses a standard receiver convention. The native dereference
helper uses an internal EAX receiver. Therefore strict comparison stops at an
unqualified local helper relocation; same length is not an exact match. No
fabricated provider address, forced ABI, matched-byte count or general runtime
claim is used. The new nonvirtual declaration preserves the existing `CScript`
layout; the exact accepted dependencies are replayed separately.

This is source-present, not canonical exact. Original source spelling and the
whole-program context that produced the private helper remain unknown.

All 89 accepted roots across the 19 affected source-dependent units replayed
exact, including the real linked script lifetime and CSV loading units. The
nonvirtual declaration changed a pinned header's hash; their source pins were updated, then both affected linked
origin proofs (script map cleanup and CSV deque copy) were rebuilt and fully
revalidated. The source comparison remains
blocked; those positive dependency proofs do not close its private ABI.
Target-independent CI passed all 1,030 tests and progress checks.

## Genuine CIL execution, 2026-11-04

A single-module CIL diagnostic emitted 156 bytes with the checked deque
dereference inlined, first differing at +28. A bounded observer tested the
native root and its helper against this linked source on seven fixtures,
including empty/end cursors and block-map wraparound.
Both agree with an independent cursor/result model; repeated reads also run
through exhaustion across an ordinary block and a wraparound boundary. A
modified increment is detected. These valid fixtures do not test allocation, actual script parsing, exceptions
or full-game behavior and do not add exact credit. Invalid iterator boundary
observations are described below.

## Checked-iterator boundary observations, 2026-11-04

The genuine native/helper and linked-source observer now also stops immediately
at each image's own invalid-parameter handler entry. For a cursor beyond the
end, an empty deque with a nonzero cursor, and a null iterator owner, both
images reach that boundary before changing the cursor. The handler itself is
not executed, so no termination, exception, or recovery behavior is claimed.
A separate deliberately invalid cursor immediately before the deque's start
is *not* rejected on these observed paths: both images read its mapped slot
and increment it. This is a bounded observation, not permission to use an
invalid iterator or a general memory-safety claim. The exact match status and
private ABI limitation are unchanged.

The focused suite additionally exercises every one of the 16 block-map starting
slots with a three-command deque, at each live cursor and end. Both actual
images agree with the independent model over these 64 layouts/cursor pairs;
this remains a bounded test of the fixed four-block fixture, not an exhaustive
proof of all deque configurations.

A malformed logical range whose 32-bit start plus length wraps also reaches
the invalid-parameter entry in both images, for four cursor values around the
wrap point. The test stops at that entry and does not execute the handler.
