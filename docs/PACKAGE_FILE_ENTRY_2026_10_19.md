# Package-entry opener, 2026-10-19

## The residual is one local-register rotation step

The two filename loads before `_stricmp` are EAX and ECX in the target. With the
named `name` local both loads share one symbol, which global coloring puts in
EAX. Without the local they become two local temporaries, and VC8's EAX/ECX/EDX
rotation (see [VC8 source-shape patterns](VC8_SOURCE_SHAPE_PATTERNS.md))
assigns them. Writing the loop as

```cpp
if (node->next_10) {
    for (; _stricmp(node->path_00, path) != 0; node = node->next_10) {
        if (!node->next_10)
            return 0;
    }
}
```

keeps the native loop layout and the callee-saved path in EBX. Every later
temporary is then exactly one rotation step early: EDX/EAX for the names, ECX
for the size, and so on. Moving the rotation pointer to EAX before the first
name load in the real LTCG link makes all 356 bytes exact. So the target makes
one more local pick between the checked iterator's `_Ptr` load (ECX at
`0x0041C00E`) and the first name load. The only instruction there is the node
initialization `mov esi,[esp+0x14]; add esi,0x10`. In our build that load takes
ESI from a preference set by `lea node, [t+0x10]`, because `node` is already
ESI after global coloring, so the pointer does not move. Clearing the hint
on the *checked* `_Ptr` load gives that load EDX in a debugger and makes every
later temporary in the raw loop match. To keep the native ECX check, the raw
loop can instead skip EDX at the first filename. In the debugger, excluding
only EDX during that pick sends the head to EAX, the tail to ECX and the
size to EDX. The complete 356-byte body matches after all 16 relocations;
no additional allocation is needed. The ordinary raw build has no live EDX
at that point and still takes it for the head. See
`build/gpt-6.2-sol-package-opener/head-exclusion/` for both traces and
canonical comparisons.

## The named loop needs only its loop filename web in ECX

With the selected named `for (;;)` loop, `name` has two global webs: the first
comparison (`c/2/4`, EAX) and the loop comparison (`18/2/8`, also EAX). Forcing
only the loop web to ECX in the real LTCG link (`GFORCE=18/2/8#1=2` with an
occurrence-aware copy of the probe) makes all 356 bytes exact; nothing else
moves. The register costs are zero despite two neighbors: a rematerialized
zero used by the Win32 calls and `path`, whose EAX preference does not count
because `path` cannot use EAX across the calls. The target therefore needs a
live neighbor that wants EAX or is pinned to it, or an ECX preference of its
own (see
[how `Color` breaks ties](VC8_SOURCE_SHAPE_PATTERNS.md)). Two separately named
filename locals, a named comparison result, a `bool` or named-`next` guard,
`!= NULL`, an inline lookup helper (which drops the aligned frame), a
`const_iterator`, an assigned iterator and a plain `unsigned long *` offset
output all change the layout or leave the same two-byte state.
A random sample of 60 combinations of the loop form, guard spelling, `const`
hash, a named or inline archive index, size/offset publication order and the
positive or negative CreateFile test never beats the selected two bytes. The
helper-built TH123 form (`while` loop, plain output pointer) is much worse
here (27 to 93 listing lines).

A retry gated by the preceding `_stricmp` result gives the named filename
**ECX in an unmodified VC8 link**. `Color` assigns the live status `40/5/10`
to EAX and excludes EAX from the filename web `20/2/8`. The original prefix,
argument registers and publication register choices survive. This is a
360-byte diagnostic: VC8 keeps an extra `test eax,eax; je found` around the
filename load, even after `FgCompareMerge`. Declaring the known nonzero
status with `__assume` eliminates the extra test before coloring, which also
loses ECX. The useful question is how to keep that real interference until
coloring while emitting only the original status test. The complete relocation
replay and phase traces are in `build/gpt-6.2-sol-package-opener/retained-status/`.

The retry can also keep ECX without a second status test. A helper that
receives a safe filename preview uses the successor pointer as the live
EAX neighbor instead. This emits 364 bytes: two null tests and two ESI
copies where the target loads the successor straight into ESI and tests it
once. The late compare merger checks the neighboring blocks' boundary
instructions, not all tests dominated by the incoming edge. In the status
variant it encounters the successor load rather than another status test.
In the null-test variant it encounters the filename load rather than the
second null test; the scheduler moves that test ahead of the load only
later. Moving the preview behind the check leaves a single test but puts
the successor in EDI and the filename in EDX. Returning the successor from
the helper instead of updating it there also loses ECX, without removing the
second null test. Short-circuiting the comparison and successor assignment
in a single loop condition can preserve the selected 356-byte body, but
its named filename still gets EAX.

Caching the last compared name for the absent-successor arm **does** let
`FgCompareMerge` remove the second null test after register assignment.
On that arm the cached name is already in the register selected for the
preview, so the merger reaches another test of ESI with no intervening
copy. The resulting body is 356 bytes with eight unequal positions: both
name loads take EDI because the cache lives across `_stricmp`, and the
archive string address consequently takes ESI. A borrowed optional name
also recovers the single null test, but VC8 emits a stack reload and puts
the retry name in EBX. This narrows the remaining question to finding a
real projection without a live filename cache across the call. See
`last-name-preview-controls.json`, `last-name-preview.log`, and
`last-name-compare-merge.log` in `build/gpt-6.2-sol-package-opener/status-edge-flow/`.

Reading the previous node's name at the start of each retry avoids a
cache across `_stricmp`. When the cursor is advanced before selecting
that fallback, VC8 drops the fallback before `Color` and emits the same
356 bytes and two EAX differences as the selected source. Moving either
the guard or the name projection to a separate CIL input gives the same
364-byte ECX and 356-byte EDI controls as the same-input versions. A
separate input alone does not delay the relevant simplification. See
`advance-preview-controls.json` and `retry-advance-preview-old-name-local.log`
in the same directory.

Keeping separate head and collision cursors puts the loop filename in ECX
without touching C2, but promotes the checked iterator's `_Ptr` load into EBX
before the end comparison. It consequently moves the request path into EDI for
the walk and adds a jump to the loop preheader. The single-cursor baseline still
strictly differs only at `0x0041C04C` and `0x0041C04E`. See `baseline.json` and
`walk-head-tail-cursors.diff` under `build/gpt-6.2-sol-package-opener/`.

A labeled collision loop reproduces both allocation paths without changing
which nodes are tested. With a named tail filename it has the very same
356-byte body and two mismatches. Reading the field directly instead makes
it a local pick: the checked `_Ptr` load takes ECX and advances the rotation
to EDX. The node base takes ESI by preference without advancing it again, so
the filename takes EDX. An inlined `__fastcall` predicate for the checked `_Ptr` test
has the same result as `__cdecl`. Testing the address of the offset-zero
filename field gives the tail ECX, but again keeps the checked `_Ptr` in EBX
and moves the error exit. Neither is a source replacement. See
`trace/{labeled-fallthrough,labeled-tail-local,tested-slot}.log` and
`labeled-control-selected.json` under `build/gpt-6.2-sol-package-opener/`.

An inlined predicate around the **tail** `_stricmp` makes even a direct
filename field argument a globally colored EAX value. The call still
passes its two arguments on the stack. Using `__fastcall` on the inline
predicate or reversing its formals does not give the filename an ECX
preference. A cached pointer to the same CRT function, by contrast, keeps
the field form as a local EDX pick. Neither change removes the residual.

