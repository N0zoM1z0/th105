#!/usr/bin/env python3
"""Remove source noise while the compiled object stays identical.

Each pass proposes textual rewrites in a .cpp file: dropping a static_cast,
folding `x = x + y` into `x += y`, or dropping redundant parentheses. The file
is compiled with its match unit's profile and every code, data and relocation
is compared with the unchanged file's object. Rewrites that change a function
are bisected within that function; the rest are kept. A source with no probe
unit is compiled with the default profile; confirm it with a relink.

usage: scripts/repo-python scripts/semantic/simplify_exact.py
           --pass {cast,compound,paren} [--jobs N] [--dry-run] FILE...
"""
from __future__ import annotations

import argparse
import concurrent.futures
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
import tomllib

ROOT = Path(__file__).resolve().parents[2]

TOKEN = re.compile(
    r"""(?P<comment>//[^\n]*|/\*.*?\*/)
      | (?P<pp>^[ \t]*\#(?:[^\n]*\\\n)*)
      | (?P<string>L?"(?:\\.|[^"\\\n])*"|L?'(?:\\.|[^'\\\n])*')
      | (?P<number>\.?\d(?:[eE][+-]|[\w.])*)
      | (?P<word>[A-Za-z_]\w*)
      | (?P<punct><<=|>>=|->\*|\.\.\.|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||\+=|-=|\*=|/=|%=|&=|\|=|\^=|[^\s\\])
    """,
    re.M | re.S | re.X,
)


class Token:
    __slots__ = ('kind', 'text', 'start', 'end')

    def __init__(self, kind, text, start, end):
        self.kind, self.text, self.start, self.end = kind, text, start, end


def tokenize(text: str) -> list[Token]:
    out = []
    for match in TOKEN.finditer(text):
        kind = match.lastgroup
        if kind == 'comment':
            continue
        if kind == 'pp':
            # Macro bodies are real code: tokenize them too.
            head = re.match(r'[ \t]*#[ \t]*define[ \t]+\w+(\([^)\n]*\))?', match.group())
            if head:
                base = match.start() + head.end()
                for inner in TOKEN.finditer(text[base:match.end()]):
                    if inner.lastgroup != 'comment':
                        out.append(Token(inner.lastgroup, inner.group(), base + inner.start(), base + inner.end()))
            out.append(Token('ppend', '\n', match.end(), match.end()))
            continue
        out.append(Token(kind, match.group(), match.start(), match.end()))
    return out


def matching(tokens: list[Token]) -> dict[int, int]:
    pairs, stack = {}, []
    opens = {')': '(', ']': '[', '}': '{'}
    for index, token in enumerate(tokens):
        if token.text in '([{' and token.kind == 'punct':
            stack.append(index)
        elif token.text in opens and token.kind == 'punct':
            while stack and tokens[stack[-1]].text != opens[token.text]:
                stack.pop()
            if stack:
                opening = stack.pop()
                pairs[opening], pairs[index] = index, opening
    return pairs


class Edit:
    """One candidate: replace text[start:end]; `render` may include nested edits."""
    __slots__ = ('start', 'end', 'render', 'group')

    def __init__(self, start, end, render):
        self.start, self.end, self.render, self.group = start, end, render, None


BEFORE_BARE = {'(', ',', '=', 'return', '{', '[', ';', '+=', '-=', '*=', '/='}
AFTER_BARE = {')', ',', ';', '}', ']'}


def is_primary(tokens, pairs, first, last) -> bool:
    """A name, member chain, call, literal or parenthesized expression."""
    index = first
    while index <= last:
        token = tokens[index]
        if token.text in ('(', '['):
            index = pairs.get(index, last) + 1
            continue
        if token.kind in ('word', 'number', 'string') or token.text in ('.', '->', '::'):
            index += 1
            continue
        return False
    return True


