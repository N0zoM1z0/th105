# System-effect tracked update and prune

Japanese TH105 1.06a `0x00456D70` is a 201-byte SystemEffect manager helper,
SHA-256 `3d388c3213b3e439b25969e50cbc0a28982fa4e44133e2d618c5db2e7846cba5`.
The Scenario command update calls it with the verified two-word virtual-member
pointer. It invokes the callback for each tracked object, retains a live object,
and otherwise releases its handle and erases the checked-list node. The native
release target is an independently exact 170-byte handle-manager function.

The selected `TObjectManagerBase<SystemEffectObject, SystemEffectObjectBase>`
source uses the actual manager/pool and a typed standard-list view of its
physical `0x54` list storage. The earlier candidate was also 201 bytes, SHA-256
`8a0b422d86622752dde63ee7ce1af9bc48a4876d94806d157e0a6fa4e6c764f4`,
but originally differed at +159 in the inline erase. Binding a const
reference to the actual handle token before releasing it recovers the
native register allocation. The current body is exact 201/201 with all
calls replayed, including the handle release and checked-list failures.

```bash
scripts/repo-python scripts/build.py --unit gpt-web-system-effect-tracked-update --compare --json
```

See `build/system-release-work/formal-update.json`. The Scenario command
update calls this method but is not itself exact.

A bounded x86 observer compares five valid checked-list fixtures: empty,
single live, single dead, mixed live/dead, and a callback that changes one
object from live to dead. It checks update/release/free order and arguments,
forward and backward list links, count and stack cleanup. Native and source
traces agree, and a state-offset mutation is detected. The callback, handle
release and node free are controlled mocks; real object lifetimes, invalid
list behavior, allocation failures and whole-game execution are not proved.

## Closed LTCG control (2026-12-02)

Before the const-reference token fix, a direct typed manager view, a const
end query and a named erase result all reproduced the old 201-byte candidate
with its erase register rotation at `+159`. The selected COFF source above
supersedes these controls.

A genuine closed graph now links under VC8 SP1 `/GL`: the unchanged update,
the actual handle-release body and the actual critical-section methods, with
the latter two compiled as COFF inputs. The complete-layout release provider
independently remains exact at 170/170. The exported update becomes 231 bytes,
with an aligned frame, and retains the erase register rotation. Its missing
Scenario caller context remains relevant.

The linker emitted a native COFF object with `/LTCGOUT:filename` for this
control. The standalone release-provider comparison is retained at
`build/scenario-command-work/release-provider.json`; the old private link
recipe is not needed for the selected COFF unit above.
