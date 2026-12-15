# Markup length, temporary lifetime and independent owner placements

Scope: `TextFont_parse_text_markup @ 0x00411FA0`, original Japanese TH10.5
v1.06a SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The surface renderer is exact at 326 bytes in
`exact-first-text-font-renderer`.


## Exact: compare the tag with compare(const char *)

`0x00411FA0` is exact (1,744/1,744 bytes in the LTCG renderer unit). The `<br>`
and Ruby tags use `words[0].compare("br") == 0` and `words[0].compare("ruby") == 0`
instead of the `markup_is` wrapper around `compare(0, size(), name, length)`.
The inline `compare(const char *)` folds the literal length to the same pushed
2 and 4, so the calls are unchanged, but the tag size loads are now local
temporaries rather than global `Color` candidates. The `<br>` arm then writes
the same wrap as the glyph renderer:

```cpp
font->cursor_134.x = font->config_00c.origin_x_118 + font->config_00c.outline_111;
font->cursor_134.y += font->config_00c.height_108 + font->config_00c.spacing_y_124;
```

With both changes the local rotation gives X EDX and dy EAX and schedules the
receiver `lea ecx` before both stores, exactly as forced earlier. A named
`next_x`, a `config` reference or the y statement first each leave the X/dy
registers swapped. The renderer, deque subscript and cleanup stay exact, and
the COFF and linked font units that share this source are unchanged.

## A plain COFF compile reproduces the `<br>` block

Compiling `TextFontRendererLinked.cpp` without `/GL` emits the same six-instruction
`<br>` sequence as the linked unit, so a trial takes seconds instead of the
76-second link. Over 140 combinations of config reference, named X and Y
deltas, statement order, operand order, cursor reference, compound or plain
assignment, and `int`/`unsigned` locals produce only four sequences. The
closest uses the config reference, a named `delta_y` and the X statement
first. It interleaves the loads and adds as the target does and keeps dy in
EAX, but puts X in ECX and stores X before Y. The target keeps X in EDX so that
the deque receiver can take ECX before both stores. In the selected source
`next_x` is a named local and is globally colored EAX; dy is a local
temporary and gets ECX.

## The `<br>` block needs X in EDX and the rotation pointer left on EDX

Forcing allocations in the real LTCG link (see the local-temporary rotation
entry in [VC8 source-shape patterns](VC8_SOURCE_SHAPE_PATTERNS.md)) pins down
the target state. In the selected source `next_x` is globally colored EAX and
dy is a local temporary that gets ECX from the rotation. Forcing `Color` to
give X EDX makes the whole `<br>` block byte-exact, including the early
`lea ecx`, but dy then takes EAX and leaves the pointer on ECX, so the Ruby
snapshot that follows takes ECX/EDX instead of EDX/EAX. Forcing a local X to
EDX and restoring the pointer to EDX before the Ruby read leaves only the
order of the two adds and the `lea ecx`. So the target consumes one more
rotation step in this block than the selected source. The ECX holder in the
target block is the deque receiver, which is precolored in our build because
the destructor is tail-duplicated into the arm. An early `return` in the arm,
a `new_line()` member on the owner and a member on the position do not make
the receiver a rotation temporary.

**Exact under two forced decisions.** With the selected source, forcing `Color`
to give the named `next_x` EDX (`GFORCE=10/4/8=3`) and moving the rotation
pointer back to EDX before the Ruby snapshot's first load
(`FORCE='<- OPBASED:0x134=edx'`) makes all 1,744 parser bytes exact in the real
LTCG link. So the target has X in EDX, dy as a rotation pick in EAX, and one
more rotation pick in ECX before the Ruby block. The deque receiver is the
only ECX value there. Every arm ends with the same receiver sequence in the
target, so a receiver pick in every arm would also shift the later arms;
only the `<br>` arm can differ. X could prefer EDX through another web of the
same variable (global coloring gives such webs a -2 preference, as the accent
draw shows); the EDX-colored values in the parser all belong to the `/ruby`
arm. An early `return` in the `<br>` arm rearranges the global registers
(194 lines).

A consistent model for that state: in the target the string-size loads for the
`<br>` and Ruby comparisons (`mov ecx,[eax+0x14]` before each counted
`compare`) and `next_x` are local rotation picks. In our build the size loads
are global `Color` candidates (keys `14/2/4` and `10/2/4`, both ECX) because
`markup_is`'s `tag` parameter and `size()` result are named inline symbols, and
`next_x` is a global candidate (EAX). With the size loads as picks, the
pointer runs: `<br>` size ECX, `next_x` EDX, dy EAX, Ruby size ECX, Ruby
snapshot EDX, matching the target. `!compare`, a separate `size_t` local,
`length()`, a pointer parameter and the `operator==` form (which changes the
code) all keep the size loads global.

## Use the native two-coordinate value for the Ruby snapshot

The live and saved positions are now ordinary `TextFontPosition` members at
`0x134` and `0x18c`. Both hold two adjacent signed 32-bit coordinates.
The Ruby arm uses `font->saved_18c = font->cursor_134` instead of addressing
the owner representation through byte offsets and copying it with `memcpy`.
The layout checks preserve both offsets and the complete 0x194-byte owner.

The fresh configured renderer comparison retains the same source-body and
canonical hashes for all four functions: renderer 326/326, deque subscript
94/94, cleanup 152/152 and the parser's existing 16 differences in 1,744
bytes. All 63 calls, 12 data references and 170 EH bytes agree. The six
previously exact COFF font bodies, five owner bodies, four linked color
bodies and two texture bodies replay. The accent remains nonexact.

A direct vertical-first declaration, reference destinations and separate
line-height/start helpers all leave the <br> residual unchanged. A real
vertical-first coordinate value moves the Y result into EAX but leaves X
in ECX; the cleanup receiver is then prepared too late. Returning the
already computed length instead of the original pointer difference changes
the parser's extent. Keep the shared cleanup and investigate the actual
allocation lifetime rather than volatile writes or independent early exits.
Focused evidence: `build/gpt-web-markup/verify/`,
`typed_position.log`, `shared_line.log` and `early_return.log` in
`build/gpt-web-markup/`.

## Isolate the remaining line-break allocation from the parser ABI

After the typed cursor checkpoint, the native non-static member, stdcall
member and static member variants were compiled in the real renderer
context. Each retains the exact 326-byte renderer, the 1,744-byte parser
with 16 differences beginning at `0x004121AE`, and the four exact unwind
actions. Reordering the height argument first does not retain the exact
renderer caller. The successful member variants do not establish the
original source declaration and are not selected as production changes.

Returning a genuine two-coordinate aggregate or constructed value from an
inline helper also fails to solve the register choice. Returning Y first
colors Y into EAX, but assigns X to ECX and emits its store before the
vertical update; the cleanup receiver setup follows both stores. The
Y-first aggregate, constructor and assignment variants each have 45
parser differences. Returning the entire next position, including current
Y, changes the earlier function body too. Preserve the natural scalar
line update rather than selecting these regressions. Scratch evidence:
`build/gpt-web-markup/member_trials.log` and `position_return.log`.

A fresh merged CSV/font/application link from the typed source has image
SHA-256 `32a04ae8deeebdb930ea8bc731903c68e62485735cece90a2fc1f5b31c5449ff`.
It independently reproduces the same parser extent, 16 differences, all
63 relative calls, 12 absolute fields, exact 170-byte EH, exact renderer
and 94-byte checked deque subscript. The range, font deque growth and
font string growth checks pass against this image. The first merge attempt
reached its time limit after rebuilding inputs; the cached retry completed.
See `build/gpt-web-markup/verify/merged-{range,parser,deque,string}.json`.
No function is promoted: the remaining issue is the native EDX/EAX pair
being live across preparation of the ECX deque receiver, not a missing
calling-convention declaration or a different merge context.

## Copy the Ruby origin as a pair, then compute the height independently

The selected parser now has **16 differences in 1,744 bytes**, all in the
`<br>` cursor update (`0x004121AE..0x004121D0`). An eight-byte copy of the
adjacent cursor fields into the saved origin gives VC8 the native EDX/EAX
loads and publishes both words after setting up the reading lookup. This
change alone shifts the face copy in the closing Ruby arm. Computing the
height directly from the source style before calling `set_face` restores
the native signed divide and call setup. Capturing the quotient and face
together instead leaves 37 differences with the same origin copy.

Both the standalone and merged parser replay all 63 calls, 12 absolute
fields and 170 EH bytes. The renderer and its checked helpers, the other
three affected font and texture units, and the merged CSV range and font
growth helpers still match. See `build/goal-100/markup/formal-ruby-16-coverage.json`,
`formal-ruby-merged-parser.json` beside it, and
`build/goal-100/markup-ruby-copy-height-publication.log`.

The current C2 trace gives the `<br>` X value equal weights for EAX, ECX,
and EDX; `Color` chooses EAX. The Y sum is still uncolored when that
choice is made. The traced link reproduces the current parser bytes and
cleanup. Moving the two values through an inline cursor helper does not
change the result, even with `__fastcall` and X as the second argument.
The next useful control is a real lifetime that affects the allocation
tie, rather than a different helper signature. See
`build/goal-100/markup-line-color-summary.log` and
`build/goal-100/markup-line-inline-cursor-api.log`.

The eight-byte Ruby copy fixes the ordering of that contiguous snapshot,
but a four-byte copy of the computed `<br>` X still lowers to the same
scalar store. Copying both computed coordinates individually is also
byte-neutral. Writing Y first before computing X gives Y the native EAX
color, but moves its store ahead of the X read and leaves 34 differences.
Declaring `outline_111` as a bool in a scratch header leaves the same
16 differences. Keep the scalar `<br>` updates and look for a change
that keeps both sums live until the deque cleanup setup. See
`build/goal-100/markup-line-word-publication.log` and
`build/goal-100/markup-outline-field-type.log`.

Grouping origin and spacing as two-axis members of the actual font config
leaves the parser byte-identical, as do full-byte bitfields backed by
16- or 32-bit storage for the adjacent style flags. A vertical-first
value object does give Y the native EAX: C2 colors Y first and then
selects ECX for X from a tie with EDX. The X store moves before the Y
update, and the deque receiver can only use ECX afterward. Moving the
return after a common deque scope changes the call graph rather than
restoring that receiver lifetime. See
`build/goal-100/markup-line-{style-pairs,style-flag-width,trace-vertical-owner}.log`
and `build/goal-100/markup-closed-tag-lifetime.log`.

