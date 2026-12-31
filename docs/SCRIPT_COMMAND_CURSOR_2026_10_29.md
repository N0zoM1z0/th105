# CScript owns commands and a checked iterator

> [!NOTE]
> **Status update (2026-12-31):** `CScript_next_command` (`0x00405AC0`, 104
> bytes) is exact in `exact-first-script-next-command`. The note below keeps
> the results and names of its own date.

The pending deque 014 contains CCommandBase pointers, not command factories.
The three old runtime cells 028/02C/030 are one 12-byte VC8 checked deque iterator.
ScriptCommandRegistry.hpp and ScriptLifecycle.cpp now model those actual types.
No exact count changes: constructor 65 and genuine-LTCG destructor 95 remain exact.

## Independent native evidence

The command-line parser 405930 looks up a factory, calls its virtual create
slot at 405A61, then calls the returned command's parse slot at 405A76. Its
fallback similarly creates at 405A8C and parses at 405A9A. Both paths append the
created command pointer to deque 014 at 405AA4. Factory objects remain separately
owned by the map 000/default factory 00C; they are not the deque values.

Load 405810 initializes the cursor from the deque's begin position:028 is zero,
02C is the deque address and 030 is its logical offset. Next-command405AC0
compares that iterator with deque.end(), dereferences it, then increments the
logical offset. The selected VC8 header's actual iterator is 12 bytes and
reproduces the three constructor stores and checked access layout. Compile-time
checks now pin its size and offset 028. The unnamed/uninitialized010 cell is
unchanged.

## Source and focused validation

The constructor initializes current_28() as a genuine iterator rather than
three void pointers. Cleanup deletes CCommandBase objects before popping their
slots, retaining the independently verified native order. The linked contract
uses the actual command-pointer deque destructor/tidy symbols; its full native
EH cleanup validation still passes.

The dependency graph identifies 18 affected units with 77 accepted functions.
All 77 freshly replay exact. Existing nonexact results are preserved separately:
clear_commands296/170, Scenario constructor 1528/1527 and render 930/930 retain
their previous canonical candidate hashes. The Scenario interpreter remains
blocked at its unqualified local string-copy constructor, not accepted.

The full destructor receipt retains its validated_cleanup_eh packet. No cold corpus
rebuild or unrelated origin-check claim is made. Default CI validates the final
header/source/manifest reconciliation.

## Earlier next-command boundary controls

The later [separate SDK instantiation](SCRIPT_NEXT_COMMAND_SOURCE_2026_11_04.md#byte-exact-cursor-and-sdk-dereference)
reproduces both the cursor and its private checked dereference.

A private next_command implementation using the real iterator emits
104 bytes in COFF, but calls the iterator dereference through normal ECX rather
than target-private EAX. Genuine CIL instead inlines that dereference and emits
156 bytes; a genuine iterator-reference lifetime gives 153, still nonexact.
No forced ABI or inlining barrier is introduced. Those controls stay private;
no new method, helper or authored credit is selected from them.

## Authored cursor ownership, 2026-11-03

The complete 104-byte `0x405AC0` body has two reachable returns, no uncovered bytes
or indirect/outgoing jumps, and SHA-256
`f055a70e7657ac54bc37a49178b9e70497c30886170bd2eea163e46b1f69f4c8`. The freshly
exact scene timeline loader calls it at `0x45415F` and `0x4546EC`; its entire
1,676-byte code-and-switch payload also replays exactly. Together with the observed
command iterator and cursor policy, these support game-authored ownership. The
source and private iterator helper ABI remain unproved, so this is origin
classification only and adds no exact bytes.
