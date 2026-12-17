"""x86 MSVC ABI comparison for the native game's linker bindings.

The linker resolves `/ALTERNATENAME:view=owner` by name alone. A caller
compiled against `view` then runs `owner`, so the two declarations must agree
on calling convention, register and stack arguments, cleanup and return
location. C-linkage names carry no type at all, so every `extern "C"`
declaration compiled into the game must also agree with the others.

This module classifies declarations from demangled MSVC names (llvm-undname)
or from `extern "C"` source text and reports ABI disagreements.
"""
from __future__ import annotations

from collections import defaultdict
import csv
from dataclasses import dataclass, field
import re
import shutil
import subprocess
import tomllib

CONVENTIONS = ('__cdecl', '__stdcall', '__fastcall', '__thiscall')
CALLEE_CLEANS = {'__stdcall', '__fastcall', '__thiscall'}

# Integral scalars by size; signedness does not change the ABI location.
INTEGRAL = {
    'bool': 1, 'char': 1, 'signed char': 1, 'unsigned char': 1,
    'short': 2, 'unsigned short': 2, 'wchar_t': 2,
    'int': 4, 'unsigned int': 4, 'long': 4, 'unsigned long': 4, 'unsigned': 4,
    'signed': 4, 'signed int': 4, 'short int': 2, 'unsigned short int': 2,
    'long int': 4, 'unsigned long int': 4,
    '__int64': 8, 'unsigned __int64': 8, 'long long': 8, 'unsigned long long': 8,
    # Windows typedefs seen in C-linkage source declarations.
    'BOOL': 4, 'DWORD': 4, 'UINT': 4, 'ULONG': 4, 'LONG': 4, 'WPARAM': 4,
    'LPARAM': 4, 'LRESULT': 4, 'HRESULT': 4, 'size_t': 4, 'BYTE': 1, 'WORD': 2,
    'HANDLE': 4, 'HWND': 4, 'HINSTANCE': 4, 'HMODULE': 4, 'LPVOID': 4,
    'uintptr_t': 4, 'intptr_t': 4, 'SOCKET': 4,
}
POINTER_TYPEDEFS = {'HANDLE', 'HWND', 'HINSTANCE', 'HMODULE', 'LPVOID'}
FLOATING = {'float': 4, 'double': 8, 'long double': 8}
QUALIFIERS = re.compile(r'\b(?:const|volatile|__ptr64|__restrict|struct|class|union)\b')


@dataclass(frozen=True)
class Type:
    kind: str          # void, int, ptr, float, agg, varargs, unknown
    size: int | None
    text: str


@dataclass
class Decl:
    symbol: str
    text: str
    is_function: bool
    convention: str | None = None
    member: bool = False
    static: bool = False
    owner_class: str | None = None
    result: Type | None = None
    params: list[Type] = field(default_factory=list)
    data_type: Type | None = None
    source: str | None = None


def _normalize(text: str) -> str:
    return re.sub(r'\s+', ' ', text.replace('\t', ' ')).strip()


def split_top(text: str, sep: str = ',') -> list[str]:
    """Split on `sep` outside (), <> and []."""
    parts, depth, current = [], 0, []
    for ch in text:
        if ch in '(<[':
            depth += 1
        elif ch in ')>]':
            depth -= 1
        if ch == sep and depth == 0:
            parts.append(''.join(current))
            current = []
        else:
            current.append(ch)
    tail = ''.join(current)
    if tail.strip() or parts:
        parts.append(tail)
    return [p.strip() for p in parts]


EMPTY_MACROS = re.compile(r'\b(?:FAR|ZEXPORT|ZEXPORTVA|ZEXTERN|OF)\b')


def classify(text: str) -> Type:
    raw = _normalize(EMPTY_MACROS.sub(' ', text))
    if raw == '...':
        return Type('varargs', None, raw)
    if not raw or raw == 'void':
        return Type('void', 0, 'void')
    # Pointer, reference, function pointer or pointer to member.
    bare = raw.rstrip()
    if bare.endswith(('*', '&')) or re.search(r'\(\s*(?:__\w+\s*)?[\w:]*\*\s*\w*\)\s*\(', bare) \
            or re.search(r'\*\s*(?:const|volatile)\s*$', bare) or re.search(r'&\s*$', bare):
        return Type('ptr', 4, raw)
    plain = _normalize(QUALIFIERS.sub(' ', raw))
    if plain in POINTER_TYPEDEFS:
        return Type('ptr', 4, raw)
    if plain in INTEGRAL:
        return Type('int', INTEGRAL[plain], raw)
    if plain in FLOATING:
        return Type('float', FLOATING[plain], raw)
    if raw.startswith('enum ') or re.match(r'enum\b', plain):
        return Type('int', 4, raw)
    if re.match(r'(?:struct|class|union)\b', raw) or re.match(r'^[A-Za-z_][\w:<>, ]*$', plain):
        return Type('agg', None, raw)
    return Type('unknown', None, raw)


