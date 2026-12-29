# Package-entry opener (`0x0041BFA0`)

## Where it stands (2026-12-24)

This is the only authored function without a zero-difference unit. The build is
two bytes off: the retry loads the filename into EAX where the target uses ECX.
About 3,500 linked source spellings and 31 compiler option variants have not
closed it, so another blind sweep is unlikely to help. A further attempt needs a
source form that changes one of the register-allocation events described under
[controls](#controls-not-worth-repeating-unchanged).

## Current result and replay

`open_package_file_entry` is source-present but not accepted as exact.
The selected source is [`src/assets/PackageFileEntry.cpp`](../src/assets/PackageFileEntry.cpp),
included through `src/assets/CsvFileLoading.cpp` by `src/battle/scenario/ScriptFileLoading.cpp`.
The pinned VC8 SP1 link emits the complete 356-byte body with eight REL32 and
eight DIR32 fields. The only differences are `0x0041C04C` and `0x0041C04E`:
the retry loads and pushes the filename in EAX instead of ECX.

```sh
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading \
  --address 0x0041BFA0 --address 0x0040CF40 --address 0x0041C450 \
  --address 0x0041BCF0 --address 0x0041AE60 --json
```

The reader (213 bytes), map find (117), registrar (628) and bitmap uploader
(954 callable bytes, 1,041 with dispatch data) remain exact. After a source
change, rebuild the unit; compare the full opener and any accepted consumers of the changed inputs, including their owned extents.

## Target evidence

The original Japanese 1.06a executable has SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The opener owns `[0x0041BFA0, 0x0041C104)`; both exits are `RET 12`. Its
canonical body SHA-256 is
`0fe57031fa66c1e1141f945c79607ccd0d7cade48ba30ea4058b7c8c12a440c3`.
Its only decoded direct caller is `FileReaderOwner::open` at `0x0040CF87`.
It takes a filename and separate size and offset output pointers, and
returns a file handle or zero.

The map at `0x00702908` has a head pointer at +4 and size at +8. Its nodes
have left/parent/right pointers at +0/+4/+8, unsigned key at +0x0C, inline
mapped record at +0x10, color at +0x24 and nil flag at +0x25. The mapped
record is 20 bytes:

| Offset | Role |
| --- | --- |
| +0x00 | Owned filename pointer |
| +0x04 | Archive filename index |
| +0x08 | Entry size |
| +0x0C | Absolute byte offset within the archive |
| +0x10 | Next record in the hash-collision chain |

The opener hashes `strlen(path)` bytes using the case-insensitive CRC at
`0x00406930`. A missing key returns without writing outputs. A singleton
is accepted without `_stricmp`; a collision chain is searched with
`_stricmp` at `0x0068B038`. Chain exhaustion also leaves outputs untouched.
The archive index is captured before the size and offset stores. The
filename vector at `0x007028F8` holds 28-byte VC8 strings; the target inlines
its checked index and short-string access.

`CreateFileA` opens for generic read with share-read, `OPEN_EXISTING`, and
`FILE_ATTRIBUTE_NORMAL`. An invalid handle becomes zero, leaving the
published outputs intact. Otherwise `SetFilePointer` uses the published
offset and `FILE_BEGIN`; the seek result is ignored. The target reloads the
output pointer after opening. Making that pointer a reference, even to a
volatile pointee, instead keeps it live in a saved register and produces a
353-byte body. This is distinct from the current 356-byte filename residual.

## The private map lookup matches

The SDK map find at `0x0041C450` matches **117/117**, with no relocations.
Its callers at `0x0041BD49` and `0x0041BFDB` pass the map in ESI, a result
buffer in EAX and the key reference on the stack. The function fills the
two-dword checked iterator and ends in `RET 4`. It is compiler library
code (`vc8-package-map-find-106a`), not an authored progress item. Keep the
real `std::map::find` source and verify the complete private boundary when
changing the compilation graph. The ordinary COFF `find` is not an
interchangeable ABI.

The [registrar](PACKAGE_INDEX_UPDATE_2026_10_19.md) matches independently.
It puts the retry filename in ECX too, but tests the successor in EAX
before copying it to EDI. The opener advances and tests ESI directly.
The corresponding TH123 JP 1.10a opener at `0x0041C080` has the same 292
non-reference bytes, including the EAX/ECX filename pair. It corroborates
that sequence; it does not supply accepted TH105 source.

## The named loop needs only its loop filename web in ECX

Global `Color` picks EAX for both names in the selected loop. The retry
filename has no ECX preference and no competing EAX neighbor on the
native one-test path. A prior `_stricmp` miss carried into the next
iteration occupies EAX and sends the name to ECX, but leaves a redundant
status `test/jcc` and a 360-byte body. `__assume` removes the status test
before coloring and loses ECX. A nullable filename preview can instead
keep the successor in EAX, at the cost of a second null test and ESI copies.

Caching the previous name lets `FgCompareMerge` remove the duplicate
null test *after* coloring, but both name loads then use EDI because the
cache lives across `_stricmp` (356 bytes, eight differing positions).
Rereading the previous name in each retry avoids that cache; VC8 eliminates
the fallback *before* coloring and returns to the selected EAX allocation.

### Allocating the node reload in ESI does not advance the rotation

Direct field arguments use the local allocator instead of global `Color`.
The key address takes EAX, the checked iterator load takes ECX, and the
subsequent node reload takes ESI by preference without advancing the
EAX/ECX/EDX rotation. The two raw filenames therefore take EDX then EAX,
and the publication registers rotate too. Naming only the head puts it
in EAX; the raw retry still takes EDX. An ESI fallback with no preference
also does not advance the rotation.

Excluding EDX just for the raw head pick in a debugger yields 356/356,
including all 16 relocations (`head-exclusion/skip-edx.diagnostic.json`).
In ordinary source, a volatile or transformed first successor read can
spend that EDX pick and give the raw loop the correct names and publication.
The first guard then uses extra instructions instead of `cmp [esi+0x10],0`.
The late lowerer and SSA pass do not remove those instructions
(`lookup-lifetimes/late-guard-fold-controls.json`). Neither control is an
acceptable replacement for a stock compile of natural source.

### The checked comparison can leave the tail rotation intact

A saved-owner control holds the checked iterator's owner in ESI, reads a
named `_Ptr` before the range compare, and reloads `_Ptr` afterward. Its
raw retry and publication match. The only differences are
`0x0041C00F` and `0x0041C013`: the range check uses EAX instead of ECX.
`Color` ties the available registers; the only unassigned neighbor is a
preference-free, rematerialized Win32 zero, split from the later argument
pushes. Selecting ECX just for that web in a debugger gives 356/356.
Using the qualified slot directly assigns ECX in the local pass, spends
the rotation, and moves the retry to EDX.

## Controls not worth repeating unchanged

- Sharing the walk with the registrar, function-pointer templates,
  `std::ptr_fun`, and an inlineable comparison in separate CIL preserve
  the named EAX retry or move the raw rotation by one step.
- A borrowed `PackagePath` passed by value or through an unexported
  template callback, a typed byte pointer, and a size-output reference
  preserve the exact 213-byte reader but leave the named residual. A single
  12-byte request can preserve the opener but changes reader inlining.
- A file-local **native COFF** wrapper returning `map.find(key)` gives
  EAX/ECX to both raw filename loads, but it passes a different lookup ABI,
  holds the iterator node in EBP across the checked calls, and omits the
  native aligned frame. The wrapper still calls the public SDK find. This is a
  different body, not an alternate exact unit.
- Alternate compiler input order, reduced CIL graphs, CRT comparison
  aliases, filename wrappers, pointer widths within the same representation,
  and straightforward predicate spellings did not improve the canonical
  body. Many rotate the retry correctly only by changing the checked
  prefix or another live instruction.

- Five further walk forms, tried 2026-12-23 against the current member names,
  do not match. A force-inlined chain search and a `for` walk with a `found`
  label give 330 and 327 bytes. Rereading the name at the end of the loop keeps
  the 356-byte body and the same residual. Assigning the successor inside the
  condition, or comparing through a helper that takes the name by reference,
  changes the control flow.

A 2026-12-23 sweep linked 1383 spellings, crossing forms of the hash call, map
lookup, node binding, collision walk, guard, output stores and `CreateFileA`
block. None matches, and the closest two shapes bound the problem:

- With the walk's `path` local, every variant of the other parts that stays at
  356 bytes keeps the same two-byte residual.
- With a named filename for the first comparison and `node->path` in the retry,
  the body matches except for register names: the retry takes EDX instead of
  ECX, and the publication and vector-index registers rotate with it (15 bytes).
  No lookup or node spelling moved that rotation. A change that makes the local
  allocator pick one register fewer, or two more, before the retry would close
  this form.

A second sweep of about 680 spellings started from the walk that tests the
successor before advancing:

```cpp
if (node->next) {
    for (; _stricmp(node->path, path) != 0; node = node->next) {
        if (!node->next)
            return 0;
    }
}
```

It matches the target except for register names: the first filename takes EDX
and the retry EAX, where the target has EAX and ECX. One more local-allocator
pick between the iterator range check and the first comparison would align all
of them. Argument spellings for both `_stricmp` operands, guard and successor
spellings, node bindings and inline walk helpers do not supply it. A
force-inlined first comparison gives the correct head and publication registers
(14 or 15 bytes), but then the retry takes EAX or EDX, and in the 14-byte form
`path` moves from EBX to EDI.

A register-pick trace of that walk (`head-exclusion/probe.gdb`, 2026-12-23)
gives the whole order before the first filename: the map key address takes EAX,
the iterator load for the range check takes ECX, the node reload takes ESI by
preference, and the filename then takes EDX. The tuples between the range check
and the filename are only the node address and a memory compare of the
successor, so nothing there asks the local allocator for a register. A full-game
link of the same walk allocates EDX and EAX as well, so the surrounding program
does not move the rotation.

To rerun the trace under the current shared Wine, start gdb on
`/usr/lib/wine/wine` and set software breakpoints once `c2.dll` is mapped at
`0x10B00000` (catch `mprotect`); hardware breakpoints set at `starti` no longer
fire.

Moving the whole lookup (hash, map find and walk) into one force-inlined
helper is ruled out too: twelve pointer, reference and out-parameter shapes all
drop the opener's aligned frame (`and esp, -8`), so the iterator local belongs
to the opener itself.

The local rotation pointer in this `c2.dll` is at `0x10D0F854`. It returns to
EAX at function entry (`0x10BDA34F`) and, only under `/ZI`, at each user
statement (`0x10BDA404`). It advances only on the rotating pick at
`0x10BDAB46`, which also skips occupied registers. That leaves two routes:

- Both filenames read directly: one more rotating pick, or EDX occupied, at the
  first comparison.
- First filename colored globally (named or through an inline helper) and the
  retry read directly: the range check must not advance the pointer while still
  using ECX. One single-exit variant (helper comparison, direct retry, trailing
  `if (node)`) gives both filenames their target registers, but keeps the
  iterator node in EBX, so its range check differs.

Single-exit and trailing-check spellings (about 1,400 variants, 2026-12-23/24)
reach neither route exactly.

Compiler options do not move the residual either (2026-12-24). On the selected
source and on the two nearest walks, 31 option and library-macro variants of the
main translation unit reproduce the same bytes, including `/Ot`, `/Ox`,
`/Oy-`, `/G7`, `/EHa`, `/Ob1` and `/J`. `/O1`, `/Os` and `/Oi-`
produce unrelated bodies; `/Gr`, `/Gz` and `_SECURE_SCL_THROWS` do not build.

`build/gpt-6.2-sol-package-opener/` (local, ignored) keeps only the GDB probes
and the two diagnostic results named above; the probes read
`build/reimu-tail-work/opnames.json`. The variant sources, logs and generator
scripts were removed on 2026-12-24: the generator targeted older member names
and no longer ran. `build/tools/linked_sbs.py` shows an instruction diff;
acceptance uses the configured replay. Earlier 1.06a trials, analyzer history
and execution probes are in this file's Git history; their candidate sizes and
pending statuses are not current.
