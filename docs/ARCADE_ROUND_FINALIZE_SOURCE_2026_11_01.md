# Complete Arcade round finalization source

## Separate cdecl cleanups and register saves

Linking the real stage/BGM getters as CIL reproduces the five separate
`add esp,4` instructions. It also makes the caller self-align and save all
three registers at entry, emitting 280 code bytes. The native 270-byte
function saves EDI before the empty-list guard and EBP/ESI afterward.
Moving only the getters' actual SDK `find` instantiation to COFF removes
the self-alignment, but restores the two merged `add esp,8` instructions.
That link reproduces the 264-byte COFF candidate and its switch payload
exactly. Compiling only one of the two real getters as CIL, with the other
in COFF, still emits the 280-byte aligned root with separate cleanups in
both cases. Either getter is enough to trigger the frame change. The open
question is what keeps the two cleanups separate without that frame.

With SDK `find` still in COFF, adding the real out-of-line random roller to
CIL leaves the 264-byte body unchanged. Adding the actual scene launcher
instead raises finalization's accumulated alignment weight from 3 to 10.
The linker makes finalization an alignment provider and marks both policy
getters as inherited; the root again emits 280 bytes. The separate cleanups
therefore do not depend on the stage/BGM lookup implementation. Spelling
`WaitForSingleObject` directly inside the launcher's loop removes the
five-weight `wait()` edge and brings back the 264-byte body, including the
merged cleanups. Ordinary and volatile stage/BGM field stores do not split
those cleanups either. See
`build/goal-21/arcade/{policy-companions,policy-stack-trace,policy-publication}.log`.

The target keeps `this` in EDI and the opponent character in EBP. Naming
roles for the checked list, round field and player slots keeps VC8's
opposite allocation. Joining the actual transition caller in CIL without
exporting finalization instead specializes its receiver to EBX and still
self-aligns. Keep the current source and ordinary receiver boundary until
both the cleanup and register-save differences are separated. See
`build/goal-21/arcade/{base.json,outlined.json,lifetimes.log}`.

The existing CBattleManagerArcade::finalize_arcade_round_473110 is now formally
authored/source-present. No C++ statement, header, compiler flag or helper
implementation changed. It remains nonexact.

## Complete extent and independent owner

The original Japanese 1.06a body [473110,47321E) contains all 89 reachable
instructions, 270 code bytes and the RET 0 at 47321D. Code SHA256:
495bd0881bdb435fe31e51bbba69266cdbbeee050b655f2ac7e63e2a17e858d1.
The nine-entry switch table at 473220 is separately bounded by the unsigned
CMP 8 / JA guard. Every entry reaches an instruction in this body; all code is
reachable after accounting for those table edges. The 36-byte table and two
alignment bytes are not added to authored code credit.

Fresh exact Arcade transition 473250/231 calls the function at 473300.
The existing setup override 473520/842 in the same source also freshly passes.
The scoped authored-origin rule validates the complete target hash and exact
owner edge. This is game policy, not a generated container implementation.

The source reads the real checked opponent-list front at +5B4, publishes the
opponent character and alternate costume into MatchSetup, chooses stage/BGM
from ScoreData flag 100 and the player's character or the current round's
nine-entry stage policy, applies character-six stage override, configures
PlayerSlot input payload, and requests scene four. It neither erases the
opponent nor advances the round counter.

## Whole source and unchanged limitations

Fresh source emits 264 code bytes / 87 reachable instructions, followed by its
36-byte table. Its 300-byte section tail must not be mistaken for code size.
Source code SHA256:
e3bee97dcc1570cc7835b44751b637889a13f1cf9d8e95aa8d565876a789c0a0.
Canonical complete source payload SHA256:
3595608b3c2a9024b3560a3ccdd6783b23e1cbc956bfeacc307d2af85b14f843.

The formal comparator first differs at entry: native saves EDI, source EBP.
In both dynamic stage/BGM paths the source coalesces two real cdecl stack
cleanups into one ADD ESP,8; the original uses two ADD ESP,4. These known
register/TU differences remain. No controls were retried and no artificial
barrier, volatile storage, register assignment or assembly was introduced.
The mixed unit's mismatch result is expected, not a whole-unit exact pass.

Reproduction:

taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit cross-v106a-battle-manager-arcade-setup-override --compare --json
    taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit cross-v106a-battle-manager-arcade-transition-override --compare --json

The audit checks both complete CFGs and actual switch entry ownership.

Source 1786/authored1806/mapped1813/excluded1798/review423/units765.
Exact 1585/449721 authored bytes stays unchanged. matches.csv is unchanged.
