# DirectInput mouse initialization

`initialize_mouse_device` (`0x0040D810`) matches all 282 bytes in
`exact-first-directinput-mouse-bootstrap`. Its property-error call at
`0x0040D90C` reaches the same link's unexported 22-byte reporter
`0x0040D540`, passing the message in EAX. The linked bootstrap supplies the
real caller at `0x00407EAD` and gives the mouse initializer its inherited
`sub esp,0x14` frame without another alignment prologue.

## Keep the four messages in one local record

Use a local `MouseErrorMessages` record for the three `MessageBoxA` paths
and the out-of-line property failure. VC8 folds the first three pointers into
immediates as before, and keeps the reporter's argument until it emits the
property message's `mov eax,6D6BC8`. With a static record or the literal
address passed directly, LTCG specializes the reporter to the sole message:
the caller shrinks to 277 bytes and the reporter grows to 25.

Scope `#pragma inline_depth(0)` to mouse initialization. This preserves the
one real call without turning off global optimization, which previously
added an EBP frame and repeated loads. Allowing normal inlining makes the
mouse body 296 bytes and removes the reporter. `ApplicationBootstrap.cpp`
as a second CIL input supplies the alignment; neither IME/gamepad CIL nor
the angle lookup is needed in this unit.

```sh
scripts/repo-python scripts/build.py --unit exact-first-directinput-mouse-bootstrap --compare --json
scripts/repo-python scripts/build.py --unit cross-v106a-system-utilities --compare --json
```

The first command replays both complete bodies and the reporter's private
call witness. The second preserves all five accepted system-utility bodies
(168, 97, 34, 138 and 188 bytes). Local trial and replay reports are in
`build/goal-21/mouse/`.

## Target behavior

An existing mouse pointer succeeds immediately. Otherwise `CreateDevice`
receives the system-mouse GUID and the actual global device cell, followed
by the native format, `SetCooperativeLevel(window,6)`, and the five-DWORD
property `{20,16,0,0,1}` under property ID 2. Each of those failing HRESULTs
reports its own message and returns false. After successful setup, `Acquire`
is called and its result is ignored. There is no extra interface guard or retry.

The property failure passes the CP932 message at `0x006D6BC8` to the
reporter. The reporter uses the global DirectInput window, title and the
`MessageBoxA` IAT entry. The earlier retained mouse source omitted that
notification. The checked COM slots and GUID declarations remain in
`src/input/DirectInputDeviceViews.hpp`.