A source-level postincrement length scan supplies a different control.
VC8 assigns the byte read to CL during local allocation, which leaves the
rotation at EDX for the key address and EAX for the checked `_Ptr` read.
The raw tail then takes ECX and the later publication agrees. The native
prefix instead uses EAX for the key address, ECX for the checked read, and
EBX for the request. `std::char_traits<char>::length` retains that prefix
but also retains the raw tail's EDX pick. The manual scan therefore fixes
the rotation by changing live code, not by recovering the native prefix.
See `build/gpt-6.2-sol-package-opener/rotation-control/` for both allocation
traces and the selected strict replay: 2/356 unequal positions; the reader,
checked find, and registrar (including its EH data) remain exact.

### The first successor guard can supply the missing rotation

Reading the first successor through a volatile reference, with both names
read directly in the raw loop, leaves the checked iterator prefix intact.
`RegAssign` now spends the EDX rotation on the successor read, then uses
EAX and ECX for the two filenames. The last 196 bytes, from `0x0041C040`,
match after replaying their relative calls. This isolates the rotation
from both filename coloring and the checked iterator test.

The guard itself does not match: VC8 inserts `mov edx,[esi+0x20]` before
rebasing the node and emits `test edx,edx`, rather than the target's single
`cmp [esi+0x10],0` after the rebase. The loop alignment also changes. Ordinary
successor accessors, including a separate CIL provider, keep the memory
compare but remove its temporary allocation. Making only the later
iterator value access volatile restores the checked prefix in the
split-cursor control, but the second pointer load then uses EAX and the
tail filename returns to EDX.

See `build/gpt-6.2-sol-package-opener/guard-rotation/` for the allocation
traces and selected comparison. Widening the unqualified successor address
for comparison against zero already produces the memory `cmp` before
`Color`, so that form does not spend a register. An unsigned sign-bit bias
keeps a separate EDX load even without `volatile`, but neither it nor the
subsequent comparison folds after local allocation. Unsigned negation and byte swapping also spend the
EDX pick and leave the raw retry and publication exact. The final lowerer
changes the byte-swap comparison to `test edx,edx`, but neither it nor the
late SSA pass removes the load or the byte swap. Both controls are 356
bytes; only the prefix around the first guard and first comparison moves.
This rules out a late return to the native memory compare for those forms.
The phase traces and `late-guard-fold-controls.json` are under
`build/gpt-6.2-sol-package-opener/lookup-lifetimes/`.

### Allocating the node reload in ESI does not advance the rotation

The alternative of making the later node reload at `0x0041C01C` pick ESI
without a preference does not work. In the named-head/raw-tail control,
clearing that preference in the debugger makes `RegAssign` take EDX and
emit `mov edx; cmp [edx+0x20],0; lea esi,[edx+0x10]`. With EDX occupied it
wraps to EAX and the tail gets ECX, but the reload and guard now use EAX.
With all three caller-saved choices occupied, the nonrotating fallback
picks ESI and restores the native reload and guard, leaving the tail in
EDX. Removing the preference alone cannot supply the missing rotation.

The allocator traces and the strict selected comparison are in
`build/gpt-6.2-sol-package-opener/reload-preference/`. The selected opener
still differs at `0x0041C04C` and `0x0041C04E`; the registrar, reader,
checked find and bitmap uploader remain exact. The same checked comparison
in the exact BGM shutdown at `0x00403612` does take a local ECX pick: a token
load has just taken EAX, and the following iterator reload takes EDX. Its
trace in `build/gpt-6.2-sol-package-opener/shutdown-analogue/` shows what the
ordinary rotating case looks like, not how to color the opener's check.

Removing the export and splitting the opener or reader into a separate CIL
input does not recover the rotation. The named loop instead passes the
request in EAX and returns with `RET 8`; the named-head/raw-tail loop keeps
`RET 12` and the EDX tail. A separate native COFF reader keeps `RET 12` for
the named opener but leaves its two differing bytes. The only direct call
in the target is the reader at `0x0040CF87`.

A typed callback as a template argument keeps the opener unexported and
still yields the exact 213-byte reader with a direct call. Both `RET 12`
exits, all 16 opener relocations, the exact private find, and the same two
filename differences survive. A one-word POD handle result has the same
outcome with or without that callback. Thus neither the export nor the
scalar handle return is needed to produce the residual. See
`build/gpt-6.2-sol-package-opener/caller-context/controls.json`.

The same result holds when both sides pass the real four-byte `PackagePath`
by value, use a typed byte pointer, or pass the size output by reference.
Passing both names as `PackagePath` into the inline comparison makes no
further difference. The 213-byte reader and 117-byte find stay exact,
including with an unexported `PackagePath` opener called through the
template callback. Changing the offset pointer to a reference shortens
the opener to 353 bytes by removing the native seek reload. Passing one
12-byte request with a volatile offset pointer preserves the opener's
356-byte body, but outlines `CPackageFileReader`'s constructor; forcing it
inline produces a 241-byte reader instead. See
`build/gpt-6.2-sol-package-opener/request-context/controls.json`.

Actually sharing one inlined collision walk with the registrar does not
change the opener's raw EDX/EAX filename rotation. Naming the first
filename in that helper restores its EAX load, but the raw retry takes
EDX. A real `_stricmp` function-pointer template, `std::ptr_fun`, and an
inlineable callback in a separate CIL input all reproduce the selected
356-byte body when the retry filename is named. See
`build/gpt-6.2-sol-package-opener/shared-walk/controls.json`.

### The checked comparison can leave the tail rotation intact

A by-value pair for the checked dereference's two node pointers, with the
later `_Ptr` read qualified volatile, makes the unmodified VC8 link match
all but six bytes at `0x0041C00F..0x0041C014`. The validation reads the
sentinel first. VC8 colors it ESI and folds the later `_Ptr` read into the
compare: `mov esi,[esi+4]; cmp [esp+0x14],esi`. The target instead loads
`_Ptr` into ECX and compares it against `[esi+4]`. The 239-byte suffix
starting at branch `0x0041C015` matches, as does the earlier end-iterator
check. The checked comparison takes no local register, so
the raw retry filename gets ECX.

Reading `_Ptr` first in the SDK specialization makes VC8 color it EAX and
fold the sentinel read, but the owner then reloads from the frame into ECX.
That local pick moves the retry filename back to EDX. Qualifying the earlier
end comparison instead changes the frame and request-path allocation.
`build/gpt-6.2-sol-package-opener/slot-pair/` has the complete comparisons and
traces showing the memory-operand fold by color exit, before local allocation.

A source-only control keeps the actual iterator owner in ESI: read the owner
once through a volatile reference to its SDK slot, use that snapshot for
both owner checks, and then read `_Ptr` before the sentinel compare. This
produces `mov eax,[esp+0x14]; cmp eax,[esi+4]` and changes only `0x0041C00F`
and `0x0041C013`. All 16 relocations, the rest of the body, and the private
find agree. `Color` gives the checked pointer web `8/2/4` zero cost in EAX,
ECX, EDX and EDI. Its only unassigned neighbor is the Win32 zero operand:
`OPENTERLOAD 0` spans the validation blocks, but the pushes use a different
split web. The validation web has no preference and contributes no cost.
Binding the actual default arguments through a separate CIL unit, or joining
success and failure at one return, does not make it compete for EAX. See
`build/gpt-6.2-sol-package-opener/range-interference/` for both color traces and
the canonical controls. Selecting ECX just for the checked pointer in the
debugger gives 356/356 (`owner-keep/`). The remaining source question is how
to give that value an ECX preference or a real EAX conflict without spending
a local pick.

