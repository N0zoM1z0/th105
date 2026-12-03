# DirectInput error reporting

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
