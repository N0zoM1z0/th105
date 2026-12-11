# Package-map erase in the archive store

## The single-iterator erase matches in the existing archive link

`std::map<unsigned int, PackageFileIndexNode>::erase(iterator)` at
`0x0041CE40` matches all **786 bytes** in `gpt-web-package-archive-store`.
The exact archive destructor calls `_Tidy`, which calls range erase; the
range erase's per-node path calls the single-iterator overload at
`0x0041CCE6`. The linked image preserves that call chain without exporting
or explicitly instantiating the helper. The single-iterator entry takes the
map, result buffer and two-word iterator on the stack and returns with
`RET 16`.

The replay covers 15 relative and five absolute fields; the 27-byte GS
handler, eight-byte unwind action, 36-byte `FuncInfo` and eight-byte unwind
map also match. The throw uses the full `out_of_range` literal, RTTI and
three catchable type records. Both rotations, `_Max`, checked iterator
increment and the package-node destructor replay exact in the same image.
The range erase remains 270 versus 199 bytes; matching the single-iterator
callee does not fix that wrapper or the insertion path.

```sh
scripts/repo-python scripts/build.py --unit gpt-web-package-archive-store --compare --json
scripts/repo-python scripts/check-package-map-erase.py
```

`vc8-package-map-erase-iterator-106a` records this SDK body as excluded; it
does not change authored exact progress.

## Recursive subtree cleanup

The complete 94-byte `0x0041C630` subtree cleanup is canonical exact from original VC8
std::map<unsigned, PackageFileIndexNode>, instantiated by the existing actual
package-store/node/critical lifetime source. The public compiler-only unit is
vc8-package-store-library-origin; source stays PackageArchiveStoreLinked.cpp.
No synthetic gameplay caller or replacement library body is introduced.

Native/canonical SHA256:
30a284075b906c8b5c84455218fb233853c58ba9f55700d6fa3682ce1204a987.
All 94 bytes, including recursive control flow and the final return, participate.
Five source REL32 fields resolve to the same recursive member, original free,
PackageFileIndexNode's actual destructor and scalar delete. The freshly emitted
node destructor also remains canonical 43 bytes. This preserves the real filename
and chained-node ownership, rather than treating the 20-byte value as a trivial
raw payload. No EH or global lifecycle inference is made from this leaf.

The unchanged 0.70/24/no-alignment-tail source-origin gate independently finds
exactly one full-inventory occurrence. Seventy-four nonrelocation bytes agree;
the remaining 20 bytes are genuine COFF relocation fields. Discovery first used
an original-template exercise, then the actual existing package lifetime source
independently reproduced the same helper. Only the latter is selected as the
reproducible public witness.

Rule vc8-generated-package-map-erase-106a moves only 41C630 from review to excluded.
Anchor: config/vc8-generated-package-map-erase-origin-anchors.toml.
No matches.csv row or authored-byte credit: exact 1582/449309 stays; source 1782,
authored 1802 and mapped 1809 stay. Excluded 1791/review434; units 765.

Default CI 235 and whitespace pass. The unrelated larger map/PatRecord member
controls remain nonmatching and get no inferred classification from this result.