Using the qualified slot directly gives the correct ECX comparison, but
`RegAssign` picks ECX locally and leaves EDX for the retry filename. A named
snapshot passed into a separate `__fastcall` CIL comparison helper still gets
EAX before `RegAssign`; the inlined helper does not carry its parameter's ECX
preference. `range-forms/` records both phase traces and the canonical replay.
Changing the STL end test to `!=` or keeping the comparison result in the
loop condition retains the selected build's two tail differences. Using the
actual SDK `owner->end()` in the saved-owner check likewise leaves the EAX
choice unchanged when the snapshot follows `_Ptr`; taking it first instead
puts the sentinel in ESI. A pair or 64-bit copy of the actual cursor can
preserve the full native checked prefix without a qualified read, but it
spends the ECX pick just like the direct comparison. See the canonical
controls in `build/gpt-6.2-sol-package-opener/lookup-lifetimes/controls.json`.

### Copying the comparison operand does not supply the rotation

The borrowed-view copy that works for the rectangle does not help this
caller. Copying the tail filename into a by-value view and extracting its
pointer inside the `_stricmp` argument leaves the load a local EDX pick.
Moving `_stricmp` into the view's inlined predicate instead colors that
load globally in EAX. Putting the publication block before the retry in
source also preserves the original allocation order when VC8 recovers the
native layout.

The native registrar `0x0041BCF0` offers another comparison: it loads
its successor into EAX, tests it there, then copies it to EDI before its
ECX filename load. The opener loads and tests its successor directly in
ESI. Inlining the registrar's pointer-by-reference walk into the opener
reproduces the opener's memory guard but leaves its raw filename rotation
unchanged. The registrar's extra register at the successor test is not
part of the opener's sequence.

See `build/gpt-6.2-sol-package-opener/borrowed-rotation/` for the traces
and the strict selected replay. The selected opener still differs in two
bytes; the registrar, reader, checked find, and bitmap uploader are exact.

## A named first comparison leaves one rotation step

Writing the first comparison through a named local and the rest as a
`do`/`while` loop keeps the native loop layout:

```cpp
if (node->next_10) {
    const char *name = node->path_00;
    if (_stricmp(name, path) != 0) {
        do {
            node = node->next_10;
            if (!node)
                return 0;
        } while (_stricmp(node->path_00, path) != 0);
    }
}
```

Global coloring gives `name` EAX, so the first load matches. The second load
is a local temporary at rotation pointer EDX and takes EDX instead of ECX
(28 lines of difference). Moving the pointer back to ECX at that load in the
real link makes all 356 bytes exact. A `goto` loop, `char *` or a separately
named first comparison give the same state; a `while` that reloads `name`
merges both loads into one symbol again.

The pre-allocation IR shows why the earlier `_Ptr` reload cannot simply be
removed: the iterator's `_Ptr` field is itself a candidate symbol, but `find`
writes the iterator through its hidden return pointer, so the field stays in
memory. The local pass then reloads it once for the checked `_Ptr != _Myhead`
test (ECX, a rotation pick) and once for `node` (ESI, by preference from
`lea node,[t+0x10]`). Binding the result to a `const iterator &` changes
nothing. The missing step must therefore come from a pick with EDX
unavailable, or from a construct not yet identified.

## Retain the ordinary owned filename pointer

The pointer-sized `PackageFilename` accessor wrapper is not required for
the two-byte opener residual. The real owned field can be a plain
`char *`; bind the filename to an ordinary local at the collision
comparison. A named loop condition and a named filename inside a
`for (;;)` traversal both produce the selected 356-byte body, including
the correct typed offset copy and seek. The node constructor, copy and
destructor continue to allocate/copy/free the same filename, with the
same 20-byte node layout. Keep the observed offset value member.

The fresh CSV DLL's complete 31 comparisons were partitioned into
`core.json`, `other-csv.json` and `other-assets.json` under
`build/gpt-web-package-plain-name/`. All canonical hashes are identical
to the previous selected report (28 exact, three unchanged mismatches).
The independent node destructor, private constructor, SDK pair
conversion, archive-store constructor/destructor, nine reader member
bodies, CNumber, BMP, BGM stream/playback and wave dispatch comparisons
also pass: 25 exact comparisons across 13 focused units. See the local
`regression/` reports. The two filename register bytes remain unresolved.

A real 12-byte by-value request record (filename and two output pointers)
also retains the 356-byte, two-difference opener without a comparison
export. However, the ordinary reader caller shrinks to 171 bytes;
forcing the actual reader constructor inline instead grows it to 241
bytes. Neither reproduces the observed 213-byte reader. Keep the three
separate parameters. The direct scalar offset and `memcpy` variants
reintroduce output-store differences; a volatile scalar source read can
recover the two-byte residual but is not better supported than the
ordinary value copy. See `build/gpt-web-package-request/` and
`build/gpt-web-package-scalar-current/`.

## Express the archive open and seek through the SDK constants

The opener now uses the actual Win32 access/share/disposition/attribute
names, INVALID_HANDLE_VALUE, and FILE_BEGIN instead of numeric values.
The SDK declarations agree with the recovered file I/O interface. The
selected CSV image retains all 31 canonical hashes (28 exact, three
existing mismatches); the separate CNumber unit remains exact. Reports
are in `build/gpt-web-package-sdk-flags/`.

Additional source controls in this pass used actual iterator owner/node
checks, CRT function adapters, a hashed path value, linked-list search
algorithms, archive-name reference lifetimes, and four-byte handle return
types. The explicit checked-node diagnostics again obtain ECX with a
different prefix; the ordinary scalar/POD handle returns retain the
two-byte residual, and the other controls preserve it or worsen the
complete body. The selected source still differs only at 41C04C and
41C04E. No change to the compiler or comparison rules was used.

## Unify the native synchronous file I/O declarations

The reader, archive loader, and configuration loader share one declaration
of each Win32 file import. ReadFile and WriteFile take the SDK's actual
`_OVERLAPPED *` rather than a generic pointer; the selected call sites still
pass null and preserve synchronous I/O. GetFileSize, SetFilePointer and
CloseHandle no longer need duplicate prototypes in the callers. This
corrects the source interface without changing its Win32 calling convention.

The selected CSV image has the same canonical hashes for all 31 comparisons
(28 exact, three existing mismatches). Nine reader functions, GameConfig
load/save, both archive-store lifetime functions, and the separate BMP
loader pass fresh comparisons (14 exact across nine additional units).
See `build/gpt-web-package-overlapped/{core,other-csv,other-assets}.json`
and `regression/`. Other transitive consumers are not freshly replayed.
The opener still has two register-encoding differences.

## Use the native CreateFileA security-attributes type

The shared reader declaration now uses the SDK's `_SECURITY_ATTRIBUTES *`
for CreateFileA rather than an untyped pointer. FileReader.cpp uses that
declaration instead of repeating the import prototype. The opener passes
a null security-attributes pointer; the native import identity, call
arguments and typed-offset publication are unchanged.

The fresh selected CSV image replays all 31 comparisons with the same
canonical hashes (28 exact, three existing mismatches). Nine independent
reader member comparisons, GameConfig load/save, the two archive-store
lifetime functions and CNumber initialization also pass, for 14 exact
comparisons across nine additional units. See
`build/gpt-web-package-native-file-api/{core,other-csv,other-assets}.json`
and `regression/`. The separate BMP consumer build timed out; other
transitive consumers have not been freshly replayed in this checkpoint.
The opener still differs at its two filename register bytes.

