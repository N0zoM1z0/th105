# Package-index registration, 2026-10-19

## Match the private registration through the exact archive loader

`register_package_file_entry` at `0x0041BCF0` matches **628/628** in the
CSV/reader link. An inline helper traverses the collision chain, updates
an existing entry and reports success. On a miss it leaves the current
node at the tail. This lets the append block own the common `RET 16`, as
in the target. Merely spelling the same loop with labels still placed the
return in the update arm.

The link retains the ordinary MT seed ABI, giving the library-facing archive
loader **629/629** and its forwarding wrapper **9/9**. The exact loader
calls registration at `0x0041BC9D`. Registration shares the exact 117-byte
`find` with the opener, retains the outlined node constructor and passes
the `insert` result between the map and pair on the stack. All 23 relative
and six absolute references replay. The handler, four cleanup actions,
FuncInfo and unwind map match all 130 bytes. The two distinct pair
destructors replay all 44 bytes to the folded target cleanup at `0x0041BF70`.

```bash
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0041BCF0 --json
```

Local proof: `build/package-node-work/cont15-registration-final.json`. The
previous 624-byte control fixed the insert call but differed in 200 common
bytes because the update still owned the return.

## Keep the filename on the constructor's stack

A by-value `PackagePath` leaves the borrowed filename in the first stack
word instead of promoting it to EBX. The constructor at `0x0041B7F0`
replays all 84 bytes, including its alignment instruction and two calls,
without an explicitly aligned hash local. The configured loader stays exact
with its cleanup, as do the node destructor and const-key pair conversion.

The unexported speed control now combines that exact constructor with the
native `0x54` registration frame and one `RET 16`; its registration body is
still 676 bytes. It passes the lookup key in EBX, whereas native pushes the
key pointer, and still inlines the const-key pair conversion. Preserve the
constructor and recover those two boundaries next. See
`build/package-node-work/path-ctor-14.json` and
`build/package-node-work/path-selected-{ctors,store,csv}-14.json`.

A narrower `/Ob1` control outlines only the const-key pair conversion,
inlines the first value copy and saves the chain successor across explicit
release. It emits the native 628-byte extent with both constructors exact
(84 and 82 bytes), the same 72-byte prefix and 22-byte epilogue, and the same
106 matching EH bytes. The epilogue still sits before the append block.
`find` is only 106 bytes and pops no arguments; three normal cleanup sites
call the deleting destructor instead of the ordinary destructor. Qualifying
the recursive destructor eliminates that substitution but also prevents the
normal cleanup from inlining. Keep this as a control, not the selected body.
See `build/package-node-work/paired-context{-eh,}-14.json`.

## Inherit alignment from the real archive loader

The archive loader at `0x0041BA70` aligns its stack before its sole call to
registration. In its real LTCG link, build registration for speed without
exporting it or over-aligning the hash, and keep the node constructor out of
line. Registration then uses the native `0x54` frame and one `RET 16`,
without `AND ESP,-8`. The first 72 bytes and the 22-byte common epilogue
match at `0x0041BCF0`; the first divergence is the key setup for `find`.
The prefix replay checks the hash call, security cookie and handler address.

Both the 689-byte speed control and the 577-byte `/Ob1` cleanup control
match the 27-byte handler, 36-byte FuncInfo, 32-byte unwind map and 11-byte
allocation rollback. The latter also puts all three other cleanup receivers
at their native frame offsets, but passes them in ESI rather than ECX/EAX.
The constructor still uses a 73-byte private `RET 12` entry, so neither
control can replace the selected source. Retaining hash over-alignment keeps
the 84-byte constructor but brings back an EBP frame and four returns. Adding
the real opener does not reconcile those choices in this link.

The unchanged archive-store unit still matches the 629-byte loader and its
EH, and the separately scoped constructor and converting-pair comparisons
still match. See `build/package-node-work/registration-prefix-7.json`, the
`registration-{context,cleanup}-7.log` controls and
`build/package-loader-work/replay-7.json`. Keep the real aligned caller while
recovering the native constructor, `find` and pair cleanup interfaces.

## Observed target and ownership

