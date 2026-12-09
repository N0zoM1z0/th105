# Complete DirectInput mouse bootstrap source

## The optimize pragma is the remaining cost (2026-12-08)

The selected source turns off global optimization around
`initialize_mouse_device` to keep the property-error reporter out of line.
That gives the extra `push ebp` frame and repeated global loads (311 against
282 bytes).

- Without the pragma, and with the reporter used at all four error sites,
  the body matches the target except that the fourth site is also inlined.
  The target inlines the first three and keeps the fourth as an EAX-argument
  call to `0x0040D540`. That fits LTCG stopping inlining partway through.
  `0x0040D540` then has no out-of-line body to compare.
- `__declspec(noinline)` on the reporter keeps the call but loses the private
  EAX ABI: the reporter grows from 22 to 25 bytes and the call pushes its
  argument.

The original reporter has a single E8 caller. The open question is which
LTCG inlining limit or caller property leaves only that site out of line.

The current linked unit preserves the call to the [exact 22-byte
reporter](DIRECTINPUT_ERROR_REPORT_2026_11_04.md). Its mouse initializer
is 311 bytes and remains nonexact. The earlier 296-byte inline control is
recorded below.

Mouse initialization 40D810 has complete current-target source, including
the previously omitted SetProperty failure notification. Genuine CIL emits 296
bytes versus native 282; no new exact credit. Existing 1544 functions /437755
exact bytes are preserved. All five affected platform/input exact roots pass.

## Native observations

Application startup 407DA0 directly calls this root at 407EAD. The complete
282-byte callable ends with RET 0 at 40D929; all code is reachable. Fresh
Factory-native inventory/disassembly/decompiler/callers/callees and pinned raw
PE establish the scope. Prior same-session metadata and five mapped-byte
samples agree with the original Japanese 1.06a target.

An existing mouse pointer immediately succeeds. Otherwise CreateDevice receives
the system-mouse GUID and the actual global device cell, followed by the native
mouse format descriptor, SetCooperativeLevel(window,6), and a five-DWORD
DIPROPDWORD-compatible property {20,16,0,0,1} passed under property ID 2.
Each failing HRESULT returns false; successful Acquire is invoked but its
HRESULT is ignored. No missing-interface guard or defensive retry is added.

CreateDevice, format and cooperative failures use their existing native
MessageBox strings. The fourth failure passes the complete CP932 property
message at 6D6BC8 through 40D540 at 40D90C. That 22-byte helper receives its string
through linker-private EAX and forwards the actual window, title and zero type
to MessageBoxA. Caller discards the dialog result. Earlier retained mouse source
silently returned false here; the notification is now restored.

## Source and code-generation limits

DirectInputDeviceViews.hpp shares the existing pointer-only COM slot and GUID
declarations. DirectInputMouseBootstrap.cpp contains the full mouse body plus
an ordinary C++ report_direct_input_error(const char*) implementation.
SystemUtilities.cpp includes it so prior source consumers retain availability.
No shared object layout, virtual ordering or keyboard semantics changed.

The real CIL build naturally inlines the normal error helper. Consequently the
last error path is 14 bytes longer than the native private call boundary.
The first canonical mismatch is the entry jump displacement at+12, not a
missing relocation. Every call/data reference resolves; the whole 296-byte
candidate is compared. Equal earlier regions are not partial exact credit.
The helper itself receives no exact or library-origin credit. No custom EAX
prototype, noinline attribute, fake caller or copied machine code is used.

Unit exact-first-directinput-mouse-bootstrap is reproducible and intentionally
nonexact. An earlier private combined keyboard/mouse CIL also produced 296,
while the existing keyboard root independently remained exact 188.

## Checks

scripts/repo-python scripts/build.py --unit exact-first-directinput-mouse-bootstrap --compare --json
scripts/repo-python scripts/build.py --unit cross-v106a-system-utilities --compare --json

The first command reports the known mismatch. The second retains all five
accepted 168/97/34/138/188-byte roots. Actual quoted-include dependency inspection
finds only these two affected units. Other exact receipts are preserved. No
application or hardware input was run.

## Typed COM control, 2026-11-04

A bounded control replaced this mouse path's explicit vtable calls with ordinary
virtual calls through a DInput-compatible interface prefix, without changing its
globals or error helper. The complete CIL candidate remained 296 bytes, with the
identical canonical SHA-256
`6571161e9e1ea9f66987eb73de162cfd2b03dad69929a0bb97ff4e158fa547e4` and the same
first mismatch. All five exact system-utility roots replayed. The local control was
not selected; the source was restored. This does not prove the original nominal
interface or explain the out-of-line error-helper boundary.

## In the bootstrap link without the optimize pragma (2026-12-09)

The mouse initializer's only caller is the bootstrap root `0x00407DA0`, which
aligns its own frame. Compiling `DirectInputMouseBootstrap.cpp` as CIL in
`exact-first-application-bootstrap-linked` (mouse as a private function of the
root) gives the target's frame once `#pragma optimize("g", off)` is removed:
the pragma is what produces the `push ebp; mov ebp,esp` frame, and it also marks
the node "cannot force double alignment" (`0x800000`). Without it the body
differs in 15 of 86 instructions, all at the property-error exit: LTCG either
inlines the 22-byte reporter (default inlining) or, with `inline_mode =
"explicit"`, keeps it out of line but propagates its constant message argument
into the callee, so the call loses the target's `mov eax,6D6BC8`. What keeps the
target's argument in EAX is still open; the experiment was reverted.
