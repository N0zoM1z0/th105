# CDesignBase::load: current source and comparison frontier

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The callable span is `[0x0040B000, 0x0040BA6A)`. The configured CSV link
compares 2,696 bytes, including alignment and seven switch words. It has
53 differing bytes, all in ESP-relative displacements, starting at
`0x0040B0BA`. The switch words, 48 relative calls, 17 absolute operands and
120 EH bytes replay. After building `exact-first-csv-file-loading`, compare
this address with:

```sh
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```


## Exact: ordinary locals for the object inputs (2026-12-15)

`CDesignBase::load` (`0x0040B000`) is exact, 2,666/2,666 bytes in
`exact-first-csv-file-loading`, with the seven switch destinations and the EH
data. The only change from the 53-displacement state is that the per-object
inputs are separate locals:

```cpp
unsigned int input_texture;
int input_width, input_spacing, input_integer_digits, input_columns, input_fractional_digits;
unsigned int input_sprite_flags, input_gauge_flags;
int input_height;
```

instead of members of a local `ObjectInputs` record. The record made all nine
values one stack symbol, which VC8's stack packing could not split, so the
plain-map pair and the number spill colors sorted into the wrong homes.
Declaring `coordinate` inside the object loop instead is much worse (222
listing lines). The CNumber initializer and the COFF design-load probe stay
exact.

## All four direct calls now reach the real loader

`initialize_profile_ui` (`0x0043FCA0`) makes the four native direct calls to
`0x0040B000`. Use qualified `CDesignBase::load` calls on the four actual
`CDesignBase` globals, not the method-only Profile list view. The native
startup and cleanup edges also identify the adjacent shared font at
`0x006FD0B8` as the same `TextFontOwner194` used by the renderer. The Profile
initializer calls its real `configure` at `0x0043FD89`.

The joined VC8 image matches all 666 caller bytes, 19 relative calls, and 46
absolute fields (14 internal HIGHLOW). The four loader calls at `0x0043FD98`,
`0x0043FDA7`, `0x0043FDEB`, and `0x0043FE55` reach the same unexported CIL body.
The five globals have source-owned zero storage and exact 22-byte startup and
10-byte cleanup bodies with the selected CRT table entries replayed. Native
spacing between the globals and between the font and Design initializers
still needs final placement. Adding these callers leaves the loader payload
unchanged at 53 stack displacements; the 57 CSV merge regions and shared
resource-token proof still pass. The Profile globals instantiate the separate
no-argument tree `_Buynode` for the sentinel. The Design insertion proof
selects the payload overload and rejects a call redirected to the sentinel.
Naming the checked list endpoint in either the plain or number arm is neutral
on its own. Naming both shortens the payload to 2,688 bytes, and capturing
the endpoint before the number map insertion grows it to 2,744. Neither is
selected. Compiling the Profile caller as CIL also leaves the loader payload
unchanged, but inlines the caller's two title-texture loads and grows the
caller to 747 bytes. Keep the exact COFF caller for this link. See
`build/design-profile-cont18/` for the joined Profile, loader, map insertion,
and stack-trial evidence.

## Use the owned design for both result-screen lookups

The result-screen constructor `0x00454C70` calls `CDesignBase::find_object`
at `0x00454D6A` for IDs 10, 20 and 30. Call that member on the actual design
instead of casting it to a separate lookup view. The full **298-byte**
constructor and **101-byte** unwind graph still match; the two cleanup
states call the design and tile destructors. The selected constructor now
keeps the loader through the design vtable without a source substitution.
See `build/design-owner-live/global/{exact-first-scenario-result-constructor,result-eh,unexported-loader}.json`.

## Publish the gauge object directly after reading its position

Keep the gauge's map insert and `enabled_14` write in the gauge case.
This restores the entire 65-byte position/flip read at
`[0x0040B730,0x0040B771)` without moving the gauge call or changing any
other canonical byte. The full loader is now **53 differences in 2,696
bytes**. All seven switch destinations, 48 relative calls, and 120 cleanup
EH bytes replay. The 27 exact CSV peers, standalone gauge unit, and linked
104-byte `CNumber::initialize` still match. See
`build/design-current/cont22-{design-coverage,linked-csv}.json`.

In the old selected form, C2's `ItfPasInterf` sees the coordinate stores
as FP-only and the reader vtable loads as pointer-only, so it skips two
memory edges even though the points-to sets overlap. Writing the flag via
the same gauge object removes the FP-only classification. Binding a
separate `bool &` to the flag gives the old schedule, as does the helper
call. The read-only trace with direct publication reproduces the actual
linked payload (`cont22-gauge-publication-pas.log`).

The remaining differences are stack displacements.

### Keep an actual token object in the texture loader

`TitleResourceManager::load_texture` now passes a real `ResourceHandleToken`
to `acquire` and copies its four-byte representation only at the packed
handle boundary. Zeroing that object with `memset` preserves the target's
single DWORD initialization. Aggregate `{0, 0}` instead changes the
inlined loader frame and grows its payload to 2,700 bytes. Keep the typed
zero-and-copy form rather than aliasing an `unsigned` as a token.

The 99-byte texture loader and all 27 exact CSV entries still match. The
old and new links have identical `.text`, including the actual gauge and
number callees. `CDesignBase::load` remains at 53 differences; all 48
relative calls, seven switch words and 120 EH bytes replay. See
`build/design-current/cont35-{linked-csv.json,token-text.log,title-token-zero.log}`.

### Decode the packed token in its actual type

The release and lookup providers copy the packed DWORD into a real
`ResourceHandleToken` before reading its two WORDs. The selected CSV link
still matches the full **167-byte release** at `0x00405200` and the
**196-byte lookup** at `0x00417800`, including all 79 lookup EH bytes.
The loader remains at 53 differences. See
`build/design-owner-live/token-runtime/token-entries.json`.

The loader's [token acquisition](HANDLE_MANAGER_ACQUIRE_SOURCE_2026_11_04.md)
now matches its complete 364-byte body and 79-byte cleanup in the shared
wave/texture link. The loader remains at 53 stack-displacement differences.
Moving only the four checked rectangle reads into an inline helper or
passing the plain-map pair through an inline mutable-key adapter is neutral.
Extracting filename parsing and texture acquisition together moves the
loader's instruction boundaries. See `build/design-rectangle-live/stack-trials.log`.

### The native number spill membership is reproducible

In `CNumber::initialize`, storing spacing before columns admits the
converted spacing into the shared gauge-index/list-entry color. The
column spill then shares the number list receiver's color, as in the
native loader. C2's `AddStackElement` orders equal-size locals by reference
count, breaking a tie by which reaches that count first. The revised store
order lets spacing reach its second reference before columns. The later
scheduler still emits the same instructions apart from the spill homes.

Select the spacing-first order: it reproduces the target's spill reuse in
`load` and preserves the standalone initializer's exact 104 bytes. The
loader still differs in 53 bytes because the colors occupy the wrong homes.
The three tied groups at settled `ESP+0x4C..0x5B` need the order **map pair,
column/list receiver, width/list entry**, instead of **width/list entry,
column/list receiver, map pair**. The map pair shares its eight-byte color
with all five checked texture-loop iterator temporaries, whose pointer
stores are at color offset four. Sorting this pair first also fixes those
five stores. See `build/design-current/cont22-stack-interference/` for the
color trace and `goal-spacing-*.json` in the parent directory for the
configured replays.

The spacing-first trace also reproduces the complete 28-color sort and
physical homes. In the model, exchanging the pre-sort positions of the
section-count color and the handle/index color fixes the tag, object ID and
list-entry homes without moving any already-correct color. It does not fix
the number spill or map-return ties. This points to color creation order,
not declaration order (`build/design-current/cont31_stack_model.py`).

With the spacing-first membership and reference counts fixed, permuting
all equal-size/equal-count seed ties matches at most 23 of the 28 native
homes. Allowing one seed to cross a reference-count rank at the same
initial size raises the bound to 26; one best arrangement still swaps the
sprite pair and rectangle seed homes. The trace confirms the rectangle
seed joins a color born from the 12-byte number map result. Model its
order using that initial size, not its final 16-byte size. Named append
labels and an early return for an anonymous ID leave the 53-byte control
unchanged. Next test what changes reference counts or
which element seeds a color, rather than shuffling declarations within
a tie. Evidence: `build/design-current/cont35-{seed-size,seed-ties,seed-move-search,publication-blocks}.log`.

Changing reference counts alone is also limited in the current model.
Holding the 28 memberships fixed and varying the reference counts of up to
three individual elements by one or two, then recomputing both the birth
order and final sort, reaches at most 25 native homes. The best two-element
control increases the object-loop index and the plain-map input pair by
one reference each (23 homes). This assumes the existing order within seed-rank ties. Allowing ties
to move as well gives seven model solutions with two single-reference
changes and the same 28 memberships. Every solution needs a fourth
reference to the plain object's insertion pair. The other change is
either one fewer use of the texture token, or one more use in the
number-map/checked-iterator color. This makes the plain pair the first
place to look. Naming it, passing it through an inline by-value helper,
or reading its pointer back for the enable flag does not move the
homes. A C2 presort trace also shows why copying the pointer back with
`memcpy` does not help: the plain pair still has three references, and the
53 displacements are unchanged. Staging its key and pointer with
representation copies also leaves three references and regresses the plain
case's coordinate-read schedule. Keep the independent list argument; these
copies do not change the pair's lifetime. See
`build/design-live/pair-byte-trace.log` and `pair-byte-lifetimes.log` in the
same directory. Reusing the pair's pointer directly for the list append
changes the layout. Making the pair's key own the condition keeps all four
map-input color memberships and reference counts but worsens the plain case. Reversing
the writes to a mutable pair before its conversion is neutral. At the other
end of the texture loop, borrowing or copying the checked iterator before
subscripting also leaves all 53 differences unchanged. Explicitly placing
the rectangle seed and the number insert result in the same storage grows
the payload by 20 bytes. See
`build/design-current/goal-{plain-pair-trace,design-pair-construction-order,design-subscript-iterator,design-seed-result-lifetime}.log`.

Making the plain pair own the object pointer through either coordinate
read changes the frame or the plain case's schedule. Grouping the real
plain, sprite and gauge pairs in one workspace keeps the 2,696-byte
extent, but leaves 69 positional differences in the quick comparison.
Neither brings the loader closer than the selected 53 differences. See
`build/design-current/goal-{plain-pair-owns-object,design-publication-workspace}.log`.

Putting the independent list entry and map value in one constructed record
adds four bytes, even with the map member first or with the flag write
through that member. A separate map value and object reference for the flag
write leaves the 53 differences. Keep their storage independent. VC8 `/Z7`
and `/Zc:forScope-` leave the CSV link's `.text` identical, so neither changes
stack color order. See `build/goal-21/design/{plain-publication-pair-owner,front-end-profile}.log`.

The plain insertion's key type does not change its reference count. Signed,
unsigned and `unsigned long` keys passed through the same inlined helper all
leave 53 differences. The earlier whole-map `unsigned long` control used
`2e21cc86` plus the three edits in `build/design-current/goal_design_key_width.py`.

An ordinary registration object owning the real map `value_type`,
constructed inside the ID guard, emits the same payload as
the current helper. The C2 trace assigns its named `_registration` exactly
the baseline pair's three references. Inlining the branch by hand gives 67
differences with identical color membership, sort and homes: the extra 14
come from scheduling the second virtual coordinate read at `0x0040B5F2`,
not from a stack change. Borrowing the independent list entry by reference
or converting the pair inside the helper keeps the 53 differences. Building
the pair before the ID guard worsens the plain case. Moving the actual SDK
`insert` and its fixup to a separate CIL input with `/Ob1` is also neutral;
`/Ob0` moves the loader's boundaries. Constructing the pair between
coordinate reads or copying the list argument from it after insertion
also disrupts the plain-case schedule without changing the rectangle-seed
home. Returning a registration status and disabling the entry in the caller
leaves all 53 displacements unchanged. Constructing the pair before the
status test worsens the plain case (`build/design-rectangle-live/register-result-trials.log`). Naming the vector fill value, whether constructed locally or returned
by an inline helper, keeps the seed in the same slot. Preserve the separate
list argument and look for a change in pre-color lifetime. See
`build/design-current/goal-plain-publication-adapter.log`,
`build/design-current/goal-design-container-cil-owners.log`, and
`build/design-live/loader-lifetimes.log`.

