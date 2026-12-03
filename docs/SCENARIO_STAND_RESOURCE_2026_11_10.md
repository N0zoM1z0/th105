# Scenario stand commands use the character resource name

The Stand command in `CScenarioData::update` now builds its resource path from
`it->second.text_098`, not `it->first`. A map key can name a story role rather
than a character directory. The previous source would request
`data/character/win/stand/...` for a winner record whose resource name is
`reimu`; the native code selects `reimu`.

## Original evidence

The pinned Japanese 1.06a interpreter dispatches command 3 to `0x459077`.
It finds the record using the command's first string, but its nonempty stand
branch passes **node + 0xC0** to the string concatenation at `0x45911A`.
The checked map node's pair starts at +0x0C and its mapped value at +0x28;
+0xC0 is therefore `ScenarioTextEntryDC::text_098`, not the key at +0x0C.
The later active-name publication at `0x459299` deliberately uses the key.
That publication, the empty-stand branch, texture dimensions/pivot, facing,
visibility and color updates are unchanged.

This distinction is used by ordinary battle transitions. The complete
`CBattleManager::run_transition_phase_5 @ 0x4724E0` freshly replays **991/991**.
Its calls at `0x47264D` and `0x4726EC` install keys `win` and `lose`, while the
other string argument comes from the corresponding character-name lookup.
The native installer at `0x456F05..0x456F1C` copies that second string into the
entry's +0x98 member. Thus the key/resource distinction is not an invented
malformed-state example.

## Current source and comparison

The source retains this resource-name selection in command 3. The phase-five
caller remains accepted at 991 bytes, while the interpreter remains unselected.
Its former unresolved-constructor reports and removed before/after trial files
are superseded by the [current complete comparisons](SCENARIO_COMMAND_UPDATE_2026_10_25.md).
The target field selection above is the durable evidence for the correction.
