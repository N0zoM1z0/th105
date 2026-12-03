# BGM stream transition source, 2026-11-03

The existing `BgmStreamView::transition` source in `BgmServiceRuntime.cpp` represents the native `0x402B70` stream-gain policy. The native body is 153 bytes, SHA-256 `03472874fd8ef64fe1983667784150b3d4f33f18d192cfcfc63983a1dca6b148`, and has 50 decoded instructions with both `RET 12` exits. Two independently exact BGM service members call it at `0x403974` and `0x4039C3`.

A nonpositive duration updates current gain and the DirectSound volume immediately; a positive duration records the start time, starting and target gains, duration and low flag byte. The existing threshold deliberately sends unordered float values to the gain provider, consistent with the native x87 test. Source names and the original nominal parameter types are reconstruction labels.

The used gain input is declared with 8-byte alignment. In the immediate
branch VC8 folds it back into the incoming level, keeps the native frame
and generates the same x87 store/multiply/round sequence. The private
EAX/EDI calling convention and both returns match. In the current link,
leaving that input unaligned gives 144 bytes; scoped floating-point controls
are unnecessary once the input alignment is present.

```bash
scripts/repo-python scripts/build.py --unit gpt-web-bgm-service-runtime --json
scripts/repo-python scripts/compare-linked-unit.py gpt-web-bgm-service-runtime --address 0x00402B70 --address 0x00403940 --address 0x00403990 --json
```

Transition is exact 153/153 through its actual fade caller, with the gain
call and both data references replayed. Fade 70/70 and set-level 69/69 still
match. Evidence is under `build/bgm-transition-align-work/`.
