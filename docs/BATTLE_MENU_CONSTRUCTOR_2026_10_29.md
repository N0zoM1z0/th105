# CMenuBattle constructor, JP1.06a

`CMenuBattle` at `0x00440B50` matches all **800 body bytes**, plus **57 bytes
of cleanup code and 60 bytes of EH metadata**. Compile the real constructor
and `CDesignBase::bind_object_alt` together through
`src/ui/menu/BattleMenuConstructorContext.cpp`. VC8 keeps the call outlined but
can see the binder does not unwind, so it reuses the saved receiver slot.
No exception specification was added.

Canonical body SHA-256:
`bfad683902476e8223dda0facf17873bb1a3817ac23971f6ffbb2b0de1004e3c`.

## Ownership and complete behavior

Exact callers 470BC0,471340,472230 and 472B20 construct this 78-byte menu. The
472230 caller reaches it at 472310. Vtable 6C1A5C, COL 6D8168 and type descriptor
6E6BDC name CMenuBattle. Its four slots are destructor 440F00, noop41F890,
update 4407E0 and render 440780. Native publication is at 440B92.

The real Menu base sets scene mode 22. CDesignBase is constructed at+8, the
vector at+64 and owner pointer at+74. The constructor clears the vector,
retaining native checked begin/end and erase behavior even though it is new.

Repeated get_game_mode calls retain short-circuit order. Modes 0/1/2 load
data/menu/battle/pauseStory.dat with entries 0/1/3/4. Mode 7 loads
pausePractice.dat with entries 0/1/4. Other modes load pause.dat with 0/1/2/3/4.
Each branch binds its own control loop to IDs100,110,... and enables them.
The vertical cursor uses InputManager+3C, vector count, zero selection/window
and zero page size. State byte+4 is cleared last.

Raw CFG covers 236 instructions and 797 bytes. Three internal alignment bytes
at 440C7D are compared strictly; the complete 800-byte body ends at RET4.
The full 27-byte EH handler 6B90DE points to FuncInfo6DF0AC with three states
and unwind map 6DF094: base, design+8 and vector+64 cleanup.

## Stack homes and exception visibility

The native constructor saves `this` at `ESP+0x14`, the clear end pointer at
`+0x18` and the erase return temporary at `+0x1C`. The former standalone
build chose `+0x1C`, `+0x14` and `+0x18` respectively. Those stores, the end
pointer reload, the return temporary address and the two later `this`
reloads account for all six prior differences.

The native loop IDs overwrite the saved receiver in the two arms that
skip its final reload, even across the `bind_object_alt` call. The standalone
compiler keeps the receiver live for unwinding across that call. A read-only
SP1 trace (`sol251-stack-graph.txt`) shows both IDs interfering with `this`.
The allocator instead groups them with the clear temporaries and puts that
color before the standalone receiver. The same-TU binder is a checked map
lookup with no allocation or throwing comparator. With its body visible,
VC8 can omit the receiver's unwind liveness at those calls. The outlined
binder also remains exact at `0x00420B90` (118 bytes).

Explicit `erase(begin,end)`, named loop IDs and shared push-back locals did
not change the saved receiver slot. Pinned VC8 RTM also reproduces the same
six mismatches. The selected source keeps `clear()`, the real vector type and
the original `/GS` prologue. No shared header or accepted caller changed.

```sh
scripts/repo-python scripts/build.py --unit exact-first-battle-menu-constructor --compare --json
```

See `build/battle-menu-home-work/sol253-{constructor,visible-provider,eh}.json`
for the selected comparison and the separate relocation replay of both EH
regions. The four incoming constructor callers also replay exact.

## Independently exact Menu base destructor

The real Menu.hpp destructor emitted by this constructor matches 440730 at
17/17, SHA 041143495bbeacdd9c97700dd1b4986e311b93024ef1cfa92b904e0659c9ccbc.
It republishes RTTI-owned Menu vtable 6C196C and sets authored scene mode 22.
Native constructor cleanup 6B90C0 tail-calls440730; the existing exact scalar
deleting destructor 440750 independently contains the same destruction policy.
This is an authored base-class lifecycle action, not an empty generated thunk.

The base destructor remains exact in the same combined constructor unit.
