# Wave resource dispatch and array ownership

## CV3 reader exact

The CV3 reader `0x00419590` now matches all 247 callable bytes and its
79-byte cleanup graph in `exact-first-wave-resource-dispatch`. Bind the
destination payload slot before opening the file, but take the size field's
address only for the second read. VC8 keeps the destination in EBX, recycles
its incoming stack slot for the reader owner, and forms the size pointer in
EDI just before the second call. After allocating the new payload, reload its
size before publishing the pointer. This lets EDI carry the final read size
and reproduces the indirect call setup without a volatile access.

The public destructor binding resolves the unwind funclet's jump to
`0x0040CF20`; the public open call replays to `0x0040CF40`. The GS handler,
FuncInfo and unwind map match as well. The same build still matches the
151-byte dispatcher and 459-byte RIFF reader, and the separate wave-service
build preserves its 224-byte loader and 364-byte token acquisition.

```sh
scripts/repo-python scripts/build.py --unit exact-first-wave-resource-dispatch --compare --json
```

## RIFF reader exact (2026-12-09)

`load_wave_data` `0x00419690` is canonical exact (459/459) in
`exact-first-wave-resource-dispatch`. Two link-context changes did it,
without touching the source:

- `src/engine/AngleLookup.cpp` as a CIL input. Its `align(64)` locals set
  c2's `_FHasMustAlign`, which keeps EBX out of LTCG's register arguments, as
  in the full game (see the
  [VC8 EBX transport note](VC8_SOURCE_SHAPE_PATTERNS.md#rare-incoming-ebx-transport)).
  This dropped the reader from 62 to 14 differing instructions.
- `FileReaderOwner::open` in `preserve_public_members`. With EBX excluded,
  LTCG otherwise pushes `open`'s `this`; the target calls it through ECX, as
  its many other callers do.

Scope: original Japanese TH105 v1.06a, executable SHA-256
56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e.

`dispatch_wave_resource` now matches all 151 bytes at `0x00408ED0`.
Passing the filename as a one-word `RiffFileName` puts the path on the stack.
Capturing the payload size after `new[]`, immediately before the final read,
then makes VC8 pass the size output in ECX rather than EDI. The other two
output addresses and the path are on the stack, and the caller reclaims all
12 argument bytes after the call at `0x00408F49`.

## Target observations

Wave resource dispatch 408ED0 is a complete 151-byte body,48 decoded instructions,
two RET 0 exits and internal conditional branches. Its SHA-256 is
f9f8f0ad2194ff0883e1f670e505df2337605b2ecd80a6440067d16a6e646e2c.
The already-exact DirectSound resource loader 4184B0 calls it at 4184FF with the
output in ECX and path in EDX. This is the existing ordinary two-argument
fastcall interface, not an invented private register declaration.

The mode byte 7028D8 chooses the path. Encoded mode measures the source path,
copies it into a260-byte local buffer with strcpy_s, replaces its final four
bytes with .cv3, and calls the ordinary stdcall CV3 loader 419590. There is no
new short-filename guard. Plain mode calls 419690 with the real format, data and
size outputs. Its private compiled interface does not establish whether the
original C++ used aggregate or separate output parameters.

Factory-native IDA metadata, entry point and five 16-byte mapped samples were
rechecked against the pinned raw executable before using its decompilation. All
passed; no database or target bytes were changed.

## Actual source and ownership

WaveData.hpp now shares the physical 20-byte format plus data pointer 14 and
size 18 between the existing readers and the already-exact DirectSound owner.
The owner still initializes only data and size. Both replacement paths and its
destructor now use genuine delete[] for allocations produced by new unsigned
char[]. Including the real <new> declaration before the inline destructor is
essential with VC8. Scoped function bindings now identify array delete 68AA26
rather than incorrectly naming free. Full 304-byte DirectSound caller replay
remains canonical exact, including its normal cleanup behavior.

The RIFF reader takes ordinary C++ references to the format, payload pointer
and payload size. A four-argument version using a bare path pointer emitted a
163-byte dispatcher; the filename record brought it to 152 bytes. Naming the
final read length removes the remaining EDI save and restores the native call
sequence. `WaveServiceLoad.cpp` uses the same RIFF entry.

## Verification and remaining reader work

```sh
scripts/repo-python scripts/build.py --unit exact-first-wave-resource-dispatch --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-wave-resource-dispatch --address 0x00408ED0 --json
```

The closed dispatcher replays five REL32 fields and two absolute fields. Its
canonical hash is the native hash above. The DirectSound load caller remains
304/304; the wave-service load and private token acquisition remain 224/224
and 364/364, including the acquisition's cleanup EH. See
`sol-turn24-selected-00408ED0.json`, `sol-turn24-selected-directsound.json`
and `sol-turn24-selected-service-peers.json` in `build/wave-dispatch-work/`.

The earlier link emitted 460 of 459 RIFF bytes and 248 of 247 CV3 bytes. Naming the
four tags separately restores the RIFF `0x1C` frame and the cleanup receiver
at `EBP-0x28`. Preserving the public `FileReaderOwner` destructor keeps its
native ECX receiver and restores the complete eight-byte RIFF unwind action.
The destructor itself matches all 15 bytes at `0x0040CF20`, and the dispatcher
stays exact. The linked reader still saves EBP where native does not, shifting
its stack operands. Preserving the public `FileReaderOwner::open` entry ends
that EBP save, but emits a 450-byte reader and regresses the dispatcher to 152
bytes. Both readers’ FuncInfo and unwind maps match after relocation. See
`sol-turn24-riff-headers-visibility.txt`, `sol-turn33-reader-dtor.txt` and
`sol-turn24-ExactFirst_WaveResourceDispatch-reader-0x00419{590,690}.json` in
`build/wave-dispatch-work/`.

With the public `open` boundary and a one-word payload output view, VC8
emits a 459-byte RIFF reader with the native frame and an exact 27-byte GS
handler. The callable has one scheduling difference: it loads the payload
output address into EBX at `0x00419807`, after validating the payload size,
instead of at `0x004196B8`, before calling `open`. The four-byte load and
all three surrounding spans compare equal when aligned at their instruction
boundaries and the call to `open` is rebased. With the public destructor,
the handler, cleanup action, FuncInfo and unwind map all match in this
459-byte control. The displaced load still prevents a callable match.

The output view preserves the dispatcher's length and call site, but the
caller now forms the payload address in EAX before pushing the format. The
original pushes the format first and adjusts ESI in place. An inline
adapter, a constructor for the one-word view, and an early reference binding
leave that order unchanged. Grouping multiple stack arguments changes the
frame, and a separate COFF `open` provider with the genuine path constructors
emits a 430-byte RIFF reader. Keep the selected exact dispatcher. See
`sol-turn33-riff-aligned-public-dtor.txt`, `sol-turn33-riff-argument-order.txt`
and `sol-turn25-riff-providers.txt` in `build/wave-dispatch-work/`.

For CV3, one-word views of either input preserve the 248-byte candidate and
exact dispatcher. Naming the final byte count after allocation is also
byte-neutral. Naming the result of `open` shrinks the body to 242 bytes by
sharing the initial zero stores; it does not recover the reader owner in the
incoming output slot. See `sol-turn33-readers.txt` and
`sol-turn33-cv3-length.txt`.