## Earlier: pass the ordinary width pointer and use the checked deque's public size

The width carrier is no longer needed. With an ordinary nullable pointer
and `words.size() > 1` inside each argument-taking tag, VC8 still passes
font in EDX, height output in ECX, and cursor and width output on the
stack. The renderer stays exact at 326 bytes. The 1,744-byte parser
retains the native post-grow `LEA` at `0x004120E2`.
Keeping the named count reference with the ordinary pointer changes the
LEA's SIB byte; the two public calls preserve it.

The parser's canonical body is unchanged: 31 differences starting at
`0x004121AE`, with all 63 calls, 12 absolute fields, and 170 EH bytes
replayed. All 11 accepted authored functions in the affected units and
the deque and string growth helpers still match. See
`build/markup-next/goal-plain-width-*.json`.

## Share the font and CSV string providers in one link

The merged CSV image now uses the aligned font renderer as its only font
definition. Its texture caller uses the ordinary declarations and stays
exact at 111 bytes. Both call edges into the renderer and parser keep their
private register conventions. The renderer stays 326/326 and the parser
keeps all 63 calls, 12 absolute fields and 170 EH bytes, with the same 31
body differences starting at `0x004121AE`.

The parser now calls the same string-deque grower as CSV. Its 341-byte body,
123-byte length error, 90-byte map allocator and 152-byte cleanup all
match. The 315-byte string growth matches with both catches, 167 EH bytes
and the 85-byte allocator. The merge uses the CSV link's instances of the
common string code and exception metadata, not a second font-specific copy.
The renderer's 94-byte checked subscript and all 45 CSV range regions also
match.

```sh
scripts/repo-python scripts/compare-csv-range-insert.py --build-merged
scripts/repo-python scripts/compare-font-deque-growth.py --merged-image build/csv-range-merged/merged.dll
scripts/repo-python scripts/compare-font-string-growth.py --merged-image build/csv-range-merged/merged.dll
```

Reports: `build/markup-next/goal-merge-real-font/strict-{range,deque,string}.json`.
The replays reject a redirected cleanup edge or a wrong retry continuation.
The standalone font comparison remains unchanged.

## Use the exact font owner in the Ruby arm

The CSV merge now links `TextFontOwner.cpp` from the existing CIL owner unit,
not the renderer's 142/203/404-byte COFF constructor, destructor and
configure bodies. The actual Ruby arm calls the native **138-, 210- and
439-byte** bodies, and the **67-byte** config constructor. Its three owner
bodies, config constructor, and the list sentinel allocator and `_Tidy`
match **951 bytes** before alignment. The replay checks the four calls from
the parser and all 17 calls in those six bodies.

Keep the config constructor's ordinary ECX entry in the merge. With the
owner in CIL but that constructor unexported, VC8 passes the parser's
config address in EAX at `0x0041229D`, introducing a 32nd parser difference.
Using the owner unit's existing export restores ECX. The 326-byte renderer
and 170-byte parser cleanup still match; the parser retains 31 differences.
See `build/font-live/ruby-selected/final-merged-csv.json` and
`final-merge-parser.json` in the same directory.

## Earlier: borrow the stock deque count

In this control both argument-taking tags read a borrowed reference to the stock
deque's count. Unlike a value snapshot, the reference does not move or
combine either count test. It corrects the `LEA` at `0x004120E2`
(`0x0B` → `0x19`) with no other payload changes. The constructor, renderer,
both deque helpers, all 63 calls and 12 absolute fields, and all 170 EH
bytes replay. The other text-font units retain their existing matches.

The C2 trace puts the head (`+0x0C`, symbol `0x2C3`) ahead of the count
(`+0x10`, symbol `0x2C0`) in the post-grow sum. Its `.text` agrees with the
configured build. A finished-count snapshot shortens the body; borrowing
only for Ruby does not change the LEA. See
`build/markup-next/cont31-borrow-proof.json` and `cont31-count-trace/trace.log`.
The next mismatch is `<br>`'s horizontal result register at `0x004121AE`.

## String growth retains its allocation retry and rethrow

Both string assignments in the actual tokenizer reach `std::string::_Copy`
at `0x00402430`. Keeping `allocator<char>::allocate` out of the renderer's
CIL lets `_Copy` retain the first allocation, retry at the unrounded size,
and cleanup before rethrowing if the retry fails. With the allocator visible
inside CIL the build emits just 175 bytes, missing that retry structure.
The normal COFF allocator wrapper gives the correct caller boundary but
emits 18 bytes. Inlining only the SDK `_Allocate<char>` in the real COFF
provider restores the complete 85-byte allocator at `0x00402590`.

`_Copy` now matches **315 callable bytes and 167 EH bytes**, including the
continuation at `0x004024CC`, both catch entries, and all six calls. The two
assignment overloads (218 and 193 bytes) and erase (131) also match, giving
**942 callable bytes** with the allocator. The replay checks the code and
EH alignment, `bad_alloc` metadata and lifetime bodies, and the CRT rethrow.
The renderer, parser, deque subscript and deque tidy retain their prior
canonical hashes; the parser still differs in 31 bytes.

```sh
timeout 95s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-text-font-renderer --json
scripts/repo-python scripts/compare-font-string-growth.py
```

Report: `build/markup-next/cont47-string-growth-proof.json`. In the ordinary
COFF control, outlining the allocator also restores the 315-byte `_Copy`;
without that boundary the COFF body is 320 bytes. The chosen link leaves
`_Copy` in CIL and does not alter the SDK headers.

## Compare the private parser through its renderer

The same `exact-first-text-font-renderer` run now checks the deque's two
public entries used by the parser. `operator[]` at `0x00412980` matches
94/94 bytes with three checked failure calls; `_Tidy` at `0x0040FF90`
matches 152/152 with three delete calls. This replaces their standalone
COFF checks with checks in the actual parser link. The renderer still
matches 326/326. This baseline parser differed in 32 bytes with exact EH.
Report: `build/markup-next/goal-linked-deque-unit.json`.

`exact-first-text-font-renderer` now compares the parser itself through the
real call at `0x0041276A`. It uses the static CRT link, which reproduces the
same canonical parser and renderer as the earlier link. The complete parser
comparison checks 63 relative and 12 absolute fields, including all eight
readonly literals and the delimiter's byte at offset four. It also replays the
46-byte GS handler, four unwind actions, FuncInfo and unwind map. VC8 numbers
the actions `0, 1, 3, 2` in table and address order here; the checker now uses
the actual state table to pair the complete set of private compiler actions
with the target. The renderer remains **326/326** and the parser still differs
in 32 bytes. See `build/markup-next/formal-parser-build-22.json`.

The first mismatch, `0x004120E2`, is the SDK deque's `_Myoff + _Mysize`
after the possible `_Growmap` call. Native emits `LEA EDI,[ECX+EBX]` and the
candidate emits `LEA EDI,[EBX+ECX]`; the count and head loads already match.
Implicit string construction and `back_inserter` reproduce the same mismatch.
Checked `insert(end(), ...)` adds validation or changes the body, so it is not
a substitute for `push_back`. See `build/markup-next/aligned/token-appender-22.log`.

A read-only C2 trace identifies the swap: `OptFuncExpr` receives the
post-grow sum as head plus count and sorts count first (`0x15820` versus
`0x147E0`). `GlobalOptimize` keeps that order, and `AddrModes` converts it
to an indexed LEA with count as the base before register coloring. Use the
sum's operands at `OptFuncExpr` to screen source changes; merely reversing
the C++ addition would still pass through this sort. Explicitly instantiating
the real `push_back` in separate CIL, with or without `__forceinline`, also
preserves the same 32 differences and EH. A same-type specialization in a
scratch build avoids the derived deque's cleanup thunk but still sorts count
first, even with converted head/count locals. Keep the SDK instantiation.
See `build/markup-next/goal-trace-color/{early,addrmodes}.log` and
`build/markup-next/cont13-deque-{tail,cil}.log`.

For these two `OPLOCAL` operands, the sort key comes from the compiler's
symbol number at `symbol+0x1C`, not the deque member displacement or the
number of uses. SP1 folds the high and low halves of that number and, for
these small values, uses `0x10000 + (number << 5)`: count is `0x2C1`, head
is `0x23F`. Read-only traces show the same keys after explicitly caching
count across the growth check and reloading it only on growth. Moving the
`push_back` instantiation within the real TU also leaves 32 differences.

### Creating the count subobject first fixes the deque LEA in a control

A read-only watchpoint on each of the two symbols finds the initial number
writes in C2's batch symbol allocator (`0x10BEEF84`). In the selected build,
the head subobject at deque offset `+0x0C` gets its symbol while C2 imports
the IL; the count at `+0x10` gets the sum's symbol through the subobject
lookup at `0x10BD17DA`. Neither number is assigned by the final scheduler.

In a scratch SDK-constructor specialization, bind a reference to `_Mysize`
first, then clear `_Myoff` and the referenced count in their original store
order. The head and count numbers swap order (`0x2C0` and `0x23D`), so the
sort keeps head first and emits the native `LEA EDI,[ECX+EBX]`. The complete
parser changes only at `0x004120E2` (`0x0B` to `0x19`), from **32 to 31
of 1,744 differing bytes**. The renderer, 63 relative call sites, 12
absolute fields, FuncInfo, unwind map and all four cleanup actions replay.
Writing count before head also fixes the LEA, but reverses two zero stores
at entry. The selected borrow preserves both the initialization stores and
the stock SDK constructor. Caching the predicate also changes the LEA but
adds work before tag dispatch and moves later code (`cont31-word-counts.log`).

The configured comparison is `build/markup-next/cont24-configured.json`.
Read-only traces are under `build/markup-next/cont24-deque-symbols/`; the
scratch control and before/after relocation replay are
`build/markup-next/aligned/cont24-ctor-count-ref-head-first.cpp` and
`build/markup-next/cont24-deque-init-proof.json`.

## Keep the counted string comparison out of the parser's CIL

The SDK provider used by `<br>` and `ruby` matches all 110 bytes of
`std::string::compare` at `0x00405C00`, including its calls to `_Xran` and
`std::char_traits<char>::compare`. The latter matches all 142 bytes at
`0x00405560`. Replay both with
`scripts/repo-python scripts/build.py --unit vc8-markup-string-compare --compare --json`.
The same two bodies match in the renderer DLL after replaying the two calls;
see `build/font-live/compare-helpers-linked.json`.