def cast_edits(text, tokens, pairs):
    edits = []
    for index, token in enumerate(tokens):
        if token.text != 'static_cast' or index + 1 >= len(tokens) or tokens[index + 1].text != '<':
            continue
        depth, cursor = 0, index + 1
        while cursor < len(tokens):
            depth += {'<': 1, '>': -1, '>>': -2}.get(tokens[cursor].text, 0)
            if depth <= 0:
                break
            cursor += 1
        open_index = cursor + 1
        if open_index not in pairs or tokens[open_index].text != '(':
            continue
        close = pairs[open_index]
        inner_start, inner_end = tokens[open_index].end, tokens[close].start
        primary = is_primary(tokens, pairs, open_index + 1, close - 1)
        before = tokens[index - 1].text if index else ';'
        after = tokens[close + 1].text if close + 1 < len(tokens) else ';'
        bare = primary or (before in BEFORE_BARE and after in AFTER_BARE)
        edits.append(Edit(token.start, tokens[close].end,
                          (lambda sub, a=inner_start, b=inner_end, bare=bare:
                           sub(a, b).strip() if bare else '(' + sub(a, b).strip() + ')')))
    return edits


LEVEL = {'*': 2, '/': 2, '%': 2, '+': 3, '-': 3, '<<': 4, '>>': 4, '&': 7, '^': 8, '|': 9}


def statement_start(tokens, index) -> bool:
    if index == 0:
        return True
    return tokens[index - 1].text in (';', '{', '}', ')', ':', 'else', '\n')


def compound_edits(text, tokens, pairs):
    """`x = x op y;` with a single operand y -> `x op= y;`, `x = x + 1` -> `++x`."""
    edits = []
    for index, token in enumerate(tokens):
        if token.text != '=' or token.kind != 'punct':
            continue
        start = index - 1
        while start >= 0:
            current = tokens[start]
            if current.text == ']' and start in pairs:
                start = pairs[start] - 1
                continue
            if current.kind == 'word' or current.text in ('.', '->', '::'):
                start -= 1
                continue
            break
        start += 1
        if start >= index or not statement_start(tokens, start):
            continue
        left = [t.text for t in tokens[start:index]]
        right = index + 1
        if [t.text for t in tokens[right:right + len(left)]] != left:
            continue
        operator = right + len(left)
        if operator >= len(tokens) or tokens[operator].text not in LEVEL:
            continue
        op = tokens[operator].text
        cursor, end = operator + 1, None
        while cursor < len(tokens):
            current = tokens[cursor]
            if current.text in ('(', '['):
                cursor = pairs.get(cursor, cursor) + 1
                continue
            if current.text == ';':
                end = cursor
                break
            previous = tokens[cursor - 1].text
            binary = current.kind == 'punct' and cursor > operator + 1 and \
                (previous in (')', ']') or tokens[cursor - 1].kind in ('word', 'number'))
            if binary and current.text in LEVEL and LEVEL[current.text] >= LEVEL[op]:
                break
            if current.text in ('?', ':', '==', '!=', '<', '>', '<=', '>=', '&&', '||', ',', '{', '}'):
                break
            cursor += 1
        if end is None or end == operator + 1:
            continue
        lhs = text[tokens[start].start:tokens[index - 1].end]
        rhs_start, rhs_end = tokens[operator + 1].start, tokens[end - 1].end
        rhs = text[rhs_start:rhs_end]
        if rhs == '1' and op in '+-':
            replacement = lambda sub, lhs=lhs, op=op: op + op + lhs
        else:
            replacement = lambda sub, lhs=lhs, op=op, a=rhs_start, b=rhs_end: f'{lhs} {op}= {sub(a, b)}'
        edits.append(Edit(tokens[start].start, tokens[end - 1].end, replacement))
    return edits


def paren_edits(text, tokens, pairs):
    edits = []
    for index, token in enumerate(tokens):
        if token.text != '(' or index not in pairs:
            continue
        close = pairs[index]
        previous = tokens[index - 1] if index else None
        before = previous.text if previous else ';'
        after = tokens[close + 1].text if close + 1 < len(tokens) else ';'
        if previous is not None and before != 'return' and (previous.kind == 'word' or before in (')', ']', '>')):
            continue  # a call, a condition or a cast
        if close == index + 1:
            continue
        inner = tokens[index + 1:close]
        literal = len(inner) == 1 and inner[0].kind in ('number', 'word')
        double = inner[0].text == '(' and pairs.get(index + 1) == close - 1
        whole = before in BEFORE_BARE - {'(', '{'} and after in {';', ')', ','}
        argument = before in ('(', ',') and after in (')', ',')
        if not (literal or double or whole or argument):
            continue
        a, b = token.end, tokens[close].start
        edits.append(Edit(token.start, tokens[close].end, lambda sub, a=a, b=b: sub(a, b).strip()))
    return edits


