# Package index node constructor

`PackageFileIndexNode::PackageFileIndexNode @ 0x0041B7F0` matches all
84 bytes. It allocates and copies the path, stores archive index, length
and offset, and clears the collision-chain pointer. Both real registration
calls at `0x0041BD8D` and `0x0041BF42` witness the private ESI receiver and
four stack arguments (`RET 16`). The strict comparison replays array new
and `strcpy_s` and includes the three-byte alignment LEA at `0x0041B7FD`.

Pass the borrowed filename as a four-byte value containing the path pointer.
VC8 no longer promotes the path to EBX; it leaves all four arguments on the
stack and still selects ESI for the receiver. The hash local no longer needs
explicit alignment to reproduce this constructor. Both the isolated
constructor unit and the real archive-store link match all 84 bytes, with
both registration calls present. The node's layout and owning copy are
unchanged.

The registration policy and three temporary owners are described in
[the registration note](PACKAGE_INDEX_UPDATE_2026_10_19.md). Its linked
body is still nonexact; only the constructor and the previously accepted
43-byte node destructor pass their respective comparisons.

```bash
scripts/repo-python scripts/build.py --unit gpt-web-package-index-node-constructor --json
scripts/repo-python scripts/compare-linked-unit.py gpt-web-package-index-node-constructor --address 0x0041B7F0 --json
scripts/repo-python scripts/build.py --unit gpt-web-package-file-index-runtime --compare --json
```

Reports: `build/package-node-work/path-selected-{ctors,archive-ctor,node-dtor}-14.json`.
