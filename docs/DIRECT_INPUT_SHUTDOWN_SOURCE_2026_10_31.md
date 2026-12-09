# Complete DirectInput shutdown policy, nonexact

## Exact under LTCG with out-of-line vector clears (2026-12-09)

`shutdown_direct_input` (`0x0040D3F0`) matches 331/331 in
`exact-first-directinput-shutdown-linked`. The source is unchanged. What
fixes it is how the three vector clears are linked:

- `src/input/DirectInputShutdownLinked.cpp` declares the three `clear()`
  members `extern template` and includes the unchanged shutdown source.
- `src/library/DirectInputVectorClear.cpp` instantiates the `void *` and
  `RawGamepadState` clears as a `/Ob0` CIL input. LTCG keeps them out of line
  with the private ESI receiver used at `0x0040D505` and `0x0040D50F`.
- `src/library/IntVectorClear.cpp` instantiates `vector<int>::clear` as COFF,
  which keeps the ordinary ECX call at `0x0040D519`.

The same pattern (STL members `extern template` in the LTCG TU, with their
instances in a separate `/Ob0` input) also gives the UDP initializer's
`_Assign_n` its native interface; see
[the initializer note](NETWORK_UDP_INITIALIZE_2026_10_16.md).

DirectInput shutdown 40D3F0 now has complete source and independently checked
authored ownership. Canonical original Japanese v1.06a executable SHA-256:
56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e.
The whole 331-byte native body, through RET 40D53A, has SHA-256
ef5bbfadd0d7b228892bf466d79becdf80dd00b82d25b7f820c4440c44c00f23.
Exact application shutdown 407F80 calls it at 40805B. Both the complete hash
and actual selected caller edge are replayed by the new authored-origin rule.

## Native policy and source

Release order is mouse, keyboard, indexed gamepads, three vector clears, then
the DirectInput interface. Each non-null device receives Unacquire at COM slot 20,
then Release at 08, then its stored pointer is zeroed. The interface receives
only Release. A COM call may affect state, so source retains the target's later
pointer reloads rather than caching a device across both calls.

The existing DirectInputBackend header supplies the actual vectors and their
observed offsets: devices10, raw states 124, button counts 134. Ordinary clear()
retains allocated capacity; original VC8 vector.clear() itself calls
 erase(begin(), end()). No manual STL teardown, allocation release or fabricated
vector wrapper is used. The target does not clear raw keyboard bytes, window
handle or gamepad_count; source does not add those resets.

A truthful narrow COM prefix uses normal virtual dispatch. Its uncalled
capabilities/object/property descriptors remain opaque; QueryInterface/AddRef/
Release and the five following device methods establish the actual Unacquire
slot without fake private registers or vptr writes. No interface instance is
constructed. Virtual dispatch evaluates each checked gamepad-vector receiver
once, avoiding duplicated operator[] evaluation from an explicit function-
pointer/argument facade.

## Earlier controls

The public ordinary COFF unit emitted 581 bytes against the native 331. A
plain LTCG control emitted 585 because it inlined the three vector clears that
the target keeps out of line at `0x0040DC40` (58 bytes), `0x0040DC80` (62) and
`0x0040DD60` (87). The linked unit at the top keeps them out of line without
any private register declaration, `noinline` attribute or artificial caller.

The temporary bootstrap aggregate is restored out of selected source. Its
Windows declaration conflict was resolved locally in the narrow COM prefix,
not by changing an old bootstrap/header. All prior accepted source and existing
data contracts remain unchanged. A new scoped zero-data alias covers only
shutdown fields and vector begin/end accesses established by the actual native
clear helpers; it does not broaden the old raw-key-state alias.

## Validation

```bash
scripts/repo-python scripts/build.py --unit exact-first-directinput-shutdown-linked --compare --json
```

The three clears are still review candidates. Their identity edges from the
exact caller (`0x0040D505`, `0x0040D50F`, `0x0040D519`) are verified, but adding
them to the STL caller-identity rule needs a full origin census run, which
was stopped for lack of memory on 2026-12-09.
