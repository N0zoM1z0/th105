# DirectInput error reporting

`report_direct_input_error` (`0x0040D540`) matches all 22 bytes through the
exact mouse initializer. The caller passes the property-error message in
EAX at `0x0040D90C`; the reporter pushes it for `MessageBoxA` alongside the
actual DirectInput window and title. The call witness and all three external
address operands replay in `exact-first-directinput-mouse-bootstrap`.

Keep the ordinary C++ function signature. Switching the mouse initializer
from global-optimization suppression to scoped inline-depth control, with
its real local message record, retains the out-of-line call without changing
the reporter's private ABI. See [mouse initialization](DIRECTINPUT_MOUSE_SOURCE_2026_10_30.md#keep-the-four-messages-in-one-local-record)
for the selected code and full replay.

Earlier controls separated two problems. Marking the reporter `noinline`
retained an ordinary stack argument. Compiling it separately with `/Ob0` or
`/Ob1` could prevent inlining, but the linker still specialized the body to
its only surviving message. Sending the other real DirectInput errors through
the helper did not reproduce the native single out-of-line call either. The
local message record prevents premature specialization without adding callers
or changing the C++ interface.