Moving that provider to CIL lets VC8 inline the counted comparison and
removes both native calls. Keeping the same member out of line in CIL
preserves both calls but leaves the same 31 parser differences, as does
returning the full comparison result to the tag conditions. Keep the COFF
provider and investigate the cursor lifetimes after the comparisons. See
`build/font-live/compare-provider.log` and `counted-comparison.log`.

The selected Ruby style setup now uses the existing config setters for the
face, origin and spacing. They preserve the 1,744-byte parser and all four
unwind actions. `set_colors` is not interchangeable for matching here:
placing it before the saved-Y and height stores gives 42 differences, and
placing it after them gives 76. Keep the separate channel stores. Applying
the height directly through the configured field also changes the frame and
one cleanup action. See `build/font-live/ruby-{style-current,combined-setters}.log`.

## The remaining tag registers diverge before final scheduling

In the selected link, `Color` has already assigned EAX to `<br>`'s X
result and ECX to Ruby's saved X. The `<br>` Y increment still has an
uncolored temporary at that point and becomes ECX by final lowering.
The Ruby face pointer occupies ECX before the multiply at `Color` exit,
so the source height is assigned EDX. The face address remains there through
`LateGlobalOptimize` and `FgCodeMotion`. The `Schedule` call at
`c2.dll:0x10C0792F` moves the address below `IMUL` without reassigning its
input. The traced link reproduces the full parser bytes and cleanup;
see `build/markup-next/cont8-face-schedule/{trace.log,replay.json}`. To reuse
ECX as the target does, the two lifetimes must already be disjoint at
register allocation. Borrowing the two cursor fields together or sharing a
reference to the source height between `br` and Ruby does not change the
31-byte residual. Sharing the whole config changes the frame instead; see
`build/markup-next/cont43-shared-cursor-borrows.log`. Promoting outline to a
reference temporary does not preserve the full `<br>` block; promoting or
copying the Ruby cursor pair still loads Y first and raises the residual to
34 (`build/goal-21/font/tag-input-lifetimes.log`).

Borrowing the Ruby source height before either constructor is neutral;
borrowing the whole config there raises the count to 72. A direct post-constructor
height calculation does get ECX, but pushes the face address only after
finishing the quotient instead of between `MOV EDI,EDX` and `SHR EDI,31`.
Initializing a style aggregate with the quotient first and the face second
gets `IMUL ECX` and the native push position. This time `Color` assigns the
face to EAX instead of ECX, so the window still differs in two bytes, now at
`0x004122BE` and `0x004122C0`. The full body still differs in 31 bytes and all
170 cleanup bytes agree. See `build/final-review/parser-ruby-style-sample.log`
and `parser-ruby-quotient-trace.log` in the same directory.

Changing the token subscripts to the preserved const overload also leaves
all 31 differences in place; the const and mutable entries each emit 94
bytes. See `build/markup-next/cont47-{ruby-config-owner,const-word-views}.log`.

Giving the two cursor pairs actual aggregate types is neutral with separate
field writes. Assigning the complete saved Ruby pair raises the residual to
39; copying it and writing the two fields in reverse order gives 34. Neither
fixes the `<br>` registers, so keep the scalar updates. See
`build/markup-next/cont50-cursor-pair.log`.

Passing the line deltas by value through an inlined helper is byte-neutral.
Binding the checked Ruby reading before saving X changes more of the caller
schedule, not just the spill. Making VC8 RTM compile and link the parser's
CIL input against the same SP1 COFF providers and libraries reproduces the
entire 1,744-byte candidate, not only the mismatch count. Keep the SP1 unit.
Trace and replay: `build/markup-next/active-reg-trace/{windows.log,replay.json}`;
controls: `build/markup-next/active-{tag-lifetimes,token-inputs,rtm}.log`.

Capturing the face as an array reference or binding the source config in the
Ruby sample leaves the 32 differences unchanged. Capturing the whole font
instead gives 41. Deducing the `br` and `ruby` literal lengths in the counted
comparison leaves the count and first mismatch unchanged. A derived token
deque with a named post-growth count still emits count first in the LEA
and adds a five-byte destructor thunk in front of `_Tidy`. Keep the SDK
container. See `cont8-{ruby-owner,face-height-ref,counted-tag,word-ring}.log`
in `build/markup-next/`.

Changing the closed parser's formal argument order or using `__cdecl`
does not preserve the exact renderer. The unchanged declaration still
matches the caller and leaves 31 parser differences. See
`build/markup-next/goal-markup-private-argument-birth.log`.

Routing `<br>` and Ruby to the common consumed-text exit with explicit
jumps, including the missing-argument path, also leaves 31 differences
and all four unwind actions intact. Returning `length + 1` directly from
both tags changes the allocation cleanup earlier in the function. Keep
the common exit; changing its source spelling does not separate the cursor
register lifetimes (`build/font-live/dispatch.log`).

In the two-field `<br>` control, copying X with `memcpy` still places the
X store before the Y increment. A cursor-reference pair moves the Y
increment first but still uses ECX for X and puts the deque address setup
last. Binding the vertical sum before computing X puts Y in the native
EAX, but again uses ECX for X and stores X before updating Y. The full
comparison rises to 54 differences with unchanged unwind actions. Keep
the original scalar updates. See `build/goal-21/font/line-store-alias.log`
and `build/final-review/parser-line-vertical-temporary.log`.

## Preserve the deque cleanup interface

With the colors in the same CIL input and the token buffer separate, preserve
the real deque `_Tidy` entry too. Its `thiscall` receiver restores the ECX
setup in the tag exits and the last byte of unwind code. Earlier controls
broke the parser's entry; the current link keeps the exact renderer, native
frame and all 63 call sites. The cleanup itself is 152/152 in this link, with
three scalar-delete calls replayed. The parser still differs in the token
loop's address sum, `br` arithmetic/store schedule, saving the Ruby origin,
and the register used to scale the Ruby height. The comparison and cleanup
proof are `build/markup-next/{parser-tidy,deque-tidy}-11.json`.

The grower also matches all 341 bytes in this link once the VC8 map allocator
is instantiated in native COFF. This restores the cdecl call with two stack
arguments and all seven grower relocations, just as in the CSV link. The
parser stays at 32 differences and the renderer stays exact. See
`build/markup-next/deque-growmap-11.json`.

Giving the live and saved cursors the same two-int point type is neutral
when the field accesses stay separate. Copying the whole point in the `ruby`
arm, directly or through a snapshot, instead raises the count to 40. A
scoped `do`/`while` leaves the token address sum unchanged; removing the
scope raises the count to 54. Keep the independent values rather than
changing the layout or loop form to fix the register order. See
`build/markup-next/aligned/{cursor-pair,token-loop}-12.log`.

## Keep the color calls visible to LTCG

With the token locals in their native homes, keep the owner in COFF and put
the real color helpers back in the renderer's CIL input, without inlining
them. LTCG recovers the reset's ESI receiver. Removing the extra `push esi`
restores the two `/color` exit calls and their branch destinations. All 63
call sites and destinations now match and the canonical body drops from 109
to 78 differences. The 12 absolute fields and complete EH replay are
unchanged; only the deque unwind differs by one byte. Preserve the exact
caller and work next on the deque's private cleanup receiver and the `br`
and `ruby` store order. See `build/markup-next/parser-color-abi-10.json`.

## Keep the token buffer and length independent

The aligned parser needs separate locals, not the COFF control's contiguous
`TokenRange`. The buffer now occupies `ESP+0x18`, which it reuses for the Ruby
reading pointer; the length lands at `+0x3C`. This also restores the native
height-output and deque homes and all three color spills. The placement-delete
unwind action now matches, leaving only one different byte in the deque
unwind action. The entire 1,744-byte body drops from 162 to 109 differences
with all 63 calls and 12 absolute fields replayed. The renderer and affected
font/text-texture units still match their accepted entries. See
`build/markup-next/parser-token-buffer-10.json`.

## Preserve the deque grower in the aligned link

Rely on the real SDK grower only with its ordinary `thiscall` entry. Without
that constraint, LTCG treats the only growth request as a constant one and
pushes the deque receiver instead. The one-byte shift at `0x004120CE`
propagates through the token and tag calls. Preserving `_Growmap` and the
checked subscript together keeps their source interfaces and reduces the
linked parser from 1,232 to 162 differences. The frame, immediate `new[]`
cleanup and handler stay native. The token-string and Ruby unwind actions
match; the deque and placement-delete actions still differ by two bytes each.
The two preserved symbols are specific to the pinned VC8 deque instantiation;
this does not make the grower body exact in the font context.

`build/markup-next/parser-aligned-formal-10.json` replays all 63 relative and
12 absolute fields from the configured link. Only the two `/color` exit
calls move, both by one byte. The exact renderer, checked subscript and
affected font, owner and text-texture entries replayed unchanged.
Work on the height-output home (`ESP+0x2C` instead of `+0x38`) and deque start
(`+0x1C` instead of `+0x20`) before rescheduling individual tag exits.

## Earlier: a width result record keeps the aligned private call

In the shared CIL input, declare the parser arguments as font, cursor,
width result, height output. Pass the nullable width pointer in a one-field
record by value, and put the real font owner lifecycle/configuration in
COFF. VC8 now emits the native call: ECX height output, EDX font, then cursor
and width in their native stack homes. The complete 326-byte renderer and
all eight call relocations match. The parser inherits alignment, reserves
`0x31C` without realigning ESP, reclaims `new[]`'s argument before the copy,
and reproduces the complete 46-byte GS handler.

The owner-only control emits 1,728 of the required 1,744 parser bytes.
Moving the color helpers to COFF as well and deriving capacity as `length + 1`
puts the allocation at native `0x00412029`. Preserving the real deque's
checked subscript as a public member then restores the **1,744-byte extent**
and reproduces that member at `0x00412980` (94 bytes, three calls). The
renderer and GS handler stay exact. A full parser replay resolves all 63 calls
and 12 absolute fields; FuncInfo, the unwind map and two cleanup actions
match. The body still had 1,232 differences, starting at the height-output
stack home. The one-byte shift in the token loop explained most of that
count. Exporting `_Tidy` too changed the parser back to `RET 4` and broke the
renderer. Proof: `build/markup-next/cil/width9-deque-export-s-length-full.json`.