## Isolate the checked iterator's local values

Specializing the actual VC8 const-iterator dereference and equality
members in an isolated CIL input, without editing the installed SDK,
reproduces the selected 356-byte/two-difference body and the raw
15-difference control. Naming the checked node, owner, sentinel or
comparison result does not change either body. Explicitly reloading the
node after the invalid-parameter call also preserves both controls;
separate valid and invalid returns instead retain an extra live node
and produce a 50-difference raw body. Both original validation checks
remain present in these tests. See
`build/gpt-web-package-{sdk-deref-shape,check-join-shape,sdk-equality-shape}/`.

Moving the real registrar/CRC/reader definitions within the CIL input,
changing the registrar's key/source scope, and initializing the lookup
key through a pointer/reference or its inline output helper likewise
preserve both controls and the 117-byte find. Recursive search helpers
do not inline to the native body. Release `/Z7` and normal inline depth
are neutral; lower depths lose the native inline boundaries.

The `/Zi` C1902 error was caused by Wine not finding `ntlm_auth` during
PDB server authentication. Prepending Factory's existing `wine-auth/bin`
to `PATH` lets pinned VC8 compile `/GL /Zi` and link with or without
`/DEBUG` in this game's prefix. The named, raw and split collision loops
retain their respective differences, so debug information does not fix
this allocation. See `pdb-smoke-auth.log` and the `*@zi*.diff` files under
`build/gpt-6.2-sol-package-opener/`. The selected source and profile are
unchanged.

The selected-address replay at
`build/gpt-web-package-sdk-equality-shape/formal/selected.json`
confirms the exact registrar, reader and find, with the two unchanged
opener differences. The native checked-iterator source remains the
better choice; do not replace it with an equivalent specialization
merely to name its temporary values.

## Keep the native private find convention in smaller graphs

A smaller CIL graph consisting of the actual reader, CRC, registrar and
optional archive loader/file-buffer consumers selects a different find
convention. Its key pointer is passed in EBX, and the complete find body
is 106 bytes with plain returns, instead of the native 117 bytes with
RET 4. The direct-field collision tail then gets ECX, but the path is in
EDI and the earlier lookup is wrong. Retaining the real loader instead of
exporting the registrar does not resolve this. This graph is only a
diagnostic (`build/gpt-web-package-minimal-graph/minimal.py`).

Explicitly instantiating the native find in a separate CIL provider
does not restore the 117-byte boundary in this reduced graph
(`build/gpt-web-package-minimal-provider/minimal.py`). The raw tail still
gets ECX but the key is in EBX. In the full graph, alternative exception
models, natural node/store packing, comparison result branches, and
combinations of path-length scans with iterator/key lifetimes preserve
the known residual or worsen the prefix. None yields an improved complete
body. The fresh selected-address report under
`build/gpt-web-package-minimal-provider/formal/selected.json` confirms
the exact registrar, caller and find alongside the two-byte opener
mismatch. Keep the existing source rather than adding artificial
register lifetimes or alignment.

The complete selected graph retains the correct private find and the
two-byte opener residual even with alternate real map comparators,
inline comparison calling conventions, output-reference lookup wrappers,
and early selection-field bindings. Retaining additional actual reader
and registrar exports or changing REF/ICF linker options does not help.
The focused strict replay in
`build/gpt-web-package-link-context/formal/selected.json` confirms the
unchanged exact 213-byte reader and 117-byte find. A smaller graph must
preserve those interfaces before it can replace the selected unit.

## Isolate the residual from the CSV compilation graph

The archive-loader's independent real CIL graph, with its actual global
store, reader implementation, and CRC COFF provider, reproduces the same
356-byte opener with two differences. Moving the opener before or after
the loader preserves the residual and the complete 117-byte map find.
The six store-reference fields resolve to the corresponding real object
members and have complete relocation coverage. This is a smaller
diagnostic context, not a replacement for the selected CSV unit: its
reader caller grows to 261 bytes with EH and an out-of-line package-reader
constructor, rather than the native 213-byte caller. See
`build/gpt-web-package-archive-graph/graph.py` and its linked image.

Separate actual SDK find/end/dereference/equality CIL providers also
preserve the two-difference named loop and 15-difference raw tail.
Changing the real CRC return/length ABI to four-byte PODs and scalar
variants, putting the hash and iterator into a single 12-byte record,
and using Boost scoped-array or a common linked-record base do not
improve the opener. The alternative Boost and hash ownership models
were diagnostics only, not validated replacements for the exact
node/CRC providers. The matched search state and successor-check
variants likewise do not close the residual. Local evidence is in
`build/gpt-web-package-{find-provider,hash-abi,lookup-record,array-owner,chain-base}/`.

The fresh strict selected comparison in
`build/gpt-web-package-archive-graph/formal/selected.json` confirms the
213-byte caller and 117-byte lookup are exact; the opener still differs
at 41C04C and 41C04E. Keep the selected source. Changing compilation
graphs or adding another value wrapper is not by itself an improvement.

## Distinguish global filename coloring from final allocation

The current plain-pointer source reproduces the same two-byte residual as
the earlier filename accessor. A fresh read-only C2 trace of the selected
named loop and the split raw-tail loop shows why. Before `Color`, the
named tail is a global pseudo-register (6), whereas the raw tail uses a
local temporary (0xF1). At color exit the named tail has become EAX;
the raw tail remains uncolored. Both variants retain the same 184
pre-color and 173 post-color tuples, and the size and offset loads are
still local temporaries. Final allocation in the raw variant consumes
EDX for the filename, rotates the subsequent output allocation and
produces 15 differences rather than two.

The trace links reproduce the complete selected and raw bodies and the
exact 117-byte find. See `build/gpt-web-package-color-join/{selected,raw}.log`.
Fresh selected-address reports `formal-root.json` and `formal-find.json`
in that directory confirm the unchanged residual and the exact lookup.
The later read-only ChoosePhysReg trace identifies the actual global
record and physical-register choice. For the named tail, global record
6 has weight 8, no preference edges, and zero costs for the available
registers; VC8 selects physical register 1 (EAX). The raw-tail version
has no such global filename record and assigns it during final lowering.
The successor version has the correct ECX temporary but keeps the checked
iterator node across its earlier validation calls, changing the prefix.
The complete trace links reproduce the selected two-difference body and
the raw 15-difference body, with the exact find in both. See
`build/gpt-web-package-physreg/{selected,raw,successor}.log`.

A hash-key value type used in the actual SDK map, explicit SDK owner/node
checks, paired comparison arguments, and mutable/byte/void path argument
types do not produce a better complete body. The explicit SDK checks
again recover the ECX tail in a raw diagnostic with the wrong prefix.
The remaining distinction is not the filename's pointer type, nor a
preference edge on the selected global record. Keep the real checked
iterator and pursue a genuine change to the preceding temporary
allocation sequence.

The checked iterator's const base view, result-pair ownership, a shared
collision helper with the registrar, nested/base-class node records,
typed byte-count/extent fields, and archive-store member-call contexts
did not obtain a better complete body. Repeated checked dereferences
introduced extra validation calls. The ordinary reference offset ABI
shortened the body to 353 bytes. These controls are retained in the
local `build/gpt-web-package-*-join/` scratch contexts; none is selected.
The remaining problem is to recover the original lifetime at global
coloring or the checked-iterator temporary sequence without changing
the observed prefix or typed-offset publication.

