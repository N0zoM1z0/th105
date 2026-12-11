# CNumber initializer: the Design loader supplies the entry stack word

`CNumber::initialize` at `0x00414E40` matches **104/104** in
`exact-first-cnumber-initialize-linked`, without changing the C++ body.
Compile the real `CDesignBase::load` with `CTile::set_texture_options` in a
separate `/Ob0` CIL input, not as the CSV link's native COFF provider. VC8's
alignment pass sees the loader → initializer → tile chain before it inlines
the initializer into the loader. It marks the out-of-line initializer both
inherited and a provider (`0x300000`), and the tile inherited (`0x200000`).
The initializer now has the native `PUSH ECX`/`POP ECX`, all adjusted stack
operands, the one REL32 call to `0x004098E0`, and `RET 40`.

The earlier link of the initializer and tile alone emitted 102 bytes. The
new graph explains the difference without adding a local or forcing a
register save. The tile keeps its normal ECX receiver and `RET 28` here,
but its alternate body is nonexact; its own unit still matches **266/266**.
The number renderer and real menu constructor remain **312/312** and
**728/728** in their own units. The existing CSV/Design comparison is
unchanged. Evidence: `build/cnumber-frame-work/`,
`exact-first-cnumber-initialize-linked-24.json` and
`real-design-alignment-24/trace.log`.

## Target observations

The target is Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The complete callable is `414E40..414EA7`, ending in RET 40 at `414EA5`.
Its sole direct call is `414E9D` to the 266-byte tile initializer `4098E0`,
which returns with RET 28. The callable SHA-256 is
`13610702388b9d375393b8111ba67cdca52de1239b7c724067846239761dd0d8`.

Raw E8 scanning finds one direct caller, `4442E3`, in the independently exact
728-byte CMenuConnect constructor. ECX receives its CNumber member. The ten
incoming words supply texture, left, top, right, bottom, columns, float spacing,
two reserved integers and a low-byte mode. Writes target columns +14,
reserved +18/+1C, float(right-left) +04, mode byte +20, spacing +08 and scales
+0C/+10. The tile call receives member +28, texture, left/top, right-left,
bottom-top and two zero pivots. Original parameter spelling remains inferred.

The target starts PUSH ECX and ends POP ECX before RET 40. Stack analysis with
the actual callee cleanup finds no explicit operand addressing that saved
word. Width conversion reuses the incoming right-argument home. Among 50
exact functions with the same entry/exit instructions and fully resolved
stack deltas in a 55–220 byte sample, every one accesses its reserved word.
For example, `CDesignNumber::render` at `0x0040AF80` uses it for both x87
coordinate conversions. That pattern does not explain the untouched word in
`initialize` (`build/cnumber-frame-work/sol-turn38-entry-word-uses.txt`).

## Corrected handle caller

The earlier class-parameter rejection omitted a necessary caller correction.
Passing `texture_060.value` to that parameter constructs a temporary and emits
736 bytes. Passing the existing `texture_060` handle directly preserves the
complete **728/728** constructor and both **6/6** getters. The previous result
does not rule out the handle interface. The selected declaration and caller
now use that interface, consistent with the shared texture-handle model.

`build/design-load-work/TypedDirect-gpt-web-menu-connect-constructor-runtime.json`
is the isolated complete comparison. The current consumer selection and replay
are `direct-number-consumer-selection.json` and
`direct-number-consumer-replay.json` in the same directory. The old `.value`
conversion failure remains in
`gpt-web-menu-connect-constructor-runtime-number-replay.json`.

A separate explicit value-copy constructor for the handle leaves initialize at
102/104 but emits a 744-byte constructor, first differing at +75. That control
is rejected; the selected handle retains its implicit copy constructor. Its
strict report is
`ExplicitHandleCopy-gpt-web-menu-connect-constructor-runtime.json` in the same
directory.

## Width scheduling and closed controls

Moving the real width calculation ahead of columns/reserved-field stores
produces the selected 102-byte canonical body, SHA-256
`ef4942cddfd1bdc931f5809211519e65c6e93f627a235b5fd13a8ab1477d20bb`.
Its ordered instructions differ from the target by the entry/exit ECX pair
and the resulting stack displacement.
`gpt-web-cnumber-runtime-direct-number-complete.json` records its complete
strict failure and preserved **312/312** renderer. The bounded instruction
diagnostic is `direct-number-instruction-order.json` in the same directory.
Width-expression and later-width variants do not recover that order. Explicit early height
and const dimensions are neutral relative to early width; a float local
retains the older schedule.

Exporting the ordinary initializer from the real loader CIL context still
produces 102 bytes for both width schedules; it does not recover the entry
word. The complete REL32-backed comparisons are
`ExportedNumber-ordinary-initializer.json` and
`ExportedNumber-early-width-initializer.json` under the same working directory.

Earlier integer-interface controls also remained 102 bytes: a genuine by-value
coordinate rectangle, byte mode, actual IColor view, RTM compiler and a closed
constructor/runtime TU. Their original canonical body was
`fcd06b657b11f935b2f8b7a8a9b275a5a1ccbc41c768c732468f633ec0e32f61`.
Strict FP produced 105 bytes and changed the renderer; strict without immediate
exceptions remained 102. Changing CTile's argument to a class produced 106
bytes with the integer interface, or 102 with the class interface. These
controls do not explain the target's saved word. By-value wrappers for
spacing, columns plus spacing, and the trailing mode and digit words all
reproduce the same 102 bytes (`sol-turn38-number-inputs.txt`).

Binding the computed height by const reference yields 104 bytes, but it still
has no entry stack word: the height lifetime changes the instruction schedule
instead. A real width/height aggregate grows the function to 110 bytes. The
original caller at `0x004442E3` does not read ECX after the call, so there is no
evidence for a private ECX-preservation requirement. The calls and whole bodies
are in `build/cnumber-frame-work/`.

The const-reference form that [matches the Fighter pivots](FIGHTER_RENDER_2026_10_29.md)
does not recover this frame. Binding the converted glyph width adds an x87
store/reload and grows `initialize` to 110 bytes without the entry `PUSH ECX`.
Binding the converted mode or handle keeps the 102-byte body unchanged.
See `pi-number-argument-references.txt` under `build/cnumber-frame-work/`.

Publishing the glyph width before the columns and digit fields restores the
inlined loader's tile call at `0x0040B982`. Computing the height beside the
width then restores the native instruction order around that call, leaving
stack displacement differences. The standalone candidate is still the same
102 bytes. The 312-byte renderer, 728-byte menu constructor and both getters
replay exact. See `pi-number-height-gpt-web-cnumber-runtime.json` and
[the loader comparison](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#capture-the-numbers-height-with-its-width).

```bash
scripts/repo-python scripts/build.py --unit exact-first-cnumber-initialize-linked --compare --json
scripts/repo-python scripts/build.py --unit gpt-web-cnumber-runtime --compare --json
scripts/repo-python scripts/build.py --unit gpt-web-menu-connect-constructor-runtime --compare --json
scripts/repo-python scripts/build.py --unit exact-first-tile-texture-options --compare --json
```