## Capture the Ruby face before the source height (2026-12-10)

Put the face pointer first in `RubyFace`. VC8 then uses ECX for the face
address and pushes it between the multiply and the final height adjustment,
as in the target. The multiply still consumes EDX where native uses ECX.
Five bytes match and two regress, all around `0x004122BD`; the whole parser
now differs in 199 of 1,744 bytes. The EH comparison and all relocations are
unchanged. The renderer and affected exact font and text-texture entries
replay in `build/markup-next/*-face-dec10.json`.

## Group the allocated token buffer with its length (2026-12-10)

Keep the allocation pointer and payload count in a small range record,
with separate scalar locals for the later Ruby scan. VC8 places the token
string's SSO fields back at their native frame offsets and restores the
complete deque unwind action at `0x006BE270`. The body drops from 208 to
202 differences with all 63 REL32 and 12 absolute fields replayed. The
three other cleanup actions and the GS handler still differ; FuncInfo and
the unwind map are exact. The frame is still `0x318`, not `0x31C`.

The range record alone gets to 205 differences but moves the color spills
away from their native homes. The scalar Ruby scan restores those homes
only with the range record in place; by itself it costs 232 differences.
The complete parser comparison is `build/markup-next/ranges-parser-dec10.json`.
The renderer and the affected font and text-texture entries stayed exact
in the four scoped `*-range-dec10.json` reports in that directory.

## Why the exported parser still aligns its own frame (2026-12-10)

A direct private CIL call inherits alignment, but VC8 passes width and
cursor in ECX and EDX instead of height and font. Exporting the fastcall
body keeps the right arguments. It also makes VC8 treat the parser as callable
from outside the aligned renderer. The alignment threshold in
`CgNewDoubleAlignDecision` compares **accumulated**, not local, weight:
grouping the Ruby config with its saved baseline lowers local weight from
115 to 4, but still leaves 164 through the callees.

Moving the actual font owner, color helpers and deque grower to COFF
reduces the accumulated weight to 4. The first pass now marks the parser
as inherited (`0x600914`), but leaves the aligned-caller guarantee clear.
`CgFinalDoubleAlignDecision` at `0x10B06D0E` sees the by-value row argument's
`0x400000` bit and adds self-alignment (`0x680914`). Passing scalar rows
clears the bit and removes the EBP alignment prologue, but drops the weight
to zero, leaves the `new[]` cleanup deferred and changes the setter's call.
Keep the two-field row record in the selected COFF parser. The read-only
traces and corresponding untraced link summaries are in
`build/markup-next/cil/{context,weight,split,scalar-surface}.log` and the
`*.trace` files there.

## A typed parser call preserves the ABI but loses inherited alignment

A local typed `__fastcall` parser pointer in the shared CIL input restores
all 326 renderer bytes and the parser's native argument transport and
`RET 8`. The parser still reclaims the `new[]` argument immediately, but
now establishes EBP, aligns ESP itself and reserves `0x328`. C2 retains the
outgoing alignment bit `0x100000` and drops inherited alignment `0x200000`.
The read-only trace reproduces the untraced 1,740-byte payload with 1,515
byte differences. The COFF parser stays selected; the remaining CIL problem
is preserving inherited alignment and the argument registers together.
See `build/markup-next/cil-typed-parser-{local,frame}.txt` and
`build/font-markup-work/pi-font-typed-parser-frame-typed-parser.parser-replay.json`.

## Use the renderer's lead-byte split in the Ruby scan

The target skips the final `0xFF` test for lead bytes `0x81..0x9F`.
Use the same three-way range split as `render_text`: single-byte ranges,
then double-byte ranges, then the single-byte fallback for `0xFF`. This
fixes the branch displacement at `0x004123B5` without changing any other
canonical byte. The complete parser has 208 differences; its EH regions,
63 REL32 and 12 absolute fields, the renderer and the native providers
are unchanged. See `build/markup-current/scan-renderer-ranges.parser-replay.json`
and `scan-providers.json` in the same directory.

## Capture the Ruby byte count before choosing its storage

With the two-field surface row record in place, read the Ruby string's byte
count before its storage pointer. VC8 now loads the count into EAX between
`CMP [ESI+0x188],0x10` and the small-string branch, and obtains the short-buffer
address in ECX. This fixes **28 bytes with none lost**, all between `0x0041237F`
and `0x0041239C`, taking the complete parser from 237 to 209 differences.
The reading still uses `ESP+0x40` instead of `+0x18`; the Shift-JIS test at
`0x004123B4` still has a different branch destination.

The surface setup, 63 REL32 and 12 absolute fields, and all compared EH
regions are unchanged. The renderer and the setter, destructor and
checked-character providers remain exact. See `pi-font-scan-size-parser-replay.json`,
`pi-font-scan-size-native-providers.json` and `pi-font-scan-size-focused.txt`
under `build/font-markup-work/`.

Separate scalar count and pointer locals let C2 share the Ruby reading and
allocation at `ESP+0x14`. The deque, context, width and height follow at
`+0x18/+0x2C/+0x30/+0x34`, each one word below native. The frame shrinks to
`0x314` and the full comparison worsens to 233 differences. Grouping the
outputs with the context and count brings that control to `0x318` and fixes
the deque cleanup action, but does not move the shared pointer; it also folds
blue into that slot and raises the count to 270. Merely sharing the record
between source scopes leaves the selected payload byte-identical and still
uses separate pointer slots. Keep the two-field reading record; the scalar
control isolates the remaining placement problem from lifetime overlap. See
`pi-font-reading-homes.txt`, `pi-font-reading-colors-*.txt`,
`pi-font-scalar-color-control.txt` and `pi-font-shared-span.txt` under
`build/font-markup-work/`.

## Pass Ruby height and pitch together

Passing the height and pitch as a row record keeps the 45-byte surface setter
in its native private ABI: EAX is the font, ECX is the surface, and width,
height and pitch are on the stack, with `RET 12`. Unlike the width/height
pair, this also reproduces the complete setup at `0x00412329..0x0041235E`,
including the late width load and the call at `0x00412359`.

The scan after the call now keeps the span in EBP, offset in EDX and lead
byte in CL. Those changes fix another 16 bytes. The full payload drops from 277 to
**237 differences**, all 40 changed bytes becoming exact. The 63 REL32 and
12 absolute fields retain their sites and destinations, and the EH result
is unchanged. The renderer and its checked-string, surface and destructor
providers still match in the same image. See `pi-ruby-rows-parser-replay.json`
and `pi-ruby-rows-linked-providers.json` under `build/font-markup-work/`.

Bundling all three surface scalars keeps the setter exact but lengthens the
parser by three bytes. The two-field row record preserves
both boundaries (`pi-markup-current-surface-record.txt`).

### Final stack optimization explains the deferred allocation cleanup

VC8 SP1's `LoFinalStackOpt` (`0x10C2B1D0`) merges the pending `new[]`,
`strncpy_s` and `strtok_s` adjustments in the selected COFF parser. At
`0x10C2B627..0x10C2B63C`, the pass refuses to carry a pending adjustment
that is not divisible by eight across a call when the C2 graph enables
outgoing alignment (`0x100000`). With the bit set, the four bytes after
`new[]` stay separate, while the 16 bytes after `strncpy_s` can still merge
with the tokenizer's 12. The exported CIL parser has this bit and also
realigns in its prologue. The exact 399-byte script parser at `0x00405930`
has the bit, inherits alignment (`0x200000`), and needs no `AND ESP,-8`.
This rules out the frame instruction itself as the cause of early cleanup.

A separate unexported CIL parser lacks the bit and delays cleanup again,
even with the exact renderer. A file-local fastcall parser in the renderer's
own CIL input gets both alignment bits and reclaims `new[]`'s argument
without a realigned prologue. It recovers the `0x31C` reservation, the
allocation call at `0x00412029` and the 46-byte GS handler. It still emits only
1,721 bytes and changes the renderer. Keep the selected COFF parser; use the
same-input control to study how the real renderer call can carry alignment
without changing the renderer's bytes. See the
`pi-font-final-stack-opt-*.txt`, `pi-font-stack-gates-run.txt`,
`pi-font-call-graph-align-run.txt`, `pi-font-align-same-owner-run.txt` and
`pi-font-aligned-inheritance.txt` logs under `build/font-markup-work/`.

With scalar Ruby locals in the same-input CIL control, VC8 SP1's
`MdmFixFrameAlignment` adds four bytes at `0x10C5477D..0x10C54784`. It
sees eight-byte alignment and a stack level of `0x344`. The two-field
control needs no adjustment at that point. This recovers both the shared
buffer/reading slot at `ESP+0x18` and the deque at `+0x1C`. Tracking the
native stack through all 63 calls finds no local access below `+0x18`
once the frame is established. The preceding word is not a missing parser
local. The scalar native-object and separate
CIL controls both stay at `0x314`; the same-input scalar frame reaches
`0x31C` with an exact GS handler.

The same-input scalar control also reclaims `new[]`'s argument immediately
and keeps the allocation, copy and first token call at their native sites.
The first displaced call is `_Growmap`, one byte early. The whole parser
is still 1,721 bytes and VC8 reassigns the renderer's call arguments:
width and cursor go in ECX/EDX instead of height and font. Keep the
1,744-byte COFF baseline while looking for a CIL boundary that preserves
the renderer's actual private call. The debugger link reproduces the
untraced scalar payload; see `pi-font-frame-rounding-run.txt`,
`pi-font-frame-rounded-scalar.txt` and `pi-font-stack-homes.txt` under
`build/font-markup-work/`.

A by-value cursor/width pair in the same-input scalar control keeps the
`0x31C` frame and brings the parser to 1,737 bytes. The renderer also reaches
its native 326-byte extent, but pushes all four parser arguments; the callee
ends in `RET 16` instead of `RET 8`. Making the definition non-static or
reordering the pair against the scalar parameters leaves that interface
unchanged. Keep the COFF parser. See `build/markup-next/cil-input-record.txt`
and `cil-input-record-next.txt`.

### Recovering the frame does not recover the allocation schedule

