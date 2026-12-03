# Complete ScenarioData construction, JP1.06a

`CScenarioData::CScenarioData @0x00459C90` is canonically exact at 1,527/1,527
bytes in `exact-first-scenario-data-lifetime`, accepted in commit `2c79a287`.
The former 1,528-byte candidate is superseded. Native SHA-256:
`959d1263fab6f0a63a75cd27bb45748ab8f43dae63d0fef659686f2a0417192f`.

## Independent ownership and complete body

Exact manager/phase constructors call the entry at 00438D01, 0043926D.
All 1527 bytes end at 45A286 RET 0, with no omitted cold path. COL 6D9474 names
CScenarioData at vtable 6C2990 and its Environment base at+4. COL 6D9428 names
the SystemEffectManager specialization at 6C288C, with TObjectManagerBase at 0.
The target constructs that manager at+4, font+68, config+1FC, map+32C, three
lists+338/+344/+350, script+35C, result+390 and strings+4B8/+4D4/+4F0.
Unused scalar members are not given invented initialization.

An empty Environment base view naturally reproduces MSVC's+4 base descriptor
while leaving the actual manager member at+4. The same canonical Environment
type descriptor 6E6430 also appears in the Character family at+130; this is
stronger layout evidence than the older partial Environment field grouping.
The source uses the shared Environment tag. Its reconciliation preserves the
physical offsets of both lifecycle bodies.

## Command registry and font

The complete registration sequence preserves each target name, numeric ID and
independently exact CScript factory specialization. In order:
- (default): 1, TCommand1<std::string>.
- Label: 0, TCommand1<std::string>.
- Character: 2, CComCharacter.
- Face: 3, TCommand2<std::string, std::string>.
- Action: 4, TCommand2<std::string, int>.
- Object: 5, TCommand4<std::string, int, float, float>.
- Stage: 6, TCommand2<int, int>.
- Bgm: 9, TCommand1<std::string>.
- PlayBgm: 9, TCommand1<std::string>.
- StopBgm: 10, CCommand0.
- FadeBgm: 11, TCommand2<int, int>.
- CrossFadeBgm: 13, TCommand3<std::string, int, bool>.
- PlaySE: 12, TCommand2<std::string, int>.
- Background: 7, TCommand1<std::string>.
- CG: 8, TCommand3<std::string, int, int>.
- Sleep: 14, TCommand1<int>.
- Next: 15, TCommand1<int>.
- Font: 16, TCommand4<std::string, int, int, int>.
- Color: 17, TCommand1<std::string>.
- Window: 18, TCommand4<unsigned char, unsigned char, unsigned char, unsigned char>.
- Hide: 19, TCommand1<int>.
- Result: 20, CCommand0.
- StaffRoll: 21, CCommand0.
- End: 22, CCommand0.

Both Bgm and PlayBgm deliberately use ID 9. The embedded font config then gets
the target Shift-JIS face, height 24, alternating255/0 color components,
origin 0/8, spacing 0/8 and outline 1 before the real font configure call.

## What made it exact

The final source uses the real inline `TextFontConfig128` setters. Their
observed stores preserve the config lifetime across the 24 registrations and
recover the native receiver/config allocation. This resolves the extra
vptr-store displacement byte from the previous 1,528-byte candidate.
The constructor and 411-byte destructor remain accepted independently.

```bash
scripts/repo-python scripts/build.py --unit exact-first-scenario-data-lifetime --compare --json
```

The shared `Environment` empty base and member offsets remain as described in
[ENVIRONMENT_EMPTY_BASE_2026_10_29.md](ENVIRONMENT_EMPTY_BASE_2026_10_29.md).
