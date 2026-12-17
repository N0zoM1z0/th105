#!/usr/bin/env python3
"""Check the native game's linker bindings and C-linkage declarations for ABI agreement.

For every `/ALTERNATENAME:view=owner` in scripts/probe-game-link.py, code
compiled against `view` runs `owner`. The audit compares calling convention,
register and stack arguments, stack cleanup and the result location. It also
checks that each `extern "C"` name compiled into the game is declared the same
way in every translation unit, since C names carry no type for the linker.

Exit status is 1 when an error-class finding exists. Needs llvm-undname.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import importlib.util
import json
from pathlib import Path
import re

import link_alias_abi as abi

ROOT = Path(__file__).resolve().parents[1]
SEVERITIES = ('error', 'warn', 'info')


def load_link_inputs():
    path = ROOT / 'scripts' / 'probe-game-link.py'
    spec = importlib.util.spec_from_file_location('th105_probe_game_link', path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    sources = [ROOT / 'src' / s for s in module.SOURCES]
    # Each owner literal is followed on its line by the target address it stands for,
    # in both the pair form `('view', 'owner'),  # 0x...` and the group form
    # `*((view, 'owner') for view in (  # 0x...`.
    owner_note = {}
    for m in re.finditer(r"'([?_@][^']+)'(?:,\s*\w+)?\)[^\n#]*#[ \t]*(0x[0-9A-Fa-f]{8})\b", path.read_text()):
        owner_note.setdefault(m.group(1), int(m.group(2), 16))
    aliases = list(module.LINK_ALIASES)
    noted = {(v, o): owner_note[o] for v, o in aliases if o in owner_note}
    return aliases, sources, noted


# Bindings whose ABI or layout difference was traced to the final consumer.
# Each reason states why the native link still behaves like the target.
REVIEWED = {
    '?emit_fighter_effect_433cc0@Fighter@th105@@QAEXHMMHH@Z':
        'direction is forwarded to EffectSink::emit_effect as unsigned char; '
        'CEffectManager::spawn_effect reads one byte',
    '?spawn_unparented_related_object@CharacterObjectEffectEmitter@th105@@QAEPAXHMMHHPBIH@Z':
        'facing/group dwords are forwarded unchanged to ICharacterObjectManager::spawn_object '
        '(signed char facing, unsigned char group)',
    '?spawn_parented_related_object@CharacterObjectEffectEmitter@th105@@QAEPAXHMMHHPBIH@Z':
        'facing/group dwords are forwarded unchanged to ICharacterObjectManager::spawn_object '
        '(signed char facing, unsigned char group)',
    '?spawn_owned_object_via_manager@FighterOwnedObjectSpawnView@th105@@QAEHHMMHHHH@Z':
        'arguments are forwarded unchanged to manager slot +4, ICharacterObjectManager::spawn_object '
        '(signed char facing, unsigned char group)',
    '?replace_secondary_animation@CharacterObjectEffectEmitter@th105@@QAEXHMHHH@Z':
        'the callee truncates key to short before use',
    '?queue_control_word@BattleInputGateQueueView@th105@@QAEXI@Z':
        'the callee truncates the control word to unsigned short before use',
    '?g_global_battle_setup_state@th105@@3UGlobalBattlePairState@1@A':
        'the 0x6C-byte pair state at 0x006FBCC0; every view keeps floats at +0x00..+0x28, +0x30..+0x40 '
        'and enable bytes at +0x2C..+0x2E (reccmp-relocations.csv attests +0x0C/+0x10/+0x14 and +0x5C..+0x68)',
    '?g_wave_service_lifetime@th105@@3UWaveServiceLifetime@1@A':
        'opaque views span at most 0x68 bytes of the 0x458-byte service',
    '?g_profile_ui_files@th105@@3VCProfileList@1@A':
        'the views declare member functions only and no storage',
    '_profile_editor_records':
        'both declarations name th105::TextFontOwner194',
    '?render_debug_geometry_45e950@CollisionDebugObjectView@th105@@QAEXXZ':
        'only CharacterObjectManagerBaseRuntime::invoke_each calls it, through a member pointer, '
        'and discards the result',
    '?apply_current_frame@AnimationSpriteFrameView@th105@@QAEXXZ':
        'the int only travels up apply_sequence_frame and set_sequence_frame to sequence slots '
        'that every caller declares void; nothing reads it',
}
REVIEWED_CODES = {'narrow-arg', 'data-layout', 'void-result-forwarded', 'void-result-uncalled'}


def strip_comments(text: str) -> str:
    """Blank comments, keeping string literals and line numbers."""
    def replace(m):
        token = m.group(0)
        return token if token.startswith('"') else re.sub(r'[^\n]', ' ', token)
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"', replace, text, flags=re.S)


def include_closure(sources: list[Path]) -> list[Path]:
    seen: dict[Path, None] = {}
    stack = list(reversed(sources))
    roots = [ROOT / 'src', ROOT / 'src' / 'ui']
    while stack:
        path = stack.pop().resolve()
        if path in seen or not path.is_file():
            continue
        seen[path] = None
        for name in re.findall(r'^\s*#\s*include\s*"([^"]+)"', path.read_text(errors='replace'), re.M):
            for base in (path.parent, *roots):
                candidate = base / name
                if candidate.is_file():
                    stack.append(candidate)
                    break
    return list(seen)


def extern_c_declarations(files: list[Path]) -> dict[str, list[abi.Decl]]:
    found: dict[str, list[abi.Decl]] = defaultdict(list)
    for path in files:
        if not path.is_relative_to(ROOT / 'src'):
            continue
        text = strip_comments(path.read_text(errors='replace'))
        for m in re.finditer(r'extern\s+"C"\s*', text):
            start = m.end()
            if text.startswith('{', start):
                end = _closing(text, start, '{', '}')
                statements = [(s, start + 1 + off) for s, off in _statements(text[start + 1:end])]
            else:
                stmt, _ = _one_statement(text[start:])
                statements = [(stmt, start)]
            for stmt, offset in statements:
                for decl in _declaration(stmt, path, text.count('\n', 0, offset) + 1):
                    found[decl.symbol].append(decl)
    return found


def _closing(text, start, open_ch, close_ch):
    depth = 0
    for i in range(start, len(text)):
        if text[i] == open_ch:
            depth += 1
        elif text[i] == close_ch:
            depth -= 1
            if depth == 0:
                return i
    return len(text)


def _one_statement(text):
    depth = 0
    for i, ch in enumerate(text):
        if ch in '([':
            depth += 1
        elif ch in ')]':
            depth -= 1
        elif depth == 0 and ch == ';':
            return text[:i], i
        elif depth == 0 and ch == '{':
            return text[:i] + ' {', i
    return text, len(text)


def _statements(block):
    pos = 0
    while pos < len(block):
        stmt, length = _one_statement(block[pos:])
        if stmt.strip():
            yield stmt, pos
        if stmt.rstrip().endswith('{'):
            length = _closing(block, pos + length, '{', '}') - pos
        pos += length + 1


def _declaration(stmt: str, path: Path, line: int) -> list[abi.Decl]:
    stmt = abi._normalize(re.sub(r'__declspec\s*\((?:[^()]|\([^()]*\))*\)', ' ', stmt))
    if not stmt or stmt.startswith(('typedef', 'struct ', 'class ', 'namespace', '#')):
        return []
    is_definition = stmt.endswith('{') or ('=' in stmt and '(' not in stmt.split('=')[0])
    body = stmt.rstrip('{ ').strip()
    where = f'{path.relative_to(ROOT)}:{line}' + (' (definition)' if is_definition else '')
    fp = re.search(r'\(\s*(?:__\w+\s+)?\*\s*(\w+)\s*\)\s*\(', body)
    head = body.split('=')[0]
    call = re.search(r'([A-Za-z_]\w*)\s*\(', head)
    decls = []
    if fp:
        decls.append(abi.parse_c_declaration(fp.group(1), f'void *{fp.group(1)}', where))
    elif call:
        decls.append(abi.parse_c_declaration(call.group(1), body, where))
    else:
        # One base type may introduce several declarators: `T a[], *b;`.
        parts = abi.split_top(head)
        first = re.match(r'^(.*?)(\**\s*[A-Za-z_]\w*\s*(?:\[[^\]]*\])?)\s*$', parts[0])
        if not first:
            return []
        base = first.group(1)
        for declarator in [first.group(2)] + parts[1:]:
            m = re.match(r'^(\**)\s*([A-Za-z_]\w*)\s*(\[[^\]]*\])?$', declarator.strip())
            if m:
                decls.append(abi.parse_c_declaration(
                    m.group(2), f'{base} {m.group(1)}{m.group(2)}{m.group(3) or ""}', where))
    for decl in decls:
        decl.text = ('definition ' if is_definition else '') + decl.text
    return decls


def reference(decls: list[abi.Decl]) -> abi.Decl:
    for d in decls:
        if d.text.startswith('definition '):
            return d
    return decls[0]


def resolve(symbol: str, demangled: dict[str, str], c_decls) -> tuple[abi.Decl | None, str]:
    if symbol.startswith('?'):
        text = demangled.get(symbol)
        if text is None:
            return None, 'not demangled'
        try:
            return abi.parse_demangled(symbol, text), text
        except ValueError as exc:
            return None, str(exc)
    name, conv, stack = abi.decorated_c_name(symbol)
    decls = c_decls.get(name)
    if not decls:
        return None, f'no extern "C" declaration of {name} in the compiled sources'
    decl = reference(decls)
    if conv and decl.is_function and decl.convention != conv:
        return None, f'{symbol} implies {conv}, source declares {decl.convention}'
    return decl, f'{decl.text}  [{decl.source}]'


class Sources:
    """Comment-stripped text of the compiled game sources under src/."""

    def __init__(self, files: list[Path]):
        self.files = [(f, strip_comments(f.read_text(errors='replace')))
                      for f in files if f.is_relative_to(ROOT / 'src')]
        self._memory: dict[str, bool | None] = {}

    def in_memory(self, t: abi.Type) -> bool | None:
        """Whether MSVC x86 returns this aggregate through a hidden pointer."""
        if t.text not in self._memory:
            self._memory[t.text] = self._in_memory(t.text)
        return self._memory[t.text]

    def _in_memory(self, text: str) -> bool | None:
        name = re.sub(r'^(?:struct|class|union)\s+', '', abi._normalize(text))
        if name.startswith('std::') or '<' in name:
            return True   # library class templates have constructors
        short = name.split('::')[-1]
        verdicts = set()
        for _, src in self.files:
            for m in re.finditer(r'\b(?:struct|class)\s+(?:__declspec\((?:[^()]|\([^()]*\))*\)\s*)?' + re.escape(short)
                                 + r'\b\s*(:[^{;]*)?\{', src):
                body = src[m.end():_closing(src, m.end() - 1, '{', '}')]
                if m.group(1) or re.search(r'(?<![\w~])' + re.escape(short) + r'\s*\(', body) \
                        or '~' + short in body or re.search(r'\bvirtual\b|\boperator\s*=', body):
                    verdicts.add(True)
                    continue
                size = re.search(r'sizeof\s*\(\s*' + re.escape(short) + r'\s*\)\s*==\s*(0x[0-9a-fA-F]+|\d+)', src)
                if size:
                    verdicts.add(int(size.group(1), 0) not in (1, 2, 4, 8))
                else:
                    verdicts.add(None)
        return verdicts.pop() if len(verdicts) == 1 else None

    def call_sites(self, owner_class: str | None, method: str) -> list[tuple[str, str]]:
        """Classify uses of `method(` in files naming its class: discarded, return or used."""
        out = []
        pattern = re.compile(r'(?<![\w~])' + re.escape(method) + r'\s*\(')
        short = owner_class.split('::')[-1] if owner_class else None
        for path, src in self.files:
            if short and short not in src:
                continue
            for m in pattern.finditer(src):
                before = src[:m.start()].rstrip()
                if before.endswith('::'):
                    continue  # a qualified definition
                before = re.sub(r'(?:(?:\bthis|[\w\]\)]+)\s*(?:\.|->)\s*)+$', '', before).rstrip()
                tok = re.search(r'(\w+|[^\w\s])$', before)
                token = tok.group(1) if tok else ''
                end = _closing(src, m.end() - 1, '(', ')')
                after = src[end + 1:].lstrip()
                if token == 'return':
                    use = 'return'
                elif token in (';', '{', '}', ')', 'else', 'do') or (token == ':' and not before.endswith('::')):
                    use = 'discarded' if after.startswith(';') else 'used'
                elif re.match(r'\w', token) or token in ('*', '&', '>', ','):
                    if token == ',' or token in ('case',):
                        use = 'used'
                    else:
                        continue  # a declaration
                else:
                    use = 'used'
                out.append((f'{path.relative_to(ROOT)}:{src.count(chr(10), 0, m.start()) + 1}', use))
        return out


def result_use(findings, view_decl, sources: Sources) -> list[abi.Finding]:
    """Downgrade a result mismatch whose result is never read."""
    risky = [f for f in findings if f.code in ('void-result', 'narrow-result')]
    if not risky or view_decl is None:
        return findings
    method = re.sub(r'.*::', '', view_decl.text.split('(')[0].split()[-1])
    sites = sources.call_sites(view_decl.owner_class, method)
    used = [w for w, u in sites if u == 'used']
    returned = [w for w, u in sites if u == 'return']
    rest = [f for f in findings if f not in risky]
    for f in risky:
        if used:
            rest.append(abi.Finding(f.severity, f.code, f.message + '; read at ' + ', '.join(used[:6])))
        elif returned:
            rest.append(abi.Finding('warn', f.code + '-forwarded',
                                    f.message + '; returned onward at ' + ', '.join(returned[:6])))
        elif sites:
            rest.append(abi.Finding('info', f.code + '-discarded',
                                    f.message + f'; all {len(sites)} named call sites discard it'))
        else:
            rest.append(abi.Finding('warn', f.code + '-uncalled',
                                    f.message + '; no named call site found (virtual or indirect use?)'))
    return rest


def reviewed(findings, owner) -> list[abi.Finding]:
    reason = REVIEWED.get(owner)
    if not reason:
        return findings
    return [abi.Finding('info', 'reviewed-' + f.code, f'{f.message}; {reason}')
            if f.code in REVIEWED_CODES else f for f in findings]


def pointer_view_form(name: str, texts: list[str]) -> str | None:
    """MSVC mangles `T x[]` like `T *x`; read which one the sources declare."""
    forms = set()
    for text in texts:
        if re.search(r'\bextern\b[^;{}()]*\b' + re.escape(name) + r'\s*\[', text):
            forms.add('array')
        if re.search(r'\bextern\b[^;{}()]*\*\s*' + re.escape(name) + r'\s*;', text):
            forms.add('pointer')
    return '/'.join(sorted(forms)) or None


def vtable_slot_addresses(symbols) -> dict[str, set[int]]:
    """Give a virtual view the target pointer of its own class's vtable slot.

    The native vtables pair with the target's by RTTI name (see
    audit-native-vtables.py). A view method of class C that fills slot i of
    C's native table stands for the function in slot i of C's target table.
    Needs the native build; without it no address is added."""
    image = ROOT / 'build/game-link/application/th105-game.exe'
    mapfile = image.with_suffix('.map')
    if not image.is_file() or not mapfile.is_file():
        return {}
    import pefile
    spec = importlib.util.spec_from_file_location('th105_audit_native_vtables',
                                                  ROOT / 'scripts' / 'audit-native-vtables.py')
    vt = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(vt)
    by_name, by_address, _ = vt.link_symbols(mapfile)
    original = vt.vtables(pefile.PE(str(vt.TARGET), fast_load=True), vt.function_starts().__contains__)
    native = vt.vtables(pefile.PE(str(image), fast_load=True), by_address.__contains__)
    by_key = {(vt.normalize(key[0]), key[1]): key for key in original}
    code = vt.Code(pefile.PE(str(image), fast_load=True), by_address, {})
    out: dict[str, set[int]] = defaultdict(set)
    wanted = {s for s in symbols if s.startswith('?') and not s.startswith('??')}
    for (name, offset), (_, slots) in native.items():
        target_key = by_key.get((vt.normalize(name), offset))
        if target_key is None:
            continue
        cls = vt.normalize(name).split('@')[0]
        target_slots = original[target_key][1]
        for index, pointer in enumerate(slots[:len(target_slots)]):
            for symbol in by_address.get(pointer, ()):
                if symbol in wanted and symbol[1:].partition('@@')[0].split('@')[1:2] == [cls]:
                    out[symbol].add(target_slots[index])
            # A short adjustor or forwarder in the slot stands for the target
            # slot function through its single call or jump destination.
            body = code.body(pointer)
            reached = {int(t.split()[1], 16) for t in body
                       if t.split()[0] in ('call', 'jmp') and re.fullmatch(r'\w+ 0x[0-9a-f]+', t)}
            register_only = all(t.split()[0] in ('lea', 'neg', 'sbb', 'and', 'mov', 'add', 'sub', 'jmp',
                                                 'call', 'ret')
                                and ('[' not in t or t.startswith('lea ')) for t in body)
            if register_only and len(reached) == 1:
                for symbol in by_address.get(next(iter(reached)), ()):
                    if symbol in wanted:
                        out[symbol].add(target_slots[index])
    return out


def address_findings(view, owner, noted, addresses) -> list[abi.Finding]:
    view_at = addresses.get(view, set())
    owner_at = set(addresses.get(owner, set()))
    out = []
    if (view, owner) in noted:
        note = noted[(view, owner)]
        if owner_at and note not in owner_at:
            out.append(abi.Finding('error', 'address-mismatch',
                                   f'note says {note:#010x}; exact units bind the owner to '
                                   + ', '.join(f'{a:#010x}' for a in sorted(owner_at))))
        owner_at.add(note)
    if view_at and owner_at and not view_at & owner_at:
        out.append(abi.Finding('error', 'address-mismatch',
                               'exact units bind the view to ' + ', '.join(f'{a:#010x}' for a in sorted(view_at))
                               + '; the owner is ' + ', '.join(f'{a:#010x}' for a in sorted(owner_at))))
    if len(view_at) > 1 and not view_at <= owner_at:
        out.append(abi.Finding('warn', 'view-ambiguous', 'exact units bind the view to '
                               + ', '.join(f'{a:#010x}' for a in sorted(view_at))))
    if not view_at:
        out.append(abi.Finding('info', 'view-unmapped', 'no exact unit binds the view to a target address'))
    elif owner_at and view_at & owner_at:
        out.append(abi.Finding('info', 'address-match', 'view and owner bind the same target address'))
    return out


def audit(aliases, files, tool, noted=None, addresses=None):
    noted = noted or {}
    addresses = addresses or {}
    c_decls = extern_c_declarations(files)
    sources = Sources(files)
    texts = [src for _, src in sources.files]
    names = [s for pair in aliases for s in pair]
    demangled = abi.demangle_all(names, tool)
    rows = []
    bound_c_names = {}  # C-linkage views run their alias owner, not another declaration
    for view, owner in aliases:
        v, vtext = resolve(view, demangled, c_decls)
        o, otext = resolve(owner, demangled, c_decls)
        if not view.startswith('?') and o is not None:
            bound_c_names[abi.decorated_c_name(view)[0]] = (owner, o)
        if v is None or o is None:
            findings = [abi.Finding('warn', 'unresolved', vtext if v is None else otext)]
        elif v.is_function != o.is_function:
            findings = [abi.Finding('error', 'data-function', 'one side is data, the other a function')]
        elif v.is_function:
            findings = result_use(abi.compare_calls(v, o, sources.in_memory), v, sources)
        elif v.data_type.kind == 'ptr' and o.data_type.kind != 'ptr':
            short = re.sub(r'.*::', '', v.text.split()[-1].lstrip('*'))
            form = pointer_view_form(short, texts)
            if form == 'array':
                findings = [abi.Finding('info', 'array-view', f'{short}[] views the bytes of {o.data_type.text}')]
            else:
                findings = [abi.Finding('error', 'pointer-object',
                                        f'{short} is declared as {form or "an unknown form"}; '
                                        f'the owner is an object of type {o.data_type.text}')]
        else:
            findings = abi.compare_data(v, o)
        findings = reviewed(findings, owner) + address_findings(view, owner, noted, addresses)
        rows.append({'kind': 'alias', 'view': view, 'owner': owner, 'view_decl': vtext,
                     'owner_decl': otext, 'findings': findings})
    for name, decls in sorted(c_decls.items()):
        if name in bound_c_names:
            ref_symbol, ref = bound_c_names[name]
            ref_label = ref_symbol
        else:
            ref = reference(decls)
            ref_label = f'{name} @ {ref.source}'
        for d in decls:
            if d is ref:
                continue
            if d.is_function != ref.is_function:
                findings = [abi.Finding('error', 'data-function', 'declared both as data and as a function')]
            elif d.is_function:
                findings = result_use(abi.compare_calls(d, ref, sources.in_memory), d, sources)
            else:
                findings = abi.compare_data(d, ref)
            findings = reviewed(findings, ref_label)
            if findings:
                rows.append({'kind': 'extern-c', 'view': f'{name} @ {d.source}', 'owner': ref_label,
                             'view_decl': d.text, 'owner_decl': ref.text, 'findings': findings})
    return rows, len(c_decls)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--show', choices=SEVERITIES, default='warn',
                        help='lowest severity to print (default: warn)')
    parser.add_argument('--json', type=Path, help='write every row and finding to this file')
    parser.add_argument('--undname', default=abi.find_undname(), help='llvm-undname executable')
    args = parser.parse_args()
    if not args.undname:
        parser.error('install llvm-undname or pass --undname')
    aliases, sources, noted = load_link_inputs()
    files = include_closure(sources)
    addresses = abi.target_addresses(ROOT)
    pending = {s for pair in aliases for s in pair if not addresses.get(s)}
    for symbol, hits in abi.unit_relocation_addresses(ROOT, pending).items():
        addresses[symbol] = set(hits)
    pending = {s for pair in aliases for s in pair if not addresses.get(s)}
    for symbol, hits in vtable_slot_addresses(pending).items():
        addresses[symbol] = hits
    rows, c_names = audit(aliases, files, args.undname, noted, addresses)
    limit = SEVERITIES.index(args.show)
    counts = Counter()
    for row in rows:
        shown = [f for f in row['findings'] if SEVERITIES.index(f.severity) <= limit]
        for f in row['findings']:
            counts[(f.severity, f.code)] += 1
        if not shown:
            continue
        print(f"[{row['kind']}] {row['view']}\n    -> {row['owner']}")
        print(f"    view : {row['view_decl']}\n    owner: {row['owner_decl']}")
        for f in shown:
            print(f'    {f.severity.upper():5} {f.code}: {f.message}')
    clean = sum(1 for r in rows if r['kind'] == 'alias'
                and all(f.severity == 'info' for f in r['findings']))
    print(f'\n{len(aliases)} bindings ({clean} without errors or warnings), {c_names} extern "C" names '
          f'in {len(files)} compiled files')
    for (sev, code), n in sorted(counts.items(), key=lambda x: (SEVERITIES.index(x[0][0]), x[0][1])):
        print(f'  {sev:5} {code:18} {n}')
    if args.json:
        args.json.write_text(json.dumps([{**r, 'findings': [vars(f) for f in r['findings']]} for r in rows],
                                        indent=1) + '\n')
    return 1 if any(f.severity == 'error' for r in rows for f in r['findings']) else 0


if __name__ == '__main__':
    raise SystemExit(main())