Grouping the tokenizer context, output pointers and lengths in one record
and using `capacity - 1` for the copy and terminator recovers the `0x31C`
frame and exact 46-byte GS handler. The body still has 307 differences:
allocation is six bytes late, its argument is still reclaimed late, and
the selected context/red slot is lost. C2 instead shares the buffer slot
with blue. A single pointer reused for allocation and Ruby reading also
regresses, to 301 differences; sharing a source record is byte-neutral
because VC8 still assigns separate homes. Keep the independent lifetimes.

The optimized COFF profile controls keep the pending allocation argument.
Turning off global optimization brings back the early `ADD ESP,4`, but
emits a 3,106-byte EBP-framed body. Follow the late stack-argument lowering
rather than using a less optimized frame to recover this one instruction.
See `pi-markup-context-count-237.txt`, `pi-ruby-rows-colors-cwhl-copy.txt`,
`pi-markup-current-buffer-ownership.txt` and `pi-markup-coff-profiles.txt`
under `build/font-markup-work/`.

## Snapshot the Ruby face and colors

Capture the inherited height and face together, then capture blue, green and
red in a three-byte value before updating the new config. The entire
channel-copy window `0x004122D5..0x00412323` now matches. The face copy still
uses EBP instead of ECX for the source, but restores the EDX destination and
moves the source push between the shift and final addition.

End the tokenizer context's lifetime when the token loop ends. The context
for subsequent `strtok_s` calls and the red channel now share the native
`ESP+0x30` slot. A fresh C2 trace puts the deque at `+0x14`, the allocation
pointer at `+0x38` and the Ruby reading at `+0x40` (native `+0x1C`, `+0x18`
and `+0x18`). The allocation and reading still have separate homes. Naming
the token's temporary string regresses; default construction plus assignment
moves later calls. See `pi-ruby-palette-colors-base.txt`.

Together these changes fix 52 bytes without losing any, taking the full
payload from 329 to **277 differences**. All relocation fields and EH
comparisons are unchanged, and the linked destructor, surface setter,
checked-character helper and renderer still match. See
`pi-ruby-palette-parser-replay.json`, `pi-ruby-palette-linked-providers.json`
and `pi-markup-current-token-scope.txt` under `build/font-markup-work/`.

Permuting the surface setter's four parameters while keeping dimensions
before pitch preserves its 45 bytes in every control. Eight permutations
leave the parser byte-identical; four add three differences. The setter's
parameter order is not the source of the remaining surface setup schedule.
See `pi-markup-surface-signature.txt`.

## Restore the Ruby scan and cleanup sites

Assign the Ruby reading pointer before capturing its byte count. VC8 now
spills the pointer in both small-string paths. The scan setup starts at the
native `0x0041239D`. Retain the byte range test at `0xFF`. Let `accent` use the
shared consumed-length return to preserve the subsequent tag layout.

Making the actual destructor visible in COFF removes the extra state store
and puts its call back at `0x0041244E`, but replaces the 210-byte CIL
provider with a 203-byte candidate. The release-only destructor's
`nothrow` declaration in the native parser gives the same caller bytes
without moving the definition. Marking it on all callers instead changes
the exact Scenario destructor and FileList finalizer; keep the attribute
local to the parser.

The complete payload drops from 510 to **329 differences**. The scan drops
from 121 to 48, and the subsequent teardown window from 100 to four. The
Ruby setup regresses by 50 bytes, mostly before the scan. All 63 REL32 and
12 absolute roles, the original six checked-character sites and the EH
comparison are preserved. The mixed link still matches the 210-byte
destructor, 45-byte Ruby surface setter, 33-byte checked character helper
and 326-byte renderer. See `pi-ruby-closed-parser-replay.json`,
`pi-ruby-closed-linked-providers.json` and `pi-ruby-parser-nothrow-status.txt`
under `build/font-markup-work/`.

## Capture the line advance before moving the cursor

Compute both the next X and the Y increment through the font's config before
writing either cursor coordinate. Keep the Ruby starting coordinates in a
single snapshot. Together these changes recover the two initial reads in
`br` before the arithmetic and move the final X store to `0x004121CF`.
Only the 58-byte `br` arm changes: nine bytes become exact and two regress,
reducing the full payload from 517 to **510 differences**. Register choices,
the deque home and consumed-length displacement still differ in this arm.
All 63 call and 12 data relocations and the EH results are unchanged. The
four affected units preserve all eleven authored exact entries, including
the 326-byte renderer. See `pi-line-cursor-parser-replay.json`, the four
`pi-line-cursor-*.json` unit reports and `pi-font-markup-cursor-handoff.txt`
under `build/font-markup-work/`.

## Bind the Ruby face before the copy

Name the source face pointer before calling `strcpy_s`. VC8 now pushes it
before finishing the height division, then computes the destination in EDX.
Of the eleven changed bytes at `0x004122BD..0x004122CF`, nine become exact.
Only the source register differs in that window (EAX instead of ECX).
The 63 relative and 12 absolute fields and the entire EH comparison are
unchanged. All eleven accepted entries in the four affected units remain
exact. See `pi-face-copy-parser-replay.json` and `pi-face-copy-*.json`
under `build/font-markup-work/`.

Binding the whole source config for both height and face puts the face in
ECX, but computes its address before the multiply and moves the height to
EDX. Binding the config just for the copy is byte-neutral. Keep the named
face without the shared config reference. See
`pi-font-ruby-face-{owner,handoff}.txt` in the same directory.

## Capture the cursor before saving the Ruby origin

Read both cursor coordinates before publishing the saved origin in the
`ruby` arm. VC8 now loads X then Y and writes the native Y operand at
`0x0041222E`. Only four bytes change; three become exact. The first saved
coordinate store still precedes the deque argument setup, unlike the target.
The complete body drops from 529 to 526 differences, with its 63 relative
and 12 absolute fields, four unwind actions and all six checked-character
call sites unchanged. All eleven accepted entries in the four font and
texture units still match. See `pi-ruby-origin-parser-replay.json` and
`pi-ruby-origin-*.json` under `build/font-markup-work/`.

Returning the saved `length + 1` from both exits is byte-neutral with the
named allocation endpoint. Using that expression for the allocation too
emits 1,716 bytes and still does not restore early cleanup. Do not undo the
named endpoint to match the arithmetic in isolation.

## Separate Ruby's scan and cleanup from the allocation prefix

Before the scan and cleanup changes above, the scan after `0x0041235E` was
four bytes shorter than native: it joined the small-string paths before
spilling the pointer. The extra EH-state store in the teardown compensated
for that shift in the later cases. A single C++ local reused for the
initial allocation and the Ruby reading does not reproduce the native shared
stack home: the best such control gives 540 rather than 526 differences.

Moving allocation, copy and termination together into a force-inlined helper
also keeps the 526-difference payload byte-identical when the caller supplies
both length and capacity. Deriving capacity from length in that helper does
not restore early argument cleanup. Keep the scan and prefix as independent
reconstruction problems. See `pi-font-buffer-reading-storage.txt` and
`pi-font-prefix-ownership.txt` under `build/font-markup-work/`.

In a read-only SP1 C2 trace, the COFF parser still has separate caller
adjustments after `new[]` and `strncpy_s` immediately after register coloring.
The `new[]` adjustment has disappeared by final lowering. Computing capacity
as `length + 1` recovers the native arithmetic and puts the allocation call
back at `0x00412029`, but the same late merge still happens and the whole
body regresses to 579 differences. Binding the CRT functions by reference
is byte-neutral. Diagnose the late stack adjustment separately from the
length arithmetic.

An earlier C2 trace showed the buffer sharing a slot with red in the `color`
arm. Native reuses the buffer for the Ruby reading pointer instead, and red
shares the tokenizer context slot. In that earlier build, scoping just the
context shared it with red at `ESP+0x34`, not the native `+0x30` recovered
above. Scoping the whole allocation/tokenizer moved the deque cleanup receiver
to its native EH displacement but shrank the frame to `0x314`. See
`pi-font-markup-colors-base.txt` and `pi-font-markup-token-scope.txt`.

The CIL parser still aligns ESP to eight bytes when the real renderer moves
to COFF, even without the renderer's aligned local. That control emits 1,756
bytes with a `0x330` reservation; keeping both in CIL reserves `0x328`.
The parser does not derive the aligned frame solely from the renderer's
visible body or aligned local. See `pi-font-prefix-color-{base,single-length}.txt`
and `pi-font-cil-caller-boundary.txt` under `build/font-markup-work/`.

## Restore the native checked character entry

The separate COFF parser uses the same file-local checked operation as
its standalone probe. Direct SDK `string::at` worked in the combined CIL
build, but the native object passed ECX and a stack index. The local wrapper
naturally passes the string in EAX and index in EDI, and matches all 33 bytes
at `0x00412920` including the `_Xran` relocation. All six calls now land at
`0x00412513`, `0x00412534`, `0x00412555`, `0x00412576`, `0x00412598` and
`0x004125B9`, with the native argument setup. The deque address supplying
those strings still uses the wrong stack home.

At that checkpoint the full comparison went from 1,735 bytes and 901
differences to the native 1,744-byte extent with 582 differences. All 63
direct-call destinations,
12 absolute relocation fields and the full EH result are preserved, as is
the renderer at 326/326. The standalone, color and text-texture comparisons
retain their accepted functions. The allocation argument is still reclaimed
late and the frame is still `0x318` instead of `0x31C`.
See `build/font-markup-work/sol-color-local-proof.json`.

Exporting the real `__fastcall` parser in a CIL control fixes the renderer's
argument roles without a native parser object. The renderer is 326/326 and
`new[]`'s four bytes are reclaimed before the copy. The parser instead uses
an aligned EBP frame, reserves `0x328` and emits 1,742 bytes with 1,560
unequal bytes. Flattening the surface dimensions or the Ruby text record
leaves the aligned prologue in place. This isolates the allocator cleanup
from the parser's register interface, but does not replace the selected
COFF body. See `build/font-markup-work/sol-parser-export.txt`.

The native COFF parser now names `close + 1` before measuring the text.
This aligns the first `strtok_s` at `0x00412075` and the token loop at
`0x00412085`, reducing the full 1,744-byte body from 582 to **529 differences**.
All six checked-character calls, the 33-byte helper, the 45-byte Ruby setter,
and the 326-byte renderer retain their matches. All 63 REL32 and 12 absolute
fields replay, and the complete EH result is unchanged. Keep this expression
in the native provider only; using it in both CIL links lengthens their
parser from 1,735 to 1,738 bytes and raises the count from 1,327 to 1,540.
All eleven accepted entries in the four affected units still replay exact.
See `build/font-markup-work/sol-font-scoped-endpoint-proof.json`.

