# DirectInput shutdown and gamepad state vector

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

## The gamepad state vector shares its copy across initialization and shutdown

The checked `std::vector<RawGamepadState>` stores 80-byte elements. The exact
initializer `0x0040D620` calls `_Assign_n` at `0x0040DE50`; the exact shutdown
`0x0040D3F0` calls `clear` at `0x0040DC80`. Both call the same 75-byte
`stdext::unchecked_copy` at `0x0040E510`.

The configured `exact-first-application-bootstrap-linked` image reproduces
all **132 bytes** of `_Assign_n` after replaying six calls and the security
cookie reference. The copy, fill, uninitialized fill, backward move and
uninitialized copy at `0x0040E510`, `0x0040E640`, `0x0040E670`, `0x0040E6A0`
and `0x0040E6F0` match without relocations. In a scratch link with the real
bootstrap and shutdown together, the `/Ob0` CIL `clear()` calls the same exact
copy and matches all **62 bytes** after three call relocations. The separate
shutdown link still matches the 331-byte caller but emits a 65-byte clear
with a different copy. The seven reproduced helpers account for **476
compiler-owned bytes**.

`_Insert_n` at `0x0040E240` is **715 bytes**, including catch entries
`0x0040E403` and `0x0040E40F` from FuncInfo `0x006E4BCC`. The linked candidate
is **746 bytes**. It inlines a final `size()` after the growth calculation
where the target calls `0x0040DE30`. In the two paths that fit existing
capacity, the candidate calls `0x0040E6F0` directly instead of keeping the
34-byte wrapper at `0x0040E610`. A separate ordinary CIL instantiation or
adding the real shutdown caller leaves the growth body unchanged; forcing
`size()` out of line through COFF also changes `_Assign_n`. Keep the stock
SDK and the selected links while investigating the per-call inline decisions.

Evidence is in `build/application-bootstrap-work/cont25-gamepad/`:
`proof.json`, `shutdown-helper-proof.json`, `trials.json` and both configured
comparisons. The origin rule pins the nine complete native bodies and their
edges. The pointer and button-count clears remain separate review candidates.

### Isolate the capacity fallback and the two moves into existing storage

The call to `size()` at `0x0040E33A` implements `_Capacity = size() + _Count`
when the 1.5× growth estimate is too small. It is not the later `_Count +=
size()` after the allocation and copies. In a scratch specialization of the
pinned VC8 `_Insert_n`, putting only that capacity fallback through the real
COFF `size()` reduces the body from 746 to 725 bytes. The call to `size()` and
the following allocation are then at their native offsets.

Using const source iterators for the two reallocating copies lets LTCG inline
those moves while keeping the mutable-pointer `_Umove` out of line for both
paths that fit within existing capacity. The ordinary SDK `_Umove` instantiated
in a separate `/Ob0` CIL input and an unchanged-body `noinline` specialization
both produce the native **34-byte wrapper** with `RET 8` and a call to
`0x0040E6F0`. In the latter control, spelling the last backward move through the
SDK's copy dispatcher restores the native tag argument setup. The complete
candidate is **708 bytes versus 715 native**. `_Assign_n` still matches all
132 bytes. The two in-body catches match all 21 bytes at their native offsets,
and the GS handler, `FuncInfo`, unwind map, try records and catch descriptors
match all **177 bytes** after relocation.

The remaining tail difference is also a stack-cleanup difference: the
candidate pops the backward-copy arguments before `fill`, then merges the two
fill calls. Native keeps the arguments pending through the final `fill` and
emits a separate call for the spill arm. Moving the copy dispatcher to a
separate `/Ob0` input restores two fill calls, but changes live registers and
stack homes throughout the body. A separate `/Ob1` input retains the 708-byte
shape. Keep the stock production path while isolating the cleanup decision.
Local controls are in `build/application-bootstrap-work/cont29_gamepad_growth.py`
and `cont29-gamepad-growth-proof.json` (same directory).
