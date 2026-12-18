# Scenario interpreter uses the real script member

The interpreter implements `CScenarioData::update` and calls
`CScript::next_command` directly on `script_35c`, using the same symbol as
`src/battle/scenario/ScriptNextCommand.cpp`.

The old unresolved-string-constructor result has been superseded. Current
ordinary COFF and closed-source LTCG comparisons resolve every root relocation
and report a byte mismatch. See the
[current interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md) for the
comparison and remaining byte differences.