def _strip_param_name(param: str) -> str:
    """Drop a trailing parameter name from a C declaration parameter."""
    p = _normalize(re.sub(r'=.*$', '', param))
    if not p or p in ('void', '...'):
        return p
    m = re.match(r'^(.*?[\s*&])([A-Za-z_]\w*)$', p)
    if not m:
        return p
    head, name = m.group(1).strip(), m.group(2)
    words = set(INTEGRAL) | set(FLOATING) | {'void', 'const', 'volatile'}
    if name in words or name in INTEGRAL:
        return p
    if not head or head in ('const', 'struct', 'class', 'union', 'enum'):
        return p
    return head


def parse_demangled(symbol: str, text: str) -> Decl:
    text = _normalize(text)
    access = re.match(r'^(public|protected|private): ', text)
    member = bool(access)
    body = text[access.end():] if access else text
    static = body.startswith('static ')
    body = re.sub(r'^(?:static |virtual )+', '', body)
    conv = None
    for c in CONVENTIONS:
        idx = _find_top(body, ' ' + c + ' ')
        if idx is None and body.startswith(c + ' '):
            idx = -1
        if idx is not None:
            conv = c
            ret_text = body[:idx] if idx >= 0 else ''
            rest = body[idx + len(c) + 2:] if idx >= 0 else body[len(c) + 1:]
            break
    if conv is None:
        # Data: "type name".
        m = re.match(r'^(.*?)([\w:~`\'?@$<>]+)$', body)
        dtype = classify(m.group(1)) if m else Type('unknown', None, body)
        return Decl(symbol, text, False, data_type=dtype, member=member)
    open_idx = _params_open(rest)
    name = rest[:open_idx].strip()
    close = _matching(rest, open_idx)
    params_text = rest[open_idx + 1:close]
    params = [] if params_text.strip() in ('', 'void') else [classify(p) for p in split_top(params_text)]
    owner = name.rsplit('::', 1)[0] if '::' in name else None
    is_ctor_dtor = owner is not None and (name.split('::')[-1].lstrip('~') == owner.split('::')[-1].split('<')[0])
    if conv == '__thiscall':
        member, static = True, False
    result = Type('void', 0, 'void') if is_ctor_dtor and not ret_text.strip() else classify(ret_text)
    return Decl(symbol, text, True, conv, member and not static, static, owner, result, params)


def _find_top(text: str, needle: str) -> int | None:
    depth = 0
    for i, ch in enumerate(text):
        if ch in '(<[':
            depth += 1
        elif ch in ')>]':
            depth -= 1
        if depth == 0 and text.startswith(needle, i):
            return i
    return None


def _params_open(rest: str) -> int:
    depth = 0
    for i, ch in enumerate(rest):
        if ch == '<':
            depth += 1
        elif ch == '>':
            depth -= 1
        elif ch == '(' and depth == 0 and not rest.startswith('operator()', max(0, i - 8)):
            return i
    raise ValueError(f'no parameter list: {rest}')


def _matching(text: str, start: int) -> int:
    depth = 0
    for i in range(start, len(text)):
        if text[i] == '(':
            depth += 1
        elif text[i] == ')':
            depth -= 1
            if depth == 0:
                return i
    raise ValueError(f'unbalanced: {text}')


C_DECL = re.compile(r'extern\s+"C"\s*(?:\{\s*)?(?:__declspec\([^)]*\)\s*)?([^;{}]*?)\s*(?:;|\{|\)\s*\{)', re.S)