## Recover the ECX tail allocation in a diagnostic successor walk

Keeping the collision successor separate until the successful search join,
and reading its actual filename member directly, produces the native ECX
load/push at `0x0041C04B..0x0041C04E`. Its output publication, archive
indexing and seek sequence also match. The earlier checked iterator instead
keeps its node in EBX across the checks; the request starts in ESI and is
reloaded into EDI. A jump over the loop alignment is also introduced, so the
strict comparator rejects this candidate's extent. The selected ordinary
while-loop remains the better complete candidate.

The read-only `RegSimpleAssignBody` trace identifies the coupling: the
successor candidate has one initial temporary allocation (the key address
in EAX), then assigns the uncolored tail name ECX. In the selected raw-name
control, the checked iterator's second node load also consumes a temporary
register (ECX), leaving EDX for the tail and changing subsequent publication.
The accessor version colors the tail EAX before this stage. The desired
prefix therefore needs to keep the native iterator check/load sequence
while changing the allocation phase of the checked node or filename.
See `build/gpt-web-package-successor-current/nested-named.raw.cpp`,
`nested-named.raw.bin` and `allocation.log`. The raw diagnostic is not a
canonical match.

A second independent control computes the actual path length using a
postincrement pointer scan, then reads the tail filename directly. Its
complete 356-byte comparison has 37 differences, all before or at the
second comparison's request-path push at `0x0041C04D`; the remaining
182 bytes, from `0x0041C04E`, match. All 16 address fields and the 117-byte
private find replay. The control has the correct tail ECX but uses EDI for
the request, and its hash/iterator prefix differs. See
`build/gpt-web-package-length-current/raw-pointer-postincrement.cpp`
and its canonical `.bin`.

Changing the actual SDK checked iterator's CIL instantiation, separating
the reader or filename accessor into CIL, and using a real byte-count
member or offset-copy method do not close the coupled prefix/tail
difference. In particular, an unexported successor candidate with a
separate CIL reader restores the 213-byte caller but returns to a
15-byte opener residual. Keep the selected source and the original
three-stack-argument interface. Fresh selected-address replay confirms
the 356-byte opener's two differences, exact 117-byte find and exact
213-byte reader in
`build/gpt-web-package-successor-current/selected-replay.json`.

## Restore the ordinary collision walk and size assignment

With the filename and offset member types in place, the opener no longer
needs a named first filename, a separate do/while tail, or a volatile size
output alias. An ordinary while loop using `c_str()` and direct assignment
to `*entry_size` reproduce the same 356-byte canonical body, still with only
the two second-filename register differences. The offset pointer must still
be reloaded after opening the archive; removing its volatile qualification
in this context instead emits 353 bytes.

The fresh full CSV-unit comparison preserves the canonical hashes of all 31
entries (28 exact and three existing mismatches). All 11 exact entries in
the direct CNumber, bitmap, BGM stream, BGM playback and wave dispatch units
also pass. Reports: `build/gpt-web-package-final-focus/formal-natural.json`
and `regression/` in the same directory. The read-only phase trace under
`build/gpt-web-package-next/phase.log` confirms both filename temporaries
are colored EAX before final lowering; the remaining target ECX choice is
unresolved.

## Recover the filename and archive-offset value members

The pointer-sized filename member and four-byte archive-offset value member
work together. Returning the filename through its ordinary `c_str()` accessor
and copying the real offset member to the reader's matching output type restores
both publication stores, checked archive indexing, and the seek sequence. The
new formal `exact-first-csv-file-loading` comparison has **two differences in
356 bytes**, at `0x0041C04C` and `0x0041C04E`: EAX instead of ECX in the second
collision-name load/push. All eight relative and eight absolute fields replay.
The complete comparison preserves the exact 117-byte private map lookup, the
213-byte real reader caller, and all 28 previously exact entries. The two other
nonexact payloads in the unit retain their canonical hashes. This is not an
exact promotion.

The observed opener ABI is stdcall with three stack arguments and two RET12
exits. In the combined candidate, an unexported LTCG opener instead specializes
the path argument into EAX and emits RET8. The comparison export now retains
the observed ABI, as independently witnessed by the still-exact reader call.
It does not assert that the game actually exported this function. A separate
COFF reader also retains the two-byte opener residual, but that reader context
has not been fully replayed. A borrowed `PackagePath` value argument preserves
RET12 without the export but changes the reader path's callee-saved register
and introduces 14 differences.

The read-only C2 trace shows that the accessor result is already colored EAX
before final temporary assignment. Consequently the size load now gets EDX,
the size output pointer EAX, the offset value ECX, and the offset pointer EDX.
The next useful question is the genuine lifetime that gives the second filename
ECX without disturbing this now-correct sequence. Output-reference getters,
value getters, conversion operators, named tail results, and inline comparison
helpers reproduce the two-byte residual or worsen it. No artificial register
forcing or padding is used. Real archive singleton ownership, signed/unsigned
scalar offsets, typed map keys, and shared collision helpers did not improve
the seven-byte baseline on their own.

Evidence: `build/gpt-web-package-combined/formal-selected.json`,
`reader_context.py`, `tail-trace.log`, and `regression/` in the same directory.
Focused fresh comparisons also preserve the nine reader member bodies,
43-byte node destructor, private constructor, and SDK pair conversion, plus
the archive-store constructor and destructor at `0x0041B8C0` and `0x0041B980`
(14 entries across eight units). The archive-store replay completed on a
longer bounded retry. Other transitive consumer units have not been rebuilt
in this checkpoint. Keep the selected mismatch visible until the actual
strict comparison is exact.

## The native opener is unchanged in TH123

The corresponding TH123 JP1.10a body at `0x0041C080` contains the same 126
instructions at the same relative offsets as TH105's `0x0041BFA0`.
All 292 non-reference bytes agree, including the ECX load/push in the
second collision comparison. The eight relative calls and eight absolute
operands have corresponding CRC, checked-find, CRT, archive-container and
Win32 import destinations. The TH123 executable SHA-256 is
`f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e`.
The read-only sibling comparison is useful evidence for a shared original
source shape; TH123's reconstructed opener is itself unaccepted.

The selected ordinary while-loop and typed offset copy still differ
only at `0x0041C04C` and `0x0041C04E`. The private find remains 117/117,
and all 16 address fields replay. Current-source diagnostics using a
borrowed path/hash owner, a const-map lookup (with the complete alternate
117-byte find checked), filename copy ownership, positive search
continuations and comparison/member accessors do not improve the two
register bytes. The same source also retains the residual with VC8 RTM
and SP1, in a single CIL input or with the opener separated before/after
the other input. Ob1/Ob2 and the processor-target variants do not help.
The current source and saved-owner control also keep their respective two
mismatches with `/GA` and an EXE link. A real `unsigned long` key, typed
four-byte CRC key, and explicit unsigned map comparator all retain the same
opener shapes and exact private find (`build/gpt-6.2-sol-package-opener/map-key-context/`).
See `build/gpt-web-package-turn/`, `build/gpt-web-package-cil-current/`
and `build/gpt-web-package-profile/` for the isolated candidates.
Keep the ordinary loop and investigate the shared filename/iterator
allocation context rather than introducing more spelling variants.

## Keep the real archive fields and isolate register allocation

