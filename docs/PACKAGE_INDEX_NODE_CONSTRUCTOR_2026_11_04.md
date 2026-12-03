# Package index node constructor

`PackageFileIndexNode::PackageFileIndexNode @ 0x0041B7F0` matches all
84 bytes. It allocates and copies the path, stores archive index, length
and offset, and clears the collision-chain pointer. Both real registration
calls at `0x0041BD8D` and `0x0041BF42` witness the private ESI receiver and
four stack arguments (`RET 16`). The strict comparison replays array new
and `strcpy_s` and includes the three-byte alignment LEA at `0x0041B7FD`.

The constructor's source did not change. The linked registration input
uses the real CRC provider and an aligned hash local that participates in
the map lookup and insertion. Without that alignment the private constructor
still receives `this` in ESI, but takes the path in EBX and returns with
`RET 12`. With the aligned hash and a size-oriented registration build,
VC8 retains both real calls and passes the path on the stack. Separating the
constructor input alone did not change the EBX convention. The ordinary
COFF comparison had used the public ECX receiver and emitted 85 bytes.

The registration policy and three temporary owners are described in
[the registration note](PACKAGE_INDEX_UPDATE_2026_10_19.md). Its linked
body is still nonexact; only the constructor and the previously accepted
43-byte node destructor pass their respective comparisons.

```bash
scripts/repo-python scripts/build.py --unit gpt-web-package-index-node-constructor --json
scripts/repo-python scripts/compare-linked-unit.py gpt-web-package-index-node-constructor --address 0x0041B7F0 --json
scripts/repo-python scripts/build.py --unit gpt-web-package-file-index-runtime --compare --json
```

Reports: `build/package-node-work/formal.json` and
`build/package-node-work/formal-destructor.json`.
