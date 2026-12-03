# Shared Scenario sprites and record layout

For pinned Japanese v1.06a, `ScenarioData.hpp` uses the actual `CSprite` in the
`0x9C` render entry and `0xDC` text entry. Consumers use ordinary sprite members,
including `scale_x_88` / `scale_y_8c`, and share the text-entry ownership rules.

The implicit sprite copy at `0x00455160` reproduces 116 bytes. Render-list node
allocation at `0x00455BE0` reproduces 100 bytes and calls that copy. The render
entry stores alpha at `0x98`, signed delta at `0x99`, then two implicit padding
bytes. An explicit two-byte array would incorrectly copy a word absent from
the target. The canonical node/growth probe is `vc8-scenario-render-node-origin`.

Scenario rendering (930 bytes), list fading (431) and construction (1,527) are
now exact in their configured units. Their old nonexact sizes and aggregate
progress totals are superseded by the canonical ledgers. The
[interpreter](SCENARIO_COMMAND_UPDATE_2026_10_25.md) remains unselected and
nonexact, with resolved relocations; its former unresolved-string-constructor
blocker no longer describes current work.

Existing copy, container, RTTI and EH support evidence remains compiler or
support provenance rather than additional authored functions. Current source
acceptance belongs to the individual entries in `config/matches.csv`.