def parse_c_declaration(name: str, text: str, source: str | None = None) -> Decl:
    """Parse `ret [cc] name(params)` or `type name` from extern "C" source text."""
    body = _normalize(text)
    body = re.sub(r'^(?:extern\s+"C"\s*\{?\s*)', '', body)
    body = re.sub(r'\b(?:extern|static|inline|__declspec\([^)]*\))\s*', '', body).strip()
    m = re.search(r'\b' + re.escape(name) + r'\s*\(', body)
    if not m:
        dm = re.match(r'^(.*?)\b' + re.escape(name) + r'\b\s*(\[[^\]]*\])?\s*(?:=.*)?$', body)
        dtype = classify(dm.group(1)) if dm else Type('unknown', None, body)
        if dm and dm.group(2):
            dtype = Type('array', None, dm.group(1).strip() + dm.group(2))
        return Decl(name, body, False, data_type=dtype, source=source)
    head = body[:m.start()].strip()
    conv = '__cdecl'
    for c in CONVENTIONS:
        if re.search(r'\b' + c + r'\b', head):
            conv = c
            head = _normalize(re.sub(r'\b' + c + r'\b', ' ', head))
    for alias, c in (('WINAPI', '__stdcall'), ('CALLBACK', '__stdcall'), ('APIENTRY', '__stdcall')):
        if re.search(r'\b' + alias + r'\b', head):
            conv = c
            head = _normalize(re.sub(r'\b' + alias + r'\b', ' ', head))
    open_idx = m.end() - 1
    close = _matching(body, open_idx)
    params_text = body[open_idx + 1:close]
    params = [] if params_text.strip() in ('', 'void') else \
        [classify(_strip_param_name(p)) for p in split_top(params_text)]
    return Decl(name, body[:close + 1], True, conv, False, False, None, classify(head), params, source=source)


def decorated_c_name(symbol: str) -> tuple[str, str | None, int | None]:
    """Return (plain name, implied convention, stack bytes) for a C symbol."""
    m = re.match(r'^@(\w+)@(\d+)$', symbol)
    if m:
        return m.group(1), '__fastcall', int(m.group(2))
    m = re.match(r'^_(\w+)@(\d+)$', symbol)
    if m:
        return m.group(1), '__stdcall', int(m.group(2))
    if symbol.startswith('_'):
        return symbol[1:], '__cdecl', None
    return symbol, None, None


@dataclass(frozen=True)
class Slot:
    where: str          # ecx, edx, stack+N
    type: Type
    role: str           # this, ret*, arg0...


@dataclass
class Abi:
    slots: list[Slot]
    stack_bytes: int | None
    callee_pops: bool
    varargs: bool
    result: Type


def abi(decl: Decl, in_memory=None) -> Abi:
    """Argument slots and result; `in_memory(type)` says whether an aggregate
    result uses MSVC's hidden return pointer (True), registers (False) or is
    unknown (None, treated as hidden)."""
    if not decl.is_function:
        raise ValueError('data has no call ABI')
    slots: list[Slot] = []
    stack = 0
    known = True
    varargs = any(p.kind == 'varargs' for p in decl.params)
    conv = decl.convention
    args: list[tuple[str, Type]] = []
    hidden = decl.result.kind == 'agg' and (in_memory is None or in_memory(decl.result) is not False)
    if decl.member and conv == '__thiscall' and not varargs:
        slots.append(Slot('ecx', Type('ptr', 4, f'{decl.owner_class} *this'), 'this'))
    elif decl.member:
        args.append(('this', Type('ptr', 4, f'{decl.owner_class} *this')))
    if hidden:
        args.append(('ret*', Type('ptr', 4, decl.result.text + ' *')))
    args.extend((f'arg{i}', p) for i, p in enumerate(decl.params) if p.kind != 'varargs')
    registers = ['ecx', 'edx'] if conv == '__fastcall' else []
    for role, t in args:
        if registers and t.kind in ('int', 'ptr') and (t.size or 0) <= 4 and role != 'ret*':
            slots.append(Slot(registers.pop(0), t, role))
            continue
        if not known:
            slots.append(Slot('stack+?', t, role))
            continue
        slots.append(Slot(f'stack+{stack}', t, role))
        if t.size is None:
            known = False
        else:
            stack += (t.size + 3) & ~3
    result = decl.result
    if hidden:
        # The callee returns the caller's buffer address in EAX.
        result = Type('ptr', 4, f'{decl.result.text} *(hidden result)')
    return Abi(slots, stack if known else None, conv in CALLEE_CLEANS and not varargs, varargs, result)