The named endpoint adds a second pointer difference, so `new[]` moves four
bytes late and VC8 still defers its argument cleanup. Widening red on top of
this change restores the `0x31C` frame and handler at 1,744 bytes, but again
moves four checked-character calls and leaves 752 differences. Carrying the
tokenizer context and output pointers in one record reaches 521 differences
but worsens placement cleanup. Moving the actual renderer to COFF and the
parser to CIL leaves the parser's aligned EBP frame in place and shrinks the
renderer to 323 bytes. See `sol-font-span-byte-colors.txt`,
`sol-font-parser-state.txt` and `sol-font-reverse-partition.txt` in the same
build directory.

Computing the copy length after allocation puts `new[]` back at
`0x00412029`, but still defers cleanup and shrinks the frame to `0x314`.
Using `size_t` for the length and capacity leaves the selected body
byte-identical. Deriving the copy length from capacity minus one recovers
the GS handler but emits 58 direct calls instead of 63. Removing the
renderer's explicit alignment does not remove the aligned frame in the
exported fastcall CIL parser. Keep the selected COFF parser and renderer. See
`build/font-markup-work/sol-font-token-copy-ownership.txt`.

The exact script line parser reclaims the array-allocation argument before
`strncpy_s` at `0x00405998`. Linking the font with the same static CRT does
not give the native COFF parser that schedule: its canonical 1,744 bytes
are unchanged, including the deferred cleanup. CIL still reclaims the
argument early, but retains the aligned frame. This is a compilation-context
difference, not a choice of CRT linkage. See `sol-font-crt-boundary.txt`.

## Keep the checked word lookup and teardown boundaries

The parser's `std::deque<std::string>::operator[]` (`0x00412980`) and
`_Tidy` (`0x0040FF90`) first matched in the `gpt-web-text-font-render` COFF
probe. Both also match in the exact renderer's image:
**94/94** with three invalid-parameter calls and **152/152** with three
delete calls. The complete parser replay retains all 14 ordinary lookup
calls and eight ordinary cleanup calls. The remaining receiver offsets and
EH displacements belong to the parser, not to these SDK bodies. Putting
the tokenizer context beside the deque in either a derived type or an
aggregate instead emits a separate destructor thunk and a `0x314` frame.
The native cleanup calls the deque's own routine directly. Keep those
locals separate; see `pi-font-token-queue-context.txt` and
`sol-parser-deque-leaves-{coff-formal,linked-proof}.json`.

## Restore the ruby surface call in the native parser

The exact renderer's COFF parser now keeps `set_font_surface` out of line.
Limiting `auto_inline(off)` to the setter definition restores the actual
call at `0x00412359`: EAX receives the ruby owner, ECX receives the surface,
and width, height and pitch travel on the stack. The linked setter matches
all 45 bytes at `0x00411760`, with no relocations. Changing inlining only
around the parser definition does not restore the call.

Keep the two dimensions by value in one record. Splitting them into scalar
arguments moves height to EDX and changes the setter from 45 to 41 bytes.
Keeping the record but assigning height and width individually puts height
in EDX for the push at the caller, as in the target; width now uses EBP,
and the complete parser still has 529 differences. An explicit SDK small-
string storage branch likewise merges its two output stores and does not
recover the native Ruby scan. See `sol-font-ruby-dimension-staging.txt` and
`sol-font-ruby-storage-choice.txt` under `build/font-markup-work/`.

The full parser improves from 1,760 bytes and 1,041 differences to **1,735
bytes and 901 differences**. All 63 direct call targets now agree in order,
and all 12 absolute fields replay. The FuncInfo and unwind map match, but
the reserved frame remains `0x318` instead of `0x31C`, changing the GS
handler and cleanup operands. At the first token-length scan, the selected
build jumps over a three-byte `lea ecx, [ecx]` at `+0xFD`; native falls
through a one-byte NOP at `+0xFF`. Both padding sequences are compared.

Capturing the pixel pointer before the dimension record gives a second
1,744-byte candidate with 875 differences, but moves the setter call two
bytes late. Scoping the tokenizer restores the exact deque cleanup action
and 1,744-byte extent in a different control, with 930 differences. Pairing
the buffer and tokenizer context removes the skipped LEA, but moves the
buffer farther from its native home and adds one differing byte to the
placement cleanup. Keep the outlined setter and its native call site.
The renderer remains 326/326; all ten accepted peers in the other font units
still match. See `sol-turn29-selected-native-parser.json`,
`sol-turn29-surface-pointer.txt`, `sol-turn29-token-lifetimes.txt` and
`sol-turn29-native-scratch.txt` under `build/font-markup-work/`.

Moving the separate parser from COFF to CIL preserves the 326-byte renderer
and all 63 parser calls, but shrinks the parser to 1,717 bytes with 1,513
differences. It still leaves the `new[]` argument pending through
`strncpy_s`. Combining parser and renderer in one CIL input restores early
argument reclamation and the `0x31C` frame, but puts the cursor, not the font,
in EDX and shortens the renderer to 324 bytes. Changing the declaration
order or using `__fastcall` in that combined input does not recover the
renderer.

Returning the saved byte count on the active `/ruby` path gives the separate
COFF parser both the 1,744-byte extent and an exact GS handler, but shifts the
surface call eight bytes late and leaves 1,510 body differences. A temporary
string assigned through `assign(token)` also matches the GS handler but
leaves the body ten bytes short. Keep the separate COFF parser and use the
allocation-to-copy window to distinguish future frame changes. The replay
logs are `sol-turn30-{token-owner,cil-abi,consumed-exit,token-assign}.txt`
under `build/font-markup-work/`.

## Replay the parser's complete deque growth chain

The current renderer link matches all **341 bytes of `_Growmap @ 0x0040FE30`**
through the parser's call at `0x004120CF`. Its seven calls include the
**123-byte `_Xlen @ 0x004101F0`** and the **90-byte cdecl map allocator
at `0x0040E5B0`**. The replay checks 554 code bytes, 16 alignment bytes
following `_Growmap` and `_Xlen`, all 79 `_Xlen` EH bytes and both
`length_error` and `bad_alloc` throw records. The length helper shares the
scalar vector's native EH graph, but pushes the distinct `deque<T> too long`
literal. The COFF allocator has a different following function placement;
its proof ends at the final throw call.

```sh
scripts/repo-python scripts/compare-font-deque-growth.py
```

Use the built `exact-first-text-font-renderer` artifact. The comparison
attests the parser's linked source and actual growth edge first. No source
changes were needed in this graph, and the authored parser remains at 31
byte differences. See `build/markup-next/cont43-growth-proof.json`.

## The CSV graph recovers the shared deque growth routine

`std::deque<std::string>::_Growmap` at `0x0040FE30` now matches all 341
bytes in `exact-first-csv-file-loading`. The earlier 338-byte CSV CIL
body already saved EBP, ESI and EDI before the length-error branch, but
called `allocator::allocate` instead of the free helper. Declaring SDK
`_Allocate<std::string*>` external there and supplying its
ordinary COFF instantiation in `CsvParserContainers.cpp` restores the
cdecl call to `0x0040E5B0` without changing those saves. All seven REL32
fields match: the length-error call, allocation, four `memmove_s` calls,
and scalar delete. The same-image SDK `push_back` body independently
replays 91/91, including its edge at `0x0040F901` to `_Growmap`. The CSV
parser and its other 20 exact peers still pass. The three nonexact package,
Design and bitmap bodies retain their canonical candidate hashes.

COFF alone still schedules the saves late: both the real MusicList and
ConnectHistoryList callers produce the same 341-byte, 35-difference
provider as the font parser. Keep the font partition as-is for now; it
still needs the same-image parser and renderer timing. The new match is
compiler-owned. See `sol-csv-growth-selected-formal.json` and
`sol-csv-growth-caller-witness.json` under `build/font-markup-work/`.

## Keep deque growth in the native parser object

The separate renderer had been instantiating string-deque `push_back` even
though it does not tokenize markup. The linker picked its CIL `_Growmap`,
which is 338 bytes and calls a callee-cleanup `allocator::allocate` wrapper.
Instantiating the insertion only where the parser is defined keeps the
actual `0x004120CF` call and selects the parser's COFF `_Growmap` instead.
It restores the 341-byte extent and the cdecl `_Allocate` call with two
stack arguments and caller cleanup. The allocator at `0x0040E5B0` matches
all 90 bytes after replaying the three calls and two `bad_alloc` references.

After replaying its seven calls, `_Growmap` still differs at 35 bytes:
VC8 saves EBP, ESI and EDI after the length-error guard rather than before
it. Declaring `_Xlen` external moves the saves but introduces other changes
and grows the method to 357 bytes. The selected 1,735-byte parser body and
its entire EH comparison are unchanged, and the renderer stays 326/326.
See `sol-turn39-growth-proof.json` and `sol-turn39-growmap-coff-diff.txt`
under `build/font-markup-work/`. Instantiating only `_Growmap` as CIL with
`_Allocate` supplied by COFF yields the same 341 bytes and 35 differences
as the COFF diagnostic. It does not move the saves earlier. Outlining `_Xlen`
in that split graph again produces 357 bytes, and splitting ownership moves
the parser's growth call six bytes early. Keep the selected native owner;
see `build/font-markup-work/sol-split-growth.txt`.

A separate buffer/context record combined with the earlier pixel-pointer
calculation restores the parser's 1,744-byte extent and reduces the body
comparison to 860 differences. It still moves the surface call by two
bytes and worsens the placement cleanup. Scoping that buffer/context record
instead keeps the native setter site and restores the deque cleanup action,
but shrinks the frame to `0x314` and leaves 912 body differences. Neither is
selected. See `sol-turn39-parser-buffer-context.txt` in the same directory.

## Keep placement delete outside the parser's CIL input

The native deque unwind funclet passes two pointers to placement delete at
`0x00402810`, which is a single `RET`. With the empty inline definition visible,
LTCG discards both arguments and turns the funclet into a five-byte jump.
`src/library/FontMarkupPlacementDelete.cpp` emits the pinned SDK definition as
COFF. `src/assets/TextFontLinked.cpp` keeps placement allocation inline, so the
normal construction still uses the destination pointer directly.