PASSES = {'cast': cast_edits, 'compound': compound_edits, 'paren': paren_edits}


def apply(text: str, edits: list[Edit], chosen: set[int], pad: bool = True) -> str:
    """`pad` keeps line numbers so compile errors can be attributed."""
    ordered = sorted(chosen, key=lambda i: (edits[i].start, -edits[i].end))

    def render(start, end, skip=None):
        out, cursor = [], start
        for i in ordered:
            edit = edits[i]
            if i == skip or edit.start < cursor or edit.end > end:
                continue
            out.append(text[cursor:edit.start])
            piece = edit.render(lambda a, b, i=i: render(a, b, i))
            original = text[edit.start:edit.end]
            missing = original.count('\n') - piece.count('\n')
            out.append(piece + '\n' * max(missing, 0) if pad else piece)
            cursor = edit.end
        out.append(text[cursor:end])
        return ''.join(out)

    return render(0, len(text))


# --- function grouping -------------------------------------------------------

def function_spans(text, tokens, pairs):
    """(start, end, name, class) for every function body."""
    spans, index, head = [], 0, 0
    while index < len(tokens):
        token = tokens[index]
        if token.text == '{' and index in pairs:
            header = tokens[head:index]
            words = [t.text for t in header]
            scope = any(w in ('namespace', 'class', 'struct', 'union', 'extern') for w in words) and \
                not (header and header[-1].text == ')')
            if scope:
                head = index + 1
                index += 1
                continue
            name = owner = None
            for position, item in enumerate(header):
                if item.text == '(' and position and header[position - 1].kind == 'word' \
                        and header[position - 1].text not in ('__declspec', 'alignas'):
                    cursor = position - 1
                    name = header[cursor].text
                    if cursor and header[cursor - 1].text == '~':
                        name, cursor = '~' + name, cursor - 1
                    if cursor >= 2 and header[cursor - 1].text == '::':
                        owner = header[cursor - 2].text
                    break
            close = pairs[index]
            spans.append((token.start, tokens[close].end, name, owner))
            index = close + 1
            head = index
            continue
        if token.text in (';', '}') or token.kind == 'ppend':
            head = index + 1
        index += 1
    return spans


# --- object comparison -------------------------------------------------------

def normalize(name: str) -> str:
    name = re.sub(r'\?A0x[0-9a-f]+', '?A0x', name)
    return re.sub(r'^(\$(?:LN|SG|T|S))\d+', r'\1', name)


def read_object(data: bytes) -> dict:
    """{section key: (bytes, relocations)} for every non-debug section."""
    _, count, _, symbol_offset, symbol_count, optional, _ = struct.unpack_from('<HHIIIHH', data, 0)
    strings = symbol_offset + symbol_count * 18

    def symbol_name(raw):
        if raw[:4] == b'\0\0\0\0':
            start = strings + struct.unpack_from('<I', raw, 4)[0]
            return data[start:data.index(b'\0', start)].decode('latin1')
        return raw.rstrip(b'\0').decode('latin1')

    sections = []
    for i in range(count):
        offset = 20 + optional + i * 40
        raw_name, _, _, size, pointer, relocations, _, relocation_count, _, flags = \
            struct.unpack_from('<8sIIIIIIHHI', data, offset)
        name = raw_name.rstrip(b'\0').decode('latin1')
        if name.startswith('/'):
            start = strings + int(name[1:])
            name = data[start:data.index(b'\0', start)].decode('latin1')
        body = data[pointer:pointer + size] if pointer else bytes(size)
        entries = [struct.unpack_from('<IIH', data, relocations + j * 10) for j in range(relocation_count)]
        sections.append((name, body, entries, flags))

    symbols, index, owner = {}, 0, {}
    while index < symbol_count:
        offset = symbol_offset + index * 18
        value, section, _, storage, auxiliary = struct.unpack_from('<IhHBB', data, offset + 8)
        name = symbol_name(data[offset:offset + 8])
        symbols[index] = (name, value, section, storage)
        if section > 0 and name != sections[section - 1][0] and not name.startswith(('$LN', '$M')):
            if section - 1 not in owner or (storage == 2 and owner[section - 1][1] != 2):
                owner[section - 1] = (normalize(name), storage)
        index += 1 + auxiliary

    def key(i):
        name = sections[i][0]
        return f'{name}:{owner[i][0]}' if i in owner else name

    result: dict = {}
    for i, (name, body, entries, _) in enumerate(sections):
        if name.startswith(('.debug', '.drectve')):
            continue
        relocations = []
        for address, symbol, kind in entries:
            target, value, section, storage = symbols[symbol]
            if section > 0 and storage != 2:
                target_name = sections[section - 1][0]
                if (section - 1) == i:
                    target = f'self+{value}'
                elif section - 1 in owner and not owner[section - 1][0].startswith('$'):
                    target = f'{key(section - 1)}+{value}'
                else:
                    target = f'{target_name}:{sections[section - 1][1].hex()}+{value}'
            else:
                target = normalize(target)
            relocations.append((address, kind, target))
        result.setdefault(key(i), []).append((body, tuple(relocations)))
    return {k: sorted(v) for k, v in result.items()}


