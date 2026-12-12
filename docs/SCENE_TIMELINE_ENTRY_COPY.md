# Scene timeline entry construction

`RenderTimelineEntry`'s six color bytes are individual fields. The native
copy constructor at `0x00453EA0` loads and stores each byte separately.
Declaring a six-byte array collapsed those assignments into a block copy,
producing 233 bytes instead of 263. Naming the fields, with the red, green
and blue channels at `0x56`, `0x58` and `0x5A`, restores VC8's implicit
copy. The other three fields keep their offset names until their uses
establish a meaning.

The exact scene timeline loader calls the checked list append at `0x0045421C`.
The append at `0x004540B0` calls `_Buynode` (`0x00454010`, 148 bytes), which
allocates the 0x84-byte node and constructs its two links and entry. SDK
placement construction at `0x00453FB0` calls the 263-byte copy constructor.
Its two members are `deque<unsigned>` and `deque<CSpriteEx>`. Their full
253-byte copies, previously identified by generic SDK body shape, now have
typed witnesses at `0x004539C0` and `0x00453AC0` from the actual entry copy.

The copy constructors call two matching 88-byte range forwarders. These
reach the 1,818-byte unsigned `_Insert` at `0x00451E30` and the 1,819-byte
sprite `_Insert` at `0x00452550`. Both bodies match all 110 named REL32
fields and their two catches each. The sprite body includes its internal
six-byte alignment LEA; its mutable and const source copy instantiations
both reach the native `0x00451060`.

The complete proof covers ten bodies (4,863 bytes), three COFF trap bytes,
and 846 EH bytes. The loader's full 1,676-byte switch-inclusive payload,
the separate entry ctor/dtor and render, the list renderer, and the scene
cluster lifetime remain exact.

```sh
scripts/repo-python scripts/build.py --unit exact-first-scene-timeline-loader --compare --json
scripts/repo-python scripts/verify-scene-timeline-loader-payload.py --entry-construction
```

Evidence: `build/timeline-copy-proof/entry-ranges.json` and the six focused
build reports in the same directory. The compiler-generated bodies
are excluded from authored progress.