Both links now reproduce the 23-byte funclet's call, cleanup and return; only
its two frame displacements differ. The full 46-byte GS handler and the `0x31C`
frame match, as do FuncInfo and the unwind map. The color link emits 1,734 bytes
with 1,371 differences, and the text-texture link emits 1,735 with 1,327, both
against 1,744 native bytes. The renderer stays at 326 bytes and 80 differences;
it still puts the cursor rather than the font in EDX. The four exact font
leaves and both exact text-texture entries remain exact. See
`build/font-markup-work/sol-turn3-{color,texture}-formal-{parser,peers}.json`.

## Restore the token constructor's counted assignment

The native token constructor calls `string::assign(const char *, size_t)` at
`0x004120B1` with a normal ECX receiver and two stack arguments. The color
link had specialized that call to an ESI receiver and a register count.
The separate SDK instantiation restores the native call site and argument
setup except for the string receiver's stack displacement. The complete
193-byte COFF provider at `0x004021C0` matches after replaying all four calls.

The color parser now emits 1,735 bytes with 1,334 differences, down from
1,371. The text-texture link already used the ordinary assign interface from
another SDK input and keeps the same full parser bytes, with 1,327 differences.
Both preserve the restored placement cleanup and all accepted peers. Separately
instantiating `_Growmap` in the color build restores its receiver and count
interface but adds a skipped loop alignment instruction and worsens the
complete comparison to 1,499 differences; don't select that control yet.
See `build/font-markup-work/sol-turn3-assign-*` and
`sol-turn3-font-grow-alignment.txt`.

Outlining just the real row `_Tidy` in the color link saves 52 callable bytes
but keeps the wrong cursor-in-EDX entry. Grouping the buffer, deque, length
and scan context puts the deque at the native `ESP+0x1C`, but grows the frame
to `0x324` and emits an extra owner destructor. Neither control improves the
complete parser. See `build/font-markup-work/sol-turn6-parser-{context,record}.txt`.

## Cursor records do not recover the private entry

The linked renderer passes the cursor in EDX both when exported for the
font comparison and when reached through the actual text-texture backend.
Saving `length + 1` on every recognized return does not move it. A one-word
cursor record puts the cursor on the stack, but also pushes the font and
leaves only height output in ECX. Pairing the cursor with the width output
makes all four words stack arguments. These controls do not explain the
native font-in-EDX entry. See `build/font-markup-work/sol409-parser-cursor-abi.txt`.

Spelling the native parameter order as `(height_out, font, cursor, width_out)`
with `__fastcall` changes the decorated name but not the private linked
parser or its caller. LTCG still puts the cursor in EDX. Exporting the same
trial makes the caller pass the font in EDX and height output in ECX, with
cursor and width on the stack. But that caller is now 328 bytes instead of
326 and calls two bytes late; the compiler also gives the exported parser a
frame pointer. Keep the private entry and use the export only to distinguish
an ABI override from the native register allocation.

Two exported-ABI controls isolate the renderer's byte-classification shape
from the private parser call. Both match 325 of 326 renderer bytes, including
that call at `0x0041276A`. One targets the wrong successor after `CMP AL,0xA0`
(`0x0041271D`); the other uses `JE` rather than `JAE` after `CMP AL,0xFF`
(`0x00412724`). Explicit branch labels did not recover both edges. Keep the
private parser: without the export the call still puts the cursor in EDX.
See `build/font-markup-work/sol-turn{7-lead-partition,8-lead-edges}.txt`.

A font reference instead of a pointer is byte-neutral in the stdcall
link. With the reordered private fastcall, LTCG chooses ECX width and EDX
cursor; grouping the cursor into a value puts it and the font on the
stack. Changing the renderer's inline scope is also neutral. Neither
control preserves the native call. See `sol-turn22-parser-input-abi.txt`
and `sol-turn22-render-profile.txt` in `build/font-markup-work/`.

## Inline the SDK token insertion in the linked parser

The target constructs the deque element inside the token loop and calls
`_Growmap` when it needs another block. The linked build instead outlined
all of `push_back`. An explicit inline instantiation of the SDK method
restores that boundary in both real linked consumers, without changing the
COFF build. The color link grows from 1,602 to 1,714 bytes; the text-texture
backend emits 1,687. The selected renderer is unchanged in both links
(326 bytes, 80 differences).

Both linked parsers recover the four unwind states, including the placement
construction, and match the complete FuncInfo and unwind map. The placement
cleanup is still a jump rather than the target's 23-byte argument setup and
call. The import-runtime parser has 1,421 callable differences and the static
parser has 1,408 after replaying their 62 REL32 and 12 DIR32 fields. See
`build/font-markup-work/sol512-{color,texture}-parser.json`.

## Restore both string-comparison boundaries

`br` and `ruby` call the four-argument `string::compare`; the other five
tags call `std::operator==(string const &, char const *)`. Supplying those
two real SDK instantiations as COFF inputs preserves the distinction in both
links. Without the separate equality operator, LTCG also substitutes a
four-argument compare for `/ruby`. The 53-byte equality operator, 110-byte
string compare and 142-byte character-traits compare all match.

The two selected linked bodies now emit 1,730 of 1,744 bytes, with 1,414
unequal bytes in the color link and 1,402 in the static text-texture link.
The renderer and all four cleanup states are unchanged. The parser still
takes the cursor in EDX. Separately supplying the exact 94-byte deque
subscript restores its ECX receiver, but changes surrounding register
lifetimes and increases the body comparison to 1,542 differences in the
color link. Keep the internal deque subscript. See
`build/font-markup-work/sol519-sdk.json`, `sol519-{color,texture}-parser.json`
and `sol518-comparison-boundaries.txt`.

Native COFF `_Growmap` and subscript together produce a closed 1,733-byte
body and restore ECX at both calls and the pushed grow count. The deque
still sits four bytes below its native home, and the full comparison rises
from 1,334 to 1,477 differences. A real second caller distinguishes the
calling convention from explicit instantiation: adding the existing
`GameConfig_load_config` as CIL is byte-neutral, while adding its COFF body
puts the growth call at `0x004120CF` with the native argument order. The
COFF context still uses the low deque home and produces 1,366 differences.
Neither changes the parser's EDX cursor. See
`build/font-markup-work/sol-turn13-{parser-token-loop,shared-deque}.txt`.

## LTCG already restores the deque initialization and allocation cleanup

The 1,744-byte COFF body omits two of the early deque stores and leaves the
`new[]` argument on the stack through `strncpy_s`. The linked renderer
control with the same tokenizer emits four deque stores before `strchr`,
pops the allocation argument before `strncpy_s`, and reclaims `0x1C` bytes
of arguments after `strtok_s`, like the target. It still puts the deque at
`ESP+0x1C` instead of `+0x20` and keeps the buffer in EBX instead of spilling
it at `ESP+0x18`. This moves the next useful test to the linked parser's buffer and argument
lifetimes rather than another COFF allocator spelling. See
`build/font-markup-work/sol491-{parser-register-abi,early-parser-witness}.txt`
for the trials and the native instruction windows.

Explicit deque allocators, copy elision and inline buffer allocation/copy
members all reproduce the selected COFF payload
(`sol408-deque-token-state.txt`). In the color link, `back_inserter` is
also byte-neutral. Bundling the buffer with the tokenizer context or bundling
context with the delimiter array changes a placement-cleanup operand without
recovering the buffer home. Keep the separate locals (`sol-turn19-token-storage.txt`).
Disabling intrinsics is neutral in COFF; size optimization instead adds
`_EH_prolog3`, absent from the native parser (`sol-turn19-parser-profile.txt`).

## Returning a saved length does not restore the tokenizer

Using the saved payload length on the `br`, active `/ruby`, or `accent`
exit grows the frame to the native `0x31C`. It still leaves the allocation
argument on the stack through `strncpy_s`, and shifts the token loop and later
branches. Using a byte-count/capacity pair for just allocation and copy is
byte-neutral; returning the pair's capacity shrinks the parser to 1,716 bytes.
Neither reaches the native allocation/copy sequence.

The token `std::string().assign(token)` control still reaches the native
frame and GS handler at 1,744 bytes. Passing an explicit `strlen(token)`
shortens it to 1,736 bytes without correcting the deque or temporary-string
cleanup homes. Keep the string-constructor version. A fresh COFF comparison
reproduces 516 differences, with the four accepted entries and the 33-byte
checked access unchanged. See `build/font-markup-work/sol344-token-width.txt`,
`sol345-token-capacity.txt`, `sol346-consumed-paths.txt`, and `sol348-*`.

The standalone parser already emits both native counted comparisons and all
five equality calls through the SDK. Spelling the two counted comparisons
explicitly leaves those call counts unchanged and increases full-body
COFF differences from 516 to 531. Binding one checked `words[0]` reference
for all tags also removes checks that the target repeats. Keep the current
comparison source (`build/font-markup-work/sol-turn10-coff-compare-shape.txt`).

## Ruby locals and output pointers

The adjacent native width and height output homes do not point to a simple
pair fix. Grouping those two live pointers in an aggregate leaves all 1,744
bytes of the candidate unchanged. Giving the pair a constructor instead
shrinks the frame to `0x314`, farther from the native `0x31C`. Grouping the
ruby font and its configuration in a single object keeps `0x318` and makes
the unwind funclet call the new object's destructor instead of the font's.
Keep the separate locals and follow the tokenizer's allocation/copy lifetimes
instead. Results are in `build/font-markup-work/sol295-ruby-record.txt`.

## Ruby cleanup and destructor visibility

Making the real `TextFontOwner194` destructor visible to the standalone
parser removes the extra EH-state store just before ruby teardown. The call
stays outlined at `0x004114C0`, and the ruby cleanup funclet remains in the
object. This is not a frame fix: the reservation is still `0x318`, and
other scheduling changes shorten the body to 1,728 bytes. Exposing just the
constructor or `configure` leaves the whole parser byte-identical. Keep the
1,744-byte baseline and use the destructor control to isolate the state-store
difference. A declaration-only `nothrow` probe also removes the state store,
but emits 1,729 bytes and increases the difference count. It does not recover
the native cleanup layout. See `sol276-font-owner.txt`,
`SolFont276-owner-dtor.{txt,eh.json}` and `pi-font-ruby-parse-contracts.txt`
under `build/font-markup-work/`.

## Line break read order and frame control

