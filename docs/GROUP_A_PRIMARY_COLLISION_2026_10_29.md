# Group-A versus primary collision, 0046B940

Read the descriptor before forming the first box address. In the plain-box
branch, bind the opposing box before the first box and use unsigned DWORD
subtractions for the four gaps. This preserves native wraparound and reloads
the opposing pointer on each iteration without duplicating it inside the
branch. VC8 now reproduces the index extension, descriptor load, index
shift and shared box address at `0x0046B980..0x0046B995`. The plain branch
also evaluates the gaps in the target's order, but uses EBP for the scratch
word instead of EBX.

The complete candidate is **195 bytes versus 197**, with **141 differences
in the common extent** (previously 179 in 197). It still spills `this` to
stack rather than keeping it in EBP and retains BL across the plain-box
path instead of spilling the index. The direct 285-byte resolver caller
replays exactly. See `build/goal-21/pair/{exact-first-group-a-primary-collision,cross-v106a-candidate-fighter-resolver}.selected.json`.

The canonical Japanese 1.06a function is [46B940,46BA05),197 bytes, SHA256
`85ed2b3aae25817a15189dd4b28b698617c2566fd9b433ccecec6af1cb545d9b`.
Exact attack-candidate resolver 46DA10 calls it at 46DACC. Its two outgoing
calls reach exact descriptor test 46B7B0 and extent accumulator 46B3B0.
Raw CFG reaches 194 instruction bytes, with only the three-byte internal
alignment LEA at 46B97D unreached. All 197 bytes remain strictly compared;
eleven following INT3 bytes are outside this callable. Both returns pop 8.

The receiver is CollisionContext. The second object's primary-box pointer at
+32C gates the traversal. The first object's signed-byte count at+1AF controls
a signed-byte index; each index selects a16-byte box at+204 and descriptor
pointer at+304. A nonnull descriptor invokes the established shaped-box test.
Otherwise four signed separation differences are ANDed, and bit 31 selects
extent accumulation and result 1. The function ORs every hit into its result,
without early success return. It does not add a missing-primary check inside
the loop or clamp the observed signed count.

The earlier unselected GeometryGroups source cached second+32C across calls.
Native instructions instead reload that pointer at 46B998 and 46B9AA on each
iteration. The selected source restores that callback-visible read lifetime.
The bit 31 condition is expressed directly, as independently established for
the exact descriptor helper, without synthesizing register dependencies.
Only this function changes; its siblings and shared layouts are unchanged.

Focused whole-body controls:
- Retained cached-pointer source:161/native197.
- Restored primary-pointer reload:180/native197, first difference+1.
- Reload plus explicit bit 31 condition and result initialization:197/native197,
  first difference+0, SHA256
  `171f718877017f47736cfa592fad7fd99c3712c8978dc184d2fe3b01b4308b73`.
- Returning the initialized result at the null guard is codegen-identical.

That candidate remains **nonexact**. Native persistent receiver/index and
stack lifetimes differ; equal total size is not a match. No register forcing,
padding, fake ABI or partial-byte credit is used. Source-level complete object
extents and original class/TU spellings are not recovered; the existing narrow
raw-offset accessors remain explicit views, not full object definitions.

An offset-checked prepared-geometry view and references to the signed count,
index and context reproduce the same 197-byte candidate. Caching the opposing
box only inside the broad-phase branch narrows it to 182 bytes, but does not
restore EBP as the context or the native index spill. Linking the real
descriptor and extent providers in separate CIL inputs leaves a 206-byte
candidate; the COFF-provider control with explicit loop entry remains 199.
See `build/primary-collision-work/`.

Putting the real resolver `0x0046DA10` and the predicate in one CIL input
lets VC8 pass the two objects in ESI/EDI and put `this` on the stack. The
162-byte predicate has `RET 4`, unlike the target's ECX receiver and `RET 8`.
Adding the aligned `AngleLookup.cpp` input leaves that body unchanged.
Preserving the predicate's public member ABI reproduces the complete
195-byte COFF comparison, including both call operands. Keep the native
entry and look for the index spill within the loop. See
`build/goal-21/pair/primary-{private,public}-link.log`.

Constant pointers to the descriptor-test and extent-update members lower to
the same direct calls as the selected source. Inline helpers taking the
actual context and box references likewise reproduce the 195-byte payload.
Neither moves the receiver from the stack into EBP; keep the ordinary calls
(`build/goal-21/pair/primary-call-lifetimes.log`).

The 195-byte candidate is unchanged when its real callees are visible to
LTCG. The same images reproduce all 139 bytes of extent accumulation at
`0x0046B3B0`, 67 of descriptor accumulation at `0x0046B590`, and 248 of the
shape test at `0x0046B7B0`. The resolver still matches in its separate COFF
unit; the linked comparator rejects its literal `TEST EAX,0x400000` as a
game address. The non-null object references also reproduce all 195 bytes.
Combining the loop index with the result in a struct changes stack homes but
still does not reuse the dead first-argument slot as the target does. See
`build/goal-21/pair/{primary-actual-geometry,primary-parameter-transport,primary-index-ownership}.log`.

A read-only C2 trace reproduces the 195-byte candidate. `Color` assigns the
signed index to BL (its only eligible register) and already leaves `this` in
a stack home at both calls. The four broad-phase arithmetic intermediates
are still uncolored at that point. Changing the order of those subtractions
alone therefore does not explain the receiver spill. See
`build/final-review/primary-color-roles/color-primary.log`.

Unit: `exact-first-group-a-primary-collision`.