The artificial local `ArchiveSelection` aggregate is not necessary. Capture
only the archive index, write the size directly from the node, and retain the
separate offset value and reload. The focused VC8 SP1 rebuild emits identical
comparison hashes for all 31 entries (28 exact, three existing mismatches),
including the 356-byte opener and the exact 117-byte private `find`. The
CNumber, bitmap and WaveBuffer consumer units also replay all five exact
entries. See `build/gpt-web-package-focus/formal-csv.json` and the three
consumer reports in that directory. Other dependent units were not rebuilt
for this checkpoint.

A read-only trace of `RegSimpleAssignBody` in the pinned C2 DLL explains the
second-name difference: the temporary-register cursor advances EAX to ECX
when loading the lookup result address, then ECX to EDX when loading the
checked iterator. The following preferred ESI allocation does not advance
that cursor. The first filename has already been colored EAX; final lowering
therefore allocates EDX to the second filename. The size and offset are
already colored EAX and ESI respectively, and final lowering allocates ECX
and EDX to the two output pointers. This is a coupled lifetime/temporary
allocation problem, rather than a missing branch, field or relocation.
The target's second filename is ECX and its size/offset values are EDX/ECX.
See `build/gpt-web-package-focus/allocation.log` and the earlier
`goal-opener-selected/c2.log`.

Const/reference iterator declarations, naming the end iterator, explicit
pair dereference, a positive lookup branch and a scoped iterator all keep the
same seven differences. Direct output copies and stronger size/offset value
types do not improve the residual. Continue looking for a target-backed
change in the lifetime of the real values rather than adding an artificial
temporary to manipulate the register cursor. No exact credit is added here.

## Eliminate scalar ABI and ownership variants

The next focused compilation pass preserved the seven-byte baseline even
when the two reader output fields and their corresponding pointer arguments
were changed from `unsigned long` to `unsigned int` independently and
together. Changing the reader position to `unsigned int` as well had the
same result. These were complete C++ type changes in an isolated reader
header/source context, not reinterpret-casts at the call boundary. All four
variants retained the 356-byte opener, eight relative and eight absolute
references, and the exact 117-byte private lookup. See
`build/gpt-web-package-compare/scalar_abi.py`. The observed ABI does not
distinguish these scalar spellings, so keep the selected reader declaration.

The actual node metadata can also be grouped into a three-word member,
an index/size pair, or a size/offset extent without improving the remaining
register allocation. Likewise, a const map key reference, a value-path hash,
a copied checked iterator, an archive-name reference, and a base-tree
reference keep the same residual. Other collision-loop control forms
either preserve that residual or introduce further differences.
See `build/gpt-web-package-cont/` and `build/gpt-web-package-compare/`
for the isolated C++ candidates.

A cross-check of saved near-match 356-byte candidate bodies (at most 70
different bytes) found no candidate with the target ECX load/push at
`0x0041C04B..0x0041C04E`. The best remaining body still has differences
at `0x0041C04C`, `0x0041C04E`, `0x0041C05C`, `0x0041C062`,
`0x0041C065`, `0x0041C067`, and `0x0041C06D`. The isolated comparator
rechecked those seven addresses and the exact shared lookup against the
selected linked image. These negative results do not establish the
original source spelling. In particular, they favor investigating the
earlier checked-iterator/filename allocation lifetime rather than adding
more interchangeable output types or merging candidate byte sequences.
No candidate was promoted and no authored exact credit is added.

## Reload the offset output after CreateFileA

A volatile read confined to the seek's actual reload gives the same
canonical body as qualifying the whole offset parameter. Keeping the
publication pointers together in a borrowed record also leaves the
filename allocation unchanged. On the lookup side, reusing the length
scalar for the CRC key and wrapping the checked cursor in an inline
borrow both preserve the raw control's 17 differences. The CRT spellings
`stricmp`, `strcmpi`, and `_strcmpi` resolve to `_stricmp`'s entry in the
pinned CRT and leave the named loop's two differences. These comparisons
and the exact private find are recorded in
`build/gpt-6.2-sol-package-opener/lookup-stage/controls.json`.

The selected source keeps the offset pointer volatile and publishes the size before
reading and publishing the offset. VC8 now reloads the output pointer from
the incoming stack slot after `CreateFileA`, reproducing the native seek
through `SetFilePointer` and the full 356-byte extent. The output stores
and later seek retain ordinary 32-bit values; no snapshot of the offset is
carried across the API call.

The remaining **seven differences** are register encodings: the collision
loop passes the second filename in EDX instead of ECX at `0x0041C04C`,
and the size/offset publication at `0x0041C05B..0x0041C06D` uses different
temporaries. All eight relative and eight absolute fields, both RET12 exits,
the 12 trailing INT3 bytes, and the 117-byte checked lookup replay. A
read-only C2 trace reproduces the full body and splits the problem:
`Color` has already assigned EAX to size and reused ESI for the offset, but
the second filename remains uncolored until final lowering assigns EDX.
Borrowing the name or extracting publication into an inline helper does not
change either choice. Compiling the opener as a separate CIL input, before
or after its current TU, leaves the same seven differences with both VC8 RTM
and SP1 compilers and the same CRT link inputs. Keep the existing layout and
investigate the two register choices separately. See `goal-opener-selected/c2.log`
and `goal-opener-cil-context.log` under `build/package-node-work/`.
The VC8 aliases `_strcmpi`, `stricmp` and `strcmpi` resolve to the same
`libcmt:stricmp.obj` entry. Using them for the tail comparison or both
comparisons leaves the same seven differences
(`build/design-owner-live/opener-crt-names.log`). Grouping the size and
index with the size output pointer preserves all seven differences, regardless
of member order. Grouping the offset and its pointer changes the publication
or seek registers without fixing the size half. Keep the two output lifetimes
separate (`build/goal-21/package/output-snapshot.log`). Moving the size and
offset publication into actual inline node members leaves the same seven
register differences, with all 16 relocations and the 117-byte checked lookup
replayed. Returning the archive index after both stores instead widens the
mismatch to 30 bytes. Declaring that late node view disjoint reduces it to
24, but leaves the archive-index read on the wrong side of the size store.
The early index and size snapshots do not have to share a local record to
reproduce the seven-byte baseline. See `build/goal-100/package-publication-reload.log`
and `build/final-review/package-node-member-publication.log`. Unlike the
volatile offset parameter, making the size parameter itself volatile
extends the mismatch into archive lookup and seek, even if the size store
also stays volatile. A volatile read of the second filename leaves its EDX
allocation and the seven-byte residual unchanged
(`build/final-review/package-output-role.log`). Copying the contiguous
index and size fields as one eight-byte representation gives the same
result. Marking the output addresses disjoint instead increases the
residual without moving the second filename out of EDX. See
`build/final-review/package-{native-field-pair,disjoint-outputs}.log`.
The exact neighboring registrar also uses ECX for the second filename
(`0x0041BEE0`), but it advances the node through EAX before copying it to
EDI. Inlining a tail helper that updates the opener's node by reference,
as the registrar does, leaves the opener's EDX load unchanged. Keep the
opener's direct ESI advance
(`build/final-review/package-collision-walk-ownership.log`). Using the SDK's
`unsigned long` for the stored size and `long` for the stored offset leaves
the same seven differences and the exact lookup. Changing the 32-bit
field types does not explain the register choices
(`build/final-review/package-file-size-type.log`). Reassigning one output
cursor from size to offset keeps the 356-byte extent and exact lookup, but
loads the offset destination into EAX and increases the mismatch to 10–15
bytes, depending on when the offset is read. Keep the destinations separate
(`build/goal-100/package-reused-output-cursor.log`).

