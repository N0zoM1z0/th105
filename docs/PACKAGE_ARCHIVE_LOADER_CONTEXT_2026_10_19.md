# Archive loader template ABI and persistent analysis, 2026-10-19

## Match the complete archive loader

Saving `names_1c.size()` before assigning `count_38` gives VC8 one store after
both size branches join. The direct assignment emits a separate store on each
branch and shifts the following reads. The named count also restores the
three-byte loop-alignment instruction at `0x0041BC0D`.

The original archive link matched all **629 bytes at `0x0041BA70`**, with
10 REL32 and 12 absolute fields and 101 bytes of cleanup EH. The formal
loader comparison now lives in `exact-first-csv-file-loading`, where the
same nine-byte wrapper at `0x0040CF30` witnesses the private ECX entry and
the loader in turn witnesses the [exact registration](PACKAGE_INDEX_UPDATE_2026_10_19.md#match-the-private-registration-through-the-exact-archive-loader).
The two archive-store lifecycle entries keep their original unit.

The formal 162-byte `vector<string>::push_back` also follows the exact loader
at `0x0041BB47` in the CSV link. The separate archive-store context below
continues to replay all 162 bytes, then the two private insert entries.
See `build/package-node-work/cont15-full-csv-comparison.json` and
`build/package-node-work/cont15-archive-vector.json`.

## Keep the stack receiver and the cdecl allocation call

The checked insert at `0x0041C4D0` now matches all **177 bytes**. Adding the
real `AngleLookup.cpp` CIL input lets the compiler pass the vector receiver
on the stack at `0x0041C53F`, rather than in ECX. This keeps the constant
count of one while restoring the native `RET 16` in `_Insert_n`. Exporting
that entry instead restored the cleanup width by passing a count and kept
the wrong receiver.

With only the alignment context, `_Insert_n` emitted 811 bytes. The native
slow path pushes the count and null pointer for `std::_Allocate<std::string>`;
the 811-byte candidate called an outlined `allocator::allocate` with the
count in ECX. Declaring the real `_Allocate` template external in the
archive CIL and instantiating it in the existing allocator COFF input lets
LTCG inline the allocator wrapper. The native call and its deferred stack
cleanup return, and the complete `_Insert_n` at `0x0041C910` matches
**812/812**. Its 22 relative and two absolute fields replay, along with both
catch bodies and 193 separately owned EH bytes.

```sh
scripts/repo-python scripts/build.py --unit gpt-web-package-archive-store --compare --json
scripts/repo-python scripts/check-package-vector-insert.py
```

The 162-byte `push_back`, archive lifecycle and single-iterator map erase
replay in this archive link. The formal wrapper and loader comparisons stay
exact in the CSV link.

## Keep placement delete visible to the vector's rollback

The mixed archive link now matches `_Uninit_fill_n` at `0x0041D4F0` (170
bytes), the string swap overload of `_Uninit_move` at `0x0041D5E0` (313), and
the checked `_Umove` forwarder at `0x0041D380` (39). The exact `_Insert_n`
calls fill once, move directly twice, and the forwarder twice. Both catches
destroy the constructed prefix through `allocator<string>::destroy` before
rethrowing.

With the inline SDK placement-delete definition visible, VC8 drops the two
saved pointer arguments in each helper's unwind action. That shrinks each local
frame by eight bytes and changes the catch-loop alignment. Keep placement new
inline, but link the SDK placement delete from the existing
`src/library/FontMarkupPlacementDelete.cpp` COFF input. The arguments and
frames return, and both unwind actions call the one-byte `0x00402810` entry.
Making the allocator destroy declaration external as well is not equivalent:
it keeps fill exact but grows the swap-move body to 317 bytes.

The same `check-package-vector-insert.py` command checks the four additional
bodies (523 callable bytes), 314 EH bytes, and 43 alignment bytes, with the
real caller edges and all address fields. The archive lifecycle, map cleanup
and insertion remain exact. Local proof:
`build/archive-vector-copy/cont49-construction-proof.json`.

## Recover the archive path frame

Using VC8 `_MAX_PATH` for the buffer passed to filename registration restores
`load_package_archive_impl`'s `0x150` frame. The byte length still bounds the
same copy and terminator store; the buffer still starts at settled
`ESP+0x4C`. The original spelling of the declaration is unknown.

The real static-CRT link with string allocator support and ordinary
registration and MT seed interfaces now matches the 46-byte GS handler,
11-byte cleanup funclet, FuncInfo and unwind map. The 9-byte wrapper matches
and the vector insertion still uses ESI at `0x0041BB47`. The full loader
is 628/629 bytes with 265 differences after 10 REL32 and 13 absolute-field
replays, down from 270. The first difference at `0x0041BAD5` is a branch
displacement; the count publication and read/registration scheduling still
differ. The standalone COFF comparison still rejects its incompatible vector
call. See `build/package-loader-work/sol-turn15-selected-{coff.json,link.txt}`
and `SolTurn15Archive-selected+public-reg+public-seed.replay.json` there.

## Result and evidence class (October checkpoint)

The authored loader `41BA70` remains **nonexact**, with its selected ordinary
source unchanged. No authored match, byte increment, source selection or
compiler-profile change is made here. Vector string append `41C270/162` is newly classified as a compiler exclusion.
Allocator string destruction `4102D0/42` was already excluded by the native
CFileList template anchor; its unclassified function-table status did not mean
unknown origin. This checkpoint adds ABI/context corroboration for it. The
paired body replays are private compiler-origin diagnostics, not accepted
canonical match-unit results.

Only the original Japanese 1.06a executable is used, SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Fresh preflight rejects the attached IDA hash 10350095; no IDA semantic calls
are used. Exact observations come from that PE and independently attested
mapped Ghidra bytes. Retained source, generated decompilation, original class
names and TU ownership remain hypotheses.

## Complete target scopes and the hidden allocator use

| Address | Bytes | Decoded / ordinary reachable | EH-augmented reachable |
| --- | ---: | ---: | ---: |
| Loader 41BA70 | 629 | 205 / 204 | 204 |
| vector<string>::push_back41C270 | 162 | 67 / 67 | 67 |
| allocator<string>::destroy 4102D0 | 42 | 14 / 14 | 14 |
| Uninitialized-fill hypothesis 41D4F0 | 170 | 66 / 51 | 66 |

The loader's sole skipped instruction is the 3-byte alignment LEA at 41BC0D.
Both 162/42-byte helper CFGs close completely at their RET4 boundaries. The
loader supplies ESI=7028F8 and a stack string reference to push_back. The
allocator destroy caller supplies ECX=allocator and a stack string pointer;
the 42-byte callee does not read ECX.

The 170-byte fill helper reads count from ECX and first/value from its stack.
Its ordinary CFG misses the allocator use. Target handler 6BDB11 selects
FuncInfo6E418C, whose nine DWORDs are:

```text
19930522  3  006E4150  1  006E4178  0  0  0  1
```

The try-map at 6E4178 is `(0,1,2,1,6E4168)` and the handler record at 6E4168 is
`(40h,0,0,41D563)`. The EH landing 41D563 reads allocator at `[EBP+10h]`, then
calls 4102D0 at 41D573 with ECX=allocator and a stack element. Adding that entry
reaches all 66 instructions. Source/header corroboration is the pinned VC8
`memory` implementation of `_Uninit_fill_n`: partial-copy failure destroys
constructed elements through its allocator and rethrows. The two tag words
are opaque physical stack slots, not recovered original application types.
A normal-RET-only extent misses required exception code. The later
[placement-delete comparison](#keep-placement-delete-visible-to-the-vectors-rollback)
closes the full helper and its EH.

Target scope SHA256 values:

| Scope | SHA256 |
| --- | --- |
| 41BA70/629 | 9e97c3ceea6298777705f8f031fa7d4a6d4daf81a954b3ec19a60ea66b2bb63a |
| 41C270/162 | 924c9a86c11ae4ebb63357e9f7289dbc0c6140f6cf9d46a02648bafe8aeb1d0b |
| 4102D0/42 | f6476a560fe2750fb569a3f97078bfc822071f81acd3967d3edb7c5457a90e03 |
| 41D4F0/170 | 47d5f67465c2bfa2816ab8eddb18236fea15a5feb57307d573b7e88acd2bb787 |

## Actual source partition controls

Sixteen fresh successful serial controls use the current Store, Node/registration,
opener, loader, reader, critical-section and MT sources, plus the selected
real CRC body, real zlib and pinned static CRT/Kernel32 providers. All compile
with /O2 /GS /GR /EHsc /MT; the primary aggregate has /GL, and the named native
inputs omit /GL. The linker uses real DLL CRT startup, /LTCG and /OPT:NOICF.
No unresolved/force option, custom code stub or fabricated register declaration
is used. Commands, current implementation/header hashes, tool/library pins,
objects and image/map hashes are retained in each control's commands.json.

`native-owner` means the actual `PackageArchiveStore.cpp` is an ordinary COFF
input; the other selected providers remain together in CIL. Native registration
initially includes the actual Node definitions. The registration-only controls
separate those same definitions into CIL and compile only the unchanged
registration body as ordinary COFF. Reader and MT controls isolate their real
sources. These are alternate comparison artifacts, not selected original TUs.

Publication controls retain the observed standard callable ABI of the real
registration and/or MT functions through DLL exports. The private loader,
private vector entry and private global lifetimes are never exported. These
flags are diagnostic ABI retention; they do not assert exports in the original
EXE. Whole-COFF publication also loses cross-function optimization information,
so it is not equivalent to retaining an interface while its CIL body remains
visible.

| Context | Loader bytes / frame | push_back bytes | seed bytes |
| --- | --- | ---: | ---: |
| all | 627 / 148h | 161 | 57 |
| native-owner | 627 / 148h | 162 | 57 |
| native-owner-mt | 630 / 148h | 162 | 61 |
| native-owner-mt-published-registration | 631 / 148h | 162 | 61 |
| native-owner-published-registration | 628 / 148h | 162 | 57 |
| native-owner-published-registration-mt | 628 / 148h | 162 | 61 |
| native-owner-published-registration-seed | 628 / 148h | 162 | 61 |
| native-owner-reader | 627 / 148h | 162 | 57 |
| native-owner-registration | 595 / 138h | 167 | 57 |
| native-owner-registration-only | 595 / 138h | 167 | 57 |
| native-owner-registration-only-mt | 598 / 138h | 167 | 61 |
| native-registration | 595 / 138h | 166 | 57 |
| native-registration-only | 595 / 138h | 166 | 57 |
| published-registration | 628 / 148h | 161 | 57 |
| native-string-allocator | 627 / 148h | 162 | 57 |
| native-string-allocator-published-registration-mt | 628 / 148h | 162 | 61 |

The all-CIL allocator destroy is 34 bytes, with private ESI input and RET 0.
The actual native Store COFF contains a conventional allocator::destroy COMDAT.
In that context the selected CIL destroy retains the stack element/RET4 and
becomes 42 bytes; its dependent fill retains allocator, so push_back restores
its allocator PUSH and becomes 162 bytes. The same caller can therefore change
interface when real native template definitions are present elsewhere. This is
an observed context dependency; it does not uniquely recover the original TU
or compiler release.

Private full-byte relocation replay of those two bodies gives zero differences
for 42/42 and 162/162, with one/three named REL32 fields and no internal HIGHLOW
fields. The source identities are the real VC8 allocator/vector template
symbols. All other bytes, including saved registers, arguments and RET cleanup,
are retained. Vector origin is recorded in `package-loader-string-template-context-vc8-106a`;
the allocator keeps its pre-existing CFileList anchor. Neither receives an authored
mapping, source-present row or matches.csv entry.

Retaining the standard registration ABI restores four stack arguments while
preserving the loader's8-byte alignment. Native registration instead changes
both the interface constraints and optimizer information, yielding an
unaligned 138h frame. Publishing seed restores its 61-byte normal cdecl body;
its loader can remain 628 bytes because call-sequence growth changes alignment
padding. Equal sizes are not equal payloads.

At this checkpoint the target had frame 150h and the aligned controls had frame 148h,
a different count-publication join and different register/stack scheduling.
The path buffer was 256 in these controls; stack slack and decompiler arrays
did not recover its original declaration. The ordinary selected probe
still has a conventional ECX vector call, so the new ESI witness is not added
as a false binding to that unit.

The old allocator origin ledger supplies an independent CFileList/deque<string>
instantiation witness. Linking the complete native FileList TU exposes six real
UI dependencies, so that incomplete graph is not used. A smaller control
explicitly instantiates the same real VC8 header method, retaining a genuine
ordinary implementation. It gives 627/628-byte loaders, frame 148h and the same
162-byte push_back while keeping the archive owner in CIL.

`src/library/StdStringAllocator.cpp` now retains that compiler-library source.
The dedicated unit `gpt-web-vc8-string-allocator-destroy` gives a **formal 42/42
compiler-only comparison** with its actual standard callable ABI. It receives
no authored source-present or match row. The already-accepted archive lifetime
unit uses that ordinary COFF support through its existing typed library-input
contract. Its focused cold rebuild remains **163/163 and 228/228 exact**, with
all coupled EH code/data verified. No accepted authored byte is added or lost.
The private full-graph lifecycle replay also preserves all 13 regions/606 bytes.

## Full loader/container execution

Two minimal native-library graphs are executed independently against target
instructions: `native-string-allocator` and
`native-string-allocator-published-registration-mt`. The earlier native-owner
pair also passes the same 9 scenarios. Each passes all
**9 scenarios / 31 archive API calls / 194 actual registration entries**.
The model checks registration entry counts, final vectors/count/map/chains,
tree links/order/red-black properties, allocation/release sizes and order,
ABI-preserved registers and stack, and complete final destruction with no live
allocations.

The added 8/12-archive scenarios reach the real vector fast path at 41C2BD and
fill entry 41D4F0, and the corresponding actual source fill entry. They include
long archive strings and repeated updates. Earlier four-archive cases reached
the fill helper through insertion but never reached the fast push_back block. All prior empty/failure,255-byte names,
embedded NUL, high-bit sizes/offsets, punctuation collisions, growth and 170
registration scenarios remain. Target coverage is 2277 distinct instruction
addresses; source coverage is 2191/2218 for the two minimal-library graphs.

Only Win32 I/O/uncontended locks, successful allocation/release and ASCII
stricmp are modeled. Actual C++ initialization and atexit destruction execute;
full CRT startup, OS unwinding, failure cleanup, concurrency and malformed or
short-read input behavior remain outside this proof. The EH ABI observations
come from raw target metadata/instructions, not simulated Windows dispatch.

## Persistent Ghidra state and remaining uncertainty

The initial read-only visit verifies executable identity, base, entry,
x86-Windows target, complete mapped text SHA
`f5cb09ff0a54362356d8c4cce853cbcb14552499cce12cf7390d0868db9ebe97`
and all four scopes. It finds no primary function entries for those addresses:
earlier archive readbacks were temporary views, not persisted primary state.

A private copy now receives the four bounded function bodies and physical
parameter storage, stack purges and returns. The loader return explicitly uses
**AL:1**: a printed bool type alone had left its custom return storage
unassigned. Three real named KERNEL32 external locations become function
metadata with the CreateFileA/ReadFile/CloseHandle stdcall prototypes and
28/20/4-byte purges. External locations are snapshotted before mutation.

The saved copy is reopened read-only. All four bodies, every register/stack slot, AL
return, opaque tag words, nominal thiscall convention for the two RET4 member views,
purges and all three import prototypes are read back, with target
identity/text/scope attestation repeated. Only then is it promoted to primary; all
nine promoted file hashes equal the verified copy. The old CPU-root pins describe
the predecessor. No target bytes change. The direct processes run sequentially, no
analysis, CPU 0/nice10,384 MiB heap.

Decompiler output is still a hypothesis: remaining direct-callee prototypes
and EH interpretation are incomplete. Original buffer capacity, complete
source partition, enclosing class/inheritance and game-method ownership remain
unknown. Continue the whole 629-byte caller and its real call/alias/frame
constraints; the 162-byte helper witness does not resolve those residuals.

Private scripts/hypotheses remain below `.analysis/archive-loader-shape-20261019/`.
The former COFF probe failed closed on the private vector call. The exact
linked comparison above replaces it.

## Packed index-field reads, 2026-11-10

Archive entries contain two DWORDs, a byte length and that many filename bytes.
The next entry therefore need not start on a four-byte boundary. Native
`0x41BC57` and `0x41BC59` load the offset and size directly from that packed
cursor. The selected source now copies each four-byte field into its unsigned
integer with `std::memcpy`, rather than dereferencing a potentially unaligned
`unsigned int *`. This removes the C++ alignment requirement on ordinary valid
index data while preserving the target's unchecked parsing policy.

Fresh pinned builds preserve every byte in all 200 non-debug COFF sections and all
332 relocation records, including the loader and its EH support. Four valid
variable-length record examples exercise every cursor alignment modulo four; the
actual native load instructions recover the same offset/size words. The canonical
whole-root comparison remains blocked at the existing private vector `push_back`
binding at that checkpoint. The exact linked comparison above retains both
unaligned reads.