@dataclass
class Finding:
    severity: str      # error, warn, info
    code: str
    message: str


def _same_kind(a: Type, b: Type) -> bool:
    integer = {'int', 'ptr'}
    return a.kind == b.kind or (a.kind in integer and b.kind in integer)


def _type_key(t: Type) -> str:
    text = re.sub(r'\b(?:struct|class|union|enum)\b|\bth105::', ' ', t.text)
    return _normalize(text).replace(' *', '*')


def compare_calls(caller: Decl, callee: Decl, in_memory=None) -> list[Finding]:
    """Findings for code compiled against `caller` that runs `callee`."""
    out: list[Finding] = []
    a, b = abi(caller, in_memory), abi(callee, in_memory)
    for decl in (caller, callee):
        if decl.result.kind == 'agg' and in_memory is not None and in_memory(decl.result) is None:
            out.append(Finding('warn', 'aggregate-result',
                               f'cannot tell whether {decl.result.text} is returned in memory'))
    given = {s.where: s for s in a.slots}
    read = {s.where: s for s in b.slots}
    for where, s in read.items():
        if where == 'stack+?' or s.type.kind == 'varargs':
            continue
        if where not in given:
            out.append(Finding('error', 'missing-arg',
                               f'callee reads {where} ({s.role}: {s.type.text}) that the caller does not pass'))
            continue
        g = given[where]
        if s.type.kind in ('agg', 'unknown') or g.type.kind in ('agg', 'unknown'):
            if _type_key(s.type) != _type_key(g.type):
                out.append(Finding('warn', 'aggregate-arg',
                                   f'{where}: caller passes {g.type.text}, callee takes {s.type.text}'))
            continue
        if not _same_kind(g.type, s.type):
            out.append(Finding('error', 'arg-kind',
                               f'{where}: caller passes {g.type.text}, callee takes {s.type.text}'))
        elif s.type.kind == 'int' and g.type.kind == 'int' and s.type.size > g.type.size:
            out.append(Finding('warn', 'narrow-arg',
                               f'{where}: caller passes {g.type.size}-byte {g.type.text}, '
                               f'callee reads {s.type.size}-byte {s.type.text}'))
        elif s.type.kind == 'float' and s.type.size != g.type.size:
            out.append(Finding('error', 'arg-kind',
                               f'{where}: caller passes {g.type.text}, callee takes {s.type.text}'))
        elif g.type.kind != s.type.kind:
            out.append(Finding('info', 'int-pointer',
                               f'{where}: caller passes {g.type.text}, callee takes {s.type.text}'))
        elif s.type.kind == 'ptr' and s.role != 'this' and _type_key(s.type) != _type_key(g.type):
            out.append(Finding('info', 'pointee',
                               f'{where}: caller passes {g.type.text}, callee takes {s.type.text}'))
    for where, g in given.items():
        if where not in read and where != 'stack+?':
            code = 'ignored-this' if g.role == 'this' else 'ignored-arg'
            out.append(Finding('info', code, f'callee ignores {where} ({g.role}: {g.type.text})'))
    if a.stack_bytes is None or b.stack_bytes is None:
        out.append(Finding('warn', 'stack-unknown', 'stack size depends on an aggregate passed by value'))
    else:
        caller_pops = 0 if a.callee_pops else a.stack_bytes
        callee_pops = b.stack_bytes if b.callee_pops else 0
        if caller_pops + callee_pops != a.stack_bytes:
            out.append(Finding('error', 'stack-cleanup',
                               f'caller pushes {a.stack_bytes} and pops {caller_pops}; callee pops {callee_pops}'))
        if b.stack_bytes > a.stack_bytes:
            out.append(Finding('error', 'missing-arg',
                               f'callee reads {b.stack_bytes} stack bytes; caller pushes {a.stack_bytes}'))
    out.extend(compare_results(a.result, b.result))
    return out