Original Japanese 1.06a SHA256 is
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
`register_package_file_entry @41BCF0` has a closed 628-byte span
`[41BCF0,41BF64)`, SHA256
`77497a2c590e14e4446a36cccd205db724449d36263b01e26a3f05a2fa6a2257`.
All 200 decoded instructions are reachable; direct branches stay on internal
instruction starts and the sole normal exit is RET 16 at 41BF61. The four
stack arguments are filename, archive index, entry size and entry offset.
The caller at 41BA70:41BC9D supplies these from its archive-entry parsing loop.
Only this incoming CALL was found in both candidate decoding and a complete
raw `.text` E8-lead scan. The [loader now matches](PACKAGE_ARCHIVE_LOADER_CONTEXT_2026_10_19.md#match-the-complete-archive-loader).

The root is game archive policy around the same container 702908 used by
`open_package_file_entry @41BFA0`. It hashes the filename with exact 406930 and
finds its unsigned key. A missing key inserts a fresh value. An existing key
always compares filenames, including a singleton; it updates the three
scalar fields on a case-insensitive match or appends a newly owned node on a
collision-chain miss. It leaves stored path spelling unchanged on an update.
No lock or concurrency protection occurs in this root.

Direct Ghidra input hash/base/entry/language/compiler, full mapped `.text` and
root bytes were independently attested before analysis. Observed private
callee storage was applied only as temporary analysis metadata and read back.
The decompilation was checked against raw instructions. All nine primary DB
hashes stayed unchanged and read-only aliases were removed. IDA remains
rejected for target mismatch and supplied no semantic evidence.

## Node construction and copy evidence

The constructor-like helper 41B7F0 owns 84 bytes, SHA256
`94fe2301dec70d8fd04576336b868a5c1c6a6ca39a7720dc36c272e353dfb701`.
It takes the 20-byte receiver in ESI, four arguments on the stack, returns that
receiver in EAX and pops 16 bytes. Of 32 decoded instructions,31 are reachable;
the three-byte alignment instruction at 41B7FD is skipped. Its two CALLs are
both in 41BCF0: the initial temporary and the appended heap node.

It allocates `strlen(path)+1` with array new 665B8A, publishes the pointer,
copies through `strcpy_s @68AD95`, writes index/size/offset and clears next.
The destructor 41B850 releases that path through array delete 68AA26. Its
previous CRT free identification was wrong: the pinned VC8 array-delete
entry jumps to scalar delete 6898EA, which then reaches CRT free 68C686.
Child nodes use scalar new 689DCB and delete 6898EA. The corrected source
and complete affected comparisons are recorded in
[the November 9 correction](PACKAGE_INDEX_ARRAY_DELETE_2026_11_09.md).

Copying clones the filename allocation and copies all other fields, including
the next pointer. It does not recursively clone a collision chain. The
registration insertion expression only copies fresh values with next 0; this
does not establish general safe copying of nonempty chains.

Helper 41D320 is an 82-byte pair/record copy, SHA256
`afd728b996d5aba69ba4242958b81f0f5bf8477bf971f483f766ecc4e69a3fac`.
Its receiver is ESI and source pair EDI; it has no stack arguments. It copies
the four-byte key then performs the filename-owning value copy inline.
Only 41BCF0:41BDF7 calls it. The native map-find helper 41C450 still has exactly
two decoded/raw-E8 callers,41BCF0 and 41BFA0. No initialized PE absolute-dword
references to either root, constructor, pair-copy or find entry were found.
This bounds current reference evidence; it is not a proof about dynamically
computed addresses or the original translation-unit boundary.

## Exact const-key pair conversion

`0x0041D320` is the VC8 converting constructor from
`std::pair<unsigned, PackageFileIndexNode>` to the map's const-key
`value_type`. The real registration link reproduces all **82 bytes**,
including the reachable six-byte `LEA` before the filename-length loop.
The two calls resolve to array new and `strcpy_s`; there are no absolute
fields. The closed registration CFG witnesses the ESI destination and EDI
source through the one call at `0x0041BDF7`. This is compiler-owned, not
new authored exact credit. The 84-byte node constructor still matches
through both calls.

```bash
scripts/repo-python scripts/build.py --unit gpt-web-package-index-node-constructor --json
scripts/repo-python scripts/compare-linked-unit.py gpt-web-package-index-node-constructor \
  --address 0x0041B7F0 --address 0x0041D320 --json
```

See `build/package-node-work/sol-turn17-exact-construction.json`.

## Exact checked iterator decrement

The registration call at `0x0041BE0E` reaches the SDK map's unique-key
`insert` at `0x0041C360`. Its predecessor path calls the checked iterator
`_Dec` at `0x0041C3E9`. The same two calls occur in the real registration link.
The linked `_Dec` matches all 119 bytes at `0x0041D1A0`: ESI holds the
iterator, both normal exits use `RET 0`, and one direct call and two tail
jumps resolve to `_invalid_parameter_noinfo`. This is VC8 STL code, excluded
from authored progress. See `build/package-node-work/sol-turn34-map-decrement.json`.

The intervening SDK `insert` has the same complete control flow as the
[exact Design map instantiation](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#map-providers-and-list-tail).
Only the node's nil-byte offset (`+0x25` rather than `+0x15`) and the setup
for the two `_Insert` calls differ. The two bodies have 87 ordered
operations and identical internal branch edges after accounting for those
differences. This identifies the package instantiation as VC8 STL.

The real archive link now matches this entry **230/230**, with the map,
hidden result and pair on the stack (`RET 12`). A separate `noinline` CIL
instantiation of `_Rrotate` makes the inner `_Insert` take the map in EDI;
the outer insert no longer uses EDI for the result. The previous 217-byte
body passed the result in EDI and popped only eight bytes. Unlike outlining
rotation in COFF, the CIL provider preserves the exact 80-byte rotation and
786-byte map erase. All five archive loader and lifetime entries and the
vector insertion chain also remain exact.

### Match the complete node insertion and constructor

`_Insert @ 0x0041C690` now matches **576 bytes** and **79 EH bytes** in the
archive-store link. The stock 507-byte body calls the shared right rotation
twice. `PackageIndexTreeInsert.hpp` keeps that call only for an inside
child; its outer right rotation updates links directly, and VC8 inlines
both left rotations. This preserves the 230-byte outer insert and its
two native calls into `_Insert`.

The replay checks five relative and five absolute fields, the complete
`length_error` metadata and the handler, string cleanup, FuncInfo and
unwind map. The 99-byte constructor at `0x0041D220` matches, including its
13 alignment bytes. The value-node `_Buynode @ 0x0041CDB0` still emits
130 bytes including its catch, versus 140 native. Its candidate calls
`operator new` directly where the target calls the allocator at `0x0041D440`.
The native nil-node builder at `0x0041D160` calls that same allocator; both
call sites load `ECX = 1`. Outlining the stock SDK `allocate` or `_Allocate`,
either locally or in a separate CIL input, still lets LTCG fold the count.
The outlined member is only 11 bytes rather than the native 81, which checks
overflow using a runtime count. Those controls shorten the value-node
builder to 125 bytes and the nil-node builder from 55 to 50. Keep the
current link until the allocator boundary can preserve the count naturally.
See `build/package-node-work/cont40-node-controls.log`.

```sh
timeout 85s nice -n 19 scripts/repo-python scripts/build.py --unit gpt-web-package-archive-store --compare --json
scripts/repo-python scripts/check-package-map-erase.py
```

The archive constructor, destructor, map cleanup and string-vector growth
remain exact. The separate CSV/registration link is unchanged. See
`build/package-node-work/cont39-{inner-controls.log,package-map.json,package-vector.json}`.

A separate VC8 SP1 CIL control returned the SDK insertion result through an
outlined `__stdcall` member. It restored `RET 12`, the three native exits,
and both `_Insert` calls plus `_Dec`. Canonicalizing all three calls still
leaves 199 differences over the 230-byte target extent (the control emits
227 bytes). The result pointer is the last stack argument in the control;
the target puts it between the map and the input pair. Both control calls
to `_Insert` push the map, while the target passes it in EDI. Compiling the
same member as COFF emits 187 bytes and merges the two `_Insert` calls.
Do not replace the SDK call with this wrapper: matching the cleanup count
alone does not recover either private ABI. The selected link still compares
the node constructor and converting constructor at 84/84 and 82/82.
See `SolPackageInsertResult-member-cil-inline.insert-proof.json` and
`sol-register-resume-leaves.json` under `build/package-node-work/`.

## Three temporary lifetimes

At a missing key, the target constructs three complete owners before insert:

1. A20-byte temporary node, created at 41BD8D.
2. A24-byte key/value pair, with its filename clone inline in the root.
3. Another 24-byte key/value pair, created through 41D320.

Insert 41C360 receives the third pair. Normal cleanup frees owners 3,2,1 in
that order. FuncInfo6E41FC has magic 19930522 and four unwind states; its table
at 6E41DC is 32 bytes. States 0/1/2 form the three-owner chain; state 3 rolls back
scalar storage if appended-node construction throws. The 27-byte handler is
6BDB83. Cleanup actions 6BDB60/68/70/78 use the enclosing frame; pair actions
tail-call44-byte aggregate cleanup 41BF70, which takes its pair in EAX.
These are auxiliary compiler/EH dependencies, without new authored credit.

VC8's actual `utility` header implements `make_pair(T1,T2)` by value. Its node
parameter is destroyed before insertion, unlike the target. The first natural
make_pair candidate was therefore rejected for lifetime, independently of
byte similarity. Explicit `pair<unsigned,Node>(hash,Node(...))` retains the
node, pair and const-key conversion pair through the insert call. That source
now lives with the constructors/copy/destructor in
`src/assets/PackageFileIndexRuntime.cpp`; declarations share the unchanged
20-byte physical layout in `PackageFileIndexNode.hpp`.

## Compiler controls and exactness limits

| Private source/profile | Complete registration span | Other evidence |
| --- | --- | --- |
| Ordinary O2, make_pair | 501 bytes | Wrong temporary lifetime; rejected |
| Ordinary O2, both real roots / internal-linkage node | 501 bytes | Same ordinary size and public find 105 |
| Ordinary O2, explicit pair | 559 bytes | Three owners / four EH states |
| Real-source GL O2, explicit pair, GS off | 703 bytes | Four RETs; find 116; constructor 73 |
| Same GL O2 with GS | 707 bytes | Four RETs; find 116; constructor 73 |
| Both constructors defined in class, GL O2 GS | 707 bytes | Same size/exits/helper signatures |
| In-class copy, out-of-class ctor, GL Ob1 GS | 630 bytes | Still four RETs,212 reachable instructions, wrong private entries |

The GL links have both real roots, actual node ownership bodies, the selected
CRC body, vendored zlib and pinned CRT/SDK providers. They contain no unresolved
symbols or force flags. They specialize find to a fixed global/key-in-EBX
entry, and constructor 73 uses another private argument split/RET12. Target
find is generic ESI/EAX/stack-key with RET4, and constructor 84 retains four
stack arguments. Near target size in the 630-byte control is not matching
evidence. Internal linkage alone did not reproduce these private entries.
No flag/inline/anonymous-type control is selected in public source.

The selected ordinary root is 559 bytes. Its normal source find/constructor/
insert/pair-destructor boundaries remain incompatible with target private
entries. The source EH table also has four states and the same owner offsets,
but handler cookie-frame offsets differ by 4. The formal unit maps only known
CRC/CRT calls, the accepted destructor, data and handler identity; it fails
closed on `relocation.rel32.unknown_target` for find. Constructor and insert
ABI mappings are deliberately absent too. Handler address identity is not
an exact metadata result. No new exact function or partial-byte credit is added.

The current size-oriented linked registration emits 459 bytes and merges
both filename comparisons into one call. A guarded `do` loop alone is
byte-neutral; in the speed build with `/Ob1`, it retains both `_stricmp`
sites, keeps both node construction calls, and emits the native 117-byte
`find` (now verified in the [opener link](PACKAGE_FILE_ENTRY_2026_10_19.md#the-private-map-lookup-matches)).
That 512-byte body still realigns the stack and outlines both pair-value copies.
Forcing the node copy inline alone opens both copies. Explicitly outlining
only the SDK's const-key converting constructor instead retains that call
and keeps the first copy inline. This speed `/Ob1` control emits 568 bytes.
Inlining normal destruction too gives 640 bytes. In both links, all 84 bytes
of the node constructor, 82 bytes of the pair conversion, and 117 bytes of
`find` match after relocation replay; both `_stricmp` calls are present.

The 640-byte body still aligns the stack, emits four returns instead of one,
and calls a generated deleting destructor during each inline cleanup. The
native cleanup uses the ordinary destructor followed by scalar delete.
Spelling a shared exit or using an `else` does not merge the returns. Keep the
selected source while recovering the native frame and cleanup boundary. See
`sol-turn22-register-{cleanups,control,helper-proof}.txt` under
`build/package-node-work/`.

## Execution and verification

In 67 actual-instruction comparisons, target and selected ordinary source agree
on map values, strings, scalar fields, allocation/free/copy order, preserved
registers and RET 16 stack cleanup. Cases include empty/missing/multi-key trees,
matching and colliding singleton/longer chains, case changes, three archive
indices, two stack alignments and large unsigned fields. Six allocation
exception controls stop at the call boundary and agree on live root EH state/call
prefix; a scalar-allocation null return also agrees. There is no OS unwind
execution claim.

Both sides execute actual root/find/node-constructor/copy instructions and
the attested CRC/getter. Insert is a checked contract model with separate
source/target entry adapters; allocation and ASCII CRT operations are modeled.
Red/black tree insertion, locale, concurrency and arbitrary corruption are
outside this proof. Coverage reaches 181/200 root instructions; invalid iterator
handlers and fresh-node null-tail deletion branches remain uncovered.

Fresh `gpt-web-package-file-index-runtime` build keeps the accepted destructor
43/43 after adding constructor declarations and enabling GS for this unit.
Its new registration comparison remains blocked on the private find mapping.
The related opener recompiles and its 243-case instruction model is rerun
against the current object after the shared node header changes; no differences.
No unrelated cold aggregate replay was run.

Remaining work includes original visibility/partition, private helper ABIs,
EH metadata and the archive loader 41BA70 before returning to reader/BMP code
generation. Two additional old nonexact probes named array-new665B8A as
malloc: Ogg SFL418D10 and Winsock connection 415340. Their interfaces are now
corrected in the [bounded follow-up](ALLOCATOR_INTERFACES_2026_10_19.md), without
new exact credit.
