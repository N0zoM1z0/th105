#!/usr/bin/env python3
"""Drop the offset suffix from data members whose stem already says what they are.

usage: scripts/repo-python scripts/semantic/drop_offset_suffix.py [--apply] [--path PREFIX] [--exclude FILE...]

A member such as `opcode_00`, `request_data_078` or `connection_worker_13c`
becomes `opcode`, `request_data`, `connection_worker`. A name is renamed only
when
- its stem is not a generic storage word (field, value, word, unknown, ...),
  has at least three characters and is not a keyword or a Windows macro;
- no class that declares it also declares the stem or another `stem_<hex>`;
- in every file that uses it, the stem does not already occur unqualified
  (a local, parameter or global of that name could capture the member).
With --path, only names declared under that source prefix are considered.
--no-capture-check replaces the unqualified-stem test with a narrower one: the
stem must not be declared (as a local, parameter or member) in a file that
uses the name. Use it only with a whole-game comparison.
--exclude names files of class names whose members get canonical per-offset
names instead (rename_members.py); a name any of them declares is left.
The renamed declarations keep their offset in the class layout; check the
result with check_same_code.sh.
"""
from __future__ import annotations

import collections
import importlib.util
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
spec = importlib.util.spec_from_file_location('rename_members', ROOT / 'scripts/semantic/rename_members.py')
rm = importlib.util.module_from_spec(spec)
spec.loader.exec_module(rm)

GENERIC = set('field unk unknown value object point vector timer word byte dword flag flags pointer local scalar handle '
              'resource counter bits state data float int matrix callback node list array unread unused unwritten '
              'reserved pad gap opaque base prefix storage bytes sbyte uint ushort short char double qword raw tail '
              'slot entry item buffer param arg tmp temp misc extra aux var unreviewed head body offset size count '
              'index id mode type kind result status'.split())
RESERVED = set('auto break case char const continue default delete do double else enum extern float for goto if '
               'inline int long register return short signed sizeof static struct switch typedef union unsigned void '
               'volatile while class private protected public this new operator template typename virtual friend '
               'bool true false try catch throw near far small min max interface pascal cdecl'.split())
NAME = re.compile(r'^([a-z][a-z0-9_]*?)_(?:0x)?([0-9a-f]{2,4})$')


def main() -> int:
    prefix = None
    if '--path' in sys.argv:
        prefix = sys.argv[sys.argv.index('--path') + 1]
    excluded_classes = set()
    if '--exclude' in sys.argv:
        for listing in sys.argv[sys.argv.index('--exclude') + 1:]:
            if listing.startswith('--'):
                break
            excluded_classes |= set(Path(listing).read_text().split())
    texts = {p: p.read_text(errors='replace') for p in rm.SOURCES}
    members = collections.defaultdict(set)        # class -> member names
    declared = collections.defaultdict(set)       # member -> classes
    declared_paths = collections.defaultdict(set)
    for path, text in texts.items():
        for cls, items in rm.class_members(rm.strip_comments(text)):
            for name, _ in items:
                members[cls].add(name)
                declared[name].add(cls)
                declared_paths[name].add(path)
        stripped = rm.strip_comments(text)
        for match in rm.CLASS.finditer(stripped):
            depth, i = 1, match.end()
            while depth and i < len(stripped):
                depth += stripped[i] == '{'
                depth -= stripped[i] == '}'
                i += 1
            for method in re.findall(r'\b(\w+)\s*\(', stripped[match.end():i - 1]):
                members[match.group(1)].add(method)
    stems_of = collections.defaultdict(lambda: collections.Counter())
    for cls, names in members.items():
        for name in names:
            m = NAME.match(name)
            if m:
                stems_of[cls][m.group(1)] += 1
    candidates = {}
    for name, classes in declared.items():
        m = NAME.match(name)
        if not m or not re.search(r'\d', m.group(2)) and len(m.group(2)) < 2:
            continue
        stem = m.group(1)
        last = stem.split('_')[-1]
        if re.fullmatch(r'(pad|padding|reserved|spare|unknown|unused|filler)\d*', stem):
            continue
        if stem in GENERIC or last in GENERIC and stem.count('_') == 0 or len(stem) < 3 or stem in RESERVED:
            continue
        if prefix and not any(str(p.relative_to(ROOT)).startswith(prefix) for p in declared_paths[name]):
            continue
        if any(stem in members[c] or stems_of[c][stem] > 1 for c in classes):
            continue
        if classes & excluded_classes:
            continue
        candidates[name] = stem
    # several old names may want the same stem in different classes; that is fine
    word = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(candidates, key=len, reverse=True))))
    uses = collections.defaultdict(set)
    for path, text in texts.items():
        for m in word.finditer(text):
            uses[m.group(1)].add(path)
    unqualified = {}
    rejected = collections.Counter()
    accepted = {}
    for name, stem in candidates.items():
        pattern = unqualified.setdefault(stem, re.compile(r'(?<![.>\w])%s\b' % re.escape(stem)))
        declaration = re.compile(r'(?:\b(?:int|unsigned|signed|char|short|float|double|long|bool|void|const|auto|'
                                 r'[A-Za-z_][\w:<>]*)\s*[*&]*\s*)(?<![.>])\b%s\s*(?:=|;|,|\)|\[)' % re.escape(stem))
        if '--no-capture-check' in sys.argv:
            if any(declaration.search(texts[p]) for p in uses[name]):
                rejected['stem declared in a file that uses it'] += 1
                continue
        elif any(pattern.search(texts[p]) for p in uses[name]):
            rejected['stem already used unqualified'] += 1
            continue
        accepted[name] = stem
    # two old names of one class must not collapse onto one stem
    for cls, names in members.items():
        stems = collections.Counter(accepted[n] for n in names if n in accepted)
        for n in names:
            if n in accepted and stems[accepted[n]] > 1:
                del accepted[n]
                rejected['collision inside a class'] += 1
    print(f'{len(candidates)} candidates, {len(accepted)} accepted, rejected: {dict(rejected)}')
    if '--dump-rejected' in sys.argv:
        Path(sys.argv[sys.argv.index('--dump-rejected') + 1]).write_text(
            ''.join(f'{n} {s}\n' for n, s in sorted(candidates.items()) if n not in accepted))
    if '--apply' not in sys.argv:
        import random
        random.seed(1)
        for name in sorted(random.sample(sorted(accepted), min(60, len(accepted)))):
            print(f'  {name} -> {accepted[name]}')
        return 0
    word = re.compile(r'\b(%s)\b' % '|'.join(map(re.escape, sorted(accepted, key=len, reverse=True))))
    string = re.compile(r'"(?:\\.|[^"\\\n])*"')
    changed = 0
    for path, text in texts.items():
        if not word.search(text):
            continue
        out = []
        for line in text.split('\n'):
            if line.lstrip().startswith('#include'):
                out.append(line)
                continue
            pieces, last = [], 0
            for m in string.finditer(line):
                pieces.append(word.sub(lambda w: accepted[w.group(1)], line[last:m.start()]))
                pieces.append(m.group(0))
                last = m.end()
            pieces.append(word.sub(lambda w: accepted[w.group(1)], line[last:]))
            out.append(''.join(pieces))
        new = '\n'.join(out)
        if new != text:
            path.write_text(new)
            changed += 1
    print(f'{changed} files changed')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