def compare_results(expected: Type, provided: Type) -> list[Finding]:
    e, p = expected, provided
    if e.kind == 'void':
        if p.kind == 'float':
            return [Finding('error', 'x87-leak', f'callee returns {p.text} in ST0; caller expects void')]
        return []
    if p.kind == 'void':
        return [Finding('error', 'void-result', f'caller uses a {e.text} result; callee returns void')]
    if e.kind == 'agg' or p.kind == 'agg':
        if _type_key(e) != _type_key(p):
            sev = 'error' if (e.kind == 'agg') != (p.kind == 'agg') else 'warn'
            return [Finding(sev, 'aggregate-result', f'caller expects {e.text}; callee returns {p.text}')]
        return []
    if not _same_kind(e, p):
        return [Finding('error', 'result-kind', f'caller expects {e.text}; callee returns {p.text}')]
    if e.kind == 'float':
        return []
    if (e.size or 0) > (p.size or 0):
        sev = 'error' if e.size == 8 else 'warn'
        return [Finding(sev, 'narrow-result',
                        f'caller reads {e.size}-byte {e.text}; callee sets {p.size}-byte {p.text}')]
    if (e.size or 0) < (p.size or 0):
        return [Finding('info', 'truncated-result', f'caller reads {e.text} from {p.size}-byte {p.text}')]
    if e.kind == 'ptr' and p.kind == 'ptr' and _type_key(e) != _type_key(p):
        return [Finding('info', 'pointee', f'result: caller expects {e.text}; callee returns {p.text}')]
    if e.kind != p.kind:
        return [Finding('info', 'int-pointer', f'result: caller expects {e.text}; callee returns {p.text}')]
    return []


def compare_data(view: Decl, owner: Decl) -> list[Finding]:
    a, b = view.data_type, owner.data_type
    if a is None or b is None:
        return [Finding('error', 'data-function', 'one side is data and the other is a function')]
    if _type_key(a) == _type_key(b):
        return []
    if a.kind == b.kind == 'array':
        base_a, bound_a = re.match(r'^(.*?)\[([^\]]*)\]$', a.text).groups()
        base_b, bound_b = re.match(r'^(.*?)\[([^\]]*)\]$', b.text).groups()
        if _type_key(Type('agg', None, base_a)) == _type_key(Type('agg', None, base_b)) and \
                (not bound_a.strip() or not bound_b.strip() or bound_a.strip() == bound_b.strip()):
            return []
    if a.kind == b.kind == 'ptr':
        return [Finding('info', 'pointee', f'data: {a.text} views {b.text}')]
    if a.kind == b.kind == 'int' and a.size == b.size:
        return [Finding('info', 'int-pointer', f'data: {a.text} views {b.text}')]
    if a.kind in ('int', 'float', 'ptr') and b.kind in ('int', 'float', 'ptr'):
        sev = 'error' if a.size != b.size or a.kind == 'float' or b.kind == 'float' else 'info'
        return [Finding(sev, 'data-type', f'data: {a.text} views {b.text}')]
    return [Finding('warn', 'data-layout', f'data: {a.text} views {b.text}; layouts must be checked')]


def find_undname() -> str | None:
    for name in ('llvm-undname', 'llvm-undname-18', 'llvm-undname-19', 'llvm-undname-17'):
        path = shutil.which(name)
        if path:
            return path
    return None


def demangle_all(symbols: list[str], tool: str) -> dict[str, str]:
    mangled = sorted({s for s in symbols if s.startswith('?')})
    proc = subprocess.run([tool], input='\n'.join(mangled) + '\n', capture_output=True,
                          text=True, check=False)
    lines = proc.stdout.splitlines()
    out: dict[str, str] = {}
    i = 0
    while i < len(lines):
        if lines[i] in out or not lines[i].startswith('?'):
            i += 1
            continue
        name = lines[i]
        result = lines[i + 1] if i + 1 < len(lines) else ''
        if not result.startswith('error:'):
            out[name] = result
        i += 2
    return out


