# Scenario texture publication follows the loader result

The Stand, foreground and background commands now consume the token through
`TitleResourceManager::load_texture`'s returned pointer. The two list commands
also select their destination entry before calling the loader, preserving the
native destination across that call instead of looking up the list tail afterward.

## Native evidence

All addresses refer to the pinned Japanese 1.06a executable.

- Stand: call `0x459201` returns a pointer; `0x459206` reads `[EAX]`, and
  `0x45920E` stores that value into the selected text entry. The same value
  reaches the sprite texture-options call at `0x459231`.
- Foreground: `0x45960F..0x459623` selects and checks the list tail before
  the loader call at `0x459640`. The returned token is read at `0x459645` and
  stored through the saved node at `0x459647`. Only afterward does the code
  reload the list tail for the sprite operations.
- Background: `0x45988C..0x4598AD` similarly selects the destination before
  the loader call at `0x4598CE`. `0x4598D3..0x4598D5` reads the returned token
  and stores it through that saved node before the later list lookup.

The existing loader source returns its output pointer on both paths, so this
review does not establish a different gameplay result for that provider. It
corrects the interpreter's explicit call/data-flow reconstruction without
inventing a callback, failure guard, null check or resource lifetime.

## Current source and comparison

The source retains reads through the loader's returned pointer at all three
sites. List commands retain the destination selected before loading, then
look up the sprite entry for later operations.

The old unresolved-constructor reports and removed trial objects are
superseded by the [current complete interpreter comparisons](SCENARIO_COMMAND_UPDATE_2026_10_25.md).
The interpreter remains unselected and nonexact; these data-flow observations
do not confer partial exact credit.