Adding a borrowed offset field to the size/index snapshot leaves the seven
register differences if the offset is still read into a value before the
store. Publishing the borrowed field directly moves later registers. The
seek must also keep its direct dereference: naming a distance after
`CreateFileA` preserves the reload but changes two operand bytes. An early
invalid-handle return moves the shared exits and shortens the body to 345
bytes. See `build/goal-21/package/{lazy-archive-offset,seek-result-flow}.log`.

All 28 accepted CSV entries and 27 exact direct consumer entries remain
exact. The merged CSV, Design, font and application replays also pass on
the same image. The wave dispatch retains its earlier unbound destructor
edge; its two accepted reader entries both match. See
`build/package-node-work/goal-opener-selected/` and
`goal-opener-reload-{registers,helpers}.log` in the parent directory.

## Keep the opener through its real reader call

`FileReaderOwner::open` at `0x0040CF40` retains the unexported opener.
The exact 213-byte reader witnesses the direct call at `0x0040CF87`,
including the three arguments on the stack. Removing the comparison export
alone had left the older opener at 353/356 bytes with 50 differences:
VC8 kept the offset pointer in EBX across `CreateFileA`. The selected source
now emits 356 bytes and reloads the offset pointer as described above.

Giving the opener internal C++ linkage in the real reader TU, with or
without `inline`, preserves the 356-byte comparison and both `RET 12`
exits. The same seven register encodings differ, and `find` still matches.
A `__cdecl` control emits plain `RET` instead. See
`build/goal-100/package-local-source-linkage.log`.

Reusing the head filename local in the tail changes the unexported
opener's ABI: LTCG moves an argument out of the stack frame, emits
`RET 8`, and adds a jump over the loop padding. Preserving the public
ABI restores both `RET 12` exits and the 117-byte lookup, but leaves 15
register differences, including the original second filename load.
A separate successor local, published before or after `_stricmp`, keeps
the original seven differences. See
`build/goal-100/package-tail-{public-abi,successor-ownership}.log`.

POD wrappers for the filename or the two individual output arguments,
and an lvalue reference for the size output, preserve both `RET 12`
exits and the same seven differences. Passing the outputs together as
one eight-byte record also keeps the stack cleanup but shrinks the body
to 345 bytes. Keep the three independent arguments. An inline checked
chain cursor (`advance()` returning success) instead specializes to
`RET 8`; separating the increment from the null test preserves the
original comparison. See `build/goal-100/package-value-argument-records.log`
and `build/goal-100/package-chain-cursor-owner.log`.

A const view of the archive names emits identical bytes. A const map view
calls a separately emitted `find` overload; all 117 bytes of that overload
match at `0x0041C450`. Replaying its call in the scratch image leaves the
same seven opener differences. See `build/goal-100/package-const-map.log`
and `build/goal-100/package-archive-access-owner.log`.

The SDK `find` at `0x0041C450` now replays through the exact
`register_package_file_entry` call at `0x0041BD49`. That stronger
witness keeps the lookup private and verifies all 117 bytes without
relying on the nonexact opener. The opener still calls the same body
at `0x0041BFDB`. See
`build/package-node-work/goal-private-opener-csv.json`.

## Earlier filename and archive-index controls

Naming the head entry's filename before `_stricmp` matched the first
comparison at `0x0041C029`. Only a mismatch advances the chain, and each
remaining filename is read after its next-pointer check. In that earlier
353-byte body, the first-name change left 50 differences against the
356-byte target.

All eight relative and eight absolute fields replay. The shared `find`
remains exact at 117 bytes, the CSV unit keeps all 23 exact comparisons,
and its Design and bitmap candidates are unchanged. The dependent bitmap,
audio and CNumber units also keep their accepted matches. See
`build/package-node-work/opener-15/{exact-first-csv-file-loading-26.json,initial-match-26.log}`.

### Size/index snapshot before the offset fix

The size/index record makes VC8 calculate the archive-name index in EAX.
The `LEA`/`SUB` and both indexed operands at `0x0041C0A2..0x0041C0B2`
now match. In the complete comparison, 52 of the common 353 bytes differ,
down from 56; the native extent is 356. The opener still retains the offset
pointer in EBX instead of reloading it at `0x0041C0DD`. Capturing the offset
with the other two fields loses the improvement.

All eight relative and eight absolute fields replay, and the 117-byte
lookup and all 23 accepted CSV entries remain exact. The other nonexact
payloads in that link are unchanged. See
`build/package-node-work/opener-15/selected-csv.json`.

## Scope and target evidence

