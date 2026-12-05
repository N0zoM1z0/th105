# Network client frame pacing

`CNetworkClient::advance_frame` (`0x0044EAD0`) now matches all **573 bytes**.
The last two differences were in the periodic sample at `0x0044EC99`: the
target loads the behind count from `+0x88`, then adds the ahead count at
`+0x84`. With both fields on the full client receiver, VC8 reverses those
operands even if the sum is reversed in source. Naming the input loads and
using `+=` on an accumulator are also byte-neutral. An ordinary inline
`FrameCounters::sample()` on the typed 12-byte subobject restores the load
order and publishes the sum at `+0x8C`; a free helper on the two values did not.
The three field locations and surrounding client layout are checked in source.

```sh
scripts/repo-python scripts/build.py --unit exact-first-network-client-pacing --compare --json
```

The full comparison replays 12 call relocations and three references to the
shared tick counter. The four existing entries in
`gpt-web-network-client-primary-protocol` also replay exact, including the
79-byte queue advance at `0x0044EA80` used for both input endpoints. See
`build/network-client-pacing-work/sol-turn6-exact-first-network-client-pacing.json`
and `sol-turn6-pacing-counter-layout.txt` in the same directory.

The primary RTTI vtable owns this function at slot `+0x24`. It preserves the
two separately locked peer reads, signed delay/pacing comparisons, unsigned
peer count, and tick publication order. Server maintenance uses the same
endpoint receivers; see [input-delay ownership](NETWORK_INPUT_DELAY_OWNER_2026_11_09.md).
