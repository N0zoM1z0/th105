# BGM buffer set-volume wrapper

In Japanese TH105 1.06a, the complete 19-byte body at `0x00401830` checks
whether a DirectSound buffer resource exists and forwards the volume to its
virtual method if so. Three sites in BGM stream update pass the buffer at
stream offset `0x24`. The native internal boundary receives the buffer in EAX
and volume in EDX and returns without popping explicit arguments. Its body
SHA-256 is `3a36996783e794ec7971e821df5362286f4d769105569e1e7ccfaeb64f177669`.

The existing ordinary `BgmBufferRuntime::set_volume(long)` source expresses the
same resource check and method call without declaring a private register ABI.
A fresh pinned VC8 ordinary COFF build emits 25 bytes, whose full SHA-256 is
`a4a0681fda29eccba8403a2a9b0e399ea705a599f3038542f992e05f51cff81f`;
it differs at +1 and uses a different calling convention and stack cleanup.
That standalone build is nonexact. The real CIL graph below closes the
private boundary without changing the C++ method.

A bounded x86 observer executes each actual body under its own observed ABI for
six combinations: null/present resource and volumes -10000, -1 and 0. The
DirectSound method is mocked. Both make the expected call or skip it, and each
returns with its own expected stack cleanup. A negative test changes the source
receiver offset and detects the changed trace. No real DirectSound device,
thread scheduling, error handling or full-game behavior is exercised; the
observer does not establish binary or ABI equivalence.

## Complete linked comparison

The existing `BgmBufferVolume.cpp` module, compiled with `/GL /O2 /Ob1`,
reproduces the entire 19-byte body in the playback-worker link. The ordinary
member stays unexported. The worker calls the private stream update, and its
three E8 instructions at `0x00402EDD`, `0x00402F66`, and `0x00402F8E` all reach
the volume setter. The strict replay verifies both full caller CFGs and the
leaf's linker-map ownership before comparing every leaf byte. No address
relocations or code rewrites apply to the leaf. The 326-byte worker passes;
stream update is not accepted by the call-path check.

```bash
scripts/repo-python scripts/build.py --unit exact-first-bgm-playback-worker --compare --json
```
