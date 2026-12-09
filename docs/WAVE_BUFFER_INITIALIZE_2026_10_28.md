# Wave buffer initialization and providers, 2026-10-28

Complete source covers 401990 (234 bytes), 4183B0 (247) and 418610 (85); all
three are exact (see below). The Japanese TH1051.06a executable is SHA256
56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e.

## All three exact in one LTCG link (2026-12-09)

`0x00401990` (234), `0x004183B0` (247) and `0x00418610` (85) are canonical
exact in `exact-first-wave-buffer-initialize-linked`. Two facts closed the gap:

- **The buffers are the real `BgmBufferRuntime`.** `WaveBufferView` was a
  view of the same class. With the real class, `load_raw` and `clear` come
  from `BgmStreamRuntime.cpp`, and `BgmStreamRuntime::start` becomes
  `load_raw`'s third caller: it inlines it with `source == 0`, so LTCG no
  longer specializes the size and the null test.
- **A must-align function in the link removes EBX from LTCG's register
  arguments.** `MdmFlexParams` excludes EBX when `_FHasMustAlign`
  (`0x10D08FE0`) is set, which the call-graph builder does as soon as any
  function realigns its stack. The BGM start does. Without it LTCG passed
  `bytes` in EBX; see the [handoff note](RE_HANDOFF.md#the-targets-ltcg-never-passes-arguments-in-ebx-2026-12-09).

The initializer also needed `spatial` declared before `buffer` and the two
`next_*` resets as separate statements, in declaration order. The unit is
`src/audio/WaveBufferInitializeLinked.cpp` (the BGM runtime and the
initializer in one CIL object) with the BGM runtime's bindings; `clear` is
witnessed through the exact `load_raw`. It replaces the old probe and
`exact-first-wave-buffer-clear-linked` units.

```sh
scripts/repo-python scripts/build.py --unit exact-first-wave-buffer-initialize-linked --compare --json
```

## The only gap under LTCG is the constant size (2026-12-08)

With `initialize` exported and `load_raw` private in one CIL, LTCG gives
`load_raw` the native EAX receiver, EDI source and stack format. The one
remaining structural difference is that it removes the constant `bytes`
argument: there is no `push 0x40000` at either call, and `load_raw` uses an
immediate instead of EBX and returns with `ret 4` instead of `ret 8`.
The target keeps `bytes` on the stack.

These do not stop the specialization:

- a named non-const `unsigned bytes = sizeof(silence)` local at the call;
- putting the initializer and `load_raw` in separate `/GL` modules.

The target has no third reference to `0x004183B0`, and its lock-error string
is used only here and in `load_wave` (`0x004184B0`), which has its own body.
That argument misses one case: `BgmStreamRuntime::start` (`0x00402A00`)
pushes `0x100000` and has the same `load_raw` shape with `source == 0`, so
its lock branch, and with it the string, folds away. Its source
(`BgmBufferRuntime::load_raw`) has an identical body, so the original
probably had one buffer class whose `load_raw` LTCG inlined into the BGM
start and called twice from here. A scratch link with that third call
(inlined, in the same or a separate module) does stop the propagation, but
LTCG again passes `bytes` in EBX instead of on the stack (2026-12-09). A link-time
trace of `MdmFlexParams` shows three candidates in `load_raw`. `bytes`
(loaded into EBX at entry) and `source` (EDI) go straight to
`MdmAllocateFlexParam`, and `this` (ESI) is reassigned to EAX. The target
keeps the last two and leaves `bytes` on the stack. Its `initialize` holds
its own `this` in EBX across both calls; ours uses EBP. The mouse
error reporter `0x0040D540` has the same unexplained missing propagation; see
[the shape patterns](VC8_SOURCE_SHAPE_PATTERNS.md). Fixing either probably
fixes both.

Further trials (2026-12-09, scratch LTCG links with `CSceneManager::initialize`
and `initialize` exported):

- VC8 RTM's compiler and linker give the same bodies as SP1.
- `/OPT:REF` / `/OPT:ICF` change nothing; `/DEBUG` cannot run here
  (`MSPDB80.DLL` version mismatch under Wine).
- Per-module `/O1`, `/Os`, `/Og-` and `/Oy-` are all further away.
- An unreferenced extra caller with a variable size stops the propagation
  only when it survives (`/OPT:NOREF`), and then LTCG passes the size in EBX
  instead of on the stack. With `/OPT:REF` it is dropped before analysis.
- `/Ox`, `/Gy-` and `/Ox /Gy` give the same bodies.
- Program size is not the cause: linking the pair with 69 other `/GL`
  battle modules (1,110 functions, `/OPT:NOREF`) leaves both bodies unchanged.

## Native ownership and behavior

Exact CSceneManager initialize 41E070 calls 401990 at 41E0FF. The initializer
creates a real 262144-byte zeroed local buffer and 18-byte PCM format: mono,
44100Hz,16-bit samples,2-byte block alignment,88200 bytes/second, no extension.
It loads 32 ordinary 12-byte resource prefixes from owner+C8 and 32 spatial16-byte
prefixes from+248, then initializes gains+450/+454 to 1 and indices+448/+44C to 0.
The two direct calls at 401A20/401A31 reach 4183B0. Return is true in AL; the scene
caller ignores it. The real buffer explains the stack probe and GS cookie.

4183B0 releases an existing COM buffer, calls the actual virtual initializer,
and either locks/copies/unlocks both returned regions or calls 418610 when the
source is null. Initialization failure clears the pointer; lock failure emits
the current DSound-Error message and returns false. Successful paths publish the
buffer size. Its clear provider deliberately preserves the observed zero-length
memset call after Lock and forwards the returned pointer/length to Unlock;
no guessed bug fix or new lock-error guard is introduced.

All 234/247/85 bytes are reached by closed CFG traversal. A focused origin rule
validates the three hashes and four actual direct edges. No library helper or
compiler alignment receives new authored credit.

## Ordinary source and genuine linked context

`src/audio/WaveBufferInitialize.cpp` uses ordinary C++ member contracts and the
existing typed DirectSound interface. It preserves real source buffers, format
and split-copy lifetimes. The native private conventions remain explicit:
4183B0 takes its receiver in EAX/source in EDI and pops 8 stack bytes;418610 keeps
its receiver in ESI. No custom calling convention or forced register is written.

Focused unit `exact-first-wave-buffer-initialize` compiles all three complete
bodies with GS enabled where needed. Selected ordinary output is 227/234 at+1,
247/247 at+0 and 90/85 at+3 respectively. None receives exact credit. Real pointer
walking instead of indexed arrays does not close the ordinary native ABI gap.

A separate private one-CIL LTCG context includes all three actual method bodies.
Every code dependency resolves through pinned compiler/runtime libraries; only
attested game error strings and IAT cells are bound externally. It is a comparison
artifact, never an executable substitute or runtime test. With internal provider
visibility, VC8 naturally recovers EAX/EDI and ESI receiver conventions, but it
also specializes the only two call sites' constant size. The full initializer
becomes 224/234 with a103-byte exact prefix; array-base preparation and the
specialized calls differ. Preserving the real public load member produces 227/
234 and ordinary ABI again. Neither diagnostic is selected as exact.

The normal public linked profile rejects the import-runtime cookie's internal
address; a separate read-only diagnostic verifies its unique msvcrt:gs_cookie.obj
map owner, writable four-byte storage and exact initial 0xBB40E64E before ordinary
DIR32 replay. No bytes are masked or changed. An attempted absolute-cookie
binding correctly fails duplicate-definition linking and is discarded; no
/FORCE, unresolved-code allowance or tool-contract relaxation is used. This
private cookie diagnostic is not a public acceptance profile.

The original TU/public visibility and remaining lifetime/code scheduling are
unresolved. Only affected source was built; no corpus cold replay or extra
gameplay/test matrix was added.

## Genuine private provider acceptance, 2026-10-29

The exported ordinary load_raw method is itself a real target-backed caller,
not a synthetic harness. Keeping that caller and its clear method together in
one CIL lets VC8 naturally keep the private receiver in ESI. The full clear body
now matches all 85 bytes, SHA256
39f177f1a5c3c39377db8de13c18a8840140c005e00ff172a877622c976833bc.
No custom calling convention, dummy storage or forced register is introduced.

Selected unit `exact-first-wave-buffer-clear-linked` uses the existing public
linked profile unchanged. It resolves every code dependency through the real
pinned runtime, and binds only attested error strings/Win32 IAT cells. The
ordinary caller is exported; clear is private and has exactly one call in each
complete source/target caller. The existing private-caller witness pins native
site 418495 and source site 100010E4. Source caller 245/247 remains nonexact.
The helper's85-byte body is independently CFG-closed and canonically replayed,
not accepted by a masked prefix or by assuming its caller is exact.

This acceptance does not use the earlier private cookie extension: neither
selected caller nor helper reads that cookie. The normal linked comparator
validates all actual code/data relocations and the private caller witness.
The standalone initializer remains in its ordinary unit; duplicate function
selection was removed rather than weakening manifest validation.

Current receipt: build/frontier-401990-20261028/formal-linked-clear.json.
Only 418610 adds 85 exact authored bytes. The initializer and load caller retain
their original-TU/private-ABI limitations and receive no byte credit.