The three 260-byte path buffers start 264 bytes apart in the target.
Giving them explicit eight-byte alignment independently is byte-neutral.
An aligned record for all three, or just for the two `_splitpath_s`
outputs, fixes the rectangle seed at `ESP+0x94` but moves other spills
and raises the residual to 63. Path grouping alone is not the missing
stack allocation decision (`build/design-current/goal-design-aligned-paths.log`). Explicit eight-byte alignment on the plain-map input pair and
rectangle default, alone or together, also leaves the same 53 stack
displacements. The combined trial has the same loader bytes outside the
relocation sites, even though the rest of the linked image is not identical.
See `build/goal-100/design-addressed-value-alignment-text.log`.

An explicit signature/count header enlarges the payload to 2,700 bytes.
Grouping the count with the coordinate scratch keeps the 2,696-byte
extent but moves more spills. Moving the list argument up to the plain
object's construction changes the coordinate-read schedule, not the four
measured stack homes. Nonthrowing annotations on the two real reader
implementations and forwarding through `read_file_buffer` leave the same
53 differences. Keep the separate stream words and the existing reader
boundary. See `build/goal-100/design-{stream-header-lifetimes,entry-lifetime-anchors,reader-boundary}.log`.

The typed texture result does not supply that change. Passing the handle
out by its `value` field or by the existing value-return overload leaves
53 differences. The presort trace shows why packing the token earlier does
not help: the token still has four references, and its group with the
returned handle and sprite texture index still has ten. Copying directly
to the success output also leaves every presort group unchanged. Separate
field zeroing changes the grouping and grows the payload to 2,700 bytes.
Keep the typed token and look at the checked-iterator and map-pair lifetimes
instead (`build/design-owner-live/token-presort.log`).

The count and handle declarations are not a useful lever on their own.
Reusing the zero assignment value as the texture loader's result word, or
using the loader's returned pointer, leaves the spacing-first payload
unchanged. A one-word count record or array is also neutral. Giving the
object count its own address adds a 29th color: it puts the checked-loop
iterator stores and column/list receiver at their native homes, but moves
the cleanup and other live homes (149 differences). Keep the shared count
and look for a change that reorders the existing colors rather than adding
one. Separate typed views of the shared count still compile to the same
53-byte residual; reusing the filename-length or texture-result word
instead disturbs the entry or loop layout. A cursor record combining the
bound and index does not help: using it for object traversal alone leaves
107 differences, and using it for texture traversal changes the extent.
See `build/design-rectangle-live/section-cursor-16.log`,
`build/design-current/cont42-section-lifetimes.log` and the
`cont32-count-for-each-loop` trace under `cont20-trace/`.

Using the checked iterator's arrow operator, or moving its actual throwing
range exit to COFF, does not improve the 53-byte control. With COFF, the
explicit nonreturning range exit preserves the instruction layout but does
not move the stack homes. Switching to the const `at()` overload on the
same mutable vectors, or forwarding the stock `at()` through an inlined
helper, also keeps all the homes. See `build/design-current/cont31-checked-coff.log`
and `cont33-checked-overload.log`. The gauge's split check/backing-load
idiom is byte-neutral when used for the sprite or number handle too.
Making a separate typed copy of the sprite handle moves the switch
instead of recovering a spill home (`cont34-checked-copy.log`).

The map's input pair is not the disk record. Reading the ID into a mutable
pair and filling in the object pointer after construction changes the
prologue and grows the payload to 2,704–2,720 bytes. Keeping the disk ID
separate and borrowing it or the object pointer in the publication helper
leaves the homes unchanged. Deducing the sprite and gauge pairs from the
derived pointer is also neutral; passing those pointers directly to the
list instead of capturing a base pointer changes the append code. On the
number side, coupling width and height in a record grows the payload, while
naming the tile receiver leaves the column and spacing homes unchanged and
worsens the code after their spills. Keep the existing boundaries. See
`build/design-current/cont46-{publication-records,derived-publication,number-channels}.log`.

Naming the returned iterator/bool pair or snapshotting the ID before
insertion leaves the 53 differences unchanged. Snapshotting the ID test
instead adds 20 bytes and changes the dispatch positions. A diagnostic
inline initializer that borrows the glyph width and height is neutral;
borrowing columns as well shrinks the payload by 24 bytes and moves stack
homes throughout the loader. In the texture loop, explicitly keeping the
rectangle byte offset widens the frame rather than recovering the native
cursor home. Keep the SDK `at(index)` induction. See
`build/design-current/cont50-{map-results,number-transport}.log` and
`goal-{map-owner-trials,rectangle-offset}.log` in that directory.

Delay neither dimension calculation in the number initializer: moving
height to the tile call or recomputing width there changes the number
arm's post-read schedule without moving the tied colors to their native
homes. Binding the returned handle before publishing it, using a named
map `value_type`, and introducing a local checked rectangle-vector view
all retain the 53-byte residual. Moving the shared coordinate into the
object input record expands the payload. See
`build/design-current/goal-{number-width-lifetime,design-live-groups}.log`.
Staging columns and both digit counts together in `CNumber::initialize`
keeps the same 53 differences. Copying the incoming float spacing by
representation instead changes the number case and raises the residual to
106 without moving the earlier homes. Keep the ordinary spacing assignment
(`build/design-live/number-metric-store.log`).

The remaining spill order is not sensitive to frame-pointer omission or
the full-optimization switch. Compiling the same source with `/Oy-`, `/Ox`
or a local speed pragma keeps the 2,696-byte payload and the same 53
positional differences. A local size pragma instead outlines enough code
to shrink the payload to 1,724 bytes. Keep the existing compiler settings;
see `build/design-current/goal-design-local-opt.log`.

The 16-byte rectangle's field types do not move those homes. Rebuilding
both the loader and its native vector providers with signed `long` in
place of the four signed `int` fields, or just the coordinate or dimension
pair, keeps the same 2,696-byte extent and 53 positional differences.
Separating the coordinates and dimensions into nested pairs is also
neutral when the vector allocator and destructor use the same type.
See `build/design-current/goal-design-rectangle-record-type.log` and
`build/design-owner-live/rectangle-subobjects.log`.

### Publication spellings do not move the homes (2026-12-15)

In the fast CSV relink the loader shows 104 listing lines of difference with
the selected mix (inline insertion in the sprite and gauge arms, the
`publish_design_entry` helper in the plain and number arms). All 15 other
inline/helper assignments across the four arms are worse (110 to 146).
Building the inserted pair with `std::make_pair`, an explicit
`std::pair<unsigned int, CDesignObjectBase *>` or the map's `value_type`, in
the helper, the inline arms or both, leaves exactly 104: the pair's spelling
does not change its reference count.

### The embedded number has native RTTI in the loader link

