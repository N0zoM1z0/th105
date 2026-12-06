# Wave resource dispatch and array ownership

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

The same link emits 460 of 459 RIFF bytes and 248 of 247 CV3 bytes. Both free
functions still differ in their GS handler and cleanup receiver, although
FuncInfo and unwind maps match after relocation. The RIFF action uses EAX
with `EBP-0x18` instead of ECX with `EBP-0x28`. See the separate callable and
EH comparisons in `sol-turn24-selected-reader-0x00419{590,690}.json`. The
former standalone aggregate-API control is superseded by this linked reader
context.
