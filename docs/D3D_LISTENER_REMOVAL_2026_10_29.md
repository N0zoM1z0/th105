# D3D reset-listener removal at `0x00414D50`

The whole removal body is **140/140 bytes exact** when both native shutdown
callers see the same unexported `remove_reset_listener(DeviceResetListener *)`
entry in LTCG. `BattleBaseEffect::shutdown` passes its effect at `0x00418044`;
`ApplicationState::shutdown` passes the render-mode manager at `0x00408065`.
Both calls push one pointer and the callee returns with `RET 4`. The two
previous caller-specific declaration names hid this shared entry.

The private link loads the listener into EBX before `EnterCriticalSection`.
It scans the actual `std::list` at `0x0070384C`, erases a match and always
leaves the critical section at `0x007036A4`. The source keeps ordinary
`std::find` and `erase`; it does not qualify the pointer as volatile. The
full comparison includes the internal NOP and ends at `RET 4`, before the
following INT3 bytes. The genuine `AngleLookup.cpp` CIL input preserves the
shared SDK erase's stacked receiver.

```sh
scripts/repo-python scripts/build.py --unit exact-first-d3d-listener-removal-linked --compare --json
scripts/repo-python scripts/build.py --unit cross-v106a-application-shutdown --compare --json
```

The first command compares the exact 33-byte BattleBaseEffect caller and
uses that same-image caller for the private removal witness. The same
image also matches the entire 245-byte application caller, including its
indirect `CoUninitialize` tail, and the 96-byte checked erase at `0x00414DE0`.
The previously exact effect lifetime, effect initialization and render-mode
initialization comparisons also pass. Local evidence: `build/goal-21/listener/selected-shared-callers.formal.json`
and `selected-secondary.json` in the same directory.

Exporting the otherwise identical removal leaves 37 differences, even
with both callers present. The older volatile snapshot brought the load
forward but chose EDI and split one shared iterator stack slot into two;
altering the erase-result assignment did not restore the overlap. These
controls are in `build/goal-21/listener/{shared-callers,volatile-argument-first-stack,erase-result}.log`.