[`::CNumber`](DESIGN_NUMBER_LIFETIME_2026_10_21.md#keep-cnumber-at-global-scope)
now emits `.?AVCNumber@@` rather than a project namespace name. This closes
its type descriptor and the rest of its vtable/RTTI graph without changing
the loader's 53 stack displacements. Passing the plain object by reference
or moving the ID guard outside the insertion helper also leaves 53; moving
the position reads into that helper raises the overall residual to 117.
Returning the guarded pair's pointer for list insertion leaves 121
differences, and putting the append inside the same helper moves the switches.
Keep the insertion and append separate. Feeding `value.second` directly to
`push_back` does give the plain map pair its fourth reference in C2, but
eliminates the separate list-entry word and changes the receiver and list
colors. Copying the pointer through a local or a by-value append helper
changes the extent again; checked `insert(end(), value.second)` grows the
payload to 2,744 bytes. Returning the pointer for a later append keeps the
original 28 color memberships and the pair at three references. The next
control needs the extra pair reference without replacing the list argument's
independent storage. See `build/design-current/goal-design-return-pair-trace.log`
and the `goal-design-pair-{append-copy,list-insert}.log` controls.

### The real class vtable does not change the loader's stack order

Linking the real result-screen constructor and the other
`CDesignBase` virtuals keeps the loader through its vtable without
exporting it. Both forms still have the same 53 non-relocation differences
across the full 2,696 bytes, with the same call and fixup sites. The export
does not account for the stack displacements. A coherent RTM rebuild of
all three CIL inputs with the same headers is also unchanged at those
sites (`build/design-current/goal-design-coherent-compiler.log`).

The selected class is now `::CDesignBase`; `th105::CDesignBase` is a
source alias. The real result-screen constructor emits the native
`.?AVCDesignBase@@` descriptor at `0x006E6388`. The linked ten-slot vtable
at `0x006C08AC` and the full RTTI graph match **216 bytes with 24 named
HIGHLOW fields**, including both type descriptors and `IColor`'s own
hierarchy. COFF also proves the vector-deleting slot's weak reference to the
exact scalar-deleting body at `0x00421930`. See
`build/design-owner-live/global/{result-rtti,result-vtable-complete}.json`.

Replaying the affected units preserves all 180 accepted functions, plus
the Select and profile-deck constructor cleanup graphs. The complete
unexported loader replays 48 relative calls, 17 absolute fields, seven
switch destinations and 120 EH bytes. It still differs in the same 53
stack displacements. Sharing the list-entry pointer across the first three
cases raises the residual to 160; using one append after dispatch shrinks
the payload to 2,592 bytes. Keep the four appends while recovering the
pre-color lifetimes. See `build/design-owner-live/global/{replay.log,unexported-loader.json,list-entry-lifetime.log}`.

## Earlier: fetch the gauge handle after pushing both dimensions

Keep the SDK's index check before reading the dimensions, but delay the
actual indexed load until the call. Snapshot height before converting the
tag, and subtract two from the mode local in place. VC8 then pushes height
and width before loading the handle into ECX and moves the gauge pointer
through EDX into ESI. The call stays at `0x0040B72B` and the mode adjustment
is the native `SUB EAX,2`.

Only the tag and index displacements (`0x0040B70B`, `0x0040B713`) differ in
the 39-byte argument span. This fixes 35 argument bytes but introduces 32
scheduling differences in the following position and flip reads. The selected
loader is **85 differences in 2,696 bytes**. All seven switch words, 48 relative
calls and 120 EH bytes replay; the other 29 CSV payloads, the standalone gauge,
three base virtuals and linked `CNumber::initialize` are unchanged. See
`build/design-current/cont19-{design-coverage,linked-csv}.json`.

### Separate the read scheduling from stack placement

The earlier source at `7095bf6c` reproduces the 65-byte read sequence
`[0x0040B730,0x0040B771)`. Both forms reach `Schedule` with the same
registers and tuple order in that sequence. The older scheduling graph
places a memory dependency from each coordinate `FSTP` to the next reader
vtable load; the selected graph omits both edges and hoists the loads ahead
of the arguments. Naming the gauge receiver before the tag in the older
source reproduces the 32 new differences even without altering its
argument span. Wrapping coordinate reads or naming their destinations did
not restore the dependencies. Compare `build/design-current/cont20-schedule-dag/{old,selected}.log`
and `cont20-gauge-alias-frontier.log` before trying more read wrappers.

The dependency difference is not explained by the initializer's private
parameter order. Moving the receiver and mode around the three stack
arguments in six source orders leaves the named-receiver baseline at 85
bytes in every case. Passing the upstream member by reference also leaves
85. Passing the receiver directly and computing `kind - 2` in the call
can recover the complete 65-byte read sequence with the delayed handle
load still in place, but the gauge call and switch tail move earlier. The
selected setup and the native read order are therefore both attainable
with the late fetch, but not yet in one link. Keep the existing source;
`build/design-current/cont21-gauge-{arguments,call-boundary}.log` records
the rejected controls.

The selected link still produces the same 28 stack colors as before the
gauge change. Column and converted spacing occupy different colors from
the target, so reordering equal-ranked groups alone cannot fix the number
arm. The current read-only trace is
`build/design-current/cont20-trace/selected.log`. Splitting handle validation
from the fetch in the number arm is neutral by itself; staging both values
by value shrinks the body and moves other cases.

## The aligned range-error helper matches with a real COFF caller

The pinned SDK's `_Xran` for `vector<DesignTextureHandle>` reproduces all
123 bytes at `0x0040C350` when the real `CDesignBase::virtual_cleanup` is
compiled as a separate COFF caller. It has a normal REL32 reference to the
unexported CIL helper; `CDesignBase::load` still references the handle
specialization at `0x0040B3D5`. In the selected CSV link the helper inherits
alignment (`0x200000`) and is only 117 bytes. The mixed link sets own
alignment (`0x80000`); exporting just `_Xran` is a separate control that
sets the same flag and produces the same body. Moving the explicit
instantiation to a second CIL input without the COFF caller leaves it at
117.

Replayed all three calls, five absolute fields and the complete 79-byte EH
region in both aligned builds. The literal, vtable slots, `ThrowInfo` and
three catchable type records agree, as does the terminal CRT throw. Local
reproduction: `build/design-current/cont5_xran_real_caller.py` and
`cont5_verify_xran.py`; evidence: `cont5-xran-proof.json` and
`cont5-{align,xran-public,xran-real-trace}/trace.log` in that directory.

The mixed link's COFF cleanup is only 279 bytes and calls the helper; the
native 310-byte cleanup tail-jumps to it and remains exact in its own unit.
The [merged CSV proof](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md#retain-the-two-native-vector-range-frames)
now matches both typed instantiations at the loader's original call sites
without changing its cleanup provider. The loader's 88 non-relocation differences
are unchanged. In the gauge arm, a record for the dimensions and signed tag
does not recover the late handle fetch. Retain the SDK subscript and
separate argument lifetimes (`cont5-gauge-inputs.log`).

## Checked rectangle reads and map publication keep the same stack homes

Giving each texture-loop rectangle read its own checked reference, moving
all four reads into an inline helper, or passing the field as a typed
member pointer keeps the 2,696-byte layout and the same 88 positional
differences. The rectangle cursor at `0x0040B11D` stays at `ESP+0x24`
instead of `+0x28`. Grouping the filename length and loaded handle into a
real input record changes the extent to 2,720 bytes. Passing the map ID by
reference or moving its guard outside the publication helper also leaves
the seed/map slots unchanged. Keep the existing calls; check group
membership before another stack-sort trial. See
`build/design-current/continuation2-{rectangle-reads,publication}.log`.

## The aligned tile provider does not recover the loader's stack layout

The real aligned number link still matches `CNumber::initialize` at 104/104.
Changing only the CSV link's tile provider from COFF to that CIL input grows
`CDesignBase::load`'s payload from 2,696 to 2,748 bytes. Preserving the tile
entry grows it to 2,756, even with an exact outlined number initializer.
Keep the separate links: recovering the number entry does not recover its
inlined loader context. See `build/design-current/goal-{aligned-number.json,tile-visibility.log}`.

Moving only `default` leaves the loader unchanged. Reordering real case
bodies moves their emitted blocks, and moving an entire arm into an inline
builder changes layout or makes the body worse. Neither gets the native
seed/map ordering. In the gauge arm, copying the handle's scalar token
instead of binding its checked reference does fold the indexed load, but
it still reads before either dimension and puts the initializer call two
bytes early. See `build/design-current/goal-{arm-order,arm-builders,gauge-call,gauge-dim-transport}.log`.

## Keep the SDK list insertion in the number arm (2026-12-10)

The number arm can use `objects_14.push_back(entry)` like the other arms.
It emits the same canonical 2,696-byte payload as the explicit SDK `_Insert`,
including all seven switch words and the same 120 EH bytes. The 88 mismatches
remain; in particular, changing the list spelling did not move the number
receiver from `ESP+0x50` to `+0x54`. The full CSV link reproduced its 23
exact bodies, and the standalone gauge initializer and three base virtuals
also stayed exact. Reports: `build/design-current/push-back-{linked,coff}-dec10.json`.

Moving the number's width/height, column or spacing file reads out of the
input record changes the loader's extent. The struct keeps the target's
address-taken inputs together; the open problem is the later spills of
converted spacing, column and list receiver, not the file-read destinations.
Binding column by reference or changing the number-arm list receiver's
spelling leaves those spills unchanged. See
`build/design-current/number-trials-dec10.log`. Passing the intact input
record into an inline glyph setup helper leaves all three late stack homes
unchanged, even when the helper owns the six glyph reads. In contrast,
wrapping the gauge's texture read, checks and setup changes the loader's
extent from 2,696 to 2,704 bytes. Keep setup at its current sites; see
`build/design-current/arm-scopes-dec10.log`.

## The gauge receiver move can match without fixing the handle fetch

In the selected 39-byte span after the handle bounds check, VC8 materializes
an indexed slot address before loading either dimension. Copying the handle
by value folds that into one load. Naming the `CGage` receiver between the
kind and width captures then recovers the native `LEA EDX,[EDI+0x18]` and
`MOV ESI,EDX` and keeps the call at `0x0040B72B`. The resulting span is still
wrong: it fetches the handle before the dimensions, reads the tag after all
three pushes, and lowers `mode - 2` to `ADD EAX,-2` rather than `SUB EAX,2`.
This separates the receiver move from the late indexed fetch. Moving the
receiver earlier or giving it to the flip helper does not solve that order.

Separating the SDK check from the fetch brings the backing-vector load past
the height push and keeps the receiver move, but moves the initializer call
four bytes early. Keeping the converted mode alive instead emits the native
`SUB`, but spills the width and moves the call two bytes late. These controls
are in `build/design-current/cont12-gauge-{lateslot,after-check}.log`.
Switching the mode or dimension parameters from `int` to `long` is neutral
with the selected handle reference. Changing the callee's handle parameter
from the four-byte class to `unsigned int` is not: LTCG passes the token in
EAX and mode in ECX, emits `RET 8` and shrinks the callee to 359 bytes. The
native 360-byte callee takes the handle on the stack and mode in EAX, with
`RET 12`. Keep the class parameter and change the lifetime at the caller
(`build/design-current/cont17-gauge-scalar.log`).

Building the existing `AngleLookup.cpp` provider as its own CIL input, first
or last, also leaves the loader's body unchanged apart from link addresses.
The separate CIL alignment context that recovered the archive vector call
is not a lever here. Using the SDK's public `list::insert(end(), entry)` in
place of `push_back` grows the loader even when changed only in the number
arm (2,772 vs 2,696 bytes). Keep the selected source. The fresh formal
comparison still has seven matching switch words, 48 replayed calls and
120 matching EH bytes, with 88 mismatches starting at `0x0040B0BA`.
See `build/design-current/cont12-{alignment,publication}.log` and
`cont12-selected-formal.json`.

## Keep the gauge initializer's argument order

The selected `0x0041B280` also matches all 360 bytes in the CSV link, not just
in standalone COFF. The size query and all seven constant references replay.
Two parameter orders reduce the loader's positional count from 88 to 87,
but cost 18 or 26 bytes in the initializer. Keep its current private call
shape. Explicit SDK map `value_type` objects in place of `make_pair` also
leave the loader's seed and list slots unchanged. See
`build/design-current/{gauge-compare,map-values}-12.log`.

## Let LTCG see the rectangle fill without changing its ABI

Give filename, directory, combined path and signature independent locals.
This recovers their native homes `ESP+0xD4`, `+0x1DC`, `+0x2E4` and `+0xAC`
when LTCG can see the SDK's rectangle fill. The number's map insertion result
now shares the rectangle seed slot, as in the target. The frame remains
`0x3E8`. The payload drops from 115 to **88 differences**, with 27 bytes
fixed and none lost. The first difference is now the seed store at
`0x0040B0BA`: `ESP+0x8C` instead of `+0x94`.

An unexported CIL fill changes the private call and shortens the rectangle
constructor. Compare the public cdecl fill in `exact-first-csv-file-loading`
to retain the original entry: the fill matches **55/55** at `0x0040CE10`,
and its caller matches **180/180** at `0x0040C610`, including the catch and
EH records. Neither compiler helper adds authored credit. The loader's
seven switch words and 120 EH bytes, 22 exact linked peers and four exact
standalone entries all replay unchanged. See `pi-fill-paths-design-replay.json`,
`pi-fill-paths-rectangle-provider-replay.json` and the two unit reports in
`build/design-load-work/`.

The seed and three map arguments are tied in VC8 SP1's stack sort.
`StkColorCmp` (`0x10BEBB30`) compares the buffer class first, then the
integer score `1000 * references / size`. The seed shares a 16-byte group
with the number's map result and has six references; the plain, sprite and
gauge insertion arguments each have three references in eight bytes. All
four score 375. `QSortColors` uses an unstable midpoint-pivot sort, so
changing another group can reorder the tie without changing any of those
four objects.

Starting at `ESP+0x84`, the selected order is plain, seed, sprite, gauge;
the native order is plain, sprite, seed, gauge. Grouping the ID and tag or
splitting the sprite/gauge flags out of `ObjectInputs` gives plain, sprite,
gauge, seed instead. Grouping the path buffers gives gauge, plain, seed,
sprite: the seed reaches `+0x94`, but the sprite pair is still wrong.
The read-only traces reproduce the ordinary linked payloads. The useful
next step is a source change that recovers the native order while keeping
the four path/signature homes and the current cleanup receivers. See
`pi-design-stack-sort-*.txt` and `pi-design-record-partition.txt` under
`build/design-load-work/`.

Naming the seed or map pair, or assigning the pair's fields in a wider
scope, leaves the payload unchanged. Brace-initializing the seed keeps its
home but delays its zero stores past the constructor's argument pushes.
Keep the count-only constructor. Reusing the sprite pair's second member
for the list append changes the frame and moves case entries. See
`pi-design-seed-map-colors.txt`, `pi-design-insertion-temporary.txt` and
`pi-design-sprite-binding-lifetime.txt` in the same directory.

Track three groups separately: tag/ID/list entry, map arguments plus seed,
and map return buffers. The native tag goes before the ID and list-entry
words; the native map return buffers are in sprite, plain, gauge order
instead of gauge, plain, sprite. A model of C2's midpoint partition at
`0x10BEBBB0` reproduces all 28 groups in the selected trace. In that model,
no one input-pair swap corrects two of the three groups. This narrows the
search to changes that affect more than one group, not new spellings of
one temporary.

The number arm also needs different group membership, not just a different
sort. With ESP measured after the prologue, the selected column spill
(`0x0040B920`) shares `+0x28` with the gauge index spill and the plain
object's list-entry pointer. Native puts the column at `+0x54` and the
other two at `+0x2C`. The selected converted spacing (`0x0040B924`) shares
`+0x50` with the number list receiver (`0x0040B9C7`); native puts spacing
at `+0x2C` and the receiver at `+0x54`. The width and list entry already
share a word in both builds. Use these pairs to check C2's grouping before
working on the final sort. A converted `const long &` for columns keeps
that spill at `+0x28` and the list receiver at `+0x50`, but moves spacing
into `+0x18` after the last read of the checked vector base there. Binding
the original `int` field by reference is neutral. A `const float &` for
spacing leaves it at `+0x50` and moves the conversion ahead of the check.
Naming the checked handle reference separately instead shrinks the payload
to 2,676 bytes. Keep the selected placement. Evidence in `build/design-current/`:
`cont7-number-windows.log`, `cont7-checked-number.log` and `stack-sort-selected.txt`.

Giving the number arm a separate list argument adds 84 byte differences
without changing the presort scores or the sorted order. Reusing the
plain arm's publication helper in the sprite arm likewise preserves the
sort and adds 28 differences. Explicit map `value_type` temporaries are
byte-neutral across all four arms. Keep the selected lifetimes; compare
presort group order and membership before inspecting changed instructions.
The traced links reproduce the untraced payloads. See
`build/design-current/stack_order.py`, `stack-sort-*.txt` and `map.txt`.

Reading the object count into a different word recovers the five stores of
the checked vector base at `ESP+0x50`, but moves the vector and count homes,
changes its cleanup receiver and raises the total to 185 differences. Reusing
one loop index adds six differences without fixing any. Keep the count word
shared and the indices separate. See `pi-design-load-cursor-scope.txt`.

Changing the one-byte tag's declaration scope or giving it a one-field
record leaves the loader unchanged. Returning it by value from an inline
reader keeps the payload size but moves case 6. C2 puts the selected tag at
`ESP+0x2F`, after the list-entry slot; native puts it at `+0x27`, just before
the cursor/object-ID slot. Follow those neighboring slots rather than trying
more tag declarations. See `pi-design-tag-storage-order.txt` and
`sol137-frame-PiDesignSelected88.txt`.

Making the gauge initializer a `CGage` member keeps its private ESI/EAX
entry, all 360 callee bytes and the complete loader payload. The checked
handle lifetime matters more: a by-value local folds the indexed load but
puts the call and case 6 two bytes early. Passing a width/height record by
value keeps the caller's original schedule in the best control but changes
eight bytes in the initializer. Keep the checked handle reference and scalar
dimensions. Moving the real initializer into another CIL input, before or
after the loader, reproduces both the complete loader payload and all 360
callee bytes. Native COFF loses that caller shape. The scheduling gap is
not explained by a CIL input boundary. See `pi-design-visible-fill-gage-member.txt`,
`pi-design-visible-fill-gauge-values.txt` and `pi-design-gage-provider-boundary.txt`.

The selected subscript already forms a slot address before the dimension
loads at VC8 SP1 C2 `Color` entry. Separating the check and fetching through
`_Checked_base(begin())` adds an iterator-construction guard. Reading the SDK
backing pointer instead keeps the original number of checks and emits a single
indexed fetch, but also folds the owner's `+4` vector adjustment into the base
load. With a separate checked index, the post-check span shrinks from 39 to
34 bytes and case 6 moves five bytes early. Computing the mode separately while
binding width by reference keeps the 39-byte span and emits `SUB EAX,2`, but
still materializes the slot and raises the count from 88 to 89 differences.
All three traced links reproduce their untraced payloads, and the gauge
initializer stays 360/360. Keep the SDK subscript; the slot-address difference
starts before register allocation. See the `pi-design-gauge-*-access.txt`,
`pi-design-gauge-argument-flow.txt` and `pi-design-gauge-color-*.txt` logs
under `build/design-load-work/`.

All nine emitted Design origin anchors still verify. In both images, the
CSV deque parent calls the typed helpers at `+0x2DB`, `+0x44D` and `+0x4CB`,
and all six helper bodies match. The [CSV deque checker](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md)
now derives those source call offsets from the linked image.

### The vector range-error callee is a different frame variant

The two SDK `_Xran` instantiations emitted for the loader have the same
117-byte shape as the byte-vector helper at `0x0040A8A0`. Binding the call
and data roles also reproduces that helper's GS handler and unwind action.
The loader calls `0x0040C350` instead. This complete 123-byte body starts
with an EBP setup and `AND ESP,-8` and ends at the `__CxxThrowException`
call at `0x0040C3C6`. After the six-byte prologue, only frame and local
displacements differ. The throw message, exception types, FuncInfo fields
and unwind state agree. This identifies a generated VC8 vector `_Xran`
variant, now excluded in the origin ledger. The [mixed caller control](#the-aligned-range-error-helper-matches-with-a-real-coff-caller)
reproduces the aligned frame without changing the selected link. The exact
Design cleanup at `0x0040BB40` independently uses this
helper at `0x0040BC25`; its linked unit still matches both selected functions.
See `pi-design-range-error-frame.txt` and `pi-design-xran-cleanup-formal.json`
under `build/design-load-work/`.

## Capture the number's height with its width

Compute `bottom - top` beside `right - left` in `CNumber::initialize`,
before publishing the glyph fields. When VC8 inlines this initializer into
the number arm, it recovers the native x87 store order, scale writes and
tile arguments. All 61 changed bytes are between `0x0040B929` and
`0x0040B971`: 57 now match, and the other four are stack displacements.
The full payload drops from 172 to **115 differences**. The frame, all
seven switch words, 120 EH bytes and other arms are unchanged.

The standalone initializer is still the same 102-byte candidate. The
312-byte number renderer, 728-byte menu constructor, both getters,
four standalone design entries and all 22 linked CSV peers still match.
The bitmap and package opener candidates are byte-identical to their
previous linked comparisons. See `pi-number-height-design-replay.json`
and `pi-number-height-*.json` under `build/design-load-work/`.

The number arm has 15 remaining displacement differences. In particular,
native keeps converted spacing at `ESP+0x2C` and reuses the width spill at
`ESP+0x58` for the list entry; the candidate uses `+0x50` and `+0x4C`.
Snapshotting height in the loader before the checked handle lookup does not
substitute for capturing it inside the initializer. Naming the map pair or
restating the registration guard leaves these homes unchanged. In the
current linked loader, binding the computed dimensions or the existing
float parameter by reference inside `initialize` is also neutral. Binding
converted spacing by reference in the loader instead adds 58 differences.
See `pi-design-number-value-owners.txt` in the same directory.

## Restore the header order with a separate signature word

Give the signature its own word in the file scratch record and construct
`rectangles` with the SDK's count-only constructor. The signature address
now takes a long displacement, and VC8 zeros all four rectangle fields with
one register. The second read, vector constructor and handle assignment land
at their native addresses without a jump over alignment before the texture
loop. The full payload drops from 295 to **181 differences**. All seven
switch words, all 120 EH bytes and every object arm are unchanged.

Keep all three path buffers together in that scratch record. This brings
back both native combined-path operands and reduces the full payload to
**172 differences**. The target spaces the buffers 264 bytes apart, while
the record spaces them 260 bytes apart; the filename and directory still
start eight and four bytes late, respectively. A record with explicitly
aligned buffers shifts the EH receivers instead. The signature still needs
its native `ESP+0xAC` home, and the rectangle seed is eight bytes late.

All 22 exact linked peers and four standalone entries keep their canonical
bodies. See `pi-design-file-scratch-replay.json`,
`pi-design-file-scratch-exact-first-csv-file-loading.json` and
`pi-design-native-path-ownership.txt` under `build/design-load-work/`.

## Isolate the signature address from the frame size

An eight-byte-aligned record containing the zero rectangle and then the
signature puts the first read at the native `ESP+0xAC`. It keeps all seven
switch words and both initializer calls in place. But it grows the frame
from `0x3E8` to `0x3F0`, moves both EH receivers and leaves the seed at
`ESP+0x9C` rather than `+0x94`. Aligning the record type or only its local
instance gives the same 182-difference payload. The unaligned record moves
the file receiver four bytes earlier; the shorter load forces a jump over
unreached alignment before the texture loop.

Returning the rectangle vector from an inline factory introduces an outlined
call, so it does not isolate the native seed lifetime. Moving only the
combined path buffer into the texture loop also grows the frame to `0x3F0`:
its address moves by eight bytes and the signature stays outside its native
slot. Naming the checked index, handle slot or individual rectangle
receivers is byte-neutral. These are controls with the fill in native COFF;
the visible-fill comparison above resolves the paths and signature without
that extra frame space. See `pi-design-header-align-object.txt`,
`pi-design-rectangle-factory.txt` and `pi-design-texture-section-scope.txt`
under `build/design-load-work/`.

## Recover the coordinate store order through guarded publication

Keep the nonzero-ID test, map insertion and disable store together in an
inline helper for the plain, gauge and number arms. VC8 now loads the next
reader vtable slot before storing X in the plain arm and before storing both
coordinates in the number arm. All 42 changed bytes match the target, bringing
the full payload from 337 to **295 differences**. The plain arm now differs
only at seven stack displacements. The gauge arm is unchanged. Keep the
sprite's registration inline at its current site: using the helper there
moves its coordinate stores out of order.

All seven switch words and 120 EH bytes are exact. The 22 linked peers and
four standalone entries still match. See `pi-design-object-publication-replay.json`
and `pi-design-object-publication-exact-first-csv-file-loading.json` under
`build/design-load-work/`.

## Restore the sprite's checked texture setup

Bind the sprite receiver before looking up the checked rectangle. This
recovers exactly 24 bytes, all between `0x0040B47F` and `0x0040B4C3`.
The 116-byte sprite prefix matches again, and the late setter window
`[0x0040B4CB,0x0040B4FE)` has one mismatching byte, the saved index
operand. The full payload drops from 361 to **337 differences** without
changing dispatch, cleanup or other cases. See `pi-design-sprite-check-replay.json`
and `pi-design-sprite-check-exact-first-csv-file-loading.json` under
`build/design-load-work/`.

## Restore the plain object's insertion schedule

Bind the plain object's pointer after reading its position, and use that
same pointer for both map and list insertion. VC8 spills it just before the
Y store at `0x0040B609`, puts the map call back at `0x0040B63E`, and loads the
list head before adjusting the receiver. The plain arm at
`[0x0040B5B8,0x0040B66D)` drops from 85 to 21 differing bytes; no bytes outside
that arm change. The complete payload has **361 differences** with all seven
switch destinations and 120 EH bytes still exact.

The remaining plain-arm differences are the X-store schedule around the
second read and seven stack operands through insertion. The linked peers and
four standalone design entries are unchanged. See
`pi-design-base-position-replay.json` and
`pi-design-base-position-exact-first-csv-file-loading.json` under
`build/design-load-work/`.

## Earlier: select the full-size loader with all seven switch destinations

Use the same count word for both sections, as the target does at `ESP+0x44`.
On the typed-input form below, that is enough to restore the rectangle
cleanup receiver at `EBP-0x3D0`. That 2,696-byte payload fell from 902 to
**425 differences**. All 120 EH bytes, all seven switch words,
and the final shared tail at `[0x0040B9DA,0x0040BA6A)` match. The gauge and
tile initializer calls and all four list allocations are back at their
native addresses. The first mismatch is the filename buffer at `0x0040B068`.

All 22 accepted linked peers and four standalone design entries replay
exact, and the other two incomplete linked payloads are unchanged. The
shared number initializer's standalone body is byte-identical to its prior
102-byte candidate. Its renderer, the menu constructor and both getters
remain exact. See `pi-design-native-dispatch-exact-first-csv-file-loading.json`
and `pi-design-native-dispatch-replay.json` under `build/design-load-work/`.

## Isolate the three-byte header drift

A control that reads the signature into the not-yet-used filename buffer
and uses the vector's count-only constructor restores the header's native
instruction boundaries and removes the extra alignment jump. It recovers
124 bytes, all in the header, for **171 differences** in the full payload.
All seven switch words and the cleanup regions still match. Keep this as a
control: the target reads the signature into a separate stack word, not
into either filename buffer. The selected form above uses a separate word.
See `pi-design-signature-buffer-control.txt` and
`PiDesignHeaderNow-sig-scratch-filename+seed-count-only-replay.json` under
`build/design-load-work/`.

Value-initializing the rectangle seed alone makes VC8 use one zero register for
all four stores, in the native order. The first header read still takes a
short stack displacement at `0x0040B095` (settled `ESP+0x4C` instead of
`+0xAC`). The second read, constructor and vector assignment consequently
land three bytes early. VC8 leaves a jump over an alignment LEA before the
texture loop at `0x0040B120`, so all seven switch destinations stay in place.
The formal closed-body comparison rejects that extra gap. Keep the selected
seed and work on the signature's lifetime and storage; changing the seed to
value initialization alone does not recover the header. See
`pi-design-header-after-dispatch.txt` and the `seed-value-init` build under
`build/design-load-work/`.

## Earlier: recover all seven switch destinations in a control

One typed input record shared by the object arms puts the number fields
and both flip flags in their native homes: sprite `ESP+0x78`, gauge `+0x7C`.
With the whole gauge object passed to the flip helper, all seven switch
words and all 120 EH bytes match, but the number initializer calls the tile
eight bytes early, leaving a 2,688-byte payload.

Publishing the glyph width before the other number fields restores that
call at `0x0040B982` and the native 2,696-byte extent. With the gauge entry
bound before its ID test and a separate output path buffer, the full control
has **482 differences**. All seven switch words, four list allocation sites,
48 REL32 and 24 HIGHLOW fields replay. The rectangle cleanup still takes
`EBP-0x3D4` instead of `EBP-0x3D0`; a read-only C2 trace places the rectangle
vector four bytes too low while leaving the file owner and input record at
their native homes. The shared section count above resolves that cleanup
without changing the dispatch or the complete extent.

See `pi-design-gauge-typed-input-scratch.txt`,
`pi-design-rectangle-cleanup-headers.txt` and the `+entry-id+paths-separate-path`
replay under `build/design-load-work/`.

## Select the sprite/gauge form with the native cleanup frame

Put the number texture index in the same local record as its columns and
spacing. Keep the independent dimensions and precision records and the
inline gauge flip operation. This moves the file owner back to `EBP-0x3A8`
without losing the native 2,666-byte callable extent. The selected linked
payload has **902 differences in 2,696 bytes** (previously 1,277), all 120
cleanup EH bytes match, and six of seven switch words are exact. The late
sprite setter window at `[0x0040B4CB,0x0040B4FE)` differs at two bytes; the
older form differed at 42.

The number entry remains five bytes late (`0x0040B7F2` instead of
`0x0040B7ED`). Passing the whole `CDesignGage` to the flip helper restores
the initializer call at `0x0040B72B` and the object-relative scale stores.
That control retains exact EH but the flags are still at `ESP+0x74` instead
of `+0x7C`, so its read is three bytes shorter and the payload falls to
2,688 bytes. Splitting or moving the number dimension and precision records
does not fix that control. Compare the flags home next. See
`PiDesignLayout-flip-object-replay.json` and `pi-design-intact-gauge-flags-homes.txt`.

The texture loop has 25 differing bytes instead of nine. The linked unit's
22 exact peers and four standalone entries remain exact, and the other two
nonexact linked payloads are unchanged. See
`pi-design-number-layout-{formal,replay,standalone}.json` under `build/design-load-work/`.

## Earlier: restore the callable extent in the sprite/gauge control

Starting from the direct sprite setter control below, bind the checked gauge
handle before taking the height, kind and width. That puts the gauge call
back at `0x0040B72B`: only four stack operands differ in the preceding
151-byte gauge prefix. The flags read still uses a short stack displacement
(`ESP+0x68` at the read address calculation instead of `+0x80`), so the
number entry starts three bytes early.

Separate the number dimensions, layout and precision into three small
records, then inline the gauge flag read **together with** its scale updates.
This control restores the 2,666-byte callable extent and 2,696-byte payload,
with **933 differences** and six matching switch words. Inlining just the
flag read does not do this. The file cleanup still uses `EBP-0x3AC`, and the
initializer call and number entry are now eight and five bytes late,
respectively. This isolated the call schedule and stack homes before the
number layout was changed. See `pi-design-gauge-placement-inline.txt` and
the `+flip-gage` replay under `build/design-load-work/`.

## Recover the sprite's late indexed handle load

Keeping ordinary `vector::operator[]` in the setter call, with both negated
pivots in the argument expressions, restores the early virtual slot load and
late backing-array read. At `[0x0040B4CB,0x0040B4FE)`, 49 of 51 bytes match in
place. The two differing bytes are the saved owner and checked index
operands. The control enters the plain case at `0x0040B5B8`, but the gauge
arm is six bytes early, and both EH cleanup receivers move. Forcing either
SDK subscript inline or returning the checked index by reference does not
improve that form.

Giving the object count its own read destination and putting the three path
buffers in one record recovers six of seven switch words (sprite, plain and
all gauge entries). Only the index displacement at `0x0040B4F4` differs in
that 51-byte window. The complete control emits 2,664 callable / 2,692 payload
bytes with 1,209 differences; the number entry is three bytes late, and the
file cleanup still reads `EBP-0x3AC` instead of `EBP-0x3A8`. Aligning the
record's buffers restores their native 264-byte spacing but grows the frame
and loses the matching vector cleanup. The target reads both section counts
into `ESP+0x44`; overlaying them in this control recovers the shared storage
but loses the gauge destinations again. Keep the selected 2,696-byte build;
work on the receiver/count lifetimes with the direct setter expression as a
control. See `pi-design-sprite-transport.txt`, `pi-design-aligned-paths.txt`,
and `pi-design-count-overlay.txt` under `build/design-load-work/`.

## Recover the shared coordinate home

Keeping the six number arguments in one local record restores the settled
`ESP+0x14` coordinate word in all four object arms. All eight `FILD`
operands and their corresponding four-byte file reads use that home; the
previous build used `+0x10`. The file fields are still read separately, in
order. The complete 2,696-byte payload improves from 1,283 to **1,277
differences**. The 116-byte sprite prefix, shared list tail, all 120 cleanup
EH bytes and 20 linked peers remain exact, as do the four standalone gauge
and base entries. The base and gauge arms start six bytes later than in the
previous build, and the number arm still starts at `0x0040B7FB`.

With the same record, copying the checked sprite handle before the pivots
recovers all eight texture-loop index displacements *without* losing either
cleanup receiver. Only the vector receiver at `0x0040B1C8` remains wrong in
that 703-byte loop. That control still shortens the complete payload to
2,688 bytes and shifts later code; keep the later handle copy. See
`sol-turn38-selected-fields-formal.json`, `sol-turn38-selected-fields-proof.txt`
and `sol-turn38-number-sprite-coupling.txt` in `build/design-load-work/`.

## Earlier: native list growth and rectangle cleanup

A guarded posttest object loop and the SDK's insertion at the explicit list
end in the number case recover the native four `_Buynode` calls and one
shared `_Incsize` call. The posttest loop alone merged all four allocations.
The selected source retains the native node and head registers (EDI and ESI)
after the shared growth call. Its list receiver spill is still `ESP+0x1C`
rather than `+0x54`.

Naming the sprite's two negated pivot coordinates before the virtual call
restores the file cleanup home. The 46-byte GS handler, both 11-byte funclets,
FuncInfo and unwind map all match.

Keeping the sign-extended gauge kind before reading its texture index
restores the native **2,666 callable / 2,696 payload bytes**. The
703-byte texture loop differs at nine bytes: one in the saved
texture-vector receiver (`ESP+0x20` instead of native `+0x18`) and eight in
the index home (`ESP+0x24` instead of `+0x20`). Selecting the bitmap loader's
private declaration restores the order of the height zero and path address
at `[0x0040B197,0x0040B1A0)`. Those are the only nine changed bytes in the
full payload, reducing differences from 1,292 to **1,283**
(`build/bitmap-texture-work/sol501-design-replay.txt`). The receiver and
index are already spilled before the loop. Naming the per-texture path,
return value, checked slot or index was byte-neutral, and reusing the later
object index did not recover the homes (`sol486-texture-loop-lifetimes.txt`
under `build/design-load-work/`).

The shared insertion tail and loop back-edge match at
`[0x0040B9DA,0x0040B9FE)`. Only the sprite destination matches; the gauge and
number bodies still need work. Moving the gauge kind read after the checked texture access
shortens the payload by eight bytes even when height is captured first as in
the target. Naming the width or copying the index does not prevent that change.
The cleanup regions stay exact, but the number destination moves. Keep the
early kind read while investigating how the target retains the checked index
across the argument setup (`build/design-load-work/sol-turn8-gauge-arguments.txt`).

Binding the number object's base pointer before the ID test gives the map
insertion and SDK list insertion the same typed entry. VC8 now saves the
entry before the branch, as in the target, and both calls land at their
native addresses. Only seven stack displacements differ in the 83-byte
span `[0x0040B987,0x0040B9DA)`. The rest of the payload is unchanged, reducing
the complete comparison from 1,411 to 1,355 unequal bytes. The same typed
entry in the sprite case restores the order of the pointer spill before the
ID branch and the list head load before the receiver adjustment. Only
`[0x0040B56E,0x0040B5AA)` changes, bringing the payload to **1,353 unequal
bytes**. Both sprite insertion calls still start 11 bytes late.

Formal replay verifies all 48 REL32 and 24 HIGHLOW fields, including the
seven switch words. It checks the eight installed vtables against their
primary RTTI and all 54 virtual slots before replaying vptr stores. The
complete `%s%s` and IEEE `-1.0f` literals are checked separately. Formal
and local replay give the same canonical payload SHA-256
`9e4254b4514c61d84948f37b4c29ba6001c9e40a21f906000612ff15c09ea76a`.

The loader now looks up the checked handle slot before computing either
pivot, then binds the sprite and copies the typed handle. This recovers all
116 bytes at the start of the sprite case (`0x0040B437..0x0040B4AB`) and reduces
the full comparison from 1,347 to **1,292 differences**. The frame, cleanup,
switch words and shared list tail are unchanged. In the 88-byte pre-dispatch
block, only the two kind-byte displacements regress (`ESP+0x27` to `+0x2F`).
The two sprite insertion calls remain 11 bytes late. The next divergence
within handle transport is at `0x0040B4CB`: the candidate materializes and
spills the checked slot address, while the target keeps the index and reloads
the vector base just before pushing the handle value.

Separating the SDK subscript's range check from the backing-array read confirms
that the late indexed load does not require a different handle type. Using
`begin()._Checked_iterator_base()` adds an invalid-parameter edge from iterator
construction. Reading the SDK backing pointer directly after the same range
check avoids that edge. Passing the element by value directly in the virtual
call then keeps the index until the argument push and restores the call to
`0x0040B4FC`. That control still moves both cleanup receivers and shortens the
payload to 2,680 bytes. Expressing the pivots directly restores both cleanup
receivers, but spills the backing pointer and puts the call eight bytes late.
Keep the existing subscript and investigate the receiver/pivot lifetimes, rather
than retaining the split SDK access. The serial probes and complete payload
comparisons are in `build/design-load-work/sol-next-checked-slot.py` and
`SolNextDesign-sdk-data-*-replay.json`.

An inlined check that returns the validated index keeps both cleanup
receivers while retaining the late backing-array read. It moves the sprite
insertion calls to `0x0040B587` and `0x0040B5A8`, two bytes before their native
sites rather than eleven bytes after. The base and gauge destinations are
also two bytes early, but the number destination is one byte late and the
payload is 2,684 bytes. The sprite's vtable lookup remains after the argument
loads instead of before them. Separately, calling the setter directly through
`object->sprite_18` with the original checked slot restores all eight texture
index operands, but moves the file cleanup receiver. These two controls give
separate leads for the call schedule and frame packing (`SolNextSprite-*-replay.json`
under `build/design-load-work/`).

Copying the checked handle before computing the pivots restores all eight
texture-loop index operands. Only the vector receiver at `0x0040B1C8` still
misses in that 703-byte span (`ESP+0x2C` instead of `+0x18`). The same change
makes the complete payload eight bytes short and moves the file cleanup
receiver. An explicit range test followed by ordinary SDK subscript adds a
second invalid-parameter call, so VC8 does not fold the two checks here.
Keep the present call order (`build/design-load-work/sol-turn12-position-and-slot.txt`).

In this build the saved receiver at `0x0040B04A` is `ESP+0x18`, rather than
native `+0x1C`; the earlier `+0x14` result predates the staged handle copy.
The selected payload SHA-256 is
`be5006fe1a43ec63b8e78dfaa2ef220d0719f20a4dab6e7c5be13e126283725f`.
`build/design-load-work/sol293-loader-payload.json` records the complete replay.
The four standalone entries and 17 accepted linked peers stay exact, as do
the previously exact SDK rectangle, list and handle providers. Both bitmap
payloads are unchanged. The nearby case 1 controls did not improve the spill:
naming Y added eight bytes, and binding the list before the ID test merged
allocation paths. See `sol292-receiver-schedule.txt`.

Returning the placed object from the coordinate helper changes the base
arm's spill but does not reproduce its placement between conversion and
storing Y. The same return in the number arm moves both cleanup receivers.
Binding the read destination or using the map's `value_type` explicitly is
byte-neutral. Naming the converted Y before binding the base pointer adds
eight bytes and moves the later cases instead of recovering the native
spill. See `build/design-load-work/sol-next-design-position-out.txt` and
`sol-turn12-position-and-slot.txt` in the same directory.

In case 1, bind the base-object pointer for the list insertion after the map
branch. Using that lvalue instead of a cast temporary moves the pointer spill
past the two coordinate reads, but later than the target: VC8 now spills it
while setting up the list node, whereas the native spill at `0x0040B609` falls
between converting and storing Y. Binding the same pointer for both containers
before the branch keeps the early spill. Only `[0x0040B5F7,0x0040B65F)` changes,
reducing the full 2,696-byte payload from 1,353 to **1,347 differences** without
moving the switch, shared tail, or either cleanup home. The four standalone
entries, 17 accepted linked peers and the list/rectangle/handle SDK bodies
replay exact. See `build/design-load-work/sol277-loader-payload.json` and
`sol277-{base-position,gauge-peers,csv-peers,rectangle,list,insert}.*`.

In the gauge arm, delaying the signed kind read until after the handle check
removes the early spill but shortens the full payload to 2,688 bytes and shifts
the dispatch. Keep the common coordinate outside the object loop: moving it
inside loses both cleanup homes without moving the sprite insertion calls. See
`build/design-load-work/sol265-{gauge-arm,coordinate,map-pairs}.txt`.

The earlier 2,654-byte control matched the file cleanup but placed the vector
four bytes too low. Grouping the vector with the filename length reached its
native home only by growing the frame and selecting a private ESI destructor.
The posttest loop restores the vector without either change. Before naming
the pivots, the file receiver was eight bytes too low and the texture loop
was down to 23 differences. Binding the checked texture handle before the
pivot calculations can lose the file cleanup. An inline setter taking that
reference and the rectangle preserves both cleanup homes and brings the two
sprite insertion calls six bytes closer, but spills the computed handle
address before pushing the arguments. It is still five bytes late, and the
later switch destinations move. Keep the selected form until that address
can be kept as the native base/index pair. See `sol115-pivot-lifetimes.txt`
and `sol193-sprite-setup.txt`.

All 17 accepted CSV/design peers and four standalone gauge/base entries
replay exact. The handle and rectangle vectors, list providers, and nine
generated anchors still match. See `sol155-*` under `build/design-load-work/`.

## The gauge's late handle load and the shared list tail

On the 172-difference source, binding the `CGage` receiver before computing
the mode leaves the initializer argument setup byte-identical. It loses
32 matching bytes in the following position and flip reads. The older
improvement from early receiver binding does not apply after guarded
publication. See `pi-design-gauge-receiver-current.txt` under
`build/design-load-work/`.

Passing `kind - 2` directly, without a `gauge_kind` local, keeps both SDK
subscripts and recovers the gauge's 151-byte setup through the second bounds
check. After rebasing the three direct calls to the native gauge entry, only
`0x0040B6E4` and `0x0040B6F0` differ: the saved owner and saved index stack
operands. The kind read is now after both checks, as in the target. It is
still too late within the argument sequence: the target reads it between
loading and pushing height; the control reads it after both dimension pushes
and the indexed handle load. Binding the kind after the rectangle lookup
instead reads it before the handle check. Forwarding it through an inline
helper does not restore the native argument order.

The direct-expression control preserves the 120 EH bytes but emits only
2,688 payload bytes and shifts the number arm, so the selected loader keeps
the early kind local. Use the direct expression to isolate post-check argument
scheduling. See `build/design-load-work/sol-argument-gauge-witness.json` for the
rebased span, and `SolArgumentDesign-gage-kind-inline-replay.json` in the same
directory for the complete comparison.

Moving the mode to the last source parameter, with receiver, handle, width
and height still in that order, keeps the private initializer exact at
360/360. VC8 still passes ESI/EAX and pops 12 bytes, but the loader now
sign-extends the tag before pushing height. It loads width too soon and
still emits 37 rather than 39 bytes from the second check to the call. Binding
the checked slot and then naming height, tag and width gives 39 bytes, but
materializes the slot address before loading the tag instead of reloading the
vector base late. Neither fits the complete loader. This separates source
parameter order from the private ABI; keep the existing order and focus on
the checked index lifetime rather than more parameter permutations. A
nonvirtual `CGage::initialize` emits the same initializer and loader bytes
as the free helper with the same argument order. Holding the design owner
and index in a checked record moves the handle load before the tag read and
regresses the payload and EH. A plain owner reference keeps EH exact, but
still loads the vector base before pushing height. See
`build/design-load-work/sol-gage-{order-proof.json,member.txt,index-owner.txt}`.

Keep the typed handle by value. Passing its scalar token or a const reference
changes the private initializer to 359 or 363 bytes, respectively, without
recovering the loader's 39-byte post-check setup. The mode-last variant still
emits 37 bytes when the mode is an enum, the dimensions are named references,
or the rectangle gets its own index copy. Those three controls preserve the
360-byte initializer. See `build/design-load-work/sol-design-gauge-transport.txt`.

Grouping height, width and the signed tag into a local record (without
changing the initializer's ABI) reproduces the same 39-byte setup as naming
those arguments separately. The SDK subscript still materializes the slot
before the tag read. Splitting its check from the fetch and keeping a copy of
the checked index instead produces 34 bytes after the check and moves the
number arm earlier. Both controls preserve the complete initializer and EH.
See `build/design-load-work/sol-design-gauge-argument-stage.txt`.

Returning the checked handle index from an inline validator moves the
index reload after both dimension pushes, but leaves the vector base load
before the height push. Returning a one-field record gives the same body
as returning the value; returning the original index by reference also
changes the pre-check stack homes. All three have a 37-byte late setup
and keep the 360-byte initializer exact. Binding `object->gage_18` early
and using that reference through the scale updates is byte-neutral;
using `CSprite::set_scale` instead outlines a call absent from the target.
Keep the current SDK subscript and direct scale stores. See
`sol-design-gauge-checked-value.txt` and `sol-design-member-render-scale.txt`
under `build/design-load-work/`.

The native gauge reads the texture index at `0x0040B6B2`, checks the rectangle
and handle bounds, and only then reads the signed kind byte at `0x0040B707`.
The selected loader reads the kind before the index. With the current number
argument record, passing the direct `kind - 2` reduces the gauge entry through
the initializer call from 201 to 193 bytes (195 native). Naming the checked
slot and all three scalars reaches 195 bytes, but materializes the slot early;
it still shifts the number arm. Naming the converted Y with the direct
`kind - 2` restores the full payload size and the selected switch destinations,
but introduces an x87 spill/reload absent from the target and raises the
comparison to 1,288 differences. Keep the selected source. The next useful
comparison is the sprite's late base/index load before `0x0040B4FC`, which
precedes the 17-byte displacement of both the plain and gauge entries. See
`pi-design-gauge-handoff.txt` and `pi-design-gauge-position-coupling.txt` in
`build/design-load-work/`.

Splitting the handle bounds check from the indexed load restores the late kind
read and much of the reader and rectangle sequence: 87 bytes in matching ordered instructions,
up from 42 when ignoring local branch displacements. The setup
is 139 bytes instead of the native 140. It still spills the backing pointer
across the pushes, while native spills the index at `ESP+0x2C` and reloads
the backing pointer. The complete payload shrinks to 2,688 bytes and has
1,526 differences, so keep the SDK subscript in the selected source.

Passing width and height as one by-value pair keeps the gauge initializer's
360-byte extent and `RET 12`, but changes eight bytes after relocation
replay. Packing the handle with both dimensions changes its frame and grows
it to 363 bytes. The selected CSV/Design link still reproduces all 360 bytes
of the real initializer, including one call and seven constant references.

Using `_Insert(end(), entry)` in one more case, as in the number case, merges
one of the four native list-node allocation calls. Naming the end iterator
or binding it by reference does not prevent that merge. Binding the actual
list by reference in the plain case instead reproduces the selected payload
byte for byte. Keep the mixed insertion forms. See
`sol-turn31-{gauge-local,gauge-materialization,gauge-packs,gauge-provider,design-list-end}.txt`
under `build/design-load-work/`.

## Stack slot reuse in the current build

Tracking ESP through native calls and switch edges finds no access to settled
`ESP+0x10` before the epilogue. The native coordinate word is at `+0x14`, and
`+0x18` is reused for the texture-vector receiver, three list receivers and
the number height argument. In the number tail, `+0x54` changes from the
column argument to the list receiver; `+0x58` changes from the width argument
to the list entry.

The sprite and gauge flag reads use separate native DWORDs at `+0x78` and
`+0x7C`. Moving two independent locals out of the case scopes leaves the
whole candidate unchanged. Sharing one local moves both cleanup receivers;
grouping the flags in a two-field record preserves cleanup but moves the
sprite insertion calls six bytes later. Keep the separate case locals.
See `build/design-load-work/sol-turn27-flags-homes.txt`.

VC8 coalesces the ignored signature with the number columns at `+0x58`,
unlike the native signature at `+0xAC`. Grouping the digits and columns in a
record merely makes VC8 share the signature with the width at `+0x58`;
grouping the six reads in native slot order reuses the gauge flags at
`+0x54`. Neither improves
the number arm. Explicitly aligning the signature to eight bytes grows the
frame from `0x3E8` to `0x3F0` and moves the read only to `+0x5C`. See
`sol137-target-homes.txt`, `sol137-frame-SolDesign372-*.txt`, and
`sol373-native-alignment.txt` in `build/design-load-work/`.

The count-only rectangle constructor and an explicitly zeroed seed both
recover the native four stores from a single zero register. The signature
read still addresses `ESP+0x58`, three encoding bytes shorter than native
`+0xAC`. VC8 emits a short jump over a three-byte LEA before the texture loop
at `0x0040B120`; the original falls through. A guarded `do` loop, byte-array
signature, or inlined header reader does not remove that jump. With the
selected rectangle seed, all five signature types tested (byte arrays,
`unsigned short[2]`, `unsigned long`, and a four-byte record) emit identical
payloads and still put the signature at `+0x58`. Focus on what can share that
home, not the type spelling. See `sol340-header-layout.txt`,
`sol341-signature-displacements.txt` and `sol-next-design-header.txt`.
Changing only the ignored signature's scope or inlining its read is also
byte-neutral. Copying the texture count before the zero seed changes the loop's
spills and the file cleanup home; reading the count through an inline return
moves both cleanup receivers. Neither recovers the signature at `+0xAC`.
Spelling the seed helper's zero stores as assignments or supplying the
vector's default allocator explicitly leaves the complete payload unchanged.
Turning off `fenv_access` only for `load` outlines the sprite constructor,
which is inline in the native loader. See `sol-turn10-header-count.txt`,
`sol-design-header-ownership.txt` and `sol-design-loader-fp.txt` under
`build/design-load-work/`.

The native number arm reuses the rectangle seed's `ESP+0x94` for the
map insertion result. The sprite, base and gauge results instead occupy
`+0xB0`, `+0xBC` and `+0xC8`. The selected build places the number result
at `+0xC8` and leaves the seed unshared. Both an inline map-publishing
helper and an aggregate zero initializer leave that number result at
`+0xC8`. The initializer restores the four zero stores, but changes only
the header and loop alignment and adds four full-payload differences.
See `build/design-load-work/sol509-design-selected-homes.txt` and
`sol509-load-inputs.txt`.

The texture loop itself differs only at its saved handle-vector receiver
(`+0x20` instead of `+0x18`) and eight index operands (`+0x24` instead of
`+0x20`). Binding the vector before `assign()` changes the header schedule
but nothing from `0x0040B120` onward. Moving the four checked rectangle
reads into an inline helper is byte-neutral. Passing typed rectangle member
pointers to that helper, rebinding each checked rectangle separately, and
clearing the filename with `std::fill_n` also reproduce the complete payload.
Grouping the live index and texture handle instead grows it to 2,712 bytes,
changes both cleanup receivers, and loses bytes from the entry. Keep the
independent locals. See `build/design-load-work/sol-turn18-io-cursor.txt`.

For the sprite call, an explicit handle constructed from `slot.value` is
byte-neutral. Passing the vector and index into an inline texture setter,
by value or by reference for the index, breaks the otherwise exact 116-byte
prefix without moving the late insertion calls. Splitting the bounds check from a
read through the SDK's iterator base adds a second check in `begin()`.
Sharing the index between sprite and gauge or the base pointer between
sprite and plain-object arms moves both cleanup receivers. Changing the real
sprite setter's by-value parameter to `unsigned int` while leaving the typed
vector unchanged does not recover the late load, either: the best scalar
trial has 1,297 differences and both insertion calls remain 11 bytes late.
A constant pointer-to-member is not a way to move the vtable load earlier:
VC8 emits a separate virtual-dispatch thunk, while the target dispatches in
`load()` itself. Keep the typed setter and checked slot binding. See
`sol421-sprite-parameter.txt`, `sol371-sprite-index-provider.txt` and
`sol-turn5-sprite-member.txt`.

Moving just the real loader to its own CIL input, with its constructor in one
translation unit and the same reader/bitmap providers, produces the same
complete canonical payload in either link order. This partition is not a
route to different stack coloring (`sol139-partition.txt`).

## Exact handle-vector insertion boundary

The loader's `std::vector<DesignTextureHandle>::_Assign_n` at `0x0040C2E0`
calls the SDK's `_Insert_n` at `0x0040C8F0` from `0x0040C33B`. The regular
linked build had the correct 628-byte extent, but used a callee-cleanup
`allocator::allocate` wrapper instead of calling cdecl `std::_Allocate`
at `0x0040E5B0`. Supplying just that allocator instantiation in native
COFF, with its declaration visible to CIL, restores both the null pointer
argument and the caller's stack cleanup without changing the SDK source.

The assignment's 105 bytes and the insert's 628 bytes now match after
REL32 and HIGHLOW replay. The insert includes both catch entries at
`0x0040CA88` and `0x0040CA94`, which share a terminal rethrow, and three
`ret 16` paths. The GS handler, FuncInfo, unwind map, try map and both catch
records match all 167 bytes. The allocator and the private move, fill and
copy callees also match their full bodies. See `sol151-insert-proof.json`
under `build/design-load-work/` for the scoped replay of the CSV unit.

Restoring the allocator edge did not change the loader payload. Reading
coordinates by reference, by pointer or directly into members
did not move the saved receiver. Returning the coordinate pair by value
grew the payload to 2,760 bytes without moving the receiver
(`sol145-coordinate.txt`). The next useful question is which other live
value uses the native receiver's `ESP+0x1C` in the current candidate.

## Exact rectangle construction boundary

The real loader's call at `0x0040B0E3` selects VC8's private
`std::vector<DesignTextureRectangle>::_Construct_n` at `0x0040C610`. Supplying
only `_Allocate` and `_Uninit_fill_n` as native COFF instantiations keeps their
stack arguments intact. In the all-CIL version, LTCG specialized both calls,
putting allocation's count in ECX and dropping unused fill arguments. The
rectangle type and STL implementation are unchanged.

The selected link matches the complete **180-byte** helper: 163 bytes through
`ret 12` and the adjacent 17-byte catch through the terminal rethrow. The
27-byte GS handler at `0x006BDEF0` and all 88 bytes of FuncInfo, unwind map,
try map and catch record also match after relocation replay. There are two
unwind states without actions and one catch-all pointing to `0x0040C6B3`.
The actual fill and catch-cleanup destinations match **55/55** at `0x0040CE10`
and **42/42** at `0x0040C240`. The callable SHA-256 is
`ccde2c4dd16178c87e433010063034b83b723a2a862a6653af9af12645de8bbb`.
This is a compiler exclusion, not a loader match.

Rebuild with `scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json`.
The local replay is `build/design-load-work/sol-rectangle-proof.py`. For the
current 2,666-byte loader use `?load@CDesignBase@@UAEXPBD@Z` and resolve the
fill to the real CIL symbol rather than requiring a COFF owner. All nine
regions still match (`build/design-rectangle-live/rectangle-verified.json`),
including the 180-byte helper and its 115 bytes of EH.

The earlier selected loader emitted **2,653 callable / 2,684 payload bytes**,
with 860 instructions. None of the seven rebased switch destinations match. Its
`0x3F0` frame is eight bytes larger than native, and both cleanup receivers
move: file `EBP-0x3B4` and vector `EBP-0x3DC`, against native `-0x3A8` and
`-0x3D0`. All 16 accepted peers and the six CSV deque witnesses replayed
unchanged in that link. Outlining `_Tidy` as well was rejected: the
loader then calls it on a normal exit where the target inlines cleanup.
Count-only rectangle construction reproduces the target's EAX zeroing and
both total sizes but not the frame. Grouping paths and reusing the loop index
recovers the frame but not both cleanup homes or the buffer offsets. These
are controls, not alternate sources to select.

At `0x0040B101`, the target saves the handle-vector pointer before calling
`_Assign_n`; the bounds check at `0x0040B1C5` reloads that pointer. Binding
one reference before the rectangle constructor and using it in both loops
keeps the vector in EDI across the constructor. The bounds check lands at
its native offset and the sizes are 2,666/2,696 bytes, but the loop still
reloads the owner and recomputes `+4`. The cleanup homes and frame do not change. Native buffer starts are
264 bytes apart despite the 260-byte clears; packing them into an ordinary
struct loses those gaps.

A fresh build confirms that simple buffer scopes are not the cause: declaring
all three paths before the file owner, or narrowing the combined path to the
texture loop or individual record, gives the same complete linked loader
bytes. Using `file.reader` at all 30 reads also keeps the frame, cleanup
homes and 860 reached instructions; it only reschedules the second base-case
coordinate read, away from the target order. The count-only rectangle control
has both native total sizes and the first case destination, but jumps over
unreached alignment before the texture loop. None replaces the current source.
See `sol62-loader-baseline-formal.json` and the `SolDesign62-*-diagnostic.json`
controls under `build/design-load-work/`.

## One coordinate word for all four object cases

Each native case reads X and Y through the same signed DWORD at settled
`ESP+0x14`. The loader now passes one shared scratch word to the typed
`read_design_position` helper. VC8 inlines the two virtual reads and the
position stores at all four sites. The complete 2,684-byte linked payload,
seven dispatch entries and both cleanup actions are unchanged after rebasing
three moved symbol references. A control giving the helper its own local
at each inlining site instead grows the frame to `0x3F8` and shifts both
cleanup receivers.

At that checkpoint, all 16 accepted CSV/design peers, the four standalone
gauge/base entries, and the rectangle and list providers replayed exact.
The loader's target comparison still stopped at the cleanup handler. Count-only rectangle
construction still introduces a skipped nine-byte texture-loop alignment
region; a distinct object-count local changes the cleanup homes without
closing that gap. See `sol87-selected-position.txt`, `sol87-selected-peers.json`,
`sol85-controls.txt` and `sol86-design.txt` under `build/design-load-work/`.

## Map providers and list tail

The selected link reaches the same VC8 `std::map<unsigned int,
CDesignObjectBase *>` insertion entry from all four object cases. Full
relocation replay gives `insert` **224/224** at `0x0040C160`, `_Buynode`
**56/56** at `0x0040C820`, and checked `const_iterator::_Dec` **119/119** at
`0x0040CB70`. `_Dec` receives its iterator in ESI and has one call and two
jumps to the invalid-parameter handler. These are compiler exclusions.
See `build/design-load-work/ExactFirst_CsvFileLoading-sol45-providers.json`.

The loader and destructor share both checked tree rotations. The target's
exact `CDesignBase` destructor calls range erase `0x00421050` (201 bytes),
which calls node erase `0x00420D90` (695). All eight compiler bodies from
this erasure chain match in ordinary COFF: the two erases, both rotations
(`0x0040C770` / 78 and `0x0040C7C0` / 82), checked increment, extrema, and
recursive subtree erase. The node erase's complete EH sections add **79
exact bytes**. Use the destructor's typed map to identify these helpers;
matching the shape of an unsigned value map alone does not establish that
receiver. To reproduce:

```sh
timeout 45s nice -n 19 scripts/repo-python scripts/build.py \
  --unit cross-v106a-design-base-lifetime --compare --json
scripts/repo-python scripts/audit-design-map-erase-eh.py
```

Retaining the actual checked erase template instantiations in the loader's
CIL link materializes the exact same two rotation bodies there, too. It
still inlines the inner left rotation inside `_Insert`, so visibility of the
rotations is not sufficient to reproduce the insertion decisions. The
retained erase entries themselves differ in CIL (727/695 and 271/201).
The exact erase context is native COFF. See
`build/design-current/cont33-tree-erasure-context.log`.

### Retain the exact erase chain beside insertion

The CSV link already compiles `src/battle/ScenarioResultLifetime.cpp` to
native COFF, but discards its destructor and erase routines as unreferenced.
Retaining just the real `ScenarioResultResource` destructor with `/INCLUDE`
keeps both erases without exporting them or compiling them as CIL. The exact
116-byte destructor calls `CDesignBase::~CDesignBase` at `0x00454C4D`. Its
callee calls range erase (`0x00421050`, 201 bytes) at `0x004218D7`; the range
loop calls node erase (`0x00420D90`, 695 bytes) at `0x004210F7`.

With both rotations and the other checked tree helpers, the joined proof
covers 1,533 callable bytes, 83 following INT3 bytes and 297 bytes of cleanup
and EH metadata. The range's internal NOP at `0x004210CF` is compared in
place. The node erase's `out_of_range` metadata and static CRT throw replay
too. The 562-byte insertion and its EH stay exact in this image; both paths call
the same two rotations. All 31 CSV comparisons retain their previous bytes,
including the loader's 53 stack displacements.

```sh
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-design-map-insert.py --with-erase
```

The second command builds `build/design-map-erase/ExactFirst_CsvFileLoading.dll`
from the verified CSV inputs without changing the configured image. Reports:
`joined.proof.json` and `joined.peers.json` under
`build/design-current/goal-design-erase-link/`.

The larger CSV merge originally outlined the Design tree's SDK allocator.
That left the 56-byte `_Buynode` at `0x0040C820` with a call to
`_Allocate(1)` instead of the native 24-byte scalar allocation. Explicitly
inlining the stock allocator for this node type restores the 56-byte body
and its eight INT3 bytes. The map insertion and erasure proofs now pass on
the same merged image as the 45-region CSV proof and all four vector range
frames. All 28 exact CSV entries, 26 donor entries, and the separately
linked 104-byte number initializer still match. The loader's 53 stack
displacements are unchanged.

```sh
scripts/repo-python scripts/compare-csv-range-insert.py --build-merged
scripts/repo-python scripts/compare-design-map-insert.py --merged-image build/csv-range-merged/merged.dll
```

Reports: `build/design-current/goal-merged-allocate/strict-{range,tree}.json`.
The tree replay checks all four loader calls into insertion and the
three exact destructor/erase edges. It rejects a redirected loader call
and the older outlined node allocator.

### Checked node insertion is exact in the loader link

`_Insert @ 0x0040C3D0` matches **562 callable bytes**, 14 alignment bytes
and all **79 EH bytes**. `DesignLoaderTreeInsert.hpp` keeps the SDK's
out-of-line `_Lrotate` and `_Rrotate` at the two inside-child tests and
updates the outer links in the insertion fixup itself. That boundary also
restores EBX = 1 for the size increment and black color stores; no special
spelling of the constant is needed.

The 224-byte outer `insert` calls `_Insert` from `0x0040C1C2` and
`0x0040C206`. The node builder, checked iterator decrement and both
rotations match too. The replay verifies the six calls, five absolute
fields, literal, `length_error` RTTI and three-type throw metadata, and
complete handler, string cleanup, FuncInfo and unwind map. Run this after
building `exact-first-csv-file-loading`:

```sh
scripts/repo-python scripts/compare-design-map-insert.py
```

The stock 582-byte CIL form inlines the inner left rotation and keeps
EBX = 0 for its color tests. `/O1` outlines all four rotations and the iterator
constructor. Spelling the red check as `!= _Black` in the specialization
emits 558 bytes instead. Keep the SDK's direct red test. See
`build/design-current/cont38-tree-{rotations.log,strict.json}`. The 27 exact
CSV entries and the three nonexact candidates retain their previous
canonical bytes. In particular, the loader still has 53 stack differences.

The loader's actual linked list providers match: pointer `_Buynode` is
**51/51** at `0x004129E0`, and constant-one `_Incsize` is **154/154** at
`0x0040C6D0`, including the latter's handler, unwind action, FuncInfo, unwind
map and `length_error` throw metadata. See `sol64-list-proof.json` under
`build/design-load-work/`. Both the native caller and the current candidate
use four allocation calls and one growth call. The caller differs in the
argument homes and layout of those sites.

The read-only C2 trace (`ExactFirst_CsvFileLoading-sol45-trace.txt`) shows
four list `_Buynode` calls after code generation and three after late flow:
case 1 joins case 6 at the final push before allocation. The target joins
only after allocation, at `0x0040B9DA`, and uses ESI for the head and EDI
for the new node. Binding the list before the object loop keeps all four
allocations, but puts the head in EDI, calls `_Incsize` four times and grows
the frame. In the native number case, the list node's by-reference argument
is already saved at `ESP+0x58` before the ID test at `0x0040B98B`. The other three cases use `ESP+0x2C`
for that argument. Giving the number object a named base pointer before the
ID test, or before the number reads, still gives three allocation calls;
the compiler delays materializing its address until the list operation.
The typed map-pair control does not retain the earlier lifetime either.

## Target observations

The callable is 2,666 bytes / 860 instructions, SHA-256
`756f150004243d88a9dd987bcf9aec662b7a4c7caf808a789a72749adf2b16e2`.
Its complete 2,696-byte payload has SHA-256
`31ac3171b3a55e616c06c0aa50b6334a276b03aaeeb06ee0337bce1caaa06b36`.
Dispatch at `40B430` reaches seven entries at `40BA6C`: sprite, base object,
four gauge modes and number. `8B FF` separates the return from the table.
All 860 instructions are reached, including the two range-failure sites.

Thirty virtual reads recover this format:

| Part | Fields |
| --- | --- |
| Header | ignored four-byte signature; unsigned texture count |
| Texture | unsigned filename length; counted filename bytes; signed x/y/width/height words |
| Object header | unsigned object count; then unsigned ID and signed one-byte tag |
| Tag 0 | texture index; signed x/y; flags |
| Tag 1 | signed x/y |
| Tags 2..5 | texture index; signed x/y; flags; gauge mode is tag minus 2 |
| Tag 6 | texture index; signed x/y; glyph width, glyph height, columns, spacing, integer digits, fractional digits |

The function ignores open/read results and the signature. Three real 260-byte
buffers hold directory, filename and combined texture path. The split-path
extension output is reused for filenames, cleared before each counted read.
The format string is `%s%s`. The temporary rectangle vector starts zero-filled;
the owned handle vector uses `assign(count,0)`. Number objects retain a rectangle
subscript check even though their dimensions come from separate fields.

RTTI and allocation sizes identify `CDesignSprite` (AC), `CDesignObjectBase`
(18), `CDesignGage` (BC) and `CDesignNumber` (E4), with contained render objects
at +18. All use the primary IColor interface. Positions are signed-int-to-float
conversions. Flag bit zero sets X scale to -1 and Y scale to 1. A nonzero ID
inserts without replacing an existing key and disables the new object. Every
recognized object enters the list; unknown tags consume no extra fields.

## Earlier initialization and cleanup boundaries

`exact-first-csv-file-loading` keeps the actual `CDesignObjectBase *` list/map
and native scenario-owner destructor recovered in `986e59ad`. The current
loader reuses one count word for textures and objects, as the target does.
Its number case directly calls the shared `CNumber::initialize` body with a
`DesignTextureHandle`. The initializer computes `width = right - left` before
its field writes. This replaces the local adapter from `03afa238`; the native
tile/render providers remain separate in `CNumberNativeProviders.cpp`.

**Observed:** the earlier 736-byte CMenuConnect result came from passing
`texture_060.value` to the class parameter, creating a new temporary. Passing
its existing `texture_060` handle directly restores the complete **728/728**
constructor and both six-byte getters. The class interface is compatible with
the known caller; the earlier rejection was too broad. Its original spelling
is still an inference from the shared handle model.

Before keeping the allocation and fill calls native, the callable was **2,644 bytes / 860 instructions**, and all 860 were
reachable. Its complete switch payload is **2,672 bytes**, compared with
2,696 native bytes. This replaces the 2,639-byte context whose first texture
loop jumped over unreachable alignment bytes. Equal instruction counts do
not establish matching code: the entry register roles, stack layout and
list-tail sharing still differ.

## Cleanup evidence

A normal COFF instantiation of the rectangle-vector destructor restores its
ECX receiver. `DesignTextureRectangle.hpp` shares the actual four signed-word
fields between the caller and compiler-library provider, with checked size
and offsets. Complete canonical comparisons now give:

| Region | Native address | Result |
| --- | --- | --- |
| File cleanup funclet | `6BE690` | 11/11 |
| Rectangle cleanup funclet | `6BE69B` | 11/11 |
| Rectangle-vector destructor | `40C240` | 42/42 |
| FuncInfo | `6E4E68` | 36/36 |
| Unwind map | `6E4E58` | 16/16 |
| GS handler | `6BE6A6` | nonexact: offsets +6 and +12 |

The two funclets now use the native `ECX,[EBP-3A8]` and `ECX,[EBP-3D0]`.
The complete handler still uses `-3EC/-3F0`, versus native `-3F4/-3F8`.
Both offset differences reflect a frame eight bytes too small. The previous
checkpoint matched the 46-byte handler while these cleanup lifetimes differed;
the current context matches the funclets and metadata but not that handler.
The complete function remains unaccepted in both contexts.

Canonical SHA-256 for the 42-byte destructor is
`3c05616411b1fe36cd08e8b6ac40a2e2b53ceb952875a414513665c73796fc2d`.
The complete region hashes, real runtime branches and HIGHLOW replay are in
`build/design-load-work/native-cleanup-regions.json`. These compiler-region
diagnostics add no authored exact credit.

Texture loading `404C90` remains **99/99**. Handle assignment `40C2E0` remains
**105/105**, map insertion `40C160` **224/224**, and right rotation `40C7C0`
**82/82** in the selected context. The native number providers preserve the
complete **266-byte** tile initializer and **312-byte** integer renderer.
Their current COFF comparisons are `native-number-tile.json` and
`native-number-render.json` under the same working directory.

## Earlier cleanup comparison

`scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json`
rejects cleanup-handler equality in both contexts. The earlier 2,644-byte
attempt, CFG and cleanup results are `direct-number-current-compare.json`,
`direct-number-current-diagnostic.json` and `native-cleanup-regions.json` under
`build/design-load-work/`. The current header-consumer replay is `direct-number-consumer-replay.json`,
with its selection and failure list beside it. The corrected class call is
also isolated in `TypedDirect-gpt-web-menu-connect-constructor-runtime.json`.
The earlier `.value` conversion failure remains in
`gpt-web-menu-connect-constructor-runtime-number-replay.json`.

## Source controls and next action

The initializer's width lifetime explains a concrete scheduling difference.
Computing it before the field writes recovers the target initializer's register
roles and instruction order. Its complete native comparison still fails:
source has 102 bytes, target 104, with an extra target PUSH/POP ECX and a
four-byte shift in ESP-relative operands. See [the initializer note](CNUMBER_INITIALIZER_FRAME_2026_10_21.md).

With the direct class interface, mutating `right` after the field writes instead
produces a 2,659-byte loader and native handler offsets, but shifts both cleanup
homes four bytes. Moving the real width calculation earlier produces the
selected 2,644/860 with native cleanup homes. Matching one frame metric cannot
choose between these contexts; complete code and EH comparison remains open.

Other bounded controls are closed:

- In the direct class context, shared loop indices, first-loop vector
  references, explicit map value types, late base pointers and ordinary list
  registration helpers are neutral. RTM frontend/backend substitution also
  retains the same 2,659-byte shape as SP1.
- Count-only or explicit temporary rectangle initialization recovers the EAX
  zeroing sequence, but reintroduces unreachable alignment in the handle-call
  candidate. It does not recover the receiver lifetime.
- Out-of-line and separate-CIL base constructors do not recover the saved
  receiver. Named/shared base pointers and `continue` case exits change tail
  sharing without matching the native layout.
- The existing read forwarding helper is neutral. A value-return coordinate
  reader introduces separate address-taken words and an oversized frame.
  Moving the shared coordinate to function scope changes the file home but
  not the frame; signed loop indices are neutral.
- Changing the initializer's FP environment prevents its inlining into the
  differently configured caller. Turning the root's environment off also
  retains constructor calls absent from the target. Standalone strict mode
  produces a 105-byte initializer and breaks the 312-byte renderer; strict
  without immediate exceptions remains 102 bytes. Neither solves `414E40`.

## Return values and separate CIL ownership (2026-12-02)

A genuine three-argument texture-load overload returning `DesignTextureHandle`
was compiled with the existing acquire/load/recycle body. Both direct vector
assignment and a named returned handle still produce 2,644/860 and the same
handler offsets. The explicit result-pointer view therefore does not explain
the current loader residual. No new overload is retained.

Splitting the loader into its own CIL input also leaves the eight-byte frame
shortfall. The root uses declaration-only FileReaderOwner destruction and
CDesignNumber construction, with their real definitions in the provider input;
this avoids duplicate definitions without inventing call implementations.
Provider-first linking initially emits 2,631/856 and retains a base-constructor
call absent from the target. Putting the loader input first restores 2,644/860.
Independently, keeping provider-first order while parsing `DesignObjects.hpp`
under the root's precise/fenv-on/except-off environment restores 2,644/860.
The constructor COMDAT's FP context accounts for that apparent size change.
The split itself does not recover the target's receiver or stack allocation.

Private diagnostics are `SplitLoaderDeclOnly-diagnostic.json`,
`SplitLoaderFirst-diagnostic.json` and `SplitLoaderAlignedFP-diagnostic.json`
under `build/design-load-work/`; the compile/link commands are beside them.
They pin complete raw CFGs and EH offsets, rather than accepting any root.

An explicit value-copy constructor for `DesignTextureHandle` leaves the number
initializer at 102/104 but regresses the independent constructor to 744/728,
first at +75. Its strict report is
`ExplicitHandleCopy-gpt-web-menu-connect-constructor-runtime.json` in that
working directory. The implicit copy constructor remains selected.

Resume the entry receiver and stack lifetimes. The target stores `this` at
ESP+1C and caches the handle-vector address at +18; source stores `this` at
+14 and recomputes the vector address. The target's first loop index at +20
and coordinate word at +14 are distinct, whereas source reuses +10. These
are concrete leads for the frame and register allocation. The current
read-only stack-color trace (`ExactFirst_CsvFileLoading-sol63-frame.txt`)
confirms that `_this$GSCopy` is distinct from the other locals, but the
texture index and object coordinate share one DWORD. The arrays already
have the native 264-byte spacing, so shrinking their scopes cannot separate
those scalar live ranges. Using const vector reads in the object loop left
the full linked bytes unchanged; two coordinate words in the number case
grew the frame instead of recovering the native shared word.

The older all-CIL assignment cost **82 < 84** was traced in pinned SP1 C2
at `b15fa0e8`; the current mixed assignment is already 105/105. Keep the
historical GDB traces and `build/bgm-frame-work/c2.pdb` for compiler questions.

Gauge initialization `0x0041B280` now matches 360/360, with its private
ESI receiver, EAX mode and RET12. The loader calls this helper at
`0x0040B72B` for the member at +0x18 of a `CDesignGage`; the gauge's
vtable at `0x006D6A38` starts with `0x0040AD60`. The original target appears to alias
the handle home for the queried texture width; keeping separate real
width/height output locals in C++ lets VC8 recover that home and reuse
the dead width parameter at ESP+C for the later UV intermediates.
Reusing the handle variable explicitly instead selected ESP+8 and left
eight differing displacement bytes.

`gpt-web-design-base-load` verifies the whole helper and the three empty
virtuals. All 16 accepted functions in the linked reader/design context
and all nine design-loader template witnesses also replayed. See
`build/scene-byte-work/formal-gage-init.json` and `formal-loader-peers.json`.
The design loader itself remains nonexact.
