# Battle information-record update

`PlayerInfoPanel::update_runtime @ 0x0046FF30` matches all
2,005 bytes in `exact-first-battle-info-record-update`. Using one real
fighter pointer for both the state check and the deque access restores
the target's head-first load in the final bounds check. Re-reading
`fighter_18` inside the branch gave the correct code everywhere else but
swapped the two member displacements at `0x00470409` and `0x0047040F`.

The strict replay includes the three calls to the checked-iterator failure
handler: begin construction at `0x004703E3`, zero-offset validation at
`0x00470400`, and dereference at `0x00470417`. The two real normal and story
InfoManager callers and their same-unit peers also remain exact. Their
native ownership evidence is in
[BATTLE_INFO_RUNTIME_ORIGIN_2026_11_03.md](BATTLE_INFO_RUNTIME_ORIGIN_2026_11_03.md).

```bash
scripts/repo-python scripts/build.py --unit exact-first-battle-info-record-update --compare --json
scripts/repo-python scripts/build.py --unit cross-v106a-info-manager-runtime-core --compare --json
```

See `build/info-update-work/formal-order-exact.json` and
`build/info-update-work/formal-order-callers.json`.

## Source decisions

- `(sequence->begin() + 0)->field_02` retains all three checks from the real
  checked `std::deque<FighterSequenceSlot>`. `front()` and `*begin()` do not
  express the offset check. A plain COFF build may outline the dereference
  or subscript instead. Swapping the addition syntax, naming the iterator,
  using `std::advance`, or taking a slot reference did not change the final
  bound order in the linked body.
- The target adds the signed hand count to the queued-card count at
  `+0x534`. A saved integer `cost_cutoff` preserves the single word read
  at hand entry `+2` and the later signed comparisons. The HUD uses that
  cutoff for slot markers and separately checks the held count for glows.
- The direction expression `condition ? 1 : -1` gives the target SETE/LEA
  sequence and a one-byte home. Narrow arithmetic used ADD AL/SUB AL. The
  lower gauge's value-selection expression preserves the division registers
  and final store; a mutable provisional gauge value produces an extra store.
- The HUD uses the real `InfoEffectManager` and passes a 16-bit effect ID.
  The InfoEffectObject vtable at `0x006C37EC` has `+8 = 0x00435200`, the exact
  `AnimationObject::set_action(short)`. That method reads only the low
  argument word. Using the short declaration removes the extra MOVZX from
  the HUD caller without changing the call's stack extent. The earlier shared
  declaration change replayed all four 115-byte spawn providers and the
  affected consumers (`build/info-update-work/affected-results.json`).
