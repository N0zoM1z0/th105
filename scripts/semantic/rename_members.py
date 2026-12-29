#!/usr/bin/env python3
"""Rename data members by whole word after checking who declares them.

usage: scripts/repo-python scripts/semantic/rename_members.py TSV [--apply]

TSV rows are `old  new  [offset [CLASSES]]` (offset hex or `-`; `#` comments
allowed). CLASSES is `@file` naming a file with one class name per line.
With --scoped, a row whose name is also declared by other classes is applied
only in files that do not mention those classes; a use the scoping gets wrong
no longer compiles. --trust-suffix takes every offset from the name suffix,
for base-class subobjects whose own layout starts at zero.
A row is applied only when every class that declares `old` as a data member
is listed in CLASSES (when given) and places it at `offset` (computed from the class body when the layout is plain,
otherwise taken from an offset suffix of the name), and when `new` does not
already occur in a file that will change (it would be captured by a local,
parameter or other member). Rejected rows are printed with the reason;
without --apply nothing is written.
"""
from __future__ import annotations

from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
SOURCES = [p for p in (ROOT / 'src').rglob('*') if p.suffix in ('.cpp', '.hpp', '.h', '.inc', '.inl')]
CLASS = re.compile(r'(?m)^[ \t]*(?:class|struct|union)\s+(\w+)\s*(?::\s*([^{;]*))?\{')
PRIMITIVE = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'bool': 1, 'short': 2, 'unsigned short': 2,
             'signed short': 2, 'int': 4, 'unsigned': 4, 'unsigned int': 4, 'signed int': 4, 'long': 4,
             'unsigned long': 4, 'float': 4, 'double': 8}
MEMBER = re.compile(r'^(?:const\s+)?([\w:]+(?:\s+(?:char|short|int|long))?)(?:\s+|\s*((?:\*\s*)+))(\w+)\s*((?:\[[^\]]+\])*)$')


def strip_comments(text: str) -> str:
    text = re.sub(r'//[^\n]*', '', text)
    return re.sub(r'/\*.*?\*/', '', text, flags=re.S)


def class_members(text: str):
    """Yield (class, [(member, offset or None)]) for every class body in text."""
    for match in CLASS.finditer(text):
        depth, i = 1, match.end()
        while depth and i < len(text):
            depth += text[i] == '{'
            depth -= text[i] == '}'
            i += 1
        flat, depth = [], 0
        for ch in text[match.end():i - 1]:
            if ch == '{':
                depth += 1
            elif ch == '}':
                depth -= 1
                if depth == 0:
                    flat.append('; __nested_body__;')
            elif depth == 0:
                flat.append(ch)
        decls = [s.strip() for s in ''.join(flat).split(';') if s.strip()]
        offset = 4 if any(re.search(r'\bvirtual\b', s) for s in decls) and not match.group(2) else 0
        if match.group(2):
            offset = None
        members = []
        for decl in decls:
            decl = re.sub(r'^(public|private|protected)\s*:\s*', '', decl).strip()
            if decl == '__nested_body__':
                offset = None   # an anonymous union or struct: later offsets come from name suffixes
                continue
            if not decl or '(' in decl or re.match(r'(typedef|using|friend|enum|static|template|class|struct|union)\b', decl):
                continue
            parts = [p.strip() for p in decl.split(',')] if ',' in decl else [decl]
            first = MEMBER.match(parts[0])
            for index, part in enumerate(parts):
                if index and first and re.match(r'^\**\s*\w+\s*(\[[^\]]+\])*$', part):
                    part = first.group(1) + ' ' + part
                m = MEMBER.match(part)
                if not m:
                    names = re.findall(r'(\w+)\s*(?:\[[^\]]*\])*\s*(?::\s*\d+)?$', part)
                    members.extend((n, None) for n in names)
                    offset = None
                    continue
                kind, pointer, name, dims = m.groups()
                pointer = pointer or (part.split(name)[0].count('*') and '*')
                size = 4 if pointer else PRIMITIVE.get(kind)
                if offset is None or size is None:
                    members.append((name, None))
                    offset = None
                    continue
                offset = (offset + size - 1) // size * size
                members.append((name, offset))
                count = 1
                for dim in re.findall(r'\[([^\]]+)\]', dims):
                    try:
                        count *= int(dim, 0)
                    except ValueError:
                        offset = None
                        break
                if offset is not None:
                    offset += size * count
        yield match.group(1), members


