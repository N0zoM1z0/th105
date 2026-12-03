# Script/file-buffer array ownership and parser registration

## The line parser is byte-exact

`parse_script_line @ 0x00405930` matches 399/399 in
`exact-first-csv-file-loading`. Keeping the parser unexported behind its real
`CScript::load` caller removes the extra stack alignment. Joining the two
virtual parse paths at one append block restores the native frame size and
argument-slot reuse. With that change alone, the compiler still chooses ESI
for the factory map where native uses EDI.

Instantiating the SDK `std::string::compare` overload in ordinary COFF
restores the call boundary that drives this register choice. The linked
`find` and `_Lbound` bodies then match 126/126 and 138/138, and the parser
matches without changing its calling convention. Both map helpers remain
compiler-generated. Native append is also shared with the handle manager
at `0x0040510C`; the parser witness does not imply a unique nominal
specialization for that folded body.

The strict parser comparison replays 12 direct transfers, the handler
pointer, and the security cookie. The complete 27-byte handler, eight-byte
string cleanup, 36-byte FuncInfo and eight-byte unwind map agree. VC8 names
the sole emitted cleanup `$1` although the optimized table has only state
zero; the actual table entry, owner and full code identify the action.

```bash
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x00405930 --json
```

All 15 previously accepted functions in this unit still match. The map,
string and deque comparisons and the rebuilt CSV deque witnesses are in
`build/script-parser-work/`.

## Earlier allocation and source controls

The reconstruction previously paired new[] with free in the script-prefix
temporary and FileBufferContext's destructor/replacement paths. Those four
source sites now use delete[] with the actual array element type. This corrects
the reconstruction source; it is not a claim that the original game had this
ownership defect.

The native allocation/deallocation chain is already independently identified:
array new at 665B8A forwards to scalar operator new 689DCB; array delete 68AA26
forwards to scalar delete 6898EA, then CRT free 68C686. The original source
already allocates char[] or unsigned char[] and retains the target's explicit
null guard where present. No allocator replacement, synthetic wrapper, defensive
cleanup branch, changed exception policy or forced ABI is introduced.

Only four function-scoped bindings in exact-first-csv-file-loading change from
the old free spelling to the actual emitted array-delete symbol. Unchanged
separate bitmap/SFL buffer implementations keep their existing bindings; no
blanket remap is applied across unrelated functions.

Actual dependency discovery finds two affected units:
exact-first-csv-file-loading and exact-first-bgm-stream-runtime.
Fresh canonical replay preserves all 12 accepted CSV/script/reader/texture
functions and both accepted BGM functions (14 total), including their complete
selected cleanup-EH witnesses. This is focused regression evidence, not an
all-unit corpus or runtime game test.

## Existing complete parser source is now tracked

The existing real parser in ScriptFileLoading.cpp already participates in
the accepted CScript loader's source graph, but lacked a source/ownership
ledger row. It is now registered as authored, nonexact source.

Native [405930,405ABF) is 399 bytes / 137 instructions, ending in RET 8 at 405ABC.
Whole native SHA-256:
dd534e8474d97ae97348bdcc0189d47ed643b55c98635446df715eec4ad4ecc9.
The exact CScript loader 405810 calls it at 4058C7.

A colon triggers factory-key lookup. The key ends at the first earlier space
if present, otherwise at the colon. A temporary char array receives that
prefix, a real std::string supplies the checked-map key, then the array is
deleted after the string temporary's lifetime. A found factory creates a
command and parses only the text after the colon. Otherwise the optional
default factory creates a command and parses the entire original line.
The returned command is appended to the owned command-pointer deque.
No new token trimming, missing-factory error or exception cleanup is invented.

The full linked source remains 405 bytes versus 399 native. Explicit real
callee bindings now describe its array allocation/deletion and actual map/
string/deque operations. Public exact replay still lacks a supported cleanup
contract for this ordinary free stdcall function. The member-cleanup contract
was not widened, and no fabricated member ABI or global-lifetime witness was
introduced merely to obtain a comparison. Native handler 6BDF48, FuncInfo6E45EC
and one string cleanup at 6BDF40 were inspected only as bounded evidence.
The parser is neither exact nor promoted by its exact caller.

## Verification and accounting

The affected-unit list, native parser facts and intermediate diagnostics are
retained in the same private build scope.

Only the new parser authored-origin row is materialized; its whole hash and
exact-caller edge pass the normal validator. No existing accepted function
or byte count changes. Source 1,752; authored ownership 1,772; mapped 1,779;
review 615; exclusions 1,640; match units 745. Exact remains 1,553 /441,679 bytes.

## Shared enqueue control, 2026-11-10

Native 405A78 joins the default-factory path at one enqueue block, 405A9C.
Two bounded source controls tested that ordinary command-pointer lifetime:
moving the declaration outside both branches emits 413 bytes, and joining both
successful parse paths at one enqueue block emits 410 bytes. Neither reproduces
the complete 399-byte native function; both retain a stack-aligned frame absent
from native. The original 405-byte source was restored rather than selecting
an unproven spelling improvement. The existing free-stdcall EH comparison
boundary remains unchanged.

Fresh restoration builds retain all 14 currently registered exact roots in the
linked unit. No shared input, comparison contract, source pin or exact ledger
changed.

## Command deque append and growth

The parser's actual checked-deque `push_back @ 0x00405310` and
`_Growmap @ 0x00405380` compare 110/110 and 350/350 in the rebuilt
`exact-first-csv-file-loading` image. Both are unexported SDK instantiations
in the parser's CIL object. The native parser calls append at `0x00405AA4`,
and append calls growth at `0x0040532B`. The emitted append has the same
private ESI receiver. The growth member takes the deque on the stack and
specializes its normal block-count argument to one. All nine call relocations replay with no byte masking.
The current evidence is `build/script-parser-work/command-deque.json`.

Both helpers are compiler-generated. The later parser match above retains
both complete comparisons.
