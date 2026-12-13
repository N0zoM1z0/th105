# DirectInput shutdown and gamepad state vector

## The global backend destructor is exact

`DirectInputBackend::~DirectInputBackend` at `0x0040D2A0` compares 182/182
bytes in `exact-first-directinput-lifetime`. Its source calls game shutdown
before ordinary reverse destruction of the three checked vectors. LTCG
specializes the call to the actual singleton. The comparison verifies the
17-byte CRT initializer and five-byte registered callback, the loader-zero
object layout and the complete 126-byte unwind regions. The `vector<int>`
cleanup keeps its ordinary ECX entry; the pointer and gamepad-state vector
cleanups take the receiver in ESI.

```sh
scripts/repo-python scripts/build.py --unit exact-first-directinput-lifetime --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-directinput-lifetime --address 0x0040D2A0 --json
```

The paired constructor `0x0040D200` has source but remains nonexact. Calling
all three real clears from CIL preserves the native main store order, but
uses EBX for the first clear's receiver and adds a save/restore, changing
its `/GS` handler. Keeping the separate `/Ob0` clear providers restores the
two ESI arguments but inserts exception-state stores into the constructor.
Keep the destructor's ECX cleanup and real startup ownership when changing
that context.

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

## Exact gamepad growth through the bootstrap link

`_Insert_n` at `0x0040E240` now matches **715/715 bytes** in the configured
bootstrap link. The replay checks 16 relative calls, two absolute fields,
both catch bodies, five following alignment bytes and all 177 bytes of
handler and exception tables. The same image matches `_Assign_n`, the
34-byte `_Umove` wrapper, the 31-byte `size()` and the copy/fill helpers. The
four accepted bootstrap callees still match. Bootstrap itself is unchanged
and remains nonexact.

The 708-byte control failed because C2's alignment graph made `_Insert_n`
an outgoing alignment provider for `_Xlen`. `LoFinalStackOpt` then refused
to keep 20 pending argument bytes across the final fill: 20 is not a
multiple of eight. It permitted the same transformation for eight bytes in
the earlier unchecked-move control. Both fill sites were still present at
the end of this pass. A separate COFF `_Xlen` removes the alignment edge
and gives the native two-fill layout. The stock length check always throws;
restating that at the CIL call boundary removes an otherwise emitted
five-byte jump past the call. The COFF length helper's own frame differs
from the native separately reproduced `0x0040AAF0`.

`src/platform/ApplicationBootstrapGrowthLinked.cpp` selects the specialization
only in the bootstrap match unit. The existing application scene and shutdown
links do not import it.

```sh
scripts/repo-python scripts/build.py --unit exact-first-application-bootstrap-linked --json
scripts/repo-python scripts/compare-gamepad-vector-growth.py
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

The earlier stock SDK link emitted **746 bytes** against the native 715.
It inlined the capacity fallback `size()` and called `0x0040E6F0` directly
in both capacity-sufficient paths. An ordinary separate CIL instantiation or
the real shutdown caller left the growth body unchanged; outlining every
`size()` through COFF also changed `_Assign_n`.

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
shape. Local controls are in `build/application-bootstrap-work/cont29_gamepad_growth.py`
and `cont29-gamepad-growth-proof.json` (same directory).