def _compare_module(root):
    import importlib.util
    spec = importlib.util.spec_from_file_location('th105_compare_function_keys',
                                                  root / 'scripts' / 'compare-function.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def _closure_text(root, sources: list[str], cache: dict) -> str:
    text, seen, stack = [], set(), [root / s for s in sources]
    while stack:
        path = stack.pop().resolve()
        if path in seen or not path.is_file():
            continue
        seen.add(path)
        if path not in cache:
            cache[path] = path.read_text(errors='replace')
        text.append(cache[path])
        for name in re.findall(r'^\s*#\s*include\s*"([^"]+)"', cache[path], re.M):
            for base in (path.parent, root / 'src', root / 'src' / 'ui'):
                if (base / name).is_file():
                    stack.append(base / name)
                    break
    return '\n'.join(text)


def unit_relocation_addresses(root, symbols) -> dict[str, dict[int, list[str]]]:
    """Resolve decorated symbols the way scripts/compare-function.py resolves a
    unit's REL32 relocations: exact name, then Class_method, then the bare
    method name. Every exact unit must resolve each of its call targets this
    way, so a hit gives the target address the unit's code reaches through that
    symbol. A bare-name hit counts only when the unit's sources name the class.
    Returns symbol -> address -> units."""
    compare = _compare_module(root)
    units = tomllib.loads((root / 'config' / 'match-units.toml').read_text())['units']
    cache: dict = {}
    out: dict[str, dict[int, list[str]]] = defaultdict(lambda: defaultdict(list))
    for name, unit in units.items():
        targets = {}
        for function in unit.get('functions', []):
            for item in function.get('rel32_targets', []):
                m = re.match(r'^(\S+)=(0x[0-9A-Fa-f]+)$', item)
                if m:
                    targets[m.group(1)] = int(m.group(2), 16)
        if not targets:
            continue
        sources = [unit.get('source')] + [s['source'] if isinstance(s, dict) else s
                                          for k in ('linked_coff_sources', 'linked_cil_sources')
                                          for s in unit.get(k, [])]
        text = None
        for symbol in symbols:
            if not symbol.startswith('?'):
                continue
            key = compare.relocation_target_key(symbol, targets)
            if key not in targets:
                continue
            scope_text, _, decoration = symbol[1:].partition('@@')
            scope = scope_text.split('@')
            member = decoration.startswith(('A', 'I', 'Q', 'U')) and len(scope) >= 2
            if member and key == scope[0]:
                # A bare method name: accept it only for a unit that names the class.
                if text is None:
                    text = _closure_text(root, [s for s in sources if s], cache)
                if not re.search(r'\b' + re.escape(scope[1]) + r'\b', text):
                    continue
            out[symbol][targets[key]].append(name)
    # A symbol a unit compiles and compares is the function at that address.
    for name, unit in units.items():
        sources = [unit.get('source')] + [s['source'] if isinstance(s, dict) else s
                                          for k in ('linked_coff_sources', 'linked_cil_sources')
                                          for s in unit.get(k, [])]
        text = None
        for function in unit.get('functions', []):
            base = function.get('symbol_base', '')
            if not base or base.startswith('?'):
                continue
            for symbol in symbols:
                if not compare.is_function_symbol(symbol, base):
                    continue
                scope = symbol[1:].partition('@@')[0].split('@')
                if symbol.startswith('?') and not symbol.startswith('??') and base == scope[0] \
                        and len(scope) >= 2 and scope[1] != 'th105':
                    if text is None:
                        text = _closure_text(root, [s for s in sources if s], cache)
                    if not re.search(r'\b' + re.escape(scope[1]) + r'\b', text):
                        continue
                out[symbol][int(function['address'], 16)].append(name)
    return out


def target_addresses(root) -> dict[str, set[int]]:
    """Symbol -> canonical addresses from the exact-unit manifests and relocation ledger."""
    found: dict[str, set[int]] = defaultdict(set)
    equivalent: list[tuple[str, str]] = []
    with (root / 'config' / 'reccmp-relocations.csv').open(newline='') as handle:
        for row in csv.DictReader(handle):
            if row['coff_symbol'] and row['address']:
                found[row['coff_symbol']].add(int(row['address'], 16))
    units = tomllib.loads((root / 'config' / 'match-units.toml').read_text())['units']

    def walk(value):
        if isinstance(value, dict):
            if 'symbol_base' in value and 'address' in value:
                found[value['symbol_base']].add(int(value['address'], 16))
            for item in value.values():
                walk(item)
        elif isinstance(value, list):
            for item in value:
                walk(item)
        elif isinstance(value, str):
            m = re.match(r'^(\S+)=(0x[0-9A-Fa-f]+)$', value)
            if m:
                found[m.group(1)].add(int(m.group(2), 16))
            elif re.match(r'^[?_@]\S*=[?_@]\S+$', value):
                equivalent.append(tuple(value.split('=', 1)))
    walk(units)
    changed = True
    while changed:  # a unit symbol takes the address of the canonical symbol it stands for
        changed = False
        for unit_symbol, canonical in equivalent:
            extra = found.get(canonical, set()) - found[unit_symbol]
            if extra:
                found[unit_symbol] |= extra
                changed = True
    return found
