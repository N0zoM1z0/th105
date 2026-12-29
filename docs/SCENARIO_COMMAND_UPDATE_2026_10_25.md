# Scenario command interpreter `0x00458440`

`CScenarioData::update` matches **6,121 callable bytes**, the full
**6,216-byte dispatch payload**, and **250 bytes of remote EH** in the
original Japanese TH10.5 v1.06a. The source is
[`src/battle/scenario/ScenarioCommandUpdate.cpp`](../src/battle/scenario/ScenarioCommandUpdate.cpp),
compiled through `ScenarioCommandUpdateContext.cpp` with VC8 SP1 x86 `/O2 /GS`.

```sh
scripts/repo-python scripts/audit-scenario-command-update-target.py
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python scripts/audit-scenario-command-eh.py
```

The main comparison replays 216 REL32 and 64 DIR32 fields. It includes three
alignment bytes and all 23 switch destinations. The separate EH audit follows
the handler through FuncInfo and all nine unwind actions: 142 bytes of code
and 108 bytes of metadata. Only the 6,121 callable bytes count as authored.
Local receipts: `build/scenario-next/cont19-final.json` and `cont19-eh-final.json`
in the same directory.

## Reuse the storage-pointer local in both continuation checks

Assign `text.data()` back to `bytes` for the upper check after the lower
check passes. VC8 still reads storage separately at both checks. The
reloaded pointer now retains the initial data pointer's symbol instead
of getting a fresh temporary, so `OptLeftWeightTree` puts length first.
Length/data weights become `0x1DE60/0x1DCE0` and `0x1DFA0/0x1DEE0`;
the former data temporaries weighed `0x1E740` and `0x1F880`. This restores
ESI and EDX as the addition destinations at `0x00458F4F` and `0x00458F8B`.
Changing only one expansion fixes only its addition. The traced object
reproduces the ordinary payload; the read-only logs are
`build/scenario-command-work/cont19-{selected,exact}.suffix-sort.txt`.

In the wait arm, name the SDK `end()` before subtracting one from the other
checked iterator. This fixes the wait upper sum at `0x00458EB8`. Capturing
length instead fixed the sum but exchanged the preceding LEA's base and
index. Both arms still use the genuine SDK range erase (`0x0040FAE0`) and
checked iterator advance (`0x00410360`).

## Keep both deque pops in the SDK

The result arm enters phase three only if the synchronized word matches,
then returns `1` directly from the arm. Both the nested equality and the local
return are needed. Either change alone leaves VC8 using a register-held zero
at the second pop. With both, the two sites share the checked-read and
`deque::pop_front()` helper, defer the capacity load past the count test,
and store both zeros as immediates. At `Color` exit both capacity shifts are
uncolored. The traces are in `build/scenario-next/cont18-pop-selected-trace.log`.

The outlined peek (`0x004553C0`, 92 bytes) and pop (`0x00428930`, 100 bytes)
also use the SDK and match in their own units. Keep `queue_control_word`'s
narrow caller declaration: the callee's DWORD home does not imply a 32-bit
source argument. A widened declaration changed the interpreter's extent
and the exact collector at `0x0042B460`.

## Target ownership and behavior

The target audit verifies the vtable cell `0x006C2998`, the callable interval
`[0x00458440,0x00459C29)`, and its dispatch at `0x00458C7F` into the table at
`0x00459C2C`. There are 1,690 reached instructions and 230 ordered calls,
including 14 indirect calls. The callable SHA-256 is
`7062af4006e7ea7f92d8401280bfe123715b729eb1c1bf991e15b6f892de915f`;
the payload ends at `0x00459C88` and has SHA-256
`0a37b616b4d17a6d3cf2d42fa2f9f9b38540cca3005659591f0c44cc856384aa`.
Eight subsequent INT3 bytes are outside this unit; their placement remains
part of executable integration. ECX receives the owner; exits establish
AL as `00`, `01` or `FF`, not the upper bits of EAX.

- `_mbsrchr` searches both suffixes; `@` takes priority over backslash.
  Both suffix arms rebuild text before updating state. The rebuild helper
  (`0x00456760`) separately matches 563 callable and 110 EH bytes; its TU
  keeps the render-entry destructor visible for inline cleanup.
- Command 2 sign-extends the slot byte before installing the character.
  Command 5 uses `TCommand4<std::string,int,float,float>` and narrows its
  second argument to the spawn interface's 16 bits.
- Command 3 uses the map key to select the entry, uses `text_098` for the
  Stand directory, then publishes the original key as the active name.
  See [Stand resource lookup](SCENARIO_STAND_RESOURCE_2026_11_10.md).
- Stand and the two list commands read the texture token through the
  loader's returned pointer. The list paths select the destination before
  loading and look up the sprite again afterward. See
  [texture publication](SCENARIO_TEXTURE_PUBLICATION_2026_11_10.md).
- Render entries are `0x9C` bytes, with alpha at `0x98`, delta at `0x99`,
  and two implicit trailing padding bytes. An explicit two-byte field
  adds a word copy absent from native node allocation. Existing entries
  fade by -5; `BLACK` creates the untextured 640-by-480 black sprite. Keep
  the C-string comparison inline at `BLACK` and outlined at `Start`.
- The two roster reset calls use primary vtable slot `+0x44`.
  Slot `+0x4C` supplies the pending-state byte; across the 15
  [roster vtables](../config/roster-fighter-vtable-origin-anchors.toml), it
  reaches `Fighter_handle_system_command` at `0x004773A0`. Both calls remain
  virtual. Fighter slot setup, character install and text-entry teardown
  have separate exact units.

The compiler-owned string operations in `vc8-scenario-string-operations-origin`
include counted and substring append, assignment, concatenation, comparison
and iterator advance. `cross-v106a-short-deque-front` independently matches
the 71-byte checked `std::deque<short>::front` at `0x004321B0`.