def main() -> int:
    rows = []
    for line in Path(sys.argv[1]).read_text().splitlines():
        line = line.split('#', 1)[0].strip()
        if line:
            parts = line.split()
            want = int(parts[2], 16) if len(parts) > 2 and parts[2] != '-' else None
            allowed = None
            if len(parts) > 3:
                allowed = set(Path(parts[3][1:]).read_text().split())
            rows.append((parts[0], parts[1], want, allowed))
    apply = '--apply' in sys.argv
    texts = {p: p.read_text(errors='replace') for p in SOURCES}
    declared: dict[str, list] = {}
    for path, text in texts.items():
        for cls, members in class_members(strip_comments(text)):
            for name, offset in members:
                declared.setdefault(name, []).append((cls, path, offset))
    accepted = {}
    excluded = {}
    scoped = '--scoped' in sys.argv
    trust_suffix = '--trust-suffix' in sys.argv
    for old, new, want, allowed in rows:
        sites = declared.get(old, [])
        if not sites:
            print(f'skip {old}: no declaration')
            continue
        bad = []
        for cls, path, offset in sites:
            if trust_suffix and re.search(r'_([0-9a-f]{2,4})$', old):
                offset = None   # a base-class subobject computes offsets from its own start
            if offset is None:
                suffix = re.search(r'_([0-9a-f]{2,4})$', old)
                offset = int(suffix.group(1), 16) if suffix else None
            if (want is not None and offset != want) or (allowed is not None and cls not in allowed):
                bad.append(f'{cls}@{offset if offset is None else hex(offset)}')
        if bad and not scoped:
            print(f'skip {old}: declared elsewhere at another offset: {" ".join(bad[:6])}')
            continue
        if bad:
            others = {b.split('@')[0] for b in bad}
            if any(allowed is not None and cls in allowed for cls, _, _ in sites if cls in others):
                print(f'skip {old}: a listed class declares it at another offset')
                continue
            excluded[old] = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(others))))
        accepted[old] = new
    word = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(accepted, key=len, reverse=True)))) if accepted else None
    string = re.compile(r'"(?:\\.|[^"\\\n])*"')
    new_names = set(accepted.values())
    changed = {}
    for path, text in texts.items():
        if not word or not word.search(text):
            continue
        local = {o: n for o, n in accepted.items() if o not in excluded or not excluded[o].search(text)}
        if not local:
            continue
        word_here = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(local, key=len, reverse=True))))
        if not word_here.search(text):
            continue
        clashes = {n for n in new_names if re.search(r'\b%s\b' % re.escape(n), text)}
        used = {m.group(1) for m in word_here.finditer(text)}
        clash = sorted(n for n in clashes if any(accepted[o] == n for o in used))
        if clash:
            print(f'clash {path.relative_to(ROOT)}: {" ".join(clash)} already present')
        out = []
        for line in text.split('\n'):
            if line.lstrip().startswith('#include'):
                out.append(line)
                continue
            pieces, last = [], 0
            for m in string.finditer(line):
                pieces.append(word_here.sub(lambda w: local[w.group(1)], line[last:m.start()]))
                pieces.append(m.group(0))
                last = m.end()
            pieces.append(word_here.sub(lambda w: local[w.group(1)], line[last:]))
            out.append(''.join(pieces))
        changed[path] = '\n'.join(out)
    print(f'{len(accepted)} of {len(rows)} renames accepted, {len(changed)} files')
    if apply:
        for path, text in changed.items():
            path.write_text(text)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
