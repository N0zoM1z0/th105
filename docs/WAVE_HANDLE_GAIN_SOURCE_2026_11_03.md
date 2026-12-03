# Wave per-handle gain source, 2026-11-03

The complete native `0x401CE0` body is 109 bytes (SHA-256 `d756c176e1c50d926a0e91acce6dfa39bca022d1e6932111e4271fcf608fc2d5`), with 45 decoded instructions and `RET 8`. Exact `apply_config_se_percent` calls it at `0x43B22E`; a fresh public comparison of that caller remains exact 80/80.

The operation rejects a zero handle, multiplies the requested gain by the wave service's gain at `+0x450`, rounds to float and uses the existing minimum threshold and gain-to-DirectSound conversion. It looks up the resource through the manager at `+0x64` and, if the DirectSound resource exists, calls its volume slot. The source reuses the existing resource lookup and audio implementations. Its view names and original source organization are reconstruction labels, not historical claims.

The aligned input in `src/audio/WaveHandleGain.cpp` closes the remaining
eight bytes: VC8 folds the input copy back into the stack argument but keeps
the 8-byte-aligned frame and the one float slot used to round the result.
An aligned copy of the service gain gives the same output. Widening the
multiply alone or exporting the real gain conversion still emits 101 bytes.
These controls distinguish the source shape from the original reason for
alignment, which remains unknown.

```bash
scripts/repo-python scripts/build.py --unit exact-first-wave-handle-gain --compare --json
```

The full comparison is 109/109, including the target threshold reference and
both direct call relocations. The two exact configuration helpers replayed
unchanged. Focused diagnostics are in `build/wave-gain-alignment-work/`.