Observed against original Japanese 1.06a SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`:

- `open_package_file_entry @41BFA0` owns `[41BFA0,41C104)`, 356 bytes,
  SHA256 `0fe57031fa66c1e1141f945c79607ccd0d7cade48ba30ea4058b7c8c12a440c3`.
  All 126 decoded instructions are reachable in the static CFG; branches land
  on internal instruction starts. Both exits pop 12 argument bytes.
- The three arguments are filename, size-output pointer and offset-output
  pointer. Return is a file handle or zero. `FileReaderOwner_open @40CF40`
  calls it at `40CF87`, with outputs in its package-reader object.
- `41C450..41C4C5` is a separate 117-byte, 45-instruction search/copy helper,
  SHA256 `4ca7b126ac065046c073c205b40bea47487efb4b33af14c041ecf6f8bc8ab8a4`.
  Its observed entry takes the container in ESI, result buffer in EAX and key
  pointer on the stack, with RET4. The returned iterator is two dwords.
  Its two decoded callers are `41BCF0:41BD49` and `41BFA0:41BFDB`.

IDA preflight still rejects the attached database's different executable.
Direct Ghidra was independently attested for input hash, base, entry point,
language/compiler, complete mapped `.text` and root bytes before decompiling.
The private register/stack metadata was read back. Decompiled text was a
hypothesis, checked against raw instructions. All nine primary database file
hashes stayed unchanged; temporary read-only project aliases were removed.

## Observed data and behavior

The container at `702908` has a four-byte prefix, head pointer at +4 and size
at +8. Search nodes have left/parent/right at +0/+4/+8, unsigned key at +0C,
mapped value at +10, color at +24 and nil flag at +25. The mapped value is an
inline 20-byte record, not a pointer:

| Record offset | Observed role |
| --- | --- |
| +00 | owned filename pointer |
| +04 | archive filename index |
| +08 | entry size |
| +0C | absolute entry offset in that archive |
| +10 | next record in the hash-collision chain |

This corrects the retained `offset_04` and `key_0c` names. The destructor
already used only +00/+10, so its allocator behavior and layout do not change.
`702914`, used as a mode word by CF40, is outside this 12-byte container.

The filename vector is at `7028F8`, with first/last/end at +4/+8/+0C.
Elements stride 28 bytes: string storage at +4, length at +14 and capacity at
+18; capacities below 16 select inline storage. Checked vector indexing is
inlined in the target. The native VC8 map/vector/string source is a supported
container hypothesis; its physical sizes, checks and search semantics agree.
The compiler helper is now excluded from authored totals under
`vc8-package-map-find-106a`.

The target hashes `strlen(path)` bytes with the existing case-insensitive CRC
at `406930`. If no key matches, it returns zero without writing outputs. A
singleton record is accepted without comparing its filename. Only a record
with a non-null next pointer enters the `_stricmp @68B038` collision walk.
Exhausting that chain also returns without writing outputs.

On a hit, the archive index is captured before output publication. The size
and offset are written before opening. The selected archive name is passed to
`CreateFileA` through IAT `6C0098`, with access `80000000`, share 1, null
security, OPEN_EXISTING3, flags 80h and null template. INVALID_HANDLE_VALUE
becomes zero, leaving the published outputs intact. Otherwise the target
calls `SetFilePointer` through IAT `6C0090` with the output offset, null high
word and FILE_BEGIN0. The seek result is ignored; it returns the file handle.

## The private map lookup matches

The current file/CSV/script link emits **117/117 bytes** of the package map
`find` at `0x0041C450`, with no relocations. At the opener's call
`0x0041BFDB`, ESI holds the map, EAX points to the result iterator,
and the stack holds the key reference (`RET 4`). The speed-oriented
registration control independently emits the same lookup. The size-oriented
registration link instead inlines it, so keep that control separate from
its exact const-key pair conversion.

Keep the CRC's public cdecl entry, snapshot the checked collision successor
before assigning it, and put the successful seek and return inside the valid
handle branch. The selected opener now matches the first 97 bytes, including
both the CRC and private lookup calls. Its complete comparison improves from
316 to **59 differences** in 353 of 356 bytes. Both filename comparisons and
`CreateFileA` are at their native addresses. The three-byte shortfall is at
the seek: the candidate caches
`entry_offset` in EBX; native reloads the parameter and then the value.
The output stores and some register operands still differ.

A separate native COFF CRC provider gives the same call-interface improvement
as preserving cdecl in CIL. Naming the length, archive string or seek offset
does not change the resulting register choices. Replacing the two output
arguments with a by-value pair at the real reader call likewise reproduces
all 353 candidate bytes and leaves the offset pointer in EBX. An inline seek
helper is also neutral. Keep the ordinary output arguments. See
`sol-turn18-opener-formal.json`, `sol-turn18-opener-outputs.txt` and
`sol-turn22-opener-outputs.txt` under `build/package-node-work/`. All 41
accepted consumers of the selected source retain their bytes and EH, and
the Design/upload diagnostic payloads are unchanged.

Changing either output parameter to a reference, taking the address of
`entry_offset` in an inline seek helper, and grouping the two output stores
all reproduce the same 353 bytes. None brings back the reload at `0x0041C0DD`.
The private lookup still matches 117/117 in these controls; see
`build/package-node-work/sol-opener-output-direction.txt`.

```bash
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0041C450 --json
```

See `build/package-node-work/sol-turn17-csv-0x0041C450.json`.

## Source and compiler experiments

`src/assets/PackageFileEntry.cpp` now implements that policy with native
containers and the existing CRC symbol. `PackageFileIndexNode.hpp` shares the
corrected record declaration with the accepted destructor. No private source
calling convention is fabricated for the search helper.

| Private control | Complete root | Search helper / vector indexing |
| --- | --- | --- |
| Ordinary SP1, defined globals | 283 bytes | public ECX/sret-stack find 105; separate vector[]68 |
| Ordinary SP1, external globals | 283 bytes | same root bytes and boundaries |
| Ordinary SP1, const views | 283 bytes | same root bytes; const-qualified symbols |
| Real-source SP1 GL link, exported opener | 333 bytes | private find 116; vector indexing inlined |
| Complete reader/BMP dependency link | opener 333; CF40 212; BMP 2152 | private find 116; target boundaries still differ |

GL reproduces the opener's eight-byte stack alignment and inlines checked
vector indexing. It specializes the search differently: its container becomes
a fixed global, key travels in EBX and no stack argument is popped. The target
retains a generic ESI container argument and stack key. This is a concrete
visibility/partition difference, not proof of a unique original TU or source
spelling. This trial predates the later
[exact registration caller](PACKAGE_INDEX_UPDATE_2026_10_19.md#match-the-private-registration-through-the-exact-archive-loader)
at `0x0041BCF0`, which shares the exact 117-byte lookup with the opener.
An installed RTM link attempt failed to load `msobj80.dll`;
it provides no RTM code-generation comparison.

The first private link used a simple equivalent CRC loop. On checking the
live mapping, the already accepted `case_insensitive_crc32` body was found in
`src/config/ScoreMusicLookup.cpp`; later links use that selected body. Its
ordinary full 293-byte replay passes again. The complete dependency experiment
uses the selected BMP body, real FileReader and package sources, actual global
container definitions, the selected CRC body, a real table-getter provider,
vendored zlib CRC source and pinned CRT/SDK libraries. It links without
unresolved symbols or `/FORCE`. It is a function-context experiment, not a
standalone game build or original partition claim.

With the opener, CF40 and CRC exported to preserve their observed public
entry ABIs, the complete CF40 canonical payload is unchanged:
212 bytes, SHA256
`ac9caab6bf725b1f1aafb2bfa162717861bdfff8a27f3103450e2683a4df5c4c`.
All four HIGHLOW and three E8 fields have named owners; strict mismatch is
still +0. BMP has a 2152-byte callable plus 45 metadata bytes (2197 total),
frame 438h versus target 430h, with first difference +10h. All 19 translated
fields have map/local owners; diagnostic payload SHA256
`d8eac9b5385981664658f8e56992a36a7e253b4ee2aacf8620ab50f507fa5642`.
Completing these providers does not by itself recover the target frame or
code generation. These links earn no exact credit.

## Execution evidence and replay

Private Unicorn execution compares actual target instructions with the
selected ordinary root and its real compiled map/vector helpers. Both sides
execute the attested target CRC and table getter. In 243 cases, outputs,
return values, preserved registers, stack cleanup and ordered calls agree.
Fixtures include empty/missing/multi-node trees, true casefold-hash collisions
using `[`/`{`, singleton filename bypass, collision head/middle/tail/miss,
ASCII case comparisons, three archive indices, inline/heap strings, two input
stack alignments, shared size/offset outputs, open failure and ignored seek
failure. Three invalid-vector cases stop at the CRT invalid-parameter entry.

Coverage is 122/126 root instructions and all 45 target search-helper
instructions. The three impossible-under-valid-iterator owner-check failure
calls and the continuation after the returning invalid-vector handler are
uncovered. `_stricmp` and Win32 I/O are modeled; locale behavior, real file I/O,
handler continuation and OS exception unwinding remain outside this evidence.

The selected source compiles in `gpt-web-package-file-entry`. Formal comparison
stops at `relocation.rel32.unknown_target` for the ordinary map-find helper:
mapping that incompatible ABI to 41C450 would be false evidence. The extra
out-of-line vector call also has no target callable to bind. Data-address and
the three known external-call identities are recorded independently. No
percentage or first-byte exact comparison is claimed for this probe.

Focused fresh builds replay all 12 accepted functions across
`gpt-web-package-file-index-runtime`, `gpt-web-score-music-lookup`,
`cross-v106a-file-reader` and `gpt-web-cbitmap-data-runtime` exactly, including
the 43-byte destructor after its shared declaration changes. Existing CF40,
BMP, PNG and file-loader probes remain nonexact. The ordinary selected BMP
payload remains 2181 bytes. No cold aggregate replay was run.

Next recover the genuine shared index-helper caller/ownership context, then revisit
reader construction and BMP workspace/EH lifetimes. The registration follow-up above
now supplies that second caller's source, with private ABI differences still
unresolved. No exact numerator changes.
