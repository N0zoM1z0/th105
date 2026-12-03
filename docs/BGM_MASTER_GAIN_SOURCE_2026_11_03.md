# BGM master gain source, 2026-11-03

The native BGM master-gain policy at `0x403A30` spans 284 bytes, SHA-256 `9a96e51df5582338e56e081b3895ca413a8679357b0e3827a967f30b755bff2b`. The exact BGM configuration function calls it at `0x43B1E1`. The target's complete body clamps and publishes master gain, locks the active-stream list, updates each resolved stream's master gain, and applies effective gain to its DirectSound buffer only when active and present. The threshold retains the native unordered-to-gain-provider behavior.

The existing `BgmLoadServiceView` now expresses that policy using its actual checked
manager, active list, stream and audio providers. No fake lock, helper, register
ABI, padding or guessed original symbol is introduced.
`exact-first-bgm-load-service` was rebuilt after the source change and its existing
play 351, prepare 159 and PCM 252 roots all remained exact.

As with wave master gain, VC8 needs an aligned copy of the actual gain
input and a direct member assignment in each clamp branch. That alone
emits 284 bytes but fails the closed-body check. Scoped `fenv_access(on)`
restores the target x87 operation order and its one-byte loop alignment.
No comparator change is needed.

`scripts/repo-python scripts/build.py --unit exact-first-bgm-master-gain --compare --json`
matches 284/284 with all five calls and three data references replayed.
The shared load-service and playback-worker roots, both config audio
helpers and the 154-byte SDK list growth helper's full EH proof also
replayed. Reports are in `build/wave-gain-alignment-work/`.