# --- compile -----------------------------------------------------------------

def profiles() -> dict:
    units = tomllib.loads((ROOT / 'config/match-units.toml').read_text())['units']
    out: dict = {}
    for unit in units.values():
        if unit['kind'] != 'probe':
            continue
        entry = (unit['profile'], bool(unit['enable_gs']), tuple(unit.get('include_dirs', [])))
        out.setdefault(unit['source'], set()).add(entry)
    return out


class Compiler:
    def __init__(self, source: Path, configurations):
        self.source = source
        self.configurations = sorted(configurations)
        self.count = 0

    def __call__(self):
        """Return (objects, None) or (None, error lines)."""
        self.count += 1
        objects = []
        for profile, enable_gs, include_dirs in self.configurations:
            environment = dict(os.environ, CL='', _CL_='', INCLUDE='')
            environment['TH105_ENABLE_GS'] = '1' if enable_gs else '0'
            environment['TH105_FP_MODE'] = {
                'vc8-sp1-probe-o2-fp-strict': 'strict',
                'vc8-sp1-probe-o2-fp-strict-noexcept': 'strict-noexcept',
            }.get(profile, 'default')
            environment['TH105_INLINE_MODE'] = 'explicit' if profile == 'vc8-sp1-probe-o2-ob1' else 'default'
            environment['TH105_EXTRA_INCLUDE_DIRS'] = os.pathsep.join(str(ROOT / p) for p in include_dirs)
            with tempfile.TemporaryDirectory(dir=os.environ.get('TMPDIR')) as directory:
                output = Path(directory) / 'out.obj'
                command = [str(ROOT / 'scripts/compile-unit.sh'), str(self.source), str(output)]
                if profile == 'vc8-sp1-probe-o2-ehs':
                    command.append('--ehs')
                done = subprocess.run(command, cwd=ROOT, env=environment, capture_output=True, text=True,
                                      errors='replace')
                if done.returncode or not output.exists():
                    log = done.stdout + done.stderr
                    lines = [int(n) for n in re.findall(re.escape(self.source.name) + r'\((\d+)\) : (?:fatal )?error',
                                                        log)]
                    return None, lines or [0]
                objects.append(read_object(output.read_bytes()))
        return objects, None


def changed_keys(base, new) -> set[str]:
    keys = set()
    for old, current in zip(base, new):
        for key in set(old) | set(current):
            if old.get(key) != current.get(key):
                keys.add(key)
    return keys


def symbol_matches(key: str, name: str, owner: str | None) -> bool:
    symbol = key.partition(':')[2]
    if name is None:
        return False
    if name.startswith('~'):
        return symbol.startswith(f'??1{name[1:]}@')
    if owner == name:
        return symbol.startswith(f'??0{name}@')
    if owner:
        return symbol.startswith(f'?{name}@{owner}@') or f'?{name}@{owner}@' in symbol
    return symbol.startswith(f'?{name}@') or symbol in (f'_{name}', name) or f'?{name}@' in symbol