Assigning the horizontal cursor before advancing the vertical cursor lets
VC8 compute X in EDX and the Y increment in EAX, as in the target. In the
58-byte line-break arm `[0x004121AC, 0x004121E6)`, only the deque and
consumed-length displacements still differ. The full 1,744-byte candidate
drops from 530 to 516 unequal bytes with no EH changes.

Assigning the token to a default-constructed temporary string before deque
insertion is a useful separate control: the frame becomes `0x31C` and the
46-byte GS handler matches. The body still has 537 differences with the
line-break change, and five cleanup displacements remain. The deque home
moves farther from native, so keep the string constructor for now.

See `build/font-markup-work/sol108-selected-diff.txt`,
`sol108-selected-eh.json` and `sol108-br-and-exits.txt`. Five exact COFF
entries, four linked leaves and both text-texture entries replay unchanged.

Calling `::operator new[]` directly, naming the allocation count, and
inlining a helper for allocation and copy all reproduce the same complete
1,744-byte candidate. The pending stack argument is not sensitive to those
allocation spellings. Splitting the ruby byte count and text pointer back
into independent locals restores the `0x314` frame, not the target `0x31C`.
See `sol122-token-lifetimes.txt` and `sol122-ruby.txt` in
`build/font-markup-work/`.

Adding one used value (pixel span, ruby height or an iteration count) to
`RubyText` grows the frame to `0x320`, past native. Keeping both iteration
counts in it lets VC8 shrink the frame to `0x314` again. An inlined
constructor that reads size before `c_str()` reproduces the selected body.
The frame mismatch is not simply one missing DWORD in this aggregate
(`sol163-ruby-{live,ctor}.txt`).

## Ruby text span and the accent exit

Keeping the ruby byte count and text pointer together recovers the native
size-before-`c_str()` evaluation and gives VC8 a real eight-byte local span.
The frame grows from `0x314` to `0x318`, four bytes short of the target. The
single-byte-first lead test preserves the original Shift-JIS ranges. Returning
from the recognized `accent` arm restores the later layout: the color call,
`/color` comparison and missing-delimiter path start at their native addresses
`0x004125DB`, `0x004125F2` and `0x00412626`. The full 1,744-byte COFF candidate
now has **530 unequal bytes**, down from 862.

The span by itself improves the COFF result but still makes the linked parser
jump over alignment in the missing-delimiter loop. The selected lead test and
accent exit keep the linked CFG closed. All five exact COFF entries and all
four exact linked leaves replay unchanged. The enclosing text-texture wrapper
and private backend remain exact at `0x00404D00` and `0x004097A0`.
The COFF FuncInfo and unwind map
compare equal, but the handler and funclets still differ at seven displacement
bytes. The deque home moves from `EBP-0x31C` to `-0x324`, across the native
`-0x320`; the `strncpy_s` allocation argument is still pending. Recover these
lifetimes rather than enlarging the font owner.

See `sol81-selected-gpt-web-text-font-{render,color-linked}.json`,
`sol81-selected-gpt-web-text-texture-runtime.json`, `sol81-selected-diff.txt`
and `sol81-selected-eh.json` under
`build/font-markup-work/`. An earlier trial returning a named end pointer
from inside `/ruby` also reaches frame `0x31C`, but tracing shows that it does
so by spilling the cursor and closing-delimiter pointer. It does not move the
ruby or configuration homes (`sol77-stack-ruby-return-local.txt`).

## Recovering the consumed length

Returning the distance from the start to the character after `>` keeps the
payload length distinct from the allocation size. VC8 now keeps `length + 1`
in EBP across `new[]`, spills the payload length separately, and adds one
when returning from the recognized markup arms. The full candidate now has
the target's **1,744-byte** extent and **862 unequal bytes**, down from 1,231.
The first difference is still the eight-byte frame shortfall at `0x00411FB0`.
The length lives at settled `ESP+0x30`, not `+0x3C`, and `strncpy_s` still
runs with the allocation argument pending. EH section bytes and relocations
are unchanged. See `sol66-length-formal.json`, `sol66-length-linked.json`
and `sol66-length-eh.json` under `build/font-markup-work/`.

Reading the ruby byte count before `c_str()` in isolation restored the native
load sequence in COFF and reduced the mismatch to 834 bytes, but added an
unreachable alignment `lea` to the linked parser's missing-delimiter loop.
The accepted linked leaf comparisons require a closed path through that
parser. Naming the deque's string
temporary in a nested scope moves its settled ESP home to `+0x44`, but moves
its actual unwind receiver away from the target (`EBP-0x2F0` instead of
`-0x2F8`) and changes the placement-delete pointer home. Neither control is
selected. See `sol67-count-only-linked.json` and `sol68-token-formal.json`.

## Ruby color setup

The `/ruby` arm now reads the base color channels in blue, green, red order
before publishing either red or green to the temporary configuration. It
stores blue, reads the saved Y position, and then publishes the height, red,
and green. This reproduces the native register use and ordering at
`0x004122D5..0x00412322`; the configuration is still four bytes lower in the
candidate frame. This step alone reduced the complete 1,728-byte candidate's
unequal bytes (counting missing bytes) from 1,246 to 1,231. The COFF EH sections and
relocations did not change. All accepted native and linked font peers remain
exact. See `sol65-ruby-color-formal.json`, `sol65-ruby-color-linked.json` and
`sol65-ruby-color-eh.json` under `build/font-markup-work/`.

## Earlier frame observations

The hash-attested raw target's entire 1744-byte main body decodes into 463
reachable instructions. Every main branch stays inside instruction boundaries;
the single RET 8 at `41266D` ends exclusively at `412670`. The complete body
SHA256 is `6343d2d6639459aaeadb9de2acd74ecbb0be02f8a908e4b84af385f1daeccebb`.
This closes normal main control flow, not remote EH metadata or unwinding.
IDA preflight still rejects the wrong open executable, so no IDA semantics or
metadata writes are used. Target, status and tracking checks pass.

The baseline used for these traces was 1728 bytes /455 reachable instructions,
canonical `a3c2e09c65e0af2c63da0a20950896721a938a3299bc3cf12b4ed600f99296ff`.
Its first difference remains current at `411FB0 / +16`: target reserves 796
bytes, source 788.
The current EDX font/ECX height-output/two-stack-word entry and RET 8 remain.

Fresh actual-instruction traces use `br>`, `/ruby>` and `color=012aEF>` with
explicit CRT/STL/font/color provider observers. The frame origin is calculated
from each emitted prologue, including its saved-register and cookie pushes.
It is not inferred from a vacant local or assigned from the old report.

| Role / position relative to the fixed frame | Target | Selected source |
| --- | --- | --- |
| Token allocation base home | +18 | +14 |
| Deque object address at grow-map call | +1C | +18 |
| Tokenizer context address | +30 | +38 |
| Original payload length across allocation | +3C | EBP |
| Allocation/consumption count across allocation | EBP | +34 |
| Temporary native string address | +44 | +40 |
| Ruby config constructor receiver | +64 | +60 |
| Ruby font constructor receiver | +18C | +188 |
| Delimiter array address | +324 | +31C |

Offsets are hexadecimal. At `strncpy_s`, target has 16 pending argument bytes,
while source has 20 because its allocation argument is still pending. Both
pass the same four actual copy arguments. Before the next loop `strtok_s`,
target already performs the temporary string's conditional heap release.
These are observed lifetimes and coordinates, not original variable names.

## Independent constraint on the owner extent

Fresh raw straight-line prologues through their first `411430` constructor call
were inspected at `431440`, `43A590` and `44DCB0`. In every case the constructor
receiver is a stack address exactly **0x194 bytes below an adjacent live GS
cookie**. The packet retains exact prologue encodings, caller-body hashes,
constructor sites and entry-relative coordinates.

This observation does not prove the original C++ `sizeof`. It does require an
explanation before increasing the shared owner extent: a larger automatic
object would extend into the independently observed cookie positions under
the ordinary nonoverlapping-object interpretation. The markup frame gap alone
therefore supplies insufficient evidence for a larger font or padding field.
The selected 0x194 owner and 0x128 config stay unchanged.

## Four bounded source controls

All controls compile serially with the same pinned O2/Ob1/GS profile and actual
render caller. Each complete function is compared; no comparison window is
cropped and no register facade or stack filler is introduced.

| Control | Complete markup bytes / instructions | Canonical SHA256 prefix |
| --- | --- | --- |
| Native size_t payload length | 1728 /455 | a3c2e09c65e0af2c |
| Separate used payload and consumed counts | 1728 /455 | a3c2e09c65e0af2c |
| Consumed count as the primary length | 1728 /457 | 93ae6d6a069f5e7b |
| Used named token string, scoped before next strtok | 1728 /455 | 633a895077bd5ba5 |

The first two controls are byte-identical to the selected source. The consumed
count control recomputes payload length and still delays allocation-argument
cleanup; the scoped string changes scheduling without recovering the target
frame. None solves the target lifetime/reservation differences. These are
source-epoch observations, not universal impossibility or LTCG conclusions.

The target plus baseline, consumed-count and scoped-string bodies execute on
the three inputs: **12 parent executions /9 source-to-target comparisons** all
agree under the observers. This small diagnostic checks those concrete traces;
it is not a new broad semantic, real library, EH, GDI or allocation-failure
qualification. No previous 2400/8640-case receipt is presented as a fresh run.

## Reproduction and handoff

```bash
taskset -c 0 nice -n 10 python3 scripts/build.py \
  --unit gpt-web-text-font-render --compare --json
```

`build/font-markup-length-20261021/formal.json` reproduces all 12 previous
complete font hashes and sizes, including accepted setter 45/hex45/blend289.
The checked-character33 remains byte-equal and uncredited in origin review;
eight candidates remain nonexact. Only the relevant font unit is rebuilt;
there is no new aggregate cold-replay claim or selected source/header/profile/
partition/relocation change in this checkpoint.

Raw main-CFG packets, canonical bodies, stack traces and independent placement
evidence are in `build/font-markup-length-20261021/`. Unselected object outputs may
be archived only after SHA256 readback; keep recipes and selected inputs.

Remaining questions are the additional fixed-frame homes, outgoing argument
cleanup, destructor-state scheduling and actual original compiler/TU context.
Do not infer extra owner fields from these gaps. Glyph +89 and the larger
ReimuObject root `496540 / +31` remain open; resume that large root from its
selected source and a fresh focused comparison rather than treating font
control results as evidence about it.
