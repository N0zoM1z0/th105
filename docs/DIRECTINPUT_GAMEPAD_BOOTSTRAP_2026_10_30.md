# DirectInput gamepad bootstrap and device enumeration

The device callback `0x0040D9F0` matches all 334 bytes in
`exact-first-directinput-gamepad-bootstrap`, including nine calls and
nineteen address operands. Initialization `0x0040D620` remains exact in
`exact-first-application-bootstrap-linked`.

## Keep the first checked lookup inline and the later four out of line

Use the checked `end() - 1` iterator where `CreateDevice` takes the slot's
address. The axis callback uses the same checked expression. Keep the later
device lookups as ordinary `back()` calls, and explicitly instantiate that
SDK member with `noinline` in the CIL provider. The button-count append
remains an ordinary COFF instantiation, with the vector receiver in ECX.

`AngleLookup.cpp` supplies the native wide-alignment CIL context. Without
it, the pointer append carries its value address in EBX. With it, VC8
passes the vector in ESI and pushes the value address, restoring the callback
frame. Finally pass the converted button count directly to `push_back`.
Materializing the named `int buttons` first kept five stack displacements
different; the real temporary lets VC8 reuse the null-device slot.

The linked 67-byte `back()` and 100-byte pointer append also match, with
their calls replayed. The 166-byte axis callback is exact both in the
enumeration image and in its separate unit. The other twelve accepted
functions in the affected input and application units, and the separate
84-byte state-allocator origin check, still pass. Reports are in
`build/goal-21/gamepad/`.

```sh
scripts/repo-python scripts/build.py --unit exact-first-directinput-gamepad-bootstrap --compare --json
```

## Earlier private-ABI controls (2026-12-08)

The target's helpers are LTCG code with private receivers: pointer-vector
`push_back` (`0x00404400`) takes ESI, the four out-of-line `back()` calls
(`0x0040DBF0`) take EAX, and the first `back()` in the callback is inlined.
That inlined checked iterator is the eight-byte local behind the callback's
`and esp,-8`.

A trial link with the callback TU as CIL and the three vector members
declared `extern template` and instantiated in a separate input shows:

- As COFF, the members keep ECX and the callback loses its aligned frame.
- As `/Ob0` CIL, the callback gets `and esp,-8`, but `push_back` takes EAX
  and `back()` calls out-of-line `end()` and `operator-`.
- As `/Ob1` CIL, `back()` is inlined everywhere again.

Because `0x00404400` is shared with the BGM, resource and UDP pools, its
register choice probably depends on those callers too. Initialization
(`0x0040D620`) has the IME pattern instead: its native frame is `sub esp,0x60`
with no realignment, so it needs the aligned bootstrap caller in the link;
see [the IME note](PROFILE_IME_WINDOW_INIT_2026_11_04.md).

## Observed behavior

Application startup 407DA0 calls initialization at 407EA0. Initialization calls
DirectInput EnumDevices(type 4, callback 40D9F0, context 0, flags 1). Failure shows
the observed DInput-Error message. Success truncates the checked device count
to an unsigned byte, publishes backend+120, zeroes a real 80-byte gamepad state,
and assigns that many state-vector elements. A null DirectInput interface
returns success without enumeration, as in the target.

Device callback fails on a null interface. It pushes a null pointer slot,
passes its checked back element to CreateDevice with instance GUID+4, and
pops that slot if creation fails. The interface is evaluated after checked
argument preparation rather than cached across invalid-parameter callbacks.
For success it invokes SetDataFormat, SetCooperativeLevel(window,5),
GetCapabilities(size 44), appends the button count, then EnumObjects with the
actual 40DB40 axis callback, context 0, flags 3. These later HRESULTs are ignored.
No invented error handling, device release or count clamp is added.

The readonly format at 6CCBEC has header 24/object16/flags1/data80/count44 and
object-table pointer 679520. It remains an external original SDK data object,
not synthesized provider code. Narrow pointer-only COM vtable/instance views
are never instantiated; actual callable slots are 12/16 on the root interface,
and 12/16/44/52 on the device. The range callback remains the existing real
InputManager.cpp implementation.

## Earlier COFF and whole-program trials

Both target bodies are fully bounded through their real RET 8/RET0 exits.
Whole native hashes:
-40D620:5bee847afc9938f25eda9a7863960f1ea0fc726088ff781a29a7cb4b61027aaa
-40D9F0:5045fa91a987a8ccc7b264779f51168094e2eea11749e0ca97444d46b08155f6

A genuine whole-program context with actual parent, callback, axis runtime,
checked vectors and static CRT links without unresolved functions. It recovers
aligned callback entry but emits 573/native334 and 182/native176 because it
inlines repeated checked back() operations and specializes helper arguments
differently. The earlier cached-interface control was 574; the target-supported
late evaluation is selected. The axis callback retains 166-byte length in this
image, but its independent public exact receipt is the accepted proof.

Native 404400 pointer-vector push is also reached by real BGM/resource/UDP pool
callers, not solely this callback. Four later back() calls reach 40DBF0, whereas
the linked local context tends to inline them. These trials isolated the shared template and the CIL-to-COFF boundary
needed by the selected unit above.

New relocation rows are limited to the observed backend field addresses,
original readonly format/error strings and the two normal stdcall callback
addresses. The ordinary comparator retains complete byte/relocation checks;
callback address mapping does not award callback body equality. Existing
mappings are unchanged. Only the two new authored-source rules are replayed;
no unrelated exact or origin corpus is rebuilt.

Fresh Factory session/sample attestation is shared with the immediately preceding
axis scope. No hardware or user-system settings were accessed.

## 2026-11-01 original allocator ownership

A separate origin-only import-runtime replay of this unchanged real source
now proves 40E000/84, original allocator<RawGamepadState>, whole canonical.
The ordinary unit and source are unchanged; linked initialization 182/native176
is still nonexact. Full exception metadata/CFG/import evidence and regressions
are recorded in LINKED_GAMEPAD_ALLOCATOR_2026_11_01.md. No authored credit.

## Typed enumeration control, 2026-11-04

A bounded control replaces the root `EnumDevices` vtable expression with an ordinary
call through a DInput-compatible COM prefix, keeping the same callback and argument
order. The complete initialization and callback candidates remain byte-identical to
the earlier 176- and 327-byte objects and are still nonexact. The source was
restored; this does not prove the original nominal interface or resolve its private
allocator/TU context.

A separate callback-side control uses ordinary virtual calls through
DInput-compatible creation and device prefixes. The two complete candidates retain
their earlier 327- and 176-byte hashes and remain nonexact. The source was restored;
the trial does not resolve the native aligned frame or checked container boundaries.
