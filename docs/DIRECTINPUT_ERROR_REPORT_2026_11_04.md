# DirectInput error reporting

## Mouse initialization in the bootstrap link (2026-12-09)

Compiled with the bootstrap root under LTCG (the context that made gamepad
initialization exact), `initialize_mouse_device` (`0x0040D810`) without the
`#pragma optimize("g", off)` matches everything except its last error path:
LTCG inlines `report_direct_input_error`, while the target calls `0x0040D540`
with the message in EAX. `__declspec(noinline)` keeps the call but passes the
message on the stack. The target's single call site therefore does not explain
why LTCG kept the helper out of line with a private ABI; that is the open
question for both functions. Also tried in the scratch bootstrap link:
compiling mouse initialization with `/Ob1`, and putting the reporter in its
own module compiled with `/GS-`, without `/EHsc` or with `/GR-`; LTCG still
inlines it (or, with `/Ob1`, passes the message on the stack).
Routing more mouse error paths through the reporter: with two or three
call sites LTCG still inlines every one; with four it inlines none and the
reporter becomes a different stub. The target's single out-of-line call with
the message in EAX is not reproduced by extra visible callers either.
The target's other DirectInput initializers (`initialize_direct_input`,
keyboard `0x0040D560`, gamepad `0x0040D620`) show seven more `MessageBoxA`
sequences shaped like an inlined reporter. Routing all nine through the
reporter in one scratch link, without the pragma, inlines every one. A
per-callee inline count limit therefore does not explain the single
out-of-line call. With only the mouse file, `/Ob0` reproduces the whole body
except that the message is folded into the helper (2026-12-09).

`report_direct_input_error @ 0x0040D540` matches all 22 bytes. The real
mouse property-failure call at `0x0040D90C` supplies the message in EAX.
The linked comparison verifies the DirectInput window, title and
`MessageBoxA` IAT reference as well as the complete body.

The ordinary reporter is unchanged. In the actual mouse TU, disabling
VC8's global optimization only for `initialize_mouse_device` keeps the
out-of-line call and prevents specialization to its sole CP932 message.
The resulting mouse body is 311 bytes against the target's 282 and is not
accepted. All five exact `cross-v106a-system-utilities` functions replayed,
including keyboard initialization, after restoring optimization at the end
of the mouse function.

Separate `/Ob0` and `/Ob1` reporter inputs with the ordinary mouse build
had retained a call but folded the message into the helper (25 bytes,
with no EAX argument). Disabling global optimization in the reporter
rather than the caller did not recover the target body either.

```bash
scripts/repo-python scripts/build.py --unit exact-first-directinput-mouse-bootstrap --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-directinput-mouse-bootstrap --address 0x0040D540 --json
```

Reports are in `build/directinput-error-work/formal-{reporter,mouse,utilities}.json`.