def reduce_file(path: str, pass_name: str, configurations, dry_run: bool) -> str:
    source = ROOT / path
    original = source.read_bytes()
    newline_text = original.decode('latin1')
    tokens = tokenize(newline_text)
    pairs = matching(tokens)
    edits = PASSES[pass_name](newline_text, tokens, pairs)
    if not edits:
        return f'{path}: 0 candidates'
    if dry_run:
        return f'{path}: {len(edits)} candidates'
    spans = function_spans(newline_text, tokens, pairs)
    groups: dict = {}
    for i, edit in enumerate(edits):
        group = next((n for n, s in enumerate(spans) if s[0] <= edit.start < s[1]), None)
        edit.group = group
        groups.setdefault(group, []).append(i)
    compiler = Compiler(source, configurations)
    accepted: set[int] = set()
    try:
        base, error = compiler()
        if error:
            return f'{path}: BASELINE DOES NOT COMPILE'
        pending = {g: [ids] for g, ids in groups.items()}
        solo_only = {None}
        force_solo = 0
        while pending:
            together = [g for g in pending if g not in solo_only]
            if force_solo or not together:
                picked = {(together or list(pending))[0]: None}
            else:
                picked = dict.fromkeys(together)
            trial = set(accepted)
            for group in picked:
                picked[group] = pending[group][-1]
                trial.update(picked[group])
            source.write_bytes(apply(newline_text, edits, trial).encode('latin1'))
            objects, error_lines = compiler()

            def settle(group, passed):
                chunk = pending[group].pop()
                if passed:
                    accepted.update(chunk)
                elif len(chunk) > 1:
                    middle = len(chunk) // 2
                    pending[group].append(chunk[middle:])
                    pending[group].append(chunk[:middle])
                if not pending[group]:
                    del pending[group]

            if objects is not None and not changed_keys(base, objects):
                for group in list(picked):
                    settle(group, True)
                force_solo = max(force_solo - 1, 0)
                continue
            if len(picked) == 1:
                settle(next(iter(picked)), False)
                force_solo = max(force_solo - 1, 0)
                continue
            failed = set()
            unexplained = False
            if objects is None:
                for line in error_lines:
                    offset = sum(len(x) + 1 for x in newline_text.split('\n')[:max(line - 1, 0)])
                    hit = [g for g in picked if g is not None and spans[g][0] <= offset < spans[g][1]]
                    failed.update(hit)
                    unexplained |= not hit
            else:
                for key in changed_keys(base, objects):
                    hit = [g for g in picked if g is not None and symbol_matches(key, *spans[g][2:])]
                    failed.update(hit)
                    unexplained |= not hit
            if unexplained or not failed:
                # A change that cannot be attributed: test one function at a time.
                force_solo = len(picked) * 2
                continue
            for group in failed:
                settle(group, False)
        final = apply(newline_text, edits, accepted)
        source.write_bytes(final.encode('latin1'))
        objects, error = compiler()
        if error or changed_keys(base, objects):
            # Rewrites that pass alone can interact; keep the file unchanged.
            source.write_bytes(original)
            return f'{path}: INTERACTION, left unchanged ({len(accepted)}/{len(edits)})'
        source.write_bytes(apply(newline_text, edits, accepted, pad=False).encode('latin1'))
        return f'{path}: kept {len(accepted)}/{len(edits)} in {compiler.count} compiles'
    except BaseException:
        source.write_bytes(original)
        raise


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--pass', dest='pass_name', choices=sorted(PASSES), required=True)
    parser.add_argument('--jobs', type=int, default=12)
    parser.add_argument('--dry-run', action='store_true')
    parser.add_argument('files', nargs='+')
    args = parser.parse_args()
    known = profiles()
    default = {('vc8-sp1-probe-o2', False, ())}
    files = [str(Path(f).resolve().relative_to(ROOT)) for f in args.files]
    files.sort(key=lambda f: -(ROOT / f).stat().st_size)
    with concurrent.futures.ProcessPoolExecutor(max_workers=args.jobs) as pool:
        futures = [pool.submit(reduce_file, f, args.pass_name, known.get(f, default), args.dry_run) for f in files]
        for future in concurrent.futures.as_completed(futures):
            print(future.result(), flush=True)
    return 0


if __name__ == '__main__':
    sys.exit(main())
