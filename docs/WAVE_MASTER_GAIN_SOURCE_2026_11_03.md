# Wave master gain source, 2026-11-03

The native `0x401C20` is a 192-byte, 73-instruction closed body with `RET 4` and SHA-256 `5ba3f43fd3c6be880def8c0b5134077fed22b6a72ab1831403bf3d6fa600108b`. The exact SE configuration function calls it at `0x43B212`; its 80-byte public comparison was freshly replayed. Its two array strides and 32-element bounds agree with the independently reconstructed wave-service lifetime layout.

The source clamps the supplied gain to zero through one, stores it at `+0x450`, combines it with gain `+0x454`, and applies the threshold and existing DirectSound conversion. It visits both 32-entry arrays in order, invoking the real DirectSound buffer's volume slot only when its pointer is present. The non-owning layout views are used only for fields reached by this method; original class and method spelling remain unknown.

The aligned copy of the gain argument keeps the native 8-byte frame and
leaves the real conversion out of line. Assigning the member in each
clamp branch lets VC8 join the x87 paths at the store to `+0x450`. With
scoped `fenv_access(on)`, it then loads `+0x454` and multiplies by the
stored member. A ternary clamp with the same FP controls instead spills
the clamped value before storing it and emits 194 bytes.

`scripts/repo-python scripts/build.py --unit exact-first-wave-master-gain --compare --json`
matches 192/192, including the call to `0x00418990` and the threshold
reference. Both configuration audio helpers replayed at 39/39 and 80/80.
The reports and compiler controls are in `build/wave-gain-alignment-work/`.
